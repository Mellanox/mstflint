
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
         *** This file was generated at "2026-12-21 11:11:57"
         *** by:
         ***    > [REDACTED]/adb2pack.py --input adb/tools/icmd_hca.adb --file-prefix icmd_hca --prefix icmd_hca_ --no-adb-utils
         ***/
#ifndef ICMD_HCA_LAYOUTS_H
#define ICMD_HCA_LAYOUTS_H


#ifdef __cplusplus
extern "C" {
#endif

#include "adb_to_c_utils.h"
struct icmd_hca_counter_id {
	/* access: RO */
	u_int16_t counter_id;
};

struct icmd_hca_diagnostic_cntr_layout {
	/* access: RW */
	u_int16_t counter_id;
	/* access: RW */
	u_int8_t sync;
};

struct icmd_hca_diagnostic_params_context {
	/* access: RW */
	u_int8_t log_num_of_samples;
	/* access: RW */
	u_int16_t num_of_counters;
	/* access: RW */
	u_int8_t log_sample_period;
	/* access: RW */
	u_int8_t tracer_dump;
	/* access: RW */
	u_int8_t enable;
	/* access: RW */
	u_int8_t on_demand;
	/* access: RW */
	u_int8_t clear;
	/* access: RW */
	u_int8_t sync;
	/* access: RW */
	u_int8_t repetitive;
	/* access: RW */
	u_int8_t single;
	/* access: RW */
	struct icmd_hca_counter_id *counter_id;
};

struct icmd_hca_debug_cap {
	/* access: RW */
	u_int8_t log_max_samples;
	/* access: RW */
	u_int8_t log_min_resource_dump_eq;
	/* access: RW */
	u_int8_t resource_dump;
	/* access: RW */
	u_int8_t log_cr_dump_to_mem_size;
	/* access: RW */
	u_int8_t core_dump_qp;
	/* access: RW */
	u_int8_t core_dump_general;
	/* access: RW */
	u_int8_t log_min_sample_period;
	/* access: RW */
	u_int8_t diag_counter_tracer_dump;
	/* access: RW */
	u_int8_t health_mon_rx_activity;
	/* access: RW */
	u_int8_t repetitive;
	/* access: RW */
	u_int8_t single;
	/* access: RW */
	struct icmd_hca_diagnostic_cntr_layout *diagnostic_counter;
};

struct icmd_hca_icmd_mh_sync_in {
	/* access: RW */
	u_int8_t state;
	/* access: RW */
	u_int8_t sync_type;
	/* access: RW */
	u_int8_t ignore_inactive_host;
};

struct icmd_hca_icmd_mh_sync_out {
	/* access: RW */
	u_int8_t state;
	/* access: RW */
	u_int8_t sync_type;
	/* access: RW */
	u_int8_t ignore_inactive_host;
	/* access: RW */
	u_int8_t host_ready;
	/* access: RW */
	u_int32_t start_uptime;
};

struct icmd_hca_icmd_query_cap_general {
	/* access: RW */
	u_int8_t nic_cap_reg;
	/* access: RW */
	u_int8_t port_state_behavior;
	/* access: RW */
	u_int8_t virt_node_guid;
	/* access: RW */
	u_int8_t ncfg_reg;
	/* access: RW */
	u_int8_t cwcam_reg;
	/* access: RW */
	u_int8_t sbcam_reg;
	/* access: RW */
	u_int8_t capability_groups;
	/* access: RW */
	u_int8_t virtual_link_down;
	/* access: RW */
	u_int8_t icmd_exmb;
	/* access: RW */
	u_int8_t capi;
	/* access: RW */
	u_int8_t qcam_reg;
	/* access: RW */
	u_int8_t mcam_reg;
	/* access: RW */
	u_int8_t pcam_reg;
	/* access: RW */
	u_int8_t mh_sync;
	/* access: RW */
	u_int8_t allow_icmd_access_reg_on_all_registers;
	/* access: RW */
	u_int8_t fw_info_psid;
	/* access: RW */
	u_int8_t nv_access;
	/* access: RW */
	u_int8_t wol_p;
	/* access: RW */
	u_int8_t wol_u;
	/* access: RW */
	u_int8_t wol_m;
	/* access: RW */
	u_int8_t wol_b;
	/* access: RW */
	u_int8_t wol_a;
	/* access: RW */
	u_int8_t wol_g;
	/* access: RW */
	u_int8_t wol_s;
	/* access: RW */
	u_int8_t rol_g;
	/* access: RW */
	u_int8_t rol_s;
	/* access: RW */
	u_int8_t fpga;
	/* access: RW */
	u_int16_t num_of_diagnostic_counters;
};

struct icmd_hca_icmd_query_cap_in {
	/* access: RW */
	u_int16_t capability_group;
};

struct icmd_hca_icmd_query_diagnostic_cntrs_in {
	/* access: RW */
	u_int16_t sample_index;
	/* access: RW */
	u_int16_t num_of_samples;
};

struct icmd_hca_icmd_query_diagnostic_params_out {
	/* access: RW */
	struct icmd_hca_diagnostic_params_context diagnostic_params_context;
};

struct icmd_hca_icmd_set_diagnostic_params_in {
	/* access: RW */
	struct icmd_hca_diagnostic_params_context diagnostic_params_context;
};

union icmd_hca_icmd_hca_Nodes {
	/* access: RW */
	struct icmd_hca_debug_cap debug_cap;
	/* access: RW */
	struct icmd_hca_icmd_mh_sync_in icmd_mh_sync_in;
	/* access: RW */
	struct icmd_hca_icmd_mh_sync_out icmd_mh_sync_out;
	/* access: RW */
	struct icmd_hca_icmd_query_cap_general icmd_query_cap_general;
	/* access: RW */
	struct icmd_hca_icmd_query_cap_in icmd_query_cap_in;
	/* access: RW */
	struct icmd_hca_icmd_query_diagnostic_cntrs_in icmd_query_diagnostic_cntrs_in;
	/* access: RW */
	struct icmd_hca_icmd_query_diagnostic_params_out icmd_query_diagnostic_params_out;
	/* access: RW */
	struct icmd_hca_icmd_set_diagnostic_params_in icmd_set_diagnostic_params_in;
};


/*================= PACK/UNPACK/PRINT FUNCTIONS ======================*/
/* counter_id */
void icmd_hca_counter_id_pack(const struct icmd_hca_counter_id *ptr_struct, u_int8_t *ptr_buff);
void icmd_hca_counter_id_unpack(struct icmd_hca_counter_id *ptr_struct, const u_int8_t *ptr_buff);
void icmd_hca_counter_id_print(const struct icmd_hca_counter_id *ptr_struct, FILE *fd, int indent_level);
unsigned int icmd_hca_counter_id_size(void);
#define ICMD_HCA_COUNTER_ID_SIZE    (0x4)
void icmd_hca_counter_id_dump(const struct icmd_hca_counter_id *ptr_struct, FILE *fd);
/* diagnostic_cntr_layout */
void icmd_hca_diagnostic_cntr_layout_pack(const struct icmd_hca_diagnostic_cntr_layout *ptr_struct, u_int8_t *ptr_buff);
void icmd_hca_diagnostic_cntr_layout_unpack(struct icmd_hca_diagnostic_cntr_layout *ptr_struct, const u_int8_t *ptr_buff);
void icmd_hca_diagnostic_cntr_layout_print(const struct icmd_hca_diagnostic_cntr_layout *ptr_struct, FILE *fd, int indent_level);
unsigned int icmd_hca_diagnostic_cntr_layout_size(void);
#define ICMD_HCA_DIAGNOSTIC_CNTR_LAYOUT_SIZE    (0x4)
void icmd_hca_diagnostic_cntr_layout_dump(const struct icmd_hca_diagnostic_cntr_layout *ptr_struct, FILE *fd);
/* diagnostic_params_context */
void icmd_hca_diagnostic_params_context_pack(const struct icmd_hca_diagnostic_params_context *ptr_struct, u_int8_t *ptr_buff);
void icmd_hca_diagnostic_params_context_unpack(struct icmd_hca_diagnostic_params_context *ptr_struct, const u_int8_t *ptr_buff);
void icmd_hca_diagnostic_params_context_print(const struct icmd_hca_diagnostic_params_context *ptr_struct, FILE *fd, int indent_level);
unsigned int icmd_hca_diagnostic_params_context_size(void);
#define ICMD_HCA_DIAGNOSTIC_PARAMS_CONTEXT_SIZE    (0x18)
void icmd_hca_diagnostic_params_context_dump(const struct icmd_hca_diagnostic_params_context *ptr_struct, FILE *fd);
/* debug_cap */
void icmd_hca_debug_cap_pack(const struct icmd_hca_debug_cap *ptr_struct, u_int8_t *ptr_buff);
void icmd_hca_debug_cap_unpack(struct icmd_hca_debug_cap *ptr_struct, const u_int8_t *ptr_buff);
void icmd_hca_debug_cap_print(const struct icmd_hca_debug_cap *ptr_struct, FILE *fd, int indent_level);
unsigned int icmd_hca_debug_cap_size(void);
#define ICMD_HCA_DEBUG_CAP_SIZE    (0x40)
void icmd_hca_debug_cap_dump(const struct icmd_hca_debug_cap *ptr_struct, FILE *fd);
/* icmd_mh_sync_in */
void icmd_hca_icmd_mh_sync_in_pack(const struct icmd_hca_icmd_mh_sync_in *ptr_struct, u_int8_t *ptr_buff);
void icmd_hca_icmd_mh_sync_in_unpack(struct icmd_hca_icmd_mh_sync_in *ptr_struct, const u_int8_t *ptr_buff);
void icmd_hca_icmd_mh_sync_in_print(const struct icmd_hca_icmd_mh_sync_in *ptr_struct, FILE *fd, int indent_level);
unsigned int icmd_hca_icmd_mh_sync_in_size(void);
#define ICMD_HCA_ICMD_MH_SYNC_IN_SIZE    (0x4)
void icmd_hca_icmd_mh_sync_in_dump(const struct icmd_hca_icmd_mh_sync_in *ptr_struct, FILE *fd);
/* icmd_mh_sync_out */
void icmd_hca_icmd_mh_sync_out_pack(const struct icmd_hca_icmd_mh_sync_out *ptr_struct, u_int8_t *ptr_buff);
void icmd_hca_icmd_mh_sync_out_unpack(struct icmd_hca_icmd_mh_sync_out *ptr_struct, const u_int8_t *ptr_buff);
void icmd_hca_icmd_mh_sync_out_print(const struct icmd_hca_icmd_mh_sync_out *ptr_struct, FILE *fd, int indent_level);
unsigned int icmd_hca_icmd_mh_sync_out_size(void);
#define ICMD_HCA_ICMD_MH_SYNC_OUT_SIZE    (0xc)
void icmd_hca_icmd_mh_sync_out_dump(const struct icmd_hca_icmd_mh_sync_out *ptr_struct, FILE *fd);
/* icmd_query_cap_general */
void icmd_hca_icmd_query_cap_general_pack(const struct icmd_hca_icmd_query_cap_general *ptr_struct, u_int8_t *ptr_buff);
void icmd_hca_icmd_query_cap_general_unpack(struct icmd_hca_icmd_query_cap_general *ptr_struct, const u_int8_t *ptr_buff);
void icmd_hca_icmd_query_cap_general_print(const struct icmd_hca_icmd_query_cap_general *ptr_struct, FILE *fd, int indent_level);
unsigned int icmd_hca_icmd_query_cap_general_size(void);
#define ICMD_HCA_ICMD_QUERY_CAP_GENERAL_SIZE    (0x8)
void icmd_hca_icmd_query_cap_general_dump(const struct icmd_hca_icmd_query_cap_general *ptr_struct, FILE *fd);
/* icmd_query_cap_in */
void icmd_hca_icmd_query_cap_in_pack(const struct icmd_hca_icmd_query_cap_in *ptr_struct, u_int8_t *ptr_buff);
void icmd_hca_icmd_query_cap_in_unpack(struct icmd_hca_icmd_query_cap_in *ptr_struct, const u_int8_t *ptr_buff);
void icmd_hca_icmd_query_cap_in_print(const struct icmd_hca_icmd_query_cap_in *ptr_struct, FILE *fd, int indent_level);
unsigned int icmd_hca_icmd_query_cap_in_size(void);
#define ICMD_HCA_ICMD_QUERY_CAP_IN_SIZE    (0x4)
void icmd_hca_icmd_query_cap_in_dump(const struct icmd_hca_icmd_query_cap_in *ptr_struct, FILE *fd);
/* icmd_query_diagnostic_cntrs_in */
void icmd_hca_icmd_query_diagnostic_cntrs_in_pack(const struct icmd_hca_icmd_query_diagnostic_cntrs_in *ptr_struct, u_int8_t *ptr_buff);
void icmd_hca_icmd_query_diagnostic_cntrs_in_unpack(struct icmd_hca_icmd_query_diagnostic_cntrs_in *ptr_struct, const u_int8_t *ptr_buff);
void icmd_hca_icmd_query_diagnostic_cntrs_in_print(const struct icmd_hca_icmd_query_diagnostic_cntrs_in *ptr_struct, FILE *fd, int indent_level);
unsigned int icmd_hca_icmd_query_diagnostic_cntrs_in_size(void);
#define ICMD_HCA_ICMD_QUERY_DIAGNOSTIC_CNTRS_IN_SIZE    (0x10)
void icmd_hca_icmd_query_diagnostic_cntrs_in_dump(const struct icmd_hca_icmd_query_diagnostic_cntrs_in *ptr_struct, FILE *fd);
/* icmd_query_diagnostic_params_out */
void icmd_hca_icmd_query_diagnostic_params_out_pack(const struct icmd_hca_icmd_query_diagnostic_params_out *ptr_struct, u_int8_t *ptr_buff);
void icmd_hca_icmd_query_diagnostic_params_out_unpack(struct icmd_hca_icmd_query_diagnostic_params_out *ptr_struct, const u_int8_t *ptr_buff);
void icmd_hca_icmd_query_diagnostic_params_out_print(const struct icmd_hca_icmd_query_diagnostic_params_out *ptr_struct, FILE *fd, int indent_level);
unsigned int icmd_hca_icmd_query_diagnostic_params_out_size(void);
#define ICMD_HCA_ICMD_QUERY_DIAGNOSTIC_PARAMS_OUT_SIZE    (0x24)
void icmd_hca_icmd_query_diagnostic_params_out_dump(const struct icmd_hca_icmd_query_diagnostic_params_out *ptr_struct, FILE *fd);
/* icmd_set_diagnostic_params_in */
void icmd_hca_icmd_set_diagnostic_params_in_pack(const struct icmd_hca_icmd_set_diagnostic_params_in *ptr_struct, u_int8_t *ptr_buff);
void icmd_hca_icmd_set_diagnostic_params_in_unpack(struct icmd_hca_icmd_set_diagnostic_params_in *ptr_struct, const u_int8_t *ptr_buff);
void icmd_hca_icmd_set_diagnostic_params_in_print(const struct icmd_hca_icmd_set_diagnostic_params_in *ptr_struct, FILE *fd, int indent_level);
unsigned int icmd_hca_icmd_set_diagnostic_params_in_size(void);
#define ICMD_HCA_ICMD_SET_DIAGNOSTIC_PARAMS_IN_SIZE    (0x24)
void icmd_hca_icmd_set_diagnostic_params_in_dump(const struct icmd_hca_icmd_set_diagnostic_params_in *ptr_struct, FILE *fd);
/* icmd_hca_Nodes */
void icmd_hca_icmd_hca_Nodes_pack(const union icmd_hca_icmd_hca_Nodes *ptr_struct, u_int8_t *ptr_buff);
void icmd_hca_icmd_hca_Nodes_unpack(union icmd_hca_icmd_hca_Nodes *ptr_struct, const u_int8_t *ptr_buff);
void icmd_hca_icmd_hca_Nodes_print(const union icmd_hca_icmd_hca_Nodes *ptr_struct, FILE *fd, int indent_level);
unsigned int icmd_hca_icmd_hca_Nodes_size(void);
#define ICMD_HCA_ICMD_HCA_NODES_SIZE    (0x44)
void icmd_hca_icmd_hca_Nodes_dump(const union icmd_hca_icmd_hca_Nodes *ptr_struct, FILE *fd);


#ifdef __cplusplus
}
#endif

#endif // ICMD_HCA_LAYOUTS_H
