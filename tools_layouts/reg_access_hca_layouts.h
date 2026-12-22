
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
         *** This file was generated at "2026-12-21 11:11:55"
         *** by:
         ***    > [REDACTED]/adb2pack.py --input adb/prm/hca/ext/reg_access_hca.adb --file-prefix reg_access_hca --prefix reg_access_hca_ --no-adb-utils
         ***/
#ifndef REG_ACCESS_HCA_LAYOUTS_H
#define REG_ACCESS_HCA_LAYOUTS_H


#ifdef __cplusplus
extern "C" {
#endif

#include "adb_to_c_utils.h"
struct reg_access_hca_configuration_item_type_class_file_ext {
	/* access: INDEX */
	u_int32_t parameter_index;
	/* access: INDEX */
	u_int8_t type_class;
};

struct reg_access_hca_configuration_item_type_class_global_ext {
	/* access: INDEX */
	u_int32_t parameter_index;
	/* access: INDEX */
	u_int8_t type_class;
};

struct reg_access_hca_configuration_item_type_class_host_ext {
	/* access: INDEX */
	u_int32_t parameter_index;
	/* access: INDEX */
	u_int8_t type_class;
};

struct reg_access_hca_configuration_item_type_class_log_ext {
	/* access: INDEX */
	u_int32_t parameter_index;
	/* access: INDEX */
	u_int8_t type_class;
};

struct reg_access_hca_configuration_item_type_class_module_ext {
	/* access: INDEX */
	u_int16_t parameter_index;
	/* access: INDEX */
	u_int16_t module_index;
	/* access: INDEX */
	u_int8_t type_class;
};

struct reg_access_hca_configuration_item_type_class_multi_instance_ext {
	/* access: INDEX */
	u_int16_t parameter_index;
	/* access: INDEX */
	u_int8_t type_class;
};

struct reg_access_hca_configuration_item_type_class_per_host_pf_ext {
	/* access: INDEX */
	u_int16_t parameter_index;
	/* access: INDEX */
	u_int8_t pf_index;
	/* access: INDEX */
	u_int8_t host_id;
	/* access: INDEX */
	u_int8_t type_class;
};

struct reg_access_hca_configuration_item_type_class_physical_port_ext {
	/* access: INDEX */
	u_int16_t parameter_index;
	/* access: INDEX */
	u_int8_t port;
	/* access: INDEX */
	u_int8_t type_class;
};

struct reg_access_hca_date_time_layout_ext {
	/* access: RW */
	u_int8_t hours;
	/* access: RW */
	u_int8_t minutes;
	/* access: RW */
	u_int8_t seconds;
	/* access: RW */
	u_int8_t day;
	/* access: RW */
	u_int8_t month;
	/* access: RW */
	u_int16_t year;
};

struct reg_access_hca_mcqi_dpa_metadata_ext {
	/* access: RO */
	u_int8_t subtype;
	/* access: RO */
	u_int8_t type;
	/* access: RO */
	u_int8_t version;
	/* access: RO */
	u_int16_t length;
	/* access: RO */
	u_int32_t dpa_app_version;
	/* access: RO */
	u_int32_t dpa_os_api_version;
	/* access: RO */
	u_int32_t dpa_fw_api_version;
	/* access: RO */
	u_int32_t dpa_app_uuid[4];
	/* access: RO */
	u_int32_t dpa_app_description_string[8];
};

struct reg_access_hca_MRFV_CVB_ext {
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

struct reg_access_hca_MRFV_ECID_ext {
	/* access: RO */
	u_int32_t ecid[3];
};

struct reg_access_hca_MRFV_PVS_MAIN_ext {
	/* access: RO */
	u_int8_t pvs_main_data;
};

struct reg_access_hca_MRFV_PVS_TILE_ext {
	/* access: RO */
	u_int8_t pvs_tile_data;
};

struct reg_access_hca_MRFV_RAW_AND_VALUE_ext {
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

struct reg_access_hca_MRFV_ULT_ext {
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

struct reg_access_hca_MRSV_CX_7_Value_ext {
	/* access: RO */
	u_int8_t disable_inband_recovery;
	/* access: RO */
	u_int8_t primary_is_pcore1;
	/* access: RO */
	u_int8_t two_p_core_active;
	/* access: RO */
	u_int8_t socket_direct;
	/* access: RO */
	u_int8_t pci_reversal;
	/* access: RO */
	u_int8_t pci_partition_1;
	/* access: RO */
	u_int8_t pci_partition_0;
	/* access: RO */
	u_int8_t osc_freq_1;
	/* access: RO */
	u_int8_t osc_freq_0;
	/* access: RO */
	u_int8_t core_bypass_n;
	/* access: RO */
	u_int8_t fnp;
	/* access: RO */
	u_int32_t straps_mask;
};

union reg_access_hca_config_item_type_auto_ext {
	/* access: RW */
	struct reg_access_hca_configuration_item_type_class_file_ext configuration_item_type_class_file_ext;
	/* access: RW */
	struct reg_access_hca_configuration_item_type_class_global_ext configuration_item_type_class_global_ext;
	/* access: RW */
	struct reg_access_hca_configuration_item_type_class_host_ext configuration_item_type_class_host_ext;
	/* access: RW */
	struct reg_access_hca_configuration_item_type_class_log_ext configuration_item_type_class_log_ext;
	/* access: RW */
	struct reg_access_hca_configuration_item_type_class_module_ext configuration_item_type_class_module_ext;
	/* access: RW */
	struct reg_access_hca_configuration_item_type_class_multi_instance_ext configuration_item_type_class_multi_instance_ext;
	/* access: RW */
	struct reg_access_hca_configuration_item_type_class_per_host_pf_ext configuration_item_type_class_per_host_pf_ext;
	/* access: RW */
	struct reg_access_hca_configuration_item_type_class_physical_port_ext configuration_item_type_class_physical_port_ext;
};

struct reg_access_hca_mcqi_activation_method_ext {
	/* access: RO */
	u_int8_t all_hosts_sync;
	/* access: RO */
	u_int8_t auto_activate;
	/* access: RO */
	u_int8_t pending_fw_reset;
	/* access: RO */
	u_int8_t pending_server_reboot;
	/* access: RO */
	u_int8_t pending_server_dc_power_cycle;
	/* access: RO */
	u_int8_t pending_server_ac_power_cycle;
	/* access: RO */
	u_int8_t self_activation;
};

struct reg_access_hca_mcqi_cap_ext {
	/* access: RO */
	u_int32_t supported_info_bitmask;
	/* access: RO */
	u_int32_t component_size;
	/* access: RO */
	u_int32_t max_component_size;
	/* access: RO */
	u_int16_t mcda_max_write_size;
	/* access: RO */
	u_int8_t log_mcda_word_size;
	/* access: RW */
	u_int8_t match_base_guid_mac;
	/* access: RW */
	u_int8_t check_user_timestamp;
	/* access: RW */
	u_int8_t match_psid;
	/* access: RW */
	u_int8_t match_chip_id;
	/* access: RW */
	u_int8_t signed_updates_only;
	/* access: RO */
	u_int8_t rd_en;
};

struct reg_access_hca_mcqi_clock_source_properties_ext {
	/* access: RO */
	u_int8_t image_version_minor;
	/* access: RO */
	u_int8_t image_version_major;
	/* access: RO */
	u_int8_t vendor_id;
};

struct reg_access_hca_mcqi_dpa_apps_info_ext {
	/* access: RO */
	u_int8_t total_number_of_entries;
	/* access: RO */
	u_int8_t version;
	/* access: RO */
	struct reg_access_hca_mcqi_dpa_metadata_ext dpa_app_metadata;
};

struct reg_access_hca_mcqi_linkx_properties_ext {
	/* access: RO */
	u_int8_t fw_image_status_bitmap;
	/* access: RO */
	u_int8_t fw_image_info_bitmap;
	/* access: RO */
	u_int8_t image_a_minor;
	/* access: RO */
	u_int8_t image_a_major;
	/* access: RO */
	u_int16_t image_a_subminor;
	/* access: RO */
	u_int8_t image_b_minor;
	/* access: RO */
	u_int8_t image_b_major;
	/* access: RO */
	u_int16_t image_b_subminor;
	/* access: RO */
	u_int8_t factory_image_minor;
	/* access: RO */
	u_int8_t factory_image_major;
	/* access: RO */
	u_int16_t factory_image_subminor;
	/* access: RO */
	u_int8_t management_interface_protocol;
	/* access: RO */
	u_int8_t activation_type;
	/* access: RO */
	u_int8_t abnormal_fw_indication;
	/* access: RO */
	u_int16_t vendor_sn;
	/* access: RO */
	u_int8_t fw_support_options;
	/* access: RO */
	u_int8_t fw_support_details;
	/* access: RO */
	u_int8_t load_management_compliance;
	/* access: RO */
	u_int8_t load_management_feature_support;
	/* access: RO */
	u_int32_t image_a_extra_string[8];
	/* access: RO */
	u_int32_t image_b_extra_string[8];
};

struct reg_access_hca_mcqi_version_ext {
	/* access: RW */
	u_int8_t version_string_length;
	/* access: RW */
	u_int8_t user_defined_time_valid;
	/* access: RW */
	u_int8_t build_time_valid;
	/* access: RW */
	u_int32_t version;
	/* access: RW */
	struct reg_access_hca_date_time_layout_ext build_time;
	/* access: RW */
	struct reg_access_hca_date_time_layout_ext user_defined_time;
	/* access: RW */
	u_int32_t build_tool_version;
	/* access: RW */
	u_int8_t version_string[92];
};

struct reg_access_hca_nic_cap_ext_dpa_cap_ext {
	/* access: RO */
	u_int16_t max_num_dpa_eug;
	/* access: RO */
	u_int16_t max_num_dpa_eu;
	/* access: RO */
	u_int16_t max_num_dpa_eu_partition;
	/* access: RO */
	u_int16_t max_num_dpa_eu_per_group;
	/* access: RO */
	u_int8_t dpa_perf_sample_type;
	/* access: RO */
	u_int16_t max_num_partition_vhca_id;
	/* access: RO */
	u_int8_t nic_dpa_self_host_app_mgmt;
	/* access: RO */
	u_int8_t process_perf_cnt;
	/* access: RO */
	u_int16_t dpa_self_host_app_action;
};

struct reg_access_hca_ptys_ext_proto_ib_admin_ext {
	/* access: RW */
	u_int32_t ext_proto_ib;
};

struct reg_access_hca_ptys_ext_proto_ib_cap_oper_ext {
	/* access: RO */
	u_int32_t ext_proto_ib;
};

struct reg_access_hca_ptys_ext_proto_nvlink_admin_ext {
	/* access: RW */
	u_int32_t ext_proto_nvlink;
};

struct reg_access_hca_ptys_ext_proto_nvlink_cap_oper_ext {
	/* access: RO */
	u_int32_t ext_proto_nvlink;
};

struct reg_access_hca_rom_version_ext {
	/* access: RO */
	u_int16_t build;
	/* access: RO */
	u_int8_t minor;
	/* access: RO */
	u_int8_t major;
};

union reg_access_hca_MRFV_data_auto_ext {
	/* access: RW */
	struct reg_access_hca_MRFV_CVB_ext MRFV_CVB_ext;
	/* access: RW */
	struct reg_access_hca_MRFV_ECID_ext MRFV_ECID_ext;
	/* access: RW */
	struct reg_access_hca_MRFV_PVS_MAIN_ext MRFV_PVS_MAIN_ext;
	/* access: RW */
	struct reg_access_hca_MRFV_PVS_TILE_ext MRFV_PVS_TILE_ext;
	/* access: RW */
	struct reg_access_hca_MRFV_RAW_AND_VALUE_ext MRFV_RAW_AND_VALUE_ext;
	/* access: RW */
	struct reg_access_hca_MRFV_ULT_ext MRFV_ULT_ext;
};

union reg_access_hca_MRSV_data_auto_ext {
	/* access: RW */
	struct reg_access_hca_MRSV_CX_7_Value_ext MRSV_CX_7_Value_ext;
};

struct reg_access_hca_config_item_ext {
	/* access: RW */
	u_int16_t length;
	/* access: INDEX */
	u_int8_t host_id_valid;
	/* access: RW */
	u_int8_t version;
	/* access: RO */
	u_int8_t writer_id;
	/* access: INDEX */
	u_int8_t access_mode;
	/* access: RW */
	u_int8_t rd_en;
	/* access: RW */
	u_int8_t ovr_en;
	/* access: RO */
	u_int8_t priority;
	/* access: INDEX */
	union reg_access_hca_config_item_type_auto_ext type;
};

struct reg_access_hca_default_timeout_ext {
	/* access: RO */
	u_int32_t to_value;
	/* access: RO */
	u_int8_t to_multiplier;
};

struct reg_access_hca_diagnostic_cntr_layout {
	/* access: RW */
	u_int16_t counter_id;
	/* access: RW */
	u_int8_t sync;
};

struct reg_access_hca_lane_2_module_mapping_ext {
	/* access: RW */
	u_int8_t module;
	/* access: RW */
	u_int8_t slot_index;
	/* access: RW */
	u_int8_t tx_lane;
	/* access: RW */
	u_int8_t rx_lane;
	/* access: RO */
	u_int8_t mode_b_map;
};

union reg_access_hca_mcqi_reg_data_auto_ext {
	/* access: RW */
	struct reg_access_hca_mcqi_activation_method_ext mcqi_activation_method_ext;
	/* access: RW */
	struct reg_access_hca_mcqi_cap_ext mcqi_cap_ext;
	/* access: RW */
	struct reg_access_hca_mcqi_clock_source_properties_ext mcqi_clock_source_properties_ext;
	/* access: RW */
	struct reg_access_hca_mcqi_dpa_apps_info_ext mcqi_dpa_apps_info_ext;
	/* access: RW */
	struct reg_access_hca_mcqi_linkx_properties_ext mcqi_linkx_properties_ext;
	/* access: RW */
	struct reg_access_hca_mcqi_version_ext mcqi_version_ext;
};

struct reg_access_hca_mgir_dev_info_ext {
	/* access: RO */
	u_int8_t dev_branch_tag[28];
};

struct reg_access_hca_mgir_fw_info_ext {
	/* access: RO */
	u_int8_t sub_minor;
	/* access: RO */
	u_int8_t minor;
	/* access: RO */
	u_int8_t major;
	/* access: RO */
	u_int8_t secured;
	/* access: RO */
	u_int8_t signed_fw;
	/* access: RO */
	u_int8_t debug;
	/* access: RO */
	u_int8_t dev;
	/* access: RO */
	u_int8_t string_tlv;
	/* access: RO */
	u_int8_t dev_sc;
	/* access: RO */
	u_int8_t index_tlv;
	/* access: RO */
	u_int32_t build_id;
	/* access: RO */
	u_int16_t year;
	/* access: RO */
	u_int8_t day;
	/* access: RO */
	u_int8_t month;
	/* access: RO */
	u_int16_t hour;
	/* access: RO */
	u_int8_t BKV_sub_minor;
	/* access: RO */
	u_int8_t BKV_minor;
	/* access: RO */
	u_int8_t BKV_major;
	/* access: RO */
	u_int8_t psid[16];
	/* access: RO */
	u_int32_t ini_file_version;
	/* access: RO */
	u_int32_t extended_major;
	/* access: RO */
	u_int32_t extended_minor;
	/* access: RO */
	u_int32_t extended_sub_minor;
	/* access: RO */
	u_int16_t isfu_major;
	/* access: RO */
	u_int16_t disabled_tiles_bitmap;
	/* access: RO */
	u_int8_t life_cycle;
	/* access: RO */
	u_int8_t sec_boot;
	/* access: RO */
	u_int8_t encryption;
	/* access: RO */
	u_int8_t life_cycle_msb;
	/* access: RO */
	u_int8_t num_mctp_ports;
	/* access: RO */
	u_int8_t dev_state;
	/* access: RO */
	u_int8_t issu_able;
	/* access: RO */
	u_int8_t pds;
	/* access: RO */
	u_int8_t ec_offload_engine_disabled;
	/* access: RO */
	u_int8_t dev_counter;
	/* access: RO */
	u_int8_t BKV_clm_sub_minor;
	/* access: RO */
	u_int8_t BKV_clm_minor;
	/* access: RO */
	u_int8_t BKV_clm_major;
	/* access: RO */
	u_int16_t pci_major;
	/* access: RO */
	u_int8_t pci_minor;
};

struct reg_access_hca_mgir_hardware_info_ext {
	/* access: RO */
	u_int16_t device_id;
	/* access: RO */
	u_int16_t device_hw_revision;
	/* access: RO */
	u_int8_t pvs;
	/* access: RO */
	u_int8_t technology;
	/* access: RO */
	u_int16_t num_ports;
	/* access: RO */
	u_int16_t hw_dev_id;
	/* access: RO */
	u_int8_t module_master_fw_default;
	/* access: RO */
	u_int8_t board_ga;
	/* access: RO */
	u_int8_t cpo_indication;
	/* access: RO */
	u_int8_t ga_valid;
	/* access: RO */
	u_int8_t development;
	/* access: RO */
	u_int8_t pci_switch_only_mode;
	/* access: RO */
	u_int16_t manufacturing_base_mac_47_32;
	/* access: RO */
	u_int8_t ga;
	/* access: RO */
	u_int8_t chip_type;
	/* access: RO */
	u_int32_t manufacturing_base_mac_31_0;
	/* access: RO */
	u_int32_t uptime;
};

struct reg_access_hca_mgir_sw_info_ext {
	/* access: RO */
	u_int8_t sub_minor;
	/* access: RO */
	u_int8_t minor;
	/* access: RO */
	u_int8_t major;
	/* access: RO */
	u_int8_t rom3_type;
	/* access: RO */
	u_int8_t rom3_arch;
	/* access: RO */
	u_int8_t rom2_type;
	/* access: RO */
	u_int8_t rom2_arch;
	/* access: RO */
	u_int8_t rom1_type;
	/* access: RO */
	u_int8_t rom1_arch;
	/* access: RO */
	u_int8_t rom0_type;
	/* access: RO */
	u_int8_t rom0_arch;
	/* access: RO */
	struct reg_access_hca_rom_version_ext rom0_version;
	/* access: RO */
	struct reg_access_hca_rom_version_ext rom1_version;
	/* access: RO */
	struct reg_access_hca_rom_version_ext rom2_version;
	/* access: RO */
	struct reg_access_hca_rom_version_ext rom3_version;
};

union reg_access_hca_nic_cap_ext_reg_cap_data_auto_ext {
	/* access: RW */
	struct reg_access_hca_nic_cap_ext_dpa_cap_ext nic_cap_ext_dpa_cap_ext;
};

union reg_access_hca_ptys_reg_ext_ib_proto_admin_auto_ext {
	/* access: RW */
	struct reg_access_hca_ptys_ext_proto_ib_admin_ext ptys_ext_proto_ib_admin_ext;
	/* access: RW */
	struct reg_access_hca_ptys_ext_proto_nvlink_admin_ext ptys_ext_proto_nvlink_admin_ext;
};

union reg_access_hca_ptys_reg_ext_ib_proto_cap_auto_ext {
	/* access: RW */
	struct reg_access_hca_ptys_ext_proto_ib_cap_oper_ext ptys_ext_proto_ib_cap_oper_ext;
	/* access: RW */
	struct reg_access_hca_ptys_ext_proto_nvlink_cap_oper_ext ptys_ext_proto_nvlink_cap_oper_ext;
};

union reg_access_hca_ptys_reg_ext_ib_proto_oper_auto_ext {
	/* access: RW */
	struct reg_access_hca_ptys_ext_proto_ib_cap_oper_ext ptys_ext_proto_ib_cap_oper_ext;
	/* access: RW */
	struct reg_access_hca_ptys_ext_proto_nvlink_cap_oper_ext ptys_ext_proto_nvlink_cap_oper_ext;
};

struct reg_access_hca_string_db_parameters_ext {
	/* access: RO */
	u_int32_t string_db_base_address;
	/* access: RO */
	u_int32_t string_db_size;
};

struct reg_access_hca_uint64 {
	/* access: RW */
	u_int64_t uint64;
};

struct reg_access_hca_MRFV_ext {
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
	union reg_access_hca_MRFV_data_auto_ext data;
};

struct reg_access_hca_MRSV_ext {
	/* access: RO */
	u_int8_t ssid;
	/* access: RO */
	u_int8_t v;
	/* access: RO */
	union reg_access_hca_MRSV_data_auto_ext data;
};

struct reg_access_hca_debug_cap {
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
	struct reg_access_hca_diagnostic_cntr_layout *diagnostic_counter;
};

struct reg_access_hca_dtor_reg_ext {
	/* access: RO */
	struct reg_access_hca_default_timeout_ext PCIE_TOGGLE_TO;
	/* access: RO */
	struct reg_access_hca_default_timeout_ext HEALTH_POLL_TO;
	/* access: RO */
	struct reg_access_hca_default_timeout_ext FULL_CRDUMP_TO;
	/* access: RO */
	struct reg_access_hca_default_timeout_ext FW_RESET_TO;
	/* access: RO */
	struct reg_access_hca_default_timeout_ext FLUSH_ON_ERR_TO;
	/* access: RO */
	struct reg_access_hca_default_timeout_ext PCI_SYNC_UPDATE_TO;
	/* access: RO */
	struct reg_access_hca_default_timeout_ext TEAR_DOWN_TO;
	/* access: RO */
	struct reg_access_hca_default_timeout_ext FSM_REACTIVATE_TO;
	/* access: RO */
	struct reg_access_hca_default_timeout_ext RECLAIM_PAGES_TO;
	/* access: RO */
	struct reg_access_hca_default_timeout_ext RECLAIM_VFS_PAGES_TO;
	/* access: RO */
	struct reg_access_hca_default_timeout_ext DRIVER_UNLOAD_AND_RESET_TO;
	/* access: RW */
	struct reg_access_hca_default_timeout_ext EMBEDDED_CPU_OS_SHUTDOWN_TO;
};

struct reg_access_hca_mcam_reg_ext {
	/* access: INDEX */
	u_int8_t access_reg_group;
	/* access: INDEX */
	u_int8_t feature_group;
	/* access: RO */
	u_int32_t mng_access_reg_cap_mask[4];
	/* access: RO */
	u_int32_t mng_feature_cap_mask[4];
};

struct reg_access_hca_mcc_reg_ext {
	/* access: RW */
	u_int8_t instruction;
	/* access: RW */
	u_int8_t activation_delay_sec;
	/* access: RO */
	u_int16_t time_elapsed_since_last_cmd;
	/* access: INDEX */
	u_int16_t component_index;
	/* access: RW */
	u_int32_t update_handle;
	/* access: RW */
	u_int8_t retry_on_error;
	/* access: RW */
	u_int8_t no_stop_on_error;
	/* access: WO */
	u_int8_t auto_update;
	/* access: RO */
	u_int8_t control_state;
	/* access: RO */
	u_int8_t error_count;
	/* access: RO */
	u_int8_t error_code;
	/* access: RO */
	u_int8_t control_progress;
	/* access: RO */
	u_int8_t handle_owner_host_id;
	/* access: RO */
	u_int8_t handle_owner_type;
	/* access: WO */
	u_int32_t component_size;
	/* access: INDEX */
	u_int8_t device_type;
	/* access: RO */
	u_int8_t warning_code;
	/* access: INDEX */
	u_int16_t device_index;
	/* access: RW */
	u_int16_t device_index_size;
	/* access: RO */
	u_int16_t rejected_device_index;
	/* access: RO */
	u_int32_t component_specific_err_code;
};

struct reg_access_hca_mcda_reg_ext {
	/* access: RW */
	u_int32_t update_handle;
	/* access: RW */
	u_int32_t offset;
	/* access: RW */
	u_int16_t size;
	/* access: RW */
	u_int32_t data[32];
};

struct reg_access_hca_mcqi_reg_ext {
	/* access: INDEX */
	u_int16_t component_index;
	/* access: INDEX */
	u_int16_t device_index;
	/* access: INDEX */
	u_int8_t read_pending_component;
	/* access: INDEX */
	u_int8_t device_type;
	/* access: INDEX */
	u_int8_t info_type;
	/* access: RO */
	u_int32_t info_size;
	/* access: INDEX */
	u_int32_t offset;
	/* access: INDEX */
	u_int16_t data_size;
	/* access: RO */
	union reg_access_hca_mcqi_reg_data_auto_ext data;
};

struct reg_access_hca_mcqs_reg_ext {
	/* access: INDEX */
	u_int16_t component_index;
	/* access: INDEX */
	u_int16_t device_index;
	/* access: RO */
	u_int8_t component_not_supported;
	/* access: RO */
	u_int8_t last_index_flag;
	/* access: RO */
	u_int16_t identifier;
	/* access: RO */
	u_int8_t component_update_state;
	/* access: RO */
	u_int8_t component_status;
	/* access: RO */
	u_int8_t progress;
	/* access: INDEX */
	u_int8_t device_type;
	/* access: RO */
	u_int8_t last_update_state_changer_host_id;
	/* access: RO */
	u_int8_t last_update_state_changer_type;
};

struct reg_access_hca_mdir_reg_ext {
	/* access: RO */
	u_int32_t device_id[8];
};

struct reg_access_hca_mfba_reg_ext {
	/* access: INDEX */
	u_int8_t fs;
	/* access: RO */
	u_int8_t add_cap_32b;
	/* access: OP */
	u_int16_t size;
	/* access: INDEX */
	u_int32_t address;
	/* access: RW */
	u_int32_t data[64];
};

struct reg_access_hca_mfbe_reg_ext {
	/* access: INDEX */
	u_int8_t fs;
	/* access: WO */
	u_int8_t bulk_64kb_erase;
	/* access: WO */
	u_int8_t bulk_32kb_erase;
	/* access: RO */
	u_int8_t add_cap_32b;
	/* access: INDEX */
	u_int32_t address;
};

struct reg_access_hca_mfpa_reg_ext {
	/* access: INDEX */
	u_int8_t fs;
	/* access: RO */
	u_int8_t add_cap_32b;
	/* access: RW */
	u_int32_t boot_address;
	/* access: RO */
	u_int8_t flash_num;
	/* access: RO */
	u_int8_t sub_sector_wrp_en;
	/* access: RO */
	u_int8_t sector_wrp_en;
	/* access: RO */
	u_int8_t bulk_64kb_erase_en;
	/* access: RO */
	u_int8_t bulk_32kb_erase_en;
	/* access: RO */
	u_int8_t wip;
	/* access: RO */
	u_int32_t jedec_id;
	/* access: RO */
	u_int16_t sector_size;
	/* access: RO */
	u_int8_t block_alignment;
	/* access: RO */
	u_int8_t block_size;
	/* access: RO */
	u_int32_t capability_mask;
};

struct reg_access_hca_mfrl_reg_ext {
	/* access: RW */
	u_int8_t reset_trigger;
	/* access: RO */
	u_int8_t reset_type;
	/* access: RO */
	u_int8_t reset_state;
	/* access: RW */
	u_int8_t pci_reset_req_method;
	/* access: RW */
	u_int8_t rst_type_sel;
	/* access: WO */
	u_int8_t pci_sync_for_fw_update_resp;
	/* access: RW */
	u_int8_t pci_sync_for_fw_update_start;
	/* access: RO */
	u_int8_t pci_rescan_required;
};

struct reg_access_hca_mfsv_reg_ext {
	/* access: RW */
	u_int8_t efuses_prog_en;
	/* access: RO */
	u_int8_t fw_sec_ver_stat;
	/* access: RO */
	u_int8_t efuses_prog_method;
	/* access: RW */
	u_int8_t revoke_efuse_prog;
	/* access: RO */
	u_int8_t pending_efuse_prog;
	/* access: RO */
	u_int8_t fuse_failure;
	/* access: INDEX */
	u_int8_t index;
	/* access: RO */
	u_int32_t img_sec_ver;
	/* access: RO */
	u_int32_t efuses_sec_ver;
};

struct reg_access_hca_mgir_ext {
	/* access: RW */
	struct reg_access_hca_mgir_hardware_info_ext hw_info;
	/* access: RW */
	struct reg_access_hca_mgir_fw_info_ext fw_info;
	/* access: RW */
	struct reg_access_hca_mgir_sw_info_ext sw_info;
	/* access: RW */
	struct reg_access_hca_mgir_dev_info_ext dev_info;
};

struct reg_access_hca_misoc_reg_ext {
	/* access: INDEX */
	u_int8_t type;
	/* access: INDEX */
	u_int8_t query_pending;
	/* access: RO */
	u_int8_t query_not_available;
	/* access: RO */
	u_int8_t version[256];
};

struct reg_access_hca_mmdio_ext {
	/* access: WO */
	u_int8_t operation;
	/* access: WO */
	u_int8_t clause;
	/* access: INDEX */
	u_int8_t mdio_index;
	/* access: RW */
	u_int8_t reg_adr;
	/* access: RW */
	u_int8_t phy_adr;
	/* access: RW */
	u_int16_t data;
	/* access: RW */
	u_int16_t address;
};

struct reg_access_hca_mmhi_reg_ext {
	/* access: RO */
	u_int8_t host_number;
	/* access: RO */
	u_int16_t host_en;
};

struct reg_access_hca_mnvdi_reg_ext {
	/* access: RW */
	struct reg_access_hca_config_item_ext configuration_item_header;
};

struct reg_access_hca_mnvgc_reg_ext {
	/* access: RO */
	u_int8_t nvda_read_factory_settings;
	/* access: RO */
	u_int8_t nvda_read_current_settings;
	/* access: RO */
	u_int8_t priv_nv_other_host;
};

struct reg_access_hca_mnvia_reg_ext {
	/* access: WO */
	u_int8_t target;
	/* access: RW */
	u_int8_t writer_id;
};

struct reg_access_hca_mnvqc_reg_ext {
	/* access: INDEX */
	u_int32_t type;
	/* access: RO */
	u_int8_t support_rd;
	/* access: RO */
	u_int8_t support_wr;
	/* access: RO */
	u_int8_t version;
	/* access: INDEX */
	u_int8_t host_id_valid;
};

struct reg_access_hca_mpcir_ext {
	/* access: OP */
	u_int8_t all;
	/* access: OP */
	u_int8_t ports;
	/* access: RO */
	u_int8_t ports_stat;
};

struct reg_access_hca_mpegc_reg_ext {
	/* access: INDEX */
	u_int8_t node;
	/* access: INDEX */
	u_int8_t pcie_index;
	/* access: INDEX */
	u_int8_t depth;
	/* access: INDEX */
	u_int8_t DPNv;
	/* access: WO */
	u_int16_t field_select;
	/* access: RW */
	u_int8_t tx_lossy_overflow_oper;
	/* access: RW */
	u_int8_t segment_base;
	/* access: RW */
	u_int8_t segment_valid;
	/* access: RW */
	u_int8_t mark_cnp;
	/* access: RW */
	u_int8_t mark_cqe;
	/* access: RW */
	u_int8_t tx_overflow_sense;
	/* access: RW */
	u_int8_t outbound_stalled_writes_th;
	/* access: RW */
	u_int8_t outbound_stalled_reads_th;
	/* access: RW */
	u_int8_t operation;
	/* access: RO */
	u_int8_t status;
};

struct reg_access_hca_mpein_reg_ext {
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

struct reg_access_hca_mpir_ext {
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
	u_int8_t sd_group;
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

struct reg_access_hca_mpqd_reg_ext {
	/* access: INDEX */
	u_int8_t node;
	/* access: INDEX */
	u_int8_t pcie_index;
	/* access: INDEX */
	u_int8_t depth;
	/* access: INDEX */
	u_int8_t DPNv;
	/* access: RO */
	u_int8_t requester_pcie_index;
	/* access: RO */
	u_int8_t max_valid_pcie_index;
	/* access: RO */
	u_int8_t max_exist_depth;
	/* access: RO */
	u_int8_t is_internal;
	/* access: RO */
	u_int8_t number_of_nodes;
	/* access: RO */
	u_int8_t node_phy;
	/* access: RO */
	u_int8_t parallel_link_num;
	/* access: RO */
	u_int8_t link_type_mask;
	/* access: RO */
	u_int8_t valid_index;
	/* access: RW */
	u_int8_t valid_node;
	/* access: RO */
	u_int8_t DSP_node;
	/* access: RO */
	u_int8_t parent_node_number;
};

struct reg_access_hca_mqis_reg_ext {
	/* access: INDEX */
	u_int8_t info_type;
	/* access: RO */
	u_int16_t info_length;
	/* access: RW */
	u_int16_t read_length;
	/* access: INDEX */
	u_int16_t read_offset;
	/* access: RO */
	u_int8_t info_string[8];
};

struct reg_access_hca_mroq_ext {
	/* access: RO */
	u_int8_t reset_trigger;
	/* access: INDEX */
	u_int8_t reset_type;
	/* access: RO */
	u_int8_t query_is_valid;
	/* access: RO */
	u_int8_t pci_sync_for_fw_update_start;
	/* access: RO */
	u_int8_t pci_reset_req_method;
};

struct reg_access_hca_mrsi_ext {
	/* access: INDEX */
	u_int8_t device;
	/* access: RO */
	u_int8_t reset_reason;
	/* access: RO */
	u_int64_t crts;
	/* access: RO */
	u_int8_t ecos;
};

struct reg_access_hca_mtcap_ext {
	/* access: RO */
	u_int8_t sensor_count;
	/* access: INDEX */
	u_int8_t slot_index;
	/* access: RO */
	u_int8_t internal_sensor_count;
	/* access: RO */
	u_int64_t sensor_map;
};

struct reg_access_hca_mtdc_ext {
	/* access: RW */
	u_int8_t tracer_limit_en;
	/* access: RW */
	u_int32_t tlb_addr_msb;
	/* access: RW */
	u_int32_t tlb_addr_lsb;
	/* access: RO */
	u_int32_t hw_pointer;
	/* access: RW */
	u_int32_t sw_pointer;
};

struct reg_access_hca_mteim_reg_ext {
	/* access: RO */
	u_int8_t cap_core_tile;
	/* access: RO */
	u_int8_t cap_core_main;
	/* access: RO */
	u_int8_t cap_core_dpa;
	/* access: RO */
	u_int8_t cap_num_of_tile;
	/* access: RO */
	u_int8_t type_core_tile;
	/* access: RO */
	u_int8_t type_core_main;
	/* access: RO */
	u_int8_t type_core_dpa;
	/* access: RO */
	u_int8_t is_phy_uc_supported;
	/* access: RO */
	u_int8_t is_dwsn_msb_supported;
	/* access: RO */
	u_int8_t first_dpa_core_event_id;
	/* access: RO */
	u_int8_t first_main_core_event_id;
	/* access: RO */
	u_int8_t first_tile_core_event_id[8];
};

struct reg_access_hca_mtie_ext {
	/* access: OP */
	u_int8_t enable_all;
	/* access: RW */
	u_int16_t log_delay;
	/* access: RW */
	u_int32_t source_id_bitmask[8];
};

struct reg_access_hca_mtim_ext {
	/* access: RW */
	u_int8_t log_level;
	/* access: RW */
	u_int32_t log_bit_mask;
};

struct reg_access_hca_mtmp_ext {
	/* access: INDEX */
	u_int16_t sensor_index;
	/* access: INDEX */
	u_int8_t slot_index;
	/* access: INDEX */
	u_int8_t asic_index;
	/* access: INDEX */
	u_int8_t ig;
	/* access: INDEX */
	u_int8_t i;
	/* access: RO */
	u_int16_t temperature;
	/* access: RO */
	u_int16_t max_temperature;
	/* access: OP */
	u_int8_t sdme;
	/* access: OP */
	u_int8_t weme;
	/* access: OP */
	u_int8_t mtr;
	/* access: RW */
	u_int8_t mte;
	/* access: RW */
	u_int16_t temperature_threshold_hi;
	/* access: RW */
	u_int8_t sdee;
	/* access: RW */
	u_int8_t tee;
	/* access: RW */
	u_int16_t temperature_threshold_lo;
	/* access: RO */
	u_int32_t sensor_name_hi;
	/* access: RO */
	u_int32_t sensor_name_lo;
};

struct reg_access_hca_mtrc_cap_reg_ext {
	/* access: RO */
	u_int8_t num_string_db;
	/* access: RO */
	u_int8_t trc_ver;
	/* access: RO */
	u_int8_t trace_to_memory;
	/* access: RW */
	u_int8_t trace_owner;
	/* access: RO */
	u_int8_t num_string_trace;
	/* access: RO */
	u_int8_t first_string_trace;
	/* access: RO */
	u_int8_t log_max_trace_buffer_size;
	/* access: RO */
	u_int8_t tracer_capabilities;
	/* access: RO */
	struct reg_access_hca_string_db_parameters_ext string_db_param[8];
};

struct reg_access_hca_mtrc_conf_reg_ext {
	/* access: RW */
	u_int8_t trace_mode;
	/* access: RW */
	u_int8_t log_trace_buffer_size;
	/* access: RW */
	u_int32_t trace_mkey;
};

struct reg_access_hca_mtrc_ctrl_reg_ext {
	/* access: WO */
	u_int16_t modify_field_select;
	/* access: OP */
	u_int8_t slcg_cmd;
	/* access: WO */
	u_int8_t arm_event;
	/* access: RW */
	u_int8_t trace_status;
	/* access: RO */
	u_int32_t current_timestamp_52_32;
	/* access: RO */
	u_int32_t current_timestamp_31_0;
};

struct reg_access_hca_mtrc_stdb_reg_ext {
	/* access: INDEX */
	u_int32_t read_size;
	/* access: INDEX */
	u_int8_t string_db_index;
	/* access: INDEX */
	u_int32_t start_offset;
	/* access: RO */
	u_int32_t *string_db_data;
};

struct reg_access_hca_nic_cap_ext_reg_ext {
	/* access: INDEX */
	u_int16_t cap_group;
	/* access: RO */
	union reg_access_hca_nic_cap_ext_reg_cap_data_auto_ext cap_data;
};

struct reg_access_hca_nic_dpa_eu_partition_reg_ext {
	/* access: INDEX */
	u_int16_t eu_partition_id;
	/* access: WO */
	u_int8_t operation;
	/* access: RW */
	u_int32_t modify_field_select;
	/* access: RW */
	u_int16_t max_num_eug;
	/* access: RW */
	u_int8_t num_vhca_id;
	/* access: RW */
	u_int32_t member_mask[32];
	/* access: RW */
	u_int16_t vhca_id[256];
};

struct reg_access_hca_nic_dpa_eug_reg_ext {
	/* access: INDEX */
	u_int16_t eug_id;
	/* access: INDEX */
	u_int8_t partition_id_valid;
	/* access: WO */
	u_int8_t operation;
	/* access: RW */
	u_int32_t modify_field_select;
	/* access: INDEX */
	u_int16_t partition_id;
	/* access: RW */
	u_int32_t eug_name[4];
	/* access: RW */
	u_int32_t member_mask[32];
};

struct reg_access_hca_nic_dpa_perf_ctrl_reg_ext {
	/* access: INDEX */
	u_int32_t dpa_process_id;
	/* access: WO */
	u_int16_t other_vhca_id;
	/* access: RW */
	u_int8_t sample_type;
	/* access: WO */
	u_int8_t other_vhca_id_valid;
	/* access: RW */
	u_int8_t count_state;
};

struct reg_access_hca_paos_reg_ext {
	/* access: RO */
	u_int8_t oper_status;
	/* access: INDEX */
	u_int8_t plane_ind;
	/* access: RW */
	u_int8_t admin_status;
	/* access: INDEX */
	u_int8_t lp_msb;
	/* access: INDEX */
	u_int8_t local_port;
	/* access: INDEX */
	u_int8_t swid;
	/* access: RW */
	u_int8_t e;
	/* access: RO */
	u_int8_t physical_state_status;
	/* access: RW */
	u_int8_t fd;
	/* access: RO */
	u_int8_t sleep_cap;
	/* access: RW */
	u_int8_t ps_e;
	/* access: RO */
	u_int8_t logical_state_status;
	/* access: RW */
	u_int8_t ls_e;
	/* access: WO */
	u_int8_t ee_nmxas;
	/* access: WO */
	u_int8_t ee_ps;
	/* access: WO */
	u_int8_t ee_ls;
	/* access: WO */
	u_int8_t ee;
	/* access: WO */
	u_int8_t ase;
	/* access: RO */
	u_int8_t nmx_adminstate_status;
	/* access: RW */
	u_int8_t nmxas_e;
	/* access: RW */
	u_int8_t ps_e_ext;
	/* access: RO */
	u_int8_t last_oper_status;
	/* access: RO */
	u_int8_t phy_force_linkup_mode;
};

struct reg_access_hca_pcnr_reg_ext {
	/* access: WO */
	u_int8_t tuning_override;
	/* access: RO */
	u_int8_t flua_cap;
	/* access: WO */
	u_int8_t flua_we_mask;
	/* access: INDEX */
	u_int8_t lp_msb;
	/* access: INDEX */
	u_int8_t local_port;
	/* access: WO */
	u_int8_t keep_phy_setting;
	/* access: RW */
	u_int8_t flua_en;
	/* access: RO */
	u_int8_t flua_oper;
	/* access: RW */
	u_int8_t flua_allowed_ber;
	/* access: RW */
	u_int8_t flua_polling_sec;
	/* access: RW */
	u_int8_t flua_guar_sec;
};

struct reg_access_hca_pguid_reg_ext {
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

struct reg_access_hca_pmaos_reg_ext {
	/* access: RO */
	u_int8_t oper_status;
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
	u_int8_t error_type;
	/* access: RO */
	u_int8_t error_type_msb;
	/* access: RO */
	u_int8_t operational_notification;
	/* access: RO */
	u_int8_t rev_incompatible;
	/* access: RO */
	u_int8_t secondary;
	/* access: WO */
	u_int8_t ee;
	/* access: WO */
	u_int8_t ase;
};

struct reg_access_hca_pmlp_reg_ext {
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
	struct reg_access_hca_lane_2_module_mapping_ext lane_module_mapping[8];
};

struct reg_access_hca_ptys_reg_ext {
	/* access: INDEX */
	u_int8_t proto_mask;
	/* access: RW */
	u_int8_t transmit_allowed;
	/* access: INDEX */
	u_int8_t plane_ind;
	/* access: INDEX */
	u_int8_t port_type;
	/* access: INDEX */
	u_int8_t lp_msb;
	/* access: INDEX */
	u_int8_t local_port;
	/* access: RW */
	u_int8_t tx_ready_e;
	/* access: WO */
	u_int8_t ee_tx_ready;
	/* access: RO */
	u_int8_t an_disable_cap;
	/* access: RW */
	u_int8_t an_disable_admin;
	/* access: RO */
	u_int16_t data_rate_oper;
	/* access: RO */
	u_int16_t max_port_rate;
	/* access: RO */
	u_int8_t an_status;
	/* access: RO */
	u_int32_t ext_eth_proto_capability;
	/* access: RO */
	u_int32_t eth_proto_capability;
	/* access: RO */
	u_int16_t ib_proto_capability;
	/* access: RO */
	u_int16_t ib_link_width_capability;
	/* access: RW */
	u_int32_t ext_eth_proto_admin;
	/* access: RW */
	u_int32_t eth_proto_admin;
	/* access: RW */
	u_int16_t ib_proto_admin;
	/* access: RW */
	u_int16_t ib_link_width_admin;
	/* access: RO */
	u_int32_t ext_eth_proto_oper;
	/* access: RO */
	u_int32_t eth_proto_oper;
	/* access: RO */
	u_int16_t ib_proto_oper;
	/* access: RO */
	u_int16_t ib_link_width_oper;
	/* access: RO */
	u_int8_t connector_type;
	/* access: RO */
	u_int32_t lane_rate_oper;
	/* access: RO */
	u_int8_t xdr_2x_slow_active;
	/* access: RW */
	u_int8_t xdr_2x_slow_admin;
	/* access: RW */
	u_int8_t force_lt_frames_admin;
	/* access: RO */
	u_int8_t force_lt_frames_cap;
	/* access: RO */
	u_int8_t xdr_2x_slow_cap;
	/* access: RO */
	union reg_access_hca_ptys_reg_ext_ib_proto_cap_auto_ext ext_ib_proto_cap;
	/* access: RW */
	union reg_access_hca_ptys_reg_ext_ib_proto_admin_auto_ext ext_ib_proto_admin;
	/* access: RO */
	union reg_access_hca_ptys_reg_ext_ib_proto_oper_auto_ext ext_ib_proto_oper;
};

struct reg_access_hca_resource_dump_ext {
	/* access: INDEX */
	u_int16_t segment_type;
	/* access: RW */
	u_int8_t seq_num;
	/* access: WO */
	u_int8_t vhca_id_valid;
	/* access: WO */
	u_int8_t inline_dump;
	/* access: RW */
	u_int8_t more_dump;
	/* access: WO */
	u_int16_t vhca_id;
	/* access: RW */
	u_int32_t index1;
	/* access: RW */
	u_int32_t index2;
	/* access: RW */
	u_int16_t num_of_obj2;
	/* access: RW */
	u_int16_t num_of_obj1;
	/* access: RW */
	u_int64_t device_opaque;
	/* access: WO */
	u_int32_t mkey;
	/* access: RW */
	u_int32_t size;
	/* access: WO */
	u_int64_t address;
	/* access: RW */
	u_int32_t inline_data[52];
};

union reg_access_hca_reg_access_hca_Nodes {
	/* access: RW */
	struct reg_access_hca_MRFV_ext MRFV_ext;
	/* access: RW */
	struct reg_access_hca_MRSV_ext MRSV_ext;
	/* access: RW */
	struct reg_access_hca_debug_cap debug_cap;
	/* access: RW */
	struct reg_access_hca_dtor_reg_ext dtor_reg_ext;
	/* access: RW */
	struct reg_access_hca_mcam_reg_ext mcam_reg_ext;
	/* access: RW */
	struct reg_access_hca_mcc_reg_ext mcc_reg_ext;
	/* access: RW */
	struct reg_access_hca_mcda_reg_ext mcda_reg_ext;
	/* access: RW */
	struct reg_access_hca_mcqi_activation_method_ext mcqi_activation_method_ext;
	/* access: RW */
	struct reg_access_hca_mcqi_cap_ext mcqi_cap_ext;
	/* access: RW */
	struct reg_access_hca_mcqi_linkx_properties_ext mcqi_linkx_properties_ext;
	/* access: RW */
	struct reg_access_hca_mcqi_reg_ext mcqi_reg_ext;
	/* access: RW */
	struct reg_access_hca_mcqi_version_ext mcqi_version_ext;
	/* access: RW */
	struct reg_access_hca_mcqs_reg_ext mcqs_reg_ext;
	/* access: RW */
	struct reg_access_hca_mdir_reg_ext mdir_reg_ext;
	/* access: RW */
	struct reg_access_hca_mfba_reg_ext mfba_reg_ext;
	/* access: RW */
	struct reg_access_hca_mfbe_reg_ext mfbe_reg_ext;
	/* access: RW */
	struct reg_access_hca_mfpa_reg_ext mfpa_reg_ext;
	/* access: RW */
	struct reg_access_hca_mfrl_reg_ext mfrl_reg_ext;
	/* access: RW */
	struct reg_access_hca_mfsv_reg_ext mfsv_reg_ext;
	/* access: RW */
	struct reg_access_hca_mgir_ext mgir_ext;
	/* access: RW */
	struct reg_access_hca_misoc_reg_ext misoc_reg_ext;
	/* access: RW */
	struct reg_access_hca_mmdio_ext mmdio_ext;
	/* access: RW */
	struct reg_access_hca_mmhi_reg_ext mmhi_reg_ext;
	/* access: RW */
	struct reg_access_hca_mnvdi_reg_ext mnvdi_reg_ext;
	/* access: RW */
	struct reg_access_hca_mnvgc_reg_ext mnvgc_reg_ext;
	/* access: RW */
	struct reg_access_hca_mnvia_reg_ext mnvia_reg_ext;
	/* access: RW */
	struct reg_access_hca_mnvqc_reg_ext mnvqc_reg_ext;
	/* access: RW */
	struct reg_access_hca_mpcir_ext mpcir_ext;
	/* access: RW */
	struct reg_access_hca_mpegc_reg_ext mpegc_reg_ext;
	/* access: RW */
	struct reg_access_hca_mpein_reg_ext mpein_reg_ext;
	/* access: RW */
	struct reg_access_hca_mpir_ext mpir_ext;
	/* access: RW */
	struct reg_access_hca_mpqd_reg_ext mpqd_reg_ext;
	/* access: RW */
	struct reg_access_hca_mqis_reg_ext mqis_reg_ext;
	/* access: RW */
	struct reg_access_hca_mroq_ext mroq_ext;
	/* access: RW */
	struct reg_access_hca_mrsi_ext mrsi_ext;
	/* access: RW */
	struct reg_access_hca_mtcap_ext mtcap_ext;
	/* access: RW */
	struct reg_access_hca_mtdc_ext mtdc_ext;
	/* access: RW */
	struct reg_access_hca_mteim_reg_ext mteim_reg_ext;
	/* access: RW */
	struct reg_access_hca_mtie_ext mtie_ext;
	/* access: RW */
	struct reg_access_hca_mtim_ext mtim_ext;
	/* access: RW */
	struct reg_access_hca_mtmp_ext mtmp_ext;
	/* access: RW */
	struct reg_access_hca_mtrc_cap_reg_ext mtrc_cap_reg_ext;
	/* access: RW */
	struct reg_access_hca_mtrc_conf_reg_ext mtrc_conf_reg_ext;
	/* access: RW */
	struct reg_access_hca_mtrc_ctrl_reg_ext mtrc_ctrl_reg_ext;
	/* access: RW */
	struct reg_access_hca_mtrc_stdb_reg_ext mtrc_stdb_reg_ext;
	/* access: RW */
	struct reg_access_hca_nic_cap_ext_reg_ext nic_cap_ext_reg_ext;
	/* access: RW */
	struct reg_access_hca_nic_dpa_eu_partition_reg_ext nic_dpa_eu_partition_reg_ext;
	/* access: RW */
	struct reg_access_hca_nic_dpa_eug_reg_ext nic_dpa_eug_reg_ext;
	/* access: RW */
	struct reg_access_hca_nic_dpa_perf_ctrl_reg_ext nic_dpa_perf_ctrl_reg_ext;
	/* access: RW */
	struct reg_access_hca_paos_reg_ext paos_reg_ext;
	/* access: RW */
	struct reg_access_hca_pcnr_reg_ext pcnr_reg_ext;
	/* access: RW */
	struct reg_access_hca_pguid_reg_ext pguid_reg_ext;
	/* access: RW */
	struct reg_access_hca_pmaos_reg_ext pmaos_reg_ext;
	/* access: RW */
	struct reg_access_hca_pmlp_reg_ext pmlp_reg_ext;
	/* access: RW */
	struct reg_access_hca_ptys_reg_ext ptys_reg_ext;
	/* access: RW */
	struct reg_access_hca_resource_dump_ext resource_dump_ext;
};


/*================= PACK/UNPACK/PRINT FUNCTIONS ======================*/
/* configuration_item_type_class_file_ext */
void reg_access_hca_configuration_item_type_class_file_ext_pack(const struct reg_access_hca_configuration_item_type_class_file_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_file_ext_unpack(struct reg_access_hca_configuration_item_type_class_file_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_file_ext_print(const struct reg_access_hca_configuration_item_type_class_file_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_configuration_item_type_class_file_ext_size(void);
#define REG_ACCESS_HCA_CONFIGURATION_ITEM_TYPE_CLASS_FILE_EXT_SIZE    (0x4)
void reg_access_hca_configuration_item_type_class_file_ext_dump(const struct reg_access_hca_configuration_item_type_class_file_ext *ptr_struct, FILE *fd);
/* configuration_item_type_class_global_ext */
void reg_access_hca_configuration_item_type_class_global_ext_pack(const struct reg_access_hca_configuration_item_type_class_global_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_global_ext_unpack(struct reg_access_hca_configuration_item_type_class_global_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_global_ext_print(const struct reg_access_hca_configuration_item_type_class_global_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_configuration_item_type_class_global_ext_size(void);
#define REG_ACCESS_HCA_CONFIGURATION_ITEM_TYPE_CLASS_GLOBAL_EXT_SIZE    (0x4)
void reg_access_hca_configuration_item_type_class_global_ext_dump(const struct reg_access_hca_configuration_item_type_class_global_ext *ptr_struct, FILE *fd);
/* configuration_item_type_class_host_ext */
void reg_access_hca_configuration_item_type_class_host_ext_pack(const struct reg_access_hca_configuration_item_type_class_host_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_host_ext_unpack(struct reg_access_hca_configuration_item_type_class_host_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_host_ext_print(const struct reg_access_hca_configuration_item_type_class_host_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_configuration_item_type_class_host_ext_size(void);
#define REG_ACCESS_HCA_CONFIGURATION_ITEM_TYPE_CLASS_HOST_EXT_SIZE    (0x4)
void reg_access_hca_configuration_item_type_class_host_ext_dump(const struct reg_access_hca_configuration_item_type_class_host_ext *ptr_struct, FILE *fd);
/* configuration_item_type_class_log_ext */
void reg_access_hca_configuration_item_type_class_log_ext_pack(const struct reg_access_hca_configuration_item_type_class_log_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_log_ext_unpack(struct reg_access_hca_configuration_item_type_class_log_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_log_ext_print(const struct reg_access_hca_configuration_item_type_class_log_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_configuration_item_type_class_log_ext_size(void);
#define REG_ACCESS_HCA_CONFIGURATION_ITEM_TYPE_CLASS_LOG_EXT_SIZE    (0x4)
void reg_access_hca_configuration_item_type_class_log_ext_dump(const struct reg_access_hca_configuration_item_type_class_log_ext *ptr_struct, FILE *fd);
/* configuration_item_type_class_module_ext */
void reg_access_hca_configuration_item_type_class_module_ext_pack(const struct reg_access_hca_configuration_item_type_class_module_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_module_ext_unpack(struct reg_access_hca_configuration_item_type_class_module_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_module_ext_print(const struct reg_access_hca_configuration_item_type_class_module_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_configuration_item_type_class_module_ext_size(void);
#define REG_ACCESS_HCA_CONFIGURATION_ITEM_TYPE_CLASS_MODULE_EXT_SIZE    (0x4)
void reg_access_hca_configuration_item_type_class_module_ext_dump(const struct reg_access_hca_configuration_item_type_class_module_ext *ptr_struct, FILE *fd);
/* configuration_item_type_class_multi_instance_ext */
void reg_access_hca_configuration_item_type_class_multi_instance_ext_pack(const struct reg_access_hca_configuration_item_type_class_multi_instance_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_multi_instance_ext_unpack(struct reg_access_hca_configuration_item_type_class_multi_instance_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_multi_instance_ext_print(const struct reg_access_hca_configuration_item_type_class_multi_instance_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_configuration_item_type_class_multi_instance_ext_size(void);
#define REG_ACCESS_HCA_CONFIGURATION_ITEM_TYPE_CLASS_MULTI_INSTANCE_EXT_SIZE    (0x4)
void reg_access_hca_configuration_item_type_class_multi_instance_ext_dump(const struct reg_access_hca_configuration_item_type_class_multi_instance_ext *ptr_struct, FILE *fd);
/* configuration_item_type_class_per_host_pf_ext */
void reg_access_hca_configuration_item_type_class_per_host_pf_ext_pack(const struct reg_access_hca_configuration_item_type_class_per_host_pf_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_per_host_pf_ext_unpack(struct reg_access_hca_configuration_item_type_class_per_host_pf_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_per_host_pf_ext_print(const struct reg_access_hca_configuration_item_type_class_per_host_pf_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_configuration_item_type_class_per_host_pf_ext_size(void);
#define REG_ACCESS_HCA_CONFIGURATION_ITEM_TYPE_CLASS_PER_HOST_PF_EXT_SIZE    (0x4)
void reg_access_hca_configuration_item_type_class_per_host_pf_ext_dump(const struct reg_access_hca_configuration_item_type_class_per_host_pf_ext *ptr_struct, FILE *fd);
/* configuration_item_type_class_physical_port_ext */
void reg_access_hca_configuration_item_type_class_physical_port_ext_pack(const struct reg_access_hca_configuration_item_type_class_physical_port_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_physical_port_ext_unpack(struct reg_access_hca_configuration_item_type_class_physical_port_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_configuration_item_type_class_physical_port_ext_print(const struct reg_access_hca_configuration_item_type_class_physical_port_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_configuration_item_type_class_physical_port_ext_size(void);
#define REG_ACCESS_HCA_CONFIGURATION_ITEM_TYPE_CLASS_PHYSICAL_PORT_EXT_SIZE    (0x4)
void reg_access_hca_configuration_item_type_class_physical_port_ext_dump(const struct reg_access_hca_configuration_item_type_class_physical_port_ext *ptr_struct, FILE *fd);
/* date_time_layout_ext */
void reg_access_hca_date_time_layout_ext_pack(const struct reg_access_hca_date_time_layout_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_date_time_layout_ext_unpack(struct reg_access_hca_date_time_layout_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_date_time_layout_ext_print(const struct reg_access_hca_date_time_layout_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_date_time_layout_ext_size(void);
#define REG_ACCESS_HCA_DATE_TIME_LAYOUT_EXT_SIZE    (0x8)
void reg_access_hca_date_time_layout_ext_dump(const struct reg_access_hca_date_time_layout_ext *ptr_struct, FILE *fd);
/* mcqi_dpa_metadata_ext */
void reg_access_hca_mcqi_dpa_metadata_ext_pack(const struct reg_access_hca_mcqi_dpa_metadata_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mcqi_dpa_metadata_ext_unpack(struct reg_access_hca_mcqi_dpa_metadata_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mcqi_dpa_metadata_ext_print(const struct reg_access_hca_mcqi_dpa_metadata_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mcqi_dpa_metadata_ext_size(void);
#define REG_ACCESS_HCA_MCQI_DPA_METADATA_EXT_SIZE    (0x68)
void reg_access_hca_mcqi_dpa_metadata_ext_dump(const struct reg_access_hca_mcqi_dpa_metadata_ext *ptr_struct, FILE *fd);
/* MRFV_CVB_ext */
void reg_access_hca_MRFV_CVB_ext_pack(const struct reg_access_hca_MRFV_CVB_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_MRFV_CVB_ext_unpack(struct reg_access_hca_MRFV_CVB_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_MRFV_CVB_ext_print(const struct reg_access_hca_MRFV_CVB_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_MRFV_CVB_ext_size(void);
#define REG_ACCESS_HCA_MRFV_CVB_EXT_SIZE    (0x8)
void reg_access_hca_MRFV_CVB_ext_dump(const struct reg_access_hca_MRFV_CVB_ext *ptr_struct, FILE *fd);
/* MRFV_ECID_ext */
void reg_access_hca_MRFV_ECID_ext_pack(const struct reg_access_hca_MRFV_ECID_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_MRFV_ECID_ext_unpack(struct reg_access_hca_MRFV_ECID_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_MRFV_ECID_ext_print(const struct reg_access_hca_MRFV_ECID_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_MRFV_ECID_ext_size(void);
#define REG_ACCESS_HCA_MRFV_ECID_EXT_SIZE    (0xc)
void reg_access_hca_MRFV_ECID_ext_dump(const struct reg_access_hca_MRFV_ECID_ext *ptr_struct, FILE *fd);
/* MRFV_PVS_MAIN_ext */
void reg_access_hca_MRFV_PVS_MAIN_ext_pack(const struct reg_access_hca_MRFV_PVS_MAIN_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_MRFV_PVS_MAIN_ext_unpack(struct reg_access_hca_MRFV_PVS_MAIN_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_MRFV_PVS_MAIN_ext_print(const struct reg_access_hca_MRFV_PVS_MAIN_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_MRFV_PVS_MAIN_ext_size(void);
#define REG_ACCESS_HCA_MRFV_PVS_MAIN_EXT_SIZE    (0x4)
void reg_access_hca_MRFV_PVS_MAIN_ext_dump(const struct reg_access_hca_MRFV_PVS_MAIN_ext *ptr_struct, FILE *fd);
/* MRFV_PVS_TILE_ext */
void reg_access_hca_MRFV_PVS_TILE_ext_pack(const struct reg_access_hca_MRFV_PVS_TILE_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_MRFV_PVS_TILE_ext_unpack(struct reg_access_hca_MRFV_PVS_TILE_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_MRFV_PVS_TILE_ext_print(const struct reg_access_hca_MRFV_PVS_TILE_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_MRFV_PVS_TILE_ext_size(void);
#define REG_ACCESS_HCA_MRFV_PVS_TILE_EXT_SIZE    (0x4)
void reg_access_hca_MRFV_PVS_TILE_ext_dump(const struct reg_access_hca_MRFV_PVS_TILE_ext *ptr_struct, FILE *fd);
/* MRFV_RAW_AND_VALUE_ext */
void reg_access_hca_MRFV_RAW_AND_VALUE_ext_pack(const struct reg_access_hca_MRFV_RAW_AND_VALUE_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_MRFV_RAW_AND_VALUE_ext_unpack(struct reg_access_hca_MRFV_RAW_AND_VALUE_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_MRFV_RAW_AND_VALUE_ext_print(const struct reg_access_hca_MRFV_RAW_AND_VALUE_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_MRFV_RAW_AND_VALUE_ext_size(void);
#define REG_ACCESS_HCA_MRFV_RAW_AND_VALUE_EXT_SIZE    (0xc)
void reg_access_hca_MRFV_RAW_AND_VALUE_ext_dump(const struct reg_access_hca_MRFV_RAW_AND_VALUE_ext *ptr_struct, FILE *fd);
/* MRFV_ULT_ext */
void reg_access_hca_MRFV_ULT_ext_pack(const struct reg_access_hca_MRFV_ULT_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_MRFV_ULT_ext_unpack(struct reg_access_hca_MRFV_ULT_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_MRFV_ULT_ext_print(const struct reg_access_hca_MRFV_ULT_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_MRFV_ULT_ext_size(void);
#define REG_ACCESS_HCA_MRFV_ULT_EXT_SIZE    (0xc)
void reg_access_hca_MRFV_ULT_ext_dump(const struct reg_access_hca_MRFV_ULT_ext *ptr_struct, FILE *fd);
/* MRSV_CX_7_Value_ext */
void reg_access_hca_MRSV_CX_7_Value_ext_pack(const struct reg_access_hca_MRSV_CX_7_Value_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_MRSV_CX_7_Value_ext_unpack(struct reg_access_hca_MRSV_CX_7_Value_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_MRSV_CX_7_Value_ext_print(const struct reg_access_hca_MRSV_CX_7_Value_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_MRSV_CX_7_Value_ext_size(void);
#define REG_ACCESS_HCA_MRSV_CX_7_VALUE_EXT_SIZE    (0x20)
void reg_access_hca_MRSV_CX_7_Value_ext_dump(const struct reg_access_hca_MRSV_CX_7_Value_ext *ptr_struct, FILE *fd);
/* config_item_type_auto_ext */
void reg_access_hca_config_item_type_auto_ext_pack(const union reg_access_hca_config_item_type_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_config_item_type_auto_ext_unpack(union reg_access_hca_config_item_type_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_config_item_type_auto_ext_print(const union reg_access_hca_config_item_type_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_config_item_type_auto_ext_size(void);
#define REG_ACCESS_HCA_CONFIG_ITEM_TYPE_AUTO_EXT_SIZE    (0x4)
void reg_access_hca_config_item_type_auto_ext_dump(const union reg_access_hca_config_item_type_auto_ext *ptr_struct, FILE *fd);
/* mcqi_activation_method_ext */
void reg_access_hca_mcqi_activation_method_ext_pack(const struct reg_access_hca_mcqi_activation_method_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mcqi_activation_method_ext_unpack(struct reg_access_hca_mcqi_activation_method_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mcqi_activation_method_ext_print(const struct reg_access_hca_mcqi_activation_method_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mcqi_activation_method_ext_size(void);
#define REG_ACCESS_HCA_MCQI_ACTIVATION_METHOD_EXT_SIZE    (0x7c)
void reg_access_hca_mcqi_activation_method_ext_dump(const struct reg_access_hca_mcqi_activation_method_ext *ptr_struct, FILE *fd);
/* mcqi_cap_ext */
void reg_access_hca_mcqi_cap_ext_pack(const struct reg_access_hca_mcqi_cap_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mcqi_cap_ext_unpack(struct reg_access_hca_mcqi_cap_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mcqi_cap_ext_print(const struct reg_access_hca_mcqi_cap_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mcqi_cap_ext_size(void);
#define REG_ACCESS_HCA_MCQI_CAP_EXT_SIZE    (0x7c)
void reg_access_hca_mcqi_cap_ext_dump(const struct reg_access_hca_mcqi_cap_ext *ptr_struct, FILE *fd);
/* mcqi_clock_source_properties_ext */
void reg_access_hca_mcqi_clock_source_properties_ext_pack(const struct reg_access_hca_mcqi_clock_source_properties_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mcqi_clock_source_properties_ext_unpack(struct reg_access_hca_mcqi_clock_source_properties_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mcqi_clock_source_properties_ext_print(const struct reg_access_hca_mcqi_clock_source_properties_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mcqi_clock_source_properties_ext_size(void);
#define REG_ACCESS_HCA_MCQI_CLOCK_SOURCE_PROPERTIES_EXT_SIZE    (0x4)
void reg_access_hca_mcqi_clock_source_properties_ext_dump(const struct reg_access_hca_mcqi_clock_source_properties_ext *ptr_struct, FILE *fd);
/* mcqi_dpa_apps_info_ext */
void reg_access_hca_mcqi_dpa_apps_info_ext_pack(const struct reg_access_hca_mcqi_dpa_apps_info_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mcqi_dpa_apps_info_ext_unpack(struct reg_access_hca_mcqi_dpa_apps_info_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mcqi_dpa_apps_info_ext_print(const struct reg_access_hca_mcqi_dpa_apps_info_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mcqi_dpa_apps_info_ext_size(void);
#define REG_ACCESS_HCA_MCQI_DPA_APPS_INFO_EXT_SIZE    (0x70)
void reg_access_hca_mcqi_dpa_apps_info_ext_dump(const struct reg_access_hca_mcqi_dpa_apps_info_ext *ptr_struct, FILE *fd);
/* mcqi_linkx_properties_ext */
void reg_access_hca_mcqi_linkx_properties_ext_pack(const struct reg_access_hca_mcqi_linkx_properties_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mcqi_linkx_properties_ext_unpack(struct reg_access_hca_mcqi_linkx_properties_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mcqi_linkx_properties_ext_print(const struct reg_access_hca_mcqi_linkx_properties_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mcqi_linkx_properties_ext_size(void);
#define REG_ACCESS_HCA_MCQI_LINKX_PROPERTIES_EXT_SIZE    (0x7c)
void reg_access_hca_mcqi_linkx_properties_ext_dump(const struct reg_access_hca_mcqi_linkx_properties_ext *ptr_struct, FILE *fd);
/* mcqi_version_ext */
void reg_access_hca_mcqi_version_ext_pack(const struct reg_access_hca_mcqi_version_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mcqi_version_ext_unpack(struct reg_access_hca_mcqi_version_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mcqi_version_ext_print(const struct reg_access_hca_mcqi_version_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mcqi_version_ext_size(void);
#define REG_ACCESS_HCA_MCQI_VERSION_EXT_SIZE    (0x7c)
void reg_access_hca_mcqi_version_ext_dump(const struct reg_access_hca_mcqi_version_ext *ptr_struct, FILE *fd);
/* nic_cap_ext_dpa_cap_ext */
void reg_access_hca_nic_cap_ext_dpa_cap_ext_pack(const struct reg_access_hca_nic_cap_ext_dpa_cap_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_nic_cap_ext_dpa_cap_ext_unpack(struct reg_access_hca_nic_cap_ext_dpa_cap_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_nic_cap_ext_dpa_cap_ext_print(const struct reg_access_hca_nic_cap_ext_dpa_cap_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_nic_cap_ext_dpa_cap_ext_size(void);
#define REG_ACCESS_HCA_NIC_CAP_EXT_DPA_CAP_EXT_SIZE    (0x70)
void reg_access_hca_nic_cap_ext_dpa_cap_ext_dump(const struct reg_access_hca_nic_cap_ext_dpa_cap_ext *ptr_struct, FILE *fd);
/* ptys_ext_proto_ib_admin_ext */
void reg_access_hca_ptys_ext_proto_ib_admin_ext_pack(const struct reg_access_hca_ptys_ext_proto_ib_admin_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_ptys_ext_proto_ib_admin_ext_unpack(struct reg_access_hca_ptys_ext_proto_ib_admin_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_ptys_ext_proto_ib_admin_ext_print(const struct reg_access_hca_ptys_ext_proto_ib_admin_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_ptys_ext_proto_ib_admin_ext_size(void);
#define REG_ACCESS_HCA_PTYS_EXT_PROTO_IB_ADMIN_EXT_SIZE    (0x4)
void reg_access_hca_ptys_ext_proto_ib_admin_ext_dump(const struct reg_access_hca_ptys_ext_proto_ib_admin_ext *ptr_struct, FILE *fd);
/* ptys_ext_proto_ib_cap_oper_ext */
void reg_access_hca_ptys_ext_proto_ib_cap_oper_ext_pack(const struct reg_access_hca_ptys_ext_proto_ib_cap_oper_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_ptys_ext_proto_ib_cap_oper_ext_unpack(struct reg_access_hca_ptys_ext_proto_ib_cap_oper_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_ptys_ext_proto_ib_cap_oper_ext_print(const struct reg_access_hca_ptys_ext_proto_ib_cap_oper_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_ptys_ext_proto_ib_cap_oper_ext_size(void);
#define REG_ACCESS_HCA_PTYS_EXT_PROTO_IB_CAP_OPER_EXT_SIZE    (0x4)
void reg_access_hca_ptys_ext_proto_ib_cap_oper_ext_dump(const struct reg_access_hca_ptys_ext_proto_ib_cap_oper_ext *ptr_struct, FILE *fd);
/* ptys_ext_proto_nvlink_admin_ext */
void reg_access_hca_ptys_ext_proto_nvlink_admin_ext_pack(const struct reg_access_hca_ptys_ext_proto_nvlink_admin_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_ptys_ext_proto_nvlink_admin_ext_unpack(struct reg_access_hca_ptys_ext_proto_nvlink_admin_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_ptys_ext_proto_nvlink_admin_ext_print(const struct reg_access_hca_ptys_ext_proto_nvlink_admin_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_ptys_ext_proto_nvlink_admin_ext_size(void);
#define REG_ACCESS_HCA_PTYS_EXT_PROTO_NVLINK_ADMIN_EXT_SIZE    (0x4)
void reg_access_hca_ptys_ext_proto_nvlink_admin_ext_dump(const struct reg_access_hca_ptys_ext_proto_nvlink_admin_ext *ptr_struct, FILE *fd);
/* ptys_ext_proto_nvlink_cap_oper_ext */
void reg_access_hca_ptys_ext_proto_nvlink_cap_oper_ext_pack(const struct reg_access_hca_ptys_ext_proto_nvlink_cap_oper_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_ptys_ext_proto_nvlink_cap_oper_ext_unpack(struct reg_access_hca_ptys_ext_proto_nvlink_cap_oper_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_ptys_ext_proto_nvlink_cap_oper_ext_print(const struct reg_access_hca_ptys_ext_proto_nvlink_cap_oper_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_ptys_ext_proto_nvlink_cap_oper_ext_size(void);
#define REG_ACCESS_HCA_PTYS_EXT_PROTO_NVLINK_CAP_OPER_EXT_SIZE    (0x4)
void reg_access_hca_ptys_ext_proto_nvlink_cap_oper_ext_dump(const struct reg_access_hca_ptys_ext_proto_nvlink_cap_oper_ext *ptr_struct, FILE *fd);
/* rom_version_ext */
void reg_access_hca_rom_version_ext_pack(const struct reg_access_hca_rom_version_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_rom_version_ext_unpack(struct reg_access_hca_rom_version_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_rom_version_ext_print(const struct reg_access_hca_rom_version_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_rom_version_ext_size(void);
#define REG_ACCESS_HCA_ROM_VERSION_EXT_SIZE    (0x4)
void reg_access_hca_rom_version_ext_dump(const struct reg_access_hca_rom_version_ext *ptr_struct, FILE *fd);
/* MRFV_data_auto_ext */
void reg_access_hca_MRFV_data_auto_ext_pack(const union reg_access_hca_MRFV_data_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_MRFV_data_auto_ext_unpack(union reg_access_hca_MRFV_data_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_MRFV_data_auto_ext_print(const union reg_access_hca_MRFV_data_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_MRFV_data_auto_ext_size(void);
#define REG_ACCESS_HCA_MRFV_DATA_AUTO_EXT_SIZE    (0xc)
void reg_access_hca_MRFV_data_auto_ext_dump(const union reg_access_hca_MRFV_data_auto_ext *ptr_struct, FILE *fd);
/* MRSV_data_auto_ext */
void reg_access_hca_MRSV_data_auto_ext_pack(const union reg_access_hca_MRSV_data_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_MRSV_data_auto_ext_unpack(union reg_access_hca_MRSV_data_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_MRSV_data_auto_ext_print(const union reg_access_hca_MRSV_data_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_MRSV_data_auto_ext_size(void);
#define REG_ACCESS_HCA_MRSV_DATA_AUTO_EXT_SIZE    (0x20)
void reg_access_hca_MRSV_data_auto_ext_dump(const union reg_access_hca_MRSV_data_auto_ext *ptr_struct, FILE *fd);
/* config_item_ext */
void reg_access_hca_config_item_ext_pack(const struct reg_access_hca_config_item_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_config_item_ext_unpack(struct reg_access_hca_config_item_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_config_item_ext_print(const struct reg_access_hca_config_item_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_config_item_ext_size(void);
#define REG_ACCESS_HCA_CONFIG_ITEM_EXT_SIZE    (0xc)
void reg_access_hca_config_item_ext_dump(const struct reg_access_hca_config_item_ext *ptr_struct, FILE *fd);
/* default_timeout_ext */
void reg_access_hca_default_timeout_ext_pack(const struct reg_access_hca_default_timeout_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_default_timeout_ext_unpack(struct reg_access_hca_default_timeout_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_default_timeout_ext_print(const struct reg_access_hca_default_timeout_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_default_timeout_ext_size(void);
#define REG_ACCESS_HCA_DEFAULT_TIMEOUT_EXT_SIZE    (0x4)
void reg_access_hca_default_timeout_ext_dump(const struct reg_access_hca_default_timeout_ext *ptr_struct, FILE *fd);
/* diagnostic_cntr_layout */
void reg_access_hca_diagnostic_cntr_layout_pack(const struct reg_access_hca_diagnostic_cntr_layout *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_diagnostic_cntr_layout_unpack(struct reg_access_hca_diagnostic_cntr_layout *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_diagnostic_cntr_layout_print(const struct reg_access_hca_diagnostic_cntr_layout *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_diagnostic_cntr_layout_size(void);
#define REG_ACCESS_HCA_DIAGNOSTIC_CNTR_LAYOUT_SIZE    (0x4)
void reg_access_hca_diagnostic_cntr_layout_dump(const struct reg_access_hca_diagnostic_cntr_layout *ptr_struct, FILE *fd);
/* lane_2_module_mapping_ext */
void reg_access_hca_lane_2_module_mapping_ext_pack(const struct reg_access_hca_lane_2_module_mapping_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_lane_2_module_mapping_ext_unpack(struct reg_access_hca_lane_2_module_mapping_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_lane_2_module_mapping_ext_print(const struct reg_access_hca_lane_2_module_mapping_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_lane_2_module_mapping_ext_size(void);
#define REG_ACCESS_HCA_LANE_2_MODULE_MAPPING_EXT_SIZE    (0x4)
void reg_access_hca_lane_2_module_mapping_ext_dump(const struct reg_access_hca_lane_2_module_mapping_ext *ptr_struct, FILE *fd);
/* mcqi_reg_data_auto_ext */
void reg_access_hca_mcqi_reg_data_auto_ext_pack(const union reg_access_hca_mcqi_reg_data_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mcqi_reg_data_auto_ext_unpack(union reg_access_hca_mcqi_reg_data_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mcqi_reg_data_auto_ext_print(const union reg_access_hca_mcqi_reg_data_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mcqi_reg_data_auto_ext_size(void);
#define REG_ACCESS_HCA_MCQI_REG_DATA_AUTO_EXT_SIZE    (0x7c)
void reg_access_hca_mcqi_reg_data_auto_ext_dump(const union reg_access_hca_mcqi_reg_data_auto_ext *ptr_struct, FILE *fd);
/* mgir_dev_info_ext */
void reg_access_hca_mgir_dev_info_ext_pack(const struct reg_access_hca_mgir_dev_info_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mgir_dev_info_ext_unpack(struct reg_access_hca_mgir_dev_info_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mgir_dev_info_ext_print(const struct reg_access_hca_mgir_dev_info_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mgir_dev_info_ext_size(void);
#define REG_ACCESS_HCA_MGIR_DEV_INFO_EXT_SIZE    (0x1c)
void reg_access_hca_mgir_dev_info_ext_dump(const struct reg_access_hca_mgir_dev_info_ext *ptr_struct, FILE *fd);
/* mgir_fw_info_ext */
void reg_access_hca_mgir_fw_info_ext_pack(const struct reg_access_hca_mgir_fw_info_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mgir_fw_info_ext_unpack(struct reg_access_hca_mgir_fw_info_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mgir_fw_info_ext_print(const struct reg_access_hca_mgir_fw_info_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mgir_fw_info_ext_size(void);
#define REG_ACCESS_HCA_MGIR_FW_INFO_EXT_SIZE    (0x40)
void reg_access_hca_mgir_fw_info_ext_dump(const struct reg_access_hca_mgir_fw_info_ext *ptr_struct, FILE *fd);
/* mgir_hardware_info_ext */
void reg_access_hca_mgir_hardware_info_ext_pack(const struct reg_access_hca_mgir_hardware_info_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mgir_hardware_info_ext_unpack(struct reg_access_hca_mgir_hardware_info_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mgir_hardware_info_ext_print(const struct reg_access_hca_mgir_hardware_info_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mgir_hardware_info_ext_size(void);
#define REG_ACCESS_HCA_MGIR_HARDWARE_INFO_EXT_SIZE    (0x20)
void reg_access_hca_mgir_hardware_info_ext_dump(const struct reg_access_hca_mgir_hardware_info_ext *ptr_struct, FILE *fd);
/* mgir_sw_info_ext */
void reg_access_hca_mgir_sw_info_ext_pack(const struct reg_access_hca_mgir_sw_info_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mgir_sw_info_ext_unpack(struct reg_access_hca_mgir_sw_info_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mgir_sw_info_ext_print(const struct reg_access_hca_mgir_sw_info_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mgir_sw_info_ext_size(void);
#define REG_ACCESS_HCA_MGIR_SW_INFO_EXT_SIZE    (0x20)
void reg_access_hca_mgir_sw_info_ext_dump(const struct reg_access_hca_mgir_sw_info_ext *ptr_struct, FILE *fd);
/* nic_cap_ext_reg_cap_data_auto_ext */
void reg_access_hca_nic_cap_ext_reg_cap_data_auto_ext_pack(const union reg_access_hca_nic_cap_ext_reg_cap_data_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_nic_cap_ext_reg_cap_data_auto_ext_unpack(union reg_access_hca_nic_cap_ext_reg_cap_data_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_nic_cap_ext_reg_cap_data_auto_ext_print(const union reg_access_hca_nic_cap_ext_reg_cap_data_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_nic_cap_ext_reg_cap_data_auto_ext_size(void);
#define REG_ACCESS_HCA_NIC_CAP_EXT_REG_CAP_DATA_AUTO_EXT_SIZE    (0x70)
void reg_access_hca_nic_cap_ext_reg_cap_data_auto_ext_dump(const union reg_access_hca_nic_cap_ext_reg_cap_data_auto_ext *ptr_struct, FILE *fd);
/* ptys_reg_ext_ib_proto_admin_auto_ext */
void reg_access_hca_ptys_reg_ext_ib_proto_admin_auto_ext_pack(const union reg_access_hca_ptys_reg_ext_ib_proto_admin_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_ptys_reg_ext_ib_proto_admin_auto_ext_unpack(union reg_access_hca_ptys_reg_ext_ib_proto_admin_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_ptys_reg_ext_ib_proto_admin_auto_ext_print(const union reg_access_hca_ptys_reg_ext_ib_proto_admin_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_ptys_reg_ext_ib_proto_admin_auto_ext_size(void);
#define REG_ACCESS_HCA_PTYS_REG_EXT_IB_PROTO_ADMIN_AUTO_EXT_SIZE    (0x4)
void reg_access_hca_ptys_reg_ext_ib_proto_admin_auto_ext_dump(const union reg_access_hca_ptys_reg_ext_ib_proto_admin_auto_ext *ptr_struct, FILE *fd);
/* ptys_reg_ext_ib_proto_cap_auto_ext */
void reg_access_hca_ptys_reg_ext_ib_proto_cap_auto_ext_pack(const union reg_access_hca_ptys_reg_ext_ib_proto_cap_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_ptys_reg_ext_ib_proto_cap_auto_ext_unpack(union reg_access_hca_ptys_reg_ext_ib_proto_cap_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_ptys_reg_ext_ib_proto_cap_auto_ext_print(const union reg_access_hca_ptys_reg_ext_ib_proto_cap_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_ptys_reg_ext_ib_proto_cap_auto_ext_size(void);
#define REG_ACCESS_HCA_PTYS_REG_EXT_IB_PROTO_CAP_AUTO_EXT_SIZE    (0x4)
void reg_access_hca_ptys_reg_ext_ib_proto_cap_auto_ext_dump(const union reg_access_hca_ptys_reg_ext_ib_proto_cap_auto_ext *ptr_struct, FILE *fd);
/* ptys_reg_ext_ib_proto_oper_auto_ext */
void reg_access_hca_ptys_reg_ext_ib_proto_oper_auto_ext_pack(const union reg_access_hca_ptys_reg_ext_ib_proto_oper_auto_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_ptys_reg_ext_ib_proto_oper_auto_ext_unpack(union reg_access_hca_ptys_reg_ext_ib_proto_oper_auto_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_ptys_reg_ext_ib_proto_oper_auto_ext_print(const union reg_access_hca_ptys_reg_ext_ib_proto_oper_auto_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_ptys_reg_ext_ib_proto_oper_auto_ext_size(void);
#define REG_ACCESS_HCA_PTYS_REG_EXT_IB_PROTO_OPER_AUTO_EXT_SIZE    (0x4)
void reg_access_hca_ptys_reg_ext_ib_proto_oper_auto_ext_dump(const union reg_access_hca_ptys_reg_ext_ib_proto_oper_auto_ext *ptr_struct, FILE *fd);
/* string_db_parameters_ext */
void reg_access_hca_string_db_parameters_ext_pack(const struct reg_access_hca_string_db_parameters_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_string_db_parameters_ext_unpack(struct reg_access_hca_string_db_parameters_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_string_db_parameters_ext_print(const struct reg_access_hca_string_db_parameters_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_string_db_parameters_ext_size(void);
#define REG_ACCESS_HCA_STRING_DB_PARAMETERS_EXT_SIZE    (0x8)
void reg_access_hca_string_db_parameters_ext_dump(const struct reg_access_hca_string_db_parameters_ext *ptr_struct, FILE *fd);
/* uint64 */
void reg_access_hca_uint64_pack(const u_int64_t *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_uint64_unpack(u_int64_t *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_uint64_print(const u_int64_t *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_uint64_size(void);
#define REG_ACCESS_HCA_UINT64_SIZE    (0x8)
void reg_access_hca_uint64_dump(const u_int64_t *ptr_struct, FILE *fd);
/* MRFV_ext */
void reg_access_hca_MRFV_ext_pack(const struct reg_access_hca_MRFV_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_MRFV_ext_unpack(struct reg_access_hca_MRFV_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_MRFV_ext_print(const struct reg_access_hca_MRFV_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_MRFV_ext_size(void);
#define REG_ACCESS_HCA_MRFV_EXT_SIZE    (0x40)
void reg_access_hca_MRFV_ext_dump(const struct reg_access_hca_MRFV_ext *ptr_struct, FILE *fd);
/* MRSV_ext */
void reg_access_hca_MRSV_ext_pack(const struct reg_access_hca_MRSV_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_MRSV_ext_unpack(struct reg_access_hca_MRSV_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_MRSV_ext_print(const struct reg_access_hca_MRSV_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_MRSV_ext_size(void);
#define REG_ACCESS_HCA_MRSV_EXT_SIZE    (0x40)
void reg_access_hca_MRSV_ext_dump(const struct reg_access_hca_MRSV_ext *ptr_struct, FILE *fd);
/* debug_cap */
void reg_access_hca_debug_cap_pack(const struct reg_access_hca_debug_cap *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_debug_cap_unpack(struct reg_access_hca_debug_cap *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_debug_cap_print(const struct reg_access_hca_debug_cap *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_debug_cap_size(void);
#define REG_ACCESS_HCA_DEBUG_CAP_SIZE    (0x40)
void reg_access_hca_debug_cap_dump(const struct reg_access_hca_debug_cap *ptr_struct, FILE *fd);
/* dtor_reg_ext */
void reg_access_hca_dtor_reg_ext_pack(const struct reg_access_hca_dtor_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_dtor_reg_ext_unpack(struct reg_access_hca_dtor_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_dtor_reg_ext_print(const struct reg_access_hca_dtor_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_dtor_reg_ext_size(void);
#define REG_ACCESS_HCA_DTOR_REG_EXT_SIZE    (0x40)
void reg_access_hca_dtor_reg_ext_dump(const struct reg_access_hca_dtor_reg_ext *ptr_struct, FILE *fd);
/* mcam_reg_ext */
void reg_access_hca_mcam_reg_ext_pack(const struct reg_access_hca_mcam_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mcam_reg_ext_unpack(struct reg_access_hca_mcam_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mcam_reg_ext_print(const struct reg_access_hca_mcam_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mcam_reg_ext_size(void);
#define REG_ACCESS_HCA_MCAM_REG_EXT_SIZE    (0x48)
void reg_access_hca_mcam_reg_ext_dump(const struct reg_access_hca_mcam_reg_ext *ptr_struct, FILE *fd);
/* mcc_reg_ext */
void reg_access_hca_mcc_reg_ext_pack(const struct reg_access_hca_mcc_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mcc_reg_ext_unpack(struct reg_access_hca_mcc_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mcc_reg_ext_print(const struct reg_access_hca_mcc_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mcc_reg_ext_size(void);
#define REG_ACCESS_HCA_MCC_REG_EXT_SIZE    (0x20)
void reg_access_hca_mcc_reg_ext_dump(const struct reg_access_hca_mcc_reg_ext *ptr_struct, FILE *fd);
/* mcda_reg_ext */
void reg_access_hca_mcda_reg_ext_pack(const struct reg_access_hca_mcda_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mcda_reg_ext_unpack(struct reg_access_hca_mcda_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mcda_reg_ext_print(const struct reg_access_hca_mcda_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mcda_reg_ext_size(void);
#define REG_ACCESS_HCA_MCDA_REG_EXT_SIZE    (0x90)
void reg_access_hca_mcda_reg_ext_dump(const struct reg_access_hca_mcda_reg_ext *ptr_struct, FILE *fd);
/* mcqi_reg_ext */
void reg_access_hca_mcqi_reg_ext_pack(const struct reg_access_hca_mcqi_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mcqi_reg_ext_unpack(struct reg_access_hca_mcqi_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mcqi_reg_ext_print(const struct reg_access_hca_mcqi_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mcqi_reg_ext_size(void);
#define REG_ACCESS_HCA_MCQI_REG_EXT_SIZE    (0x94)
void reg_access_hca_mcqi_reg_ext_dump(const struct reg_access_hca_mcqi_reg_ext *ptr_struct, FILE *fd);
/* mcqs_reg_ext */
void reg_access_hca_mcqs_reg_ext_pack(const struct reg_access_hca_mcqs_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mcqs_reg_ext_unpack(struct reg_access_hca_mcqs_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mcqs_reg_ext_print(const struct reg_access_hca_mcqs_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mcqs_reg_ext_size(void);
#define REG_ACCESS_HCA_MCQS_REG_EXT_SIZE    (0x10)
void reg_access_hca_mcqs_reg_ext_dump(const struct reg_access_hca_mcqs_reg_ext *ptr_struct, FILE *fd);
/* mdir_reg_ext */
void reg_access_hca_mdir_reg_ext_pack(const struct reg_access_hca_mdir_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mdir_reg_ext_unpack(struct reg_access_hca_mdir_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mdir_reg_ext_print(const struct reg_access_hca_mdir_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mdir_reg_ext_size(void);
#define REG_ACCESS_HCA_MDIR_REG_EXT_SIZE    (0x40)
void reg_access_hca_mdir_reg_ext_dump(const struct reg_access_hca_mdir_reg_ext *ptr_struct, FILE *fd);
/* mfba_reg_ext */
void reg_access_hca_mfba_reg_ext_pack(const struct reg_access_hca_mfba_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mfba_reg_ext_unpack(struct reg_access_hca_mfba_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mfba_reg_ext_print(const struct reg_access_hca_mfba_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mfba_reg_ext_size(void);
#define REG_ACCESS_HCA_MFBA_REG_EXT_SIZE    (0x10c)
void reg_access_hca_mfba_reg_ext_dump(const struct reg_access_hca_mfba_reg_ext *ptr_struct, FILE *fd);
/* mfbe_reg_ext */
void reg_access_hca_mfbe_reg_ext_pack(const struct reg_access_hca_mfbe_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mfbe_reg_ext_unpack(struct reg_access_hca_mfbe_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mfbe_reg_ext_print(const struct reg_access_hca_mfbe_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mfbe_reg_ext_size(void);
#define REG_ACCESS_HCA_MFBE_REG_EXT_SIZE    (0xc)
void reg_access_hca_mfbe_reg_ext_dump(const struct reg_access_hca_mfbe_reg_ext *ptr_struct, FILE *fd);
/* mfpa_reg_ext */
void reg_access_hca_mfpa_reg_ext_pack(const struct reg_access_hca_mfpa_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mfpa_reg_ext_unpack(struct reg_access_hca_mfpa_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mfpa_reg_ext_print(const struct reg_access_hca_mfpa_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mfpa_reg_ext_size(void);
#define REG_ACCESS_HCA_MFPA_REG_EXT_SIZE    (0x20)
void reg_access_hca_mfpa_reg_ext_dump(const struct reg_access_hca_mfpa_reg_ext *ptr_struct, FILE *fd);
/* mfrl_reg_ext */
void reg_access_hca_mfrl_reg_ext_pack(const struct reg_access_hca_mfrl_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mfrl_reg_ext_unpack(struct reg_access_hca_mfrl_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mfrl_reg_ext_print(const struct reg_access_hca_mfrl_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mfrl_reg_ext_size(void);
#define REG_ACCESS_HCA_MFRL_REG_EXT_SIZE    (0x8)
void reg_access_hca_mfrl_reg_ext_dump(const struct reg_access_hca_mfrl_reg_ext *ptr_struct, FILE *fd);
/* mfsv_reg_ext */
void reg_access_hca_mfsv_reg_ext_pack(const struct reg_access_hca_mfsv_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mfsv_reg_ext_unpack(struct reg_access_hca_mfsv_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mfsv_reg_ext_print(const struct reg_access_hca_mfsv_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mfsv_reg_ext_size(void);
#define REG_ACCESS_HCA_MFSV_REG_EXT_SIZE    (0x30)
void reg_access_hca_mfsv_reg_ext_dump(const struct reg_access_hca_mfsv_reg_ext *ptr_struct, FILE *fd);
/* mgir_ext */
void reg_access_hca_mgir_ext_pack(const struct reg_access_hca_mgir_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mgir_ext_unpack(struct reg_access_hca_mgir_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mgir_ext_print(const struct reg_access_hca_mgir_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mgir_ext_size(void);
#define REG_ACCESS_HCA_MGIR_EXT_SIZE    (0xa0)
void reg_access_hca_mgir_ext_dump(const struct reg_access_hca_mgir_ext *ptr_struct, FILE *fd);
/* misoc_reg_ext */
void reg_access_hca_misoc_reg_ext_pack(const struct reg_access_hca_misoc_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_misoc_reg_ext_unpack(struct reg_access_hca_misoc_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_misoc_reg_ext_print(const struct reg_access_hca_misoc_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_misoc_reg_ext_size(void);
#define REG_ACCESS_HCA_MISOC_REG_EXT_SIZE    (0x120)
void reg_access_hca_misoc_reg_ext_dump(const struct reg_access_hca_misoc_reg_ext *ptr_struct, FILE *fd);
/* mmdio_ext */
void reg_access_hca_mmdio_ext_pack(const struct reg_access_hca_mmdio_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mmdio_ext_unpack(struct reg_access_hca_mmdio_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mmdio_ext_print(const struct reg_access_hca_mmdio_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mmdio_ext_size(void);
#define REG_ACCESS_HCA_MMDIO_EXT_SIZE    (0xc)
void reg_access_hca_mmdio_ext_dump(const struct reg_access_hca_mmdio_ext *ptr_struct, FILE *fd);
/* mmhi_reg_ext */
void reg_access_hca_mmhi_reg_ext_pack(const struct reg_access_hca_mmhi_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mmhi_reg_ext_unpack(struct reg_access_hca_mmhi_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mmhi_reg_ext_print(const struct reg_access_hca_mmhi_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mmhi_reg_ext_size(void);
#define REG_ACCESS_HCA_MMHI_REG_EXT_SIZE    (0x80)
void reg_access_hca_mmhi_reg_ext_dump(const struct reg_access_hca_mmhi_reg_ext *ptr_struct, FILE *fd);
/* mnvdi_reg_ext */
void reg_access_hca_mnvdi_reg_ext_pack(const struct reg_access_hca_mnvdi_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mnvdi_reg_ext_unpack(struct reg_access_hca_mnvdi_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mnvdi_reg_ext_print(const struct reg_access_hca_mnvdi_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mnvdi_reg_ext_size(void);
#define REG_ACCESS_HCA_MNVDI_REG_EXT_SIZE    (0xc)
void reg_access_hca_mnvdi_reg_ext_dump(const struct reg_access_hca_mnvdi_reg_ext *ptr_struct, FILE *fd);
/* mnvgc_reg_ext */
void reg_access_hca_mnvgc_reg_ext_pack(const struct reg_access_hca_mnvgc_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mnvgc_reg_ext_unpack(struct reg_access_hca_mnvgc_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mnvgc_reg_ext_print(const struct reg_access_hca_mnvgc_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mnvgc_reg_ext_size(void);
#define REG_ACCESS_HCA_MNVGC_REG_EXT_SIZE    (0x10)
void reg_access_hca_mnvgc_reg_ext_dump(const struct reg_access_hca_mnvgc_reg_ext *ptr_struct, FILE *fd);
/* mnvia_reg_ext */
void reg_access_hca_mnvia_reg_ext_pack(const struct reg_access_hca_mnvia_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mnvia_reg_ext_unpack(struct reg_access_hca_mnvia_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mnvia_reg_ext_print(const struct reg_access_hca_mnvia_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mnvia_reg_ext_size(void);
#define REG_ACCESS_HCA_MNVIA_REG_EXT_SIZE    (0x8)
void reg_access_hca_mnvia_reg_ext_dump(const struct reg_access_hca_mnvia_reg_ext *ptr_struct, FILE *fd);
/* mnvqc_reg_ext */
void reg_access_hca_mnvqc_reg_ext_pack(const struct reg_access_hca_mnvqc_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mnvqc_reg_ext_unpack(struct reg_access_hca_mnvqc_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mnvqc_reg_ext_print(const struct reg_access_hca_mnvqc_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mnvqc_reg_ext_size(void);
#define REG_ACCESS_HCA_MNVQC_REG_EXT_SIZE    (0x8)
void reg_access_hca_mnvqc_reg_ext_dump(const struct reg_access_hca_mnvqc_reg_ext *ptr_struct, FILE *fd);
/* mpcir_ext */
void reg_access_hca_mpcir_ext_pack(const struct reg_access_hca_mpcir_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mpcir_ext_unpack(struct reg_access_hca_mpcir_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mpcir_ext_print(const struct reg_access_hca_mpcir_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mpcir_ext_size(void);
#define REG_ACCESS_HCA_MPCIR_EXT_SIZE    (0xa0)
void reg_access_hca_mpcir_ext_dump(const struct reg_access_hca_mpcir_ext *ptr_struct, FILE *fd);
/* mpegc_reg_ext */
void reg_access_hca_mpegc_reg_ext_pack(const struct reg_access_hca_mpegc_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mpegc_reg_ext_unpack(struct reg_access_hca_mpegc_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mpegc_reg_ext_print(const struct reg_access_hca_mpegc_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mpegc_reg_ext_size(void);
#define REG_ACCESS_HCA_MPEGC_REG_EXT_SIZE    (0x2c)
void reg_access_hca_mpegc_reg_ext_dump(const struct reg_access_hca_mpegc_reg_ext *ptr_struct, FILE *fd);
/* mpein_reg_ext */
void reg_access_hca_mpein_reg_ext_pack(const struct reg_access_hca_mpein_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mpein_reg_ext_unpack(struct reg_access_hca_mpein_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mpein_reg_ext_print(const struct reg_access_hca_mpein_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mpein_reg_ext_size(void);
#define REG_ACCESS_HCA_MPEIN_REG_EXT_SIZE    (0x30)
void reg_access_hca_mpein_reg_ext_dump(const struct reg_access_hca_mpein_reg_ext *ptr_struct, FILE *fd);
/* mpir_ext */
void reg_access_hca_mpir_ext_pack(const struct reg_access_hca_mpir_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mpir_ext_unpack(struct reg_access_hca_mpir_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mpir_ext_print(const struct reg_access_hca_mpir_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mpir_ext_size(void);
#define REG_ACCESS_HCA_MPIR_EXT_SIZE    (0x10)
void reg_access_hca_mpir_ext_dump(const struct reg_access_hca_mpir_ext *ptr_struct, FILE *fd);
/* mpqd_reg_ext */
void reg_access_hca_mpqd_reg_ext_pack(const struct reg_access_hca_mpqd_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mpqd_reg_ext_unpack(struct reg_access_hca_mpqd_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mpqd_reg_ext_print(const struct reg_access_hca_mpqd_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mpqd_reg_ext_size(void);
#define REG_ACCESS_HCA_MPQD_REG_EXT_SIZE    (0x10)
void reg_access_hca_mpqd_reg_ext_dump(const struct reg_access_hca_mpqd_reg_ext *ptr_struct, FILE *fd);
/* mqis_reg_ext */
void reg_access_hca_mqis_reg_ext_pack(const struct reg_access_hca_mqis_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mqis_reg_ext_unpack(struct reg_access_hca_mqis_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mqis_reg_ext_print(const struct reg_access_hca_mqis_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mqis_reg_ext_size(void);
#define REG_ACCESS_HCA_MQIS_REG_EXT_SIZE    (0x18)
void reg_access_hca_mqis_reg_ext_dump(const struct reg_access_hca_mqis_reg_ext *ptr_struct, FILE *fd);
/* mroq_ext */
void reg_access_hca_mroq_ext_pack(const struct reg_access_hca_mroq_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mroq_ext_unpack(struct reg_access_hca_mroq_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mroq_ext_print(const struct reg_access_hca_mroq_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mroq_ext_size(void);
#define REG_ACCESS_HCA_MROQ_EXT_SIZE    (0x20)
void reg_access_hca_mroq_ext_dump(const struct reg_access_hca_mroq_ext *ptr_struct, FILE *fd);
/* mrsi_ext */
void reg_access_hca_mrsi_ext_pack(const struct reg_access_hca_mrsi_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mrsi_ext_unpack(struct reg_access_hca_mrsi_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mrsi_ext_print(const struct reg_access_hca_mrsi_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mrsi_ext_size(void);
#define REG_ACCESS_HCA_MRSI_EXT_SIZE    (0x40)
void reg_access_hca_mrsi_ext_dump(const struct reg_access_hca_mrsi_ext *ptr_struct, FILE *fd);
/* mtcap_ext */
void reg_access_hca_mtcap_ext_pack(const struct reg_access_hca_mtcap_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mtcap_ext_unpack(struct reg_access_hca_mtcap_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mtcap_ext_print(const struct reg_access_hca_mtcap_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mtcap_ext_size(void);
#define REG_ACCESS_HCA_MTCAP_EXT_SIZE    (0x10)
void reg_access_hca_mtcap_ext_dump(const struct reg_access_hca_mtcap_ext *ptr_struct, FILE *fd);
/* mtdc_ext */
void reg_access_hca_mtdc_ext_pack(const struct reg_access_hca_mtdc_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mtdc_ext_unpack(struct reg_access_hca_mtdc_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mtdc_ext_print(const struct reg_access_hca_mtdc_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mtdc_ext_size(void);
#define REG_ACCESS_HCA_MTDC_EXT_SIZE    (0x20)
void reg_access_hca_mtdc_ext_dump(const struct reg_access_hca_mtdc_ext *ptr_struct, FILE *fd);
/* mteim_reg_ext */
void reg_access_hca_mteim_reg_ext_pack(const struct reg_access_hca_mteim_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mteim_reg_ext_unpack(struct reg_access_hca_mteim_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mteim_reg_ext_print(const struct reg_access_hca_mteim_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mteim_reg_ext_size(void);
#define REG_ACCESS_HCA_MTEIM_REG_EXT_SIZE    (0x30)
void reg_access_hca_mteim_reg_ext_dump(const struct reg_access_hca_mteim_reg_ext *ptr_struct, FILE *fd);
/* mtie_ext */
void reg_access_hca_mtie_ext_pack(const struct reg_access_hca_mtie_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mtie_ext_unpack(struct reg_access_hca_mtie_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mtie_ext_print(const struct reg_access_hca_mtie_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mtie_ext_size(void);
#define REG_ACCESS_HCA_MTIE_EXT_SIZE    (0x30)
void reg_access_hca_mtie_ext_dump(const struct reg_access_hca_mtie_ext *ptr_struct, FILE *fd);
/* mtim_ext */
void reg_access_hca_mtim_ext_pack(const struct reg_access_hca_mtim_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mtim_ext_unpack(struct reg_access_hca_mtim_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mtim_ext_print(const struct reg_access_hca_mtim_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mtim_ext_size(void);
#define REG_ACCESS_HCA_MTIM_EXT_SIZE    (0x10)
void reg_access_hca_mtim_ext_dump(const struct reg_access_hca_mtim_ext *ptr_struct, FILE *fd);
/* mtmp_ext */
void reg_access_hca_mtmp_ext_pack(const struct reg_access_hca_mtmp_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mtmp_ext_unpack(struct reg_access_hca_mtmp_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mtmp_ext_print(const struct reg_access_hca_mtmp_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mtmp_ext_size(void);
#define REG_ACCESS_HCA_MTMP_EXT_SIZE    (0x20)
void reg_access_hca_mtmp_ext_dump(const struct reg_access_hca_mtmp_ext *ptr_struct, FILE *fd);
/* mtrc_cap_reg_ext */
void reg_access_hca_mtrc_cap_reg_ext_pack(const struct reg_access_hca_mtrc_cap_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mtrc_cap_reg_ext_unpack(struct reg_access_hca_mtrc_cap_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mtrc_cap_reg_ext_print(const struct reg_access_hca_mtrc_cap_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mtrc_cap_reg_ext_size(void);
#define REG_ACCESS_HCA_MTRC_CAP_REG_EXT_SIZE    (0x84)
void reg_access_hca_mtrc_cap_reg_ext_dump(const struct reg_access_hca_mtrc_cap_reg_ext *ptr_struct, FILE *fd);
/* mtrc_conf_reg_ext */
void reg_access_hca_mtrc_conf_reg_ext_pack(const struct reg_access_hca_mtrc_conf_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mtrc_conf_reg_ext_unpack(struct reg_access_hca_mtrc_conf_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mtrc_conf_reg_ext_print(const struct reg_access_hca_mtrc_conf_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mtrc_conf_reg_ext_size(void);
#define REG_ACCESS_HCA_MTRC_CONF_REG_EXT_SIZE    (0x80)
void reg_access_hca_mtrc_conf_reg_ext_dump(const struct reg_access_hca_mtrc_conf_reg_ext *ptr_struct, FILE *fd);
/* mtrc_ctrl_reg_ext */
void reg_access_hca_mtrc_ctrl_reg_ext_pack(const struct reg_access_hca_mtrc_ctrl_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mtrc_ctrl_reg_ext_unpack(struct reg_access_hca_mtrc_ctrl_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mtrc_ctrl_reg_ext_print(const struct reg_access_hca_mtrc_ctrl_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mtrc_ctrl_reg_ext_size(void);
#define REG_ACCESS_HCA_MTRC_CTRL_REG_EXT_SIZE    (0x40)
void reg_access_hca_mtrc_ctrl_reg_ext_dump(const struct reg_access_hca_mtrc_ctrl_reg_ext *ptr_struct, FILE *fd);
/* mtrc_stdb_reg_ext */
void reg_access_hca_mtrc_stdb_reg_ext_pack(const struct reg_access_hca_mtrc_stdb_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_mtrc_stdb_reg_ext_unpack(struct reg_access_hca_mtrc_stdb_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_mtrc_stdb_reg_ext_print(const struct reg_access_hca_mtrc_stdb_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_mtrc_stdb_reg_ext_size(void);
#define REG_ACCESS_HCA_MTRC_STDB_REG_EXT_SIZE    (0x8)
void reg_access_hca_mtrc_stdb_reg_ext_dump(const struct reg_access_hca_mtrc_stdb_reg_ext *ptr_struct, FILE *fd);
/* nic_cap_ext_reg_ext */
void reg_access_hca_nic_cap_ext_reg_ext_pack(const struct reg_access_hca_nic_cap_ext_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_nic_cap_ext_reg_ext_unpack(struct reg_access_hca_nic_cap_ext_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_nic_cap_ext_reg_ext_print(const struct reg_access_hca_nic_cap_ext_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_nic_cap_ext_reg_ext_size(void);
#define REG_ACCESS_HCA_NIC_CAP_EXT_REG_EXT_SIZE    (0x80)
void reg_access_hca_nic_cap_ext_reg_ext_dump(const struct reg_access_hca_nic_cap_ext_reg_ext *ptr_struct, FILE *fd);
/* nic_dpa_eu_partition_reg_ext */
void reg_access_hca_nic_dpa_eu_partition_reg_ext_pack(const struct reg_access_hca_nic_dpa_eu_partition_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_nic_dpa_eu_partition_reg_ext_unpack(struct reg_access_hca_nic_dpa_eu_partition_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_nic_dpa_eu_partition_reg_ext_print(const struct reg_access_hca_nic_dpa_eu_partition_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_nic_dpa_eu_partition_reg_ext_size(void);
#define REG_ACCESS_HCA_NIC_DPA_EU_PARTITION_REG_EXT_SIZE    (0x300)
void reg_access_hca_nic_dpa_eu_partition_reg_ext_dump(const struct reg_access_hca_nic_dpa_eu_partition_reg_ext *ptr_struct, FILE *fd);
/* nic_dpa_eug_reg_ext */
void reg_access_hca_nic_dpa_eug_reg_ext_pack(const struct reg_access_hca_nic_dpa_eug_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_nic_dpa_eug_reg_ext_unpack(struct reg_access_hca_nic_dpa_eug_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_nic_dpa_eug_reg_ext_print(const struct reg_access_hca_nic_dpa_eug_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_nic_dpa_eug_reg_ext_size(void);
#define REG_ACCESS_HCA_NIC_DPA_EUG_REG_EXT_SIZE    (0x100)
void reg_access_hca_nic_dpa_eug_reg_ext_dump(const struct reg_access_hca_nic_dpa_eug_reg_ext *ptr_struct, FILE *fd);
/* nic_dpa_perf_ctrl_reg_ext */
void reg_access_hca_nic_dpa_perf_ctrl_reg_ext_pack(const struct reg_access_hca_nic_dpa_perf_ctrl_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_nic_dpa_perf_ctrl_reg_ext_unpack(struct reg_access_hca_nic_dpa_perf_ctrl_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_nic_dpa_perf_ctrl_reg_ext_print(const struct reg_access_hca_nic_dpa_perf_ctrl_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_nic_dpa_perf_ctrl_reg_ext_size(void);
#define REG_ACCESS_HCA_NIC_DPA_PERF_CTRL_REG_EXT_SIZE    (0x40)
void reg_access_hca_nic_dpa_perf_ctrl_reg_ext_dump(const struct reg_access_hca_nic_dpa_perf_ctrl_reg_ext *ptr_struct, FILE *fd);
/* paos_reg_ext */
void reg_access_hca_paos_reg_ext_pack(const struct reg_access_hca_paos_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_paos_reg_ext_unpack(struct reg_access_hca_paos_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_paos_reg_ext_print(const struct reg_access_hca_paos_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_paos_reg_ext_size(void);
#define REG_ACCESS_HCA_PAOS_REG_EXT_SIZE    (0x10)
void reg_access_hca_paos_reg_ext_dump(const struct reg_access_hca_paos_reg_ext *ptr_struct, FILE *fd);
/* pcnr_reg_ext */
void reg_access_hca_pcnr_reg_ext_pack(const struct reg_access_hca_pcnr_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_pcnr_reg_ext_unpack(struct reg_access_hca_pcnr_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_pcnr_reg_ext_print(const struct reg_access_hca_pcnr_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_pcnr_reg_ext_size(void);
#define REG_ACCESS_HCA_PCNR_REG_EXT_SIZE    (0xc)
void reg_access_hca_pcnr_reg_ext_dump(const struct reg_access_hca_pcnr_reg_ext *ptr_struct, FILE *fd);
/* pguid_reg_ext */
void reg_access_hca_pguid_reg_ext_pack(const struct reg_access_hca_pguid_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_pguid_reg_ext_unpack(struct reg_access_hca_pguid_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_pguid_reg_ext_print(const struct reg_access_hca_pguid_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_pguid_reg_ext_size(void);
#define REG_ACCESS_HCA_PGUID_REG_EXT_SIZE    (0x60)
void reg_access_hca_pguid_reg_ext_dump(const struct reg_access_hca_pguid_reg_ext *ptr_struct, FILE *fd);
/* pmaos_reg_ext */
void reg_access_hca_pmaos_reg_ext_pack(const struct reg_access_hca_pmaos_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_pmaos_reg_ext_unpack(struct reg_access_hca_pmaos_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_pmaos_reg_ext_print(const struct reg_access_hca_pmaos_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_pmaos_reg_ext_size(void);
#define REG_ACCESS_HCA_PMAOS_REG_EXT_SIZE    (0x10)
void reg_access_hca_pmaos_reg_ext_dump(const struct reg_access_hca_pmaos_reg_ext *ptr_struct, FILE *fd);
/* pmlp_reg_ext */
void reg_access_hca_pmlp_reg_ext_pack(const struct reg_access_hca_pmlp_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_pmlp_reg_ext_unpack(struct reg_access_hca_pmlp_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_pmlp_reg_ext_print(const struct reg_access_hca_pmlp_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_pmlp_reg_ext_size(void);
#define REG_ACCESS_HCA_PMLP_REG_EXT_SIZE    (0x40)
void reg_access_hca_pmlp_reg_ext_dump(const struct reg_access_hca_pmlp_reg_ext *ptr_struct, FILE *fd);
/* ptys_reg_ext */
void reg_access_hca_ptys_reg_ext_pack(const struct reg_access_hca_ptys_reg_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_ptys_reg_ext_unpack(struct reg_access_hca_ptys_reg_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_ptys_reg_ext_print(const struct reg_access_hca_ptys_reg_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_ptys_reg_ext_size(void);
#define REG_ACCESS_HCA_PTYS_REG_EXT_SIZE    (0x44)
void reg_access_hca_ptys_reg_ext_dump(const struct reg_access_hca_ptys_reg_ext *ptr_struct, FILE *fd);
/* resource_dump_ext */
void reg_access_hca_resource_dump_ext_pack(const struct reg_access_hca_resource_dump_ext *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_resource_dump_ext_unpack(struct reg_access_hca_resource_dump_ext *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_resource_dump_ext_print(const struct reg_access_hca_resource_dump_ext *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_resource_dump_ext_size(void);
#define REG_ACCESS_HCA_RESOURCE_DUMP_EXT_SIZE    (0x100)
void reg_access_hca_resource_dump_ext_dump(const struct reg_access_hca_resource_dump_ext *ptr_struct, FILE *fd);
/* reg_access_hca_Nodes */
void reg_access_hca_reg_access_hca_Nodes_pack(const union reg_access_hca_reg_access_hca_Nodes *ptr_struct, u_int8_t *ptr_buff);
void reg_access_hca_reg_access_hca_Nodes_unpack(union reg_access_hca_reg_access_hca_Nodes *ptr_struct, const u_int8_t *ptr_buff);
void reg_access_hca_reg_access_hca_Nodes_print(const union reg_access_hca_reg_access_hca_Nodes *ptr_struct, FILE *fd, int indent_level);
unsigned int reg_access_hca_reg_access_hca_Nodes_size(void);
#define REG_ACCESS_HCA_REG_ACCESS_HCA_NODES_SIZE    (0x300)
void reg_access_hca_reg_access_hca_Nodes_dump(const union reg_access_hca_reg_access_hca_Nodes *ptr_struct, FILE *fd);


#ifdef __cplusplus
}
#endif

#endif // REG_ACCESS_HCA_LAYOUTS_H
