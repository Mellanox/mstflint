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
 */

#include "mflash_dev_capability.h"
#include "mflash_new_gw.h"
#include "nvtoolslogger/nvtoolslogger_c.h"

int mf_dev_flash_gen(dm_dev_id_t dev_id, FlashGen* gen)
{
    if (dev_id == DeviceSpectrum6)
    {
        *gen = SIX_GEN_FLASH;
        return 1;
    }
    return 0;
}

int mf_dev_flash_init(mflash* mfl, flash_params_t* flash_params)
{
    (void)mfl;
    (void)flash_params;
    return MFE_ERROR;
}

int mf_dev_cache_rep_reg_type(dm_dev_id_t dev_id, cache_rep_or_pager_reg_type_t* reg_type)
{
    (void)dev_id;
    (void)reg_type;
    return 0;
}

void mf_dev_seventh_gen_addrs(mflash* mfl)
{
    (void)mfl;
}

int mf_dev_boot_cr_space_address(dm_dev_id_t dev_id, u_int32_t* address, int* offset_in_address)
{
    switch (dev_id)
    {
        case DeviceSpectrum4:
        case DeviceSpectrum5:
        case DeviceSpectrum6:
        case DeviceSpectrum6IB:
            *address = 0xf1800;
            *offset_in_address = 0;
            return 1;

        default:
            return 0;
    }
}

int mf_dev_read_sfdp(mflash* mfl, u_int32_t sfdp_addr, u_int8_t* data, u_int8_t bytes_num)
{
    return new_gw_spi_read_sfdp(mfl, sfdp_addr, data, bytes_num);
}

int mf_dev_macronix_series_code(mflash* mfl, MacronixSeriesCode* series_code)
{
    (void)mfl;
    (void)series_code;
    return 0;
}

mfile* mf_dev_open(const char* dev)
{
    mfile* mf = mopen(dev);

    if (!mf)
    {
        MFLASH_LOG_ERROR("Failed to open device %s for flash access", dev);
    }
    return mf;
}
