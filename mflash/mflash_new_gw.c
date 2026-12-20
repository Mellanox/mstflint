/*
 * Copyright (C) Jan 2020 Mellanox Technologies Ltd. All rights reserved.
 * Copyright (c) 2021-2024 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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
 * mflash_new_gw.c
 *
 *  Created on: Jul 8, 2020
 *      Author: edwardg
 */
#include "common/tools_time.h"
#include "common/tools_endianness.h"
#include "mflash_pack_layer.h"
#include "mflash_dev_capability.h"
#include "mflash_access_layer.h"
#include "flash_int_defs.h"
#include "nvtoolslogger/nvtoolslogger_c.h"

#include <stdlib.h>
#include <string.h>

#ifdef __WIN__
//
// Windows (Under DDK)
//
#define OP_NOT_SUPPORTED EINVAL
#define usleep(x) Sleep(((x + 999) / 1000))

#endif // __WIN_
#define CHECK_RC_REL_SEM(mfl, rc)      \
    do                                 \
    {                                  \
        if (rc)                        \
        {                              \
            release_semaphore(mfl, 0); \
            return rc;                 \
        }                              \
    } while (0)

static int set_gw_data_size(mflash* mfl, u_int32_t data_size, u_int32_t* gw_cmd)
{
    if (mfl->mf->is_zombiefish)
    {
        if (!mfl->mf->vsc_recovery_space_flash_control_vld)
        {
            return MFE_VSC_RECOVERY_SPACE_FLASH_CONTROL_NOT_VALID;
        }
        mset_addr_space(mfl->mf, AS_RECOVERY);
    }
    FlashGen flash_gen = get_flash_gen(mfl);
    if (flash_gen == SIX_GEN_FLASH)
    {
        *gw_cmd = MERGE((*gw_cmd), data_size, mfl->gw_data_size_bit_offset, mfl->gw_data_size_bit_len);
    }
    else if (flash_gen == SEVEN_GEN_FLASH)
    {
        int rc = mfl_com_lock(mfl);
        CHECK_RC(rc);
        if (mwrite4(mfl->mf, mfl->gw_data_size_register_addr, data_size) != 4)
        {
            release_semaphore(mfl, 0);
            return MFE_CR_ERROR;
        }
    }
    else
    {
        MFLASH_SPI_LOG_ERROR("flash_gen = %d mismatch", flash_gen);
        return MFE_ERROR;
    }
    return MFE_OK;
}

static int set_gw_data_size_wrapper(mflash* mfl, u_int32_t data_size, u_int32_t* gw_cmd, bool is_first)
{
    int rc = 0;
    FlashGen flash_gen = get_flash_gen(mfl);
    if (flash_gen == SEVEN_GEN_FLASH && !is_first && data_size == (u_int32_t)mfl->attr.block_write)
    {
        MFLASH_SPI_LOG_DEBUG("skip setting data size for non-first block");
    }
    else
    {
        rc = set_gw_data_size(mfl, data_size, gw_cmd);
    }
    return rc;
}

static int st_spi_wait_wip(mflash* mfl, u_int32_t init_delay_us, u_int32_t retry_delay_us, u_int32_t num_of_retries)
{
    int rc = 0;
    u_int8_t status = 0;
    u_int32_t i = 0;

    mft_usleep(init_delay_us);

    for (i = 0; i < num_of_retries; ++i)
    {
        rc = mfl->f_spi_status(mfl, SFC_RDSR, &status);
        CHECK_RC(rc);
        if ((status & 1) == 0)
        {
            return MFE_OK;
        }
        mft_usleep(retry_delay_us);
        if (mfl->cputUtilizationApplied)
        {
            if ((i % mfl->cpuPercent) == 0)
            {
                msleep(1);
            }
        }
    }

    return MFE_WRITE_TIMEOUT;
}

static bool is_x_byte_address_access_commands(mflash* mfl, int x)
{
    if (x != 3 && x != 4)
    {
        return false;
    }

    flash_access_commands_t compared_to_access_commands =
      (x == 4) ? gen_4byte_address_access_commands() : gen_3byte_address_access_commands();
    flash_access_commands_t cur = mfl->attr.access_commands;

    return (compared_to_access_commands.sfc_sector_erase == cur.sfc_sector_erase &&
            compared_to_access_commands.sfc_subsector_erase == cur.sfc_subsector_erase &&
            compared_to_access_commands.sfc_page_program == cur.sfc_page_program &&
            compared_to_access_commands.sfc_read == cur.sfc_read &&
            compared_to_access_commands.sfc_fast_read == cur.sfc_fast_read);
}
static int new_gw_exec_cmd(mflash* mfl, u_int32_t gw_cmd, char* msg)
{
    if (mfl->mf->is_zombiefish)
    {
        if (!mfl->mf->vsc_recovery_space_flash_control_vld)
        {
            return MFE_VSC_RECOVERY_SPACE_FLASH_CONTROL_NOT_VALID;
        }
        mset_addr_space(mfl->mf, AS_RECOVERY);
    }
    gw_cmd = MERGE(gw_cmd, 1, 31, 1); // Making sure lock bit stays locked
    if ((gw_cmd & (1 << mfl->gw_addr_phase_bit_offset)) != 0)
    { // This is an access command
        if (is_x_byte_address_access_commands(mfl, 4))
        {
            gw_cmd = MERGE(gw_cmd, 1, mfl->gw_addr_size_bit_offset, 1);
        }
        else if (!is_x_byte_address_access_commands(mfl, 3))
        {
            return MFE_ACCESS_COMMANDS_NOT_INITIALIZED;
        }
    }
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_busy_bit_offset, 1);

    gw_cmd = MERGE(gw_cmd, (u_int32_t)mfl->curr_bank, mfl->gw_chip_select_bit_offset, 1);
    MFLASH_SPI_LOG_DEBUG("%s, gw_cmd = %#x", msg, gw_cmd);
    MWRITE4(mfl->gw_cmd_register_addr, gw_cmd);
    return gw_wait_ready(mfl, msg);
}

/*
 * execute a flash GW command and get the output: data0...data3 from the flash interface
 *
 * mfl - pointer to an initilized mflash obj
 * gw_cmd - the flash gateway command to execute
 * buff - pointer to a buffer where the output data from the flash GW will be written to
 * buff_dword_sz - size for buff in dwords
 * addr - if != NULL *addr will be written to the addr bits of the flash GW. (for commands that read from flash)
 * msg - optional string that describes the action for debug purposes, not used ATM however its recommended to put
 * usefull data for future dubugabillity. return : MFE_OK (0) upon success or a value != 0 upon error accroding to
 * mlfash error code.
 */
static int
  new_gw_exec_cmd_get(mflash* mfl, u_int32_t gw_cmd, u_int32_t* buff, int buff_dword_sz, u_int32_t* addr, char* msg)
{
    if (mfl->mf->is_zombiefish)
    {
        if (!mfl->mf->vsc_recovery_space_flash_control_vld)
        {
            return MFE_VSC_RECOVERY_SPACE_FLASH_CONTROL_NOT_VALID;
        }
        mset_addr_space(mfl->mf, AS_RECOVERY);
    }
    int rc = 0;
    if (!mfl || !buff || !buff_dword_sz)
    {
        return MFE_BAD_PARAMS;
    }

    rc = mfl_com_lock(mfl);
    CHECK_RC(rc);

    // write GW addr if needed
    if (addr)
    {
        if (mwrite4(mfl->mf, mfl->gw_addr_field_addr, *addr) != 4)
        {
            release_semaphore(mfl, 0);
            return MFE_CR_ERROR;
        }
    }
    // execute gw command
    rc = new_gw_exec_cmd(mfl, gw_cmd, msg);
    CHECK_RC_REL_SEM(mfl, rc);
    // copy data from CR-space to buff
    if (mread4_block(mfl->mf, mfl->gw_data_field_addr, buff, (buff_dword_sz << 2)) != (buff_dword_sz << 2))
    {
        release_semaphore(mfl, 0);
        return MFE_CR_ERROR;
    }
    // release semaphore
    release_semaphore(mfl, 0);
    return MFE_OK;
}

/*
 * Set input in: data0...data3 from the flash interface and execute a flash GW command
 *
 * mfl - pointer to an initialized mflash obj
 * gw_cmd - the flash gateway command to execute
 * buff - if != NULL pointer to a buffer to the input data for the flash GW.
 * buff_dword_sz - size for buff in dwords
 * addr - if != NULL *addr will be written to the addr bits of the flash GW. (for commands that write from flash)
 * msg - optional string that describes the action for debug purposes, not used ATM however its recommended to put
 * usefull data for future debugability. return : MFE_OK (0) upon success or a value != 0 upon error accroding to mlfash
 * error code.
 */
static int
  new_gw_exec_cmd_set(mflash* mfl, u_int32_t gw_cmd, u_int32_t* buff, int buff_dword_sz, u_int32_t* addr, char* msg)
{
    if (mfl->mf->is_zombiefish)
    {
        if (!mfl->mf->vsc_recovery_space_flash_control_vld)
        {
            return MFE_VSC_RECOVERY_SPACE_FLASH_CONTROL_NOT_VALID;
        }
        mset_addr_space(mfl->mf, AS_RECOVERY);
    }
    int rc = 0;
    if (!mfl || buff_dword_sz < 0 || buff_dword_sz > MFLASH_GW_DATA_MAX_DWORDS)
    {
        return MFE_BAD_PARAMS;
    }

    rc = mfl_com_lock(mfl);
    CHECK_RC(rc);

    // write data from buff to CR-space
    if (buff && buff_dword_sz)
    {
        if (mwrite4_block(mfl->mf, mfl->gw_data_field_addr, buff, (buff_dword_sz << 2)) != (buff_dword_sz << 2))
        {
            release_semaphore(mfl, 0);
            return MFE_CR_ERROR;
        }
    }

    // write GW addr if needed
    if (addr)
    {
        if (mwrite4(mfl->mf, mfl->gw_addr_field_addr, *addr) != 4)
        {
            release_semaphore(mfl, 0);
            return MFE_CR_ERROR;
        }
    }
    // execute gw command
    rc = new_gw_exec_cmd(mfl, gw_cmd, msg);
    CHECK_RC_REL_SEM(mfl, rc);

    // release semaphore
    release_semaphore(mfl, 0);
    return MFE_OK;
}

int new_gw_int_spi_get_status_data(mflash* mfl, u_int8_t op_type, u_int32_t* status, u_int8_t bytes_num)
{
    int rc = 0;

    u_int32_t gw_cmd = 0;
    u_int32_t flash_data = 0;
    // TODO: adrianc: update msize from log2(bytes_num)
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_rw_bit_offset, 1);
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_cmd_phase_bit_offset, 1);
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_data_phase_bit_offset, 1);
    rc = set_gw_data_size(mfl, 4, &gw_cmd);
    CHECK_RC(rc);

    gw_cmd = MERGE(gw_cmd, op_type, mfl->gw_cmd_bit_offset, mfl->gw_cmd_bit_len);
    MFLASH_SPI_LOG_DEBUG("NEW gateway CMD gw_cmd=%08x", gw_cmd);
    if (bytes_num > 4)
    {
        return MFE_BAD_PARAMS;
    }
    rc = new_gw_exec_cmd_get(mfl, gw_cmd, &flash_data, 1, (u_int32_t*)NULL, "Read id");
    CHECK_RC(rc);
    MFLASH_SPI_LOG_DEBUG("op=%02x status=%08x", op_type, flash_data);
    *status = (flash_data >> 8 * (4 - bytes_num));
    MFLASH_SPI_LOG_DEBUG("after shift status=%08x", *status);
    return MFE_OK;
}
int new_gw_st_spi_write_enable(mflash* mfl)
{
    u_int32_t gw_cmd = 0;
    int rc = 0;
    // Write enable:
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_cmd_phase_bit_offset, 1);
    gw_cmd = MERGE(gw_cmd, SFC_WREN, mfl->gw_cmd_bit_offset, mfl->gw_cmd_bit_len);

    rc = new_gw_exec_cmd_set(mfl, gw_cmd, (u_int32_t*)NULL, 0, (u_int32_t*)NULL, "WREN command");
    CHECK_RC(rc);
    return MFE_OK;
}
int new_gw_spi_write_status_reg(mflash* mfl, u_int32_t status_reg, u_int8_t write_cmd, u_int8_t bytes_num)
{
    int rc = 0;
    u_int32_t gw_cmd = 0;
    // TODO: adrianc: add support for dynamic writes of power of 2 bytes_num not just 1,2 bytes
    rc = new_gw_st_spi_write_enable(mfl);
    CHECK_RC(rc);
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_cmd_phase_bit_offset, 1);
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_data_phase_bit_offset, 1);

    gw_cmd = MERGE(gw_cmd, write_cmd, mfl->gw_cmd_bit_offset, mfl->gw_cmd_bit_len);

    if (bytes_num != 1 && bytes_num != 2)
    {
        return MFE_NOT_SUPPORTED_OPERATION;
    }
    // push status reg to upper bytes
    status_reg = status_reg << ((bytes_num == 2) ? 16 : 24);
    rc = set_gw_data_size(mfl, bytes_num, &gw_cmd);
    CHECK_RC(rc);
    MFLASH_SPI_LOG_DEBUG("gw_cmd=%08x status_reg=%08x", gw_cmd, status_reg);
    rc = new_gw_exec_cmd_set(mfl, gw_cmd, &status_reg, 1, (u_int32_t*)NULL, "Write-Status-Register");
    // wait for flash to write the register
    if (mfl->attr.vendor == FV_S25FLXXXX && mfl->attr.type == FMT_S25FLXXXL)
    { // New CYPRESS
        msleep(WRITE_STATUS_REGISTER_DELAY_CYPRESS);
    }
    else if (mfl->attr.vendor == FV_ST && mfl->attr.type == FMT_N25QXXX)
    { // New MICRON
        msleep(WRITE_STATUS_REGISTER_DELAY_MICRON);
    }
    else
    {
        msleep(WRITE_STATUS_REGISTER_DELAY_MIN); // Some can sleep only 30 or even 15. We should consider optimize this.
    }
    return rc;
}
int new_gw_st_spi_erase_sect(mflash* mfl, u_int32_t addr)
{
    int rc = 0;

    u_int32_t gw_cmd = 0;
    u_int32_t erase_addr = 0;
    rc = set_bank(mfl, addr);
    CHECK_RC(rc);

    rc = new_gw_st_spi_write_enable(mfl);
    CHECK_RC(rc);

    // Erase sector command:
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_cmd_phase_bit_offset, 1);
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_addr_phase_bit_offset, 1);
    gw_cmd = MERGE(gw_cmd, mfl->attr.erase_command, mfl->gw_cmd_bit_offset, mfl->gw_cmd_bit_len);

    erase_addr = addr & ONES32(mfl->attr.log2_bank_size);

    MFLASH_SPI_LOG_DEBUG("addr = %#x, erase_addr = %#x, gw_cmd = %#x.", addr, erase_addr, gw_cmd);

    rc = new_gw_exec_cmd_set(mfl, gw_cmd, (u_int32_t*)NULL, 0, &erase_addr, "ES");
    CHECK_RC(rc);

    // Wait for erase completion
    rc = st_spi_wait_wip(mfl, ERASE_SUBSECTOR_INIT_DELAY, ERASE_SUBSECTOR_RETRY_DELAY, ERASE_SUBSECTOR_RETRIES);
    CHECK_RC(rc);
    return MFE_OK;
}
int new_gw_st_spi_block_write_ex(mflash* mfl,
                                 u_int32_t blk_addr,
                                 u_int32_t blk_size,
                                 u_int8_t* data,
                                 u_int8_t is_first,
                                 u_int8_t is_last,
                                 u_int32_t total_size)
{
    int rc = 0;
    u_int32_t offs = 0;
    u_int32_t gw_cmd = 0;
    u_int32_t addr = 0;
    u_int32_t buff[4];

    MFLASH_SPI_LOG_DEBUG("addr=%05x, u_int32_t size=%05x, first=%d, last=%d", blk_addr, blk_size, (u_int32_t)is_first,
                         (u_int32_t)is_last);

    if (blk_addr & ((u_int32_t)mfl->attr.block_write - 1))
    {
        return MFE_BAD_ALIGN;
    }

    // sanity check ??? remove ???
    if (blk_size != (u_int32_t)mfl->attr.block_write || blk_size > sizeof(buff))
    {
        return MFE_BAD_PARAMS;
    }

    rc = set_bank(mfl, blk_addr);
    CHECK_RC(rc);

    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_data_phase_bit_offset, 1);
    rc = set_gw_data_size_wrapper(mfl, blk_size, &gw_cmd, is_first);
    CHECK_RC(rc);

    if (is_first)
    {
        rc = new_gw_st_spi_write_enable(mfl);
        CHECK_RC(rc);

        // Write the data block
        gw_cmd = MERGE(gw_cmd, 1, mfl->gw_cmd_phase_bit_offset, 1);
        gw_cmd = MERGE(gw_cmd, 1, mfl->gw_addr_phase_bit_offset, 1);
        gw_cmd = MERGE(gw_cmd, mfl->attr.access_commands.sfc_page_program, mfl->gw_cmd_bit_offset, mfl->gw_cmd_bit_len);
        addr = blk_addr & ONES32(mfl->attr.log2_bank_size);
        MFLASH_SPI_LOG_DEBUG("addr = %#x, blk_addr = %#x", addr, blk_addr);
    }

    if (!is_last)
    {
        gw_cmd = MERGE(gw_cmd, 1, mfl->gw_cs_hold_bit_offset, 1);
    }

    // Data:
    for (offs = 0; offs < blk_size; offs += 4)
    {
        u_int32_t word = 0;

        word = MERGE(word, data[offs + 0], 24, 8);
        word = MERGE(word, data[offs + 1], 16, 8);
        word = MERGE(word, data[offs + 2], 8, 8);
        word = MERGE(word, data[offs + 3], 0, 8);
        // MWRITE4(HCR_FLASH_DATA + offs, word );
        buff[offs / 4] = word;
        MFLASH_SPI_LOG_DEBUG("word = 0x%08x", word);
    }

    rc = new_gw_exec_cmd_set(mfl, gw_cmd, buff, (blk_size >> 2), is_first ? &addr : NULL, "PP command");
    CHECK_RC(rc);

    //
    // Wait for end of write in flash (WriteInProgress = 0):
    //

    if (is_last)
    {
        rc = st_spi_wait_wip(mfl, WRITE_BLOCK_INIT_DELAY + WRITE_ADDITIONAL_BYTE_DELAY * total_size,
                             WRITE_BLOCK_RETRY_DELAY, WRITE_BLOCK_RETRIES);
        CHECK_RC(rc);
    }

    return MFE_OK;
}

int new_gw_sst_spi_block_write_ex(mflash* mfl, u_int32_t blk_addr, u_int32_t blk_size, u_int8_t* data)
{
    int rc = 0;
    u_int32_t gw_cmd = 0;
    u_int32_t addr = 0;
    u_int32_t word = 0;

    // sanity check ??? remove ???
    if (blk_size != (u_int32_t)mfl->attr.block_write)
    {
        return MFE_BAD_PARAMS;
    }

    rc = set_bank(mfl, blk_addr);
    CHECK_RC(rc);

    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_data_phase_bit_offset, 1);
    rc = set_gw_data_size(mfl, 1, &gw_cmd);
    CHECK_RC(rc);

    rc = new_gw_st_spi_write_enable(mfl);
    CHECK_RC(rc);

    // Write the data block
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_cmd_phase_bit_offset, 1);
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_addr_phase_bit_offset, 1);
    gw_cmd = MERGE(gw_cmd, 0x02, mfl->gw_cmd_bit_offset, mfl->gw_cmd_bit_len);

    addr = blk_addr & ONES32(mfl->attr.log2_bank_size);

    word = MERGE(word, data[0], 24, 8);

    MFLASH_SPI_LOG_DEBUG("data[0] = %#x, addr = %#x, word = %#x, gw_cmd = %#x", data[0], addr, word, gw_cmd);

    rc = new_gw_exec_cmd_set(mfl, gw_cmd, &word, 1, &addr, "PB command");
    CHECK_RC(rc);

    rc = st_spi_wait_wip(mfl, 0, 0, 50000);
    CHECK_RC(rc); // Full throttle polling - no cpu optimization for this flash

    return MFE_OK;
}
int new_gw_st_spi_block_read_ex(mflash* mfl,
                                u_int32_t blk_addr,
                                u_int32_t blk_size,
                                u_int8_t* data,
                                u_int8_t is_first,
                                u_int8_t is_last,
                                bool verbose)
{
    (void)verbose;
    int rc = 0;
    u_int32_t i = 0;
    u_int32_t gw_cmd = 0;
    u_int32_t addr = 0;

    MFLASH_SPI_LOG_DEBUG("addr=%05x, u_int32_t size=%05x, first=%d, last=%d", blk_addr, blk_size, (u_int32_t)is_first,
                         (u_int32_t)is_last);
    COM_CHECK_ALIGN(blk_addr, blk_size);

    if (blk_size > (u_int32_t)mfl->attr.block_write || blk_size < 4)
    {
        return MFE_BAD_PARAMS;
    }

    rc = set_bank(mfl, blk_addr);
    CHECK_RC(rc);

    if (is_first)
    {
        gw_cmd = MERGE(gw_cmd, 1, mfl->gw_cmd_phase_bit_offset, 1);
        gw_cmd = MERGE(gw_cmd, 1, mfl->gw_addr_phase_bit_offset, 1);
        gw_cmd = MERGE(gw_cmd, mfl->attr.access_commands.sfc_read, mfl->gw_cmd_bit_offset, mfl->gw_cmd_bit_len);
        rc = get_flash_offset(blk_addr, mfl->attr.log2_bank_size, &addr);
        CHECK_RC(rc);
    }
    MFLASH_SPI_LOG_DEBUG("addr = %#x, gw_cmd = %#x, blk_addr = %#x, mfl->attr.log2_bank_size = %#x", addr, gw_cmd,
                         blk_addr, mfl->attr.log2_bank_size);
    if (!is_last)
    {
        gw_cmd = MERGE(gw_cmd, 1, mfl->gw_cs_hold_bit_offset, 1);
    }

    // Read the data block
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_rw_bit_offset, 1);
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_data_phase_bit_offset, 1);
    rc = set_gw_data_size_wrapper(mfl, blk_size, &gw_cmd, is_first);
    CHECK_RC(rc);

    rc = new_gw_exec_cmd_get(mfl, gw_cmd, (u_int32_t*)data, (blk_size >> 2), &addr, "Read");
    CHECK_RC(rc);
    for (i = 0; i < blk_size; i += 4)
    {
        *(u_int32_t*)(data + i) = mft_be32_to_cpu(*(u_int32_t*)(data + i));
    }
    return MFE_OK;
}

/**
 * Read data (no more than 4 bytes) from SFDP table using RDSFDP command (0x5A)
 */
/*
 * Common flow for an addressed SPI read that has a leading dummy phase:
 *   opcode + 3-byte address + <num_dummy_bytes> dummy byte(s) + <num_data_bytes> data byte(s).
 * Shared by SFDP reads and the addressed configuration-register reads.
 * out receives num_data_bytes (the dummy prefix is stripped). At most 8 bytes total (dummy+data).
 */
static int new_gw_addressed_read(mflash* mfl,
    u_int8_t cmd,
    u_int32_t addr,
    u_int8_t num_dummy_bytes,
    u_int8_t num_data_bytes,
    u_int8_t* out,
    const char* msg)
{
    int rc = 0;
    u_int32_t flash_data[2] = {0, 0};
    u_int32_t total_bytes = (u_int32_t)num_dummy_bytes + num_data_bytes;

    if (!mfl || !out || num_data_bytes == 0 || total_bytes > sizeof(flash_data))
    {
        return MFE_BAD_PARAMS;
    }

    // Match the other GW helpers: switch zombiefish devices to the recovery address space up-front,
    // before touching any gateway register field.
    if (mfl->mf->is_zombiefish)
    {
        if (!mfl->mf->vsc_recovery_space_flash_control_vld)
        {
            return MFE_VSC_RECOVERY_SPACE_FLASH_CONTROL_NOT_VALID;
        }
        mset_addr_space(mfl->mf, AS_RECOVERY);
    }

    rc = mfl_com_lock(mfl);
    CHECK_RC(rc);

    // Write address to gateway
    if (mwrite4(mfl->mf, mfl->gw_addr_field_addr, addr) != 4)
    {
        release_semaphore(mfl, 0);
        return MFE_CR_ERROR;
    }

    // Build gateway command with explicit 3-byte addressing
    u_int32_t gw_cmd = 0;
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_rw_bit_offset, 1);         // Read operation
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_cmd_phase_bit_offset, 1);  // Enable command phase
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_addr_phase_bit_offset, 1); // Enable address phase
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_data_phase_bit_offset, 1); // Enable data phase
    gw_cmd = MERGE(gw_cmd, 0, mfl->gw_addr_size_bit_offset, 1);  // 3-byte addressing (0=3-byte, 1=4-byte)

    // Clock out the dummy byte(s) followed by the data byte(s)
    rc = set_gw_data_size(mfl, total_bytes, &gw_cmd);
    if (rc != MFE_OK)
    {
        release_semaphore(mfl, 0);
        return rc;
    }

    gw_cmd = MERGE(gw_cmd, cmd, mfl->gw_cmd_bit_offset, mfl->gw_cmd_bit_len);
    gw_cmd = MERGE(gw_cmd, 1, 31, 1);                                                     // Lock bit
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_busy_bit_offset, 1);                                // Busy bit
    gw_cmd = MERGE(gw_cmd, (u_int32_t)mfl->curr_bank, mfl->gw_chip_select_bit_offset, 1); // Bank select

    MWRITE4(mfl->gw_cmd_register_addr, gw_cmd);

    rc = gw_wait_ready(mfl, msg);
    if (rc != MFE_OK)
    {
        release_semaphore(mfl, 0);
        return rc;
    }

    u_int32_t num_dwords = (total_bytes + 3) / 4;
    if (mread4_block(mfl->mf, mfl->gw_data_field_addr, flash_data, num_dwords << 2) != (int)(num_dwords << 2))
    {
        release_semaphore(mfl, 0);
        return MFE_CR_ERROR;
    }
    release_semaphore(mfl, 0);

    // Gateway returns data little-endian; the SPI byte stream is big-endian.
    // Byte layout: [num_dummy_bytes dummy][num_data_bytes data]; strip the dummy prefix.
    u_int32_t i;
    for (i = 0; i < num_dwords; i++)
    {
        flash_data[i] = mft_cpu_to_be32(flash_data[i]);
    }
    memcpy(out, (u_int8_t*)flash_data + num_dummy_bytes, num_data_bytes);

    return MFE_OK;
}

/*
* Read data (no more than 4 bytes) from the SFDP table using RDSFDP (0x5A):
* opcode + 3-byte address + 1 dummy byte + data.
*/
int new_gw_spi_read_sfdp(mflash* mfl, uint32_t sfdp_addr, uint8_t* data, uint8_t bytes_num)
{
    if (!mfl || !data || bytes_num == 0 || bytes_num > 4)
    {
        return MFE_BAD_PARAMS;
    }
    return new_gw_addressed_read(mfl, SFC_SFDP, sfdp_addr, 1, bytes_num, data, "SFDP Read");
}

/*
* Read a single byte from the addressed Nonvolatile/Volatile Configuration Register.
* These registers are an addressed array (RDNVR 0xB5 / RDVR 0x85): the command is
* opcode + address (LSB selects the register byte) + 1 dummy byte + 1 data byte.
* reg_addr - config-register byte address (only the LSB is significant)
* val      - out: the register byte read
*/
int new_gw_read_config_reg(mflash* mfl, u_int8_t read_cmd, u_int32_t reg_addr, u_int8_t* val)
{
    if (!mfl || !val)
    {
        return MFE_BAD_PARAMS;
    }
    // opcode (B5h/85h) + 3-byte address (LSB selects the register byte) + 1 dummy byte + 1 data byte
    return new_gw_addressed_read(mfl, read_cmd, reg_addr, 1, 1, val, "Read-Config-Register");
}

/*
* Write a single byte to the addressed Nonvolatile/Volatile Configuration Register.
* The command is WREN, then opcode (WRNVR 0xB1 / WRVR 0x81) + address (LSB selects the
* register byte) + 1 data byte, followed by a WIP poll for the self-timed write.
*/
int new_gw_write_config_reg(mflash* mfl, u_int8_t write_cmd, u_int32_t reg_addr, u_int8_t val)
{
    int rc = 0;
    u_int32_t data = (u_int32_t)val << 24; // single data byte goes to the MSB (matches new_gw_spi_write_status_reg)

    if (!mfl)
    {
        return MFE_BAD_PARAMS;
    }

    // Match the other GW helpers: switch zombiefish devices to the recovery address space up-front,
    // before touching any gateway register field.
    if (mfl->mf->is_zombiefish)
    {
        if (!mfl->mf->vsc_recovery_space_flash_control_vld)
        {
            return MFE_VSC_RECOVERY_SPACE_FLASH_CONTROL_NOT_VALID;
        }
        mset_addr_space(mfl->mf, AS_RECOVERY);
    }

    rc = new_gw_st_spi_write_enable(mfl);
    CHECK_RC(rc);

    rc = mfl_com_lock(mfl);
    CHECK_RC(rc);

    if (mwrite4(mfl->mf, mfl->gw_data_field_addr, data) != 4)
    {
        release_semaphore(mfl, 0);
        return MFE_CR_ERROR;
    }
    if (mwrite4(mfl->mf, mfl->gw_addr_field_addr, reg_addr) != 4)
    {
        release_semaphore(mfl, 0);
        return MFE_CR_ERROR;
    }

    u_int32_t gw_cmd = 0;
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_cmd_phase_bit_offset, 1);  // Enable command phase
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_addr_phase_bit_offset, 1); // Enable address phase
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_data_phase_bit_offset, 1); // Enable data phase
    gw_cmd = MERGE(gw_cmd, 0, mfl->gw_addr_size_bit_offset, 1);  // 3-byte addressing (0=3-byte, 1=4-byte)

    rc = set_gw_data_size(mfl, 1, &gw_cmd);
    if (rc != MFE_OK)
    {
        release_semaphore(mfl, 0);
        return rc;
    }

    gw_cmd = MERGE(gw_cmd, write_cmd, mfl->gw_cmd_bit_offset, mfl->gw_cmd_bit_len);
    gw_cmd = MERGE(gw_cmd, 1, 31, 1);                                                     // Lock bit
    gw_cmd = MERGE(gw_cmd, 1, mfl->gw_busy_bit_offset, 1);                                // Busy bit
    gw_cmd = MERGE(gw_cmd, (u_int32_t)mfl->curr_bank, mfl->gw_chip_select_bit_offset, 1); // Bank select

    MWRITE4(mfl->gw_cmd_register_addr, gw_cmd);

    rc = gw_wait_ready(mfl, "Write-Config-Register");
    if (rc != MFE_OK)
    {
        release_semaphore(mfl, 0);
        return rc;
    }
    release_semaphore(mfl, 0);

    // Wait for the self-timed configuration-register write to complete (WIP)
    rc = st_spi_wait_wip(mfl, ERASE_SUBSECTOR_INIT_DELAY, ERASE_SUBSECTOR_RETRY_DELAY, ERASE_SUBSECTOR_RETRIES);
    return rc;
}