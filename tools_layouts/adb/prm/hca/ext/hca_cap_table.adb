<NodesDefinition>
<config  field_mand="name, descr, size" />
<config  field_attr="name" type="ascii" />
<config  field_attr="descr" type="ascii" />
<config  field_attr="size" type="hexa" />
<config  field_attr="field_type" type="ascii" />
<config  field_attr="access" type="enum" >
	<enum  name="Index" value="INDEX" />
	<enum  name="OP" value="OP" />
	<enum  name="ReadOnly" value="RO" />
	<enum  name="ReadWrite" value="RW" />
	<enum  name="WriteOnly" value="WO" />
</config>
<config  field_attr="enum" type="enumval" />
<config  big_endian_arr="1" />
<config  field_attr="selected_by" type="ascii" used_for="node" />
<config  field_attr="union_selector" type="ascii" used_for="node" />
<config  field_attr="mlxconfig_name" type="ascii" />
<config  field_attr="mlxconfig_desc" type="ascii" />
<config  field_attr="xuefi" type="ascii" />
<config  field_attr="supported_from_version" type="ascii" />
<config  field_attr="dependency" type="ascii" />
<config  field_attr="valid_bit" type="ascii" />
<config  field_attr="tempvars" type="ascii" />
<config  field_attr="minval" type="ascii" />
<config  field_attr="maxval" type="ascii" />
<config  field_attr="rule" type="ascii" />
<config  field_attr="regex" type="ascii" />
<config  field_attr="capability" type="ascii" />
<config  field_attr="target" type="ascii" />
<config  field_attr="version" type="ascii" />
<info source_doc_name="NIC_PRM_internal" source_doc_version="0.0.65s.0.0" />
<node name="adv_rdma_capabilities"                size="0x800.0" descr="" >
	<field name="rcx_config_adp_retx_profile_id"  offset="0x0.2"    size="0x0.1" access="RW" descr="" />
	<field name="qp_cc_flowtag_rc"                offset="0x0.3"    size="0x0.1" access="RW" descr="" />
	<field name="qp_rcx_type_rc_force"            offset="0x0.4"    size="0x0.1" access="RW" descr="" />
	<field name="vhca_ctrl_plb_mode"              offset="0x0.5"    size="0x0.1" access="RW" descr="" />
	<field name="rcx_config_psn_ordering_scope"   offset="0x0.6"    size="0x0.2" access="RW" descr="" />
	<field name="timeout_retx_type_wqe"           offset="0x0.8"    size="0x0.1" access="RW" descr="" />
	<field name="rcx_config_unsolicited_packet_driven_sack" offset="0x0.9" size="0x0.1" access="RW" descr="" />
	<field name="rcx_config_cnp_generation"       offset="0x0.10"   size="0x0.1" access="RW" descr="" />
	<field name="accelerated_retx"                offset="0x0.11"   size="0x0.1" access="RW" descr="" />
	<field name="retx_psn_bitmap"                 offset="0x0.12"   size="0x0.1" access="RW" descr="" />
	<field name="vhca_ctrl_icrc_rx"               offset="0x0.13"   size="0x0.1" access="RW" descr="" />
	<field name="vhca_ctrl_icrc_tx"               offset="0x0.14"   size="0x0.1" access="RW" descr="" />
	<field name="rcx_config_solicited_sack_en"    offset="0x0.15"   size="0x0.1" access="RW" descr="" />
	<field name="upb_retx_psn_range"              offset="0x0.16"   size="0x0.1" access="RW" descr="" />
	<field name="aux_task_service_recovery_mode"  offset="0x0.17"   size="0x0.1" access="RW" descr="" />
	<field name="rcx_config_qnack"                offset="0x0.18"   size="0x0.1" access="RW" descr="" />
	<field name="rcx_config_qsack"                offset="0x0.19"   size="0x0.1" access="RW" descr="" />
	<field name="prt_config_qsack_sample_num"     offset="0x0.20"   size="0x0.1" access="RW" descr="" />
	<field name="vhca_ctrl_state"                 offset="0x0.21"   size="0x0.1" access="RW" descr="" />
	<field name="qp_rqmsn"                        offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="rcx_config_cc_window_based"      offset="0x0.23"   size="0x0.1" access="RW" descr="" />
	<field name="rcx_config_sack_freq_min"        offset="0x0.24"   size="0x0.1" access="RW" descr="" />
	<field name="transport_apps_config_handover_en" offset="0x0.25" size="0x0.1" access="RW" descr="" />
	<field name="qp_cc_flowtag"                   offset="0x0.26"   size="0x0.1" access="RW" descr="" />
	<field name="vhca_ctrl_rc_rcx_force"          offset="0x0.27"   size="0x0.1" access="RW" descr="" />
	<field name="ext_field_mutex_reg_c"           offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="ext_field_mutex_reg_c_ext"       offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="rdma_transport_manager_other_eswitch" offset="0x0.30" size="0x0.1" access="RW" descr="" />
	<field name="rdma_transport_manager"          offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="prt_config_sq_retx_wqe_total_max" offset="0x4.0"   size="0x0.16" access="RW" descr="" />
	<field name="transport_apps_backup_process_max" offset="0x4.16" size="0x0.4" access="RW" descr="" />
	<field name="ext_field_mutex_reg_c_id"        offset="0x4.20"   size="0x0.4" enum="REG_C_0_1=0x0,REG_C_2_3=0x1,REG_C_4_5=0x2,REG_C_6_7=0x3,REG_C_8_9=0x4,REG_C_10_11=0x5" access="RW" descr="" />
	<field name="rcx_config_sack_entropy_source"  offset="0x4.24"   size="0x0.4" access="RW" descr="" />
	<field name="rcx_config_max_num"              offset="0x4.28"   size="0x0.3" access="RW" descr="" />
	<field name="rx_ooo_psn_win_size"             offset="0x8.0"    size="0x0.8" enum="PSN_WIN_512=0x1,PSN_WIN_1K=0x2,PSN_WIN_2K=0x4,PSN_WIN_4K=0x8,PSN_WIN_8K=0x10,PSN_WIN_16K=0x20,PSN_WIN_32K=0x40,PSN_WIN_64K=0x80" access="RW" descr="" />
	<field name="message_based_qp_and_striding_wq" offset="0x8.8"   size="0x0.8" enum="TS_RC=0x1,TS_UC=0x2,TS_DC=0x4,TS_UD=0x8,TS_XRC=0x20" access="RW" descr="" />
	<field name="ps_user_context_max_log_size"    offset="0x8.16"   size="0x0.8" access="RW" descr="" />
	<field name="mp_max_num_queues"               offset="0x8.24"   size="0x0.8" access="RW" descr="" />
	<field name="vhca_ctrl_rdma_transport_num_max" offset="0xc.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_receive_send_message_size_stride" offset="0xc.16" size="0x0.16" access="RW" descr="" />
	<field name="max_receive_send_message_size_byte" offset="0x10.0" size="0x4.0" access="RW" descr="" />
	<field name="prt_config_retx_mode"            offset="0x14.0"   size="0x0.16" access="RW" descr="" />
	<field name="prt_config_queue_array_max_size" offset="0x14.16"  size="0x0.8" access="RW" descr="" />
	<field name="rcx_config_sack_freq_min_max"    offset="0x14.24"  size="0x0.8" access="RW" descr="" />
	<field name="prt_config_sq_retx_max"          offset="0x18.0"   size="0x0.8" access="RW" descr="" />
	<field name="prt_config_cq_to_notify_max"     offset="0x18.8"   size="0x0.8" access="RW" descr="" />
	<field name="prt_config_rq_sack_retx_max"     offset="0x18.16"  size="0x0.8" access="RW" descr="" />
	<field name="prt_config_rq_sack_gen_max"      offset="0x18.24"  size="0x0.8" access="RW" descr="" />
	<field name="cc_hint_num_max"                 offset="0x1c.0"   size="0x0.16" access="RW" descr="" />
	<field name="cc_hint_status_size_max"         offset="0x1c.16"  size="0x0.8" access="RW" descr="" />
	<field name="cc_hint_size_max"                offset="0x1c.24"  size="0x0.8" access="RW" descr="" />
	<field name="rcx_config_connection_profile"   offset="0x20.0"   size="0x4.0" access="RW" descr="" />
	<field name="prt_config_vhca_queue_array_size_max" offset="0x24.0" size="0x0.12" access="RW" descr="" />
	<field name="rcx_config_cc_window_based_unit" offset="0x24.16"  size="0x0.8" access="RW" descr="" />
	<field name="rcx_config_rx_ooo_psn_win_size"  offset="0x24.24"  size="0x0.8" enum="PSN_WIN_512=0x1,PSN_WIN_1K=0x2,PSN_WIN_2K=0x4,PSN_WIN_4K=0x8,PSN_WIN_8K=0x10,PSN_WIN_16K=0x20,PSN_WIN_32K=0x40,PSN_WIN_64K=0x80" access="RW" descr="" />
	<field name="icrc_profile_start_word_offset_max" offset="0x28.0" size="0x0.16" access="RW" descr="" />
	<field name="ext_field_mutex_reg_c_id_ext"    offset="0x28.24"  size="0x0.8" enum="REG_C_0_1=0x0,REG_C_2_3=0x1,REG_C_4_5=0x2,REG_C_6_7=0x3,REG_C_8_9=0x4,REG_C_10_11=0x5,REG_C_12_13=0x6,REG_C_14_15=0x7,REG_C_16_17=0x8,REG_C_18_19=0x9,REG_C_20_21=0xa,REG_C_22_23=0xb,REG_C_24_25=0xc,REG_C_26_27=0xd,REG_C_28_29=0xe,REG_C_30_31=0xf,REG_C_32_33=0x10,REG_C_34_35=0x11,REG_C_36_37=0x12,REG_C_38_39=0x13,REG_C_40_41=0x14,REG_C_42_43=0x15,REG_C_44_45=0x16,REG_C_46_47=0x17" access="RW" descr="" />
	<field name="upb_size_max"                    offset="0x2c.0"   size="0x4.0" access="RW" descr="" />
	<field name="rdma_transport_rx_flow_table_properties" offset="0x40.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="rdma_transport_tx_flow_table_properties" offset="0x80.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="rdma_transport_rx_ft_field_support_2" offset="0xc0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="rdma_transport_tx_ft_field_support_2" offset="0xd0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="rdma_transport_rx_ft_field_bitmask_support_2" offset="0xe0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="rdma_transport_tx_ft_field_bitmask_support_2" offset="0xf0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="rdma_transport_rx_header_modify" offset="0x100.0"  size="0x80.0" subnode="header_modify_cap_properties" access="RW" descr="" />
	<field name="rdma_transport_tx_header_modify" offset="0x180.0"  size="0x80.0" subnode="header_modify_cap_properties" access="RW" descr="" />
	<field name="nic_rx_class_flow_table_properties" offset="0x200.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="nic_rx_class_ft_field_support_2" offset="0x240.0"  size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="nic_rx_class_ft_field_bitmask_support_2" offset="0x250.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="nic_rx_class_header_modify"      offset="0x260.0"  size="0x80.0" subnode="header_modify_cap_properties" access="RW" descr="" />
	<field name="icrc_profile_start_anchor"       offset="0x2e0.0"  size="0x8.0" subnode="uint64" access="RW" descr="" />
</node>

<node name="adv_virtualization_capabilities"      size="0x100.0" descr="" >
	<field name="pg_track_log_max_addr_space"     offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="pg_track_log_min_addr_space"     offset="0x0.8"    size="0x0.8" access="RW" descr="" />
	<field name="pg_track_max_num_range"          offset="0x0.16"   size="0x0.8" access="RW" descr="" />
	<field name="pg_track_log_max_num"            offset="0x0.24"   size="0x0.5" access="RW" descr="" />
	<field name="pg_track_log_max_page_size"      offset="0x4.0"    size="0x0.5" access="RW" descr="" />
	<field name="pg_track_log_min_page_size"      offset="0x4.8"    size="0x0.5" access="RW" descr="" />
	<field name="pg_track_log_max_msg_size"       offset="0x4.16"   size="0x0.5" access="RW" descr="" />
	<field name="pg_track_log_min_msg_size"       offset="0x4.24"   size="0x0.5" access="RW" descr="" />
</node>

<node name="atomic_caps"                          size="0x100.0" descr="" >
	<field name="supported_atomic_req_8B_endianness_mode_1" offset="0x8.25" size="0x0.1" access="RW" descr="" />
	<field name="atomic_req_8b_endianness_mode"   offset="0x8.30"   size="0x0.2" enum="big=0x0,according_to_host_endianness=0x1" access="RW" descr="" />
	<field name="atomic_operations"               offset="0x10.0"   size="0x0.16" enum="Atomic_Compare_and_Swap_supported=0x1,Atomic_Fetch_and_Add_supported=0x2,Atomic_Masked_Compare_and_Swap_supported=0x4,Atomic_Masked_Fetch_and_Add_supported=0x8,remote_micro_applications_supported=0x10" access="RW" descr="" />
	<field name="atomic_size_qp"                  offset="0x14.0"   size="0x0.16" enum="byte_1=0x1,bytes_2=0x2,bytes_4=0x4,bytes_8=0x8,bytes_16=0x10,bytes_32=0x20,bytes_64=0x40,bytes_128=0x80,bytes_256=0x100" access="RW" descr="" />
	<field name="atomic_size_dc"                  offset="0x18.0"   size="0x0.16" enum="byte_1=0x1,bytes_2=0x2,bytes_4=0x4,bytes_8=0x8,bytes_16=0x10,bytes_32=0x20,bytes_64=0x40,bytes_128=0x80,bytes_256=0x100" access="RW" descr="" />
	<field name="load_remote_micro_app_4byte"     offset="0x20.0"   size="0x4.0" access="RW" descr="" />
	<field name="load_remote_micro_app_8byte"     offset="0x24.0"   size="0x4.0" access="RW" descr="" />
	<field name="store_remote_micro_app_4byte"    offset="0x28.0"   size="0x4.0" access="RW" descr="" />
	<field name="store_remote_micro_app_8byte"    offset="0x2c.0"   size="0x4.0" access="RW" descr="" />
	<field name="swap_pci_atomic"                 offset="0x50.0"   size="0x0.16" enum="Bytes_4=0x1,Bytes_8=0x2,Bytes_16=0x4" access="RW" descr="" />
	<field name="fetch_add_pci_atomic"            offset="0x50.16"  size="0x0.16" enum="Bytes_4=0x1,Bytes_8=0x2,Bytes_16=0x4" access="RW" descr="" />
	<field name="compare_swap_pci_atomic"         offset="0x54.16"  size="0x0.16" enum="Bytes_4=0x1,Bytes_8=0x2,Bytes_16=0x4" access="RW" descr="" />
</node>

<node name="cc_prov_capabilities"                 size="0x100.0" descr="" >
	<field name="cc_service_cap"                  offset="0x0.0"    size="0x100.0" low_bound="0" high_bound="63" access="RW" descr="" />
</node>

<node name="cmd_hca_cap"                          size="0x100.0" descr="" >
	<field name="vhca_resource_manager"           offset="0x0.0"    size="0x0.1" access="RW" descr="" />
	<field name="log_sha_mmo_max_size"            offset="0x0.8"    size="0x0.5" access="RW" descr="" />
	<field name="lag_queue_affinity_active_port"  offset="0x0.13"   size="0x0.1" access="RW" descr="" />
	<field name="emulated_dev_mkey_crossing_access_disabled" offset="0x0.14" size="0x0.1" access="RW" descr="" />
	<field name="shared_object_to_user_object_allowed" offset="0x0.15" size="0x0.1" access="RW" descr="" />
	<field name="flow_counter_access_aso_opc_mod" offset="0x0.16"   size="0x0.8" access="RW" descr="" />
	<field name="abs_native_port_num"             offset="0x0.24"   size="0x0.1" access="RW" descr="" />
	<field name="page_request_disable"            offset="0x0.25"   size="0x0.1" access="RW" descr="" />
	<field name="eq_dbr"                          offset="0x0.26"   size="0x0.1" access="RW" descr="" />
	<field name="lightweight_eq"                  offset="0x0.27"   size="0x0.1" access="RW" descr="" />
	<field name="query_match_sample_info"         offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="flow_counter_access_aso"         offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="alloc_flow_counter_pd"           offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="access_other_hca_roce"           offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="vhca_id"                         offset="0x4.0"    size="0x0.16" access="RW" descr="" />
	<field name="transpose_max_element_size"      offset="0x4.16"   size="0x0.8" access="RW" descr="" />
	<field name="event_on_vhca_state_invalid"     offset="0x4.24"   size="0x0.1" access="RW" descr="" />
	<field name="event_on_vhca_state_allocated"   offset="0x4.25"   size="0x0.1" access="RW" descr="" />
	<field name="event_on_vhca_state_active"      offset="0x4.26"   size="0x0.1" access="RW" descr="" />
	<field name="event_on_vhca_state_in_use"      offset="0x4.27"   size="0x0.1" access="RW" descr="" />
	<field name="event_on_vhca_state_teardown_request" offset="0x4.28" size="0x0.1" access="RW" descr="" />
	<field name="dtor"                            offset="0x4.29"   size="0x0.1" access="RW" descr="" />
	<field name="create_lag_when_not_master_up"   offset="0x4.30"   size="0x0.1" access="RW" descr="" />
	<field name="hca_cap_2"                       offset="0x4.31"   size="0x0.1" access="RW" descr="" />
	<field name="transpose_max_size"              offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="transpose_max_rows"              offset="0x8.16"   size="0x0.8" access="RW" descr="" />
	<field name="transpose_max_cols"              offset="0x8.24"   size="0x0.8" access="RW" descr="" />
	<field name="log_decompress_mmo_max_size"     offset="0xc.0"    size="0x0.5" access="RW" descr="" />
	<field name="decompress_lz4_checksum_v2"      offset="0xc.5"    size="0x0.1" access="RW" descr="" />
	<field name="decompress_lz4_no_checksum_v2"   offset="0xc.6"    size="0x0.1" access="RW" descr="" />
	<field name="decompress_lz4_data_only_v2"     offset="0xc.7"    size="0x0.1" access="RW" descr="" />
	<field name="log_compress_mmo_max_size"       offset="0xc.8"    size="0x0.5" access="RW" descr="" />
	<field name="decompress_snappy_v2"            offset="0xc.13"   size="0x0.1" access="RW" descr="" />
	<field name="ibl2_tx_vl15"                    offset="0xc.14"   size="0x0.1" access="RW" descr="" />
	<field name="relaxed_ordering_write_pci_enabled" offset="0xc.15" size="0x0.1" access="RW" descr="" />
	<field name="log_dma_mmo_max_size"            offset="0xc.16"   size="0x0.5" access="RW" descr="" />
	<field name="init2init_qp_drain_sigerr"       offset="0xc.21"   size="0x0.1" access="RW" descr="" />
	<field name="ibl2_qp"                         offset="0xc.22"   size="0x0.1" access="RW" descr="" />
	<field name="ibl2_delay_drop"                 offset="0xc.23"   size="0x0.1" access="RW" descr="" />
	<field name="log_regexp_mmo_max_size"         offset="0xc.24"   size="0x0.5" access="RW" descr="" />
	<field name="qp_data_in_order"                offset="0xc.29"   size="0x0.1" access="RW" descr="" />
	<field name="sw_steering_icm_large_scale_steering" offset="0xc.30" size="0x0.1" access="RW" descr="" />
	<field name="resources_on_virtio_fs_emulation_manager" offset="0xc.31" size="0x0.1" access="RW" descr="" />
	<field name="log_max_qp"                      offset="0x10.0"   size="0x0.5" access="RW" descr="" />
	<field name="dynamic_qp_allocation"           offset="0x10.5"   size="0x0.1" access="RW" descr="" />
	<field name="wqe_index_ignore_cap"            offset="0x10.6"   size="0x0.1" access="RW" descr="" />
	<field name="prio_tag_required"               offset="0x10.7"   size="0x0.1" access="RW" descr="" />
	<field name="pcie_hanged"                     offset="0x10.8"   size="0x0.1" access="RW" descr="" />
	<field name="nvmeotcp"                        offset="0x10.9"   size="0x0.1" access="RW" descr="" />
	<field name="comm_channel_cross_esw"          offset="0x10.10"  size="0x0.1" access="RW" descr="" />
	<field name="comm_channel_dc"                 offset="0x10.11"  size="0x0.1" access="RW" descr="" />
	<field name="isolate_vl_tc_new"               offset="0x10.12"  size="0x0.1" access="RW" descr="" />
	<field name="rc_qp_create_on_init"            offset="0x10.13"  size="0x0.1" access="RW" descr="" />
	<field name="rc_qp_init2rts"                  offset="0x10.14"  size="0x0.1" access="RW" descr="" />
	<field name="event_cap"                       offset="0x10.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_qp_sz"                   offset="0x10.16"  size="0x0.8" access="RW" descr="" />
	<field name="log_max_srq_sz"                  offset="0x10.24"  size="0x0.8" access="RW" descr="" />
	<field name="scatter_fcs_w_decap_disable"     offset="0x14.4"   size="0x0.1" access="RW" descr="" />
	<field name="shampo_old"                      offset="0x14.5"   size="0x0.1" access="RW" descr="" />
	<field name="go_back_n"                       offset="0x14.6"   size="0x0.1" access="RW" descr="" />
	<field name="selective_repeat"                offset="0x14.7"   size="0x0.1" access="RW" descr="" />
	<field name="ts_cqe_to_dest_cqn"              offset="0x14.13"  size="0x0.1" access="RW" descr="" />
	<field name="uplink_follow"                   offset="0x14.14"  size="0x0.1" access="RW" descr="" />
	<field name="psp_old"                         offset="0x14.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_srq"                     offset="0x14.16"  size="0x0.5" access="RW" descr="" />
	<field name="isolate_vl_tc"                   offset="0x14.21"  size="0x0.1" access="RW" descr="" />
	<field name="reg_c_preserve"                  offset="0x14.22"  size="0x0.1" access="RW" descr="" />
	<field name="allow_pause_tx"                  offset="0x14.23"  size="0x0.1" access="RW" descr="" />
	<field name="regexp_num_of_engines"           offset="0x14.24"  size="0x0.4" access="RW" descr="" />
	<field name="ece"                             offset="0x14.28"  size="0x0.1" access="RW" descr="" />
	<field name="regexp_alloc_onbehalf_umem"      offset="0x14.29"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_cq"                      offset="0x18.0"   size="0x0.5" access="RW" descr="" />
	<field name="virtio_blk_device_emulation_manager" offset="0x18.5" size="0x0.1" access="RW" descr="" />
	<field name="virtio_net_device_emulation_manager" offset="0x18.6" size="0x0.1" access="RW" descr="" />
	<field name="upt_device_emulation_manager"    offset="0x18.7"   size="0x0.1" access="RW" descr="" />
	<field name="max_num_of_fixed_buffers_per_mkey" offset="0x18.8" size="0x0.5" access="RW" descr="" />
	<field name="access_register_user"            offset="0x18.13"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_cq_sz"                   offset="0x18.16"  size="0x0.8" access="RW" descr="" />
	<field name="max_sgl_for_optimized_performance" offset="0x18.24" size="0x0.8" access="RW" descr="" />
	<field name="log_max_eq"                      offset="0x1c.0"   size="0x0.4" access="RW" descr="" />
	<field name="fast_teardown"                   offset="0x1c.4"   size="0x0.1" access="RW" descr="" />
	<field name="resources_on_nvme_emulation_manager" offset="0x1c.5" size="0x0.1" access="RW" descr="" />
	<field name="dpp"                             offset="0x1c.6"   size="0x0.1" access="RW" descr="" />
	<field name="dump_fill_mkey"                  offset="0x1c.7"   size="0x0.1" access="RW" descr="" />
	<field name="repeated_mkey"                   offset="0x1c.8"   size="0x0.1" access="RW" descr="" />
	<field name="terminate_scatter_list_mkey"     offset="0x1c.9"   size="0x0.1" access="RW" descr="" />
	<field name="nvme_device_emulation_manager"   offset="0x1c.10"  size="0x0.1" access="RW" descr="" />
	<field name="hotplug_manager"                 offset="0x1c.11"  size="0x0.1" access="RW" descr="" />
	<field name="m_vhca_mk"                       offset="0x1c.12"  size="0x0.1" access="RW" descr="" />
	<field name="m_pci_port"                      offset="0x1c.13"  size="0x0.1" access="RW" descr="" />
	<field name="as_notify"                       offset="0x1c.14"  size="0x0.1" access="RW" descr="" />
	<field name="tunneled_atomic"                 offset="0x1c.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_mkey"                    offset="0x1c.16"  size="0x0.6" access="RW" descr="" />
	<field name="relaxed_ordering_read_pci_enabled" offset="0x1c.22" size="0x0.1" access="RW" descr="" />
	<field name="mkc_order_write_after_write_ro"  offset="0x1c.23"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_eq_sz"                   offset="0x1c.24"  size="0x0.8" access="RW" descr="" />
	<field name="log_max_klm_list_size"           offset="0x20.0"   size="0x0.6" access="RW" descr="" />
	<field name="null_mkey"                       offset="0x20.6"   size="0x0.1" access="RW" descr="" />
	<field name="umr_extended_translation_offset" offset="0x20.7"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_bsf_list_size"           offset="0x20.8"   size="0x0.6" access="RW" descr="" />
	<field name="hard_coded_1"                    offset="0x20.14"  size="0x0.1" access="RW" descr="" />
	<field name="force_teardown"                  offset="0x20.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_mrw_sz"                  offset="0x20.16"  size="0x0.7" access="RW" descr="" />
	<field name="fixed_buffer_size"               offset="0x20.23"  size="0x0.1" access="RW" descr="" />
	<field name="max_indirection"                 offset="0x20.24"  size="0x0.8" access="RW" descr="" />
	<field name="log_max_ra_res_dc"               offset="0x24.0"   size="0x0.6" access="RW" descr="" />
	<field name="vnic_env_cq_overrun"             offset="0x24.6"   size="0x0.1" access="RW" descr="" />
	<field name="ooo_sl_mask"                     offset="0x24.7"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_static_sq_wq"            offset="0x24.8"   size="0x0.5" access="RW" descr="" />
	<field name="vnic_env_eth_wqe_too_small"      offset="0x24.13"  size="0x0.1" access="RW" descr="" />
	<field name="eth_wqe_too_small_mode"          offset="0x24.14"  size="0x0.1" access="RW" descr="" />
	<field name="vhca_trust_level_reg"            offset="0x24.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_ra_req_dc"               offset="0x24.16"  size="0x0.6" access="RW" descr="" />
	<field name="resources_on_virtio_blk_emulation_manager" offset="0x24.22" size="0x0.1" access="RW" descr="" />
	<field name="resources_on_virtio_net_emulation_manager" offset="0x24.23" size="0x0.1" access="RW" descr="" />
	<field name="log_max_static_sq_wq_size"       offset="0x24.24"  size="0x0.5" access="RW" descr="" />
	<field name="qpc_extension"                   offset="0x24.29"  size="0x0.1" access="RW" descr="" />
	<field name="ats_ro_dependence"               offset="0x24.30"  size="0x0.1" access="RW" descr="" />
	<field name="non_wire_sq"                     offset="0x24.31"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_ra_res_qp"               offset="0x28.0"   size="0x0.6" access="RW" descr="" />
	<field name="decompress_mmo_sq_v1"            offset="0x28.6"   size="0x0.1" access="RW" descr="" />
	<field name="compress_mmo_sq"                 offset="0x28.7"   size="0x0.1" access="RW" descr="" />
	<field name="compress_min_block_size"         offset="0x28.8"   size="0x0.4" access="RW" descr="" />
	<field name="dma_mmo_sq"                      offset="0x28.12"  size="0x0.1" access="RW" descr="" />
	<field name="rts2rts_lag_tx_port_affinity"    offset="0x28.13"  size="0x0.1" access="RW" descr="" />
	<field name="rts2rts_udp_sport"               offset="0x28.14"  size="0x0.1" access="RW" descr="" />
	<field name="rtr2rts_qp_counters_set_id"      offset="0x28.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_ra_req_qp"               offset="0x28.16"  size="0x0.6" access="RW" descr="" />
	<field name="roce_accl"                       offset="0x28.22"  size="0x0.1" access="RW" descr="" />
	<field name="sig_crc32c"                      offset="0x28.23"  size="0x0.1" access="RW" descr="" />
	<field name="sig_crc64_xp10"                  offset="0x28.24"  size="0x0.1" access="RW" descr="" />
	<field name="release_all_pages"               offset="0x28.26"  size="0x0.1" access="RW" descr="" />
	<field name="cc_roce_ecn_rp_burst_decouple"   offset="0x28.27"  size="0x0.1" access="RW" descr="" />
	<field name="cc_roce_ecn_rp_dynamic_g"        offset="0x28.28"  size="0x0.1" access="RW" descr="" />
	<field name="cc_roce_ecn_rp_dynamic_ai"       offset="0x28.29"  size="0x0.1" access="RW" descr="" />
	<field name="cc_roce_ecn_rp_dynamic_rtt"      offset="0x28.30"  size="0x0.1" access="RW" descr="" />
	<field name="cc_roce_ecn_rp_classify_mode"    offset="0x28.31"  size="0x0.1" access="RW" descr="" />
	<field name="gid_table_size"                  offset="0x2c.0"   size="0x0.16" enum="gid_entries_8=0x0,gid_entries_16=0x1,gid_entries_32=0x2,gid_entries_64=0x3,gid_entries_128=0x4" access="RW" descr="" />
	<field name="qcam_reg"                        offset="0x2c.16"  size="0x0.1" access="RW" descr="" />
	<field name="cwcam_reg"                       offset="0x2c.17"  size="0x0.1" access="RW" descr="" />
	<field name="sbcam_reg"                       offset="0x2c.18"  size="0x0.1" access="RW" descr="" />
	<field name="vnic_env_int_rq_oob"             offset="0x2c.19"  size="0x0.1" access="RW" descr="" />
	<field name="gen3_cc_negotiation"             offset="0x2c.20"  size="0x0.1" access="RW" descr="" />
	<field name="rts2rts_qp_dscp"                 offset="0x2c.21"  size="0x0.1" access="RW" descr="" />
	<field name="rts2rts_qp_counters_set_id"      offset="0x2c.22"  size="0x0.1" access="RW" descr="" />
	<field name="rnr_nak_q_counters"              offset="0x2c.23"  size="0x0.1" access="RW" descr="" />
	<field name="rts2rts_qp_rmp"                  offset="0x2c.24"  size="0x0.1" access="RW" descr="" />
	<field name="pkey_table_size_ro"              offset="0x2c.25"  size="0x0.1" access="RW" descr="" />
	<field name="gid_table_size_ro"               offset="0x2c.26"  size="0x0.1" access="RW" descr="" />
	<field name="cache_line_128byte"              offset="0x2c.27"  size="0x0.1" access="RW" descr="" />
	<field name="start_pad"                       offset="0x2c.28"  size="0x0.1" access="RW" descr="" />
	<field name="cc_modify_allowed"               offset="0x2c.29"  size="0x0.1" access="RW" descr="" />
	<field name="cc_query_allowed"                offset="0x2c.30"  size="0x0.1" access="RW" descr="" />
	<field name="end_pad"                         offset="0x2c.31"  size="0x0.1" access="RW" descr="" />
	<field name="pkey_table_size"                 offset="0x30.0"   size="0x0.16" enum="entries_128=0x0,entries_256=0x1,entries_512=0x2,entries_1k=0x3,entries_2k=0x4,entries_4k=0x5" access="RW" descr="" />
	<field name="max_qp_cnt"                      offset="0x30.16"  size="0x0.10" access="RW" descr="" />
	<field name="rq_delay_drop"                   offset="0x30.26"  size="0x0.1" access="RW" descr="" />
	<field name="modify_rq_counters_set_id"       offset="0x30.27"  size="0x0.1" access="RW" descr="" />
	<field name="debug"                           offset="0x30.28"  size="0x0.1" access="RW" descr="" />
	<field name="retransmission_q_counters"       offset="0x30.29"  size="0x0.1" access="RW" descr="" />
	<field name="vport_counters"                  offset="0x30.30"  size="0x0.1" access="RW" descr="" />
	<field name="out_of_seq_cnt"                  offset="0x30.31"  size="0x0.1" access="RW" descr="" />
	<field name="num_ports"                       offset="0x34.0"   size="0x0.8" access="RW" descr="" />
	<field name="port_type"                       offset="0x34.8"   size="0x0.2" enum="IB=0x0,Ethernet=0x1" access="RW" descr="" />
	<field name="beacon_led"                      offset="0x34.10"  size="0x0.1" access="RW" descr="" />
	<field name="disable_link_up_by_init_hca"     offset="0x34.11"  size="0x0.1" access="RW" descr="" />
	<field name="pulse_gen_control"               offset="0x34.12"  size="0x0.1" access="RW" descr="" />
	<field name="port_checks"                     offset="0x34.13"  size="0x0.1" access="RW" descr="" />
	<field name="enhanced_retransmission_q_counters" offset="0x34.14" size="0x0.1" access="RW" descr="" />
	<field name="port_module_event"               offset="0x34.15"  size="0x0.1" access="RW" descr="" />
	<field name="local_ca_ack_delay"              offset="0x34.16"  size="0x0.5" access="RW" descr="" />
	<field name="pcam_reg"                        offset="0x34.21"  size="0x0.1" access="RW" descr="" />
	<field name="mcam_reg"                        offset="0x34.22"  size="0x0.1" access="RW" descr="" />
	<field name="device_memory"                   offset="0x34.23"  size="0x0.1" access="RW" descr="" />
	<field name="eswitch_manager"                 offset="0x34.24"  size="0x0.1" access="RW" descr="" />
	<field name="nic_flow_table"                  offset="0x34.25"  size="0x0.1" access="RW" descr="" />
	<field name="ets"                             offset="0x34.26"  size="0x0.1" access="RW" descr="" />
	<field name="vnic_env_queue_counters"         offset="0x34.27"  size="0x0.1" access="RW" descr="" />
	<field name="eth_virt"                        offset="0x34.28"  size="0x0.1" access="RW" descr="" />
	<field name="ib_virt"                         offset="0x34.29"  size="0x0.1" access="RW" descr="" />
	<field name="vhca_group_manager"              offset="0x34.30"  size="0x0.1" access="RW" descr="" />
	<field name="vport_group_manager"             offset="0x34.31"  size="0x0.1" access="RW" descr="" />
	<field name="wol_p"                           offset="0x38.0"   size="0x0.1" access="RW" descr="" />
	<field name="wol_u"                           offset="0x38.1"   size="0x0.1" access="RW" descr="" />
	<field name="wol_m"                           offset="0x38.2"   size="0x0.1" access="RW" descr="" />
	<field name="wol_b"                           offset="0x38.3"   size="0x0.1" access="RW" descr="" />
	<field name="wol_a"                           offset="0x38.4"   size="0x0.1" access="RW" descr="" />
	<field name="wol_g"                           offset="0x38.5"   size="0x0.1" access="RW" descr="" />
	<field name="wol_s"                           offset="0x38.6"   size="0x0.1" access="RW" descr="" />
	<field name="ib_port_sniffer"                 offset="0x38.7"   size="0x0.1" access="RW" descr="" />
	<field name="rol_g"                           offset="0x38.8"   size="0x0.1" access="RW" descr="" />
	<field name="rol_s"                           offset="0x38.9"   size="0x0.1" access="RW" descr="" />
	<field name="fpga"                            offset="0x38.10"  size="0x0.1" access="RW" descr="" />
	<field name="afu_owner"                       offset="0x38.11"  size="0x0.1" access="RW" descr="" />
	<field name="multi_prio_sq"                   offset="0x38.12"  size="0x0.1" access="RW" descr="" />
	<field name="general_notification_event"      offset="0x38.13"  size="0x0.1" access="RW" descr="" />
	<field name="dcbx"                            offset="0x38.14"  size="0x0.1" access="RW" descr="" />
	<field name="temp_warn_event"                 offset="0x38.15"  size="0x0.1" access="RW" descr="" />
	<field name="max_tc"                          offset="0x38.16"  size="0x0.4" access="RW" descr="" />
	<field name="traffic_fast_control"            offset="0x38.20"  size="0x0.1" access="RW" descr="" />
	<field name="dp_ordering_ooo_rw_rc"           offset="0x38.21"  size="0x0.1" access="RW" descr="" />
	<field name="dp_ordering_ooo_rw_dc"           offset="0x38.22"  size="0x0.1" access="RW" descr="" />
	<field name="dp_ordering_ooo_rw_xrc"          offset="0x38.23"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_msg"                     offset="0x38.24"  size="0x0.5" access="RW" descr="" />
	<field name="pps_modify"                      offset="0x38.29"  size="0x0.1" access="RW" descr="" />
	<field name="pps"                             offset="0x38.30"  size="0x0.1" access="RW" descr="" />
	<field name="cqe_version"                     offset="0x3c.0"   size="0x0.4" access="RW" descr="" />
	<field name="wqe_based_flow_table_update_cap" offset="0x3c.4"   size="0x0.1" access="RW" descr="" />
	<field name="stat_rate_200"                   offset="0x3c.5"   size="0x0.1" access="RW" descr="" />
	<field name="flow_group_type_hash_split"      offset="0x3c.6"   size="0x0.1" access="RW" descr="" />
	<field name="init2_lag_tx_port_affinity"      offset="0x3c.7"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_extended_rnr_retry"      offset="0x3c.8"   size="0x0.5" access="RW" descr="" />
	<field name="init2rtr_drain_sigerr"           offset="0x3c.13"  size="0x0.1" access="RW" descr="" />
	<field name="pci_sync_for_fw_update_event"    offset="0x3c.14"  size="0x0.1" access="RW" descr="" />
	<field name="sig_block_4048"                  offset="0x3c.15"  size="0x0.1" access="RW" descr="" />
	<field name="stat_rate_support"               offset="0x3c.16"  size="0x0.16" access="RW" descr="" />
	<field name="extended_retry_count"            offset="0x40.0"   size="0x0.1" access="RW" descr="" />
	<field name="atomic"                          offset="0x40.1"   size="0x0.1" access="RW" descr="" />
	<field name="roce"                            offset="0x40.2"   size="0x0.1" access="RW" descr="" />
	<field name="eth_net_offloads"                offset="0x40.3"   size="0x0.1" access="RW" descr="" />
	<field name="qos"                             offset="0x40.4"   size="0x0.1" access="RW" descr="" />
	<field name="dct"                             offset="0x40.5"   size="0x0.1" access="RW" descr="" />
	<field name="rf"                              offset="0x40.6"   size="0x0.1" access="RW" descr="" />
	<field name="sho"                             offset="0x40.8"   size="0x0.1" access="RW" descr="" />
	<field name="bsf_in_create_mkey"              offset="0x40.9"   size="0x0.1" access="RW" descr="" />
	<field name="sctr_data_cqe"                   offset="0x40.10"  size="0x0.1" access="RW" descr="" />
	<field name="wq_signature"                    offset="0x40.11"  size="0x0.1" access="RW" descr="" />
	<field name="e_psv"                           offset="0x40.12"  size="0x0.1" access="RW" descr="" />
	<field name="sigerr_cqe"                      offset="0x40.13"  size="0x0.1" access="RW" descr="" />
	<field name="cmdif_checksum"                  offset="0x40.14"  size="0x0.2" enum="disabled=0x0,initial_state=0x1,enabled=0x3" access="RW" descr="" />
	<field name="drain_sigerr"                    offset="0x40.16"  size="0x0.1" access="RW" descr="" />
	<field name="dc_cnak_trace"                   offset="0x40.17"  size="0x0.1" access="RW" descr="" />
	<field name="dc_connect_qp"                   offset="0x40.18"  size="0x0.1" access="RW" descr="" />
	<field name="dc_req_sctr_data_cqe"            offset="0x40.19"  size="0x0.1" access="RW" descr="" />
	<field name="umr_fence"                       offset="0x40.20"  size="0x0.2" enum="STRONG=0x0,SMALL=0x1,NONE=0x2" access="RW" descr="" />
	<field name="umr_indirect_mkey_disabled"      offset="0x40.22"  size="0x0.1" access="RW" descr="" />
	<field name="umr_modify_atomic_disabled"      offset="0x40.23"  size="0x0.1" access="RW" descr="" />
	<field name="umr_modify_entity_size_disabled" offset="0x40.24"  size="0x0.1" access="RW" descr="" />
	<field name="repeated_block_disabled"         offset="0x40.25"  size="0x0.1" access="RW" descr="" />
	<field name="ib_link_list_striding_wq"        offset="0x40.26"  size="0x0.1" access="RW" descr="" />
	<field name="ipoib_basic_offloads"            offset="0x40.27"  size="0x0.1" access="RW" descr="" />
	<field name="ipoib_enhanced_offloads"         offset="0x40.28"  size="0x0.1" access="RW" descr="" />
	<field name="eth_striding_wq"                 offset="0x40.30"  size="0x0.1" access="RW" descr="" />
	<field name="compact_address_vector"          offset="0x40.31"  size="0x0.1" access="RW" descr="" />
	<field name="rc"                              offset="0x44.0"   size="0x0.1" access="RW" descr="" />
	<field name="uc"                              offset="0x44.1"   size="0x0.1" access="RW" descr="" />
	<field name="ud"                              offset="0x44.2"   size="0x0.1" access="RW" descr="" />
	<field name="xrc"                             offset="0x44.3"   size="0x0.1" access="RW" descr="" />
	<field name="dc_v2"                           offset="0x44.4"   size="0x0.1" access="RW" descr="" />
	<field name="initiator_src_dct"               offset="0x44.5"   size="0x0.1" access="RW" descr="" />
	<field name="rts2rts_primary_sl"              offset="0x44.6"   size="0x0.1" access="RW" descr="" />
	<field name="set_deth_sqpn"                   offset="0x44.7"   size="0x0.1" access="RW" descr="" />
	<field name="pkv"                             offset="0x44.8"   size="0x0.1" access="RW" descr="" />
	<field name="qkv"                             offset="0x44.9"   size="0x0.1" access="RW" descr="" />
	<field name="initiator_src_dct_in_cqe"        offset="0x44.10"  size="0x0.1" access="RW" descr="" />
	<field name="ipoib_enhanced_pkey_change"      offset="0x44.11"  size="0x0.1" access="RW" descr="" />
	<field name="ib_cyclic_striding_wq"           offset="0x44.12"  size="0x0.1" access="RW" descr="" />
	<field name="qp_e2e_packet_based"             offset="0x44.13"  size="0x0.1" access="RW" descr="" />
	<field name="imaicl"                          offset="0x44.14"  size="0x0.1" access="RW" descr="" />
	<field name="umr_ptr_rlkey"                   offset="0x44.15"  size="0x0.1" access="RW" descr="" />
	<field name="vector_calc"                     offset="0x44.16"  size="0x0.1" access="RW" descr="" />
	<field name="apm"                             offset="0x44.17"  size="0x0.1" access="RW" descr="" />
	<field name="atm"                             offset="0x44.18"  size="0x0.1" access="RW" descr="" />
	<field name="cd"                              offset="0x44.19"  size="0x0.1" access="RW" descr="" />
	<field name="cq_period_start_from_cqe"        offset="0x44.20"  size="0x0.1" access="RW" descr="" />
	<field name="scqe_break_moderation"           offset="0x44.21"  size="0x0.1" access="RW" descr="" />
	<field name="exponential_backoff"             offset="0x44.22"  size="0x0.1" access="RW" descr="" />
	<field name="block_lb_mc"                     offset="0x44.23"  size="0x0.1" access="RW" descr="" />
	<field name="pg"                              offset="0x44.24"  size="0x0.1" access="RW" descr="" />
	<field name="cq_eq_remap"                     offset="0x44.25"  size="0x0.1" access="RW" descr="" />
	<field name="ib_striding_wq_cq_first_indication" offset="0x44.26" size="0x0.1" access="RW" descr="" />
	<field name="cq_invalidate"                   offset="0x44.27"  size="0x0.1" access="RW" descr="" />
	<field name="cq_period_mode_modify"           offset="0x44.28"  size="0x0.1" access="RW" descr="" />
	<field name="cq_moderation"                   offset="0x44.29"  size="0x0.1" access="RW" descr="" />
	<field name="cq_resize"                       offset="0x44.30"  size="0x0.1" access="RW" descr="" />
	<field name="cq_oi"                           offset="0x44.31"  size="0x0.1" access="RW" descr="" />
	<field name="log_pg_sz"                       offset="0x48.0"   size="0x0.8" access="RW" descr="" />
	<field name="log_max_dc_cnak_qps"             offset="0x48.8"   size="0x0.5" access="RW" descr="" />
	<field name="umem_uid_0"                      offset="0x48.13"  size="0x0.1" access="RW" descr="" />
	<field name="nic_cap_reg"                     offset="0x48.14"  size="0x0.1" access="RW" descr="" />
	<field name="port_selection_cap"              offset="0x48.15"  size="0x0.1" access="RW" descr="" />
	<field name="uar_sz"                          offset="0x48.16"  size="0x0.6" access="RW" descr="" />
	<field name="regexp_params"                   offset="0x48.22"  size="0x0.1" access="RW" descr="" />
	<field name="fl_rc_qp_when_roce_disabled"     offset="0x48.23"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_local_dma_size"          offset="0x48.24"  size="0x0.5" access="RW" descr="" />
	<field name="local_dma"                       offset="0x48.29"  size="0x0.1" access="RW" descr="" />
	<field name="dci_no_rdma_wr_optimized_performance" offset="0x48.30" size="0x0.1" access="RW" descr="" />
	<field name="uar_4k"                          offset="0x48.31"  size="0x0.1" access="RW" descr="" />
	<field name="num_lag_ports"                   offset="0x4c.0"   size="0x0.4" access="RW" descr="" />
	<field name="lag_master"                      offset="0x4c.4"   size="0x0.1" access="RW" descr="" />
	<field name="lag_native_fdb_selection"        offset="0x4c.6"   size="0x0.1" access="RW" descr="" />
	<field name="lag_tx_port_affinity"            offset="0x4c.7"   size="0x0.1" access="RW" descr="" />
	<field name="lag_dct"                         offset="0x4c.8"   size="0x0.1" access="RW" descr="" />
	<field name="atomic_rate_pa"                  offset="0x4c.10"  size="0x0.1" access="RW" descr="" />
	<field name="qp_handling_when_roce_disabled"  offset="0x4c.11"  size="0x0.1" access="RW" descr="" />
	<field name="qp_error_syndrome"               offset="0x4c.12"  size="0x0.1" access="RW" descr="" />
	<field name="qp_8k_mtu"                       offset="0x4c.13"  size="0x0.1" access="RW" descr="" />
	<field name="ec_offload_engine_disabled"      offset="0x4c.14"  size="0x0.1" access="RW" descr="" />
	<field name="disciplined_fr_counter"          offset="0x4c.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_bf_reg_size"                 offset="0x4c.16"  size="0x0.5" access="RW" descr="" />
	<field name="suspend_qp_rc"                   offset="0x4c.21"  size="0x0.1" access="RW" descr="" />
	<field name="suspend_qp_ud"                   offset="0x4c.22"  size="0x0.1" access="RW" descr="" />
	<field name="suspend_qp_uc"                   offset="0x4c.23"  size="0x0.1" access="RW" descr="" />
	<field name="virtio_fs_device_emulation_manager" offset="0x4c.24" size="0x0.1" access="RW" descr="" />
	<field name="mkey_by_name"                    offset="0x4c.25"  size="0x0.1" access="RW" descr="" />
	<field name="qp_by_name"                      offset="0x4c.26"  size="0x0.1" access="RW" descr="" />
	<field name="max_qp_retry_freq"               offset="0x4c.27"  size="0x0.1" access="RW" descr="" />
	<field name="query_driver_version"            offset="0x4c.28"  size="0x0.1" access="RW" descr="" />
	<field name="pad_tx_eth_packet"               offset="0x4c.29"  size="0x0.1" access="RW" descr="" />
	<field name="driver_version"                  offset="0x4c.30"  size="0x0.1" access="RW" descr="" />
	<field name="bf"                              offset="0x4c.31"  size="0x0.1" access="RW" descr="" />
	<field name="max_wqe_sz_sq"                   offset="0x50.0"   size="0x0.16" access="RW" descr="" />
	<field name="num_of_diagnostic_counters"      offset="0x50.16"  size="0x0.16" access="RW" descr="" />
	<field name="max_wqe_sz_rq"                   offset="0x54.0"   size="0x0.16" access="RW" descr="" />
	<field name="regexp_version"                  offset="0x54.16"  size="0x0.3" access="RW" descr="" />
	<field name="regexp_mmo_sq"                   offset="0x54.19"  size="0x0.1" access="RW" descr="" />
	<field name="shampo"                          offset="0x54.20"  size="0x0.1" access="RW" descr="" />
	<field name="psp"                             offset="0x54.21"  size="0x0.1" access="RW" descr="" />
	<field name="tis_tir_td_order"                offset="0x54.22"  size="0x0.1" access="RW" descr="" />
	<field name="mkey_error_isolate"              offset="0x54.23"  size="0x0.1" access="RW" descr="" />
	<field name="mkey_pcie_tph"                   offset="0x54.24"  size="0x0.1" access="RW" descr="" />
	<field name="pcc_np_multiplane_probe"         offset="0x54.25"  size="0x0.1" access="RW" descr="" />
	<field name="pcc_np_gns_select_full_bit_mask" offset="0x54.26"  size="0x0.1" access="RW" descr="" />
	<field name="pcc_np_resp_ts_insert"           offset="0x54.27"  size="0x0.1" access="RW" descr="" />
	<field name="embedded_program"                offset="0x54.28"  size="0x0.1" access="RW" descr="" />
	<field name="driver_ver_change_event_id_mode" offset="0x54.29"  size="0x0.1" enum="FUNCTION_INDEX=0x0,FUNCTION_VHCA_ID=0x1" access="RW" descr="" />
	<field name="vhca_state_change_event_id_mode" offset="0x54.30"  size="0x0.1" enum="FUNCTION_INDEX=0x0,FUNCTION_VHCA_ID=0x1" access="RW" descr="" />
	<field name="icm_mng_function_id_mode"        offset="0x54.31"  size="0x0.1" enum="FUNCTION_INDEX=0x0,FUNCTION_VHCA_ID=0x1" access="RW" descr="" />
	<field name="max_wqe_sz_sq_dc"                offset="0x58.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_flow_counter_31_16"          offset="0x58.16"  size="0x0.16" access="RW" descr="" />
	<field name="max_qp_mcg"                      offset="0x5c.0"   size="0x0.25" access="RW" descr="" />
	<field name="qp_adp_retx_profile_id"          offset="0x5c.25"  size="0x0.1" access="RW" descr="" />
	<field name="mkey_pcie_tph_umr"               offset="0x5c.26"  size="0x0.1" access="RW" descr="" />
	<field name="query_host_net_function_num_max" offset="0x5c.27"  size="0x0.5" access="RW" descr="" />
	<field name="log_max_mcg"                     offset="0x60.0"   size="0x0.8" access="RW" descr="" />
	<field name="flow_counter_bulk_alloc"         offset="0x60.8"   size="0x0.8" enum="BULK_128=0x1,BULK_256=0x2,BULK_512=0x4,BULK_1K=0x8,BULK_2K=0x10,BULK_4K=0x20,BULK_8K=0x40,BULK_16K=0x80" access="RW" descr="" />
	<field name="mlnx_tag_ethertype"              offset="0x60.16"  size="0x0.16" access="RW" descr="" />
	<field name="log_max_xrcd"                    offset="0x64.0"   size="0x0.5" access="RW" descr="" />
	<field name="q_counter_other_vport"           offset="0x64.5"   size="0x0.1" access="RW" descr="" />
	<field name="q_counter_aggregation"           offset="0x64.6"   size="0x0.1" access="RW" descr="" />
	<field name="vport_counter_local_loopback"    offset="0x64.7"   size="0x0.1" access="RW" descr="" />
	<field name="vnic_env_cnt_steering_fail"      offset="0x64.8"   size="0x0.1" access="RW" descr="" />
	<field name="pci_sync_for_fw_update_with_driver_unload" offset="0x64.9" size="0x0.1" access="RW" descr="" />
	<field name="pcie_reset_using_hotreset"       offset="0x64.10"  size="0x0.1" access="RW" descr="" />
	<field name="dp_ordering_ooo_all_rc"          offset="0x64.11"  size="0x0.1" access="RW" descr="" />
	<field name="dp_ordering_ooo_all_dc"          offset="0x64.12"  size="0x0.1" access="RW" descr="" />
	<field name="dp_ordering_ooo_all_xrc"         offset="0x64.13"  size="0x0.1" access="RW" descr="" />
	<field name="dp_ordering_ooo_all_uc"          offset="0x64.14"  size="0x0.1" access="RW" descr="" />
	<field name="dp_ordering_ooo_all_ud"          offset="0x64.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_pd"                      offset="0x64.16"  size="0x0.5" access="RW" descr="" />
	<field name="pci_relaxed_ordered_read"        offset="0x64.21"  size="0x0.1" access="RW" descr="" />
	<field name="flow_table_freeze"               offset="0x64.22"  size="0x0.1" access="RW" descr="" />
	<field name="tir_esw_lb_filter_disable"       offset="0x64.23"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_transport_domain"        offset="0x64.24"  size="0x0.5" access="RW" descr="" />
	<field name="always_fire_port_state_change_event" offset="0x64.29" size="0x0.1" access="RW" descr="" />
	<field name="uncorrectable_notification_dpu_reset_en" offset="0x64.30" size="0x0.1" access="RW" descr="" />
	<field name="emulated_vf_exist"               offset="0x64.31"  size="0x0.1" access="RW" descr="" />
	<field name="max_flow_counter_15_0"           offset="0x68.0"   size="0x0.16" access="RW" descr="" />
	<field name="log_max_flow_counter_bulk"       offset="0x68.16"  size="0x0.8" access="RW" descr="" />
	<field name="quota_exceeded_count"            offset="0x68.25"  size="0x0.1" access="RW" descr="" />
	<field name="invalid_command_count"           offset="0x68.26"  size="0x0.1" access="RW" descr="" />
	<field name="nic_receive_steering_depth"      offset="0x68.27"  size="0x0.1" access="RW" descr="" />
	<field name="eq_overrun_count"                offset="0x68.28"  size="0x0.1" access="RW" descr="" />
	<field name="transmit_discard_vport_down"     offset="0x68.29"  size="0x0.1" access="RW" descr="" />
	<field name="receive_discard_vport_down"      offset="0x68.30"  size="0x0.1" access="RW" descr="" />
	<field name="nic_receive_steering_discard"    offset="0x68.31"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_tis"                     offset="0x6c.0"   size="0x0.5" access="RW" descr="" />
	<field name="sig_block_256k"                  offset="0x6c.5"   size="0x0.1" access="RW" descr="" />
	<field name="sig_block_128k"                  offset="0x6c.6"   size="0x0.1" access="RW" descr="" />
	<field name="sig_block_64k"                   offset="0x6c.7"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_tir"                     offset="0x6c.8"   size="0x0.5" access="RW" descr="" />
	<field name="mp_load_balance_mode"            offset="0x6c.13"  size="0x0.3" access="RW" descr="" />
	<field name="log_max_sq"                      offset="0x6c.16"  size="0x0.5" access="RW" descr="" />
	<field name="cq_internal_eq"                  offset="0x6c.21"  size="0x0.1" access="RW" descr="" />
	<field name="cq_null_eq"                      offset="0x6c.22"  size="0x0.1" access="RW" descr="" />
	<field name="ft_alias_sw_vhca_id"             offset="0x6c.23"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_rq"                      offset="0x6c.24"  size="0x0.5" access="RW" descr="" />
	<field name="pad_tls_encrypt_sig"             offset="0x6c.29"  size="0x0.1" access="RW" descr="" />
	<field name="flow_counters_dump"              offset="0x6c.30"  size="0x0.1" access="RW" descr="" />
	<field name="modify_tis"                      offset="0x6c.31"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_tis_per_sq"              offset="0x70.0"   size="0x0.5" access="RW" descr="" />
	<field name="vnic_env_cnt_odp_page_fault"     offset="0x70.5"   size="0x0.1" access="RW" descr="" />
	<field name="vnic_env_cnt_bar_uar_access"     offset="0x70.6"   size="0x0.1" access="RW" descr="" />
	<field name="tlp_device_emulation_manager"    offset="0x70.7"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_rqt_size"                offset="0x70.8"   size="0x0.5" access="RW" descr="" />
	<field name="qp_e2e_credit_disable"           offset="0x70.13"  size="0x0.1" access="RW" descr="" />
	<field name="query_delegated_vhca"            offset="0x70.14"  size="0x0.1" access="RW" descr="" />
	<field name="delegate_vhca_management"        offset="0x70.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_rqt"                     offset="0x70.16"  size="0x0.5" access="RW" descr="" />
	<field name="vport_metadata_clr"              offset="0x70.21"  size="0x0.1" access="RW" descr="" />
	<field name="pci_sync_for_fw_update_tool_reset" offset="0x70.22" size="0x0.1" access="RW" descr="" />
	<field name="sd_group_size"                   offset="0x70.23"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_rmp"                     offset="0x70.24"  size="0x0.5" access="RW" descr="" />
	<field name="mem_rq_rmp"                      offset="0x70.29"  size="0x0.1" access="RW" descr="" />
	<field name="eth_wqe_too_small_discard_no_cqe" offset="0x70.30" size="0x0.1" access="RW" descr="" />
	<field name="basic_cyclic_rcv_wqe"            offset="0x70.31"  size="0x0.1" access="RW" descr="" />
	<field name="log_min_stride_sz_sq"            offset="0x74.0"   size="0x0.5" access="RW" descr="" />
	<field name="vnic_env_cnt_flow_table_gen_invalid_target" offset="0x74.5" size="0x0.1" access="RW" descr="" />
	<field name="multi_uplink_eswitch"            offset="0x74.6"   size="0x0.1" access="RW" descr="" />
	<field name="aes_xts_transaction_sig"         offset="0x74.7"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_stride_sz_sq"            offset="0x74.8"   size="0x0.5" access="RW" descr="" />
	<field name="qp_latency_sensitive_disable"    offset="0x74.13"  size="0x0.1" access="RW" descr="" />
	<field name="queue_mng_aso_credit_ctrl"       offset="0x74.14"  size="0x0.1" access="RW" descr="" />
	<field name="queue_mng_aso_queue_op_consumer" offset="0x74.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_min_stride_sz_rq"            offset="0x74.16"  size="0x0.5" access="RW" descr="" />
	<field name="sq_ft_wqe_post"                  offset="0x74.21"  size="0x0.1" access="RW" descr="" />
	<field name="mkc_order_write_after_write_ro_only" offset="0x74.22" size="0x0.1" access="RW" descr="" />
	<field name="mkc_order_read_after_write"      offset="0x74.23"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_stride_sz_rq"            offset="0x74.24"  size="0x0.5" access="RW" descr="" />
	<field name="log_max_current_uc_list_wr_supported" offset="0x74.29" size="0x0.1" access="RW" descr="" />
	<field name="roce_rw_supported"               offset="0x74.30"  size="0x0.1" access="RW" descr="" />
	<field name="ext_stride_num_range"            offset="0x74.31"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_wq_sz"                   offset="0x78.0"   size="0x0.5" access="RW" descr="" />
	<field name="vnic_env_transport_domain"       offset="0x78.7"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_hairpin_num_packets"     offset="0x78.8"   size="0x0.5" access="RW" descr="" />
	<field name="ft_wqe_post_wq_buffer_type"      offset="0x78.13"  size="0x0.3" access="RW" descr="" />
	<field name="log_max_hairpin_wq_data_sz"      offset="0x78.16"  size="0x0.5" access="RW" descr="" />
	<field name="hairpin_ipoib2eth"               offset="0x78.21"  size="0x0.1" access="RW" descr="" />
	<field name="hairpin_eth2ipoib"               offset="0x78.22"  size="0x0.1" access="RW" descr="" />
	<field name="hairpin_ib_raw"                  offset="0x78.23"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_hairpin_queues"          offset="0x78.24"  size="0x0.5" access="RW" descr="" />
	<field name="bth_rsvd7_flags"                 offset="0x78.29"  size="0x0.1" access="RW" descr="" />
	<field name="hairpin_trim"                    offset="0x78.30"  size="0x0.1" access="RW" descr="" />
	<field name="hairpin"                         offset="0x78.31"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_current_uc_list"         offset="0x7c.0"   size="0x0.5" access="RW" descr="" />
	<field name="query_host_net_function_v1"      offset="0x7c.5"   size="0x0.1" access="RW" descr="" />
	<field name="silent_mode_query"               offset="0x7c.6"   size="0x0.1" access="RW" descr="" />
	<field name="aes_xts_tweak_inc_shift"         offset="0x7c.7"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_current_mc_list"         offset="0x7c.8"   size="0x0.5" access="RW" descr="" />
	<field name="aes_xts_multi_block_be_tweak"    offset="0x7c.13"  size="0x0.1" access="RW" descr="" />
	<field name="aes_xts_single_block_le_tweak"   offset="0x7c.14"  size="0x0.1" access="RW" descr="" />
	<field name="aes_xts_tweak_inc_64"            offset="0x7c.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_vlan_list"               offset="0x7c.16"  size="0x0.5" access="RW" descr="" />
	<field name="vhca_state"                      offset="0x7c.21"  size="0x0.1" access="RW" descr="" />
	<field name="silent_mode_set"                 offset="0x7c.22"  size="0x0.1" access="RW" descr="" />
	<field name="system_image_guid_modifiable"    offset="0x7c.23"  size="0x0.1" access="RW" descr="" />
	<field name="log_min_hairpin_wq_data_sz"      offset="0x7c.24"  size="0x0.5" access="RW" descr="" />
	<field name="disable_local_lb_mc"             offset="0x7c.29"  size="0x0.1" access="RW" descr="" />
	<field name="disable_local_lb_uc"             offset="0x7c.30"  size="0x0.1" access="RW" descr="" />
	<field name="nic_vport_change_event"          offset="0x7c.31"  size="0x0.1" access="RW" descr="" />
	<field name="general_obj_types_63_0"          offset="0x80.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="create_qp_start_hint"            offset="0x88.0"   size="0x0.24" access="RW" descr="" />
	<field name="steering_format_version"         offset="0x88.24"  size="0x0.4" enum="CONNECTX_5=0x0,CONNECTX_6DX=0x1,CONNECTX_7=0x2,CONNECTX_8=0x3" access="RW" descr="" />
	<field name="rq_ts_format"                    offset="0x88.28"  size="0x0.2" enum="FREE_RUNNING_TS=0x0,REAL_TIME_TS=0x1,FREE_RUNNING_AND_REAL_TIME_TS=0x2" access="RW" descr="" />
	<field name="sq_ts_format"                    offset="0x88.30"  size="0x0.2" enum="FREE_RUNNING_TS=0x0,REAL_TIME_TS=0x1,FREE_RUNNING_AND_REAL_TIME_TS=0x2" access="RW" descr="" />
	<field name="max_num_eqs"                     offset="0x8c.0"   size="0x0.16" access="RW" descr="" />
	<field name="log_max_umem"                    offset="0x8c.16"  size="0x0.5" access="RW" descr="" />
	<field name="ipsec_offload"                   offset="0x8c.21"  size="0x0.1" access="RW" descr="" />
	<field name="crypto"                          offset="0x8c.22"  size="0x0.1" access="RW" descr="" />
	<field name="aes_xts_multi_block_le_tweak"    offset="0x8c.23"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_uctx"                    offset="0x8c.24"  size="0x0.5" access="RW" descr="" />
	<field name="cross_vhca_rqt"                  offset="0x8c.29"  size="0x0.1" access="RW" descr="" />
	<field name="ats"                             offset="0x8c.30"  size="0x0.1" access="RW" descr="" />
	<field name="log_uar_page_sz"                 offset="0x90.0"   size="0x0.16" access="RW" descr="" />
	<field name="log_max_l2_table"                offset="0x90.24"  size="0x0.5" access="RW" descr="" />
	<field name="tls_rx"                          offset="0x90.29"  size="0x0.1" access="RW" descr="" />
	<field name="tls_tx"                          offset="0x90.30"  size="0x0.1" access="RW" descr="" />
	<field name="sigerr_domain_and_sig_type"      offset="0x90.31"  size="0x0.1" access="RW" descr="" />
	<field name="hairpin_trim_size_max"           offset="0x94.0"   size="0x0.16" access="RW" descr="" />
	<field name="e"                               offset="0x94.31"  size="0x0.1" access="RW" descr="" />
	<field name="device_frequency_mhz"            offset="0x98.0"   size="0x4.0" access="RW" descr="" />
	<field name="device_frequency_khz"            offset="0x9c.0"   size="0x4.0" access="RW" descr="" />
	<field name="log_max_pasid"                   offset="0xa0.0"   size="0x0.5" access="RW" descr="" />
	<field name="trans_sig_disabled"              offset="0xa0.27"  size="0x0.1" access="RW" descr="" />
	<field name="capi_invalidate"                 offset="0xa0.28"  size="0x0.1" access="RW" descr="" />
	<field name="nvmf_target_offload"             offset="0xa0.29"  size="0x0.1" access="RW" descr="" />
	<field name="create_pec"                      offset="0xa0.30"  size="0x0.1" access="RW" descr="" />
	<field name="capi"                            offset="0xa0.31"  size="0x0.1" access="RW" descr="" />
	<field name="num_of_uars_per_page"            offset="0xa4.0"   size="0x4.0" access="RW" descr="" />
	<field name="flex_parser_protocols"           offset="0xa8.0"   size="0x4.0" enum="flex_ipv4_over_vxlan_enabled=0x1,flex_ipv4_over_ip_enabled=0x2,flex_ipv6_over_ip_enabled=0x4,flex_geneve_enabled=0x8,flex_vxlan_gpe_enabled=0x80,flex_icmp_enabled=0x100,flex_icmpv6_enabled=0x200,flex_geneve_tlv_option_0_enabled=0x400,flex_gtp_u_enabled=0x800,flex_ipoib_ud_qp_enabled=0x1000,flex_vxlan_pad_enabled=0x2000,flex_cw_mpls_over_gre_enabled=0x4000,flex_cw_mpls_over_udp_enabled=0x8000,flex_gtpu_dw_2_enabled=0x10000,flex_gtpu_first_ext_dw_0_enabled=0x20000,flex_gtpu_dw_0_enabled=0x40000,flex_gtpu_teid_enabled=0x80000,flex_vxlan_gpe_nsh_enabled=0x100000" access="RW" descr="" />
	<field name="log_max_dct_connections"         offset="0xac.0"   size="0x0.5" access="RW" descr="" />
	<field name="driver_metadata_ptr"             offset="0xac.5"   size="0x0.1" access="RW" descr="" />
	<field name="adv_virtualization"              offset="0xac.6"   size="0x0.1" access="RW" descr="" />
	<field name="driver_version_before_init_hca"  offset="0xac.7"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_guaranteed_connections"  offset="0xac.8"   size="0x0.5" access="RW" descr="" />
	<field name="ts_prov_cap"                     offset="0xac.13"  size="0x0.1" access="RW" descr="" />
	<field name="adv_rdma_cap"                    offset="0xac.14"  size="0x0.1" access="RW" descr="" />
	<field name="flex_parser_header_modify"       offset="0xac.15"  size="0x0.1" access="RW" descr="" />
	<field name="max_geneve_tlv_option_data_len"  offset="0xac.16"  size="0x0.5" access="RW" descr="" />
	<field name="geneve_tlv_option_offset"        offset="0xac.22"  size="0x0.1" access="RW" descr="" />
	<field name="geneve_tlv_sample"               offset="0xac.23"  size="0x0.1" access="RW" descr="" />
	<field name="max_geneve_tlv_options"          offset="0xac.24"  size="0x0.8" access="RW" descr="" />
	<field name="log_max_atomic_size_dc"          offset="0xb0.0"   size="0x0.8" access="RW" descr="" />
	<field name="log_max_dci_errored_streams"     offset="0xb0.8"   size="0x0.5" access="RW" descr="" />
	<field name="log_max_dci_stream_channels"     offset="0xb0.16"  size="0x0.5" access="RW" descr="" />
	<field name="log_max_atomic_size_qp"          offset="0xb0.24"  size="0x0.8" access="RW" descr="" />
	<field name="cqe_compression"                 offset="0xb4.0"   size="0x0.1" access="RW" descr="" />
	<field name="cqe_compression_128b"            offset="0xb4.1"   size="0x0.1" access="RW" descr="" />
	<field name="cqe_128_always"                  offset="0xb4.2"   size="0x0.1" access="RW" descr="" />
	<field name="mini_cqe_resp_stride_index"      offset="0xb4.3"   size="0x0.1" access="RW" descr="" />
	<field name="mini_cqe_resp_flow_tag"          offset="0xb4.5"   size="0x0.1" access="RW" descr="" />
	<field name="mini_cqe_resp_l3_l4_tag"         offset="0xb4.6"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_dek"                     offset="0xb4.8"   size="0x0.5" access="RW" descr="" />
	<field name="crossing_vhca_mkey"              offset="0xb4.13"  size="0x0.1" access="RW" descr="" />
	<field name="generic_device_emulation_manager" offset="0xb4.14" size="0x0.1" access="RW" descr="" />
	<field name="enhanced_cqe_compression"        offset="0xb4.15"  size="0x0.1" access="RW" descr="" />
	<field name="max_multi_user_group_size"       offset="0xb4.16"  size="0x0.16" access="RW" descr="" />
	<field name="cqe_compression_max_num"         offset="0xb8.0"   size="0x0.16" access="RW" descr="" />
	<field name="cqe_compression_timeout"         offset="0xb8.16"  size="0x0.16" access="RW" descr="" />
	<field name="log_max_xrq"                     offset="0xbc.0"   size="0x0.5" access="RW" descr="" />
	<field name="sync_steering_cache_inv"         offset="0xbc.6"   size="0x0.1" access="RW" descr="" />
	<field name="modify_xrq"                      offset="0xbc.7"   size="0x0.1" access="RW" descr="" />
	<field name="log_tag_matching_list_sz"        offset="0xbc.8"   size="0x0.5" access="RW" descr="" />
	<field name="rndv_offload_dc"                 offset="0xbc.13"  size="0x0.1" access="RW" descr="" />
	<field name="rndv_offload_rc"                 offset="0xbc.14"  size="0x0.1" access="RW" descr="" />
	<field name="tag_matching"                    offset="0xbc.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_tm_offloaded_op_size"    offset="0xbc.16"  size="0x0.4" access="RW" descr="" />
	<field name="flex_parser_id_gtpu_dw_0"        offset="0xbc.20"  size="0x0.4" access="RW" descr="" />
	<field name="must_not_use"                    offset="0xbc.24"  size="0x0.8" access="RW" descr="" />
	<field name="sw_owner_id"                     offset="0xc0.1"   size="0x0.1" access="RW" descr="" />
	<field name="trusted_vnic_vhca"               offset="0xc0.2"   size="0x0.1" access="RW" descr="" />
	<field name="flex_parser_id_gtpu_teid"        offset="0xc0.4"   size="0x0.4" access="RW" descr="" />
	<field name="num_vhca_ports"                  offset="0xc0.8"   size="0x0.8" access="RW" descr="" />
	<field name="native_port_num"                 offset="0xc0.16"  size="0x0.8" access="RW" descr="" />
	<field name="affiliate_nic_vport_criteria"    offset="0xc0.24"  size="0x0.8" enum="RDMA_AFFILIATION=0x1" access="RW" descr="" />
	<field name="num_ppcnt_monitor_counters"      offset="0xc4.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_num_of_monitor_counters"     offset="0xc4.16"  size="0x0.16" access="RW" descr="" />
	<field name="num_q_monitor_counters"          offset="0xc8.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_num_sf"                      offset="0xc8.16"  size="0x0.16" access="RW" descr="" />
	<field name="max_num_sf_partitions"           offset="0xd0.0"   size="0x0.8" access="RW" descr="" />
	<field name="log_min_sf_size"                 offset="0xd0.8"   size="0x0.8" access="RW" descr="" />
	<field name="cq_time_stamp_real_time_mode"    offset="0xd0.16"  size="0x0.2" enum="REAL_TIME_ONLY=0x1,REAL_TIME_AND_INTERNAL_TIMER=0x2" access="RW" descr="" />
	<field name="migration"                       offset="0xd0.18"  size="0x0.1" access="RW" descr="" />
	<field name="wait_on_time"                    offset="0xd0.19"  size="0x0.1" access="RW" descr="" />
	<field name="wait_on_data_big_endian"         offset="0xd0.20"  size="0x0.1" access="RW" descr="" />
	<field name="wait_on_data"                    offset="0xd0.21"  size="0x0.1" access="RW" descr="" />
	<field name="uc_qp_mc"                        offset="0xd0.22"  size="0x0.1" access="RW" descr="" />
	<field name="dpa"                             offset="0xd0.23"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_sf"                      offset="0xd0.24"  size="0x0.5" access="RW" descr="" />
	<field name="sf_set_partition"                offset="0xd0.30"  size="0x0.1" access="RW" descr="" />
	<field name="sf"                              offset="0xd0.31"  size="0x0.1" access="RW" descr="" />
	<field name="uctx_permission"                 offset="0xd4.0"   size="0x4.0" access="RW" descr="" />
	<field name="flex_parser_id_outer_first_mpls_over_udp_label" offset="0xd8.0" size="0x0.4" access="RW" descr="" />
	<field name="flex_parser_id_outer_first_mpls_over_gre" offset="0xd8.4" size="0x0.4" access="RW" descr="" />
	<field name="flex_parser_id_icmpv6_dw0"       offset="0xd8.8"   size="0x0.4" access="RW" descr="" />
	<field name="flex_parser_id_icmpv6_dw1"       offset="0xd8.12"  size="0x0.4" access="RW" descr="" />
	<field name="flex_parser_id_icmp_dw0"         offset="0xd8.16"  size="0x0.4" access="RW" descr="" />
	<field name="flex_parser_id_icmp_dw1"         offset="0xd8.20"  size="0x0.4" access="RW" descr="" />
	<field name="flex_parser_id_geneve_tlv_option_0" offset="0xd8.24" size="0x0.4" access="RW" descr="" />
	<field name="flex_parser_id_mpls_over_x_cw"   offset="0xd8.28"  size="0x0.4" access="RW" descr="" />
	<field name="sf_base_id"                      offset="0xdc.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_num_match_definer"           offset="0xdc.16"  size="0x0.16" access="RW" descr="" />
	<field name="num_total_dynamic_vf_msix"       offset="0xe0.0"   size="0x0.24" access="RW" descr="" />
	<field name="flex_parser_id_gtpu_first_ext_dw_0" offset="0xe0.24" size="0x0.4" access="RW" descr="" />
	<field name="flex_parser_id_gtpu_dw_2"        offset="0xe0.28"  size="0x0.4" access="RW" descr="" />
	<field name="dynamic_msix_table_size"         offset="0xe4.0"   size="0x0.12" access="RW" descr="" />
	<field name="log_flow_hit_aso_max_alloc"      offset="0xe4.16"  size="0x0.5" access="RW" descr="" />
	<field name="log_flow_hit_aso_granularity"    offset="0xe4.24"  size="0x0.5" access="RW" descr="" />
	<field name="max_dynamic_vf_msix_table_size"  offset="0xe8.0"   size="0x0.12" access="RW" descr="" />
	<field name="sd_rdma_qpn_split"               offset="0xe8.12"  size="0x0.1" access="RW" descr="" />
	<field name="data_direct"                     offset="0xe8.13"  size="0x0.1" access="RW" descr="" />
	<field name="host_net_functions_changed"      offset="0xe8.14"  size="0x0.1" access="RW" descr="" />
	<field name="decompress_deflate_v2"           offset="0xe8.15"  size="0x0.1" access="RW" descr="" />
	<field name="min_dynamic_vf_msix_table_size"  offset="0xe8.16"  size="0x0.4" access="RW" descr="" />
	<field name="decompress_deflate_v1"           offset="0xe8.20"  size="0x0.1" access="RW" descr="" />
	<field name="compress_mmo_qp"                 offset="0xe8.21"  size="0x0.1" access="RW" descr="" />
	<field name="regexp_mmo_qp"                   offset="0xe8.22"  size="0x0.1" access="RW" descr="" />
	<field name="dma_mmo_qp"                      offset="0xe8.23"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_num_flow_hit_aso"        offset="0xe8.24"  size="0x0.5" access="RW" descr="" />
	<field name="dpu_cache_invalidate_mmo_qp"     offset="0xe8.29"  size="0x0.1" access="RW" descr="" />
	<field name="qp_mmo_type"                     offset="0xe8.30"  size="0x0.1" access="RW" descr="" />
	<field name="sha_mmo_qp"                      offset="0xe8.31"  size="0x0.1" access="RW" descr="" />
	<field name="max_flow_execute_aso"            offset="0xec.0"   size="0x0.5" access="RW" descr="" />
	<field name="log_header_modify_argument_max_alloc" offset="0xec.8" size="0x0.5" access="RW" descr="" />
	<field name="log_header_modify_argument_granularity" offset="0xec.16" size="0x0.4" access="RW" descr="" />
	<field name="log_header_modify_argument_granularity_offset" offset="0xec.20" size="0x0.4" access="RW" descr="" />
	<field name="log_max_num_header_modify_argument" offset="0xec.24" size="0x0.5" access="RW" descr="" />
	<field name="vhca_tunnel_commands"            offset="0xf0.0"   size="0x8.0" subnode="uint64" enum="INIT_HCA=0x1,TEARDOWN_HCA=0x2,ENABLE_HCA=0x4,DISABLE_HCA=0x8,QUERY_SPECIAL_CONTEXT=0x10,FLOW_TABLE_COMMANDS=0x20,QP_COMMANDS=0x40,SET_ROCE_ADDRESS=0x200,QUERY_ROCE_ADDRESS=0x400,GEN_OBJ_CMD_NVME_SQ=0x800,GEN_OBJ_CMD_NVME_CQ=0x1000,GEN_OBJ_CMD_NVME_DEVICE_EUMULATION=0x2000,NVME_NAMESPACE=0x4000,PD=0x8000" access="RW" descr="" />
	<field name="match_definer_format_supported"  offset="0xf8.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
</node>

<node name="crypto_caps"                          size="0x100.0" descr="" >
	<field name="wrapped_import_method"           offset="0x0.0"    size="0x0.8" enum="TLS=0x1,IPSEC=0x2,AES_XTS=0x4,MACSEC=0x8" access="RW" descr="" />
	<field name="int_kek_auto_size"               offset="0x0.8"    size="0x0.4" access="RW" descr="" />
	<field name="sw_wrapped_dek_key_purpose"      offset="0x0.12"   size="0x0.1" access="RW" descr="" />
	<field name="large_mtu_tweak_64"              offset="0x0.15"   size="0x0.1" access="RW" descr="" />
	<field name="int_kek_manual_size"             offset="0x0.16"   size="0x0.4" access="RW" descr="" />
	<field name="query_crypto_state"              offset="0x0.25"   size="0x0.1" access="RW" descr="" />
	<field name="int_kek_auto"                    offset="0x0.26"   size="0x0.1" access="RW" descr="" />
	<field name="int_kek_manual"                  offset="0x0.27"   size="0x0.1" access="RW" descr="" />
	<field name="synchronize_dek"                 offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="wrapped_crypto_going_to_commissioning" offset="0x0.30" size="0x0.1" access="RW" descr="" />
	<field name="wrapped_crypto_operational"      offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_num_creds"               offset="0x4.0"    size="0x0.5" access="RW" descr="" />
	<field name="log_max_num_import_keks"         offset="0x4.8"    size="0x0.5" access="RW" descr="" />
	<field name="log_max_num_deks"                offset="0x4.16"   size="0x0.5" access="RW" descr="" />
	<field name="log_dek_max_alloc"               offset="0x4.24"   size="0x0.5" access="RW" descr="" />
	<field name="num_nv_credentials"              offset="0x8.0"    size="0x0.8" access="RW" descr="" />
	<field name="num_nv_import_keks"              offset="0x8.8"    size="0x0.8" access="RW" descr="" />
	<field name="failed_selftests"                offset="0x8.16"   size="0x0.16" enum="test_aes_gcm=0x1,test_aes_ecb=0x2,test_aes_xts=0x4,test_hmac_sha=0x8,test_sha=0x10" access="RW" descr="" />
	<field name="sw_wrapped_dek"                  offset="0xc.0"    size="0x0.16" enum="TLS=0x2,IPSEC=0x4,AES_XTS=0x8,MACSEC=0x10,GCM_mem2mem=0x20,PSP=0x40" access="RW" descr="" />
	<field name="log_max_num_int_kek"             offset="0xc.16"   size="0x0.5" access="RW" descr="" />
	<field name="log_dek_granularity"             offset="0xc.24"   size="0x0.5" access="RW" descr="" />
	<field name="fips_module_name_selector"       offset="0x10.0"   size="0x4.0" enum="NO_FIPS=0x0,Nvidia_BlueField3_Datapath_Acceleration_Crypto=0x1" access="RW" descr="" />
	<field name="fips_module_version_major"       offset="0x14.0"   size="0x4.0" access="RW" descr="" />
	<field name="fips_module_version_minor"       offset="0x18.0"   size="0x4.0" access="RW" descr="" />
	<field name="log_crypto_mmo_max_size"         offset="0x20.16"  size="0x0.6" access="RW" descr="" />
	<field name="crypto_mmo_gcm_auth_tag_96"      offset="0x20.25"  size="0x0.1" access="RW" descr="" />
	<field name="crypto_mmo_gcm_auth_tag_128"     offset="0x20.26"  size="0x0.1" access="RW" descr="" />
	<field name="crypto_mmo_aes_gcm_128_decrypt"  offset="0x20.27"  size="0x0.1" access="RW" descr="" />
	<field name="crypto_mmo_aes_gcm_256_decrypt"  offset="0x20.28"  size="0x0.1" access="RW" descr="" />
	<field name="crypto_mmo_aes_gcm_128_encrypt"  offset="0x20.29"  size="0x0.1" access="RW" descr="" />
	<field name="crypto_mmo_aes_gcm_256_encrypt"  offset="0x20.30"  size="0x0.1" access="RW" descr="" />
	<field name="crypto_mmo_qp"                   offset="0x20.31"  size="0x0.1" access="RW" descr="" />
	<field name="flow_crypto_aso_granularity"     offset="0x24.0"   size="0x0.5" access="RO" descr="" />
	<field name="flow_crypto_aso_32_alloc_log_max" offset="0x24.8"  size="0x0.6" access="RO" descr="" />
	<field name="flow_crypto_aso_32_num_log_max"  offset="0x24.16"  size="0x0.6" access="RO" descr="" />
	<field name="flow_crypto_packet_number_op"    offset="0x28.0"   size="0x0.16" access="RO" descr="" />
</node>

<node name="debug_cap"                            size="0x44.0" descr="" >
	<field name="log_max_samples"                 offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="log_min_resource_dump_eq"        offset="0x0.16"   size="0x0.5" access="RW" descr="" />
	<field name="resource_dump"                   offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="log_cr_dump_to_mem_size"         offset="0x0.23"   size="0x0.5" access="RW" descr="" />
	<field name="core_dump_qp"                    offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="core_dump_general"               offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="log_min_sample_period"           offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="diag_counter_tracer_dump"        offset="0x4.28"   size="0x0.1" access="RW" descr="" />
	<field name="health_mon_rx_activity"          offset="0x4.29"   size="0x0.1" access="RW" descr="" />
	<field name="repetitive"                      offset="0x4.30"   size="0x0.1" access="RW" descr="" />
	<field name="single"                          offset="0x4.31"   size="0x0.1" access="RW" descr="" />
	<field name="diagnostic_counter"              offset="0x40.0"   size="0x4.0" subnode="diagnostic_cntr_layout" low_bound="0" high_bound="VARIABLE" access="RW" descr="" />
</node>

<node name="device_emulation_cap"                 size="0x100.0" descr="" >
	<field name="max_emulated_devices"            offset="0x0.0"    size="0x0.16" access="RW" descr="" />
	<field name="db_table_handle"                 offset="0x0.17"   size="0x0.1" access="RW" descr="" />
	<field name="dynamic_vf_db_control"           offset="0x0.18"   size="0x0.1" access="RW" descr="" />
	<field name="nvme_emulated_dev_eq"            offset="0x0.19"   size="0x0.1" access="RW" descr="" />
	<field name="nvme_db_cq_map_set_db_val"       offset="0x0.20"   size="0x0.1" access="RW" descr="" />
	<field name="nvme_emulated_dev_db_cq_map"     offset="0x0.21"   size="0x0.1" access="RW" descr="" />
	<field name="nvme_emulation_object_event"     offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="nvme_cq_interrupt_disabled"      offset="0x0.23"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_nvme_offload_namespaces" offset="0x0.24"   size="0x0.5" access="RW" descr="" />
	<field name="nvme_offload_type_command_capsule" offset="0x0.29" size="0x0.1" access="RW" descr="" />
	<field name="nvme_offload_type_SQE"           offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="registers_size"                  offset="0x4.0"    size="0x0.16" access="RW" descr="" />
	<field name="log_max_nvme_offload_nsid"       offset="0x4.16"   size="0x0.5" access="RW" descr="" />
	<field name="log_max_emulated_cq"             offset="0x8.0"    size="0x0.5" access="RW" descr="" />
	<field name="log_max_emulated_sq"             offset="0x8.8"    size="0x0.5" access="RW" descr="" />
	<field name="log_max_queue_depth"             offset="0x8.16"   size="0x0.16" access="RW" descr="" />
	<field name="nvme_max_device_doorbell_range"  offset="0xc.0"    size="0x0.16" access="RW" descr="" />
	<field name="min_num_vf_dynamic_msix"         offset="0x10.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_num_vf_dynamic_msix"         offset="0x10.16"  size="0x0.16" access="RW" descr="" />
	<field name="max_num_pf_msix"                 offset="0x14.0"   size="0x0.16" access="RW" descr="" />
	<field name="nvme_max_doorbell_range"         offset="0x18.0"   size="0x4.0" access="RW" descr="" />
	<field name="log_max_exp_bar_size"            offset="0x1c.0"   size="0x0.8" access="RW" descr="" />
	<field name="log_min_exp_bar_size"            offset="0x1c.8"   size="0x0.8" access="RW" descr="" />
	<field name="max_managed_emulated_hosts"      offset="0x1c.16"  size="0x0.4" access="RW" descr="" />
	<field name="host_number_ready"               offset="0x1c.20"  size="0x0.1" access="RW" descr="" />
	<field name="emulated_dev_crossed_mkey_relaxed_data_offset" offset="0x1c.21" size="0x0.4" access="RW" descr="" />
	<field name="emulated_function_info_64_layout" offset="0x1c.25" size="0x0.1" access="RW" descr="" />
	<field name="bme_valid"                       offset="0x1c.26"  size="0x0.1" access="RW" descr="" />
	<field name="always_armed_device_db"          offset="0x1c.27"  size="0x0.1" access="RW" descr="" />
	<field name="max_emulated_objects_per_vhca_id" offset="0x1c.28" size="0x0.4" access="RW" descr="" />
</node>

<node name="device_mem_cap"                       size="0x100.0" descr="" >
	<field name="memic"                           offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_memic_addr_alignment"    offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="memic_atomic_test_and_set"       offset="0x4.8"    size="0x0.8" enum="size_1Byte=0x1,size_2Byte=0x2,size_4Byte=0x4,size_8Byte=0x8,size_16Byte=0x10" access="RW" descr="" />
	<field name="log_min_memic_alloc_size"        offset="0x4.16"   size="0x0.5" access="RW" descr="" />
	<field name="memic_atomic_increment"          offset="0x4.24"   size="0x0.8" enum="size_1Byte=0x1,size_2Byte=0x2,size_4Byte=0x4,size_8Byte=0x8,size_16Byte=0x10" access="RW" descr="" />
	<field name="memic_bar_start_addr"            offset="0x8.0"    size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="memic_bar_size"                  offset="0x10.0"   size="0x4.0" access="RW" descr="" />
	<field name="max_memic_size"                  offset="0x14.0"   size="0x4.0" access="RW" descr="" />
	<field name="steering_sw_icm_start_address"   offset="0x18.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="log_steering_sw_icm_size"        offset="0x20.0"   size="0x0.8" access="RW" descr="" />
	<field name="log_sw_icm_alloc_granularity"    offset="0x20.8"   size="0x0.6" access="RW" descr="" />
	<field name="log_header_modify_sw_icm_size"   offset="0x20.16"  size="0x0.8" access="RW" descr="" />
	<field name="must_not_use"                    offset="0x20.24"  size="0x0.8" access="RW" descr="" />
	<field name="log_header_modify_pattern_sw_icm_size" offset="0x24.0" size="0x0.8" access="RW" descr="" />
	<field name="log_indirect_encap_sw_icm_size"  offset="0x24.24"  size="0x0.8" access="RW" descr="" />
	<field name="header_modify_sw_icm_start_address" offset="0x28.0" size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="header_modify_pattern_sw_icm_start_address" offset="0x38.0" size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="memic_operations"                offset="0x40.0"   size="0x4.0" enum="MEMIC_ATOMIC_INCREMENT=0x0,MEMIC_ATOMIC_TEST_AND_SET=0x1" access="RW" descr="" />
	<field name="indirect_encap_sw_icm_start_address" offset="0x48.0" size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="indirect_encap_icm_base"         offset="0x50.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
</node>

<node name="diagnostic_cntr_layout"               size="0x4.0" descr="" >
	<field name="counter_id"                      offset="0x0.0"    size="0x0.16" access="RW" descr="" />
	<field name="sync"                            offset="0x0.31"   size="0x0.1" access="RW" descr="" />
</node>

<node name="dpp_cap"                              size="0x100.0" descr="" >
	<field name="dpp_wire_protocol"               offset="0x0.0"    size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="log_max_dpp_segment_size"        offset="0x8.0"    size="0x0.5" access="RW" descr="" />
	<field name="log_min_dpp_segment_size"        offset="0x8.8"    size="0x0.5" access="RW" descr="" />
	<field name="max_scatter_size"                offset="0x8.16"   size="0x0.16" access="RW" descr="" />
	<field name="max_psn_size_supported"          offset="0xc.0"    size="0x0.8" access="RW" descr="" />
	<field name="log_max_dpp_buffer_size"         offset="0xc.8"    size="0x0.5" access="RW" descr="" />
	<field name="dpp_max_scatter_offset"          offset="0xc.16"   size="0x0.8" access="RW" descr="" />
</node>

<node name="e_switch_cap"                         size="0x100.0" descr="" >
	<field name="nic_vport_port_guid_modify"      offset="0x0.0"    size="0x0.1" access="RW" descr="" />
	<field name="nic_vport_node_guid_modify"      offset="0x0.1"    size="0x0.1" access="RW" descr="" />
	<field name="merged_eswitch"                  offset="0x0.2"    size="0x0.1" access="RO" descr="" />
	<field name="counter_eswitch_affinity"        offset="0x0.3"    size="0x0.1" enum="SOURCE_ESWITCH=0x0,FLOW_ESWITCH=0x1" access="RW" descr="" />
	<field name="ecpf_vport_exists"               offset="0x0.4"    size="0x0.1" access="RW" descr="" />
	<field name="fdb_single_tir_destination"      offset="0x0.5"    size="0x0.1" access="RW" descr="" />
	<field name="esw_functions_changed"           offset="0x0.6"    size="0x0.1" access="RW" descr="" />
	<field name="match_uplink_other_esw"          offset="0x0.7"    size="0x0.1" access="RW" descr="" />
	<field name="esw_vport_state_effective_tx_speed" offset="0x0.18" size="0x0.1" access="RO" descr="" />
	<field name="esw_vport_state_cap_tx_speed"    offset="0x0.19"   size="0x0.1" access="RO" descr="" />
	<field name="esw_vport_state_max_tx_speed"    offset="0x0.20"   size="0x0.1" access="RO" descr="" />
	<field name="sw_network_metadata"             offset="0x0.21"   size="0x0.1" access="RW" descr="" />
	<field name="root_ft_on_other_esw"            offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="esw_uplink_ingress_acl"          offset="0x0.23"   size="0x0.1" access="RW" descr="" />
	<field name="esw_shared_ingress_acl"          offset="0x0.24"   size="0x0.1" access="RW" descr="" />
	<field name="vport_cvlan_insert_always"       offset="0x0.25"   size="0x0.1" access="RW" descr="" />
	<field name="vport_cvlan_insert_overwrite"    offset="0x0.27"   size="0x0.1" access="RW" descr="" />
	<field name="vport_cvlan_insert_if_not_exist" offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="vport_svlan_insert"              offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="vport_cvlan_strip"               offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="vport_svlan_strip"               offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="max_encap_header_size"           offset="0x4.0"    size="0x0.10" access="RW" descr="" />
	<field name="log_max_packet_reformat_context" offset="0x4.16"   size="0x0.5" access="RW" descr="" />
	<field name="log_max_fdb_encap_uplink"        offset="0x4.24"   size="0x0.5" access="RW" descr="" />
	<field name="encap_general_header"            offset="0x4.29"   size="0x0.1" access="RW" descr="" />
	<field name="nvgre_encap_decap"               offset="0x4.30"   size="0x0.1" access="RW" descr="" />
	<field name="vxlan_encap_decap"               offset="0x4.31"   size="0x0.1" access="RW" descr="" />
	<field name="esw_sf_base_id"                  offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="log_max_esw_sf"                  offset="0x8.16"   size="0x0.5" access="RW" descr="" />
	<field name="esw_manager_vport_number"        offset="0xc.0"    size="0x0.16" access="RW" descr="" />
	<field name="esw_manager_vport_number_valid"  offset="0xc.31"   size="0x0.1" access="RW" descr="" />
	<field name="netlite_esw_vports_max"          offset="0x10.16"  size="0x0.16" access="RO" descr="" />
</node>

<node name="embedded_program_capabilities"        size="0x800.0" descr="" >
	<field name="e_prog_program_type"             offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="log_max_dpa_threads_per_process" offset="0x0.8"    size="0x0.5" access="RW" descr="" />
	<field name="dpa_thread_interrupt_id_32b"     offset="0x0.13"   size="0x0.1" access="RW" descr="" />
	<field name="dpa_process_attr"                offset="0x0.14"   size="0x0.1" access="RW" descr="" />
	<field name="dpa_auth_supported"              offset="0x0.15"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_dpa_mem"                 offset="0x0.16"   size="0x0.5" access="RW" descr="" />
	<field name="e_prog_error_message"            offset="0x0.21"   size="0x0.1" access="RW" descr="" />
	<field name="process_win_secondary"           offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="process_win_primary"             offset="0x0.23"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_num_dpa_mem_blocks"      offset="0x0.24"   size="0x0.5" access="RW" descr="" />
	<field name="thread_affinity_eug"             offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="thread_affinity_single_eu"       offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="dpa_mem_block_size"              offset="0x4.0"    size="0x4.0" access="RW" descr="" />
	<field name="max_num_dpa_thread_per_group"    offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="log_max_dpa_outbox"              offset="0x8.16"   size="0x0.5" access="RW" descr="" />
	<field name="log_max_dpa_threads"             offset="0x8.24"   size="0x0.5" access="RW" descr="" />
	<field name="dpa_mem_heap_non_cacheable_block_num_log_max" offset="0xc.8" size="0x0.5" access="RW" descr="" />
	<field name="dpa_mem_heap_non_coherent_block_num_log_max" offset="0xc.16" size="0x0.5" access="RW" descr="" />
	<field name="log_max_dpa_window"              offset="0xc.24"   size="0x0.5" access="RW" descr="" />
	<field name="dpa_mem_type_heap_non_cacheable" offset="0xc.30"   size="0x0.1" access="RW" descr="" />
	<field name="dpa_mem_type_heap_non_coherent"  offset="0xc.31"   size="0x0.1" access="RW" descr="" />
	<field name="stateful_thread_context_buffer_size" offset="0x10.0" size="0x0.16" access="RW" descr="" />
	<field name="dpa_process_log_max_dpa_uar"     offset="0x10.16"  size="0x0.3" access="RW" descr="" />
	<field name="dpa_os_api_version_supported"    offset="0x10.22"  size="0x0.1" access="RW" descr="" />
	<field name="user_debugger_supported"         offset="0x10.23"  size="0x0.1" access="RW" descr="" />
	<field name="dpa_coredump_type"               offset="0x10.24"  size="0x0.8" access="RW" descr="" />
	<field name="max_dpa_processes"               offset="0x14.0"   size="0x0.12" access="RW" descr="" />
	<field name="dpa_mem_crash_dump"              offset="0x14.12"  size="0x0.1" access="RW" descr="" />
	<field name="dpa_platform_version"            offset="0x14.16"  size="0x0.16" enum="DPA_RESRVED=0x0,DPA_PLATFORM_V10=0x100,DPA_PLATFORM_V11=0x101,DPA_PLATFORM_V20=0x200,DPA_PLATFORM_V30=0x300,DPA_PLATFORM_V31=0x301,DPA_PLATFORM_V40=0x400,DPA_UNSUPPORTED=0xffff" access="RW" descr="" />
	<field name="dpa_os_api_version"              offset="0x18.0"   size="0x4.0" access="RW" descr="" />
	<field name="dpa_os_api_version_min"          offset="0x1c.0"   size="0x4.0" access="RW" descr="" />
	<field name="e_prog_error_message_size_min"   offset="0x20.0"   size="0x4.0" access="RW" descr="" />
	<field name="dpa_thread_cont_run_time_max"    offset="0x24.0"   size="0x0.16" access="RW" descr="" />
	<field name="dpa_thread_eq_type"              offset="0x24.28"  size="0x0.4" access="RW" descr="" />
	<field name="dpa_eq_num_max"                  offset="0x28.0"   size="0x4.0" access="RW" descr="" />
	<field name="dpa_mem_vhca_block_size"         offset="0x2c.0"   size="0x4.0" access="RW" descr="" />
	<field name="dpa_mem_vhca_num_max"            offset="0x30.0"   size="0x0.16" access="RW" descr="" />
	<field name="dpa_mem_vhca_block_num_max"      offset="0x30.16"  size="0x0.16" access="RW" descr="" />
	<field name="e_prog_binary_size_max"          offset="0x38.0"   size="0x4.0" access="RW" descr="" />
	<field name="e_prog_num_max"                  offset="0x3c.0"   size="0x4.0" access="RW" descr="" />
	<field name="event_bitmask_63_0"              offset="0x40.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="event_bitmask_127_64"            offset="0x48.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="event_bitmask_191_128"           offset="0x50.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="event_bitmask_255_192"           offset="0x58.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="dpa_mem_heap_non_coherent_block_size" offset="0x60.0" size="0x4.0" access="RW" descr="" />
	<field name="dpa_mem_heap_non_cacheable_block_size" offset="0x64.0" size="0x4.0" access="RW" descr="" />
	<field name="paso_handler_error_message"      offset="0x100.29" size="0x0.1" access="RW" descr="" />
	<field name="paso_handler_auth"               offset="0x100.30" size="0x0.1" access="RW" descr="" />
	<field name="paso"                            offset="0x100.31" size="0x0.1" access="RW" descr="" />
	<field name="paso_platform_version"           offset="0x104.16" size="0x0.16" enum="PASO_RESERVED=0x0,PASO_PLATFORM_V10=0x400,PASO_UNSUPPORTED=0xffff" access="RW" descr="" />
	<field name="paso_input_registers"            offset="0x108.0"  size="0x4.0" access="RW" descr="" />
	<field name="paso_output_registers"           offset="0x10c.0"  size="0x4.0" access="RW" descr="" />
	<field name="paso_handler_num_max"            offset="0x140.16" size="0x0.16" access="RW" descr="" />
	<field name="paso_handler_error_message_size_min" offset="0x144.0" size="0x4.0" access="RW" descr="" />
	<field name="paso_state_num_log_max"          offset="0x148.0"  size="0x0.6" access="RW" descr="" />
	<field name="paso_state_alloc_log_max"        offset="0x148.8"  size="0x0.6" access="RW" descr="" />
	<field name="paso_state_log_granularity"      offset="0x148.16" size="0x0.6" access="RW" descr="" />
	<field name="paso_handler_size_max"           offset="0x14c.0"  size="0x4.0" access="RW" descr="" />
</node>

<node name="event_capabilities"                   size="0x100.0" descr="" >
	<field name="user_affiliated_events_63_0"     offset="0x0.0"    size="0x8.0" subnode="uint64" enum="Path_Migrated_Succeeded=0x2,Communication_Established=0x4,Send_Queue_Drained=0x8,CQ_Error=0x10,Local_WQ_Catastrophic_Error=0x20,Path_Migration_Failed=0x80,Invalid_Request_Local_WQ_Error=0x10000,Local_Access_Violation_WQ_Error=0x20000,Local_SRQ_Catastrophic_Error=0x40000,Last_WQE_Reached=0x80000,SRQ_Limit=0x100000,XRQ_ERROR=0x1000000,DCT_All_Connections_Closed=0x10000000,DCT_Access_Key_Violation=0x20000000,OBJECT_CHANGE_EVENT=0x80" access="RW" descr="" />
	<field name="user_affiliated_events_127_64"   offset="0x8.0"    size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="user_affiliated_events_191_128"  offset="0x10.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="user_affiliated_events_255_192"  offset="0x18.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="user_unaffiliated_events_63_0"   offset="0x20.0"   size="0x8.0" subnode="uint64" enum="Port_State_Change=0x200,Nic_Vport_Change=0x2000,HOST_NET_FUNCTIONS_CHANGED=0x4000,Port_Module_Event=0x400000,Temp_Warning_Event=0x800000,PPS_Event=0x20,General_Notification_Event=0x4" access="RW" descr="" />
	<field name="user_unaffiliated_events_127_64" offset="0x28.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="user_unaffiliated_events_191_128" offset="0x30.0"  size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="user_unaffiliated_events_255_192" offset="0x38.0"  size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="lightweight_eq_event_63_0"       offset="0x40.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="lightweight_eq_event_127_64"     offset="0x48.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="lightweight_eq_event_191_128"    offset="0x50.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="lightweight_eq_event_255_192"    offset="0x58.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
</node>

<node name="flow_table_eswitch_cap"               size="0x1000.0" descr="" >
	<field name="fdb_flow_counter_en"             offset="0x0.0"    size="0x0.2" access="RW" descr="" />
	<field name="ingress_acl_forward_to_vport"    offset="0x0.2"    size="0x0.1" access="RW" descr="" />
	<field name="fdb_multi_path_to_table"         offset="0x0.3"    size="0x0.1" access="RW" descr="" />
	<field name="egress_acl_forward_to_vport"     offset="0x0.4"    size="0x0.1" access="RW" descr="" />
	<field name="multi_fdb_encap"                 offset="0x0.5"    size="0x0.1" access="RW" descr="" />
	<field name="extended_fdb_flow_counter_en"    offset="0x0.6"    size="0x0.1" access="RW" descr="" />
	<field name="ingress_acl_forward_to_vport_ingress" offset="0x0.7" size="0x0.1" access="RW" descr="" />
	<field name="flow_source"                     offset="0x0.8"    size="0x0.1" access="RW" descr="" />
	<field name="esw_fdb_ipv4_ttl_modify"         offset="0x0.9"    size="0x0.1" access="RW" descr="" />
	<field name="esw_fdb_modify_header_fwd_to_table" offset="0x0.10" size="0x0.1" access="RW" descr="" />
	<field name="ingress_acl_flow_counter_for_drop_actions" offset="0x0.11" size="0x0.1" access="RW" descr="" />
	<field name="ingress_acl_forward_to_uplink"   offset="0x0.12"   size="0x0.1" access="RW" descr="" />
	<field name="fdb_multi_path_any_table"        offset="0x0.13"   size="0x0.1" access="RW" descr="" />
	<field name="vport_direction"                 offset="0x0.14"   size="0x0.1" access="RW" descr="" />
	<field name="fdb_dynamic_tunnel"              offset="0x0.15"   size="0x0.1" access="RW" descr="" />
	<field name="fdb_multi_path_any_vport"        offset="0x0.16"   size="0x0.1" access="RW" descr="" />
	<field name="fdb_multi_path_any_table_limit_regc" offset="0x0.17" size="0x0.1" access="RW" descr="" />
	<field name="fdb_uplink_hairpin"              offset="0x0.18"   size="0x0.1" access="RO" descr="" />
	<field name="fdb_to_vport_reg_c_id"           offset="0x0.24"   size="0x0.8" enum="REG_C_0=0x1,REG_C_1=0x2,REG_C_2=0x4,REG_C_3=0x8,REG_C_4=0x10,REG_C_5=0x20,REG_C_6=0x40,REG_C_7=0x80" access="RW" descr="" />
	<field name="flow_table_properties_nic_esw_fdb" offset="0x40.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="flow_table_properties_esw_acl_ingress" offset="0x80.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="flow_table_properties_esw_acl_egress" offset="0xc0.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="header_modify_esw_fdb"           offset="0x100.0"  size="0x80.0" subnode="header_modify_cap_properties" access="RW" descr="" />
	<field name="header_modify_esw_acl_ingress"   offset="0x180.0"  size="0x80.0" subnode="header_modify_cap_properties" access="RW" descr="" />
	<field name="header_modify_esw_acl_egress"    offset="0x200.0"  size="0x80.0" subnode="header_modify_cap_properties" access="RW" descr="" />
	<field name="ft_field_support_2_esw_fdb"      offset="0x280.0"  size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_bitmask_support_2_esw_fdb" offset="0x290.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_support_2_esw_acl_ingress" offset="0x2a0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_bitmask_support_2_esw_acl_ingress" offset="0x2b0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_support_2_esw_acl_egress" offset="0x2c0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_bitmask_support_2_esw_acl_egress" offset="0x2d0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="sw_steering_fdb_action_drop_icm_address_rx" offset="0x300.0" size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="sw_steering_fdb_action_drop_icm_address_tx" offset="0x308.0" size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="sw_steering_uplink_icm_address_rx" offset="0x310.0" size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="sw_steering_uplink_icm_address_tx" offset="0x318.0" size="0x8.0" subnode="uint64" access="RW" descr="" />
</node>

<node name="flow_table_fields_supported"          size="0x10.0" descr="" >
	<field name="source_eswitch_port"             offset="0x0.0"    size="0x0.1" access="RW" descr="" />
	<field name="source_vhca_port"                offset="0x0.1"    size="0x0.1" access="RW" descr="" />
	<field name="outer_geneve_opt_len"            offset="0x0.2"    size="0x0.1" access="RW" descr="" />
	<field name="outer_geneve_protocol_type"      offset="0x0.3"    size="0x0.1" access="RW" descr="" />
	<field name="outer_geneve_oam"                offset="0x0.4"    size="0x0.1" access="RW" descr="" />
	<field name="outer_geneve_vni"                offset="0x0.5"    size="0x0.1" access="RW" descr="" />
	<field name="outer_vxlan_vni"                 offset="0x0.6"    size="0x0.1" access="RW" descr="" />
	<field name="outer_gre_key"                   offset="0x0.7"    size="0x0.1" access="RW" descr="" />
	<field name="outer_gre_protocol"              offset="0x0.8"    size="0x0.1" access="RW" descr="" />
	<field name="outer_tcp_flags"                 offset="0x0.9"    size="0x0.1" access="RW" descr="" />
	<field name="outer_tcp_dport"                 offset="0x0.10"   size="0x0.1" access="RW" descr="" />
	<field name="outer_tcp_sport"                 offset="0x0.11"   size="0x0.1" access="RW" descr="" />
	<field name="outer_udp_dport"                 offset="0x0.12"   size="0x0.1" access="RW" descr="" />
	<field name="outer_udp_sport"                 offset="0x0.13"   size="0x0.1" access="RW" descr="" />
	<field name="outer_ip_dscp"                   offset="0x0.14"   size="0x0.1" access="RW" descr="" />
	<field name="outer_ip_ecn"                    offset="0x0.15"   size="0x0.1" access="RW" descr="" />
	<field name="outer_ip_protocol"               offset="0x0.16"   size="0x0.1" access="RW" descr="" />
	<field name="outer_frag"                      offset="0x0.17"   size="0x0.1" access="RW" descr="" />
	<field name="outer_dip"                       offset="0x0.18"   size="0x0.1" access="RW" descr="" />
	<field name="outer_sip"                       offset="0x0.19"   size="0x0.1" access="RW" descr="" />
	<field name="outer_ipv6_flow_label"           offset="0x0.20"   size="0x0.1" access="RW" descr="" />
	<field name="outer_second_vid"                offset="0x0.21"   size="0x0.1" access="RW" descr="" />
	<field name="outer_second_cfi"                offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="outer_second_prio"               offset="0x0.23"   size="0x0.1" access="RW" descr="" />
	<field name="outer_ipv4_ttl"                  offset="0x0.24"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_vid"                 offset="0x0.25"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_cfi"                 offset="0x0.26"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_prio"                offset="0x0.27"   size="0x0.1" access="RW" descr="" />
	<field name="outer_ip_version"                offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="outer_ether_type"                offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="outer_smac"                      offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="outer_dmac"                      offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_a"                  offset="0x4.0"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_b"                  offset="0x4.1"    size="0x0.1" access="RW" descr="" />
	<field name="outer_first_mpls_over_gre_cw"    offset="0x4.2"    size="0x0.1" access="RW" descr="" />
	<field name="inner_tcp_ack_num"               offset="0x4.3"    size="0x0.1" access="RW" descr="" />
	<field name="outer_tcp_ack_num"               offset="0x4.4"    size="0x0.1" access="RW" descr="" />
	<field name="outer_first_mpls_over_udp_cw"    offset="0x4.5"    size="0x0.1" access="RW" descr="" />
	<field name="prog_sample_field"               offset="0x4.6"    size="0x0.1" access="RW" descr="" />
	<field name="inner_tcp_seq_num"               offset="0x4.7"    size="0x0.1" access="RW" descr="" />
	<field name="outer_tcp_seq_num"               offset="0x4.8"    size="0x0.1" access="RW" descr="" />
	<field name="inner_tcp_flags"                 offset="0x4.9"    size="0x0.1" access="RW" descr="" />
	<field name="inner_tcp_dport"                 offset="0x4.10"   size="0x0.1" access="RW" descr="" />
	<field name="inner_tcp_sport"                 offset="0x4.11"   size="0x0.1" access="RW" descr="" />
	<field name="inner_udp_dport"                 offset="0x4.12"   size="0x0.1" access="RW" descr="" />
	<field name="inner_udp_sport"                 offset="0x4.13"   size="0x0.1" access="RW" descr="" />
	<field name="inner_ip_dscp"                   offset="0x4.14"   size="0x0.1" access="RW" descr="" />
	<field name="inner_ip_ecn"                    offset="0x4.15"   size="0x0.1" access="RW" descr="" />
	<field name="inner_ip_protocol"               offset="0x4.16"   size="0x0.1" access="RW" descr="" />
	<field name="inner_frag"                      offset="0x4.17"   size="0x0.1" access="RW" descr="" />
	<field name="inner_dip"                       offset="0x4.18"   size="0x0.1" access="RW" descr="" />
	<field name="inner_sip"                       offset="0x4.19"   size="0x0.1" access="RW" descr="" />
	<field name="inner_ipv6_flow_label"           offset="0x4.20"   size="0x0.1" access="RW" descr="" />
	<field name="inner_second_vid"                offset="0x4.21"   size="0x0.1" access="RW" descr="" />
	<field name="inner_second_cfi"                offset="0x4.22"   size="0x0.1" access="RW" descr="" />
	<field name="inner_second_prio"               offset="0x4.23"   size="0x0.1" access="RW" descr="" />
	<field name="inner_ipv4_ttl"                  offset="0x4.24"   size="0x0.1" access="RW" descr="" />
	<field name="inner_first_vid"                 offset="0x4.25"   size="0x0.1" access="RW" descr="" />
	<field name="inner_first_cfi"                 offset="0x4.26"   size="0x0.1" access="RW" descr="" />
	<field name="inner_first_prio"                offset="0x4.27"   size="0x0.1" access="RW" descr="" />
	<field name="inner_ip_version"                offset="0x4.28"   size="0x0.1" access="RW" descr="" />
	<field name="inner_ether_type"                offset="0x4.29"   size="0x0.1" access="RW" descr="" />
	<field name="inner_smac"                      offset="0x4.30"   size="0x0.1" access="RW" descr="" />
	<field name="inner_dmac"                      offset="0x4.31"   size="0x0.1" access="RW" descr="" />
	<field name="source_sqn"                      offset="0x8.0"    size="0x0.1" access="RW" descr="" />
	<field name="outer_second_svlan"              offset="0x8.1"    size="0x0.1" access="RW" descr="" />
	<field name="outer_first_svlan"               offset="0x8.2"    size="0x0.1" access="RW" descr="" />
	<field name="inner_second_svlan"              offset="0x8.3"    size="0x0.1" access="RW" descr="" />
	<field name="inner_first_svlan"               offset="0x8.4"    size="0x0.1" access="RW" descr="" />
	<field name="bth_dst_qp"                      offset="0x8.5"    size="0x0.1" access="RW" descr="" />
	<field name="outer_ipv6_hop_limit"            offset="0x8.6"    size="0x0.1" access="RW" descr="" />
	<field name="inner_ipv6_hop_limit"            offset="0x8.7"    size="0x0.1" access="RW" descr="" />
	<field name="outer_esp_spi"                   offset="0x8.8"    size="0x0.1" access="RW" descr="" />
	<field name="inner_esp_spi"                   offset="0x8.9"    size="0x0.1" access="RW" descr="" />
	<field name="outer_emd_tag"                   offset="0x8.10"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_mpls_label"          offset="0x8.11"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_mpls_exp"            offset="0x8.12"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_mpls_s_bos"          offset="0x8.13"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_mpls_ttl"            offset="0x8.14"   size="0x0.1" access="RW" descr="" />
	<field name="inner_first_mpls_label"          offset="0x8.15"   size="0x0.1" access="RW" descr="" />
	<field name="inner_first_mpls_exp"            offset="0x8.16"   size="0x0.1" access="RW" descr="" />
	<field name="inner_first_mpls_s_bos"          offset="0x8.17"   size="0x0.1" access="RW" descr="" />
	<field name="inner_first_mpls_ttl"            offset="0x8.18"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_mpls_over_gre_label" offset="0x8.19"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_mpls_over_gre_exp"   offset="0x8.20"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_mpls_over_gre_s_bos" offset="0x8.21"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_mpls_over_gre_ttl"   offset="0x8.22"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_mpls_over_udp_label" offset="0x8.23"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_mpls_over_udp_exp"   offset="0x8.24"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_mpls_over_udp_s_bos" offset="0x8.25"   size="0x0.1" access="RW" descr="" />
	<field name="outer_first_mpls_over_udp_ttl"   offset="0x8.26"   size="0x0.1" access="RW" descr="" />
	<field name="outer_vxlan_gpe_next_protocol"   offset="0x8.27"   size="0x0.1" access="RW" descr="" />
	<field name="outer_vxlan_gpe_flags"           offset="0x8.28"   size="0x0.1" access="RW" descr="" />
	<field name="outer_vxlan_gpe_vni"             offset="0x8.29"   size="0x0.1" access="RW" descr="" />
	<field name="geneve_tlv_option_0_exist"       offset="0x8.30"   size="0x0.1" access="RW" descr="" />
	<field name="geneve_tlv_option_0_data"        offset="0x8.31"   size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_0"                offset="0xc.0"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_1"                offset="0xc.1"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_2"                offset="0xc.2"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_3"                offset="0xc.3"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_4"                offset="0xc.4"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_5"                offset="0xc.5"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_6"                offset="0xc.6"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_7"                offset="0xc.7"    size="0x0.1" access="RW" descr="" />
	<field name="icmp_header_data"                offset="0xc.8"    size="0x0.1" access="RW" descr="" />
	<field name="icmpv6_header_data"              offset="0xc.9"    size="0x0.1" access="RW" descr="" />
	<field name="icmp_type"                       offset="0xc.10"   size="0x0.1" access="RW" descr="" />
	<field name="icmpv6_type"                     offset="0xc.11"   size="0x0.1" access="RW" descr="" />
	<field name="icmp_code"                       offset="0xc.12"   size="0x0.1" access="RW" descr="" />
	<field name="icmpv6_code"                     offset="0xc.13"   size="0x0.1" access="RW" descr="" />
	<field name="outer_geneve_c"                  offset="0xc.14"   size="0x0.1" access="RW" descr="" />
	<field name="outer_geneve_ver"                offset="0xc.15"   size="0x0.1" access="RW" descr="" />
	<field name="gtpu_dw_2"                       offset="0xc.16"   size="0x0.1" access="RW" descr="" />
	<field name="outer_bth_pkey"                  offset="0xc.17"   size="0x0.1" access="RW" descr="" />
	<field name="outer_grh_gid"                   offset="0xc.18"   size="0x0.1" access="RW" descr="" />
	<field name="outer_grh_tclass"                offset="0xc.19"   size="0x0.1" access="RW" descr="" />
	<field name="outer_grh_flow_label"            offset="0xc.20"   size="0x0.1" access="RW" descr="" />
	<field name="outer_lrh_lid"                   offset="0xc.21"   size="0x0.1" access="RW" descr="" />
	<field name="gtpu_msg_flags"                  offset="0xc.22"   size="0x0.1" access="RW" descr="" />
	<field name="gtpu_msg_type"                   offset="0xc.23"   size="0x0.1" access="RW" descr="" />
	<field name="gtpu_teid"                       offset="0xc.24"   size="0x0.1" access="RW" descr="" />
	<field name="gtpu_dw_0"                       offset="0xc.25"   size="0x0.1" access="RW" descr="" />
	<field name="gtpu_first_ext_dw_0"             offset="0xc.26"   size="0x0.1" access="RW" descr="" />
	<field name="ipsec_next_header"               offset="0xc.27"   size="0x0.1" access="RW" descr="" />
	<field name="ipsec_syndrome"                  offset="0xc.28"   size="0x0.1" access="RW" descr="" />
	<field name="outer_gre_s_present"             offset="0xc.29"   size="0x0.1" access="RW" descr="" />
	<field name="outer_gre_k_present"             offset="0xc.30"   size="0x0.1" access="RW" descr="" />
	<field name="outer_gre_c_present"             offset="0xc.31"   size="0x0.1" access="RW" descr="" />
</node>

<node name="flow_table_fields_supported_2"        size="0x10.0" descr="" >
	<field name="outer_l4_checksum_ok"            offset="0x0.0"    size="0x0.1" access="RW" descr="" />
	<field name="outer_ipv4_checksum_ok"          offset="0x0.1"    size="0x0.1" access="RW" descr="" />
	<field name="inner_l4_checksum_ok"            offset="0x0.2"    size="0x0.1" access="RW" descr="" />
	<field name="inner_ipv4_checksum_ok"          offset="0x0.3"    size="0x0.1" access="RW" descr="" />
	<field name="psp_header"                      offset="0x0.4"    size="0x0.1" access="RW" descr="" />
	<field name="outer_l4_ok"                     offset="0x0.5"    size="0x0.1" access="RW" descr="" />
	<field name="outer_l3_ok"                     offset="0x0.6"    size="0x0.1" access="RW" descr="" />
	<field name="inner_l4_ok"                     offset="0x0.7"    size="0x0.1" access="RW" descr="" />
	<field name="inner_l3_ok"                     offset="0x0.8"    size="0x0.1" access="RW" descr="" />
	<field name="psp_syndrome"                    offset="0x0.9"    size="0x0.1" access="RW" descr="" />
	<field name="outer_ipv4_ihl"                  offset="0x0.10"   size="0x0.1" access="RW" descr="" />
	<field name="inner_ipv4_ihl"                  offset="0x0.11"   size="0x0.1" access="RW" descr="" />
	<field name="outer_lrh_sl"                    offset="0x0.12"   size="0x0.1" access="RW" descr="" />
	<field name="macsec_tag"                      offset="0x0.13"   size="0x0.1" access="RW" descr="" />
	<field name="macsec_syndrome"                 offset="0x0.14"   size="0x0.1" access="RW" descr="" />
	<field name="tunnel_header_0_1"               offset="0x0.15"   size="0x0.1" access="RW" descr="" />
	<field name="tunnel_header_2_3"               offset="0x0.16"   size="0x0.1" access="RW" descr="" />
	<field name="bth_opcode"                      offset="0x0.17"   size="0x0.1" access="RW" descr="" />
	<field name="hash_result"                     offset="0x0.18"   size="0x0.1" access="RW" descr="" />
	<field name="outer_esp_seq_num"               offset="0x0.19"   size="0x0.1" access="RW" descr="" />
	<field name="inner_esp_seq_num"               offset="0x0.20"   size="0x0.1" access="RW" descr="" />
	<field name="lag_rx_port_affinity"            offset="0x0.21"   size="0x0.1" access="RW" descr="" />
	<field name="outer_mpls"                      offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="inner_mpls"                      offset="0x0.23"   size="0x0.1" access="RW" descr="" />
	<field name="bth_a"                           offset="0x0.24"   size="0x0.1" access="RW" descr="" />
	<field name="random_number"                   offset="0x0.25"   size="0x0.1" access="RW" descr="" />
	<field name="frc_timestamp"                   offset="0x0.26"   size="0x0.1" access="RW" descr="" />
	<field name="utc_timestamp"                   offset="0x0.27"   size="0x0.1" access="RW" descr="" />
	<field name="outer_l4_type"                   offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="inner_l4_type"                   offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="outer_l4_type_ext"               offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="inner_l4_type_ext"               offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_8"                offset="0x4.0"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_9"                offset="0x4.1"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_10"               offset="0x4.2"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_11"               offset="0x4.3"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_12"               offset="0x4.4"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_13"               offset="0x4.5"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_14"               offset="0x4.6"    size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_15"               offset="0x4.7"    size="0x0.1" access="RW" descr="" />
	<field name="out_ipv6_traffic_class"          offset="0x4.8"    size="0x0.1" access="RW" descr="" />
	<field name="out_ipv6_payload_length"         offset="0x4.9"    size="0x0.1" access="RW" descr="" />
	<field name="inner_ipv6_traffic_class"        offset="0x4.10"   size="0x0.1" access="RW" descr="" />
	<field name="inner_ipv6_payload_length"       offset="0x4.11"   size="0x0.1" access="RW" descr="" />
	<field name="out_ipv4_total_length"           offset="0x4.12"   size="0x0.1" access="RW" descr="" />
	<field name="inner_ipv4_total_length"         offset="0x4.13"   size="0x0.1" access="RW" descr="" />
	<field name="out_tcp_data_offset"             offset="0x4.14"   size="0x0.1" access="RW" descr="" />
	<field name="inner_tcp_data_offset"           offset="0x4.15"   size="0x0.1" access="RW" descr="" />
	<field name="ipsec_next_header"               offset="0x4.16"   size="0x0.1" access="RW" descr="" />
	<field name="bth_psn"                         offset="0x4.17"   size="0x0.1" access="RW" descr="" />
	<field name="bth_rsvd7"                       offset="0x4.18"   size="0x0.1" access="RW" descr="" />
	<field name="bth_payload"                     offset="0x4.19"   size="0x0.1" access="RW" descr="" />
	<field name="bth_payload_partial"             offset="0x4.20"   size="0x0.1" access="RW" descr="" />
	<field name="retx_indication"                 offset="0x4.21"   size="0x0.1" access="RW" descr="" />
	<field name="ooo_eligible"                    offset="0x4.22"   size="0x0.1" access="RW" descr="" />
	<field name="mp_ctrl_response"                offset="0x4.23"   size="0x0.1" access="RW" descr="" />
	<field name="mp_path_select"                  offset="0x4.24"   size="0x0.1" access="RW" descr="" />
	<field name="plb_port_id"                     offset="0x4.25"   size="0x0.1" access="RW" descr="" />
	<field name="plb_port_strict"                 offset="0x4.26"   size="0x0.1" access="RW" descr="" />
	<field name="plb_port_preferred"              offset="0x4.27"   size="0x0.1" access="RW" descr="" />
	<field name="icrc_status"                     offset="0x4.28"   size="0x0.1" access="RW" descr="" />
	<field name="flow_tag"                        offset="0x4.29"   size="0x0.1" access="RW" descr="" />
	<field name="packet_window_anchor"            offset="0x4.30"   size="0x0.1" access="RW" descr="" />
	<field name="packet_window"                   offset="0x4.31"   size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_c_47_16"            offset="0x8.0"    size="0x4.0" access="RW" descr="" />
	<field name="bth_pad"                         offset="0xc.25"   size="0x0.1" access="RW" descr="" />
	<field name="outer_udp_length"                offset="0xc.26"   size="0x0.1" access="RW" descr="" />
	<field name="port_timestamp"                  offset="0xc.27"   size="0x0.1" access="RW" descr="" />
	<field name="plane_sel"                       offset="0xc.28"   size="0x0.1" access="RW" descr="" />
	<field name="outer_eth_packet_length"         offset="0xc.29"   size="0x0.1" access="RW" descr="" />
	<field name="rdma_classifier"                 offset="0xc.30"   size="0x0.1" access="RW" descr="" />
	<field name="bth_tver"                        offset="0xc.31"   size="0x0.1" access="RW" descr="" />
</node>

<node name="flow_table_nic_cap"                   size="0x1000.0" descr="" >
	<field name="nic_receive_max_steering_depth"  offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="add_action_partial_field_supported" offset="0x0.23" size="0x0.1" access="RW" descr="" />
	<field name="sw_owner_reformat_supported"     offset="0x0.24"   size="0x0.1" access="RW" descr="" />
	<field name="nic_rx_rdma_fwd_tir"             offset="0x0.25"   size="0x0.1" access="RW" descr="" />
	<field name="ttl_checksum_correction"         offset="0x0.26"   size="0x0.1" access="RW" descr="" />
	<field name="nic_rx_flow_tag_multipath_en"    offset="0x0.27"   size="0x0.1" access="RW" descr="" />
	<field name="allow_sniffer_and_nic_rx_shared_tir" offset="0x0.29" size="0x0.1" access="RW" descr="" />
	<field name="nic_rx_multi_path_tirs_fts"      offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="nic_rx_multi_path_tirs"          offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="max_encap_header_size"           offset="0x4.0"    size="0x0.10" access="RW" descr="" />
	<field name="log_max_packet_reformat_context" offset="0x4.16"   size="0x0.5" access="RW" descr="" />
	<field name="encap_general_header"            offset="0x4.31"   size="0x0.1" access="RW" descr="" />
	<field name="flow_table_properties_nic_receive" offset="0x40.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="flow_table_properties_nic_receive_rdma" offset="0x80.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="flow_table_properties_nic_receive_sniffer" offset="0xc0.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="flow_table_properties_nic_transmit" offset="0x100.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="flow_table_properties_nic_transmit_rdma" offset="0x140.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="flow_table_properties_nic_transmit_sniffer" offset="0x180.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="header_modify_nic_receive"       offset="0x200.0"  size="0x80.0" subnode="header_modify_cap_properties" access="RW" descr="" />
	<field name="ft_field_support_2_nic_receive"  offset="0x280.0"  size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_bitmask_support_2_nic_receive" offset="0x290.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_support_2_nic_receive_rdma" offset="0x2a0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_bitmask_support_2_nic_receive_rdma" offset="0x2b0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_support_2_nic_receive_sniffer" offset="0x2c0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_bitmask_support_2_nic_receive_sniffer" offset="0x2d0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_support_2_nic_transmit" offset="0x2e0.0"  size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_bitmask_support_2_nic_transmit" offset="0x2f0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_support_2_nic_transmit_rdma" offset="0x300.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_bitmask_support_2_nic_transmit_rdma" offset="0x310.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_support_2_nic_transmit_sniffer" offset="0x320.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_bitmask_support_2_nic_transmit_sniffer" offset="0x330.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="header_modify_nic_transmit"      offset="0x380.0"  size="0x80.0" subnode="header_modify_cap_properties" access="RW" descr="" />
	<field name="sw_steering_nic_rx_action_drop_icm_address" offset="0x400.0" size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="sw_steering_nic_tx_action_drop_icm_address" offset="0x408.0" size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="sw_steering_nic_tx_action_allow_icm_address" offset="0x410.0" size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="crypto_receive_flow_table_properties" offset="0x440.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="crypto_transmit_flow_table_properties" offset="0x480.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="crypto_receive_ft_field_support_2" offset="0x4c0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="crypto_receive_ft_field_bitmask_support_2" offset="0x4d0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="crypto_transmit_ft_field_support_2" offset="0x4e0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="crypto_transmit_ft_field_bitmask_support_2" offset="0x4f0.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="crypto_receive_header_modify"    offset="0x500.0"  size="0x80.0" subnode="header_modify_cap_properties" access="RW" descr="" />
	<field name="crypto_transmit_header_modify"   offset="0x580.0"  size="0x80.0" subnode="header_modify_cap_properties" access="RW" descr="" />
</node>

<node name="flow_table_prop_layout"               size="0x40.0" descr="" >
	<field name="wqe_based_flow_update"           offset="0x0.0"    size="0x0.1" access="RW" descr="" />
	<field name="sw_owner_v2"                     offset="0x0.1"    size="0x0.1" access="RW" descr="" />
	<field name="ipsec_decrypt"                   offset="0x0.2"    size="0x0.1" access="RW" descr="" />
	<field name="ipsec_encrypt"                   offset="0x0.3"    size="0x0.1" access="RW" descr="" />
	<field name="forward_vhca_tx"                 offset="0x0.4"    size="0x0.1" access="RW" descr="" />
	<field name="forward_vhca_rx"                 offset="0x0.5"    size="0x0.1" access="RW" descr="" />
	<field name="reformat_and_fwd_to_table"       offset="0x0.6"    size="0x0.1" access="RW" descr="" />
	<field name="termination_table"               offset="0x0.7"    size="0x0.1" access="RW" descr="" />
	<field name="table_miss_action_domain"        offset="0x0.8"    size="0x0.1" access="RW" descr="" />
	<field name="ip_type"                         offset="0x0.9"    size="0x0.1" access="RW" descr="" />
	<field name="ignore_flow_level"               offset="0x0.10"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_and_modify_action"      offset="0x0.11"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_l2_to_l3_tunnel"        offset="0x0.12"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_l3_tunnel_to_l2"        offset="0x0.13"   size="0x0.1" access="RW" descr="" />
	<field name="sw_owner"                        offset="0x0.14"   size="0x0.1" access="RW" descr="" />
	<field name="modify_and_vlan_action"          offset="0x0.15"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_and_vlan_action"        offset="0x0.16"   size="0x0.1" access="RW" descr="" />
	<field name="push_vlan_2"                     offset="0x0.17"   size="0x0.1" access="RW" descr="" />
	<field name="pop_vlan_2"                      offset="0x0.18"   size="0x0.1" access="RW" descr="" />
	<field name="fpga_vendor_acceleration"        offset="0x0.19"   size="0x0.1" access="RW" descr="" />
	<field name="push_vlan"                       offset="0x0.20"   size="0x0.1" access="RW" descr="" />
	<field name="pop_vlan"                        offset="0x0.21"   size="0x0.1" access="RW" descr="" />
	<field name="reset_root_to_default"           offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="decap"                           offset="0x0.23"   size="0x0.1" access="RW" descr="" />
	<field name="reformat"                        offset="0x0.24"   size="0x0.1" access="RW" descr="" />
	<field name="flow_table_modify"               offset="0x0.25"   size="0x0.1" access="RW" descr="" />
	<field name="identified_miss_table"           offset="0x0.26"   size="0x0.1" access="RW" descr="" />
	<field name="modify_root"                     offset="0x0.27"   size="0x0.1" access="RW" descr="" />
	<field name="flow_modify_en"                  offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="flow_counter"                    offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="flow_tag"                        offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="ft_support"                      offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="max_ft_level"                    offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="max_modify_header_actions"       offset="0x4.8"    size="0x0.8" access="RW" descr="" />
	<field name="log_max_modify_header_context"   offset="0x4.16"   size="0x0.8" access="RW" descr="" />
	<field name="log_max_ft_size"                 offset="0x4.24"   size="0x0.6" access="RW" descr="" />
	<field name="vlan_and_fwd_to_table"           offset="0x4.30"   size="0x0.1" access="RW" descr="" />
	<field name="termination_table_raw_traffic"   offset="0x4.31"   size="0x0.1" access="RW" descr="" />
	<field name="metadata_reg_a_width"            offset="0x8.0"    size="0x0.8" access="RW" descr="" />
	<field name="metadata_reg_b_width"            offset="0x8.8"    size="0x0.8" access="RW" descr="" />
	<field name="log_max_flow_sampler_num"        offset="0x8.16"   size="0x0.8" access="RW" descr="" />
	<field name="forward_flow_meter"              offset="0x8.24"   size="0x0.1" access="RW" descr="" />
	<field name="execute_aso"                     offset="0x8.25"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_del_esp_transport_over_udp" offset="0x8.26" size="0x0.1" access="RW" descr="" />
	<field name="reformat_l3_esp_tunnel_to_l2"    offset="0x8.27"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_del_esp_transport"      offset="0x8.28"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_add_esp_transport_over_udp" offset="0x8.29" size="0x0.1" access="RW" descr="" />
	<field name="reformat_l2_to_l3_esp_tunnel"    offset="0x8.30"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_add_esp_transport"      offset="0x8.31"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_ft_num"                  offset="0xc.0"    size="0x0.8" access="RW" descr="" />
	<field name="reformat_del_psp_transport"      offset="0xc.8"    size="0x0.1" access="RW" descr="" />
	<field name="reformat_add_psp_transport"      offset="0xc.9"    size="0x0.1" access="RW" descr="" />
	<field name="field_math_ffs"                  offset="0xc.10"   size="0x0.1" access="RW" descr="" />
	<field name="field_math_xor"                  offset="0xc.11"   size="0x0.1" access="RW" descr="" />
	<field name="field_math_sub"                  offset="0xc.12"   size="0x0.1" access="RW" descr="" />
	<field name="field_math_and"                  offset="0xc.13"   size="0x0.1" access="RW" descr="" />
	<field name="gen_cqe"                         offset="0xc.14"   size="0x0.1" access="RW" descr="" />
	<field name="sq_connect"                      offset="0xc.15"   size="0x0.1" access="RW" descr="" />
	<field name="ignore_flow_level_rtc_valid"     offset="0xc.16"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_l3_audp_tunnel_to_l2"   offset="0xc.17"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_l2_to_l3_audp_tunnel"   offset="0xc.18"   size="0x0.1" access="RW" descr="" />
	<field name="cross_vhca_object"               offset="0xc.19"   size="0x0.1" access="RW" descr="" />
	<field name="stc_insert_encap"                offset="0xc.20"   size="0x0.1" access="RW" descr="" />
	<field name="reparse"                         offset="0xc.21"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_remove_macsec"          offset="0xc.22"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_add_macsec"             offset="0xc.23"   size="0x0.1" access="RW" descr="" />
	<field name="psp_decrypt"                     offset="0xc.24"   size="0x0.1" access="RW" descr="" />
	<field name="psp_encrypt"                     offset="0xc.25"   size="0x0.1" access="RW" descr="" />
	<field name="macsec_decrypt"                  offset="0xc.26"   size="0x0.1" access="RW" descr="" />
	<field name="macsec_encrypt"                  offset="0xc.27"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_remove"                 offset="0xc.28"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_insert"                 offset="0xc.29"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_l3_psp_tunnel_to_l2"    offset="0xc.30"   size="0x0.1" access="RW" descr="" />
	<field name="reformat_l2_to_l3_psp_tunnel"    offset="0xc.31"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_destination"             offset="0x10.0"   size="0x0.8" access="RW" descr="" />
	<field name="log_max_flow_counter"            offset="0x10.8"   size="0x0.8" access="RW" descr="" />
	<field name="psp_trailer"                     offset="0x10.25"  size="0x0.1" access="RW" descr="" />
	<field name="timer_timeout_notification_target" offset="0x10.26" size="0x0.1" access="RW" descr="" />
	<field name="flow_timestamp"                  offset="0x10.27"  size="0x0.1" access="RW" descr="" />
	<field name="stc_timer"                       offset="0x10.28"  size="0x0.1" access="RW" descr="" />
	<field name="icrc_calc"                       offset="0x10.29"  size="0x0.1" access="RW" descr="" />
	<field name="flow_semaphore"                  offset="0x10.30"  size="0x0.1" access="RW" descr="" />
	<field name="field_math_add"                  offset="0x10.31"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_flow"                    offset="0x14.0"   size="0x0.8" access="RW" descr="" />
	<field name="ft_field_support"                offset="0x20.0"   size="0x10.0" subnode="flow_table_fields_supported" access="RW" descr="" />
	<field name="ft_field_bitmask_support"        offset="0x30.0"   size="0x10.0" subnode="flow_table_fields_supported" access="RW" descr="" />
</node>

<node name="generic_dev_emu_capabilities"         size="0x100.0" descr="" >
	<field name="db_table_handle"                 offset="0x0.17"   size="0x0.1" access="RW" descr="" />
	<field name="db_cq_map_set_db_val"            offset="0x0.20"   size="0x0.1" access="RW" descr="" />
	<field name="native_port_num"                 offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="max_bar_per_device_type"         offset="0x0.24"   size="0x0.4" access="RW" descr="" />
	<field name="bar_1MB"                         offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="bar_32b"                         offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="bar_io"                          offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="bar_64b"                         offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="netlite_bar_layout"              offset="0x4.18"   size="0x0.1" access="RW" descr="" />
	<field name="custom_bar_layout_not_supported" offset="0x4.19"   size="0x0.1" access="RW" descr="" />
	<field name="nvme_bar_layout"                 offset="0x4.20"   size="0x0.1" access="RW" descr="" />
	<field name="virtio_blk_bar_layout"           offset="0x4.21"   size="0x0.1" access="RW" descr="" />
	<field name="virtio_net_bar_layout"           offset="0x4.22"   size="0x0.1" access="RW" descr="" />
	<field name="virtio_fs_bar_layout"            offset="0x4.23"   size="0x0.1" access="RW" descr="" />
	<field name="max_generic_device_types"        offset="0x4.24"   size="0x0.8" access="RW" descr="" />
	<field name="max_bar_regions_per_bar"         offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="max_bar_regions_per_device_type" offset="0x8.16"   size="0x0.16" access="RW" descr="" />
	<field name="vendor_specific_cap_type_support" offset="0xc.0"   size="0x0.8" enum="VSC=0x1,VSEC=0x2" access="RW" descr="" />
	<field name="max_vsc_total_size"              offset="0xc.8"    size="0x0.8" access="RW" descr="" />
	<field name="max_vsec_total_size"             offset="0xc.16"   size="0x0.16" access="RW" descr="" />
	<field name="max_num_msix_per_device"         offset="0x14.0"   size="0x0.16" access="RW" descr="" />
	<field name="log_max_bar_size"                offset="0x14.16"  size="0x0.8" access="RW" descr="" />
	<field name="log_min_bar_size"                offset="0x14.24"  size="0x0.8" access="RW" descr="" />
	<field name="max_controller_message_size"     offset="0x18.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_num_db_per_device"           offset="0x18.16"  size="0x0.16" access="RW" descr="" />
	<field name="log_max_exp_bar_size"            offset="0x1c.0"   size="0x0.8" access="RW" descr="" />
	<field name="log_min_exp_bar_size"            offset="0x1c.8"   size="0x0.8" access="RW" descr="" />
	<field name="max_managed_emulated_hosts"      offset="0x1c.16"  size="0x0.4" access="RW" descr="" />
	<field name="host_number_ready"               offset="0x1c.20"  size="0x0.1" access="RW" descr="" />
	<field name="emulated_dev_crossed_mkey_relaxed_data_offset" offset="0x1c.21" size="0x0.4" access="RW" descr="" />
	<field name="bme_valid"                       offset="0x1c.26"  size="0x0.1" access="RW" descr="" />
	<field name="always_armed_device_db"          offset="0x1c.27"  size="0x0.1" access="RW" descr="" />
	<field name="max_emulated_objects_per_vhca_id" offset="0x1c.28" size="0x0.4" access="RW" descr="" />
	<field name="bar_region_types_support_region_update_notifier" offset="0x20.0" size="0x4.0" access="RW" descr="" />
	<field name="controller_send_message_opmodes_supported" offset="0x2c.0" size="0x4.0" access="RW" descr="" />
	<field name="sw_pci_cb_api_version"           offset="0x30.0"   size="0x4.0" access="RW" descr="" />
	<field name="max_sw_pci_cb_context_mem_size"  offset="0x34.0"   size="0x4.0" access="RW" descr="" />
	<field name="max_sw_pci_cb_xro_mem_size"      offset="0x38.0"   size="0x4.0" access="RW" descr="" />
	<field name="max_sw_pci_cb_static_mem_size"   offset="0x3c.0"   size="0x4.0" access="RW" descr="" />
	<field name="bar_stateful_region_block_size"  offset="0x40.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_bar_stateful_regions_per_bar" offset="0x40.16" size="0x0.16" access="RW" descr="" />
	<field name="max_num_blocks_per_bar_stateful_region" offset="0x44.0" size="0x0.16" access="RW" descr="" />
	<field name="max_bar_stateful_regions_per_device_type" offset="0x44.16" size="0x0.16" access="RW" descr="" />
	<field name="stateful_region_base_addr_align_log" offset="0x48.0" size="0x0.6" access="RW" descr="" />
	<field name="bar_db_region_block_size"        offset="0x4c.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_bar_db_regions_per_bar"      offset="0x4c.16"  size="0x0.16" access="RW" descr="" />
	<field name="max_num_blocks_per_bar_db_region" offset="0x50.0"  size="0x0.16" access="RW" descr="" />
	<field name="max_bar_db_regions_per_device_type" offset="0x50.16" size="0x0.16" access="RW" descr="" />
	<field name="db_region_base_addr_align_log"   offset="0x54.0"   size="0x0.6" access="RW" descr="" />
	<field name="bar_msix_pba_region_block_size"  offset="0x58.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_bar_msix_pba_regions_per_bar" offset="0x58.16" size="0x0.16" access="RW" descr="" />
	<field name="max_num_blocks_per_bar_msix_pba_region" offset="0x5c.0" size="0x0.16" access="RW" descr="" />
	<field name="max_bar_msix_pba_regions_per_device_type" offset="0x5c.16" size="0x0.16" access="RW" descr="" />
	<field name="msix_pba_region_base_addr_align_log" offset="0x60.0" size="0x0.6" access="RW" descr="" />
	<field name="bar_msix_table_region_block_size" offset="0x64.0"  size="0x0.16" access="RW" descr="" />
	<field name="max_bar_msix_table_regions_per_bar" offset="0x64.16" size="0x0.16" access="RW" descr="" />
	<field name="max_num_blocks_per_bar_msix_table_region" offset="0x68.0" size="0x0.16" access="RW" descr="" />
	<field name="max_bar_msix_table_regions_per_device_type" offset="0x68.16" size="0x0.16" access="RW" descr="" />
	<field name="msix_table_region_base_addr_align_log" offset="0x6c.0" size="0x0.6" access="RW" descr="" />
	<field name="bar_sw_pci_cb_region_block_size" offset="0x70.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_bar_sw_pci_cb_regions_per_bar" offset="0x70.16" size="0x0.16" access="RW" descr="" />
	<field name="max_num_blocks_per_bar_sw_pci_cb_region" offset="0x74.0" size="0x0.16" access="RW" descr="" />
	<field name="max_bar_sw_pci_cb_regions_per_device_type" offset="0x74.16" size="0x0.16" access="RW" descr="" />
	<field name="sw_pci_cb_region_base_addr_align_log" offset="0x78.0" size="0x0.6" access="RW" descr="" />
	<field name="bar_uar_region_block_size"       offset="0x7c.0"   size="0x0.16" access="RW" descr="" />
	<field name="bar_uar_region_num_max"          offset="0x7c.16"  size="0x0.16" access="RW" descr="" />
	<field name="uar_region_block_num_max"        offset="0x80.0"   size="0x0.16" access="RW" descr="" />
	<field name="device_type_uar_region_num_max"  offset="0x80.16"  size="0x0.16" access="RW" descr="" />
	<field name="uar_region_base_addr_align_log"  offset="0x84.0"   size="0x0.6" access="RW" descr="" />
</node>

<node name="hca_caps_2"                           size="0x104.0" descr="" >
	<field name="timer_timeout_notification_sqn"  offset="0x0.0"    size="0x0.24" access="RW" descr="" />
	<field name="query_function_discovery_type"   offset="0x0.24"   size="0x0.8" access="RW" descr="" />
	<field name="discover_vhca_max"               offset="0x4.0"    size="0x0.16" access="RW" descr="" />
	<field name="stc_take_from_reg_resource_range_log_min" offset="0x4.16" size="0x0.6" access="RW" descr="" />
	<field name="packet_window_offset_max"        offset="0xc.0"    size="0x0.9" access="RW" descr="" />
	<field name="packet_window_offset_min"        offset="0xc.16"   size="0x0.9" access="RW" descr="" />
	<field name="log_reserved_qpn_max_alloc"      offset="0x10.0"   size="0x0.5" access="RW" descr="" />
	<field name="local_mng_port"                  offset="0x10.5"   size="0x0.1" access="RW" descr="" />
	<field name="local_eswitch"                   offset="0x10.6"   size="0x0.1" access="RW" descr="" />
	<field name="umr_log_entity_size_5"           offset="0x10.7"   size="0x0.1" access="RW" descr="" />
	<field name="log_reserved_qpn_granularity"    offset="0x10.8"   size="0x0.5" access="RW" descr="" />
	<field name="query_vuid"                      offset="0x10.13"  size="0x0.1" access="RW" descr="" />
	<field name="introspection_mkey_access_allowed" offset="0x10.14" size="0x0.1" access="RW" descr="" />
	<field name="pcc_cqe_little_endian"           offset="0x10.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_num_reserved_qpn"        offset="0x10.16"  size="0x0.5" access="RW" descr="" />
	<field name="enh_eth_striding_wq"             offset="0x10.21"  size="0x0.1" access="RW" descr="" />
	<field name="fw_cpu_monitoring"               offset="0x10.22"  size="0x0.1" access="RW" descr="" />
	<field name="dp_ordering_force"               offset="0x10.23"  size="0x0.1" access="RW" descr="" />
	<field name="max_num_prog_sample_field"       offset="0x10.24"  size="0x0.5" access="RW" descr="" />
	<field name="cq_with_emulated_dev_eq"         offset="0x10.29"  size="0x0.1" access="RW" descr="" />
	<field name="force_multi_prio_sq"             offset="0x10.30"  size="0x0.1" access="RW" descr="" />
	<field name="migratable"                      offset="0x10.31"  size="0x0.1" access="RW" descr="" />
	<field name="max_reformat_remove_offset"      offset="0x14.0"   size="0x0.8" access="RW" descr="" />
	<field name="max_reformat_remove_size"        offset="0x14.8"   size="0x0.8" access="RW" descr="" />
	<field name="max_reformat_insert_offset"      offset="0x14.16"  size="0x0.8" access="RW" descr="" />
	<field name="max_reformat_insert_size"        offset="0x14.24"  size="0x0.8" access="RW" descr="" />
	<field name="log_max_conn_track_offload"      offset="0x18.0"   size="0x0.5" access="RW" descr="" />
	<field name="timer_timeout_notification_sqn_valid" offset="0x18.5" size="0x0.1" access="RW" descr="" />
	<field name="migration_state"                 offset="0x18.6"   size="0x0.1" access="RW" descr="" />
	<field name="multiplane"                      offset="0x18.7"   size="0x0.1" access="RW" descr="" />
	<field name="log_conn_track_max_alloc"        offset="0x18.8"   size="0x0.5" access="RW" descr="" />
	<field name="sf_eq_usage"                     offset="0x18.13"  size="0x0.1" enum="MINIMAL_USE=0x0,UNLIMITED=0x1" access="RW" descr="" />
	<field name="multiplane_sq"                   offset="0x18.14"  size="0x0.1" access="RW" descr="" />
	<field name="migration_in_chunks"             offset="0x18.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_conn_track_granularity"      offset="0x18.16"  size="0x0.5" access="RW" descr="" />
	<field name="multiplane_qp_ud"                offset="0x18.21"  size="0x0.1" access="RW" descr="" />
	<field name="migration_tracking_state"        offset="0x18.22"  size="0x0.1" access="RW" descr="" />
	<field name="migration_multi_load"            offset="0x18.23"  size="0x0.1" access="RW" descr="" />
	<field name="log_min_stride_wqe_sz"           offset="0x18.24"  size="0x0.5" access="RW" descr="" />
	<field name="bsf_v2"                          offset="0x18.29"  size="0x0.1" access="RW" descr="" />
	<field name="non_tunnel_reformat"             offset="0x18.30"  size="0x0.1" access="RW" descr="" />
	<field name="multi_sl_qp"                     offset="0x18.31"  size="0x0.1" access="RW" descr="" />
	<field name="cross_vhca_object_to_object_supported" offset="0x1c.0" size="0x4.0" enum="local_cq_to_remote_dpa_umem=0x1,local_sq_to_remote_dpa_umem=0x2,local_rq_to_remote_dpa_umem=0x4,local_qp_to_remote_dpa_umem=0x8,local_cq_to_remote_dpa_thread=0x10,local_nvme_sq_be_remote_nvme_sq=0x20,local_dpa_window_to_remote_pd=0x40,local_dpa_outbox_to_remote_uar=0x80,local_mkey_to_remote_mkey=0x100,local_cq_to_remote_emulated_dev_eq=0x200,Local_stc_to_remote_tir=0x400,Local_stc_to_remote_flow_table=0x800,Local_rtc_to_remote_flow_table=0x1000,Local_flow_table_to_remote_rtc=0x2000,local_flow_table_rtc_vld_to_remote_flow_table_miss=0x4000,local_cq_to_remote_dpa_uar=0x8000,local_sq_to_remote_dpa_uar=0x10000,local_rq_to_remote_dpa_uar=0x20000,local_qp_to_remote_dpa_uar=0x40000,local_flow_table_to_remote_flow_table_miss=0x80000,local_flow_table_root_to_remote_flow_table=0x100000,local_decrypt_action_to_remote_prog_master_key=0x200000" access="RW" descr="" />
	<field name="allowed_object_for_other_vhca_access" offset="0x20.0" size="0x8.0" subnode="uint64" enum="PD=0x1,UAR=0x2,MKEY=0x4,UMEM=0x8,EQ=0x10,NVME_SQ=0x80,TIR=0x100,FLOW_TABLE=0x200,RTC=0x400,EMULATED_DEV_EQ=0x800,PROG_MASTER_KEY=0x1000,DPA_THREAD=0x800,DPA_UAR=0x1000" access="RW" descr="" />
	<field name="introspection_mkey"              offset="0x28.0"   size="0x4.0" access="RW" descr="" />
	<field name="log_ec_mmo_max_dst"              offset="0x2c.0"   size="0x0.5" access="RW" descr="" />
	<field name="multiplane_qp_rts2rts"           offset="0x2c.6"   size="0x0.1" access="RW" descr="" />
	<field name="query_function_discovery"        offset="0x2c.7"   size="0x0.1" access="RW" descr="" />
	<field name="log_ec_mmo_max_src"              offset="0x2c.8"   size="0x0.5" access="RW" descr="" />
	<field name="mp_plane_down_react"             offset="0x2c.13"  size="0x0.1" access="RW" descr="" />
	<field name="mp_occupancy_based_select"       offset="0x2c.14"  size="0x0.1" access="RW" descr="" />
	<field name="pcc_ccmad_probe_prio_set"        offset="0x2c.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_ec_mmo_max_size"             offset="0x2c.16"  size="0x0.5" access="RW" descr="" />
	<field name="local_mng_port_valid"            offset="0x2c.21"  size="0x0.1" access="RW" descr="" />
	<field name="hairpin_data_buffer_locked"      offset="0x2c.22"  size="0x0.1" access="RW" descr="" />
	<field name="hairpin_sq_wq_in_host_mem"       offset="0x2c.23"  size="0x0.1" access="RW" descr="" />
	<field name="hairpin_sq_wqe_bb_size"          offset="0x2c.24"  size="0x0.5" access="RW" descr="" />
	<field name="driver_version_change_event"     offset="0x2c.29"  size="0x0.1" access="RW" descr="" />
	<field name="sync_driver_version"             offset="0x2c.30"  size="0x0.1" access="RW" descr="" />
	<field name="ec_mmo_qp"                       offset="0x2c.31"  size="0x0.1" access="RW" descr="" />
	<field name="sync_driver_actions"             offset="0x30.0"   size="0x4.0" access="RW" descr="" />
	<field name="execute_aso_type"                offset="0x34.0"   size="0x0.16" enum="IPSEC=0x1,CONN_TRACK=0x2,FLOW_METER=0x4,FLOW_HIT=0x10,MACSEC=0x20,FLOW_ENTROPY=0x80,QUEUE_MNG=0x100,URISC_MEM=0x200,FLOW_CRYPTO=0x800,PASO_STATE=0x1000,FIFO_ASO=0x2000,COUNTER_ASO=0x8000" access="RW" descr="" />
	<field name="min_mkey_log_entity_size"        offset="0x34.16"  size="0x0.5" access="RW" descr="" />
	<field name="format_select_dw_8_6_ext"        offset="0x34.21"  size="0x0.1" access="RW" descr="" />
	<field name="provider_id_ex_valid"            offset="0x34.22"  size="0x0.1" access="RW" descr="" />
	<field name="memory_slow_release"             offset="0x34.23"  size="0x0.1" access="RW" descr="" />
	<field name="flow_table_type_2_type"          offset="0x34.24"  size="0x0.8" enum="NIC_RX_2_NIC_RX_RDMA=0x1,NIC_TX_RDNA_2_NIC_TX=0x2,NIC_TX_2_FDB=0x4" access="RW" descr="" />
	<field name="general_obj_types_127_64"        offset="0x38.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="repeated_mkey_v2"                offset="0x40.0"   size="0x4.0" access="RW" descr="" />
	<field name="reserved_gid_index"              offset="0x44.0"   size="0x0.16" access="RW" descr="" />
	<field name="sw_vhca_id"                      offset="0x44.16"  size="0x0.14" access="RW" descr="" />
	<field name="sw_vhca_id_valid"                offset="0x44.30"  size="0x0.1" access="RW" descr="" />
	<field name="reserved_gid_index_valid"        offset="0x44.31"  size="0x0.1" access="RW" descr="" />
	<field name="flow_counter_bulk_log_granularity" offset="0x48.0" size="0x0.5" access="RW" descr="" />
	<field name="flow_counter_bulk_log_max_alloc" offset="0x48.8"   size="0x0.5" access="RW" descr="" />
	<field name="ts_cqe_metadata_size2wqe_counter" offset="0x48.16" size="0x0.5" access="RW" descr="" />
	<field name="log_max_channel_service_connection" offset="0x48.24" size="0x0.5" access="RW" descr="" />
	<field name="format_select_dw_outer_first_mpls_over_udp" offset="0x4c.0" size="0x0.8" access="RW" descr="" />
	<field name="format_select_dw_outer_first_mpls_over_gre" offset="0x4c.8" size="0x0.8" access="RW" descr="" />
	<field name="format_select_dw_geneve_tlv_option_0" offset="0x4c.16" size="0x0.8" access="RW" descr="" />
	<field name="format_select_dw_mpls_over_x_cw" offset="0x4c.24"  size="0x0.8" access="RW" descr="" />
	<field name="format_select_dw_gtpu_first_ext_dw_0" offset="0x50.0" size="0x0.8" access="RW" descr="" />
	<field name="format_select_dw_gtpu_dw_2"      offset="0x50.8"   size="0x0.8" access="RW" descr="" />
	<field name="format_select_dw_gtpu_dw_1"      offset="0x50.16"  size="0x0.8" access="RW" descr="" />
	<field name="format_select_dw_gtpu_dw_0"      offset="0x50.24"  size="0x0.8" access="RW" descr="" />
	<field name="generate_wqe_type"               offset="0x54.0"   size="0x4.0" enum="FLOW_UPDATE=0x2" access="RW" descr="" />
	<field name="log_max_rq_hairpin_data_buffer_locked_size" offset="0x58.0" size="0x0.5" access="RW" descr="" />
	<field name="log_max_total_hairpin_data_buffer_locked_size" offset="0x58.8" size="0x0.5" access="RW" descr="" />
	<field name="max_enh_strwq_supported_profile" offset="0x58.16"  size="0x0.16" access="RW" descr="" />
	<field name="enh_strwq_max_tailroom"          offset="0x5c.0"   size="0x0.8" access="RW" descr="" />
	<field name="enh_strwq_max_headroom"          offset="0x5c.8"   size="0x0.8" access="RW" descr="" />
	<field name="enh_strwq_max_log_page_size"     offset="0x5c.16"  size="0x0.5" access="RW" descr="" />
	<field name="pcc_np_config_handover_en"       offset="0x5c.21"  size="0x0.1" access="RW" descr="" />
	<field name="match_select_ib_l4_ver"          offset="0x5c.22"  size="0x0.2" enum="IB_L4_V1=0x0,IB_L4_V2=0x1,IB_L4_V3=0x3" access="RW" descr="" />
	<field name="log_max_send_dbr_less_qp_sq"     offset="0x5c.24"  size="0x0.5" access="RW" descr="" />
	<field name="send_dbr_mode_no_dbr_ext"        offset="0x5c.30"  size="0x0.1" access="RW" descr="" />
	<field name="send_dbr_mode_no_dbr_int"        offset="0x5c.31"  size="0x0.1" access="RW" descr="" />
	<field name="migration_tag_version_0_eq"      offset="0x60.0"   size="0x10.0" low_bound="0" high_bound="3" access="RW" descr="" />
	<field name="ec_vf_base_vport_number"         offset="0x70.0"   size="0x0.16" access="RW" descr="" />
	<field name="min_mkey_log_entity_size_fixed_buffer" offset="0x70.16" size="0x0.5" access="RW" descr="" />
	<field name="log_max_hairpin_wqe_num"         offset="0x70.24"  size="0x0.5" access="RW" descr="" />
	<field name="max_rqt_vhca_id"                 offset="0x74.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_mkey_log_entity_size_mtt"    offset="0x74.16"  size="0x0.6" access="RW" descr="" />
	<field name="max_mkey_log_entity_size_fixed_buffer" offset="0x74.24" size="0x0.6" access="RW" descr="" />
	<field name="mkey_by_name_reserve_base"       offset="0x78.0"   size="0x0.24" access="RW" descr="" />
	<field name="mkey_by_name_reserve_log_size"   offset="0x78.24"  size="0x0.6" access="RW" descr="" />
	<field name="mkey_by_name_reserve"            offset="0x78.31"  size="0x0.1" access="RW" descr="" />
	<field name="max_pcc_cq_table_size"           offset="0x7c.0"   size="0x0.8" access="RW" descr="" />
	<field name="num_pcc_backup_process"          offset="0x7c.8"   size="0x0.4" access="RW" descr="" />
	<field name="pcc_np_multi_probe_type"         offset="0x7c.12"  size="0x0.1" access="RW" descr="" />
	<field name="pcc_ccmad_custom"                offset="0x7c.13"  size="0x0.1" access="RW" descr="" />
	<field name="pcc_probe_packet"                offset="0x7c.14"  size="0x0.1" access="RW" descr="" />
	<field name="pcc_ifa2"                        offset="0x7c.15"  size="0x0.1" access="RW" descr="" />
	<field name="log_max_emu_db_size"             offset="0x7c.16"  size="0x0.3" access="RW" descr="" />
	<field name="log_min_emu_db_size"             offset="0x7c.20"  size="0x0.3" access="RW" descr="" />
	<field name="log_max_emu_stride_size"         offset="0x7c.24"  size="0x0.4" access="RW" descr="" />
	<field name="log_min_emu_stride_size"         offset="0x7c.28"  size="0x0.4" access="RW" descr="" />
	<field name="return_reg_id"                   offset="0x80.0"   size="0x0.16" enum="REG_C_0=0x1,REG_C_1=0x2,REG_C_2=0x4,REG_C_3=0x8,REG_C_4=0x10,REG_C_5=0x20,REG_C_6=0x40,REG_C_7=0x80,REG_C_8=0x100,REG_C_9=0x200,REG_C_10=0x400,REG_C_11=0x800,REG_C_12=0x1000,REG_C_13=0x2000,REG_C_14=0x4000,REG_C_15=0x8000" access="RW" descr="" />
	<field name="max_pcc_np_queues"               offset="0x80.16"  size="0x0.8" access="RW" descr="" />
	<field name="pcc_num_probe_slot"              offset="0x80.24"  size="0x0.3" access="RW" descr="" />
	<field name="rdma_telemetry"                  offset="0x80.27"  size="0x0.1" access="RW" descr="" />
	<field name="aux_task_service_handover_en"    offset="0x80.28"  size="0x0.1" access="RW" descr="" />
	<field name="postpone_connected_qp_timeout"   offset="0x80.29"  size="0x0.1" access="RW" descr="" />
	<field name="min_mkey_log_entity_size_fixed_buffer_valid" offset="0x80.30" size="0x0.1" access="RW" descr="" />
	<field name="cqc_create_armed"                offset="0x80.31"  size="0x0.1" access="RW" descr="" />
	<field name="flow_table_hash_type"            offset="0x84.0"   size="0x0.4" access="RW" descr="" />
	<field name="encap_entropy_hash_type"         offset="0x84.4"   size="0x0.4" enum="INNER_CRC=0x0" access="RW" descr="" />
	<field name="postpone_connected_qp_timeout_max_num_address" offset="0x84.8" size="0x0.8" access="RW" descr="" />
	<field name="gen_cqe_reg_count"               offset="0x84.16"  size="0x0.6" access="RW" descr="" />
	<field name="gen_cqe_start_reg"               offset="0x84.24"  size="0x0.6" access="RW" descr="" />
	<field name="max_num_eqs_24b"                 offset="0x88.0"   size="0x0.24" access="RW" descr="" />
	<field name="dpu_cache_invalidate_mmo_log_max_size" offset="0x88.24" size="0x0.5" access="RW" descr="" />
	<field name="destination_nop"                 offset="0x8c.0"   size="0x0.1" access="RW" descr="" />
	<field name="counter_aso_num_log_max"         offset="0x8c.8"   size="0x0.6" access="RW" descr="" />
	<field name="set_attestation_evidence"        offset="0x8c.14"  size="0x0.1" access="RW" descr="" />
	<field name="get_attestation_nonce"           offset="0x8c.15"  size="0x0.1" access="RW" descr="" />
	<field name="pcc_ccmad_custom_max_size"       offset="0x8c.16"  size="0x0.8" access="RW" descr="" />
	<field name="rdma_telemetry_max_num_vport_range" offset="0x8c.24" size="0x0.4" access="RW" descr="" />
	<field name="pcc_steering_log_update_wq_size" offset="0x8c.28"  size="0x0.3" access="RW" descr="" />
	<field name="pcc_steering_ext"                offset="0x8c.31"  size="0x0.1" access="RW" descr="" />
	<field name="migration_tag_version_0_geq"     offset="0x90.0"   size="0x10.0" low_bound="0" high_bound="3" access="RW" descr="" />
	<field name="rdma_telemetry_notification_type" offset="0xa0.0"  size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="tool_partial_cap"                offset="0xa8.0"   size="0x4.0" access="RW" descr="" />
	<field name="aso32_take_from_reg"             offset="0xac.0"   size="0x0.16" access="RW" descr="" />
	<field name="aux_task_service_max_num"        offset="0xac.16"  size="0x0.16" access="RW" descr="" />
	<field name="aux_task_service_min_resp_wq"    offset="0xb0.0"   size="0x0.8" access="RW" descr="" />
	<field name="aux_task_service_log_max_rbs"    offset="0xb0.8"   size="0x0.8" access="RW" descr="" />
	<field name="aux_task_service_profile"        offset="0xb0.16"  size="0x0.16" access="RW" descr="" />
	<field name="flow_entropy_aso_granularity"    offset="0xb4.0"   size="0x0.5" access="RW" descr="" />
	<field name="proxy_cmd_tunnel_profile"        offset="0xb4.8"   size="0x0.8" enum="RETX_1=0x1,ALL_CMDS=0x2,RETX_2=0x4" access="RW" descr="" />
	<field name="conn_track_aso_32_num_log_max"   offset="0xb4.16"  size="0x0.6" access="RW" descr="" />
	<field name="load_balance_id"                 offset="0xb4.24"  size="0x0.4" access="RW" descr="" />
	<field name="delegate_vhca_management_profiles" offset="0xb8.0" size="0x0.16" access="RW" descr="" />
	<field name="counter_aso_granularity"         offset="0xb8.16"  size="0x0.5" access="RW" descr="" />
	<field name="flow_crypto_take_from_reg"       offset="0xb8.22"  size="0x0.1" access="RW" descr="" />
	<field name="ft_vport_mode_vhca_id"           offset="0xb8.23"  size="0x0.1" access="RW" descr="" />
	<field name="counter_aso_index_access"        offset="0xb8.24"  size="0x0.1" access="RW" descr="" />
	<field name="flow_semaphore_take_from_reg"    offset="0xb8.25"  size="0x0.1" access="RW" descr="" />
	<field name="timer_take_from_reg"             offset="0xb8.26"  size="0x0.1" access="RW" descr="" />
	<field name="lag_per_mp_group"                offset="0xb8.27"  size="0x0.1" access="RW" descr="" />
	<field name="aso32_take_from_reg_pair_id_valid" offset="0xb8.28" size="0x0.1" access="RW" descr="" />
	<field name="function_id_type_vhca_id"        offset="0xb8.29"  size="0x0.1" access="RW" descr="" />
	<field name="ingress_egress_esw_vport_connect" offset="0xb8.30" size="0x0.1" access="RW" descr="" />
	<field name="query_adjacent_functions_id"     offset="0xb8.31"  size="0x0.1" access="RW" descr="" />
	<field name="delegate_vhca_max"               offset="0xbc.0"   size="0x0.16" access="RW" descr="" />
	<field name="delegated_vhca_max"              offset="0xbc.16"  size="0x0.16" access="RW" descr="" />
	<field name="delegate_function_type"          offset="0xc0.0"   size="0x0.8" access="RW" descr="" />
	<field name="flow_entropy_aso_32_alloc_log_max" offset="0xc0.8" size="0x0.6" access="RW" descr="" />
	<field name="conn_track_aso_32_alloc_log_max" offset="0xc0.16"  size="0x0.6" access="RW" descr="" />
	<field name="flow_hit_aso_32_alloc_log_max"   offset="0xc0.24"  size="0x0.6" access="RW" descr="" />
	<field name="execute_aso_32_type"             offset="0xc4.0"   size="0x0.16" access="RW" descr="" />
	<field name="flow_entropy_aso_32_num_log_max" offset="0xc4.16"  size="0x0.6" access="RW" descr="" />
	<field name="flow_hit_aso_32_num_log_max"     offset="0xc4.24"  size="0x0.6" access="RW" descr="" />
	<field name="fifo_access_aso_opc_mod"         offset="0xc8.0"   size="0x0.8" access="RW" descr="" />
	<field name="urisc_mem_aso_granularity"       offset="0xc8.8"   size="0x0.5" access="RW" descr="" />
	<field name="urisc_mem_aso_32_alloc_log_max"  offset="0xc8.16"  size="0x0.6" access="RW" descr="" />
	<field name="urisc_mem_aso_32_num_log_max"    offset="0xc8.24"  size="0x0.6" access="RW" descr="" />
	<field name="urisc_mem_aso_instruction"       offset="0xcc.0"   size="0x4.0" access="RW" descr="" />
	<field name="aso32_take_from_reg_pair_id"     offset="0xd0.0"   size="0x0.5" access="RW" descr="" />
	<field name="fifo_aso_granularity"            offset="0xd0.8"   size="0x0.5" access="RW" descr="" />
	<field name="fifo_aso_32_alloc_log_max"       offset="0xd0.16"  size="0x0.6" access="RW" descr="" />
	<field name="fifo_aso_32_num_log_max"         offset="0xd0.24"  size="0x0.6" access="RW" descr="" />
	<field name="fifo_aso_ctrl_tail_size"         offset="0xd4.0"   size="0x0.5" access="RW" descr="" />
	<field name="fifo_aso_ctrl_tail_offset"       offset="0xd4.8"   size="0x0.5" access="RW" descr="" />
	<field name="fifo_aso_ctrl_head_size"         offset="0xd4.16"  size="0x0.5" access="RW" descr="" />
	<field name="fifo_aso_ctrl_head_offset"       offset="0xd4.24"  size="0x0.5" access="RW" descr="" />
	<field name="return_reg_id_47_16"             offset="0xd8.0"   size="0x4.0" enum="REG_C_16=0x1,REG_C_17=0x2,REG_C_18=0x4,REG_C_19=0x8,REG_C_20=0x10,REG_C_21=0x20,REG_C_22=0x40,REG_C_23=0x80,REG_C_24=0x100,REG_C_25=0x200,REG_C_26=0x400,REG_C_27=0x800,REG_C_28=0x1000,REG_C_29=0x2000,REG_C_30=0x4000,REG_C_31=0x8000,REG_C_32=0x10000,REG_C_33=0x20000,REG_C_34=0x40000,REG_C_35=0x80000,REG_C_36=0x100000,REG_C_37=0x200000,REG_C_38=0x400000,REG_C_39=0x800000,REG_C_40=0x1000000,REG_C_41=0x2000000,REG_C_42=0x4000000,REG_C_43=0x8000000,REG_C_44=0x10000000,REG_C_45=0x20000000,REG_C_46=0x40000000,REG_C_47=0x80000000" access="RW" descr="" />
	<field name="queue_mng_aso_granularity"       offset="0xdc.0"   size="0x0.5" access="RW" descr="" />
	<field name="queue_mng_aso_32_alloc_log_max"  offset="0xdc.8"   size="0x0.6" access="RW" descr="" />
	<field name="queue_mng_aso_32_num_log_max"    offset="0xdc.16"  size="0x0.6" access="RW" descr="" />
	<field name="timer_stop_value_base_shift"     offset="0xdc.24"  size="0x0.4" access="RW" descr="" />
	<field name="rtt_timestamp_format"            offset="0xdc.28"  size="0x0.4" enum="RP_RTT_REQUEST_TX=0x1,NP_RTT_REQUEST_RX=0x2,NP_RTT_RESPONSE_TX=0x4,RP_RTT_RESPONSE_RX=0x8" access="RW" descr="" />
	<field name="timer_granularity"               offset="0xe0.0"   size="0x0.5" access="RW" descr="" />
	<field name="timer_alloc_log_max"             offset="0xe0.8"   size="0x0.6" access="RW" descr="" />
	<field name="timer_num_log_max"               offset="0xe0.16"  size="0x0.6" access="RW" descr="" />
	<field name="ria_tag_size_max"                offset="0xe0.24"  size="0x0.8" access="RW" descr="" />
	<field name="pcc_probe_metadata"              offset="0xe4.0"   size="0x0.16" access="RW" descr="" />
	<field name="flow_wqe_post_reg_pair_num_max"  offset="0xe4.16"  size="0x0.8" access="RW" descr="" />
	<field name="ria_num_log_max"                 offset="0xe4.24"  size="0x0.6" access="RW" descr="" />
	<field name="ria_reg_id_pair"                 offset="0xe8.0"   size="0x4.0" access="RW" descr="" />
	<field name="flow_semaphore_granularity"      offset="0xec.0"   size="0x0.5" access="RW" descr="" />
	<field name="flow_semaphore_alloc_log_max"    offset="0xec.8"   size="0x0.6" access="RW" descr="" />
	<field name="flow_semaphore_num_log_max"      offset="0xec.16"  size="0x0.6" access="RW" descr="" />
	<field name="counter_aso_alloc_log_max"       offset="0xec.24"  size="0x0.6" access="RW" descr="" />
	<field name="ria_resource_id_range_max"       offset="0xf0.0"   size="0x4.0" access="RW" descr="" />
	<field name="flow_wqe_post_reg_id_pair"       offset="0xf4.0"   size="0x4.0" access="RW" descr="" />
	<field name="packet_window_anchor"            offset="0xf8.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="vhca_ctrl_full_num_max"          offset="0x100.0"  size="0x4.0" access="RW" descr="" />
</node>

<node name="header_modify_cap_properties"         size="0x80.0" descr="" >
	<field name="set_action_field_support"        offset="0x0.0"    size="0x10.0" subnode="flow_table_fields_supported" access="RW" descr="" />
	<field name="set_action_field_support_2"      offset="0x10.0"   size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="add_action_field_support"        offset="0x20.0"   size="0x10.0" subnode="flow_table_fields_supported" access="RW" descr="" />
	<field name="add_action_field_support_2"      offset="0x30.0"   size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="action_src_field_support"        offset="0x40.0"   size="0x10.0" subnode="flow_table_fields_supported" access="RW" descr="" />
	<field name="action_src_field_support_2"      offset="0x50.0"   size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
</node>

<node name="hotplug_capabilities"                 size="0x100.0" descr="" >
	<field name="max_hotplug_devices"             offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="log_max_bar_size"                offset="0x0.8"    size="0x0.8" access="RW" descr="" />
	<field name="hotplug_device_types_supported"  offset="0x0.16"   size="0x0.16" enum="NVME=0x1,VIRTIO_NET=0x2,VIRTIO_BLK=0x4,VIRTIO_FS=0x10,UPT=0x20,GENERIC_PCI_DEVICE=0x40,TLP=0x80" access="RW" descr="" />
	<field name="max_total_vfs"                   offset="0x4.0"    size="0x0.16" access="RW" descr="" />
	<field name="dsp_index_info"                  offset="0x4.27"   size="0x0.1" access="RW" descr="" />
	<field name="dsp_index_ready"                 offset="0x4.28"   size="0x0.1" access="RW" descr="" />
	<field name="pci_hotplug_state_info"          offset="0x4.29"   size="0x0.1" access="RW" descr="" />
	<field name="virtio_transitional_device_hotplug" offset="0x4.30" size="0x0.1" access="RW" descr="" />
	<field name="pci_hotplug_state_change"        offset="0x4.31"   size="0x0.1" access="RW" descr="" />
	<field name="max_num_hotplug_pt_function"     offset="0x8.0"    size="0x0.8" access="RW" descr="" />
	<field name="max_num_hotplug_pt_special_region" offset="0x8.16" size="0x0.16" access="RW" descr="" />
	<field name="hot_plug_unplug_host_awareness_device_types_supported" offset="0xc.0" size="0x0.16" access="RW" descr="" />
	<field name="hotplug_power_off_device_types_supported" offset="0xc.16" size="0x0.16" access="RW" descr="" />
	<field name="hot_plug_unplug_host_aware_ab_device_types_supported" offset="0x10.0" size="0x0.16" access="RW" descr="" />
	<field name="hotplug_sriov_device_types_supported" offset="0x10.16" size="0x0.16" access="RW" descr="" />
	<field name="emu_max_dynamic_vfs"             offset="0x14.0"   size="0x4.0" access="RW" descr="" />
	<field name="emu_max_first_vf_offset"         offset="0x18.0"   size="0x0.16" access="RW" descr="" />
	<field name="emu_max_vf_stride"               offset="0x18.16"  size="0x0.8" access="RW" descr="" />
</node>

<node name="ipsec_cap"                            size="0x100.0" descr="" >
	<field name="log_max_ipsec_offload"           offset="0x0.16"   size="0x0.5" access="RW" descr="" />
	<field name="ipsec_crypto_esp_aes_gcm_128_decrypt" offset="0x0.25" size="0x0.1" access="RW" descr="" />
	<field name="ipsec_crypto_esp_aes_gcm_256_decrypt" offset="0x0.26" size="0x0.1" access="RW" descr="" />
	<field name="ipsec_crypto_esp_aes_gcm_128_encrypt" offset="0x0.27" size="0x0.1" access="RW" descr="" />
	<field name="ipsec_crypto_esp_aes_gcm_256_encrypt" offset="0x0.28" size="0x0.1" access="RW" descr="" />
	<field name="ipsec_esn"                       offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="ipsec_crypto_offload"            offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="ipsec_full_offload"              offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="log_ipsec_granularity"           offset="0x4.0"    size="0x0.5" access="RW" descr="" />
	<field name="log_ipsec_max_alloc"             offset="0x4.8"    size="0x0.5" access="RW" descr="" />
	<field name="max_log_ipsec_full_replay_window" offset="0x4.16"  size="0x0.8" access="RW" descr="" />
	<field name="min_log_ipsec_full_replay_window" offset="0x4.24"  size="0x0.8" access="RW" descr="" />
	<field name="ipsec_aso_32_num_log_max"        offset="0x8.16"   size="0x0.6" access="RO" descr="" />
	<field name="ipsec_aso_32_alloc_log_max"      offset="0x8.24"   size="0x0.6" access="RO" descr="" />
</node>

<node name="macsec_cap"                           size="0x100.0" descr="" >
	<field name="log_max_macsec_offload"          offset="0x0.16"   size="0x0.5" access="RW" descr="" />
	<field name="macsec_crypto_esp_aes_gcm_128_decrypt" offset="0x0.25" size="0x0.1" access="RW" descr="" />
	<field name="macsec_crypto_esp_aes_gcm_256_decrypt" offset="0x0.26" size="0x0.1" access="RW" descr="" />
	<field name="macsec_crypto_esp_aes_gcm_128_encrypt" offset="0x0.27" size="0x0.1" access="RW" descr="" />
	<field name="macsec_crypto_esp_aes_gcm_256_encrypt" offset="0x0.28" size="0x0.1" access="RW" descr="" />
	<field name="macsec_epn"                      offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="macsec_alloc_log_granularity"    offset="0x4.0"    size="0x0.5" access="RW" descr="" />
	<field name="macsec_alloc_log_max"            offset="0x4.8"    size="0x0.5" access="RW" descr="" />
	<field name="max_log_macsec_full_replay_window" offset="0x4.16" size="0x0.8" access="RW" descr="" />
	<field name="min_log_macsec_full_replay_window" offset="0x4.24" size="0x0.8" access="RW" descr="" />
</node>

<node name="nvmeotcp_cap"                         size="0x100.0" descr="" >
	<field name="version"                         offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="crc_tx"                          offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="crc_rx"                          offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="zerocopy"                        offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_nvmeotcp_tag_buffer_size" offset="0x4.0"   size="0x0.5" access="RW" descr="" />
	<field name="log_max_nvmeotcp_tag_buffer_table" offset="0x4.8"  size="0x0.5" access="RW" descr="" />
</node>

<node name="nvmf_cap"                             size="0x100.0" descr="" >
	<field name="log_max_namespace_per_xrq"       offset="0x0.0"    size="0x0.5" access="RW" descr="" />
	<field name="passthrough_sqe_rw_service"      offset="0x0.7"    size="0x0.1" access="RW" descr="" />
	<field name="log_max_cmd_timeout"             offset="0x0.8"    size="0x0.5" access="RW" descr="" />
	<field name="partial_write_cache"             offset="0x0.13"   size="0x0.1" access="RW" descr="" />
	<field name="report_error_origin"             offset="0x0.15"   size="0x0.1" access="RW" descr="" />
	<field name="log_min_cmd_timeout"             offset="0x0.16"   size="0x0.5" access="RW" descr="" />
	<field name="last_req_latency"                offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="current_q_depth"                 offset="0x0.23"   size="0x0.1" access="RW" descr="" />
	<field name="log_max_frontend_nsid"           offset="0x0.24"   size="0x0.5" access="RW" descr="" />
	<field name="qp_last_nvme_cqe_reached"        offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="nvmf_stats_report_back"          offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="release_xrq_error"               offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="write_offload_rc"                offset="0x4.1"    size="0x0.1" access="RW" descr="" />
	<field name="read_offload_rc"                 offset="0x4.2"    size="0x0.1" access="RW" descr="" />
	<field name="read_write_offload_rc"           offset="0x4.3"    size="0x0.1" access="RW" descr="" />
	<field name="read_write_flush_offload_rc"     offset="0x4.4"    size="0x0.1" access="RW" descr="" />
	<field name="frontend_namespace_context"      offset="0x4.5"    size="0x0.1" access="RW" descr="" />
	<field name="cmd_unknown_namespace_cnt"       offset="0x4.6"    size="0x0.1" access="RW" descr="" />
	<field name="log_min_staging_buffer_size"     offset="0x4.8"    size="0x0.5" access="RW" descr="" />
	<field name="log_max_staging_buffer_size"     offset="0x4.16"   size="0x0.5" access="RW" descr="" />
	<field name="write_offload_dc"                offset="0x4.22"   size="0x0.1" access="RW" descr="" />
	<field name="read_offload_dc"                 offset="0x4.23"   size="0x0.1" access="RW" descr="" />
	<field name="read_write_offload_dc"           offset="0x4.24"   size="0x0.1" access="RW" descr="" />
	<field name="read_write_flush_offload_dc"     offset="0x4.25"   size="0x0.1" access="RW" descr="" />
	<field name="max_icdoff"                      offset="0x8.0"    size="0x0.8" access="RW" descr="" />
	<field name="log_max_backend_controller_per_xrq" offset="0x8.8" size="0x0.5" access="RW" descr="" />
	<field name="log_max_backend_controller"      offset="0x8.16"   size="0x0.5" access="RW" descr="" />
	<field name="log_max_io_size"                 offset="0x8.24"   size="0x0.5" access="RW" descr="" />
	<field name="log_min_queue_size"              offset="0xc.0"    size="0x0.5" access="RW" descr="" />
	<field name="log_max_queue_size"              offset="0xc.8"    size="0x0.5" access="RW" descr="" />
	<field name="max_lba_metadata_size"           offset="0xc.16"   size="0x0.16" access="RW" descr="" />
	<field name="min_ioccsz"                      offset="0x10.0"   size="0x4.0" access="RW" descr="" />
	<field name="max_ioccsz"                      offset="0x14.0"   size="0x4.0" access="RW" descr="" />
	<field name="nvmf_error_message_size"         offset="0x18.0"   size="0x0.4" access="RW" descr="" />
	<field name="nvmf_error_reporting"            offset="0x18.4"   size="0x0.1" access="RW" descr="" />
	<field name="lossless_error_report"           offset="0x18.5"   size="0x0.1" access="RW" descr="" />
	<field name="nvmf_error_filters"              offset="0x18.16"  size="0x0.16" enum="report_CC_check_originated_errors=0x1,report_disk_originated_errors_with_more_bit=0x2,report_disk_originated_errors_without_more_bit=0x4,report_good_disk_completions=0x8" access="RW" descr="" />
	<field name="log_max_metadata_size"           offset="0x1c.0"   size="0x0.5" access="RW" descr="" />
	<field name="log_max_num_pacers_per_port"     offset="0x1c.8"   size="0x0.4" access="RW" descr="" />
	<field name="min_iorcsz"                      offset="0x20.0"   size="0x4.0" access="RW" descr="" />
	<field name="max_iorcsz"                      offset="0x24.0"   size="0x4.0" access="RW" descr="" />
</node>

<node name="odp_cap"                              size="0x100.0" descr="" >
	<field name="transport_page_fault_scheme_cap" offset="0x0.0"    size="0x40.0" subnode="odp_scheme_cap" access="RW" descr="" />
	<field name="memory_page_fault_scheme_cap"    offset="0x40.0"   size="0x40.0" subnode="odp_scheme_cap" access="RW" descr="" />
	<field name="mem_page_fault"                  offset="0xc0.31"  size="0x0.1" access="RW" descr="" />
</node>

<node name="odp_per_transport_service_cap"        size="0x4.0" descr="" >
	<field name="tag_matching"                    offset="0x0.25"   size="0x0.1" access="RO" descr="" />
	<field name="rmp"                             offset="0x0.26"   size="0x0.1" access="RO" descr="" />
	<field name="atomic"                          offset="0x0.27"   size="0x0.1" access="RO" descr="" />
	<field name="read"                            offset="0x0.28"   size="0x0.1" access="RO" descr="" />
	<field name="write"                           offset="0x0.29"   size="0x0.1" access="RO" descr="" />
	<field name="receive"                         offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="send"                            offset="0x0.31"   size="0x0.1" access="RO" descr="" />
</node>

<node name="odp_scheme_cap"                       size="0x40.0" descr="" >
	<field name="rget_psv_wqe"                    offset="0x8.19"   size="0x0.1" access="RO" descr="" />
	<field name="get_psv_wqe"                     offset="0x8.20"   size="0x0.1" access="RO" descr="" />
	<field name="umr_wqe"                         offset="0x8.21"   size="0x0.1" access="RO" descr="" />
	<field name="aso_wqe"                         offset="0x8.22"   size="0x0.1" access="RO" descr="" />
	<field name="local_mmo_wqe"                   offset="0x8.23"   size="0x0.1" access="RO" descr="" />
	<field name="mmo_wqe"                         offset="0x8.24"   size="0x0.1" access="RO" descr="" />
	<field name="page_prefetch"                   offset="0x8.26"   size="0x0.1" access="RO" descr="" />
	<field name="dpa_process_win"                 offset="0x8.28"   size="0x0.1" access="RO" descr="" />
	<field name="klm_null_mkey"                   offset="0x8.29"   size="0x0.1" access="RO" descr="" />
	<field name="cross_vhca_mkey"                 offset="0x8.30"   size="0x0.1" access="RO" descr="" />
	<field name="sig"                             offset="0x8.31"   size="0x0.1" access="RO" descr="" />
	<field name="rc_odp_caps"                     offset="0x10.0"   size="0x4.0" subnode="odp_per_transport_service_cap" access="RW" descr="" />
	<field name="uc_odp_caps"                     offset="0x14.0"   size="0x4.0" subnode="odp_per_transport_service_cap" access="RW" descr="" />
	<field name="ud_odp_caps"                     offset="0x18.0"   size="0x4.0" subnode="odp_per_transport_service_cap" access="RW" descr="" />
	<field name="xrc_odp_caps"                    offset="0x1c.0"   size="0x4.0" subnode="odp_per_transport_service_cap" access="RW" descr="" />
	<field name="dc_odp_caps"                     offset="0x20.0"   size="0x4.0" subnode="odp_per_transport_service_cap" access="RW" descr="" />
</node>

<node name="parse_graph_node_cap"                 size="0x100.0" descr="" >
	<field name="parse_graph_node_in"             offset="0x0.0"    size="0x4.0" enum="HEAD=0x2,MAC=0x4,IP=0x8,GRE=0x10,UDP=0x20,MPLS=0x40,TCP=0x80,VXLAN_GPE=0x100,GENEVE=0x200,IPSEC_ESP=0x400,IPV4=0x800,IPV6=0x1000,PSP=0x2000" access="RW" descr="" />
	<field name="parse_graph_node_out"            offset="0x4.0"    size="0x4.0" enum="HEAD=0x2,MAC=0x4,IP=0x8,GRE=0x10,UDP=0x20,MPLS=0x40,TCP=0x80,VXLAN_GPE=0x100,GENEVE=0x200,IPSEC_ESP=0x400,IPV4=0x800,IPV6=0x1000,PSP=0x2000" access="RW" descr="" />
	<field name="parse_graph_flow_match_sample_offset_mode" offset="0x8.0" size="0x0.16" enum="FIXED_SIZE=0x1,EXPLICIT_FIELD=0x2,FIELD_LUT=0x8" access="RW" descr="" />
	<field name="parse_graph_header_length_mode"  offset="0x8.16"   size="0x0.16" enum="FIXED_SIZE=0x1,EXPLICIT_FIELD=0x2,FIELD_LUT=0x8" access="RW" descr="" />
	<field name="parse_graph_flow_match_sample_id_in_out" offset="0xc.0" size="0x0.1" access="RW" descr="" />
	<field name="zero_size_flex_parser_supported" offset="0xc.1"    size="0x0.1" access="RW" descr="" />
	<field name="parse_graph_tlv_option_enable"   offset="0xc.3"    size="0x0.1" access="RW" descr="" />
	<field name="parse_graph_anchor"              offset="0xc.4"    size="0x0.1" access="RW" descr="" />
	<field name="parse_graph_override_native_arc" offset="0xc.5"    size="0x0.1" access="RW" descr="" />
	<field name="header_length_field_offset_mode" offset="0xc.6"    size="0x0.1" access="RW" descr="" />
	<field name="max_num_parse_graph_flow_match_sample" offset="0xc.8" size="0x0.8" access="RW" descr="" />
	<field name="max_num_parse_graph_arc_out"     offset="0xc.16"   size="0x0.8" access="RW" descr="" />
	<field name="max_num_parse_graph_arc_in"      offset="0xc.24"   size="0x0.8" access="RW" descr="" />
	<field name="max_parse_graph_flow_match_sample_field_base_offset_value" offset="0x10.0" size="0x0.8" access="RW" descr="" />
	<field name="parse_graph_max_next_header_field_size" offset="0x10.8" size="0x0.5" access="RW" descr="" />
	<field name="parse_graph_lut_log_granularity" offset="0x10.13"  size="0x0.3" access="RW" descr="" />
	<field name="max_parse_graph_header_length_base_value" offset="0x10.16" size="0x0.16" access="RW" descr="" />
	<field name="parse_graph_header_length_field_mask_width" offset="0x14.0" size="0x0.8" access="RW" descr="" />
	<field name="max_num_sample_group"            offset="0x14.8"   size="0x0.5" access="RW" descr="" />
	<field name="parse_graph_max_next_header_field_offset" offset="0x14.16" size="0x0.16" access="RW" descr="" />
	<field name="parse_graph_tlv_option_length_mode" offset="0x18.16" size="0x0.16" enum="FIXED_SIZE=0x1,EXPLICIT_FIELD=0x2,FIELD_LUT=0x8" access="RW" descr="" />
	<field name="parse_graph_tlv_option_max_type_field_size" offset="0x1c.0" size="0x0.8" access="RW" descr="" />
	<field name="parse_graph_tlv_option_length_field_mask_width" offset="0x1c.8" size="0x0.8" access="RW" descr="" />
	<field name="parse_graph_lut_entry_size"      offset="0x1c.16"  size="0x0.5" access="RW" descr="" />
	<field name="parse_graph_lut_log_max"         offset="0x1c.24"  size="0x0.4" access="RW" descr="" />
	<field name="parse_graph_lut_size_log_max"    offset="0x1c.28"  size="0x0.4" access="RW" descr="" />
	<field name="max_parse_graph_tlv_option_length_base_value" offset="0x20.0" size="0x0.16" access="RW" descr="" />
	<field name="max_parse_graph_tlv_option_type_field_offset" offset="0x20.16" size="0x0.16" access="RW" descr="" />
	<field name="max_parse_tlv_option_length_field_offset" offset="0x24.0" size="0x0.16" access="RW" descr="" />
	<field name="max_parse_graph_tlv_option_offset" offset="0x24.16" size="0x0.16" access="RW" descr="" />
	<field name="parse_graph_max_header_length_field_offset" offset="0x28.0" size="0x0.16" access="RW" descr="" />
</node>

<node name="per_protocol_networking_offload_caps" size="0x100.0" descr="" >
	<field name="tunnel_stateless_vxlan"          offset="0x0.0"    size="0x0.1" access="RW" descr="" />
	<field name="tunnel_stateless_gre"            offset="0x0.1"    size="0x0.1" access="RW" descr="" />
	<field name="tunnel_lro_vxlan_old"            offset="0x0.2"    size="0x0.1" access="RW" descr="" />
	<field name="tunnel_lro_gre_old"              offset="0x0.3"    size="0x0.1" access="RW" descr="" />
	<field name="tunnel_lso_const_out_ip_id"      offset="0x0.4"    size="0x0.1" access="RW" descr="" />
	<field name="enhanced_multi_pkt_send_wqe"     offset="0x0.5"    size="0x0.1" access="RW" descr="" />
	<field name="scatter_fcs"                     offset="0x0.6"    size="0x0.1" access="RW" descr="" />
	<field name="reg_umr_sq"                      offset="0x0.7"    size="0x0.1" access="RW" descr="" />
	<field name="rss_ind_tbl_cap"                 offset="0x0.8"    size="0x0.4" access="RW" descr="" />
	<field name="wqe_inline_mode"                 offset="0x0.12"   size="0x0.2" enum="L2=0x0,vport_context=0x1,not_required=0x2" access="RW" descr="" />
	<field name="multi_pkt_send_wqe"              offset="0x0.14"   size="0x0.2" enum="not_supported=0x0,Privileged=0x1" access="RW" descr="" />
	<field name="max_lso_cap"                     offset="0x0.16"   size="0x0.5" access="RW" descr="" />
	<field name="self_lb_uc"                      offset="0x0.21"   size="0x0.1" access="RW" descr="" />
	<field name="self_lb_mc"                      offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="self_lb_en_modifiable"           offset="0x0.23"   size="0x0.1" access="RW" descr="" />
	<field name="wqe_vlan_insert"                 offset="0x0.24"   size="0x0.1" access="RW" descr="" />
	<field name="lro_max_msg_sz_mode"             offset="0x0.25"   size="0x0.2" enum="start_from_TCP_header=0x0,start_from_L2_header=0x1" access="RW" descr="" />
	<field name="lro_time_stamp"                  offset="0x0.27"   size="0x0.1" access="RW" descr="" />
	<field name="lro_psh_flag"                    offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="lro_cap"                         offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="vlan_strip"                      offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="csum_cap"                        offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="tunnel_stateless_geneve_rx"      offset="0x4.0"    size="0x0.1" access="RW" descr="" />
	<field name="max_geneve_opt_len"              offset="0x4.1"    size="0x0.1" access="RW" descr="" />
	<field name="tunnel_lro_vxlan"                offset="0x4.2"    size="0x0.1" access="RW" descr="" />
	<field name="tunnel_lro_gre"                  offset="0x4.3"    size="0x0.1" access="RW" descr="" />
	<field name="swp_csum_l4_partial"             offset="0x4.7"    size="0x0.1" access="RW" descr="" />
	<field name="max_vxlan_udp_ports"             offset="0x4.8"    size="0x0.8" access="RW" descr="" />
	<field name="tunnel_stateless_vxlan_gpe_nsh"  offset="0x4.17"   size="0x0.1" access="RW" descr="" />
	<field name="tunnel_stateless_ip_over_ip_tx"  offset="0x4.18"   size="0x0.1" access="RW" descr="" />
	<field name="tunnel_stateless_ip_over_ip_rx"  offset="0x4.19"   size="0x0.1" access="RW" descr="" />
	<field name="tunnel_stateless_gtp"            offset="0x4.20"   size="0x0.1" access="RW" descr="" />
	<field name="insert_trailer"                  offset="0x4.21"   size="0x0.1" access="RW" descr="" />
	<field name="tunnel_stateless_ip_over_ip"     offset="0x4.22"   size="0x0.1" access="RW" descr="" />
	<field name="tunnel_stateless_ipv4_over_vxlan" offset="0x4.23"  size="0x0.1" access="RW" descr="" />
	<field name="tunnel_stateless_vxlan_gpe"      offset="0x4.24"   size="0x0.1" access="RW" descr="" />
	<field name="tunnel_stateless_mpls_over_gre"  offset="0x4.25"   size="0x0.1" access="RW" descr="" />
	<field name="tunnel_stateless_mpls_over_udp"  offset="0x4.26"   size="0x0.1" access="RW" descr="" />
	<field name="tunnel_stateless_geneve_tx"      offset="0x4.27"   size="0x0.1" access="RW" descr="" />
	<field name="cqe_checksum_full"               offset="0x4.28"   size="0x0.1" access="RW" descr="" />
	<field name="swp_lso"                         offset="0x4.29"   size="0x0.1" access="RW" descr="" />
	<field name="swp_csum"                        offset="0x4.30"   size="0x0.1" access="RW" descr="" />
	<field name="swp"                             offset="0x4.31"   size="0x0.1" access="RW" descr="" />
	<field name="lro_min_mss_size"                offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="packet_merge_timer_supported_periods" offset="0x30.0" size="0x10.0" low_bound="0" high_bound="3" access="RW" descr="" />
</node>

<node name="port_selection_capabilities"          size="0x1000.0" descr="" >
	<field name="port_select_queue_affinity_disabled" offset="0x0.12" size="0x0.1" access="RW" descr="" />
	<field name="port_select_flow_table_bypass"   offset="0x0.13"   size="0x0.1" access="RW" descr="" />
	<field name="port_select_eswitch"             offset="0x0.14"   size="0x0.1" access="RW" descr="" />
	<field name="port_select_flow_table"          offset="0x0.15"   size="0x0.1" access="RW" descr="" />
	<field name="flow_table_properties_port_selection" offset="0x40.0" size="0x40.0" subnode="flow_table_prop_layout" access="RW" descr="" />
	<field name="ft_field_support_2_port_selection" offset="0x80.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="ft_field_bitmask_support_2_port_selection" offset="0x90.0" size="0x10.0" subnode="flow_table_fields_supported_2" access="RW" descr="" />
	<field name="header_modify_port_selection"    offset="0x100.0"  size="0x80.0" subnode="header_modify_cap_properties" access="RW" descr="" />
</node>

<node name="psp_cap"                              size="0x100.0" descr="" >
	<field name="log_max_num_of_psp_spi"          offset="0x0.16"   size="0x0.5" access="RW" descr="" />
	<field name="psp_enhanced_kdf"                offset="0x0.24"   size="0x0.1" access="RW" descr="" />
	<field name="psp_crypto_esp_aes_gcm_128_decrypt" offset="0x0.25" size="0x0.1" access="RW" descr="" />
	<field name="psp_crypto_esp_aes_gcm_256_decrypt" offset="0x0.26" size="0x0.1" access="RW" descr="" />
	<field name="psp_crypto_esp_aes_gcm_128_encrypt" offset="0x0.27" size="0x0.1" access="RW" descr="" />
	<field name="psp_crypto_esp_aes_gcm_256_encrypt" offset="0x0.28" size="0x0.1" access="RW" descr="" />
	<field name="psp_non_prog_master_key"         offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="psp_prog_master_key"             offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="psp_prog_master_key_num_max"     offset="0x4.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="qos_caps"                             size="0x100.0" descr="" >
	<field name="flow_meter_reg_id"               offset="0x0.0"    size="0x0.8" enum="REG_C_0=0x1,REG_C_1=0x2,REG_C_2=0x4,REG_C_3=0x8,REG_C_4=0x10,REG_C_5=0x20,REG_C_6=0x40,REG_C_7=0x80" access="RW" descr="" />
	<field name="log_max_flow_meter"              offset="0x0.8"    size="0x0.8" access="RW" descr="" />
	<field name="log_esw_max_sched_depth"         offset="0x0.16"   size="0x0.4" access="RW" descr="" />
	<field name="packet_pacing_uid"               offset="0x0.20"   size="0x0.1" access="RW" descr="" />
	<field name="nic_rate_limit"                  offset="0x0.21"   size="0x0.1" access="RW" descr="" />
	<field name="nic_bw_share"                    offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="nic_sq_scheduling"               offset="0x0.23"   size="0x0.1" access="RW" descr="" />
	<field name="flow_meter_old"                  offset="0x0.24"   size="0x0.1" access="RW" descr="" />
	<field name="packet_pacing_typical_size"      offset="0x0.25"   size="0x0.1" access="RW" descr="" />
	<field name="packet_pacing_burst_bound"       offset="0x0.26"   size="0x0.1" access="RW" descr="" />
	<field name="hll"                             offset="0x0.27"   size="0x0.1" access="RW" descr="" />
	<field name="esw_rate_limit"                  offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="esw_bw_share"                    offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="esw_scheduling"                  offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="packet_pacing"                   offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="max_flow_meter_bs_exponent"      offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="log_max_qos_nic_queue_group"     offset="0x4.16"   size="0x0.5" access="RW" descr="" />
	<field name="qos_remap_pp"                    offset="0x4.21"   size="0x0.1" access="RW" descr="" />
	<field name="esw_cross_esw_sched"             offset="0x4.22"   size="0x0.1" access="RW" descr="" />
	<field name="flow_meter"                      offset="0x4.23"   size="0x0.1" access="RW" descr="" />
	<field name="log_nic_max_sched_depth"         offset="0x4.24"   size="0x0.4" access="RW" descr="" />
	<field name="packet_pacing_req_uc"            offset="0x4.28"   size="0x0.1" access="RO" descr="" />
	<field name="packet_pacing_req_ud"            offset="0x4.29"   size="0x0.1" access="RO" descr="" />
	<field name="nic_qp_scheduling"               offset="0x4.30"   size="0x0.1" access="RW" descr="" />
	<field name="wqe_rate_pp"                     offset="0x4.31"   size="0x0.1" access="RW" descr="" />
	<field name="packet_pacing_max_rate"          offset="0x8.0"    size="0x4.0" access="RW" descr="" />
	<field name="packet_pacing_min_rate"          offset="0xc.0"    size="0x4.0" access="RW" descr="" />
	<field name="packet_pacing_rate_table_size"   offset="0x10.0"   size="0x0.16" access="RW" descr="" />
	<field name="log_esw_max_rate_limit"          offset="0x10.16"  size="0x0.5" access="RW" descr="" />
	<field name="esw_tsar_type"                   offset="0x14.0"   size="0x0.16" access="RW" descr="" />
	<field name="esw_element_type"                offset="0x14.16"  size="0x0.16" access="RW" descr="" />
	<field name="max_qos_para_vport_old"          offset="0x18.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_qos_para_vport"              offset="0x18.16"  size="0x0.16" access="RW" descr="" />
	<field name="max_tsar_bw_share"               offset="0x1c.0"   size="0x4.0" access="RW" descr="" />
	<field name="nic_tsar_type"                   offset="0x20.0"   size="0x0.16" access="RW" descr="" />
	<field name="nic_element_type"                offset="0x20.16"  size="0x0.16" access="RW" descr="" />
	<field name="flow_meter_aso_32_num_log_max"   offset="0x24.0"   size="0x0.6" access="RW" descr="" />
	<field name="log_max_num_meter_aso"           offset="0x24.8"   size="0x0.5" access="RW" descr="" />
	<field name="log_meter_aso_max_alloc"         offset="0x24.16"  size="0x0.5" access="RW" descr="" />
	<field name="log_meter_aso_granularity"       offset="0x24.24"  size="0x0.5" access="RW" descr="" />
	<field name="flow_meter_aso_32_alloc_log_max" offset="0x28.8"   size="0x0.6" access="RW" descr="" />
	<field name="log_max_qos_esw_scheduling_element" offset="0x28.16" size="0x0.5" access="RW" descr="" />
	<field name="log_max_qos_nic_scheduling_element" offset="0x28.24" size="0x0.5" access="RW" descr="" />
</node>

<node name="query_hca_cap_out"                    size="0x1010.0" descr="" >
	<field name="status"                          offset="0x0.24"   size="0x0.8" access="RW" descr="" />
	<field name="syndrome"                        offset="0x4.0"    size="0x4.0" access="RW" descr="" />
	<field name="capability"                      offset="0x10.0"   size="0x1000.0" subnode="query_hca_cap_out_capability_auto" access="RW" descr="" />
</node>

<node name="query_hca_cap_out_capability_auto"    size="0x1000.0" attr_is_union="1" descr="" >
	<field name="adv_rdma_capabilities"           offset="0x0.0"    size="0x800.0" subnode="adv_rdma_capabilities" access="RW" descr="" />
	<field name="adv_virtualization_capabilities" offset="0x0.0"    size="0x100.0" subnode="adv_virtualization_capabilities" access="RW" descr="" />
	<field name="atomic_caps"                     offset="0x0.0"    size="0x100.0" subnode="atomic_caps" access="RW" descr="" />
	<field name="cc_prov_capabilities"            offset="0x0.0"    size="0x100.0" subnode="cc_prov_capabilities" access="RW" descr="" />
	<field name="cmd_hca_cap"                     offset="0x0.0"    size="0x100.0" subnode="cmd_hca_cap" access="RW" descr="" />
	<field name="crypto_caps"                     offset="0x0.0"    size="0x100.0" subnode="crypto_caps" access="RW" descr="" />
	<field name="debug_cap"                       offset="0x0.0"    size="0x44.0" subnode="debug_cap" access="RW" descr="" />
	<field name="device_emulation_cap"            offset="0x0.0"    size="0x100.0" subnode="device_emulation_cap" access="RW" descr="" />
	<field name="device_mem_cap"                  offset="0x0.0"    size="0x100.0" subnode="device_mem_cap" access="RW" descr="" />
	<field name="dpp_cap"                         offset="0x0.0"    size="0x100.0" subnode="dpp_cap" access="RW" descr="" />
	<field name="e_switch_cap"                    offset="0x0.0"    size="0x100.0" subnode="e_switch_cap" access="RW" descr="" />
	<field name="embedded_program_capabilities"   offset="0x0.0"    size="0x800.0" subnode="embedded_program_capabilities" access="RW" descr="" />
	<field name="event_capabilities"              offset="0x0.0"    size="0x100.0" subnode="event_capabilities" access="RW" descr="" />
	<field name="flow_table_eswitch_cap"          offset="0x0.0"    size="0x1000.0" subnode="flow_table_eswitch_cap" access="RW" descr="" />
	<field name="flow_table_nic_cap"              offset="0x0.0"    size="0x1000.0" subnode="flow_table_nic_cap" access="RW" descr="" />
	<field name="generic_dev_emu_capabilities"    offset="0x0.0"    size="0x100.0" subnode="generic_dev_emu_capabilities" access="RW" descr="" />
	<field name="hca_caps_2"                      offset="0x0.0"    size="0x104.0" subnode="hca_caps_2" access="RW" descr="" />
	<field name="hotplug_capabilities"            offset="0x0.0"    size="0x100.0" subnode="hotplug_capabilities" access="RW" descr="" />
	<field name="ipsec_cap"                       offset="0x0.0"    size="0x100.0" subnode="ipsec_cap" access="RW" descr="" />
	<field name="macsec_cap"                      offset="0x0.0"    size="0x100.0" subnode="macsec_cap" access="RW" descr="" />
	<field name="nvmeotcp_cap"                    offset="0x0.0"    size="0x100.0" subnode="nvmeotcp_cap" access="RW" descr="" />
	<field name="nvmf_cap"                        offset="0x0.0"    size="0x100.0" subnode="nvmf_cap" access="RW" descr="" />
	<field name="odp_cap"                         offset="0x0.0"    size="0x100.0" subnode="odp_cap" access="RW" descr="" />
	<field name="parse_graph_node_cap"            offset="0x0.0"    size="0x100.0" subnode="parse_graph_node_cap" access="RW" descr="" />
	<field name="per_protocol_networking_offload_caps" offset="0x0.0" size="0x100.0" subnode="per_protocol_networking_offload_caps" access="RW" descr="" />
	<field name="port_selection_capabilities"     offset="0x0.0"    size="0x1000.0" subnode="port_selection_capabilities" access="RW" descr="" />
	<field name="psp_cap"                         offset="0x0.0"    size="0x100.0" subnode="psp_cap" access="RW" descr="" />
	<field name="qos_caps"                        offset="0x0.0"    size="0x100.0" subnode="qos_caps" access="RW" descr="" />
	<field name="roce_cap"                        offset="0x0.0"    size="0x100.0" subnode="roce_cap" access="RW" descr="" />
	<field name="shampo_cap"                      offset="0x0.0"    size="0x100.0" subnode="shampo_cap" access="RW" descr="" />
	<field name="tlp_dev_emu_capabilities"        offset="0x0.0"    size="0x100.0" subnode="tlp_dev_emu_capabilities" access="RW" descr="" />
	<field name="tls_cap"                         offset="0x0.0"    size="0x100.0" subnode="tls_cap" access="RW" descr="" />
	<field name="ts_prov_capabilities"            offset="0x0.0"    size="0x80.0" subnode="ts_prov_capabilities" access="RW" descr="" />
	<field name="upt_device_emulation_caps"       offset="0x0.0"    size="0x100.0" subnode="upt_device_emulation_caps" access="RW" descr="" />
	<field name="vector_calc_caps"                offset="0x0.0"    size="0x100.0" subnode="vector_calc_caps" access="RW" descr="" />
	<field name="virtio_emulation_cap"            offset="0x0.0"    size="0x100.0" subnode="virtio_emulation_cap" access="RW" descr="" />
	<field name="wqe_based_flow_table_capabilities" offset="0x0.0"  size="0x100.0" subnode="wqe_based_flow_table_capabilities" access="RW" descr="" />
</node>

<node name="roce_cap"                             size="0x100.0" descr="" >
	<field name="qp_ts_format"                    offset="0x0.0"    size="0x0.2" enum="FREE_RUNNING_TS=0x0,REAL_TIME_TS=0x1,FREE_RUNNING_AND_REAL_TIME_TS=0x2" access="RW" descr="" />
	<field name="query_roce_address_table"        offset="0x0.21"   size="0x0.1" access="RW" descr="" />
	<field name="query_roce_address_other_vport"  offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="qp_ooo_rw_default"               offset="0x0.23"   size="0x0.1" access="RW" descr="" />
	<field name="roce_cc_general"                 offset="0x0.24"   size="0x0.1" access="RW" descr="" />
	<field name="fl_rc_qp_when_roce_enabled"      offset="0x0.25"   size="0x0.1" access="RW" descr="" />
	<field name="fl_rc_qp_when_roce_disabled"     offset="0x0.26"   size="0x0.1" access="RW" descr="" />
	<field name="sw_r_roce_src_udp_port"          offset="0x0.27"   size="0x0.1" access="RW" descr="" />
	<field name="rts2rts_src_addr_index_for_vlan_valid_vlan_id" offset="0x0.28" size="0x0.1" access="RW" descr="" />
	<field name="roce_rx_allow_untagged"          offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="rts2rts_primary_eth_prio"        offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="roce_apm"                        offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="roce_version"                    offset="0x10.0"   size="0x0.8" enum="version_1_0=0x1,version_1_5=0x2,version_2_0=0x4" access="RW" descr="" />
	<field name="l3_type"                         offset="0x10.16"  size="0x0.4" enum="Grh=0x1,Ipv4=0x2,Ipv6=0x4" access="RW" descr="" />
	<field name="r_roce_dest_udp_port"            offset="0x14.0"   size="0x0.16" access="RW" descr="" />
	<field name="r_roce_min_src_udp_port"         offset="0x18.0"   size="0x0.16" access="RW" descr="" />
	<field name="r_roce_max_src_udp_port"         offset="0x18.16"  size="0x0.16" access="RW" descr="" />
	<field name="roce_address_table_size"         offset="0x1c.0"   size="0x0.16" access="RW" descr="" />
</node>

<node name="shampo_cap"                           size="0x100.0" descr="" >
	<field name="shampo_min_mss_size"             offset="0x0.0"    size="0x0.16" access="RW" descr="" />
	<field name="shampo_log_min_reservation_size" offset="0x0.16"   size="0x0.5" access="RW" descr="" />
	<field name="shampo_log_max_reservation_size" offset="0x0.24"   size="0x0.5" access="RW" descr="" />
	<field name="shampo_log_max_headers_entry_size" offset="0x4.24" size="0x0.5" access="RW" descr="" />
	<field name="shampo_header_split_data_merge"  offset="0x4.30"   size="0x0.1" access="RW" descr="" />
	<field name="shampo_header_split"             offset="0x4.31"   size="0x0.1" access="RW" descr="" />
</node>

<node name="tlp_dev_emu_capabilities"             size="0x100.0" descr="" >
	<field name="max_emulated_devices"            offset="0x0.0"    size="0x0.16" access="RW" descr="" />
	<field name="db_table_handle"                 offset="0x0.17"   size="0x0.1" access="RW" descr="" />
	<field name="db_cq_map_set_db_val"            offset="0x0.20"   size="0x0.1" access="RW" descr="" />
	<field name="native_port_num"                 offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="tlp_channel_req_dsp_bdf"         offset="0x0.23"   size="0x0.1" access="RW" descr="" />
	<field name="max_bar_per_device_type"         offset="0x0.24"   size="0x0.4" access="RW" descr="" />
	<field name="bar_1MB"                         offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="bar_32b"                         offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="bar_io"                          offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="bar_64b"                         offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="log_tlp_rsp_gw_stride"           offset="0x4.0"    size="0x0.5" access="RW" descr="" />
	<field name="log_tlp_rsp_gw_page_stride"      offset="0x4.8"    size="0x0.5" access="RW" descr="" />
	<field name="netlite_bar_layout"              offset="0x4.18"   size="0x0.1" access="RW" descr="" />
	<field name="custom_bar_layout_not_supported" offset="0x4.19"   size="0x0.1" access="RW" descr="" />
	<field name="nvme_bar_layout"                 offset="0x4.20"   size="0x0.1" access="RW" descr="" />
	<field name="virtio_blk_bar_layout"           offset="0x4.21"   size="0x0.1" access="RW" descr="" />
	<field name="virtio_net_bar_layout"           offset="0x4.22"   size="0x0.1" access="RW" descr="" />
	<field name="virtio_fs_bar_layout"            offset="0x4.23"   size="0x0.1" access="RW" descr="" />
	<field name="max_tlp_generic_device_types"    offset="0x4.24"   size="0x0.8" access="RW" descr="" />
	<field name="max_bar_regions_per_bar"         offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="max_bar_regions_per_device_type" offset="0x8.16"   size="0x0.16" access="RW" descr="" />
	<field name="max_acg_credits_per_tlp_channel" offset="0xc.0"    size="0x0.16" access="RW" descr="" />
	<field name="min_tlp_channel_request_queue_depth" offset="0xc.16" size="0x0.16" access="RW" descr="" />
	<field name="max_tlp_channel_req_queue_element_payload_size" offset="0x10.0" size="0x0.16" access="RW" descr="" />
	<field name="max_num_msix_per_device"         offset="0x14.0"   size="0x0.16" access="RW" descr="" />
	<field name="log_max_bar_size"                offset="0x14.16"  size="0x0.8" access="RW" descr="" />
	<field name="log_min_bar_size"                offset="0x14.24"  size="0x0.8" access="RW" descr="" />
	<field name="tlp_emulation_channel_np_rsp_timeout_max" offset="0x18.0" size="0x0.16" access="RW" descr="" />
	<field name="max_num_db_per_device"           offset="0x18.16"  size="0x0.16" access="RW" descr="" />
	<field name="log_max_exp_bar_size"            offset="0x1c.0"   size="0x0.8" access="RW" descr="" />
	<field name="log_min_exp_bar_size"            offset="0x1c.8"   size="0x0.8" access="RW" descr="" />
	<field name="max_managed_emulated_hosts"      offset="0x1c.16"  size="0x0.4" access="RW" descr="" />
	<field name="host_number_ready"               offset="0x1c.20"  size="0x0.1" access="RW" descr="" />
	<field name="emulated_dev_crossed_mkey_relaxed_data_offset" offset="0x1c.21" size="0x0.4" access="RW" descr="" />
	<field name="always_armed_device_db"          offset="0x1c.27"  size="0x0.1" access="RW" descr="" />
	<field name="max_emulated_objects_per_vhca_id" offset="0x1c.28" size="0x0.4" access="RW" descr="" />
	<field name="max_tlp_channel_rsp_gw_element_payload_size" offset="0x20.0" size="0x0.16" access="RW" descr="" />
	<field name="tlp_rsp_gw_num_pages"            offset="0x20.16"  size="0x0.4" access="RW" descr="" />
	<field name="log_tlp_rsp_gw_num_per_page"     offset="0x20.20"  size="0x0.4" access="RW" descr="" />
	<field name="pcie_cap_extended_tag_field_supported" offset="0x20.24" size="0x0.1" access="RW" descr="" />
	<field name="pcie_cap_completion_timeout_disable_supported" offset="0x20.25" size="0x0.1" access="RW" descr="" />
	<field name="pcie_cap_atomicop_32bit_completer_supported" offset="0x20.26" size="0x0.1" access="RW" descr="" />
	<field name="pcie_cap_atomicop_64bit_completer_supported" offset="0x20.27" size="0x0.1" access="RW" descr="" />
	<field name="pcie_cap_cas_128bit_completer_supported" offset="0x20.28" size="0x0.1" access="RW" descr="" />
	<field name="pcie_cap_completer_tag_10bit_supported" offset="0x20.29" size="0x0.1" access="RW" descr="" />
	<field name="pcie_cap_requester_tag_10bit_supported" offset="0x20.30" size="0x0.1" access="RW" descr="" />
	<field name="pcie_sriov_cap_vf_10bit_tag_requester_supported" offset="0x20.31" size="0x0.1" access="RW" descr="" />
	<field name="pcie_cap_max_payload_size_supported" offset="0x24.12" size="0x0.3" access="RW" descr="" />
	<field name="pcie_cap_maximum_link_width"     offset="0x24.16"  size="0x0.6" access="RW" descr="" />
	<field name="pcie_cap_completion_timeout_ranges_supported" offset="0x24.24" size="0x0.4" access="RW" descr="" />
	<field name="pcie_cap_max_link_speed"         offset="0x24.28"  size="0x0.4" access="RW" descr="" />
	<field name="pci_caps_0_31_supported"         offset="0x2c.0"   size="0x4.0" access="RW" descr="" />
	<field name="pcie_caps_0_63_supported"        offset="0x30.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="tlp_rsp_gw_pages_bar_offset"     offset="0x38.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="ingress_mmio_read_hdr_fields_valid" offset="0x40.0" size="0x4.0" enum="MMIO_FMT=0x1,MMIO_TYPE=0x2,MMIO_T9=0x4,MMIO_TC=0x8,MMIO_T8=0x10,MMIO_ATTR_2=0x20,MMIO_LN=0x40,MMIO_TH=0x80,MMIO_TD=0x100,MMIO_EP=0x200,MMIO_ATTR_1_0=0x400,MMIO_AT=0x800,MMIO_LENGTH=0x1000,MMIO_REQ_ID=0x2000,MMIO_TAG=0x4000,MMIO_LAST_DW_BE=0x8000,MMIO_FIRST_DW_BE=0x10000,MMIO_ADDRESS_31_2=0x20000,MMIO_ADDRESS_63_32=0x40000,MMIO_TLP_PH=0x80000" access="RW" descr="" />
	<field name="ingress_mmio_write_hdr_fields_valid" offset="0x44.0" size="0x4.0" access="RW" descr="" />
	<field name="pcie_sriov_cap_supported_page_sizes" offset="0x48.0" size="0x4.0" access="RW" descr="" />
	<field name="bar_db_region_block_size"        offset="0x4c.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_bar_db_regions_per_bar"      offset="0x4c.16"  size="0x0.16" access="RW" descr="" />
	<field name="max_num_blocks_per_bar_db_region" offset="0x50.0"  size="0x0.16" access="RW" descr="" />
	<field name="max_bar_db_regions_per_device_type" offset="0x50.16" size="0x0.16" access="RW" descr="" />
	<field name="db_region_base_addr_align_log"   offset="0x54.0"   size="0x0.6" access="RW" descr="" />
	<field name="bar_msix_pba_region_block_size"  offset="0x58.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_bar_msix_pba_regions_per_bar" offset="0x58.16" size="0x0.16" access="RW" descr="" />
	<field name="max_num_blocks_per_bar_msix_pba_region" offset="0x5c.0" size="0x0.16" access="RW" descr="" />
	<field name="max_bar_msix_pba_regions_per_device_type" offset="0x5c.16" size="0x0.16" access="RW" descr="" />
	<field name="msix_pba_region_base_addr_align_log" offset="0x60.0" size="0x0.6" access="RW" descr="" />
	<field name="bar_msix_table_region_block_size" offset="0x64.0"  size="0x0.16" access="RW" descr="" />
	<field name="max_bar_msix_table_regions_per_bar" offset="0x64.16" size="0x0.16" access="RW" descr="" />
	<field name="max_num_blocks_per_bar_msix_table_region" offset="0x68.0" size="0x0.16" access="RW" descr="" />
	<field name="max_bar_msix_table_regions_per_device_type" offset="0x68.16" size="0x0.16" access="RW" descr="" />
	<field name="msix_table_region_base_addr_align_log" offset="0x6c.0" size="0x0.6" access="RW" descr="" />
	<field name="bar_sw_pci_cb_region_block_size" offset="0x70.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_bar_sw_pci_cb_regions_per_bar" offset="0x70.16" size="0x0.16" access="RW" descr="" />
	<field name="max_num_blocks_per_bar_sw_pci_cb_region" offset="0x74.0" size="0x0.16" access="RW" descr="" />
	<field name="max_bar_sw_pci_cb_regions_per_device_type" offset="0x74.16" size="0x0.16" access="RW" descr="" />
	<field name="sw_pci_cb_region_base_addr_align_log" offset="0x78.0" size="0x0.6" access="RW" descr="" />
	<field name="bar_uar_region_block_size"       offset="0x7c.0"   size="0x0.16" access="RW" descr="" />
	<field name="bar_uar_region_num_max"          offset="0x7c.16"  size="0x0.16" access="RW" descr="" />
	<field name="uar_region_block_num_max"        offset="0x80.0"   size="0x0.16" access="RW" descr="" />
	<field name="device_type_uar_region_num_max"  offset="0x80.16"  size="0x0.16" access="RW" descr="" />
	<field name="uar_region_base_addr_align_log"  offset="0x84.0"   size="0x0.6" access="RW" descr="" />
</node>

<node name="tls_cap"                              size="0x100.0" descr="" >
	<field name="tls_1_3_aes_gcm_256"             offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="tls_1_2_aes_gcm_256"             offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="tls_1_3_aes_gcm_128"             offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="tls_1_2_aes_gcm_128"             offset="0x0.31"   size="0x0.1" access="RW" descr="" />
</node>

<node name="ts_prov_capabilities"                 size="0x80.0" descr="" >
	<field name="ps_format_support"               offset="0x0.0"    size="0x0.4" access="RW" descr="" />
	<field name="ps_array_format"                 offset="0x0.24"   size="0x0.4" access="RW" descr="" />
	<field name="ps_auto_select"                  offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="ps_cap"                          offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="ps_array_32_max_size"            offset="0x4.0"    size="0x0.16" access="RW" descr="" />
	<field name="rcx_type"                        offset="0x4.24"   size="0x0.8" access="RW" descr="" />
	<field name="ps_entry_32_max_value"           offset="0x8.0"    size="0x4.0" access="RW" descr="" />
	<field name="ps_array_30_max_size"            offset="0xc.0"    size="0x0.16" access="RW" descr="" />
	<field name="ps_entry_30_max_value"           offset="0x10.0"   size="0x4.0" access="RW" descr="" />
</node>

<node name="uint64"                               size="0x8.0" descr="" >
	<field name="hi"                              offset="0x0.0"    size="0x4.0" access="RW" descr="" />
	<field name="lo"                              offset="0x4.0"    size="0x4.0" access="RW" descr="" />
</node>

<node name="upt_device_emulation_caps"            size="0x100.0" descr="" >
	<field name="passthru_reg_size"               offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="db_table_handle"                 offset="0x0.17"   size="0x0.1" access="RW" descr="" />
	<field name="always_armed_device_db"          offset="0x0.22"   size="0x0.1" access="RW" descr="" />
	<field name="flow_table_metadata_mark_tso"    offset="0x0.23"   size="0x0.1" access="RW" descr="" />
	<field name="passthru_reg_bar_id"             offset="0x0.24"   size="0x0.4" access="RW" descr="" />
	<field name="upt_emu_dev_eq_extended"         offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="inner_rss_report"                offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="queue_period_upon_event"         offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="queue_period_upon_cqe"           offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="max_emulated_devices"            offset="0x4.0"    size="0x0.16" access="RW" descr="" />
	<field name="supported_features"              offset="0x4.16"   size="0x0.16" enum="VMK_NETVF_F_RXCSUM=0x1,VMK_NETVF_F_RSS=0x2,VMK_NETVF_F_RXVLAN=0x4,VMK_NETVF_F_LRO=0x8,VMK_NETVF_F_INNEROFLD=0x10" access="RW" descr="" />
	<field name="passthru_reg_bar_offset"         offset="0x8.0"    size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="supported_capabilities"          offset="0x10.0"   size="0x4.0" enum="GENEVE_CHECKSUM_OFFLOAD=0x4,GENEVE_TSO=0x8,VXLAN_CHECKSUM_OFFLOAD=0x10,VXLAN_TSO=0x20,GENEVE_OUTER_CHECKSUM_OFFLOAD=0x40,VXLAN_OUTER_CHECKSUM_OFFLOAD=0x80" access="RW" descr="" />
	<field name="max_num_interrupts"              offset="0x14.0"   size="0x0.8" access="RW" descr="" />
	<field name="max_managed_emulated_hosts"      offset="0x14.16"  size="0x0.4" access="RW" descr="" />
	<field name="host_number_ready"               offset="0x14.20"  size="0x0.1" access="RW" descr="" />
	<field name="emulated_dev_crossed_mkey_relaxed_data_offset" offset="0x14.21" size="0x0.4" access="RW" descr="" />
	<field name="max_num_upt_rqs"                 offset="0x18.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_num_upt_sqs"                 offset="0x18.16"  size="0x0.16" access="RW" descr="" />
	<field name="max_rq_size"                     offset="0x1c.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_sq_size"                     offset="0x1c.16"  size="0x0.16" access="RW" descr="" />
</node>

<node name="vector_calc_caps"                     size="0x100.0" descr="" >
	<field name="calc_matrix_type_8bits"          offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="calc_matrix"                     offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="max_chunk_size"                  offset="0x4.0"    size="0x0.3" access="RW" descr="" />
	<field name="max_vector_count"                offset="0x4.16"   size="0x0.8" access="RW" descr="" />
	<field name="calc_operation_0"                offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="calc_operation_1"                offset="0xc.0"    size="0x0.16" access="RW" descr="" />
	<field name="calc_operation_2"                offset="0x10.0"   size="0x0.16" access="RW" descr="" />
	<field name="calc_operation_3"                offset="0x14.0"   size="0x0.16" access="RW" descr="" />
</node>

<node name="virtio_emulation_cap"                 size="0x100.0" descr="" >
	<field name="virtio_queue_type"               offset="0x0.0"    size="0x0.8" enum="SPLIT=0x1,PACKED=0x2" access="RW" descr="" />
	<field name="event_mode"                      offset="0x0.8"    size="0x0.8" enum="NO_MSIX_MODE=0x1,QP_MODE=0x2,MSIX_MODE=0x4" access="RW" descr="" />
	<field name="device_features_bits_mask"       offset="0x0.16"   size="0x0.13" access="RW" descr="" />
	<field name="virtio_version_1_0"              offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="eth_frame_offload_type"          offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="desc_tunnel_offload_type"        offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="log_doorbell_bar_size"           offset="0x4.0"    size="0x0.5" access="RW" descr="" />
	<field name="virtio_q_index_modify"           offset="0x4.5"    size="0x0.1" access="RW" descr="" />
	<field name="virtio_net_q_addr_modify"        offset="0x4.6"    size="0x0.1" access="RW" descr="" />
	<field name="vnet_modify_ext"                 offset="0x4.7"    size="0x0.1" access="RW" descr="" />
	<field name="log_doorbell_stride"             offset="0x4.8"    size="0x0.5" access="RW" descr="" />
	<field name="queue_period_upon_event"         offset="0x4.13"   size="0x0.1" access="RW" descr="" />
	<field name="queue_period_upon_cqe"           offset="0x4.14"   size="0x0.1" access="RW" descr="" />
	<field name="dirty_byte_map"                  offset="0x4.15"   size="0x0.1" access="RW" descr="" />
	<field name="max_tunnel_desc"                 offset="0x4.16"   size="0x0.16" access="RW" descr="" />
	<field name="doorbell_bar_offset"             offset="0x8.0"    size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="max_device_num_virtio_queues"    offset="0x10.0"   size="0x0.24" access="RW" descr="" />
	<field name="max_virtq_size"                  offset="0x14.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_emulated_devices"            offset="0x14.16"  size="0x0.16" access="RW" descr="" />
	<field name="virtio_q_cfg_v2"                 offset="0x18.0"   size="0x0.1" access="RW" descr="" />
	<field name="emulated_dev_eq"                 offset="0x18.1"   size="0x0.1" access="RW" descr="" />
	<field name="emulated_dev_db_cq_map"          offset="0x18.2"   size="0x0.1" access="RW" descr="" />
	<field name="doorbell_bar_info"               offset="0x18.3"   size="0x0.1" access="RW" descr="" />
	<field name="max_num_pf_admin_vq"             offset="0x18.4"   size="0x0.4" access="RW" descr="" />
	<field name="doorbell_bar_num"                offset="0x18.8"   size="0x0.3" access="RW" descr="" />
	<field name="freeze_to_rdy_supported"         offset="0x18.11"  size="0x0.1" access="RW" descr="" />
	<field name="desc_group_mkey_supported"       offset="0x18.12"  size="0x0.1" access="RW" descr="" />
	<field name="db_cq_map_set_db_val"            offset="0x18.13"  size="0x0.1" access="RW" descr="" />
	<field name="dynamic_vf_db_control"           offset="0x18.14"  size="0x0.1" access="RW" descr="" />
	<field name="db_table_handle"                 offset="0x18.15"  size="0x0.1" access="RW" descr="" />
	<field name="device_features_bits_mask_2"     offset="0x18.16"  size="0x0.16" enum="VIRTIO_NET_F_RSS=0x1,VIRTIO_NET_F_SPEED_DUPLEX=0x2,VIRTIO_NET_F_HASH_REPORT=0x4" access="RW" descr="" />
	<field name="log_max_exp_bar_size"            offset="0x1c.0"   size="0x0.8" access="RW" descr="" />
	<field name="log_min_exp_bar_size"            offset="0x1c.8"   size="0x0.8" access="RW" descr="" />
	<field name="max_managed_emulated_hosts"      offset="0x1c.16"  size="0x0.4" access="RW" descr="" />
	<field name="host_number_ready"               offset="0x1c.20"  size="0x0.1" access="RW" descr="" />
	<field name="emulated_dev_crossed_mkey_relaxed_data_offset" offset="0x1c.21" size="0x0.4" access="RW" descr="" />
	<field name="emulated_function_info_64_layout" offset="0x1c.25" size="0x0.1" access="RW" descr="" />
	<field name="bme_valid"                       offset="0x1c.26"  size="0x0.1" access="RW" descr="" />
	<field name="always_armed_device_db"          offset="0x1c.27"  size="0x0.1" access="RW" descr="" />
	<field name="max_emulated_objects_per_vhca_id" offset="0x1c.28" size="0x0.4" access="RW" descr="" />
	<field name="umem_1_buffer_param_a"           offset="0x20.0"   size="0x4.0" access="RW" descr="" />
	<field name="umem_1_buffer_param_b"           offset="0x24.0"   size="0x4.0" access="RW" descr="" />
	<field name="umem_2_buffer_param_a"           offset="0x28.0"   size="0x4.0" access="RW" descr="" />
	<field name="umem_2_buffer_param_b"           offset="0x2c.0"   size="0x4.0" access="RW" descr="" />
	<field name="umem_3_buffer_param_a"           offset="0x30.0"   size="0x4.0" access="RW" descr="" />
	<field name="umem_3_buffer_param_b"           offset="0x34.0"   size="0x4.0" access="RW" descr="" />
	<field name="min_num_vf_dynamic_msix"         offset="0x38.0"   size="0x0.16" access="RW" descr="" />
	<field name="max_num_vf_dynamic_msix"         offset="0x38.16"  size="0x0.16" access="RW" descr="" />
	<field name="max_num_pf_msix"                 offset="0x3c.0"   size="0x0.16" access="RW" descr="" />
</node>

<node name="wqe_based_flow_table_capabilities"    size="0x100.0" descr="" >
	<field name="log_max_num_header_modify_pattern" offset="0x0.0"  size="0x0.5" access="RW" descr="" />
	<field name="log_max_num_rtc"                 offset="0x0.8"    size="0x0.5" access="RW" descr="" />
	<field name="log_max_num_stc"                 offset="0x0.16"   size="0x0.5" access="RW" descr="" />
	<field name="log_max_num_ste"                 offset="0x0.24"   size="0x0.5" access="RW" descr="" />
	<field name="ste_alloc_log_max"               offset="0x4.0"    size="0x0.5" access="RW" descr="" />
	<field name="ste_alloc_log_granularity"       offset="0x4.8"    size="0x0.5" access="RW" descr="" />
	<field name="stc_alloc_log_max"               offset="0x4.16"   size="0x0.5" access="RW" descr="" />
	<field name="stc_alloc_log_granularity"       offset="0x4.24"   size="0x0.5" access="RW" descr="" />
	<field name="rtc_linear_lookup_table"         offset="0x4.30"   size="0x0.1" access="RW" descr="" />
	<field name="rtc_hash_split_table"            offset="0x4.31"   size="0x0.1" access="RW" descr="" />
	<field name="rtc_log_depth_max"               offset="0x8.0"    size="0x0.5" access="RW" descr="" />
	<field name="rtc_index_mode"                  offset="0x8.8"    size="0x0.5" enum="BY_HASH=0x1,BY_OFFSET=0x2" access="RW" descr="" />
	<field name="rtc_reparse_mode"                offset="0x8.16"   size="0x0.5" enum="REPARSE_NEVER=0x1,REPARSE_ALWAYS=0x2,REPARSE_BY_STC=0x4" access="RW" descr="" />
	<field name="jump_to_ste_log_max_hash_size"   offset="0x8.24"   size="0x0.5" access="RW" descr="" />
	<field name="ste_format"                      offset="0xc.0"    size="0x0.16" access="RW" descr="" />
	<field name="max_header_modify_pattern_length" offset="0xc.16"  size="0x0.8" access="RW" descr="" />
	<field name="rtc_index_mode_gen_wqe"          offset="0xc.24"   size="0x0.5" access="RW" descr="" />
	<field name="stc_action_type_1"               offset="0x10.0"   size="0x4.0" enum="PSP_DECRYPT=0x1,FUNCTION=0x4,EXECUTE_ASO_32=0x8,FLOW_CRYPTO=0x10,PACKET_OP=0x80,GEN_CQE=0x100,FLOW_TIMESTAMP=0x200,FIELD_XOR_FIELD=0x400,FIELD_SUB_FIELD=0x800,FIELD_AND_FIELD=0x1000,FIELD_FFS=0x2000,FLOW_SEMAPHORE=0x8000,TIMER=0x10000,RIA=0x20000" access="RW" descr="" />
	<field name="stc_action_type_0"               offset="0x14.0"   size="0x4.0" enum="NOP=0x1,FIELD_COPY=0x20,FIELD_SET=0x40,FIELD_ADD=0x80,REMOVE_WORDS=0x100,HEADER_REMOVE=0x200,HEADER_INSERT=0x800,FLOW_TAG=0x1000,HEADER_MODIFY_LIST=0x4000,IPSEC_ENCRYPT=0x10000,IPSEC_DECRYPT=0x20000,EXECUTE_ASO=0x40000,TRAILER=0x80000,COUNT=0x100000,EXE_CTRL=0x4000000,FIELD_ADD_FIELD=0x8000000,MACSEC_ENCRYPT=0x20000000,MACSEC_DECRYPT=0x40000000,PSP_ENCRYPT=0x80000000" access="RW" descr="" />
	<field name="stc_action_type_3"               offset="0x18.0"   size="0x4.0" enum="IPSEC_ENCRYPT_FIELD_SET=0x1,PSP_DECRYPT_W_KEY=0x2,PREP_PASO=0x4,FLOW_WQE_POST=0x8" access="RW" descr="" />
	<field name="stc_action_type_2"               offset="0x1c.0"   size="0x4.0" enum="JUMP_TO_STE_TABLE=0x1,JUMP_TO_TIR=0x2,JUMP_TO_FLOW_TABLE=0x4,JUMP_TO_DROP=0x8,JUMP_TO_ALLOW=0x10,JUMP_TO_VPORT=0x20,JUMP_TO_UPLINK=0x40,JUMP_TO_FLOW_TABLE_FDB_RX=0x80,JUMP_TO_QP=0x100" access="RW" descr="" />
	<field name="header_remove_type"              offset="0x20.0"   size="0x0.16" enum="L2_TUNNEL_DECAP=0x1,L3_TUNNEL_DECAP=0x2,L3_ENCAP=0x4,REMOVE_L2=0x8,POP_VLAN=0x10,REMOVE_IB_BTH_OFFSET=0x20,REMOVE_L2_OFFSET=0x40,REMOVE_AFTER_SAMPLE=0x80,OUT_REMOVE_IP=0x100,REMOVE_OUT_UDP_TCP_START=0x200,REMOVE_ESP=0x400,REMOVE_FINALIZE=0x800,DECAP_PSP=0x1000,REMOVE_PSP_TRANSPORT=0x2000,REMOVE_OUT_L4_PAYLOAD_OFFSET=0x8000" access="RW" descr="" />
	<field name="header_insert_type"              offset="0x20.16"  size="0x0.16" enum="ENCAPSULATE=0x1,INSERT_L2=0x2,INSERT_L2_TAG=0x4,INSERT_IPV6_EXT=0x8,INSERT_OUT_IP_START=0x10,INSERT_OUT_IPV4_END=0x20,INSERT_OUT_IPV6_END=0x40,INSERT_ESP=0x80,INSERT_IB_TH=0x100,INSERT_OUT_L4_PAYLOAD_START=0x200,INSERT_IB_BTH_OFFSET=0x400,INSERT_OUT_L4_PAYLOAD_OFFSET=0x800,INSERT_L2_OFFSET=0x1000" access="RW" descr="" />
	<field name="trivial_match_definer"           offset="0x24.0"   size="0x4.0" access="RW" descr="" />
	<field name="rtc_max_num_hash_definer_gen_wqe" offset="0x28.0"  size="0x0.5" access="RW" descr="" />
	<field name="rtc_max_num_hash_definer"        offset="0x28.8"   size="0x0.5" access="RW" descr="" />
	<field name="rtc_max_num_match_ste_gen_wqe"   offset="0x28.16"  size="0x0.5" access="RW" descr="" />
	<field name="rtc_max_num_match_ste"           offset="0x28.24"  size="0x0.5" access="RW" descr="" />
	<field name="access_index_mode"               offset="0x2c.0"   size="0x0.8" enum="BY_HASH=0x1,LINEAR=0x2" access="RW" descr="" />
	<field name="stc_max_trailer"                 offset="0x2c.8"   size="0x0.6" access="RW" descr="" />
	<field name="flow_table_type_2_type"          offset="0x2c.16"  size="0x0.8" access="RW" descr="" />
	<field name="stc_flex_param_num_max"          offset="0x2c.24"  size="0x0.4" access="RW" descr="" />
	<field name="flow_timestamp_width_max"        offset="0x2c.28"  size="0x0.4" access="RW" descr="" />
	<field name="ste_format_gen_wqe"              offset="0x30.0"   size="0x0.16" access="RW" descr="" />
	<field name="stc_execute_aso_type"            offset="0x30.16"  size="0x0.16" access="RW" descr="" />
	<field name="linear_match_definer_reg_c3"     offset="0x34.0"   size="0x4.0" access="RW" descr="" />
	<field name="rtc_array_list_match_definer"    offset="0x38.0"   size="0x0.1" access="RW" descr="" />
	<field name="icrc_pre_len_fix"                offset="0x38.12"  size="0x0.1" access="RO" descr="" />
	<field name="icrc_pre"                        offset="0x38.13"  size="0x0.1" access="RO" descr="" />
	<field name="fence_bitmap_mod_list"           offset="0x38.14"  size="0x0.1" access="RO" descr="" />
	<field name="fence_bitmap_stc"                offset="0x38.15"  size="0x0.1" access="RO" descr="" />
	<field name="function_callee_ste_update"      offset="0x38.16"  size="0x0.1" access="RO" descr="" />
	<field name="qp_action_cc_window_update"      offset="0x38.17"  size="0x0.1" access="RW" descr="" />
	<field name="stc_packet_op_icrc_reparse"      offset="0x38.18"  size="0x0.1" access="RW" descr="" />
	<field name="copy_action_ext_len"             offset="0x38.19"  size="0x0.1" access="RO" descr="" />
	<field name="flow_timestamp_ts_format"        offset="0x38.20"  size="0x0.2" access="RW" descr="" />
	<field name="stc_reparse"                     offset="0x38.23"  size="0x0.1" access="RW" descr="" />
	<field name="jump_to_ste_table_hash_calc"     offset="0x38.24"  size="0x0.1" access="RW" descr="" />
	<field name="stc_flex"                        offset="0x38.25"  size="0x0.1" access="RW" descr="" />
	<field name="qp_action_probe_response"        offset="0x38.26"  size="0x0.1" access="RW" descr="" />
	<field name="qp_action_trim_nack"             offset="0x38.27"  size="0x0.1" access="RW" descr="" />
	<field name="stc_insert_action_push_esp"      offset="0x38.28"  size="0x0.1" access="RW" descr="" />
	<field name="fdb_unified_en"                  offset="0x38.29"  size="0x0.1" access="RW" descr="" />
	<field name="fdb_rx_set_flow_tag_stc"         offset="0x38.30"  size="0x0.1" access="RW" descr="" />
	<field name="fdb_jump_to_tir_stc"             offset="0x38.31"  size="0x0.1" access="RW" descr="" />
	<field name="copy_action_ext_len_group"       offset="0x3c.0"   size="0x0.16" access="RO" descr="" />
	<field name="stc_execute_aso_32_type"         offset="0x3c.16"  size="0x0.16" access="RW" descr="" />
	<field name="stc_flex_action_type_1"          offset="0x40.0"   size="0x4.0" access="RW" descr="" />
	<field name="stc_flex_action_type_0"          offset="0x44.0"   size="0x4.0" access="RW" descr="" />
	<field name="stc_flex_action_type_3"          offset="0x48.0"   size="0x4.0" access="RW" descr="" />
	<field name="stc_flex_action_type_2"          offset="0x4c.0"   size="0x4.0" access="RW" descr="" />
	<field name="flow_timestamp_offset_post_l4_max" offset="0x50.0" size="0x0.9" access="RW" descr="" />
	<field name="flow_timestamp_offset"           offset="0x50.16"  size="0x0.8" enum="FLOW_TS_POST_L4=0x1" access="RW" descr="" />
	<field name="header_remove_type_1"            offset="0x54.0"   size="0x0.16" enum="REMOVE_MACSEC=0x1" access="RW" descr="" />
	<field name="stc_execute_aso_32_check_ordering" offset="0x54.16" size="0x0.16" access="RO" descr="" />
	<field name="flow_crypto_reg_id_pair"         offset="0x58.0"   size="0x4.0" access="RO" descr="" />
	<field name="stc_action_fence_en_1"           offset="0x5c.0"   size="0x4.0" access="RO" descr="" />
	<field name="stc_action_fence_en_0"           offset="0x60.0"   size="0x4.0" access="RO" descr="" />
	<field name="stc_action_fence_en_3"           offset="0x64.0"   size="0x4.0" access="RO" descr="" />
	<field name="stc_action_fence_en_2"           offset="0x68.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="root"                                 size="0x1010.0" descr="" >
	<field name="hca_cap_table_hca_open_source_Nodes" offset="0x0.0" size="0x1010.0" subnode="hca_cap_table_hca_open_source_Nodes" descr="" />
</node>

<node name="hca_cap_table_hca_open_source_Nodes"  size="0x1010.0" attr_is_union="1" descr="" >
	<field name="query_hca_cap_out"               offset="0x0.0"    size="0x1010.0" subnode="query_hca_cap_out" descr="" />
</node>
</NodesDefinition>
