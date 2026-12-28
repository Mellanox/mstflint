/*
 * Copyright (c) 2025 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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
 */

#ifndef _MTCR_COMMON_H_
#define _MTCR_COMMON_H_

#include <mtcr.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

void swap_pci_address_space(mfile* mf);
int is_bluefield4_pci_device(u_int16_t pci_device_id);

// Implemented per OS: one VSC gateway access in space, under the VSC semaphore.
int mtcr_pciconf_send_pci_cmd_int(mfile* mf,
                                  int space,
                                  unsigned int offset,
                                  u_int32_t* data,
                                  int rw,
                                  u_int8_t* syndrome_code);
// Logs a syndrome the gateway set on the access to offset, with the raw CTRL value it came from.
void pciconf_log_syndrome(mfile* mf, unsigned int offset, u_int32_t ctrl, u_int8_t syndrome_code);
// Implemented per OS: accesses length bytes in mf->address_space under one VSC semaphore hold.
// Stops at the first dword the space rejects and sets out_of_range.
// Returns the bytes done, or -1 if the access could not start.
int block_op_pciconf(mfile* mf, unsigned int offset, u_int32_t* data, int length, int rw, int* out_of_range);
// One dword in whichever of the CORE and PCI spaces accepts offset. Returns 4, or -1.
// If neither space accepts it, sets errno to EFAULT and keeps the space the access started in.
int pciconf_rw4_any_space(mfile* mf, unsigned int offset, u_int32_t* data, int rw);
// A block that may cross between the CORE and PCI spaces. On a rejected dword, switches space and continues from it.
// A dword neither space accepts ends the block with errno EFAULT, back in the space the block started in.
// Returns the bytes done, or -1 if the access could not start.
int block_op_pciconf_any_space(mfile* mf, unsigned int offset, u_int32_t* data, int length, int rw);

void mtcr_clear_last_err(void);
void mtcr_set_last_err(const char* fmt, ...);
/* Sets a generic reason from errno, for a failed open that did not record a more specific one. */
void mtcr_set_open_failed_err(const char* name);

/* Logs an open failure and keeps it as the reason returned by mtcr_get_last_err().
 * errno is preserved so both expansions of the arguments, and the caller, see the original failure. */
#define MTCR_LOG_AND_SET_ERROR(...)     \
    do                                  \
    {                                   \
        int mtcr_saved_errno_ = errno;  \
        mtcr_set_last_err(__VA_ARGS__); \
        errno = mtcr_saved_errno_;      \
        MTCR_LOG_ERROR(__VA_ARGS__);    \
        errno = mtcr_saved_errno_;      \
    } while (0)

#endif
