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

private:
    std::mutex _mutex;
    std::condition_variable _turn;
    unsigned long _next = 0, _serving = 0;
};

struct MftSdkSlot
{
    MftSdkLane lane;
    std::unique_ptr<MftSdk> device; // null once the handle is released; changed only by the lane's holder
};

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
MftSdkLane* const g_setup = new MftSdkLane;

thread_local MftSdkSlot* t_slot = nullptr; // the handle whose lane this thread's call holds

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
    std::shared_ptr<MftSdkSlot> slot = find(handle);
    if (!slot)
    {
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
    slot->lane.lock();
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
        _slot->lane.unlock();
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
    int cancelState = 0;
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &cancelState);
    slot->lane.lock();
    {
        MftSdkSetup setup; // mclose
        slot->device.reset();
    }
    slot->lane.unlock();
    pthread_setcancelstate(cancelState, &cancelState);
    return MST_SUCCESS;
}

MftSdkSetup::MftSdkSetup() : _cancelState(0)
{
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &_cancelState); // a cancelled waiter would leave its ticket behind
    g_setup->lock();
}

MftSdkSetup::~MftSdkSetup()
{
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
