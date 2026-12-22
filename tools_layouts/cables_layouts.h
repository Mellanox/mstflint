
/*
* Copyright (c) 2013-2024 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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
 

/***
         *** This file was generated at "2026-10-15 09:36:13"
         *** by:
         ***    > [REDACTED]/adb2pack.py --input adb/prm/hca/ext/reg_access_cables.adb --file-prefix cables --prefix reg_access_hca_ --no-adb-utils
         ***/
#ifndef CABLES_LAYOUTS_H
#define CABLES_LAYOUTS_H


#ifdef __cplusplus
extern "C" {
#endif

#include "adb_to_c_utils.h"
struct reg_access_hca_mcia_ext {
	/* access: RO */
	u_int8_t status;
	/* access: INDEX */
	u_int8_t module_bits_11_8;
	/* access: INDEX */
	u_int8_t slot_index;
	/* access: INDEX */
	u_int8_t module;
	/* access: INDEX */
	u_int8_t module_bits_14_12;
	/* access: OP */
	u_int8_t pnv;
	/* access: RW */
	u_int8_t l;
	/* access: INDEX */
	u_int16_t device_address;
	/* access: INDEX */
	u_int8_t page_number;
	/* access: INDEX */
	u_int8_t i2c_device_address;
	/* access: INDEX */
	u_int16_t size;
	/* access: INDEX */
	u_int8_t bank_number;
	/* access: INDEX */
	u_int8_t module_bit_15;
	/* access: OP */
	u_int8_t bg_mode;
	/* access: OP */
	u_int8_t passwd_length;
	/* access: OP */
	u_int32_t password;
	/* access: RW */
	u_int32_t dword[32];
	/* access: RW */
	u_int32_t password_msb;
};

union reg_access_hca_cables_Nodes {
	/* access: RW */
	struct reg_access_hca_mcia_ext mcia_ext;
};


/*================= PACK/UNPACK/PRINT FUNCTIONS ======================*/
/* mcia_ext */
void reg_access_hca_mcia_ext_pack(const struct reg_access_hca_mcia_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mcia_ext_unpack(struct reg_access_hca_mcia_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mcia_ext_print(const struct reg_access_hca_mcia_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mcia_ext_size(void);
#define REG_ACCESS_HCA_MCIA_EXT_SIZE    (0x94)
void reg_access_hca_mcia_ext_dump(const struct reg_access_hca_mcia_ext *ptr_struct, FILE *fd);
/* cables_Nodes */
void reg_access_hca_cables_Nodes_pack(const union reg_access_hca_cables_Nodes *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_cables_Nodes_unpack(union reg_access_hca_cables_Nodes *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_cables_Nodes_print(const union reg_access_hca_cables_Nodes *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_cables_Nodes_size(void);
#define REG_ACCESS_HCA_CABLES_NODES_SIZE    (0x94)
void reg_access_hca_cables_Nodes_dump(const union reg_access_hca_cables_Nodes *ptr_struct, FILE *fd);


#ifdef __cplusplus
}
#endif

#endif // CABLES_LAYOUTS_H
