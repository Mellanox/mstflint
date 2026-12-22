/*
 * SPDX-FileCopyrightText: NVIDIA CORPORATION & AFFILIATES
 * Copyright (c) 2026 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
 *
 * This software is available to you under a choice of one of two
 * licenses.  You may choose to be licensed under the terms of the GNU
 * General Public License (GPL) Version 2, available from the file
 * COPYING in the main directory of this source tree, or the
 * OpenIB.org BSD license below:
 *
 *     Redistribution and use in source and binary forms, with or
 *     without modification, are permitted provided that the following
 *     conditions are met:
 *
 *      - Redistributions of source code must retain the above
 *        copyright notice, this list of conditions and the following
 *        disclaimer.
 *
 *      - Redistributions in binary form must reproduce the above
 *        copyright notice, this list of conditions and the following
 *        disclaimer in the documentation and/or other materials
 *        provided with the distribution.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 * NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS
 * BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
 * ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 *  Version: $Id$
 *
 */
#include "mft_sdk/mft_sdk_call.hpp"

#include <condition_variable>
#include <map>
#include <string>
#include <unordered_map>

#include <pthread.h>

#include "mft_sdk/mft_sdk_class.hpp"

// A handle's lane: a ticket lock, so its calls get in strictly in arrival order (a std::mutex lets a caller that
// re-locks barge in ahead of the waiters).
class MftSdkLane
{
public:
    void lock() noexcept
    {
        std::unique_lock<std::mutex> guard(_mutex);
        const unsigned long ticket = _next++;
        _turn.wait(guard, [&] { return ticket == _serving; });
    }
    void unlock() noexcept
    {
        std::lock_guard<std::mutex> guard(_mutex);
        ++_serving;
        _turn.notify_all();
    }
    bool idle() const noexcept { return _next == _serving; } // only where no other thread runs: a forked child

private:
    std::mutex _mutex;
    std::condition_variable _turn;
    unsigned long _next = 0, _serving = 0;
};

struct MftSdkSlot
{
    std::unique_ptr<MftSdkLane> lane{new MftSdkLane}; // replaced in a forked child
    std::unique_ptr<MftSdk> device; // null once the handle is released; changed only by the lane's holder
    bool lost = false;              // in a forked child: a call on it was in progress at the fork
};

#ifdef __GLIBC__ // not in the unnamed namespace: gcc 15 gives them internal linkage there
extern "C" int __register_atfork(void (*)(void), void (*)(void), void (*)(void), void*);
extern "C" void* __dso_handle;
#endif

namespace
{
typedef std::unordered_map<uintptr_t, std::shared_ptr<MftSdkSlot>> Handles;
struct Array
{
    std::string type;
    uint32_t size;
};
typedef std::map<const void*, Array> Arrays;

const uintptr_t HANDLE_TAG = 0x4d46540000000000ULL; // non-canonical: no address equals a handle

// Never destroyed: exit() must not destroy what a running call or a waiter uses.
std::mutex g_handlesMutex; // guards g_handles and g_lastId, never held while waiting for a lane
Handles* const g_handles = new Handles;
uintptr_t g_lastId = 0;
std::mutex g_arraysMutex; // guards g_arrays
Arrays* const g_arrays = new Arrays;
MftSdkLane* g_setup = new MftSdkLane; // see MftSdkSetup; replaced in a forked child
bool g_unusable = false;              // set only in a child forked inside an SDK call, setup or fork handler

thread_local MftSdkSlot* t_slot = nullptr; // the handle whose lane this thread's call holds
thread_local bool t_inSetup = false;       // this thread is inside an MftSdkSetup scope

enum ForkState
{
    FORK_NONE,
    FORK_LOCKED, // this thread's fork() holds the SDK's global locks
    FORK_INSIDE  // this thread forks inside an SDK call or setup: the child cannot trust the SDK's state
};
thread_local ForkState t_fork = FORK_NONE;
thread_local int t_forkCancel = 0;      // the cancel state this thread's fork() restores
thread_local unsigned t_forkNested = 0; // fork()s from this thread's fork handlers

// The standard fork() handlers: the forking thread takes the SDK's global locks, so the child gets them in a known
// state. They do not wait for device calls: in the child, a handle whose call was in progress, or queued, at the fork
// fails its calls, and every other handle keeps working.
void forkPrepare()
{
    if (t_fork != FORK_NONE)
    {
        ++t_forkNested; // a fork() from a fork handler: the outer one keeps what it holds
        return;
    }
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &t_forkCancel); // a cancel acts after the SDK's fork handlers
    if (t_slot || t_inSetup || g_unusable)
    {
        t_fork = FORK_INSIDE; // this thread already holds a lane or the setup: taking more could deadlock
        return;
    }
    g_setup->lock();
    g_handlesMutex.lock();
    g_arraysMutex.lock();
    t_fork = FORK_LOCKED;
}

void forkParent()
{
    if (t_forkNested)
    {
        --t_forkNested;
        return;
    }
    if (t_fork == FORK_LOCKED)
    {
        g_arraysMutex.unlock();
        g_handlesMutex.unlock();
        g_setup->unlock();
    }
    t_fork = FORK_NONE;
    pthread_setcancelstate(t_forkCancel, &t_forkCancel);
}

// The other threads do not exist here: what they held or waited for is replaced, never unlocked. The objects replaced
// are never destroyed, as their mutexes may be locked.
void forkChild()
{
    if (t_forkNested)
    {
        --t_forkNested;
        g_unusable = true;
        return;
    }
    if (t_fork == FORK_LOCKED)
    {
        g_arraysMutex.unlock();
        g_handlesMutex.unlock();
        g_setup = new MftSdkLane;
        for (Handles::value_type& entry : *g_handles)
        {
            MftSdkSlot& slot = *entry.second;
            slot.lost = slot.lost || !slot.lane->idle();
            slot.lane.release();
            slot.lane.reset(new MftSdkLane);
        }
    }
    else
    {
        g_unusable = true;
    }
    t_fork = FORK_NONE;
    pthread_setcancelstate(t_forkCancel, &t_forkCancel);
}

// A failure (ENOMEM) leaves fork() as it was without the SDK's handlers.
#ifdef __GLIBC__ // pthread_atfork itself, as libc_nonshared.a defines it: the build's glibc links no such archive
const int g_atfork = __register_atfork(forkPrepare, forkParent, forkChild, __dso_handle);
#else
const int g_atfork = pthread_atfork(forkPrepare, forkParent, forkChild);
#endif

std::shared_ptr<MftSdkSlot> find(MstDevice handle)
{
    std::lock_guard<std::mutex> guard(g_handlesMutex);
    const Handles::const_iterator it = g_handles->find(reinterpret_cast<uintptr_t>(handle));
    return it == g_handles->end() ? std::shared_ptr<MftSdkSlot>() : it->second;
}
} // namespace

MftSdkCall::MftSdkCall(MstDevice handle) :
    _device(nullptr), _status(MST_ERROR_INVALID_ARGUMENT), _nested(false), _cancelState(0)
{
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &_cancelState); // a cancelled waiter would leave its ticket behind
    const MstStatus entry = usable();
    if (entry != MST_SUCCESS)
    {
        _status = entry;
        return;
    }
    std::shared_ptr<MftSdkSlot> slot = find(handle);
    if (!slot)
    {
        return; // MST_ERROR_INVALID_ARGUMENT
    }
    if (slot->lost)
    {
        _status = MST_ERROR_UNKNOWN;
        return;
    }
    if (t_slot)
    {
        // A call inside a call on another handle could wait for a thread that waits for this one.
        _nested = t_slot == slot.get();
        _status = _nested ? MST_SUCCESS : MST_ERROR_NOT_SUPPORTED;
        _device = _nested ? slot->device.get() : nullptr;
        return;
    }
    slot->lane->lock();
    _slot = std::move(slot);
    t_slot = _slot.get();
    _device = _slot->device.get(); // null if the handle was released while this call waited
    _status = _device ? MST_SUCCESS : MST_ERROR_INVALID_ARGUMENT;
}

MftSdkCall::~MftSdkCall()
{
    if (_slot)
    {
        t_slot = nullptr;
        _slot->lane->unlock();
    }
    pthread_setcancelstate(_cancelState, &_cancelState);
}

MstDevice MftSdkCall::publish(std::unique_ptr<MftSdk> device)
{
    std::shared_ptr<MftSdkSlot> slot = std::make_shared<MftSdkSlot>();
    slot->device = std::move(device);
    std::lock_guard<std::mutex> guard(g_handlesMutex);
    const uintptr_t id = HANDLE_TAG | ++g_lastId;
    (*g_handles)[id] = slot; // a throw here leaves the device owned by the slot, which frees it
    return reinterpret_cast<MstDevice>(id);
}

MstStatus MftSdkCall::release(MstDevice handle)
{
    const MstStatus entry = usable();
    if (entry != MST_SUCCESS)
    {
        return entry;
    }
    if (t_slot)
    {
        return MST_ERROR_NOT_SUPPORTED; // its lane could be the one this thread holds
    }
    std::shared_ptr<MftSdkSlot> slot;
    {
        std::lock_guard<std::mutex> guard(g_handlesMutex);
        const Handles::iterator it = g_handles->find(reinterpret_cast<uintptr_t>(handle));
        if (it == g_handles->end())
        {
            return MST_ERROR_INVALID_ARGUMENT;
        }
        slot = std::move(it->second);
        g_handles->erase(it); // later calls with this handle find nothing
    }
    if (slot->lost)
    {
        slot->device.release(); // its state may be half changed: closing it could send commands
        return MST_SUCCESS;
    }
    int cancelState = 0;
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &cancelState);
    slot->lane->lock();
    {
        MftSdkSetup setup; // mclose
        slot->device.reset();
    }
    slot->lane->unlock();
    pthread_setcancelstate(cancelState, &cancelState);
    return MST_SUCCESS;
}

MstStatus MftSdkCall::usable()
{
    if (g_unusable)
    {
        return MST_ERROR_UNKNOWN;
    }
    // Inside this thread's fork(), between forkPrepare and forkParent or forkChild, run the fork handlers registered
    // before the SDK's; inside its setup scope runs code the SDK calls, such as an interposed libc function. This
    // thread holds the SDK's locks in both, so a call from there would wait for itself.
    return t_fork == FORK_NONE && !t_inSetup ? MST_SUCCESS : MST_ERROR_NOT_SUPPORTED;
}

MftSdkSetup::MftSdkSetup() : _cancelState(0)
{
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &_cancelState); // a cancelled waiter would leave its ticket behind
    g_setup->lock();
    t_inSetup = true;
}

MftSdkSetup::~MftSdkSetup()
{
    t_inSetup = false;
    g_setup->unlock();
    pthread_setcancelstate(_cancelState, &_cancelState);
}

void MftSdkCall::addArray(const void* array, const char* type, uint32_t size)
{
    std::lock_guard<std::mutex> guard(g_arraysMutex);
    g_arrays->insert(std::make_pair(array, Array{type, size}));
}

bool MftSdkCall::hasArray(const void* array, const char* type, uint32_t size, std::unique_lock<std::mutex>* hold)
{
    std::unique_lock<std::mutex> guard(g_arraysMutex);
    const Arrays::const_iterator it = g_arrays->find(array);
    const bool found = it != g_arrays->end() && it->second.type == type && size <= it->second.size;
    if (hold)
    {
        *hold = std::move(guard); // the caller keeps the registry locked
    }
    return found;
}

bool MftSdkCall::removeArray(const void* array, const char* type, uint32_t size)
{
    std::lock_guard<std::mutex> guard(g_arraysMutex);
    const Arrays::iterator it = g_arrays->find(array);
    if (it == g_arrays->end() || it->second.type != type || size > it->second.size)
    {
        return false;
    }
    g_arrays->erase(it);
    return true;
}
