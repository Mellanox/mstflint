/*
 * SPDX-FileCopyrightText: NVIDIA CORPORATION & AFFILIATES
 * Copyright (c) 2013-2026 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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

/*
 * Thread safety: SDK functions can be called from any thread. Calls on one card (all PCI functions of one local slot)
 * run one at a time, and calls on different cards run in parallel. Opening, discovering and releasing devices, freeing
 * an HCA capability map, and calls on any other kind of device (remote, FWCTL, VFIO, ...), run alone. Calls start in
 * arrival order, but a call that waits for its busy card lets later calls on other cards, and later calls that run
 * alone, go first. A pthread_cancel takes effect after the SDK call returns. fork() waits for the SDK calls in
 * progress, so the child can use the handles it inherited; if they do not finish within 60 seconds, or fork() is called
 * from inside an SDK call or from a fork() handler registered before loading the SDK, every SDK call in the child fails
 * with MST_ERROR_UNKNOWN. Limits:
 * - Threads that share a handle share its last error and syndrome.
 * - Temperature reads, and the first register, HCA or telemetry call of each handle (device open and ADB parse), run
 *   one at a time across cards.
 * - A call that never returns stops every later SDK call: at once if it runs alone, otherwise at the next call that
 *   runs alone. A remote device on a legacy TCP mst server has no reply timeout.
 * - The SDK does not order the calls of different processes. Use an inherited handle in the parent or in the child,
 *   not both: they share its open file and, for a remote device, its connection.
 * - Do not call the SDK, or fork(), from a signal handler.
 * - If your threads hold a lock of yours across SDK calls, register the fork() prepare handler that takes it after
 *   loading the SDK, or fork() can deadlock.
 * - An SDK call that forks or loads a library while another thread forks can make that fork() wait the full 60
 *   seconds. Libraries the SDK loads (NVML, for example) stay loaded until the process exits.
 */

#include <mft_sdk/mft_sdk_types.h>
#include <mft_sdk/mft_sdk_errors.h>
#include <mft_sdk/mft_sdk_query.h>
#include <mft_sdk/mft_sdk_discovery.h>
#include <mft_sdk/mft_sdk_reg_access.h>
#include <mft_sdk/mft_sdk_telemetry.h>
#include <mft_sdk/mft_sdk_amber.h>
#include <mft_sdk/mft_sdk_hca_caps.h>
#include <mft_sdk/mft_sdk_cr_space_access.h>
#include <mft_sdk/mft_sdk_i2c_access.h>
#include <mft_sdk/mft_sdk_icmd.h>
#include <mft_sdk/mft_sdk_temperature.h>
#include <mft_sdk/mft_sdk_resource_dump.h>
