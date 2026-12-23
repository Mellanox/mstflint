/*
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
 */

#ifndef MTCR_INT_DEFS
#define MTCR_INT_DEFS

#include "mtcr_com_defs.h"

/*
 * mtcr logging - thin, printf-style wrappers over the central NVIDIA Tools
 * logger C API on the MTCR layer. What is emitted is controlled by the logger
 * configuration (/var/lib/mstflint/mstflintlogger.json), so these cost a null
 * check and an integer compare until someone turns the mtcr layer on.
 *
 * These only bind the MTCR layer to the shared MFT_LOG_C_*F macros; every layer
 * uses the same shared macros with its own MFT_LAYER_* constant, so no per-layer
 * implementation is needed. They live in this internal header rather than in
 * mtcr_com_defs.h because the latter is installed as a public header
 * ($(includedir)/mstflint) and must not drag the logger headers into the
 * external API. Translation units that use these must include
 * "nvtoolslogger/nvtoolslogger_c.h".
 *
 * Pass a single self-contained message per call, without a trailing newline.
 */
#define MTCR_LOG_DEBUG(...) MFT_LOG_C_DEBUGF(MFT_LAYER_MTCR, __VA_ARGS__)
#define MTCR_LOG_INFO(...) MFT_LOG_C_INFOF(MFT_LAYER_MTCR, __VA_ARGS__)
#define MTCR_LOG_WARNING(...) MFT_LOG_C_WARNINGF(MFT_LAYER_MTCR, __VA_ARGS__)
#define MTCR_LOG_ERROR(...) MFT_LOG_C_ERRORF(MFT_LAYER_MTCR, __VA_ARGS__)
#define MTCR_LOG_FATAL(...) MFT_LOG_C_FATALF(MFT_LAYER_MTCR, __VA_ARGS__)

typedef int (*f_mread4)(mfile* mf, unsigned int offset, u_int32_t* value);
typedef int (*f_mwrite4)(mfile* mf, unsigned int offset, u_int32_t value);
typedef int (*f_mread4_block)(mfile* mf, unsigned int offset, void* data, int byte_len);
typedef int (*f_mwrite4_block)(mfile* mf, unsigned int offset, void* data, int byte_len);
typedef int (*f_maccess_reg)(mfile* mf, u_int8_t* data);
typedef int (*f_mclose)(mfile* mf);

typedef struct ul_ctx
{
    int fdlock;
    f_mread4 mread4;
    f_mwrite4 mwrite4;
    f_mread4_block mread4_block;
    f_mwrite4_block mwrite4_block;
    f_maccess_reg maccess_reg;
    f_mclose mclose;
    int wo_addr; /* Is write Only Addr GW */
    /******** RESERVED FIELDS FOR SWITCHING METHOD IF NEEDED ******/
    int res_access_type;
    int res_fdlock;
    f_mread4 res_mread4;
    f_mwrite4 res_mwrite4;
    f_mread4_block res_mread4_block;
    f_mwrite4_block res_mwrite4_block;
    /*************************************************************/
    int via_driver;
    /* Remote (MST HTTP) devices only: mtcr_remote_ctx*, owned by mtcr_remote.c
     * and released by mtcr_remote_mclose(). Kept here rather than in mfile so
     * the installed mtcr_mf.h layout is unchanged. Declared unconditionally so
     * the struct layout does not depend on ENABLE_MTCR_REMOTE. */
    void* remote_ctx;
    /* PRM access over fwctl (mf->fwctl_fd), kept here so the installed mtcr_mf.h layout is unchanged */
    int access_mode;             /* access_mode in mstflint.conf, read when a local PCI device is opened */
    unsigned int fwctl_dbdf[4];  /* PCI function of fwctl_fd, to reopen it after a driver reload */
    int fwctl_fw_update;         /* MCC was set over fwctl, or a burn moved here: MCC, MCDA and MCDD stay on fwctl */
    /* MSEM, the flash semaphore over fwctl: id FW allocated to this mfile, whether this mfile holds it, and whether
     * FW lacks it (ConnectX-5 and older, VF) so the VSEC semaphore is used */
    u_int32_t msem_id;
    int msem_flash_held;
    int msem_unsupported;
    /* Set by maccess_reg_target() for the duration of one register access. */
    icmd_target_t icmd_target;
} ul_ctx_t;

/* Needs mtcr_mf.h for the mfile fields. */
#define ICMD_TARGET_IS_PCI(mf) ((mf)->ul_ctx && (((ul_ctx_t*)(mf)->ul_ctx)->icmd_target == ICMD_TARGET_PCI))

/* The PRM and VSEC access paths that access_mode in mstflint.conf allows, kept in access_mode: AUTO_FALLBACK,
 * or the OR of the paths its list names. */
typedef enum fwctl_access_mode_t
{
    FWCTL_ACCESS_AUTO_FALLBACK = 0x0,
    FWCTL_ACCESS_FWCTL_ONLY = 0x1,
    FWCTL_ACCESS_VSEC_ECAM_ONLY = 0x2,
    FWCTL_ACCESS_VSEC_LEGACY_ONLY = 0x4,
} fwctl_access_mode;

#define FWCTL_ACCESS_VSEC_PATHS (FWCTL_ACCESS_VSEC_ECAM_ONLY | FWCTL_ACCESS_VSEC_LEGACY_ONLY)

/* PRM registers may go over fwctl when the list names FWCTL_ONLY, and in AUTO_FALLBACK on a device that supports it. */
static inline int access_mode_allows_fwctl(int mode)
{
    return mode == FWCTL_ACCESS_AUTO_FALLBACK || (mode & FWCTL_ACCESS_FWCTL_ONLY);
}

/* PRM registers may go over VSEC, so fwctl failing on one is not final. */
static inline int access_mode_allows_prm_vsec(int mode)
{
    return mode == FWCTL_ACCESS_AUTO_FALLBACK || (mode & FWCTL_ACCESS_VSEC_PATHS);
}

/* CR space needs VSEC in every mode, so a list that names no VSEC path leaves it both. */
static inline int access_mode_allows_ecam(int mode)
{
    return !(mode & FWCTL_ACCESS_VSEC_PATHS) || (mode & FWCTL_ACCESS_VSEC_ECAM_ONLY);
}

static inline int access_mode_allows_legacy_vsec(int mode)
{
    return !(mode & FWCTL_ACCESS_VSEC_PATHS) || (mode & FWCTL_ACCESS_VSEC_LEGACY_ONLY);
}

/* Read once by the device open, which then chooses fwctl or legacy access from it. */
int get_fwctl_access_mode(void);
const char* fwctl_access_mode_name(int mode);
/* Returns -1 when the access mode allows VSEC through ECAM only and the local PCI device has no ECAM access. */
int mtcr_attach_ecam(mfile* mf, const char* name);
#endif
