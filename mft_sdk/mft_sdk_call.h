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

#include <exception>
#include <new>

#include "mft_sdk/mft_sdk_errors.h"

class MftSdk;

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
    MftSdk* device = reinterpret_cast<MftSdk*>(handle);
    try
    {
        return device ? fn(*device) : MST_ERROR_INVALID_ARGUMENT;
    }
    catch (...)
    {
        return mftSdkCaught(unexpected, device);
    }
}
