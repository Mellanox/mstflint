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

#include <cstdint>
#include <map>
#include <mutex>
#include <string>
#include <unordered_map>

#include "mft_sdk/mft_sdk_class.hpp"

namespace
{
typedef std::unordered_map<uintptr_t, MftSdk*> Handles;
struct Array
{
    std::string type;
    uint32_t size;
};
typedef std::map<const void*, Array> Arrays;
std::mutex g_handlesMutex;              // guards g_handles, g_lastId and g_arrays
Handles* const g_handles = new Handles; // never destroyed: exit() must not free it under a running call
Arrays* const g_arrays = new Arrays;
uintptr_t g_lastId = 0;
const uintptr_t HANDLE_TAG = 0x4d46540000000000ULL; // non-canonical: no address equals a handle
} // namespace

MftSdkCall::MftSdkCall(MstDevice handle) : _device(nullptr), _status(MST_ERROR_INVALID_ARGUMENT)
{
    std::lock_guard<std::mutex> guard(g_handlesMutex);
    const Handles::const_iterator it = g_handles->find(reinterpret_cast<uintptr_t>(handle));
    if (it != g_handles->end())
    {
        _device = it->second;
        _status = MST_SUCCESS;
    }
}

MstDevice MftSdkCall::publish(std::unique_ptr<MftSdk> device)
{
    std::lock_guard<std::mutex> guard(g_handlesMutex);
    const uintptr_t id = HANDLE_TAG | ++g_lastId;
    (*g_handles)[id] = device.get(); // a throw here leaves the device owned by the unique_ptr
    device.release();
    return reinterpret_cast<MstDevice>(id);
}

MftSdk* MftSdkCall::unpublish(MstDevice handle)
{
    std::lock_guard<std::mutex> guard(g_handlesMutex);
    const Handles::iterator it = g_handles->find(reinterpret_cast<uintptr_t>(handle));
    if (it == g_handles->end())
    {
        return nullptr;
    }
    MftSdk* device = it->second;
    g_handles->erase(it);
    return device;
}

void MftSdkCall::addArray(const void* array, const char* type, uint32_t size)
{
    std::lock_guard<std::mutex> guard(g_handlesMutex);
    g_arrays->insert(std::make_pair(array, Array{type, size}));
}

bool MftSdkCall::hasArray(const void* array, const char* type, uint32_t size, std::unique_lock<std::mutex>* hold)
{
    std::unique_lock<std::mutex> guard(g_handlesMutex);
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
    std::lock_guard<std::mutex> guard(g_handlesMutex);
    const Arrays::iterator it = g_arrays->find(array);
    if (it == g_arrays->end() || it->second.type != type || size > it->second.size)
    {
        return false;
    }
    g_arrays->erase(it);
    return true;
}
