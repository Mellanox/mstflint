/*
 *
 * Copyright (c) 2013-2021 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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
 *  mtcr_ul.c - Mellanox Hardware Access implementation
 *
 */

#include <mtcr_ul_com.h>
#include <mtcr_remote.h>
#include <mtcr_ib.h>
#include "mtcr_common.h"
#include "mtcr_int_defs.h"
#include "nvtoolslogger/nvtoolslogger_c.h"
#include <errno.h>
#include <common/tools_utils.h>
#include <stdlib.h>
#include <string.h>

int mread4(mfile* mf, unsigned int offset, u_int32_t* value)
{
    return mread4_ul(mf, offset, value);
}

int mwrite4(mfile* mf, unsigned int offset, u_int32_t value)
{
    return mwrite4_ul(mf, offset, value);
}

int mread4_block(mfile* mf, unsigned int offset, u_int32_t* data, int byte_len)
{
    return mread4_block_ul(mf, offset, data, byte_len);
}

int mwrite4_block(mfile* mf, unsigned int offset, u_int32_t* data, int byte_len)
{
    return mwrite4_block_ul(mf, offset, data, byte_len);
}

int msw_reset(mfile* mf)
{
#ifndef NO_INBAND
    switch (mf->tp) {
    case MST_IB:
        return mib_swreset(mf);

    default:
        errno = EPERM;
        return -1;
    }
#else
    (void)mf;
    return -1;
#endif
}

int mhca_reset(mfile* mf)
{
    (void)mf;
    errno = ENOTSUP;
    return -1;
}

int mdevices(char* buf, int len, int mask)
{
    return mdevices_ul(buf, len, mask);
}

dev_info* mdevices_info(int mask, int* len)
{
    int counter, new_length = 0;

    dev_info* dev_info_all = mdevices_info_ul(mask, len);
    if (!dev_info_all || !*len)
    {
        return dev_info_all;
    }

    dev_info* dev_info_new = (dev_info*)malloc(sizeof(dev_info) * *len);
    if (!dev_info_new)
    {
        mdevices_info_destroy(dev_info_all, *len);
        *len = 0;
        errno = ENOMEM;
        return NULL;
    }

    // Remove devices without VSEC supported.
    for (counter = 0; counter < *len; counter++)
    {
        mfile* mf = mopen(dev_info_all[counter].dev_name);
        if (!mf)
        {
            int dev_count = *len;
            *len = 0;
            free(dev_info_new);
            mdevices_info_destroy(dev_info_all, dev_count);
            return NULL;
        }
        if (is_pcie_switch_device(mf) && !mf->functional_vsec_supp)
        {
            mclose(mf);
            continue;
        }

        memcpy(&dev_info_new[new_length], &dev_info_all[counter], sizeof(dev_info));
        new_length++;
        mclose(mf);
    }

    for (counter = 0; counter < new_length; counter++)
    {
        memcpy(&dev_info_all[counter], &dev_info_new[counter], sizeof(dev_info));
    }

    *len = new_length;

    free(dev_info_new);
    return dev_info_all;

}

dev_info* mdevices_info_v(int mask, int* len, int verbosity)
{
    return mdevices_info_v_ul(mask, len, verbosity);
}

void mdevices_info_destroy(dev_info* dev_info, int len)
{
    int i, j;

    if (dev_info) {
        for (i = 0; i < len; i++) {
            if ((dev_info[i].type == MDEVS_TAVOR_CR) && dev_info[i].pci.ib_devs) {
                for (j = 0; dev_info[i].pci.ib_devs[j]; j++) {
                    if (dev_info[i].pci.ib_devs[j]) {
                        free(dev_info[i].pci.ib_devs[j]);
                    }
                }
                free(dev_info[i].pci.ib_devs);
            }
            if ((dev_info[i].type == MDEVS_TAVOR_CR) && dev_info[i].pci.net_devs) {
                for (j = 0; dev_info[i].pci.net_devs[j]; j++) {
                    if (dev_info[i].pci.net_devs[j]) {
                        free(dev_info[i].pci.net_devs[j]);
                    }
                }
                free(dev_info[i].pci.net_devs);
            }
        }
        free(dev_info);
    }
}

#if defined(__linux__) && !defined(__VMKERNEL_UW_NATIVE__)
// This library has no ECAM access, so a mode that allows VSEC through ECAM only rejects every local PCI device.
int mtcr_attach_ecam(mfile* mf, const char* name)
{
    ul_ctx_t* ctx = mf->ul_ctx;

    if (ctx && !access_mode_allows_legacy_vsec(ctx->access_mode) && (mf->tp == MST_PCICONF || mf->tp == MST_PCI))
    {
        MTCR_LOG_AND_SET_ERROR("Cannot open %s: libmtcr_ul has no ECAM access and mstflint.conf sets access_mode=%s",
                               name, fwctl_access_mode_name(ctx->access_mode));
        return -1;
    }
    return 0;
}
#endif

mfile* mopen(const char* name)
{
    return mopen_ul(name);
}

mfile* mopend(const char* name, DType dtype)
{
    if (dtype != MST_TAVOR) {
        mtcr_clear_last_err();
        MTCR_LOG_AND_SET_ERROR("Cannot open %s: device type %d is not supported in user-level mode", name, dtype);
        return NULL;
    }
    return mopen(name);
}

int mclose(mfile* mf)
{
    return mclose_ul(mf);
}

mfile* mopen_adv(const char* name, MType mtype)
{
    mfile* mf = mopend(name, MST_TAVOR);

    if (mf) {
        if (mf->tp & mtype) {
            return mf;
        } else {
            MTCR_LOG_AND_SET_ERROR("Device %s has access type 0x%x, not one of the requested types 0x%x", name, mf->tp,
                                   mtype);
            mclose(mf);
            errno = EPERM;
            return NULL;
        }
    }
    return mf;
}

mfile* mopen_fw_ctx(void* fw_cmd_context, void* fw_cmd_func, void* extra_data)
{
    /* not implemented */
    TOOLS_UNUSED(fw_cmd_context);
    TOOLS_UNUSED(fw_cmd_func);
    TOOLS_UNUSED(extra_data);
    return NULL;
}

void get_pci_dev_rdma(mfile* mf, char* buf)
{
    if ((mf != NULL) && (mf->dinfo != NULL) && (strlen(mf->dinfo->pci.ib_devs[0]) > 0)) {
        snprintf(buf, 32, "%s", mf->dinfo->pci.ib_devs[0]);
    } else {
        *buf = '\0';
    }
}


int maccess_reg_mad(mfile* mf, u_int8_t* data)
{
    return maccess_reg_mad_ul(mf, data);
}

int mos_reg_access(mfile* mf, int reg_access, void* reg_data, u_int32_t cmd_type)
{
    (void)mf;
    (void)reg_data;   /* compiler warning */
    (void)cmd_type;   /* compiler warning */
    (void)reg_access; /* compiler warning */
    fprintf(stderr, "Warning: libmtcr: mos_reg_access() is not implemented and has no effect.\n");
    return ME_NOT_IMPLEMENTED;
}

int maccess_reg_cmdif(mfile* mf, reg_access_t reg_access, void* reg_data, u_int32_t cmd_type)
{
    (void)mf;
    (void)reg_data;   /* compiler warning */
    (void)cmd_type;   /* compiler warning */
    (void)reg_access; /* compiler warning */
    fprintf(stderr, "Warning: libmtcr: maccess_reg_cmdif() is not implemented and has no effect.\n");
    return ME_NOT_IMPLEMENTED;
}

int mread_buffer(mfile* mf, unsigned int offset, u_int8_t* data, int byte_len)
{
    return mread_buffer_ul(mf, offset, data, byte_len);
}

int mwrite_buffer(mfile* mf, unsigned int offset, u_int8_t* data, int byte_len)
{
    return mwrite_buffer_ul(mf, offset, data, byte_len);
}

int maccess_reg(mfile              * mf,
                u_int16_t            reg_id,
                maccess_reg_method_t reg_method,
                void               * reg_data,
                u_int32_t            reg_size,
                u_int32_t            r_size_reg,
                u_int32_t            w_size_reg,
                int                * reg_status)
{
    return maccess_reg_ul(mf, reg_id, reg_method, reg_data, reg_size, r_size_reg, w_size_reg, reg_status);
}

int maccess_reg_target(mfile              * mf,
                       u_int16_t            reg_id,
                       maccess_reg_method_t reg_method,
                       void               * reg_data,
                       u_int32_t            reg_size,
                       u_int32_t            r_size_reg,
                       u_int32_t            w_size_reg,
                       int                * reg_status,
                       icmd_target_t        target)
{
    return maccess_reg_target_ul(mf, reg_id, reg_method, reg_data, reg_size, r_size_reg, w_size_reg, reg_status,
                                 target);
}

int mget_max_reg_size(mfile* mf, maccess_reg_method_t reg_method)
{
    return mget_max_reg_size_ul(mf, reg_method);
}

int supports_reg_access_gmp(mfile* mf, maccess_reg_method_t reg_method)
{
    return supports_reg_access_gmp_ul(mf, reg_method);
}

int is_gw_access(mfile* mf)
{
    if (mf->tp == MST_BAR0_GW_PCI)
    {
        return 1;
    }
    return mf->functional_vsec_supp;
}

MTCR_API int mget_addr_space(mfile* mf)
{
    return mf->address_space;
}

MTCR_API int mset_addr_space(mfile* mf, int space)
{
    if ((space < 0) || (space >= AS_END)) {
        return -1;
    }
#ifdef ENABLE_MTCR_REMOTE
    if (mf->is_remote) {
        return mtcr_remote_set_addr_space(mf, space);
    }
#endif
    if (VSEC_SUPPORTED_UL(mf) && (mf->vsec_cap_mask & (1 << space_to_cap_offset(space)))) {
        mf->address_space = space;
        /* printf("VSC address space was set successfully to: %d\n", mf->address_space); */
        return 0;
    }
    /* printf("failed to set VSC address space to: %d. mf->address_space = %d\n", space, mf->address_space); */
    return -1;
}

int mget_mdevs_flags(mfile* mf, u_int32_t* devs_flags)
{
    if ((mf == NULL) || (devs_flags == NULL)) {
        errno = EINVAL;
        return 1;
    }

    *devs_flags = mf->flags;
    return 0;
}

int mget_mdevs_type(mfile* mf, u_int32_t* mtype)
{
    if ((mf == NULL) || (mtype == NULL)) {
        errno = EINVAL;
        return 1;
    }

    *mtype = mf->tp;
    return 0;
}

int mclear_pci_semaphore(const char* name)
{
    return mclear_pci_semaphore_ul(name);
}

int mvpd_read4(mfile* mf, unsigned int offset, u_int8_t value[4])
{
    return mvpd_read4_ul(mf, offset, value);
}

int mvpd_write4(mfile* mf, unsigned int offset, u_int8_t value[4])
{
    (void)mf;
    (void)offset;
    (void)value;
    return ME_UNSUPPORTED_OPERATION;
}