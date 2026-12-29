/*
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
#include <common/compatibility.h>
#include <chrono>
#include <string>
#include <vector>

using namespace std;

// A register read prepared at load time, so the hot loop only sends the request
struct HftRegisterRequest
{
    string name;
    // Holds the inputs and mlxlink's default port fields, in wire order
    vector<u_int32_t> data;

    bool operator==(const HftRegisterRequest& other) const { return name == other.name && data == other.data; }
};

// One register read: its buffer, and whether it was read successfully
struct HftRegisterSample
{
    vector<u_int32_t> data;
    bool valid = false;
};

// One slot of the cyclic buffer
struct HftSlot
{
    chrono::system_clock::time_point timestamp;
    // The bitmask of triggers that fired in this sample
    u_int64_t triggerMask = 0;
    // One read per register, in register index order, each sized to its register up front
    vector<HftRegisterSample> regs;
};
