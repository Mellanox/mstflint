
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
         *** This file was generated at "2026-12-23 14:17:12"
         *** by:
         ***    > [REDACTED]/adb2pack.py --input reg_access_switch.adb --file-prefix reg_access_switch --prefix reg_access_switch_ --no-adb-utils -o user/tools_layouts
         ***/
#ifndef REG_ACCESS_SWITCH_LAYOUTS_H
#define REG_ACCESS_SWITCH_LAYOUTS_H


#ifdef __cplusplus
extern "C" {
#endif

#include "adb_to_c_utils.h"
struct reg_access_switch_ef_lt_x_feq_ber_entry_v1_ext {
	/* access: RO */
	u_int8_t ber_magnitude;
	/* access: RO */
	u_int8_t ber_coeff;
	/* access: RO */
	u_int8_t ber_coeff_float;
	/* access: RO */
	u_int8_t serdes_valid;
	/* access: RO */
	u_int8_t phy_valid;
	/* access: RO */
	u_int8_t meas_invalid;
};

struct reg_access_switch_hst_link_eth_enabled_ext {
	/* access: RO */
	u_int32_t link_eth_active;
};

struct reg_access_switch_hst_link_ib_enabled_ext {
	/* access: RO */
	u_int16_t link_speed_active;
	/* access: RO */
	u_int16_t link_width_active;
};

struct reg_access_switch_hst_link_nvlink_enabled_ext {
	/* access: RO */
	u_int32_t link_nvlink_active;
};

struct reg_access_switch_pd_link_eth_enabled_ext {
	/* access: RO */
	u_int32_t link_eth_active;
};

struct reg_access_switch_pd_link_ib_enabled_ext {
	/* access: RO */
	u_int16_t link_speed_active;
	/* access: RO */
	u_int16_t link_width_active;
};

struct reg_access_switch_pddr_c2p_link_enabled_eth_ext {
	/* access: RO */
	u_int32_t core_to_phy_link_eth_enabled;
};

struct reg_access_switch_pddr_c2p_link_enabled_ib_ext {
	/* access: RO */
	u_int16_t core_to_phy_link_proto_enabled;
	/* access: RO */
	u_int16_t core_to_phy_link_width_enabled;
};

struct reg_access_switch_pddr_c2p_link_enabled_nvlink_ext {
	/* access: RO */
	u_int32_t core_to_phy_link_nvlink_enabled;
};

struct reg_access_switch_pddr_cable_cap_eth_ext {
	/* access: RO */
	u_int32_t cable_ext_eth_proto_cap;
};

struct reg_access_switch_pddr_cable_cap_ib_ext {
	/* access: RO */
	u_int16_t cable_link_speed_cap;
	/* access: RO */
	u_int16_t cable_link_width_cap;
};

struct reg_access_switch_pddr_cable_cap_nvlink_ext {
	/* access: RO */
	u_int32_t cable_nvlink_proto_cap;
};

struct reg_access_switch_pddr_link_active_eth_ext {
	/* access: RO */
	u_int32_t link_eth_active;
};

struct reg_access_switch_pddr_link_active_ib_ext {
	/* access: RO */
	u_int16_t link_speed_active;
	/* access: RO */
	u_int16_t link_width_active;
};

struct reg_access_switch_pddr_link_active_nvlink_ext {
	/* access: RO */
	u_int32_t link_nvlink_active;
};

struct reg_access_switch_pddr_monitor_opcode_ext {
	/* access: RO */
	u_int16_t monitor_opcode;
};

struct reg_access_switch_pddr_phy_manager_link_enabled_eth_ext {
	/* access: RO */
	u_int32_t phy_manager_link_eth_enabled;
};

struct reg_access_switch_pddr_phy_manager_link_enabled_ib_ext {
	/* access: RO */
	u_int16_t phy_manager_link_proto_enabled;
	/* access: RO */
	u_int16_t phy_manager_link_width_enabled;
};

struct reg_access_switch_pddr_phy_manager_link_enabled_nvlink_ext {
	/* access: RO */
	u_int32_t phy_manager_link_nvlink_enabled;
};

struct reg_access_switch_ef_lt_x_feq_ber_db_v1_ext {
	/* access: RO */
	struct reg_access_switch_ef_lt_x_feq_ber_entry_v1_ext iter_table[5];
	/* access: RO */
	u_int8_t stores_done;
	/* access: RO */
	u_int8_t winner_idx;
	/* access: RO */
	u_int8_t protocol_violation;
	/* access: RO */
	u_int8_t violation_idx;
	/* access: RO */
	u_int8_t violation_type;
	/* access: RO */
	u_int8_t force_applied;
	/* access: RO */
	u_int8_t last_fail_stage;
};

struct reg_access_switch_ef_lt_x_port_info_v1_ext {
	/* access: RO */
	u_int8_t ltx_restore_count;
	/* access: RO */
	u_int8_t ltx_total_rounds_cnt;
	/* access: RO */
	u_int8_t num_ber_meas_done;
	/* access: RO */
	u_int8_t auto_reversals_applied;
	/* access: RO */
	u_int8_t ltx_limiter_allow;
	/* access: RO */
	u_int8_t ltx_reached_max_retry;
	/* access: RO */
	u_int8_t entered_ltx_flow;
	/* access: RO */
	u_int8_t ber_based_in_progress;
};

struct reg_access_switch_ef_pddr_apsu_lane_data_v1_ext {
	/* access: RO */
	u_int8_t train_ctl_state;
	/* access: RO */
	u_int8_t local_mc_mode;
	/* access: RO */
	u_int8_t local_tp_mode;
	/* access: RO */
	u_int8_t lane_training_status;
	/* access: RO */
	u_int8_t polarity_correction;
	/* access: RO */
	u_int8_t tx_disable;
	/* access: RO */
	u_int8_t remote_rts;
	/* access: RO */
	u_int8_t local_rts;
	/* access: RO */
	u_int8_t remote_rx_ready;
	/* access: RO */
	u_int8_t local_rx_ready;
	/* access: RO */
	u_int8_t remote_tf_lock;
	/* access: RO */
	u_int8_t local_tf_lock;
	/* access: RO */
	u_int8_t rx_ok;
	/* access: RO */
	u_int8_t invert_to_done;
	/* access: RO */
	u_int8_t training_failure;
	/* access: RO */
	u_int16_t bcnl_rx_block_cnt;
	/* access: RO */
	u_int16_t bcnl_tx_block_cnt;
	/* access: RO */
	u_int8_t bcnl_msg_rx_fail;
	/* access: RO */
	u_int8_t bcnl_msg_tx_fail;
};

struct reg_access_switch_ltx_logger_ext {
	/* access: RO */
	u_int8_t ltx_status;
	/* access: RO */
	u_int8_t ltx_fail_reason;
	/* access: RO */
	u_int8_t ltx_retry_count;
	/* access: RO */
	u_int8_t effective_errors;
	/* access: RO */
	u_int8_t highest_non_zero_hist;
	/* access: RO */
	u_int8_t raw_ber_magnitude;
	/* access: RO */
	u_int8_t prbs_ber_magnitude;
	/* access: RO */
	u_int8_t ltx_retry_fail_count;
	/* access: RO */
	u_int8_t raw_ber_mantissa;
	/* access: RO */
	u_int8_t raw_ber_mantissa_float;
};

struct reg_access_switch_pddr_link_health_fec_measure_mode_a_iter_entry_ext {
	/* access: RO */
	u_int8_t highest_non_zero_hist_iter;
	/* access: RO */
	u_int8_t raw_ber_mantissa_iter;
	/* access: RO */
	u_int8_t raw_ber_magnitude_iter;
	/* access: RO */
	u_int8_t ltx_next_iter_retry_reason;
	/* access: RO */
	u_int8_t ltx_iter_result;
	/* access: RO */
	u_int8_t ltx_iter_phase;
	/* access: RO */
	u_int8_t ltx_iter_num;
	/* access: RO */
	u_int8_t effective_errors_detected_iter;
};

union reg_access_switch_pddr_operation_info_page_cable_proto_cap_auto_ext {
	/* access: RW */
	struct reg_access_switch_pddr_cable_cap_eth_ext pddr_cable_cap_eth_ext;
	/* access: RW */
	struct reg_access_switch_pddr_cable_cap_ib_ext pddr_cable_cap_ib_ext;
	/* access: RW */
	struct reg_access_switch_pddr_cable_cap_nvlink_ext pddr_cable_cap_nvlink_ext;
};

union reg_access_switch_pddr_operation_info_page_core_to_phy_link_enabled_auto_ext {
	/* access: RW */
	struct reg_access_switch_pddr_c2p_link_enabled_eth_ext pddr_c2p_link_enabled_eth_ext;
	/* access: RW */
	struct reg_access_switch_pddr_c2p_link_enabled_ib_ext pddr_c2p_link_enabled_ib_ext;
	/* access: RW */
	struct reg_access_switch_pddr_c2p_link_enabled_nvlink_ext pddr_c2p_link_enabled_nvlink_ext;
};

union reg_access_switch_pddr_operation_info_page_link_active_auto_ext {
	/* access: RW */
	struct reg_access_switch_pddr_link_active_eth_ext pddr_link_active_eth_ext;
	/* access: RW */
	struct reg_access_switch_pddr_link_active_ib_ext pddr_link_active_ib_ext;
	/* access: RW */
	struct reg_access_switch_pddr_link_active_nvlink_ext pddr_link_active_nvlink_ext;
};

union reg_access_switch_pddr_operation_info_page_pd_link_enabled_auto_ext {
	/* access: RW */
	struct reg_access_switch_pd_link_eth_enabled_ext pd_link_eth_enabled_ext;
	/* access: RW */
	struct reg_access_switch_pd_link_ib_enabled_ext pd_link_ib_enabled_ext;
};

union reg_access_switch_pddr_operation_info_page_phy_hst_link_enabled_auto_ext {
	/* access: RW */
	struct reg_access_switch_hst_link_eth_enabled_ext hst_link_eth_enabled_ext;
	/* access: RW */
	struct reg_access_switch_hst_link_ib_enabled_ext hst_link_ib_enabled_ext;
	/* access: RW */
	struct reg_access_switch_hst_link_nvlink_enabled_ext hst_link_nvlink_enabled_ext;
};

union reg_access_switch_pddr_operation_info_page_phy_manager_link_enabled_auto_ext {
	/* access: RW */
	struct reg_access_switch_pddr_phy_manager_link_enabled_eth_ext pddr_phy_manager_link_enabled_eth_ext;
	/* access: RW */
	struct reg_access_switch_pddr_phy_manager_link_enabled_ib_ext pddr_phy_manager_link_enabled_ib_ext;
	/* access: RW */
	struct reg_access_switch_pddr_phy_manager_link_enabled_nvlink_ext pddr_phy_manager_link_enabled_nvlink_ext;
};

union reg_access_switch_pddr_troubleshooting_page_status_opcode_auto_ext {
	/* access: RW */
	struct reg_access_switch_pddr_monitor_opcode_ext pddr_monitor_opcode_ext;
};

struct reg_access_switch_uint64 {
	/* access: RW */
	u_int64_t uint64;
};

struct reg_access_switch_MRFV_CVB_ext {
	/* access: RO */
	u_int8_t cvb_data_index;
	/* access: RO */
	u_int8_t tav_cvb_voltage_msb;
	/* access: RO */
	u_int8_t selector;
	/* access: RO */
	u_int16_t cvb_voltage;
	/* access: INDEX */
	u_int8_t voltage_type;
	/* access: RO */
	u_int16_t tav_cvb_voltage;
};

struct reg_access_switch_MRFV_PVS_MAIN_ext {
	/* access: RO */
	u_int8_t pvs_main_data;
};

struct reg_access_switch_MRFV_PVS_TILE_ext {
	/* access: RO */
	u_int8_t pvs_tile_data;
};

struct reg_access_switch_MRFV_RAW_AND_VALUE_ext {
	/* access: RO */
	u_int8_t raw_fuses_highest_bit;
	/* access: RO */
	u_int8_t value_valid;
	/* access: RO */
	u_int32_t raw_fuses;
	/* access: RO */
	u_int8_t value_exponent;
	/* access: RO */
	u_int32_t value_base;
};

struct reg_access_switch_MRFV_ULT_ext {
	/* access: RO */
	u_int8_t ult_lot_digit_1;
	/* access: RO */
	u_int8_t ult_lot_digit_2;
	/* access: RO */
	u_int8_t ult_lot_digit_3;
	/* access: RO */
	u_int8_t ult_lot_digit_4;
	/* access: RO */
	u_int8_t ult_lot_digit_5;
	/* access: RO */
	u_int8_t ult_lot_digit_6;
	/* access: RO */
	u_int8_t ult_lot_digit_7;
	/* access: RO */
	u_int8_t ult_lot_digit_8;
	/* access: RO */
	u_int8_t ult_y;
	/* access: RO */
	u_int8_t ult_x;
	/* access: RO */
	u_int8_t ult_wafer_number;
	/* access: RO */
	u_int8_t ult_err_detection;
};

struct reg_access_switch_command_payload_ext {
	/* access: RW */
	u_int32_t data[65];
};

struct reg_access_switch_crspace_access_payload_ext {
	/* access: WO */
	u_int32_t address;
	/* access: RW */
	u_int32_t data[64];
};

struct reg_access_switch_mddq_device_info_ext {
	/* access: RO */
	u_int8_t device_index;
	/* access: RO */
	u_int8_t flash_id;
	/* access: RO */
	u_int8_t lc_pwr_on;
	/* access: RO */
	u_int8_t thermal_sd;
	/* access: RO */
	u_int8_t flash_owner;
	/* access: RO */
	u_int8_t uses_flash;
	/* access: RO */
	u_int16_t device_type;
	/* access: RO */
	u_int16_t fw_major;
	/* access: RO */
	u_int16_t fw_sub_minor;
	/* access: RO */
	u_int16_t fw_minor;
	/* access: RO */
	u_int8_t max_cmd_write_size_supp;
	/* access: RO */
	u_int8_t max_cmd_read_size_supp;
	/* access: RO */
	u_int8_t device_type_name[8];
};

struct reg_access_switch_mddq_slot_info_ext {
	/* access: RO */
	u_int8_t active;
	/* access: RO */
	u_int8_t lc_ready;
	/* access: RO */
	u_int8_t sr_valid;
	/* access: RO */
	u_int8_t provisioned;
	/* access: RO */
	u_int16_t ini_file_version;
	/* access: RO */
	u_int16_t hw_revision;
	/* access: RO */
	u_int8_t card_type;
};

struct reg_access_switch_mddq_slot_name_ext {
	/* access: RO */
	u_int8_t slot_ascii_name[20];
};

struct reg_access_switch_module_latched_flag_info_ext {
	/* access: RO */
	u_int8_t rx_los_cap;
	/* access: RO */
	u_int8_t dp_fw_fault;
	/* access: RO */
	u_int8_t mod_fw_fault;
	/* access: RO */
	u_int8_t vcc_flags;
	/* access: RO */
	u_int8_t temp_flags;
	/* access: RO */
	u_int8_t tx_ad_eq_fault;
	/* access: RO */
	u_int8_t tx_cdr_lol;
	/* access: RO */
	u_int8_t tx_los;
	/* access: RO */
	u_int8_t tx_fault;
	/* access: RO */
	u_int8_t tx_power_lo_war;
	/* access: RO */
	u_int8_t tx_power_hi_war;
	/* access: RO */
	u_int8_t tx_power_lo_al;
	/* access: RO */
	u_int8_t tx_power_hi_al;
	/* access: RO */
	u_int8_t tx_bias_lo_war;
	/* access: RO */
	u_int8_t tx_bias_hi_war;
	/* access: RO */
	u_int8_t tx_bias_lo_al;
	/* access: RO */
	u_int8_t tx_bias_hi_al;
	/* access: RO */
	u_int8_t rx_cdr_lol;
	/* access: RO */
	u_int8_t rx_los;
	/* access: RO */
	u_int8_t rx_power_lo_war;
	/* access: RO */
	u_int8_t rx_power_hi_war;
	/* access: RO */
	u_int8_t rx_power_lo_al;
	/* access: RO */
	u_int8_t rx_power_hi_al;
	/* access: RO */
	u_int8_t rx_output_valid_change;
	/* access: RO */
	u_int8_t laser_source_flag_in_use_msb;
	/* access: RO */
	u_int8_t laser2_warning_flag;
	/* access: RO */
	u_int8_t laser_warning_flag;
	/* access: RO */
	u_int8_t laser2_fault_flag;
	/* access: RO */
	u_int8_t laser_fault_flag;
	/* access: RO */
	u_int8_t laser2_bias_lo_war;
	/* access: RO */
	u_int8_t laser_bias_lo_war;
	/* access: RO */
	u_int8_t laser2_bias_hi_war;
	/* access: RO */
	u_int8_t laser_bias_hi_war;
	/* access: RO */
	u_int8_t laser2_bias_lo_al;
	/* access: RO */
	u_int8_t laser_bias_lo_al;
	/* access: RO */
	u_int8_t laser2_bias_hi_al;
	/* access: RO */
	u_int8_t laser_bias_hi_al;
	/* access: RO */
	u_int32_t laser_source_flag_in_use;
	/* access: RO */
	u_int16_t optical_engine_flag_in_use;
	/* access: RO */
	u_int8_t laser2_temp_lo_war;
	/* access: RO */
	u_int8_t laser_temp_lo_war;
	/* access: RO */
	u_int8_t laser2_temp_hi_war;
	/* access: RO */
	u_int8_t laser_temp_hi_war;
	/* access: RO */
	u_int8_t laser2_temp_lo_al;
	/* access: RO */
	u_int8_t laser_temp_lo_al;
	/* access: RO */
	u_int8_t laser2_temp_hi_al;
	/* access: RO */
	u_int8_t laser_temp_hi_al;
	/* access: RO */
	u_int8_t laser2_opt_pwr_lo_war;
	/* access: RO */
	u_int8_t laser_opt_pwr_lo_war;
	/* access: RO */
	u_int8_t laser2_opt_pwr_hi_war;
	/* access: RO */
	u_int8_t laser_opt_pwr_hi_war;
	/* access: RO */
	u_int8_t laser2_opt_pwr_lo_al;
	/* access: RO */
	u_int8_t laser_opt_pwr_lo_al;
	/* access: RO */
	u_int8_t laser2_opt_pwr_hi_al;
	/* access: RO */
	u_int8_t laser_opt_pwr_hi_al;
	/* access: RO */
	u_int8_t els_input_power_lo_war;
	/* access: RO */
	u_int8_t els_input_power_hi_war;
	/* access: RO */
	u_int8_t els_input_power_lo_al;
	/* access: RO */
	u_int8_t els_input_power_hi_al;
	/* access: RO */
	u_int8_t lane_temp_lo_war;
	/* access: RO */
	u_int8_t lane_temp_hi_war;
	/* access: RO */
	u_int8_t lane_temp_lo_al;
	/* access: RO */
	u_int8_t lane_temp_hi_al;
};

struct reg_access_switch_pddr_apsu_info_page_ext {
	/* access: RO */
	u_int8_t rts_update_state;
	/* access: RO */
	u_int8_t training_status;
	/* access: RO */
	u_int8_t rts_status;
	/* access: RO */
	u_int8_t isl_ready;
	/* access: RO */
	u_int8_t remote_type;
	/* access: RO */
	u_int8_t peer_detected;
	/* access: RO */
	u_int8_t rts_rx_all;
	/* access: RO */
	u_int8_t rts_tx_all;
	/* access: RO */
	u_int8_t remote_host_iud;
	/* access: RO */
	u_int8_t uses_recovered_clock;
	/* access: RW */
	struct reg_access_switch_ef_pddr_apsu_lane_data_v1_ext lane_data[8];
};

struct reg_access_switch_pddr_cpo_module_page_ext {
	/* access: RO */
	u_int32_t oe_sn[4];
	/* access: RO */
	u_int32_t laser_source_sn[4];
	/* access: RO */
	u_int32_t laser_source_fw_version;
	/* access: RO */
	u_int8_t els_laser_index;
	/* access: RO */
	u_int8_t sub_module;
	/* access: RO */
	u_int8_t oe_index;
	/* access: RO */
	u_int8_t els_index;
	/* access: RO */
	u_int8_t oe_lane7_to_els_logical_laser;
	/* access: RO */
	u_int8_t oe_lane6_to_els_logical_laser;
	/* access: RO */
	u_int8_t oe_lane5_to_els_logical_laser;
	/* access: RO */
	u_int8_t oe_lane4_to_els_logical_laser;
	/* access: RO */
	u_int8_t oe_lane3_to_els_logical_laser;
	/* access: RO */
	u_int8_t oe_lane2_to_els_logical_laser;
	/* access: RO */
	u_int8_t oe_lane1_to_els_logical_laser;
	/* access: RO */
	u_int8_t oe_lane0_to_els_logical_laser;
	/* access: RO */
	u_int8_t module_lane_mask;
};

struct reg_access_switch_pddr_fec_measure_ltx_nvl5_ext {
	/* access: RO */
	struct reg_access_switch_ef_lt_x_feq_ber_db_v1_ext lane_lt_x_feq_ber[2];
	/* access: RO */
	struct reg_access_switch_ef_lt_x_port_info_v1_ext port_info;
};

struct reg_access_switch_pddr_link_down_info_page_ext {
	/* access: RO */
	u_int8_t down_blame;
	/* access: RO */
	u_int8_t down_intent;
	/* access: RO */
	u_int8_t local_reason_opcode;
	/* access: RO */
	u_int8_t recovery_entry_reason;
	/* access: RO */
	u_int8_t remote_reason_opcode;
	/* access: RO */
	u_int8_t e2e_reason_opcode;
	/* access: RO */
	u_int8_t ts1_opcode;
	/* access: RO */
	u_int8_t l1_failure_reason;
	/* access: RO */
	u_int8_t last_recovery_state;
	/* access: RO */
	u_int16_t num_of_symbol_ber_alarms;
	/* access: RO */
	u_int8_t last_raw_ber_magnitude;
	/* access: RO */
	u_int8_t last_raw_ber_coef;
	/* access: RO */
	u_int8_t cons_raw_norm_ber;
	/* access: RO */
	u_int8_t max_raw_ber_magnitude;
	/* access: RO */
	u_int8_t max_raw_ber_coef;
	/* access: RO */
	u_int8_t min_raw_ber_magnitude;
	/* access: RO */
	u_int8_t min_raw_ber_coef;
	/* access: RO */
	u_int16_t num_of_raw_ber_alarms;
	/* access: RO */
	u_int16_t num_of_eff_ber_alarms;
	/* access: RO */
	u_int32_t time_to_link_down_to_disable;
	/* access: RO */
	u_int32_t time_to_link_down_to_rx_loss;
	/* access: RO */
	u_int8_t min_eff_ber_magnitude;
	/* access: RO */
	u_int8_t min_eff_ber_coef;
	/* access: RO */
	u_int8_t last_eff_ber_magnitude;
	/* access: RO */
	u_int8_t last_eff_ber_coef;
	/* access: RO */
	u_int8_t cons_eff_norm_ber;
	/* access: RO */
	u_int8_t max_eff_ber_magnitude;
	/* access: RO */
	u_int8_t max_eff_ber_coef;
	/* access: RO */
	u_int8_t max_symbol_ber_magnitude;
	/* access: RO */
	u_int8_t max_symbol_ber_coef;
	/* access: RO */
	u_int8_t cons_symbol_norm_ber;
	/* access: RO */
	u_int8_t min_symbol_ber_magnitude;
	/* access: RO */
	u_int8_t min_symbol_ber_coef;
	/* access: RO */
	u_int8_t last_symbol_ber_magnitude;
	/* access: RO */
	u_int8_t last_symbol_ber_coef;
	/* access: RO */
	u_int8_t hi_ser_counter;
	/* access: RO */
	u_int32_t pcs_phy_state_latched;
	/* access: RO */
	u_int8_t apsu_restart_reason_opcode;
};

struct reg_access_switch_pddr_link_health_fec_measure_mode_a_page_ext {
	/* access: RO */
	u_int8_t ltx_best_entry_idx;
	/* access: RO */
	u_int8_t ltx_apply_best_retry_count;
	/* access: RO */
	u_int8_t ltx_retry_count;
	/* access: RO */
	u_int8_t ltx_fail_reason;
	/* access: RO */
	u_int8_t ltx_en_oper;
	/* access: RO */
	u_int8_t ltx_status;
	/* access: RO */
	u_int8_t ltx_best_effective_errors;
	/* access: RO */
	u_int8_t ltx_best_highest_non_zero_hist;
	/* access: RO */
	u_int8_t ltx_best_raw_ber_mantissa;
	/* access: RO */
	u_int8_t ltx_best_raw_ber_magnitude;
	/* access: RO */
	u_int8_t ltx_apply_best_retry_count_oper;
	/* access: RO */
	u_int8_t ltx_retry_count_oper;
	/* access: RO */
	u_int8_t ltx_pass_hist_th;
	/* access: RO */
	u_int8_t ltx_pass_raw_ber_mantissa_th;
	/* access: RO */
	u_int8_t ltx_pass_raw_ber_magnitude_th;
	/* access: RO */
	u_int16_t ltx_fec_measure_time_oper;
	/* access: RO */
	struct reg_access_switch_pddr_link_health_fec_measure_mode_a_iter_entry_ext ltx_iter_entry[20];
};

struct reg_access_switch_pddr_link_health_page_ext {
	/* access: RO */
	u_int8_t ltx_status_lane0;
	/* access: RO */
	u_int8_t ltx_fail_reason_lane0;
	/* access: RO */
	u_int8_t ltx_retry_count_lane0;
	/* access: RO */
	u_int8_t ltx_retry_count_max_lane0;
	/* access: RO */
	u_int8_t hist_target_lane0;
	/* access: RO */
	u_int8_t raw_ber_mag_target_lane0;
	/* access: RO */
	u_int8_t raw_ber_mant_target_lane0;
	/* access: RO */
	u_int8_t ltx_logger_index_lane0;
	/* access: RO */
	u_int8_t ltx_retry_fail_count_lane0;
	/* access: RO */
	u_int8_t raw_ber_mant_float_target_lane0;
	/* access: RO */
	u_int8_t fec_measure_retry_count;
	/* access: RO */
	u_int8_t ltx_status_lane1;
	/* access: RO */
	u_int8_t ltx_fail_reason_lane1;
	/* access: RO */
	u_int8_t ltx_retry_count_lane1;
	/* access: RO */
	u_int8_t ltx_retry_count_max_lane1;
	/* access: RO */
	u_int8_t hist_target_lane1;
	/* access: RO */
	u_int8_t raw_ber_mag_target_lane1;
	/* access: RO */
	u_int8_t raw_ber_mant_target_lane1;
	/* access: RO */
	u_int8_t ltx_logger_index_lane1;
	/* access: RO */
	u_int8_t ltx_retry_fail_count_lane1;
	/* access: RO */
	u_int8_t raw_ber_mant_float_target_lane1;
	/* access: RO */
	u_int8_t fec_measure_retry_fail_count;
	/* access: RO */
	struct reg_access_switch_ltx_logger_ext ltx_logger_lane0[10];
	/* access: RO */
	struct reg_access_switch_ltx_logger_ext ltx_logger_lane1[10];
};

struct reg_access_switch_pddr_link_partner_info_ext {
	/* access: RO */
	u_int16_t info_supported_mask;
	/* access: RO */
	u_int16_t partner_local_port;
	/* access: RO */
	u_int8_t partner_module_type;
	/* access: RO */
	u_int8_t peer_ga_id;
	/* access: RO */
	u_int16_t partner_id_39_25;
	/* access: RO */
	u_int32_t partner_id_lsb;
};

struct reg_access_switch_pddr_link_up_info_page_ext {
	/* access: RO */
	u_int8_t up_reason_mng;
	/* access: RO */
	u_int8_t up_reason_drv;
	/* access: RO */
	u_int8_t up_reason_pwr;
	/* access: RO */
	u_int32_t time_to_link_up;
	/* access: RO */
	u_int8_t fast_link_up_status;
	/* access: RO */
	u_int32_t time_to_link_up_phy_up_to_active;
	/* access: RO */
	u_int32_t time_to_link_up_sd_to_phy_up;
	/* access: RO */
	u_int32_t time_to_link_up_disable_to_sd;
	/* access: RO */
	u_int32_t time_to_link_up_disable_to_pd;
	/* access: RO */
	u_int32_t time_of_module_conf_done_up;
	/* access: RO */
	u_int32_t time_of_module_conf_done_down;
	/* access: RO */
	u_int32_t time_logical_init_to_active;
	/* access: RO */
	u_int32_t total_time_pcs_local_fault;
	/* access: RO */
	u_int32_t total_time_pcs_remote_fault;
	/* access: RO */
	u_int32_t time_on_last_hi_ser;
	/* access: RO */
	u_int16_t last_phy_data_groups_collection_time;
	/* access: RO */
	u_int16_t last_data_groups_collection_time;
	/* access: RO */
	u_int16_t last_module_data_groups_collection_time;
	/* access: RO */
	u_int16_t last_serdes_data_groups_collection_time;
	/* access: RO */
	u_int16_t apsu_total_time;
	/* access: RO */
	u_int16_t apsu_ilt_time;
};

struct reg_access_switch_pddr_module_info_ext {
	/* access: RW */
	u_int8_t ethernet_compliance_code;
	/* access: RW */
	u_int8_t ext_ethernet_compliance_code;
	/* access: RW */
	u_int8_t cable_breakout;
	/* access: RW */
	u_int8_t cable_technology;
	/* access: RO */
	u_int8_t cable_power_class;
	/* access: RO */
	u_int8_t cable_identifier;
	/* access: RO */
	u_int8_t cable_length;
	/* access: RO */
	u_int8_t cable_vendor;
	/* access: RO */
	u_int8_t cable_type;
	/* access: RO */
	u_int8_t cable_tx_equalization;
	/* access: RO */
	u_int8_t cable_rx_emphasis;
	/* access: RO */
	u_int8_t cable_rx_amp;
	/* access: RO */
	u_int8_t max_power;
	/* access: RO */
	u_int8_t cable_attenuation_5g;
	/* access: RO */
	u_int8_t cable_attenuation_7g;
	/* access: RO */
	u_int8_t cable_attenuation_12g;
	/* access: RO */
	u_int8_t cable_attenuation_25g;
	/* access: RO */
	u_int8_t tx_cdr_state;
	/* access: RO */
	u_int8_t rx_cdr_state;
	/* access: RO */
	u_int8_t tx_cdr_cap;
	/* access: RO */
	u_int8_t rx_cdr_cap;
	/* access: RO */
	u_int8_t cable_rx_post_emphasis;
	/* access: RO */
	u_int32_t vendor_name[4];
	/* access: RO */
	u_int32_t vendor_pn[4];
	/* access: RO */
	u_int32_t vendor_rev;
	/* access: RO */
	u_int32_t fw_version;
	/* access: RO */
	u_int32_t vendor_sn[4];
	/* access: RO */
	u_int16_t voltage;
	/* access: RO */
	u_int16_t temperature;
	/* access: RO */
	u_int16_t rx_power_lane1;
	/* access: RO */
	u_int16_t rx_power_lane0;
	/* access: RO */
	u_int16_t rx_power_lane3;
	/* access: RO */
	u_int16_t rx_power_lane2;
	/* access: RO */
	u_int16_t rx_power_lane5;
	/* access: RO */
	u_int16_t rx_power_lane4;
	/* access: RO */
	u_int16_t rx_power_lane7;
	/* access: RO */
	u_int16_t rx_power_lane6;
	/* access: RO */
	u_int16_t tx_power_lane1;
	/* access: RO */
	u_int16_t tx_power_lane0;
	/* access: RO */
	u_int16_t tx_power_lane3;
	/* access: RO */
	u_int16_t tx_power_lane2;
	/* access: RO */
	u_int16_t tx_power_lane5;
	/* access: RO */
	u_int16_t tx_power_lane4;
	/* access: RO */
	u_int16_t tx_power_lane7;
	/* access: RO */
	u_int16_t tx_power_lane6;
	/* access: RO */
	u_int16_t tx_bias_lane1;
	/* access: RO */
	u_int16_t tx_bias_lane0;
	/* access: RO */
	u_int16_t tx_bias_lane3;
	/* access: RO */
	u_int16_t tx_bias_lane2;
	/* access: RO */
	u_int16_t tx_bias_lane5;
	/* access: RO */
	u_int16_t tx_bias_lane4;
	/* access: RO */
	u_int16_t tx_bias_lane7;
	/* access: RO */
	u_int16_t tx_bias_lane6;
	/* access: RO */
	u_int16_t temperature_low_th;
	/* access: RO */
	u_int16_t temperature_high_th;
	/* access: RO */
	u_int16_t voltage_low_th;
	/* access: RO */
	u_int16_t voltage_high_th;
	/* access: RO */
	u_int16_t rx_power_low_th;
	/* access: RO */
	u_int16_t rx_power_high_th;
	/* access: RO */
	u_int16_t tx_power_low_th;
	/* access: RO */
	u_int16_t tx_power_high_th;
	/* access: RO */
	u_int16_t tx_bias_low_th;
	/* access: RO */
	u_int16_t tx_bias_high_th;
	/* access: RO */
	u_int16_t wavelength;
	/* access: RO */
	u_int16_t smf_length;
	/* access: RW */
	u_int8_t rx_output_valid_cap;
	/* access: RO */
	u_int8_t did_cap;
	/* access: RO */
	u_int8_t rx_power_type;
	/* access: RO */
	u_int8_t module_st;
	/* access: RO */
	u_int16_t ib_compliance_code;
	/* access: RO */
	u_int8_t tx_bias_scaling_factor;
	/* access: RO */
	u_int8_t active_set_media_compliance_code;
	/* access: RO */
	u_int8_t active_set_host_compliance_code;
	/* access: RO */
	u_int8_t ib_width;
	/* access: RO */
	u_int8_t monitor_cap_mask;
	/* access: RO */
	u_int8_t nbr100;
	/* access: RO */
	u_int8_t nbr250;
	/* access: RO */
	u_int8_t dp_st_lane[8];
	/* access: RO */
	u_int8_t length_om5;
	/* access: RO */
	u_int8_t length_om4;
	/* access: RO */
	u_int8_t length_om3;
	/* access: RO */
	u_int8_t length_om2;
	/* access: RO */
	u_int8_t memory_map_rev;
	/* access: RO */
	u_int16_t wavelength_tolerance;
	/* access: RO */
	u_int8_t length_om1;
	/* access: RO */
	u_int32_t memory_map_compliance;
	/* access: RO */
	u_int64_t date_code;
	/* access: RO */
	u_int32_t vendor_oui;
	/* access: RO */
	u_int8_t connector_type;
	/* access: RO */
	u_int8_t rx_output_valid;
	/* access: RO */
	u_int8_t cable_attenuation_53g;
	/* access: RO */
	u_int8_t tx_input_freq_sync;
	/* access: RO */
	u_int8_t event_logger_cap;
	/* access: RO */
	u_int8_t error_code;
	/* access: RO */
	u_int8_t cdr_vendor;
	/* access: RO */
	u_int8_t oe_fuse_rev;
	/* access: RO */
	u_int16_t max_fiber_length;
	/* access: RO */
	u_int8_t els_laser2_fault_state;
	/* access: RO */
	u_int8_t els_laser_fault_state;
	/* access: RO */
	u_int8_t els2_oper_state;
	/* access: RO */
	u_int8_t els_oper_state;
	/* access: RO */
	u_int8_t laser2_restriction;
	/* access: RO */
	u_int8_t laser_restriction;
	/* access: RO */
	u_int8_t laser2_status;
	/* access: RO */
	u_int8_t laser_status;
	/* access: RO */
	u_int8_t laser2_enabled;
	/* access: RO */
	u_int8_t laser_enabled;
	/* access: RO */
	u_int32_t module_production_test_revision_lsb;
	/* access: RO */
	u_int8_t module_hw_revision_minor;
	/* access: RO */
	u_int8_t module_hw_revision_major;
	/* access: RO */
	u_int8_t module_production_test_revision_msb;
};

struct reg_access_switch_pddr_operation_info_page_ext {
	/* access: RO */
	u_int8_t neg_mode_active;
	/* access: RO */
	u_int8_t proto_active;
	/* access: INDEX */
	u_int8_t resilink_fec_ind;
	/* access: RO */
	u_int8_t ib_speed_mask_override;
	/* access: RO */
	u_int8_t ib_phy_fsm_state;
	/* access: RO */
	u_int8_t eth_an_fsm_state;
	/* access: RO */
	u_int8_t phy_mngr_fsm_state;
	/* access: RO */
	union reg_access_switch_pddr_operation_info_page_phy_manager_link_enabled_auto_ext phy_manager_link_enabled;
	/* access: RO */
	union reg_access_switch_pddr_operation_info_page_core_to_phy_link_enabled_auto_ext core_to_phy_link_enabled;
	/* access: RO */
	union reg_access_switch_pddr_operation_info_page_cable_proto_cap_auto_ext cable_proto_cap;
	/* access: RO */
	union reg_access_switch_pddr_operation_info_page_link_active_auto_ext link_active;
	/* access: RO */
	u_int16_t loopback_mode;
	/* access: RO */
	u_int8_t pri_or_sec;
	/* access: RO */
	u_int16_t fec_mode_request;
	/* access: RO */
	u_int16_t fec_mode_active;
	/* access: RO */
	u_int8_t eth_100g_fec_support;
	/* access: RO */
	u_int8_t eth_25g_50g_fec_support;
	/* access: RO */
	u_int16_t profile_fec_in_use;
	/* access: RO */
	union reg_access_switch_pddr_operation_info_page_pd_link_enabled_auto_ext pd_link_enabled;
	/* access: RO */
	union reg_access_switch_pddr_operation_info_page_phy_hst_link_enabled_auto_ext phy_hst_link_enabled;
	/* access: RO */
	u_int32_t eth_an_link_enabled;
	/* access: RO */
	u_int8_t link_health;
	/* access: RO */
	u_int8_t attention_trigger;
	/* access: RO */
	u_int8_t attention_trigger_metric;
	/* access: RO */
	u_int8_t link_health_config_changed;
	/* access: RO */
	u_int8_t test_mode_fsm_state;
	/* access: RO */
	u_int8_t local_host_class;
	/* access: RO */
	u_int8_t remote_host_class;
	/* access: RO */
	u_int8_t channel_diff_loss;
};

struct reg_access_switch_pddr_phy_info_page_ext {
	/* access: RO */
	u_int8_t port_notifications;
	/* access: RO */
	u_int8_t negotiation_mask;
	/* access: RO */
	u_int8_t remote_device_type;
	/* access: RO */
	u_int8_t lp_ib_revision;
	/* access: RO */
	u_int8_t ib_revision;
	/* access: RO */
	u_int16_t num_of_negotiation_attempts;
	/* access: RO */
	u_int32_t phy_manager_disable_mask;
	/* access: RO */
	u_int8_t hw_link_phy_state;
	/* access: RO */
	u_int32_t pcs_phy_state;
	/* access: RO */
	u_int32_t lp_proto_enabled;
	/* access: RO */
	u_int16_t lp_fec_mode_request;
	/* access: RO */
	u_int16_t lp_fec_mode_support;
	/* access: RO */
	u_int32_t ib_last_link_down_reason;
	/* access: RO */
	u_int8_t eth_last_link_down_lane[4];
	/* access: RO */
	u_int32_t speed_deg_db;
	/* access: RO */
	u_int32_t degrade_grade_lane0;
	/* access: RO */
	u_int32_t degrade_grade_lane1;
	/* access: RO */
	u_int32_t degrade_grade_lane2;
	/* access: RO */
	u_int32_t degrade_grade_lane3;
	/* access: RO */
	u_int8_t num_of_presets_tested_lane7;
	/* access: RO */
	u_int8_t num_of_presets_tested_lane6;
	/* access: RO */
	u_int8_t num_of_presets_tested_lane5;
	/* access: RO */
	u_int8_t num_of_presets_tested_lane4;
	/* access: RO */
	u_int16_t kr_startup_debug_indications_5;
	/* access: RO */
	u_int16_t kr_startup_debug_indications_4;
	/* access: RO */
	u_int16_t kr_startup_debug_indications_7;
	/* access: RO */
	u_int16_t kr_startup_debug_indications_6;
	/* access: RO */
	u_int8_t num_of_presets_tested_lane3;
	/* access: RO */
	u_int8_t num_of_presets_tested_lane2;
	/* access: RO */
	u_int8_t num_of_presets_tested_lane1;
	/* access: RO */
	u_int8_t num_of_presets_tested_lane0;
	/* access: RO */
	u_int8_t kr_startup_fsm_lane[8];
	/* access: RO */
	u_int32_t eth_an_debug_indication;
	/* access: RO */
	u_int16_t ib_phy_fsm_state_trace;
	/* access: RO */
	u_int8_t rounds_waited_for_peer_to_end_test;
	/* access: RO */
	u_int8_t eth_an_watchdog_cnt;
	/* access: RO */
	u_int8_t fall_from_cfg_idle_cdr_cnt;
	/* access: RO */
	u_int8_t fall_from_cfg_idle_cnt;
	/* access: RO */
	u_int8_t cdr_not_locked_cnt;
	/* access: RO */
	u_int16_t kr_startup_debug_indications_1;
	/* access: RO */
	u_int16_t kr_startup_debug_indications_0;
	/* access: RO */
	u_int16_t kr_startup_debug_indications_3;
	/* access: RO */
	u_int16_t kr_startup_debug_indications_2;
	/* access: RO */
	u_int8_t tx_tuning_stages_lane[8];
	/* access: RO */
	u_int8_t plu_tx_pwrup;
	/* access: RO */
	u_int8_t plu_rx_pwrup;
	/* access: RO */
	u_int8_t plu_tx_polarity;
	/* access: RO */
	u_int8_t plu_rx_polarity;
	/* access: RO */
	u_int8_t irisc_status;
	/* access: RO */
	u_int8_t ib_cfg_delay_timeout;
	/* access: RO */
	u_int8_t sd_valid;
	/* access: RO */
	u_int8_t plu_tx_speed;
	/* access: RO */
	u_int8_t plu_rx_speed;
	/* access: RO */
	u_int8_t signal_detected;
	/* access: RO */
	u_int32_t stamping_reason;
	/* access: RO */
	u_int32_t kr_frame_lock_tuning_failure_events_count;
	/* access: RO */
	u_int32_t kr_full_tuning_failure_count;
	/* access: RO */
	u_int16_t pm_debug_indication;
	/* access: RO */
	u_int16_t ib_debug_indication;
	/* access: RO */
	u_int8_t pm_catastrophic_enum;
	/* access: RO */
	u_int8_t pm_cat_val;
	/* access: RO */
	u_int8_t an_catastrophic_enum;
	/* access: RO */
	u_int8_t an_cat_val;
	/* access: RO */
	u_int8_t hst_catastrophic_enum;
	/* access: RO */
	u_int8_t hst_cat_val;
	/* access: RO */
	u_int8_t pd_catastrophic_enum;
	/* access: RO */
	u_int8_t pd_cat_val;
	/* access: RO */
	u_int32_t pd_debug_indication;
	/* access: RO */
	u_int8_t pd_count;
	/* access: RO */
	u_int8_t fp_signal_detect_count;
	/* access: RO */
	u_int8_t hst_mismatch_reason;
	/* access: RO */
	u_int8_t psi_collision2;
	/* access: RO */
	u_int8_t psi_collision1;
	/* access: RO */
	u_int8_t nlpn_debug_ind_mask;
	/* access: RO */
	u_int32_t phy2mod_speed_req;
	/* access: RO */
	u_int8_t phy2mod_deactivate_lanes;
	/* access: RO */
	u_int8_t phy2mod_ack_lanes;
	/* access: RO */
	u_int8_t one_pll_mod;
	/* access: RO */
	u_int8_t no_dme_mod;
	/* access: RO */
	u_int8_t eeprom_prsnt;
	/* access: RO */
	u_int8_t rx_bypass_mux_plt0;
	/* access: RO */
	u_int8_t rx_bypass_mux_plt1;
	/* access: RO */
	u_int8_t tx_bypass_mux_plt0;
	/* access: RO */
	u_int8_t tx_bypass_mux_plt1;
	/* access: RO */
	u_int8_t reconciliation_mux_plt0;
	/* access: RO */
	u_int8_t reconciliation_mux_plt1;
	/* access: RO */
	u_int8_t macsec_en_plt0_s0;
	/* access: RO */
	u_int8_t macsec_en_plt0_s1;
	/* access: RO */
	u_int8_t macsec_en_plt1_s0;
	/* access: RO */
	u_int8_t macsec_en_plt1_s1;
	/* access: RO */
	u_int8_t cnt_rx_frame_received_ok_s0;
	/* access: RO */
	u_int8_t cnt_rx_frame_received_ok_s1;
	/* access: RO */
	u_int8_t port_xmit_pkts_inc_s0;
	/* access: RO */
	u_int8_t port_xmit_pkts_inc_s1;
	/* access: RO */
	u_int16_t plr_rtt_ndr_4x_kp4_threshold;
	/* access: RO */
	u_int16_t plr_rtt_hdr_threshold;
	/* access: RO */
	u_int16_t plr_rtt_ndr_2x_kp4_threshold;
	/* access: RO */
	u_int16_t plr_rtt_xdr_1x_kp4_threshold;
	/* access: RO */
	u_int16_t plr_rtt_ndr_2x_ell_threshold;
	/* access: RO */
	u_int16_t plr_rtt_ndr_4x_ell_threshold;
	/* access: RO */
	u_int16_t plr_rtt_xdr_1x_ell_threshold;
	/* access: RO */
	u_int16_t plr_rtt_xdr_2x_kp4_threshold;
	/* access: RO */
	u_int8_t nv_link_generation;
	/* access: RO */
	u_int16_t plr_rtt_xdr_2x_ell_threshold;
	/* access: RO */
	u_int8_t logic_tx_polarity;
	/* access: RO */
	u_int8_t mode_b_fsm_state_lane_0;
	/* access: RO */
	u_int8_t mode_b_fsm_state_lane_1;
	/* access: RO */
	u_int8_t apsu_oper;
	/* access: RO */
	u_int8_t hop_count_oper;
	/* access: RO */
	u_int8_t lt_peer_det_oper;
	/* access: RO */
	u_int8_t nlut_oper;
	/* access: RO */
	u_int8_t training_en_oper;
};

struct reg_access_switch_pddr_troubleshooting_page_ext {
	/* access: INDEX */
	u_int16_t group_opcode;
	/* access: RO */
	union reg_access_switch_pddr_troubleshooting_page_status_opcode_auto_ext status_opcode;
	/* access: RO */
	u_int32_t status_message[59];
};

struct reg_access_switch_ppcl_cause_configurations_ext {
	/* access: RW */
	u_int8_t clr_on_read_admin;
	/* access: RW */
	u_int8_t clr_on_link_rst_admin;
	/* access: RO */
	u_int8_t clr_on_read_oper;
	/* access: RO */
	u_int8_t clr_on_link_rst_oper;
};

struct reg_access_switch_ppcl_cause_list_for_nvlink_phy_gen6_ext {
	/* access: RO */
	u_int32_t nvlink_phy6_cause_list1;
	/* access: RO */
	u_int32_t nvlink_phy6_cause_list2;
};

struct reg_access_switch_prm_register_payload_ext {
	/* access: INDEX */
	u_int16_t register_id;
	/* access: OP */
	u_int8_t method;
	/* access: RO */
	u_int8_t status;
	/* access: RW */
	u_int32_t register_data[64];
};

union reg_access_switch_MRFV_data_auto_ext {
	/* access: RW */
	struct reg_access_switch_MRFV_CVB_ext MRFV_CVB_ext;
	/* access: RW */
	struct reg_access_switch_MRFV_PVS_MAIN_ext MRFV_PVS_MAIN_ext;
	/* access: RW */
	struct reg_access_switch_MRFV_PVS_TILE_ext MRFV_PVS_TILE_ext;
	/* access: RW */
	struct reg_access_switch_MRFV_RAW_AND_VALUE_ext MRFV_RAW_AND_VALUE_ext;
	/* access: RW */
	struct reg_access_switch_MRFV_ULT_ext MRFV_ULT_ext;
};

struct reg_access_switch_ef_mcce_entry_v1_ext {
	/* access: RO */
	u_int16_t cdb_error_code;
	/* access: RO */
	u_int8_t mcc_error_code;
	/* access: RO */
	u_int8_t module_id;
};

struct reg_access_switch_lane_2_module_mapping_ext {
	/* access: RW */
	u_int8_t module;
	/* access: RW */
	u_int8_t slot_index;
	/* access: RW */
	u_int8_t sub_module;
	/* access: RW */
	u_int8_t tx_lane;
	/* access: RW */
	u_int8_t rx_lane;
	/* access: RO */
	u_int8_t mode_b_map;
};

union reg_access_switch_mddq_data_auto_ext {
	/* access: RW */
	struct reg_access_switch_mddq_device_info_ext mddq_device_info_ext;
	/* access: RW */
	struct reg_access_switch_mddq_slot_info_ext mddq_slot_info_ext;
	/* access: RW */
	struct reg_access_switch_mddq_slot_name_ext mddq_slot_name_ext;
};

union reg_access_switch_mddt_reg_payload_auto_ext {
	/* access: RW */
	struct reg_access_switch_command_payload_ext command_payload_ext;
	/* access: RW */
	struct reg_access_switch_crspace_access_payload_ext crspace_access_payload_ext;
	/* access: RW */
	struct reg_access_switch_prm_register_payload_ext prm_register_payload_ext;
};

struct reg_access_switch_mgpir_hw_info_ext {
	/* access: RO */
	u_int8_t num_of_devices;
	/* access: RO */
	u_int8_t num_of_modules_per_system;
	/* access: RO */
	u_int8_t devices_per_flash;
	/* access: RO */
	u_int8_t device_type;
	/* access: INDEX */
	u_int8_t slot_index;
	/* access: RO */
	u_int8_t num_of_modules;
	/* access: RO */
	u_int8_t num_of_slots;
	/* access: RO */
	u_int8_t max_modules_per_slot;
	/* access: RO */
	u_int8_t num_of_resource_modules;
	/* access: RO */
	u_int8_t total_num_of_module_i2c_bus;
	/* access: RO */
	u_int8_t num_lanes_per_sub_module;
	/* access: RO */
	u_int8_t max_sub_modules_index;
	/* access: RO */
	u_int8_t num_of_modules_msb;
	/* access: RO */
	u_int8_t num_of_modules_per_system_msb;
	/* access: RO */
	u_int8_t max_modules_per_slot_msb;
	/* access: RO */
	u_int16_t els_count_local;
	/* access: RO */
	u_int16_t oe_count_local;
	/* access: RO */
	u_int16_t els_count_global;
	/* access: RO */
	u_int16_t oe_count_global;
	/* access: RO */
	u_int16_t tl_module_non_mission_count_local;
};

struct reg_access_switch_mgpir_hw_metadata_ext {
	/* access: RO */
	u_int16_t tl_module_mission_base_index_local;
	/* access: RO */
	u_int16_t tl_module_mission_base_index_global;
	/* access: RO */
	u_int16_t tl_module_non_mission_base_index_local;
	/* access: RO */
	u_int16_t tl_module_non_mission_base_index_global;
	/* access: RO */
	u_int16_t els_base_index_local;
	/* access: RO */
	u_int16_t els_base_index_global;
	/* access: RO */
	u_int16_t oe_base_index_local;
	/* access: RO */
	u_int16_t oe_base_index_global;
};

struct reg_access_switch_mmta_tec_power_ext {
	/* access: RO */
	u_int16_t cooling_level;
	/* access: INDEX */
	u_int8_t temp_unit;
	/* access: OP */
	u_int8_t mtpr;
	/* access: RW */
	u_int8_t mtpe;
	/* access: RO */
	u_int16_t tec_power;
	/* access: RO */
	u_int16_t max_tec_power;
	/* access: RW */
	u_int16_t tec_power_warning_low;
	/* access: RW */
	u_int16_t tec_power_warning_high;
	/* access: RW */
	u_int16_t tec_power_alarm_low;
	/* access: RW */
	u_int16_t tec_power_alarm_high;
	/* access: RO */
	u_int16_t set_point_temperature;
	/* access: RO */
	u_int16_t max_set_point_temperature;
	/* access: RW */
	u_int16_t set_point_temperature_warning_low;
	/* access: RW */
	u_int16_t set_point_temperature_warning_high;
	/* access: RW */
	u_int16_t set_point_temperature_alarm_low;
	/* access: RW */
	u_int16_t set_point_temperature_alarm_high;
	/* access: RO */
	u_int16_t min_cooling_level;
	/* access: RO */
	u_int16_t max_cooling_level;
};

struct reg_access_switch_mmta_temprature_ext {
	/* access: RO */
	u_int8_t ref_module_valid;
	/* access: INDEX */
	u_int8_t temp_unit;
	/* access: RW */
	u_int8_t twee;
	/* access: OP */
	u_int8_t twe;
	/* access: OP */
	u_int8_t mtr;
	/* access: RW */
	u_int8_t mte;
	/* access: RO */
	u_int16_t temperature;
	/* access: RO */
	u_int16_t max_temperature;
	/* access: RW */
	u_int16_t temperature_warning_low;
	/* access: RW */
	u_int16_t temperature_warning_high;
	/* access: RW */
	u_int16_t temperature_alarm_low;
	/* access: RW */
	u_int16_t temperature_alarm_high;
	/* access: RO */
	u_int16_t ref_module;
};

union reg_access_switch_pddr_reg_page_data_auto_ext {
	/* access: RW */
	struct reg_access_switch_module_latched_flag_info_ext module_latched_flag_info_ext;
	/* access: RW */
	struct reg_access_switch_pddr_apsu_info_page_ext pddr_apsu_info_page_ext;
	/* access: RW */
	struct reg_access_switch_pddr_cpo_module_page_ext pddr_cpo_module_page_ext;
	/* access: RW */
	struct reg_access_switch_pddr_fec_measure_ltx_nvl5_ext pddr_fec_measure_ltx_nvl5_ext;
	/* access: RW */
	struct reg_access_switch_pddr_link_down_info_page_ext pddr_link_down_info_page_ext;
	/* access: RW */
	struct reg_access_switch_pddr_link_health_fec_measure_mode_a_page_ext pddr_link_health_fec_measure_mode_a_page_ext;
	/* access: RW */
	struct reg_access_switch_pddr_link_health_page_ext pddr_link_health_page_ext;
	/* access: RW */
	struct reg_access_switch_pddr_link_partner_info_ext pddr_link_partner_info_ext;
	/* access: RW */
	struct reg_access_switch_pddr_link_up_info_page_ext pddr_link_up_info_page_ext;
	/* access: RW */
	struct reg_access_switch_pddr_module_info_ext pddr_module_info_ext;
	/* access: RW */
	struct reg_access_switch_pddr_operation_info_page_ext pddr_operation_info_page_ext;
	/* access: RW */
	struct reg_access_switch_pddr_phy_info_page_ext pddr_phy_info_page_ext;
	/* access: RW */
	struct reg_access_switch_pddr_troubleshooting_page_ext pddr_troubleshooting_page_ext;
};

union reg_access_switch_ppcl_reg_page_data_auto_ext {
	/* access: RW */
	struct reg_access_switch_ppcl_cause_configurations_ext ppcl_cause_configurations_ext;
	/* access: RW */
	struct reg_access_switch_ppcl_cause_list_for_nvlink_phy_gen6_ext ppcl_cause_list_for_nvlink_phy_gen6_ext;
};

struct reg_access_switch_MMAM_ext {
	/* access: INDEX */
	u_int8_t module;
	/* access: INDEX */
	u_int8_t module_msb;
	/* access: RO */
	u_int8_t ga;
	/* access: RO */
	u_int8_t local_module;
	/* access: RO */
	u_int8_t local_module_msb;
	/* access: RO */
	u_int8_t module_type;
};

struct reg_access_switch_MRFV_ext {
	/* access: INDEX */
	u_int8_t fuse_id;
	/* access: INDEX */
	u_int8_t instance_id;
	/* access: RO */
	u_int8_t fm;
	/* access: RO */
	u_int8_t fm2;
	/* access: RO */
	u_int8_t fm_sel;
	/* access: INDEX */
	u_int8_t module_index_valid;
	/* access: RO */
	u_int8_t v;
	/* access: INDEX */
	u_int8_t module_index;
	/* access: INDEX */
	u_int8_t module_index_msb;
	/* access: RO */
	union reg_access_switch_MRFV_data_auto_ext data;
};

struct reg_access_switch_PPCR_ext {
	/* access: INDEX */
	u_int8_t lp_msb;
	/* access: INDEX */
	u_int8_t local_port;
	/* access: RO */
	u_int8_t asymmetry_enable;
	/* access: RO */
	u_int8_t asymmetry_enable_supported;
	/* access: RW */
	u_int8_t aggregated_port;
	/* access: RW */
	u_int8_t plane;
	/* access: RW */
	u_int8_t split;
	/* access: RW */
	u_int8_t num_of_planes;
	/* access: RW */
	u_int8_t p_type;
};

struct reg_access_switch_icam_reg_ext {
	/* access: INDEX */
	u_int8_t access_reg_group;
	/* access: RO */
	u_int32_t infr_access_reg_cap_mask[4];
};

struct reg_access_switch_icsr_ext {
	/* access: INDEX */
	u_int32_t base_address;
	/* access: OP */
	u_int16_t num_reads;
	/* access: RO */
	u_int32_t data[256];
};

struct reg_access_switch_mcce_reg_ext {
	/* access: RO */
	u_int8_t error_count;
	/* access: OP */
	u_int8_t opcode;
	/* access: RO */
	struct reg_access_switch_ef_mcce_entry_v1_ext entries[15];
};

struct reg_access_switch_mddq_ext {
	/* access: INDEX */
	u_int8_t slot_index;
	/* access: INDEX */
	u_int8_t query_type;
	/* access: RW */
	u_int8_t sie;
	/* access: INDEX */
	u_int8_t request_message_sequence;
	/* access: RO */
	u_int8_t response_message_sequence;
	/* access: INDEX */
	u_int8_t query_index;
	/* access: RO */
	u_int8_t data_valid;
	/* access: RO */
	union reg_access_switch_mddq_data_auto_ext data;
};

struct reg_access_switch_mddt_reg_ext {
	/* access: INDEX */
	u_int8_t device_index;
	/* access: INDEX */
	u_int8_t slot_index;
	/* access: OP */
	u_int8_t type;
	/* access: OP */
	u_int8_t write_size;
	/* access: OP */
	u_int8_t read_size;
	/* access: RW */
	union reg_access_switch_mddt_reg_payload_auto_ext payload;
};

struct reg_access_switch_mdsr_reg_ext {
	/* access: RO */
	u_int8_t status;
	/* access: RO */
	u_int8_t additional_info;
	/* access: INDEX */
	u_int8_t type_of_token;
	/* access: WO */
	u_int8_t revoke_version;
	/* access: WO */
	u_int8_t end;
	/* access: RO */
	u_int32_t time_left;
	/* access: RO */
	u_int32_t token_config;
};

struct reg_access_switch_mfcdr_reg_ext {
	/* access: INDEX */
	u_int8_t module;
	/* access: INDEX */
	u_int8_t lp_msb;
	/* access: INDEX */
	u_int8_t local_port;
	/* access: INDEX */
	u_int8_t query_type;
	/* access: RO */
	u_int8_t status;
};

struct reg_access_switch_mfkv_reg_ext {
	/* access: RW */
	u_int8_t efuses_prog_en;
	/* access: RO */
	u_int8_t fw_key_ver_stat;
	/* access: RW */
	u_int8_t revoke_efuse_prog;
	/* access: RO */
	u_int8_t pending_efuse_prog;
	/* access: RO */
	u_int8_t fuse_failure;
	/* access: INDEX */
	u_int8_t index;
	/* access: RO */
	u_int8_t efuses_key_ver;
	/* access: RO */
	u_int8_t img_key_ver;
};

struct reg_access_switch_mfmc_reg_ext {
	/* access: INDEX */
	u_int8_t fs;
	/* access: RW */
	u_int8_t wrp_block_count;
	/* access: RW */
	u_int8_t block_size;
	/* access: RO */
	u_int8_t hw_wp_gpio;
	/* access: RW */
	u_int8_t wrp_en;
	/* access: RO */
	u_int8_t sub_sector_protect_size;
	/* access: RO */
	u_int8_t sector_protect_size;
	/* access: RW */
	u_int8_t quad_en;
	/* access: RW */
	u_int8_t dummy_clock_cycles;
};

struct reg_access_switch_mgpir_ext {
	/* access: RW */
	struct reg_access_switch_mgpir_hw_info_ext hw_info;
	/* access: RW */
	struct reg_access_switch_mgpir_hw_metadata_ext hw_metadata;
};

struct reg_access_switch_mkdc_reg_ext {
	/* access: RO */
	u_int8_t error_code;
	/* access: INDEX */
	u_int16_t session_id;
	/* access: INDEX */
	u_int32_t current_keep_alive_counter;
	/* access: RO */
	u_int32_t next_keep_alive_counter;
};

struct reg_access_switch_mmctp_reg_ext {
	/* access: RW */
	u_int8_t op;
	/* access: RW */
	u_int8_t lock;
	/* access: RW */
	u_int8_t last;
	/* access: RO */
	u_int8_t snd_ready;
	/* access: RO */
	u_int8_t rcv_ready;
	/* access: RW */
	u_int8_t mctp_port_id;
	/* access: RW */
	u_int16_t byte_count;
	/* access: RW */
	u_int8_t mmctp_version;
	/* access: RW */
	u_int32_t session_handle;
	/* access: RW */
	u_int8_t msg_tag;
	/* access: RW */
	u_int8_t tag_owner;
	/* access: RW */
	u_int8_t pkt_seq_num;
	/* access: RW */
	u_int8_t eom;
	/* access: RW */
	u_int8_t som;
	/* access: RW */
	u_int8_t src_endpoint_id;
	/* access: RW */
	u_int8_t dest_endpoint_id;
	/* access: RW */
	u_int8_t header_version;
	/* access: RW */
	u_int8_t rsvd;
	/* access: RW */
	u_int8_t pldm_command_code;
	/* access: RW */
	u_int8_t pldm_type;
	/* access: RW */
	u_int8_t pldm_hdr_ver;
	/* access: RW */
	u_int8_t instance_id;
	/* access: RW */
	u_int8_t d;
	/* access: RW */
	u_int8_t rq;
	/* access: RW */
	u_int8_t message_type;
	/* access: RW */
	u_int8_t ic;
	/* access: RW */
	u_int32_t pldm_message_payload;
	/* access: RW */
	u_int8_t pldm_completion_code;
	/* access: RW */
	u_int32_t pldm_message_payload_cont[198];
};

struct reg_access_switch_mmta_reg_ext {
	/* access: INDEX */
	u_int8_t module;
	/* access: INDEX */
	u_int8_t module_msb;
	/* access: RO */
	u_int8_t supported_measurements;
	/* access: RO */
	u_int32_t module_name_hi;
	/* access: RO */
	u_int32_t module_name_lo;
	/* access: RW */
	struct reg_access_switch_mmta_temprature_ext module_temperature;
	/* access: RW */
	struct reg_access_switch_mmta_tec_power_ext module_tec_power;
	/* access: RW */
	struct reg_access_switch_mmta_temprature_ext module_second_temperature;
};

struct reg_access_switch_mord_v2_ext {
	/* access: INDEX */
	u_int16_t segment_type;
	/* access: INDEX */
	u_int8_t seq_num;
	/* access: WO */
	u_int8_t vhca_id_valid;
	/* access: OP */
	u_int8_t inline_dump;
	/* access: RO */
	u_int8_t more_dump;
	/* access: WO */
	u_int16_t vhca_id;
	/* access: OP */
	u_int16_t data_size;
	/* access: INDEX */
	u_int32_t index1;
	/* access: INDEX */
	u_int32_t index2;
	/* access: INDEX */
	u_int16_t num_of_obj2;
	/* access: INDEX */
	u_int16_t num_of_obj1;
	/* access: INDEX */
	u_int64_t device_opaque;
	/* access: WO */
	u_int32_t mkey;
	/* access: RO */
	u_int32_t size;
	/* access: WO */
	u_int64_t address;
	/* access: RO */
	u_int32_t *inline_data;
};

struct reg_access_switch_mpein_reg_ext {
	/* access: INDEX */
	u_int8_t node;
	/* access: INDEX */
	u_int8_t pcie_index;
	/* access: INDEX */
	u_int8_t depth;
	/* access: INDEX */
	u_int8_t DPNv;
	/* access: RO */
	u_int16_t link_speed_enabled;
	/* access: RO */
	u_int8_t link_width_enabled;
	/* access: RO */
	u_int16_t link_speed_active;
	/* access: RO */
	u_int8_t link_width_active;
	/* access: RO */
	u_int8_t lane0_physical_position;
	/* access: RO */
	u_int16_t num_of_vfs;
	/* access: RO */
	u_int16_t num_of_pfs;
	/* access: RO */
	u_int16_t bdf0;
	/* access: RO */
	u_int8_t lane_reversal;
	/* access: RO */
	u_int8_t cmn_clk_mode;
	/* access: RO */
	u_int8_t port_type;
	/* access: RO */
	u_int8_t pwr_status;
	/* access: RO */
	u_int8_t max_payload_size;
	/* access: RO */
	u_int8_t max_read_request_size;
	/* access: RO */
	u_int16_t pci_power;
	/* access: RO */
	u_int16_t link_peer_max_speed;
	/* access: RO */
	u_int8_t flit_sup;
	/* access: RO */
	u_int8_t precode_sup;
	/* access: RO */
	u_int8_t flit_active;
	/* access: RO */
	u_int8_t precode_active;
	/* access: RO */
	u_int16_t device_status;
};

struct reg_access_switch_mpir_ext {
	/* access: RO */
	u_int8_t host_buses;
	/* access: INDEX */
	u_int8_t node;
	/* access: INDEX */
	u_int8_t pcie_index;
	/* access: INDEX */
	u_int8_t depth;
	/* access: INDEX */
	u_int8_t DPNv;
	/* access: RO */
	u_int8_t sdm;
	/* access: RO */
	u_int8_t subordinate_bus;
	/* access: RO */
	u_int8_t secondary_bus;
	/* access: RO */
	u_int8_t segment_base;
	/* access: RO */
	u_int8_t segment_valid;
	/* access: RO */
	u_int8_t segment_cap;
	/* access: RO */
	u_int8_t device;
	/* access: RO */
	u_int8_t lp_msb;
	/* access: RO */
	u_int8_t bus;
	/* access: RO */
	u_int8_t local_port;
	/* access: RO */
	u_int16_t slot_number;
	/* access: RO */
	u_int8_t num_con_devices;
	/* access: RO */
	u_int8_t host_index;
	/* access: RO */
	u_int8_t slot_cap;
};

struct reg_access_switch_mrsr_ext {
	/* access: RW */
	u_int8_t command;
};

struct reg_access_switch_msgi_ext {
	/* access: RO */
	u_int32_t serial_number[6];
	/* access: RO */
	u_int32_t part_number[5];
	/* access: RO */
	u_int32_t revision;
	/* access: RO */
	u_int32_t product_name[16];
};

struct reg_access_switch_mspmer_ext {
	/* access: INDEX */
	u_int8_t device_index;
	/* access: RO */
	u_int8_t status;
	/* access: OP */
	u_int8_t clr;
	/* access: RO */
	u_int8_t prev_en;
	/* access: RO */
	u_int32_t supported_physical_monitor;
	/* access: RO */
	u_int8_t fmon_ctr;
	/* access: RO */
	u_int8_t vmon_ctr;
	/* access: RO */
	u_int8_t scpm_ctr;
	/* access: RO */
	u_int8_t general_err;
};

struct reg_access_switch_mtcq_reg_ext {
	/* access: INDEX */
	u_int16_t device_index;
	/* access: RO */
	u_int8_t status;
	/* access: INDEX */
	u_int8_t token_opcode;
	/* access: RO */
	u_int32_t keypair_uuid[4];
	/* access: RO */
	u_int64_t base_mac;
	/* access: RO */
	u_int32_t psid[4];
	/* access: RO */
	u_int8_t fw_version_39_32;
	/* access: RO */
	u_int32_t fw_version_31_0;
	/* access: RO */
	u_int32_t source_address[4];
	/* access: RO */
	u_int16_t session_id;
	/* access: RO */
	u_int8_t challenge_version;
	/* access: RO */
	u_int32_t challenge[8];
	/* access: RO */
	u_int64_t token_ratchet;
};

struct reg_access_switch_mtecr_ext {
	/* access: RO */
	u_int16_t sensor_count;
	/* access: RO */
	u_int16_t last_sensor;
	/* access: RO */
	u_int8_t internal_sensor_count;
	/* access: INDEX */
	u_int8_t slot_index;
	/* access: RO */
	u_int32_t sensor_map[22];
};

struct reg_access_switch_mtsh_reg_ext {
	/* access: RO */
	u_int16_t time_measure_unit;
	/* access: INDEX */
	u_int16_t sensor_index;
	/* access: RO */
	u_int8_t time_unit;
	/* access: RO */
	u_int32_t thermal_state[8];
};

struct reg_access_switch_mtzcr_reg_ext {
	/* access: INDEX */
	u_int8_t zone_index;
	/* access: RO */
	u_int8_t max_zone_index;
	/* access: RO */
	u_int16_t zone_base_sensor_id;
	/* access: RO */
	u_int16_t total_zones_sensor_count;
	/* access: RO */
	u_int16_t zone_sensor_count;
};

struct reg_access_switch_pddr_reg_ext {
	/* access: INDEX */
	u_int8_t port_type;
	/* access: INDEX */
	u_int8_t plane_ind;
	/* access: INDEX */
	u_int8_t lp_msb;
	/* access: INDEX */
	u_int8_t pnat;
	/* access: INDEX */
	u_int8_t local_port;
	/* access: INDEX */
	u_int8_t module_ind_type;
	/* access: INDEX */
	u_int8_t page_select;
	/* access: OP */
	u_int8_t module_info_ext;
	/* access: RO */
	union reg_access_switch_pddr_reg_page_data_auto_ext page_data;
};

struct reg_access_switch_pguid_reg_ext {
	/* access: INDEX */
	u_int8_t lp_msb;
	/* access: INDEX */
	u_int8_t pnat;
	/* access: INDEX */
	u_int8_t local_port;
	/* access: RO */
	u_int32_t sys_guid[4];
	/* access: RO */
	u_int32_t node_guid[4];
	/* access: RO */
	u_int32_t port_guid[4];
	/* access: RO */
	u_int32_t allocated_guid[4];
};

struct reg_access_switch_plib_reg_ext {
	/* access: RW */
	u_int16_t ib_port;
	/* access: INDEX */
	u_int8_t lp_msb;
	/* access: INDEX */
	u_int8_t local_port;
	/* access: RW */
	u_int8_t split_num;
};

struct reg_access_switch_pllp_reg_ext {
	/* access: RO */
	u_int16_t label_port;
	/* access: INDEX */
	u_int8_t lp_msb;
	/* access: INDEX */
	u_int8_t local_port;
	/* access: RO */
	u_int8_t split_info;
	/* access: RO */
	u_int8_t split_num;
	/* access: RO */
	u_int8_t ipil_num;
	/* access: RO */
	u_int8_t split_stat;
	/* access: RO */
	u_int8_t ipil_stat;
	/* access: RO */
	u_int8_t slot_num;
	/* access: RO */
	u_int8_t els_index;
	/* access: RO */
	u_int8_t els_index_msb;
	/* access: RO */
	u_int8_t conn_type;
	/* access: RO */
	u_int8_t cartridge_id_valid;
	/* access: RO */
	u_int8_t cartridge_id;
	/* access: RO */
	u_int8_t rmt_id;
	/* access: RO */
	u_int8_t is_fnm;
	/* access: RO */
	u_int8_t maf;
	/* access: RO */
	u_int8_t module_valid;
	/* access: RO */
	u_int8_t els_valid;
	/* access: RO */
	u_int8_t module_msb;
	/* access: RO */
	u_int8_t protocol;
	/* access: RO */
	u_int8_t sub_module;
	/* access: RO */
	u_int8_t module;
	/* access: RO */
	u_int16_t resource_label_port;
	/* access: RO */
	u_int16_t oe_identifier;
};

struct reg_access_switch_pmaos_reg_ext {
	/* access: RO */
	u_int8_t oper_status;
	/* access: RO */
	u_int8_t serbi_failure;
	/* access: RW */
	u_int8_t admin_status;
	/* access: INDEX */
	u_int8_t module;
	/* access: INDEX */
	u_int8_t slot_index;
	/* access: OP */
	u_int8_t rst;
	/* access: RW */
	u_int8_t e;
	/* access: RO */
	u_int8_t ref_module_valid;
	/* access: RO */
	u_int8_t error_type;
	/* access: RO */
	u_int8_t error_type_msb;
	/* access: RO */
	u_int8_t operational_notification;
	/* access: INDEX */
	u_int8_t module_msb;
	/* access: RO */
	u_int8_t rev_incompatible;
	/* access: RO */
	u_int8_t secondary;
	/* access: WO */
	u_int8_t ee;
	/* access: WO */
	u_int8_t ase;
	/* access: RO */
	u_int16_t ref_module;
};

struct reg_access_switch_pmdr_reg_ext {
	/* access: INDEX */
	u_int8_t lp_msb;
	/* access: INDEX */
	u_int8_t plane_ind;
	/* access: RO */
	u_int8_t width_valid;
	/* access: RO */
	u_int8_t mcm_tile_valid;
	/* access: RO */
	u_int8_t gb_valid;
	/* access: INDEX */
	u_int8_t pnat;
	/* access: INDEX */
	u_int8_t local_port;
	/* access: RO */
	u_int8_t version;
	/* access: RO */
	u_int8_t status;
	/* access: RO */
	u_int8_t pport_msb;
	/* access: RO */
	u_int8_t cluster;
	/* access: RO */
	u_int8_t module;
	/* access: RO */
	u_int8_t pport;
	/* access: RO */
	u_int8_t ib_port;
	/* access: RO */
	u_int8_t module_lane_mask;
	/* access: RO */
	u_int8_t swid;
	/* access: RO */
	u_int8_t split;
	/* access: RO */
	u_int8_t gb_dp_num;
	/* access: RO */
	u_int8_t lp_query_msb;
	/* access: RO */
	u_int8_t lbp_query_msb;
	/* access: RO */
	u_int8_t tile_pport_msb;
	/* access: RO */
	u_int8_t port_width;
	/* access: RO */
	u_int8_t local_port_query;
	/* access: RO */
	u_int8_t label_port_query;
	/* access: RO */
	u_int8_t gearbox_die_num;
	/* access: RO */
	u_int8_t tile_pport;
	/* access: RO */
	u_int8_t pll_cnt_rx;
	/* access: RO */
	u_int8_t mcm_tile_num;
	/* access: RO */
	u_int8_t tile_cluster;
	/* access: RO */
	u_int8_t slot_index;
	/* access: RO */
	u_int8_t lane0_physical_rx;
	/* access: RO */
	u_int8_t lane1_physical_rx;
	/* access: RO */
	u_int8_t lane2_physical_rx;
	/* access: RO */
	u_int8_t lane3_physical_rx;
	/* access: RO */
	u_int8_t lane4_physical_rx;
	/* access: RO */
	u_int8_t lane5_physical_rx;
	/* access: RO */
	u_int8_t lane6_physical_rx;
	/* access: RO */
	u_int8_t lane7_physical_rx;
	/* access: RO */
	u_int8_t pll_cnt_tx;
	/* access: RO */
	u_int8_t vl_num;
	/* access: RO */
	u_int8_t lane0_physical_tx;
	/* access: RO */
	u_int8_t lane1_physical_tx;
	/* access: RO */
	u_int8_t lane2_physical_tx;
	/* access: RO */
	u_int8_t lane3_physical_tx;
	/* access: RO */
	u_int8_t lane4_physical_tx;
	/* access: RO */
	u_int8_t lane5_physical_tx;
	/* access: RO */
	u_int8_t lane6_physical_tx;
	/* access: RO */
	u_int8_t lane7_physical_tx;
	/* access: RO */
	u_int8_t pll_index;
	/* access: RO */
	u_int8_t VL0_lane_map;
	/* access: RO */
	u_int8_t VL1_lane_map;
	/* access: RO */
	u_int8_t VL2_lane_map;
	/* access: RO */
	u_int8_t VL3_lane_map;
	/* access: RO */
	u_int8_t VL4_lane_map;
	/* access: RO */
	u_int8_t VL5_lane_map;
	/* access: RO */
	u_int8_t VL6_lane_map;
	/* access: RO */
	u_int8_t VL7_lane_map;
	/* access: RO */
	u_int8_t VL8_lane_map;
	/* access: RO */
	u_int8_t VL9_lane_map;
	/* access: RO */
	u_int8_t VL10_lane_map;
	/* access: RO */
	u_int8_t VL11_lane_map;
	/* access: RO */
	u_int8_t VL12_lane_map;
	/* access: RO */
	u_int8_t VL13_lane_map;
	/* access: RO */
	u_int8_t VL14_lane_map;
	/* access: RO */
	u_int8_t VL15_lane_map;
	/* access: RO */
	u_int8_t VL16_lane_map;
	/* access: RO */
	u_int8_t VL17_lane_map;
	/* access: RO */
	u_int8_t VL18_lane_map;
	/* access: RO */
	u_int8_t VL19_lane_map;
	/* access: RO */
	u_int8_t VL20_lane_map;
	/* access: RO */
	u_int8_t VL21_lane_map;
	/* access: RO */
	u_int8_t VL22_lane_map;
	/* access: RO */
	u_int8_t VL23_lane_map;
	/* access: RO */
	u_int8_t VL24_lane_map;
	/* access: RO */
	u_int8_t VL25_lane_map;
	/* access: RO */
	u_int8_t VL26_lane_map;
	/* access: RO */
	u_int8_t VL27_lane_map;
	/* access: RO */
	u_int8_t VL28_lane_map;
	/* access: RO */
	u_int8_t VL29_lane_map;
	/* access: RO */
	u_int8_t VL30_lane_map;
	/* access: RO */
	u_int8_t VL31_lane_map;
	/* access: RO */
	u_int8_t lp_query_msb_ext;
	/* access: RO */
	u_int8_t pport_msb_ext;
	/* access: RO */
	u_int8_t fiber_connector_index;
	/* access: RO */
	u_int8_t sub_module;
	/* access: RO */
	u_int8_t oe_lane7_to_els_logical_laser;
	/* access: RO */
	u_int8_t oe_lane6_to_els_logical_laser;
	/* access: RO */
	u_int8_t oe_lane5_to_els_logical_laser;
	/* access: RO */
	u_int8_t oe_lane4_to_els_logical_laser;
	/* access: RO */
	u_int8_t oe_lane3_to_els_logical_laser;
	/* access: RO */
	u_int8_t oe_lane2_to_els_logical_laser;
	/* access: RO */
	u_int8_t oe_lane1_to_els_logical_laser;
	/* access: RO */
	u_int8_t oe_lane0_to_els_logical_laser;
	/* access: RO */
	u_int8_t els_module_index;
	/* access: RO */
	u_int8_t cpo_module_indication;
	/* access: RO */
	u_int8_t els_index;
	/* access: RO */
	u_int8_t active_module_lane_mask;
	/* access: RO */
	u_int8_t oe_mcu_index;
	/* access: RO */
	u_int8_t cpo_indication;
};

struct reg_access_switch_pmlp_reg_ext {
	/* access: RW */
	u_int8_t width;
	/* access: INDEX */
	u_int8_t plane_ind;
	/* access: INDEX */
	u_int8_t lp_msb;
	/* access: INDEX */
	u_int8_t local_port;
	/* access: OP */
	u_int8_t m_lane_m;
	/* access: RW */
	u_int8_t rxtx;
	/* access: RW */
	struct reg_access_switch_lane_2_module_mapping_ext lane_module_mapping[8];
};

struct reg_access_switch_ppcl_reg_ext {
	/* access: RO */
	u_int8_t generation;
	/* access: INDEX */
	u_int8_t port_type;
	/* access: INDEX */
	u_int8_t lp_msb;
	/* access: INDEX */
	u_int8_t pnat;
	/* access: INDEX */
	u_int8_t local_port;
	/* access: INDEX */
	u_int8_t page_select;
	/* access: INDEX */
	u_int8_t link_down_snapshot_sel;
	/* access: RW */
	union reg_access_switch_ppcl_reg_page_data_auto_ext page_data;
};

union reg_access_switch_reg_access_switch_Nodes {
	/* access: RW */
	struct reg_access_switch_MMAM_ext MMAM_ext;
	/* access: RW */
	struct reg_access_switch_MRFV_ext MRFV_ext;
	/* access: RW */
	struct reg_access_switch_PPCR_ext PPCR_ext;
	/* access: RW */
	struct reg_access_switch_icam_reg_ext icam_reg_ext;
	/* access: RW */
	struct reg_access_switch_icsr_ext icsr_ext;
	/* access: RW */
	struct reg_access_switch_mcce_reg_ext mcce_reg_ext;
	/* access: RW */
	struct reg_access_switch_mddq_ext mddq_ext;
	/* access: RW */
	struct reg_access_switch_mddt_reg_ext mddt_reg_ext;
	/* access: RW */
	struct reg_access_switch_mdsr_reg_ext mdsr_reg_ext;
	/* access: RW */
	struct reg_access_switch_mfcdr_reg_ext mfcdr_reg_ext;
	/* access: RW */
	struct reg_access_switch_mfkv_reg_ext mfkv_reg_ext;
	/* access: RW */
	struct reg_access_switch_mfmc_reg_ext mfmc_reg_ext;
	/* access: RW */
	struct reg_access_switch_mgpir_ext mgpir_ext;
	/* access: RW */
	struct reg_access_switch_mkdc_reg_ext mkdc_reg_ext;
	/* access: RW */
	struct reg_access_switch_mmctp_reg_ext mmctp_reg_ext;
	/* access: RW */
	struct reg_access_switch_mmta_reg_ext mmta_reg_ext;
	/* access: RW */
	struct reg_access_switch_mord_v2_ext mord_v2_ext;
	/* access: RW */
	struct reg_access_switch_mpein_reg_ext mpein_reg_ext;
	/* access: RW */
	struct reg_access_switch_mpir_ext mpir_ext;
	/* access: RW */
	struct reg_access_switch_mrsr_ext mrsr_ext;
	/* access: RW */
	struct reg_access_switch_msgi_ext msgi_ext;
	/* access: RW */
	struct reg_access_switch_mspmer_ext mspmer_ext;
	/* access: RW */
	struct reg_access_switch_mtcq_reg_ext mtcq_reg_ext;
	/* access: RW */
	struct reg_access_switch_mtecr_ext mtecr_ext;
	/* access: RW */
	struct reg_access_switch_mtsh_reg_ext mtsh_reg_ext;
	/* access: RW */
	struct reg_access_switch_mtzcr_reg_ext mtzcr_reg_ext;
	/* access: RW */
	struct reg_access_switch_pddr_reg_ext pddr_reg_ext;
	/* access: RW */
	struct reg_access_switch_pguid_reg_ext pguid_reg_ext;
	/* access: RW */
	struct reg_access_switch_plib_reg_ext plib_reg_ext;
	/* access: RW */
	struct reg_access_switch_pllp_reg_ext pllp_reg_ext;
	/* access: RW */
	struct reg_access_switch_pmaos_reg_ext pmaos_reg_ext;
	/* access: RW */
	struct reg_access_switch_pmdr_reg_ext pmdr_reg_ext;
	/* access: RW */
	struct reg_access_switch_pmlp_reg_ext pmlp_reg_ext;
	/* access: RW */
	struct reg_access_switch_ppcl_reg_ext ppcl_reg_ext;
};


/*================= PACK/UNPACK/PRINT FUNCTIONS ======================*/
/* ef_lt_x_feq_ber_entry_v1_ext */
void reg_access_switch_ef_lt_x_feq_ber_entry_v1_ext_pack(const struct reg_access_switch_ef_lt_x_feq_ber_entry_v1_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_ef_lt_x_feq_ber_entry_v1_ext_unpack(struct reg_access_switch_ef_lt_x_feq_ber_entry_v1_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_ef_lt_x_feq_ber_entry_v1_ext_print(const struct reg_access_switch_ef_lt_x_feq_ber_entry_v1_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_ef_lt_x_feq_ber_entry_v1_ext_size(void);
#define REG_ACCESS_SWITCH_EF_LT_X_FEQ_BER_ENTRY_V1_EXT_SIZE    (0xc)
void reg_access_switch_ef_lt_x_feq_ber_entry_v1_ext_dump(const struct reg_access_switch_ef_lt_x_feq_ber_entry_v1_ext *ptr_struct, FILE *fd);
/* hst_link_eth_enabled_ext */
void reg_access_switch_hst_link_eth_enabled_ext_pack(const struct reg_access_switch_hst_link_eth_enabled_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_hst_link_eth_enabled_ext_unpack(struct reg_access_switch_hst_link_eth_enabled_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_hst_link_eth_enabled_ext_print(const struct reg_access_switch_hst_link_eth_enabled_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_hst_link_eth_enabled_ext_size(void);
#define REG_ACCESS_SWITCH_HST_LINK_ETH_ENABLED_EXT_SIZE    (0x4)
void reg_access_switch_hst_link_eth_enabled_ext_dump(const struct reg_access_switch_hst_link_eth_enabled_ext *ptr_struct, FILE *fd);
/* hst_link_ib_enabled_ext */
void reg_access_switch_hst_link_ib_enabled_ext_pack(const struct reg_access_switch_hst_link_ib_enabled_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_hst_link_ib_enabled_ext_unpack(struct reg_access_switch_hst_link_ib_enabled_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_hst_link_ib_enabled_ext_print(const struct reg_access_switch_hst_link_ib_enabled_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_hst_link_ib_enabled_ext_size(void);
#define REG_ACCESS_SWITCH_HST_LINK_IB_ENABLED_EXT_SIZE    (0x4)
void reg_access_switch_hst_link_ib_enabled_ext_dump(const struct reg_access_switch_hst_link_ib_enabled_ext *ptr_struct, FILE *fd);
/* hst_link_nvlink_enabled_ext */
void reg_access_switch_hst_link_nvlink_enabled_ext_pack(const struct reg_access_switch_hst_link_nvlink_enabled_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_hst_link_nvlink_enabled_ext_unpack(struct reg_access_switch_hst_link_nvlink_enabled_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_hst_link_nvlink_enabled_ext_print(const struct reg_access_switch_hst_link_nvlink_enabled_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_hst_link_nvlink_enabled_ext_size(void);
#define REG_ACCESS_SWITCH_HST_LINK_NVLINK_ENABLED_EXT_SIZE    (0x4)
void reg_access_switch_hst_link_nvlink_enabled_ext_dump(const struct reg_access_switch_hst_link_nvlink_enabled_ext *ptr_struct, FILE *fd);
/* pd_link_eth_enabled_ext */
void reg_access_switch_pd_link_eth_enabled_ext_pack(const struct reg_access_switch_pd_link_eth_enabled_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pd_link_eth_enabled_ext_unpack(struct reg_access_switch_pd_link_eth_enabled_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pd_link_eth_enabled_ext_print(const struct reg_access_switch_pd_link_eth_enabled_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pd_link_eth_enabled_ext_size(void);
#define REG_ACCESS_SWITCH_PD_LINK_ETH_ENABLED_EXT_SIZE    (0x4)
void reg_access_switch_pd_link_eth_enabled_ext_dump(const struct reg_access_switch_pd_link_eth_enabled_ext *ptr_struct, FILE *fd);
/* pd_link_ib_enabled_ext */
void reg_access_switch_pd_link_ib_enabled_ext_pack(const struct reg_access_switch_pd_link_ib_enabled_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pd_link_ib_enabled_ext_unpack(struct reg_access_switch_pd_link_ib_enabled_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pd_link_ib_enabled_ext_print(const struct reg_access_switch_pd_link_ib_enabled_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pd_link_ib_enabled_ext_size(void);
#define REG_ACCESS_SWITCH_PD_LINK_IB_ENABLED_EXT_SIZE    (0x4)
void reg_access_switch_pd_link_ib_enabled_ext_dump(const struct reg_access_switch_pd_link_ib_enabled_ext *ptr_struct, FILE *fd);
/* pddr_c2p_link_enabled_eth_ext */
void reg_access_switch_pddr_c2p_link_enabled_eth_ext_pack(const struct reg_access_switch_pddr_c2p_link_enabled_eth_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_c2p_link_enabled_eth_ext_unpack(struct reg_access_switch_pddr_c2p_link_enabled_eth_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_c2p_link_enabled_eth_ext_print(const struct reg_access_switch_pddr_c2p_link_enabled_eth_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_c2p_link_enabled_eth_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_C2P_LINK_ENABLED_ETH_EXT_SIZE    (0x4)
void reg_access_switch_pddr_c2p_link_enabled_eth_ext_dump(const struct reg_access_switch_pddr_c2p_link_enabled_eth_ext *ptr_struct, FILE *fd);
/* pddr_c2p_link_enabled_ib_ext */
void reg_access_switch_pddr_c2p_link_enabled_ib_ext_pack(const struct reg_access_switch_pddr_c2p_link_enabled_ib_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_c2p_link_enabled_ib_ext_unpack(struct reg_access_switch_pddr_c2p_link_enabled_ib_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_c2p_link_enabled_ib_ext_print(const struct reg_access_switch_pddr_c2p_link_enabled_ib_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_c2p_link_enabled_ib_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_C2P_LINK_ENABLED_IB_EXT_SIZE    (0x4)
void reg_access_switch_pddr_c2p_link_enabled_ib_ext_dump(const struct reg_access_switch_pddr_c2p_link_enabled_ib_ext *ptr_struct, FILE *fd);
/* pddr_c2p_link_enabled_nvlink_ext */
void reg_access_switch_pddr_c2p_link_enabled_nvlink_ext_pack(const struct reg_access_switch_pddr_c2p_link_enabled_nvlink_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_c2p_link_enabled_nvlink_ext_unpack(struct reg_access_switch_pddr_c2p_link_enabled_nvlink_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_c2p_link_enabled_nvlink_ext_print(const struct reg_access_switch_pddr_c2p_link_enabled_nvlink_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_c2p_link_enabled_nvlink_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_C2P_LINK_ENABLED_NVLINK_EXT_SIZE    (0x4)
void reg_access_switch_pddr_c2p_link_enabled_nvlink_ext_dump(const struct reg_access_switch_pddr_c2p_link_enabled_nvlink_ext *ptr_struct, FILE *fd);
/* pddr_cable_cap_eth_ext */
void reg_access_switch_pddr_cable_cap_eth_ext_pack(const struct reg_access_switch_pddr_cable_cap_eth_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_cable_cap_eth_ext_unpack(struct reg_access_switch_pddr_cable_cap_eth_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_cable_cap_eth_ext_print(const struct reg_access_switch_pddr_cable_cap_eth_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_cable_cap_eth_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_CABLE_CAP_ETH_EXT_SIZE    (0x4)
void reg_access_switch_pddr_cable_cap_eth_ext_dump(const struct reg_access_switch_pddr_cable_cap_eth_ext *ptr_struct, FILE *fd);
/* pddr_cable_cap_ib_ext */
void reg_access_switch_pddr_cable_cap_ib_ext_pack(const struct reg_access_switch_pddr_cable_cap_ib_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_cable_cap_ib_ext_unpack(struct reg_access_switch_pddr_cable_cap_ib_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_cable_cap_ib_ext_print(const struct reg_access_switch_pddr_cable_cap_ib_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_cable_cap_ib_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_CABLE_CAP_IB_EXT_SIZE    (0x4)
void reg_access_switch_pddr_cable_cap_ib_ext_dump(const struct reg_access_switch_pddr_cable_cap_ib_ext *ptr_struct, FILE *fd);
/* pddr_cable_cap_nvlink_ext */
void reg_access_switch_pddr_cable_cap_nvlink_ext_pack(const struct reg_access_switch_pddr_cable_cap_nvlink_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_cable_cap_nvlink_ext_unpack(struct reg_access_switch_pddr_cable_cap_nvlink_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_cable_cap_nvlink_ext_print(const struct reg_access_switch_pddr_cable_cap_nvlink_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_cable_cap_nvlink_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_CABLE_CAP_NVLINK_EXT_SIZE    (0x4)
void reg_access_switch_pddr_cable_cap_nvlink_ext_dump(const struct reg_access_switch_pddr_cable_cap_nvlink_ext *ptr_struct, FILE *fd);
/* pddr_link_active_eth_ext */
void reg_access_switch_pddr_link_active_eth_ext_pack(const struct reg_access_switch_pddr_link_active_eth_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_active_eth_ext_unpack(struct reg_access_switch_pddr_link_active_eth_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_active_eth_ext_print(const struct reg_access_switch_pddr_link_active_eth_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_link_active_eth_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_LINK_ACTIVE_ETH_EXT_SIZE    (0x4)
void reg_access_switch_pddr_link_active_eth_ext_dump(const struct reg_access_switch_pddr_link_active_eth_ext *ptr_struct, FILE *fd);
/* pddr_link_active_ib_ext */
void reg_access_switch_pddr_link_active_ib_ext_pack(const struct reg_access_switch_pddr_link_active_ib_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_active_ib_ext_unpack(struct reg_access_switch_pddr_link_active_ib_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_active_ib_ext_print(const struct reg_access_switch_pddr_link_active_ib_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_link_active_ib_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_LINK_ACTIVE_IB_EXT_SIZE    (0x4)
void reg_access_switch_pddr_link_active_ib_ext_dump(const struct reg_access_switch_pddr_link_active_ib_ext *ptr_struct, FILE *fd);
/* pddr_link_active_nvlink_ext */
void reg_access_switch_pddr_link_active_nvlink_ext_pack(const struct reg_access_switch_pddr_link_active_nvlink_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_active_nvlink_ext_unpack(struct reg_access_switch_pddr_link_active_nvlink_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_active_nvlink_ext_print(const struct reg_access_switch_pddr_link_active_nvlink_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_link_active_nvlink_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_LINK_ACTIVE_NVLINK_EXT_SIZE    (0x4)
void reg_access_switch_pddr_link_active_nvlink_ext_dump(const struct reg_access_switch_pddr_link_active_nvlink_ext *ptr_struct, FILE *fd);
/* pddr_monitor_opcode_ext */
void reg_access_switch_pddr_monitor_opcode_ext_pack(const struct reg_access_switch_pddr_monitor_opcode_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_monitor_opcode_ext_unpack(struct reg_access_switch_pddr_monitor_opcode_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_monitor_opcode_ext_print(const struct reg_access_switch_pddr_monitor_opcode_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_monitor_opcode_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_MONITOR_OPCODE_EXT_SIZE    (0x4)
void reg_access_switch_pddr_monitor_opcode_ext_dump(const struct reg_access_switch_pddr_monitor_opcode_ext *ptr_struct, FILE *fd);
/* pddr_phy_manager_link_enabled_eth_ext */
void reg_access_switch_pddr_phy_manager_link_enabled_eth_ext_pack(const struct reg_access_switch_pddr_phy_manager_link_enabled_eth_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_phy_manager_link_enabled_eth_ext_unpack(struct reg_access_switch_pddr_phy_manager_link_enabled_eth_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_phy_manager_link_enabled_eth_ext_print(const struct reg_access_switch_pddr_phy_manager_link_enabled_eth_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_phy_manager_link_enabled_eth_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_PHY_MANAGER_LINK_ENABLED_ETH_EXT_SIZE    (0x4)
void reg_access_switch_pddr_phy_manager_link_enabled_eth_ext_dump(const struct reg_access_switch_pddr_phy_manager_link_enabled_eth_ext *ptr_struct, FILE *fd);
/* pddr_phy_manager_link_enabled_ib_ext */
void reg_access_switch_pddr_phy_manager_link_enabled_ib_ext_pack(const struct reg_access_switch_pddr_phy_manager_link_enabled_ib_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_phy_manager_link_enabled_ib_ext_unpack(struct reg_access_switch_pddr_phy_manager_link_enabled_ib_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_phy_manager_link_enabled_ib_ext_print(const struct reg_access_switch_pddr_phy_manager_link_enabled_ib_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_phy_manager_link_enabled_ib_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_PHY_MANAGER_LINK_ENABLED_IB_EXT_SIZE    (0x4)
void reg_access_switch_pddr_phy_manager_link_enabled_ib_ext_dump(const struct reg_access_switch_pddr_phy_manager_link_enabled_ib_ext *ptr_struct, FILE *fd);
/* pddr_phy_manager_link_enabled_nvlink_ext */
void reg_access_switch_pddr_phy_manager_link_enabled_nvlink_ext_pack(const struct reg_access_switch_pddr_phy_manager_link_enabled_nvlink_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_phy_manager_link_enabled_nvlink_ext_unpack(struct reg_access_switch_pddr_phy_manager_link_enabled_nvlink_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_phy_manager_link_enabled_nvlink_ext_print(const struct reg_access_switch_pddr_phy_manager_link_enabled_nvlink_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_phy_manager_link_enabled_nvlink_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_PHY_MANAGER_LINK_ENABLED_NVLINK_EXT_SIZE    (0x4)
void reg_access_switch_pddr_phy_manager_link_enabled_nvlink_ext_dump(const struct reg_access_switch_pddr_phy_manager_link_enabled_nvlink_ext *ptr_struct, FILE *fd);
/* ef_lt_x_feq_ber_db_v1_ext */
void reg_access_switch_ef_lt_x_feq_ber_db_v1_ext_pack(const struct reg_access_switch_ef_lt_x_feq_ber_db_v1_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_ef_lt_x_feq_ber_db_v1_ext_unpack(struct reg_access_switch_ef_lt_x_feq_ber_db_v1_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_ef_lt_x_feq_ber_db_v1_ext_print(const struct reg_access_switch_ef_lt_x_feq_ber_db_v1_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_ef_lt_x_feq_ber_db_v1_ext_size(void);
#define REG_ACCESS_SWITCH_EF_LT_X_FEQ_BER_DB_V1_EXT_SIZE    (0x44)
void reg_access_switch_ef_lt_x_feq_ber_db_v1_ext_dump(const struct reg_access_switch_ef_lt_x_feq_ber_db_v1_ext *ptr_struct, FILE *fd);
/* ef_lt_x_port_info_v1_ext */
void reg_access_switch_ef_lt_x_port_info_v1_ext_pack(const struct reg_access_switch_ef_lt_x_port_info_v1_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_ef_lt_x_port_info_v1_ext_unpack(struct reg_access_switch_ef_lt_x_port_info_v1_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_ef_lt_x_port_info_v1_ext_print(const struct reg_access_switch_ef_lt_x_port_info_v1_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_ef_lt_x_port_info_v1_ext_size(void);
#define REG_ACCESS_SWITCH_EF_LT_X_PORT_INFO_V1_EXT_SIZE    (0x4)
void reg_access_switch_ef_lt_x_port_info_v1_ext_dump(const struct reg_access_switch_ef_lt_x_port_info_v1_ext *ptr_struct, FILE *fd);
/* ef_pddr_apsu_lane_data_v1_ext */
void reg_access_switch_ef_pddr_apsu_lane_data_v1_ext_pack(const struct reg_access_switch_ef_pddr_apsu_lane_data_v1_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_ef_pddr_apsu_lane_data_v1_ext_unpack(struct reg_access_switch_ef_pddr_apsu_lane_data_v1_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_ef_pddr_apsu_lane_data_v1_ext_print(const struct reg_access_switch_ef_pddr_apsu_lane_data_v1_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_ef_pddr_apsu_lane_data_v1_ext_size(void);
#define REG_ACCESS_SWITCH_EF_PDDR_APSU_LANE_DATA_V1_EXT_SIZE    (0xc)
void reg_access_switch_ef_pddr_apsu_lane_data_v1_ext_dump(const struct reg_access_switch_ef_pddr_apsu_lane_data_v1_ext *ptr_struct, FILE *fd);
/* ltx_logger_ext */
void reg_access_switch_ltx_logger_ext_pack(const struct reg_access_switch_ltx_logger_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_ltx_logger_ext_unpack(struct reg_access_switch_ltx_logger_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_ltx_logger_ext_print(const struct reg_access_switch_ltx_logger_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_ltx_logger_ext_size(void);
#define REG_ACCESS_SWITCH_LTX_LOGGER_EXT_SIZE    (0x8)
void reg_access_switch_ltx_logger_ext_dump(const struct reg_access_switch_ltx_logger_ext *ptr_struct, FILE *fd);
/* pddr_link_health_fec_measure_mode_a_iter_entry_ext */
void reg_access_switch_pddr_link_health_fec_measure_mode_a_iter_entry_ext_pack(const struct reg_access_switch_pddr_link_health_fec_measure_mode_a_iter_entry_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_health_fec_measure_mode_a_iter_entry_ext_unpack(struct reg_access_switch_pddr_link_health_fec_measure_mode_a_iter_entry_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_health_fec_measure_mode_a_iter_entry_ext_print(const struct reg_access_switch_pddr_link_health_fec_measure_mode_a_iter_entry_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_link_health_fec_measure_mode_a_iter_entry_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_LINK_HEALTH_FEC_MEASURE_MODE_A_ITER_ENTRY_EXT_SIZE    (0x8)
void reg_access_switch_pddr_link_health_fec_measure_mode_a_iter_entry_ext_dump(const struct reg_access_switch_pddr_link_health_fec_measure_mode_a_iter_entry_ext *ptr_struct, FILE *fd);
/* pddr_operation_info_page_cable_proto_cap_auto_ext */
void reg_access_switch_pddr_operation_info_page_cable_proto_cap_auto_ext_pack(const union reg_access_switch_pddr_operation_info_page_cable_proto_cap_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_operation_info_page_cable_proto_cap_auto_ext_unpack(union reg_access_switch_pddr_operation_info_page_cable_proto_cap_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_operation_info_page_cable_proto_cap_auto_ext_print(const union reg_access_switch_pddr_operation_info_page_cable_proto_cap_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_operation_info_page_cable_proto_cap_auto_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_OPERATION_INFO_PAGE_CABLE_PROTO_CAP_AUTO_EXT_SIZE    (0x4)
void reg_access_switch_pddr_operation_info_page_cable_proto_cap_auto_ext_dump(const union reg_access_switch_pddr_operation_info_page_cable_proto_cap_auto_ext *ptr_struct, FILE *fd);
/* pddr_operation_info_page_core_to_phy_link_enabled_auto_ext */
void reg_access_switch_pddr_operation_info_page_core_to_phy_link_enabled_auto_ext_pack(const union reg_access_switch_pddr_operation_info_page_core_to_phy_link_enabled_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_operation_info_page_core_to_phy_link_enabled_auto_ext_unpack(union reg_access_switch_pddr_operation_info_page_core_to_phy_link_enabled_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_operation_info_page_core_to_phy_link_enabled_auto_ext_print(const union reg_access_switch_pddr_operation_info_page_core_to_phy_link_enabled_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_operation_info_page_core_to_phy_link_enabled_auto_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_OPERATION_INFO_PAGE_CORE_TO_PHY_LINK_ENABLED_AUTO_EXT_SIZE    (0x4)
void reg_access_switch_pddr_operation_info_page_core_to_phy_link_enabled_auto_ext_dump(const union reg_access_switch_pddr_operation_info_page_core_to_phy_link_enabled_auto_ext *ptr_struct, FILE *fd);
/* pddr_operation_info_page_link_active_auto_ext */
void reg_access_switch_pddr_operation_info_page_link_active_auto_ext_pack(const union reg_access_switch_pddr_operation_info_page_link_active_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_operation_info_page_link_active_auto_ext_unpack(union reg_access_switch_pddr_operation_info_page_link_active_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_operation_info_page_link_active_auto_ext_print(const union reg_access_switch_pddr_operation_info_page_link_active_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_operation_info_page_link_active_auto_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_OPERATION_INFO_PAGE_LINK_ACTIVE_AUTO_EXT_SIZE    (0x4)
void reg_access_switch_pddr_operation_info_page_link_active_auto_ext_dump(const union reg_access_switch_pddr_operation_info_page_link_active_auto_ext *ptr_struct, FILE *fd);
/* pddr_operation_info_page_pd_link_enabled_auto_ext */
void reg_access_switch_pddr_operation_info_page_pd_link_enabled_auto_ext_pack(const union reg_access_switch_pddr_operation_info_page_pd_link_enabled_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_operation_info_page_pd_link_enabled_auto_ext_unpack(union reg_access_switch_pddr_operation_info_page_pd_link_enabled_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_operation_info_page_pd_link_enabled_auto_ext_print(const union reg_access_switch_pddr_operation_info_page_pd_link_enabled_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_operation_info_page_pd_link_enabled_auto_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_OPERATION_INFO_PAGE_PD_LINK_ENABLED_AUTO_EXT_SIZE    (0x4)
void reg_access_switch_pddr_operation_info_page_pd_link_enabled_auto_ext_dump(const union reg_access_switch_pddr_operation_info_page_pd_link_enabled_auto_ext *ptr_struct, FILE *fd);
/* pddr_operation_info_page_phy_hst_link_enabled_auto_ext */
void reg_access_switch_pddr_operation_info_page_phy_hst_link_enabled_auto_ext_pack(const union reg_access_switch_pddr_operation_info_page_phy_hst_link_enabled_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_operation_info_page_phy_hst_link_enabled_auto_ext_unpack(union reg_access_switch_pddr_operation_info_page_phy_hst_link_enabled_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_operation_info_page_phy_hst_link_enabled_auto_ext_print(const union reg_access_switch_pddr_operation_info_page_phy_hst_link_enabled_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_operation_info_page_phy_hst_link_enabled_auto_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_OPERATION_INFO_PAGE_PHY_HST_LINK_ENABLED_AUTO_EXT_SIZE    (0x4)
void reg_access_switch_pddr_operation_info_page_phy_hst_link_enabled_auto_ext_dump(const union reg_access_switch_pddr_operation_info_page_phy_hst_link_enabled_auto_ext *ptr_struct, FILE *fd);
/* pddr_operation_info_page_phy_manager_link_enabled_auto_ext */
void reg_access_switch_pddr_operation_info_page_phy_manager_link_enabled_auto_ext_pack(const union reg_access_switch_pddr_operation_info_page_phy_manager_link_enabled_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_operation_info_page_phy_manager_link_enabled_auto_ext_unpack(union reg_access_switch_pddr_operation_info_page_phy_manager_link_enabled_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_operation_info_page_phy_manager_link_enabled_auto_ext_print(const union reg_access_switch_pddr_operation_info_page_phy_manager_link_enabled_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_operation_info_page_phy_manager_link_enabled_auto_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_OPERATION_INFO_PAGE_PHY_MANAGER_LINK_ENABLED_AUTO_EXT_SIZE    (0x4)
void reg_access_switch_pddr_operation_info_page_phy_manager_link_enabled_auto_ext_dump(const union reg_access_switch_pddr_operation_info_page_phy_manager_link_enabled_auto_ext *ptr_struct, FILE *fd);
/* pddr_troubleshooting_page_status_opcode_auto_ext */
void reg_access_switch_pddr_troubleshooting_page_status_opcode_auto_ext_pack(const union reg_access_switch_pddr_troubleshooting_page_status_opcode_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_troubleshooting_page_status_opcode_auto_ext_unpack(union reg_access_switch_pddr_troubleshooting_page_status_opcode_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_troubleshooting_page_status_opcode_auto_ext_print(const union reg_access_switch_pddr_troubleshooting_page_status_opcode_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_troubleshooting_page_status_opcode_auto_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_TROUBLESHOOTING_PAGE_STATUS_OPCODE_AUTO_EXT_SIZE    (0x4)
void reg_access_switch_pddr_troubleshooting_page_status_opcode_auto_ext_dump(const union reg_access_switch_pddr_troubleshooting_page_status_opcode_auto_ext *ptr_struct, FILE *fd);
/* uint64 */
void reg_access_switch_uint64_pack(const u_int64_t *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_uint64_unpack(u_int64_t *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_uint64_print(const u_int64_t *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_uint64_size(void);
#define REG_ACCESS_SWITCH_UINT64_SIZE    (0x8)
void reg_access_switch_uint64_dump(const u_int64_t *ptr_struct, FILE *fd);
/* MRFV_CVB_ext */
void reg_access_switch_MRFV_CVB_ext_pack(const struct reg_access_switch_MRFV_CVB_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_MRFV_CVB_ext_unpack(struct reg_access_switch_MRFV_CVB_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_MRFV_CVB_ext_print(const struct reg_access_switch_MRFV_CVB_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_MRFV_CVB_ext_size(void);
#define REG_ACCESS_SWITCH_MRFV_CVB_EXT_SIZE    (0x8)
void reg_access_switch_MRFV_CVB_ext_dump(const struct reg_access_switch_MRFV_CVB_ext *ptr_struct, FILE *fd);
/* MRFV_PVS_MAIN_ext */
void reg_access_switch_MRFV_PVS_MAIN_ext_pack(const struct reg_access_switch_MRFV_PVS_MAIN_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_MRFV_PVS_MAIN_ext_unpack(struct reg_access_switch_MRFV_PVS_MAIN_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_MRFV_PVS_MAIN_ext_print(const struct reg_access_switch_MRFV_PVS_MAIN_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_MRFV_PVS_MAIN_ext_size(void);
#define REG_ACCESS_SWITCH_MRFV_PVS_MAIN_EXT_SIZE    (0x4)
void reg_access_switch_MRFV_PVS_MAIN_ext_dump(const struct reg_access_switch_MRFV_PVS_MAIN_ext *ptr_struct, FILE *fd);
/* MRFV_PVS_TILE_ext */
void reg_access_switch_MRFV_PVS_TILE_ext_pack(const struct reg_access_switch_MRFV_PVS_TILE_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_MRFV_PVS_TILE_ext_unpack(struct reg_access_switch_MRFV_PVS_TILE_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_MRFV_PVS_TILE_ext_print(const struct reg_access_switch_MRFV_PVS_TILE_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_MRFV_PVS_TILE_ext_size(void);
#define REG_ACCESS_SWITCH_MRFV_PVS_TILE_EXT_SIZE    (0x4)
void reg_access_switch_MRFV_PVS_TILE_ext_dump(const struct reg_access_switch_MRFV_PVS_TILE_ext *ptr_struct, FILE *fd);
/* MRFV_RAW_AND_VALUE_ext */
void reg_access_switch_MRFV_RAW_AND_VALUE_ext_pack(const struct reg_access_switch_MRFV_RAW_AND_VALUE_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_MRFV_RAW_AND_VALUE_ext_unpack(struct reg_access_switch_MRFV_RAW_AND_VALUE_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_MRFV_RAW_AND_VALUE_ext_print(const struct reg_access_switch_MRFV_RAW_AND_VALUE_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_MRFV_RAW_AND_VALUE_ext_size(void);
#define REG_ACCESS_SWITCH_MRFV_RAW_AND_VALUE_EXT_SIZE    (0xc)
void reg_access_switch_MRFV_RAW_AND_VALUE_ext_dump(const struct reg_access_switch_MRFV_RAW_AND_VALUE_ext *ptr_struct, FILE *fd);
/* MRFV_ULT_ext */
void reg_access_switch_MRFV_ULT_ext_pack(const struct reg_access_switch_MRFV_ULT_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_MRFV_ULT_ext_unpack(struct reg_access_switch_MRFV_ULT_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_MRFV_ULT_ext_print(const struct reg_access_switch_MRFV_ULT_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_MRFV_ULT_ext_size(void);
#define REG_ACCESS_SWITCH_MRFV_ULT_EXT_SIZE    (0xc)
void reg_access_switch_MRFV_ULT_ext_dump(const struct reg_access_switch_MRFV_ULT_ext *ptr_struct, FILE *fd);
/* command_payload_ext */
void reg_access_switch_command_payload_ext_pack(const struct reg_access_switch_command_payload_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_command_payload_ext_unpack(struct reg_access_switch_command_payload_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_command_payload_ext_print(const struct reg_access_switch_command_payload_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_command_payload_ext_size(void);
#define REG_ACCESS_SWITCH_COMMAND_PAYLOAD_EXT_SIZE    (0x104)
void reg_access_switch_command_payload_ext_dump(const struct reg_access_switch_command_payload_ext *ptr_struct, FILE *fd);
/* crspace_access_payload_ext */
void reg_access_switch_crspace_access_payload_ext_pack(const struct reg_access_switch_crspace_access_payload_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_crspace_access_payload_ext_unpack(struct reg_access_switch_crspace_access_payload_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_crspace_access_payload_ext_print(const struct reg_access_switch_crspace_access_payload_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_crspace_access_payload_ext_size(void);
#define REG_ACCESS_SWITCH_CRSPACE_ACCESS_PAYLOAD_EXT_SIZE    (0x104)
void reg_access_switch_crspace_access_payload_ext_dump(const struct reg_access_switch_crspace_access_payload_ext *ptr_struct, FILE *fd);
/* mddq_device_info_ext */
void reg_access_switch_mddq_device_info_ext_pack(const struct reg_access_switch_mddq_device_info_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mddq_device_info_ext_unpack(struct reg_access_switch_mddq_device_info_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mddq_device_info_ext_print(const struct reg_access_switch_mddq_device_info_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mddq_device_info_ext_size(void);
#define REG_ACCESS_SWITCH_MDDQ_DEVICE_INFO_EXT_SIZE    (0x20)
void reg_access_switch_mddq_device_info_ext_dump(const struct reg_access_switch_mddq_device_info_ext *ptr_struct, FILE *fd);
/* mddq_slot_info_ext */
void reg_access_switch_mddq_slot_info_ext_pack(const struct reg_access_switch_mddq_slot_info_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mddq_slot_info_ext_unpack(struct reg_access_switch_mddq_slot_info_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mddq_slot_info_ext_print(const struct reg_access_switch_mddq_slot_info_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mddq_slot_info_ext_size(void);
#define REG_ACCESS_SWITCH_MDDQ_SLOT_INFO_EXT_SIZE    (0x20)
void reg_access_switch_mddq_slot_info_ext_dump(const struct reg_access_switch_mddq_slot_info_ext *ptr_struct, FILE *fd);
/* mddq_slot_name_ext */
void reg_access_switch_mddq_slot_name_ext_pack(const struct reg_access_switch_mddq_slot_name_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mddq_slot_name_ext_unpack(struct reg_access_switch_mddq_slot_name_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mddq_slot_name_ext_print(const struct reg_access_switch_mddq_slot_name_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mddq_slot_name_ext_size(void);
#define REG_ACCESS_SWITCH_MDDQ_SLOT_NAME_EXT_SIZE    (0x20)
void reg_access_switch_mddq_slot_name_ext_dump(const struct reg_access_switch_mddq_slot_name_ext *ptr_struct, FILE *fd);
/* module_latched_flag_info_ext */
void reg_access_switch_module_latched_flag_info_ext_pack(const struct reg_access_switch_module_latched_flag_info_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_module_latched_flag_info_ext_unpack(struct reg_access_switch_module_latched_flag_info_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_module_latched_flag_info_ext_print(const struct reg_access_switch_module_latched_flag_info_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_module_latched_flag_info_ext_size(void);
#define REG_ACCESS_SWITCH_MODULE_LATCHED_FLAG_INFO_EXT_SIZE    (0x50)
void reg_access_switch_module_latched_flag_info_ext_dump(const struct reg_access_switch_module_latched_flag_info_ext *ptr_struct, FILE *fd);
/* pddr_apsu_info_page_ext */
void reg_access_switch_pddr_apsu_info_page_ext_pack(const struct reg_access_switch_pddr_apsu_info_page_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_apsu_info_page_ext_unpack(struct reg_access_switch_pddr_apsu_info_page_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_apsu_info_page_ext_print(const struct reg_access_switch_pddr_apsu_info_page_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_apsu_info_page_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_APSU_INFO_PAGE_EXT_SIZE    (0xf8)
void reg_access_switch_pddr_apsu_info_page_ext_dump(const struct reg_access_switch_pddr_apsu_info_page_ext *ptr_struct, FILE *fd);
/* pddr_cpo_module_page_ext */
void reg_access_switch_pddr_cpo_module_page_ext_pack(const struct reg_access_switch_pddr_cpo_module_page_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_cpo_module_page_ext_unpack(struct reg_access_switch_pddr_cpo_module_page_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_cpo_module_page_ext_print(const struct reg_access_switch_pddr_cpo_module_page_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_cpo_module_page_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_CPO_MODULE_PAGE_EXT_SIZE    (0xa8)
void reg_access_switch_pddr_cpo_module_page_ext_dump(const struct reg_access_switch_pddr_cpo_module_page_ext *ptr_struct, FILE *fd);
/* pddr_fec_measure_ltx_nvl5_ext */
void reg_access_switch_pddr_fec_measure_ltx_nvl5_ext_pack(const struct reg_access_switch_pddr_fec_measure_ltx_nvl5_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_fec_measure_ltx_nvl5_ext_unpack(struct reg_access_switch_pddr_fec_measure_ltx_nvl5_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_fec_measure_ltx_nvl5_ext_print(const struct reg_access_switch_pddr_fec_measure_ltx_nvl5_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_fec_measure_ltx_nvl5_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_FEC_MEASURE_LTX_NVL5_EXT_SIZE    (0x8c)
void reg_access_switch_pddr_fec_measure_ltx_nvl5_ext_dump(const struct reg_access_switch_pddr_fec_measure_ltx_nvl5_ext *ptr_struct, FILE *fd);
/* pddr_link_down_info_page_ext */
void reg_access_switch_pddr_link_down_info_page_ext_pack(const struct reg_access_switch_pddr_link_down_info_page_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_down_info_page_ext_unpack(struct reg_access_switch_pddr_link_down_info_page_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_down_info_page_ext_print(const struct reg_access_switch_pddr_link_down_info_page_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_link_down_info_page_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_LINK_DOWN_INFO_PAGE_EXT_SIZE    (0xf4)
void reg_access_switch_pddr_link_down_info_page_ext_dump(const struct reg_access_switch_pddr_link_down_info_page_ext *ptr_struct, FILE *fd);
/* pddr_link_health_fec_measure_mode_a_page_ext */
void reg_access_switch_pddr_link_health_fec_measure_mode_a_page_ext_pack(const struct reg_access_switch_pddr_link_health_fec_measure_mode_a_page_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_health_fec_measure_mode_a_page_ext_unpack(struct reg_access_switch_pddr_link_health_fec_measure_mode_a_page_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_health_fec_measure_mode_a_page_ext_print(const struct reg_access_switch_pddr_link_health_fec_measure_mode_a_page_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_link_health_fec_measure_mode_a_page_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_LINK_HEALTH_FEC_MEASURE_MODE_A_PAGE_EXT_SIZE    (0xc0)
void reg_access_switch_pddr_link_health_fec_measure_mode_a_page_ext_dump(const struct reg_access_switch_pddr_link_health_fec_measure_mode_a_page_ext *ptr_struct, FILE *fd);
/* pddr_link_health_page_ext */
void reg_access_switch_pddr_link_health_page_ext_pack(const struct reg_access_switch_pddr_link_health_page_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_health_page_ext_unpack(struct reg_access_switch_pddr_link_health_page_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_health_page_ext_print(const struct reg_access_switch_pddr_link_health_page_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_link_health_page_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_LINK_HEALTH_PAGE_EXT_SIZE    (0xb0)
void reg_access_switch_pddr_link_health_page_ext_dump(const struct reg_access_switch_pddr_link_health_page_ext *ptr_struct, FILE *fd);
/* pddr_link_partner_info_ext */
void reg_access_switch_pddr_link_partner_info_ext_pack(const struct reg_access_switch_pddr_link_partner_info_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_partner_info_ext_unpack(struct reg_access_switch_pddr_link_partner_info_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_partner_info_ext_print(const struct reg_access_switch_pddr_link_partner_info_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_link_partner_info_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_LINK_PARTNER_INFO_EXT_SIZE    (0x30)
void reg_access_switch_pddr_link_partner_info_ext_dump(const struct reg_access_switch_pddr_link_partner_info_ext *ptr_struct, FILE *fd);
/* pddr_link_up_info_page_ext */
void reg_access_switch_pddr_link_up_info_page_ext_pack(const struct reg_access_switch_pddr_link_up_info_page_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_up_info_page_ext_unpack(struct reg_access_switch_pddr_link_up_info_page_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_link_up_info_page_ext_print(const struct reg_access_switch_pddr_link_up_info_page_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_link_up_info_page_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_LINK_UP_INFO_PAGE_EXT_SIZE    (0xf8)
void reg_access_switch_pddr_link_up_info_page_ext_dump(const struct reg_access_switch_pddr_link_up_info_page_ext *ptr_struct, FILE *fd);
/* pddr_module_info_ext */
void reg_access_switch_pddr_module_info_ext_pack(const struct reg_access_switch_pddr_module_info_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_module_info_ext_unpack(struct reg_access_switch_pddr_module_info_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_module_info_ext_print(const struct reg_access_switch_pddr_module_info_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_module_info_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_MODULE_INFO_EXT_SIZE    (0xd0)
void reg_access_switch_pddr_module_info_ext_dump(const struct reg_access_switch_pddr_module_info_ext *ptr_struct, FILE *fd);
/* pddr_operation_info_page_ext */
void reg_access_switch_pddr_operation_info_page_ext_pack(const struct reg_access_switch_pddr_operation_info_page_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_operation_info_page_ext_unpack(struct reg_access_switch_pddr_operation_info_page_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_operation_info_page_ext_print(const struct reg_access_switch_pddr_operation_info_page_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_operation_info_page_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_OPERATION_INFO_PAGE_EXT_SIZE    (0xf8)
void reg_access_switch_pddr_operation_info_page_ext_dump(const struct reg_access_switch_pddr_operation_info_page_ext *ptr_struct, FILE *fd);
/* pddr_phy_info_page_ext */
void reg_access_switch_pddr_phy_info_page_ext_pack(const struct reg_access_switch_pddr_phy_info_page_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_phy_info_page_ext_unpack(struct reg_access_switch_pddr_phy_info_page_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_phy_info_page_ext_print(const struct reg_access_switch_pddr_phy_info_page_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_phy_info_page_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_PHY_INFO_PAGE_EXT_SIZE    (0xf8)
void reg_access_switch_pddr_phy_info_page_ext_dump(const struct reg_access_switch_pddr_phy_info_page_ext *ptr_struct, FILE *fd);
/* pddr_troubleshooting_page_ext */
void reg_access_switch_pddr_troubleshooting_page_ext_pack(const struct reg_access_switch_pddr_troubleshooting_page_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_troubleshooting_page_ext_unpack(struct reg_access_switch_pddr_troubleshooting_page_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_troubleshooting_page_ext_print(const struct reg_access_switch_pddr_troubleshooting_page_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_troubleshooting_page_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_TROUBLESHOOTING_PAGE_EXT_SIZE    (0xf8)
void reg_access_switch_pddr_troubleshooting_page_ext_dump(const struct reg_access_switch_pddr_troubleshooting_page_ext *ptr_struct, FILE *fd);
/* ppcl_cause_configurations_ext */
void reg_access_switch_ppcl_cause_configurations_ext_pack(const struct reg_access_switch_ppcl_cause_configurations_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_ppcl_cause_configurations_ext_unpack(struct reg_access_switch_ppcl_cause_configurations_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_ppcl_cause_configurations_ext_print(const struct reg_access_switch_ppcl_cause_configurations_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_ppcl_cause_configurations_ext_size(void);
#define REG_ACCESS_SWITCH_PPCL_CAUSE_CONFIGURATIONS_EXT_SIZE    (0x4)
void reg_access_switch_ppcl_cause_configurations_ext_dump(const struct reg_access_switch_ppcl_cause_configurations_ext *ptr_struct, FILE *fd);
/* ppcl_cause_list_for_nvlink_phy_gen6_ext */
void reg_access_switch_ppcl_cause_list_for_nvlink_phy_gen6_ext_pack(const struct reg_access_switch_ppcl_cause_list_for_nvlink_phy_gen6_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_ppcl_cause_list_for_nvlink_phy_gen6_ext_unpack(struct reg_access_switch_ppcl_cause_list_for_nvlink_phy_gen6_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_ppcl_cause_list_for_nvlink_phy_gen6_ext_print(const struct reg_access_switch_ppcl_cause_list_for_nvlink_phy_gen6_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_ppcl_cause_list_for_nvlink_phy_gen6_ext_size(void);
#define REG_ACCESS_SWITCH_PPCL_CAUSE_LIST_FOR_NVLINK_PHY_GEN6_EXT_SIZE    (0x14)
void reg_access_switch_ppcl_cause_list_for_nvlink_phy_gen6_ext_dump(const struct reg_access_switch_ppcl_cause_list_for_nvlink_phy_gen6_ext *ptr_struct, FILE *fd);
/* prm_register_payload_ext */
void reg_access_switch_prm_register_payload_ext_pack(const struct reg_access_switch_prm_register_payload_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_prm_register_payload_ext_unpack(struct reg_access_switch_prm_register_payload_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_prm_register_payload_ext_print(const struct reg_access_switch_prm_register_payload_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_prm_register_payload_ext_size(void);
#define REG_ACCESS_SWITCH_PRM_REGISTER_PAYLOAD_EXT_SIZE    (0x104)
void reg_access_switch_prm_register_payload_ext_dump(const struct reg_access_switch_prm_register_payload_ext *ptr_struct, FILE *fd);
/* MRFV_data_auto_ext */
void reg_access_switch_MRFV_data_auto_ext_pack(const union reg_access_switch_MRFV_data_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_MRFV_data_auto_ext_unpack(union reg_access_switch_MRFV_data_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_MRFV_data_auto_ext_print(const union reg_access_switch_MRFV_data_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_MRFV_data_auto_ext_size(void);
#define REG_ACCESS_SWITCH_MRFV_DATA_AUTO_EXT_SIZE    (0xc)
void reg_access_switch_MRFV_data_auto_ext_dump(const union reg_access_switch_MRFV_data_auto_ext *ptr_struct, FILE *fd);
/* ef_mcce_entry_v1_ext */
void reg_access_switch_ef_mcce_entry_v1_ext_pack(const struct reg_access_switch_ef_mcce_entry_v1_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_ef_mcce_entry_v1_ext_unpack(struct reg_access_switch_ef_mcce_entry_v1_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_ef_mcce_entry_v1_ext_print(const struct reg_access_switch_ef_mcce_entry_v1_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_ef_mcce_entry_v1_ext_size(void);
#define REG_ACCESS_SWITCH_EF_MCCE_ENTRY_V1_EXT_SIZE    (0x4)
void reg_access_switch_ef_mcce_entry_v1_ext_dump(const struct reg_access_switch_ef_mcce_entry_v1_ext *ptr_struct, FILE *fd);
/* lane_2_module_mapping_ext */
void reg_access_switch_lane_2_module_mapping_ext_pack(const struct reg_access_switch_lane_2_module_mapping_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_lane_2_module_mapping_ext_unpack(struct reg_access_switch_lane_2_module_mapping_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_lane_2_module_mapping_ext_print(const struct reg_access_switch_lane_2_module_mapping_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_lane_2_module_mapping_ext_size(void);
#define REG_ACCESS_SWITCH_LANE_2_MODULE_MAPPING_EXT_SIZE    (0x4)
void reg_access_switch_lane_2_module_mapping_ext_dump(const struct reg_access_switch_lane_2_module_mapping_ext *ptr_struct, FILE *fd);
/* mddq_data_auto_ext */
void reg_access_switch_mddq_data_auto_ext_pack(const union reg_access_switch_mddq_data_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mddq_data_auto_ext_unpack(union reg_access_switch_mddq_data_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mddq_data_auto_ext_print(const union reg_access_switch_mddq_data_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mddq_data_auto_ext_size(void);
#define REG_ACCESS_SWITCH_MDDQ_DATA_AUTO_EXT_SIZE    (0x20)
void reg_access_switch_mddq_data_auto_ext_dump(const union reg_access_switch_mddq_data_auto_ext *ptr_struct, FILE *fd);
/* mddt_reg_payload_auto_ext */
void reg_access_switch_mddt_reg_payload_auto_ext_pack(const union reg_access_switch_mddt_reg_payload_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mddt_reg_payload_auto_ext_unpack(union reg_access_switch_mddt_reg_payload_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mddt_reg_payload_auto_ext_print(const union reg_access_switch_mddt_reg_payload_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mddt_reg_payload_auto_ext_size(void);
#define REG_ACCESS_SWITCH_MDDT_REG_PAYLOAD_AUTO_EXT_SIZE    (0x104)
void reg_access_switch_mddt_reg_payload_auto_ext_dump(const union reg_access_switch_mddt_reg_payload_auto_ext *ptr_struct, FILE *fd);
/* mgpir_hw_info_ext */
void reg_access_switch_mgpir_hw_info_ext_pack(const struct reg_access_switch_mgpir_hw_info_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mgpir_hw_info_ext_unpack(struct reg_access_switch_mgpir_hw_info_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mgpir_hw_info_ext_print(const struct reg_access_switch_mgpir_hw_info_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mgpir_hw_info_ext_size(void);
#define REG_ACCESS_SWITCH_MGPIR_HW_INFO_EXT_SIZE    (0x20)
void reg_access_switch_mgpir_hw_info_ext_dump(const struct reg_access_switch_mgpir_hw_info_ext *ptr_struct, FILE *fd);
/* mgpir_hw_metadata_ext */
void reg_access_switch_mgpir_hw_metadata_ext_pack(const struct reg_access_switch_mgpir_hw_metadata_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mgpir_hw_metadata_ext_unpack(struct reg_access_switch_mgpir_hw_metadata_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mgpir_hw_metadata_ext_print(const struct reg_access_switch_mgpir_hw_metadata_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mgpir_hw_metadata_ext_size(void);
#define REG_ACCESS_SWITCH_MGPIR_HW_METADATA_EXT_SIZE    (0x20)
void reg_access_switch_mgpir_hw_metadata_ext_dump(const struct reg_access_switch_mgpir_hw_metadata_ext *ptr_struct, FILE *fd);
/* mmta_tec_power_ext */
void reg_access_switch_mmta_tec_power_ext_pack(const struct reg_access_switch_mmta_tec_power_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mmta_tec_power_ext_unpack(struct reg_access_switch_mmta_tec_power_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mmta_tec_power_ext_print(const struct reg_access_switch_mmta_tec_power_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mmta_tec_power_ext_size(void);
#define REG_ACCESS_SWITCH_MMTA_TEC_POWER_EXT_SIZE    (0x20)
void reg_access_switch_mmta_tec_power_ext_dump(const struct reg_access_switch_mmta_tec_power_ext *ptr_struct, FILE *fd);
/* mmta_temprature_ext */
void reg_access_switch_mmta_temprature_ext_pack(const struct reg_access_switch_mmta_temprature_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mmta_temprature_ext_unpack(struct reg_access_switch_mmta_temprature_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mmta_temprature_ext_print(const struct reg_access_switch_mmta_temprature_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mmta_temprature_ext_size(void);
#define REG_ACCESS_SWITCH_MMTA_TEMPRATURE_EXT_SIZE    (0x18)
void reg_access_switch_mmta_temprature_ext_dump(const struct reg_access_switch_mmta_temprature_ext *ptr_struct, FILE *fd);
/* pddr_reg_page_data_auto_ext */
void reg_access_switch_pddr_reg_page_data_auto_ext_pack(const union reg_access_switch_pddr_reg_page_data_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_reg_page_data_auto_ext_unpack(union reg_access_switch_pddr_reg_page_data_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_reg_page_data_auto_ext_print(const union reg_access_switch_pddr_reg_page_data_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_reg_page_data_auto_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_REG_PAGE_DATA_AUTO_EXT_SIZE    (0xf8)
void reg_access_switch_pddr_reg_page_data_auto_ext_dump(const union reg_access_switch_pddr_reg_page_data_auto_ext *ptr_struct, FILE *fd);
/* ppcl_reg_page_data_auto_ext */
void reg_access_switch_ppcl_reg_page_data_auto_ext_pack(const union reg_access_switch_ppcl_reg_page_data_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_ppcl_reg_page_data_auto_ext_unpack(union reg_access_switch_ppcl_reg_page_data_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_ppcl_reg_page_data_auto_ext_print(const union reg_access_switch_ppcl_reg_page_data_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_ppcl_reg_page_data_auto_ext_size(void);
#define REG_ACCESS_SWITCH_PPCL_REG_PAGE_DATA_AUTO_EXT_SIZE    (0x14)
void reg_access_switch_ppcl_reg_page_data_auto_ext_dump(const union reg_access_switch_ppcl_reg_page_data_auto_ext *ptr_struct, FILE *fd);
/* MMAM_ext */
void reg_access_switch_MMAM_ext_pack(const struct reg_access_switch_MMAM_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_MMAM_ext_unpack(struct reg_access_switch_MMAM_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_MMAM_ext_print(const struct reg_access_switch_MMAM_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_MMAM_ext_size(void);
#define REG_ACCESS_SWITCH_MMAM_EXT_SIZE    (0x10)
void reg_access_switch_MMAM_ext_dump(const struct reg_access_switch_MMAM_ext *ptr_struct, FILE *fd);
/* MRFV_ext */
void reg_access_switch_MRFV_ext_pack(const struct reg_access_switch_MRFV_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_MRFV_ext_unpack(struct reg_access_switch_MRFV_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_MRFV_ext_print(const struct reg_access_switch_MRFV_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_MRFV_ext_size(void);
#define REG_ACCESS_SWITCH_MRFV_EXT_SIZE    (0x40)
void reg_access_switch_MRFV_ext_dump(const struct reg_access_switch_MRFV_ext *ptr_struct, FILE *fd);
/* PPCR_ext */
void reg_access_switch_PPCR_ext_pack(const struct reg_access_switch_PPCR_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_PPCR_ext_unpack(struct reg_access_switch_PPCR_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_PPCR_ext_print(const struct reg_access_switch_PPCR_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_PPCR_ext_size(void);
#define REG_ACCESS_SWITCH_PPCR_EXT_SIZE    (0x10)
void reg_access_switch_PPCR_ext_dump(const struct reg_access_switch_PPCR_ext *ptr_struct, FILE *fd);
/* icam_reg_ext */
void reg_access_switch_icam_reg_ext_pack(const struct reg_access_switch_icam_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_icam_reg_ext_unpack(struct reg_access_switch_icam_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_icam_reg_ext_print(const struct reg_access_switch_icam_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_icam_reg_ext_size(void);
#define REG_ACCESS_SWITCH_ICAM_REG_EXT_SIZE    (0x18)
void reg_access_switch_icam_reg_ext_dump(const struct reg_access_switch_icam_reg_ext *ptr_struct, FILE *fd);
/* icsr_ext */
void reg_access_switch_icsr_ext_pack(const struct reg_access_switch_icsr_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_icsr_ext_unpack(struct reg_access_switch_icsr_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_icsr_ext_print(const struct reg_access_switch_icsr_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_icsr_ext_size(void);
#define REG_ACCESS_SWITCH_ICSR_EXT_SIZE    (0x410)
void reg_access_switch_icsr_ext_dump(const struct reg_access_switch_icsr_ext *ptr_struct, FILE *fd);
/* mcce_reg_ext */
void reg_access_switch_mcce_reg_ext_pack(const struct reg_access_switch_mcce_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mcce_reg_ext_unpack(struct reg_access_switch_mcce_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mcce_reg_ext_print(const struct reg_access_switch_mcce_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mcce_reg_ext_size(void);
#define REG_ACCESS_SWITCH_MCCE_REG_EXT_SIZE    (0x40)
void reg_access_switch_mcce_reg_ext_dump(const struct reg_access_switch_mcce_reg_ext *ptr_struct, FILE *fd);
/* mddq_ext */
void reg_access_switch_mddq_ext_pack(const struct reg_access_switch_mddq_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mddq_ext_unpack(struct reg_access_switch_mddq_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mddq_ext_print(const struct reg_access_switch_mddq_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mddq_ext_size(void);
#define REG_ACCESS_SWITCH_MDDQ_EXT_SIZE    (0x30)
void reg_access_switch_mddq_ext_dump(const struct reg_access_switch_mddq_ext *ptr_struct, FILE *fd);
/* mddt_reg_ext */
void reg_access_switch_mddt_reg_ext_pack(const struct reg_access_switch_mddt_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mddt_reg_ext_unpack(struct reg_access_switch_mddt_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mddt_reg_ext_print(const struct reg_access_switch_mddt_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mddt_reg_ext_size(void);
#define REG_ACCESS_SWITCH_MDDT_REG_EXT_SIZE    (0x110)
void reg_access_switch_mddt_reg_ext_dump(const struct reg_access_switch_mddt_reg_ext *ptr_struct, FILE *fd);
/* mdsr_reg_ext */
void reg_access_switch_mdsr_reg_ext_pack(const struct reg_access_switch_mdsr_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mdsr_reg_ext_unpack(struct reg_access_switch_mdsr_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mdsr_reg_ext_print(const struct reg_access_switch_mdsr_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mdsr_reg_ext_size(void);
#define REG_ACCESS_SWITCH_MDSR_REG_EXT_SIZE    (0x30)
void reg_access_switch_mdsr_reg_ext_dump(const struct reg_access_switch_mdsr_reg_ext *ptr_struct, FILE *fd);
/* mfcdr_reg_ext */
void reg_access_switch_mfcdr_reg_ext_pack(const struct reg_access_switch_mfcdr_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mfcdr_reg_ext_unpack(struct reg_access_switch_mfcdr_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mfcdr_reg_ext_print(const struct reg_access_switch_mfcdr_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mfcdr_reg_ext_size(void);
#define REG_ACCESS_SWITCH_MFCDR_REG_EXT_SIZE    (0x8)
void reg_access_switch_mfcdr_reg_ext_dump(const struct reg_access_switch_mfcdr_reg_ext *ptr_struct, FILE *fd);
/* mfkv_reg_ext */
void reg_access_switch_mfkv_reg_ext_pack(const struct reg_access_switch_mfkv_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mfkv_reg_ext_unpack(struct reg_access_switch_mfkv_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mfkv_reg_ext_print(const struct reg_access_switch_mfkv_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mfkv_reg_ext_size(void);
#define REG_ACCESS_SWITCH_MFKV_REG_EXT_SIZE    (0x18)
void reg_access_switch_mfkv_reg_ext_dump(const struct reg_access_switch_mfkv_reg_ext *ptr_struct, FILE *fd);
/* mfmc_reg_ext */
void reg_access_switch_mfmc_reg_ext_pack(const struct reg_access_switch_mfmc_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mfmc_reg_ext_unpack(struct reg_access_switch_mfmc_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mfmc_reg_ext_print(const struct reg_access_switch_mfmc_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mfmc_reg_ext_size(void);
#define REG_ACCESS_SWITCH_MFMC_REG_EXT_SIZE    (0x1c)
void reg_access_switch_mfmc_reg_ext_dump(const struct reg_access_switch_mfmc_reg_ext *ptr_struct, FILE *fd);
/* mgpir_ext */
void reg_access_switch_mgpir_ext_pack(const struct reg_access_switch_mgpir_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mgpir_ext_unpack(struct reg_access_switch_mgpir_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mgpir_ext_print(const struct reg_access_switch_mgpir_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mgpir_ext_size(void);
#define REG_ACCESS_SWITCH_MGPIR_EXT_SIZE    (0xa0)
void reg_access_switch_mgpir_ext_dump(const struct reg_access_switch_mgpir_ext *ptr_struct, FILE *fd);
/* mkdc_reg_ext */
void reg_access_switch_mkdc_reg_ext_pack(const struct reg_access_switch_mkdc_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mkdc_reg_ext_unpack(struct reg_access_switch_mkdc_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mkdc_reg_ext_print(const struct reg_access_switch_mkdc_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mkdc_reg_ext_size(void);
#define REG_ACCESS_SWITCH_MKDC_REG_EXT_SIZE    (0x2c)
void reg_access_switch_mkdc_reg_ext_dump(const struct reg_access_switch_mkdc_reg_ext *ptr_struct, FILE *fd);
/* mmctp_reg_ext */
void reg_access_switch_mmctp_reg_ext_pack(const struct reg_access_switch_mmctp_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mmctp_reg_ext_unpack(struct reg_access_switch_mmctp_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mmctp_reg_ext_print(const struct reg_access_switch_mmctp_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mmctp_reg_ext_size(void);
#define REG_ACCESS_SWITCH_MMCTP_REG_EXT_SIZE    (0x32c)
void reg_access_switch_mmctp_reg_ext_dump(const struct reg_access_switch_mmctp_reg_ext *ptr_struct, FILE *fd);
/* mmta_reg_ext */
void reg_access_switch_mmta_reg_ext_pack(const struct reg_access_switch_mmta_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mmta_reg_ext_unpack(struct reg_access_switch_mmta_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mmta_reg_ext_print(const struct reg_access_switch_mmta_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mmta_reg_ext_size(void);
#define REG_ACCESS_SWITCH_MMTA_REG_EXT_SIZE    (0x90)
void reg_access_switch_mmta_reg_ext_dump(const struct reg_access_switch_mmta_reg_ext *ptr_struct, FILE *fd);
/* mord_v2_ext */
void reg_access_switch_mord_v2_ext_pack(const struct reg_access_switch_mord_v2_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mord_v2_ext_unpack(struct reg_access_switch_mord_v2_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mord_v2_ext_print(const struct reg_access_switch_mord_v2_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mord_v2_ext_size(void);
#define REG_ACCESS_SWITCH_MORD_V2_EXT_SIZE    (0x30)
void reg_access_switch_mord_v2_ext_dump(const struct reg_access_switch_mord_v2_ext *ptr_struct, FILE *fd);
/* mpein_reg_ext */
void reg_access_switch_mpein_reg_ext_pack(const struct reg_access_switch_mpein_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mpein_reg_ext_unpack(struct reg_access_switch_mpein_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mpein_reg_ext_print(const struct reg_access_switch_mpein_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mpein_reg_ext_size(void);
#define REG_ACCESS_SWITCH_MPEIN_REG_EXT_SIZE    (0x30)
void reg_access_switch_mpein_reg_ext_dump(const struct reg_access_switch_mpein_reg_ext *ptr_struct, FILE *fd);
/* mpir_ext */
void reg_access_switch_mpir_ext_pack(const struct reg_access_switch_mpir_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mpir_ext_unpack(struct reg_access_switch_mpir_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mpir_ext_print(const struct reg_access_switch_mpir_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mpir_ext_size(void);
#define REG_ACCESS_SWITCH_MPIR_EXT_SIZE    (0x10)
void reg_access_switch_mpir_ext_dump(const struct reg_access_switch_mpir_ext *ptr_struct, FILE *fd);
/* mrsr_ext */
void reg_access_switch_mrsr_ext_pack(const struct reg_access_switch_mrsr_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mrsr_ext_unpack(struct reg_access_switch_mrsr_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mrsr_ext_print(const struct reg_access_switch_mrsr_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mrsr_ext_size(void);
#define REG_ACCESS_SWITCH_MRSR_EXT_SIZE    (0x8)
void reg_access_switch_mrsr_ext_dump(const struct reg_access_switch_mrsr_ext *ptr_struct, FILE *fd);
/* msgi_ext */
void reg_access_switch_msgi_ext_pack(const struct reg_access_switch_msgi_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_msgi_ext_unpack(struct reg_access_switch_msgi_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_msgi_ext_print(const struct reg_access_switch_msgi_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_msgi_ext_size(void);
#define REG_ACCESS_SWITCH_MSGI_EXT_SIZE    (0x80)
void reg_access_switch_msgi_ext_dump(const struct reg_access_switch_msgi_ext *ptr_struct, FILE *fd);
/* mspmer_ext */
void reg_access_switch_mspmer_ext_pack(const struct reg_access_switch_mspmer_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mspmer_ext_unpack(struct reg_access_switch_mspmer_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mspmer_ext_print(const struct reg_access_switch_mspmer_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mspmer_ext_size(void);
#define REG_ACCESS_SWITCH_MSPMER_EXT_SIZE    (0x30)
void reg_access_switch_mspmer_ext_dump(const struct reg_access_switch_mspmer_ext *ptr_struct, FILE *fd);
/* mtcq_reg_ext */
void reg_access_switch_mtcq_reg_ext_pack(const struct reg_access_switch_mtcq_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mtcq_reg_ext_unpack(struct reg_access_switch_mtcq_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mtcq_reg_ext_print(const struct reg_access_switch_mtcq_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mtcq_reg_ext_size(void);
#define REG_ACCESS_SWITCH_MTCQ_REG_EXT_SIZE    (0x70)
void reg_access_switch_mtcq_reg_ext_dump(const struct reg_access_switch_mtcq_reg_ext *ptr_struct, FILE *fd);
/* mtecr_ext */
void reg_access_switch_mtecr_ext_pack(const struct reg_access_switch_mtecr_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mtecr_ext_unpack(struct reg_access_switch_mtecr_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mtecr_ext_print(const struct reg_access_switch_mtecr_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mtecr_ext_size(void);
#define REG_ACCESS_SWITCH_MTECR_EXT_SIZE    (0x60)
void reg_access_switch_mtecr_ext_dump(const struct reg_access_switch_mtecr_ext *ptr_struct, FILE *fd);
/* mtsh_reg_ext */
void reg_access_switch_mtsh_reg_ext_pack(const struct reg_access_switch_mtsh_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mtsh_reg_ext_unpack(struct reg_access_switch_mtsh_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mtsh_reg_ext_print(const struct reg_access_switch_mtsh_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mtsh_reg_ext_size(void);
#define REG_ACCESS_SWITCH_MTSH_REG_EXT_SIZE    (0x30)
void reg_access_switch_mtsh_reg_ext_dump(const struct reg_access_switch_mtsh_reg_ext *ptr_struct, FILE *fd);
/* mtzcr_reg_ext */
void reg_access_switch_mtzcr_reg_ext_pack(const struct reg_access_switch_mtzcr_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_mtzcr_reg_ext_unpack(struct reg_access_switch_mtzcr_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_mtzcr_reg_ext_print(const struct reg_access_switch_mtzcr_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_mtzcr_reg_ext_size(void);
#define REG_ACCESS_SWITCH_MTZCR_REG_EXT_SIZE    (0x14)
void reg_access_switch_mtzcr_reg_ext_dump(const struct reg_access_switch_mtzcr_reg_ext *ptr_struct, FILE *fd);
/* pddr_reg_ext */
void reg_access_switch_pddr_reg_ext_pack(const struct reg_access_switch_pddr_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pddr_reg_ext_unpack(struct reg_access_switch_pddr_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pddr_reg_ext_print(const struct reg_access_switch_pddr_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pddr_reg_ext_size(void);
#define REG_ACCESS_SWITCH_PDDR_REG_EXT_SIZE    (0x100)
void reg_access_switch_pddr_reg_ext_dump(const struct reg_access_switch_pddr_reg_ext *ptr_struct, FILE *fd);
/* pguid_reg_ext */
void reg_access_switch_pguid_reg_ext_pack(const struct reg_access_switch_pguid_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pguid_reg_ext_unpack(struct reg_access_switch_pguid_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pguid_reg_ext_print(const struct reg_access_switch_pguid_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pguid_reg_ext_size(void);
#define REG_ACCESS_SWITCH_PGUID_REG_EXT_SIZE    (0x60)
void reg_access_switch_pguid_reg_ext_dump(const struct reg_access_switch_pguid_reg_ext *ptr_struct, FILE *fd);
/* plib_reg_ext */
void reg_access_switch_plib_reg_ext_pack(const struct reg_access_switch_plib_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_plib_reg_ext_unpack(struct reg_access_switch_plib_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_plib_reg_ext_print(const struct reg_access_switch_plib_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_plib_reg_ext_size(void);
#define REG_ACCESS_SWITCH_PLIB_REG_EXT_SIZE    (0x10)
void reg_access_switch_plib_reg_ext_dump(const struct reg_access_switch_plib_reg_ext *ptr_struct, FILE *fd);
/* pllp_reg_ext */
void reg_access_switch_pllp_reg_ext_pack(const struct reg_access_switch_pllp_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pllp_reg_ext_unpack(struct reg_access_switch_pllp_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pllp_reg_ext_print(const struct reg_access_switch_pllp_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pllp_reg_ext_size(void);
#define REG_ACCESS_SWITCH_PLLP_REG_EXT_SIZE    (0x18)
void reg_access_switch_pllp_reg_ext_dump(const struct reg_access_switch_pllp_reg_ext *ptr_struct, FILE *fd);
/* pmaos_reg_ext */
void reg_access_switch_pmaos_reg_ext_pack(const struct reg_access_switch_pmaos_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pmaos_reg_ext_unpack(struct reg_access_switch_pmaos_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pmaos_reg_ext_print(const struct reg_access_switch_pmaos_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pmaos_reg_ext_size(void);
#define REG_ACCESS_SWITCH_PMAOS_REG_EXT_SIZE    (0x10)
void reg_access_switch_pmaos_reg_ext_dump(const struct reg_access_switch_pmaos_reg_ext *ptr_struct, FILE *fd);
/* pmdr_reg_ext */
void reg_access_switch_pmdr_reg_ext_pack(const struct reg_access_switch_pmdr_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pmdr_reg_ext_unpack(struct reg_access_switch_pmdr_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pmdr_reg_ext_print(const struct reg_access_switch_pmdr_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pmdr_reg_ext_size(void);
#define REG_ACCESS_SWITCH_PMDR_REG_EXT_SIZE    (0x48)
void reg_access_switch_pmdr_reg_ext_dump(const struct reg_access_switch_pmdr_reg_ext *ptr_struct, FILE *fd);
/* pmlp_reg_ext */
void reg_access_switch_pmlp_reg_ext_pack(const struct reg_access_switch_pmlp_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_pmlp_reg_ext_unpack(struct reg_access_switch_pmlp_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_pmlp_reg_ext_print(const struct reg_access_switch_pmlp_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_pmlp_reg_ext_size(void);
#define REG_ACCESS_SWITCH_PMLP_REG_EXT_SIZE    (0x40)
void reg_access_switch_pmlp_reg_ext_dump(const struct reg_access_switch_pmlp_reg_ext *ptr_struct, FILE *fd);
/* ppcl_reg_ext */
void reg_access_switch_ppcl_reg_ext_pack(const struct reg_access_switch_ppcl_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_ppcl_reg_ext_unpack(struct reg_access_switch_ppcl_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_ppcl_reg_ext_print(const struct reg_access_switch_ppcl_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_ppcl_reg_ext_size(void);
#define REG_ACCESS_SWITCH_PPCL_REG_EXT_SIZE    (0x1c)
void reg_access_switch_ppcl_reg_ext_dump(const struct reg_access_switch_ppcl_reg_ext *ptr_struct, FILE *fd);
/* reg_access_switch_Nodes */
void reg_access_switch_reg_access_switch_Nodes_pack(const union reg_access_switch_reg_access_switch_Nodes *ptr_struct, u_int8_t *ptr_buff);
void reg_access_switch_reg_access_switch_Nodes_unpack(union reg_access_switch_reg_access_switch_Nodes *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_switch_reg_access_switch_Nodes_print(const union reg_access_switch_reg_access_switch_Nodes *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_switch_reg_access_switch_Nodes_size(void);
#define REG_ACCESS_SWITCH_REG_ACCESS_SWITCH_NODES_SIZE    (0x410)
void reg_access_switch_reg_access_switch_Nodes_dump(const union reg_access_switch_reg_access_switch_Nodes *ptr_struct, FILE *fd);


#ifdef __cplusplus
}
#endif

#endif // REG_ACCESS_SWITCH_LAYOUTS_H
