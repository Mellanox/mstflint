/*
 * Copyright (c) 2013-2024 NVIDIA CORPORATION & AFFILIATES. ALL RIGHTS RESERVED.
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
 */

/* use memory mapped /dev/mem for access */
#define CONFIG_ENABLE_MMAP 1
/* mmap /dev/mem for memory access (does not work on sparc) */
#define CONFIG_USE_DEV_MEM 1
/* use pci configuration cycles for access */
#define CONFIG_ENABLE_PCICONF 1

#ifndef _XOPEN_SOURCE
#if CONFIG_ENABLE_PCICONF && CONFIG_ENABLE_MMAP
/* For strerror_r */
#define _XOPEN_SOURCE 600
#elif CONFIG_ENABLE_PCICONF
#define _XOPEN_SOURCE 500
#endif
#endif

#if CONFIG_ENABLE_MMAP
#define _FILE_OFFSET_BITS 64
#endif

#define MTCR_MAP_SIZE 0x4000000
#define GPU_NETIR_CR_SPACE_OFFSET 0x3000000

#ifdef ENABLE_MST_DEV_I2C
#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#define MAX_CHUNK_SIZE 32
#endif

#ifndef MAX_TRANS_SIZE
#define MAX_TRANS_SIZE 64
#endif

#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <limits.h>

#include <unistd.h>
#include <malloc.h>
#include <netinet/in.h>
#include <endian.h>
#include <byteswap.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <libgen.h>
#include <ctype.h>
#include <strings.h>
#include <sys/file.h>
#include <linux/types.h>

#if CONFIG_ENABLE_MMAP
#include <sys/mman.h>
#ifdef HAVE_SYS_PCI_H
#include <sys/pci.h>
#else
#include <linux/pci.h>
#endif
#include <sys/ioctl.h>
#endif

#include "common/bit_slice.h"
#include "common/tools_time.h"
#include "reg_access/reg_ids.h"
#include "common/tools_endianness.h"
#include "tools_utils.h"
#include "mtcr_ul_com.h"
#include "mtcr_int_defs.h"
#include "nvtoolslogger/nvtoolslogger_c.h"
#include "mtcr_ib.h"
#include "mtcr_gpu.h"
#include "packets_layout.h"
#include "mtcr_icmd_cif.h"
#include "mtcr_com_defs.h"
#include "mtcr_common.h"
#include "mtcr_remote.h"
#include "fwctrl_ioctl.h"
#include "kernel/mst.h"
#include "tools_dev_types.h"
#include "mft_core/device/device_info/device_properties_api.h"
#ifdef ENABLE_VFIO
#include "vfio_driver_access/VFIODriverAccessWrapperC.h"
#endif

#ifdef ENABLE_NVML
#include "nvml_lib/nvml_c_wrapper.h"
#endif

#ifdef CABLES_SUPPORT
#include "mtcr_cables.h"
#endif

#define CX3_SW_ID 4099
#define CX3PRO_SW_ID 4103
#define HW_ID_ADDR 0xf0014

typedef enum
{
    Clear_Vsec_Semaphore = 0x1,
} adv_opt_t;

#define DBDF "%4.4x:%2.2x:%2.2x.%1.1x"
#define DRIVER_CR_NAME "/dev/" DBDF "_mstcr"
#define DRIVER_CONF_NAME "/dev/" DBDF "_mstconf"
#define NET_DEV_PREFIX "net-"
#define FWCTL_ACCESS_MODE_FIELD "access_mode"
#define FWCTL_ACCESS_MODE_AUTO_FALLBACK "AUTO_FALLBACK"
#define FWCTL_ACCESS_MODE_FWCTL_ONLY "FWCTL_ONLY"
#define FWCTL_ACCESS_MODE_VSEC_ECAM_ONLY "VSEC_ECAM_ONLY"
#define FWCTL_ACCESS_MODE_VSEC_LEGACY_ONLY "VSEC_LEGACY_ONLY"
#ifndef MSTFLINT_CONF_FILE
#define MSTFLINT_CONF_FILE "/etc/mstflint/mstflint.conf"
#endif
#define KERNEL_LOCKDOWN_FILE "/sys/kernel/security/lockdown"

/* Forward decl*/
static int get_inband_dev_from_pci(char* inband_dev, char* pci_dev);
int check_force_config(unsigned my_domain, unsigned my_bus, unsigned my_dev, unsigned my_func);
mfile* mopen_ul_int(const char* name, u_int32_t adv_opt);
int init_dev_info_ul(mfile* mf, const char* dev_name, unsigned domain, unsigned bus, unsigned dev, unsigned func);
void free_dev_info_ul(mfile* mf);
/*
 * Lock file section:
 *
 * in order to support concurrency on both MEMORY/CONFIG_CYCLES access methods
 * there is need for a sync mechanism between mtcr_ul using processes
 *
 * solution: each mfile obj shall contain a file descriptor linked to a unique, device determined file
 *           which will be used as a lock for the critical sections in read/write operations.
 *           these lock files will be created per device (dbdf format) AND per interface (memory/configuration cycles).
 */

#define LOCK_FILE_DIR "/tmp/mstflint_lockfiles"
#define LOCK_FILE_FORMAT "/tmp/mstflint_lockfiles/%04x:%02x:%02x.%x_%s"
/* lockfile example : /tmp/mstflint_lockfiles/0000:0b:00.0_config */
/*                    /tmp/mstflint_lockfiles/0000:0b:00.0_mem */
/* general format : /tmp/mstflint_lockfiles/<domain:bus:device.function>_<config|mem> */
#define CHECK_LOCK(rc) \
    if (rc)            \
    {                  \
        return rc;     \
    }

#define MAX_RETRY_CNT 4096

void update_device_endianness(mfile* mf)
{
    u_int16_t pci_device_id = mf->dinfo->pci.dev_id;

    if (is_gpu_pci_device(pci_device_id))
    {
        mf->big_endian = 1;
    }
    else
    {
        mf->big_endian = 0;
    }
}

void update_device_cr_space_offset(mfile* mf)
{
    if (mf)
    {
        mf->cr_space_offset = 0;
        if (mf->dinfo)
        {
            u_int16_t pci_device_id = mf->dinfo->pci.dev_id;
            if (is_gpu_pci_device(pci_device_id))
            {
                mf->cr_space_offset = GPU_NETIR_CR_SPACE_OFFSET;
            }
        }
    }
}

static int _flock_int(int fdlock, int operation)
{
    int cnt = 0;

    if (fdlock == 0)
    { /* in case we failed to create the lock file we ignore the locking mechanism */
        return 0;
    }
    do
    {
        if (flock(fdlock, operation | LOCK_NB) == 0)
        {
            return 0;
        }
        else if (errno != EWOULDBLOCK)
        {
            break; /* BAD! lock/free failed */
        }
        if ((cnt & 0xf) == 0)
        { /* sleep every 16 retries */
            mft_usleep(1);
        }
        cnt++;
    } while (cnt < MAX_RETRY_CNT);
    int err = errno;
    MTCR_LOG_ERROR("Failed to %s the device lock file after %d retries: %s", (operation & LOCK_UN) ? "release" : "take",
                   cnt, strerror(err));
    return -1;
}

static int _create_lock(mfile* mf, unsigned domain, unsigned bus, unsigned dev, unsigned func)
{
    char fname[64] = {0};
    int rc;
    int fd = 0;

    if (!(mf->ul_ctx))
    {
        goto cl_clean_up;
    }
    snprintf(fname, sizeof(fname) - 1, LOCK_FILE_FORMAT, domain, bus, dev, func, mf->tp == MST_PCICONF ? "config" : "mem");
    rc = mkdir("/tmp", 0777);
    if (rc && (errno != EEXIST))
    {
        goto cl_clean_up;
    }
    rc = mkdir(LOCK_FILE_DIR, 0777);
    if (rc && (errno != EEXIST))
    {
        goto cl_clean_up;
    }

    fd = open(fname, O_RDONLY | O_CREAT, 0777);
    if (fd < 0)
    {
        goto cl_clean_up;
    }

    ((ul_ctx_t*)mf->ul_ctx)->fdlock = fd;
    return 0;

cl_clean_up:
    MTCR_LOG_WARNING("Failed to create the lockfile %s, parallel access to this device is not protected", fname);
    return 0;
}
/*End of Lock file section */

static int _extract_dbdf_from_full_name(const char* name, unsigned* domain, unsigned* bus, unsigned* dev, unsigned* func)
{
    if (sscanf(name, "/sys/bus/pci/devices/%8x:%2x:%2x.%d/resource0", domain, bus, dev, func) == 4)
    {
        return 0;
    }
    else if (sscanf(name, "/sys/bus/pci/devices/%8x:%2x:%2x.%d/config", domain, bus, dev, func) == 4)
    {
        return 0;
    }
    else if (sscanf(name, "/proc/bus/pci/%8x:%2x/%2x.%d", domain, bus, dev, func) == 4)
    {
        return 0;
    }
    else if (sscanf(name, "/proc/bus/pci/%2x/%2x.%d", bus, dev, func) == 3)
    {
        *domain = 0;
        return 0;
    }
    /* failed to extract dbdf format from name */
    errno = EINVAL;
    return -1;
}

int mread4_ul(mfile* mf, unsigned int offset, u_int32_t* value)
{
    ul_ctx_t* ctx = mf->ul_ctx;

    return ctx->mread4(mf, offset, value);
}

int mwrite4_ul(mfile* mf, unsigned int offset, u_int32_t value)
{
    ul_ctx_t* ctx = mf->ul_ctx;

    return ctx->mwrite4(mf, offset, value);
}

/* TODO: Verify change 'data' type from void* to u_in32_t* does not mess up things */
static int mread_chunk_as_multi_mread4(mfile* mf, unsigned int offset, u_int32_t* data, int length)
{
    int i = 0;

    if (length % 4)
    {
        return EINVAL;
    }
    for (i = 0; i < length; i += 4)
    {
        u_int32_t value = 0;
        if (mread4_ul(mf, offset + i, &value) != 4)
        {
            return -1;
        }
        memcpy((char*)data + i, &value, 4);
    }
    return length;
}

static int mwrite_chunk_as_multi_mwrite4(mfile* mf, unsigned int offset, u_int32_t* data, int length)
{
    int i = 0;

    if (length % 4)
    {
        return EINVAL;
    }
    for (i = 0; i < length; i += 4)
    {
        u_int32_t value = 0;
        memcpy(&value, (char*)data + i, 4);
        if (mwrite4_ul(mf, offset + i, value) != 4)
        {
            return -1;
        }
    }
    return length;
}

int mtcr_driver_cr_mread4(mfile* mf, unsigned int offset, u_int32_t* value);
void mpci_change_ul(mfile* mf);

/*
 * Return values:
 * 0:  OK
 * <0: Error
 * 1 : Device does not support memory access
 *
 */
static int mtcr_check_signature(mfile* mf)
{
    unsigned signature = 0;
    int rc;

    rc = mread4_ul(mf, 0x30F0014, &signature);
    if (rc != 4)
    {
        if (!errno)
        {
            errno = EIO;
        }
        return -1;
    }

    switch (signature)
    {
        case 0xbad0cafe: /* secure host mode device id */
            return 0;

        case 0xbadacce5: /* returned upon mapping the UAR bar */
        case 0xffffffff: /* returned when pci mem access is disabled (driver down) */
            return 1;
    }

    return 0;
}

int mst_driver_vpd_read4(mfile* mf, unsigned int offset, u_int8_t value[])
{
    int flag = 0;
    struct mst_vpd_read4_st read_vpd4;

    if (mf->tp != MST_PCICONF)
    {
        mpci_change_ul(mf);
        flag = 1;
    }
    memset(&read_vpd4, 0, sizeof(read_vpd4));
    read_vpd4.offset = offset;
    int ret = ioctl(mf->fd, PCICONF_VPD_READ4, &read_vpd4);

    if (ret < 0)
    {
        return ret;
    }
    memcpy(value, &read_vpd4.data, 4);
    if (flag)
    {
        mpci_change_ul(mf);
    }
    return 0;
}

#if CONFIG_ENABLE_MMAP
/*
 * The PCI interface treats multi-function devices as independent
 * devices.  The slot/function address of each device is encoded
 * in a single byte as follows:
 *
 *  7:3 = slot
 *  2:0 = function
 */

static unsigned long long mtcr_procfs_get_offset(unsigned my_bus, unsigned my_dev, unsigned my_func)
{
    FILE* f;
    unsigned irq;
    unsigned long long base_addr[6], rom_base_addr, size[6], rom_size;
    unsigned bus, dev, func;
    /* unsigned vendor_id; */
    /* unsigned device_id; */
    unsigned int cnt;
    unsigned long long offset = (unsigned long long)-1;
    char buf[4048];

    f = fopen("/proc/bus/pci/devices", "r");
    if (!f)
    {
        return offset;
    }

    for (;;)
    {
        if (fgets(buf, sizeof(buf) - 1, f))
        {
            unsigned dfn, vend;

            cnt = sscanf(buf,
                         "%x %x %x %llx %llx %llx %llx %llx %llx "
                         "%llx %llx %llx %llx %llx %llx %llx %llx",
                         &dfn, &vend, &irq, &base_addr[0], &base_addr[1], &base_addr[2], &base_addr[3], &base_addr[4], &base_addr[5], &rom_base_addr, &size[0], &size[1], &size[2], &size[3], &size[4],
                         &size[5], &rom_size);
            if ((cnt != 9) && (cnt != 10) && (cnt != 17))
            {
                fprintf(stderr, "proc: parse error (read only %d items)\n", cnt);
                fprintf(stderr,
                        "the offending line in "
                        "/proc/bus/pci/devices"
                        " is "
                        "\"%.*s\"\n",
                        (int)sizeof(buf), buf);
                goto error;
            }
            bus = dfn >> 8U;
            dev = PCI_SLOT(dfn & 0xff);
            func = PCI_FUNC(dfn & 0xff);
            /* vendor_id = vend >> 16U; */
            /* device_id = vend & 0xffff; */

            if ((bus == my_bus) && (dev == my_dev) && (func == my_func))
            {
                break;
            }
        }
        else
        {
            goto error;
        }
    }

    if ((cnt != 17) || (size[1] != 0) || (size[0] != MTCR_MAP_SIZE))
    {
        if (0)
        {
            fprintf(stderr,
                    "proc: unexpected region size values: "
                    "cnt=%d, size[0]=%#llx, size[1]=%#llx\n",
                    cnt, size[0], size[1]);
        }
        if (0)
        {
            fprintf(stderr,
                    "the offending line in "
                    "/proc/bus/pci/devices"
                    " is \"%.*s\"\n",
                    (int)sizeof(buf), buf);
        }
        goto error;
    }

    offset = ((unsigned long long)(base_addr[1]) << 32) + ((unsigned long long)(base_addr[0]) & ~(unsigned long long)(0xfffff));

    fclose(f);
    return offset;

error:
    fclose(f);
    errno = ENXIO;
    return offset;
}

static unsigned long long mtcr_sysfs_get_offset(unsigned domain, unsigned bus, unsigned dev, unsigned func)
{
    unsigned long long start, end, type;
    unsigned long long offset = (unsigned long long)-1;
    FILE* f;
    int cnt;
    char mbuf[99] = "/sys/bus/pci/devices/XXXX:XX:XX.X/resource";

    sprintf(mbuf, "/sys/bus/pci/devices/%4.4x:%2.2x:%2.2x.%1.1x/resource", domain, bus, dev, func);

    f = fopen(mbuf, "r");
    if (!f)
    {
        return offset;
    }

    cnt = fscanf(f, "0x%llx 0x%llx 0x%llx", &start, &end, &type);
    if ((cnt != 3) || (end != start + MTCR_MAP_SIZE - 1))
    {
        if (0)
        {
            fprintf(stderr,
                    "proc: unexpected region size values: "
                    "cnt=%d, start=%#llx, end=%#llx\n",
                    cnt, start, end);
        }
        goto error;
    }

    fclose(f);
    return start;

error:
    fclose(f);
    errno = ENOENT;
    return offset;
}

/* */
/* PCI MEMORY ACCESS FUNCTIONS */
/* */

static int mtcr_pcicr_mclose(mfile* mf)
{
    if (mf)
    {
        if (mf->bar_virtual_addr && mf->bar_virtual_addr != MAP_FAILED)
        {
            munmap(mf->bar_virtual_addr, MTCR_MAP_SIZE);
        }
        mf->bar_virtual_addr = NULL;
        if (mf->fd > 0)
        {
            close(mf->fd);
        }
        if (mf->res_fd > 0)
        {
            close(mf->res_fd);
        }
    }
    return 0;
}

static int mtcr_mmap(mfile* mf, const char* name, off_t off, int ioctl_needed)
{
    int err;

    mf->fd = open(name, O_RDWR | O_SYNC);
    if (mf->fd < 0)
    {
        return -1;
    }

    if (ioctl_needed && (ioctl(mf->fd, PCIIOC_MMAP_IS_MEM) < 0))
    {
        err = errno;
        MTCR_LOG_ERROR("PCIIOC_MMAP_IS_MEM ioctl failed on %s: %s", mf->dev_name, strerror(err));
        close(mf->fd);
        errno = err;
        return -1;
    }

    mf->bar_virtual_addr = mmap(NULL, MTCR_MAP_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, mf->fd, off);

    if (!mf->bar_virtual_addr || (mf->bar_virtual_addr == MAP_FAILED))
    {
        err = errno;
        MTCR_LOG_ERROR("Failed to mmap %d bytes of %s at offset 0x%llx: %s", MTCR_MAP_SIZE, mf->dev_name,
                       (unsigned long long)off, strerror(err));
        close(mf->fd);
        errno = err;
        return -1;
    }
    return 0;
}

int mtcr_pcicr_mread4(mfile* mf, unsigned int offset, u_int32_t* value)
{
    if (offset - mf->cr_space_offset >= MTCR_MAP_SIZE)
    {
        errno = EINVAL;
        return 0;
    }

    if (!mf->bar_virtual_addr || mf->bar_virtual_addr == MAP_FAILED)
    {
        errno = EINVAL;
        return 0;
    }

    u_int32_t tmp = ((u_int32_t*)mf->bar_virtual_addr)[offset / 4];

    if (!mf->big_endian)
    {
        *value = mft_be32_to_cpu(tmp);
    }
    else
    {
        *value = tmp;
    }

    return 4;
}

int mtcr_pcicr_mwrite4(mfile* mf, unsigned int offset, u_int32_t value)
{
    if (offset - mf->cr_space_offset >= MTCR_MAP_SIZE)
    {
        errno = EINVAL;
        return 0;
    }

    if (!mf->big_endian)
    {
        *((u_int32_t*)((char*)mf->bar_virtual_addr + offset)) = mft_cpu_to_be32(value);
    }
    else
    {
        *((u_int32_t*)((char*)mf->bar_virtual_addr + offset)) = value;
    }

    return 4;
}

static int mtcr_pcicr_open(mfile* mf, const char* name, char* conf_name, off_t off, int ioctl_needed, u_int32_t adv_opt)
{
    int rc;
    ul_ctx_t* ctx = mf->ul_ctx;

    mf->tp = MST_PCI;

    ctx->mread4 = mtcr_pcicr_mread4;
    ctx->mwrite4 = mtcr_pcicr_mwrite4;
    ctx->mread4_block = (f_mread4_block)mread_chunk_as_multi_mread4;
    ctx->mwrite4_block = (f_mwrite4_block)mwrite_chunk_as_multi_mwrite4;
    ctx->mclose = mtcr_pcicr_mclose;

    mf->bar_virtual_addr = NULL;
    mf->fd = -1;

    rc = mtcr_mmap(mf, name, off, ioctl_needed);
    if (rc)
    {
        goto end;
    }

    rc = mtcr_check_signature(mf);
end:
    if (rc)
    {
        mtcr_pcicr_mclose(mf);
    }
    else if (conf_name != NULL)
    {
        mfile* conf_mf = mopen_ul_int(conf_name, adv_opt);
        if (conf_mf != NULL)
        {
            mf->res_fd = conf_mf->fd;
            ul_ctx_t* conf_ctx = conf_mf->ul_ctx;
            mf->res_tp = conf_mf->tp;
            mf->vsec_addr = conf_mf->vsec_addr;
            mf->functional_vsec_supp = conf_mf->functional_vsec_supp;
            mf->address_space = conf_mf->address_space;
            mf->fwctl_fd = conf_mf->fwctl_fd; // PRM access uses the fwctl device the conf open mapped, if any
            memcpy(ctx->fwctl_dbdf, conf_ctx->fwctl_dbdf, sizeof(ctx->fwctl_dbdf));
            ctx->res_fdlock = conf_ctx->fdlock;
            ctx->res_mread4 = conf_ctx->mread4;
            ctx->res_mwrite4 = conf_ctx->mwrite4;
            ctx->res_mread4_block = (f_mread4_block)conf_ctx->mread4_block;
            ctx->res_mwrite4_block = (f_mwrite4_block)conf_ctx->mwrite4_block;
            free(conf_mf);
        }
    }

    return rc;
}

/* */
/* PCI CONF ACCESS FUNCTIONS */
/* */

#if CONFIG_ENABLE_PCICONF
/* PCI address space related enum*/
enum
{
    PCI_CAP_PTR = 0x34,
    PCI_HDR_SIZE = 0x40,
    PCI_EXT_SPACE_ADDR = 0xff,

    PCI_CTRL_OFFSET = 0x4, /* for space / semaphore / auto-increment bit */
    PCI_COUNTER_OFFSET = 0x8,
    PCI_SEMAPHORE_OFFSET = 0xc,
    PCI_ADDR_OFFSET = 0x10,
    PCI_DATA_OFFSET = 0x14,

    PCI_FLAG_BIT_OFFS = 31,

    PCI_SPACE_BIT_OFFS = 0,
    PCI_SPACE_BIT_LEN = 16,

    PCI_STATUS_BIT_OFFS = 29,
    PCI_STATUS_BIT_LEN = 3,

    PCI_SYNDROME_BIT_OFFSET = 30,
    PCI_SYNDROME_BIT_LEN = 1,
    PCI_SYNDROME_CODE_BIT_OFFSET = 24,
    PCI_SYNDROME_CODE_BIT_LEN = 4,
};

/* Mellanox vendor specific enum */
enum
{
    CAP_ID = 0x9,
    ICMD_DOMAIN = 0x1,
    CR_SPACE_DOMAIN = 0x2,
    SEMAPHORE_DOMAIN = 0xa,
    IFC_MAX_RETRIES = 2048
};

#define READ4_PCI(mf, val_ptr, pci_offs, err_prefix, action_on_fail) \
    do                                                               \
    {                                                                \
        int rc;                                                      \
        rc = pread(mf->fd, val_ptr, 4, pci_offs);                    \
        if (rc != 4)                                                 \
        {                                                            \
            if (rc < 0)                                              \
            {                                                        \
                perror(err_prefix);                                  \
            }                                                        \
            action_on_fail;                                          \
        }                                                            \
        *val_ptr = mft_le32_to_cpu(*val_ptr);                        \
    } while (0)

#define WRITE4_PCI(mf, val, pci_offs, err_prefix, action_on_fail) \
    do                                                            \
    {                                                             \
        int rc;                                                   \
        u_int32_t val_le;                                         \
        val_le = mft_cpu_to_le32(val);                            \
        rc = pwrite(mf->fd, &val_le, 4, pci_offs);                \
        if (rc != 4)                                              \
        {                                                         \
            if (rc < 0)                                           \
            {                                                     \
                perror(err_prefix);                               \
            }                                                     \
            action_on_fail;                                       \
        }                                                         \
    } while (0)

#define WO_REG_ADDR_DATA 0xbadacce5
#define DEVID_OFFSET 0xf0014
#define PCICONF_ADDR_OFF 0x58
#define PCICONF_DATA_OFF 0x5c
#define PCICONF_ADDR_NON_POSTED_MASK 0x80000000
#define PCICONF_ADDR_NON_POSTED_MASK_32B 0x2

int mtcr_driver_mread4(mfile* mf, unsigned int offset, u_int32_t* value)
{
    int rc = 4;
    struct mst_read4_st r4;

    memset(&r4, 0, sizeof(struct mst_read4_st));
    r4.address_space = (unsigned int)mf->address_space;
    r4.offset = offset;
    if ((ioctl(mf->fd, PCICONF_READ4, &r4)) < 0)
    {
        MTCR_LOG_DEBUG("PCICONF_READ4 ioctl failed when trying to access this space: %d. errno: %d", mf->address_space, errno);
        rc = -1;
    }
    else
    {
        *value = r4.data;
    }

    return rc;
}

int mtcr_driver_mwrite4(mfile* mf, unsigned int offset, u_int32_t value)
{
    int rc = 4;
    struct mst_write4_st r4;

    memset(&r4, 0, sizeof(struct mst_write4_st));

    r4.offset = offset;
    r4.data = value;
    r4.address_space = (unsigned int)mf->address_space;
    if ((ioctl(mf->fd, PCICONF_WRITE4, &r4) < 0))
    {
        MTCR_LOG_DEBUG("PCICONF_WRITE4 ioctl failed when trying to access this space: %d. errno: %d", mf->address_space, errno);
        rc = -1;
    }
    else
    {
        rc = 4;
    }

    return rc;
}

int mtcr_fwctl_driver_mread4(mfile* mf, unsigned int offset, u_int32_t* value)
{
    int rc = -1;

    if (offset == HW_ID_ADDR)
    {
        *value = mf->device_hw_id;
        rc = 4;
    }
    else
    {
        MTCR_LOG_DEBUG("fwctl driver doesn't support VSEC access");
        errno = EOPNOTSUPP;
    }

    return rc;
}

int mtcr_fwctl_driver_mwrite4(mfile* mf, unsigned int offset, u_int32_t value)
{
    (void)mf;
    (void)offset;
    (void)value;

    MTCR_LOG_DEBUG("fwctl driver doesn't support VSEC access");
    errno = EOPNOTSUPP;

    return -1;
}

static int fwctl_driver_mread4_block(mfile* mf, unsigned int offset, u_int32_t* data, int length)
{
    (void)mf;
    (void)offset;
    (void)data;
    (void)length;

    MTCR_LOG_DEBUG("fwctl driver doesn't support VSEC access");
    errno = EOPNOTSUPP;

    return -1;
}

static int fwctl_driver_mwrite4_block(mfile* mf, unsigned int offset, u_int32_t* data, int length)
{
    (void)mf;
    (void)offset;
    (void)data;
    (void)length;

    MTCR_LOG_DEBUG("fwctl driver doesn't support VSEC access");
    errno = EOPNOTSUPP;

    return -1;
}
#ifdef ENABLE_NVML
static int nvml_mread4(mfile* mf, unsigned int offset, u_int32_t* value)
{
    (void)mf;
    (void)offset;
    (void)value;

    MTCR_LOG_DEBUG("nvml doesn't support VSEC access.");
    return -1;
}

static int nvml_mwrite4(mfile* mf, unsigned int offset, u_int32_t value)
{
    (void)mf;
    (void)offset;
    (void)value;

    MTCR_LOG_DEBUG("nvml doesn't support VSEC access.");
    return -1;
}

static int nvml_mread4_block(mfile* mf, unsigned int offset, u_int32_t* data, int length)
{
    (void)mf;
    (void)offset;
    (void)data;
    (void)length;

    MTCR_LOG_DEBUG("nvml doesn't support VSEC access.");
    return -1;
}

static int nvml_mwrite4_block(mfile* mf, unsigned int offset, u_int32_t* data, int length)
{
    (void)mf;
    (void)offset;
    (void)data;
    (void)length;

    MTCR_LOG_DEBUG("nvml doesn't support VSEC access.");
    return -1;
}

int nvml_mclose(mfile* mf)
{
    if (mf && mf->nvml_device)
    {
        /* Free NVML device handle. */

        destroy_nvml_device(mf->nvml_device);
    }

    return 0;
}

u_int16_t nvml_get_device_id(mfile* mf)
{
    return get_hw_dev_id_by_pci_id(nvml_get_pci_id(mf));
}

#endif /* ifdef ENABLE_NVML */

int mtcr_driver_cr_mread4(mfile* mf, unsigned int offset, u_int32_t* value)
{
    return mtcr_driver_mread4(mf, offset, value);
}

int mtcr_driver_cr_mwrite4(mfile* mf, unsigned int offset, u_int32_t value)
{
    if (mtcr_driver_mwrite4(mf, offset, value) != 4)
    {
        return 0;
    }
    return 4;
}

static int driver_mread_chunk_as_multi_mread4(mfile* mf, unsigned int offset, u_int32_t* data, int length)
{
    int i;

    for (i = 0; i < length; i += 4)
    {
        u_int32_t value = 0x0;

        if (mread4(mf, offset + i, &value) != 4)
        {
            return -1;
        }
        memcpy(data + i / 4, &value, 4);
    }
    return length;
}

static int driver_mwrite_chunk_as_multi_mwrite4(mfile* mf, unsigned int offset, u_int32_t* data, int length)
{
    int i;

    if (length % 4)
    {
        return EINVAL;
    }
    for (i = 0; i < length; i += 4)
    {
        u_int32_t value;
        memcpy(&value, data + i / 4, 4);
        if (mwrite4(mf, offset + i, value) != 4)
        {
            return -1;
        }
    }
    return length;
}
static int driver_mwrite4_block(mfile* mf, unsigned int offset, u_int32_t* data, int length)
{
    if ((mf->tp == MST_PCICONF) && mf->functional_vsec_supp)
    {
        int left_size = 0;
        u_int32_t* dest_ptr = data;
        for (left_size = length; left_size > 0; left_size -= PCICONF_MAX_BUFFER_SIZE)
        {
            int towrite;
            towrite = (left_size >= PCICONF_MAX_BUFFER_SIZE) ? PCICONF_MAX_BUFFER_SIZE : left_size;
            struct mst_write4_buffer_st write4_buf;
            memset(&write4_buf, 0, sizeof(write4_buf));
            write4_buf.address_space = (unsigned int)mf->address_space;
            write4_buf.offset = offset;
            write4_buf.size = towrite;
            memcpy(write4_buf.data, dest_ptr, towrite);
            int ret = ioctl(mf->fd, PCICONF_WRITE4_BUFFER, &write4_buf);
            if (ret < 0)
            {
                MTCR_LOG_DEBUG("PCICONF_WRITE4_BUFFER ioctl failed when trying to access this space: %d. errno: %d", mf->address_space, errno);
            }
            offset += towrite;
            dest_ptr += towrite / sizeof(u_int32_t);
        }
        return length;
    }
    else
    {
        return driver_mwrite_chunk_as_multi_mwrite4(mf, offset, data, length);
    }
}

static int driver_mread4_block(mfile* mf, unsigned int offset, u_int32_t* data, int length)
{
    if ((mf->tp == MST_PCICONF) && mf->functional_vsec_supp)
    {
        int left_size = 0;
        u_int32_t* dest_ptr = data;
        for (left_size = length; left_size > 0; left_size -= PCICONF_MAX_BUFFER_SIZE)
        {
            int toread = (left_size >= PCICONF_MAX_BUFFER_SIZE) ? PCICONF_MAX_BUFFER_SIZE : left_size;
            struct mst_read4_buffer_st read4_buf;
            memset(&read4_buf, 0, sizeof(read4_buf));
            read4_buf.address_space = (unsigned int)mf->address_space;
            read4_buf.offset = offset;
            read4_buf.size = toread;

            /* We support backward compatibility. */
            /* There is a known bug with PCICONF_READ4_BUFFER ioctl and data may be corrupted. */
            int ret;
            if ((ret = ioctl(mf->fd, PCICONF_READ4_BUFFER_EX, &read4_buf)) < 0)
            {
                if ((ret = ioctl(mf->fd, PCICONF_READ4_BUFFER, &read4_buf)) < 0)
                {
                    if ((ret = ioctl(mf->fd, PCICONF_READ4_BUFFER_BC, &read4_buf)) < 0)
                    {
                        MTCR_LOG_DEBUG("PCICONF_READ4_BUFFER_EX ioctl failed when trying to access this space: %d. errno: %d", mf->address_space, errno);
                        return -1;
                    }
                }
            }
            memcpy(dest_ptr, read4_buf.data, toread);
            offset += toread;
            dest_ptr += toread / sizeof(u_int32_t);
        }
        return length;
    }
    else
    {
        return driver_mread_chunk_as_multi_mread4(mf, offset, data, length);
    }
}

static int mtcr_driver_mclose(mfile* mf)
{
    if (mf)
    {
        if (mf->bar_virtual_addr)
        {
            munmap(mf->bar_virtual_addr, MTCR_MAP_SIZE);
        }
        if (mf->fd > 0)
        {
            close(mf->fd);
        }
        if (mf->res_fd > 0)
        {
            close(mf->res_fd);
        }
    }
    return 0;
}

static int nvml_open(mfile* mf, const char* name)
{
#ifdef ENABLE_NVML
    ul_ctx_t* ctx = mf->ul_ctx;
    ctx->via_driver = 0;
    mf->tp = MST_NVML;
    ctx->mread4 = nvml_mread4;
    ctx->mwrite4 = nvml_mwrite4;
    ctx->mread4_block = (f_mread4_block)nvml_mread4_block;
    ctx->mwrite4_block = (f_mwrite4_block)nvml_mwrite4_block;
    ctx->mclose = nvml_mclose;
    mf->bar_virtual_addr = NULL;
    return init_nvml_device(name, &(mf->nvml_device));
#else
    (void)mf;
    (void)name;
    errno = ENOSYS;
    return -1;
#endif
}

static int parse_sysfs_pci_device_id_value(const char* buf, u_int16_t* pci_device_id)
{
    char* end = NULL;
    unsigned long value;

    if (!buf || !pci_device_id)
    {
        return -1;
    }

    errno = 0;
    value = strtoul(buf, &end, 0);
    if (errno != 0 || end == buf)
    {
        return -1;
    }

    while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r')
    {
        end++;
    }
    if (*end != '\0')
    {
        return -1;
    }

    if (value > 0xFFFFUL)
    {
        return -1;
    }

    *pci_device_id = (u_int16_t)value;
    return 0;
}

int read_sysfs_pci_device_id(const char* pci_dev_name, u_int16_t* pci_device_id)
{
    char path[128];
    char buf[32];
    FILE* f;

    if (!pci_dev_name || !pci_device_id)
    {
        return -1;
    }

    snprintf(path, sizeof(path), "/sys/bus/pci/devices/%s/device", pci_dev_name);
    f = fopen(path, "r");
    if (!f)
    {
        return -1;
    }
    if (!fgets(buf, sizeof(buf), f))
    {
        fclose(f);
        return -1;
    }
    fclose(f);

    return parse_sysfs_pci_device_id_value(buf, pci_device_id);
}

int read_sysfs_pci_device_id_dbdf(unsigned int domain,
                                  unsigned int bus,
                                  unsigned int dev,
                                  unsigned int func,
                                  u_int16_t* pci_device_id)
{
    char pci_dev_name[32];

    snprintf(pci_dev_name, sizeof(pci_dev_name), "%04x:%02x:%02x.%x", domain, bus, dev, func);
    return read_sysfs_pci_device_id(pci_dev_name, pci_device_id);
}

/*
 * Fill the PCI details of a fwctl open from its sysfs device: mf->pci_device_id, and mf->dinfo with the BDF and the
 * RDMA and net devices, as the PCI opens do. The PCI device id tells apart devices that share a hw_dev_id over fwctl
 * (e.g. BlueField4 and ConnectX9 both report 0x224).
 * The open succeeds without them, mf->dinfo then stays NULL.
 */
static void fwctl_set_pci_info(mfile* mf, const char* full_path_name)
{
    char device_link[128];
    char resolved[PATH_MAX];
    char name_copy[60];
    const char* node_name;
    const char* pci_name;
    u_int16_t pci_device_id = 0;
    unsigned int domain = 0, bus = 0, dev = 0, func = 0;

    strncpy(name_copy, full_path_name, sizeof(name_copy) - 1);
    name_copy[sizeof(name_copy) - 1] = '\0';
    node_name = basename(name_copy); // e.g. "fwctl12"

    snprintf(device_link, sizeof(device_link), "/sys/class/fwctl/%s/device", node_name);
    if (realpath(device_link, resolved) == NULL)
    {
        MTCR_LOG_WARNING("failed to resolve %s", device_link);
        return;
    }

    // The resolved path basename is the PCI address (e.g. "0005:41:00.0").
    pci_name = basename(resolved);
    if (read_sysfs_pci_device_id(pci_name, &pci_device_id) != 0)
    {
        MTCR_LOG_WARNING("failed to read pci device id for %s", resolved);
    }
    else
    {
        mf->pci_device_id = pci_device_id;
        MTCR_LOG_DEBUG("pci_device_id=0x%x", pci_device_id);
    }

    if (sscanf(pci_name, "%x:%x:%x.%x", &domain, &bus, &dev, &func) != 4)
    {
        MTCR_LOG_INFO("no PCI device info for %s: %s is not a PCI address", full_path_name, resolved);
        return;
    }
    // The PCI function lets a register access reopen the device after its driver is reloaded
    ul_ctx_t* ctx = mf->ul_ctx;
    ctx->fwctl_dbdf[0] = domain;
    ctx->fwctl_dbdf[1] = bus;
    ctx->fwctl_dbdf[2] = dev;
    ctx->fwctl_dbdf[3] = func;
    if (init_dev_info_ul(mf, full_path_name, domain, bus, dev, func))
    {
        MTCR_LOG_INFO("no PCI device info for %s: reading the device info of %s failed", full_path_name, pci_name);
    }
}

int is_cr_space_accessible(mfile* mf)
{
    if (!mf)
    {
        return 0;
    }
    // fwctl passes only PRM commands to FW, it has no path to CR space; a remote open has the server's access type
    return mf->tp != MST_FWCTL_CONTROL_DRIVER && mtcr_remote_server_tp(mf) != MST_FWCTL_CONTROL_DRIVER;
}

static int fwctrl_driver_open(mfile* mf, const char* name)
{
    char full_path_name[60];

    if (strstr(name, "/dev/fwctl/") == NULL)
    {
        // Name is just the device name, construct full path.
        sprintf(full_path_name, "/dev/fwctl/%s", name);
    }
    else
    {
        // Name is already a full path, use it as is.
        strncpy(full_path_name, name, sizeof(full_path_name) - 1);
        full_path_name[sizeof(full_path_name) - 1] = '\0';
    }

    ul_ctx_t* ctx = mf->ul_ctx;

    ctx->via_driver = 1;
    mf->fd = open(full_path_name, O_RDWR | O_SYNC);
    if (mf->fd < 0)
    {
            MTCR_LOG_AND_SET_ERROR("Failed to open the fwctl device %s: %s", full_path_name, strerror(errno));
        return mf->fd;
    }
    mf->tp = MST_FWCTL_CONTROL_DRIVER;
    ctx->mread4 = mtcr_fwctl_driver_mread4;
    ctx->mwrite4 = mtcr_fwctl_driver_mwrite4;
    ctx->mread4_block = (f_mread4_block)fwctl_driver_mread4_block;
    ctx->mwrite4_block = (f_mwrite4_block)fwctl_driver_mwrite4_block;
    ctx->mclose = mtcr_driver_mclose;
    mf->bar_virtual_addr = NULL;

    fwctl_set_device_id(mf);
    fwctl_set_pci_info(mf, full_path_name);

    MTCR_LOG_DEBUG("fwctl: device id is %d:", mf->device_hw_id);
    return 0;
}

static int mtcr_driver_open(mfile* mf, MType dev_type, unsigned domain_p, unsigned bus_p, unsigned dev_p, unsigned func_p)
{
    int rc = 0;
    ul_ctx_t* ctx = mf->ul_ctx;
    char driver_cr_name[40];
    char driver_conf_name[40];

    sprintf(driver_cr_name, DRIVER_CR_NAME, domain_p, bus_p, dev_p, func_p);
    sprintf(driver_conf_name, DRIVER_CONF_NAME, domain_p, bus_p, dev_p, func_p);

    int cr_valid = 0;

    ctx->via_driver = 1;
    if (dev_type == MST_DRIVER_CR)
    {
        mf->fd = open(driver_cr_name, O_RDWR | O_SYNC);
        /* Failed to open cr, go to conf */
        if (mf->fd < 0)
        {
            goto end;
        }
        mf->tp = MST_PCI;
        ctx->mread4 = mtcr_driver_cr_mread4;
        ctx->mwrite4 = mtcr_driver_cr_mwrite4;
        ctx->mread4_block = (f_mread4_block)driver_mread4_block;
        ctx->mwrite4_block = (f_mwrite4_block)driver_mwrite4_block;
        ctx->mclose = mtcr_driver_mclose;
        mf->bar_virtual_addr = NULL;
        cr_valid = 1;
        rc = mtcr_check_signature(mf);

        init_dev_info_ul(mf, driver_cr_name, domain_p, bus_p, dev_p, func_p);
    }

end:
    if (rc)
    {
        mtcr_driver_mclose(mf);
    }
    else if (cr_valid)
    {
        mf->res_fd = open(driver_conf_name, O_RDWR | O_SYNC);
        if (mf->res_fd < 0)
        {
                MTCR_LOG_AND_SET_ERROR("Failed to open the conf node %s of an already opened CR device: %s",
                                       driver_conf_name, strerror(errno));
            return -1;
        }
        mf->res_tp = MST_PCICONF;
        ctx->res_mread4 = mtcr_driver_mread4;
        ctx->res_mwrite4 = mtcr_driver_mwrite4;
        ctx->res_mread4_block = (f_mread4_block)driver_mread_chunk_as_multi_mread4;
        ctx->res_mwrite4_block = (f_mwrite4_block)driver_mwrite_chunk_as_multi_mwrite4;
    }

    if (!cr_valid)
    {
        rc = 0;
        mf->fd = open(driver_conf_name, O_RDWR | O_SYNC);
        if (mf->fd < 0)
        {
                MTCR_LOG_AND_SET_ERROR("Failed to open the mst driver conf node %s: %s", driver_conf_name,
                                       strerror(errno));
            return -1;
        }
        struct mst_params dev_params;
        memset(&dev_params, 0, sizeof(dev_params));
        if (ioctl(mf->fd, MST_PARAMS, &dev_params) < 0)
        {
                MTCR_LOG_AND_SET_ERROR("MST_PARAMS ioctl failed on %s: %s", driver_conf_name, strerror(errno));
            return -1;
        }
        mf->functional_vsec_supp = (int)dev_params.functional_vsc_offset;
        if (dev_params.functional_vsc_offset)
        {
            mf->address_space = CR_SPACE_DOMAIN;
            mf->vsec_cap_mask |=
              ((1 << VCC_INITIALIZED) | (1 << VCC_SEMAPHORE_SPACE_SUPPORTED) | (1 << VCC_CRSPACE_SPACE_SUPPORTED) | (1 << VCC_ICMD_SPACE_SUPPORTED) | (1 << VCC_ICMD_EXT_SPACE_SUPPORTED));
        }
        mf->tp = MST_PCICONF;

        ctx->mread4 = mtcr_driver_mread4;
        ctx->mwrite4 = mtcr_driver_mwrite4;
        ctx->mread4_block = (f_mread4_block)driver_mread4_block;
        ctx->mwrite4_block = (f_mwrite4_block)driver_mwrite4_block;
        ctx->mclose = mtcr_driver_mclose;
        init_dev_info_ul(mf, driver_conf_name, domain_p, bus_p, dev_p, func_p);
    }

#if defined(__linux__) && !defined(__VMKERNEL_UW_NATIVE__)
    /* Route PRM access through fwctl when mstflint.conf allows it and the device exposes one; CR space stays on the
     * driver nodes. */
    if (!rc && access_mode_allows_fwctl(ctx->access_mode))
    {
        open_fwctl_dev(mf, domain_p, (u_int8_t)bus_p, (u_int8_t)dev_p, (u_int8_t)func_p);
    }
#endif
    return rc;
}

static int is_wo_pciconf_gw(mfile* mf)
{
    unsigned offset = DEVID_OFFSET;
    u_int32_t data = 0;
    int rc = pwrite(mf->fd, &offset, 4, mf->address_region_addr + PCICONF_ADDR_OFF);

    if (rc < 0)
    {
        return 0;
    }
    rc = pread(mf->fd, &data, 4, mf->address_region_addr + PCICONF_ADDR_OFF);
    if (rc < 0)
    {
        return 0;
    }
    if (data == WO_REG_ADDR_DATA)
    {
        return 1;
    }
    return 0;
}

int pci_find_capability(mfile* mf, int cap_id)
{
    unsigned offset;
    unsigned char visited[256] = {}; /* Prevent infinite loops */
    unsigned char data[2];
    int ret;
    int lock_ret;
    ul_ctx_t* pci_ctx = mf->ul_ctx;

    /* protect against parallel access */
    lock_ret = _flock_int(pci_ctx->fdlock, LOCK_EX);
    if (lock_ret)
    {
        return 0;
    }

    ret = pread(mf->fd, data, 1, PCI_CAP_PTR);

    lock_ret = _flock_int(pci_ctx->fdlock, LOCK_UN);
    if (lock_ret)
    {
        return 0;
    }

    if (ret != 1)
    {
        return 0;
    }

    offset = data[0];
    while (1)
    {
        if ((offset < PCI_HDR_SIZE) || (offset > PCI_EXT_SPACE_ADDR))
        {
            return 0;
        }

        lock_ret = _flock_int(pci_ctx->fdlock, LOCK_EX);
        if (lock_ret)
        {
            return 0;
        }

        ret = pread(mf->fd, data, sizeof data, offset);

        lock_ret = _flock_int(pci_ctx->fdlock, LOCK_UN);
        if (lock_ret)
        {
            return 0;
        }

        if (ret != sizeof data)
        {
            return 0;
        }

        visited[offset] = 1;

        if (data[0] == cap_id)
        {
            return offset;
        }

        offset = data[1];

        if (offset > PCI_EXT_SPACE_ADDR)
        {
            return 0;
        }
        if (visited[offset])
        {
            return 0;
        }
    }
    return 0;
}

int mtcr_pciconf_cap9_sem(mfile* mf, int state)
{
    u_int32_t lock_val = 0;
    u_int32_t counter = 0;
    int retries = 0;

    if (!state)
    { /* unlock */
        WRITE4_PCI(mf, 0, mf->vsec_addr + PCI_SEMAPHORE_OFFSET, "unlock semaphore", return ME_PCI_WRITE_ERROR);
    }
    else
    { /* lock */
        do
        {
            if (retries > IFC_MAX_RETRIES)
            {
                MTCR_LOG_ERROR("VSC semaphore at 0x%" PRIx64 " is still taken after %d retries (last read 0x%x)",
                               mf->vsec_addr + PCI_SEMAPHORE_OFFSET, retries, lock_val);
                return ME_SEM_LOCKED;
            }
            /* read semaphore untill 0x0 */
            READ4_PCI(mf, &lock_val, mf->vsec_addr + PCI_SEMAPHORE_OFFSET, "read counter", return ME_PCI_READ_ERROR);
            if (lock_val)
            { /* semaphore is taken */
                retries++;
                msleep(1); /* wait for current op to end */
                continue;
            }
            /* read ticket */
            READ4_PCI(mf, &counter, mf->vsec_addr + PCI_COUNTER_OFFSET, "read counter", return ME_PCI_READ_ERROR);
            /* write ticket to semaphore dword */
            WRITE4_PCI(mf, counter, mf->vsec_addr + PCI_SEMAPHORE_OFFSET, "write counter to semaphore", return ME_PCI_WRITE_ERROR);
            /* read back semaphore make sure ticket == semaphore else repeat */
            READ4_PCI(mf, &lock_val, mf->vsec_addr + PCI_SEMAPHORE_OFFSET, "read counter", return ME_PCI_READ_ERROR);
            retries++;
        } while (counter != lock_val);
    }
    return ME_OK;
}

int mtcr_pciconf_wait_on_flag(mfile* mf, u_int8_t expected_val)
{
    int retries = 0;
    u_int32_t flag;

    do
    {
        if (retries > IFC_MAX_RETRIES)
        {
            MTCR_LOG_DEBUG("wait on flag bit finished with timeout after %d retries.", retries);
            return ME_PCI_IFC_TOUT;
        }
        READ4_PCI(mf, &flag, mf->vsec_addr + PCI_ADDR_OFFSET, "read flag", return ME_PCI_READ_ERROR);
        flag = EXTRACT(flag, PCI_FLAG_BIT_OFFS, 1);
        retries++;
        if ((retries & 0xf) == 0)
        { /* dont sleep always */
            msleep(1);
        }
    } while (flag != expected_val);
    return ME_OK;
}

int get_syndrome_code(mfile* mf, u_int8_t* syndrome_code)
{
    /* in case syndrome is set, if syndrome_code is 0x3 (address_out_of_range), we need to swap from CORE address_space */
    /* to PCI address_space. */

    u_int32_t syndrome = 0;

    *syndrome_code = 0;
    READ4_PCI(mf, &syndrome, mf->vsec_addr + PCI_ADDR_OFFSET, "read domain", return ME_PCI_READ_ERROR);

    syndrome = EXTRACT(syndrome, PCI_SYNDROME_BIT_OFFSET, PCI_SYNDROME_BIT_LEN);
    if (syndrome)
    {
        u_int32_t syndrome_code_dword = 0;
        READ4_PCI(mf, &syndrome_code_dword, mf->vsec_addr + PCI_CTRL_OFFSET, "read domain", return ME_PCI_READ_ERROR);
        *syndrome_code = EXTRACT(syndrome_code_dword, PCI_SYNDROME_CODE_BIT_OFFSET, PCI_SYNDROME_CODE_BIT_LEN);
    }
    return ME_OK;
}

int mtcr_pciconf_set_addr_space(mfile* mf, u_int16_t space)
{
    /* read modify write */
    u_int32_t val;

    READ4_PCI(mf, &val, mf->vsec_addr + PCI_CTRL_OFFSET, "read domain", return ME_PCI_READ_ERROR);
    val = MERGE(val, space, PCI_SPACE_BIT_OFFS, PCI_SPACE_BIT_LEN);
    WRITE4_PCI(mf, val, mf->vsec_addr + PCI_CTRL_OFFSET, "write domain", return ME_PCI_WRITE_ERROR);

    /* Check if we succedded to write the space (i.e. that its MSB is not ignored by FW) */
    u_int32_t read_val = 0;

    READ4_PCI(mf, &read_val, mf->vsec_addr + PCI_CTRL_OFFSET, "read status", return ME_PCI_READ_ERROR);

    /* Extract only the first 16 bits, as we need to check what's written in "space" */
    unsigned int mask = 0xFFFF;
    unsigned int expected_value = val & mask;
    unsigned int actual_value = read_val & mask;

    /* Check if the space written is indeed the space we attempted to write */
    if (actual_value != expected_value)
    {
        MTCR_LOG_DEBUG("actual_space_value != expected_space_value. expected_space_value: 0x%x actual_space_value: 0x%x. Meaning space: 0x%x is not supported.", expected_value, actual_value,
                   expected_value);
        return ME_PCI_SPACE_NOT_SUPPORTED;
    }

    /* read status and make sure space is supported */
    if (EXTRACT(read_val, PCI_STATUS_BIT_OFFS, PCI_STATUS_BIT_LEN) == 0)
    {
        return ME_PCI_SPACE_NOT_SUPPORTED;
    }
    return ME_OK;
}

void set_fwctl_dev(char* fwctl_dev, u_int32_t domain, u_int8_t bus, u_int8_t dev, u_int8_t func)
{
    DIR          * dir;
    struct dirent* ent;
    char           link_path[PATH_MAX];
    char           resolved_path[PATH_MAX];
    char           dbdf[PCI_DBDF_STR_SZ];
    unsigned int   d, b, dv, f;

    if (!fwctl_dev) {
        return;
    }

    fwctl_dev[0] = '\0';

    snprintf(dbdf, sizeof(dbdf), "%04x:%02x:%02x.%x", domain, bus, dev, func);

    dir = opendir("/sys/class/fwctl");
    if (!dir) {
        return;
    }

    while ((ent = readdir(dir)) != NULL) {
        if (ent->d_name[0] == '.') {
            continue;
        }

        snprintf(link_path, sizeof(link_path), "/sys/class/fwctl/%s/device", ent->d_name);

        if (!realpath(link_path, resolved_path)) {
            continue;
        }

        char* pci_name = basename(resolved_path);
        if (!pci_name) {
            continue;
        }

        if (sscanf(pci_name, "%8x:%x:%x.%x", &d, &b, &dv, &f) != 4) {
            continue;
        }

        if ((d == domain) && (b == bus) && (dv == dev) && (f == func)) {
            snprintf(fwctl_dev, DEV_NAME_SZ, "/dev/fwctl/%s", ent->d_name);
            break;
        }
    }

    closedir(dir);
}

int mtcr_pciconf_rw(mfile* mf, unsigned int offset, u_int32_t* data, int rw)
{
    int rc = ME_OK;
    u_int32_t address = offset;

    if (mf->vsec_type == FUNCTIONAL_VSC_32B)
    {
        /* the address field holds bits [31:2] of the target address, which is what makes the whole 32b CrSpace
         * reachable */
        address >>= 2;
    }
    else if (EXTRACT(address, 30, 2))
    {
        /* last 2 bits must be zero as we only allow 30 bits addresses */
        if (errno == EEXIST)
        {
            errno = EINVAL;
        }
        return ME_BAD_PARAMS;
    }

    address = MERGE(address, (rw ? 1 : 0), PCI_FLAG_BIT_OFFS, 1);
    if (rw == WRITE_OP)
    {
        /* write data */
        WRITE4_PCI(mf, *data, mf->vsec_addr + PCI_DATA_OFFSET, "write value", return ME_PCI_WRITE_ERROR);
        /* write address */
        WRITE4_PCI(mf, address, mf->vsec_addr + PCI_ADDR_OFFSET, "write offset", return ME_PCI_WRITE_ERROR);
        /* wait on flag */
        rc = mtcr_pciconf_wait_on_flag(mf, 0);
        if (rc)
        {
            return rc;
        }
    }
    else
    {
        /* write address */
        WRITE4_PCI(mf, address, mf->vsec_addr + PCI_ADDR_OFFSET, "write offset", return ME_PCI_WRITE_ERROR);
        /* wait on flag */
        rc = mtcr_pciconf_wait_on_flag(mf, 1);
        if (rc)
        {
            return rc;
        }
        /* read data */
        READ4_PCI(mf, data, mf->vsec_addr + PCI_DATA_OFFSET, "read value", return ME_PCI_READ_ERROR);
    }

    return rc;
}

int mtcr_pciconf_send_pci_cmd_int(mfile* mf, int space, unsigned int offset, u_int32_t* data, int rw)
{
    int rc = ME_OK;

    /* take semaphore */
    rc = mtcr_pciconf_cap9_sem(mf, 1);
    if (rc)
    {
        return rc;
    }

    /* set address space */
    rc = mtcr_pciconf_set_addr_space(mf, space);
    if (rc)
    {
        goto cleanup;
    }

    /* read/write the data */
    rc = mtcr_pciconf_rw(mf, offset, data, rw);
cleanup:
    /* clear semaphore */
    mtcr_pciconf_cap9_sem(mf, 0);
    return rc;
}

/* adrianc: no need to lock the file semaphore if we access cr-space through mellanox vendor specific cap */
int mtcr_pciconf_mread4(mfile* mf, unsigned int offset, u_int32_t* value)
{
    int rc;

    rc = mtcr_pciconf_send_pci_cmd_int(mf, mf->address_space, offset, value, READ_OP);
    MTCR_LOG_DEBUG("mtcr_pciconf_mread4");

    if (rc)
    { /* OPERATIONAL error */
        return -1;
    }

    /* Support PCI space */
    if (VSEC_PXIR_SUPPORT(mf))
    {
        u_int8_t syndrome_code = 0;
        if (get_syndrome_code(mf, &syndrome_code) == ME_PCI_READ_ERROR)
        { /* OPERATIONAL failure before retry */
            MTCR_LOG_DEBUG("Reading syndrome failed, aborting");
            return -1;
        }
        else if (syndrome_code == ADDRESS_OUT_OF_RANGE)
        { /* LOGICAL failure */
            MTCR_LOG_DEBUG(
              "mtcr_pciconf_mread4: mtcr_pciconf_send_pci_cmd_int failed (syndrome is set and syndrome_code is ADDRESS_OUT_OF_RANGE) when trying to access address_space: 0x%x at offset: 0x%x",
              mf->address_space,
              offset);

            swap_pci_address_space(mf);
            rc = mtcr_pciconf_send_pci_cmd_int(mf, mf->address_space, offset, value, READ_OP);

            if (rc)
            { /* OPERATIONAL failure after retry */
                MTCR_LOG_DEBUG("mtcr_pciconf_mread4: mtcr_pciconf_send_pci_cmd_int failed (OPERATIONAL error), after retry, when trying to access address_space: 0x%x at offset: 0x%x", mf->address_space,
                           offset);
                return -1;
            }
            if (get_syndrome_code(mf, &syndrome_code) == ME_PCI_READ_ERROR)
            { /* OPERATIONAL failure after retry */
                MTCR_LOG_DEBUG("Reading syndrome failed, aborting");
                return -1;
            }
            else if (syndrome_code == ADDRESS_OUT_OF_RANGE)
            { /* LOGICAL failure after retry */
                MTCR_LOG_DEBUG(
                  "mtcr_pciconf_mread4: mtcr_pciconf_send_pci_cmd_int failed (syndrome is set and syndrome_code is ADDRESS_OUT_OF_RANGE), after retry, when trying to access address_space: 0x%x at offset: 0x%x",
                  mf->address_space,
                  offset);
                return -1;
            }
            else
            { /* LOGICAL and OPERATIONAL success after retry */
                MTCR_LOG_DEBUG("mtcr_pciconf_mread4: mtcr_pciconf_send_pci_cmd_int, after retry, successfully accessed address_space: 0x%x at offset: 0x%x", mf->address_space, offset);
                return 4;
            }
        }
        else
        { /* OPERATIONAL and LOGICAL success */
            return 4;
        }
    }

    return 4; /* OPERATIONAL and LOGICAL success (PCI VSC address_spaces not supported) */
}

int mtcr_pciconf_mwrite4(mfile* mf, unsigned int offset, u_int32_t value)
{
    int rc;

    rc = mtcr_pciconf_send_pci_cmd_int(mf, mf->address_space, offset, &value, WRITE_OP);

    if (rc)
    { /* OPERATIONAL error */
        return -1;
    }

    /* Support PCI space */
    if (VSEC_PXIR_SUPPORT(mf))
    {
        u_int8_t syndrome_code = 0;
        if (get_syndrome_code(mf, &syndrome_code) == ME_PCI_READ_ERROR)
        { /* OPERATIONAL failure before retry */
            MTCR_LOG_DEBUG("Reading syndrome failed, aborting");
            return -1;
        }
        else if (syndrome_code == ADDRESS_OUT_OF_RANGE)
        { /* LOGICAL failure */
            MTCR_LOG_DEBUG(
              "mtcr_pciconf_mwrite4: mtcr_pciconf_send_pci_cmd_int failed (syndrome is set and syndrome_code is ADDRESS_OUT_OF_RANGE) when trying to access address_space: 0x%x at offset: 0x%x",
              mf->address_space,
              offset);

            swap_pci_address_space(mf);
            rc = mtcr_pciconf_send_pci_cmd_int(mf, mf->address_space, offset, &value, WRITE_OP);

            if (rc)
            { /* OPERATIONAL failure after retry */
                MTCR_LOG_DEBUG("mtcr_pciconf_mwrite4: mtcr_pciconf_send_pci_cmd_int failed (OPERATIONAL error), after retry, when trying to access address_space: 0x%x at offset: 0x%x",
                           mf->address_space,
                           offset);
                return -1;
            }
            if (get_syndrome_code(mf, &syndrome_code) == ME_PCI_READ_ERROR)
            { /* OPERATIONAL failure after retry */
                MTCR_LOG_DEBUG("Reading syndrome failed, aborting");
                return -1;
            }
            else if (syndrome_code == ADDRESS_OUT_OF_RANGE)
            { /* LOGICAL failure after retry */
                MTCR_LOG_DEBUG(
                  "mtcr_pciconf_mwrite4: mtcr_pciconf_send_pci_cmd_int failed (syndrome is set and syndrome_code is ADDRESS_OUT_OF_RANGE), after retry, when trying to access address_space: 0x%x at offset: 0x%x",
                  mf->address_space,
                  offset);
                return -1;
            }
            else
            { /* LOGICAL and OPERATIONAL success after retry */
                MTCR_LOG_DEBUG("mtcr_pciconf_mwrite4: mtcr_pciconf_send_pci_cmd_int, after retry, successfully accessed address_space: 0x%x at offset: 0x%x", mf->address_space, offset);
                return 4;
            }
        }
        else
        { /* OPERATIONAL and LOGICAL success */
            return 4;
        }
    }

    return 4; /* OPERATIONAL and LOGICAL success (PCI VSC address_spaces not supported) */
}

static int block_op_pciconf(mfile* mf, unsigned int offset, u_int32_t* data, int length, int rw)
{
    int i;
    int rc = ME_OK;
    int wrote_or_read = length;

    if (length % 4)
    {
        return -1;
    }
    /* lock semaphore and set address space */
    rc = mtcr_pciconf_cap9_sem(mf, 1);
    if (rc)
    {
        return -1;
    }
    /* set address space */
    rc = mtcr_pciconf_set_addr_space(mf, mf->address_space);
    if (rc)
    {
        wrote_or_read = -1;
        goto cleanup;
    }

    for (i = 0; i < length; i += 4)
    {
        if (mtcr_pciconf_rw(mf, offset + i, &(data[(i >> 2)]), rw))
        {
            wrote_or_read = i;
            goto cleanup;
        }
    }
cleanup:
    mtcr_pciconf_cap9_sem(mf, 0);
    return wrote_or_read;
}

static int mread4_block_pciconf(mfile* mf, unsigned int offset, u_int32_t* data, int length)
{
    int bytes_read = block_op_pciconf(mf, offset, data, length, READ_OP);

    /* Support PCI space */
    if (VSEC_PXIR_SUPPORT(mf))
    {
        u_int8_t syndrome_code = 0;
        if (get_syndrome_code(mf, &syndrome_code) == ME_PCI_READ_ERROR)
        { /* OPERATIONAL failure before retry */
            MTCR_LOG_DEBUG("Reading syndrome failed. bytes_read: 0x%x", bytes_read);
        }
        else if (syndrome_code == ADDRESS_OUT_OF_RANGE)
        { /* LOGICAL failure */
            MTCR_LOG_DEBUG(
              "mread4_block_pciconf: block_op_pciconf failed (syndrome is set and syndrome_code is ADDRESS_OUT_OF_RANGE) when trying to access address_space: 0x%x at offset: 0x%x. bytes_read: 0x%x",
              mf->address_space,
              offset,
              bytes_read);

            swap_pci_address_space(mf);
            bytes_read = block_op_pciconf(mf, offset, data, length, READ_OP);

            if (get_syndrome_code(mf, &syndrome_code) == ME_PCI_READ_ERROR)
            { /* OPERATIONAL failure after retry */
                MTCR_LOG_DEBUG("Reading syndrome failed. bytes_read: 0x%x", bytes_read);
            }
            else if (syndrome_code == ADDRESS_OUT_OF_RANGE)
            { /* LOGICAL failure after retry */
                MTCR_LOG_DEBUG(
                  "mread4_block_pciconf: block_op_pciconf failed (syndrome is set and syndrome_code is ADDRESS_OUT_OF_RANGE) after retry. when trying to access address_space: 0x%x at offset: 0x%x. bytes_read: 0x%x",
                  mf->address_space,
                  offset,
                  bytes_read);
            }
        }
    }

    return bytes_read;
}

static int mwrite4_block_pciconf(mfile* mf, unsigned int offset, u_int32_t* data, int length)
{
    int bytes_written = block_op_pciconf(mf, offset, data, length, WRITE_OP);

    /* Support PCI space */
    if (VSEC_PXIR_SUPPORT(mf))
    {
        u_int8_t syndrome_code = 0;
        if (get_syndrome_code(mf, &syndrome_code) == ME_PCI_READ_ERROR)
        { /* OPERATIONAL failure before retry */
            MTCR_LOG_DEBUG("Reading syndrome failed. bytes_written: 0x%x", bytes_written);
        }
        else if (syndrome_code == ADDRESS_OUT_OF_RANGE)
        { /* LOGICAL failure */
            MTCR_LOG_DEBUG(
              "mwrite4_block_pciconf: block_op_pciconf failed (syndrome is set and syndrome_code is ADDRESS_OUT_OF_RANGE) when trying to access address_space: 0x%x at offset: 0x%x. bytes_written: 0x%x",
              mf->address_space,
              offset,
              bytes_written);

            swap_pci_address_space(mf);
            bytes_written = block_op_pciconf(mf, offset, data, length, READ_OP);

            if (get_syndrome_code(mf, &syndrome_code) == ME_PCI_READ_ERROR)
            { /* OPERATIONAL failure after retry */
                MTCR_LOG_DEBUG("Reading syndrome failed. bytes_written: 0x%x", bytes_written);
            }
            else if (syndrome_code == ADDRESS_OUT_OF_RANGE)
            { /* LOGICAL failure after retry */
                MTCR_LOG_DEBUG(
                  "mwrite4_block_pciconf: block_op_pciconf failed (syndrome is set and syndrome_code is ADDRESS_OUT_OF_RANGE) after retry. when trying to access address_space: 0x%x at offset: 0x%x. bytes_written: 0x%x",
                  mf->address_space,
                  offset,
                  bytes_written);
            }
        }
    }

    return bytes_written;
}

int mtcr_pciconf_mread4_old(mfile* mf, unsigned int offset, u_int32_t* value)
{
    ul_ctx_t* ctx = mf->ul_ctx;
    unsigned int new_offset = offset;
    int rc;

    if (ctx->wo_addr)
    {
        new_offset |= 0x1;
    }

    /* Mark the access non-posted so the device acknowledges it before responding on the data register.
     * A posted read lets the data register be sampled before the device fetched the value, returning stale data.
     * The 32b recovery gateway carries the flag on bit 1 so that bit 31 is free to carry address. */
    new_offset |= (mf->vsec_type == RECOVERY_VSC_32B) ? PCICONF_ADDR_NON_POSTED_MASK_32B : PCICONF_ADDR_NON_POSTED_MASK;

    /* adrianc: PCI registers always in le32 */
    offset = mft_cpu_to_le32(new_offset);
    rc = _flock_int(ctx->fdlock, LOCK_EX);
    if (rc)
    {
        goto pciconf_read_cleanup;
    }
    rc = pwrite(mf->fd, &offset, 4, mf->address_region_addr + PCICONF_ADDR_OFF);
    if (rc < 0)
    {
        perror("write offset");
        goto pciconf_read_cleanup;
    }
    if (rc != 4)
    {
        rc = 0;
        goto pciconf_read_cleanup;
    }

    rc = pread(mf->fd, value, 4, mf->address_region_addr + PCICONF_DATA_OFF);
    if (rc < 0)
    {
        perror("read value");
        goto pciconf_read_cleanup;
    }
    *value = mft_le32_to_cpu(*value);
    ;
pciconf_read_cleanup:
    if (_flock_int(ctx->fdlock, LOCK_UN))
    {
        return rc;
    }
    return rc;
}

/* Writes stay posted, unlike the non-posted read in mtcr_pciconf_mread4_old(): this gateway exposes no completion
 * status, so an acknowledgement would have no consumer, while a device that never acknowledges stalls the PCI
 * configuration write into a completion timeout - which is fatal to the host on the recovery flows this path serves. */
int mtcr_pciconf_mwrite4_old(mfile* mf, unsigned int offset, u_int32_t value)
{
    ul_ctx_t* ctx = mf->ul_ctx;
    int rc;

    value = mft_cpu_to_le32(value);
    offset = mft_cpu_to_le32(offset);
    rc = _flock_int(ctx->fdlock, LOCK_EX);
    if (rc)
    {
        goto pciconf_write_cleanup;
    }
    if (ctx->wo_addr)
    {
        rc = pwrite(mf->fd, &value, 4, mf->address_region_addr + PCICONF_DATA_OFF);
        if (rc < 0)
        {
            perror("write value");
            goto pciconf_write_cleanup;
        }
        if (rc != 4)
        {
            rc = 0;
            goto pciconf_write_cleanup;
        }
        rc = pwrite(mf->fd, &offset, 4, mf->address_region_addr + PCICONF_ADDR_OFF);
        if (rc < 0)
        {
            perror("write offset");
            goto pciconf_write_cleanup;
        }
    }
    else
    {
        rc = pwrite(mf->fd, &offset, 4, mf->address_region_addr + PCICONF_ADDR_OFF);
        if (rc < 0)
        {
            perror("write offset");
            goto pciconf_write_cleanup;
        }
        if (rc != 4)
        {
            rc = 0;
            goto pciconf_write_cleanup;
        }
        rc = pwrite(mf->fd, &value, 4, mf->address_region_addr + PCICONF_DATA_OFF);
        if (rc < 0)
        {
            perror("write value");
            goto pciconf_write_cleanup;
        }
    }
pciconf_write_cleanup:
    if (_flock_int(ctx->fdlock, LOCK_UN))
    {
        return rc;
    }
    return rc;
}

static int mtcr_pciconf_mclose(mfile* mf)
{
    unsigned int word;

    if (mf)
    {
        /* Adrianc: set address in PCI configuration space to be non-semaphore. */
        int rc = mread4_ul(mf, 0xf0014, &word);
        if (mf->fd > 0)
        {
            close(mf->fd);
        }
        if (mf->fwctl_fd > 0)
        {
            close(mf->fwctl_fd);
            mf->fwctl_fd = -1;
        }
        if (rc != 4)
        {
            return 1;
        }
    }

    return 0;
}

int space_to_cap_offset(int space)
{
    switch (space)
    {
        case AS_ICMD_EXT:
            return VCC_ICMD_EXT_SPACE_SUPPORTED;

        case AS_CR_SPACE:
            return VCC_CRSPACE_SPACE_SUPPORTED;

        case AS_ICMD:
            return VCC_ICMD_SPACE_SUPPORTED;

        case AS_NODNIC_INIT_SEG:
            return VCC_NODNIC_INIT_SEG_SPACE_SUPPORTED;

        case AS_EXPANSION_ROM:
            return VCC_EXPANSION_ROM_SPACE_SUPPORTED;

        case AS_ND_CRSPACE:
            return VCC_ND_CRSPACE_SPACE_SUPPORTED;

        case AS_SCAN_CRSPACE:
            return VCC_SCAN_CRSPACE_SPACE_SUPPORTED;

        case AS_SEMAPHORE:
            return VCC_SEMAPHORE_SPACE_SUPPORTED;

        case AS_MAC:
            return VCC_MAC_SPACE_SUPPORTED;

        case AS_PCI_ICMD:
            return VCC_PCI_ICMD_SPACE_SUPPORTED;

        case AS_PCI_CRSPACE:
            return VCC_PCI_CRSPACE_SPACE_SUPPORTED;

        case AS_PCI_ALL_ICMD:
            return VCC_PCI_ALL_ICMD_SPACE_SUPPORTED;

        case AS_PCI_SCAN_CRSPACE:
            return VCC_PCI_SCAN_CRSPACE_SPACE_SUPPORTED;

        case AS_PCI_GLOBAL_SEMAPHORE:
            return VCC_PCI_GLOBAL_SEMAPHORE_SPACE_SUPPORTED;

        default:
            return 0;
    }
}

/* Turning on the space capability bit in vsec_cap_mask iff */
/* space capability supported */
static int get_space_support_status(mfile* mf, u_int16_t space)
{
    int status = mtcr_pciconf_set_addr_space(mf, space) == ME_OK ? 1 : 0;

    mf->vsec_cap_mask |= (status << space_to_cap_offset(space));
    return status;
}

static void init_vsec_cap_mask(mfile* mf)
{
    get_space_support_status(mf, AS_ICMD);
    get_space_support_status(mf, AS_NODNIC_INIT_SEG);
    get_space_support_status(mf, AS_EXPANSION_ROM);
    get_space_support_status(mf, AS_ND_CRSPACE);
    get_space_support_status(mf, AS_SCAN_CRSPACE);
    get_space_support_status(mf, AS_MAC);
    get_space_support_status(mf, AS_ICMD_EXT);
    get_space_support_status(mf, AS_SEMAPHORE);
    get_space_support_status(mf, AS_CR_SPACE);
    get_space_support_status(mf, AS_PCI_ICMD);
    get_space_support_status(mf, AS_PCI_CRSPACE);
    get_space_support_status(mf, AS_PCI_ALL_ICMD);
    get_space_support_status(mf, AS_PCI_SCAN_CRSPACE);
    get_space_support_status(mf, AS_PCI_GLOBAL_SEMAPHORE);
    get_space_support_status(mf, AS_RECOVERY);
    mf->vsec_cap_mask |= (1 << VCC_INITIALIZED);
}

#ifdef ENABLE_VFIO
static int mtcr_vfio_device_open(mfile* mf, const char* name, unsigned domain, unsigned bus, unsigned dev, unsigned func)
{
    ul_ctx_t* ctx = mf->ul_ctx;
    u_int32_t vsec_type = 0;

    mf->fd = -1;
    mf->tp = MST_PCICONF;

    if (GetStartOffsets(domain, bus, dev, func, &mf->fd, &mf->vsec_addr, &mf->address_region_addr) != 0)
    {
            mtcr_set_last_err("%s", GetVFIOLastError());
            MTCR_LOG_AND_SET_ERROR("Failed to open %s over VFIO: could not resolve the VSEC offsets of %04x:%02x:%02x.%x",
                                   name, domain, bus, dev, func);
        return -1;
    }

    if (mf->vsec_addr)
    {
        MTCR_LOG_DEBUG("VSEC address: 0x%lx", mf->vsec_addr);
        MTCR_LOG_DEBUG("Address region address: 0x%lx", mf->address_region_addr);
        mf->vsec_addr += mf->address_region_addr;
        READ4_PCI(mf, &vsec_type, mf->vsec_addr, "read vsc type", return ME_PCI_READ_ERROR);
        mf->vsec_type = EXTRACT(vsec_type, MLX_VSC_TYPE_OFFSET, MLX_VSC_TYPE_LEN);
        MTCR_LOG_DEBUG("VSC type: 0x%x", mf->vsec_type);
        if (IS_FUNCTIONAL_VSC(mf->vsec_type))
        {
            MTCR_LOG_DEBUG("FUNCTIONAL VSC Supported");
            mf->functional_vsec_supp = 1;
        }

        init_vsec_cap_mask(mf);

        if (VSEC_SUPPORTED_UL(mf))
        {
            mf->address_space = AS_CR_SPACE;
            ctx->mread4 = mtcr_pciconf_mread4;
            ctx->mwrite4 = mtcr_pciconf_mwrite4;
            ctx->mread4_block = (f_mread4_block)mread4_block_pciconf;
            ctx->mwrite4_block = (f_mwrite4_block)mwrite4_block_pciconf;
        }

        mf->pxir_vsec_supp = 0;
        if ((mf->vsec_cap_mask & (1 << space_to_cap_offset(AS_PCI_CRSPACE))) && (mf->vsec_cap_mask & (1 << space_to_cap_offset(AS_PCI_ALL_ICMD))) &&
            (mf->vsec_cap_mask & (1 << space_to_cap_offset(AS_PCI_GLOBAL_SEMAPHORE))))
        {
            mf->pxir_vsec_supp = 1;
        }
        MTCR_LOG_DEBUG("mf->pxir_vsec_supp: %d", mf->pxir_vsec_supp);
    }
    else
    {
        ctx->wo_addr = is_wo_pciconf_gw(mf);
        MTCR_LOG_DEBUG("Write Only Address: %d", ctx->wo_addr);
        ctx->mread4 = mtcr_pciconf_mread4_old;
        ctx->mwrite4 = mtcr_pciconf_mwrite4_old;
        ctx->mread4_block = (f_mread4_block)mread_chunk_as_multi_mread4;
        ctx->mwrite4_block = (f_mwrite4_block)mwrite_chunk_as_multi_mwrite4;
    }

    if (init_dev_info_ul(mf, name, domain, bus, dev, func))
    {
            MTCR_LOG_AND_SET_ERROR("Failed to initialize the device info of %s (%04x:%02x:%02x.%x) opened over VFIO",
                                   name, domain, bus, dev, func);
        return -1;
    }

    return 0;
}
#endif /* ENABLE_VFIO */

bool is_cable_device(const char* name)
{
#ifdef CABLES_SUPPORT
    if (!name)
    {
        return false;
    }
    if (strlen(name) < sizeof(VMDL_DEVICE_STR))
    {
        return false;
    }
    if (strstr(name, VMDL_DEVICE_STR) != NULL)
    {
        return true;
    }
    if (strlen(name) < sizeof(CABLE_DEVICE_STR))
    {
        return false;
    }
    return strstr(name, CABLE_DEVICE_STR) != NULL;
#else
    (void)name;
    return false;
#endif
}

int get_cable_port(const char* name)
{
#ifdef CABLES_SUPPORT
    const char* dev_str = CABLE_DEVICE_STR;
    char* cable_name_ptr = strstr(name, dev_str);
    if (!cable_name_ptr)
    {
        dev_str = VMDL_DEVICE_STR;
        cable_name_ptr = strstr(name, dev_str);
    }

    if (cable_name_ptr)
    {
        char* endptr;
        int port = strtol(cable_name_ptr + strlen(dev_str), &endptr, 10);
        if ((*endptr != '\0') || (port < 0))
        {
            MTCR_LOG_DEBUG("Invalid cable port: %s", name);
            return -1;
        }
        return port;
    }
    return -1;
#else
    (void)name;
    return -1;
#endif
}

static int mtcr_pciconf_open(mfile* mf, const char* name, u_int32_t adv_opt)
{
    ul_ctx_t* ctx = mf->ul_ctx;
    u_int32_t vsec_type = 0;

    mf->functional_vsec_supp = 0;

    mf->fd = -1;
    mf->fd = open(name, O_RDWR | O_SYNC);
    if (mf->fd < 0)
    {
        return -1;
    }

    mf->tp = MST_PCICONF;

    mf->vsec_addr = pci_find_capability(mf, CAP_ID);
    if (mf->vsec_addr)
    {
        READ4_PCI(mf, &vsec_type, mf->vsec_addr, "read vsc type", return ME_PCI_READ_ERROR);
        mf->vsec_type = EXTRACT(vsec_type, MLX_VSC_TYPE_OFFSET, MLX_VSC_TYPE_LEN);
        MTCR_LOG_DEBUG("VSC type: 0x%x at config space offset 0x%lx", mf->vsec_type, mf->vsec_addr);
        if (IS_FUNCTIONAL_VSC(mf->vsec_type))
        {
            MTCR_LOG_DEBUG("FUNCTIONAL VSC Supported");
            mf->functional_vsec_supp = 1;

            /* check if the needed spaces are supported */
            if (adv_opt & Clear_Vsec_Semaphore)
            {
                mtcr_pciconf_cap9_sem(mf, 0);
            }
            if (mtcr_pciconf_cap9_sem(mf, 1))
            {
                    MTCR_LOG_AND_SET_ERROR("Failed to take the VSC semaphore while opening %s", name);
                close(mf->fd);
                errno = EBUSY;
                return -1;
            }

            init_vsec_cap_mask(mf);

            mtcr_pciconf_cap9_sem(mf, 0);

            if (VSEC_SUPPORTED_UL(mf))
            {
                mf->address_space = AS_CR_SPACE;
                ctx->mread4 = mtcr_pciconf_mread4;
                ctx->mwrite4 = mtcr_pciconf_mwrite4;
                ctx->mread4_block = (f_mread4_block)mread4_block_pciconf;
                ctx->mwrite4_block = (f_mwrite4_block)mwrite4_block_pciconf;
            }
            else
            {
                mf->functional_vsec_supp = 0;
            }

            mf->pxir_vsec_supp = 0;
            if ((mf->vsec_cap_mask & (1 << space_to_cap_offset(AS_PCI_CRSPACE))) && (mf->vsec_cap_mask & (1 << space_to_cap_offset(AS_PCI_ALL_ICMD))) &&
                (mf->vsec_cap_mask & (1 << space_to_cap_offset(AS_PCI_GLOBAL_SEMAPHORE))))
            {
                mf->pxir_vsec_supp = 1;
            }
            MTCR_LOG_DEBUG("MTCR_UL: mtcr_pciconf_open: mf->pxir_vsec_supp: %d", mf->pxir_vsec_supp);
        }
    }
    if (!mf->functional_vsec_supp)
    {
        ctx->wo_addr = is_wo_pciconf_gw(mf);
        MTCR_LOG_DEBUG("Write Only Address: %d", ctx->wo_addr);
        ctx->mread4 = mtcr_pciconf_mread4_old;
        ctx->mwrite4 = mtcr_pciconf_mwrite4_old;
        ctx->mread4_block = (f_mread4_block)mread_chunk_as_multi_mread4;
        ctx->mwrite4_block = (f_mwrite4_block)mwrite_chunk_as_multi_mwrite4;
    }
    ctx->mclose = mtcr_pciconf_mclose;

#ifdef CABLES_SUPPORT
    if (is_cable_device(mf->dev_name))
    {
        int cable_port = get_cable_port(mf->dev_name);
        if ((cable_port != -1) && (mcables_open(mf, cable_port) != 0))
        {
            MTCR_LOG_DEBUG("Failed to open cable device: %s", mf->dev_name);
            return -1;
        }
    }
#endif

#if defined(__linux__) && !defined(__VMKERNEL_UW_NATIVE__)
    /* Route PRM access through fwctl when mstflint.conf allows it and the device exposes one. The access type stays
     * pciconf so CR space keeps using VSEC, and maccess_reg() falls back to it when fwctl fails
     * unless the paths in mstflint.conf exclude VSEC for PRM. */
    {
        unsigned domain = 0, bus = 0, dev = 0, func = 0;
        if (access_mode_allows_fwctl(ctx->access_mode) &&
            _extract_dbdf_from_full_name(name, &domain, &bus, &dev, &func) == 0)
        {
            open_fwctl_dev(mf, domain, (u_int8_t)bus, (u_int8_t)dev, (u_int8_t)func);
        }
    }
#endif

    return 0;
}
#else  /* if CONFIG_ENABLE_PCICONF */
static int mtcr_pciconf_open(mfile* mf, const char* name, u_int32_t adv_opt)
{
    return -1;
}
#endif /* if CONFIG_ENABLE_PCICONF */

/* */
/* IN-BAND ACCESS FUNCTIONS */
/* */

static int mtcr_inband_open(mfile* mf, const char* name)
{
#ifndef NO_INBAND
    ul_ctx_t* ctx = mf->ul_ctx;
    mf->tp = MST_IB;
    mf->flags |= MDEVS_IB;
    ctx->mread4 = mib_read4;
    ctx->mwrite4 = mib_write4;
    ctx->mread4_block = (f_mread4_block)mib_readblock;
    ctx->mwrite4_block = (f_mwrite4_block)mib_writeblock;
    ctx->maccess_reg = mib_acces_reg_mad;
    ctx->mclose = mib_close;
    char* p;
    if (((p = strstr(name, "ibdr-")) != 0) || ((p = strstr(name, "iblid-")) != 0) || ((p = strstr(name, "lid-")) != 0))
    {
        return mib_open(p, mf, 0);
    }
    else
    {
        return -1;
    }

#else
    (void)name;
    (void)mf;
    errno = ENOSYS;
    return -1;
#endif
}

/* Forced I2C address. Declared unconditionally in mtcr.h and consumed by the
 * remote path, so the storage and its accessors live outside ENABLE_MST_DEV_I2C
 * even though only the i2c backend below acts on the value. */
static int force_i2c_address = -1;

void set_force_i2c_address(int i2c_address)
{
    force_i2c_address = i2c_address;
}

int get_force_i2c_address(void)
{
    return force_i2c_address;
}

#ifdef ENABLE_MST_DEV_I2C
/* split the data into 64 byte chunks and read each chunk. */
int mtcr_i2c_mread_chunks(mfile* mf, unsigned int offset, void* data, int length)
{
    u_int8_t addr_width = 0;
    int left_size = 0;
    int bytes = 0;
    void* dest_ptr = data;
    int bytes_read = length;
    int chunk_size = MAX_TRANS_SIZE;

    for (left_size = length; left_size > 0; left_size -= chunk_size)
    {
        int toread;
        toread = (left_size >= chunk_size) ? chunk_size : left_size;
        bytes = mread_i2c_chunk(mf, offset, dest_ptr, toread);
        if (bytes != toread)
        {
            bytes_read = length - left_size;
            break;
        }

        offset += chunk_size;
        dest_ptr += chunk_size;
    }

    if (bytes_read != length)
    {
        MTCR_LOG_DEBUG("mtcr_i2c_mread_chunks: address: 0x%06x num_bytes attempted to read: %d bytes_read: %d", offset, length, bytes_read);
    }
    return bytes_read;
}

int mread_i2c_chunk(mfile* mf, unsigned int offset, void* data, int length)
{
    u_int8_t addr_width = 0;

    mget_i2c_addr_width(mf, &addr_width);

    int rc = mread_i2cblock(mf, mf->i2c_secondary, addr_width, offset, data, length);

    if (rc != length)
    {
        return rc; /* The value the ioctl which failed returned. */
    }

    fix_endianness((u_int32_t*)data, length, 1);
    return length;
}

/* split the data to chunks of 32 bytes and write each chunk. */
int mtcr_i2c_mwrite_chunks(mfile* mf, unsigned int offset, void* data, int length)
{
    int chunk_size;
    int left_size;
    int bytes;
    void* dest_ptr = data;
    int bytes_written = length;

    chunk_size = MAX_CHUNK_SIZE;

    for (left_size = length; left_size > 0; left_size -= chunk_size)
    {
        int towrite;
        towrite = (left_size >= chunk_size) ? chunk_size : left_size;
        bytes = mwrite_i2c_chunk(mf, offset, dest_ptr, towrite);
        if (bytes != towrite)
        {
            bytes_written = length - left_size;
            break;
        }

        offset += chunk_size;
        dest_ptr += chunk_size;
    }

    if (bytes_written != length)
    {
        MTCR_LOG_DEBUG("mtcr_i2c_mwrite_chunks: address: 0x%06x num_bytes attempted to write: %d bytes_written: %d", offset, length, bytes_written);
    }

    return bytes_written;
}

int mwrite_i2c_chunk(mfile* mf, unsigned int offset, void* data, int length)
{
    fix_endianness((u_int32_t*)data, length, 1);

    u_int8_t addr_width = 0;

    mget_i2c_addr_width(mf, &addr_width);

    int rc = mwrite_i2cblock(mf, mf->i2c_secondary, addr_width, offset, data, length);

    if (rc != length)
    {
        return rc; /* The value the ioctl which failed returned. */
    }
    return length;
}

void fix_endianness(u_int32_t* buf, int len, int be_mode)
{
    int i;

    for (i = 0; i < (len / 4); ++i)
    {
        if (be_mode)
        {
            /* printf("-D- before: buf[%d] = %#x\n", i, buf[i]); */
            buf[i] = mft_be32_to_cpu(buf[i]);
            /* printf("-D- before: buf[%d] = %#x\n", i, buf[i]); */
        }
        else
        {
            /* printf("-D- before: buf[%d] = %#x\n", i, buf[i]); */
            buf[i] = mft_cpu_to_be32(buf[i]);
            /* printf("-D- before: buf[%d] = %#x\n", i, buf[i]); */
        }
    }
}

static int prepare_i2c_buf(void* maddr, DType dtype, u_int32_t offset)
{
    switch (dtype)
    {
        case MST_TAVOR:
        {
            u_int32_t offs = __cpu_to_be32(offset);
            memcpy(maddr, &offs, 4);
            return 4;
        }

        case MST_GAMLA:
        {
            u_int16_t offs = offset & 0xffff;
            offs = __cpu_to_be16(offs);
            memcpy(maddr, &offs, 2);
            return 2;
        }

        case MST_DIMM:
        {
            u_int8_t offs1 = offset & 0xff;
            memcpy(maddr, &offs1, 1);
            return 1;
        }

        default:
            return 0;
    }
}

static inline int prepare_i2c_data(unsigned char* buf, DType dtype, u_int32_t offset, void* data, int data_length)
{
    int len;

    len = prepare_i2c_buf(buf, dtype, offset);
    memcpy(buf + len, data, data_length);
    return data_length + len;
}

int mtcr_i2c_mread4(mfile* mf, unsigned int offset, u_int32_t* value)
{
    int bytes_read = 4; /* Indicates success */
    struct i2c_rdwr_ioctl_data i2c_rdwr;
    struct i2c_msg i2c_msg[2];
    char maddr[4];
    char data[4];

    i2c_msg[0].addr = mf->i2c_secondary;
    i2c_msg[0].flags = 0;
    i2c_msg[0].buf = (unsigned char*)(&maddr[0]);
    i2c_msg[1].addr = mf->i2c_secondary;
    i2c_msg[1].flags = I2C_M_RD;
    i2c_msg[1].len = 4;
    i2c_msg[1].buf = (unsigned char*)data;
    i2c_rdwr.msgs = i2c_msg;
    i2c_rdwr.nmsgs = 2;

    i2c_msg[0].len = prepare_i2c_buf(maddr, mf->dtype, offset);

    if (!i2c_msg[0].len)
    {
        i2c_msg[0].flags = I2C_M_RD;
        i2c_msg[0].len = 4;
        i2c_msg[0].buf = (unsigned char*)data;
        i2c_rdwr.nmsgs = 1;
    }
    int int_rc = ioctl(mf->fd, I2C_RDWR, &i2c_rdwr);

    if (int_rc < 0)
    {
        bytes_read = -1;
        MTCR_LOG_DEBUG("function: %s. I2C ioctl failed: %s", __FUNCTION__, strerror(errno));
    }
    BYTES_TO_DWORD_BE(value, data);

    MTCR_LOG_DEBUG("mtcr_i2c_mread4: mf->i2c_secondary: 0x%x offset: 0x%x. value: 0x%x. bytes_read: %d", mf->i2c_secondary, offset, value, bytes_read);

    return bytes_read;
}

int mtcr_i2c_mwrite4(mfile* mf, unsigned int offset, u_int32_t value)
{
    int bytes_written = 4; /* Indicates success */
    struct i2c_rdwr_ioctl_data i2c_rdwr;
    struct i2c_msg i2c_msg[1];
    unsigned char data[8]; /* Buffer for I2C data */

    memset(data, 0, sizeof(data));

    i2c_msg[0].addr = mf->i2c_secondary; /* Device address */
    i2c_msg[0].flags = 0;                /* Write operation */
    i2c_msg[0].buf = data;               /* Pointer to the data buffer */

    value = __cpu_to_be32(value);
    int len = prepare_i2c_data(data, mf->dtype, offset, &value, sizeof(value));

    i2c_msg[0].len = len;

    /* Set up the ioctl structure */
    i2c_rdwr.msgs = i2c_msg;
    i2c_rdwr.nmsgs = 1;

    int int_rc = ioctl(mf->fd, I2C_RDWR, &i2c_rdwr);

    if (int_rc < 0)
    {
        bytes_written = -1;
        MTCR_LOG_DEBUG("function: %s. I2C ioctl failed: %s", __FUNCTION__, strerror(errno));
        return bytes_written;
    }

    MTCR_LOG_DEBUG("mtcr_i2c_mwrite4: mf->i2c_secondary: 0x%x offset: 0x%x. value: 0x%x. bytes_written: %d", mf->i2c_secondary, offset, value, bytes_written);

    return bytes_written;
}

/* reads up to 64 bytes */
int mread_i2cblock(mfile* mf, unsigned char i2c_secondary, u_int8_t addr_width, unsigned int offset, void* data, int length)
{
    int rc;

    if (length > MAX_TRANS_SIZE)
    {
        errno = EINVAL;
        return -1;
    }

    if (mset_i2c_addr_width(mf, addr_width))
    {
        errno = EINVAL;
        return -1;
    }
    mf->i2c_secondary = i2c_secondary;

    char maddr[4];
    struct i2c_rdwr_ioctl_data i2c_rdwr;
    struct i2c_msg i2c_msg[2];

    i2c_msg[0].addr = mf->i2c_secondary;
    i2c_msg[0].flags = 0;
    i2c_msg[0].buf = (unsigned char*)&maddr[0];
    i2c_msg[1].addr = mf->i2c_secondary;
    i2c_msg[1].flags = I2C_M_RD;
    i2c_msg[1].len = length;
    i2c_msg[1].buf = (unsigned char*)data;
    i2c_rdwr.msgs = i2c_msg;
    i2c_rdwr.nmsgs = 2;
    i2c_msg[0].len = prepare_i2c_buf(maddr, mf->dtype, offset);

    if (!i2c_msg[0].len)
    {
        i2c_msg[0].flags = I2C_M_RD;
        i2c_msg[0].len = length;
        i2c_msg[0].buf = (unsigned char*)data;
        i2c_rdwr.nmsgs = 1;
    }
    rc = ioctl(mf->fd, I2C_RDWR, &i2c_rdwr);
    if (rc < 0)
    {
        MTCR_LOG_DEBUG("function: %s. I2C ioctl failed: %s", __FUNCTION__, strerror(errno));
        return rc;
    }
    return length;
}

/* writes up to 64 bytes */
int mwrite_i2cblock(mfile* mf, unsigned char i2c_secondary, u_int8_t addr_width, unsigned int offset, void* data, int length)
{
    int rc;

    if (length > MAX_TRANS_SIZE)
    {
        errno = EINVAL;
        return -1;
    }

    if (mset_i2c_addr_width(mf, addr_width))
    {
        errno = EINVAL;
        return -1;
    }
    mf->i2c_secondary = i2c_secondary;

    struct i2c_rdwr_ioctl_data i2c_rdwr;
    struct i2c_msg i2c_msg[1];
    unsigned char buf[64 + 4];

    i2c_msg[0].addr = mf->i2c_secondary;
    i2c_msg[0].flags = 0;
    i2c_msg[0].buf = buf;
    i2c_rdwr.msgs = i2c_msg;
    i2c_rdwr.nmsgs = 1;

    i2c_msg[0].len = prepare_i2c_data(buf, mf->dtype, offset, data, length);

    rc = ioctl(mf->fd, I2C_RDWR, &i2c_rdwr);
    if (rc < 0)
    {
        MTCR_LOG_DEBUG("function: %s. I2C ioctl failed: %s", __FUNCTION__, strerror(errno));
        return rc;
    }

    return length;
}

void safe_free(mfile** pmf)
{
    if ((*pmf) != NULL)
    {
        free(*pmf);
        (*pmf) = NULL;
    }
}

static int mtcr_i2c_open(mfile* mf, const char* name)
{
    char name_buf[512];
    memset(name_buf, 0, sizeof(name_buf));
    ul_ctx_t* ctx = mf->ul_ctx;

    mf->tp = MST_DEV_I2C;
    mf->dtype = MST_TAVOR; /* In MFT devices are opened as MST_TAVOR, this is to ensure correct address_width for the I2C transactions. */
    mf->flags |= MDEVS_DEV_I2C;
    mf->i2c_secondary = 0x48; /* Livefish devices and non-secure generation functional devices. */

    ctx->mread4 = mtcr_i2c_mread4;
    ctx->mwrite4 = mtcr_i2c_mwrite4;
    ctx->mread4_block = (f_mread4_block)mtcr_i2c_mread_chunks;
    ctx->mwrite4_block = (f_mwrite4_block)mtcr_i2c_mwrite_chunks;

    if (is_cable_device(mf->dev_name))
    {
        snprintf(name_buf, sizeof(name_buf), "/dev/%s", name);
        char *p = strchr(name_buf, '_');
        *p = '\0';
        name = name_buf;
    }

    if ((mf->fd = open(name, O_RDWR | O_SYNC)) < 0)
    {
        MTCR_LOG_DEBUG("mtcr_i2c_open: failed to open %s: %s", name, strerror(errno));
        return -1;
    }

    /* Support functional devices from secure generation (CX7, Quantum2 and above) */
    if (!is_cable_device(mf->dev_name) && change_i2c_secondary_address(mf, mf->dtype))
    {
        MTCR_LOG_DEBUG("mtcr_i2c_open: failed to determine i2c secondary address");
        return -1;
    }

    return 0;
}

u_int32_t secured_devices[] = {
  DeviceConnectX7_HwId,          DeviceConnectX8_HwId, DeviceConnectX9_HwId, DeviceConnectX8_Pure_PCIe_Switch_HwId, DeviceQuantum2_HwId, DeviceQuantum3_HwId, DeviceConnectX9_Pure_PCIe_Switch_HwId,
  DeviceNVLink6_Switch_HwId};

#define SECURED_DEVICE_ID_TABLE_SIZE (sizeof(secured_devices) / sizeof(u_int32_t))

u_int32_t supported_device_ids[] = {DeviceSpectrum_HwId,
                                    DeviceConnectX4_HwId,
                                    DeviceConnectX4LX_HwId,
                                    DeviceConnectX5_HwId,
                                    DeviceConnectX6_HwId,
                                    DeviceConnectX6DX_HwId,
                                    DeviceConnectX6LX_HwId,
                                    DeviceConnectX7_HwId,
                                    DeviceConnectX8_HwId,
                                    DeviceBlueField_HwId,
                                    DeviceBlueField2_HwId,
                                    DeviceBlueField3_HwId,
                                    DeviceBlueField4_HwId,
                                    DeviceCableQSFP_HwId,
                                    DeviceCableQSFPaging_HwId,
                                    DeviceCableCMIS_HwId,
                                    DeviceCableCMISPaging_HwId,
                                    DeviceCableSFP_HwId,
                                    DeviceCableSFP51_HwId,
                                    DeviceCableSFP51Paging_HwId,
                                    DeviceSpectrum2_HwId,
                                    DeviceQuantum2_HwId,
                                    DeviceQuantum3_HwId,
                                    DeviceNVLink6_Switch_HwId,
                                    DeviceArdbeg_HwId,
                                    DeviceBaritone_HwId,
                                    DeviceMenhit_HwId,
                                    DeviceArcusPTC_HwId,
                                    DeviceArcusP_HwId,
                                    DeviceArcusE_HwId,
                                    DeviceSecureHost_HwId,
                                    DeviceSpectrum3_HwId,
                                    DeviceSpectrum4_HwId,
                                    DeviceSpectrum5_HwId,
                                    DeviceSpectrum6_HwId,
                                    DeviceGB100_HwId,
                                    DeviceGR100_HwId,
                                    DeviceGR150_HwId,
                                    DeviceConnectX8_Pure_PCIe_Switch_HwId,
                                    DeviceConnectX9_HwId,
                                    DeviceConnectX9_Pure_PCIe_Switch_HwId};
#define SUPPORTED_DEVICE_ID_TABLE_SIZE (sizeof(supported_device_ids) / sizeof(u_int32_t))

int is_supported_device_id(u_int16_t dev_id)
{
    int counter;

    for (counter = 0; counter < SUPPORTED_DEVICE_ID_TABLE_SIZE; counter++)
    {
        if (supported_device_ids[counter] == dev_id)
        {
            return 1;
        }
    }
    return 0;
}

int is_secure_debug_access(u_int32_t dev_id)
{
    int counter;

    for (counter = 0; counter < SECURED_DEVICE_ID_TABLE_SIZE; counter++)
    {
        if (secured_devices[counter] == dev_id)
        {
            return 1;
        }
    }
    return 0;
}

int try_to_read_secure_device(mfile* mf)
{
#if !defined(__VMKERNEL_UW_NATIVE__)
    u_int32_t dev_id_0x47 = 0;

    mf->i2c_secondary = 0x47;

    if (read_device_id(mf, &dev_id_0x47) != 4)
    {
        return 1;
    }

    if (!is_secure_debug_access(dev_id_0x47))
    {
        return 1;
    }

    MTCR_LOG_DEBUG("I2C secondary set to 0x47");

#endif

    return 0;
}

int change_i2c_secondary_address(mfile* mf, DType dtype)
{
#if !defined(__VMKERNEL_UW_NATIVE__)
    u_int32_t dev_id_0x48 = 0xffff;
    u_int32_t dev_id_0x47 = 0xffff;
    int counter = 0;

    switch (mf->tp)
    {
        case MST_DEV_I2C:
            break;

        default:
            return 0;
    }

    if (force_i2c_address != -1)
    {
        mf->i2c_secondary = force_i2c_address;
        return 0;
    }

    MTCR_LOG_DEBUG("trying to read from 0x48 to make sure this is the correct secondary address");
    if (read_device_id(mf, &dev_id_0x48) != 4)
    {
        return 1;
    }

    if (!is_supported_device_id(dev_id_0x48))
    {
        MTCR_LOG_DEBUG("Not supported device, trying to read from 0x47");
        return try_to_read_secure_device(mf);
    }

    if (!is_secure_debug_access(dev_id_0x48))
    {
        return 0;
    }

    mf->i2c_secondary = 0x47;
    MTCR_LOG_DEBUG("I2C secondary set to 0x47");

    if (read_device_id(mf, &dev_id_0x47) != 4)
    {
        return 1;
    }

    if (dev_id_0x48 == dev_id_0x47)
    {
        return 0;
    }

    do
    {
        if (counter == 100)
        {
            return 1;
        }
        counter++;
        msleep(10);

        if (read_device_id(mf, &dev_id_0x47) != 4)
        {
            return 1;
        }
    } while (dev_id_0x48 != dev_id_0x47);

    return 0;
#endif /* if !defined(__VMKERNEL_UW_NATIVE__) */

    return 0;
}
#endif /* ifdef ENABLE_MST_DEV_I2C */

// RDMA device name to PCI address
// Returns 0 on success with domain/bus/dev/func populated, -1 on failure.
// RDMA name could be any name, user can set it using "rdma dev set <rdma_name> <new_name>"
static int mtcr_resolve_rdma_device_pci(const char* name, unsigned* domain, unsigned* bus, unsigned* dev, unsigned* func)
{
    char mbuf[4048] = {0};
    char pbuf[4048] = {0};
    char* base;
    int r, scnt;

    r = snprintf(mbuf, sizeof(mbuf) - 1, "/sys/class/infiniband/%s/device", name);
    if ((r <= 0) || (r >= (int)sizeof(mbuf)))
    {
        return -1;
    }

    r = readlink(mbuf, pbuf, sizeof(pbuf) - 1);
    if (r < 0)
    {
        MTCR_LOG_DEBUG("Unable to read link %s: %s", mbuf, strerror(errno));
        return -1;
    }
    pbuf[r] = '\0';

    base = basename(pbuf);
    if (!base)
    {
        return -1;
    }

    scnt = sscanf(base, "%8x:%x:%x.%x", domain, bus, dev, func);
    if (scnt != 4)
    {
        return -1;
    }

    return 0;
}

/* Network interface name to PCI address.
 * Returns 0 on success with domain/bus/dev/func populated, -1 on failure.
 */
static int mtcr_resolve_net_device_pci(const char* name, unsigned* domain, unsigned* bus, unsigned* dev, unsigned* func)
{
    char mbuf[4048] = {0};
    char pbuf[4048] = {0};
    char* base;
    int r, scnt;

    r = snprintf(mbuf, sizeof(mbuf) - 1, "/sys/class/net/%s/device", name);
    if ((r <= 0) || (r >= (int)sizeof(mbuf)))
    {
        fprintf(stderr, "Unable to print device name %s\n", name);
        return -1;
    }

    r = readlink(mbuf, pbuf, sizeof(pbuf) - 1);
    if (r < 0)
    {
        return -1;
    }
    pbuf[r] = '\0';

    base = basename(pbuf);
    if (!base)
    {
        return -1;
    }

    scnt = sscanf(base, "%x:%x:%x.%x", domain, bus, dev, func);
    if (scnt != 4)
    {
        return -1;
    }

    return 0;
}

static MType mtcr_parse_name(const char* name, int* force, unsigned* domain_p, unsigned* bus_p, unsigned* dev_p, unsigned* func_p)
{
    unsigned my_domain = 0;
    unsigned my_bus;
    unsigned my_dev;
    unsigned my_func;
    int scnt;
    int force_config = 0;
    char config[] = "/config";
    char resource0[] = "/resource0";
    char procbuspci[] = "/proc/bus/pci/";
    char driver_cr_name[40];
    char driver_conf_name[40];
    unsigned len = strlen(name);
    unsigned tmp;
#ifdef ENABLE_VFIO
    int is_vfio = strstr(name, "vfio-") != NULL;
#else
    int is_vfio = 0;
    (void)is_vfio;
#endif

    /* "<host>:<port>,<device>" - served by a remote mstserver. Checked first:
     * the remote device part may itself look like a local name. */
    if (mtcr_remote_is_remote_name(name))
    {
        *force = 1;
        return MST_REMOTE;
    }

    if (strstr(name, "fwctl"))
    {
        return MST_FWCTL_CONTROL_DRIVER;
    }

    if ((sscanf(name, "lid-%x", &tmp) == 1) || (sscanf(name, "ibdr-%x", &tmp) == 1) || (strstr(name, "lid-") != 0) || (strstr(name, "ibdr-") != 0))
    {
        *force = 1;
        return MST_IB;
    }

    if ((strstr(name, "/dev/nvidia") != 0))
    {
        *force = 0;
        return MST_NVML;
    }

#ifdef ENABLE_MST_DEV_I2C
    if (!strncmp(name, "/dev/i2c-", strlen("/dev/i2c-")) || !strncmp(name, "i2c-", strlen("i2c-")))
    {
        *force = 0;
        return MST_DEV_I2C;
    }
#endif

#ifdef ENABLE_VFIO
    if (is_vfio)
    {
        scnt = sscanf(name, "vfio-%8x:%x:%x.%x", &my_domain, &my_bus, &my_dev, &my_func);
        if (scnt != 4)
        {
            my_domain = 0;
            scnt = sscanf(name, "vfio-%x:%x.%x", &my_bus, &my_dev, &my_func);
            if (scnt != 3)
            {
                return MST_ERROR;
            }
        }

        *domain_p = my_domain;
        *bus_p = my_bus;
        *dev_p = my_dev;
        *func_p = my_func;
        return MST_VFIO_DEVICE;
    }

    if (CheckifKernelLockdownIsEnabled() && CheckifVfioPciDriverIsLoaded())
    {
        scnt = sscanf(name, "%8x:%x:%x.%x", &my_domain, &my_bus, &my_dev, &my_func);
        if (scnt != 4)
        {
            my_domain = 0;
            scnt = sscanf(name, "%x:%x.%x", &my_bus, &my_dev, &my_func);
        }

        if (scnt == 4 || scnt == 3)
        {
            *domain_p = my_domain;
            *bus_p = my_bus;
            *dev_p = my_dev;
            *func_p = my_func;
            return MST_VFIO_DEVICE;
        }
    }
#endif /* ENABLE_VFIO */

    if ((len >= sizeof config) && !strcmp(config, name + len + 1 - sizeof config))
    {
        *force = 1;
        return MST_PCICONF;
    }

    if ((len >= sizeof resource0) && !strcmp(resource0, name + len + 1 - sizeof resource0))
    {
        *force = 1;
        return MST_PCI;
    }

    if (!strncmp(name, "/proc/bus/pci/", sizeof procbuspci - 1))
    {
        *force = 1;
        return MST_PCICONF;
    }

    if (!strncmp(name, NET_DEV_PREFIX, strlen(NET_DEV_PREFIX)) &&
        mtcr_resolve_net_device_pci(name + strlen(NET_DEV_PREFIX), &my_domain, &my_bus, &my_dev, &my_func) == 0)
    {
        force_config = 1;
        goto name_parsed;
    }

    scnt = sscanf(name, "%x:%x.%x", &my_bus, &my_dev, &my_func);
    if (scnt == 3)
    {
        force_config = check_force_config(my_domain, my_bus, my_dev, my_func);
        goto name_parsed;
    }

    scnt = sscanf(name, "%8x:%x:%x.%x", &my_domain, &my_bus, &my_dev, &my_func);
    if (scnt == 4)
    {
        force_config = check_force_config(my_domain, my_bus, my_dev, my_func);
        goto name_parsed;
    }

    scnt = sscanf(name, "pciconf-%x:%x.%x", &my_bus, &my_dev, &my_func);
    if (scnt == 3)
    {
        force_config = 1;
        goto name_parsed;
    }

    scnt = sscanf(name, "pciconf-%8x:%x:%x.%x", &my_domain, &my_bus, &my_dev, &my_func);
    if (scnt == 4)
    {
        force_config = 1;
        goto name_parsed;
    }

    if (mtcr_resolve_rdma_device_pci(name, &my_domain, &my_bus, &my_dev, &my_func) == 0)
    {
        force_config = 1;
        goto name_parsed;
    }

    fprintf(stderr, "Unable to parse device name %s\n", name);
    errno = EINVAL;
    return MST_ERROR;

name_parsed:
    *domain_p = my_domain;
    *bus_p = my_bus;
    *dev_p = my_dev;
    *func_p = my_func;
    *force = 0;

    sprintf(driver_conf_name, DRIVER_CONF_NAME, my_domain, my_bus, my_dev, my_func);
    sprintf(driver_cr_name, DRIVER_CR_NAME, my_domain, my_bus, my_dev, my_func);

    if (access(driver_cr_name, F_OK) != -1)
    {
        return MST_DRIVER_CR;
    }

    if (access(driver_conf_name, F_OK) != -1)
    {
        return MST_DRIVER_CONF;
    }

#ifdef __aarch64__
    /* on ARM processors MMAP not supported */
    (void)force_config;
    return MST_PCICONF;
#else
    if (force_config)
    {
        return MST_PCICONF;
    }
    return MST_PCI;
#endif
}
#endif /* if CONFIG_ENABLE_MMAP */

int mread4_block_ul(mfile* mf, unsigned int offset, u_int32_t* data, int byte_len)
{
    ul_ctx_t* ctx = mf->ul_ctx;

    return ctx->mread4_block(mf, offset, data, byte_len);
}

int mwrite4_block_ul(mfile* mf, unsigned int offset, u_int32_t* data, int byte_len)
{
    ul_ctx_t* ctx = mf->ul_ctx;

    return ctx->mwrite4_block(mf, offset, data, byte_len);
}

int msw_reset_ul(mfile* mf)
{
#ifndef NO_INBAND
    switch (mf->tp)
    {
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

int mhca_reset_ul(mfile* mf)
{
    (void)mf;
    errno = ENOTSUP;
    return -1;
}

static long supported_dev_ids[] = {0x1003, /* Connect-X3 */
                                   0x1007, /* Connect-X3Pro */
                                   0x1011, /* Connect-IB */
                                   0x1013, /* Connect-X4 */
                                   0x1015, /* Connect-X4Lx */
                                   0x1017, /* Connect-X5 */
                                   0x1019, /* Connect-X5Ex */
                                   0x101b, /* Connect-X6 */
                                   0x101d, /* Connect-X6DX */
                                   0x101f, /* Connect-X6LX */
                                   0x1021, /* Connect-X7 */
                                   0x1023, /* Connect-X8 */
                                   0x1025, /* Connect-X9 */
                                   0xcb84, /* Spectrum */
                                   0xd2f2, /* Quantum2 */
                                   0xcf6c, /* Spectrum2 */
                                   0xa2d2, /* MT416842 Family BlueField integrated ConnectX-5 network controller */
                                   0xa2d6, /* MT42822 Family BlueField2 integrated ConnectX-6DX network controller */
                                   0xa2dc, /* MT43244 Family BlueField3 integrated ConnectX-7 network controller */
                                   0xa2df, // BF4 Family BlueField4 Network Controller
                                   0xcf70, /* Spectrum3 */
                                   0xcf80, /* Spectrum4 */
                                   0xcf82, /* Spectrum5 */
                                   0xcf84, /* Spectrum6 */
                                   0x1976, /* Schrodinger */
                                   0x1979, /* Freysa */
                                   0x197d, /* Connect-X8 Bridge */
                                   0x197e, /* Connect-X9 Bridge */
                                   0x2900, /* GB100 */
                                   0x3000, /* GR100 */
                                   0xd2f4, /* Sunbird */
                                   0xd2f8, /* NVLink6_Switch */
                                   -1};

static long live_fish_id_database[] = {0x191, 0x246, 0x249, 0x24e, 0x1F6, 0x1F8, 0x1FF, 0x209, 0x20b, 0x20d, 0x20f, 0x211, 0x214, /* BlueField2 */
                                       0x212,                                                                                                          /* Connect-X6DX */
                                       0x216,                                                                                                          /* Connect-X6LX */
                                       0x218,                                                                                                          /* Connect-X7 */
                                       0x21e,                                                                                                          /* Connect-X8 */
                                       0x224,                                                                                                          /* Connect-X9 */
                                       0x21C,                                                                                                          /* BlueField3 */
                                       0x224,                                                                                                          /* BlueField4 */
                                       0x250,                                                                                                          /* Spectrum3 */
                                       0x254,                                                                                                          /* Spectrum4 */
                                       0x270,                                                                                                          /* Spectrum5 */
                                       0x274,                                                                                                          /* Spectrum6 */
                                       0x275,                                                                                                          /* Spectrum6 RMA */
                                       0x257,                                                                                                          /* Quantum2 */
                                       0x25b,                                                                                                          /* Quantum3 */
                                       0x278,                                                                                                          /* Nvlink6_Switch_ASIC */
                                       -1};

int is_supported_devid(long devid, mfile* mf)
{
    int i = 0;

    if (is_gpu_pci_device(devid))
    {
        if (mf != NULL)
        {
            mf->tp = MST_PCI;
        }
        return 1;
    }

    while (supported_dev_ids[i] != -1)
    {
        if (devid == supported_dev_ids[i])
        {
            return 1;
        }
        i++;
    }
    i = 0;
    while (live_fish_id_database[i] != -1)
    {
        if (devid == live_fish_id_database[i])
        {
            return 1;
        }
        i++;
    }
    return 0;
}

int is_supported_device(char* devname, mfile* mf)
{
    char fname[64] = {0};
    char inbuf[64] = {0};
    FILE* f;
    int ret_val = 0;

    snprintf(fname, sizeof(fname) - 1, "/sys/bus/pci/devices/%s/device", devname);
    f = fopen(fname, "r");
    if (f == NULL)
    {
        /* printf("-D- Could not open file: %s\n", fname); */
        return 1;
    }
    if (fgets(inbuf, sizeof(inbuf), f))
    {
        long devid = strtol(inbuf, NULL, 0);
        ret_val = is_supported_devid(devid, mf);
    }
    fclose(f);
    return ret_val;
}

int mdevices_ul(char* buf, int len, int mask)
{
    return mdevices_v_ul(buf, len, mask, 0);
}

int mdevices_v_ul(char* buf, int len, int mask, int verbosity)
{
#define MDEVS_TAVOR_CR 0x20
#define MLNX_PCI_VENDOR_ID 0x15b3
#define NVDA_PCI_VENDOR_ID 0x10de

    FILE* f;
    DIR* d;
    struct dirent* dir;
    int pos = 0;
    int sz;
    int rsz;
    int ndevs = 0;

    if (!(mask & MDEVS_TAVOR_CR))
    {
        return 0;
    }

    char inbuf[64] = {0};
    char fname[64] = {0};

    d = opendir("/sys/bus/pci/devices");
    if (d == NULL)
    {
        return -2;
    }

    while ((dir = readdir(d)) != NULL)
    {
        if (dir->d_name[0] == '.')
        {
            continue;
        }
        sz = strlen(dir->d_name);
        if ((sz > 2) && strcmp(dir->d_name + sz - 2, ".0") && !verbosity)
        {
            continue;
        }
        else if ((sz > 4) && strcmp(dir->d_name + sz - 4, "00.0") && !verbosity)
        {
            /* Skip virtual functions */
            char physfn[64] = {0};
            DIR* physfndir;
            snprintf(physfn, sizeof(physfn) - 1, "/sys/bus/pci/devices/%.34s/physfn", dir->d_name);
            if ((physfndir = opendir(physfn)) != NULL)
            {
                closedir(physfndir);
                continue;
            }
        }
        snprintf(fname, sizeof(fname) - 1, "/sys/bus/pci/devices/%.34s/vendor", dir->d_name);
        f = fopen(fname, "r");
        if (f == NULL)
        {
            ndevs = -2;
            goto cleanup_dir_opened;
        }
        if (fgets(inbuf, sizeof(inbuf), f))
        {
            long venid = strtoul(inbuf, NULL, 0);
            if (((venid == MLNX_PCI_VENDOR_ID) || (venid == NVDA_PCI_VENDOR_ID)) && is_supported_device(dir->d_name, NULL))
            {
                rsz = sz + 1; /* dev name size + place for Null char */
                if ((pos + rsz) > len)
                {
                    ndevs = -1;
                    goto cleanup_file_opened;
                }
                memcpy(&buf[pos], dir->d_name, rsz);
                pos += rsz;
                ndevs++;
            }
        }
        fclose(f);
    }
    closedir(d);

#ifdef ENABLE_MTCR_REMOTE
    /* Remote devices are registered by dropping an empty marker file into
     * MTCR_REMOTE_DEV_DIR whose *name* is the device name itself
     * ("<host>:<port>,<device>", '@' standing for '/'). Same convention as
     * MFT's "mst remote add". */
    if (mask & MDEVS_REM)
    {
        DIR* remote_dir = opendir(mtcr_remote_dev_dir());

        if (remote_dir != NULL)
        {
            struct dirent* remote_entry;

            while ((remote_entry = readdir(remote_dir)) != NULL)
            {
                int name_sz;
                int name_rsz;

                if (!mtcr_remote_is_remote_name(remote_entry->d_name))
                {
                    continue;
                }
                name_sz = strlen(remote_entry->d_name);
                name_rsz = name_sz + 1; /* dev name size + place for Null char */
                if ((pos + name_rsz) > len)
                {
                    closedir(remote_dir);
                    return -1;
                }
                memcpy(&buf[pos], remote_entry->d_name, name_rsz);
                pos += name_rsz;
                ndevs++;
            }
            closedir(remote_dir);
        }
    }
#endif

    if (mask & (MDEVS_CABLE))
    {
        DIR* mstflint_dir;
        struct dirent* mstflint_entry;

        mstflint_dir = opendir("/dev/mstflint");
        if (mstflint_dir != NULL)
        {
            while ((mstflint_entry = readdir(mstflint_dir)) != NULL)
            {
                if (mstflint_entry->d_name[0] == '.')
                {
                    continue;
                }

                if (strstr(mstflint_entry->d_name, "cable_") != NULL || strstr(mstflint_entry->d_name, "vmdl_") != NULL)
                {
                    int sz = strlen(mstflint_entry->d_name);
                    int rsz = sz + 1; /* dev name size + place for Null char */

                    if ((pos + rsz) > len)
                    {
                        ndevs = -1;
                        closedir(mstflint_dir);
                        return ndevs;
                    }

                    memcpy(&buf[pos], mstflint_entry->d_name, rsz);
                    pos += rsz;
                    ndevs++;
                }
            }
            closedir(mstflint_dir);
        }
    }

    return ndevs;

cleanup_file_opened:
    fclose(f);
cleanup_dir_opened:
    closedir(d);
    return ndevs;
}

static int read_pci_config_header(u_int32_t domain, u_int8_t bus, u_int8_t dev, u_int8_t func, u_int8_t data[0x40])
{
    char proc_dev[64];

    sprintf(proc_dev, "/sys/bus/pci/devices/%04x:%02x:%02x.%d/config", domain, bus, dev, func);
    FILE* f = fopen(proc_dev, "r");

    if (!f)
    {
        /* fprintf(stderr, "Failed to open (%s) for reading: %s\n", proc_dev, strerror(errno)); */
        return 1;
    }
    setvbuf(f, NULL, _IONBF, 0);
    if (fread(data, 0x40, 1, f) != 1)
    {
        fprintf(stderr, "Failed to read from (%s): %s\n", proc_dev, strerror(errno));
        fclose(f);
        return 1;
    }

    fclose(f);
    return 0;
}

int check_force_config(unsigned my_domain, unsigned my_bus, unsigned my_dev, unsigned my_func)
{
    u_int8_t conf_header[0x40];
    u_int32_t* conf_header_32p = (u_int32_t*)conf_header;

    if (read_pci_config_header(my_domain, my_bus, my_dev, my_func, conf_header))
    {
        return 0;
    }
    u_int32_t devid = mft_le32_to_cpu(conf_header_32p[0]) >> 16;

    if ((devid == CX3PRO_SW_ID) || (devid == CX3_SW_ID))
    {
        return 0;
    }
    return 1;
}
#define IB_INF "infiniband:"
#define ETH_INF "net:"

static char** get_ib_net_devs(unsigned int domain, int bus, int dev, int func, int ib_eth_)
{
    char** ib_net_devs = NULL;
    int i;
    int count = 0;
    int plan_b = 0;
    DIR* dir;
    struct dirent* dirent;
    char** ib_net_devs_r;
    char sysfs_path[256];

    if (ib_eth_)
    {
        sprintf(sysfs_path, "/sys/bus/pci/devices/%04x:%02x:%02x.%x/infiniband", domain, bus, dev, func);
    }
    else
    {
        sprintf(sysfs_path, "/sys/bus/pci/devices/%04x:%02x:%02x.%x/net", domain, bus, dev, func);
    }

    if ((dir = opendir(sysfs_path)) == NULL)
    {
        sprintf(sysfs_path, "/sys/bus/pci/devices/%04x:%02x:%02x.%x", domain, bus, dev, func);
        if ((dir = opendir(sysfs_path)) == NULL)
        {
            return NULL;
        }
        plan_b = 1;
    }
    while ((dirent = readdir(dir)) != NULL)
    {
        char* name = dirent->d_name;
        if (!strcmp(name, ".") || !strcmp(name, ".."))
        {
            continue;
        }
        if (plan_b)
        {
            char* p = NULL;
            char* devs_inf = ib_eth_ ? IB_INF : ETH_INF;
            p = strstr(name, devs_inf);
            if (!p)
            {
                continue;
            }
            name = p + strlen(devs_inf);
        }
        count++;
        ib_net_devs_r = (char**)realloc(ib_net_devs, (count + 1) * sizeof(char*));
        if (!ib_net_devs_r)
        {
            closedir(dir);
            goto mem_error;
        }
        ib_net_devs = ib_net_devs_r;

        ib_net_devs[count - 1] = (char*)malloc(strlen(name) + 1);
        if (!ib_net_devs[count - 1])
        {
            closedir(dir);
            goto mem_error;
        }
        strcpy(ib_net_devs[count - 1], name);

        /* Set last entry to NULL */
        ib_net_devs[count] = NULL;
    }
    closedir(dir);
    return ib_net_devs;

mem_error:
    fprintf(stderr, "Memory allocation failure for ib/net devices\n");
    if (ib_net_devs)
    {
        for (i = 0; i < count; i++)
        {
            if (ib_net_devs[i])
            {
                free(ib_net_devs[i]);
            }
        }

        free(ib_net_devs);
    }

    return NULL;
}

static int get_vf_devs(unsigned int domain, int bus, int dev, int func, char* buf, int len)
{
    int count = 0;
    DIR* physfndir;
    struct dirent* _dirent;
    char sysfs_path[256];
    int pos = 0;

    sprintf(sysfs_path, "/sys/bus/pci/devices/%04x:%02x:%02x.%x", domain, bus, dev, func);
    if ((physfndir = opendir(sysfs_path)) == NULL)
    {
        return count;
    }
    while ((_dirent = readdir(physfndir)) != NULL)
    {
        char* name = _dirent->d_name;
        int sz = 0;
        if (strstr(name, "virtfn") != name)
        {
            continue;
        }
        sz = strlen(name) + 1;
        if ((pos + sz) > len)
        {
            count = -1;
            closedir(physfndir);
            return count;
        }
        memcpy(&buf[pos], name, sz);
        pos += sz;
        count++;
    }
    closedir(physfndir);
    return count;
}

#define VIRTFN_LINK_NAME_SIZE 128
#define VIRTFN_PATH_SIZE 128
static void read_vf_info(vf_info* virtfn_info, u_int32_t domain, u_int8_t bus, u_int8_t dev, u_int8_t func, char* virtfn)
{
    char linkname[VIRTFN_LINK_NAME_SIZE];
    char virtfn_path[VIRTFN_PATH_SIZE];
    int link_size;
    MType dev_type;
    unsigned vf_domain = 0;
    unsigned vf_bus = 0;
    unsigned vf_dev = 0;
    unsigned vf_func = 0;
    int force;

    sprintf(virtfn_path, "/sys/bus/pci/devices/%04x:%02x:%02x.%x/%s", domain, bus, dev, func, virtfn);

    link_size = readlink(virtfn_path, linkname, VIRTFN_LINK_NAME_SIZE - 1);
    if (link_size < 0)
    {
        return;
    }
    linkname[link_size] = '\0';
    strncpy(virtfn_info->dev_name, basename(linkname), sizeof(virtfn_info->dev_name) - 1);

    dev_type = mtcr_parse_name(virtfn_info->dev_name, &force, &vf_domain, &vf_bus, &vf_dev, &vf_func);
    (void)dev_type;

    virtfn_info->domain = vf_domain;
    virtfn_info->bus = vf_bus;
    virtfn_info->dev = vf_dev;
    virtfn_info->func = vf_func;

    virtfn_info->ib_devs = get_ib_net_devs(vf_domain, vf_bus, vf_dev, vf_func, 1);
    virtfn_info->net_devs = get_ib_net_devs(vf_domain, vf_bus, vf_dev, vf_func, 0);
}

vf_info* get_vf_info(u_int32_t domain, u_int8_t bus, u_int8_t dev, u_int8_t func, u_int16_t* len)
{
    int vf_count = 0;
    char* vf_devs = NULL;
    vf_info* vf_arr = NULL;
    char* virtfn;
    int i;
    int size = 2048;

    /* Get list of devices */
    do
    {
        if (vf_devs)
        {
            free(vf_devs);
        }
        size *= 2;
        vf_devs = (char*)malloc(size);
        if (!vf_devs)
        {
            return NULL;
        }
        vf_count = get_vf_devs(domain, bus, dev, func, vf_devs, size);
    } while (vf_count == -1);

    if (vf_count <= 0)
    {
        *len = 0;
        if (vf_devs)
        {
            free(vf_devs);
        }
        return NULL;
    }
    *len = vf_count;
    virtfn = vf_devs;
    vf_arr = (vf_info*)malloc(sizeof(vf_info) * vf_count);
    if (!vf_arr)
    {
        if (vf_devs)
        {
            free(vf_devs);
        }
        return NULL;
    }
    memset(vf_arr, 0, sizeof(vf_info) * vf_count);

    for (i = 0; i < vf_count; i++)
    {
        read_vf_info(&vf_arr[i], domain, bus, dev, func, virtfn);
        virtfn += strlen(virtfn) + 1;
    }
    free(vf_devs);

    return vf_arr;
}

static void get_numa_node(u_int32_t domain, u_int8_t bus, u_int8_t dev, u_int8_t func, char* data)
{
    char numa_path[64];
    int c;
    int i = 0;

    sprintf(numa_path, "/sys/bus/pci/devices/%04x:%02x:%02x.%d/numa_node", domain, bus, dev, func);
    FILE* f = fopen(numa_path, "rb");

    if (!f)
    {
        strcpy(data, "NA");
        return;
    }

    while ((c = getc(f)) != EOF && c != '\n')
    {
        data[i++] = c;
    }
    data[i] = '\0';
    fclose(f);
}

dev_info* mdevices_info_ul(int mask, int* len)
{
    return mdevices_info_v_ul(mask, len, 0);
}

dev_info* mdevices_info_v_ul(int mask, int* len, int verbosity)
{
    char* devs = 0;
    char* dev_name;
    int size = 2048;
    int rc;
    int i;

    /* Get list of devices */
    do
    {
        if (devs)
        {
            free(devs);
        }
        size *= 2;
        devs = (char*)malloc(size);
        if (!devs)
        {
            return NULL;
        }
        rc = mdevices_v_ul(devs, size, mask, verbosity);
    } while (rc == -1);

    if (rc <= 0)
    {
        *len = 0;
        if (devs)
        {
            free(devs);
        }
        return NULL;
    }
    /* For each device read */
    dev_info* dev_info_arr = (dev_info*)malloc(sizeof(dev_info) * rc);

    if (!dev_info_arr)
    {
        if (devs)
        {
            free(devs);
        }
        return NULL;
    }
    memset(dev_info_arr, 0, sizeof(dev_info) * rc);
    dev_name = devs;
    for (i = 0; i < rc; i++)
    {
        // Divergence from MFT since here we can have non PCI devices in UL
        unsigned _domain = 0, _bus = 0, _dev = 0, _func = 0;
        int _force = 0;

        MType type = mtcr_parse_name(dev_name, &_force, &_domain, &_bus, &_dev, &_func);

#ifdef ENABLE_MST_DEV_I2C
        if (type == MST_DEV_I2C)
        {
            dev_info_arr[i].ul_mode = 1;
            dev_info_arr[i].type = (Mdevs)MDEVS_DEV_I2C;
            strncpy(dev_info_arr[i].dev_name, dev_name, sizeof(dev_info_arr[i].dev_name) - 1);
            goto next;
        }
#endif

        unsigned int domain = 0;
        unsigned int bus = 0;
        unsigned int dev = 0;
        unsigned int func = 0;

        dev_info_arr[i].ul_mode = 1;
        dev_info_arr[i].type = (Mdevs)MDEVS_TAVOR_CR;
        u_int8_t conf_header[0x40];
        u_int32_t* conf_header_32p = (u_int32_t*)conf_header;

        /* update default device name */
        strncpy(dev_info_arr[i].dev_name, dev_name, sizeof(dev_info_arr[i].dev_name) - 1);

#ifdef ENABLE_MTCR_REMOTE
        /* Remote devices carry no PCI geometry: describe them through the
         * `remote` union member and skip the DBDF/sysfs parsing below, which
         * would otherwise fail and abort the whole enumeration. */
        if (mtcr_remote_is_remote_name(dev_name))
        {
            dev_info_arr[i].type = (Mdevs)MDEVS_REM;
            strncpy(dev_info_arr[i].remote.remote_device_name, dev_name,
                    sizeof(dev_info_arr[i].remote.remote_device_name) - 1);
            goto next;
        }
#endif
        strncpy(dev_info_arr[i].pci.cr_dev, dev_name, sizeof(dev_info_arr[i].pci.cr_dev) - 1);

        /* update dbdf */
        if (sscanf(dev_name, "%8x:%x:%x.%x", &domain, &bus, &dev, &func) != 4)
        {
            rc = -1;
            len = 0;
            free(dev_info_arr);
            free(devs);
            return NULL;
        }
        dev_info_arr[i].pci.domain = domain;
        dev_info_arr[i].pci.bus = bus;
        dev_info_arr[i].pci.dev = dev;
        dev_info_arr[i].pci.func = func;

        /* set pci conf device */
        snprintf(dev_info_arr[i].pci.conf_dev, sizeof(dev_info_arr[i].pci.conf_dev) - 1, "/sys/bus/pci/devices/%04x:%02x:%02x.%x/config", domain, bus, dev, func);

        /* Get attached infiniband devices */
        dev_info_arr[i].pci.ib_devs = get_ib_net_devs(domain, bus, dev, func, 1);
        dev_info_arr[i].pci.net_devs = get_ib_net_devs(domain, bus, dev, func, 0);
        get_numa_node(domain, bus, dev, func, (char*)(dev_info_arr[i].pci.numa_node));
        dev_info_arr[i].pci.virtfn_arr = get_vf_info(domain, bus, dev, func, &(dev_info_arr[i].pci.virtfn_count));

        /* read configuration space header */
        if (read_pci_config_header(domain, bus, dev, func, conf_header))
        {
            goto next;
        }

        dev_info_arr[i].pci.dev_id = mft_le32_to_cpu(conf_header_32p[0]) >> 16;
        dev_info_arr[i].pci.vend_id = mft_le32_to_cpu(conf_header_32p[0]) & 0xffff;
        dev_info_arr[i].pci.class_id = mft_le32_to_cpu(conf_header_32p[2]) >> 8;
        dev_info_arr[i].pci.subsys_id = mft_le32_to_cpu(conf_header_32p[11]) >> 16;
        dev_info_arr[i].pci.subsys_vend_id = mft_le32_to_cpu(conf_header_32p[11]) & 0xffff;

    next:
        dev_name += strlen(dev_name) + 1;
    }

    free(devs);
    *len = rc;
    return dev_info_arr;
}

static void destroy_ib_net_devs(char** devs)
{
    int j;

    for (j = 0; devs[j]; j++)
    {
        if (devs[j])
        {
            free(devs[j]);
        }
    }
    free(devs);
}

static void destroy_vf_devs(vf_info* vf_info_arr, int len)
{
    int i;

    if (vf_info_arr)
    {
        for (i = 0; i < len; i++)
        {
            if (vf_info_arr[i].ib_devs)
            {
                destroy_ib_net_devs(vf_info_arr[i].ib_devs);
            }
            if (vf_info_arr[i].net_devs)
            {
                destroy_ib_net_devs(vf_info_arr[i].net_devs);
            }
        }
        free(vf_info_arr);
    }
}

void mdevices_info_destroy_ul(dev_info* dev_info, int len)
{
    int i;

    if (dev_info)
    {
        for (i = 0; i < len; i++)
        {
            if ((dev_info[i].type == MDEVS_TAVOR_CR) && dev_info[i].pci.ib_devs)
            {
                destroy_ib_net_devs(dev_info[i].pci.ib_devs);
            }
            if ((dev_info[i].type == MDEVS_TAVOR_CR) && dev_info[i].pci.net_devs)
            {
                destroy_ib_net_devs(dev_info[i].pci.net_devs);
            }
            if ((dev_info[i].type == MDEVS_TAVOR_CR) && dev_info[i].pci.virtfn_arr)
            {
                destroy_vf_devs(dev_info[i].pci.virtfn_arr, dev_info[i].pci.virtfn_count);
            }
        }
        free(dev_info);
    }
}

/*
 * This function used to change from running on CONF to CR
 * and vice versa
 */

extern void mpci_change(mfile* mf)
{
    mf->mpci_change(mf);
    return;
}

void mpci_change_ul(mfile* mf)
{
    if (mf->res_tp == MST_PCICONF)
    {
        mf->res_tp = MST_PCI;
        mf->tp = MST_PCICONF;
    }
    else if (mf->res_tp == MST_PCI)
    {
        mf->res_tp = MST_PCICONF;
        mf->tp = MST_PCI;
    }
    else
    {
        return;
    }
    ul_ctx_t* ctx = mf->ul_ctx;
    /***** Switching READ WRITE FUNCS ******/
    f_mread4 tmp_mread4 = ctx->mread4;

    ctx->mread4 = ctx->res_mread4;
    ctx->res_mread4 = tmp_mread4;

    f_mwrite4 tmp_mwrite4 = ctx->mwrite4;

    ctx->mwrite4 = ctx->res_mwrite4;
    ctx->res_mwrite4 = tmp_mwrite4;

    f_mread4_block tmp_mread4_block = ctx->mread4_block;

    ctx->mread4_block = (f_mread4_block)ctx->res_mread4_block;
    ctx->res_mread4_block = tmp_mread4_block;

    f_mwrite4_block tmp_mwrite4_block = ctx->mwrite4_block;

    ctx->mwrite4_block = (f_mwrite4_block)ctx->res_mwrite4_block;
    ctx->res_mwrite4_block = tmp_mwrite4_block;

    /***** Switching FD LOCKs ******/
    int tmp_lock = ctx->res_fdlock;

    ctx->res_fdlock = ctx->fdlock;
    ctx->fdlock = tmp_lock;
    /***** Switching FDs ******/
    int fd = mf->fd;

    mf->fd = mf->res_fd;
    mf->res_fd = fd;
}

#if defined(__linux__) && !defined(__VMKERNEL_UW_NATIVE__)
/* The file lists the lockdown modes with the active one in brackets, e.g. "none [integrity] confidentiality". */
static int kernel_lockdown_enabled(void)
{
    char line[128] = {0};
    char* mode = NULL;
    FILE* f = fopen(KERNEL_LOCKDOWN_FILE, "r");

    if (!f)
    {
        return 0;
    }
    if (!fgets(line, sizeof(line), f))
    {
        line[0] = '\0';
    }
    fclose(f);
    mode = strchr(line, '[');
    return mode && strchr(mode, ']') && strncmp(mode, "[none]", strlen("[none]")) != 0;
}

/* Copies the value of the uncommented "<key>=<value>" line of mstflint.conf, without the blanks around it. Returns
 * NULL when the file or the key is missing. */
static char* mstflint_conf_get_value(const char* key, char* value, size_t value_size)
{
    char line[256];
    char* found = NULL;
    size_t key_len = strlen(key);
    FILE* f = fopen(MSTFLINT_CONF_FILE, "r");

    if (!f)
    {
        return NULL;
    }
    while (!found && fgets(line, sizeof(line), f))
    {
        char* p = line + strspn(line, " \t");
        char* end = NULL;

        if (strncmp(p, key, key_len))
        {
            continue;
        }
        p += key_len;
        p += strspn(p, " \t");
        if (*p != '=')
        {
            continue;
        }
        p++;
        p += strspn(p, " \t");
        end = p + strlen(p);
        while (end > p && isspace((unsigned char)end[-1]))
        {
            end--;
        }
        *end = '\0';
        snprintf(value, value_size, "%s", p);
        found = value;
    }
    fclose(f);
    return found;
}

/* Returns the FWCTL_ACCESS_* path a list entry names, or -1 when it names none. */
static int fwctl_access_path(const char* entry)
{
    if (!strcasecmp(entry, FWCTL_ACCESS_MODE_FWCTL_ONLY))
    {
        return FWCTL_ACCESS_FWCTL_ONLY;
    }
    if (!strcasecmp(entry, FWCTL_ACCESS_MODE_VSEC_ECAM_ONLY))
    {
        return FWCTL_ACCESS_VSEC_ECAM_ONLY;
    }
    if (!strcasecmp(entry, FWCTL_ACCESS_MODE_VSEC_LEGACY_ONLY))
    {
        return FWCTL_ACCESS_VSEC_LEGACY_ONLY;
    }
    return -1;
}

/* AUTO_FALLBACK selects the default. Any other value is a comma separated list of the paths to
 * allow, e.g. FWCTL_ONLY,VSEC_LEGACY_ONLY. One unknown entry, or a value too long to read whole, falls back to the
 * default. */
int get_fwctl_access_mode(void)
{
    char value[128];
    char* saveptr = NULL;
    char* entry = NULL;
    int mode = FWCTL_ACCESS_AUTO_FALLBACK;

    if (mstflint_conf_get_value(FWCTL_ACCESS_MODE_FIELD, value, sizeof(value)) == NULL)
    {
        MTCR_LOG_WARNING("%s not set in %s, using %s", FWCTL_ACCESS_MODE_FIELD, MSTFLINT_CONF_FILE,
                         FWCTL_ACCESS_MODE_AUTO_FALLBACK);
        return FWCTL_ACCESS_AUTO_FALLBACK;
    }
    // The reader cuts a longer value to fit, and the part cut off may hold an unknown entry.
    if (strlen(value) == sizeof(value) - 1)
    {
        MTCR_LOG_WARNING("%s in %s is too long, using %s", FWCTL_ACCESS_MODE_FIELD, MSTFLINT_CONF_FILE,
                         FWCTL_ACCESS_MODE_AUTO_FALLBACK);
        return FWCTL_ACCESS_AUTO_FALLBACK;
    }
    if (!strcasecmp(value, FWCTL_ACCESS_MODE_AUTO_FALLBACK))
    {
        return FWCTL_ACCESS_AUTO_FALLBACK;
    }
    for (entry = strtok_r(value, ", \t", &saveptr); entry; entry = strtok_r(NULL, ", \t", &saveptr))
    {
        int path = fwctl_access_path(entry);
        if (path < 0)
        {
            MTCR_LOG_WARNING("Unknown %s entry \"%s\" in %s, using %s", FWCTL_ACCESS_MODE_FIELD, entry,
                             MSTFLINT_CONF_FILE, FWCTL_ACCESS_MODE_AUTO_FALLBACK);
            return FWCTL_ACCESS_AUTO_FALLBACK;
        }
        mode |= path;
    }
    return mode;
}
#endif

const char* fwctl_access_mode_name(int mode)
{
    // Indexed by the OR of the paths, so the name lists them in the order mstflint.conf documents.
    static const char* const names[] = {
      FWCTL_ACCESS_MODE_AUTO_FALLBACK,
      FWCTL_ACCESS_MODE_FWCTL_ONLY,
      FWCTL_ACCESS_MODE_VSEC_ECAM_ONLY,
      FWCTL_ACCESS_MODE_FWCTL_ONLY "," FWCTL_ACCESS_MODE_VSEC_ECAM_ONLY,
      FWCTL_ACCESS_MODE_VSEC_LEGACY_ONLY,
      FWCTL_ACCESS_MODE_FWCTL_ONLY "," FWCTL_ACCESS_MODE_VSEC_LEGACY_ONLY,
      FWCTL_ACCESS_MODE_VSEC_ECAM_ONLY "," FWCTL_ACCESS_MODE_VSEC_LEGACY_ONLY,
      FWCTL_ACCESS_MODE_FWCTL_ONLY "," FWCTL_ACCESS_MODE_VSEC_ECAM_ONLY "," FWCTL_ACCESS_MODE_VSEC_LEGACY_ONLY,
    };

    return names[mode & (FWCTL_ACCESS_FWCTL_ONLY | FWCTL_ACCESS_VSEC_PATHS)];
}

mfile* mopen_ul_int(const char* name, u_int32_t adv_opt)
{
    mfile* mf;
    off_t offset;
    unsigned domain = 0, bus = 0, dev = 0, func = 0;
    MType dev_type = MST_ERROR; /* the early "goto open_failed" paths log it before mtcr_parse_name() runs */
    int force;
    char rbuf[99] = "/sys/bus/pci/devices/XXXX:XX:XX.X/resource0";
    char cbuf[99] = "/sys/bus/pci/devices/XXXX:XX:XX.X/config";
    char pdbuf[99] = "/proc/bus/pci/XXXX:XX/XX.X";
    char pbuf[99] = "/proc/bus/pci/XX/XX.X";
    char pcidev[99] = "XXXX:XX:XX.X";
    int err;
    int rc;

    /* A remote device is opened by the server, which is the side that needs
     * privilege; requiring local root here would block the common case. */
    if ((geteuid() != 0) && !mtcr_remote_is_remote_name(name))
    {
            MTCR_LOG_AND_SET_ERROR("Cannot open %s: direct device access requires root privileges", name);
        errno = EACCES;
        return NULL;
    }
    mf = (mfile*)malloc(sizeof(mfile));
    if (!mf)
    {
        return NULL;
    }
    memset(mf, 0, sizeof(mfile));
    mf->fwctl_fd = -1;
    mf->ul_ctx = malloc(sizeof(ul_ctx_t));
    if (!(mf->ul_ctx))
    {
        goto open_failed;
    }
    memset(mf->ul_ctx, 0, sizeof(ul_ctx_t));

    /* Initialize the user page list. */
    mf->user_page_list.page_list = NULL;
    mf->user_page_list.page_amount = 0;

    mf->dev_name = strdup(name);
    if (!mf->dev_name)
    {
        goto open_failed;
    }
    mf->sock = -1; /* we are not opening remotely */
    mf->fd = -1;
    mf->res_fd = -1;
    mf->mpci_change = mpci_change_ul;
    dev_type = mtcr_parse_name(name, &force, &domain, &bus, &dev, &func);
    MTCR_LOG_DEBUG("Opening %s: parsed as access type 0x%x, %04x:%02x:%02x.%x (force=%d, adv_opt=0x%x)", name, dev_type,
                   domain, bus, dev, func, force, adv_opt);

    int return_mf = 1;
    ul_ctx_t* ctx = mf->ul_ctx;
#if defined(__linux__) && !defined(__VMKERNEL_UW_NATIVE__)
    ctx->access_mode = get_fwctl_access_mode();
    MTCR_LOG_INFO("Opening %s with access_mode=%s", name, fwctl_access_mode_name(ctx->access_mode));
    // Kernel lockdown blocks PCI config space and BAR access, so a PCI device is reached through its fwctl device.
    // AUTO_FALLBACK takes it too, since neither ECAM nor legacy VSEC works there.
    if ((dev_type == MST_PCICONF || dev_type == MST_PCI) && !force && kernel_lockdown_enabled())
    {
        char fwctl_dev[DEV_NAME_SZ];

        if (!access_mode_allows_fwctl(ctx->access_mode))
        {
            MTCR_LOG_AND_SET_ERROR("Cannot open %s: kernel lockdown is enabled and %s sets access_mode=%s", name,
                                   MSTFLINT_CONF_FILE, fwctl_access_mode_name(ctx->access_mode));
            errno = EPERM;
            goto open_failed;
        }
        if (fwctl_dev_path_by_pci(domain, bus, dev, func, fwctl_dev, sizeof(fwctl_dev)))
        {
            MTCR_LOG_AND_SET_ERROR("Cannot open %s: kernel lockdown is enabled and the device has no fwctl device",
                                   name);
            errno = EPERM;
            goto open_failed;
        }
        MTCR_LOG_INFO("Kernel lockdown is enabled, opening %s through its fwctl device %s", name, fwctl_dev);
        if (fwctrl_driver_open(mf, fwctl_dev))
        {
            goto open_failed;
        }
        return mf;
    }
#endif
    switch (dev_type)
    {
        case MST_DRIVER_CR:
        case MST_DRIVER_CONF:
            rc = mtcr_driver_open(mf, dev_type, domain, bus, dev, func);
            if (rc)
            {
                goto open_failed;
            }
            break;

        case MST_FWCTL_CONTROL_DRIVER:
            rc = fwctrl_driver_open(mf, name);
            if (rc)
            {
                goto open_failed;
            }
            break;

#ifdef ENABLE_MTCR_REMOTE
        case MST_REMOTE:
            rc = mtcr_remote_open(mf, name);
            if (rc)
            {
                goto open_failed;
            }
            /* Return directly rather than breaking: mtcr_remote_open() has
             * fully set up mf, and the shared tail below would re-interpret
             * the name locally - notably is_cable_device(), which matches on a
             * substring and would fire for a remote cable device. */
            return mf;
#endif

        case MST_NVML:
            rc = nvml_open(mf, name);
            if (rc)
            {
                MTCR_LOG_DEBUG("Failed to open GPU mst driver device");
                goto open_failed;
            }
            break;

#ifdef ENABLE_VFIO
        case MST_VFIO_DEVICE:
            rc = mtcr_vfio_device_open(mf, name, domain, bus, dev, func);
            if (rc)
            {
                goto open_failed;
            }
            break;
#endif

#ifdef ENABLE_MST_DEV_I2C
        case MST_DEV_I2C:
            rc = mtcr_i2c_open(mf, name);
            if (rc)
            {
                MTCR_LOG_DEBUG("Failed to open I2C device: %s", name);
                goto open_failed;
            }
            break;
#endif

        default:
            return_mf = 0;
            break;
    }

    if (return_mf)
    {
#ifdef CABLES_SUPPORT
#ifdef ENABLE_MST_DEV_I2C
        if (dev_type == MST_DEV_I2C && is_cable_device(name))
        {
            int cable_port = get_cable_port(name);
            rc = mcables_open(mf, cable_port);
            if (rc)
            {
                goto open_failed;
            }
            return mf;
        }
#endif /* ENABLE_MST_DEV_I2C */
        if (!is_cable_device(name))
        {
            return mf;
        }
#else
        return mf;
#endif /* CABLES_SUPPORT */
    }

    if (dev_type == MST_ERROR)
    {
        goto open_failed;
    }

    mf->tp = dev_type;
    mf->flags = MDEVS_TAVOR_CR;
    if ((dev_type == MST_PCICONF) || (dev_type == MST_PCI))
    {
        /* allocate lock to sync between parallel cr space requests (CONF/MEMORY only) */
        if (force)
        {
            /* need to extract the dbdf format from the full name */
            if (_extract_dbdf_from_full_name(name, &domain, &bus, &dev, &func))
            {
                goto open_failed;
            }
        }
        if (_create_lock(mf, domain, bus, dev, func))
        {
            goto open_failed;
        }

        sprintf(pcidev, "%4.4x:%2.2x:%2.2x.%1.1x", domain, bus, dev, func);
        if (!is_supported_device(pcidev, mf))
        {
                MTCR_LOG_AND_SET_ERROR("PCI device %s is not a supported NVIDIA/Mellanox device", pcidev);
            errno = ENOTSUP;
            goto open_failed;
        }

        dev_type = mf->tp;

        if (init_dev_info_ul(mf, name, domain, bus, dev, func))
        {
                MTCR_LOG_AND_SET_ERROR("Failed to initialize the device info of %s (%s)", name, pcidev);
            goto open_failed;
        }

        update_device_cr_space_offset(mf);
        update_device_endianness(mf);
    }

    sprintf(cbuf, "/sys/bus/pci/devices/%4.4x:%2.2x:%2.2x.%1.1x/config", domain, bus, dev, func);

    if (force)
    {
        switch (dev_type)
        {
            case MST_PCICONF:
                rc = mtcr_pciconf_open(mf, name, adv_opt);
                break;

            case MST_PCI:
                rc = mtcr_pcicr_open(mf, name, cbuf, 0, 0, adv_opt);
                break;

            case MST_IB:
                rc = mtcr_inband_open(mf, name);
                break;

            default:
                goto open_failed;
        }

        if (0 == rc)
        {
#ifdef CABLES_SUPPORT
            if (is_cable_device(name))
            {
                int cable_port = get_cable_port(name);
                rc = mcables_open(mf, cable_port);
                if (rc)
                {
                    goto open_failed;
                }
            }
#endif
            return mf;
        }
        goto open_failed;
    }

    // ECAM attaches only to a config space handle.
    if (dev_type == MST_PCICONF || (dev_type == MST_PCI && !access_mode_allows_legacy_vsec(ctx->access_mode)))
    {
        goto access_config_forced;
    }

    sprintf(rbuf, "/sys/bus/pci/devices/%4.4x:%2.2x:%2.2x.%1.1x/resource0", domain, bus, dev, func);

    rc = mtcr_pcicr_open(mf, rbuf, cbuf, 0, 0, adv_opt);
    if (rc == 0)
    {
        return mf;
    }
    else if (rc == 1)
    {
        goto access_config_forced;
    }

    /* Following access methods need the resource BAR */
    offset = mtcr_sysfs_get_offset(domain, bus, dev, func);
    if ((offset == -1) && !domain)
    {
        offset = mtcr_procfs_get_offset(bus, dev, func);
    }
    if (offset == -1)
    {
        goto access_config_forced;
    }

    sprintf(pdbuf, "/proc/bus/pci/%4.4x:%2.2x/%2.2x.%1.1x", domain, bus, dev, func);
    rc = mtcr_pcicr_open(mf, pdbuf, cbuf, offset, 1, adv_opt);
    if (rc == 0)
    {
        return mf;
    }
    else if (rc == 1)
    {
        goto access_config_forced;
    }

    if (!domain)
    {
        sprintf(pbuf, "/proc/bus/pci/%2.2x/%2.2x.%1.1x", bus, dev, func);
        rc = mtcr_pcicr_open(mf, pbuf, cbuf, offset, 1, adv_opt);
        if (rc == 0)
        {
            return mf;
        }
        else if (rc == 1)
        {
            goto access_config_forced;
        }
    }

#if CONFIG_USE_DEV_MEM
    /* Non-portable, but helps some systems */
    if (!mtcr_pcicr_open(mf, "/dev/mem", cbuf, offset, 0, adv_opt))
    {
        return mf;
    }
#endif

access_config_forced:
    sprintf(cbuf, "/sys/bus/pci/devices/%4.4x:%2.2x:%2.2x.%1.1x/config", domain, bus, dev, func);
    if (!mtcr_pciconf_open(mf, cbuf, adv_opt))
    {
        return mf;
    }

    sprintf(pdbuf, "/proc/bus/pci/%4.4x:%2.2x/%2.2x.%1.1x", domain, bus, dev, func);
    if (!mtcr_pciconf_open(mf, pdbuf, adv_opt))
    {
        return mf;
    }

    if (!domain)
    {
        sprintf(pbuf, "/proc/bus/pci/%2.2x/%2.2x.%1.1x", bus, dev, func);
        if (!mtcr_pciconf_open(mf, pbuf, adv_opt))
        {
            return mf;
        }
    }

open_failed:
    err = errno;
        MTCR_LOG_AND_SET_ERROR("Failed to open device %s (access type 0x%x): %s", name, dev_type, strerror(err));
    mclose_ul(mf);
    errno = err;
    return NULL;
}

int init_dev_info_ul(mfile* mf, const char* dev_name, unsigned domain, unsigned bus, unsigned dev, unsigned func)
{
    int i = 0;
    int devs_len = 0;
    int ret = 0;
    dev_info* devs = mdevices_info_v_ul(0xffffffff, &devs_len, 1);

    for (i = 0; i < devs_len; i++)
    {
        if ((devs[i].pci.domain == domain) && (devs[i].pci.bus == bus) && (devs[i].pci.dev == dev) && (devs[i].pci.func == func))
        {
            break;
        }
    }

    if (i == devs_len)
    {
        MTCR_LOG_DEBUG("PCI device %04x:%02x:%02x.%x is not among the %d enumerated devices", domain, bus, dev, func,
                       devs_len);
        ret = 1;
        goto cleanup;
    }

    mf->dinfo = malloc(sizeof(*mf->dinfo));
    if (!mf->dinfo)
    {
        ret = 2;
        goto no_memory;
    }

    memcpy(mf->dinfo, &devs[i], sizeof(*mf->dinfo));
    /* The name lists copied from devs[i] are its own, freed at cleanup: the device gets copies of them below. */
    mf->dinfo->pci.ib_devs = NULL;
    mf->dinfo->pci.net_devs = NULL;
    strncpy(mf->dinfo->dev_name, dev_name, sizeof(mf->dinfo->dev_name) / sizeof(mf->dinfo->dev_name[0]) - 1);
    if (mf->dinfo->type == MDEVS_TAVOR_CR)
    {
        if (devs[i].pci.ib_devs)
        {
            /* count ib devs */
            int j;
            char** curr = devs[i].pci.ib_devs;
            int cnt = 0;
            while (*(curr++))
            {
                cnt++;
            }

            mf->dinfo->pci.ib_devs = malloc((cnt + 1) * sizeof(char*));
            if (!mf->dinfo->pci.ib_devs)
            {
                ret = 3;
                goto no_memory;
            }

            for (j = 0; j < cnt; j++)
            {
                mf->dinfo->pci.ib_devs[j] = malloc(strlen(devs[i].pci.ib_devs[j]) + 1);
                if (!mf->dinfo->pci.ib_devs[j])
                {
                    ret = 3;
                    goto no_memory;
                }
                strcpy(mf->dinfo->pci.ib_devs[j], devs[i].pci.ib_devs[j]);
            }
            mf->dinfo->pci.ib_devs[cnt] = NULL;
        }

        if (devs[i].pci.net_devs)
        {
            /* count net devs */
            int j;
            char** curr = devs[i].pci.net_devs;
            int cnt = 0;
            while (*(curr++))
            {
                cnt++;
            }

            mf->dinfo->pci.net_devs = malloc((cnt + 1) * sizeof(char*));
            if (!mf->dinfo->pci.net_devs)
            {
                ret = 4;
                goto no_memory;
            }

            for (j = 0; j < cnt; j++)
            {
                mf->dinfo->pci.net_devs[j] = malloc(strlen(devs[i].pci.net_devs[j]) + 1);
                if (!mf->dinfo->pci.net_devs[j])
                {
                    ret = 4;
                    goto no_memory;
                }
                strcpy(mf->dinfo->pci.net_devs[j], devs[i].pci.net_devs[j]);
            }
            mf->dinfo->pci.net_devs[cnt] = NULL;
        }
    }
    if (mf->dinfo && is_bluefield4_pci_device(mf->dinfo->pci.dev_id))
    {
        mf->pci_device_id = mf->dinfo->pci.dev_id;
    }
    goto cleanup;

no_memory:
    /* A failed malloc's NULL ends its list, so free_dev_info_ul frees what was copied so far. */
    free_dev_info_ul(mf);
    errno = ENOMEM;
cleanup:
    mdevices_info_destroy_ul(devs, devs_len);
    return ret;
}

mfile* mopen_ul(const char* name)
{
    mtcr_clear_last_err();
    mfile* mf = mopen_ul_int(name, 0);
#if defined(__linux__) && !defined(__VMKERNEL_UW_NATIVE__)
    if (mf && mtcr_attach_ecam(mf, name))
    {
        mclose(mf);
        errno = EOPNOTSUPP;
        return NULL;
    }
#endif

    if (mf)
    {
        MTCR_LOG_INFO("Opened device %s: access type 0x%x, PCI device id 0x%x, functional VSC %s", name, mf->tp,
                      mf->pci_device_id, mf->functional_vsec_supp ? "supported" : "not supported");
    }
    else
    {
        mtcr_set_open_failed_err(name);
    }

    return mf;
}

void free_dev_info_ul(mfile* mf)
{
    if (mf->dinfo)
    {
        if (mf->dinfo->pci.ib_devs)
        {
            char** curr = mf->dinfo->pci.ib_devs;
            while (*(curr))
            {
                free(*curr);
                curr++;
            }

            free(mf->dinfo->pci.ib_devs);
        }

        if (mf->dinfo->pci.net_devs)
        {
            char** curr = mf->dinfo->pci.net_devs;
            while (*(curr))
            {
                free(*curr);
                curr++;
            }

            free(mf->dinfo->pci.net_devs);
        }

        free(mf->dinfo);
        mf->dinfo = NULL;
    }
}

int mclose_ul(mfile* mf)
{
    if (mf != NULL)
    {
        ul_ctx_t* ctx = mf->ul_ctx;
        if (ctx)
        {
            if (ctx->mclose != NULL)
            {
                /* close icmd if if needed */
                if (mf->icmd.icmd_opened)
                {
                    icmd_close(mf);
                }
                ctx->mclose(mf);
            }

            if (ctx->fdlock)
            {
                close(ctx->fdlock);
            }
            if (ctx->res_fdlock)
            {
                close(ctx->res_fdlock);
            }
            free(ctx);
            ctx = NULL;
        }
        if (mf->fwctl_fd > 0)
        {
            close(mf->fwctl_fd);
            mf->fwctl_fd = -1;
        }
        if (mf->dev_name)
        {
            free(mf->dev_name);
            mf->dev_name = NULL;   
        }
        if (mf->user_page_list.page_amount)
        {
            release_dma_pages(mf, mf->user_page_list.page_amount);
        }
        free_dev_info_ul(mf);
        free(mf);
    }
    return 0;
}

#define IBDR_MAX_NAME_SIZE 128
#define BDF_NAME_SIZE 12
#define DEV_DIR_MAX_SIZE 256
static int get_inband_dev_from_pci(char* inband_dev, char* pci_dev)
{
    unsigned domain = 0, bus = 0, dev = 0, func = 0;
    int force = 0;
    MType dev_type;
    DIR* d;
    struct dirent* dir;
    char subdirname[DEV_DIR_MAX_SIZE] = {0};
    char linkname[DEV_DIR_MAX_SIZE] = {0};
    int found = 0;
    char dirname[] = "/sys/class/infiniband";

    dev_type = mtcr_parse_name(pci_dev, &force, &domain, &bus, &dev, &func);

    d = opendir(dirname);
    if (d == NULL)
    {
        errno = ENODEV;
        return -2;
    }

    while ((dir = readdir(d)) != NULL)
    {
        unsigned curr_domain = 0, curr_bus = 0, curr_dev = 0, curr_func = 0;
        int curr_force = 0, link_size;
        if (dir->d_name[0] == '.')
        {
            continue;
        }
        snprintf(subdirname, DEV_DIR_MAX_SIZE - 1, "%s/%.100s/device", dirname, dir->d_name);
        link_size = readlink(subdirname, linkname, DEV_DIR_MAX_SIZE - 1);

        if (link_size < BDF_NAME_SIZE)
        {
            /*
             * Fixing coverity issue to make [link_size - BDF_NAME_SIZE] valid
             */
            continue;
        }
        linkname[link_size] = '\0'; // readlink() does not terminate
        dev_type = mtcr_parse_name(&linkname[link_size - BDF_NAME_SIZE], &curr_force, &curr_domain, &curr_bus, &curr_dev, &curr_func);

        if ((domain == curr_domain) && (bus == curr_bus) && (dev == curr_dev) && (func == curr_func))
        {
            snprintf(inband_dev, IBDR_MAX_NAME_SIZE - 1, "ibdr-0,%.100s,1", dir->d_name);
            found = 1;
            break;
        }
    }

    closedir(d);
    (void)dev_type; /* avoid compiler warrnings */
    if (found)
    {
        return 0;
    }
    else
    {
        errno = ENODEV;
        return -1;
    }
}

static int reopen_pci_as_inband(mfile* mf)
{
    int rc;
    char inband_dev[IBDR_MAX_NAME_SIZE] = {0};

    rc = get_inband_dev_from_pci(inband_dev, mf->dev_name);
    if (rc)
    {
        MTCR_LOG_ERROR("No inband (IB) device is bound to %s, cannot reopen it for MAD access", mf->dev_name);
        errno = ENODEV;
        return -1;
    }

    ((ul_ctx_t*)mf->ul_ctx)->mclose(mf);
    free(mf->dev_name);
    mf->dev_name = strdup(inband_dev);

    rc = mtcr_inband_open(mf, inband_dev);
    return rc;
}

int maccess_reg_mad_ul(mfile* mf, u_int8_t* data)
{
    int rc;

    if ((mf == NULL) || (data == NULL))
    {
        return ME_BAD_PARAMS;
    }

    if (mf->tp != MST_IB)
    {
        /* Close current device and re-open as inband */
        rc = reopen_pci_as_inband(mf);
        if (rc)
        {
            errno = ENODEV; /* for compatibility untill we change mtcr to use error code */
            return ME_REG_ACCESS_UNKNOWN_ERR;
        }
    }

    return ((ul_ctx_t*)mf->ul_ctx)->maccess_reg(mf, data);
}

void mtcr_fix_endianness(u_int32_t* buf, int len)
{
    int i;

    for (i = 0; i < (len / 4); ++i)
    {
        u_int32_t tmp = buf[i];
        buf[i] = __be32_to_cpu(tmp);
    }
}

int mread_buffer_ul(mfile* mf, unsigned int offset, u_int8_t* data, int byte_len)
{
    int rc;

    rc = mread4_block_ul(mf, offset, (u_int32_t*)data, byte_len);
    mtcr_fix_endianness((u_int32_t*)data, byte_len);
    return rc;
}

int mwrite_buffer_ul(mfile* mf, unsigned int offset, u_int8_t* data, int byte_len)
{
    mtcr_fix_endianness((u_int32_t*)data, byte_len);
    return mwrite4_block_ul(mf, offset, (u_int32_t*)data, byte_len);
}

/*
 * Reg Access Section
 */

#define TLV_OPERATION_SIZE 4
#define OP_TLV_SIZE 16
#define REG_TLV_HEADER_LEN 4

u_int8_t class_to_use = MAD_CLASS_1_REG_ACCESS;

static int supports_icmd(mfile* mf);
static int mreg_send_wrapper(mfile* mf, u_int8_t* data, int r_icmd_size, int w_icmd_size);
static int mreg_send_raw(mfile* mf, u_int16_t reg_id, maccess_reg_method_t method, void* reg_data, u_int32_t reg_size, u_int32_t r_size_reg, u_int32_t w_size_reg, int* reg_status);

int return_by_reg_status(int reg_status)
{
    switch (reg_status)
    {
        case 1:
            return ME_REG_ACCESS_DEV_BUSY;

        case 2:
            return ME_REG_ACCESS_VER_NOT_SUPP;

        case 3:
            return ME_REG_ACCESS_UNKNOWN_TLV;

        case 4:
            return ME_REG_ACCESS_REG_NOT_SUPP;

        case 5:
            return ME_REG_ACCESS_CLASS_NOT_SUPP;

        case 6:
            return ME_REG_ACCESS_METHOD_NOT_SUPP;

        case 7:
            return ME_REG_ACCESS_BAD_PARAM;

        case 8:
            return ME_REG_ACCESS_RES_NOT_AVLBL;

        case 9:
            return ME_REG_ACCESS_MSG_RECPT_ACK;

        case 0xd:
            return ME_REG_ACCESS_ISSU_ONGOING;

        case 0xe:
            return ME_REG_ACCESS_NOT_SUPPORTED_BY_SECONDARY;

        case 0x22:
            return ME_REG_ACCESS_CONF_CORRUPT;

        case 0x24:
            return ME_REG_ACCESS_LEN_TOO_SMALL;

        case 0x20:
            return ME_REG_ACCESS_BAD_CONFIG;

        case 0x21:
            return ME_REG_ACCESS_ERASE_EXCEEDED;

        case 0x70:
            return ME_REG_ACCESS_INTERNAL_ERROR;

        default:
            return ME_REG_ACCESS_UNKNOWN_ERR;
    }
}

int supports_reg_access_smp(mfile* mf)
{
#ifndef NO_INBAND
    return mib_supports_reg_access_smp(mf) && supports_icmd(mf);
#endif
    (void)mf;
    return 0;
}

#if defined(__linux__) && !defined(__VMKERNEL_UW_NATIVE__)
#define MSEM_REG_SIZE 0x20
#define MSEM_SEM_TYPE_FLASH_PROGRAMMING 0x1
#define MSEM_OP_ALLOC_ID 0x1
#define MSEM_FLASH_REG_RETRIES 40 // as mflash waits for the flash semaphore

static const char* msem_method_name(maccess_reg_method_t method)
{
    return (method == MACCESS_REG_METHOD_GET) ? "GET" : "SET";
}

/* Over fwctl FW serves the flash registers only while the flash semaphore is held through MSEM (syndrome 0x3280be
 * otherwise), and a fwctl-only device has no VSEC semaphore. */
static int use_msem(mfile* mf)
{
    ul_ctx_t* ctx = mf->ul_ctx;

    return !ctx->msem_unsupported && (mf->tp == MST_FWCTL_CONTROL_DRIVER || mf->fwctl_fd > 0);
}

static int msem_access(mfile* mf,
                       maccess_reg_method_t method,
                       u_int32_t sem_val,
                       u_int32_t op,
                       u_int32_t* out_sem_val,
                       u_int32_t* out_counter)
{
    ul_ctx_t* ctx = mf->ul_ctx;
    u_int32_t data[MSEM_REG_SIZE / 4] = {0};
    int reg_status = 0;

    data[0] = mft_cpu_to_be32(MSEM_SEM_TYPE_FLASH_PROGRAMMING);
    data[1] = mft_cpu_to_be32(sem_val);
    data[2] = mft_cpu_to_be32(op);
    int rc = maccess_reg_ul(mf, REG_ID_MSEM, method, data, sizeof(data), sizeof(data), sizeof(data), &reg_status);
    if (reg_status == ME_REG_ACCESS_DEV_BUSY || reg_status == ME_REG_ACCESS_NOT_READY ||
        reg_status == ME_REG_ACCESS_INTERNAL_ERROR)
    {
        MTCR_LOG_ERROR("MSEM %s failed, reg_status=0x%x", msem_method_name(method), reg_status);
        return reg_status;
    }
    if (reg_status)
    {
        MTCR_LOG_INFO("FW refused MSEM (reg_status=0x%x), using the VSEC flash semaphore", reg_status);
        ctx->msem_unsupported = 1;
        return ME_NOT_IMPLEMENTED;
    }
    if (rc)
    {
        MTCR_LOG_ERROR("MSEM %s failed, rc=%d", msem_method_name(method), rc);
        return rc;
    }
    if (out_sem_val)
    {
        *out_sem_val = mft_be32_to_cpu(data[1]);
    }
    if (out_counter)
    {
        *out_counter = mft_be32_to_cpu(data[3]);
    }
    return ME_OK;
}

int msem_flash_lock(mfile* mf, unsigned int max_retries)
{
    ul_ctx_t* ctx = mf->ul_ctx;
    u_int32_t sem_val = 0;
    unsigned int retries = 0;
    int rc = ME_OK;

    if (!use_msem(mf))
    {
        return ME_NOT_IMPLEMENTED;
    }
    if (!ctx->msem_id)
    {
        rc = msem_access(mf, MACCESS_REG_METHOD_SET, 0, MSEM_OP_ALLOC_ID, NULL, &ctx->msem_id);
        // Nothing is held yet, so this lock can take the VSEC flash semaphore when the device has one; the next lock
        // tries MSEM again
        if (rc && rc != ME_NOT_IMPLEMENTED && is_gw_access(mf))
        {
            MTCR_LOG_INFO("MSEM failed over fwctl (rc=%d), using the VSEC flash semaphore for this lock", rc);
            return ME_NOT_IMPLEMENTED;
        }
        if (rc)
        {
            return rc;
        }
        if (!ctx->msem_id) // sem_val 0 means free, so it can not be an owner id
        {
            ctx->msem_unsupported = 1;
            return ME_NOT_IMPLEMENTED;
        }
    }
    while (1)
    { // FW ignores the write while another owner holds it, so write then read back (like the VSEC semaphore)
        rc = msem_access(mf, MACCESS_REG_METHOD_SET, ctx->msem_id, 0, NULL, NULL);
        if (!rc)
        {
            rc = msem_access(mf, MACCESS_REG_METHOD_GET, 0, 0, &sem_val, NULL);
        }
        if (rc && rc != ME_REG_ACCESS_DEV_BUSY && rc != ME_REG_ACCESS_NOT_READY)
        {
            return rc;
        }
        if (!rc && sem_val == ctx->msem_id)
        {
            ctx->msem_flash_held = 1;
            return ME_OK;
        }
        if (retries++ >= max_retries)
        {
            MTCR_LOG_DEBUG("MSEM flash semaphore is held by id 0x%x (rc=%d)", sem_val, rc);
            return rc ? rc : ME_SEM_LOCKED;
        }
        msleep(mft_backoff_ms(5) + 1);
    }
}

/* FW has one flash semaphore: MSEM and the VSEC one. A forced free from a VSEC open goes through the function's fwctl
 * device, if it has one. */
static int msem_free_by_pci(mfile* mf)
{
    ul_ctx_t* ctx = mf->ul_ctx;
    char path[DEV_NAME_SZ];
    if (ctx->msem_unsupported || mf->tp == MST_REMOTE || !mf->dinfo || mf->dinfo->type != MDEVS_TAVOR_CR ||
        fwctl_dev_path_by_pci(mf->dinfo->pci.domain, mf->dinfo->pci.bus, mf->dinfo->pci.dev, mf->dinfo->pci.func, path,
                              sizeof(path)))
    {
        return ME_NOT_IMPLEMENTED;
    }
    int saved_fd = mf->fwctl_fd;
    mf->fwctl_fd = open(path, O_RDWR | O_SYNC);
    int rc = (mf->fwctl_fd < 0) ? ME_NOT_IMPLEMENTED : msem_access(mf, MACCESS_REG_METHOD_SET, 0, 0, NULL, NULL);
    if (mf->fwctl_fd >= 0)
    {
        close(mf->fwctl_fd);
    }
    mf->fwctl_fd = saved_fd;
    return rc;
}

int msem_flash_unlock(mfile* mf, int force)
{
    ul_ctx_t* ctx = mf->ul_ctx;

    if (force && !use_msem(mf))
    {
        return msem_free_by_pci(mf);
    }
    if (!use_msem(mf) || (!ctx->msem_flash_held && !force))
    {
        return ME_NOT_IMPLEMENTED;
    }
    int rc = msem_access(mf, MACCESS_REG_METHOD_SET, 0, 0, NULL, NULL);
    ctx->msem_flash_held = 0; // even on failure, so the next flash access takes it again
    return rc;
}

static int is_flash_sem_reg(u_int16_t reg_id)
{
    return reg_id == REG_ID_MFPA || reg_id == REG_ID_MFBA || reg_id == REG_ID_MFBE;
}

/* The FW update registers that carry the update handle. */
static int is_fw_update_handle_reg(u_int16_t reg_id)
{
    return reg_id == REG_ID_MCC || reg_id == REG_ID_MCDA || reg_id == REG_ID_MCDD;
}

/* Returns 1 when the register was handled over fwctl (result in *rc), 0 when the caller should use the regular
 * transport. */
static int fwctl_reg_access(mfile* mf,
                            u_int16_t reg_id,
                            maccess_reg_method_t reg_method,
                            void* reg_data,
                            u_int32_t reg_size,
                            int* reg_status,
                            int* rc)
{
    ul_ctx_t* ctx = mf->ul_ctx;

    // The access mode chooses between fwctl and VSEC for a local PCI device only; IB and the other accesses keep theirs
    if (!access_mode_allows_prm_vsec(ctx->access_mode) && (mf->tp == MST_PCICONF || mf->tp == MST_PCI) &&
        mf->fwctl_fd <= 0)
    {
        MTCR_LOG_ERROR("Register 0x%04x not sent: access_mode=%s and no fwctl device is open", reg_id,
                       fwctl_access_mode_name(ctx->access_mode));
        *reg_status = 0;
        *rc = ME_UNSUPPORTED_ACCESS_TYPE;
        return 1;
    }
    if (mf->tp != MST_FWCTL_CONTROL_DRIVER && mf->fwctl_fd <= 0)
    {
        return 0;
    }
    int method = (reg_method == MACCESS_REG_METHOD_GET) ? FWCTL_METHOD_READ : FWCTL_METHOD_WRITE;
    int fd = (mf->fwctl_fd > 0) ? mf->fwctl_fd : mf->fd; // if fwctl_fd is valid and set, use it, otherwise use fd
    // a single flash register access (mstreg) takes the flash semaphore itself, mflash already holds it
    int msem_taken = 0;
    if (is_flash_sem_reg(reg_id) && !ctx->msem_flash_held)
    {
        int lock_rc = msem_flash_lock(mf, MSEM_FLASH_REG_RETRIES);
        if (lock_rc != ME_OK && lock_rc != ME_NOT_IMPLEMENTED)
        { // FW serves the flash registers whoever holds MSEM
            *reg_status = 0;
            *rc = lock_rc;
            return 1;
        }
        msem_taken = (lock_rc == ME_OK);
    }
    *rc = fwctl_control_access_register(fd, reg_data, reg_size, reg_id, method, reg_status, mf);
    if (*rc == -ENODEV && !fwctl_reopen_dev(mf))
    {
        fd = (mf->fwctl_fd > 0) ? mf->fwctl_fd : mf->fd;
        *rc = fwctl_control_access_register(fd, reg_data, reg_size, reg_id, method, reg_status, mf);
    }
    if (msem_taken && msem_flash_unlock(mf, 0))
    {
        MTCR_LOG_ERROR("Failed to free the MSEM flash semaphore after register 0x%04x", reg_id);
    }
    // FW keeps the update handle on the path that set MCC, so for every caller the update registers stay on fwctl
    if (!*rc && !(*reg_status) && reg_id == REG_ID_MCC && reg_method == MACCESS_REG_METHOD_SET)
    {
        ctx->fwctl_fw_update = 1;
    }
    if (mf->tp == MST_FWCTL_CONTROL_DRIVER || (!*rc && !(*reg_status)))
    {
        return 1;
    }
    if (reg_id == REG_ID_MSEM) // MSEM is the flash semaphore of fwctl users, a VSEC user takes the VSEC one
    {
        return 1;
    }
    if (!access_mode_allows_prm_vsec(ctx->access_mode))
    {
        MTCR_LOG_ERROR("Register 0x%04x failed over fwctl (rc=%d, reg_status=0x%x), not using VSEC since "
                       "access_mode=%s",
                       reg_id, *rc, *reg_status, fwctl_access_mode_name(ctx->access_mode));
        return 1;
    }
    // FW keeps the update handle on fwctl and answers a VSEC retry with status 0, so a failed access would look done
    if (ctx->fwctl_fw_update && is_fw_update_handle_reg(reg_id))
    {
        MTCR_LOG_ERROR("Register 0x%04x failed over fwctl (rc=%d, reg_status=0x%x), not using VSEC during a burn over "
                       "fwctl",
                       reg_id, *rc, *reg_status);
        return 1;
    }
    // FW does not serve every register over fwctl (e.g. MLOCK); only this access moves to VSEC
    MTCR_LOG_WARNING("Register 0x%04x failed over fwctl (rc=%d, reg_status=0x%x), using VSEC for this access", reg_id,
                     *rc, *reg_status);
    mf->icmd.syndrome = 0;
    *reg_status = 0;
    return 0;
}
#else
int msem_flash_lock(mfile* mf, unsigned int max_retries)
{
    (void)mf;
    (void)max_retries;
    return ME_NOT_IMPLEMENTED; // no fwctl here, the VSEC semaphore is used
}

int msem_flash_unlock(mfile* mf, int force)
{
    (void)mf;
    (void)force;
    return ME_NOT_IMPLEMENTED;
}
#endif

int maccess_reg_ul(mfile* mf, u_int16_t reg_id, maccess_reg_method_t reg_method, void* reg_data, u_int32_t reg_size, u_int32_t r_size_reg, u_int32_t w_size_reg, int* reg_status)
{
    MTCR_LOG_DEBUG("Sending Access Register:");
    MTCR_LOG_DEBUG("Register ID: 0x%04x", reg_id);
    MTCR_LOG_DEBUG("Register Size: %d bytes", reg_size);
    int rc = -1;

    class_to_use = MAD_CLASS_1_REG_ACCESS;
    if ((mf == NULL) || (reg_data == NULL) || (reg_status == NULL) || (reg_size <= 0))
    {
        return ME_BAD_PARAMS;
    }
#ifdef ENABLE_MTCR_REMOTE
    /* Remote devices: forward the whole register access rather than driving the
     * icmd handshake over the wire. The server runs it locally, so the FW
     * semaphore is never held across the network. Placed before the size check
     * below, which reads local device state a remote mfile never populates. */
    if (mf->is_remote)
    {
        return mtcr_remote_maccess_reg(mf, reg_id, reg_method, reg_data, reg_size, reg_status);
    }
#endif
    /* check register size */
    unsigned int max_size = (unsigned int)mget_max_reg_size_ul(mf, reg_method);

    if (reg_size > (unsigned int)max_size)
    {
        /* reg too big */
        return ME_REG_ACCESS_SIZE_EXCEEDS_LIMIT;
    }

#ifndef MST_UL
    if (mf->flags & MDEVS_MLNX_OS)
    {
        rc = mos_reg_access_raw(mf, reg_id, reg_method, reg_data, reg_size, reg_status);
        if (!rc)
        {
            return ME_OK;
        }
    }
#endif

#if defined(__linux__) && !defined(__VMKERNEL_UW_NATIVE__)
    /* fwctl reaches only the Core FW, so the PCI target stays on the VSC ICMD path. */
    if (!ICMD_TARGET_IS_PCI(mf) && fwctl_reg_access(mf, reg_id, reg_method, reg_data, reg_size, reg_status, &rc))
    {
        return (*reg_status) ? *reg_status : rc;
    }
#endif

    if (mf->tp != MST_IB)
    { /* Non-IB connection */
        rc = mreg_send_raw(mf, reg_id, reg_method, (u_int32_t*)reg_data, reg_size, r_size_reg, w_size_reg, reg_status);
        /* support PCI space */
        if (return_by_reg_status(*reg_status) == ME_REG_ACCESS_REG_NOT_SUPP)
        {
            /* With ICMD_TARGET_PCI the caller chose the PCIe FW, so its REG_NOT_SUPP is final. */
            if (VSEC_PXIR_SUPPORT(mf) && !ICMD_TARGET_IS_PCI(mf))
            { /* If supported - attempt to */
                /* send the register on PCI VSC */
                /* space */
                swap_pci_address_space(mf);
                rc = mreg_send_raw(mf, reg_id, reg_method, reg_data, reg_size, r_size_reg, w_size_reg, reg_status);
                MTCR_LOG_DEBUG(
                  "Entered PCI VSC space support flow. Second attempt to run mreg_send_raw with VSC address space: %d returned with rc: %d. Restoring address space back to CORE's address space",
                  mf->address_space,
                  rc);
            }
        }
    }
    else
    { /* IB connection: */
        if (reg_size <= INBAND_MAX_REG_SIZE)
        {
            if (supports_reg_access_smp(mf))
            {
                rc = mreg_send_raw(mf, reg_id, reg_method, reg_data, reg_size, r_size_reg, w_size_reg, reg_status);
            }
            if ((rc == ME_OK) && (*reg_status == 0))
            {
                MTCR_LOG_DEBUG("AccessRegister SMP Sent Successfully!");
                return ME_OK;
            }
            else
            {
                MTCR_LOG_DEBUG("AccessRegister Class SMP Failed!");
                MTCR_LOG_DEBUG("Mad Status: 0x%08x", rc);
                MTCR_LOG_DEBUG("Register Status: 0x%08x", *reg_status);
                class_to_use = MAD_CLASS_A_REG_ACCESS;
            }
        }

        if ((reg_size <= INBAND_MAX_REG_SIZE_CLS_A) && (supports_reg_access_cls_a_ul(mf, reg_method)))
        {
            class_to_use = MAD_CLASS_A_REG_ACCESS;
            rc = mreg_send_raw(mf, reg_id, reg_method, reg_data, reg_size, r_size_reg, w_size_reg, reg_status);
            if ((rc == ME_OK) && (*reg_status == 0))
            {
                MTCR_LOG_DEBUG("AccessRegister Class 0xA Sent Successfully!");
                return ME_OK;
            }
            else
            {
                MTCR_LOG_DEBUG("AccessRegister Class 0xA Failed!");
                MTCR_LOG_DEBUG("Mad Status: 0x%08x", rc);
                MTCR_LOG_DEBUG("Register Status: 0x%08x", *reg_status);
                class_to_use = MAD_CLASS_1_REG_ACCESS;
            }
        }

        if (supports_reg_access_gmp_ul(mf, reg_method))
        {
            rc = mib_send_gmp_access_reg_mad_ul(mf, (u_int32_t*)reg_data, reg_size, reg_id, reg_method, reg_status);
            if ((rc == ME_OK) && (*reg_status == 0))
            {
                MTCR_LOG_DEBUG("AccessRegisterGMP Sent Successfully!");
                return ME_OK;
            }
            MTCR_LOG_DEBUG("AccessRegisterGMP Failed!");
            MTCR_LOG_DEBUG("Mad Status: 0x%08x", rc);
            MTCR_LOG_DEBUG("Register Status: 0x%08x", *reg_status);
        }

        /* Fallback - Attempting SMP as last resort. */
        if (supports_reg_access_smp(mf))
        {
            class_to_use = MAD_CLASS_1_REG_ACCESS;
            rc = mreg_send_raw(mf, reg_id, reg_method, reg_data, reg_size, r_size_reg, w_size_reg, reg_status);
        }
        else
        {
            return ME_REG_ACCESS_NOT_SUPPORTED;
        }
    }

    if (rc)
    {
        return rc;
    }
    else if (*reg_status)
    {
        return return_by_reg_status(*reg_status);
    }
    return ME_OK;
}

static int pci_icmd_spaces_selectable(mfile* mf)
{
    int home_space = mf->address_space;
    int space = AS_PCI_ALL_ICMD;
    int rc = mset_addr_space(mf, space);

    if (rc == 0)
    {
        space = AS_PCI_GLOBAL_SEMAPHORE;
        rc = mset_addr_space(mf, space);
    }
    if (rc != 0)
    {
        MTCR_LOG_ERROR("maccess_reg_target: address space 0x%x is not selectable (rc=%d)", space, rc);
    }
    if (mset_addr_space(mf, home_space) != 0)
    {
        /* Leave the handle as the caller had it, even when that space is not selectable. */
        mf->address_space = home_space;
    }
    return rc == 0;
}

static void set_icmd_target(mfile* mf, icmd_target_t target)
{
    ul_ctx_t* ctx = mf->ul_ctx;

    MTCR_LOG_DEBUG("ICMD target %d -> %d", (int)ctx->icmd_target, (int)target);
    ctx->icmd_target = target;
    /* Mailbox size and DMA support belong to the interface; the next icmd_open() reads them from the new one. */
    mf->icmd.icmd_opened = 0;
}

int maccess_reg_target_ul(mfile* mf,
                          u_int16_t reg_id,
                          maccess_reg_method_t reg_method,
                          void* reg_data,
                          u_int32_t reg_size,
                          u_int32_t r_size_reg,
                          u_int32_t w_size_reg,
                          int* reg_status,
                          icmd_target_t target)
{
    int rc = 0;

    if (target == ICMD_TARGET_DEFAULT)
    {
        return maccess_reg_ul(mf, reg_id, reg_method, reg_data, reg_size, r_size_reg, w_size_reg, reg_status);
    }
    if (!mf || !mf->ul_ctx || (target != ICMD_TARGET_PCI))
    {
        MTCR_LOG_ERROR("maccess_reg_target: bad parameters (mf=%p, target=%d, reg_id=0x%04x)", (void*)mf, (int)target,
                       reg_id);
        return ME_BAD_PARAMS;
    }
#if defined(__VMKERNEL_UW_NATIVE__)
    /* The ESXi open marks the PCI spaces offered without probing them, and nmst retries a rejected PCI-space access in
     * the Core space, so the target cannot be enforced. */
    MTCR_LOG_ERROR("maccess_reg_target: target %d is not supported on ESXi (reg_id=0x%04x)", (int)target, reg_id);
    return ME_ICMD_NOT_SUPPORTED;
#endif
    /* Only a local pciconf handle has its own VSC to select the PCI ICMD spaces. Other types carry the target into a
     * transport that ignores it: a remote server's own mfile, fwctl (Core FW only), or a cable or LinkX link. A
     * pciconf handle with fwctl_fd keeps its VSC path for this target (see maccess_reg_ul()). */
    if (mf->tp != MST_PCICONF)
    {
        MTCR_LOG_ERROR("maccess_reg_target: target %d is not reachable from handle type 0x%x (reg_id=0x%04x)",
                       (int)target, (unsigned)mf->tp, reg_id);
        return ME_ICMD_NOT_SUPPORTED;
    }
#if defined(__linux__) && !defined(__VMKERNEL_UW_NATIVE__)
    /* The PCI target is reachable only over VSC, which an access_mode that names no VSEC path forbids for PRM
     * registers. */
    if (!access_mode_allows_prm_vsec(((ul_ctx_t*)mf->ul_ctx)->access_mode))
    {
        MTCR_LOG_ERROR("maccess_reg_target: target %d needs VSEC, not sent since access_mode=%s (reg_id=0x%04x)",
                       (int)target, fwctl_access_mode_name(((ul_ctx_t*)mf->ul_ctx)->access_mode), reg_id);
        return ME_UNSUPPORTED_ACCESS_TYPE;
    }
#endif
    /* Switching the target reopens the ICMD interface, which forgets the caller's semaphore hold and then releases
     * it (icmd_open(), icmd_init_vcr()). */
    if (mf->icmd.took_semaphore)
    {
        MTCR_LOG_ERROR("maccess_reg_target: ICMD semaphore is held, cannot send reg_id=0x%04x to target %d", reg_id,
                       (int)target);
        return ME_SEM_LOCKED;
    }
    /* The space macros ignore mset_addr_space() failures, so an unselectable space would send the register elsewhere.
     * Without a functional VSC there is no space to select. */
    if (!mf->functional_vsec_supp || !pci_icmd_spaces_selectable(mf))
    {
        MTCR_LOG_ERROR("maccess_reg_target: PCI ICMD spaces are not available (functional_vsec_supp=%d, reg_id=0x%04x)",
                       mf->functional_vsec_supp, reg_id);
        return ME_ICMD_NOT_SUPPORTED;
    }

    set_icmd_target(mf, target);
    rc = maccess_reg_ul(mf, reg_id, reg_method, reg_data, reg_size, r_size_reg, w_size_reg, reg_status);
    set_icmd_target(mf, ICMD_TARGET_DEFAULT);
    return rc;
}

int supports_reg_access_gmp_ul(mfile* mf, maccess_reg_method_t reg_method)
{
#ifndef NO_INBAND
    return mib_supports_reg_access_gmp(mf, reg_method);
#else
    (void)mf;
    (void)reg_method;
    return 0;
#endif
}

int supports_reg_access_cls_a_ul(mfile* mf, maccess_reg_method_t reg_method)
{
#ifndef NO_INBAND
    return mib_supports_reg_access_cls_a(mf, reg_method);
#else
    (void)mf;
    (void)reg_method;
    return 0;
#endif
}

int mib_send_cls_a_access_reg_mad_ul(mfile* mf, u_int8_t* data)
{
#ifndef NO_INBAND
    return mib_send_cls_a_access_reg_mad(mf, data);
#else
    (void)mf;
    (void)data;
    return 0;
#endif
}

int mib_send_gmp_access_reg_mad_ul(mfile* mf, u_int32_t* data, u_int32_t reg_size, u_int32_t reg_id, maccess_reg_method_t reg_method, int* reg_status)
{
#ifndef NO_INBAND
    return mib_send_gmp_access_reg_mad(mf, data, reg_size, reg_id, reg_method, reg_status);
#else
    (void)mf;
    (void)data;
    (void)reg_size;
    (void)reg_id;
    (void)reg_method;
    (void)reg_status;
    return 0;
#endif
}

/*/////////////////  Function that sends the register via the correct interface /////////////////////////// */

static int mreg_send_wrapper(mfile* mf, u_int8_t* data, int r_icmd_size, int w_icmd_size)
{
    int rc;

    if (mf->tp == MST_IB)
    { /* inband access */
        rc = maccess_reg_mad(mf, data);
        if (rc)
        {
            /* printf("-E- 2. Access reg mad failed with rc = %#x\n", rc); */
            return ME_MAD_SEND_FAILED;
        }
    }
    else if (supports_icmd(mf))
    {
#if defined(MST_UL) && !defined(MST_UL_ICMD)
        if (mf->functional_vsec_supp)
        { /* we support accessing fw via icmd space */
            rc = icmd_send_command_int(mf, FLASH_REG_ACCESS, data, w_icmd_size, r_icmd_size, 0);
            if (rc)
            {
                return rc;
            }
        }
        else if (mf->tp == MST_IB)
        { /* send register via inband (maccess_reg_mad will open the device as inband thus consecutives calls will go to */
            /* the first if) */
            rc = maccess_reg_mad(mf, data);
            if (rc)
            {
                /* printf("-E- 2. Access reg mad failed with rc = %#x\n", rc); */
                return ME_MAD_SEND_FAILED;
            }
        }
        else
        {
            return icmd_send_command_int(mf, FLASH_REG_ACCESS, data, w_icmd_size, r_icmd_size, 0);
        }
#else
        rc = icmd_send_command_int(mf, FLASH_REG_ACCESS, data, w_icmd_size, r_icmd_size, 0);
        if (rc)
        {
            return rc;
        }
#endif
    }
    else
    {
        return ME_NOT_IMPLEMENTED;
    }
    return ME_OK;
}

static int mreg_send_raw(mfile* mf, u_int16_t reg_id, maccess_reg_method_t method, void* reg_data, u_int32_t reg_size, u_int32_t r_size_reg, u_int32_t w_size_reg, int* reg_status)
{
    /* printf("-D- reg_id = %d, reg_size = %d, r_size_reg = %d , w_size_reg = %d */
    /* \n",reg_id,reg_size,r_size_reg,w_size_reg); */
    int mad_rc, cmdif_size = 0;
    struct OperationTlv tlv;
    struct reg_tlv tlv_info;
    u_int8_t buffer[1024] = {0};

    init_operation_tlv(&(tlv), reg_id, method);
    /* Fill Reg TLV */
    memset(&tlv_info, 0, sizeof(tlv_info));
    tlv_info.Type = TLV_REG;
    tlv_info.len = (reg_size + REG_TLV_HEADER_LEN) >> 2; /* length is in dwords */

    /* Pack the mad */

    cmdif_size += OperationTlv_pack(&tlv, buffer);
    cmdif_size += reg_tlv_pack(&tlv_info, buffer + OP_TLV_SIZE);
    /* put the reg itself into the buffer */
    memcpy(buffer + OP_TLV_SIZE + REG_TLV_HEADER_LEN, reg_data, reg_size);
    cmdif_size += reg_size;

#ifdef _ENABLE_DEBUG_
    fprintf(stdout, "-I-Tlv's of Data Sent:\n");
    fprintf(stdout, "\tOperation Tlv\n");
    OperationTlv_dump(&tlv, stdout);
    fprintf(stdout, "\tReg Tlv\n");
    reg_tlv_dump(&tlv_info, stdout);
#endif
    /* printf("-D- reg_info.len = |%d, OP_TLV: %d, REG_TLV= %d, cmdif_size = %d\n", reg_info.len, OP_TLV_SIZE, */
    /* REG_RLV_HEADER_LEN, cmdif_size); update r/w_size_reg with the size of op tlv and reg tlv as we need to read/write */
    /* them as well */
    r_size_reg += OP_TLV_SIZE + REG_TLV_HEADER_LEN;
    w_size_reg += OP_TLV_SIZE + REG_TLV_HEADER_LEN;
    /* printf("-D- reg_size = %d, r_size_reg = %d , w_size_reg = %d \n",reg_size,r_size_reg,w_size_reg); */

    if (class_to_use == MAD_CLASS_A_REG_ACCESS)
    {
        mad_rc = mib_send_cls_a_access_reg_mad_ul(mf, buffer);
#ifdef ENABLE_NVML
    }
    else if (mf->tp == MST_NVML)
    {
        mad_rc = nvml_reg_access(buffer, reg_size + OP_TLV_SIZE + REG_TLV_HEADER_LEN, reg_id, reg_status, method == MACCESS_REG_METHOD_SET, mf->nvml_device);
#endif
    }
    else
    {
        mad_rc = mreg_send_wrapper(mf, buffer, r_size_reg, w_size_reg);
    }
    /* Unpack the mad */
    OperationTlv_unpack(&tlv, buffer);
    reg_tlv_unpack(&tlv_info, buffer + OP_TLV_SIZE);
    /* copy register back from the buffer */
    memcpy(reg_data, buffer + OP_TLV_SIZE + REG_TLV_HEADER_LEN, reg_size);

#ifdef _ENABLE_DEBUG_
    fprintf(stdout, "-I-Tlv's of Data Received:\n");
    fprintf(stdout, "\tOperation Tlv\n");
    OperationTlv_dump(&tlv, stdout);
    fprintf(stdout, "\tReg Tlv\n");
    reg_tlv_dump(&tlv_info, stdout);
#endif
    /* Update the return status. */
    /* in RM Driver, TLV is not returned with updated status and the register status is already handled in RM Driver */
    /* reg access function. */
    if (mf->tp != MST_NVML)
    {
        *reg_status = tlv.status;
    }
    if (mad_rc)
    {
        return mad_rc;
    }
    return ME_OK;
}

static int supports_icmd(mfile* mf)
{
    u_int32_t dev_id = 0;

    if (mf->tp == MST_FWCTL_CONTROL_DRIVER)
    {
        return 1;
    }

    if (read_device_id(mf, &dev_id) != 4)
    { /* cr might be locked and retured 0xbad0cafe but we dont care we search for device that supports icmd */
        return 0;
    }
    return 1;
}

int mget_max_reg_size_ul(mfile* mf, maccess_reg_method_t reg_method)
{
    if (mf->acc_reg_params.max_reg_size[reg_method])
    {
        return mf->acc_reg_params.max_reg_size[reg_method];
    }
    else if (supports_reg_access_gmp_ul(mf, reg_method))
    {
        mf->acc_reg_params.max_reg_size[reg_method] = INBAND_MAX_GMP_REG_SIZE;
    }
    else if (supports_reg_access_cls_a_ul(mf, reg_method))
    {
        mf->acc_reg_params.max_reg_size[reg_method] = INBAND_MAX_REG_SIZE_CLS_A;
    }
    else if (mf->flags & MDEVS_IB)
    {
        mf->acc_reg_params.max_reg_size[reg_method] = INBAND_MAX_REG_SIZE;
    }
    else if (mf->tp == MST_NVML)
    {
        mf->acc_reg_params.max_reg_size[reg_method] = RM_DRIVER_MAX_REG_SIZE;
    }
    else if (mf->flags & MDEVS_MLNX_OS)
    {
        mf->acc_reg_params.max_reg_size[reg_method] = INBAND_MAX_REG_SIZE;
    }
    else if (mf->flags & MDEVS_FWCTX)
    {
        mf->acc_reg_params.max_reg_size[reg_method] = FWCTX_MAX_REG_SIZE;
    }
    else if (supports_icmd(mf))
    {
        mf->acc_reg_params.max_reg_size[reg_method] = ICMD_MAX_REG_SIZE;
    }
    return mf->acc_reg_params.max_reg_size[reg_method];
}

int mclear_pci_semaphore_ul(const char* name)
{
    mfile* mf;
    int rc = ME_OK;

    mf = mopen_ul_int(name, Clear_Vsec_Semaphore);
    if (!mf)
    {
        return ME_ERROR;
    }
    if ((mf->tp & (MST_PCICONF | MST_PCI)) == 0)
    {
        rc = ME_UNSUPPORTED_ACCESS_TYPE;
    }
    mclose_ul(mf);
    return rc;
}

int mvpd_read4_ul_int(mfile* mf, unsigned int offset, u_int8_t value[4])
{
    char proc_dev[64];

    if (!(mf->dinfo))
    {
        errno = EPERM;
        return -1;
    }
    if ((ul_ctx_t*)mf->ul_ctx && ((ul_ctx_t*)mf->ul_ctx)->via_driver)
    {
        return mst_driver_vpd_read4(mf, offset, value);
    }
    u_int32_t domain = (mf->dinfo)->pci.domain;
    u_int8_t bus = (mf->dinfo)->pci.bus;
    u_int8_t dev = (mf->dinfo)->pci.dev;
    u_int8_t func = (mf->dinfo)->pci.func;

    /**************************/
    /*
     * In case ioctl is not defined or failed.
     * Secondary way using File System
     */

    sprintf(proc_dev, "/sys/bus/pci/devices/%04x:%02x:%02x.%d/vpd", domain, bus, dev, func);
    FILE* f = fopen(proc_dev, "r");

    if (!f)
    {
        /* fprintf(stderr, "Failed to open (%s) for reading: %s\n", proc_dev, strerror(errno)); */
        return errno;
    }

    setvbuf(f, NULL, _IONBF, 0);
    if (fseek(f, offset, SEEK_SET))
    {
        /* fprintf(stderr, "Reached End Of File: %s\n", strerror(errno)); */
        fclose(f);
        return errno;
    }
    if (fread(value, 1, 4, f) < 1)
    {
        /* fprintf(stderr, "Failed to read from (%s): %s\n", proc_dev, strerror(errno)); */
        fclose(f);
        return errno;
    }
    fclose(f);
    return 0;
}

int mvpd_read4_ul(mfile* mf, unsigned int offset, u_int8_t value[4])
{
    if (offset % 4)
    {
        u_int8_t qword[8] = {0};
        int rc = 0;
        unsigned int aligned_offset = (offset / 4) * 4;
        rc = mvpd_read4_ul_int(mf, aligned_offset, qword);
        if (rc)
        {
            return rc;
        }
        rc = mvpd_read4_ul_int(mf, aligned_offset + 4, qword + 4);
        memcpy(value, qword + (offset % 4), 4);
        return 0;
    }
    else
    {
        return mvpd_read4_ul_int(mf, offset, value);
    }
}

int get_dma_pages(mfile* mf, struct mtcr_page_info* page_info, int page_amount)
{
#if !defined(__VMKERNEL_UW_NATIVE__)
    int page_size = sysconf(_SC_PAGESIZE);
    int size_to_allocate = page_amount * page_size;
    int page_counter;
    int ret_value;

    /* Parameters validation. */
    if (!mf || !page_info)
    {
        return -1;
    }

    /* Save the page amount. */
    page_info->page_amount = page_amount;
    mf->user_page_list.page_amount = page_amount;

    if (mf->tp == MST_FWCTL_CONTROL_DRIVER)
    {
        mf->umem_buff = mlx5lib_alloc_umem_mkey_buff(mf, size_to_allocate, page_size);
        if (!mf->umem_buff)
        {
            fprintf(stderr, "Failed to allocate umem buffer\n");
            return -1;
        }
        /* Keep the real buffer pointer for user-space access */
        mf->user_page_list.page_list = (char*)mf->umem_buff->buff;
        mf->umem_id = mf->umem_buff->umem_id;

        page_info->page_pointer_start = (uint64_t)(uintptr_t)mf->user_page_list.page_list;
    }
    else
    {
        /* Allocate user buffer. */
        mf->user_page_list.page_list = memalign(page_size, size_to_allocate);
        if (!mf->user_page_list.page_list)
        {
            return -1;
        }

        /* We need to call mlock after the pages allocation in order to */
        /*   lock the virtual address space into RAM and preventing that */
        /*   memory from being paged to the swap area. */
        mlock(mf->user_page_list.page_list, size_to_allocate);

        /* Save the start buffer pointer as an integer. */
        page_info->page_pointer_start = (unsigned long)mf->user_page_list.page_list;

        /* Pin the memory in the kernel space. */
        ret_value = ioctl(mf->fd, PCICONF_GET_DMA_PAGES, page_info);

        if (ret_value)
        {
            /* Failed to get dma address. */
            /* Release the memory. */
            release_dma_pages(mf, page_amount);
            return -1;
        }
    }

    /* Save virtual addresses and read 100 bytes from each page */
    for (page_counter = 0; page_counter < page_amount; page_counter++)
    {
        size_t offset = (size_t)page_counter * page_size;
        void* vptr = (void*)(mf->user_page_list.page_list + offset);
        page_info->page_addresses_array[page_counter].virtual_address = (uint64_t)(uintptr_t)vptr;
    }

    return 0;

#else
    (void)mf;
    (void)page_info;
    (void)page_amount;

    /* MST VMWare driver is unsupported. */
    return -1;
#endif /* if !defined(__VMKERNEL_UW_NATIVE__) */
}

int release_dma_pages(mfile* mf, int page_amount)
{
#if !defined(__VMKERNEL_UW_NATIVE__)
    struct mtcr_page_info page_info;

    /* Parameter validation. */
    if (!mf)
    {
        return -1;
    }

    if (mf->tp == MST_FWCTL_CONTROL_DRIVER)
    {
        mlx5lib_free_umem_mkey_buff(mf);
    }
    else
    {
        page_info.page_amount = page_amount;
        ioctl(mf->fd, PCICONF_RELEASE_DMA_PAGES, &page_info);
        free(mf->user_page_list.page_list);
    }

    mf->user_page_list.page_list = NULL;
    mf->user_page_list.page_amount = 0;
    mf->umem_buff = NULL;
    mf->umem_id = 0;

    return 0;

#else
    (void)mf;

    /* MST VMWare driver is unsupported. */
    return -1;
#endif
}

int read_dword_from_conf_space(mfile* mf, u_int32_t offset, u_int32_t* data)
{
#if !defined(__VMKERNEL_UW_NATIVE__)
    int ret = 0;

    /* Parameters validation. */
    if (!mf || !data)
    {
        return -1;
    }
    struct mtcr_read_dword_from_config_space read_config_space;
    read_config_space.offset = offset;
    read_config_space.data = 0;

    /* Read from the configuration space. */
    ret = ioctl(mf->fd, PCICONF_READ_DWORD_FROM_CONFIG_SPACE, &read_config_space);
    *data = read_config_space.data;

    return ret;

#else
    (void)mf;
    (void)offset;
    (void)data;

    /* MST VMWare driver is unsupported. */
    return -1;
#endif
}

int is_remote_dev(mfile* mf)
{
    if (mf)
    {
        return mf->is_remote;
    }

    return 0;
}

static int check_zf_through_memory(mfile* mf)
{
    uint32_t gis = 0; /* Global image status */
    size_t gis_address = 0;

    switch (mf->device_hw_id)
    {
        case DeviceQuantum3_HwId:
        case DeviceNVLink6_Switch_HwId:
            gis_address = 0x152080;
            break;

        case DeviceSpectrum6_HwId:
            gis_address = 0x157c04;
            break;

        default:
            return 0; /* Device does not support Zombiefish mode */
    }
    int rc = mread4(mf, gis_address, &gis);

    if (rc != 4)
    {
        MTCR_LOG_ERROR("Failed to read global_image_status from CR space (BAR0).");
        return 0;
    }

    gis = EXTRACT(gis, 0, 16); /* Extract the first 16 bits */
    MTCR_LOG_DEBUG("check_zf_through_memory: gis_address: 0x%zx, gis: 0x%x", gis_address, gis);

    return gis == AUTHENTICATION_FAILURE;
}

static int check_zf_through_vsc(mfile* mf)
{
    int prev_address_space = mf->address_space;

    mset_addr_space(mf, AS_RECOVERY);

    uint32_t first_dword = 0;
    int rc = mread4(mf, INITIALIZING_BIT_OFFSET_IN_VSC_RECOVERY_SPACE, &first_dword);

    if (rc != 4)
    {
        mset_addr_space(mf, prev_address_space);
        MTCR_LOG_ERROR("Failed to read the first dword in VSC recovery space.");
        return 0;
    }

    uint32_t in_recovery = EXTRACT(first_dword, 1, 1);       /* Extract bit 1 */
    uint32_t flash_control_vld = EXTRACT(first_dword, 2, 1); /* Extract bit 2 */
    uint32_t initializing = EXTRACT(first_dword, 0, 1);      /* Extract bit 0 */
    MTCR_LOG_DEBUG("Reading from VSC space: 0x%x. in_recovery: %u, flash_control_vld: %u, initializing: %u",
               mf->address_space, in_recovery, flash_control_vld, initializing);

    mf->vsc_recovery_space_flash_control_vld = flash_control_vld;
    mset_addr_space(mf, prev_address_space);

    if (in_recovery && initializing)
    {
        MTCR_LOG_DEBUG("Device with HW ID: 0x%x is in ZombieFish mode. flash_control_vld: %u", mf->device_hw_id, flash_control_vld);
        return 1;
    }

    return 0;
}

int is_zombiefish_device(mfile* mf)
{
    if (mread4(mf, HW_ID_ADDR, &mf->device_hw_id) != 4)
    {
        return 0;
    }
    if ((mf->device_hw_id != DeviceConnectX8_HwId) && (mf->device_hw_id != DeviceConnectX8_Pure_PCIe_Switch_HwId) && (mf->device_hw_id != DeviceQuantum3_HwId) &&
        (mf->device_hw_id != DeviceNVLink6_Switch_HwId) && (mf->device_hw_id != DeviceConnectX9_HwId) &&
        (mf->device_hw_id != DeviceConnectX7_HwId) && (mf->device_hw_id != DeviceBlueField3_HwId) && (mf->device_hw_id != DeviceConnectX9_Pure_PCIe_Switch_HwId) &&
        (mf->hw_dev_id != DeviceSpectrum6_HwId))
    {
        return 0;
    }

    switch (mf->tp)
    {
        case MST_PCI:
            mf->is_zombiefish = check_zf_through_memory(mf);
            return mf->is_zombiefish;

        case MST_PCICONF:
            mf->is_zombiefish = check_zf_through_vsc(mf);
            return mf->is_zombiefish;

        default:
            return 0;
    }
}

int read_device_id(mfile* mf, u_int32_t* device_id)
{
    if (!mf || !device_id)
    {
        return -1;
    }
    int rc = 0;
    unsigned hw_id_address = mf->cr_space_offset + HW_ID_ADDR;
#ifdef ENABLE_NVML
    if (mf->tp == MST_NVML)
    {
        *device_id = nvml_get_device_id(mf->nvml_device);
        mf->hw_dev_id = (*device_id & 0xffff);
        mf->functional_device_id = resolve_functional_device_id(mf->hw_dev_id, mf->rev_id, mf->pci_device_id);
        return 4;
    }
#endif

    rc = mread4(mf, hw_id_address, device_id);
    mf->rev_id = EXTRACT(*device_id, 16, 4);
    *device_id = (*device_id & 0xffff);

    // Accesing GPU Devices directly via PCIe is not always possible,
    // so we need to get the HW device ID from the PCI device ID in case of failure.
    // pciconf cannot reach the GPU CR-space offset, so there the read is not the HW ID register,
    // even when it looks like a GPU ID (GR150 reads GB100's ID there).
    int is_gpu = mf->dinfo && is_gpu_pci_device(mf->dinfo->pci.dev_id);
    int pciconf_read = (mf->tp == MST_PCICONF);
    int hw_id_read_failed = !is_gpu_device(*device_id);
    if (is_gpu && (pciconf_read || hw_id_read_failed))
    {
        mf->rev_id = 0;
        *device_id = get_hw_dev_id_by_pci_id(mf->dinfo->pci.dev_id);
        rc = 4;
    }

    // For Bluefield4 device, the HW device ID is 0x224, but need to check the PCI device ID
    if (mf->dinfo && is_bluefield4_pci_device(mf->dinfo->pci.dev_id))
    {
        mf->pci_device_id = mf->dinfo->pci.dev_id;
    }
    
    mf->hw_dev_id = (*device_id & 0xffff);
    mf->functional_device_id = resolve_functional_device_id(mf->hw_dev_id, mf->rev_id, mf->pci_device_id);
    MTCR_LOG_DEBUG("MTCR:read_device_id: mf->hw_dev_id:0x%x", mf->hw_dev_id);
    return rc;
}

int is_pcie_switch_device(mfile* mf)
{
    char device_buffer[DEV_NAME_SZ];
    char device_path[DEV_NAME_SZ];
    int counter;
    char* fgets_output;

    struct pcie_switch_device_id
    {
        unsigned int device_id;
    } devs[] = {
      {0x1976}, /* ConnectX6dx (Schrodinger). */
      {0x1979}, /* ConnectX7 (FreysaP1011). */
      {0x197d}, /* ConnectX8 Bridge. */
      {0x197e}  /* ConnectX9 Bridge. */
    };

    /* take care of corrupted input */
    if (!mf || !mf->dinfo)
    {
        return 0;
    }

    /* write to device_path the linux device path */
    snprintf(device_path, DEV_NAME_SZ - 1, "/sys/bus/pci/devices/%04x:%02x:%02x.%x/device", mf->dinfo->pci.domain, mf->dinfo->pci.bus, mf->dinfo->pci.dev, mf->dinfo->pci.func);

    FILE* device = fopen(device_path, "r");

    if (!device)
    {
        return 0;
    }

    /* write to device_buffer the device name */
    fgets_output = fgets(device_buffer, DEV_NAME_SZ, (FILE*)device);
    fclose(device);
    if (!fgets_output)
    {
        return 0;
    }

    char* temp = strchr(device_buffer, '\n'); /* Finds first '\n' */

    if (temp)
    {
        /* Remove '\n' */
        *temp = '\0';
    }

    unsigned int dev_id_converted = strtoul(device_buffer, NULL, 16);

    /* iterate over pcie_switch_devices and check if dev_id_converted is there */
    int num_devs = sizeof(devs) / sizeof(struct pcie_switch_device_id);

    for (counter = 0; counter < num_devs; counter++)
    {
        if (devs[counter].device_id == dev_id_converted)
        {
            return 1;
        }
    }
    return 0;
}

#define DATA_WIDTHS_NUM 4

typedef struct width2dtype
{
    u_int8_t addr_width;
    DType dtype;
} width2dtype_t;

width2dtype_t width2dtype_arr[DATA_WIDTHS_NUM] = {{0, MST_NOADDR}, {1, MST_DIMM}, {2, MST_GAMLA}, {4, MST_TAVOR}};

int mset_i2c_addr_width(mfile* mf, u_int8_t addr_width)
{
    int i;

    for (i = 0; i < DATA_WIDTHS_NUM; i++)
    {
        if (width2dtype_arr[i].addr_width == addr_width)
        {
            mf->dtype = width2dtype_arr[i].dtype;
            return 0;
        }
    }
    return 1;
}

int mget_i2c_addr_width(mfile* mf, u_int8_t* addr_width)
{
    int i;

    for (i = 0; i < DATA_WIDTHS_NUM; i++)
    {
        if (width2dtype_arr[i].dtype == mf->dtype)
        {
            *addr_width = width2dtype_arr[i].addr_width;
            return 0;
        }
    }
    return 1;
}

unsigned char mset_i2c_secondary(mfile* mf, unsigned char new_i2c_secondary)
{
    unsigned char ret;

    if (mf)
    {
        ret = mf->i2c_secondary;
        mf->i2c_secondary = new_i2c_secondary;
    }
    else
    {
        ret = 0xff;
    }
    return ret;
}

unsigned char mget_i2c_secondary(mfile* mf)
{
    if (mf)
    {
        return mf->i2c_secondary;
    }
    return 0;
}

void switch_access_funcs(mfile* mf)
{
#ifdef CABLES_SUPPORT
    ul_ctx_t* ctx = mf->ul_ctx;

    if (mf->tp == MST_CABLE)
    {
        ctx->mread4 = mcables_read4;
        ctx->mwrite4 = mcables_write4;
        ctx->mread4_block = (f_mread4_block)mcables_read4_block;
        ctx->mwrite4_block = (f_mwrite4_block)mcables_write4_block;
        ctx->mclose = mcables_close;
    }
    else
    {
        ctx->mread4 = mtcr_pciconf_mread4;
        ctx->mwrite4 = mtcr_pciconf_mwrite4;
        ctx->mread4_block = (f_mread4_block)mread4_block_pciconf;
        ctx->mwrite4_block = (f_mwrite4_block)mwrite4_block_pciconf;
        ctx->mclose = mtcr_pciconf_mclose;
    }
#else
    (void)mf;
#endif
}

int hot_reset(mfile* mf,
    int in_parallel,
    int domain_1,
    int bus_1,
    int device_1,
    int function_1,
    int domain_2,
    int bus_2,
    int device_2,
    int function_2)
{
#if defined(__linux__) && !defined(__VMKERNEL_UW_NATIVE__)
struct hot_reset_pcie_switch info;
info.in_parallel = in_parallel;
info.device_1.domain = domain_1;
info.device_1.bus = bus_1;
info.device_1.device = device_1;
info.device_1.function = function_1;
if (in_parallel) {
    info.device_2.domain = domain_2;
    info.device_2.bus = bus_2;
    info.device_2.device = device_2;
    info.device_2.function = function_2;
}

int rc = ioctl(mf->fd, PCICONF_HOT_RESET, &info);
if (rc) {
    int err = errno;
    MTCR_LOG_ERROR("Hot reset of %04x:%02x:%02x.%x failed: %s", domain_1, bus_1, device_1, function_1,
                   strerror(err));
    errno = err;
} else {
    MTCR_LOG_INFO("Hot reset issued for %04x:%02x:%02x.%x%s", domain_1, bus_1, device_1, function_1,
                  in_parallel ? " (in parallel with its peer device)" : "");
}
return rc;
#else
(void)mf;
return -1;
#endif
}
