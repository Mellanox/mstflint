/*
 * Copyright (C) Jan 2013 Mellanox Technologies Ltd. All rights reserved.
 * Copyright (c) 2021 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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

/*
 * mflash_dev_capabillity.h
 *
 *  Created on: Jul 8, 2018
 *      Author: idanme
 */

#ifndef USER_MFLASH_MFLASH_DEV_CAPABILITY_H_
#define USER_MFLASH_MFLASH_DEV_CAPABILITY_H_

#include "mflash_pack_layer.h"
#include "mflash.h"

// When (*status != MFE_OK) return value is undefined
int is_four_byte_address_needed(mflash* mfl, MfError* status);
int is_flash_enable_needed(mflash* mfl, MfError* status);
int is_icmdif_supported(mflash* mfl, MfError* status);
FlashGen get_flash_gen(mflash* mfl);

typedef enum
{
    CACHE_REP_GEN_5_LEGACY,
    CACHE_REP_GEN_5,
    CACHE_REP_GEN_6,
    PAGER_GEN_7_HCA,
    PAGER_GEN_7_SWITCH,
    CACHE_REP_RAVEN,
    CACHE_REP_DYNAMIC,
} cache_rep_or_pager_reg_type_t;

// Devices the lists in mflash do not name; mstflint defines these in mflash_dev_capability_default.c
int mf_dev_flash_gen(dm_dev_id_t dev_id, FlashGen* gen);
int mf_dev_flash_init(mflash* mfl, flash_params_t* flash_params);
int mf_dev_cache_rep_reg_type(dm_dev_id_t dev_id, cache_rep_or_pager_reg_type_t* reg_type);
void mf_dev_seventh_gen_addrs(mflash* mfl);
int mf_dev_boot_cr_space_address(dm_dev_id_t dev_id, u_int32_t* address, int* offset_in_address);
int mf_dev_read_sfdp(mflash* mfl, u_int32_t sfdp_addr, u_int8_t* data, u_int8_t bytes_num);
int mf_dev_macronix_series_code(mflash* mfl, MacronixSeriesCode* series_code);
mfile* mf_dev_open(const char* dev);

#endif /* USER_MFLASH_MFLASH_DEV_CAPABILITY_H_ */
