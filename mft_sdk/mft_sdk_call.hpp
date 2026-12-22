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

#pragma once

#include <cstdint>
#include <exception>
#include <memory>
#include <mutex>
#include <new>

#include "mft_sdk/mft_sdk_errors.h"

class MftSdk;
struct MftSdkSlot;

// The scope of one public call on a handle. Calls on one handle run one at a time, in arrival order, and calls on
// different handles run in parallel. A handle is an id that is never reused and never dereferenced: a NULL, garbage or
// closed handle finds no device, and a call that waited while its handle was released finds none either. Defined in
// mft_sdk_call.cpp.
class MftSdkCall
{
public:
    explicit MftSdkCall(MstDevice handle); // device() is null for an unknown handle
    ~MftSdkCall();
    MftSdk* device() const { return _device; }
    MstStatus status() const { return _status; }              // not MST_SUCCESS: return it, touch nothing
    static MstDevice publish(std::unique_ptr<MftSdk> device); // a new handle, never reused
    // Whether a public call may start on this thread; its status otherwise. MST_ERROR_UNKNOWN in a child forked inside
    // an SDK call, setup or fork handler: the SDK's state may be half changed there, so every call fails without
    // touching it. MST_ERROR_NOT_SUPPORTED inside this thread's fork() or an MftSdkSetup scope, where it holds the
    // SDK's locks.
    static MstStatus usable();
    // Waits for the handle's calls in progress, then closes its device. MST_ERROR_INVALID_ARGUMENT for an unknown
    // handle.
    static MstStatus release(MstDevice handle);
    // The arrays of the caller's maps that the SDK allocated and has not freed, each with the type it was built for (an
    // HCA capability array its capability type, a PRM fields array its register name) and its size. A map call takes no
    // other array, nor a map that counts more entries than its array has. hasArray can move its lock into hold:
    // removeArray waits until hold is released.
    static void addArray(const void* array, const char* type, uint32_t size); // may throw std::bad_alloc
    static bool
      hasArray(const void* array, const char* type, uint32_t size, std::unique_lock<std::mutex>* hold = nullptr);
    static bool removeArray(const void* array, const char* type, uint32_t size);

private:
    MftSdkCall(const MftSdkCall&);
    MftSdkCall& operator=(const MftSdkCall&);
    std::shared_ptr<MftSdkSlot> _slot; // set while this call holds the handle's lane
    MftSdk* _device;
    MstStatus _status;
    bool _nested; // inside a call on the same handle: holds nothing of its own
    int _cancelState;
};

// The scope in which devices open, close or are listed, in which a backend starts (mopen + ADB parse), and in which the
// temperature is read: mtcr and the thermal library keep process-wide state for those, such as the forced I2C address,
// the GPU BAR size, the VFIO device registry and the thermal error text, and a backend start opens its device again.
// One scope at a time, in arrival order; a pthread_cancel acts after it ends. Taken inside a device call, never the
// other way around. Defined in mft_sdk_call.cpp.
class MftSdkSetup
{
public:
    MftSdkSetup();
    ~MftSdkSetup();

private:
    MftSdkSetup(const MftSdkSetup&);
    MftSdkSetup& operator=(const MftSdkSetup&);
    int _cancelState;
};

// Stores a status and its text as the device's last error, or the init error when there is no device, and returns
// the status. Defined in mft_sdk_errors.cpp.
MstStatus mftSdkRecord(MstStatus status, const char* what, MftSdk* device);

// The status for the exception being handled (call only from a catch handler: no C++ exception may leave a C entry
// point); mftSdkRecord keeps what was thrown.
static inline MstStatus mftSdkCaught(MstStatus unexpected, MftSdk* device = nullptr)
{
    try
    {
        throw;
    }
    catch (const std::bad_alloc& e)
    {
        return mftSdkRecord(MST_ERROR_FAILED_TO_ALLOCATE_MEMORY, e.what(), device);
    }
    catch (const std::exception& e)
    {
        return mftSdkRecord(unexpected, e.what(), device);
    }
    catch (...)
    {
        return mftSdkRecord(unexpected, "unknown exception", device);
    }
}

// A device entry point: fn(MftSdk&) returns its status, and any exception becomes a status.
template<typename Fn>
MstStatus mftSdkDeviceCall(MstDevice handle, MstStatus unexpected, Fn fn)
{
    MftSdkCall call(handle);
    try
    {
        return call.device() ? fn(*call.device()) : call.status();
    }
    catch (...)
    {
        return mftSdkCaught(unexpected, call.device());
    }
}
