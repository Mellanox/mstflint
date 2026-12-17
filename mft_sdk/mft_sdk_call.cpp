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

#include "mft_sdk/mft_sdk_call.h"

#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <map>
#include <string>
#include <unordered_map>

#include <pthread.h>

#include "mft_sdk/mft_sdk_class.hpp"

// Ticket lock: the calls on one card get in strictly in arrival order (a std::mutex lets a caller that re-locks barge).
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

private:
    std::mutex _mutex;
    std::condition_variable _turn;
    unsigned long _next = 0, _serving = 0;
};

#ifdef __GLIBC__ // not in the unnamed namespace: gcc 15 gives them internal linkage there
extern "C" int __register_atfork(void (*)(void), void (*)(void), void (*)(void), void*);
extern "C" void* __dso_handle;
#endif

namespace
{
// One queue for the whole SDK, in arrival order. Calls on cards go in together; a call that runs alone waits for those
// inside, and everyone who arrives after it waits for it.
class Gate
{
public:
    void lock(bool alone) noexcept
    {
        std::unique_lock<std::mutex> guard(_mutex);
        const unsigned long ticket = _next++;
        _changed.wait(guard, [&] { return ticket == _head && !_alone && !_draining && !(alone && _shared); });
        ++_head;
        if (alone)
        {
            _alone = true;
        }
        else
        {
            ++_shared;
        }
        _changed.notify_all(); // the next ticket may go in too
    }
    void unlock(bool alone) noexcept
    {
        std::lock_guard<std::mutex> guard(_mutex);
        if (alone)
        {
            _alone = false;
        }
        else
        {
            --_shared;
        }
        _changed.notify_all();
    }
    // fork(): stop admitting, wait for the calls inside, then hold the gate alone; unlock(true) ends it. At most one
    // drain per admitted ticket, so forks in a loop cannot starve the queue. false: timed out, nothing held.
    bool drainFor(std::chrono::milliseconds timeout) noexcept
    {
        std::unique_lock<std::mutex> guard(_mutex);
        const std::chrono::steady_clock::time_point deadline = std::chrono::steady_clock::now() + timeout;
        bool drained = _changed.wait_until(guard, deadline, [&] { return _head == _next || _head != _drainedAt; });
        if (drained)
        {
            ++_draining;
            drained = _changed.wait_until(guard, deadline, [&] { return !_shared && !_alone; });
            --_draining;
        }
        if (drained)
        {
            _alone = true;
            _drainedAt = _head;
        }
        _changed.notify_all();
        return drained;
    }

private:
    std::mutex _mutex;
    std::condition_variable _changed;
    unsigned long _next = 0, _head = 0; // tickets handed out / the ticket that goes in next
    unsigned long _drainedAt = ~0UL;    // _head when a fork() last drained the gate
    unsigned _shared = 0, _draining = 0;
    bool _alone = false;
};

struct Entry
{
    MftSdk* device;
    MftSdkLane* lane; // null: the device's calls run alone
};
typedef std::unordered_map<uintptr_t, Entry> Handles;

struct Array
{
    std::string type;
    uint32_t size;
};
typedef std::map<const void*, Array> Arrays;

enum
{
    TAKEN_NOTHING,
    TAKEN_NESTED, // a call inside another one that already covers it
    TAKEN_LANE,   // the card's lane, then the gate shared
    TAKEN_ALONE   // the gate alone
};

const std::chrono::milliseconds FORK_WAIT(60000);   // longest a fork() waits for the SDK calls in progress
const uintptr_t HANDLE_TAG = 0x4d46540000000000ULL; // non-canonical: no address equals a handle

// Never destroyed: exit() must not destroy what a running call or a waiter uses.
Gate* const g_gate = new Gate;
std::map<std::string, MftSdkLane>* const g_lanes = new std::map<std::string, MftSdkLane>; // changed only alone
Handles* const g_handles = new Handles;
Arrays* const g_arrays = new Arrays;
std::mutex g_handlesMutex; // guards g_handles, g_lastId and g_arrays: a device call looks its handle up before it waits
uintptr_t g_lastId = 0;
std::mutex g_startMutex;

struct Context // this thread's public calls (trivial type: no TLS destructor)
{
    unsigned depth;
    bool alone;
    MftSdkLane* lane;
};
thread_local Context t_call;
thread_local char t_fork = 0;           // 1: this thread's fork() holds the drained gate; 2: its drain timed out;
                                        // 3: it holds nothing (a fork() inside a call or in an unusable process)
thread_local int t_forkCancel;          // the cancel state this thread's fork() parent or child handler restores
thread_local unsigned t_forkNested = 0; // fork()s from this thread's fork handlers while t_fork is set
bool g_unusable = false;                // set only in a child forked inside a call, inside another fork() or after
                                        // a timed-out drain

// The handle table's lock, unless this thread's fork() holds it: its fork handlers may call the SDK.
std::unique_lock<std::mutex> lockHandles()
{
    return t_fork == 1 ? std::unique_lock<std::mutex>() : std::unique_lock<std::mutex>(g_handlesMutex);
}

MftSdk* find(MstDevice handle, MftSdkLane** lane)
{
    const std::unique_lock<std::mutex> guard = lockHandles();
    const Handles::const_iterator it = g_handles->find(reinterpret_cast<uintptr_t>(handle));
    if (it == g_handles->end())
    {
        return nullptr;
    }
    *lane = it->second.lane;
    return it->second.device;
}

void forkPrepare()
{
    if (t_fork)
    {
        ++t_forkNested; // the outer fork() keeps what it holds
        return;
    }
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &t_forkCancel); // a cancel acts after the SDK's fork handlers
    t_fork = t_call.depth || g_unusable ? 3 : g_gate->drainFor(FORK_WAIT) ? 1 : 2;
    if (t_fork == 1)
    {
        g_handlesMutex.lock(); // the child must not copy it while another thread looks a handle up
    }
}

void forkParent()
{
    if (t_forkNested)
    {
        --t_forkNested;
        return;
    }
    if (t_fork == 1)
    {
        g_handlesMutex.unlock();
        g_gate->unlock(true);
    }
    t_fork = 0;
    pthread_setcancelstate(t_forkCancel, &t_forkCancel);
}

void forkChild() // never unlock or notify what another thread held: it and its waiters do not exist here
{
    if (t_forkNested)
    {
        --t_forkNested;
        g_unusable = true;
        return;
    }
    if (t_fork == 1)
    {
        new (g_gate) Gate();
        g_handlesMutex.unlock(); // this thread's, from forkPrepare
        for (std::map<std::string, MftSdkLane>::iterator it = g_lanes->begin(); it != g_lanes->end(); ++it)
        {
            new (&it->second) MftSdkLane();
        }
    }
    else
    {
        g_unusable = true; // a call was running at the fork: what it changed may be half done
    }
    t_fork = 0;
    pthread_setcancelstate(t_forkCancel, &t_forkCancel);
}

#ifdef __GLIBC__ // what libc_nonshared.a's pthread_atfork does; aarch64 glibc exports no pthread_atfork
const int g_atfork = __register_atfork(forkPrepare, forkParent, forkChild, __dso_handle);
#else
const int g_atfork = pthread_atfork(forkPrepare, forkParent, forkChild);
#endif
} // namespace

// In a child forked inside a call or inside another fork(), and in this thread's fork handlers while its fork() holds
// nothing (a timed-out drain, a fork() inside a call) or is nested in another, the SDK's state may be half changed:
// calls fail without touching it.
MstStatus MftSdkCall::usable()
{
    return g_unusable || t_fork >= 2 || t_forkNested ? MST_ERROR_UNKNOWN : MST_SUCCESS;
}

MftSdkCall::MftSdkCall() : _device(nullptr), _status(usable()), _lane(nullptr), _taken(TAKEN_NOTHING)
{
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &_cancelState); // a cancelled waiter would leave its ticket behind
    if (_status == MST_SUCCESS)
    {
        enter(true, nullptr);
    }
}

MftSdkCall::MftSdkCall(MstDevice handle) : _device(nullptr), _status(usable()), _lane(nullptr), _taken(TAKEN_NOTHING)
{
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &_cancelState);
    MftSdkLane* lane = nullptr;
    if (_status == MST_SUCCESS && find(handle, &lane) && enter(lane == nullptr, lane))
    {
        _device = find(handle, &lane); // null if it was closed while this call waited
    }
    if (_status == MST_SUCCESS && !_device)
    {
        _status = MST_ERROR_INVALID_ARGUMENT;
    }
}

// A call inside another one passes through when the outer call covers it; one that could deadlock is refused.
bool MftSdkCall::enter(bool alone, MftSdkLane* lane)
{
    Context& call = t_call;
    if (call.depth || t_fork == 1) // t_fork 1: an earlier fork handler of this thread, which holds the gate alone
    {
        if (!call.alone && t_fork != 1 && (alone || lane != call.lane))
        {
            _status = MST_ERROR_NOT_SUPPORTED;
            return false;
        }
        _taken = TAKEN_NESTED;
    }
    else
    {
        if (lane)
        {
            lane->lock(); // the lane before the gate: a card's waiting calls hold no place in the queue
        }
        g_gate->lock(alone);
        _taken = alone ? TAKEN_ALONE : TAKEN_LANE;
        _lane = lane;
        call.alone = alone;
        call.lane = lane;
    }
    ++call.depth;
    return true;
}

MftSdkCall::~MftSdkCall()
{
    if (_taken != TAKEN_NOTHING)
    {
        --t_call.depth;
    }
    if (_taken > TAKEN_NESTED && !g_unusable)
    {
        g_gate->unlock(_taken == TAKEN_ALONE);
        if (_lane)
        {
            _lane->unlock();
        }
    }
    pthread_setcancelstate(_cancelState, &_cancelState);
}

MstDevice MftSdkCall::publish(std::unique_ptr<MftSdk> device)
{
    const std::string slot = device->pciSlot();
    MftSdkLane* lane = slot.empty() ? nullptr : &(*g_lanes)[slot]; // lanes are never erased
    const std::unique_lock<std::mutex> guard = lockHandles();
    const uintptr_t id = HANDLE_TAG | ++g_lastId;
    (*g_handles)[id] = Entry{device.get(), lane}; // a throw here leaves the device owned by the unique_ptr
    device.release();
    return reinterpret_cast<MstDevice>(id);
}

MftSdk* MftSdkCall::unpublish(MstDevice handle)
{
    const std::unique_lock<std::mutex> guard = lockHandles();
    const Handles::iterator it = g_handles->find(reinterpret_cast<uintptr_t>(handle));
    if (it == g_handles->end())
    {
        return nullptr;
    }
    MftSdk* device = it->second.device;
    g_handles->erase(it);
    return device;
}

std::mutex& MftSdkCall::startMutex()
{
    return g_startMutex;
}

void MftSdkCall::addArray(const void* array, const char* type, uint32_t size)
{
    const std::unique_lock<std::mutex> guard = lockHandles();
    g_arrays->insert(std::make_pair(array, Array{type, size}));
}

bool MftSdkCall::hasArray(const void* array, const char* type, uint32_t size, std::unique_lock<std::mutex>* hold)
{
    std::unique_lock<std::mutex> guard = lockHandles();
    if (hold)
    {
        *hold = std::move(guard); // the caller keeps the registry locked
    }
    const Arrays::const_iterator it = g_arrays->find(array);
    return it != g_arrays->end() && it->second.type == type && size <= it->second.size;
}

bool MftSdkCall::removeArray(const void* array, const char* type, uint32_t size)
{
    const std::unique_lock<std::mutex> guard = lockHandles();
    const Arrays::iterator it = g_arrays->find(array);
    if (it == g_arrays->end() || it->second.type != type || size > it->second.size)
    {
        return false;
    }
    g_arrays->erase(it);
    return true;
}
