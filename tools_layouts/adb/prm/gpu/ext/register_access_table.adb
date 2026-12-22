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
<info source_doc_name="GPUNet_PRM" source_doc_version="0.10.081.0.0" />
<node name="High_bit_error_rate_configuration_page_ext" size="0x10.0" descr="" >
	<field name="en"                              offset="0x0.31"   size="0x0.1" access="RW" descr="" />
</node>

<node name="High_symbol_error_rate_configuration_page_ext" size="0x10.0" descr="" >
	<field name="hi_ser_cap"                      offset="0x0.26"   size="0x0.1" access="RW" descr="" />
	<field name="symbol_err_thr"                  offset="0x4.0"    size="0x0.24" access="RW" descr="" />
	<field name="hi_ser_ctl"                      offset="0x4.26"   size="0x0.2" access="RW" descr="" />
	<field name="error_mark_on_hi_ser_en"         offset="0x4.29"   size="0x0.1" access="RW" descr="" />
	<field name="align_loss_on_hi_ser_en"         offset="0x4.30"   size="0x0.1" access="RW" descr="" />
</node>

<node name="IB_long_portcntrs_attribute_grp_data_ext" size="0xf8.0" descr="" >
	<field name="symbol_error_counter_high"       offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="symbol_error_counter_low"        offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="link_error_recovery_counter_high" offset="0x8.0"   size="0x4.0" access="RO" descr="" />
	<field name="link_error_recovery_counter_low" offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="link_downed_counter_high"        offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="link_downed_counter_low"         offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_rcv_errors_high"            offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_rcv_errors_low"             offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_rcv_remote_physical_errors_high" offset="0x20.0" size="0x4.0" access="RO" descr="" />
	<field name="port_rcv_remote_physical_errors_low" offset="0x24.0" size="0x4.0" access="RO" descr="" />
	<field name="port_rcv_switch_relay_errors_high" offset="0x28.0" size="0x4.0" access="RO" descr="" />
	<field name="port_rcv_switch_relay_errors_low" offset="0x2c.0"  size="0x4.0" access="RO" descr="" />
	<field name="port_xmit_discards_high"         offset="0x30.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_xmit_discards_low"          offset="0x34.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_xmit_constraint_errors_high" offset="0x38.0"  size="0x4.0" access="RO" descr="" />
	<field name="port_xmit_constraint_errors_low" offset="0x3c.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_rcv_constraint_errors_high" offset="0x40.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_rcv_constraint_errors_low"  offset="0x44.0"   size="0x4.0" access="RO" descr="" />
	<field name="local_link_integrity_errors_high" offset="0x48.0"  size="0x4.0" access="RO" descr="" />
	<field name="local_link_integrity_errors_low" offset="0x4c.0"   size="0x4.0" access="RO" descr="" />
	<field name="excessive_buffer_overrun_errors_high" offset="0x50.0" size="0x4.0" access="RO" descr="" />
	<field name="excessive_buffer_overrun_errors_low" offset="0x54.0" size="0x4.0" access="RO" descr="" />
	<field name="vl_15_dropped_high"              offset="0x58.0"   size="0x4.0" access="RO" descr="" />
	<field name="vl_15_dropped_low"               offset="0x5c.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_xmit_data_high"             offset="0x60.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_xmit_data_low"              offset="0x64.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_rcv_data_high"              offset="0x68.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_rcv_data_low"               offset="0x6c.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_xmit_pkts_high"             offset="0x70.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_xmit_pkts_low"              offset="0x74.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_rcv_pkts_high"              offset="0x78.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_rcv_pkts_low"               offset="0x7c.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_xmit_wait_high"             offset="0x80.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_xmit_wait_low"              offset="0x84.0"   size="0x4.0" access="RO" descr="" />
	<field name="qp1_dropped_high"                offset="0x88.0"   size="0x4.0" access="RO" descr="" />
	<field name="qp1_dropped_low"                 offset="0x8c.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_unicast_xmit_pkts_high"     offset="0x90.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_unicast_xmit_pkts_low"      offset="0x94.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_multicast_xmit_pkts_high"   offset="0x98.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_multicast_xmit_pkts_low"    offset="0x9c.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_unicast_rcv_pkts_high"      offset="0xa0.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_unicast_rcv_pkts_low"       offset="0xa4.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_multicast_rcv_pkts_high"    offset="0xa8.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_multicast_rcv_pkts_low"     offset="0xac.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="IB_portcntrs_attribute_grp_data_ext"  size="0xf8.0" descr="" >
	<field name="link_downed_counter"             offset="0x0.0"    size="0x0.8" access="RO" descr="" />
	<field name="link_error_recovery_counter"     offset="0x0.8"    size="0x0.8" access="RO" descr="" />
	<field name="symbol_error_counter"            offset="0x0.16"   size="0x0.16" access="RO" descr="" />
	<field name="port_rcv_remote_physical_errors" offset="0x4.0"    size="0x0.16" access="RO" descr="" />
	<field name="port_rcv_errors"                 offset="0x4.16"   size="0x0.16" access="RO" descr="" />
	<field name="port_xmit_discards"              offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="port_rcv_switch_relay_errors"    offset="0x8.16"   size="0x0.16" access="RO" descr="" />
	<field name="excessive_buffer_overrun_errors" offset="0xc.0"    size="0x0.4" access="RO" descr="" />
	<field name="local_link_integrity_errors"     offset="0xc.4"    size="0x0.4" access="RO" descr="" />
	<field name="port_rcv_constraint_errors"      offset="0xc.16"   size="0x0.8" access="RO" descr="" />
	<field name="port_xmit_constraint_errors"     offset="0xc.24"   size="0x0.8" access="RO" descr="" />
	<field name="vl_15_dropped"                   offset="0x10.0"   size="0x0.16" access="RO" descr="" />
	<field name="qp1_dropped"                     offset="0x10.16"  size="0x0.16" access="RO" descr="" />
	<field name="port_xmit_data"                  offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_rcv_data"                   offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_xmit_pkts"                  offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_rcv_pkts"                   offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_xmit_wait"                  offset="0x24.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="MLPC_ext"                             size="0x40.0" attr_required_tlvs="index:s" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="cnt_64bit"                       offset="0x4.0"    size="0x0.4" access="RW" descr="" />
	<field name="stop_at_ff"                      offset="0x4.29"   size="0x0.1" access="RW" descr="" />
	<field name="counter_rst"                     offset="0x4.30"   size="0x0.1" access="WO" descr="" />
	<field name="counter_en"                      offset="0x4.31"   size="0x0.1" access="RW" descr="" />
	<field name="force_count_mask"                offset="0xc.0"    size="0x0.8" access="RW" descr="" />
	<field name="cnt_type"                        offset="0x10.28"  size="0x4.0" access="RW" high_bound="7" low_bound="0" descr="" />
	<field name="cnt_val"                         offset="0x20.0"   size="0x20.0" access="RW" high_bound="7" low_bound="0" descr="" />
</node>

<node name="MRFV_CVB_ext"                         size="0x8.0" descr="" >
	<field name="cvb_data_index"                  offset="0x0.0"    size="0x0.5" access="RO" descr="" />
	<field name="tav_cvb_voltage_msb"             offset="0x0.26"   size="0x0.4" access="RO" descr="" />
	<field name="selector"                        offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="cvb_voltage"                     offset="0x4.0"    size="0x0.16" access="RO" descr="" />
	<field name="voltage_type"                    offset="0x4.16"   size="0x0.3" access="INDEX" descr="" />
	<field name="tav_cvb_voltage"                 offset="0x4.20"   size="0x0.12" access="RO" descr="" />
</node>

<node name="MRFV_PVS_MAIN_ext"                    size="0x4.0" descr="" >
	<field name="pvs_main_data"                   offset="0x0.0"    size="0x0.7" access="RO" descr="" />
</node>

<node name="MRFV_PVS_TILE_ext"                    size="0x4.0" descr="" >
	<field name="pvs_tile_data"                   offset="0x0.0"    size="0x0.7" access="RO" descr="" />
</node>

<node name="MRFV_ULT_ext"                         size="0xc.0" descr="" >
	<field name="ult_lot_digit_1"                 offset="0x0.0"    size="0x0.8" access="RO" descr="" />
	<field name="ult_lot_digit_2"                 offset="0x0.8"    size="0x0.8" access="RO" descr="" />
	<field name="ult_lot_digit_3"                 offset="0x0.16"   size="0x0.8" access="RO" descr="" />
	<field name="ult_lot_digit_4"                 offset="0x0.24"   size="0x0.8" access="RO" descr="" />
	<field name="ult_lot_digit_5"                 offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="ult_lot_digit_6"                 offset="0x4.8"    size="0x0.8" access="RO" descr="" />
	<field name="ult_lot_digit_7"                 offset="0x4.16"   size="0x0.8" access="RO" descr="" />
	<field name="ult_lot_digit_8"                 offset="0x4.24"   size="0x0.8" access="RO" descr="" />
	<field name="ult_y"                           offset="0x8.0"    size="0x0.8" access="RO" descr="" />
	<field name="ult_x"                           offset="0x8.8"    size="0x0.8" access="RO" descr="" />
	<field name="ult_wafer_number"                offset="0x8.16"   size="0x0.8" access="RO" descr="" />
	<field name="ult_err_detection"               offset="0x8.29"   size="0x0.3" access="RO" descr="" />
</node>

<node name="MRFV_data_auto_ext"                   size="0xc.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="MRFV_CVB_ext"                    offset="0x0.0"    size="0x8.0" subnode="MRFV_CVB_ext" access="RW" condition="($(parent).fuse_id == cvb)" descr="" />
	<field name="MRFV_PVS_MAIN_ext"               offset="0x0.0"    size="0x4.0" subnode="MRFV_PVS_MAIN_ext" access="RW" condition="($(parent).fuse_id == vdd_main_die)" descr="" />
	<field name="MRFV_PVS_TILE_ext"               offset="0x0.0"    size="0x4.0" subnode="MRFV_PVS_TILE_ext" access="RW" condition="($(parent).fuse_id == vdd_tile_0 | $(parent).fuse_id == vdd_tile_1 | $(parent).fuse_id == vdd_tile_2 | $(parent).fuse_id == vdd_tile_3 | $(parent).fuse_id == vdd_tile_4 | $(parent).fuse_id == vdd_tile_5 | $(parent).fuse_id == vdd_tile_6 | $(parent).fuse_id == vdd_tile_7)" descr="" />
	<field name="MRFV_ULT_ext"                    offset="0x0.0"    size="0xc.0" subnode="MRFV_ULT_ext" access="RW" condition="($(parent).fuse_id == ULT)" descr="" />
</node>

<node name="MRFV_ext"                             size="0x40.0" descr="" >
	<field name="fuse_id"                         offset="0x0.0"    size="0x0.8" access="INDEX" enum="cvb=0x0,ULT=0x1,vdd_main_die=0x2,vdd_tile_0=0x3,vdd_tile_1=0x4,vdd_tile_2=0x5,vdd_tile_3=0x6,vdd_tile_4=0x7,vdd_tile_5=0x8,vdd_tile_6=0x9,vdd_tile_7=0xa" descr="" />
	<field name="fm"                              offset="0x0.24"   size="0x0.2" access="RO" descr="" />
	<field name="v"                               offset="0x0.30"   size="0x0.2" access="RO" descr="" />
	<field name="data"                            offset="0x10.0"   size="0xc.0" subnode="MRFV_data_auto_ext" access="RO" condition="$(parent).fuse_id" descr="" />
</node>

<node name="MSECQ_reg_ext"                        size="0x40.0" descr="" >
	<field name="local_enhanced_ssm_code"         offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="local_ssm_code"                  offset="0x4.8"    size="0x0.4" access="RO" descr="" />
	<field name="network_option"                  offset="0x4.12"   size="0x0.2" access="RO" descr="" />
	<field name="local_clock_identity"            offset="0x8.0"    size="0x8.0" subnode="uint64" access="RO" descr="" />
</node>

<node name="MSEES_reg_ext"                        size="0x40.0" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="field_select"                    offset="0x4.0"    size="0x4.0" access="WO" descr="" />
	<field name="failure_reason"                  offset="0x8.0"    size="0x0.9" access="RO" descr="" />
	<field name="oper_freq_measure"               offset="0x8.9"    size="0x0.1" access="RO" descr="" />
	<field name="admin_freq_measure"              offset="0x8.10"   size="0x0.1" access="RW" descr="" />
	<field name="ho_acq"                          offset="0x8.23"   size="0x0.1" access="RO" descr="" />
	<field name="oper_status"                     offset="0x8.24"   size="0x0.4" access="RO" descr="" />
	<field name="admin_status"                    offset="0x8.28"   size="0x0.4" access="RW" descr="" />
	<field name="frequency_diff"                  offset="0xc.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="MTSR_ext"                             size="0x10.0" descr="" >
	<field name="mode"                            offset="0x0.0"    size="0x0.3" access="RO" descr="" />
	<field name="normal_events_cnt"               offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="warning_events_cnt"              offset="0x8.0"    size="0x0.8" access="RO" descr="" />
	<field name="critical_events_cnt"             offset="0xc.0"    size="0x0.8" access="RO" descr="" />
</node>

<node name="PPCR_ext"                             size="0x10.0" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="asymmetry_enable"                offset="0x4.30"   size="0x0.1" access="RO" enum="DISABLED=0x0,ENABLED=0x1" descr="" />
	<field name="asymmetry_enable_supported"      offset="0x4.31"   size="0x0.1" access="RO" enum="NOT_SUPPORTED=0x0,SUPPORTED=0x1" descr="" />
	<field name="aggregated_port"                 offset="0x8.0"    size="0x0.8" access="RW" descr="" />
	<field name="plane"                           offset="0x8.16"   size="0x0.3" access="RW" descr="" />
	<field name="split"                           offset="0x8.24"   size="0x0.3" access="RW" descr="" />
	<field name="num_of_planes"                   offset="0xc.0"    size="0x0.8" access="RW" descr="" />
	<field name="p_type"                          offset="0xc.16"   size="0x0.3" access="RW" descr="" />
</node>

<node name="PPIR_ext"                             size="0x8.0" descr="" >
	<field name="lcnf_pln"                        offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="lpnf_phy"                        offset="0x0.8"    size="0x0.1" access="RO" descr="" />
	<field name="lpnf_no_hcd"                     offset="0x0.9"    size="0x0.1" access="RO" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="peer_num_of_planes"              offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="peer_p_type"                     offset="0x4.16"   size="0x0.3" access="RO" descr="" />
</node>

<node name="access_reg_summary_ctrl_ext"          size="0x4.0" attr_is_union="1" descr="" >
	<field name="id"                              offset="0x0.0"    size="0x4.0" subnode="enum_entry" access="RW" enum="MMDIO=0x9017,MLCR=0x902b,MGCR=0x903a,MJTAG=0x901f,MTPPS=0x9053,MTUTC=0x9055,MSECQ=0x9155,MSEES=0x9156,MCIA=0x9014,PMAOS=0x5012,PMTM=0x5067,PMPC=0x501f,PMPE=0x5024,MGPIR=0x9100,MDRCR=0x9102,MTCAP=0x9009,MTECR=0x9109,MTMP=0x900a,MTWE=0x900b,MTEWE=0x910b,MVCAP=0x902e,MVCR=0x900c,MPSCR=0x910f,MTSR=0x9121,MLPC=0x9166,MSLCG=0x902c,MCQS=0x9060,MCQI=0x9061,MCC=0x9062,MCCE=0x9108,MCDA=0x9063,MCDD=0x905c,MIRC=0x9162,MQIS=0x9064,MGIR=0x9020,MSGI=0x9021,MSCI=0x902a,MDIR=0x911a,MCAM=0x907f,MRFV=0x906d,MDSR=0x9110,MFSV=0x9115,MTCQ=0x9065,MQDIK=0x9116,MKDC=0x9066,MNVDA=0x9024,MNVDI=0x9025,MNVQC=0x9030,MNVIA=0x9033,MNVGC=0x9034,MNVGN=0x9035,MGNLE=0x9036,MTRC_CAP=0x9040,MTRC_CONF=0x9041,MTRC_STDB=0x9042,MTRC_CTRL=0x9043,MTEIM=0x9118,MTIE=0x911b,MTIM=0x911c,MTDC=0x911d,MFPA=0x9010,MFBA=0x9011,MFBE=0x9012,MPCIR=0x905a,MERR=0x903c,MRPR=0x9117,MHMPR=0x905d,PCAM=0x507f,PCAP=0x5001,PTYS=0x5004,PAOS=0x5006,PLTC=0x5046,PPCNT=0x5008,PUDE=0x5009,PGMR=0x5039,PTER=0x5055,PREI=0x5058,PPRM=0x5059,PMLP=0x5002,PMPR=0x5013,PMMP=0x5044,PMCR=0x5045,PMPT=0x5064,PMPD=0x5065,PMLR=0x506d,PLDS=0x5076,PPSC=0x5011,PRTL=0x5014,PPLR=0x5018,PPLM=0x5023,SLTP=0x5027,SLTPv2=0x502f,SLRG=0x5028,PTASv2=0x502e,SLSIR=0x502c,PDDR=0x5031,PPTT=0x5036,PPRT=0x5037,PMDR=0x503c,PPHCR=0x503e,PPAOS=0x5040,PPBMP=0x5051,PPBMC=0x5052,PPBME=0x5053,PGLF=0x5091,SLLM=0x505b,PPCL=0x5094,SLPRR=0x507b,PLCC=0x505e,PCCT=0x5086,SLTR=0x5081,PFLDC=0x5083,SLMTRD=0x5095,PMTU=0x5003,PPAD=0x5005,PFCC=0x5007,PPFCG=0x50f1,PPWCC=0x50f2,PPWPT=0x50f3,PPWE=0x50f4,PPWDC=0x50f5,PPTB=0x500b,PBMC=0x500c,PGUID=0x5066,PVLC=0x500f,PHBR=0x5034,PHRR=0x5035,PBSR=0x5038,PCMR=0x5041,PFSC=0x5043,PPCR=0x504c,PPIR=0x50eb,PTSR=0x5400,PRTSR=0x5402,PTSB=0x5401,PLIB=0x500a,PLIBDB=0x50e1,PPSLC=0x50e2,PPSLS=0x50e3,PPSLD=0x50e4,PEVNT=0x50e6,PBWC=0x50e7,PBWR=0x50e8,PPDFD=0x50e9,PGCB=0x5103,PGRRS=0x5104,MODCR=0x9099,MFDE=0x9200,MOFDE=0x9152,MORD=0x9153,MORD_V2=0x915b,GNDR=0x6801,GHPKT=0x6802,GSGUID=0x6803,GPLID=0x6805,GFER=0x6808,UNWKM=0x6501,UNRSA=0x6502,UNRC=0x6503,UNDRI=0x6504,UKDRI=0x6506,UNDFD=0x6505" descr="" />
</node>

<node name="access_reg_summary_ext"               size="0x410.0" attr_is_union="1" descr="" >
	<field name="MLPC"                            offset="0x0.0"    size="0x40.0" subnode="MLPC_ext" access="RW" selected_by="MLPC" descr="" />
	<field name="MRFV"                            offset="0x0.0"    size="0x40.0" subnode="MRFV_ext" access="RW" selected_by="MRFV" descr="" />
	<field name="MSECQ_reg"                       offset="0x0.0"    size="0x40.0" subnode="MSECQ_reg_ext" access="RW" selected_by="MSECQ" descr="" />
	<field name="MSEES_reg"                       offset="0x0.0"    size="0x40.0" subnode="MSEES_reg_ext" access="RW" selected_by="MSEES" descr="" />
	<field name="MTSR"                            offset="0x0.0"    size="0x10.0" subnode="MTSR_ext" access="RW" selected_by="MTSR" descr="" />
	<field name="PPCR"                            offset="0x0.0"    size="0x10.0" subnode="PPCR_ext" access="RW" selected_by="PPCR" descr="" />
	<field name="PPIR"                            offset="0x0.0"    size="0x8.0" subnode="PPIR_ext" access="RW" selected_by="PPIR" descr="" />
	<field name="gfer"                            offset="0x0.0"    size="0xcc.0" subnode="gfer_ext" access="RW" selected_by="GFER" descr="" />
	<field name="ghpkt"                           offset="0x0.0"    size="0x10.0" subnode="ghpkt_ext" access="RW" selected_by="GHPKT" descr="" />
	<field name="gndr"                            offset="0x0.0"    size="0x40.0" subnode="gndr_ext" access="RW" selected_by="GNDR" descr="" />
	<field name="gplid"                           offset="0x0.0"    size="0x10.0" subnode="gplid_ext" access="RW" selected_by="GPLID" descr="" />
	<field name="gsguid"                          offset="0x0.0"    size="0x10.0" subnode="gsguid_ext" access="RW" selected_by="GSGUID" descr="" />
	<field name="mcam_reg"                        offset="0x0.0"    size="0x48.0" subnode="mcam_reg_ext" access="RW" selected_by="MCAM" descr="" />
	<field name="mcc_reg"                         offset="0x0.0"    size="0x20.0" subnode="mcc_reg_ext" access="RW" selected_by="MCC" descr="" />
	<field name="mcce_reg"                        offset="0x0.0"    size="0x40.0" subnode="mcce_reg_ext" access="RW" selected_by="MCCE" descr="" />
	<field name="mcda_reg"                        offset="0x0.0"    size="0x90.0" subnode="mcda_reg_ext" access="RW" selected_by="MCDA" descr="" />
	<field name="mcdd_reg"                        offset="0x0.0"    size="0x20.0" subnode="mcdd_reg_ext" access="RW" selected_by="MCDD" descr="" />
	<field name="mcia"                            offset="0x0.0"    size="0x94.0" subnode="mcia_ext" access="RW" selected_by="MCIA" descr="" />
	<field name="mcqi_reg"                        offset="0x0.0"    size="0x94.0" subnode="mcqi_reg_ext" access="RW" selected_by="MCQI" descr="" />
	<field name="mcqs_reg"                        offset="0x0.0"    size="0x10.0" subnode="mcqs_reg_ext" access="RW" selected_by="MCQS" descr="" />
	<field name="mdir_reg"                        offset="0x0.0"    size="0x40.0" subnode="mdir_reg_ext" access="RW" selected_by="MDIR" descr="" />
	<field name="mdrcr"                           offset="0x0.0"    size="0x30.0" subnode="mdrcr_ext" access="RW" selected_by="MDRCR" descr="" />
	<field name="mdsr_reg"                        offset="0x0.0"    size="0x30.0" subnode="mdsr_reg_ext" access="RW" selected_by="MDSR" descr="" />
	<field name="merr"                            offset="0x0.0"    size="0x14.0" subnode="merr_ext" access="RW" selected_by="MERR" descr="" />
	<field name="mfba_reg"                        offset="0x0.0"    size="0x10c.0" subnode="mfba_reg_ext" access="RW" selected_by="MFBA" descr="" />
	<field name="mfbe_reg"                        offset="0x0.0"    size="0xc.0" subnode="mfbe_reg_ext" access="RW" selected_by="MFBE" descr="" />
	<field name="mfde"                            offset="0x0.0"    size="0xb0.0" subnode="mfde_ext" access="RW" selected_by="MFDE" descr="" />
	<field name="mfpa_reg"                        offset="0x0.0"    size="0x20.0" subnode="mfpa_reg_ext" access="RW" selected_by="MFPA" descr="" />
	<field name="mfsv_reg"                        offset="0x0.0"    size="0x30.0" subnode="mfsv_reg_ext" access="RW" selected_by="MFSV" descr="" />
	<field name="mgcr_reg"                        offset="0x0.0"    size="0x20.0" subnode="mgcr_reg_ext" access="RW" selected_by="MGCR" descr="" />
	<field name="mgir"                            offset="0x0.0"    size="0xa0.0" subnode="mgir_ext" access="RW" selected_by="MGIR" descr="" />
	<field name="mgnle_reg"                       offset="0x0.0"    size="0x20.0" subnode="mgnle_reg_ext" access="RW" selected_by="MGNLE" descr="" />
	<field name="mgpir"                           offset="0x0.0"    size="0xa0.0" subnode="mgpir_ext" access="RW" selected_by="MGPIR" descr="" />
	<field name="mhmpr_reg"                       offset="0x0.0"    size="0x14.0" subnode="mhmpr_reg_ext" access="RW" selected_by="MHMPR" descr="" />
	<field name="mirc_reg"                        offset="0x0.0"    size="0x8.0" subnode="mirc_reg_ext" access="RW" selected_by="MIRC" descr="" />
	<field name="mjtag"                           offset="0x0.0"    size="0x30.0" subnode="mjtag_ext" access="RW" selected_by="MJTAG" descr="" />
	<field name="mkdc_reg"                        offset="0x0.0"    size="0x2c.0" subnode="mkdc_reg_ext" access="RW" selected_by="MKDC" descr="" />
	<field name="mlcr"                            offset="0x0.0"    size="0xc.0" subnode="mlcr_ext" access="RW" selected_by="MLCR" descr="" />
	<field name="mmdio"                           offset="0x0.0"    size="0xc.0" subnode="mmdio_ext" access="RW" selected_by="MMDIO" descr="" />
	<field name="mnvda_reg"                       offset="0x0.0"    size="0x10c.0" subnode="mnvda_reg_ext" access="RW" selected_by="MNVDA" descr="" />
	<field name="mnvdi_reg"                       offset="0x0.0"    size="0xc.0" subnode="mnvdi_reg_ext" access="RW" selected_by="MNVDI" descr="" />
	<field name="mnvgc_reg"                       offset="0x0.0"    size="0x10.0" subnode="mnvgc_reg_ext" access="RW" selected_by="MNVGC" descr="" />
	<field name="mnvgn_reg"                       offset="0x0.0"    size="0x20.0" subnode="mnvgn_reg_ext" access="RW" selected_by="MNVGN" descr="" />
	<field name="mnvia_reg"                       offset="0x0.0"    size="0x8.0" subnode="mnvia_reg_ext" access="RW" selected_by="MNVIA" descr="" />
	<field name="mnvqc_reg"                       offset="0x0.0"    size="0x8.0" subnode="mnvqc_reg_ext" access="RW" selected_by="MNVQC" descr="" />
	<field name="modcr"                           offset="0x0.0"    size="0x14.0" subnode="modcr_ext" access="RW" selected_by="MODCR" descr="" />
	<field name="mofde"                           offset="0x0.0"    size="0x4.0" subnode="mofde_ext" access="RW" selected_by="MOFDE" descr="" />
	<field name="mord_v2"                         offset="0x0.0"    size="0x34.0" subnode="mord_v2_ext" access="RW" selected_by="MORD_V2" descr="" />
	<field name="mpcir"                           offset="0x0.0"    size="0xa0.0" subnode="mpcir_ext" access="RW" selected_by="MPCIR" descr="" />
	<field name="mpscr"                           offset="0x0.0"    size="0x20.0" subnode="mpscr_ext" access="RW" selected_by="MPSCR" descr="" />
	<field name="mqdik_reg"                       offset="0x0.0"    size="0x208.0" subnode="mqdik_reg_ext" access="RW" selected_by="MQDIK" descr="" />
	<field name="mqis_reg"                        offset="0x0.0"    size="0x18.0" subnode="mqis_reg_ext" access="RW" selected_by="MQIS" descr="" />
	<field name="mrpr_reg"                        offset="0x0.0"    size="0x108.0" subnode="mrpr_reg_ext" access="RW" selected_by="MRPR" descr="" />
	<field name="msci"                            offset="0x0.0"    size="0xc.0" subnode="msci_ext" access="RW" selected_by="MSCI" descr="" />
	<field name="msgi"                            offset="0x0.0"    size="0x80.0" subnode="msgi_ext" access="RW" selected_by="MSGI" descr="" />
	<field name="mslcg"                           offset="0x0.0"    size="0x110.0" subnode="mslcg_ext" access="RW" selected_by="MSLCG" descr="" />
	<field name="mtcap"                           offset="0x0.0"    size="0x10.0" subnode="mtcap_ext" access="RW" selected_by="MTCAP" descr="" />
	<field name="mtcq_reg"                        offset="0x0.0"    size="0x70.0" subnode="mtcq_reg_ext" access="RW" selected_by="MTCQ" descr="" />
	<field name="mtdc"                            offset="0x0.0"    size="0x20.0" subnode="mtdc_ext" access="RW" selected_by="MTDC" descr="" />
	<field name="mtecr"                           offset="0x0.0"    size="0x60.0" subnode="mtecr_ext" access="RW" selected_by="MTECR" descr="" />
	<field name="mteim_reg"                       offset="0x0.0"    size="0x30.0" subnode="mteim_reg_ext" access="RW" selected_by="MTEIM" descr="" />
	<field name="mtewe"                           offset="0x0.0"    size="0x10c.0" subnode="mtewe_ext" access="RW" selected_by="MTEWE" descr="" />
	<field name="mtie"                            offset="0x0.0"    size="0x30.0" subnode="mtie_ext" access="RW" selected_by="MTIE" descr="" />
	<field name="mtim"                            offset="0x0.0"    size="0x10.0" subnode="mtim_ext" access="RW" selected_by="MTIM" descr="" />
	<field name="mtmp"                            offset="0x0.0"    size="0x20.0" subnode="mtmp_ext" access="RW" selected_by="MTMP" descr="" />
	<field name="mtpps_reg"                       offset="0x0.0"    size="0x38.0" subnode="mtpps_reg_ext" access="RW" selected_by="MTPPS" descr="" />
	<field name="mtrc_cap_reg"                    offset="0x0.0"    size="0x84.0" subnode="mtrc_cap_reg_ext" access="RW" selected_by="MTRC_CAP" descr="" />
	<field name="mtrc_conf_reg"                   offset="0x0.0"    size="0x80.0" subnode="mtrc_conf_reg_ext" access="RW" selected_by="MTRC_CONF" descr="" />
	<field name="mtrc_ctrl_reg"                   offset="0x0.0"    size="0x40.0" subnode="mtrc_ctrl_reg_ext" access="RW" selected_by="MTRC_CTRL" descr="" />
	<field name="mtrc_stdb_reg"                   offset="0x0.0"    size="0xc.0" subnode="mtrc_stdb_reg_ext" access="RW" selected_by="MTRC_STDB" descr="" />
	<field name="mtutc_reg"                       offset="0x0.0"    size="0x1c.0" subnode="mtutc_reg_ext" access="RW" selected_by="MTUTC" descr="" />
	<field name="mtwe"                            offset="0x0.0"    size="0x10.0" subnode="mtwe_ext" access="RW" selected_by="MTWE" descr="" />
	<field name="mvcap_reg"                       offset="0x0.0"    size="0x10.0" subnode="mvcap_reg_ext" access="RW" selected_by="MVCAP" descr="" />
	<field name="mvcr"                            offset="0x0.0"    size="0x18.0" subnode="mvcr_ext" access="RW" selected_by="MVCR" descr="" />
	<field name="paos_reg"                        offset="0x0.0"    size="0x10.0" subnode="paos_reg_ext" access="RW" selected_by="PAOS" descr="" />
	<field name="pbmc_reg"                        offset="0x0.0"    size="0x6c.0" subnode="pbmc_reg_ext" access="RW" selected_by="PBMC" descr="" />
	<field name="pbsr_reg"                        offset="0x0.0"    size="0x64.0" subnode="pbsr_reg_ext" access="RW" selected_by="PBSR" descr="" />
	<field name="pbwc"                            offset="0x0.0"    size="0x8.0" subnode="pbwc_ext" access="RW" selected_by="PBWC" descr="" />
	<field name="pbwr"                            offset="0x0.0"    size="0x94.0" subnode="pbwr_ext" access="RW" selected_by="PBWR" descr="" />
	<field name="pcam_reg"                        offset="0x0.0"    size="0x50.0" subnode="pcam_reg_ext" access="RW" selected_by="PCAM" descr="" />
	<field name="pcap_reg"                        offset="0x0.0"    size="0x14.0" subnode="pcap_reg_ext" access="RW" selected_by="PCAP" descr="" />
	<field name="pcct_reg"                        offset="0x0.0"    size="0x20.0" subnode="pcct_reg_ext" access="RW" selected_by="PCCT" descr="" />
	<field name="pcmr_reg"                        offset="0x0.0"    size="0xc.0" subnode="pcmr_reg_ext" access="RW" selected_by="PCMR" descr="" />
	<field name="pddr_reg"                        offset="0x0.0"    size="0x100.0" subnode="pddr_reg_ext" access="RW" selected_by="PDDR" descr="" />
	<field name="pevnt"                           offset="0x0.0"    size="0x8.0" subnode="pevnt_ext" access="RW" selected_by="PEVNT" descr="" />
	<field name="pfcc_reg"                        offset="0x0.0"    size="0x20.0" subnode="pfcc_reg_ext" access="RW" selected_by="PFCC" descr="" />
	<field name="pfldc"                           offset="0x0.0"    size="0x24.0" subnode="pfldc_ext" access="RW" selected_by="PFLDC" descr="" />
	<field name="pfsc_reg"                        offset="0x0.0"    size="0x10.0" subnode="pfsc_reg_ext" access="RW" selected_by="PFSC" descr="" />
	<field name="pgcb"                            offset="0x0.0"    size="0x2a0.0" subnode="pgcb_ext" access="RW" selected_by="PGCB" descr="" />
	<field name="pglf_reg"                        offset="0x0.0"    size="0x2c.0" subnode="pglf_reg_ext" access="RW" selected_by="PGLF" descr="" />
	<field name="pgmr"                            offset="0x0.0"    size="0x2c.0" subnode="pgmr_ext" access="RW" selected_by="PGMR" descr="" />
	<field name="pgrrs"                           offset="0x0.0"    size="0x90.0" subnode="pgrrs_ext" access="RW" selected_by="PGRRS" descr="" />
	<field name="pguid_reg"                       offset="0x0.0"    size="0x60.0" subnode="pguid_reg_ext" access="RW" selected_by="PGUID" descr="" />
	<field name="phbr"                            offset="0x0.0"    size="0x1c.0" subnode="phbr_ext" access="RW" selected_by="PHBR" descr="" />
	<field name="phrr_reg"                        offset="0x0.0"    size="0x68.0" subnode="phrr_reg_ext" access="RW" selected_by="PHRR" descr="" />
	<field name="plcc_reg"                        offset="0x0.0"    size="0x18.0" subnode="plcc_reg_ext" access="RW" selected_by="PLCC" descr="" />
	<field name="plds"                            offset="0x0.0"    size="0x18.0" subnode="plds_ext" access="RW" selected_by="PLDS" descr="" />
	<field name="plib_reg"                        offset="0x0.0"    size="0x10.0" subnode="plib_reg_ext" access="RW" selected_by="PLIB" descr="" />
	<field name="plibdb"                          offset="0x0.0"    size="0x10.0" subnode="plibdb_ext" access="RW" selected_by="PLIBDB" descr="" />
	<field name="pltc_reg"                        offset="0x0.0"    size="0x10.0" subnode="pltc_reg_ext" access="RW" selected_by="PLTC" descr="" />
	<field name="pmaos_reg"                       offset="0x0.0"    size="0x10.0" subnode="pmaos_reg_ext" access="RW" selected_by="PMAOS" descr="" />
	<field name="pmcr_reg"                        offset="0x0.0"    size="0x2c.0" subnode="pmcr_reg_ext" access="RW" selected_by="PMCR" descr="" />
	<field name="pmdr_reg"                        offset="0x0.0"    size="0x48.0" subnode="pmdr_reg_ext" access="RW" selected_by="PMDR" descr="" />
	<field name="pmlp_reg"                        offset="0x0.0"    size="0x40.0" subnode="pmlp_reg_ext" access="RW" selected_by="PMLP" descr="" />
	<field name="pmlr_reg"                        offset="0x0.0"    size="0x28.0" subnode="pmlr_reg_ext" access="RW" selected_by="PMLR" descr="" />
	<field name="pmmp_reg"                        offset="0x0.0"    size="0x40.0" subnode="pmmp_reg_ext" access="RW" selected_by="PMMP" descr="" />
	<field name="pmpc_reg"                        offset="0x0.0"    size="0x20.0" subnode="pmpc_reg_ext" access="RW" selected_by="PMPC" descr="" />
	<field name="pmpd_reg"                        offset="0x0.0"    size="0x30.0" subnode="pmpd_reg_ext" access="RW" selected_by="PMPD" descr="" />
	<field name="pmpe_reg"                        offset="0x0.0"    size="0x28.0" subnode="pmpe_reg_ext" access="RW" selected_by="PMPE" descr="" />
	<field name="pmpr_reg"                        offset="0x0.0"    size="0x10.0" subnode="pmpr_reg_ext" access="RW" selected_by="PMPR" descr="" />
	<field name="pmpt_reg"                        offset="0x0.0"    size="0x1c.0" subnode="pmpt_reg_ext" access="RW" selected_by="PMPT" descr="" />
	<field name="pmtm_reg"                        offset="0x0.0"    size="0x10.0" subnode="pmtm_reg_ext" access="RW" selected_by="PMTM" descr="" />
	<field name="pmtu_reg"                        offset="0x0.0"    size="0x10.0" subnode="pmtu_reg_ext" access="RW" selected_by="PMTU" descr="" />
	<field name="ppad_reg"                        offset="0x0.0"    size="0x10.0" subnode="ppad_reg_ext" access="RW" selected_by="PPAD" descr="" />
	<field name="ppaos_reg"                       offset="0x0.0"    size="0x10.0" subnode="ppaos_reg_ext" access="RW" selected_by="PPAOS" descr="" />
	<field name="ppbmc_reg"                       offset="0x0.0"    size="0x10.0" subnode="ppbmc_reg_ext" access="RW" selected_by="PPBMC" descr="" />
	<field name="ppbme_reg"                       offset="0x0.0"    size="0x10.0" subnode="ppbme_reg_ext" access="RW" selected_by="PPBME" descr="" />
	<field name="ppbmp_reg"                       offset="0x0.0"    size="0x30.0" subnode="ppbmp_reg_ext" access="RW" selected_by="PPBMP" descr="" />
	<field name="ppcl_reg"                        offset="0x0.0"    size="0x1c.0" subnode="ppcl_reg_ext" access="RW" selected_by="PPCL" descr="" />
	<field name="ppcnt_reg"                       offset="0x0.0"    size="0x100.0" subnode="ppcnt_reg_ext" access="RW" selected_by="PPCNT" descr="" />
	<field name="ppdfd"                           offset="0x0.0"    size="0xc.0" subnode="ppdfd_ext" access="RW" selected_by="PPDFD" descr="" />
	<field name="ppfcg"                           offset="0x0.0"    size="0x8.0" subnode="ppfcg_ext" access="RW" selected_by="PPFCG" descr="" />
	<field name="pphcr"                           offset="0x0.0"    size="0x5c.0" subnode="pphcr_ext" access="RW" selected_by="PPHCR" descr="" />
	<field name="pplm_reg"                        offset="0x0.0"    size="0x80.0" subnode="pplm_reg_ext" access="RW" selected_by="PPLM" descr="" />
	<field name="pplr_reg"                        offset="0x0.0"    size="0xc.0" subnode="pplr_reg_ext" access="RW" selected_by="PPLR" descr="" />
	<field name="pprm_reg"                        offset="0x0.0"    size="0x94.0" subnode="pprm_reg_ext" access="RW" selected_by="PPRM" descr="" />
	<field name="pprt_reg"                        offset="0x0.0"    size="0x24.0" subnode="pprt_reg_ext" access="RW" selected_by="PPRT" descr="" />
	<field name="ppsc_reg"                        offset="0x0.0"    size="0x30.0" subnode="ppsc_reg_ext" access="RW" selected_by="PPSC" descr="" />
	<field name="ppslc"                           offset="0x0.0"    size="0x34.0" subnode="ppslc_ext" access="RW" selected_by="PPSLC" descr="" />
	<field name="ppsld"                           offset="0x0.0"    size="0x14.0" subnode="ppsld_ext" access="RW" selected_by="PPSLD" descr="" />
	<field name="ppsls"                           offset="0x0.0"    size="0x8.0" subnode="ppsls_ext" access="RW" selected_by="PPSLS" descr="" />
	<field name="pptb_reg"                        offset="0x0.0"    size="0xc.0" subnode="pptb_reg_ext" access="RW" selected_by="PPTB" descr="" />
	<field name="pptt_reg"                        offset="0x0.0"    size="0x1c.0" subnode="pptt_reg_ext" access="RW" selected_by="PPTT" descr="" />
	<field name="ppwcc"                           offset="0x0.0"    size="0x20.0" subnode="ppwcc_ext" access="RW" selected_by="PPWCC" descr="" />
	<field name="ppwdc"                           offset="0x0.0"    size="0xc.0" subnode="ppwdc_ext" access="RW" selected_by="PPWDC" descr="" />
	<field name="ppwe"                            offset="0x0.0"    size="0xc.0" subnode="ppwe_ext" access="RW" selected_by="PPWE" descr="" />
	<field name="ppwpt"                           offset="0x0.0"    size="0x410.0" subnode="ppwpt_ext" access="RW" selected_by="PPWPT" descr="" />
	<field name="prei_reg"                        offset="0x0.0"    size="0x18.0" subnode="prei_reg_ext" access="RW" selected_by="PREI" descr="" />
	<field name="prtl_reg"                        offset="0x0.0"    size="0x20.0" subnode="prtl_reg_ext" access="RW" selected_by="PRTL" descr="" />
	<field name="prtsr"                           offset="0x0.0"    size="0x10.0" subnode="prtsr_ext" access="RW" selected_by="PRTSR" descr="" />
	<field name="ptasv2_reg"                      offset="0x0.0"    size="0x4c.0" subnode="ptasv2_reg_ext" access="RW" selected_by="PTASv2" descr="" />
	<field name="pter_reg"                        offset="0x0.0"    size="0x20.0" subnode="pter_reg_ext" access="RW" selected_by="PTER" descr="" />
	<field name="ptsb"                            offset="0x0.0"    size="0x20.0" subnode="ptsb_ext" access="RW" selected_by="PTSB" descr="" />
	<field name="ptsr"                            offset="0x0.0"    size="0x20.0" subnode="ptsr_ext" access="RW" selected_by="PTSR" descr="" />
	<field name="ptys_reg"                        offset="0x0.0"    size="0x44.0" subnode="ptys_reg_ext" access="RW" selected_by="PTYS" descr="" />
	<field name="pude_reg"                        offset="0x0.0"    size="0x10.0" subnode="pude_reg_ext" access="RW" selected_by="PUDE" descr="" />
	<field name="pvlc_reg"                        offset="0x0.0"    size="0x10.0" subnode="pvlc_reg_ext" access="RW" selected_by="PVLC" descr="" />
	<field name="resource_dump"                   offset="0x0.0"    size="0xc8.0" subnode="resource_dump_ext" access="RW" selected_by="MORD" descr="" />
	<field name="sllm_reg"                        offset="0x0.0"    size="0x30.0" subnode="sllm_reg_ext" access="RW" selected_by="SLLM" descr="" />
	<field name="slmtrd_reg"                      offset="0x0.0"    size="0x10.0" subnode="slmtrd_reg_ext" access="RW" selected_by="SLMTRD" descr="" />
	<field name="slprr_reg"                       offset="0x0.0"    size="0x150.0" subnode="slprr_reg_ext" access="RW" selected_by="SLPRR" descr="" />
	<field name="slrg_reg"                        offset="0x0.0"    size="0x28.0" subnode="slrg_reg_ext" access="RW" selected_by="SLRG" descr="" />
	<field name="slsir_reg"                       offset="0x0.0"    size="0x94.0" subnode="slsir_reg_ext" access="RW" selected_by="SLSIR" descr="" />
	<field name="sltp_reg"                        offset="0x0.0"    size="0x4c.0" subnode="sltp_reg_ext" access="RW" selected_by="SLTP" descr="" />
	<field name="sltpv2_reg"                      offset="0x0.0"    size="0x10c.0" subnode="sltpv2_reg_ext" access="RW" selected_by="SLTPv2" descr="" />
	<field name="sltr_reg"                        offset="0x0.0"    size="0x138.0" subnode="sltr_reg_ext" access="RW" selected_by="SLTR" descr="" />
	<field name="ukdri"                           offset="0x0.0"    size="0x10.0" subnode="ukdri_ext" access="RW" selected_by="UKDRI" descr="" />
	<field name="undfd"                           offset="0x0.0"    size="0x8.0" subnode="undfd_ext" access="RW" selected_by="UNDFD" descr="" />
	<field name="undri"                           offset="0x0.0"    size="0x10.0" subnode="undri_ext" access="RW" selected_by="UNDRI" descr="" />
	<field name="unrc"                            offset="0x0.0"    size="0x40.0" subnode="unrc_ext" access="RW" selected_by="UNRC" descr="" />
	<field name="unrsa"                           offset="0x0.0"    size="0x18.0" subnode="unrsa_ext" access="RW" selected_by="UNRSA" descr="" />
	<field name="unwkm"                           offset="0x0.0"    size="0x8c.0" subnode="unwkm_ext" access="RW" selected_by="UNWKM" descr="" />
</node>

<node name="access_reg_summary_selector_ext"      size="0x410.0" attr_is_union="1" descr="" >
	<field name="access_reg_summary"              offset="0x0.0"    size="0x410.0" subnode="access_reg_summary_ext" access="RW" union_selector="$(parent).ctrl.id" descr="" />
	<field name="ctrl"                            offset="0x0.0"    size="0x4.0" subnode="access_reg_summary_ctrl_ext" access="RW" descr="" />
</node>

<node name="bufferx_lossless_thresholds_ext"      size="0x4.0" descr="" >
	<field name="xon_threshold"                   offset="0x0.0"    size="0x0.16" access="RW" descr="" />
	<field name="xoff_threshold"                  offset="0x0.16"   size="0x0.16" access="RW" descr="" />
</node>

<node name="bufferx_reg_ext"                      size="0x8.0" descr="" >
	<field name="size"                            offset="0x0.0"    size="0x0.16" access="RW" descr="" />
	<field name="epsb"                            offset="0x0.24"   size="0x0.1" access="RW" descr="" />
	<field name="lossy"                           offset="0x0.25"   size="0x0.1" access="RW" enum="Lossless=0x0,Lossy=0x1" descr="" />
	<field name="drop_over_max_mask"              offset="0x0.26"   size="0x0.1" access="OP" descr="" />
	<field name="thresholds"                      offset="0x4.0"    size="0x4.0" subnode="bufferx_reg_thresholds_auto_ext" access="RW" union_selector="$(parent).lossy" descr="" />
</node>

<node name="bufferx_reg_thresholds_auto_ext"      size="0x4.0" attr_is_union="1" descr="" >
	<field name="bufferx_lossless_thresholds_ext" offset="0x0.0"    size="0x4.0" subnode="bufferx_lossless_thresholds_ext" access="RW" selected_by="Lossless" descr="" />
</node>

<node name="config_item_ext"                      size="0xc.0" descr="" >
	<field name="length"                          offset="0x0.0"    size="0x0.9" access="RW" descr="" />
	<field name="host_id_valid"                   offset="0x0.9"    size="0x0.1" access="INDEX" descr="" />
	<field name="version"                         offset="0x0.12"   size="0x0.4" access="RW" descr="" />
	<field name="writer_id"                       offset="0x0.16"   size="0x0.5" access="RO" enum="UNSPECIFIED=0x0,CHASSIS_BMC=0x1,MAD=0x2,BMC=0x3,COMMAND_INTERFACE=0x4,ICMD=0x5,ICMD_UEFI_HII=0x6,ICMD_UEFI_CLP=0x7,ICMD_Flexboot=0x8,ICMD_mlxconfig=0x9,ICMD_USER1=0xa,ICMD_USER2=0xb,ICMD_MLXCONFIG_SET_RAW=0xc,ICMD_FLEXBOOT_CLP=0xd,CMIS_CDB=0xe,BMC_APP1=0x10,BMC_APP2=0x11,BMP_APP3=0x12,OTHER=0x1f" descr="" />
	<field name="access_mode"                     offset="0x0.22"   size="0x0.2" access="INDEX" enum="NEXT=0x0,CURRENT=0x1,FACTORY=0x2" descr="" />
	<field name="rd_en"                           offset="0x0.24"   size="0x0.1" access="RW" descr="" />
	<field name="ovr_en"                          offset="0x0.25"   size="0x0.1" access="RW" descr="" />
	<field name="priority"                        offset="0x0.28"   size="0x0.2" access="RO" descr="" />
	<field name="type"                            offset="0x4.0"    size="0x4.0" subnode="config_item_type_auto_ext" access="INDEX" descr="" />
</node>

<node name="config_item_type_auto_ext"            size="0x4.0" attr_is_union="1" descr="" >
	<field name="configuration_item_type_class_file_ext" offset="0x0.0" size="0x4.0" subnode="configuration_item_type_class_file_ext" access="RW" descr="" />
	<field name="configuration_item_type_class_global_ext" offset="0x0.0" size="0x4.0" subnode="configuration_item_type_class_global_ext" access="RW" descr="" />
	<field name="configuration_item_type_class_log_ext" offset="0x0.0" size="0x4.0" subnode="configuration_item_type_class_log_ext" access="RW" descr="" />
	<field name="configuration_item_type_class_module_ext" offset="0x0.0" size="0x4.0" subnode="configuration_item_type_class_module_ext" access="RW" descr="" />
	<field name="configuration_item_type_class_multi_instance_ext" offset="0x0.0" size="0x4.0" subnode="configuration_item_type_class_multi_instance_ext" access="RW" descr="" />
	<field name="configuration_item_type_class_per_host_pf_ext" offset="0x0.0" size="0x4.0" subnode="configuration_item_type_class_per_host_pf_ext" access="RW" descr="" />
	<field name="configuration_item_type_class_physical_port_ext" offset="0x0.0" size="0x4.0" subnode="configuration_item_type_class_physical_port_ext" access="RW" descr="" />
</node>

<node name="configuration_item_type_class_file_ext" size="0x4.0" descr="" >
	<field name="parameter_index"                 offset="0x0.0"    size="0x0.24" access="INDEX" descr="" />
	<field name="type_class"                      offset="0x0.24"   size="0x0.8" access="INDEX" descr="" />
</node>

<node name="configuration_item_type_class_global_ext" size="0x4.0" descr="" >
	<field name="parameter_index"                 offset="0x0.0"    size="0x0.24" access="INDEX" descr="" />
	<field name="type_class"                      offset="0x0.24"   size="0x0.8" access="INDEX" descr="" />
</node>

<node name="configuration_item_type_class_log_ext" size="0x4.0" descr="" >
	<field name="parameter_index"                 offset="0x0.0"    size="0x0.24" access="INDEX" descr="" />
	<field name="type_class"                      offset="0x0.24"   size="0x0.8" access="INDEX" descr="" />
</node>

<node name="configuration_item_type_class_module_ext" size="0x4.0" descr="" >
	<field name="parameter_index"                 offset="0x0.0"    size="0x0.14" access="INDEX" descr="" />
	<field name="module_index"                    offset="0x0.14"   size="0x0.10" access="INDEX" descr="" />
	<field name="type_class"                      offset="0x0.24"   size="0x0.8" access="INDEX" descr="" />
</node>

<node name="configuration_item_type_class_multi_instance_ext" size="0x4.0" descr="" >
	<field name="parameter_index"                 offset="0x0.0"    size="0x0.12" access="INDEX" descr="" />
	<field name="type_class"                      offset="0x0.24"   size="0x0.8" access="INDEX" descr="" />
</node>

<node name="configuration_item_type_class_per_host_pf_ext" size="0x4.0" descr="" >
	<field name="parameter_index"                 offset="0x0.0"    size="0x0.10" access="INDEX" descr="" />
	<field name="pf_index"                        offset="0x0.10"   size="0x0.8" access="INDEX" descr="" />
	<field name="host_id"                         offset="0x0.18"   size="0x0.6" access="INDEX" descr="" />
	<field name="type_class"                      offset="0x0.24"   size="0x0.8" access="INDEX" descr="" />
</node>

<node name="configuration_item_type_class_physical_port_ext" size="0x4.0" descr="" >
	<field name="parameter_index"                 offset="0x0.0"    size="0x0.16" access="INDEX" descr="" />
	<field name="port"                            offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="type_class"                      offset="0x0.24"   size="0x0.8" access="INDEX" descr="" />
</node>

<node name="crspace_timeout_ext"                  size="0xa0.0" descr="" >
	<field name="log_address"                     offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="log_id"                          offset="0x4.0"    size="0x0.5" access="RO" descr="" />
	<field name="error_type"                      offset="0x4.8"    size="0x0.4" access="RO" enum="timeout=0x0,unmmaped_address=0x1,pat_priv_error=0x2,gmt_error=0x3,terminate=0x4,pri_error=0x5,external_protocol_error=0x6" descr="" />
	<field name="trans_type"                      offset="0x4.13"   size="0x0.3" access="RW" enum="unknown=0x0,read=0x1,non_posted_write=0x2,posted_write=0x3" descr="" />
	<field name="tile_index"                      offset="0x4.16"   size="0x0.6" access="RO" descr="" />
	<field name="tile_v"                          offset="0x4.23"   size="0x0.1" access="RO" descr="" />
	<field name="oe"                              offset="0x4.24"   size="0x0.1" access="RO" descr="" />
	<field name="is_yu"                           offset="0x4.29"   size="0x0.1" access="RW" descr="" />
	<field name="is_iron"                         offset="0x4.30"   size="0x0.1" access="RW" descr="" />
	<field name="is_main_farm"                    offset="0x4.31"   size="0x0.1" access="RW" descr="" />
	<field name="log_ip"                          offset="0x8.0"    size="0x8.0" subnode="uint64" access="RO" descr="" />
</node>

<node name="date_time_layout_ext"                 size="0x8.0" descr="" >
	<field name="hours"                           offset="0x0.8"    size="0x0.8" access="RW" descr="" />
	<field name="minutes"                         offset="0x0.16"   size="0x0.8" access="RW" descr="" />
	<field name="seconds"                         offset="0x0.24"   size="0x0.8" access="RW" descr="" />
	<field name="day"                             offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="month"                           offset="0x4.8"    size="0x0.8" access="RW" descr="" />
	<field name="year"                            offset="0x4.16"   size="0x0.16" access="RW" descr="" />
</node>

<node name="ef_mcce_entry_v1_ext"                 size="0x4.0" descr="" >
	<field name="cdb_error_code"                  offset="0x0.0"    size="0x0.16" access="RO" descr="" />
	<field name="mcc_error_code"                  offset="0x0.16"   size="0x0.8" access="RO" descr="" />
	<field name="module_id"                       offset="0x0.24"   size="0x0.8" access="RO" descr="" />
</node>

<node name="ef_ptasv2_3nm_apsu_ctrl_v1_ext"       size="0x18.0" descr="" >
	<field name="apsu_cap"                        offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="apsu_ctl"                        offset="0x0.1"    size="0x0.2" access="RW" enum="default=0x0,enable=0x1,disable=0x2" descr="" />
	<field name="apsu_oper"                       offset="0x0.3"    size="0x0.2" access="RO" enum="reserved=0x0,apsu_enabled=0x1,apsu_disabled=0x2" descr="" />
	<field name="hop_count_cap"                   offset="0x0.5"    size="0x0.1" access="RO" descr="" />
	<field name="hop_count_ctl"                   offset="0x0.6"    size="0x0.2" access="RW" enum="default=0x0,enable=0x1,disable=0x2" descr="" />
	<field name="hop_count_oper"                  offset="0x0.8"    size="0x0.2" access="RO" enum="reserved=0x0,hop_count_enabled=0x1,hop_count_disabled=0x2" descr="" />
	<field name="peer_det_cap"                    offset="0x0.10"   size="0x0.1" access="RO" descr="" />
	<field name="lt_peer_det_ctl"                 offset="0x0.11"   size="0x0.2" access="RW" enum="default=0x0,enable=0x1,disable=0x2" descr="" />
	<field name="lt_peer_det_oper"                offset="0x0.13"   size="0x0.2" access="RO" enum="reserved=0x0,peer_detection_enabled=0x1,peer_detection_disabled=0x2" descr="" />
	<field name="nlut_cap"                        offset="0x0.15"   size="0x0.1" access="RO" descr="" />
	<field name="nlut_ctl"                        offset="0x0.16"   size="0x0.2" access="RW" enum="default=0x0,enable=0x1,disable=0x2" descr="" />
	<field name="nlut_oper"                       offset="0x0.18"   size="0x0.2" access="RO" enum="reserved=0x0,nlut_enabled=0x1,nlut_disabled=0x2" descr="" />
	<field name="mr_training_enable_cap"          offset="0x0.20"   size="0x0.1" access="RO" descr="" />
	<field name="training_en_ctl"                 offset="0x0.21"   size="0x0.2" access="RW" enum="default=0x0,enable_training=0x1,disable_training=0x2" descr="" />
	<field name="training_en_oper"                offset="0x0.23"   size="0x0.2" access="RO" enum="reserved=0x0,training_enabled=0x1,training_disabled=0x2" descr="" />
	<field name="restart_training"                offset="0x0.31"   size="0x0.1" access="WO" descr="" />
	<field name="apsu_recovery_timer"             offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="link_fail_squelch_dis"           offset="0x4.31"   size="0x0.1" access="RW" enum="squelch_enabled=0x0,squelch_disabled=0x1" descr="" />
	<field name="max_wait_timer"                  offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="propagation_timer"               offset="0x8.22"   size="0x0.5" access="RW" descr="" />
	<field name="quiet_timer"                     offset="0x8.27"   size="0x0.5" access="RW" descr="" />
	<field name="invert_to"                       offset="0xc.0"    size="0x0.4" access="RW" descr="" />
	<field name="tf_detect_timer"                 offset="0xc.6"    size="0x0.4" access="RW" descr="" />
	<field name="peer_det_timer"                  offset="0xc.11"   size="0x0.4" access="RW" descr="" />
	<field name="fail_timer"                      offset="0xc.16"   size="0x0.8" access="RW" descr="" />
	<field name="validation_timer"                offset="0xc.26"   size="0x0.4" access="RW" descr="" />
	<field name="local_pattern_tx"                offset="0xc.31"   size="0x0.1" access="RW" enum="prbs31=0x0,pcs_data=0x1" descr="" />
	<field name="validation_en"                   offset="0x10.9"   size="0x0.1" access="RW" enum="validation_disabled=0x0,validation_enabled=0x1" descr="" />
	<field name="rx_los_recovery_cap"             offset="0x10.11"  size="0x0.1" access="RO" descr="" />
	<field name="rx_los_recovery_ctl"             offset="0x10.12"  size="0x0.2" access="RW" enum="default=0x0,restart_on_link_failure=0x1,no_restart_on_link_failure=0x2,restart_on_long_link_failure=0x3" descr="" />
	<field name="restart_on_los_oper"             offset="0x10.14"  size="0x0.2" access="RO" enum="reserved=0x0,restart_on_link_failure=0x1,no_restart_on_link_failure=0x2,restart_on_long_link_failure=0x3" descr="" />
	<field name="max_hop_count"                   offset="0x10.26"  size="0x0.2" access="RW" descr="" />
	<field name="hop_decrement"                   offset="0x10.28"  size="0x0.2" access="RW" descr="" />
	<field name="hop_count"                       offset="0x10.30"  size="0x0.2" access="RW" descr="" />
	<field name="bcnl_pages_retransmissions"      offset="0x14.0"   size="0x0.8" access="RW" descr="" />
</node>

<node name="ef_ptasv2_3nm_prbs_v1_ext"            size="0x30.0" descr="" >
	<field name="lane0_seed_prbs31"               offset="0x0.0"    size="0x0.31" access="RW" descr="" />
	<field name="lane1_seed_prbs31"               offset="0x4.0"    size="0x0.31" access="RW" descr="" />
	<field name="lane2_seed_prbs31"               offset="0x8.0"    size="0x0.31" access="RW" descr="" />
	<field name="lane3_seed_prbs31"               offset="0xc.0"    size="0x0.31" access="RW" descr="" />
	<field name="lane4_seed_prbs31"               offset="0x10.0"   size="0x0.31" access="RW" descr="" />
	<field name="lane5_seed_prbs31"               offset="0x14.0"   size="0x0.31" access="RW" descr="" />
	<field name="lane6_seed_prbs31"               offset="0x18.0"   size="0x0.31" access="RW" descr="" />
	<field name="lane7_seed_prbs31"               offset="0x1c.0"   size="0x0.31" access="RW" descr="" />
	<field name="lane1_seed_prbs13"               offset="0x20.0"   size="0x0.13" access="RW" descr="" />
	<field name="lane0_seed_prbs13"               offset="0x20.16"  size="0x0.13" access="RW" descr="" />
	<field name="lane3_seed_prbs13"               offset="0x24.0"   size="0x0.13" access="RW" descr="" />
	<field name="lane2_seed_prbs13"               offset="0x24.16"  size="0x0.13" access="RW" descr="" />
	<field name="lane5_seed_prbs13"               offset="0x28.0"   size="0x0.13" access="RW" descr="" />
	<field name="lane4_seed_prbs13"               offset="0x28.16"  size="0x0.13" access="RW" descr="" />
	<field name="lane7_seed_prbs13"               offset="0x2c.0"   size="0x0.13" access="RW" descr="" />
	<field name="lane6_seed_prbs13"               offset="0x2c.16"  size="0x0.13" access="RW" descr="" />
</node>

<node name="ef_sltr_afe_prime_v1_ext"             size="0x8.0" descr="" >
	<field name="e_group17"                       offset="0x0.0"    size="0x0.16" access="RO" descr="" />
	<field name="e_group15"                       offset="0x0.16"   size="0x0.16" access="RO" descr="" />
	<field name="e_group16"                       offset="0x4.2"    size="0x0.1" access="RO" descr="" />
	<field name="e_group14"                       offset="0x4.3"    size="0x0.8" access="RO" descr="" />
	<field name="e_group13"                       offset="0x4.11"   size="0x0.6" access="RO" descr="" />
	<field name="e_group12"                       offset="0x4.17"   size="0x0.3" access="RO" descr="" />
	<field name="e_group11"                       offset="0x4.20"   size="0x0.6" access="RO" descr="" />
	<field name="e_group10"                       offset="0x4.26"   size="0x0.3" access="RO" descr="" />
	<field name="e_group9"                        offset="0x4.29"   size="0x0.3" access="RO" descr="" />
</node>

<node name="enum_entry"                           size="0x4.0" descr="" >
</node>

<node name="eth_2819_cntrs_grp_data_layout_ext"   size="0xf8.0" descr="" >
	<field name="ether_stats_drop_events_high"    offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_drop_events_low"     offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_octets_high"         offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_octets_low"          offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts_high"           offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts_low"            offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_broadcast_pkts_high" offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_broadcast_pkts_low"  offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_multicast_pkts_high" offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_multicast_pkts_low"  offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_crc_align_errors_high" offset="0x28.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_crc_align_errors_low" offset="0x2c.0"  size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_undersize_pkts_high" offset="0x30.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_undersize_pkts_low"  offset="0x34.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_oversize_pkts_high"  offset="0x38.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_oversize_pkts_low"   offset="0x3c.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_fragments_high"      offset="0x40.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_fragments_low"       offset="0x44.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_jabbers_high"        offset="0x48.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_jabbers_low"         offset="0x4c.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_collisions_high"     offset="0x50.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_collisions_low"      offset="0x54.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts64octets_high"   offset="0x58.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts64octets_low"    offset="0x5c.0"   size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts65to127octets_high" offset="0x60.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts65to127octets_low" offset="0x64.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts128to255octets_high" offset="0x68.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts128to255octets_low" offset="0x6c.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts256to511octets_high" offset="0x70.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts256to511octets_low" offset="0x74.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts512to1023octets_high" offset="0x78.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts512to1023octets_low" offset="0x7c.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts1024to1518octets_high" offset="0x80.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts1024to1518octets_low" offset="0x84.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts1519to2047octets_high" offset="0x88.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts1519to2047octets_low" offset="0x8c.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts2048to4095octets_high" offset="0x90.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts2048to4095octets_low" offset="0x94.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts4096to8191octets_high" offset="0x98.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts4096to8191octets_low" offset="0x9c.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts8192to10239octets_high" offset="0xa0.0" size="0x4.0" access="RO" descr="" />
	<field name="ether_stats_pkts8192to10239octets_low" offset="0xa4.0" size="0x4.0" access="RO" descr="" />
</node>

<node name="eth_2863_cntrs_grp_data_layout_ext"   size="0xf8.0" descr="" >
	<field name="if_in_octets_high"               offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="if_in_octets_low"                offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="if_in_ucast_pkts_high"           offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="if_in_ucast_pkts_low"            offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="if_in_discards_high"             offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_in_discards_low"              offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_in_errors_high"               offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_in_errors_low"                offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_in_unknown_protos_high"       offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_in_unknown_protos_low"        offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_out_octets_high"              offset="0x28.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_out_octets_low"               offset="0x2c.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_out_ucast_pkts_high"          offset="0x30.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_out_ucast_pkts_low"           offset="0x34.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_out_discards_high"            offset="0x38.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_out_discards_low"             offset="0x3c.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_out_errors_high"              offset="0x40.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_out_errors_low"               offset="0x44.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_in_multicast_pkts_high"       offset="0x48.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_in_multicast_pkts_low"        offset="0x4c.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_in_broadcast_pkts_high"       offset="0x50.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_in_broadcast_pkts_low"        offset="0x54.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_out_multicast_pkts_high"      offset="0x58.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_out_multicast_pkts_low"       offset="0x5c.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_out_broadcast_pkts_high"      offset="0x60.0"   size="0x4.0" access="RO" descr="" />
	<field name="if_out_broadcast_pkts_low"       offset="0x64.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="eth_3635_cntrs_grp_data_layout_ext"   size="0xf8.0" descr="" >
	<field name="dot3stats_alignment_errors_high" offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_alignment_errors_low"  offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_fcs_errors_high"       offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_fcs_errors_low"        offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_single_collision_frames_high" offset="0x10.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_single_collision_frames_low" offset="0x14.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_multiple_collision_frames_high" offset="0x18.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_multiple_collision_frames_low" offset="0x1c.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_sqe_test_errors_high"  offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_sqe_test_errors_low"   offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_deferred_transmissions_high" offset="0x28.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_deferred_transmissions_low" offset="0x2c.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_late_collisions_high"  offset="0x30.0"   size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_late_collisions_low"   offset="0x34.0"   size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_excessive_collisions_high" offset="0x38.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_excessive_collisions_low" offset="0x3c.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_internal_mac_transmit_errors_high" offset="0x40.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_internal_mac_transmit_errors_low" offset="0x44.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_carrier_sense_errors_high" offset="0x48.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_carrier_sense_errors_low" offset="0x4c.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_frame_too_longs_high"  offset="0x50.0"   size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_frame_too_longs_low"   offset="0x54.0"   size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_internal_mac_receive_errors_high" offset="0x58.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_internal_mac_receive_errors_low" offset="0x5c.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_symbol_errors_high"    offset="0x60.0"   size="0x4.0" access="RO" descr="" />
	<field name="dot3stats_symbol_errors_low"     offset="0x64.0"   size="0x4.0" access="RO" descr="" />
	<field name="dot3control_in_unknown_opcodes_high" offset="0x68.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3control_in_unknown_opcodes_low" offset="0x6c.0" size="0x4.0" access="RO" descr="" />
	<field name="dot3in_pause_frames_high"        offset="0x70.0"   size="0x4.0" access="RO" descr="" />
	<field name="dot3in_pause_frames_low"         offset="0x74.0"   size="0x4.0" access="RO" descr="" />
	<field name="dot3out_pause_frames_high"       offset="0x78.0"   size="0x4.0" access="RO" descr="" />
	<field name="dot3out_pause_frames_low"        offset="0x7c.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="eth_discard_cntrs_grp_ext"            size="0xf8.0" descr="" >
	<field name="ingress_general_high"            offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="ingress_general_low"             offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="ingress_policy_engine_high"      offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="ingress_policy_engine_low"       offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="ingress_vlan_membership_high"    offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="ingress_vlan_membership_low"     offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="ingress_tag_frame_type_high"     offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="ingress_tag_frame_type_low"      offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_vlan_membership_high"     offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_vlan_membership_low"      offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="loopback_filter_high"            offset="0x28.0"   size="0x4.0" access="RO" descr="" />
	<field name="loopback_filter_low"             offset="0x2c.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_general_high"             offset="0x30.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_general_low"              offset="0x34.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_link_down_high"           offset="0x38.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_link_down_low"            offset="0x3c.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_hoq_high"                 offset="0x40.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_hoq_low"                  offset="0x44.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_isolation_high"             offset="0x48.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_isolation_low"              offset="0x4c.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_policy_engine_high"       offset="0x50.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_policy_engine_low"        offset="0x54.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_stp_filter_high"          offset="0x60.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_stp_filter_low"           offset="0x64.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_hoq_stall_high"           offset="0x68.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_hoq_stall_low"            offset="0x6c.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_sll_high"                 offset="0x70.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_sll_low"                  offset="0x74.0"   size="0x4.0" access="RO" descr="" />
	<field name="ingress_discard_all_high"        offset="0x78.0"   size="0x4.0" access="RO" descr="" />
	<field name="ingress_discard_all_low"         offset="0x7c.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_force_discard_high"       offset="0x88.0"   size="0x4.0" access="RO" descr="" />
	<field name="egress_force_discard_low"        offset="0x8c.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="eth_extended_cntrs_grp_data_layout_ext" size="0xf8.0" descr="" >
	<field name="port_transmit_wait_high"         offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="port_transmit_wait_low"          offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="ecn_marked_high"                 offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="ecn_marked_low"                  offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="no_buffer_discard_mc_high"       offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="no_buffer_discard_mc_low"        offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_ebp_high"                     offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_ebp_low"                      offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_ebp_high"                     offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_ebp_low"                      offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_buffer_almost_full_high"      offset="0x28.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_buffer_almost_full_low"       offset="0x2c.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_buffer_full_high"             offset="0x30.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_buffer_full_low"              offset="0x34.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_icrc_encapsulated_high"       offset="0x38.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_icrc_encapsulated_low"        offset="0x3c.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts64octets_high"      offset="0x50.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts64octets_low"       offset="0x54.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts65to127octets_high" offset="0x58.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts65to127octets_low"  offset="0x5c.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts128to255octets_high" offset="0x60.0"  size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts128to255octets_low" offset="0x64.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts256to511octets_high" offset="0x68.0"  size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts256to511octets_low" offset="0x6c.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts512to1023octets_high" offset="0x70.0" size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts512to1023octets_low" offset="0x74.0"  size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts1024to1518octets_high" offset="0x78.0" size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts1024to1518octets_low" offset="0x7c.0" size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts1519to2047octets_high" offset="0x80.0" size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts1519to2047octets_low" offset="0x84.0" size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts2048to4095octets_high" offset="0x88.0" size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts2048to4095octets_low" offset="0x8c.0" size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts4096to8191octets_high" offset="0x90.0" size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts4096to8191octets_low" offset="0x94.0" size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts8192to10239octets_high" offset="0x98.0" size="0x4.0" access="RO" descr="" />
	<field name="tx_stats_pkts8192to10239octets_low" offset="0x9c.0" size="0x4.0" access="RO" descr="" />
	<field name="ece_marked_high"                 offset="0xa0.0"   size="0x4.0" access="RO" descr="" />
	<field name="ece_marked_low"                  offset="0xa4.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_int_cksm_err_high"            offset="0xa8.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_int_cksm_err_low"             offset="0xac.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="eth_per_prio_grp_data_layout_ext"     size="0xf8.0" descr="" >
	<field name="rx_octets_high"                  offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="rx_octets_low"                   offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="rx_frames_high"                  offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_frames_low"                   offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_octets_high"                  offset="0x28.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_octets_low"                   offset="0x2c.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_frames_high"                  offset="0x48.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_frames_low"                   offset="0x4c.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_pause_high"                   offset="0x50.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_pause_low"                    offset="0x54.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_pause_duration_high"          offset="0x58.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_pause_duration_low"           offset="0x5c.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_pause_high"                   offset="0x60.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_pause_low"                    offset="0x64.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_pause_duration_high"          offset="0x68.0"   size="0x4.0" access="RO" descr="" />
	<field name="tx_pause_duration_low"           offset="0x6c.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_pause_transition_high"        offset="0x70.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_pause_transition_low"         offset="0x74.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_discards_high"                offset="0x78.0"   size="0x4.0" access="RO" descr="" />
	<field name="rx_discards_low"                 offset="0x7c.0"   size="0x4.0" access="RO" descr="" />
	<field name="device_stall_minor_watermark_cnt_high" offset="0x80.0" size="0x4.0" access="RO" descr="" />
	<field name="device_stall_minor_watermark_cnt_low" offset="0x84.0" size="0x4.0" access="RO" descr="" />
	<field name="device_stall_critical_watermark_cnt_high" offset="0x88.0" size="0x4.0" access="RO" descr="" />
	<field name="device_stall_critical_watermark_cnt_low" offset="0x8c.0" size="0x4.0" access="RO" descr="" />
</node>

<node name="eth_per_traffic_class_layout_ext"     size="0xf8.0" descr="" >
	<field name="transmit_queue_high"             offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="transmit_queue_low"              offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="no_buffer_discard_uc_high"       offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="no_buffer_discard_uc_low"        offset="0xc.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="fatal_cause_ext"                      size="0xa0.0" descr="" >
	<field name="cause_id"                        offset="0x0.0"    size="0x0.20" access="RO" descr="" />
	<field name="fw_cause"                        offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="test"                            offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="tile_index"                      offset="0x4.16"   size="0x0.6" access="RO" descr="" />
	<field name="tile_v"                          offset="0x4.23"   size="0x0.1" access="RO" descr="" />
</node>

<node name="fw_assert_ext"                        size="0xa0.0" descr="" >
	<field name="assert_var0"                     offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="assert_var1"                     offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="assert_var2"                     offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="assert_var3"                     offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="assert_var4"                     offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="assert_exinstptr"                offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="assert_callra"                   offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="ext_synd"                        offset="0x1c.0"   size="0x0.16" access="RO" descr="" />
	<field name="tile_index"                      offset="0x1c.16"  size="0x0.6" access="RO" descr="" />
	<field name="tile_v"                          offset="0x1c.23"  size="0x0.1" access="RO" descr="" />
	<field name="oe"                              offset="0x1c.24"  size="0x0.1" access="RO" descr="" />
	<field name="test"                            offset="0x1c.31"  size="0x0.1" access="RO" descr="" />
	<field name="assert_string"                   offset="0x20.0"   size="0x80.0" access="RO" high_bound="31" low_bound="0" descr="" />
</node>

<node name="gfer_ext"                             size="0xcc.0" descr="" >
	<field name="block_index"                     offset="0x0.10"   size="0x0.5" access="RW" descr="" />
	<field name="total_blocks"                    offset="0x0.15"   size="0x0.5" access="RW" descr="" />
	<field name="data_length"                     offset="0x0.20"   size="0x0.8" access="RW" descr="" />
	<field name="version"                         offset="0x0.28"   size="0x0.4" access="RW" descr="" />
	<field name="event_sequence_number"           offset="0x4.0"    size="0x4.0" access="RW" descr="" />
	<field name="data"                            offset="0x8.0"    size="0xc4.0" access="RW" high_bound="48" low_bound="0" descr="" />
</node>

<node name="ghpkt_ext"                            size="0x10.0" descr="" >
	<field name="trap_id"                         offset="0x0.0"    size="0x0.10" access="INDEX" descr="" />
	<field name="action"                          offset="0x0.20"   size="0x0.4" access="RW" enum="NOP=0x0,TRAP=0x1" descr="" />
</node>

<node name="gndr_ext"                             size="0x40.0" descr="" >
	<field name="node_description"                offset="0x0.0"    size="0x40.0" access="RW" high_bound="15" low_bound="0" descr="" />
</node>

<node name="gplid_ext"                            size="0x10.0" descr="" >
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="lid"                             offset="0x4.0"    size="0x0.20" access="RO" descr="" />
</node>

<node name="gsguid_ext"                           size="0x10.0" descr="" >
	<field name="system_guid_h"                   offset="0x8.0"    size="0x4.0" access="RW" descr="" />
	<field name="system_guid_l"                   offset="0xc.0"    size="0x4.0" access="RW" descr="" />
</node>

<node name="hst_link_eth_enabled_ext"             size="0x4.0" descr="" >
	<field name="link_eth_active"                 offset="0x0.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="hst_link_ib_enabled_ext"              size="0x4.0" descr="" >
	<field name="link_speed_active"               offset="0x0.0"    size="0x0.16" access="RO" enum="SDR=0x1,DDR=0x2,QDR=0x4,FDR10=0x8,FDR=0x10,EDR=0x20,HDR=0x40,NDR=0x80,XDR=0x100" descr="" />
	<field name="link_width_active"               offset="0x0.16"   size="0x0.16" access="RO" descr="" />
</node>

<node name="hst_link_nvlink_enabled_ext"          size="0x4.0" descr="" >
	<field name="link_nvlink_active"              offset="0x0.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="kvd_im_stop_ext"                      size="0xa0.0" descr="" >
	<field name="pipes_mask"                      offset="0x0.0"    size="0x0.16" access="RO" descr="" />
	<field name="oe"                              offset="0x0.24"   size="0x0.1" access="RO" descr="" />
</node>

<node name="lane_2_module_mapping_ext"            size="0x4.0" descr="" >
	<field name="module"                          offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="slot_index"                      offset="0x0.8"    size="0x0.4" access="RW" descr="" />
	<field name="tx_lane"                         offset="0x0.16"   size="0x0.4" access="RW" descr="" />
	<field name="rx_lane"                         offset="0x0.24"   size="0x0.4" access="RW" descr="" />
</node>

<node name="ltx_logger_ext"                       size="0x8.0" descr="" >
	<field name="ltx_status"                      offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="ltx_fail_reason"                 offset="0x0.1"    size="0x0.5" access="RO" descr="" />
	<field name="ltx_retry_count"                 offset="0x0.6"    size="0x0.5" access="RO" descr="" />
	<field name="effective_errors"                offset="0x0.11"   size="0x0.1" access="RO" descr="" />
	<field name="highest_non_zero_hist"           offset="0x0.12"   size="0x0.5" access="RO" descr="" />
	<field name="raw_ber_magnitude"               offset="0x0.17"   size="0x0.8" access="RO" descr="" />
	<field name="prbs_ber_magnitude"              offset="0x0.25"   size="0x0.5" access="RO" descr="" />
	<field name="ltx_retry_fail_count"            offset="0x4.6"    size="0x0.5" access="RO" descr="" />
	<field name="raw_ber_mantissa"                offset="0x4.17"   size="0x0.4" access="RO" descr="" />
	<field name="raw_ber_mantissa_float"          offset="0x4.21"   size="0x0.4" access="RO" descr="" />
</node>

<node name="mcam_reg_ext"                         size="0x48.0" descr="" >
	<field name="access_reg_group"                offset="0x0.0"    size="0x0.8" access="INDEX" enum="First_128_REG_ID=0x0,Register_IDs_0x9080=0x1,Register_IDs_0x9100=0x2,Register_IDs_0x9180=0x3" descr="" />
	<field name="feature_group"                   offset="0x0.16"   size="0x0.8" access="INDEX" enum="enhanced_features=0x0" descr="" />
	<field name="mng_access_reg_cap_mask"         offset="0x8.0"    size="0x10.0" access="RO" enum="MFCR_0x9001=0x2,MFSC_0x9002=0x4,MFSM_0x9003=0x8,MFSL_0x9004=0x10,MGCR_0x903A=0x4000000,MPPF_0x9049=0x200,MCAP_0x907F=0x80000000" high_bound="3" low_bound="0" descr="" />
	<field name="mng_feature_cap_mask"            offset="0x28.0"   size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
</node>

<node name="mcc_reg_ext"                          size="0x20.0" descr="" >
	<field name="instruction"                     offset="0x0.0"    size="0x0.8" access="RW" enum="LOCK_UPDATE_HANDLE=0x1,RELEASE_UPDATE_HANDLE=0x2,UPDATE_COMPONENT=0x3,VERIFY_COMPONENT=0x4,ACTIVATE=0x6,READ_COMPONENT=0x7,CANCEL=0x8,CHECK_UPDATE_HANDLE=0x9,FORCE_HANDLE_RELEASE=0xa,READ_PENDING_COMPONENT=0xb,DOWNSRTEAM_DEVICE_TRANSFER=0xc" descr="" />
	<field name="activation_delay_sec"            offset="0x0.8"    size="0x0.8" access="RW" descr="" />
	<field name="time_elapsed_since_last_cmd"     offset="0x0.16"   size="0x0.12" access="RO" descr="" />
	<field name="component_index"                 offset="0x4.0"    size="0x0.16" access="INDEX" descr="" />
	<field name="update_handle"                   offset="0x8.0"    size="0x0.24" access="RW" descr="" />
	<field name="retry_on_error"                  offset="0x8.29"   size="0x0.1" access="RW" enum="reserved=0x0" descr="" />
	<field name="no_stop_on_error"                offset="0x8.30"   size="0x0.1" access="RW" enum="stop_on_error=0x0,do_not_stop_on_error=0x1" descr="" />
	<field name="auto_update"                     offset="0x8.31"   size="0x0.1" access="WO" descr="" />
	<field name="control_state"                   offset="0xc.0"    size="0x0.4" access="RO" enum="IDLE=0x0,LOCKED=0x1,INITIALIZE=0x2,DOWNLOAD=0x3,VERIFY=0x4,APPLY=0x5,ACTIVATE=0x6,UPLOAD=0x7,UPLOAD_PENDING=0x8,DOWNSRTEAM_DEVICE_TRANSFER=0x9" descr="" />
	<field name="error_count"                     offset="0xc.4"    size="0x0.4" access="RO" descr="" />
	<field name="error_code"                      offset="0xc.8"    size="0x0.8" access="RO" descr="" />
	<field name="control_progress"                offset="0xc.16"   size="0x0.7" access="RO" descr="" />
	<field name="handle_owner_host_id"            offset="0xc.24"   size="0x0.4" access="RO" descr="" />
	<field name="handle_owner_type"               offset="0xc.28"   size="0x0.4" access="RO" descr="" />
	<field name="component_size"                  offset="0x10.0"   size="0x4.0" access="WO" descr="" />
	<field name="device_type"                     offset="0x14.0"   size="0x0.8" access="INDEX" enum="Switch_or_NIC=0x0,Gearbox=0x1" descr="" />
	<field name="warning_code"                    offset="0x14.8"   size="0x0.8" access="RO" descr="" />
	<field name="device_index"                    offset="0x14.16"  size="0x0.12" access="INDEX" descr="" />
	<field name="device_index_size"               offset="0x18.0"   size="0x0.12" access="RW" descr="" />
	<field name="rejected_device_index"           offset="0x18.16"  size="0x0.12" access="RO" descr="" />
	<field name="component_specific_err_code"     offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="mcce_reg_ext"                         size="0x40.0" descr="" >
	<field name="error_count"                     offset="0x0.0"    size="0x0.4" access="RO" descr="" />
	<field name="opcode"                          offset="0x0.7"    size="0x0.1" access="OP" enum="no_op=0x0,clear=0x1" descr="" />
	<field name="entries"                         offset="0x4.0"    size="0x3c.0" subnode="ef_mcce_entry_v1_ext" access="RO" high_bound="14" low_bound="0" descr="" />
</node>

<node name="mcda_reg_ext"                         size="0x90.0" descr="" >
	<field name="update_handle"                   offset="0x0.0"    size="0x0.24" access="RW" descr="" />
	<field name="offset"                          offset="0x4.0"    size="0x4.0" access="RW" descr="" />
	<field name="size"                            offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="data"                            offset="0x10.0"   size="0x80.0" access="RW" high_bound="31" low_bound="0" descr="" />
</node>

<node name="mcdd_reg_ext"                         size="0x20.0" descr="" >
	<field name="update_handle"                   offset="0x0.0"    size="0x0.24" access="RW" descr="" />
	<field name="offset"                          offset="0x4.0"    size="0x4.0" access="RW" descr="" />
	<field name="size"                            offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="data_page_phys_addr_msb"         offset="0x10.0"   size="0x4.0" access="RW" descr="" />
	<field name="data_page_phys_addr_lsb"         offset="0x14.0"   size="0x4.0" access="RW" descr="" />
	<field name="mailbox_page_phys_addr_msb"      offset="0x18.0"   size="0x4.0" access="RW" descr="" />
	<field name="mailbox_page_phys_addr_lsb"      offset="0x1c.0"   size="0x4.0" access="RW" descr="" />
</node>

<node name="mcia_ext"                             size="0x94.0" descr="" >
	<field name="status"                          offset="0x0.0"    size="0x0.8" access="RO" descr="" />
	<field name="slot_index"                      offset="0x0.12"   size="0x0.4" access="INDEX" descr="" />
	<field name="module"                          offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="l"                               offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="device_address"                  offset="0x4.0"    size="0x0.16" access="INDEX" descr="" />
	<field name="page_number"                     offset="0x4.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="i2c_device_address"              offset="0x4.24"   size="0x0.8" access="INDEX" descr="" />
	<field name="size"                            offset="0x8.0"    size="0x0.16" access="INDEX" descr="" />
	<field name="bank_number"                     offset="0x8.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="passwd_length"                   offset="0x8.28"   size="0x0.1" access="OP" descr="" />
	<field name="password"                        offset="0xc.0"    size="0x4.0" access="OP" descr="" />
	<field name="dword"                           offset="0x10.0"   size="0x80.0" access="RW" high_bound="31" low_bound="0" descr="" />
	<field name="password_msb"                    offset="0x90.0"   size="0x4.0" access="RW" descr="" />
</node>

<node name="mcqi_activation_method_ext"           size="0x7c.0" descr="" >
	<field name="all_hosts_sync"                  offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="auto_activate"                   offset="0x0.1"    size="0x0.1" access="RO" descr="" />
	<field name="pending_fw_reset"                offset="0x0.2"    size="0x0.1" access="RO" descr="" />
	<field name="pending_server_reboot"           offset="0x0.3"    size="0x0.1" access="RO" descr="" />
	<field name="pending_server_dc_power_cycle"   offset="0x0.4"    size="0x0.1" access="RO" descr="" />
	<field name="pending_server_ac_power_cycle"   offset="0x0.5"    size="0x0.1" access="RO" descr="" />
	<field name="self_activation"                 offset="0x0.6"    size="0x0.1" access="RO" descr="" />
</node>

<node name="mcqi_cap_ext"                         size="0x7c.0" descr="" >
	<field name="supported_info_bitmask"          offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="component_size"                  offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="max_component_size"              offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="mcda_max_write_size"             offset="0xc.0"    size="0x0.16" access="RO" descr="" />
	<field name="log_mcda_word_size"              offset="0xc.28"   size="0x0.4" access="RO" descr="" />
	<field name="match_base_guid_mac"             offset="0x10.26"  size="0x0.1" access="RW" descr="" />
	<field name="check_user_timestamp"            offset="0x10.27"  size="0x0.1" access="RW" descr="" />
	<field name="match_psid"                      offset="0x10.28"  size="0x0.1" access="RW" descr="" />
	<field name="match_chip_id"                   offset="0x10.29"  size="0x0.1" access="RW" descr="" />
	<field name="signed_updates_only"             offset="0x10.30"  size="0x0.1" access="RW" descr="" />
	<field name="rd_en"                           offset="0x10.31"  size="0x0.1" access="RO" descr="" />
</node>

<node name="mcqi_clock_source_properties_ext"     size="0x4.0" descr="" >
	<field name="image_version_minor"             offset="0x0.0"    size="0x0.4" access="RO" descr="" />
	<field name="image_version_major"             offset="0x0.4"    size="0x0.4" access="RO" descr="" />
	<field name="vendor_id"                       offset="0x0.16"   size="0x0.8" access="RO" descr="" />
</node>

<node name="mcqi_dpa_apps_info_ext"               size="0x70.0" descr="" >
	<field name="total_number_of_entries"         offset="0x0.16"   size="0x0.8" access="RO" descr="" />
	<field name="version"                         offset="0x0.24"   size="0x0.8" access="RO" descr="" />
	<field name="dpa_app_metadata"                offset="0x8.0"    size="0x68.0" subnode="mcqi_dpa_metadata_ext" access="RO" descr="" />
</node>

<node name="mcqi_dpa_metadata_ext"                size="0x68.0" descr="" >
	<field name="subtype"                         offset="0x0.0"    size="0x0.8" access="RO" descr="" />
	<field name="type"                            offset="0x0.24"   size="0x0.8" access="RO" descr="" />
	<field name="version"                         offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="length"                          offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="dpa_app_version"                 offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="dpa_os_api_version"              offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="dpa_fw_api_version"              offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
	<field name="dpa_app_uuid"                    offset="0x28.0"   size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
	<field name="dpa_app_description_string"      offset="0x40.0"   size="0x20.0" access="RO" high_bound="7" low_bound="0" descr="" />
</node>

<node name="mcqi_linkx_properties_ext"            size="0x7c.0" descr="" >
	<field name="fw_image_status_bitmap"          offset="0x0.0"    size="0x0.8" access="RO" descr="" />
	<field name="fw_image_info_bitmap"            offset="0x0.16"   size="0x0.8" access="RO" descr="" />
	<field name="image_a_minor"                   offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="image_a_major"                   offset="0x4.8"    size="0x0.8" access="RO" descr="" />
	<field name="image_a_subminor"                offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="image_b_minor"                   offset="0xc.0"    size="0x0.8" access="RO" descr="" />
	<field name="image_b_major"                   offset="0xc.8"    size="0x0.8" access="RO" descr="" />
	<field name="image_b_subminor"                offset="0x10.0"   size="0x0.16" access="RO" descr="" />
	<field name="factory_image_minor"             offset="0x14.0"   size="0x0.8" access="RO" descr="" />
	<field name="factory_image_major"             offset="0x14.8"   size="0x0.8" access="RO" descr="" />
	<field name="factory_image_subminor"          offset="0x18.0"   size="0x0.16" access="RO" descr="" />
	<field name="management_interface_protocol"   offset="0x1c.0"   size="0x0.6" access="RO" descr="" />
	<field name="activation_type"                 offset="0x1c.10"  size="0x0.4" access="RO" descr="" />
	<field name="vendor_sn"                       offset="0x20.0"   size="0x0.16" access="RO" descr="" />
</node>

<node name="mcqi_reg_data_auto_ext"               size="0x7c.0" attr_is_union="1" descr="" >
	<field name="mcqi_activation_method_ext"      offset="0x0.0"    size="0x7c.0" subnode="mcqi_activation_method_ext" access="RW" selected_by="ACTIVATION_METHOD" descr="" />
	<field name="mcqi_cap_ext"                    offset="0x0.0"    size="0x7c.0" subnode="mcqi_cap_ext" access="RW" selected_by="CAPABILITIES" descr="" />
	<field name="mcqi_clock_source_properties_ext" offset="0x0.0"   size="0x4.0" subnode="mcqi_clock_source_properties_ext" access="RW" selected_by="CLOCK_SOURCE_PROPERTIES" descr="" />
	<field name="mcqi_dpa_apps_info_ext"          offset="0x0.0"    size="0x70.0" subnode="mcqi_dpa_apps_info_ext" access="RW" selected_by="DPA_APPS_INFO" descr="" />
	<field name="mcqi_linkx_properties_ext"       offset="0x0.0"    size="0x7c.0" subnode="mcqi_linkx_properties_ext" access="RW" selected_by="LINKX_PROPERTIES" descr="" />
	<field name="mcqi_version_ext"                offset="0x0.0"    size="0x7c.0" subnode="mcqi_version_ext" access="RW" selected_by="VERSION" descr="" />
</node>

<node name="mcqi_reg_ext"                         size="0x94.0" descr="" >
	<field name="component_index"                 offset="0x0.0"    size="0x0.16" access="INDEX" descr="" />
	<field name="device_index"                    offset="0x0.16"   size="0x0.12" access="INDEX" descr="" />
	<field name="read_pending_component"          offset="0x0.31"   size="0x0.1" access="INDEX" descr="" />
	<field name="device_type"                     offset="0x4.0"    size="0x0.8" access="INDEX" descr="" />
	<field name="info_type"                       offset="0x8.0"    size="0x0.5" access="INDEX" enum="CAPABILITIES=0x0,VERSION=0x1,ACTIVATION_METHOD=0x5,LINKX_PROPERTIES=0x6,CLOCK_SOURCE_PROPERTIES=0x7,DPA_APPS_INFO=0x9" descr="" />
	<field name="info_size"                       offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="offset"                          offset="0x10.0"   size="0x4.0" access="INDEX" descr="" />
	<field name="data_size"                       offset="0x14.0"   size="0x0.16" access="INDEX" descr="" />
	<field name="data"                            offset="0x18.0"   size="0x7c.0" subnode="mcqi_reg_data_auto_ext" access="RO" union_selector="$(parent).info_type" descr="" />
</node>

<node name="mcqi_version_ext"                     size="0x7c.0" descr="" >
	<field name="version_string_length"           offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="user_defined_time_valid"         offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="build_time_valid"                offset="0x0.29"   size="0x0.1" access="RW" descr="" />
	<field name="version"                         offset="0x4.0"    size="0x4.0" access="RW" descr="" />
	<field name="build_time"                      offset="0x8.0"    size="0x8.0" subnode="date_time_layout_ext" access="RW" descr="" />
	<field name="user_defined_time"               offset="0x10.0"   size="0x8.0" subnode="date_time_layout_ext" access="RW" descr="" />
	<field name="build_tool_version"              offset="0x18.0"   size="0x4.0" access="RW" descr="" />
	<field name="version_string"                  offset="0x20.24"  size="0x5c.0" access="RW" high_bound="91" low_bound="0" descr="" />
</node>

<node name="mcqs_reg_ext"                         size="0x10.0" descr="" >
	<field name="component_index"                 offset="0x0.0"    size="0x0.16" access="INDEX" descr="" />
	<field name="device_index"                    offset="0x0.16"   size="0x0.12" access="INDEX" descr="" />
	<field name="component_not_supported"         offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="last_index_flag"                 offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="identifier"                      offset="0x4.0"    size="0x0.16" access="RO" enum="BOOT_IMG=0x1,OEM_NVCONFIG=0x4,MLNX_NVCONFIG=0x5,CS_TOKEN=0x6,DBG_TOKEN=0x7,Gearbox=0xa,CC_ALGO=0xb,LINKX_IMG=0xc,CRYPTO_TO_COMMISSIONING=0xd,RMCS_TOKEN=0xe,RMDT_TOKEN=0xf,CRCS_TOKEN=0x10,CRDT_TOKEN=0x11,CLOCK_SYNC_EEPROM=0x12,DIGITAL_CACERT=0x15,DIGITAL_CACERT_REMOVAL=0x17,LINKX_FW_ELS=0x1a,DPA_COMPONENT=0x1c,DPA_COMPONENT_REMOVAL=0x1d,MTDT_TOKEN=0x1e,PSC_TOKEN=0x20" descr="" />
	<field name="component_update_state"          offset="0x8.0"    size="0x0.4" access="RO" enum="IDLE=0x0,IN_PROGRESS=0x1,APPLIED=0x2,ACTIVE=0x3,ACTIVE_PENDING_RESET=0x4,FAILED=0x5,CANCELED=0x6,BUSY=0x7" descr="" />
	<field name="component_status"                offset="0x8.4"    size="0x0.5" access="RO" enum="NOT_PRESENT=0x0,PRESENT=0x1,IN_USE=0x2" descr="" />
	<field name="progress"                        offset="0x8.9"    size="0x0.7" access="RO" descr="" />
	<field name="device_type"                     offset="0xc.0"    size="0x0.8" access="INDEX" descr="" />
	<field name="last_update_state_changer_host_id" offset="0xc.24" size="0x0.4" access="RO" descr="" />
	<field name="last_update_state_changer_type"  offset="0xc.28"   size="0x0.4" access="RO" enum="unspecified=0x0,Chassis_BMC=0x1,MAD=0x2,BMC=0x3,command_interface=0x4,ICMD=0x5" descr="" />
</node>

<node name="mdir_reg_ext"                         size="0x40.0" descr="" >
	<field name="device_id"                       offset="0x0.0"    size="0x20.0" access="RO" high_bound="7" low_bound="0" descr="" />
</node>

<node name="mdrcr_ext"                            size="0x30.0" descr="" >
	<field name="device_type"                     offset="0x0.0"    size="0x0.8" access="INDEX" descr="" />
	<field name="device_index"                    offset="0x4.0"    size="0x0.12" access="INDEX" descr="" />
	<field name="all"                             offset="0x4.31"   size="0x0.1" access="INDEX" descr="" />
	<field name="rst_op"                          offset="0xc.0"    size="0x0.3" access="RW" descr="" />
	<field name="rst_status"                      offset="0xc.16"   size="0x0.4" access="RO" descr="" />
</node>

<node name="mdsr_reg_ext"                         size="0x30.0" descr="" >
	<field name="status"                          offset="0x0.0"    size="0x0.4" access="RO" descr="" />
	<field name="additional_info"                 offset="0x0.8"    size="0x0.6" access="RO" descr="" />
	<field name="type_of_token"                   offset="0x0.24"   size="0x0.8" access="INDEX" descr="" />
	<field name="revoke_version"                  offset="0x4.30"   size="0x0.1" access="WO" descr="" />
	<field name="end"                             offset="0x4.31"   size="0x0.1" access="WO" descr="" />
	<field name="time_left"                       offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="token_config"                    offset="0xc.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="merr_ext"                             size="0x14.0" descr="" >
	<field name="ent_type"                        offset="0x0.0"    size="0x0.4" access="INDEX" descr="" />
	<field name="current_index"                   offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="target_index"                    offset="0x4.0"    size="0x0.8" access="RW" descr="" />
</node>

<node name="mfba_reg_ext"                         size="0x10c.0" descr="" >
	<field name="fs"                              offset="0x0.4"    size="0x0.2" access="INDEX" descr="" />
	<field name="add_cap_32b"                     offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="size"                            offset="0x4.0"    size="0x0.9" access="OP" descr="" />
	<field name="address"                         offset="0x8.0"    size="0x4.0" access="INDEX" descr="" />
	<field name="data"                            offset="0xc.0"    size="0x100.0" access="RW" high_bound="63" low_bound="0" descr="" />
</node>

<node name="mfbe_reg_ext"                         size="0xc.0" descr="" >
	<field name="fs"                              offset="0x0.4"    size="0x0.2" access="INDEX" descr="" />
	<field name="bulk_64kb_erase"                 offset="0x0.29"   size="0x0.1" access="WO" descr="" />
	<field name="bulk_32kb_erase"                 offset="0x0.30"   size="0x0.1" access="WO" descr="" />
	<field name="add_cap_32b"                     offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="address"                         offset="0x8.0"    size="0x4.0" access="INDEX" descr="" />
</node>

<node name="mfde_event_params_auto_ext"           size="0xa0.0" attr_is_union="1" descr="" >
	<field name="crspace_timeout_ext"             offset="0x0.0"    size="0xa0.0" subnode="crspace_timeout_ext" access="RW" selected_by="crspace_timeout" descr="" />
	<field name="fatal_cause_ext"                 offset="0x0.0"    size="0xa0.0" subnode="fatal_cause_ext" access="RW" selected_by="fatal_cause" descr="" />
	<field name="fw_assert_ext"                   offset="0x0.0"    size="0xa0.0" subnode="fw_assert_ext" access="RW" selected_by="fw_assert" descr="" />
	<field name="kvd_im_stop_ext"                 offset="0x0.0"    size="0xa0.0" subnode="kvd_im_stop_ext" access="RW" selected_by="kvd_im_stop" descr="" />
	<field name="riscv_exception_ext"             offset="0x0.0"    size="0xa0.0" subnode="riscv_exception_ext" access="RW" selected_by="riscv_exception" descr="" />
</node>

<node name="mfde_ext"                             size="0xb0.0" descr="" >
	<field name="event_id"                        offset="0x0.0"    size="0x0.16" access="RO" enum="crspace_timeout=0x1,kvd_im_stop=0x2,test=0x3,fw_assert=0x4,fatal_cause=0x5,long_cmd_timeout=0x6,riscv_exception=0x7" descr="" />
	<field name="severity"                        offset="0x0.16"   size="0x0.8" access="RO" enum="FATL=0x2,NRML=0x3,NTFY=0x4,INTR=0x5" descr="" />
	<field name="irisc_id"                        offset="0x0.24"   size="0x0.8" access="RO" descr="" />
	<field name="reg_attr_id"                     offset="0x4.0"    size="0x0.16" access="RO" descr="" />
	<field name="mgmt_class"                      offset="0x4.16"   size="0x0.8" access="RO" descr="" />
	<field name="packet_state"                    offset="0x4.27"   size="0x0.2" access="RO" descr="" />
	<field name="method"                          offset="0x4.29"   size="0x0.1" access="RO" enum="Query=0x0,Write=0x1" descr="" />
	<field name="notify_fw_dump_completion"       offset="0x4.31"   size="0x0.1" access="RO" descr="" />
	<field name="packet_interface"                offset="0x8.0"    size="0x0.8" access="RO" enum="Buffer_OOB0=0x0,Buffer_OOB1=0x1,Buffer_RX0=0x2,Buffer_RX1=0x3,ICMD=0x4,Buffer_PC0=0x5,CMD_IF_Driver=0x6,CMD_IF_Tools=0x7,Buffer_IPR0_QP0=0x8,Buffer_IPR0_QP1=0x9,Buffer_IPR0_N2N=0xa,Buffer_IPR0_HW_Traps=0xb,Buffer_IPR1_HW_Traps=0xc,Buffer_SMA_Traps_PBG=0xd,BMC=0xe,Buffer_MNG_SL_Q0=0x64,Buffer_MNG_SL_Q1=0x65,Buffer_MNG_SL_Q2=0x66,Buffer_MNG_SL_Q3=0x67,MNOC0=0x68,MNOC1=0x69,Buffer_MNG_SL_Q4=0x6a,Buffer_MNG_SL_Q5=0x6b" descr="" />
	<field name="packet_cmd_type"                 offset="0x8.8"    size="0x0.2" access="RO" descr="" />
	<field name="tile_index"                      offset="0x8.16"   size="0x0.6" access="RO" descr="" />
	<field name="tile_v"                          offset="0x8.23"   size="0x0.1" access="RO" descr="" />
	<field name="packet_state_sticky"             offset="0x8.27"   size="0x0.2" access="RO" descr="" />
	<field name="event_params"                    offset="0x10.0"   size="0xa0.0" subnode="mfde_event_params_auto_ext" access="RW" union_selector="$(parent).event_id" descr="" />
</node>

<node name="mfpa_reg_ext"                         size="0x20.0" descr="" >
	<field name="fs"                              offset="0x0.4"    size="0x0.2" access="INDEX" descr="" />
	<field name="add_cap_32b"                     offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="boot_address"                    offset="0x4.0"    size="0x4.0" access="RW" descr="" />
	<field name="flash_num"                       offset="0x10.0"   size="0x0.4" access="RO" descr="" />
	<field name="sub_sector_wrp_en"               offset="0x10.16"  size="0x0.1" access="RO" descr="" />
	<field name="sector_wrp_en"                   offset="0x10.17"  size="0x0.1" access="RO" descr="" />
	<field name="bulk_64kb_erase_en"              offset="0x10.29"  size="0x0.1" access="RO" descr="" />
	<field name="bulk_32kb_erase_en"              offset="0x10.30"  size="0x0.1" access="RO" descr="" />
	<field name="wip"                             offset="0x10.31"  size="0x0.1" access="RO" descr="" />
	<field name="jedec_id"                        offset="0x14.0"   size="0x0.24" access="RO" descr="" />
	<field name="sector_size"                     offset="0x18.0"   size="0x0.10" access="RO" descr="" />
	<field name="block_alignment"                 offset="0x18.16"  size="0x0.8" access="RO" descr="" />
	<field name="block_size"                      offset="0x18.24"  size="0x0.8" access="RO" descr="" />
	<field name="capability_mask"                 offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="mfsv_reg_ext"                         size="0x30.0" descr="" >
	<field name="efuses_prog_en"                  offset="0x0.0"    size="0x0.1" access="RW" descr="" />
	<field name="fw_sec_ver_stat"                 offset="0x0.1"    size="0x0.2" access="RO" descr="" />
	<field name="efuses_prog_method"              offset="0x0.3"    size="0x0.1" access="RO" descr="" />
	<field name="fuse_failure"                    offset="0x0.8"    size="0x0.2" access="RO" descr="" />
	<field name="img_sec_ver"                     offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="efuses_sec_ver"                  offset="0x8.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="mgcr_reg_ext"                         size="0x20.0" descr="" >
	<field name="segment"                         offset="0x0.0"    size="0x0.8" access="INDEX" descr="" />
	<field name="segments_count"                  offset="0x0.8"    size="0x0.8" access="RO" descr="" />
	<field name="GPIO_data_in"                    offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="GPIO_data_out"                   offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="GPIO_set"                        offset="0xc.0"    size="0x4.0" access="WO" descr="" />
	<field name="GPIO_clear"                      offset="0x10.0"   size="0x4.0" access="WO" descr="" />
	<field name="GPIO_access_en"                  offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="direction"                       offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="drive_type"                      offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="mgir_dev_info_ext"                    size="0x1c.0" descr="" >
	<field name="dev_branch_tag"                  offset="0x0.24"   size="0x1c.0" access="RO" high_bound="27" low_bound="0" descr="" />
</node>

<node name="mgir_ext"                             size="0xa0.0" descr="" >
	<field name="hw_info"                         offset="0x0.0"    size="0x20.0" subnode="mgir_hardware_info_ext" access="RW" descr="" />
	<field name="fw_info"                         offset="0x20.0"   size="0x40.0" subnode="mgir_fw_info_ext" access="RW" descr="" />
	<field name="sw_info"                         offset="0x60.0"   size="0x20.0" subnode="mgir_sw_info_ext" access="RW" descr="" />
	<field name="dev_info"                        offset="0x80.0"   size="0x1c.0" subnode="mgir_dev_info_ext" access="RW" descr="" />
</node>

<node name="mgir_fw_info_ext"                     size="0x40.0" descr="" >
	<field name="sub_minor"                       offset="0x0.0"    size="0x0.8" access="RO" descr="" />
	<field name="minor"                           offset="0x0.8"    size="0x0.8" access="RO" descr="" />
	<field name="major"                           offset="0x0.16"   size="0x0.8" access="RO" descr="" />
	<field name="secured"                         offset="0x0.24"   size="0x0.1" access="RO" descr="" />
	<field name="signed_fw"                       offset="0x0.25"   size="0x0.1" access="RO" descr="" />
	<field name="debug"                           offset="0x0.26"   size="0x0.1" access="RO" descr="" />
	<field name="dev"                             offset="0x0.27"   size="0x0.1" access="RO" descr="" />
	<field name="string_tlv"                      offset="0x0.28"   size="0x0.1" access="RO" descr="" />
	<field name="dev_sc"                          offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="build_id"                        offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="year"                            offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="day"                             offset="0x8.16"   size="0x0.8" access="RO" descr="" />
	<field name="month"                           offset="0x8.24"   size="0x0.8" access="RO" descr="" />
	<field name="hour"                            offset="0xc.0"    size="0x0.16" access="RO" descr="" />
	<field name="BKV_sub_minor"                   offset="0xc.16"   size="0x0.4" access="RO" descr="" />
	<field name="BKV_minor"                       offset="0xc.20"   size="0x0.4" access="RO" descr="" />
	<field name="BKV_major"                       offset="0xc.24"   size="0x0.4" access="RO" descr="" />
	<field name="psid"                            offset="0x10.24"  size="0x10.0" access="RO" high_bound="15" low_bound="0" descr="" />
	<field name="ini_file_version"                offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="extended_major"                  offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="extended_minor"                  offset="0x28.0"   size="0x4.0" access="RO" descr="" />
	<field name="extended_sub_minor"              offset="0x2c.0"   size="0x4.0" access="RO" descr="" />
	<field name="isfu_major"                      offset="0x30.0"   size="0x0.16" access="RO" descr="" />
	<field name="disabled_tiles_bitmap"           offset="0x30.16"  size="0x0.16" access="RO" descr="" />
	<field name="life_cycle"                      offset="0x34.0"   size="0x0.2" access="RO" descr="" />
	<field name="sec_boot"                        offset="0x34.2"   size="0x0.1" access="RO" descr="" />
	<field name="encryption"                      offset="0x34.3"   size="0x0.1" access="RO" descr="" />
	<field name="dev_state"                       offset="0x34.11"  size="0x0.1" access="RO" descr="" />
	<field name="dev_counter"                     offset="0x34.16"  size="0x0.5" access="RO" descr="" />
</node>

<node name="mgir_hardware_info_ext"               size="0x20.0" descr="" >
	<field name="device_id"                       offset="0x0.0"    size="0x0.16" access="RO" descr="" />
	<field name="device_hw_revision"              offset="0x0.16"   size="0x0.16" access="RO" descr="" />
	<field name="pvs"                             offset="0x4.0"    size="0x0.5" access="RO" descr="" />
	<field name="technology"                      offset="0x4.11"   size="0x0.5" access="RO" descr="" />
	<field name="num_ports"                       offset="0x4.16"   size="0x0.12" access="RO" descr="" />
	<field name="hw_dev_id"                       offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="vbios_variant"                   offset="0xc.0"    size="0x0.2" access="RO" descr="" />
	<field name="module_master_fw_default"        offset="0xc.16"   size="0x0.2" access="RO" descr="" />
	<field name="board_ga"                        offset="0xc.18"   size="0x0.6" access="RO" descr="" />
	<field name="cpo_indication"                  offset="0xc.27"   size="0x0.1" access="RO" descr="" />
	<field name="ga_valid"                        offset="0xc.28"   size="0x0.1" access="RO" descr="" />
	<field name="manufacturing_base_mac_47_32"    offset="0x10.0"   size="0x0.16" access="RO" descr="" />
	<field name="ga"                              offset="0x10.16"  size="0x0.6" access="RO" descr="" />
	<field name="manufacturing_base_mac_31_0"     offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="device_ticks_per_msec"           offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="uptime"                          offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="mgir_sw_info_ext"                     size="0x20.0" descr="" >
	<field name="sub_minor"                       offset="0x0.0"    size="0x0.8" access="RO" descr="" />
	<field name="minor"                           offset="0x0.8"    size="0x0.8" access="RO" descr="" />
	<field name="major"                           offset="0x0.16"   size="0x0.8" access="RO" descr="" />
	<field name="rom3_type"                       offset="0x4.0"    size="0x0.4" access="RO" descr="" />
	<field name="rom3_arch"                       offset="0x4.4"    size="0x0.4" access="RO" descr="" />
	<field name="rom2_type"                       offset="0x4.8"    size="0x0.4" access="RO" descr="" />
	<field name="rom2_arch"                       offset="0x4.12"   size="0x0.4" access="RO" descr="" />
	<field name="rom1_type"                       offset="0x4.16"   size="0x0.4" access="RO" descr="" />
	<field name="rom1_arch"                       offset="0x4.20"   size="0x0.4" access="RO" descr="" />
	<field name="rom0_type"                       offset="0x4.24"   size="0x0.4" access="RO" descr="" />
	<field name="rom0_arch"                       offset="0x4.28"   size="0x0.4" access="RO" descr="" />
	<field name="rom0_version"                    offset="0x8.0"    size="0x4.0" subnode="rom_version_ext" access="RO" descr="" />
	<field name="rom1_version"                    offset="0xc.0"    size="0x4.0" subnode="rom_version_ext" access="RO" descr="" />
	<field name="rom2_version"                    offset="0x10.0"   size="0x4.0" subnode="rom_version_ext" access="RO" descr="" />
	<field name="rom3_version"                    offset="0x14.0"   size="0x4.0" subnode="rom_version_ext" access="RO" descr="" />
</node>

<node name="mgnle_reg_ext"                        size="0x20.0" descr="" >
	<field name="le_pointer"                      offset="0x0.0"    size="0x4.0" access="INDEX" descr="" />
	<field name="lost_events"                     offset="0x4.24"   size="0x0.4" access="RO" descr="" />
	<field name="log_id"                          offset="0x4.28"   size="0x0.2" access="INDEX" enum="non_volatile=0x0,operational=0x1" descr="" />
	<field name="synced_time"                     offset="0x4.31"   size="0x0.1" access="RO" descr="" />
	<field name="time_h"                          offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="time_l"                          offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="configuration_item_header"       offset="0x10.0"   size="0xc.0" subnode="config_item_ext" access="RO" descr="" />
	<field name="log_data"                        offset="0x1c.0"   size="0x4.0" access="RO" arr_is_dynamic="1" high_bound="VARIABLE" low_bound="0" size_condition="$(parent).configuration_item_header.length" descr="" />
</node>

<node name="mgpir_ext"                            size="0xa0.0" descr="" >
	<field name="hw_info"                         offset="0x0.0"    size="0x20.0" subnode="mgpir_hw_info_ext" access="RW" descr="" />
</node>

<node name="mgpir_hw_info_ext"                    size="0x20.0" descr="" >
	<field name="slot_index"                      offset="0x0.28"   size="0x0.4" access="INDEX" descr="" />
	<field name="max_modules_per_slot"            offset="0x4.16"   size="0x0.8" access="RO" descr="" />
</node>

<node name="mhmpr_reg_ext"                        size="0x14.0" descr="" >
	<field name="upm"                             offset="0x0.0"    size="0x0.1" access="RW" descr="" />
</node>

<node name="mirc_reg_ext"                         size="0x8.0" descr="" >
	<field name="status_code"                     offset="0x0.0"    size="0x0.8" access="RO" descr="" />
</node>

<node name="mjtag_ext"                            size="0x30.0" descr="" >
	<field name="size"                            offset="0x0.0"    size="0x0.8" access="WO" descr="" />
	<field name="sequence_number"                 offset="0x0.24"   size="0x0.4" access="WO" descr="" />
	<field name="cmd"                             offset="0x0.30"   size="0x0.2" access="RW" descr="" />
	<field name="jtag_transaction_set"            offset="0x4.24"   size="0x2c.0" access="RW" high_bound="43" low_bound="0" descr="" />
</node>

<node name="mkdc_reg_ext"                         size="0x2c.0" descr="" >
	<field name="error_code"                      offset="0x0.0"    size="0x0.4" access="RO" enum="OK=0x0,BAD_SESSION_ID=0x1,BAD_KEEP_ALIVE_COUNTER=0x2,BAD_SOURCE_ADDRESS=0x3,SESSION_TIMEOUT=0x4" descr="" />
	<field name="session_id"                      offset="0x0.16"   size="0x0.16" access="INDEX" descr="" />
	<field name="current_keep_alive_counter"      offset="0x4.0"    size="0x4.0" access="INDEX" descr="" />
	<field name="next_keep_alive_counter"         offset="0x8.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="mlcr_ext"                             size="0xc.0" attr_required_tlvs="index:s" descr="" >
	<field name="led_type"                        offset="0x0.0"    size="0x0.4" access="INDEX" enum="LOCALP_AND_UID=0x0,UID=0x1,LOCALP=0x2" descr="" />
	<field name="cap_local_or_uid_only"           offset="0x0.4"    size="0x0.1" access="RO" descr="" />
	<field name="operation_cap"                   offset="0x0.5"    size="0x0.1" access="RO" descr="" />
	<field name="operation"                       offset="0x0.12"   size="0x0.4" access="RW" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.24"   size="0x0.2" access="INDEX" descr="" />
	<field name="beacon_duration"                 offset="0x4.0"    size="0x0.16" access="RW" descr="" />
	<field name="beacon_remain"                   offset="0x8.0"    size="0x0.16" access="RO" descr="" />
</node>

<node name="mmdio_ext"                            size="0xc.0" descr="" >
	<field name="operation"                       offset="0x0.0"    size="0x0.3" access="WO" descr="" />
	<field name="clause"                          offset="0x0.8"    size="0x0.2" access="WO" descr="" />
	<field name="mdio_index"                      offset="0x0.16"   size="0x0.4" access="INDEX" descr="" />
	<field name="reg_adr"                         offset="0x4.0"    size="0x0.5" access="RW" descr="" />
	<field name="phy_adr"                         offset="0x4.8"    size="0x0.5" access="RW" descr="" />
	<field name="data"                            offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="address"                         offset="0x8.16"   size="0x0.16" access="RW" descr="" />
</node>

<node name="mnvda_reg_ext"                        size="0x10c.0" descr="" >
	<field name="configuration_item_header"       offset="0x0.0"    size="0xc.0" subnode="config_item_ext" access="RW" descr="" />
	<field name="configuration_item_data"         offset="0xc.0"    size="0x100.0" access="RW" high_bound="63" low_bound="0" descr="" />
</node>

<node name="mnvdi_reg_ext"                        size="0xc.0" descr="" >
	<field name="configuration_item_header"       offset="0x0.0"    size="0xc.0" subnode="config_item_ext" access="RW" descr="" />
</node>

<node name="mnvgc_reg_ext"                        size="0x10.0" descr="" >
	<field name="nvda_read_factory_settings"      offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="nvda_read_current_settings"      offset="0x0.1"    size="0x0.1" access="RO" descr="" />
	<field name="priv_nv_other_host"              offset="0x0.2"    size="0x0.1" access="RO" descr="" />
</node>

<node name="mnvgn_reg_ext"                        size="0x20.0" descr="" >
	<field name="nv_pointer"                      offset="0x0.0"    size="0x4.0" access="INDEX" descr="" />
	<field name="configuration_item_header"       offset="0x10.0"   size="0xc.0" subnode="config_item_ext" access="RW" descr="" />
	<field name="configuration_item_data"         offset="0x1c.0"   size="0x4.0" access="RW" arr_is_dynamic="1" high_bound="VARIABLE" low_bound="0" size_condition="$(parent).configuration_item_header.length" descr="" />
</node>

<node name="mnvia_reg_ext"                        size="0x8.0" descr="" >
	<field name="target"                          offset="0x0.0"    size="0x0.3" access="WO" descr="" />
	<field name="writer_id"                       offset="0x0.4"    size="0x0.5" access="RW" descr="" />
</node>

<node name="mnvqc_reg_ext"                        size="0x8.0" descr="" >
	<field name="type"                            offset="0x0.0"    size="0x4.0" access="INDEX" descr="" />
	<field name="support_rd"                      offset="0x4.0"    size="0x0.1" access="RO" descr="" />
	<field name="support_wr"                      offset="0x4.1"    size="0x0.1" access="RO" descr="" />
	<field name="version"                         offset="0x4.4"    size="0x0.4" access="RO" descr="" />
	<field name="host_id_valid"                   offset="0x4.9"    size="0x0.1" access="INDEX" descr="" />
</node>

<node name="modcr_ext"                            size="0x14.0" descr="" >
	<field name="clear"                           offset="0x0.31"   size="0x0.1" access="OP" descr="" />
	<field name="fatal_asserts"                   offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="normal_asserts"                  offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="debug_asserts"                   offset="0x10.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="module_latched_flag_info_ext"         size="0x50.0" descr="" >
	<field name="rx_los_cap"                      offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="dp_fw_fault"                     offset="0x0.22"   size="0x0.1" access="RO" descr="" />
	<field name="mod_fw_fault"                    offset="0x0.23"   size="0x0.1" access="RO" descr="" />
	<field name="vcc_flags"                       offset="0x0.24"   size="0x0.4" access="RO" enum="high_vcc_alarm=0x1,low_vcc_alarm=0x2,high_vcc_warning=0x4,low_vcc_warning=0x8" descr="" />
	<field name="temp_flags"                      offset="0x0.28"   size="0x0.4" access="RO" enum="high_temp_alarm=0x1,low_temp_alarm=0x2,high_temp_warning=0x4,low_temp_warning=0x8" descr="" />
	<field name="tx_ad_eq_fault"                  offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="tx_cdr_lol"                      offset="0x4.8"    size="0x0.8" access="RO" descr="" />
	<field name="tx_los"                          offset="0x4.16"   size="0x0.8" access="RO" descr="" />
	<field name="tx_fault"                        offset="0x4.24"   size="0x0.8" access="RO" descr="" />
	<field name="tx_power_lo_war"                 offset="0x8.0"    size="0x0.8" access="RO" descr="" />
	<field name="tx_power_hi_war"                 offset="0x8.8"    size="0x0.8" access="RO" descr="" />
	<field name="tx_power_lo_al"                  offset="0x8.16"   size="0x0.8" access="RO" descr="" />
	<field name="tx_power_hi_al"                  offset="0x8.24"   size="0x0.8" access="RO" descr="" />
	<field name="tx_bias_lo_war"                  offset="0xc.0"    size="0x0.8" access="RO" descr="" />
	<field name="tx_bias_hi_war"                  offset="0xc.8"    size="0x0.8" access="RO" descr="" />
	<field name="tx_bias_lo_al"                   offset="0xc.16"   size="0x0.8" access="RO" descr="" />
	<field name="tx_bias_hi_al"                   offset="0xc.24"   size="0x0.8" access="RO" descr="" />
	<field name="rx_cdr_lol"                      offset="0x10.16"  size="0x0.8" access="RO" descr="" />
	<field name="rx_los"                          offset="0x10.24"  size="0x0.8" access="RO" descr="" />
	<field name="rx_power_lo_war"                 offset="0x14.0"   size="0x0.8" access="RO" descr="" />
	<field name="rx_power_hi_war"                 offset="0x14.8"   size="0x0.8" access="RO" descr="" />
	<field name="rx_power_lo_al"                  offset="0x14.16"  size="0x0.8" access="RO" descr="" />
	<field name="rx_power_hi_al"                  offset="0x14.24"  size="0x0.8" access="RO" descr="" />
	<field name="rx_output_valid_change"          offset="0x18.0"   size="0x0.8" access="RO" descr="" />
	<field name="laser_warning_flag"              offset="0x18.29"  size="0x0.1" access="RO" descr="" />
	<field name="laser_fault_flag"                offset="0x18.31"  size="0x0.1" access="RO" descr="" />
	<field name="laser_bias_lo_war"               offset="0x20.1"   size="0x0.1" access="RO" descr="" />
	<field name="laser_bias_hi_war"               offset="0x20.3"   size="0x0.1" access="RO" descr="" />
	<field name="laser_bias_lo_al"                offset="0x20.5"   size="0x0.1" access="RO" descr="" />
	<field name="laser_bias_hi_al"                offset="0x20.7"   size="0x0.1" access="RO" descr="" />
	<field name="laser_source_flag_in_use"        offset="0x20.8"   size="0x0.24" access="RO" enum="global_alarm_for_laser=0x1,global_warning_for_laser=0x2,laser_bias_hi_al_cap=0x4,laser_bias_lo_al_cap=0x8,laser_bias_hi_war_cap=0x10,laser_bias_lo_war_cap=0x20,laser_opt_pwr_hi_al_cap=0x40,laser_opt_pwr_lo_al_cap=0x80,laser_opt_pwr_hi_war_cap=0x100,laser_opt_pwr_lo_war_cap=0x200,laser_temp_hi_al=0x400,laser_temp_lo_al=0x800,laser_temp_hi_war=0x1000,laser_temp_lo_war=0x2000,global_alarm_for_laser2=0x4000,global_warning_for_laser2=0x8000,laser2_bias_hi_al_cap=0x10000,laser2_bias_lo_al_cap=0x20000,laser2_bias_hi_war_cap=0x40000,laser2_bias_lo_war_cap=0x80000,laser2_opt_pwr_hi_al_cap=0x100000,laser2_opt_pwr_lo_al_cap=0x200000,laser2_opt_pwr_hi_war_cap=0x400000,laser2_opt_pwr_lo_war_cap=0x800000" descr="" />
	<field name="laser_temp_lo_war"               offset="0x24.17"  size="0x0.1" access="RO" descr="" />
	<field name="laser_temp_hi_war"               offset="0x24.19"  size="0x0.1" access="RO" descr="" />
	<field name="laser_temp_lo_al"                offset="0x24.21"  size="0x0.1" access="RO" descr="" />
	<field name="laser_temp_hi_al"                offset="0x24.23"  size="0x0.1" access="RO" descr="" />
	<field name="laser_opt_pwr_lo_war"            offset="0x24.25"  size="0x0.1" access="RO" descr="" />
	<field name="laser_opt_pwr_lo_al"             offset="0x24.29"  size="0x0.1" access="RO" descr="" />
	<field name="els_input_power_lo_war"          offset="0x28.0"   size="0x0.8" access="RO" descr="" />
	<field name="els_input_power_hi_war"          offset="0x28.8"   size="0x0.8" access="RO" descr="" />
	<field name="els_input_power_lo_al"           offset="0x28.16"  size="0x0.8" access="RO" descr="" />
	<field name="els_input_power_hi_al"           offset="0x28.24"  size="0x0.8" access="RO" descr="" />
	<field name="lane_temp_lo_war"                offset="0x2c.0"   size="0x0.8" access="RO" descr="" />
	<field name="lane_temp_hi_war"                offset="0x2c.8"   size="0x0.8" access="RO" descr="" />
	<field name="lane_temp_lo_al"                 offset="0x2c.16"  size="0x0.8" access="RO" descr="" />
	<field name="lane_temp_hi_al"                 offset="0x2c.24"  size="0x0.8" access="RO" descr="" />
</node>

<node name="mofde_ext"                            size="0x4.0" descr="" >
	<field name="status"                          offset="0x0.0"    size="0x0.3" access="RO" descr="" />
	<field name="erase_log"                       offset="0x0.28"   size="0x0.4" access="OP" descr="" />
</node>

<node name="mord_v2_ext"                          size="0x34.0" descr="" >
	<field name="segment_type"                    offset="0x0.0"    size="0x0.16" access="INDEX" descr="" />
	<field name="seq_num"                         offset="0x0.16"   size="0x0.4" access="INDEX" descr="" />
	<field name="vhca_id_valid"                   offset="0x0.29"   size="0x0.1" access="WO" descr="" />
	<field name="inline_dump"                     offset="0x0.30"   size="0x0.1" access="OP" descr="" />
	<field name="more_dump"                       offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="vhca_id"                         offset="0x4.0"    size="0x0.16" access="WO" descr="" />
	<field name="data_size"                       offset="0x4.16"   size="0x0.13" access="OP" descr="" />
	<field name="index1"                          offset="0x8.0"    size="0x4.0" access="INDEX" descr="" />
	<field name="index2"                          offset="0xc.0"    size="0x4.0" access="INDEX" descr="" />
	<field name="num_of_obj2"                     offset="0x10.0"   size="0x0.16" access="INDEX" descr="" />
	<field name="num_of_obj1"                     offset="0x10.16"  size="0x0.16" access="INDEX" descr="" />
	<field name="device_opaque"                   offset="0x18.0"   size="0x8.0" subnode="uint64" access="INDEX" descr="" />
	<field name="mkey"                            offset="0x20.0"   size="0x4.0" access="WO" descr="" />
	<field name="size"                            offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="address"                         offset="0x28.0"   size="0x8.0" subnode="uint64" access="WO" descr="" />
	<field name="inline_data"                     offset="0x30.0"   size="0x4.0" access="RO" arr_is_dynamic="1" high_bound="VARIABLE" low_bound="0" size_condition="$(parent).data_size" descr="" />
</node>

<node name="mpcir_ext"                            size="0xa0.0" descr="" >
	<field name="all"                             offset="0x0.30"   size="0x0.2" access="OP" descr="" />
	<field name="ports"                           offset="0x4.0"    size="0x0.2" access="OP" descr="" />
	<field name="ports_stat"                      offset="0xc.0"    size="0x0.2" access="RO" descr="" />
</node>

<node name="mpscr_ext"                            size="0x20.0" descr="" >
	<field name="warning_inactive_time"           offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="warning_active_time"             offset="0x4.16"   size="0x0.8" access="RW" descr="" />
	<field name="critical_inactive_time"          offset="0x8.0"    size="0x0.8" access="RW" descr="" />
	<field name="critical_active_time"            offset="0x8.16"   size="0x0.8" access="RW" descr="" />
	<field name="cc"                              offset="0x10.0"   size="0x0.1" access="OP" descr="" />
</node>

<node name="mqdik_reg_ext"                        size="0x208.0" descr="" >
	<field name="algorithm"                       offset="0x0.0"    size="0x0.8" access="RO" descr="" />
	<field name="key_size"                        offset="0x0.8"    size="0x0.8" access="RO" descr="" />
	<field name="status"                          offset="0x0.16"   size="0x0.8" access="RO" descr="" />
	<field name="key_index"                       offset="0x0.24"   size="0x0.8" access="INDEX" descr="" />
	<field name="public_key"                      offset="0x8.0"    size="0x200.0" access="RO" high_bound="127" low_bound="0" descr="" />
</node>

<node name="mqis_reg_ext"                         size="0x18.0" descr="" >
	<field name="info_type"                       offset="0x0.0"    size="0x0.8" access="INDEX" enum="MODEL_NAME=0x1,MODEL_DESCRIPTION=0x2,IMAGE_VSD=0x3,DEVICE_VSD=0x4,ROM_INFO=0x5,VMOD_VSD=0x6" descr="" />
	<field name="info_length"                     offset="0x4.0"    size="0x0.16" access="RO" descr="" />
	<field name="read_length"                     offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="read_offset"                     offset="0x8.16"   size="0x0.16" access="INDEX" descr="" />
	<field name="info_string"                     offset="0x10.24"  size="0x8.0" access="RO" high_bound="7" low_bound="0" descr="" />
</node>

<node name="mrpr_reg_ext"                         size="0x108.0" descr="" >
	<field name="type"                            offset="0x0.0"    size="0x0.16" access="INDEX" descr="" />
	<field name="status"                          offset="0x0.16"   size="0x0.8" access="RO" descr="" />
	<field name="length"                          offset="0x0.24"   size="0x0.8" access="RW" descr="" />
	<field name="data"                            offset="0x8.0"    size="0x100.0" access="RW" high_bound="63" low_bound="0" descr="" />
</node>

<node name="msci_ext"                             size="0xc.0" descr="" >
	<field name="index"                           offset="0x0.0"    size="0x0.4" access="INDEX" descr="" />
	<field name="version"                         offset="0x4.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="msgi_ext"                             size="0x80.0" descr="" >
	<field name="serial_number"                   offset="0x0.0"    size="0x18.0" access="RO" high_bound="5" low_bound="0" descr="" />
	<field name="part_number"                     offset="0x20.0"   size="0x14.0" access="RO" high_bound="4" low_bound="0" descr="" />
	<field name="revision"                        offset="0x38.0"   size="0x4.0" access="RO" descr="" />
	<field name="product_name"                    offset="0x40.0"   size="0x40.0" access="RO" high_bound="15" low_bound="0" descr="" />
</node>

<node name="mslcg_ext"                            size="0x110.0" descr="" >
	<field name="cap_num_clock_gates"             offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="global"                          offset="0x4.0"    size="0x0.1" access="INDEX" descr="" />
	<field name="clock_gate_type"                 offset="0x4.8"    size="0x0.2" access="INDEX" descr="" />
	<field name="slcg_base"                       offset="0x8.0"    size="0x0.8" access="INDEX" descr="" />
	<field name="slcg_base_offset_start"          offset="0x8.16"   size="0x0.10" access="INDEX" descr="" />
	<field name="state"                           offset="0x10.30"  size="0x100.0" access="RW" high_bound="1023" low_bound="0" descr="" />
</node>

<node name="mtcap_ext"                            size="0x10.0" descr="" >
	<field name="sensor_count"                    offset="0x0.0"    size="0x0.7" access="RO" descr="" />
	<field name="slot_index"                      offset="0x0.16"   size="0x0.4" access="INDEX" descr="" />
	<field name="internal_sensor_count"           offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="sensor_map"                      offset="0x8.0"    size="0x8.0" subnode="uint64" access="RO" descr="" />
</node>

<node name="mtcq_reg_ext"                         size="0x70.0" descr="" >
	<field name="device_index"                    offset="0x0.0"    size="0x0.12" access="INDEX" descr="" />
	<field name="status"                          offset="0x0.16"   size="0x0.8" access="RO" descr="" />
	<field name="token_opcode"                    offset="0x0.24"   size="0x0.8" access="INDEX" descr="" />
	<field name="keypair_uuid"                    offset="0x4.0"    size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
	<field name="base_mac"                        offset="0x14.0"   size="0x8.0" subnode="uint64" access="RO" descr="" />
	<field name="psid"                            offset="0x1c.0"   size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
	<field name="fw_version_39_32"                offset="0x2c.0"   size="0x0.8" access="RO" descr="" />
	<field name="fw_version_31_0"                 offset="0x30.0"   size="0x4.0" access="RO" descr="" />
	<field name="source_address"                  offset="0x34.0"   size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
	<field name="session_id"                      offset="0x44.0"   size="0x0.16" access="RO" descr="" />
	<field name="challenge_version"               offset="0x44.24"  size="0x0.8" access="RO" descr="" />
	<field name="challenge"                       offset="0x48.0"   size="0x20.0" access="RO" high_bound="7" low_bound="0" descr="" />
	<field name="token_ratchet"                   offset="0x68.0"   size="0x8.0" subnode="uint64" access="RO" descr="" />
</node>

<node name="mtdc_ext"                             size="0x20.0" descr="" >
	<field name="tracer_limit_en"                 offset="0x0.0"    size="0x0.2" access="RW" descr="" />
	<field name="tlb_addr_msb"                    offset="0x8.0"    size="0x4.0" access="RW" descr="" />
	<field name="tlb_addr_lsb"                    offset="0xc.12"   size="0x0.20" access="RW" descr="" />
	<field name="hw_pointer"                      offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="sw_pointer"                      offset="0x14.0"   size="0x4.0" access="RW" descr="" />
</node>

<node name="mtecr_ext"                            size="0x60.0" descr="" >
	<field name="sensor_count"                    offset="0x0.0"    size="0x0.12" access="RO" descr="" />
	<field name="last_sensor"                     offset="0x0.16"   size="0x0.12" access="RO" descr="" />
	<field name="internal_sensor_count"           offset="0x4.0"    size="0x0.7" access="RO" descr="" />
	<field name="slot_index"                      offset="0x4.28"   size="0x0.4" access="INDEX" descr="" />
	<field name="sensor_map"                      offset="0x8.0"    size="0x58.0" access="RO" high_bound="21" low_bound="0" descr="" />
</node>

<node name="mteim_reg_ext"                        size="0x30.0" descr="" >
	<field name="cap_core_tile"                   offset="0x0.0"    size="0x0.8" access="RO" descr="" />
	<field name="cap_core_main"                   offset="0x0.8"    size="0x0.8" access="RO" descr="" />
	<field name="cap_core_dpa"                    offset="0x0.16"   size="0x0.8" access="RO" descr="" />
	<field name="cap_num_of_tile"                 offset="0x0.24"   size="0x0.8" access="RO" descr="" />
	<field name="type_core_tile"                  offset="0x4.0"    size="0x0.4" access="RO" descr="" />
	<field name="type_core_main"                  offset="0x4.4"    size="0x0.4" access="RO" descr="" />
	<field name="type_core_dpa"                   offset="0x4.8"    size="0x0.4" access="RO" descr="" />
	<field name="is_phy_uc_supported"             offset="0x4.30"   size="0x0.1" access="RO" descr="" />
	<field name="is_dwsn_msb_supported"           offset="0x4.31"   size="0x0.1" access="RO" descr="" />
	<field name="first_dpa_core_event_id"         offset="0x8.16"   size="0x0.8" access="RO" descr="" />
	<field name="first_main_core_event_id"        offset="0x8.24"   size="0x0.8" access="RO" descr="" />
	<field name="first_tile_core_event_id"        offset="0xc.24"   size="0x8.0" access="RO" high_bound="7" low_bound="0" descr="" />
</node>

<node name="mtewe_ext"                            size="0x10c.0" descr="" >
	<field name="sensor_count"                    offset="0x0.0"    size="0x0.12" access="RO" descr="" />
	<field name="slot_index"                      offset="0x0.12"   size="0x0.4" access="INDEX" descr="" />
	<field name="last_sensor"                     offset="0x0.16"   size="0x0.12" access="RO" descr="" />
	<field name="sensor_warning"                  offset="0x4.0"    size="0x58.0" access="RO" high_bound="21" low_bound="0" descr="" />
</node>

<node name="mtie_ext"                             size="0x30.0" descr="" >
	<field name="enable_all"                      offset="0x0.0"    size="0x0.2" access="OP" descr="" />
	<field name="log_delay"                       offset="0x4.0"    size="0x0.16" access="RW" descr="" />
	<field name="source_id_bitmask"               offset="0x10.0"   size="0x20.0" access="RW" high_bound="7" low_bound="0" descr="" />
</node>

<node name="mtim_ext"                             size="0x10.0" descr="" >
	<field name="log_level"                       offset="0x0.0"    size="0x0.4" access="RW" descr="" />
	<field name="log_bit_mask"                    offset="0x4.0"    size="0x4.0" access="RW" descr="" />
</node>

<node name="mtmp_ext"                             size="0x20.0" descr="" >
	<field name="sensor_index"                    offset="0x0.0"    size="0x0.12" access="INDEX" descr="" />
	<field name="slot_index"                      offset="0x0.16"   size="0x0.4" access="INDEX" descr="" />
	<field name="asic_index"                      offset="0x0.25"   size="0x0.4" access="INDEX" descr="" />
	<field name="ig"                              offset="0x0.29"   size="0x0.2" access="INDEX" descr="" />
	<field name="i"                               offset="0x0.31"   size="0x0.1" access="INDEX" descr="" />
	<field name="temperature"                     offset="0x4.0"    size="0x0.16" access="RO" descr="" />
	<field name="max_temperature"                 offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="sdme"                            offset="0x8.28"   size="0x0.1" access="OP" descr="" />
	<field name="weme"                            offset="0x8.29"   size="0x0.1" access="OP" descr="" />
	<field name="mtr"                             offset="0x8.30"   size="0x0.1" access="OP" descr="" />
	<field name="mte"                             offset="0x8.31"   size="0x0.1" access="RW" descr="" />
	<field name="temperature_threshold_hi"        offset="0xc.0"    size="0x0.16" access="RW" descr="" />
	<field name="sdee"                            offset="0xc.28"   size="0x0.2" access="RW" enum="do_not_generate_event=0x0,generate_event=0x1,generate_single_event=0x2" descr="" />
	<field name="tee"                             offset="0xc.30"   size="0x0.2" access="RW" enum="do_not_generate_event=0x0,generate_event=0x1,generate_single_event=0x2" descr="" />
	<field name="temperature_threshold_lo"        offset="0x10.0"   size="0x0.16" access="RW" descr="" />
	<field name="sensor_name_hi"                  offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="sensor_name_lo"                  offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="mtpps_reg_ext"                        size="0x38.0" descr="" >
	<field name="cap_max_num_of_pps_out_pins"     offset="0x0.0"    size="0x0.4" access="RO" descr="" />
	<field name="cap_max_num_of_pps_in_pins"      offset="0x0.8"    size="0x0.4" access="RO" descr="" />
	<field name="cap_number_of_pps_pins"          offset="0x0.16"   size="0x0.4" access="RO" descr="" />
	<field name="cap_pin_0_mode"                  offset="0x8.0"    size="0x0.4" access="RO" enum="support_pps_in=0x1,support_pps_out=0x2,support_virtual_pin=0x4" descr="" />
	<field name="cap_pin_1_mode"                  offset="0x8.8"    size="0x0.4" access="RO" enum="support_pps_in=0x1,support_pps_out=0x2,support_virtual_pin=0x4" descr="" />
	<field name="cap_pin_2_mode"                  offset="0x8.16"   size="0x0.4" access="RO" enum="support_pps_in=0x1,support_pps_out=0x2,support_virtual_pin=0x4" descr="" />
	<field name="cap_pin_3_mode"                  offset="0x8.24"   size="0x0.4" access="RO" enum="support_pps_in=0x1,support_pps_out=0x2,support_virtual_pin=0x4" descr="" />
	<field name="cap_pin_4_mode"                  offset="0xc.0"    size="0x0.4" access="RO" enum="support_pps_in=0x1,support_pps_out=0x2,support_virtual_pin=0x4" descr="" />
	<field name="cap_pin_5_mode"                  offset="0xc.8"    size="0x0.4" access="RO" enum="support_pps_in=0x1,support_pps_out=0x2,support_virtual_pin=0x4" descr="" />
	<field name="cap_pin_6_mode"                  offset="0xc.16"   size="0x0.4" access="RO" enum="support_pps_in=0x1,support_pps_out=0x2,support_virtual_pin=0x4" descr="" />
	<field name="cap_pin_7_mode"                  offset="0xc.24"   size="0x0.4" access="RO" enum="support_pps_in=0x1,support_pps_out=0x2,support_virtual_pin=0x4" descr="" />
	<field name="field_select"                    offset="0x10.0"   size="0x4.0" access="WO" enum="enable=0x1,pattern=0x4,pin_mode=0x8,time_stamp=0x10,out_pulse_duration=0x20" descr="" />
	<field name="pin"                             offset="0x20.0"   size="0x0.8" access="INDEX" descr="" />
	<field name="pin_mode"                        offset="0x20.8"   size="0x0.4" access="RW" enum="pps_in=0x0,pps_out=0x1,virtual_pin=0x2,pps_out_and_virtual_pin=0x3" descr="" />
	<field name="pattern"                         offset="0x20.16"  size="0x0.4" access="RW" descr="" />
	<field name="utc_mode"                        offset="0x20.30"  size="0x0.1" access="RW" enum="FREE_RUNNING=0x0,UTC=0x1" descr="" />
	<field name="enable"                          offset="0x20.31"  size="0x0.1" access="RW" enum="Disable=0x0,Enable=0x1" descr="" />
	<field name="time_stamp"                      offset="0x28.0"   size="0x8.0" subnode="uint64" access="RW" descr="" />
	<field name="out_pulse_duration"              offset="0x30.16"  size="0x0.16" access="RW" descr="" />
</node>

<node name="mtrc_cap_reg_ext"                     size="0x84.0" descr="" >
	<field name="num_string_db"                   offset="0x0.0"    size="0x0.4" access="RO" descr="" />
	<field name="trc_ver"                         offset="0x0.24"   size="0x0.2" access="RO" descr="" />
	<field name="trace_to_memory"                 offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="trace_owner"                     offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="num_string_trace"                offset="0x4.16"   size="0x0.8" access="RO" descr="" />
	<field name="first_string_trace"              offset="0x4.24"   size="0x0.8" access="RO" descr="" />
	<field name="log_max_trace_buffer_size"       offset="0x8.0"    size="0x0.8" access="RO" descr="" />
	<field name="tracer_capabilities"             offset="0x8.30"   size="0x0.2" access="RO" descr="" />
	<field name="string_db_param"                 offset="0x10.0"   size="0x40.0" subnode="string_db_parameters_ext" access="RO" high_bound="7" low_bound="0" descr="" />
</node>

<node name="mtrc_conf_reg_ext"                    size="0x80.0" descr="" >
	<field name="trace_mode"                      offset="0x0.0"    size="0x0.4" access="RW" descr="" />
	<field name="log_trace_buffer_size"           offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="trace_mkey"                      offset="0x8.0"    size="0x4.0" access="RW" descr="" />
</node>

<node name="mtrc_ctrl_reg_ext"                    size="0x40.0" descr="" >
	<field name="modify_field_select"             offset="0x0.0"    size="0x0.16" access="WO" descr="" />
	<field name="arm_event"                       offset="0x0.27"   size="0x0.1" access="WO" descr="" />
	<field name="trace_status"                    offset="0x0.30"   size="0x0.2" access="RW" descr="" />
	<field name="current_timestamp_52_32"         offset="0x8.0"    size="0x0.21" access="RO" descr="" />
	<field name="current_timestamp_31_0"          offset="0xc.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="mtrc_stdb_reg_ext"                    size="0xc.0" descr="" >
	<field name="read_size"                       offset="0x0.0"    size="0x0.24" access="INDEX" descr="" />
	<field name="string_db_index"                 offset="0x0.28"   size="0x0.4" access="INDEX" descr="" />
	<field name="start_offset"                    offset="0x4.0"    size="0x4.0" access="INDEX" descr="" />
	<field name="string_db_data"                  offset="0x8.0"    size="0x4.0" access="RO" arr_is_dynamic="1" high_bound="VARIABLE" low_bound="0" size_condition="$(parent).read_size" descr="" />
</node>

<node name="mtutc_reg_ext"                        size="0x1c.0" descr="" >
	<field name="operation"                       offset="0x0.0"    size="0x0.4" access="OP" enum="SET_TIME_IMMEDIATE=0x1,ADJUST_TIME=0x2,ADJUST_FREQ_UTC=0x3,ADJUST_PHASE=0x6" descr="" />
	<field name="log_max_freq_adjustment"         offset="0x0.16"   size="0x0.5" access="RO" descr="" />
	<field name="freq_adj_units"                  offset="0x0.24"   size="0x0.3" access="RW" enum="units_are_ppb=0x0,units_are_parts_per_million=0x1,units_are_parts_per_billion=0x2" descr="" />
	<field name="freq_adjustment"                 offset="0x4.0"    size="0x4.0" access="RW" descr="" />
	<field name="utc_sec"                         offset="0x10.0"   size="0x4.0" access="WO" descr="" />
	<field name="utc_nsec"                        offset="0x14.0"   size="0x0.30" access="WO" descr="" />
	<field name="time_adjustment"                 offset="0x18.0"   size="0x4.0" access="WO" descr="" />
</node>

<node name="mtwe_ext"                             size="0x10.0" descr="" >
	<field name="sensor_warning"                  offset="0x0.0"    size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
</node>

<node name="mvcap_reg_ext"                        size="0x10.0" descr="" >
	<field name="sensor_map"                      offset="0x0.0"    size="0x8.0" subnode="uint64" access="RO" descr="" />
	<field name="slot_index"                      offset="0x8.0"    size="0x0.4" access="INDEX" descr="" />
</node>

<node name="mvcr_ext"                             size="0x18.0" descr="" >
	<field name="sensor_index"                    offset="0x0.0"    size="0x0.8" access="INDEX" descr="" />
	<field name="slot_index"                      offset="0x0.16"   size="0x0.4" access="INDEX" descr="" />
	<field name="curr_cap"                        offset="0x0.29"   size="0x0.1" access="RO" descr="" />
	<field name="volt_cap"                        offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="i"                               offset="0x0.31"   size="0x0.1" access="INDEX" descr="" />
	<field name="voltage_sensor_value"            offset="0x4.0"    size="0x0.16" access="RO" descr="" />
	<field name="current_sensor_value"            offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="current_sensor_value_msb"        offset="0x8.16"   size="0x0.16" access="RO" descr="" />
	<field name="sensor_name"                     offset="0x10.0"   size="0x8.0" subnode="uint64" access="RO" descr="" />
</node>

<node name="paos_reg_ext"                         size="0x10.0" attr_required_tlvs="index:s" descr="" >
	<field name="oper_status"                     offset="0x0.0"    size="0x0.4" access="RO" enum="up=0x1,down=0x2,down_by_port_failure=0x4" descr="" />
	<field name="admin_status"                    offset="0x0.8"    size="0x0.4" access="RW" enum="up=0x1,down_by_configuration=0x2,disabled_by_system=0x4,sleep=0x6" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="swid"                            offset="0x0.24"   size="0x0.8" access="INDEX" descr="" />
	<field name="e"                               offset="0x4.0"    size="0x0.2" access="RW" enum="Do_not_generate_event=0x0,Generate_Event=0x1,Generate_Single_Event=0x2" descr="" />
	<field name="physical_state_status"           offset="0x4.4"    size="0x0.4" access="RO" enum="N_A=0x0,Sleep=0x1,Polling=0x2,Disabled=0x3,PortConfigurationTraining=0x4,LinkUp=0x5,LinkErrorRecovery=0x6" descr="" />
	<field name="fd"                              offset="0x4.8"    size="0x0.1" access="RW" descr="" />
	<field name="sleep_cap"                       offset="0x4.9"    size="0x0.1" access="RO" descr="" />
	<field name="ps_e"                            offset="0x4.12"   size="0x0.4" access="RW" enum="Sleep=0x1,Disabled=0x4,PortConfigurationTraining=0x8" descr="" />
	<field name="logical_state_status"            offset="0x4.16"   size="0x0.3" access="RO" enum="N_A=0x0,Down=0x1,Init=0x2,Arm=0x3,Active=0x4" descr="" />
	<field name="ls_e"                            offset="0x4.20"   size="0x0.4" access="RW" enum="Down=0x1,Init=0x2,Arm=0x4,Active=0x8" descr="" />
	<field name="ee_nmxas"                        offset="0x4.27"   size="0x0.1" access="WO" descr="" />
	<field name="ee_ps"                           offset="0x4.28"   size="0x0.1" access="WO" descr="" />
	<field name="ee_ls"                           offset="0x4.29"   size="0x0.1" access="WO" descr="" />
	<field name="ee"                              offset="0x4.30"   size="0x0.1" access="WO" descr="" />
	<field name="ase"                             offset="0x4.31"   size="0x0.1" access="WO" descr="" />
	<field name="nmx_adminstate_status"           offset="0x8.0"    size="0x0.3" access="RO" enum="N_A=0x0,Up=0x1,Down=0x2,Diag=0x3" descr="" />
	<field name="nmxas_e"                         offset="0x8.4"    size="0x0.4" access="RW" enum="Up=0x1,Down=0x2,Diag=0x4" descr="" />
	<field name="ps_e_ext"                        offset="0x8.12"   size="0x0.2" access="RW" enum="Polling=0x1,Reserved=0x2" descr="" />
	<field name="last_oper_status"                offset="0x8.16"   size="0x0.3" access="RO" enum="up=0x1,down=0x2,down_by_port_failure=0x4" descr="" />
	<field name="phy_force_linkup_mode"           offset="0x8.31"   size="0x0.1" access="RO" descr="" />
</node>

<node name="pbmc_reg_ext"                         size="0x6c.0" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="xoff_refresh"                    offset="0x4.0"    size="0x0.16" access="RW" descr="" />
	<field name="xoff_timer_value"                offset="0x4.16"   size="0x0.16" access="RW" descr="" />
	<field name="port_buffer_size"                offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="fullness_threshold"              offset="0x8.16"   size="0x0.7" access="RW" descr="" />
	<field name="buffer"                          offset="0xc.0"    size="0x50.0" subnode="bufferx_reg_ext" access="RW" high_bound="9" low_bound="0" descr="" />
	<field name="shared_headroom_pool"            offset="0x5c.0"   size="0x8.0" subnode="bufferx_reg_ext" access="RW" descr="" />
	<field name="port_shared_buffer"              offset="0x64.0"   size="0x8.0" subnode="bufferx_reg_ext" access="RW" descr="" />
</node>

<node name="pbsr_reg_ext"                         size="0x64.0" attr_required_tlvs="index:s" descr="" >
	<field name="buffer_type"                     offset="0x0.0"    size="0x0.2" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="clear_wm_buff_mask"              offset="0x4.0"    size="0x0.10" access="OP" descr="" />
	<field name="used_shared_headroom_buffer"     offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="clear_wm"                        offset="0x8.31"   size="0x0.1" access="OP" descr="" />
	<field name="stat_buffer"                     offset="0xc.0"    size="0x50.0" subnode="stat_bufferx_reg_ext" access="RO" high_bound="9" low_bound="0" descr="" />
	<field name="stat_shared_headroom_pool"       offset="0x5c.0"   size="0x8.0" subnode="stat_bufferx_reg_ext" access="RO" descr="" />
</node>

<node name="pbwc_ext"                             size="0x8.0" descr="" >
	<field name="log_time_interval"               offset="0x0.0"    size="0x0.4" access="RW" descr="" />
	<field name="alpha_factor"                    offset="0x4.0"    size="0x0.3" access="RW" descr="" />
</node>

<node name="pbwr_ext"                             size="0x94.0" attr_required_tlvs="index:m" descr="" >
	<field name="local_port_bitmap"               offset="0x0.0"    size="0x80.0" access="INDEX" high_bound="31" low_bound="0" descr="" />
	<field name="num_rec"                         offset="0x80.0"   size="0x0.11" access="OP" descr="" />
	<field name="dir"                             offset="0x80.31"  size="0x0.1" access="INDEX" enum="ingress=0x0,egress=0x1" descr="" />
	<field name="base_port"                       offset="0x84.0"   size="0x0.16" access="INDEX" descr="" />
	<field name="bw_record"                       offset="0x90.0"   size="0x4.0" access="RO" arr_is_dynamic="1" high_bound="VARIABLE" low_bound="0" size_condition="$(parent).num_rec" descr="" />
</node>

<node name="pcam_feature_capability_mask_group0_ext" size="0x10.0" descr="" >
	<field name="feature_cap_mask"                offset="0x0.0"    size="0x10.0" access="RO" enum="PPCNT_counter_group_Phy_statistical_counter_group=0x1,PFCC=0x200,PMCR=0x400,PPCNT_counter_group=0x800,PPCNT_Extended_Ethernet_group=0x1000,PTYS_extended_Ethernet_support=0x2000,PMAOS_reset_toggle_support=0x4000,Set_Module_low_power_supported=0x8000,Module_power_optimization_is_supported_in_PPSC=0x10000,Support_of_IB_force_state_machine_in_PTYS=0x20000,PPCNT_Extended_Ethernet_group_icrc_counter=0x40000,cm2_en_is_supported_in_PCAP=0x80000,time_tolink_up_is_supported_in_PDDR=0x100000,gearbox_die_num_field_is_supported_in_PMDR=0x200000,force_entropy_entropy_calc_entropy_gre_calc=0x400000,FEC_override_support_for_50G_per_lane_is_supported_in_PPLM=0x800000,PTYS_allow_both_extended_and_legacy_protocol_masks=0x2000000,PPCNT_eth_per_tc_cong_group_supported=0x4000000,pnat_sup_host=0x8000000,ppcnt_no_buffer_discard_uc=0x10000000,pbmc_port_shared_buffer=0x20000000,PLR_max_retry_window_support=0x40000000,PDDR_ext_eth_proto_support=0x1,PMAOS=0x200,PRBS_polarity_support=0x400,PDDR_register_is_supported=0x800,pfcc_buffer_onwership=0x1000,force_down=0x2000,pmlp_lane_mapping_off=0x4000,ppcnt_symobl_ber=0x80000,shp_pbmc_pbsr_support=0x100000,ppcnt_effective_error_counter=0x400000,FEC_override_support_for_100G_per_lane_is_supported_in_PPLM=0x800000,PMECR_option_to_not_generate_events_upon_PMLP_set=0x2000000,Local_port_MSB=0x1,PDDR_moule_latched_info_page_supported=0x2,PDDR_module_info_ext_supported=0x4,SLTP_tx_policy_supported=0x40,pmcr_capability_bits_supported=0x80,pmtu_max_admin_mtu_supported=0x100,PPCNT_grp_profile_supported=0x200,PPCNT_physical_layer_counters_RS_FEC_8_lanes_supported=0x2000,PPCNT_counters_cap=0x200000,SLTP_lane_broadcast_supported=0x400000,PMMP_apply_im_supported=0x800000,SLRG_all_lanes_supported=0x8000000,PIPG_ipg_oper_ipg_cap_idx_supported=0x10000000,PPBMP_clr_supported=0x20000000,PIPG_dic1_1g_supported=0x40000000,FEC_override_support_for_200G_per_lane_is_supported_in_PPLM=0x4,PUDE_local_reason_opcode_supported=0x8,PAOS_nmx_adminstate_status_fields_supported=0x40,PFCC_cable_length_supported=0x80,PDDR_link_up_info_page_1ch_to_2ch_counters_supported=0x100,PFCC_packet_ratio_supported=0x800,PPCNT_physical_layer_recovery_counters_supported=0x8000,PMLP_lane_label_mapping_supported=0x10000,PDDR_link_down_info_page_recovery_entry_reason_supported=0x200000,PAOS_last_oper_state_supported=0x400000,PFCC_mlb_mask_supported=0x2000000,PUDE_recoverable_down_supported=0x4000000,PDDR_AMLock_aggregated_VLs_Supported=0x8000000,PPCNT_physical_layer_recovery_successful_recovery_time_supported=0x10000000,PPCNT_physical_layer_recovery_uncorrectable_during_recovery_supported=0x20000000" high_bound="3" low_bound="0" descr="" />
</node>

<node name="pcam_feature_capability_mask_group1_ext" size="0x10.0" descr="" >
	<field name="feature_cap_mask"                offset="0x0.0"    size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
</node>

<node name="pcam_reg_ext"                         size="0x50.0" descr="" >
	<field name="access_reg_group"                offset="0x0.0"    size="0x0.8" access="INDEX" descr="" />
	<field name="feature_group"                   offset="0x0.16"   size="0x0.8" access="INDEX" enum="enhanced_features=0x0,ext_group1_features=0x1" descr="" />
	<field name="port_access_reg_cap_mask"        offset="0x8.0"    size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
	<field name="feature_cap_mask"                offset="0x28.0"   size="0x10.0" subnode="pcam_reg_feature_cap_mask_auto_ext" access="RO" union_selector="$(parent).feature_group" descr="" />
</node>

<node name="pcam_reg_feature_cap_mask_auto_ext"   size="0x10.0" attr_is_union="1" descr="" >
	<field name="pcam_feature_capability_mask_group0_ext" offset="0x0.0" size="0x10.0" subnode="pcam_feature_capability_mask_group0_ext" access="RW" selected_by="enhanced_features" descr="" />
	<field name="pcam_feature_capability_mask_group1_ext" offset="0x0.0" size="0x10.0" subnode="pcam_feature_capability_mask_group1_ext" access="RW" selected_by="ext_group1_features" descr="" />
</node>

<node name="pcap_reg_ext"                         size="0x14.0" attr_required_tlvs="index:s" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="cm2_en"                          offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="port_capability_mask"            offset="0x4.0"    size="0x10.0" access="RW" high_bound="3" low_bound="0" descr="" />
</node>

<node name="pcct_reg_ext"                         size="0x20.0" attr_required_tlvs="index:s" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" enum="Local_port_number=0x0,IB_port_number=0x1" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="page_select"                     offset="0x4.0"    size="0x0.8" access="INDEX" enum="plu_general_tracer_page=0x0,plu_latched_counters_page=0x1" descr="" />
	<field name="page_data"                       offset="0x8.0"    size="0x18.0" subnode="pcct_reg_page_data_auto_ext" access="RW" union_selector="$(parent).page_select" descr="" />
</node>

<node name="pcct_reg_page_data_auto_ext"          size="0x18.0" attr_is_union="1" descr="" >
	<field name="plu_general_tracer_page_ext"     offset="0x0.0"    size="0x18.0" subnode="plu_general_tracer_page_ext" access="RW" selected_by="plu_general_tracer_page" descr="" />
	<field name="plu_latched_counters_page_ext"   offset="0x0.0"    size="0x18.0" subnode="plu_latched_counters_page_ext" access="RW" selected_by="plu_latched_counters_page" descr="" />
</node>

<node name="pcmr_reg_ext"                         size="0xc.0" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="fcs_cap"                         offset="0x4.1"    size="0x0.1" access="RO" descr="" />
	<field name="rx_ts_over_crc_cap"              offset="0x4.13"   size="0x0.1" access="RO" descr="" />
	<field name="rx_fcs_drop_cap"                 offset="0x4.14"   size="0x0.1" access="RO" descr="" />
	<field name="tx_fcs_recalc_cap"               offset="0x4.15"   size="0x0.1" access="RO" descr="" />
	<field name="tx_ts_over_crc_cap"              offset="0x4.16"   size="0x0.1" access="RO" descr="" />
	<field name="fcs_chk"                         offset="0x8.1"    size="0x0.1" access="RW" descr="" />
	<field name="rx_ts_over_crc"                  offset="0x8.13"   size="0x0.1" access="RW" descr="" />
	<field name="rx_fcs_drop"                     offset="0x8.14"   size="0x0.1" access="RW" descr="" />
	<field name="tx_fcs_recalc"                   offset="0x8.15"   size="0x0.1" access="RW" descr="" />
	<field name="tx_ts_over_crc"                  offset="0x8.16"   size="0x0.1" access="RW" descr="" />
</node>

<node name="pd_link_eth_enabled_ext"              size="0x4.0" descr="" >
	<field name="link_eth_active"                 offset="0x0.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="pd_link_ib_enabled_ext"               size="0x4.0" descr="" >
	<field name="link_speed_active"               offset="0x0.0"    size="0x0.16" access="RO" enum="SDR=0x1,DDR=0x2,QDR=0x4,FDR10=0x8,FDR=0x10,EDR=0x20,HDR=0x40,NDR=0x80,XDR=0x100" descr="" />
	<field name="link_width_active"               offset="0x0.16"   size="0x0.16" access="RO" descr="" />
</node>

<node name="pddr_c2p_link_enabled_eth_ext"        size="0x4.0" descr="" >
	<field name="core_to_phy_link_eth_enabled"    offset="0x0.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="pddr_c2p_link_enabled_ib_ext"         size="0x4.0" descr="" >
	<field name="core_to_phy_link_proto_enabled"  offset="0x0.0"    size="0x0.16" access="RO" enum="SDR=0x1,DDR=0x2,QDR=0x4,FDR10=0x8,FDR=0x10,EDR=0x20,HDR=0x40,NDR=0x80,XDR=0x100" descr="" />
	<field name="core_to_phy_link_width_enabled"  offset="0x0.16"   size="0x0.16" access="RO" descr="" />
</node>

<node name="pddr_c2p_link_enabled_nvlink_ext"     size="0x4.0" descr="" >
	<field name="core_to_phy_link_nvlink_enabled" offset="0x0.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="pddr_cable_cap_eth_ext"               size="0x4.0" descr="" >
	<field name="cable_ext_eth_proto_cap"         offset="0x0.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="pddr_cable_cap_ib_ext"                size="0x4.0" descr="" >
	<field name="cable_link_speed_cap"            offset="0x0.0"    size="0x0.16" access="RO" enum="SDR=0x1,DDR=0x2,QDR=0x4,FDR10=0x8,FDR=0x10,EDR=0x20,HDR=0x40,NDR=0x80,XDR=0x100" descr="" />
	<field name="cable_link_width_cap"            offset="0x0.16"   size="0x0.16" access="RO" descr="" />
</node>

<node name="pddr_cable_cap_nvlink_ext"            size="0x4.0" descr="" >
	<field name="cable_nvlink_proto_cap"          offset="0x0.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="pddr_link_active_eth_ext"             size="0x4.0" descr="" >
	<field name="link_eth_active"                 offset="0x0.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="pddr_link_active_ib_ext"              size="0x4.0" descr="" >
	<field name="link_speed_active"               offset="0x0.0"    size="0x0.16" access="RO" enum="SDR=0x1,DDR=0x2,QDR=0x4,FDR10=0x8,FDR=0x10,EDR=0x20,HDR=0x40,NDR=0x80,XDR=0x100" descr="" />
	<field name="link_width_active"               offset="0x0.16"   size="0x0.16" access="RO" descr="" />
</node>

<node name="pddr_link_active_nvlink_ext"          size="0x4.0" descr="" >
	<field name="link_nvlink_active"              offset="0x0.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="pddr_link_down_info_page_ext"         size="0xf4.0" descr="" >
	<field name="down_blame"                      offset="0x0.0"    size="0x0.4" access="RO" enum="Unknown=0x0,Local_phy=0x1,Remote_phy=0x2" descr="" />
	<field name="down_intent"                     offset="0x0.4"    size="0x0.4" access="RO" enum="Unknown=0x0,intentional=0x1,unintentional=0x2" descr="" />
	<field name="local_reason_opcode"             offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="recovery_entry_reason"           offset="0x4.16"   size="0x0.8" access="RO" enum="No_link_down_indication=0x0,Unknown_reason=0x1,Hi_BER=0x2,Block_Lock_loss=0x3,Alignment_loss=0x4,FEC_sync_loss=0x5,PLL_lock_loss=0x6,FIFO_overflow=0x7,false_SKIP_condition=0x8,Minor_Error_threshold_exceeded=0x9,Physical_layer_retransmission_timeout=0xa,Heartbeat_errors=0xb,Link_Layer_credit_monitoring_watchdog=0xc,Link_Layer_integrity_threshold_exceeded=0xd,Link_Layer_buffer_overrun=0xe,Down_by_outband_command_with_healthy_link=0xf,Down_by_outband_command_for_link_with_hi_ber=0x10,Down_by_inband_command_with_healthy_link=0x11,Down_by_inband_command_for_link_with_hi_ber=0x12,Down_by_verification_GW=0x13,Received_Remote_Fault=0x14,Received_TS1=0x15,Down_by_management_command=0x16,Cable_was_unplugged=0x17,Cable_access_issue=0x18,Cable_Thermal_shutdown=0x19,Current_issue=0x1a,Power_budget=0x1b,Fast_recovery_raw_ber=0x1c,Fast_recovery_effective_ber=0x1d,Fast_recovery_symbol_ber=0x1e,Fast_recovery_credit_watchdog=0x1f,Peer_side_down_to_sleep_state=0x20,Peer_side_down_to_disable_state=0x21,Peer_side_down_to_disable_and_port_lock=0x22,Peer_side_down_due_to_thermal_event=0x23,Peer_side_down_due_to_force_event=0x24,Peer_side_down_due_to_reset_event=0x25,Reset_no_power_cycle=0x26,Fast_recovery_tx_plr_trigger=0x27,Down_due_to_HW_force_event=0x28,L1_exit_failure=0x2a,too_many_link_error_recoveries=0x2b,Down_due_to_contain_mode=0x2c,BW_loss_threshold_exceeded=0x2d,ELS_laser_fault=0x2e,Hi_SER=0x2f,down_by_nmx_adminstate_cmd=0x30,flua_ber_below_threshold_in_guard_time=0x31,Received_Local_Fault=0x32,Received_Link_Interruption=0x33,command_triggered_recovery=0x35,Recovery_BW_loss_threshold_exceeded=0x3a,Peer_side_down_due_to_contain_mode=0x3b,module_unexpected_reset_or_low_power=0x3c,Down_due_to_contain_mode_rx=0x3d,Down_due_to_contain_mode_tx=0x3e,reserved_64=0x40,reserved_65=0x41,down_due_to_rs_fec_consec_bad_cw_threshold_exceeded=0x42" descr="" />
	<field name="remote_reason_opcode"            offset="0x8.0"    size="0x0.8" access="RO" descr="" />
	<field name="e2e_reason_opcode"               offset="0xc.0"    size="0x0.8" access="RO" descr="" />
	<field name="ts1_opcode"                      offset="0xc.12"   size="0x0.4" access="RO" descr="" />
	<field name="l1_failure_reason"               offset="0xc.16"   size="0x0.4" access="RO" descr="" />
	<field name="last_recovery_state"             offset="0xc.20"   size="0x0.4" access="RO" descr="" />
	<field name="num_of_symbol_ber_alarms"        offset="0x10.0"   size="0x0.16" access="RO" descr="" />
	<field name="last_raw_ber_magnitude"          offset="0x10.16"  size="0x0.8" access="RO" descr="" />
	<field name="last_raw_ber_coef"               offset="0x10.24"  size="0x0.4" access="RO" descr="" />
	<field name="cons_raw_norm_ber"               offset="0x10.28"  size="0x0.4" access="RO" descr="" />
	<field name="max_raw_ber_magnitude"           offset="0x14.0"   size="0x0.8" access="RO" descr="" />
	<field name="max_raw_ber_coef"                offset="0x14.8"   size="0x0.4" access="RO" descr="" />
	<field name="min_raw_ber_magnitude"           offset="0x14.16"  size="0x0.8" access="RO" descr="" />
	<field name="min_raw_ber_coef"                offset="0x14.24"  size="0x0.4" access="RO" descr="" />
	<field name="num_of_raw_ber_alarms"           offset="0x18.0"   size="0x0.16" access="RO" descr="" />
	<field name="num_of_eff_ber_alarms"           offset="0x18.16"  size="0x0.16" access="RO" descr="" />
	<field name="time_to_link_down_to_disable"    offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
	<field name="time_to_link_down_to_rx_loss"    offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="min_eff_ber_magnitude"           offset="0x24.0"   size="0x0.8" access="RO" descr="" />
	<field name="min_eff_ber_coef"                offset="0x24.8"   size="0x0.4" access="RO" descr="" />
	<field name="last_eff_ber_magnitude"          offset="0x24.16"  size="0x0.8" access="RO" descr="" />
	<field name="last_eff_ber_coef"               offset="0x24.24"  size="0x0.4" access="RO" descr="" />
	<field name="cons_eff_norm_ber"               offset="0x24.28"  size="0x0.4" access="RO" descr="" />
	<field name="max_eff_ber_magnitude"           offset="0x28.0"   size="0x0.8" access="RO" descr="" />
	<field name="max_eff_ber_coef"                offset="0x28.8"   size="0x0.4" access="RO" descr="" />
	<field name="max_symbol_ber_magnitude"        offset="0x28.16"  size="0x0.8" access="RO" descr="" />
	<field name="max_symbol_ber_coef"             offset="0x28.24"  size="0x0.4" access="RO" descr="" />
	<field name="cons_symbol_norm_ber"            offset="0x28.28"  size="0x0.4" access="RO" descr="" />
	<field name="min_symbol_ber_magnitude"        offset="0x2c.0"   size="0x0.8" access="RO" descr="" />
	<field name="min_symbol_ber_coef"             offset="0x2c.8"   size="0x0.4" access="RO" descr="" />
	<field name="last_symbol_ber_magnitude"       offset="0x2c.16"  size="0x0.8" access="RO" descr="" />
	<field name="last_symbol_ber_coef"            offset="0x2c.24"  size="0x0.4" access="RO" descr="" />
	<field name="hi_ser_counter"                  offset="0x30.0"   size="0x0.8" access="RO" descr="" />
	<field name="pcs_phy_state_latched"           offset="0x34.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="pddr_link_health_page_ext"            size="0xb0.0" descr="" >
	<field name="ltx_status_lane0"                offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="ltx_fail_reason_lane0"           offset="0x0.1"    size="0x0.5" access="RO" descr="" />
	<field name="ltx_retry_count_lane0"           offset="0x0.6"    size="0x0.5" access="RO" descr="" />
	<field name="ltx_retry_count_max_lane0"       offset="0x0.11"   size="0x0.5" access="RO" descr="" />
	<field name="hist_target_lane0"               offset="0x0.19"   size="0x0.5" access="RO" descr="" />
	<field name="raw_ber_mag_target_lane0"        offset="0x0.24"   size="0x0.8" access="RO" descr="" />
	<field name="raw_ber_mant_target_lane0"       offset="0x4.0"    size="0x0.4" access="RO" descr="" />
	<field name="ltx_logger_index_lane0"          offset="0x4.4"    size="0x0.4" access="RO" descr="" />
	<field name="ltx_retry_fail_count_lane0"      offset="0x4.8"    size="0x0.5" access="RO" descr="" />
	<field name="raw_ber_mant_float_target_lane0" offset="0x4.13"   size="0x0.4" access="RO" descr="" />
	<field name="fec_measure_retry_count"         offset="0x4.24"   size="0x0.4" access="RO" descr="" />
	<field name="ltx_status_lane1"                offset="0x8.0"    size="0x0.1" access="RO" descr="" />
	<field name="ltx_fail_reason_lane1"           offset="0x8.1"    size="0x0.5" access="RO" descr="" />
	<field name="ltx_retry_count_lane1"           offset="0x8.6"    size="0x0.5" access="RO" descr="" />
	<field name="ltx_retry_count_max_lane1"       offset="0x8.11"   size="0x0.5" access="RO" descr="" />
	<field name="hist_target_lane1"               offset="0x8.19"   size="0x0.5" access="RO" descr="" />
	<field name="raw_ber_mag_target_lane1"        offset="0x8.24"   size="0x0.8" access="RO" descr="" />
	<field name="raw_ber_mant_target_lane1"       offset="0xc.0"    size="0x0.4" access="RO" descr="" />
	<field name="ltx_logger_index_lane1"          offset="0xc.4"    size="0x0.4" access="RO" descr="" />
	<field name="ltx_retry_fail_count_lane1"      offset="0xc.8"    size="0x0.5" access="RO" descr="" />
	<field name="raw_ber_mant_float_target_lane1" offset="0xc.13"   size="0x0.4" access="RO" descr="" />
	<field name="fec_measure_retry_fail_count"    offset="0xc.24"   size="0x0.4" access="RO" descr="" />
	<field name="ltx_logger_lane0"                offset="0x10.0"   size="0x50.0" subnode="ltx_logger_ext" access="RO" high_bound="9" low_bound="0" descr="" />
	<field name="ltx_logger_lane1"                offset="0x60.0"   size="0x50.0" subnode="ltx_logger_ext" access="RO" high_bound="9" low_bound="0" descr="" />
</node>

<node name="pddr_link_partner_info_ext"           size="0x30.0" descr="" >
	<field name="info_supported_mask"             offset="0x0.0"    size="0x0.16" access="RO" enum="partner_local_port_supported=0x1,partner_module_type_supported=0x2,partner_id_lsb_supported=0x4,peer_ga_id=0x10,partner_id_39_25_supported=0x20" descr="" />
	<field name="partner_local_port"              offset="0x4.0"    size="0x0.10" access="RO" descr="" />
	<field name="partner_module_type"             offset="0x8.0"    size="0x0.4" access="RO" enum="undefined=0x0,Active_Optical_or_Copper_Cable=0x1,Active_Optical_Transceiver=0x2,Passive_Copper_cable=0x3,Twisted_pair=0x5,Far_End_Linear_Equalizer_Cable=0x6,Linear_Optical_Transceiver=0x7,CPO=0x8,Near_end_linear_equalizer_cable=0x9,Fully_linear_equalizer_cable=0xa,Half_retimed_tx_optical_transceiver=0xb" descr="" />
	<field name="peer_ga_id"                      offset="0x8.16"   size="0x0.8" access="RO" descr="" />
	<field name="partner_id_39_25"                offset="0xc.0"    size="0x0.16" access="RO" descr="" />
	<field name="partner_id_lsb"                  offset="0x10.0"   size="0x0.24" access="RO" descr="" />
</node>

<node name="pddr_link_up_info_page_ext"           size="0xf8.0" descr="" >
	<field name="up_reason_mng"                   offset="0x0.0"    size="0x0.4" access="RO" descr="" />
	<field name="up_reason_drv"                   offset="0x0.8"    size="0x0.4" access="RO" descr="" />
	<field name="up_reason_pwr"                   offset="0x0.16"   size="0x0.4" access="RO" descr="" />
	<field name="time_to_link_up"                 offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="fast_link_up_status"             offset="0x8.0"    size="0x0.4" access="RO" descr="" />
	<field name="time_to_link_up_phy_up_to_active" offset="0xc.0"   size="0x4.0" access="RO" descr="" />
	<field name="time_to_link_up_sd_to_phy_up"    offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="time_to_link_up_disable_to_sd"   offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="time_to_link_up_disable_to_pd"   offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="time_of_module_conf_done_up"     offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
	<field name="time_of_module_conf_done_down"   offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="time_logical_init_to_active"     offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="total_time_pcs_local_fault"      offset="0x28.0"   size="0x4.0" access="RO" descr="" />
	<field name="total_time_pcs_remote_fault"     offset="0x2c.0"   size="0x4.0" access="RO" descr="" />
	<field name="time_on_last_hi_ser"             offset="0x30.0"   size="0x4.0" access="RO" descr="" />
	<field name="apsu_total_time"                 offset="0x40.0"   size="0x0.12" access="RO" descr="" />
	<field name="apsu_ilt_time"                   offset="0x40.16"  size="0x0.12" access="RO" descr="" />
</node>

<node name="pddr_module_info_ext"                 size="0xd0.0" descr="" >
	<field name="ethernet_compliance_code"        offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="ext_ethernet_compliance_code"    offset="0x0.8"    size="0x0.8" access="RW" descr="" />
	<field name="cable_breakout"                  offset="0x0.16"   size="0x0.8" access="RW" descr="" />
	<field name="cable_technology"                offset="0x0.24"   size="0x0.8" access="RW" enum="VCSEL_850nm=0x0,VCSEL_1310nm=0x1,VCSEL_1550nm=0x2,FP_laser_1310nm=0x3,DFB_laser_1310nm=0x4,DFB_laser_1550nm=0x5,EML_1310nm=0x6,EML_1550nm=0x7,others=0x8,DFB_laser_1490nm=0x9,Passive_copper_cable_unequalized=0xa,Passive_copper_cable_equalized=0xb,Copper_cable_near_end_and_far_end_limiting_active_equailizer=0xc,Copper_cable_far_end_limiting_active_equailizer=0xd,Copper_cable_near_end_limiting_active_equializer=0xe,Copper_cable_linear_active_equalizers=0xf,c_band_tunable_laser=0x10,l_band_tunable_laser=0x11,Copper_cable_near_end_and_far_end_linear_active_equalizers=0x12,Copper_cable_far_end_linear_active_equalizers=0x13,Copper_cable_near_end_linear_active_equalizers=0x14" descr="" />
	<field name="cable_power_class"               offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="cable_identifier"                offset="0x4.8"    size="0x0.8" access="RO" descr="" />
	<field name="cable_length"                    offset="0x4.16"   size="0x0.8" access="RO" descr="" />
	<field name="cable_vendor"                    offset="0x4.24"   size="0x0.4" access="RO" enum="Other=0x0,Mellanox=0x1,Known_OUI=0x2,NVIDIA=0x3" descr="" />
	<field name="cable_type"                      offset="0x4.28"   size="0x0.4" access="RO" enum="Unidentified=0x0,Active_cable=0x1,Optical_Module=0x2,Passive_copper_cable_or_linear_copper=0x3,Cable_unplugged=0x4,Twisted_pair=0x5" descr="" />
	<field name="cable_tx_equalization"           offset="0x8.0"    size="0x0.8" access="RO" descr="" />
	<field name="cable_rx_emphasis"               offset="0x8.8"    size="0x0.8" access="RO" descr="" />
	<field name="cable_rx_amp"                    offset="0x8.16"   size="0x0.8" access="RO" descr="" />
	<field name="max_power"                       offset="0x8.24"   size="0x0.8" access="RO" descr="" />
	<field name="cable_attenuation_5g"            offset="0xc.0"    size="0x0.8" access="RO" descr="" />
	<field name="cable_attenuation_7g"            offset="0xc.8"    size="0x0.8" access="RO" descr="" />
	<field name="cable_attenuation_12g"           offset="0xc.16"   size="0x0.8" access="RO" descr="" />
	<field name="cable_attenuation_25g"           offset="0xc.24"   size="0x0.8" access="RO" descr="" />
	<field name="tx_cdr_state"                    offset="0x10.0"   size="0x0.8" access="RO" descr="" />
	<field name="rx_cdr_state"                    offset="0x10.8"   size="0x0.8" access="RO" descr="" />
	<field name="tx_cdr_cap"                      offset="0x10.16"  size="0x0.4" access="RO" descr="" />
	<field name="rx_cdr_cap"                      offset="0x10.20"  size="0x0.4" access="RO" descr="" />
	<field name="cable_rx_post_emphasis"          offset="0x10.24"  size="0x0.8" access="RO" descr="" />
	<field name="vendor_name"                     offset="0x14.0"   size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
	<field name="vendor_pn"                       offset="0x24.0"   size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
	<field name="vendor_rev"                      offset="0x34.0"   size="0x4.0" access="RO" descr="" />
	<field name="fw_version"                      offset="0x38.0"   size="0x4.0" access="RO" descr="" />
	<field name="vendor_sn"                       offset="0x3c.0"   size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
	<field name="voltage"                         offset="0x4c.0"   size="0x0.16" access="RO" descr="" />
	<field name="temperature"                     offset="0x4c.16"  size="0x0.16" access="RO" descr="" />
	<field name="rx_power_lane1"                  offset="0x50.0"   size="0x0.16" access="RO" descr="" />
	<field name="rx_power_lane0"                  offset="0x50.16"  size="0x0.16" access="RO" descr="" />
	<field name="rx_power_lane3"                  offset="0x54.0"   size="0x0.16" access="RO" descr="" />
	<field name="rx_power_lane2"                  offset="0x54.16"  size="0x0.16" access="RO" descr="" />
	<field name="rx_power_lane5"                  offset="0x58.0"   size="0x0.16" access="RO" descr="" />
	<field name="rx_power_lane4"                  offset="0x58.16"  size="0x0.16" access="RO" descr="" />
	<field name="rx_power_lane7"                  offset="0x5c.0"   size="0x0.16" access="RO" descr="" />
	<field name="rx_power_lane6"                  offset="0x5c.16"  size="0x0.16" access="RO" descr="" />
	<field name="tx_power_lane1"                  offset="0x60.0"   size="0x0.16" access="RO" descr="" />
	<field name="tx_power_lane0"                  offset="0x60.16"  size="0x0.16" access="RO" descr="" />
	<field name="tx_power_lane3"                  offset="0x64.0"   size="0x0.16" access="RO" descr="" />
	<field name="tx_power_lane2"                  offset="0x64.16"  size="0x0.16" access="RO" descr="" />
	<field name="tx_power_lane5"                  offset="0x68.0"   size="0x0.16" access="RO" descr="" />
	<field name="tx_power_lane4"                  offset="0x68.16"  size="0x0.16" access="RO" descr="" />
	<field name="tx_power_lane7"                  offset="0x6c.0"   size="0x0.16" access="RO" descr="" />
	<field name="tx_power_lane6"                  offset="0x6c.16"  size="0x0.16" access="RO" descr="" />
	<field name="tx_bias_lane1"                   offset="0x70.0"   size="0x0.16" access="RO" descr="" />
	<field name="tx_bias_lane0"                   offset="0x70.16"  size="0x0.16" access="RO" descr="" />
	<field name="tx_bias_lane3"                   offset="0x74.0"   size="0x0.16" access="RO" descr="" />
	<field name="tx_bias_lane2"                   offset="0x74.16"  size="0x0.16" access="RO" descr="" />
	<field name="tx_bias_lane5"                   offset="0x78.0"   size="0x0.16" access="RO" descr="" />
	<field name="tx_bias_lane4"                   offset="0x78.16"  size="0x0.16" access="RO" descr="" />
	<field name="tx_bias_lane7"                   offset="0x7c.0"   size="0x0.16" access="RO" descr="" />
	<field name="tx_bias_lane6"                   offset="0x7c.16"  size="0x0.16" access="RO" descr="" />
	<field name="temperature_low_th"              offset="0x80.0"   size="0x0.16" access="RO" descr="" />
	<field name="temperature_high_th"             offset="0x80.16"  size="0x0.16" access="RO" descr="" />
	<field name="voltage_low_th"                  offset="0x84.0"   size="0x0.16" access="RO" descr="" />
	<field name="voltage_high_th"                 offset="0x84.16"  size="0x0.16" access="RO" descr="" />
	<field name="rx_power_low_th"                 offset="0x88.0"   size="0x0.16" access="RO" descr="" />
	<field name="rx_power_high_th"                offset="0x88.16"  size="0x0.16" access="RO" descr="" />
	<field name="tx_power_low_th"                 offset="0x8c.0"   size="0x0.16" access="RO" descr="" />
	<field name="tx_power_high_th"                offset="0x8c.16"  size="0x0.16" access="RO" descr="" />
	<field name="tx_bias_low_th"                  offset="0x90.0"   size="0x0.16" access="RO" descr="" />
	<field name="tx_bias_high_th"                 offset="0x90.16"  size="0x0.16" access="RO" descr="" />
	<field name="wavelength"                      offset="0x94.0"   size="0x0.16" access="RO" descr="" />
	<field name="smf_length"                      offset="0x94.16"  size="0x0.10" access="RO" descr="" />
	<field name="rx_output_valid_cap"             offset="0x94.26"  size="0x0.1" access="RW" descr="" />
	<field name="did_cap"                         offset="0x94.27"  size="0x0.1" access="RO" descr="" />
	<field name="rx_power_type"                   offset="0x94.28"  size="0x0.1" access="RO" enum="OMA=0x0,Average_power=0x1" descr="" />
	<field name="module_st"                       offset="0x94.29"  size="0x0.3" access="RO" enum="reserved=0x0,LowPwr_state=0x1,PwrUp_state=0x2,Ready_state=0x3,PwrDn_state=0x4,Fault_state=0x5" descr="" />
	<field name="ib_compliance_code"              offset="0x98.0"   size="0x0.10" access="RO" enum="SDR=0x1,DDR=0x2,QDR=0x4,FDR10=0x8,FDR=0x10,EDR=0x20,HDR=0x40,NDR=0x80,XDR=0x100" descr="" />
	<field name="tx_bias_scaling_factor"          offset="0x98.10"  size="0x0.2" access="RO" enum="multiply_1x=0x0,multiply_2x=0x1,multiply_4x=0x2" descr="" />
	<field name="active_set_media_compliance_code" offset="0x98.16" size="0x0.8" access="RO" descr="" />
	<field name="active_set_host_compliance_code" offset="0x98.24"  size="0x0.8" access="RO" descr="" />
	<field name="ib_width"                        offset="0x9c.0"   size="0x0.6" access="RO" descr="" />
	<field name="monitor_cap_mask"                offset="0x9c.8"   size="0x0.8" access="RO" descr="" />
	<field name="nbr100"                          offset="0x9c.16"  size="0x0.8" access="RO" descr="" />
	<field name="nbr250"                          offset="0x9c.24"  size="0x0.8" access="RO" descr="" />
	<field name="dp_st_lane"                      offset="0xa0.28"  size="0x4.0" access="RO" enum="DPDeactivated=0x1,DPInit=0x2,DPDeinit=0x3,DPActivated=0x4,DPTxTurnOn=0x5,DPTxTurnOff=0x6,DPInitialized=0x7" high_bound="7" low_bound="0" descr="" />
	<field name="length_om5"                      offset="0xa4.0"   size="0x0.8" access="RO" descr="" />
	<field name="length_om4"                      offset="0xa4.8"   size="0x0.8" access="RO" descr="" />
	<field name="length_om3"                      offset="0xa4.16"  size="0x0.8" access="RO" descr="" />
	<field name="length_om2"                      offset="0xa4.24"  size="0x0.8" access="RO" descr="" />
	<field name="memory_map_rev"                  offset="0xa8.0"   size="0x0.8" access="RO" descr="" />
	<field name="wavelength_tolerance"            offset="0xa8.8"   size="0x0.16" access="RO" descr="" />
	<field name="length_om1"                      offset="0xa8.24"  size="0x0.8" access="RO" descr="" />
	<field name="memory_map_compliance"           offset="0xac.0"   size="0x4.0" access="RO" descr="" />
	<field name="date_code"                       offset="0xb0.0"   size="0x8.0" subnode="uint64" access="RO" descr="" />
	<field name="vendor_oui"                      offset="0xb8.0"   size="0x0.24" access="RO" descr="" />
	<field name="connector_type"                  offset="0xb8.24"  size="0x0.8" access="RO" descr="" />
	<field name="rx_output_valid"                 offset="0xbc.0"   size="0x0.8" access="RO" descr="" />
	<field name="cable_attenuation_53g"           offset="0xbc.8"   size="0x0.8" access="RO" descr="" />
	<field name="tx_input_freq_sync"              offset="0xbc.16"  size="0x0.2" access="RO" enum="Tx_input_lanes_1_8=0x0,Tx_input_lanes_1_4_and_5_8=0x1,Tx_input_lanes_1_2_and_3_4_and_5_6_and_7_8=0x2,Lanes_may_be_asynchronous_in_frequency=0x3" descr="" />
	<field name="event_logger_cap"                offset="0xbc.19"  size="0x0.1" access="RO" descr="" />
	<field name="error_code"                      offset="0xc0.0"   size="0x0.4" access="RO" enum="ConfigUndefined=0x0,ConfigSuccess=0x1,ConfigRejected=0x2,ConfigRejectedInvalidAppSel=0x3,ConfigRejectedInvalidDataPath=0x4,ConfigRejectedInvalidSI=0x5,ConfigRejectedLanesInUse=0x6,ConfigRejectedPartialDataPath=0x7,ConfigInProgress=0xc,ConfigRejectedInvalid_VS_SI=0xd" descr="" />
	<field name="cdr_vendor"                      offset="0xc0.4"   size="0x0.4" access="RO" enum="Unknown_or_no_CDR=0x0,Inphy_gen1_polaris=0x1,Inphy_gen2_Atlas=0x2,Marvell_Spica_Plus=0x3,Brdcm_Portofino_or_gemera=0x4,Nvidia_ArcusE=0x5,Marvell_nova2or_ara=0x6,Macom_linear_equalizer=0x7,Semec_linear_equalizer=0x8,Marvel_linear_equalizer=0x9,Marvel_spica_5nm=0xa,luxic_linear_equalizer=0xb,Broadcom_sian2_or_3=0xc,Arcus2=0xd" descr="" />
	<field name="oe_fuse_rev"                     offset="0xc0.13"  size="0x0.3" access="RO" descr="" />
	<field name="max_fiber_length"                offset="0xc0.16"  size="0x0.16" access="RO" descr="" />
	<field name="els2_oper_state"                 offset="0xc4.16"  size="0x0.4" access="RO" enum="laser_init=0x0,laser_active=0x1,laser_active_with_fault=0x2,laser_down=0x3,laser_down_with_fault=0x4" descr="" />
	<field name="els_oper_state"                  offset="0xc4.20"  size="0x0.4" access="RO" enum="laser_init=0x0,laser_active=0x1,laser_active_with_fault=0x2,laser_down=0x3,laser_down_with_fault=0x4" descr="" />
	<field name="laser2_restriction"              offset="0xc4.24"  size="0x0.1" access="RO" enum="laser2_restriction_on=0x0,laser2_restriction_off=0x1" descr="" />
	<field name="laser_restriction"               offset="0xc4.25"  size="0x0.1" access="RO" enum="laser_restriction_on=0x0,laser_restriction_off=0x1" descr="" />
	<field name="laser2_status"                   offset="0xc4.26"  size="0x0.2" access="RO" enum="laser2_off=0x0,laser2_ramping=0x1,laser2_on=0x2" descr="" />
	<field name="laser_status"                    offset="0xc4.28"  size="0x0.2" access="RO" enum="laser_off=0x0,laser_ramping=0x1,laser_on=0x2" descr="" />
	<field name="laser2_enabled"                  offset="0xc4.30"  size="0x0.1" access="RO" enum="laser2_disabled=0x0,laser2_enabled=0x1" descr="" />
	<field name="laser_enabled"                   offset="0xc4.31"  size="0x0.1" access="RO" enum="laser_disabled=0x0,laser_enabled=0x1" descr="" />
	<field name="module_production_test_revision_lsb" offset="0xc8.0" size="0x4.0" access="RO" descr="" />
	<field name="module_production_test_revision_msb" offset="0xcc.24" size="0x0.8" access="RO" descr="" />
</node>

<node name="pddr_monitor_opcode_ext"              size="0x4.0" descr="" >
	<field name="monitor_opcode"                  offset="0x0.0"    size="0x0.16" access="RO" descr="" />
</node>

<node name="pddr_operation_info_page_cable_proto_cap_auto_ext" size="0x4.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="pddr_cable_cap_eth_ext"          offset="0x0.0"    size="0x4.0" subnode="pddr_cable_cap_eth_ext" access="RW" condition="($(parent).proto_active == Ethernet)" descr="" />
	<field name="pddr_cable_cap_ib_ext"           offset="0x0.0"    size="0x4.0" subnode="pddr_cable_cap_ib_ext" access="RW" condition="($(parent).proto_active == InfiniBand | ($(parent).proto_active == NVLink AND $(parent).ib_speed_mask_override == 1))" descr="" />
	<field name="pddr_cable_cap_nvlink_ext"       offset="0x0.0"    size="0x4.0" subnode="pddr_cable_cap_nvlink_ext" access="RW" condition="($(parent).proto_active == NVLink AND $(parent).ib_speed_mask_override == 0)" descr="" />
</node>

<node name="pddr_operation_info_page_core_to_phy_link_enabled_auto_ext" size="0x4.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="pddr_c2p_link_enabled_eth_ext"   offset="0x0.0"    size="0x4.0" subnode="pddr_c2p_link_enabled_eth_ext" access="RW" condition="($(parent).proto_active == Ethernet)" descr="" />
	<field name="pddr_c2p_link_enabled_ib_ext"    offset="0x0.0"    size="0x4.0" subnode="pddr_c2p_link_enabled_ib_ext" access="RW" condition="($(parent).proto_active == InfiniBand | ($(parent).proto_active == NVLink AND $(parent).ib_speed_mask_override == 1))" descr="" />
	<field name="pddr_c2p_link_enabled_nvlink_ext" offset="0x0.0"   size="0x4.0" subnode="pddr_c2p_link_enabled_nvlink_ext" access="RW" condition="($(parent).proto_active == NVLink AND $(parent).ib_speed_mask_override == 0)" descr="" />
</node>

<node name="pddr_operation_info_page_ext"         size="0xf8.0" descr="" >
	<field name="neg_mode_active"                 offset="0x0.16"   size="0x0.4" access="RO" enum="protocol_was_not_negotiated=0x0,MLPN_rev0_negotiated=0x1,CL73_Ethernet_negotiated=0x2,Protocol_according_to_Parallel_detect=0x3,Standard_IB_negotiated=0x4" descr="" />
	<field name="proto_active"                    offset="0x0.20"   size="0x0.4" access="RO" enum="InfiniBand=0x1,Ethernet=0x4,NVLink=0x8" descr="" />
	<field name="ib_phy_fsm_state"                offset="0x4.8"    size="0x0.8" access="RO" enum="IB_AN_FSM_DISABLED=0x0,IB_AN_FSM_INITIALY=0x1,IB_AN_FSM_RCVR_CFG=0x2,IB_AN_FSM_CFG_TEST=0x3,IB_AN_FSM_WAIT_RMT_TEST=0x4,IB_AN_FSM_WAIT_CFG_ENHANCED=0x5,IB_AN_FSM_CFG_IDLE=0x6,IB_AN_FSM_LINK_UP=0x7,IB_AN_FSM_POLLING=0x8" descr="" />
	<field name="eth_an_fsm_state"                offset="0x4.16"   size="0x0.8" access="RO" descr="" />
	<field name="phy_mngr_fsm_state"              offset="0x4.24"   size="0x0.8" access="RO" enum="Disabled=0x0,Open_port=0x1,Polling=0x2,Active=0x3,Close_port=0x4,Phy_up=0x5,Sleep=0x6,Rx_disable=0x7,Signal_detect=0x8,Receiver_detect=0x9,Sync_peer=0xa,Negotiation=0xb,Training=0xc,SubFSM_active=0xd,Protocol_Detect=0xe,Unkown=0xf" descr="" />
	<field name="phy_manager_link_enabled"        offset="0x8.0"    size="0x4.0" subnode="pddr_operation_info_page_phy_manager_link_enabled_auto_ext" access="RO" condition="$(parent).proto_active AND $(parent).ib_speed_mask_override" descr="" />
	<field name="core_to_phy_link_enabled"        offset="0xc.0"    size="0x4.0" subnode="pddr_operation_info_page_core_to_phy_link_enabled_auto_ext" access="RO" condition="$(parent).proto_active AND $(parent).ib_speed_mask_override" descr="" />
	<field name="cable_proto_cap"                 offset="0x10.0"   size="0x4.0" subnode="pddr_operation_info_page_cable_proto_cap_auto_ext" access="RO" condition="$(parent).proto_active AND $(parent).ib_speed_mask_override" descr="" />
	<field name="link_active"                     offset="0x14.0"   size="0x4.0" subnode="pddr_operation_info_page_link_active_auto_ext" access="RO" condition="$(parent).proto_active AND $(parent).ib_speed_mask_override" descr="" />
	<field name="loopback_mode"                   offset="0x18.0"   size="0x0.12" access="RO" enum="No_loopback_active=0x0,Phy_remote_loopback=0x1,Phy_local_loopback=0x2,External_local_loopback=0x4" descr="" />
	<field name="fec_mode_request"                offset="0x1c.0"   size="0x0.16" access="RO" descr="" />
	<field name="fec_mode_active"                 offset="0x1c.16"  size="0x0.16" access="RO" enum="No_FEC=0x0,Firecode_FEC=0x1,Standard_RS_FEC=0x2,Standard_LL_RS_FEC=0x3,Interleaved_Quad_RS_FEC=0x4,Interleaved_Quad_RS_FEC_PLR=0x5,Interleaved_Standard_RS_FEC=0x6,Standard_RS_KP4_FEC=0x7,Interleaved_Octet_RS_FEC_PLR=0x8,Ethernet_Consortium_LL_50G_RS_FEC=0x9,Interleaved_Ethernet_Consortium_LL_50G_RS_FEC=0xa,Interleaved_Standard_RS_FEC_PLR=0xb,RS_FEC=0xc,LL_FEC=0xd,Ethernet_Consortium_LL_50G_RS_FEC_PLR=0xe,Interleaved_Ethernet_Consortium_LL_50G_RS_FEC_PLR=0xf,Interleaved_Double_RS_Half_KP4_FEC_PLR=0x10,Interleaved_Quad_RS_Half_KP4_FEC_PLR=0x11,Interleaved_Octet_RS_Half_KP4_FEC_PLR=0x12" descr="" />
	<field name="eth_100g_fec_support"            offset="0x20.0"   size="0x0.4" access="RO" descr="" />
	<field name="eth_25g_50g_fec_support"         offset="0x20.4"   size="0x0.4" access="RO" descr="" />
	<field name="profile_fec_in_use"              offset="0x20.16"  size="0x0.16" access="RO" descr="" />
	<field name="pd_link_enabled"                 offset="0x24.0"   size="0x4.0" subnode="pddr_operation_info_page_pd_link_enabled_auto_ext" access="RO" condition="$(parent).proto_active AND $(parent).ib_speed_mask_override" descr="" />
	<field name="phy_hst_link_enabled"            offset="0x28.0"   size="0x4.0" subnode="pddr_operation_info_page_phy_hst_link_enabled_auto_ext" access="RO" condition="$(parent).proto_active AND $(parent).ib_speed_mask_override" descr="" />
	<field name="eth_an_link_enabled"             offset="0x2c.0"   size="0x4.0" access="RO" descr="" />
	<field name="link_health"                     offset="0x38.0"   size="0x0.4" access="RO" enum="disabled=0x0,attention=0x1,healthy=0x2,not_monitored=0x3" descr="" />
	<field name="attention_trigger"               offset="0x38.5"   size="0x0.8" access="RO" enum="N_A=0x0,PLR_Tx_BW_Loss=0x1,Recovery_BW_Loss=0x2,Effective_BER=0x3,symbol_error_count=0x4,Raw_BER=0x5,PLR_Rx_BW_Loss=0x6,Port_total_BW_Loss=0x7,Link_down_count=0x8,Symbol_BER=0x9" descr="" />
	<field name="attention_trigger_metric"        offset="0x38.13"  size="0x0.7" access="RO" enum="N_A=0x0,metric1=0x1,metric2=0x2,metric3=0x3,metric4=0x4,metric5=0x5,metric6=0x6,metric7=0x7,metric8=0x8,metric9=0x9,metric10=0xa,metric11=0xb,metric12=0xc,metric13=0xd,metric14=0xe,metric15=0xf" descr="" />
	<field name="link_health_config_changed"      offset="0x38.20"  size="0x0.1" access="RO" descr="" />
	<field name="local_host_class"                offset="0x3c.0"   size="0x0.3" access="RO" descr="" />
	<field name="remote_host_class"               offset="0x3c.4"   size="0x0.3" access="RO" descr="" />
	<field name="channel_diff_loss"               offset="0x3c.8"   size="0x0.5" access="RO" descr="" />
</node>

<node name="pddr_operation_info_page_link_active_auto_ext" size="0x4.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="pddr_link_active_eth_ext"        offset="0x0.0"    size="0x4.0" subnode="pddr_link_active_eth_ext" access="RW" condition="($(parent).proto_active == Ethernet)" descr="" />
	<field name="pddr_link_active_ib_ext"         offset="0x0.0"    size="0x4.0" subnode="pddr_link_active_ib_ext" access="RW" condition="($(parent).proto_active == InfiniBand | ($(parent).proto_active == NVLink AND $(parent).ib_speed_mask_override == 1))" descr="" />
	<field name="pddr_link_active_nvlink_ext"     offset="0x0.0"    size="0x4.0" subnode="pddr_link_active_nvlink_ext" access="RW" condition="($(parent).proto_active == NVLink AND $(parent).ib_speed_mask_override == 0)" descr="" />
</node>

<node name="pddr_operation_info_page_pd_link_enabled_auto_ext" size="0x4.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="pd_link_eth_enabled_ext"         offset="0x0.0"    size="0x4.0" subnode="pd_link_eth_enabled_ext" access="RW" condition="($(parent).proto_active == Ethernet)" descr="" />
	<field name="pd_link_ib_enabled_ext"          offset="0x0.0"    size="0x4.0" subnode="pd_link_ib_enabled_ext" access="RW" condition="($(parent).proto_active == InfiniBand | ($(parent).proto_active == NVLink AND $(parent).ib_speed_mask_override == 1))" descr="" />
</node>

<node name="pddr_operation_info_page_phy_hst_link_enabled_auto_ext" size="0x4.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="hst_link_eth_enabled_ext"        offset="0x0.0"    size="0x4.0" subnode="hst_link_eth_enabled_ext" access="RW" condition="($(parent).proto_active == Ethernet)" descr="" />
	<field name="hst_link_ib_enabled_ext"         offset="0x0.0"    size="0x4.0" subnode="hst_link_ib_enabled_ext" access="RW" condition="($(parent).proto_active == InfiniBand | ($(parent).proto_active == NVLink AND $(parent).ib_speed_mask_override == 1))" descr="" />
	<field name="hst_link_nvlink_enabled_ext"     offset="0x0.0"    size="0x4.0" subnode="hst_link_nvlink_enabled_ext" access="RW" condition="($(parent).proto_active == NVLink AND $(parent).ib_speed_mask_override == 0)" descr="" />
</node>

<node name="pddr_operation_info_page_phy_manager_link_enabled_auto_ext" size="0x4.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="pddr_phy_manager_link_enabled_eth_ext" offset="0x0.0" size="0x4.0" subnode="pddr_phy_manager_link_enabled_eth_ext" access="RW" condition="($(parent).proto_active == Ethernet)" descr="" />
	<field name="pddr_phy_manager_link_enabled_ib_ext" offset="0x0.0" size="0x4.0" subnode="pddr_phy_manager_link_enabled_ib_ext" access="RW" condition="($(parent).proto_active == InfiniBand | ($(parent).proto_active == NVLink AND $(parent).ib_speed_mask_override == 1))" descr="" />
	<field name="pddr_phy_manager_link_enabled_nvlink_ext" offset="0x0.0" size="0x4.0" subnode="pddr_phy_manager_link_enabled_nvlink_ext" access="RW" condition="($(parent).proto_active == NVLink AND $(parent).ib_speed_mask_override == 0)" descr="" />
</node>

<node name="pddr_phy_info_page_ext"               size="0xf8.0" descr="" >
	<field name="port_notifications"              offset="0x0.0"    size="0x0.8" access="RO" descr="" />
	<field name="negotiation_mask"                offset="0x0.8"    size="0x0.8" access="RO" descr="" />
	<field name="remote_device_type"              offset="0x0.24"   size="0x0.8" access="RO" descr="" />
	<field name="lp_ib_revision"                  offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="ib_revision"                     offset="0x4.8"    size="0x0.8" access="RO" descr="" />
	<field name="num_of_negotiation_attempts"     offset="0x4.16"   size="0x0.16" access="RO" descr="" />
	<field name="phy_manager_disable_mask"        offset="0x8.0"    size="0x0.24" access="RO" descr="" />
	<field name="hw_link_phy_state"               offset="0x8.24"   size="0x0.8" access="RO" enum="sleeping_delay=0x10,sleeping_quiet=0x11,polling_active=0x20,polling_quiet=0x21,disable=0x30,update_retimer=0x31,config_debounce=0x40,config_receiver=0x41,config_wait_remote=0x42,config_tx_reverse_lanes=0x43,config_enhanced=0x44,config_test=0x45,confg_wait_remote_test=0x46,config_wait_cfg_enhanced=0x47,config_idle=0x48,linkup=0x50,Linkup_Tx_Idle=0x51,Linkup_Tx_Empty=0x52,recover_retrain=0x60,recover_wait_remote=0x61,recover_idle=0x62,Local_down_cmd=0x63,test=0x70,Force_send_ts1=0x80,Force_send_ts2=0x90,Force_Sent_Idle=0xa0,Force_send_ts_Mlnx=0xb0,Force_send_ts3=0xc0,Force_LinkUp=0xd0,Go_To_Quiet=0xe0,Retimer_Align=0xe1,Quiet_Entry=0xe2,Quiet=0xe3,Wake=0xe4,Wake_Tx_Sleep0=0xe5,Send_Announce=0xe6,Tx_HS=0xe7,Wait_For_Cdr_Lock=0xe8" descr="" />
	<field name="pcs_phy_state"                   offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="lp_proto_enabled"                offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="lp_fec_mode_request"             offset="0x14.0"   size="0x0.16" access="RO" descr="" />
	<field name="lp_fec_mode_support"             offset="0x14.16"  size="0x0.16" access="RO" descr="" />
	<field name="ib_last_link_down_reason"        offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="eth_last_link_down_lane"         offset="0x1c.24"  size="0x4.0" access="RO" high_bound="3" low_bound="0" descr="" />
	<field name="speed_deg_db"                    offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="degrade_grade_lane0"             offset="0x28.0"   size="0x0.24" access="RO" descr="" />
	<field name="degrade_grade_lane1"             offset="0x2c.0"   size="0x0.24" access="RO" descr="" />
	<field name="degrade_grade_lane2"             offset="0x30.0"   size="0x0.24" access="RO" descr="" />
	<field name="degrade_grade_lane3"             offset="0x34.0"   size="0x0.24" access="RO" descr="" />
	<field name="num_of_presets_tested_lane7"     offset="0x38.0"   size="0x0.5" access="RO" descr="" />
	<field name="num_of_presets_tested_lane6"     offset="0x38.8"   size="0x0.5" access="RO" descr="" />
	<field name="num_of_presets_tested_lane5"     offset="0x38.16"  size="0x0.5" access="RO" descr="" />
	<field name="num_of_presets_tested_lane4"     offset="0x38.24"  size="0x0.5" access="RO" descr="" />
	<field name="kr_startup_debug_indications_5"  offset="0x3c.0"   size="0x0.16" access="RO" descr="" />
	<field name="kr_startup_debug_indications_4"  offset="0x3c.16"  size="0x0.16" access="RO" enum="Local_frame_lock=0x1,Remote_frame_lock=0x2,Local_Frame_lock_timer_expired=0x4,Remote_Frame_lock_timer_expired=0x8,Local_receiver_ready=0x10,Remote_receiver_ready=0x20,max_wait_timer_expired=0x40,Wait_timer_done=0x80,Hold_off_timer_expired=0x100,link_fail_inhibit_timer_expired=0x200" descr="" />
	<field name="kr_startup_debug_indications_7"  offset="0x40.0"   size="0x0.16" access="RO" descr="" />
	<field name="kr_startup_debug_indications_6"  offset="0x40.16"  size="0x0.16" access="RO" enum="Local_frame_lock=0x1,Remote_frame_lock=0x2,Local_Frame_lock_timer_expired=0x4,Remote_Frame_lock_timer_expired=0x8,Local_receiver_ready=0x10,Remote_receiver_ready=0x20,max_wait_timer_expired=0x40,Wait_timer_done=0x80,Hold_off_timer_expired=0x100,link_fail_inhibit_timer_expired=0x200" descr="" />
	<field name="num_of_presets_tested_lane3"     offset="0x44.0"   size="0x0.5" access="RO" descr="" />
	<field name="num_of_presets_tested_lane2"     offset="0x44.8"   size="0x0.5" access="RO" descr="" />
	<field name="num_of_presets_tested_lane1"     offset="0x44.16"  size="0x0.5" access="RO" descr="" />
	<field name="num_of_presets_tested_lane0"     offset="0x44.24"  size="0x0.5" access="RO" descr="" />
	<field name="kr_startup_fsm_lane"             offset="0x48.24"  size="0x8.0" access="RO" enum="KR_FSM_INITIALIZE=0x0,KR_FSM_SEND_TRAINING=0x1,KR_FSM_TRAIN_LOCAL_TX=0x2,KR_FSM_TRAIN_LOCAL_RX=0x3,KR_FSM_TRAIN_REMOTE=0x4,KR_FSM_LINK_READY=0x5,KR_FSM_SEND_DATA=0x6,KR_FSM_NVLT=0x7,KR_ABORT=0x8,KR_TIMEOUT=0x9,KR_FSM_IN_IDLE=0xa" high_bound="7" low_bound="0" descr="" />
	<field name="eth_an_debug_indication"         offset="0x50.0"   size="0x4.0" access="RO" descr="" />
	<field name="ib_phy_fsm_state_trace"          offset="0x54.0"   size="0x0.16" access="RO" descr="" />
	<field name="rounds_waited_for_peer_to_end_test" offset="0x54.16" size="0x0.5" access="RO" descr="" />
	<field name="eth_an_watchdog_cnt"             offset="0x54.21"  size="0x0.2" access="RO" descr="" />
	<field name="fall_from_cfg_idle_cdr_cnt"      offset="0x54.23"  size="0x0.3" access="RO" descr="" />
	<field name="fall_from_cfg_idle_cnt"          offset="0x54.26"  size="0x0.3" access="RO" descr="" />
	<field name="cdr_not_locked_cnt"              offset="0x54.29"  size="0x0.3" access="RO" descr="" />
	<field name="kr_startup_debug_indications_1"  offset="0x58.0"   size="0x0.16" access="RO" descr="" />
	<field name="kr_startup_debug_indications_0"  offset="0x58.16"  size="0x0.16" access="RO" enum="Local_frame_lock=0x1,Remote_frame_lock=0x2,Local_Frame_lock_timer_expired=0x4,Remote_Frame_lock_timer_expired=0x8,Local_receiver_ready=0x10,Remote_receiver_ready=0x20,max_wait_timer_expired=0x40,Wait_timer_done=0x80,Hold_off_timer_expired=0x100,link_fail_inhibit_timer_expired=0x200" descr="" />
	<field name="kr_startup_debug_indications_3"  offset="0x5c.0"   size="0x0.16" access="RO" descr="" />
	<field name="kr_startup_debug_indications_2"  offset="0x5c.16"  size="0x0.16" access="RO" enum="Local_frame_lock=0x1,Remote_frame_lock=0x2,Local_Frame_lock_timer_expired=0x4,Remote_Frame_lock_timer_expired=0x8,Local_receiver_ready=0x10,Remote_receiver_ready=0x20,max_wait_timer_expired=0x40,Wait_timer_done=0x80,Hold_off_timer_expired=0x100,link_fail_inhibit_timer_expired=0x200" descr="" />
	<field name="tx_tuning_stages_lane"           offset="0x60.28"  size="0x4.0" access="RO" enum="Single_preset_stage=0x1,multiple_preset_stage=0x2,LMS=0x4" high_bound="7" low_bound="0" descr="" />
	<field name="plu_tx_pwrup"                    offset="0x64.0"   size="0x0.8" access="RO" descr="" />
	<field name="plu_rx_pwrup"                    offset="0x64.8"   size="0x0.8" access="RO" descr="" />
	<field name="plu_tx_polarity"                 offset="0x64.16"  size="0x0.8" access="RO" descr="" />
	<field name="plu_rx_polarity"                 offset="0x64.24"  size="0x0.8" access="RO" descr="" />
	<field name="irisc_status"                    offset="0x68.0"   size="0x0.4" access="RO" descr="" />
	<field name="ib_cfg_delay_timeout"            offset="0x68.4"   size="0x0.2" access="RO" descr="" />
	<field name="sd_valid"                        offset="0x68.6"   size="0x0.1" access="RO" descr="" />
	<field name="plu_tx_speed"                    offset="0x68.8"   size="0x0.4" access="RO" descr="" />
	<field name="plu_rx_speed"                    offset="0x68.12"  size="0x0.4" access="RO" descr="" />
	<field name="signal_detected"                 offset="0x68.24"  size="0x0.8" access="RO" descr="" />
	<field name="stamping_reason"                 offset="0x6c.0"   size="0x4.0" access="RO" enum="com_codes_is_zero=0x1,rx_cdr_check_force_mode=0x2,com_code_compliance=0x4,eth_56g_stamped=0x8,non_mlx_qsfp_transceiver=0x10,non_mlx_sfp_transceiver=0x20,ib_comp_codes=0x40,edr_comp=0x80,fdr_comp=0x100" descr="" />
	<field name="kr_frame_lock_tuning_failure_events_count" offset="0x70.0" size="0x4.0" access="RO" descr="" />
	<field name="kr_full_tuning_failure_count"    offset="0x74.0"   size="0x4.0" access="RO" descr="" />
	<field name="pm_debug_indication"             offset="0x78.0"   size="0x0.16" access="RO" enum="phy_test_mode=0x1,force_mode_en=0x2" descr="" />
	<field name="ib_debug_indication"             offset="0x78.16"  size="0x0.16" access="RO" enum="cause_plr_tx_max_outstanding_cells=0x1" descr="" />
	<field name="pm_catastrophic_enum"            offset="0x7c.0"   size="0x0.7" access="RO" descr="" />
	<field name="pm_cat_val"                      offset="0x7c.7"   size="0x0.1" access="RO" descr="" />
	<field name="an_catastrophic_enum"            offset="0x7c.8"   size="0x0.7" access="RO" descr="" />
	<field name="an_cat_val"                      offset="0x7c.15"  size="0x0.1" access="RO" descr="" />
	<field name="hst_catastrophic_enum"           offset="0x7c.16"  size="0x0.7" access="RO" descr="" />
	<field name="hst_cat_val"                     offset="0x7c.23"  size="0x0.1" access="RO" descr="" />
	<field name="pd_catastrophic_enum"            offset="0x7c.24"  size="0x0.7" access="RO" descr="" />
	<field name="pd_cat_val"                      offset="0x7c.31"  size="0x0.1" access="RO" descr="" />
	<field name="pd_debug_indication"             offset="0x80.0"   size="0x4.0" access="RO" enum="speed_change_high_speed_module=0x1,False_positive_signal_detect=0x2,Nv2nv_force=0x4,bad_kr_mask=0x8,kr_mlx_peer=0x10,entered_signal_detect=0x20,entered_rate_config=0x40,entered_activate_sunfsm=0x80,entered_done=0x100,entered_subfsm_fail=0x200" descr="" />
	<field name="pd_count"                        offset="0x84.0"   size="0x0.6" access="RO" descr="" />
	<field name="fp_signal_detect_count"          offset="0x84.8"   size="0x0.6" access="RO" descr="" />
	<field name="hst_mismatch_reason"             offset="0x84.16"  size="0x0.2" access="RO" descr="" />
	<field name="psi_collision2"                  offset="0x84.22"  size="0x0.5" access="RO" descr="" />
	<field name="psi_collision1"                  offset="0x84.27"  size="0x0.5" access="RO" descr="" />
	<field name="nlpn_debug_ind_mask"             offset="0x88.0"   size="0x0.8" access="RO" enum="nonce_match_fail=0x1,timeout=0x2,hs_neg=0x4,dme_neg=0x8" descr="" />
	<field name="phy2mod_speed_req"               offset="0x8c.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy2mod_deactivate_lanes"        offset="0x90.0"   size="0x0.8" access="RO" descr="" />
	<field name="phy2mod_ack_lanes"               offset="0x90.8"   size="0x0.8" access="RO" descr="" />
	<field name="one_pll_mod"                     offset="0x90.29"  size="0x0.1" access="RO" descr="" />
	<field name="no_dme_mod"                      offset="0x90.30"  size="0x0.1" access="RO" descr="" />
	<field name="eeprom_prsnt"                    offset="0x90.31"  size="0x0.1" access="RO" descr="" />
	<field name="rx_bypass_mux_plt0"              offset="0x94.0"   size="0x0.2" access="RO" descr="" />
	<field name="rx_bypass_mux_plt1"              offset="0x94.2"   size="0x0.2" access="RO" descr="" />
	<field name="tx_bypass_mux_plt0"              offset="0x94.4"   size="0x0.2" access="RO" descr="" />
	<field name="tx_bypass_mux_plt1"              offset="0x94.6"   size="0x0.2" access="RO" descr="" />
	<field name="reconciliation_mux_plt0"         offset="0x94.8"   size="0x0.2" access="RO" descr="" />
	<field name="reconciliation_mux_plt1"         offset="0x94.10"  size="0x0.2" access="RO" descr="" />
	<field name="macsec_en_plt0_s0"               offset="0x94.12"  size="0x0.1" access="RO" descr="" />
	<field name="macsec_en_plt0_s1"               offset="0x94.13"  size="0x0.1" access="RO" descr="" />
	<field name="macsec_en_plt1_s0"               offset="0x94.14"  size="0x0.1" access="RO" descr="" />
	<field name="macsec_en_plt1_s1"               offset="0x94.15"  size="0x0.1" access="RO" descr="" />
	<field name="cnt_rx_frame_received_ok_s0"     offset="0x94.16"  size="0x0.4" access="RO" descr="" />
	<field name="cnt_rx_frame_received_ok_s1"     offset="0x94.20"  size="0x0.4" access="RO" descr="" />
	<field name="port_xmit_pkts_inc_s0"           offset="0x94.24"  size="0x0.4" access="RO" descr="" />
	<field name="port_xmit_pkts_inc_s1"           offset="0x94.28"  size="0x0.4" access="RO" descr="" />
	<field name="plr_rtt_ndr_4x_kp4_threshold"    offset="0x98.0"   size="0x0.16" access="RO" descr="" />
	<field name="plr_rtt_hdr_threshold"           offset="0x98.16"  size="0x0.16" access="RO" descr="" />
	<field name="plr_rtt_ndr_2x_kp4_threshold"    offset="0x9c.0"   size="0x0.16" access="RO" descr="" />
	<field name="plr_rtt_xdr_1x_kp4_threshold"    offset="0x9c.16"  size="0x0.16" access="RO" descr="" />
	<field name="plr_rtt_ndr_2x_ell_threshold"    offset="0xa0.0"   size="0x0.16" access="RO" descr="" />
	<field name="plr_rtt_ndr_4x_ell_threshold"    offset="0xa0.16"  size="0x0.16" access="RO" descr="" />
	<field name="plr_rtt_xdr_1x_ell_threshold"    offset="0xa4.0"   size="0x0.16" access="RO" descr="" />
	<field name="plr_rtt_xdr_2x_kp4_threshold"    offset="0xa4.16"  size="0x0.16" access="RO" descr="" />
	<field name="nv_link_generation"              offset="0xa8.0"   size="0x0.5" access="RO" enum="nv_link_5=0x0,nv_link_6=0x1,nv_link_7=0x2,nv_link_8=0x3" descr="" />
	<field name="plr_rtt_xdr_2x_ell_threshold"    offset="0xa8.16"  size="0x0.16" access="RO" descr="" />
	<field name="apsu_oper"                       offset="0xcc.0"   size="0x0.2" access="RO" descr="" />
	<field name="hop_count_oper"                  offset="0xcc.3"   size="0x0.2" access="RO" descr="" />
	<field name="lt_peer_det_oper"                offset="0xcc.6"   size="0x0.2" access="RO" descr="" />
	<field name="nlut_oper"                       offset="0xcc.9"   size="0x0.2" access="RO" descr="" />
	<field name="training_en_oper"                offset="0xcc.12"  size="0x0.2" access="RO" descr="" />
</node>

<node name="pddr_phy_manager_link_enabled_eth_ext" size="0x4.0" descr="" >
	<field name="phy_manager_link_eth_enabled"    offset="0x0.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="pddr_phy_manager_link_enabled_ib_ext" size="0x4.0" descr="" >
	<field name="phy_manager_link_proto_enabled"  offset="0x0.0"    size="0x0.16" access="RO" descr="" />
	<field name="phy_manager_link_width_enabled"  offset="0x0.16"   size="0x0.16" access="RO" descr="" />
</node>

<node name="pddr_phy_manager_link_enabled_nvlink_ext" size="0x4.0" descr="" >
	<field name="phy_manager_link_nvlink_enabled" offset="0x0.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="pddr_reg_ext"                         size="0x100.0" attr_required_tlvs="index:s" descr="" >
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" enum="Network_port=0x0,Near_End_Port=0x1,Internal_IC_LR_Port=0x2,Far_End_Port=0x3" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" enum="Local_port_number=0x0,IB_port_number=0x1,Out_of_band_or_PCI=0x3" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="module_ind_type"                 offset="0x0.24"   size="0x0.2" access="INDEX" enum="CPO_or_pluggable_modules=0x0,OE=0x1,ELS=0x2" descr="" />
	<field name="page_select"                     offset="0x4.0"    size="0x0.8" access="INDEX" enum="Operational_info_page=0x0,Troubleshooting_info_page=0x1,Phy_info_page=0x2,Module_info_page=0x3,link_down_info=0x6,Link_up_info=0x8,Module_latched_flag_info_page=0x9,link_partner_info_page=0xb,link_health_fec_measure_info_page=0xf" descr="" />
	<field name="module_info_ext"                 offset="0x4.29"   size="0x0.2" access="OP" enum="dbm=0x0,uW=0x1" descr="" />
	<field name="page_data"                       offset="0x8.0"    size="0xf8.0" subnode="pddr_reg_page_data_auto_ext" access="RO" union_selector="$(parent).page_select" descr="" />
</node>

<node name="pddr_reg_page_data_auto_ext"          size="0xf8.0" attr_is_union="1" descr="" >
	<field name="module_latched_flag_info_ext"    offset="0x0.0"    size="0x50.0" subnode="module_latched_flag_info_ext" access="RW" selected_by="Module_latched_flag_info_page" descr="" />
	<field name="pddr_link_down_info_page_ext"    offset="0x0.0"    size="0xf4.0" subnode="pddr_link_down_info_page_ext" access="RW" selected_by="link_down_info" descr="" />
	<field name="pddr_link_health_page_ext"       offset="0x0.0"    size="0xb0.0" subnode="pddr_link_health_page_ext" access="RW" selected_by="link_health_fec_measure_info_page" descr="" />
	<field name="pddr_link_partner_info_ext"      offset="0x0.0"    size="0x30.0" subnode="pddr_link_partner_info_ext" access="RW" selected_by="link_partner_info_page" descr="" />
	<field name="pddr_link_up_info_page_ext"      offset="0x0.0"    size="0xf8.0" subnode="pddr_link_up_info_page_ext" access="RW" selected_by="Link_up_info" descr="" />
	<field name="pddr_module_info_ext"            offset="0x0.0"    size="0xd0.0" subnode="pddr_module_info_ext" access="RW" selected_by="Module_info_page" descr="" />
	<field name="pddr_operation_info_page_ext"    offset="0x0.0"    size="0xf8.0" subnode="pddr_operation_info_page_ext" access="RW" selected_by="Operational_info_page" descr="" />
	<field name="pddr_phy_info_page_ext"          offset="0x0.0"    size="0xf8.0" subnode="pddr_phy_info_page_ext" access="RW" selected_by="Phy_info_page" descr="" />
	<field name="pddr_troubleshooting_page_ext"   offset="0x0.0"    size="0xf8.0" subnode="pddr_troubleshooting_page_ext" access="RW" selected_by="Troubleshooting_info_page" descr="" />
</node>

<node name="pddr_troubleshooting_page_ext"        size="0xf8.0" descr="" >
	<field name="group_opcode"                    offset="0x0.0"    size="0x0.16" access="INDEX" enum="Monitor_opcodes=0x0" descr="" />
	<field name="status_opcode"                   offset="0x4.0"    size="0x4.0" subnode="pddr_troubleshooting_page_status_opcode_auto_ext" access="RO" union_selector="$(parent).group_opcode" descr="" />
	<field name="status_message"                  offset="0xc.0"    size="0xec.0" access="RO" high_bound="58" low_bound="0" descr="" />
</node>

<node name="pddr_troubleshooting_page_status_opcode_auto_ext" size="0x4.0" attr_is_union="1" descr="" >
	<field name="pddr_monitor_opcode_ext"         offset="0x0.0"    size="0x4.0" subnode="pddr_monitor_opcode_ext" access="RW" selected_by="Monitor_opcodes" descr="" />
</node>

<node name="pevnt_ext"                            size="0x8.0" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="rx_cont"                         offset="0x4.0"    size="0x0.1" access="RO" descr="" />
	<field name="tx_cont"                         offset="0x4.1"    size="0x0.1" access="RO" descr="" />
</node>

<node name="pfcc_reg_ext"                         size="0x20.0" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="prio_mask_rx"                    offset="0x4.0"    size="0x0.8" access="OP" descr="" />
	<field name="prio_mask_tx"                    offset="0x4.16"   size="0x0.8" access="OP" descr="" />
	<field name="ppan"                            offset="0x4.28"   size="0x0.4" access="RW" enum="disabled=0x0,enabled=0x1" descr="" />
	<field name="pfctx"                           offset="0x8.16"   size="0x0.8" access="RW" descr="" />
	<field name="aptx"                            offset="0x8.30"   size="0x0.1" access="RO" descr="" />
	<field name="pptx"                            offset="0x8.31"   size="0x0.1" access="RW" descr="" />
	<field name="pfcrx"                           offset="0xc.16"   size="0x0.8" access="RW" descr="" />
	<field name="aprx"                            offset="0xc.30"   size="0x0.1" access="RO" descr="" />
	<field name="pprx"                            offset="0xc.31"   size="0x0.1" access="RW" descr="" />
	<field name="pfc_rx_timer_value"              offset="0x18.0"   size="0x0.16" access="RW" descr="" />
	<field name="pfc_rx_timer_mode"               offset="0x18.16"  size="0x0.2" access="RW" enum="TIMER=0x0,FIXED_VALUE=0x1,DOUBLE_TIMER=0x2" descr="" />
</node>

<node name="pfldc_ext"                            size="0x24.0" attr_required_tlvs="index:s,index:m" descr="" >
	<field name="plane_ind"                       offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" enum="Local_port_number=0x0,IB_port_number=0x1,Out_of_band_or_PCI=0x3" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="debug_mode_oper"                 offset="0x4.0"    size="0x0.2" access="RO" enum="regular_operation=0x0,debug_mode=0x1,debug_mode_linkup=0x2,debug_mode_armed=0x3" descr="" />
	<field name="debug_mode_admin"                offset="0x4.8"    size="0x0.8" access="RW" enum="force_debug_mode=0x1,force_debug_mode_logic_up=0x2,arm_auto_debug_mode=0x4,arm_auto_debug_mode_once=0x8" descr="" />
	<field name="debug_mode_cap"                  offset="0x4.16"   size="0x0.8" access="RO" enum="force_debug_mode=0x1,force_debug_mode_logic_up=0x2,auto_debug_mode=0x4" descr="" />
	<field name="disable_debug_mode_admin"        offset="0x4.25"   size="0x0.1" access="WO" enum="do_nothing=0x0,disable_debug_mode=0x1" descr="" />
	<field name="change_recovery_flow_admin"      offset="0x4.26"   size="0x0.2" access="RW" enum="fw_default=0x0,force_skip_recovery=0x1,force_recovery=0x2,Reserved=0x3" descr="" />
	<field name="change_recovery_flow_cap"        offset="0x4.28"   size="0x0.1" access="RO" enum="not_supported=0x0,supported=0x1" descr="" />
	<field name="all_ports_admin"                 offset="0x4.29"   size="0x0.1" access="RW" enum="single_port=0x0,all_ports=0x1" descr="" />
	<field name="all_ports_cap"                   offset="0x4.30"   size="0x0.1" access="RO" enum="not_supported=0x0,supported=0x1" descr="" />
	<field name="dc_cpl_allow"                    offset="0x4.31"   size="0x0.1" access="WO" descr="" />
	<field name="debug_mode_timer_period"         offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="debug_mode_timer_admin"          offset="0x8.22"   size="0x0.1" access="RW" enum="no_timer=0x0,set_timer=0x1" descr="" />
	<field name="debug_mode_timer_cap"            offset="0x8.24"   size="0x0.1" access="RO" enum="not_supported=0x0,supported=0x1" descr="" />
	<field name="detect_markers_admin"            offset="0x8.26"   size="0x0.2" access="RW" enum="fw_default=0x0,enable_markers_detection=0x1,disable_markers_detection=0x2,reserved=0x3" descr="" />
	<field name="transmit_markers_admin"          offset="0x8.28"   size="0x0.2" access="RW" enum="fw_default=0x0,enable_markers_transmission=0x1,disable_markers_transmission=0x2,reserved=0x3" descr="" />
	<field name="transmit_detect_markers_cap"     offset="0x8.30"   size="0x0.2" access="RO" enum="transmit_markers_override_supported=0x1,detect_markers_override_supported=0x2" descr="" />
	<field name="debug_mode_active_time"          offset="0x14.0"   size="0x0.18" access="RO" descr="" />
</node>

<node name="pfsc_reg_ext"                         size="0x10.0" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="fwd_admin"                       offset="0x4.0"    size="0x0.4" access="RW" descr="" />
	<field name="fwd_oper"                        offset="0x8.0"    size="0x0.4" access="RO" descr="" />
</node>

<node name="pgcb_ext"                             size="0x2a0.0" descr="" >
	<field name="cfg_buffer_num"                  offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="first"                           offset="0x0.29"   size="0x0.1" access="OP" descr="" />
	<field name="last"                            offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="clr"                             offset="0x0.31"   size="0x0.1" access="OP" descr="" />
	<field name="buffer_size"                     offset="0x4.0"    size="0x0.16" access="RW" descr="" />
	<field name="version_major"                   offset="0x4.16"   size="0x0.16" access="RW" descr="" />
	<field name="buffer_offset"                   offset="0x8.0"    size="0x0.16" access="INDEX" descr="" />
	<field name="version_minor"                   offset="0x8.16"   size="0x0.16" access="RW" descr="" />
	<field name="ports_bitmap"                    offset="0x20.0"   size="0x80.0" access="RW" high_bound="31" low_bound="0" descr="" />
	<field name="buffer"                          offset="0xa0.0"   size="0x200.0" access="RW" high_bound="127" low_bound="0" descr="" />
</node>

<node name="pglf_capabilities_page_ext"           size="0x20.0" descr="" >
	<field name="sampling_rate"                   offset="0x0.0"    size="0x0.8" access="RO" descr="" />
	<field name="metric_events_cap"               offset="0x0.21"   size="0x0.1" access="RO" descr="" />
	<field name="window_data_validation_cap"      offset="0x0.23"   size="0x0.1" access="RO" descr="" />
	<field name="number_of_metrics"               offset="0x0.25"   size="0x0.5" access="RO" descr="" />
	<field name="supported_metric_types"          offset="0x4.0"    size="0x0.16" access="RO" descr="" />
	<field name="thr_crossing_action_cap"         offset="0x8.0"    size="0x0.8" access="RO" descr="" />
</node>

<node name="pglf_group_profile_metrics_parameters_page_ext" size="0x20.0" descr="" >
	<field name="metric_type"                     offset="0x0.0"    size="0x0.4" access="RW" descr="" />
	<field name="set_to_default"                  offset="0x0.23"   size="0x0.1" access="RW" descr="" />
	<field name="metric_index"                    offset="0x0.25"   size="0x0.5" access="INDEX" descr="" />
	<field name="time_window"                     offset="0x4.0"    size="0x0.20" access="RW" descr="" />
	<field name="single_window_sampling"          offset="0x4.22"   size="0x0.1" access="RW" descr="" />
	<field name="warning_threshold"               offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="normal_threshold"                offset="0x8.16"   size="0x0.16" access="RW" descr="" />
	<field name="alarm_threshold"                 offset="0xc.0"    size="0x0.16" access="RW" descr="" />
	<field name="alarm_event_ctrl"                offset="0x10.13"  size="0x0.2" access="RW" descr="" />
	<field name="warning_event_ctrl"              offset="0x10.16"  size="0x0.2" access="RW" descr="" />
	<field name="normal_event_ctrl"               offset="0x10.19"  size="0x0.2" access="RW" descr="" />
	<field name="alarm_th_crossing_action"        offset="0x10.22"  size="0x0.3" access="RW" descr="" />
	<field name="warning_th_crossing_action"      offset="0x10.27"  size="0x0.3" access="RW" descr="" />
	<field name="window_data_validation_thr"      offset="0x14.0"   size="0x0.7" access="RW" descr="" />
	<field name="window_data_validation_en"       offset="0x14.9"   size="0x0.1" access="RW" descr="" />
</node>

<node name="pglf_group_profile_status_page_ext"   size="0x20.0" descr="" >
	<field name="metrics_configured_indication_mask" offset="0x0.0" size="0x0.16" access="RO" descr="" />
</node>

<node name="pglf_port_metrics_control_configuration_ext" size="0x20.0" descr="" >
	<field name="enable_ctrl_metric9"             offset="0x0.0"    size="0x0.2" access="RW" descr="" />
	<field name="enable_ctrl_metric8"             offset="0x0.3"    size="0x0.2" access="RW" descr="" />
	<field name="enable_ctrl_metric7"             offset="0x0.6"    size="0x0.2" access="RW" descr="" />
	<field name="enable_ctrl_metric6"             offset="0x0.9"    size="0x0.2" access="RW" descr="" />
	<field name="enable_ctrl_metric5"             offset="0x0.12"   size="0x0.2" access="RW" descr="" />
	<field name="enable_ctrl_metric4"             offset="0x0.15"   size="0x0.2" access="RW" descr="" />
	<field name="enable_ctrl_metric3"             offset="0x0.18"   size="0x0.2" access="RW" descr="" />
	<field name="enable_ctrl_metric2"             offset="0x0.21"   size="0x0.2" access="RW" descr="" />
	<field name="enable_ctrl_metric1"             offset="0x0.24"   size="0x0.2" access="RW" descr="" />
	<field name="event_ctrl_admin"                offset="0x0.27"   size="0x0.2" access="RW" descr="" />
	<field name="event_ctrl_oper"                 offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="enable_ctrl_metric15"            offset="0x4.12"   size="0x0.2" access="RW" descr="" />
	<field name="enable_ctrl_metric14"            offset="0x4.15"   size="0x0.2" access="RW" descr="" />
	<field name="enable_ctrl_metric13"            offset="0x4.18"   size="0x0.2" access="RW" descr="" />
	<field name="enable_ctrl_metric12"            offset="0x4.21"   size="0x0.2" access="RW" descr="" />
	<field name="enable_ctrl_metric11"            offset="0x4.24"   size="0x0.2" access="RW" descr="" />
	<field name="enable_ctrl_metric10"            offset="0x4.27"   size="0x0.2" access="RW" descr="" />
	<field name="state_of_metric8"                offset="0x8.0"    size="0x0.3" access="RO" descr="" />
	<field name="state_of_metric7"                offset="0x8.4"    size="0x0.3" access="RO" descr="" />
	<field name="state_of_metric6"                offset="0x8.8"    size="0x0.3" access="RO" descr="" />
	<field name="state_of_metric5"                offset="0x8.12"   size="0x0.3" access="RO" descr="" />
	<field name="state_of_metric4"                offset="0x8.16"   size="0x0.3" access="RO" descr="" />
	<field name="state_of_metric3"                offset="0x8.20"   size="0x0.3" access="RO" descr="" />
	<field name="state_of_metric2"                offset="0x8.24"   size="0x0.3" access="RO" descr="" />
	<field name="state_of_metric1"                offset="0x8.28"   size="0x0.3" access="RO" descr="" />
	<field name="state_of_metric15"               offset="0xc.4"    size="0x0.3" access="RO" descr="" />
	<field name="state_of_metric14"               offset="0xc.8"    size="0x0.3" access="RO" descr="" />
	<field name="state_of_metric13"               offset="0xc.12"   size="0x0.3" access="RO" descr="" />
	<field name="state_of_metric12"               offset="0xc.16"   size="0x0.3" access="RO" descr="" />
	<field name="state_of_metric11"               offset="0xc.20"   size="0x0.3" access="RO" descr="" />
	<field name="state_of_metric10"               offset="0xc.24"   size="0x0.3" access="RO" descr="" />
	<field name="state_of_metric9"                offset="0xc.28"   size="0x0.3" access="RO" descr="" />
</node>

<node name="pglf_reg_ext"                         size="0x2c.0" descr="" >
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" enum="Network_port=0x0,Near_End_Port=0x1,Internal_IC_LR_Port=0x2,Far_End_Port=0x3" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" enum="Local_port_number=0x0,IB_port_number=0x1,Out_of_band_or_PCI=0x3" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="page_select"                     offset="0x4.0"    size="0x0.4" access="INDEX" enum="capabilities_page=0x0,group_profile_status_page=0x1,group_profile_metrics_parameters_page=0x2,port_metrics_control_configuration_page=0x3" descr="" />
	<field name="group_profile_number"            offset="0x4.25"   size="0x0.5" access="INDEX" descr="" />
	<field name="page_data"                       offset="0xc.0"    size="0x20.0" subnode="pglf_reg_page_data_auto_ext" access="RW" union_selector="$(parent).page_select" descr="" />
</node>

<node name="pglf_reg_page_data_auto_ext"          size="0x20.0" attr_is_union="1" descr="" >
	<field name="pglf_capabilities_page_ext"      offset="0x0.0"    size="0x20.0" subnode="pglf_capabilities_page_ext" access="RW" selected_by="capabilities_page" descr="" />
	<field name="pglf_group_profile_metrics_parameters_page_ext" offset="0x0.0" size="0x20.0" subnode="pglf_group_profile_metrics_parameters_page_ext" access="RW" selected_by="group_profile_metrics_parameters_page" descr="" />
	<field name="pglf_group_profile_status_page_ext" offset="0x0.0" size="0x20.0" subnode="pglf_group_profile_status_page_ext" access="RW" selected_by="group_profile_status_page" descr="" />
	<field name="pglf_port_metrics_control_configuration_ext" offset="0x0.0" size="0x20.0" subnode="pglf_port_metrics_control_configuration_ext" access="RW" selected_by="port_metrics_control_configuration_page" descr="" />
</node>

<node name="pgmr_ext"                             size="0x2c.0" attr_required_tlvs="index:s" descr="" >
	<field name="pg_sel"                          offset="0x0.0"    size="0x0.1" access="OP" descr="" />
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" descr="" />
	<field name="group"                           offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="version"                         offset="0x0.24"   size="0x0.4" access="RO" descr="" />
	<field name="status"                          offset="0x0.28"   size="0x0.4" access="RO" descr="" />
	<field name="group_of_port"                   offset="0x4.4"    size="0x0.4" access="RW" descr="" />
	<field name="ports_mapping_of_group"          offset="0x8.0"    size="0x24.0" access="RW" high_bound="8" low_bound="0" descr="" />
</node>

<node name="pgrrs_ext"                            size="0x90.0" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="nldf_status"                     offset="0x0.29"   size="0x0.3" access="RO" descr="" />
	<field name="reg_status_entry"                offset="0x10.0"   size="0x80.0" subnode="reg_return_status_ext" access="RO" high_bound="31" low_bound="0" descr="" />
</node>

<node name="pguid_reg_ext"                        size="0x60.0" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="sys_guid"                        offset="0x4.0"    size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
	<field name="node_guid"                       offset="0x14.0"   size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
	<field name="port_guid"                       offset="0x24.0"   size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
	<field name="allocated_guid"                  offset="0x34.0"   size="0x10.0" access="RO" high_bound="3" low_bound="0" descr="" />
</node>

<node name="phbr_ext"                             size="0x1c.0" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="hist_id"                         offset="0x4.0"    size="0x0.8" access="INDEX" descr="" />
	<field name="hist_type"                       offset="0x8.0"    size="0x0.16" access="RW" descr="" />
	<field name="mode"                            offset="0x8.28"   size="0x0.3" access="RW" enum="Linear=0x0,Exponential=0x1" descr="" />
	<field name="first_bin_thr"                   offset="0xc.0"    size="0x4.0" access="RW" descr="" />
	<field name="bin_size"                        offset="0x10.0"   size="0x4.0" access="RW" descr="" />
	<field name="hist_repeat_num"                 offset="0x14.0"   size="0x0.24" access="RW" descr="" />
	<field name="sample_time"                     offset="0x18.0"   size="0x0.6" access="RW" descr="" />
</node>

<node name="phrr_reg_ext"                         size="0x68.0" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="clr"                             offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="hist_id"                         offset="0x4.0"    size="0x0.8" access="INDEX" descr="" />
	<field name="bin"                             offset="0x10.0"   size="0x50.0" subnode="uint64" access="RO" high_bound="9" low_bound="0" descr="" />
	<field name="min_watermark"                   offset="0x60.0"   size="0x4.0" access="RO" descr="" />
	<field name="max_watermark"                   offset="0x64.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="phys_layer_cntrs_ext"                 size="0xf8.0" descr="" >
	<field name="time_since_last_clear_high"      offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="time_since_last_clear_low"       offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="symbol_errors_high"              offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="symbol_errors_low"               offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="sync_headers_errors_high"        offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="sync_headers_errors_low"         offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="edpl_bip_errors_lane0_high"      offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="edpl_bip_errors_lane0_low"       offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
	<field name="edpl_bip_errors_lane1_high"      offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="edpl_bip_errors_lane1_low"       offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="edpl_bip_errors_lane2_high"      offset="0x28.0"   size="0x4.0" access="RO" descr="" />
	<field name="edpl_bip_errors_lane2_low"       offset="0x2c.0"   size="0x4.0" access="RO" descr="" />
	<field name="edpl_bip_errors_lane3_high"      offset="0x30.0"   size="0x4.0" access="RO" descr="" />
	<field name="edpl_bip_errors_lane3_low"       offset="0x34.0"   size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_corrected_blocks_lane0_high" offset="0x38.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_corrected_blocks_lane0_low" offset="0x3c.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_corrected_blocks_lane1_high" offset="0x40.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_corrected_blocks_lane1_low" offset="0x44.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_corrected_blocks_lane2_high" offset="0x48.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_corrected_blocks_lane2_low" offset="0x4c.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_corrected_blocks_lane3_high" offset="0x50.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_corrected_blocks_lane3_low" offset="0x54.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_uncorrectable_blocks_lane0_high" offset="0x58.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_uncorrectable_blocks_lane0_low" offset="0x5c.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_uncorrectable_blocks_lane1_high" offset="0x60.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_uncorrectable_blocks_lane1_low" offset="0x64.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_uncorrectable_blocks_lane2_high" offset="0x68.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_uncorrectable_blocks_lane2_low" offset="0x6c.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_uncorrectable_blocks_lane3_high" offset="0x70.0" size="0x4.0" access="RO" descr="" />
	<field name="fc_fec_uncorrectable_blocks_lane3_low" offset="0x74.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_blocks_high"    offset="0x78.0"   size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_blocks_low"     offset="0x7c.0"   size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_uncorrectable_blocks_high" offset="0x80.0"  size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_uncorrectable_blocks_low" offset="0x84.0"   size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_no_errors_blocks_high"    offset="0x88.0"   size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_no_errors_blocks_low"     offset="0x8c.0"   size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_total_high" offset="0x98.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_total_low" offset="0x9c.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane0_high" offset="0xa0.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane0_low" offset="0xa4.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane1_high" offset="0xa8.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane1_low" offset="0xac.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane2_high" offset="0xb0.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane2_low" offset="0xb4.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane3_high" offset="0xb8.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane3_low" offset="0xbc.0" size="0x4.0" access="RO" descr="" />
	<field name="link_down_events"                offset="0xc0.0"   size="0x4.0" access="RO" descr="" />
	<field name="successful_recovery_events"      offset="0xc4.0"   size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane4_high" offset="0xc8.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane4_low" offset="0xcc.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane5_high" offset="0xd0.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane5_low" offset="0xd4.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane6_high" offset="0xd8.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane6_low" offset="0xdc.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane7_high" offset="0xe0.0" size="0x4.0" access="RO" descr="" />
	<field name="rs_fec_corrected_symbols_lane7_low" offset="0xe4.0" size="0x4.0" access="RO" descr="" />
	<field name="unintentional_link_down_events"  offset="0xf0.0"   size="0x4.0" access="RO" descr="" />
	<field name="intentional_link_down_events"    offset="0xf4.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="phys_layer_stat_cntrs_ext"            size="0xf8.0" descr="" >
	<field name="time_since_last_clear_high"      offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="time_since_last_clear_low"       offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="phy_received_bits_high"          offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="phy_received_bits_low"           offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="phy_symbol_errors_high"          offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_symbol_errors_low"           offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_corrected_bits_high"         offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_corrected_bits_low"          offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane0_high"       offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane0_low"        offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane1_high"       offset="0x28.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane1_low"        offset="0x2c.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane2_high"       offset="0x30.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane2_low"        offset="0x34.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane3_high"       offset="0x38.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane3_low"        offset="0x3c.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane4_high"       offset="0x40.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane4_low"        offset="0x44.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane5_high"       offset="0x48.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane5_low"        offset="0x4c.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane6_high"       offset="0x50.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane6_low"        offset="0x54.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane7_high"       offset="0x58.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_raw_errors_lane7_low"        offset="0x5c.0"   size="0x4.0" access="RO" descr="" />
	<field name="raw_ber_coef"                    offset="0x60.0"   size="0x0.4" access="RO" descr="" />
	<field name="raw_ber_magnitude"               offset="0x60.8"   size="0x0.8" access="RO" descr="" />
	<field name="fc_zero_hist"                    offset="0x60.16"  size="0x0.10" access="RO" descr="" />
	<field name="effective_ber_coef"              offset="0x64.0"   size="0x0.4" access="RO" descr="" />
	<field name="effective_ber_magnitude"         offset="0x64.8"   size="0x0.8" access="RO" descr="" />
	<field name="symbol_ber_coef"                 offset="0x68.0"   size="0x0.4" access="RO" descr="" />
	<field name="symbol_ber_magnitude"            offset="0x68.8"   size="0x0.8" access="RO" descr="" />
	<field name="raw_ber_coef_lane1"              offset="0x6c.0"   size="0x0.4" access="RO" descr="" />
	<field name="raw_ber_magnitude_lane1"         offset="0x6c.8"   size="0x0.8" access="RO" descr="" />
	<field name="raw_ber_coef_lane0"              offset="0x6c.16"  size="0x0.4" access="RO" descr="" />
	<field name="raw_ber_magnitude_lane0"         offset="0x6c.24"  size="0x0.8" access="RO" descr="" />
	<field name="raw_ber_coef_lane3"              offset="0x70.0"   size="0x0.4" access="RO" descr="" />
	<field name="raw_ber_magnitude_lane3"         offset="0x70.8"   size="0x0.8" access="RO" descr="" />
	<field name="raw_ber_coef_lane2"              offset="0x70.16"  size="0x0.4" access="RO" descr="" />
	<field name="raw_ber_magnitude_lane2"         offset="0x70.24"  size="0x0.8" access="RO" descr="" />
	<field name="raw_ber_coef_lane5"              offset="0x74.0"   size="0x0.4" access="RO" descr="" />
	<field name="raw_ber_magnitude_lane5"         offset="0x74.8"   size="0x0.8" access="RO" descr="" />
	<field name="raw_ber_coef_lane4"              offset="0x74.16"  size="0x0.4" access="RO" descr="" />
	<field name="raw_ber_magnitude_lane4"         offset="0x74.24"  size="0x0.8" access="RO" descr="" />
	<field name="raw_ber_coef_lane7"              offset="0x78.0"   size="0x0.4" access="RO" descr="" />
	<field name="raw_ber_magnitude_lane7"         offset="0x78.8"   size="0x0.8" access="RO" descr="" />
	<field name="raw_ber_coef_lane6"              offset="0x78.16"  size="0x0.4" access="RO" descr="" />
	<field name="raw_ber_magnitude_lane6"         offset="0x78.24"  size="0x0.8" access="RO" descr="" />
	<field name="phy_effective_errors_high"       offset="0x7c.0"   size="0x4.0" access="RO" descr="" />
	<field name="phy_effective_errors_low"        offset="0x80.0"   size="0x4.0" access="RO" descr="" />
	<field name="time_since_last_link_up"         offset="0x94.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_up_time"                    offset="0x98.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="plcc_reg_ext"                         size="0x18.0" attr_required_tlvs="index:s" descr="" >
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" enum="Network_port=0x0,Near_End_Port=0x1,Internal_IC_LR_Port=0x2,Far_End_Port=0x3" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" enum="Local_port_number=0x0,IB_port_number=0x1,Out_of_band_or_PCI=0x3" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="page_select"                     offset="0x4.0"    size="0x0.4" access="INDEX" enum="High_symbol_error_rate_configuration_page=0x0,High_bit_error_rate_configuration_page=0x1,RS_FEC_link_fail_configuration_page=0x2" descr="" />
	<field name="page_cap"                        offset="0x4.16"   size="0x0.16" access="RO" descr="" />
	<field name="page_data"                       offset="0x8.0"    size="0x10.0" subnode="plcc_reg_page_data_auto_ext" access="RW" union_selector="$(parent).page_select" descr="" />
</node>

<node name="plcc_reg_page_data_auto_ext"          size="0x10.0" attr_is_union="1" descr="" >
	<field name="High_bit_error_rate_configuration_page_ext" offset="0x0.0" size="0x10.0" subnode="High_bit_error_rate_configuration_page_ext" access="RW" selected_by="High_bit_error_rate_configuration_page" descr="" />
	<field name="High_symbol_error_rate_configuration_page_ext" offset="0x0.0" size="0x10.0" subnode="High_symbol_error_rate_configuration_page_ext" access="RW" selected_by="High_symbol_error_rate_configuration_page" descr="" />
	<field name="plcc_rs_fec_link_fail_configuraion_page_ext" offset="0x0.0" size="0x10.0" subnode="plcc_rs_fec_link_fail_configuraion_page_ext" access="RW" selected_by="RS_FEC_link_fail_configuration_page" descr="" />
</node>

<node name="plcc_rs_fec_link_fail_configuraion_page_ext" size="0x10.0" descr="" >
	<field name="rs_fec_consec_bad_cw_link_fail_th_oper" offset="0x0.0" size="0x0.7" access="RO" descr="" />
	<field name="rs_fec_consec_bad_cw_link_fail_th_admin" offset="0x0.11" size="0x0.7" access="RW" descr="" />
	<field name="rs_fec_consec_bad_cw_link_fail_en_oper" offset="0x0.22" size="0x0.1" access="RO" descr="" />
	<field name="rs_fec_consec_bad_cw_link_fail_en_admin" offset="0x0.24" size="0x0.2" access="RW" descr="" />
</node>

<node name="plds_ext"                             size="0x18.0" attr_required_tlvs="index:s" descr="" >
	<field name="fec_uncor_cap"                   offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="plr_retry_cap"                   offset="0x0.1"    size="0x0.1" access="RO" descr="" />
	<field name="fec_uncor_force_cap"             offset="0x0.2"    size="0x0.1" access="RO" descr="" />
	<field name="plr_retry_force_cap"             offset="0x0.3"    size="0x0.1" access="RO" descr="" />
	<field name="fec_uncor_force"                 offset="0x0.4"    size="0x0.1" access="RW" descr="" />
	<field name="plr_retry_force"                 offset="0x0.5"    size="0x0.1" access="RW" descr="" />
	<field name="delayed_recovery_force"          offset="0x0.6"    size="0x0.1" access="RW" descr="" />
	<field name="delayed_recovery_cap"            offset="0x0.7"    size="0x0.1" access="RO" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="neg_res"                         offset="0x4.0"    size="0x0.1" access="RO" descr="" />
	<field name="link_dwn_default_state_cfg"      offset="0x4.4"    size="0x0.4" access="RW" descr="" />
	<field name="link_down_cap"                   offset="0x4.10"   size="0x0.8" access="RO" enum="LinkDownDefaultState=0x1,Polling=0x2,Sleep=0x4,Disable=0x8" descr="" />
	<field name="config_down_cap"                 offset="0x4.21"   size="0x0.11" access="RO" enum="LinkLocalErrorDefaultState=0x1,LinkRemoteErrorDefaultState=0x2,RemoteDownCMD2Disable=0x4,RemoteDownCMD2Sleep=0x8,RemoteDownDueToReset=0x10,RemoteDownDueToUpperLayerDP=0x20,RemoteDownDueToPortLock=0x40,RemoteDownDueToThermal=0x80" descr="" />
	<field name="link_dwn_rmt_thermal_cfg"        offset="0x8.1"    size="0x0.3" access="RW" descr="" />
	<field name="link_dwn_rmt_port_lock_cfg"      offset="0x8.5"    size="0x0.3" access="RW" descr="" />
	<field name="link_dwn_rmt_up_layer_cfg"       offset="0x8.9"    size="0x0.3" access="RW" descr="" />
	<field name="link_dwn_rmt_reset_cfg"          offset="0x8.13"   size="0x0.3" access="RW" descr="" />
	<field name="link_dwn_rmt_sleep_cfg"          offset="0x8.17"   size="0x0.3" access="RW" descr="" />
	<field name="link_dwn_rmt_disable_cfg"        offset="0x8.21"   size="0x0.3" access="RW" descr="" />
	<field name="link_dwn_rmt_error_cfg"          offset="0x8.25"   size="0x0.3" access="RW" descr="" />
	<field name="link_dwn_local_error_cfg"        offset="0x8.29"   size="0x0.3" access="RW" descr="" />
	<field name="set_mask"                        offset="0xc.0"    size="0x0.11" access="WO" enum="LinkLocalErrorDefaultState_en=0x1,LinkRemoteErrorDefaultState_en=0x2,RemoteDownCMD2Disable_en=0x4,RemoteDownCMD2Sleep_en=0x8,RemoteDownDueToReset_en=0x10,RemoteDownDueToUpperLayerDP_en=0x20,RemoteDownDueToPortLock_en=0x40,RemoteDownDueToThermal_en=0x80" descr="" />
	<field name="linkup_retry_iterations"         offset="0xc.24"   size="0x0.8" access="RW" descr="" />
	<field name="rs_fec_uncor_th"                 offset="0x10.0"   size="0x0.7" access="RW" descr="" />
	<field name="plr_csn_retry_th_oper"           offset="0x10.7"   size="0x0.9" access="RO" descr="" />
	<field name="plr_csn_retry_th"                offset="0x10.16"  size="0x0.9" access="RW" descr="" />
	<field name="rs_fec_uncor_th_oper"            offset="0x10.25"  size="0x0.7" access="RO" descr="" />
	<field name="delayed_recovery_oper"           offset="0x14.0"   size="0x0.2" access="RO" descr="" />
	<field name="delayed_recovery_admin"          offset="0x14.2"   size="0x0.2" access="RW" descr="" />
</node>

<node name="plib_reg_ext"                         size="0x10.0" descr="" >
	<field name="ib_port"                         offset="0x0.0"    size="0x0.10" access="RW" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="split_num"                       offset="0x4.0"    size="0x0.4" access="RW" descr="" />
</node>

<node name="plibdb_ext"                           size="0x10.0" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="ib_port_1x"                      offset="0x4.0"    size="0x0.10" access="RO" descr="" />
	<field name="ib_port_2x"                      offset="0x8.0"    size="0x0.10" access="RO" descr="" />
	<field name="ib_port_4x"                      offset="0xc.0"    size="0x0.10" access="RO" descr="" />
</node>

<node name="pltc_reg_ext"                         size="0x10.0" attr_required_tlvs="index:s" descr="" >
	<field name="lane_mask"                       offset="0x0.0"    size="0x0.8" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="precoding_cap_mask"              offset="0x4.0"    size="0x0.4" access="RO" descr="" />
	<field name="local_tx_precoding_admin"        offset="0x8.0"    size="0x0.2" access="RW" descr="" />
	<field name="local_rx_precoding_admin"        offset="0x8.16"   size="0x0.2" access="RW" descr="" />
	<field name="local_tx_precoding_oper"         offset="0xc.0"    size="0x0.2" access="RO" descr="" />
	<field name="local_rx_precoding_oper"         offset="0xc.16"   size="0x0.2" access="RO" descr="" />
</node>

<node name="plu_general_tracer_page_ext"          size="0x18.0" descr="" >
	<field name="cw_bad_cap"                      offset="0x0.0"    size="0x0.2" access="RO" enum="non_valid=0x0,fec0_valid=0x1,fec0_to_fec1_valid=0x2,fec0_to_fec3_valid=0x3" descr="" />
	<field name="hist_cap"                        offset="0x0.3"    size="0x0.2" access="RO" enum="non_valid=0x0,fec0_valid=0x1,fec0_to_fec1_valid=0x2" descr="" />
	<field name="clear_on_read_admin"             offset="0x0.10"   size="0x0.2" access="RW" enum="fw_default=0x0,clear_on_read=0x1,no_clear_on_read=0x2" descr="" />
	<field name="clear_on_recovery_success_admin" offset="0x0.13"   size="0x0.2" access="RW" enum="fw_default=0x0,clear_on_success=0x1,no_clear_on_success=0x2" descr="" />
	<field name="cw_bad_stop_condition_cap"       offset="0x0.17"   size="0x0.2" access="RO" descr="" />
	<field name="hist_stop_condition_cap"         offset="0x0.21"   size="0x0.2" access="RO" descr="" />
	<field name="cw_bad_stop_condition_oper"      offset="0x0.24"   size="0x0.1" access="RO" descr="" />
	<field name="hist_stop_condition_oper"        offset="0x0.26"   size="0x0.1" access="RO" descr="" />
	<field name="cw_bad_stop_condition"           offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="hist_stop_condition"             offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="clr"                             offset="0x0.31"   size="0x0.1" access="OP" descr="" />
	<field name="Previous_7_FEC_block_histogram_fec0" offset="0x4.0" size="0x0.4" access="RO" descr="" />
	<field name="Previous_6_FEC_block_histogram_fec0" offset="0x4.4" size="0x0.4" access="RO" descr="" />
	<field name="Previous_5_FEC_block_histogram_fec0" offset="0x4.8" size="0x0.4" access="RO" descr="" />
	<field name="Previous_4_FEC_block_histogram_fec0" offset="0x4.12" size="0x0.4" access="RO" descr="" />
	<field name="Previous_3_FEC_block_histogram_fec0" offset="0x4.16" size="0x0.4" access="RO" descr="" />
	<field name="Previous_2_FEC_block_histogram_fec0" offset="0x4.20" size="0x0.4" access="RO" descr="" />
	<field name="Previous_1_FEC_block_histogram_fec0" offset="0x4.24" size="0x0.4" access="RO" descr="" />
	<field name="Previous_0_FEC_block_histogram_fec0" offset="0x4.28" size="0x0.4" access="RO" descr="" />
	<field name="Previous_7_FEC_block_histogram_fec1" offset="0x8.0" size="0x0.4" access="RO" descr="" />
	<field name="Previous_6_FEC_block_histogram_fec1" offset="0x8.4" size="0x0.4" access="RO" descr="" />
	<field name="Previous_5_FEC_block_histogram_fec1" offset="0x8.8" size="0x0.4" access="RO" descr="" />
	<field name="Previous_4_FEC_block_histogram_fec1" offset="0x8.12" size="0x0.4" access="RO" descr="" />
	<field name="Previous_3_FEC_block_histogram_fec1" offset="0x8.16" size="0x0.4" access="RO" descr="" />
	<field name="Previous_2_FEC_block_histogram_fec1" offset="0x8.20" size="0x0.4" access="RO" descr="" />
	<field name="Previous_1_FEC_block_histogram_fec1" offset="0x8.24" size="0x0.4" access="RO" descr="" />
	<field name="Previous_0_FEC_block_histogram_fec1" offset="0x8.28" size="0x0.4" access="RO" descr="" />
	<field name="max_consec_cw_bad_cnt_fec3"      offset="0xc.4"    size="0x0.7" access="RO" descr="" />
	<field name="max_consec_cw_bad_cnt_fec2"      offset="0xc.11"   size="0x0.7" access="RO" descr="" />
	<field name="max_consec_cw_bad_cnt_fec1"      offset="0xc.18"   size="0x0.7" access="RO" descr="" />
	<field name="max_consec_cw_bad_cnt_fec0"      offset="0xc.25"   size="0x0.7" access="RO" descr="" />
</node>

<node name="plu_latched_counters_page_ext"        size="0x18.0" descr="" >
	<field name="max_plr_retry_cnt_cap"           offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="clear_on_read_admin"             offset="0x0.10"   size="0x0.2" access="RW" enum="fw_default=0x0,clear_on_read=0x1,no_clear_on_read=0x2" descr="" />
	<field name="clear_on_recovery_success_admin" offset="0x0.13"   size="0x0.2" access="RW" enum="fw_default=0x0,clear_on_success=0x1,no_clear_on_success=0x2" descr="" />
	<field name="clr"                             offset="0x0.31"   size="0x0.1" access="OP" descr="" />
	<field name="max_plr_retry_cnt_latch"         offset="0x4.16"   size="0x0.16" access="RO" descr="" />
</node>

<node name="pmaos_reg_ext"                        size="0x10.0" descr="" >
	<field name="oper_status"                     offset="0x0.0"    size="0x0.4" access="RO" enum="initializing=0x0,plugged_enabled=0x1,unplugged=0x2,module_plugged_with_error=0x3,unknown=0x5" descr="" />
	<field name="admin_status"                    offset="0x0.8"    size="0x0.4" access="RW" enum="enabled=0x1,disabled_by_configuration=0x2,enabled_once=0x3,disconnect_cable=0xe" descr="" />
	<field name="module"                          offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="slot_index"                      offset="0x0.24"   size="0x0.4" access="INDEX" descr="" />
	<field name="rst"                             offset="0x0.31"   size="0x0.1" access="OP" descr="" />
	<field name="e"                               offset="0x4.0"    size="0x0.2" access="RW" enum="Do_not_generate_event=0x0,Generate_Event=0x1,Generate_Single_Event=0x2" descr="" />
	<field name="error_type"                      offset="0x4.8"    size="0x0.5" access="RO" enum="Power_Budget_Exceeded=0x0,Long_Range_for_non_MLNX_cable_or_module=0x1,Bus_stuck=0x2,bad_or_unsupported_EEPROM=0x3,Enforce_part_number_list=0x4,unsupported_cable=0x5,High_Temperature=0x6,bad_cable=0x7,PMD_type_is_not_enabled=0x8,pcie_system_power_slot_Exceeded=0xc" descr="" />
	<field name="operational_notification"        offset="0x4.16"   size="0x0.4" access="RO" descr="" />
	<field name="ee"                              offset="0x4.30"   size="0x0.1" access="WO" descr="" />
	<field name="ase"                             offset="0x4.31"   size="0x0.1" access="WO" descr="" />
</node>

<node name="pmcr_reg_ext"                         size="0x2c.0" attr_required_tlvs="index:s" descr="" >
	<field name="error_code_response"             offset="0x0.8"    size="0x0.4" access="RO" enum="ConfigUndefined=0x0,ConfigSuccess=0x1,ConfigRejected=0x2,ConfigRejectedInvalidAppSel=0x3,ConfigRejectedInvalidDataPath=0x4,ConfigRejectedInvalidSI=0x5,ConfigRejectedLanesInUse=0x6,ConfigRejectedPartialDataPath=0x7,ConfigInProgress=0xc" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="cdr_override_cntl"               offset="0x4.0"    size="0x0.2" access="RW" descr="" />
	<field name="cdr_override_cap"                offset="0x4.2"    size="0x0.2" access="RO" descr="" />
	<field name="cdr_override_value"              offset="0x4.8"    size="0x0.4" access="RW" descr="" />
	<field name="tx_disable_override_cntl"        offset="0x4.16"   size="0x0.2" access="RW" descr="" />
	<field name="tx_disable_override_value"       offset="0x4.24"   size="0x0.2" access="RW" descr="" />
	<field name="rx_amp_override_cntl"            offset="0x8.0"    size="0x0.2" access="RW" descr="" />
	<field name="rx_amp_override_cap"             offset="0x8.2"    size="0x0.1" access="RO" descr="" />
	<field name="rx_amp_override_value"           offset="0x8.8"    size="0x0.4" access="RW" descr="" />
	<field name="rx_amp_override_value_cap"       offset="0x8.12"   size="0x0.4" access="RO" descr="" />
	<field name="rx_los_override_cntl"            offset="0x8.16"   size="0x0.2" access="RW" descr="" />
	<field name="rx_los_override_cap"             offset="0x8.18"   size="0x0.1" access="RO" descr="" />
	<field name="rx_los_override_admin"           offset="0x8.24"   size="0x0.2" access="RW" descr="" />
	<field name="rx_emp_override_cntl"            offset="0xc.0"    size="0x0.2" access="RW" descr="" />
	<field name="rx_emp_override_cap"             offset="0xc.2"    size="0x0.1" access="RO" descr="" />
	<field name="rx_emp_override_value"           offset="0xc.8"    size="0x0.4" access="RW" descr="" />
	<field name="rx_emp_override_value_cap"       offset="0xc.12"   size="0x0.4" access="RO" descr="" />
	<field name="rx_post_emp_override_cntl"       offset="0xc.16"   size="0x0.2" access="RW" descr="" />
	<field name="rx_post_emp_override_cap"        offset="0xc.18"   size="0x0.1" access="RO" descr="" />
	<field name="rx_post_emp_override_value"      offset="0xc.24"   size="0x0.4" access="RW" descr="" />
	<field name="rx_post_emp_override_value_cap"  offset="0xc.28"   size="0x0.4" access="RO" descr="" />
	<field name="tx_equ_override_cntl"            offset="0x10.0"   size="0x0.2" access="RW" descr="" />
	<field name="tx_equ_override_cap"             offset="0x10.2"   size="0x0.1" access="RO" descr="" />
	<field name="tx_equ_override_value"           offset="0x10.8"   size="0x0.4" access="RW" descr="" />
	<field name="tx_equ_override_value_cap"       offset="0x10.12"  size="0x0.4" access="RO" descr="" />
	<field name="tx_adaptive_override_value"      offset="0x10.17"  size="0x0.1" access="RW" descr="" />
	<field name="tx_adaptive_override_cntrl"      offset="0x10.24"  size="0x0.2" access="RW" descr="" />
	<field name="tx_adaptive_override_cap"        offset="0x10.26"  size="0x0.1" access="RO" descr="" />
	<field name="ap_sel_override_cntrl"           offset="0x18.0"   size="0x0.2" access="RW" descr="" />
	<field name="ap_sel_override_value"           offset="0x18.8"   size="0x0.4" access="RW" descr="" />
	<field name="dr_cap"                          offset="0x18.24"  size="0x0.2" access="RO" descr="" />
	<field name="dr_admin"                        offset="0x18.28"  size="0x0.2" access="RW" descr="" />
	<field name="media_type_override_cntl"        offset="0x1c.0"   size="0x0.2" access="RW" descr="" />
	<field name="media_type_override_cap"         offset="0x1c.2"   size="0x0.1" access="RO" descr="" />
	<field name="media_type_override_value"       offset="0x1c.8"   size="0x0.2" access="RW" descr="" />
	<field name="prec_host_tx_override_cntl"      offset="0x20.0"   size="0x0.2" access="RW" descr="" />
	<field name="prec_host_rx_override_cntl"      offset="0x20.2"   size="0x0.2" access="RW" descr="" />
	<field name="prec_host_cap"                   offset="0x20.7"   size="0x0.1" access="RO" descr="" />
	<field name="prec_host_tx_override_val"       offset="0x20.8"   size="0x0.1" access="RW" descr="" />
	<field name="prec_host_rx_override_val"       offset="0x20.9"   size="0x0.1" access="RW" descr="" />
	<field name="prec_line_tx_override_cntl"      offset="0x20.16"  size="0x0.2" access="RW" descr="" />
	<field name="prec_line_rx_override_cntl"      offset="0x20.18"  size="0x0.2" access="RW" descr="" />
	<field name="prec_line_cap"                   offset="0x20.23"  size="0x0.1" access="RO" descr="" />
	<field name="prec_line_tx_override_val"       offset="0x20.24"  size="0x0.1" access="RW" descr="" />
	<field name="prec_line_rx_override_val"       offset="0x20.25"  size="0x0.1" access="RW" descr="" />
</node>

<node name="pmdr_reg_ext"                         size="0x48.0" attr_required_tlvs="index:s" descr="" >
	<field name="lp_msb"                          offset="0x0.0"    size="0x0.2" access="INDEX" descr="" />
	<field name="plane_ind"                       offset="0x0.4"    size="0x0.4" access="INDEX" descr="" />
	<field name="width_valid"                     offset="0x0.10"   size="0x0.1" access="RO" descr="" />
	<field name="mcm_tile_valid"                  offset="0x0.12"   size="0x0.1" access="RO" descr="" />
	<field name="gb_valid"                        offset="0x0.13"   size="0x0.1" access="RO" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="version"                         offset="0x0.24"   size="0x0.4" access="RO" descr="" />
	<field name="status"                          offset="0x0.28"   size="0x0.4" access="RO" descr="" />
	<field name="pport_msb"                       offset="0x4.6"    size="0x0.2" access="RO" descr="" />
	<field name="cluster"                         offset="0x4.8"    size="0x0.7" access="RO" descr="" />
	<field name="module"                          offset="0x4.16"   size="0x0.8" access="RO" descr="" />
	<field name="pport"                           offset="0x4.24"   size="0x0.8" access="RO" descr="" />
	<field name="ib_port"                         offset="0x8.0"    size="0x0.8" access="RO" descr="" />
	<field name="module_lane_mask"                offset="0x8.8"    size="0x0.8" access="RO" descr="" />
	<field name="swid"                            offset="0x8.16"   size="0x0.8" access="RO" descr="" />
	<field name="split"                           offset="0x8.24"   size="0x0.3" access="RO" descr="" />
	<field name="gb_dp_num"                       offset="0x8.27"   size="0x0.5" access="RO" descr="" />
	<field name="lp_query_msb"                    offset="0xc.0"    size="0x0.2" access="RO" descr="" />
	<field name="lbp_query_msb"                   offset="0xc.2"    size="0x0.2" access="RO" descr="" />
	<field name="tile_pport_msb"                  offset="0xc.4"    size="0x0.2" access="RO" descr="" />
	<field name="port_width"                      offset="0xc.6"    size="0x0.4" access="RO" descr="" />
	<field name="local_port_query"                offset="0xc.16"   size="0x0.8" access="RO" descr="" />
	<field name="label_port_query"                offset="0xc.24"   size="0x0.8" access="RO" descr="" />
	<field name="gearbox_die_num"                 offset="0x10.0"   size="0x0.7" access="RO" descr="" />
	<field name="tile_pport"                      offset="0x10.8"   size="0x0.5" access="RO" descr="" />
	<field name="pll_cnt_rx"                      offset="0x10.13"  size="0x0.3" access="RO" descr="" />
	<field name="mcm_tile_num"                    offset="0x10.16"  size="0x0.8" access="RO" descr="" />
	<field name="tile_cluster"                    offset="0x10.24"  size="0x0.4" access="RO" descr="" />
	<field name="slot_index"                      offset="0x10.28"  size="0x0.4" access="RO" descr="" />
	<field name="lane0_physical_rx"               offset="0x14.0"   size="0x0.3" access="RO" descr="" />
	<field name="lane1_physical_rx"               offset="0x14.3"   size="0x0.3" access="RO" descr="" />
	<field name="lane2_physical_rx"               offset="0x14.6"   size="0x0.3" access="RO" descr="" />
	<field name="lane3_physical_rx"               offset="0x14.9"   size="0x0.3" access="RO" descr="" />
	<field name="lane4_physical_rx"               offset="0x14.12"  size="0x0.3" access="RO" descr="" />
	<field name="lane5_physical_rx"               offset="0x14.15"  size="0x0.3" access="RO" descr="" />
	<field name="lane6_physical_rx"               offset="0x14.18"  size="0x0.3" access="RO" descr="" />
	<field name="lane7_physical_rx"               offset="0x14.21"  size="0x0.3" access="RO" descr="" />
	<field name="pll_cnt_tx"                      offset="0x14.24"  size="0x0.3" access="RO" descr="" />
	<field name="vl_num"                          offset="0x14.27"  size="0x0.5" access="RO" descr="" />
	<field name="lane0_physical_tx"               offset="0x18.0"   size="0x0.3" access="RO" descr="" />
	<field name="lane1_physical_tx"               offset="0x18.3"   size="0x0.3" access="RO" descr="" />
	<field name="lane2_physical_tx"               offset="0x18.6"   size="0x0.3" access="RO" descr="" />
	<field name="lane3_physical_tx"               offset="0x18.9"   size="0x0.3" access="RO" descr="" />
	<field name="lane4_physical_tx"               offset="0x18.12"  size="0x0.3" access="RO" descr="" />
	<field name="lane5_physical_tx"               offset="0x18.15"  size="0x0.3" access="RO" descr="" />
	<field name="lane6_physical_tx"               offset="0x18.18"  size="0x0.3" access="RO" descr="" />
	<field name="lane7_physical_tx"               offset="0x18.21"  size="0x0.3" access="RO" descr="" />
	<field name="pll_index"                       offset="0x18.24"  size="0x0.8" access="RO" descr="" />
	<field name="VL0_lane_map"                    offset="0x1c.0"   size="0x0.4" access="RO" descr="" />
	<field name="VL1_lane_map"                    offset="0x1c.4"   size="0x0.4" access="RO" descr="" />
	<field name="VL2_lane_map"                    offset="0x1c.8"   size="0x0.4" access="RO" descr="" />
	<field name="VL3_lane_map"                    offset="0x1c.12"  size="0x0.4" access="RO" descr="" />
	<field name="VL4_lane_map"                    offset="0x1c.16"  size="0x0.4" access="RO" descr="" />
	<field name="VL5_lane_map"                    offset="0x1c.20"  size="0x0.4" access="RO" descr="" />
	<field name="VL6_lane_map"                    offset="0x1c.24"  size="0x0.4" access="RO" descr="" />
	<field name="VL7_lane_map"                    offset="0x1c.28"  size="0x0.4" access="RO" descr="" />
	<field name="VL8_lane_map"                    offset="0x20.0"   size="0x0.4" access="RO" descr="" />
	<field name="VL9_lane_map"                    offset="0x20.4"   size="0x0.4" access="RO" descr="" />
	<field name="VL10_lane_map"                   offset="0x20.8"   size="0x0.4" access="RO" descr="" />
	<field name="VL11_lane_map"                   offset="0x20.12"  size="0x0.4" access="RO" descr="" />
	<field name="VL12_lane_map"                   offset="0x20.16"  size="0x0.4" access="RO" descr="" />
	<field name="VL13_lane_map"                   offset="0x20.20"  size="0x0.4" access="RO" descr="" />
	<field name="VL14_lane_map"                   offset="0x20.24"  size="0x0.4" access="RO" descr="" />
	<field name="VL15_lane_map"                   offset="0x20.28"  size="0x0.4" access="RO" descr="" />
	<field name="VL16_lane_map"                   offset="0x24.0"   size="0x0.4" access="RO" descr="" />
	<field name="VL17_lane_map"                   offset="0x24.4"   size="0x0.4" access="RO" descr="" />
	<field name="VL18_lane_map"                   offset="0x24.8"   size="0x0.4" access="RO" descr="" />
	<field name="VL19_lane_map"                   offset="0x24.12"  size="0x0.4" access="RO" descr="" />
	<field name="VL20_lane_map"                   offset="0x24.16"  size="0x0.4" access="RO" descr="" />
	<field name="VL21_lane_map"                   offset="0x24.20"  size="0x0.4" access="RO" descr="" />
	<field name="VL22_lane_map"                   offset="0x24.24"  size="0x0.4" access="RO" descr="" />
	<field name="VL23_lane_map"                   offset="0x24.28"  size="0x0.4" access="RO" descr="" />
	<field name="VL24_lane_map"                   offset="0x28.0"   size="0x0.4" access="RO" descr="" />
	<field name="VL25_lane_map"                   offset="0x28.4"   size="0x0.4" access="RO" descr="" />
	<field name="VL26_lane_map"                   offset="0x28.8"   size="0x0.4" access="RO" descr="" />
	<field name="VL27_lane_map"                   offset="0x28.12"  size="0x0.4" access="RO" descr="" />
	<field name="VL28_lane_map"                   offset="0x28.16"  size="0x0.4" access="RO" descr="" />
	<field name="VL29_lane_map"                   offset="0x28.20"  size="0x0.4" access="RO" descr="" />
	<field name="VL30_lane_map"                   offset="0x28.24"  size="0x0.4" access="RO" descr="" />
	<field name="VL31_lane_map"                   offset="0x28.28"  size="0x0.4" access="RO" descr="" />
	<field name="fiber_connector_index"           offset="0x3c.16"  size="0x0.8" access="RO" descr="" />
	<field name="sub_module"                      offset="0x3c.28"  size="0x0.4" access="RO" descr="" />
	<field name="oe_lane7_to_els_logical_laser"   offset="0x40.0"   size="0x0.4" access="RO" descr="" />
	<field name="oe_lane6_to_els_logical_laser"   offset="0x40.4"   size="0x0.4" access="RO" descr="" />
	<field name="oe_lane5_to_els_logical_laser"   offset="0x40.8"   size="0x0.4" access="RO" descr="" />
	<field name="oe_lane4_to_els_logical_laser"   offset="0x40.12"  size="0x0.4" access="RO" descr="" />
	<field name="oe_lane3_to_els_logical_laser"   offset="0x40.16"  size="0x0.4" access="RO" descr="" />
	<field name="oe_lane2_to_els_logical_laser"   offset="0x40.20"  size="0x0.4" access="RO" descr="" />
	<field name="oe_lane1_to_els_logical_laser"   offset="0x40.24"  size="0x0.4" access="RO" descr="" />
	<field name="oe_lane0_to_els_logical_laser"   offset="0x40.28"  size="0x0.4" access="RO" descr="" />
	<field name="els_module_index"                offset="0x44.0"   size="0x0.8" access="RO" descr="" />
	<field name="cpo_module_indication"           offset="0x44.9"   size="0x0.1" access="RO" enum="no_vmod_indication=0x0,vmod_indication=0x1" descr="" />
	<field name="els_index"                       offset="0x44.10"  size="0x0.6" access="RO" descr="" />
	<field name="active_module_lane_mask"         offset="0x44.16"  size="0x0.8" access="RO" descr="" />
	<field name="oe_mcu_index"                    offset="0x44.24"  size="0x0.7" access="RO" descr="" />
	<field name="cpo_indication"                  offset="0x44.31"  size="0x0.1" access="RO" descr="" />
</node>

<node name="pmlp_reg_ext"                         size="0x40.0" attr_required_tlvs="index:s" descr="" >
	<field name="width"                           offset="0x0.0"    size="0x0.8" access="RW" enum="unmap_local_port=0x0,x1=0x1,x2=0x2,x4=0x4,x8=0x8" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="m_lane_m"                        offset="0x0.28"   size="0x0.1" access="OP" descr="" />
	<field name="rxtx"                            offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="lane_module_mapping"             offset="0x4.0"    size="0x20.0" subnode="lane_2_module_mapping_ext" access="RW" high_bound="7" low_bound="0" descr="" />
</node>

<node name="pmlr_reg_ext"                         size="0x28.0" attr_required_tlvs="index:s" descr="" >
	<field name="status"                          offset="0x0.0"    size="0x0.4" access="RO" descr="" />
	<field name="lane_mask"                       offset="0x0.4"    size="0x0.8" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="slot_index"                      offset="0x0.24"   size="0x0.4" access="INDEX" descr="" />
	<field name="host_media"                      offset="0x0.30"   size="0x0.1" access="INDEX" descr="" />
	<field name="lb_cap"                          offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="lb_en"                           offset="0x4.16"   size="0x0.8" access="RW" descr="" />
</node>

<node name="pmmp_cmis_protocol_override_layout_ext" size="0xc.0" descr="" >
	<field name="host_electrical_compliance"      offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="cable_breakout"                  offset="0x0.8"    size="0x0.13" access="RW" descr="" />
	<field name="mod_pwrup_maxduration"           offset="0x0.28"   size="0x0.4" access="RW" descr="" />
	<field name="media_compliance"                offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="module_media_type"               offset="0x4.8"    size="0x0.8" access="RW" descr="" />
	<field name="dp_tx_off_maxduration"           offset="0x4.16"   size="0x0.4" access="RW" descr="" />
	<field name="dp_tx_on_maxduration"            offset="0x4.20"   size="0x0.4" access="RW" descr="" />
	<field name="dp_init_maxduration"             offset="0x4.28"   size="0x0.4" access="RW" descr="" />
	<field name="cmis_override_mask"              offset="0x8.0"    size="0x0.16" access="RW" descr="" />
</node>

<node name="pmmp_qsfp_protocol_override_layout_ext" size="0xc.0" descr="" >
	<field name="ethernet_compliance_code"        offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="cable_breakout"                  offset="0x0.8"    size="0x0.8" access="RW" descr="" />
	<field name="giga_ethernet_compliance_code"   offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="ext_ethernet_compliance_code"    offset="0x4.8"    size="0x0.8" access="RW" descr="" />
</node>

<node name="pmmp_reg_ext"                         size="0x40.0" descr="" >
	<field name="sticky"                          offset="0x0.0"    size="0x0.1" access="RW" descr="" />
	<field name="apply_im"                        offset="0x0.1"    size="0x0.1" access="WO" descr="" />
	<field name="els_trigger_mode"                offset="0x0.2"    size="0x0.2" access="WO" descr="" />
	<field name="module"                          offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="slot_index"                      offset="0x0.24"   size="0x0.4" access="INDEX" descr="" />
	<field name="override_target"                 offset="0x0.29"   size="0x0.1" access="OP" descr="" />
	<field name="eeprom_override"                 offset="0x4.0"    size="0x0.16" access="RW" enum="Override_cable_protocols_and_technology_for_QSFP=0x1,Override_cable_protocols_and_technology_for_SFP=0x2,Ignore_Power_Class=0x4,Override_Cable_Length=0x8,Override_Attenuation=0x10,Set_Module_to_Low_Power=0x100,Override_cable_protocols_and_technology_for_CMIS=0x200,Override_auto_return_to_high_power=0x8000" descr="" />
	<field name="eeprom_override_mask"            offset="0x4.16"   size="0x0.16" access="WO" descr="" />
	<field name="qsfp_cable_protocol_technology"  offset="0x8.0"    size="0xc.0" subnode="pmmp_reg_qsfp_cable_protocol_technology_auto_ext" access="RW" union_selector="$(parent).eeprom_override" descr="" />
	<field name="sfp_cable_protocol_technology"   offset="0x14.0"   size="0xc.0" subnode="pmmp_reg_sfp_cable_protocol_technology_auto_ext" access="RW" union_selector="$(parent).eeprom_override" descr="" />
	<field name="cable_length"                    offset="0x20.0"   size="0x0.8" access="RW" descr="" />
	<field name="auto_return_to_high_power"       offset="0x20.22"  size="0x0.2" access="RW" enum="fw_default=0x0,enable_auto_return_to_high_power=0x1,disable_auto_return_to_high_power=0x2" descr="" />
	<field name="sub_module"                      offset="0x20.24"  size="0x0.4" access="INDEX" descr="" />
	<field name="set_laser_operation"             offset="0x20.29"  size="0x0.3" access="WO" descr="" />
	<field name="attenuation_5g"                  offset="0x24.0"   size="0x0.8" access="RW" descr="" />
	<field name="attenuation_7g"                  offset="0x24.8"   size="0x0.8" access="RW" descr="" />
	<field name="attenuation_12g"                 offset="0x24.16"  size="0x0.8" access="RW" descr="" />
	<field name="attenuation_25g"                 offset="0x24.24"  size="0x0.8" access="RW" descr="" />
	<field name="attenuation_53g"                 offset="0x28.8"   size="0x0.8" access="RW" descr="" />
	<field name="lane_enable"                     offset="0x28.16"  size="0x0.8" access="RW" descr="" />
	<field name="output_fiber_checked_flag"       offset="0x28.24"  size="0x0.8" access="RW" descr="" />
	<field name="power_setpoint_lane"             offset="0x30.16"  size="0x10.0" access="RW" high_bound="7" low_bound="0" descr="" />
</node>

<node name="pmmp_reg_qsfp_cable_protocol_technology_auto_ext" size="0xc.0" attr_is_union="1" descr="" >
	<field name="pmmp_cmis_protocol_override_layout_ext" offset="0x0.0" size="0xc.0" subnode="pmmp_cmis_protocol_override_layout_ext" access="RW" selected_by="Override_cable_protocols_and_technology_for_CMIS" descr="" />
	<field name="pmmp_qsfp_protocol_override_layout_ext" offset="0x0.0" size="0xc.0" subnode="pmmp_qsfp_protocol_override_layout_ext" access="RW" selected_by="Override_cable_protocols_and_technology_for_QSFP" descr="" />
</node>

<node name="pmmp_reg_sfp_cable_protocol_technology_auto_ext" size="0xc.0" attr_is_union="1" descr="" >
	<field name="pmmp_sfp_protocol_bytes_override_ext" offset="0x0.0" size="0xc.0" subnode="pmmp_sfp_protocol_bytes_override_ext" access="RW" selected_by="Override_cable_protocols_and_technology_for_SFP" descr="" />
</node>

<node name="pmmp_sfp_protocol_bytes_override_ext" size="0xc.0" descr="" >
	<field name="tengig_ethernet_compliance_code" offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="cable_technology"                offset="0x0.8"    size="0x0.8" access="RW" descr="" />
	<field name="bit_rate"                        offset="0x0.16"   size="0x0.8" access="RW" descr="" />
	<field name="ethernet_compliance_code"        offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="ext_ethernet_compliance_code"    offset="0x4.8"    size="0x0.8" access="RW" descr="" />
</node>

<node name="pmpc_reg_ext"                         size="0x20.0" descr="" >
	<field name="module_state_updated"            offset="0x0.0"    size="0x20.0" access="RW" high_bound="7" low_bound="0" descr="" />
</node>

<node name="pmpd_reg_ext"                         size="0x30.0" descr="" >
	<field name="status"                          offset="0x0.0"    size="0x0.4" access="RO" descr="" />
	<field name="cl"                              offset="0x0.4"    size="0x0.1" access="OP" descr="" />
	<field name="lane"                            offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="host_media"                      offset="0x0.12"   size="0x0.1" access="INDEX" descr="" />
	<field name="module"                          offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="slot_index"                      offset="0x0.24"   size="0x0.4" access="INDEX" descr="" />
	<field name="errors_cap"                      offset="0x0.29"   size="0x0.1" access="RO" descr="" />
	<field name="ber_cap"                         offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="snr_cap"                         offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="prbs_bits_high"                  offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="prbs_bits_low"                   offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="prbs_errors_high"                offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="prbs_errors_low"                 offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="sub_module"                      offset="0x14.0"   size="0x0.4" access="INDEX" enum="lanes_0_7=0x0,lanes_8_15=0x1,lanes_16_23=0x2,lanes_24_31=0x3" descr="" />
	<field name="measured_snr"                    offset="0x14.16"  size="0x0.16" access="RO" descr="" />
	<field name="ber_coef"                        offset="0x18.0"   size="0x0.4" access="RO" descr="" />
	<field name="ber_magnitude"                   offset="0x18.8"   size="0x0.8" access="RO" descr="" />
</node>

<node name="pmpe_reg_ext"                         size="0x28.0" descr="" >
	<field name="module_status"                   offset="0x0.0"    size="0x0.4" access="RO" enum="plugged_enabled=0x1,unplugged=0x2,module_plugged_error=0x3,unknown=0x5" descr="" />
	<field name="module"                          offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="slot_index"                      offset="0x0.24"   size="0x0.4" access="INDEX" descr="" />
	<field name="error_type"                      offset="0x4.8"    size="0x0.5" access="RO" enum="Power_Budget_Exceeded=0x0,Long_Range_for_non_MLNX_cable_or_module=0x1,Bus_stuck=0x2,bad_or_unsupported_EEPROM=0x3,Enforce_part_number_list=0x4,unsupported_cable=0x5,High_Temperature=0x6,bad_cable=0x7,PMD_type_is_not_enabled=0x8,pcie_system_power_slot_Exceeded=0xc" descr="" />
</node>

<node name="pmpr_reg_ext"                         size="0x10.0" descr="" >
	<field name="module"                          offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="slot_index"                      offset="0x0.24"   size="0x0.4" access="INDEX" descr="" />
	<field name="attenuation_5g"                  offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="attenuation_7g"                  offset="0x8.0"    size="0x0.8" access="RW" descr="" />
	<field name="attenuation_53g"                 offset="0x8.16"   size="0x0.8" access="RW" descr="" />
	<field name="attenuation_12g"                 offset="0xc.0"    size="0x0.8" access="RW" descr="" />
	<field name="attenuation_25g"                 offset="0xc.16"   size="0x0.8" access="RW" descr="" />
</node>

<node name="pmpt_reg_ext"                         size="0x1c.0" descr="" >
	<field name="status"                          offset="0x0.0"    size="0x0.4" access="RO" descr="" />
	<field name="lane_mask"                       offset="0x0.4"    size="0x0.8" access="INDEX" descr="" />
	<field name="host_media"                      offset="0x0.12"   size="0x0.1" access="INDEX" descr="" />
	<field name="invt_cap"                        offset="0x0.13"   size="0x0.1" access="RO" descr="" />
	<field name="swap_cap"                        offset="0x0.14"   size="0x0.1" access="RO" descr="" />
	<field name="module"                          offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="slot_index"                      offset="0x0.24"   size="0x0.4" access="INDEX" descr="" />
	<field name="le"                              offset="0x0.29"   size="0x0.1" access="OP" descr="" />
	<field name="ls"                              offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="e"                               offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="prbs_modes_cap"                  offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="modulation"                      offset="0x8.0"    size="0x0.4" access="INDEX" descr="" />
	<field name="ch_ge"                           offset="0x8.4"    size="0x0.2" access="INDEX" descr="" />
	<field name="invt_admin"                      offset="0x8.8"    size="0x0.1" access="RW" descr="" />
	<field name="swap_admin"                      offset="0x8.9"    size="0x0.1" access="RW" descr="" />
	<field name="sub_module"                      offset="0x8.11"   size="0x0.4" access="INDEX" enum="lanes_0_7=0x0,lanes_8_15=0x1,lanes_16_23=0x2,lanes_24_31=0x3" descr="" />
	<field name="prbs_mode_admin"                 offset="0x8.24"   size="0x0.8" access="RW" descr="" />
	<field name="lane_rate_cap"                   offset="0xc.16"   size="0x0.16" access="RO" descr="" />
	<field name="lane_rate_admin"                 offset="0x10.16"  size="0x0.16" access="RW" descr="" />
</node>

<node name="pmtm_reg_ext"                         size="0x10.0" descr="" >
	<field name="module"                          offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="slot_index"                      offset="0x0.24"   size="0x0.4" access="INDEX" descr="" />
	<field name="module_type"                     offset="0x4.0"    size="0x0.5" access="RW" enum="Backplane_with_4_lanes=0x0,QSFP=0x1,SFP=0x2,No_Cage=0x3,Backplane_with_single_lane=0x4,Backplane_with_two_lanes=0x8,Chip2Chip4x=0xa,Chip2Chip2x=0xb,Chip2Chip1x=0xc,QSFP_DD=0xe,OSFP=0xf,SFP_DD=0x10,DSFP=0x11,Chip2Chip8x=0x12,Twisted_Pair=0x13,Backplane_with_8_lanes=0x14,Loopback=0x15,OE_16x=0x16,OSFP_ELS=0x17,QSFP_2x=0x18,CPO_32x=0x19,ELS_16=0x1a,CPO_64x=0x1b,QSFP_1x=0x1c,NPO_16x=0x1d,OSFP_4x=0x1e" descr="" />
	<field name="module_width"                    offset="0x4.8"    size="0x0.5" access="RW" descr="" />
</node>

<node name="pmtu_reg_ext"                         size="0x10.0" attr_required_tlvs="index:s" descr="" >
	<field name="itre"                            offset="0x0.0"    size="0x0.1" access="RW" descr="" />
	<field name="i_e"                             offset="0x0.4"    size="0x0.2" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="protocol"                        offset="0x0.28"   size="0x0.4" access="INDEX" descr="" />
	<field name="max_mtu"                         offset="0x4.16"   size="0x0.16" access="RO" descr="" />
	<field name="admin_mtu"                       offset="0x8.16"   size="0x0.16" access="RW" descr="" />
	<field name="oper_mtu"                        offset="0xc.16"   size="0x0.16" access="RO" descr="" />
</node>

<node name="ppad_reg_ext"                         size="0x10.0" descr="" >
	<field name="mac_47_32"                       offset="0x0.0"    size="0x0.16" access="RW" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.24"   size="0x0.2" access="INDEX" descr="" />
	<field name="single_base_mac"                 offset="0x0.28"   size="0x0.1" access="OP" descr="" />
	<field name="mac_31_0"                        offset="0x4.0"    size="0x4.0" access="RW" descr="" />
</node>

<node name="ppaos_reg_ext"                        size="0x10.0" attr_required_tlvs="index:s" descr="" >
	<field name="phy_test_mode_status"            offset="0x0.0"    size="0x0.4" access="RO" enum="regular_operation=0x0,phy_test_mode=0x1" descr="" />
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" descr="" />
	<field name="phy_test_mode_admin"             offset="0x0.8"    size="0x0.4" access="RW" enum="regular_operation=0x0,phy_test_mode=0x1" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="swid"                            offset="0x0.24"   size="0x0.8" access="INDEX" descr="" />
	<field name="phy_status"                      offset="0x4.0"    size="0x0.4" access="RO" descr="" />
	<field name="phy_status_admin"                offset="0x4.8"    size="0x0.4" access="RW" descr="" />
	<field name="dc_cpl_port"                     offset="0x4.28"   size="0x0.1" access="RO" descr="" />
	<field name="dc_cpl_allow"                    offset="0x4.29"   size="0x0.1" access="WO" descr="" />
</node>

<node name="ppbmc_reg_ext"                        size="0x10.0" attr_required_tlvs="index:s" descr="" >
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" descr="" />
	<field name="monitor_type"                    offset="0x0.8"    size="0x0.4" access="RO" enum="Post_FEC_or_No_FEC_BER_monitoring=0x1,Pre_FEC_BER_monitoring=0x2,Symbol_BER_monitoring=0x4" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="monitor_e_ctrl_ind"              offset="0x0.24"   size="0x0.4" access="INDEX" descr="" />
	<field name="clr_cap"                         offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="clr"                             offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="monitor_state"                   offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="monitor_e_ctrl_ind_cap"          offset="0x4.10"   size="0x0.1" access="RO" descr="" />
	<field name="monitor_type_ext"                offset="0x4.12"   size="0x0.4" access="RO" descr="" />
	<field name="monitor_cntl"                    offset="0x4.16"   size="0x0.8" access="RW" enum="Raw_BER_monitor=0x1,Effective_FEC_monitor=0x2,Symbol_FEC_monitor=0x4" descr="" />
	<field name="event_ctrl"                      offset="0x4.24"   size="0x0.4" access="RW" descr="" />
	<field name="multiple_monitor_cap"            offset="0x4.28"   size="0x0.1" access="RO" descr="" />
	<field name="ievent"                          offset="0x4.29"   size="0x0.1" access="OP" descr="" />
	<field name="e"                               offset="0x4.30"   size="0x0.2" access="RW" descr="" />
	<field name="monitor_type_cap"                offset="0x8.16"   size="0x0.8" access="RO" descr="" />
</node>

<node name="ppbme_reg_ext"                        size="0x10.0" attr_required_tlvs="index:s" descr="" >
	<field name="monitor_type"                    offset="0x0.8"    size="0x0.4" access="RO" enum="Post_FEC_or_No_FEC_BER_monitoring=0x0,Pre_FEC_BER_monitoring=0x1,Symbol_BER_monitoring=0x2" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="monitor_state"                   offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="ievent"                          offset="0x4.29"   size="0x0.1" access="OP" descr="" />
</node>

<node name="ppbmp_monitor_parameters_ext"         size="0x8.0" descr="" >
	<field name="warning_th_exp"                  offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="warning_th_mantissa"             offset="0x0.8"    size="0x0.4" access="RW" descr="" />
	<field name="alarm_th_exp"                    offset="0x0.16"   size="0x0.8" access="RW" descr="" />
	<field name="alarm_th_mantissa"               offset="0x0.24"   size="0x0.4" access="RW" descr="" />
	<field name="normal_th_exp"                   offset="0x4.16"   size="0x0.8" access="RW" descr="" />
	<field name="normal_th_mantissa"              offset="0x4.24"   size="0x0.4" access="RW" descr="" />
</node>

<node name="ppbmp_monitor_params_cap_ext"         size="0x4.0" descr="" >
</node>

<node name="ppbmp_reg_ext"                        size="0x30.0" attr_required_tlvs="index:s" descr="" >
	<field name="monitor_group"                   offset="0x0.0"    size="0x0.4" access="INDEX" enum="Raw_BER_RS=0x0,Raw_BER_FC=0x1,Effective_BER=0x2,Pre_FEC_BER=0x4,Symbol_BER=0x5" descr="" />
	<field name="grp_prf_set"                     offset="0x0.11"   size="0x0.1" access="WO" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="grp_prf"                         offset="0x0.24"   size="0x0.3" access="RW" descr="" />
	<field name="grp_prf_cap"                     offset="0x0.27"   size="0x0.1" access="RO" descr="" />
	<field name="admin_oper_sel"                  offset="0x0.28"   size="0x0.1" access="INDEX" descr="" />
	<field name="monitor_parameters_w_ignore"     offset="0x0.29"   size="0x0.1" access="WO" descr="" />
	<field name="time_window_w_en"                offset="0x0.30"   size="0x0.1" access="WO" descr="" />
	<field name="clr"                             offset="0x0.31"   size="0x0.1" access="RW" enum="override_thresholds=0x0,set_fw_default_thresholds=0x1" descr="" />
	<field name="monitor_parameters"              offset="0x4.0"    size="0x8.0" subnode="ppbmp_reg_monitor_parameters_auto_ext" access="RW" condition="$(parent).monitor_group" descr="" />
	<field name="time_window"                     offset="0xc.0"    size="0x0.24" access="RW" descr="" />
	<field name="time_window_set_cap"             offset="0xc.31"   size="0x0.1" access="RO" descr="" />
	<field name="sampling_rate"                   offset="0x10.0"   size="0x0.8" access="RO" descr="" />
	<field name="monitor_parameters_cap"          offset="0x14.0"   size="0x4.0" subnode="ppbmp_monitor_params_cap_ext" access="RO" descr="" />
</node>

<node name="ppbmp_reg_monitor_parameters_auto_ext" size="0x8.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="ppbmp_monitor_parameters_ext"    offset="0x0.0"    size="0x8.0" subnode="ppbmp_monitor_parameters_ext" access="RW" condition="($(parent).monitor_group == Raw_BER_RS | $(parent).monitor_group == Raw_BER_FC | $(parent).monitor_group == Effective_BER | $(parent).monitor_group == Pre_FEC_BER | $(parent).monitor_group == Symbol_BER)" descr="" />
</node>

<node name="ppcl_cause_configurations_ext"        size="0x4.0" descr="" >
	<field name="clr_on_read_admin"               offset="0x0.0"    size="0x0.2" access="RW" enum="fw_default=0x0,clear=0x1,do_not_clear=0x2" descr="" />
	<field name="clr_on_link_rst_admin"           offset="0x0.3"    size="0x0.2" access="RW" enum="fw_default=0x0,clear=0x1,do_not_clear=0x2" descr="" />
	<field name="clr_on_read_oper"                offset="0x0.7"    size="0x0.1" access="RO" descr="" />
	<field name="clr_on_link_rst_oper"            offset="0x0.10"   size="0x0.1" access="RO" descr="" />
</node>

<node name="ppcl_cause_list_for_nvlink_phy_gen6_ext" size="0x14.0" descr="" >
	<field name="nvlink_phy6_cause_list1"         offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="nvlink_phy6_cause_list2"         offset="0x4.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="ppcl_cause_list_for_nvlink_phy_gen7_ext" size="0x14.0" descr="" >
	<field name="nvlink_phy7_cause_list1"         offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="nvlink_phy7_cause_list2"         offset="0x4.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="ppcl_reg_ext"                         size="0x1c.0" descr="" >
	<field name="generation"                      offset="0x0.0"    size="0x0.4" access="RO" enum="nvlink_phy_gen6=0x0,nvlink_phy_gen7=0x1" descr="" />
	<field name="port_type"                       offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="page_select"                     offset="0x4.0"    size="0x0.6" access="INDEX" enum="cause_list=0x0,cause_configuration=0x1" descr="" />
	<field name="link_down_snapshot_sel"          offset="0x4.30"   size="0x0.1" access="INDEX" descr="" />
	<field name="page_data"                       offset="0x8.0"    size="0x14.0" subnode="ppcl_reg_page_data_auto_ext" access="RW" condition="$(parent).page_select AND $(parent).generation" descr="" />
</node>

<node name="ppcl_reg_page_data_auto_ext"          size="0x14.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="ppcl_cause_configurations_ext"   offset="0x0.0"    size="0x4.0" subnode="ppcl_cause_configurations_ext" access="RW" condition="$(parent).page_select == cause_configuration" descr="" />
	<field name="ppcl_cause_list_for_nvlink_phy_gen6_ext" offset="0x0.0" size="0x14.0" subnode="ppcl_cause_list_for_nvlink_phy_gen6_ext" access="RW" condition="$(parent).page_select == cause_list AND $(parent).generation == nvlink_phy_gen6" descr="" />
	<field name="ppcl_cause_list_for_nvlink_phy_gen7_ext" offset="0x0.0" size="0x14.0" subnode="ppcl_cause_list_for_nvlink_phy_gen7_ext" access="RW" condition="$(parent).page_select == cause_list AND $(parent).generation == nvlink_phy_gen7" descr="" />
</node>

<node name="ppcnt_infiniband_general_counter_ext" size="0xf8.0" descr="" >
	<field name="rq_general_error_high"           offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="rq_general_error_low"            offset="0x14.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="ppcnt_infiniband_packets_counter_ext" size="0xf8.0" descr="" >
	<field name="time_since_last_clear_high"      offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="time_since_last_clear_low"       offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="port_unicast_xmit_pkts_high"     offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="port_unicast_xmit_pkts_low"      offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="port_unicast_rcv_pkts_high"      offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_unicast_rcv_pkts_low"       offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="sync_header_error_counter_high"  offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="sync_header_error_counter_low"   offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_local_physical_errors_high" offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_local_physical_errors_low"  offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_malformed_packet_errors_high" offset="0x28.0" size="0x4.0" access="RO" descr="" />
	<field name="port_malformed_packet_errors_low" offset="0x2c.0"  size="0x4.0" access="RO" descr="" />
	<field name="port_buffer_overrun_errors_high" offset="0x30.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_buffer_overrun_errors_low"  offset="0x34.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_dlid_mapping_errors_high"   offset="0x38.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_dlid_mapping_errors_low"    offset="0x3c.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_vl_mapping_errors_high"     offset="0x40.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_vl_mapping_errors_low"      offset="0x44.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_looping_errors_high"        offset="0x48.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_looping_errors_low"         offset="0x4c.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_inactive_discards_high"     offset="0x50.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_inactive_discards_low"      offset="0x54.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_neighbor_mtu_discards_high" offset="0x58.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_neighbor_mtu_discards_low"  offset="0x5c.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_llu_rx_icrc_error_high"     offset="0x60.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_llu_rx_icrc_error_low"      offset="0x64.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_tx_parity_error_high"       offset="0x68.0"   size="0x4.0" access="RO" descr="" />
	<field name="port_tx_parity_error_low"        offset="0x6c.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="ppcnt_nvlink_reduction_mlid_ext"      size="0xf8.0" descr="" >
	<field name="mlid_0"                          offset="0x0.0"    size="0x0.16" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_0_high" offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_0_low"  offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_0_high" offset="0xc.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_0_low" offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="dropped_pkt_0"                   offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="generated_mc_read_resp_pkt_0"    offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="mlid_1"                          offset="0x1c.0"   size="0x0.16" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_1_high" offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_1_low"  offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_1_high" offset="0x28.0"  size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_1_low" offset="0x2c.0"   size="0x4.0" access="RO" descr="" />
	<field name="dropped_pkt_1"                   offset="0x30.0"   size="0x4.0" access="RO" descr="" />
	<field name="generated_mc_read_resp_pkt_1"    offset="0x34.0"   size="0x4.0" access="RO" descr="" />
	<field name="mlid_2"                          offset="0x38.0"   size="0x0.16" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_2_high" offset="0x3c.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_2_low"  offset="0x40.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_2_high" offset="0x44.0"  size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_2_low" offset="0x48.0"   size="0x4.0" access="RO" descr="" />
	<field name="dropped_pkt_2"                   offset="0x4c.0"   size="0x4.0" access="RO" descr="" />
	<field name="generated_mc_read_resp_pkt_2"    offset="0x50.0"   size="0x4.0" access="RO" descr="" />
	<field name="mlid_3"                          offset="0x54.0"   size="0x0.16" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_3_high" offset="0x58.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_3_low"  offset="0x5c.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_3_high" offset="0x60.0"  size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_3_low" offset="0x64.0"   size="0x4.0" access="RO" descr="" />
	<field name="dropped_pkt_3"                   offset="0x68.0"   size="0x4.0" access="RO" descr="" />
	<field name="generated_mc_read_resp_pkt_3"    offset="0x6c.0"   size="0x4.0" access="RO" descr="" />
	<field name="mlid_4"                          offset="0x70.0"   size="0x0.16" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_4_high" offset="0x74.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_4_low"  offset="0x78.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_4_high" offset="0x7c.0"  size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_4_low" offset="0x80.0"   size="0x4.0" access="RO" descr="" />
	<field name="dropped_pkt_4"                   offset="0x84.0"   size="0x4.0" access="RO" descr="" />
	<field name="generated_mc_read_resp_pkt_4"    offset="0x88.0"   size="0x4.0" access="RO" descr="" />
	<field name="mlid_5"                          offset="0x8c.0"   size="0x0.16" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_5_high" offset="0x90.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_5_low"  offset="0x94.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_5_high" offset="0x98.0"  size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_5_low" offset="0x9c.0"   size="0x4.0" access="RO" descr="" />
	<field name="dropped_pkt_5"                   offset="0xa0.0"   size="0x4.0" access="RO" descr="" />
	<field name="generated_mc_read_resp_pkt_5"    offset="0xa4.0"   size="0x4.0" access="RO" descr="" />
	<field name="mlid_6"                          offset="0xa8.0"   size="0x0.16" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_6_high" offset="0xac.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_6_low"  offset="0xb0.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_6_high" offset="0xb4.0"  size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_6_low" offset="0xb8.0"   size="0x4.0" access="RO" descr="" />
	<field name="dropped_pkt_6"                   offset="0xbc.0"   size="0x4.0" access="RO" descr="" />
	<field name="generated_mc_read_resp_pkt_6"    offset="0xc0.0"   size="0x4.0" access="RO" descr="" />
	<field name="mlid_7"                          offset="0xc4.0"   size="0x0.16" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_7_high" offset="0xc8.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_req_pkt_7_low"  offset="0xcc.0"   size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_7_high" offset="0xd0.0"  size="0x4.0" access="RO" descr="" />
	<field name="incoming_good_mc_resp_pkt_7_low" offset="0xd4.0"   size="0x4.0" access="RO" descr="" />
	<field name="dropped_pkt_7"                   offset="0xd8.0"   size="0x4.0" access="RO" descr="" />
	<field name="generated_mc_read_resp_pkt_7"    offset="0xdc.0"   size="0x4.0" access="RO" descr="" />
	<field name="nvl_reduction_errors_high"       offset="0xe0.0"   size="0x4.0" access="RO" descr="" />
	<field name="nvl_reduction_errors_low"        offset="0xe4.0"   size="0x4.0" access="RO" descr="" />
	<field name="nvl_reduction_penalty_box_errors_high" offset="0xe8.0" size="0x4.0" access="RO" descr="" />
	<field name="nvl_reduction_penalty_box_errors_low" offset="0xec.0" size="0x4.0" access="RO" descr="" />
</node>

<node name="ppcnt_plr_counters_ext"               size="0xf8.0" descr="" >
	<field name="plr_rcv_codes_high"              offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="plr_rcv_codes_low"               offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="plr_rcv_code_err_high"           offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="plr_rcv_code_err_low"            offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="plr_rcv_uncorrectable_code_high" offset="0x10.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_rcv_uncorrectable_code_low"  offset="0x14.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_xmit_codes_high"             offset="0x18.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_xmit_codes_low"              offset="0x1c.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_xmit_retry_codes_high"       offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_xmit_retry_codes_low"        offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_xmit_retry_events_high"      offset="0x28.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_xmit_retry_events_low"       offset="0x2c.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_sync_events_high"            offset="0x30.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_sync_events_low"             offset="0x34.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_codes_loss_high"             offset="0x38.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_codes_loss_low"              offset="0x3c.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_xmit_retry_events_within_t_sec_max_high" offset="0x40.0" size="0x4.0" access="RO" descr="" />
	<field name="plr_xmit_retry_events_within_t_sec_max_low" offset="0x44.0" size="0x4.0" access="RO" descr="" />
	<field name="plr_rcv_good_codes_high"         offset="0x54.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_rcv_good_codes_low"          offset="0x58.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_tx_codes_loss_high"          offset="0x5c.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_tx_codes_loss_low"           offset="0x60.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_tx_max_outstanding_cell_high" offset="0x64.0"  size="0x4.0" access="RO" descr="" />
	<field name="plr_tx_max_outstanding_cell_low" offset="0x68.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_rx_block_cs_on_demand_activated_high" offset="0x6c.0" size="0x4.0" access="RO" descr="" />
	<field name="plr_rx_block_cs_on_demand_activated_low" offset="0x70.0" size="0x4.0" access="RO" descr="" />
	<field name="plr_rx_new_nack_received_high"   offset="0x74.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_rx_new_nack_received_low"    offset="0x78.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_tx_new_nack_sent_high"       offset="0x7c.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_tx_new_nack_sent_low"        offset="0x80.0"   size="0x4.0" access="RO" descr="" />
	<field name="plr_rx_block_flushed_due_to_csn_high" offset="0x84.0" size="0x4.0" access="RO" descr="" />
	<field name="plr_rx_block_flushed_due_to_csn_low" offset="0x88.0" size="0x4.0" access="RO" descr="" />
	<field name="plr_rx_block_uncorrectable_by_prev_high" offset="0x8c.0" size="0x4.0" access="RO" descr="" />
	<field name="plr_rx_block_uncorrectable_by_prev_low" offset="0x90.0" size="0x4.0" access="RO" descr="" />
</node>

<node name="ppcnt_recovery_counters_ext"          size="0xf4.0" descr="" >
	<field name="total_successful_recovery_events" offset="0x0.0"   size="0x4.0" access="RO" descr="" />
	<field name="unintentional_link_down_events"  offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="intentional_link_down_events"    offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="time_in_last_host_logical_recovery" offset="0xc.0" size="0x4.0" access="RO" descr="" />
	<field name="time_in_last_host_serdes_feq_recovery" offset="0x10.0" size="0x4.0" access="RO" descr="" />
	<field name="time_in_last_module_tx_disable_recovery" offset="0x14.0" size="0x4.0" access="RO" descr="" />
	<field name="time_in_last_module_datapath_full_toggle_recovery" offset="0x18.0" size="0x4.0" access="RO" descr="" />
	<field name="total_time_in_host_logical_recovery" offset="0x1c.0" size="0x4.0" access="RO" descr="" />
	<field name="total_time_in_host_serdes_feq_recovery" offset="0x20.0" size="0x4.0" access="RO" descr="" />
	<field name="total_time_in_module_tx_disable_recovery" offset="0x24.0" size="0x4.0" access="RO" descr="" />
	<field name="total_time_in_module_datapath_full_toggle_recovery" offset="0x28.0" size="0x4.0" access="RO" descr="" />
	<field name="total_host_logical_recovery_count" offset="0x2c.0" size="0x4.0" access="RO" descr="" />
	<field name="total_host_serdes_feq_recovery_count" offset="0x30.0" size="0x4.0" access="RO" descr="" />
	<field name="total_module_tx_disable_recovery_count" offset="0x34.0" size="0x4.0" access="RO" descr="" />
	<field name="total_module_datapath_full_toggle_recovery_count" offset="0x38.0" size="0x4.0" access="RO" descr="" />
	<field name="total_host_logical_succesful_recovery_count" offset="0x3c.0" size="0x4.0" access="RO" descr="" />
	<field name="total_host_serdes_feq_succesful_recovery_count" offset="0x40.0" size="0x4.0" access="RO" descr="" />
	<field name="total_module_tx_disable_succesful_recovery_count" offset="0x44.0" size="0x4.0" access="RO" descr="" />
	<field name="total_module_datapath_full_toggle_succesful_recovery_count" offset="0x48.0" size="0x4.0" access="RO" descr="" />
	<field name="time_since_last_recovery"        offset="0x4c.0"   size="0x4.0" access="RO" descr="" />
	<field name="last_host_logical_recovery_attempts_count" offset="0x50.0" size="0x4.0" access="RO" descr="" />
	<field name="last_host_serdes_feq_attempts_count" offset="0x54.0" size="0x4.0" access="RO" descr="" />
	<field name="time_between_last_2_recoveries"  offset="0x58.0"   size="0x0.16" access="RO" descr="" />
	<field name="last_successful_recovery_time"   offset="0x60.0"   size="0x4.0" access="RO" descr="" />
	<field name="total_successful_recovery_time"  offset="0x64.0"   size="0x4.0" access="RO" descr="" />
	<field name="last_Successful_recovery_step_attempts" offset="0x68.0" size="0x4.0" access="RO" descr="" />
	<field name="last_rs_fec_uncorrectable_during_recovery_high" offset="0x6c.0" size="0x4.0" access="RO" descr="" />
	<field name="last_rs_fec_uncorrectable_during_recovery_low" offset="0x70.0" size="0x4.0" access="RO" descr="" />
	<field name="total_rs_fec_uncorrectable_during_recovery_high" offset="0x74.0" size="0x4.0" access="RO" descr="" />
	<field name="total_rs_fec_uncorrectable_during_recovery_low" offset="0x78.0" size="0x4.0" access="RO" descr="" />
	<field name="wait_for_module_time"            offset="0x7c.0"   size="0x4.0" access="RO" descr="" />
	<field name="time_in_last_step1"              offset="0x80.0"   size="0x4.0" access="RO" descr="" />
	<field name="time_in_last_step2"              offset="0x84.0"   size="0x4.0" access="RO" descr="" />
	<field name="total_time_in_step1"             offset="0x88.0"   size="0x4.0" access="RO" descr="" />
	<field name="total_time_in_step2"             offset="0x8c.0"   size="0x4.0" access="RO" descr="" />
	<field name="total_step1_count"               offset="0x90.0"   size="0x4.0" access="RO" descr="" />
	<field name="total_step2_count"               offset="0x94.0"   size="0x4.0" access="RO" descr="" />
</node>

<node name="ppcnt_reg_counter_set_auto_ext"       size="0xf8.0" attr_is_union="1" descr="" >
	<field name="IB_long_portcntrs_attribute_grp_data_ext" offset="0x0.0" size="0xf8.0" subnode="IB_long_portcntrs_attribute_grp_data_ext" access="RW" selected_by="InfiniBand_Extended_Port_Counters" descr="" />
	<field name="IB_portcntrs_attribute_grp_data_ext" offset="0x0.0" size="0xf8.0" subnode="IB_portcntrs_attribute_grp_data_ext" access="RW" selected_by="InfiniBand_Port_Counters" descr="" />
	<field name="eth_2819_cntrs_grp_data_layout_ext" offset="0x0.0" size="0xf8.0" subnode="eth_2819_cntrs_grp_data_layout_ext" access="RW" selected_by="RFC_2819_Counters" descr="" />
	<field name="eth_2863_cntrs_grp_data_layout_ext" offset="0x0.0" size="0xf8.0" subnode="eth_2863_cntrs_grp_data_layout_ext" access="RW" selected_by="RFC_2863_Counters" descr="" />
	<field name="eth_3635_cntrs_grp_data_layout_ext" offset="0x0.0" size="0xf8.0" subnode="eth_3635_cntrs_grp_data_layout_ext" access="RW" selected_by="RFC_3635_Counters" descr="" />
	<field name="eth_discard_cntrs_grp_ext"       offset="0x0.0"    size="0xf8.0" subnode="eth_discard_cntrs_grp_ext" access="RW" selected_by="Ethernet_Discard_Counters" descr="" />
	<field name="eth_extended_cntrs_grp_data_layout_ext" offset="0x0.0" size="0xf8.0" subnode="eth_extended_cntrs_grp_data_layout_ext" access="RW" selected_by="Ethernet_Extended_Counters" descr="" />
	<field name="eth_per_prio_grp_data_layout_ext" offset="0x0.0"   size="0xf8.0" subnode="eth_per_prio_grp_data_layout_ext" access="RW" selected_by="Per_Priority_Counters" descr="" />
	<field name="eth_per_traffic_class_layout_ext" offset="0x0.0"   size="0xf8.0" subnode="eth_per_traffic_class_layout_ext" access="RW" selected_by="Per_Traffic_Class_Counters" descr="" />
	<field name="phys_layer_cntrs_ext"            offset="0x0.0"    size="0xf8.0" subnode="phys_layer_cntrs_ext" access="RW" selected_by="Physical_Layer_Counters" descr="" />
	<field name="phys_layer_stat_cntrs_ext"       offset="0x0.0"    size="0xf8.0" subnode="phys_layer_stat_cntrs_ext" access="RW" selected_by="Physical_Layer_Statistical_Counters" descr="" />
	<field name="ppcnt_infiniband_general_counter_ext" offset="0x0.0" size="0xf8.0" subnode="ppcnt_infiniband_general_counter_ext" access="RW" selected_by="InfiniBand_General_Counters" descr="" />
	<field name="ppcnt_infiniband_packets_counter_ext" offset="0x0.0" size="0xf8.0" subnode="ppcnt_infiniband_packets_counter_ext" access="RW" selected_by="InfiniBand_pkts_counters" descr="" />
	<field name="ppcnt_nvlink_reduction_mlid_ext" offset="0x0.0"    size="0xf8.0" subnode="ppcnt_nvlink_reduction_mlid_ext" access="RW" selected_by="Nvlink_Reduction_Counters" descr="" />
	<field name="ppcnt_plr_counters_ext"          offset="0x0.0"    size="0xf8.0" subnode="ppcnt_plr_counters_ext" access="RW" selected_by="PLR_counters_group" descr="" />
	<field name="ppcnt_recovery_counters_ext"     offset="0x0.0"    size="0xf4.0" subnode="ppcnt_recovery_counters_ext" access="RW" selected_by="physical_layer_recovery_counters" descr="" />
	<field name="ppcnt_rs_fec_histograms_counters_ext" offset="0x0.0" size="0xf8.0" subnode="ppcnt_rs_fec_histograms_counters_ext" access="RW" selected_by="RS_FEC_Histogram_group" descr="" />
</node>

<node name="ppcnt_reg_ext"                        size="0x100.0" attr_required_tlvs="index:s,index:g" descr="" >
	<field name="grp"                             offset="0x0.0"    size="0x0.6" access="INDEX" enum="RFC_2863_Counters=0x1,RFC_2819_Counters=0x2,RFC_3635_Counters=0x3,Ethernet_Extended_Counters=0x5,Ethernet_Discard_Counters=0x6,Per_Priority_Counters=0x10,Per_Traffic_Class_Counters=0x11,Physical_Layer_Counters=0x12,Physical_Layer_Statistical_Counters=0x16,physical_layer_recovery_counters=0x1a,InfiniBand_Port_Counters=0x20,InfiniBand_Extended_Port_Counters=0x21,PLR_counters_group=0x22,RS_FEC_Histogram_group=0x23,InfiniBand_pkts_counters=0x25,InfiniBand_General_Counters=0x26,Nvlink_Reduction_Counters=0x2c" descr="" />
	<field name="port_type"                       offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" enum="Local_port_number=0x0,IB_port_number=0x1,host_port_number=0x2" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="swid"                            offset="0x0.24"   size="0x0.8" access="INDEX" descr="" />
	<field name="prio_tc"                         offset="0x4.0"    size="0x0.5" access="INDEX" descr="" />
	<field name="grp_profile"                     offset="0x4.5"    size="0x0.3" access="INDEX" descr="" />
	<field name="lp_gl"                           offset="0x4.30"   size="0x0.1" access="INDEX" descr="" />
	<field name="clr"                             offset="0x4.31"   size="0x0.1" access="OP" descr="" />
	<field name="counter_set"                     offset="0x8.0"    size="0xf8.0" subnode="ppcnt_reg_counter_set_auto_ext" access="RO" union_selector="$(parent).grp" descr="" />
</node>

<node name="ppcnt_rs_fec_histograms_counters_ext" size="0xf8.0" descr="" >
	<field name="hist"                            offset="0x0.0"    size="0xa8.0" subnode="uint64" access="RO" high_bound="20" low_bound="0" descr="" />
</node>

<node name="ppdfd_ext"                            size="0xc.0" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="ntimes"                          offset="0x4.0"    size="0x0.16" access="RW" descr="" />
	<field name="poison_en"                       offset="0x8.0"    size="0x0.1" access="RW" descr="" />
	<field name="stomp_en"                        offset="0x8.1"    size="0x0.1" access="RW" descr="" />
</node>

<node name="ppfcg_ext"                            size="0x8.0" descr="" >
	<field name="event_config"                    offset="0x0.31"   size="0x0.1" access="RW" descr="" />
</node>

<node name="pphcr_bin_range_ext"                  size="0x4.0" descr="" >
	<field name="low_val"                         offset="0x0.0"    size="0x0.6" access="RW" descr="" />
	<field name="high_val"                        offset="0x0.16"   size="0x0.6" access="RW" descr="" />
</node>

<node name="pphcr_ext"                            size="0x5c.0" attr_required_tlvs="index:s" descr="" >
	<field name="we"                              offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="port_type"                       offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" enum="Local_port_number=0x0,IB_port_number=0x1" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="active_hist_type"                offset="0x0.28"   size="0x0.4" access="RO" descr="" />
	<field name="hist_type"                       offset="0x4.0"    size="0x0.4" access="INDEX" descr="" />
	<field name="num_of_bins"                     offset="0x4.16"   size="0x0.8" access="RO" descr="" />
	<field name="hist_min_measurement"            offset="0x8.0"    size="0x0.8" access="RO" descr="" />
	<field name="hist_max_measurement"            offset="0x8.16"   size="0x0.8" access="RO" descr="" />
	<field name="bin_range_write_mask"            offset="0xc.0"    size="0x0.16" access="WO" descr="" />
	<field name="bin_range"                       offset="0x10.0"   size="0x4c.0" subnode="pphcr_bin_range_ext" access="RW" high_bound="18" low_bound="0" descr="" />
</node>

<node name="pplm_nvl6_fec_ext"                    size="0x18.0" descr="" >
	<field name="nvlink_fec_override_admin_200g_1x_mode_a" offset="0x0.0" size="0x0.16" access="RW" enum="auto_mode=0x0,RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x800" descr="" />
	<field name="nvlink_fec_override_cap_200g_1x_mode_a" offset="0x0.16" size="0x0.16" access="RO" enum="RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x800" descr="" />
	<field name="nvlink_fec_override_admin_400g_2x_mode_a" offset="0x4.0" size="0x0.16" access="RW" enum="auto_mode=0x0,RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x100,RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x800" descr="" />
	<field name="nvlink_fec_override_cap_400g_2x_mode_a" offset="0x4.16" size="0x0.16" access="RO" enum="RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x100,RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x800" descr="" />
	<field name="nvlink_fec_override_admin_400g_2x_mode_b" offset="0x8.0" size="0x0.16" access="RW" enum="auto_mode=0x0,RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x100,RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x800" descr="" />
	<field name="nvlink_fec_override_cap_400g_2x_mode_b" offset="0x8.16" size="0x0.16" access="RO" enum="RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x100,RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x800" descr="" />
	<field name="nvlink_fec_override_admin_360g_2x_mode_b" offset="0xc.0" size="0x0.16" access="RW" enum="auto_mode=0x0,RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x100,RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x800" descr="" />
	<field name="nvlink_fec_override_cap_360g_2x_mode_b" offset="0xc.16" size="0x0.16" access="RO" enum="RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x100,RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x800" descr="" />
	<field name="nvlink_fec_override_admin_328g_2x_mode_b" offset="0x10.0" size="0x0.16" access="RW" enum="auto_mode=0x0,RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x100,RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x800" descr="" />
	<field name="nvlink_fec_override_cap_328g_2x_mode_b" offset="0x10.16" size="0x0.16" access="RO" enum="RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x100,RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x800" descr="" />
	<field name="nvlink_fec_override_admin_200g_2x_mode_a" offset="0x14.0" size="0x0.16" access="RW" enum="auto_mode=0x0,RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x100,RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x800" descr="" />
	<field name="nvlink_fec_override_cap_200g_2x_mode_a" offset="0x14.16" size="0x0.16" access="RO" enum="RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x100,RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x800" descr="" />
</node>

<node name="pplm_nvl7_rates_fec_ext"              size="0x18.0" descr="" >
	<field name="nvlink_fec_override_admin_169g_1x_mode_a" offset="0x0.0" size="0x0.8" access="RW" enum="auto_mode=0x0,RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x2,RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x4,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x8,RS_FEC_288_258_plus_PLR_Double_FEC_Engine=0x10,RS_FEC_288_258_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_288_258_plus_PLR_Octet_FEC_Engine=0x40" descr="" />
	<field name="nvlink_fec_override_cap_169g_1x_mode_a" offset="0x0.8" size="0x0.8" access="RO" enum="RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x2,RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x4,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x8,RS_FEC_288_258_plus_PLR_Double_FEC_Engine=0x10,RS_FEC_288_258_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_288_258_plus_PLR_Octet_FEC_Engine=0x40" descr="" />
	<field name="nvlink_fec_override_admin_200g_1x_mode_a" offset="0x0.16" size="0x0.8" access="RW" enum="auto_mode=0x0,RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x2,RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x4,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x8,RS_FEC_288_258_plus_PLR_Double_FEC_Engine=0x10,RS_FEC_288_258_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_288_258_plus_PLR_Octet_FEC_Engine=0x40" descr="" />
	<field name="nvlink_fec_override_cap_200g_1x_mode_a" offset="0x0.24" size="0x0.8" access="RO" enum="RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x2,RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x4,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x8,RS_FEC_288_258_plus_PLR_Double_FEC_Engine=0x10,RS_FEC_288_258_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_288_258_plus_PLR_Octet_FEC_Engine=0x40" descr="" />
	<field name="nvlink_fec_override_admin_100g_1x_mode_a" offset="0x4.16" size="0x0.8" access="RW" enum="auto_mode=0x0,RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x2,RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x4,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x8,RS_FEC_288_258_plus_PLR_Double_FEC_Engine=0x10,RS_FEC_288_258_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_288_258_plus_PLR_Octet_FEC_Engine=0x40,RS_FEC_546_516_Double_FEC_Engine=0x80" descr="" />
	<field name="nvlink_fec_override_cap_100g_1x_mode_a" offset="0x4.24" size="0x0.8" access="RO" enum="RS_FEC_546_516_plus_PLR_Double_FEC_Engine=0x2,RS_FEC_546_516_plus_PLR_Quad_FEC_Engine=0x4,RS_FEC_546_516_plus_PLR_Octet_FEC_Engine=0x8,RS_FEC_288_258_plus_PLR_Double_FEC_Engine=0x10,RS_FEC_288_258_plus_PLR_Quad_FEC_Engine=0x20,RS_FEC_288_258_plus_PLR_Octet_FEC_Engine=0x40,RS_FEC_546_516_Double_FEC_Engine=0x80" descr="" />
</node>

<node name="pplm_reg_ext"                         size="0x80.0" attr_required_tlvs="index:s" descr="" >
	<field name="plr_vld"                         offset="0x0.2"    size="0x0.1" access="WO" descr="" />
	<field name="tx_crc_plr_vld"                  offset="0x0.3"    size="0x0.1" access="WO" descr="" />
	<field name="port_type"                       offset="0x0.8"    size="0x0.4" access="INDEX" enum="Network_Port=0x0,Near_End_Port=0x1,Internal_IC_Port=0x2,Far_End_Port=0x3" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" enum="Local_port_number=0x0,IB_port_number=0x1" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="plr_reject_mode_vld"             offset="0x0.24"   size="0x0.1" access="WO" descr="" />
	<field name="plr_margin_th_override_to_default" offset="0x0.25" size="0x0.1" access="RW" descr="" />
	<field name="tx_crc_plr_override_to_default"  offset="0x0.26"   size="0x0.1" access="RW" descr="" />
	<field name="plr_reject_mode_override_to_default" offset="0x0.27" size="0x0.1" access="RW" descr="" />
	<field name="fec_generation"                  offset="0x4.0"    size="0x0.4" access="RO" enum="NVL6=0x0,NVL7=0x1" descr="" />
	<field name="plr_margin_th_support"           offset="0x4.9"    size="0x0.8" access="RO" descr="" />
	<field name="tx_crc_plr_support"              offset="0x4.18"   size="0x0.1" access="RO" descr="" />
	<field name="plr_reject_mode_support"         offset="0x4.19"   size="0x0.4" access="RO" descr="" />
	<field name="plr_reject_mode_oper"            offset="0x4.25"   size="0x0.2" access="RO" descr="" />
	<field name="tx_crc_plr_oper"                 offset="0x4.27"   size="0x0.1" access="RO" descr="" />
	<field name="plr_margin_th_oper"              offset="0x4.28"   size="0x0.4" access="RO" descr="" />
	<field name="fec_mode_active"                 offset="0xc.0"    size="0x0.24" access="RO" enum="No_FEC=0x0,Firecode_FEC=0x1,Standard_RS_FEC=0x2,Standard_LL_RS_FEC=0x3,Interleaved_Quad_RS_FEC=0x4,Interleaved_Quad_RS_FEC_PLR=0x5,Interleaved_Standard_RS_FEC=0x6,Standard_RS_KP4_FEC=0x7,Interleaved_Octet_RS_FEC_PLR=0x8,Ethernet_Consortium_LL_50G_RS_FEC=0x9,Interleaved_Ethernet_Consortium_LL_50G_RS_FEC=0xa,Interleaved_Standard_RS_FEC_PLR=0xb,RS_FEC=0xc,LL_FEC=0xd,Ethernet_Consortium_LL_50G_RS_FEC_PLR=0xe,Interleaved_Ethernet_Consortium_LL_50G_RS_FEC_PLR=0xf,RS_FEC_288_258_plus_PLR_Double_FEC_Engine=0x10,RS_FEC_288_258_plus_PLR_Quad_FEC_Engine=0x11,RS_FEC_288_258_plus_PLR_Octet_FEC_Engine=0x12" descr="" />
	<field name="plr_reject_mode"                 offset="0xc.24"   size="0x0.2" access="RW" descr="" />
	<field name="tx_crc_plr"                      offset="0xc.27"   size="0x0.1" access="RW" descr="" />
	<field name="plr_margin_th"                   offset="0xc.28"   size="0x0.4" access="RW" descr="" />
	<field name="fec_override_cap_10g_40g"        offset="0x10.0"   size="0x0.4" access="RO" enum="No_FEC=0x1,Firecode_FEC=0x2,Reserved2=0x4,Reserved3=0x8" descr="" />
	<field name="fec_override_cap_25g"            offset="0x10.4"   size="0x0.4" access="RO" enum="No_FEC=0x1,Firecode_FEC=0x2,RS_FEC=0x4,Reserved=0x8" descr="" />
	<field name="fec_override_cap_50g"            offset="0x10.8"   size="0x0.4" access="RO" enum="No_FEC=0x1,Firecode_FEC=0x2,RS_FEC=0x4,Reserved=0x8" descr="" />
	<field name="fec_override_cap_100g"           offset="0x10.12"  size="0x0.4" access="RO" enum="No_FEC=0x1,Reserved1=0x2,RS_FEC=0x4,Reserved3=0x8" descr="" />
	<field name="fec_override_cap_56g"            offset="0x10.16"  size="0x0.4" access="RO" enum="No_FEC=0x1,Firecode_FEC=0x2,Reserved2=0x4,Reserved3=0x8" descr="" />
	<field name="rs_fec_correction_bypass_cap"    offset="0x10.28"  size="0x0.4" access="RO" enum="NO_correction_bypass=0x0,RS_FEC_correction_bypass=0x1" descr="" />
	<field name="fec_override_admin_10g_40g"      offset="0x14.0"   size="0x0.4" access="RW" enum="No_FEC=0x1,Firecode_FEC=0x2" descr="" />
	<field name="fec_override_admin_25g"          offset="0x14.4"   size="0x0.4" access="RW" enum="No_FEC=0x1,Firecode_FEC=0x2,RS_FEC=0x4" descr="" />
	<field name="fec_override_admin_50g"          offset="0x14.8"   size="0x0.4" access="RW" enum="No_FEC=0x1,Firecode_FEC=0x2,RS_FEC=0x4" descr="" />
	<field name="fec_override_admin_100g"         offset="0x14.12"  size="0x0.4" access="RW" enum="No_FEC=0x1,RS_FEC=0x4" descr="" />
	<field name="fec_override_admin_56g"          offset="0x14.16"  size="0x0.4" access="RW" enum="No_FEC=0x1,Firecode_FEC=0x2" descr="" />
	<field name="rs_fec_correction_bypass_admin"  offset="0x14.28"  size="0x0.4" access="RW" enum="auto_mode=0x0,NO_correction_bypass=0x1,RS_FEC_correction_bypass=0x2" descr="" />
	<field name="fec_override_cap_200g_4x"        offset="0x18.0"   size="0x0.16" access="RO" enum="Fifty50G_Ethernet_Consortium_LL_RS_FEC_272_257plus1=0x200" descr="" />
	<field name="fec_override_cap_400g_8x"        offset="0x18.16"  size="0x0.16" access="RO" enum="Fifty50G_Ethernet_Consortium_LL_RS_FEC_272_257plus1=0x200" descr="" />
	<field name="fec_override_cap_50g_1x"         offset="0x1c.0"   size="0x0.16" access="RO" enum="Fifty50G_Ethernet_Consortium_LL_RS_FEC_272_257plus1=0x200" descr="" />
	<field name="fec_override_cap_100g_2x"        offset="0x1c.16"  size="0x0.16" access="RO" enum="Fifty50G_Ethernet_Consortium_LL_RS_FEC_272_257plus1=0x200" descr="" />
	<field name="fec_override_admin_200g_4x"      offset="0x20.0"   size="0x0.16" access="RW" enum="RS_FEC_544_514=0x80,RS_FEC_272_257_plus_1=0x200" descr="" />
	<field name="fec_override_admin_400g_8x"      offset="0x20.16"  size="0x0.16" access="RW" enum="RS_FEC_544_514=0x80,RS_FEC_272_257_plus_1=0x200" descr="" />
	<field name="fec_override_admin_50g_1x"       offset="0x24.0"   size="0x0.16" access="RW" enum="RS_FEC_544_514=0x80,RS_FEC_272_257_plus_1=0x200" descr="" />
	<field name="fec_override_admin_100g_2x"      offset="0x24.16"  size="0x0.16" access="RW" enum="RS_FEC_544_514=0x80,RS_FEC_272_257_plus_1=0x200" descr="" />
	<field name="fec_override_cap_400g_4x"        offset="0x28.0"   size="0x0.16" access="RO" enum="RS_FEC_544_514=0x80,Ethernet_Consortium_LL_50G_RS_FEC_272_257_plus_1=0x200" descr="" />
	<field name="fec_override_cap_800g_8x"        offset="0x28.16"  size="0x0.16" access="RO" enum="RS_FEC_544_514=0x80,Reserved=0x100,Ethernet_Consortium_LL_50G_RS_FEC=0x200" descr="" />
	<field name="fec_override_cap_100g_1x"        offset="0x2c.0"   size="0x0.16" access="RO" enum="Interleaved_RS_FEC_544_514=0x40,RS_FEC_544_514=0x80,Ethernet_Consortium_Low_Latency_RS_FEC_272_257_plus_1=0x200,Interleaved_Ethernet_Consortium_LL_50G_RS_FEC_272_257_plus_1=0x400" descr="" />
	<field name="fec_override_cap_200g_2x"        offset="0x2c.16"  size="0x0.16" access="RO" enum="RS_FEC_544_514=0x80,Ethernet_Consortium_LL_50G_RS_FEC_272_257_plus_1=0x200" descr="" />
	<field name="fec_override_admin_400g_4x"      offset="0x44.0"   size="0x0.16" access="RW" enum="Auto_mode=0x0,RS_FEC_544_514=0x80,Ethernet_Consortium_Low_Latency_RS_FEC_272_257plus_1=0x200" descr="" />
	<field name="fec_override_admin_800g_8x"      offset="0x44.16"  size="0x0.16" access="RW" enum="Auto_mode=0x0,RS_FEC_544_514=0x80,Ethernet_Consortium_Low_Latency_RS_FEC_272_257plus_1=0x200" descr="" />
	<field name="fec_override_admin_100g_1x"      offset="0x48.0"   size="0x0.16" access="RW" enum="Auto_mode=0x0,Interleaved_RS_FEC_544_514=0x40,RS_FEC_544_514=0x80,Ethernet_Consortium_50G_Low_Latency_RS_FEC_272_257_plus_1=0x200,Interleaved_Ethernet_Consortium_LL_50G_RS_FEC_272_257_plus_1=0x400" descr="" />
	<field name="fec_override_admin_200g_2x"      offset="0x48.16"  size="0x0.16" access="RW" enum="Auto_mode=0x0,RS_FEC_544_514=0x80,Ethernet_Consortium_Low_Latency_RS_FEC_272_257_plus_1=0x200" descr="" />
	<field name="fec_override_cap_800g_4x"        offset="0x58.0"   size="0x0.16" access="RO" enum="RS_FEC_544_514_Quad_FEC_Engine=0x10" descr="" />
	<field name="fec_override_cap_1600g_8x"       offset="0x58.16"  size="0x0.16" access="RO" enum="RS_FEC_544_514_Quad_FEC_Engine=0x10" descr="" />
	<field name="fec_override_cap_200g_1x"        offset="0x5c.0"   size="0x0.16" access="RO" enum="RS_FEC_544_514_Quad_FEC_Engine=0x10" descr="" />
	<field name="fec_override_cap_400g_2x"        offset="0x5c.16"  size="0x0.16" access="RO" enum="RS_FEC_544_514_Quad_FEC_Engine=0x10" descr="" />
	<field name="fec_override_admin_800g_4x"      offset="0x60.0"   size="0x0.16" access="RW" enum="Auto_mode=0x0,RS_FEC_544_514_Quad_FEC_Engine=0x10" descr="" />
	<field name="fec_override_admin_1600g_8x"     offset="0x60.16"  size="0x0.16" access="RW" enum="Auto_mode=0x0,RS_FEC_544_514_Quad_FEC_Engine=0x10" descr="" />
	<field name="fec_override_admin_200g_1x"      offset="0x64.0"   size="0x0.16" access="RW" enum="Auto_mode=0x0,RS_FEC_544_514_Quad_FEC_Engine=0x10" descr="" />
	<field name="fec_override_admin_400g_2x"      offset="0x64.16"  size="0x0.16" access="RW" enum="Auto_mode=0x0,RS_FEC_544_514_Quad_FEC_Engine=0x10" descr="" />
	<field name="fec_page_data"                   offset="0x68.0"   size="0x18.0" subnode="pplm_reg_fec_page_data_auto_ext" access="RW" union_selector="$(parent).fec_generation" descr="" />
</node>

<node name="pplm_reg_fec_page_data_auto_ext"      size="0x18.0" attr_is_union="1" descr="" >
	<field name="pplm_nvl6_fec_ext"               offset="0x0.0"    size="0x18.0" subnode="pplm_nvl6_fec_ext" access="RW" selected_by="NVL6" descr="" />
	<field name="pplm_nvl7_rates_fec_ext"         offset="0x0.0"    size="0x18.0" subnode="pplm_nvl7_rates_fec_ext" access="RW" selected_by="NVL7" descr="" />
</node>

<node name="pplr_reg_ext"                         size="0xc.0" attr_required_tlvs="index:s" descr="" >
	<field name="plane_ind"                       offset="0x0.0"    size="0x0.4" access="INDEX" descr="" />
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" enum="Network_Port=0x0,Near_End_Port=0x1,Internal_IC_LR_Port=0x2,Far_End_Port=0x3" descr="" />
	<field name="op_mod"                          offset="0x0.8"    size="0x0.1" access="OP" descr="" />
	<field name="apply_im"                        offset="0x0.9"    size="0x0.1" access="OP" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="lb_en"                           offset="0x4.0"    size="0x0.12" access="RW" enum="Phy_remote_loopback=0x1,Phy_local_loopback=0x2,External_local_loopback=0x4,LL_local_loopback=0x80" descr="" />
	<field name="lb_cap"                          offset="0x4.16"   size="0x0.12" access="RO" enum="Phy_remote_loopback=0x1,Phy_local_loopback=0x2,External_local_loopback=0x4,LL_local_loopback=0x80" descr="" />
	<field name="lb_cap_mode_idx"                 offset="0x4.30"   size="0x0.1" access="INDEX" enum="Operational_mode=0x0,Test_mode=0x1" descr="" />
</node>

<node name="pprm_phy_steps_ext"                   size="0x68.0" descr="" >
	<field name="step1_preset_support_mask"       offset="0x0.0"    size="0x0.12" access="RO" descr="" />
	<field name="step2_preset_support_mask"       offset="0x0.12"   size="0x0.12" access="RO" enum="PEQ_only=0x1,CDR_toggle=0x2,Logic_lock_only=0x8,redo_link_training=0x20,mode_a_recovery=0x40,cpo_recovery=0x80,mode_a_extended_recovery=0x100" descr="" />
	<field name="eff_align_aq_time"               offset="0x0.24"   size="0x0.8" access="RW" descr="" />
	<field name="step1_preset_admin"              offset="0x4.0"    size="0x0.4" access="RW" descr="" />
	<field name="step2_preset_admin"              offset="0x4.8"    size="0x0.4" access="RW" enum="FW_default=0x0,PEQ_only=0x1,CDR_toggle=0x2,Logic_lock_only=0x4,redo_link_training=0x6,mode_a_recovery=0x7,cpo_recovery=0x8,mode_a_extended_recovery=0x9,no_request=0xf" descr="" />
	<field name="eff_align_aq_time_oper"          offset="0x4.13"   size="0x0.8" access="RO" descr="" />
	<field name="step2_time_gran"                 offset="0x4.28"   size="0x0.2" access="RO" descr="" />
	<field name="step1_state_65_to_66_time_pre1"  offset="0x8.0"    size="0x0.10" access="RW" descr="" />
	<field name="step2_state_65_to_66_time_pre1"  offset="0x8.10"   size="0x0.10" access="RW" descr="" />
	<field name="step1_peq_n_retry_pre1"          offset="0x8.20"   size="0x0.5" access="RW" descr="" />
	<field name="step2_peq_n_retry_pre1"          offset="0x8.26"   size="0x0.5" access="RW" descr="" />
	<field name="step1_state_66_to_67_time_pre1"  offset="0xc.0"    size="0x0.16" access="RW" descr="" />
	<field name="step2_state_66_to_67_time_pre1"  offset="0xc.16"   size="0x0.16" access="RW" descr="" />
	<field name="step1_state_67_to_68_time_pre1"  offset="0x10.0"   size="0x0.16" access="RW" descr="" />
	<field name="step2_state_67_to_68_time_pre1"  offset="0x10.16"  size="0x0.16" access="RW" descr="" />
	<field name="step1_state_60_timeout"          offset="0x14.0"   size="0x0.16" access="RW" descr="" />
	<field name="step2_state_60_timeout"          offset="0x14.16"  size="0x0.16" access="RW" descr="" />
	<field name="step1_state_61_timeout"          offset="0x18.0"   size="0x0.16" access="RW" descr="" />
	<field name="step2_state_61_timeout"          offset="0x18.16"  size="0x0.16" access="RW" descr="" />
	<field name="step1_state_62_timeout"          offset="0x1c.0"   size="0x0.16" access="RW" descr="" />
	<field name="step2_state_62_timeout"          offset="0x1c.16"  size="0x0.16" access="RW" descr="" />
	<field name="step2_state_60_to_linkup_timeout_oper" offset="0x20.0" size="0x0.16" access="RO" descr="" />
	<field name="step2_state_60_to_linkup_timeout" offset="0x20.16" size="0x0.16" access="RW" descr="" />
	<field name="step1_preset_oper"               offset="0x24.0"   size="0x0.4" access="RO" descr="" />
	<field name="step2_preset_oper"               offset="0x24.8"   size="0x0.4" access="RO" descr="" />
	<field name="step1_peq_n_retry_oper"          offset="0x24.16"  size="0x0.5" access="RO" descr="" />
	<field name="step2_peq_n_retry_oper"          offset="0x24.24"  size="0x0.5" access="RO" descr="" />
	<field name="step1_state_65_to_66_time_oper"  offset="0x28.0"   size="0x0.10" access="RO" descr="" />
	<field name="step2_state_65_to_66_time_oper"  offset="0x28.10"  size="0x0.10" access="RO" descr="" />
	<field name="step1_state_66_to_67_time_oper"  offset="0x2c.0"   size="0x0.16" access="RO" descr="" />
	<field name="step2_state_66_to_67_time_oper"  offset="0x2c.16"  size="0x0.16" access="RO" descr="" />
	<field name="step1_state_67_to_68_time_oper"  offset="0x30.0"   size="0x0.16" access="RO" descr="" />
	<field name="step2_state_67_to_68_time_oper"  offset="0x30.16"  size="0x0.16" access="RO" descr="" />
	<field name="step1_state_60_timeout_oper"     offset="0x34.0"   size="0x0.16" access="RO" descr="" />
	<field name="step2_state_60_timeout_oper"     offset="0x34.16"  size="0x0.16" access="RO" descr="" />
	<field name="step1_state_61_timeout_oper"     offset="0x38.0"   size="0x0.16" access="RO" descr="" />
	<field name="step2_state_61_timeout_oper"     offset="0x38.16"  size="0x0.16" access="RO" descr="" />
	<field name="step1_state_62_timeout_oper"     offset="0x3c.0"   size="0x0.16" access="RO" descr="" />
	<field name="step2_state_62_timeout_oper"     offset="0x3c.16"  size="0x0.16" access="RO" descr="" />
	<field name="step1_state_65_to_66_time_pre2"  offset="0x48.0"   size="0x0.10" access="RW" descr="" />
	<field name="step2_state_65_to_66_time_pre2"  offset="0x48.10"  size="0x0.10" access="RW" descr="" />
	<field name="step1_peq_n_retry_pre2"          offset="0x48.20"  size="0x0.5" access="RW" descr="" />
	<field name="step2_peq_n_retry_pre2"          offset="0x48.26"  size="0x0.5" access="RW" descr="" />
	<field name="step1_state_66_to_67_time_pre2"  offset="0x4c.0"   size="0x0.16" access="RW" descr="" />
	<field name="step2_state_66_to_67_time_pre2"  offset="0x4c.16"  size="0x0.16" access="RW" descr="" />
	<field name="step1_state_67_to_68_time_pre2"  offset="0x50.0"   size="0x0.16" access="RW" descr="" />
	<field name="step2_state_67_to_68_time_pre2"  offset="0x50.16"  size="0x0.16" access="RW" descr="" />
	<field name="step1_state_65_to_66_time_pre3"  offset="0x54.0"   size="0x0.10" access="RW" descr="" />
	<field name="step2_state_65_to_66_time_pre3"  offset="0x54.10"  size="0x0.10" access="RW" descr="" />
	<field name="step1_peq_n_retry_pre3"          offset="0x54.20"  size="0x0.5" access="RW" descr="" />
	<field name="step2_peq_n_retry_pre3"          offset="0x54.26"  size="0x0.5" access="RW" descr="" />
	<field name="step1_state_66_to_67_time_pre3"  offset="0x58.0"   size="0x0.16" access="RW" descr="" />
	<field name="step2_state_66_to_67_time_pre3"  offset="0x58.16"  size="0x0.16" access="RW" descr="" />
	<field name="step1_state_67_to_68_time_pre3"  offset="0x5c.0"   size="0x0.16" access="RW" descr="" />
	<field name="step2_state_67_to_68_time_pre3"  offset="0x5c.16"  size="0x0.16" access="RW" descr="" />
</node>

<node name="pprm_reg_ext"                         size="0x94.0" attr_required_tlvs="index:s" descr="" >
	<field name="ovrd_no_neg_bhvr"                offset="0x0.2"    size="0x0.2" access="RW" descr="" />
	<field name="wait_for_module_cap"             offset="0x0.6"    size="0x0.1" access="RO" descr="" />
	<field name="recovery_go_once_cap"            offset="0x0.7"    size="0x0.1" access="RO" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="recovery_go_once"                offset="0x0.27"   size="0x0.1" access="WO" descr="" />
	<field name="param_select"                    offset="0x0.28"   size="0x0.4" access="INDEX" enum="no_param_select=0x0,phy_recovery_steps=0x1" descr="" />
	<field name="recovery_types_cap"              offset="0x4.0"    size="0x0.8" access="RO" enum="host_logic_re_lock=0x1,host_serdes_feq=0x2,module_tx_disable=0x4,module_datapath_full_toggle=0x8,phy_recovery_steps=0x10" descr="" />
	<field name="recovery_policy_cap"             offset="0x4.14"   size="0x0.1" access="RO" descr="" />
	<field name="recovery_rx_tx_timers_cap"       offset="0x4.15"   size="0x0.2" access="RO" enum="not_supported=0x0,rx_and_tx_algo_timers_supported=0x1,rx_algo_timers_only=0x2" descr="" />
	<field name="no_neg_bhvr"                     offset="0x4.24"   size="0x0.4" access="RW" enum="host_logic_re_lock=0x1,host_serdes_feq=0x2,Disaled=0x0,Enabled=0x1" descr="" />
	<field name="wd_logic_re_lock_res"            offset="0x4.28"   size="0x0.2" access="RW" descr="" />
	<field name="oper_logic_re_lock_res"          offset="0x4.30"   size="0x0.2" access="RO" descr="" />
	<field name="module_datapath_full_toggle"     offset="0x8.0"    size="0x0.4" access="RW" descr="" />
	<field name="module_tx_disable"               offset="0x8.4"    size="0x0.4" access="RW" descr="" />
	<field name="host_serdes_feq"                 offset="0x8.8"    size="0x0.4" access="RW" descr="" />
	<field name="host_logic_re_lock"              offset="0x8.12"   size="0x0.4" access="RW" descr="" />
	<field name="phy_recovery_steps"              offset="0x8.16"   size="0x0.4" access="RW" enum="FW_default=0x0,Enable=0x1,Disable=0x2,Disable_Support_in_Negotiation=0x3" descr="" />
	<field name="link_down_timeout_override_to_default" offset="0x8.31" size="0x0.1" access="RW" descr="" />
	<field name="link_down_timeout"               offset="0xc.0"    size="0x0.16" access="RW" descr="" />
	<field name="link_down_timeout_oper"          offset="0x10.0"   size="0x0.16" access="RO" descr="" />
	<field name="draining_timeout"                offset="0x14.0"   size="0x0.8" access="RW" descr="" />
	<field name="delay_on_module_read"            offset="0x14.16"  size="0x0.8" access="RW" descr="" />
	<field name="wait_for_module"                 offset="0x14.26"  size="0x0.2" access="RW" descr="" />
	<field name="oper_recovery"                   offset="0x18.0"   size="0x0.8" access="RO" enum="host_logic_re_lock=0x1,host_serdes_feq=0x2,module_tx_disable=0x4,module_datapath_full_toggle=0x8,phy_recovery_steps=0x10" descr="" />
	<field name="recovery_policy_config"          offset="0x18.22"  size="0x0.2" access="RW" descr="" />
	<field name="wd_module_full_toggle"           offset="0x1c.0"   size="0x0.8" access="RW" descr="" />
	<field name="wd_module_tx_disable"            offset="0x1c.8"   size="0x0.8" access="RW" descr="" />
	<field name="wd_host_serdes_feq"              offset="0x1c.16"  size="0x0.8" access="RW" descr="" />
	<field name="wd_host_logic_re_lock"           offset="0x1c.24"  size="0x0.8" access="RW" descr="" />
	<field name="oper_time_module_full_toggle"    offset="0x20.0"   size="0x0.8" access="RO" descr="" />
	<field name="oper_time_module_tx_disable"     offset="0x20.8"   size="0x0.8" access="RO" descr="" />
	<field name="oper_time_host_serdes_feq"       offset="0x20.16"  size="0x0.8" access="RO" descr="" />
	<field name="oper_time_host_logic_re_lock"    offset="0x20.24"  size="0x0.8" access="RO" descr="" />
	<field name="recovery_rx_algo_time"           offset="0x24.0"   size="0x0.8" access="RW" descr="" />
	<field name="recovery_tx_toggle_time"         offset="0x24.8"   size="0x0.8" access="RW" descr="" />
	<field name="recovery_tx_toggle_delay"        offset="0x24.16"  size="0x0.8" access="RW" descr="" />
	<field name="recovery_tx_re_iter"             offset="0x24.24"  size="0x0.2" access="RW" descr="" />
	<field name="recovery_rx_algo_time_oper"      offset="0x28.0"   size="0x0.8" access="RO" descr="" />
	<field name="recovery_tx_toggle_time_oper"    offset="0x28.8"   size="0x0.8" access="RO" descr="" />
	<field name="recovery_tx_toggle_delay_oper"   offset="0x28.16"  size="0x0.8" access="RO" descr="" />
	<field name="recovery_tx_re_iter_oper"        offset="0x28.24"  size="0x0.2" access="RO" descr="" />
	<field name="param_page_data"                 offset="0x2c.0"   size="0x68.0" subnode="pprm_reg_param_page_data_auto_ext" access="RW" union_selector="$(parent).param_select" descr="" />
</node>

<node name="pprm_reg_param_page_data_auto_ext"    size="0x68.0" attr_is_union="1" descr="" >
	<field name="pprm_phy_steps_ext"              offset="0x0.0"    size="0x68.0" subnode="pprm_phy_steps_ext" access="RW" selected_by="phy_recovery_steps" descr="" />
</node>

<node name="pprt_reg_ext"                         size="0x24.0" attr_required_tlvs="index:s" descr="" >
	<field name="le"                              offset="0x0.0"    size="0x0.1" access="OP" descr="" />
	<field name="ls"                              offset="0x0.1"    size="0x0.1" access="RO" descr="" />
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" descr="" />
	<field name="lane"                            offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="sw_c"                            offset="0x0.24"   size="0x0.1" access="RO" descr="" />
	<field name="sw"                              offset="0x0.25"   size="0x0.1" access="RW" descr="" />
	<field name="dm_ig"                           offset="0x0.26"   size="0x0.1" access="OP" descr="" />
	<field name="p_c"                             offset="0x0.27"   size="0x0.1" access="RO" descr="" />
	<field name="p"                               offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="s"                               offset="0x0.30"   size="0x0.1" access="OP" descr="" />
	<field name="e"                               offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="prbs_modes_cap"                  offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="modulation"                      offset="0x8.0"    size="0x0.4" access="RW" descr="" />
	<field name="otf_ch_cap"                      offset="0x8.15"   size="0x0.1" access="RO" descr="" />
	<field name="mode_b_idx"                      offset="0x8.22"   size="0x0.2" access="INDEX" descr="" />
	<field name="prbs_mode_admin"                 offset="0x8.24"   size="0x0.8" access="RW" descr="" />
	<field name="lane_rate_cap"                   offset="0xc.16"   size="0x0.16" access="RO" descr="" />
	<field name="lane_rate_oper"                  offset="0x10.16"  size="0x0.16" access="RW" descr="" />
	<field name="prbs_lock_status_ext"            offset="0x14.20"  size="0x0.4" access="RO" descr="" />
	<field name="prbs_lock_status"                offset="0x14.24"  size="0x0.4" access="RO" descr="" />
	<field name="prbs_rx_tuning_status"           offset="0x14.28"  size="0x0.4" access="RO" descr="" />
	<field name="lane_rate_cap_ext"               offset="0x20.13"  size="0x0.15" access="RO" descr="" />
</node>

<node name="ppsc_reg_ext"                         size="0x30.0" attr_required_tlvs="index:s" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="mod_pwr_opt"                     offset="0x4.0"    size="0x0.1" access="RW" descr="" />
	<field name="wrps_admin"                      offset="0x10.0"   size="0x0.4" access="RW" descr="" />
	<field name="wrps_status"                     offset="0x14.0"   size="0x0.4" access="RO" descr="" />
	<field name="down_threshold"                  offset="0x18.0"   size="0x0.8" access="RW" descr="" />
	<field name="up_threshold"                    offset="0x18.16"  size="0x0.8" access="RW" descr="" />
	<field name="down_th_vld"                     offset="0x18.30"  size="0x0.1" access="WO" descr="" />
	<field name="up_th_vld"                       offset="0x18.31"  size="0x0.1" access="WO" descr="" />
	<field name="srps_admin"                      offset="0x20.0"   size="0x0.4" access="RW" descr="" />
</node>

<node name="ppslc_ext"                            size="0x34.0" attr_required_tlvs="index:s" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="l1_req_en"                       offset="0x4.0"    size="0x0.1" access="RW" descr="" />
	<field name="l1_fw_req_en"                    offset="0x8.0"    size="0x0.1" access="RW" descr="" />
	<field name="l1_cap_adv"                      offset="0x8.4"    size="0x0.1" access="RW" descr="" />
	<field name="l1_tmp_dis"                      offset="0x8.5"    size="0x0.1" access="RW" descr="" />
	<field name="l1_fw_cap_adv"                   offset="0x8.8"    size="0x0.1" access="RW" descr="" />
	<field name="l0i_rx_cap_adv"                  offset="0x8.16"   size="0x0.1" access="RO" descr="" />
	<field name="l0i_rx_req_en"                   offset="0x8.17"   size="0x0.1" access="RO" descr="" />
	<field name="l0i_tx_cap_adv"                  offset="0x8.18"   size="0x0.1" access="RW" descr="" />
	<field name="l0i_tx_req_en"                   offset="0x8.19"   size="0x0.1" access="RO" descr="" />
	<field name="l0i_all_queues_are_import"       offset="0x8.20"   size="0x0.1" access="RW" descr="" />
	<field name="l0i_tx_tmp_dis"                  offset="0x8.21"   size="0x0.1" access="RW" descr="" />
	<field name="hp_queues_bitmap"                offset="0x10.0"   size="0x4.0" access="RW" descr="" />
	<field name="l1_hw_active_time"               offset="0x18.0"   size="0x0.10" access="RW" descr="" />
	<field name="l1_hw_inactive_time"             offset="0x1c.0"   size="0x0.10" access="RW" descr="" />
	<field name="l0i_hw_inactive_time"            offset="0x1c.16"  size="0x0.10" access="RW" descr="" />
	<field name="qem"                             offset="0x20.24"  size="0x14.0" access="RW" high_bound="19" low_bound="0" descr="" />
</node>

<node name="ppsld_ext"                            size="0x14.0" attr_required_tlvs="index:s" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="fw_mode"                         offset="0x4.0"    size="0x0.3" access="RW" descr="" />
	<field name="trigger"                         offset="0x8.0"    size="0x0.1" access="OP" descr="" />
	<field name="ehld"                            offset="0xc.0"    size="0x0.2" access="RO" descr="" />
	<field name="fw_idle_window_time"             offset="0x10.0"   size="0x0.8" access="RW" descr="" />
	<field name="fw_desire_window_time"           offset="0x10.16"  size="0x0.8" access="RW" descr="" />
</node>

<node name="ppsls_ext"                            size="0x8.0" attr_required_tlvs="index:s" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="l1_fw_mode_cap"                  offset="0x4.16"   size="0x0.1" access="RO" descr="" />
	<field name="l1_cap"                          offset="0x4.18"   size="0x0.1" access="RO" descr="" />
	<field name="l0i_neg_rx_status"               offset="0x4.19"   size="0x0.1" access="RO" descr="" />
	<field name="l0i_neg_tx_status"               offset="0x4.20"   size="0x0.1" access="RO" descr="" />
	<field name="fw_mode_remote"                  offset="0x4.27"   size="0x0.2" access="RO" descr="" />
	<field name="fw_mode_act"                     offset="0x4.29"   size="0x0.1" access="RO" descr="" />
	<field name="fw_mode_neg_status"              offset="0x4.30"   size="0x0.1" access="RO" descr="" />
	<field name="l1_neg_status"                   offset="0x4.31"   size="0x0.1" access="RO" descr="" />
</node>

<node name="pptb_reg_ext"                         size="0xc.0" descr="" >
	<field name="pm"                              offset="0x0.0"    size="0x0.8" access="WO" descr="" />
	<field name="um"                              offset="0x0.8"    size="0x0.1" access="WO" descr="" />
	<field name="cm"                              offset="0x0.9"    size="0x0.1" access="WO" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="mm"                              offset="0x0.28"   size="0x0.2" access="INDEX" descr="" />
	<field name="prio0buff"                       offset="0x4.0"    size="0x0.4" access="RW" descr="" />
	<field name="prio1buff"                       offset="0x4.4"    size="0x0.4" access="RW" descr="" />
	<field name="prio2buff"                       offset="0x4.8"    size="0x0.4" access="RW" descr="" />
	<field name="prio3buff"                       offset="0x4.12"   size="0x0.4" access="RW" descr="" />
	<field name="prio4buff"                       offset="0x4.16"   size="0x0.4" access="RW" descr="" />
	<field name="prio5buff"                       offset="0x4.20"   size="0x0.4" access="RW" descr="" />
	<field name="prio6buff"                       offset="0x4.24"   size="0x0.4" access="RW" descr="" />
	<field name="prio7buff"                       offset="0x4.28"   size="0x0.4" access="RW" descr="" />
	<field name="untagged_buff"                   offset="0x8.0"    size="0x0.4" access="RW" descr="" />
	<field name="ctrl_buff"                       offset="0x8.4"    size="0x0.4" access="RW" descr="" />
	<field name="pm_msb"                          offset="0x8.24"   size="0x0.8" access="WO" descr="" />
</node>

<node name="pptt_reg_ext"                         size="0x1c.0" attr_required_tlvs="index:s" descr="" >
	<field name="le"                              offset="0x0.0"    size="0x0.1" access="OP" descr="" />
	<field name="ls"                              offset="0x0.1"    size="0x0.1" access="RO" descr="" />
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" descr="" />
	<field name="lane"                            offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="sw_c"                            offset="0x0.24"   size="0x0.1" access="RO" descr="" />
	<field name="sw"                              offset="0x0.25"   size="0x0.1" access="RW" descr="" />
	<field name="dm_ig"                           offset="0x0.26"   size="0x0.1" access="OP" descr="" />
	<field name="p_c"                             offset="0x0.27"   size="0x0.1" access="RO" descr="" />
	<field name="p"                               offset="0x0.28"   size="0x0.1" access="RW" descr="" />
	<field name="e"                               offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="prbs_modes_cap"                  offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="modulation"                      offset="0x8.0"    size="0x0.4" access="RW" descr="" />
	<field name="otf_ch_cap"                      offset="0x8.15"   size="0x0.1" access="RO" descr="" />
	<field name="mode_b_idx"                      offset="0x8.22"   size="0x0.2" access="INDEX" enum="mode_a=0x0,mode_b=0x1,mode_b_loopback=0x2" descr="" />
	<field name="prbs_mode_admin"                 offset="0x8.24"   size="0x0.8" access="RW" descr="" />
	<field name="lane_rate_cap_ext"               offset="0xc.1"    size="0x0.15" access="RO" descr="" />
	<field name="lane_rate_cap"                   offset="0xc.16"   size="0x0.16" access="RO" descr="" />
	<field name="lane_rate_admin"                 offset="0x10.16"  size="0x0.16" access="RW" descr="" />
</node>

<node name="ppwcc_ext"                            size="0x20.0" descr="" >
	<field name="profile_index"                   offset="0x0.0"    size="0x0.8" access="INDEX" descr="" />
	<field name="polling_interval"                offset="0x0.16"   size="0x0.16" access="RW" descr="" />
	<field name="cnt_bitmask"                     offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="detect_num"                      offset="0x4.16"   size="0x0.4" access="RW" descr="" />
	<field name="pause_dura_thr"                  offset="0x10.0"   size="0x4.0" access="RW" descr="" />
	<field name="tx_frame_thr"                    offset="0x14.0"   size="0x0.4" access="RW" descr="" />
	<field name="transmit_queue_thr"              offset="0x18.0"   size="0x4.0" access="RW" descr="" />
	<field name="tx_octets_thr"                   offset="0x1c.0"   size="0x0.4" access="RW" descr="" />
</node>

<node name="ppwdc_ext"                            size="0xc.0" descr="" >
	<field name="profile_index"                   offset="0x0.0"    size="0x0.8" access="OP" descr="" />
	<field name="clr"                             offset="0x0.31"   size="0x0.1" access="INDEX" descr="" />
	<field name="num_detections"                  offset="0x8.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="ppwe_ext"                             size="0xc.0" descr="" >
	<field name="num_rec"                         offset="0x0.0"    size="0x0.12" access="RO" descr="" />
	<field name="record"                          offset="0x8.0"    size="0x4.0" subnode="ppwpt_pfc_wd_record_ext" access="RW" high_bound="VARIABLE" low_bound="0" descr="" />
</node>

<node name="ppwpt_ext"                            size="0x410.0" descr="" >
	<field name="profile_index"                   offset="0x0.0"    size="0x0.8" access="INDEX" descr="" />
	<field name="num_records"                     offset="0x4.0"    size="0x0.9" access="RW" descr="" />
	<field name="cmd"                             offset="0x4.16"   size="0x0.2" access="OP" enum="set=0x0,update=0x1,clear=0x2" descr="" />
	<field name="pfc_wd_record"                   offset="0x10.0"   size="0x400.0" subnode="ppwpt_pfc_wd_record_ext" access="RW" high_bound="255" low_bound="0" descr="" />
</node>

<node name="ppwpt_pfc_wd_record_ext"              size="0x4.0" descr="" >
	<field name="tc_bitmask"                      offset="0x0.0"    size="0x0.16" access="RW" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.16" access="RW" descr="" />
</node>

<node name="prei_reg_ext"                         size="0x18.0" attr_required_tlvs="index:s,index:m" descr="" >
	<field name="status"                          offset="0x0.0"    size="0x0.4" access="RO" descr="" />
	<field name="time_res"                        offset="0x0.4"    size="0x0.2" access="OP" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="version"                         offset="0x0.24"   size="0x0.4" access="RO" descr="" />
	<field name="lm_cap"                          offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="error_type_admin"                offset="0x4.0"    size="0x0.8" access="RW" enum="mixer_offset_ctrl_set=0x1,serdes_rx_reset=0x20" descr="" />
	<field name="error_type_cap"                  offset="0x4.8"    size="0x0.8" access="RO" enum="mixer_offset_ctrl=0x1,serdes_rx_reset=0x20" descr="" />
	<field name="error_type_oper"                 offset="0x4.24"   size="0x0.4" access="RO" descr="" />
	<field name="lane_mask"                       offset="0x8.0"    size="0x0.8" access="RW" descr="" />
	<field name="error_injection_time"            offset="0x8.12"   size="0x0.16" access="RW" descr="" />
</node>

<node name="prod_3nm_serdes_gen_7p5_ext"          size="0x48.0" descr="" >
	<field name="ob_bad_stat"                     offset="0x0.0"    size="0x0.16" access="RO" enum="tap0_is_out_of_range=0x1,tap1_is_out_of_range=0x2,tap2_is_out_of_range=0x4,tap3_is_out_of_range=0x8,tap4_is_out_of_range=0x10,tap5_is_out_of_range=0x20,tap6_is_out_of_range=0x40,tap7_is_out_of_range=0x80,tap8_is_out_of_range=0x100,tap9_is_out_of_range=0x200,tap10_is_out_of_range=0x400,tap11_is_out_of_range=0x800,sum_of_taps_is_out_of_range=0x1000" descr="" />
	<field name="status_invalid_reason"           offset="0x0.16"   size="0x0.4" access="RO" enum="n_a=0x0,tx_disabled=0x1,pending_lt=0x2,non_linear_settings=0x3" descr="" />
	<field name="mode_b_idx"                      offset="0x0.23"   size="0x0.1" access="RO" enum="mode_a=0x0,mode_b=0x1" descr="" />
	<field name="lt_preset_sel"                   offset="0x0.24"   size="0x0.3" access="RW" descr="" />
	<field name="vs_peer_db"                      offset="0x0.28"   size="0x0.2" access="RW" descr="" />
	<field name="lt_preset_sel_cap"               offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="no_db_set"                       offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="tap0"                            offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="tap1"                            offset="0x4.8"    size="0x0.8" access="RW" descr="" />
	<field name="tap2"                            offset="0x4.16"   size="0x0.8" access="RW" descr="" />
	<field name="tap3"                            offset="0x4.24"   size="0x0.8" access="RW" descr="" />
	<field name="tap4"                            offset="0x8.0"    size="0x0.8" access="RW" descr="" />
	<field name="tap5"                            offset="0x8.8"    size="0x0.8" access="RW" descr="" />
</node>

<node name="prtl_reg_ext"                         size="0x20.0" attr_required_tlvs="index:s" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" enum="Local_port_number=0x0,IB_port_number=0x1,Out_of_band=0x3" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="rtt_support"                     offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="latency_accuracy"                offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="latency_res"                     offset="0x4.16"   size="0x0.4" access="RO" descr="" />
	<field name="local_phy_latency"               offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="local_mod_dp_latency"            offset="0xc.0"    size="0x0.16" access="RO" descr="" />
	<field name="round_trip_latency"              offset="0x10.0"   size="0x0.24" access="RO" descr="" />
</node>

<node name="prtsr_ext"                            size="0x10.0" descr="" >
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="gl"                              offset="0x0.28"   size="0x0.1" access="INDEX" descr="" />
	<field name="prio_bitmask"                    offset="0x4.0"    size="0x0.16" access="RW" descr="" />
	<field name="ts"                              offset="0x8.0"    size="0x0.2" access="RW" descr="" />
	<field name="cycle_time"                      offset="0xc.0"    size="0x0.6" access="RW" descr="" />
</node>

<node name="ptasv2_7nm_ext"                       size="0x44.0" descr="" >
	<field name="max_recovery_events"             offset="0x10.0"   size="0x0.8" access="RW" descr="" />
	<field name="lt_ext_neg_type"                 offset="0x10.16"  size="0x0.2" access="RW" descr="" />
	<field name="kr_extra_tune_fine_srch_cap"     offset="0x10.26"  size="0x0.1" access="RO" descr="" />
	<field name="ber_cnt_mlsd_dis_cap"            offset="0x10.27"  size="0x0.1" access="RO" descr="" />
	<field name="ber_target_cap"                  offset="0x10.28"  size="0x0.1" access="RO" descr="" />
	<field name="lt_ext_timeout_cap"              offset="0x10.29"  size="0x0.1" access="RO" descr="" />
	<field name="prbs_type_cap"                   offset="0x10.30"  size="0x0.1" access="RO" descr="" />
	<field name="iterations_cap"                  offset="0x10.31"  size="0x0.1" access="RO" descr="" />
	<field name="lt_ext_timeout_admin"            offset="0x14.0"   size="0x0.8" access="RW" descr="" />
	<field name="prbs_type_admin"                 offset="0x14.8"   size="0x0.2" access="RW" descr="" />
	<field name="ber_cnt_mlsd_dis"                offset="0x14.10"  size="0x0.1" access="RW" descr="" />
	<field name="kr_extra_tune_fine_srch_en"      offset="0x14.11"  size="0x0.1" access="RW" descr="" />
	<field name="num_of_iter_admin"               offset="0x14.16"  size="0x0.4" access="RW" descr="" />
	<field name="iter_time_admin"                 offset="0x14.22"  size="0x0.10" access="RW" descr="" />
	<field name="ber_target_coef_admin"           offset="0x18.0"   size="0x0.4" access="RW" descr="" />
	<field name="ber_target_magnitude_admin"      offset="0x18.8"   size="0x0.8" access="RW" descr="" />
	<field name="lt_ext_timeout_oper"             offset="0x1c.0"   size="0x0.8" access="RO" descr="" />
	<field name="prbs_type_oper"                  offset="0x1c.8"   size="0x0.2" access="RO" descr="" />
	<field name="num_of_iter_oper"                offset="0x1c.16"  size="0x0.4" access="RO" descr="" />
	<field name="iter_time_oper"                  offset="0x1c.22"  size="0x0.10" access="RO" descr="" />
	<field name="ber_target_coef_oper"            offset="0x20.0"   size="0x0.4" access="RO" descr="" />
	<field name="ber_target_magnitude_oper"       offset="0x20.8"   size="0x0.8" access="RO" descr="" />
	<field name="fec_measure_cap"                 offset="0x34.13"  size="0x0.1" access="RO" descr="" />
	<field name="max_fec_measure_retry_count"     offset="0x34.16"  size="0x0.6" access="RW" descr="" />
	<field name="fec_measure_retry_count"         offset="0x34.24"  size="0x0.6" access="RO" descr="" />
	<field name="fec_measure_time"                offset="0x38.16"  size="0x0.10" access="RW" descr="" />
	<field name="fec_measure_en"                  offset="0x38.30"  size="0x0.2" access="RW" enum="FW_default=0x0,Enable_fec_measure_after_lt=0x1,Disable_fec_measure_after_lt=0x2" descr="" />
	<field name="fec_measure_force_neg"           offset="0x3c.0"   size="0x0.2" access="RW" descr="" />
	<field name="max_fec_measure_retry_count_oper" offset="0x3c.4"  size="0x0.6" access="RO" descr="" />
	<field name="fec_measure_fail_action"         offset="0x3c.10"  size="0x0.2" access="RW" descr="" />
	<field name="fec_measure_fail_action_oper"    offset="0x3c.13"  size="0x0.2" access="RO" descr="" />
	<field name="fec_measure_time_oper"           offset="0x3c.16"  size="0x0.10" access="RO" descr="" />
	<field name="fec_measure_oper"                offset="0x3c.30"  size="0x0.1" access="RO" descr="" />
</node>

<node name="ptasv2_reg_ext"                       size="0x4c.0" attr_required_tlvs="index:s" descr="" >
	<field name="xdr_lt_cap"                      offset="0x0.4"    size="0x0.1" access="RO" descr="" />
	<field name="ib_cfg_delaytimeout_cap"         offset="0x0.10"   size="0x0.1" access="RO" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="version"                         offset="0x0.24"   size="0x0.4" access="RO" enum="products_7nm=0x4,products_5nm=0x5,products_3nm=0x6" descr="" />
	<field name="page_select"                     offset="0x0.29"   size="0x0.3" access="INDEX" enum="phy_tuning_algorithm_settings=0x0,apsu_control_settings=0x1,prbs_seeds_settings=0x2" descr="" />
	<field name="xdr_lt_c2c_en"                   offset="0x4.0"    size="0x0.2" access="RW" descr="" />
	<field name="xdr_lt_c2m_en"                   offset="0x4.2"    size="0x0.2" access="RW" descr="" />
	<field name="lf_squelch_pol_cap"              offset="0x4.12"   size="0x0.1" access="RO" descr="" />
	<field name="lf_squelch_pol_admin"            offset="0x4.13"   size="0x0.2" access="RW" descr="" />
	<field name="page_cap"                        offset="0x4.18"   size="0x0.6" access="RO" descr="" />
	<field name="kr_ext_oper"                     offset="0x4.24"   size="0x0.2" access="RO" descr="" />
	<field name="kr_ext_req"                      offset="0x4.29"   size="0x0.2" access="RW" enum="Disable_kr_ext=0x1,Enable_kr_ext_in_async_mode=0x2" descr="" />
	<field name="kr_ext_cap"                      offset="0x4.31"   size="0x0.1" access="RO" descr="" />
	<field name="page_data"                       offset="0x8.0"    size="0x44.0" subnode="ptasv2_reg_page_data_auto_ext" access="RW" condition="$(parent).version" descr="" />
</node>

<node name="ptasv2_reg_page_data_auto_ext"        size="0x44.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="ef_ptasv2_3nm_apsu_ctrl_v1_ext"  offset="0x0.0"    size="0x18.0" subnode="ef_ptasv2_3nm_apsu_ctrl_v1_ext" access="RW" condition="($(parent).page_select == apsu_control_settings) &amp; (($(parent).version == products_5nm) | ($(parent).version == products_3nm))" descr="" />
	<field name="ef_ptasv2_3nm_prbs_v1_ext"       offset="0x0.0"    size="0x30.0" subnode="ef_ptasv2_3nm_prbs_v1_ext" access="RW" condition="($(parent).page_select == prbs_seeds_settings) &amp; (($(parent).version == products_5nm) | ($(parent).version == products_3nm))" descr="" />
	<field name="ptasv2_7nm_ext"                  offset="0x0.0"    size="0x44.0" subnode="ptasv2_7nm_ext" access="RW" condition="($(parent).page_select == phy_tuning_algorithm_settings) &amp; (($(parent).version == products_7nm) | ($(parent).version == products_5nm))" descr="" />
</node>

<node name="pter_phy_page_reg_ext"                size="0x1c.0" descr="" >
	<field name="error_type_admin"                offset="0x0.0"    size="0x0.8" access="RW" enum="No_Error=0x0,Raw_BER=0x1,Effective_BER=0x2,Symbol_errors=0x4" descr="" />
	<field name="error_type_cap"                  offset="0x0.8"    size="0x0.8" access="RO" enum="Raw_BER=0x1,Effective_BER=0x2,Symbol_errors=0x4" descr="" />
	<field name="error_type_oper"                 offset="0x0.24"   size="0x0.4" access="RO" descr="" />
	<field name="ber_exp"                         offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="ber_mantissa"                    offset="0x4.8"    size="0x0.4" access="RW" descr="" />
	<field name="error_injection_time"            offset="0x4.12"   size="0x0.16" access="RW" descr="" />
</node>

<node name="pter_port_page_reg_ext"               size="0x1c.0" descr="" >
	<field name="error_type_admin"                offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="error_type_cap"                  offset="0x0.8"    size="0x0.8" access="RO" descr="" />
	<field name="error_count"                     offset="0x4.12"   size="0x0.5" access="RW" descr="" />
</node>

<node name="pter_reg_ext"                         size="0x20.0" attr_required_tlvs="index:s" descr="" >
	<field name="status"                          offset="0x0.0"    size="0x0.4" access="RO" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="error_page"                      offset="0x0.24"   size="0x0.4" access="INDEX" enum="Injection_of_Phy_Errors=0x0,Injection_of_Port_Errors=0x1" descr="" />
	<field name="page_data"                       offset="0x4.0"    size="0x1c.0" subnode="pter_reg_page_data_auto_ext" access="RW" union_selector="$(parent).error_page" descr="" />
</node>

<node name="pter_reg_page_data_auto_ext"          size="0x1c.0" attr_is_union="1" descr="" >
	<field name="pter_phy_page_reg_ext"           offset="0x0.0"    size="0x1c.0" subnode="pter_phy_page_reg_ext" access="RW" selected_by="Injection_of_Phy_Errors" descr="" />
	<field name="pter_port_page_reg_ext"          offset="0x0.0"    size="0x1c.0" subnode="pter_port_page_reg_ext" access="RW" selected_by="Injection_of_Port_Errors" descr="" />
</node>

<node name="ptsb_ext"                             size="0x20.0" descr="" >
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="sl"                              offset="0x4.0"    size="0x0.4" access="INDEX" descr="" />
	<field name="vc"                              offset="0x4.4"    size="0x0.4" access="INDEX" descr="" />
	<field name="pipe"                            offset="0x4.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="type"                            offset="0x4.12"   size="0x0.4" access="INDEX" descr="" />
	<field name="burst_send"                      offset="0x8.0"    size="0x0.10" access="OP" descr="" />
</node>

<node name="ptsr_ext"                             size="0x20.0" descr="" >
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="ts"                              offset="0x4.0"    size="0x0.1" access="RW" descr="" />
</node>

<node name="ptys_ext_proto_ib_admin_ext"          size="0x4.0" descr="" >
	<field name="ext_proto_ib"                    offset="0x0.0"    size="0x4.0" access="RW" enum="SDR_1x=0x1,SDR_2x=0x2,SDR_4x=0x4,FDR_4x=0x1000,EDR_2x=0x4000,EDR_4x=0x8000,HDR_1x=0x10000,HDR_2x=0x20000,HDR_4x=0x40000,NDR_1x=0x100000,NDR_2x=0x200000,NDR_4x=0x400000,XDR_1x=0x1000000,XDR_2x=0x2000000,XDR_4x=0x4000000" descr="" />
</node>

<node name="ptys_ext_proto_ib_cap_oper_ext"       size="0x4.0" descr="" >
	<field name="ext_proto_ib"                    offset="0x0.0"    size="0x4.0" access="RO" enum="SDR_1x=0x1,SDR_2x=0x2,SDR_4x=0x4,FDR_4x=0x1000,EDR_2x=0x4000,EDR_4x=0x8000,HDR_1x=0x10000,HDR_2x=0x20000,HDR_4x=0x40000,NDR_1x=0x100000,NDR_2x=0x200000,NDR_4x=0x400000,XDR_1x=0x1000000,XDR_2x=0x2000000,XDR_4x=0x4000000" descr="" />
</node>

<node name="ptys_ext_proto_nvlink_admin_ext"      size="0x4.0" descr="" >
	<field name="ext_proto_nvlink"                offset="0x0.0"    size="0x4.0" access="RW" descr="" />
</node>

<node name="ptys_ext_proto_nvlink_cap_oper_ext"   size="0x4.0" descr="" >
	<field name="ext_proto_nvlink"                offset="0x0.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="ptys_reg_ext"                         size="0x44.0" attr_required_tlvs="index:s" descr="" >
	<field name="proto_mask"                      offset="0x0.0"    size="0x0.3" access="INDEX" enum="InfiniBand=0x1,NVLink=0x2,Ethernet=0x4" descr="" />
	<field name="transmit_allowed"                offset="0x0.3"    size="0x0.1" access="RW" enum="transmit_not_allowed=0x0,transmit_allowed=0x1" descr="" />
	<field name="port_type"                       offset="0x0.8"    size="0x0.4" access="INDEX" enum="Network_Port=0x0,Near_End_Port=0x1,Internal_IC_Port=0x2,Far_End_Port=0x3" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="tx_ready_e"                      offset="0x0.26"   size="0x0.2" access="RW" descr="" />
	<field name="ee_tx_ready"                     offset="0x0.28"   size="0x0.1" access="WO" descr="" />
	<field name="an_disable_cap"                  offset="0x0.29"   size="0x0.1" access="RO" descr="" />
	<field name="an_disable_admin"                offset="0x0.30"   size="0x0.1" access="RW" descr="" />
	<field name="data_rate_oper"                  offset="0x4.0"    size="0x0.16" access="RO" descr="" />
	<field name="max_port_rate"                   offset="0x4.16"   size="0x0.12" access="RO" descr="" />
	<field name="an_status"                       offset="0x4.28"   size="0x0.4" access="RO" enum="Status_is_unavailable=0x0,AN_completed_successfully=0x1,AN_performed_but_failed=0x2,AN_was_not_performed_link_is_up=0x3,AN_was_not_performed_link_is_down=0x4" descr="" />
	<field name="ext_eth_proto_capability"        offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="eth_proto_capability"            offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="ib_proto_capability"             offset="0x10.0"   size="0x0.16" access="RO" enum="SDR=0x1,DDR=0x2,QDR=0x4,FDR10=0x8,FDR=0x10,EDR=0x20,HDR=0x40,NDR=0x80,XDR=0x100" descr="" />
	<field name="ib_link_width_capability"        offset="0x10.16"  size="0x0.16" access="RO" descr="" />
	<field name="ext_eth_proto_admin"             offset="0x14.0"   size="0x4.0" access="RW" descr="" />
	<field name="eth_proto_admin"                 offset="0x18.0"   size="0x4.0" access="RW" descr="" />
	<field name="ib_proto_admin"                  offset="0x1c.0"   size="0x0.16" access="RW" descr="" />
	<field name="ib_link_width_admin"             offset="0x1c.16"  size="0x0.16" access="RW" descr="" />
	<field name="ext_eth_proto_oper"              offset="0x20.0"   size="0x4.0" access="RO" descr="" />
	<field name="eth_proto_oper"                  offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="ib_proto_oper"                   offset="0x28.0"   size="0x0.16" access="RO" descr="" />
	<field name="ib_link_width_oper"              offset="0x28.16"  size="0x0.16" access="RO" descr="" />
	<field name="connector_type"                  offset="0x2c.0"   size="0x0.4" access="RO" enum="No_connector_or_unknown=0x0,PORT_NONE=0x1,PORT_TP=0x2,PORT_AUI=0x3,PORT_BNC=0x4,PORT_MII=0x5,PORT_FIBRE=0x6,PORT_DA=0x7,PORT_OTHER=0x8" descr="" />
	<field name="lane_rate_oper"                  offset="0x2c.4"   size="0x0.20" access="RO" descr="" />
	<field name="xdr_2x_slow_active"              offset="0x2c.24"  size="0x0.1" access="RO" descr="" />
	<field name="xdr_2x_slow_admin"               offset="0x2c.25"  size="0x0.1" access="RW" descr="" />
	<field name="force_lt_frames_admin"           offset="0x2c.28"  size="0x0.2" access="RW" descr="" />
	<field name="force_lt_frames_cap"             offset="0x2c.30"  size="0x0.1" access="RO" descr="" />
	<field name="xdr_2x_slow_cap"                 offset="0x2c.31"  size="0x0.1" access="RO" descr="" />
	<field name="ext_ib_proto_cap"                offset="0x38.0"   size="0x4.0" subnode="ptys_reg_ext_ib_proto_cap_auto_ext" access="RO" union_selector="$(parent).proto_mask" descr="" />
	<field name="ext_ib_proto_admin"              offset="0x3c.0"   size="0x4.0" subnode="ptys_reg_ext_ib_proto_admin_auto_ext" access="RW" union_selector="$(parent).proto_mask" descr="" />
	<field name="ext_ib_proto_oper"               offset="0x40.0"   size="0x4.0" subnode="ptys_reg_ext_ib_proto_oper_auto_ext" access="RO" union_selector="$(parent).proto_mask" descr="" />
</node>

<node name="ptys_reg_ext_ib_proto_admin_auto_ext" size="0x4.0" attr_is_union="1" descr="" >
	<field name="ptys_ext_proto_ib_admin_ext"     offset="0x0.0"    size="0x4.0" subnode="ptys_ext_proto_ib_admin_ext" access="RW" selected_by="InfiniBand" descr="" />
	<field name="ptys_ext_proto_nvlink_admin_ext" offset="0x0.0"    size="0x4.0" subnode="ptys_ext_proto_nvlink_admin_ext" access="RW" selected_by="NVLink" descr="" />
</node>

<node name="ptys_reg_ext_ib_proto_cap_auto_ext"   size="0x4.0" attr_is_union="1" descr="" >
	<field name="ptys_ext_proto_ib_cap_oper_ext"  offset="0x0.0"    size="0x4.0" subnode="ptys_ext_proto_ib_cap_oper_ext" access="RW" selected_by="InfiniBand" descr="" />
	<field name="ptys_ext_proto_nvlink_cap_oper_ext" offset="0x0.0" size="0x4.0" subnode="ptys_ext_proto_nvlink_cap_oper_ext" access="RW" selected_by="NVLink" descr="" />
</node>

<node name="ptys_reg_ext_ib_proto_oper_auto_ext"  size="0x4.0" attr_is_union="1" descr="" >
	<field name="ptys_ext_proto_ib_cap_oper_ext"  offset="0x0.0"    size="0x4.0" subnode="ptys_ext_proto_ib_cap_oper_ext" access="RW" selected_by="InfiniBand" descr="" />
	<field name="ptys_ext_proto_nvlink_cap_oper_ext" offset="0x0.0" size="0x4.0" subnode="ptys_ext_proto_nvlink_cap_oper_ext" access="RW" selected_by="NVLink" descr="" />
</node>

<node name="pude_reg_ext"                         size="0x10.0" attr_required_tlvs="index:s" descr="" >
	<field name="oper_status"                     offset="0x0.0"    size="0x0.4" access="RO" descr="" />
	<field name="admin_status"                    offset="0x0.8"    size="0x0.4" access="RO" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="swid"                            offset="0x0.24"   size="0x0.8" access="INDEX" descr="" />
	<field name="nmx_adminstate_status"           offset="0x4.0"    size="0x0.3" access="RO" enum="NA=0x0,Up=0x1,Down=0x2,Diag=0x3" descr="" />
	<field name="physical_state_status"           offset="0x4.4"    size="0x0.4" access="RO" enum="N_A=0x0,Sleep=0x1,Polling=0x2,Disabled=0x3,PortConfigurationTraining=0x4,LinkUp=0x5,LinkErrorRecovery=0x6" descr="" />
	<field name="down_intent"                     offset="0x4.8"    size="0x0.4" access="RO" enum="Unknown=0x0,intentional=0x1,unintentional=0x2" descr="" />
	<field name="logical_state_status"            offset="0x4.16"   size="0x0.3" access="RO" descr="" />
	<field name="recoverable_down"                offset="0x4.19"   size="0x0.1" access="RO" descr="" />
	<field name="phy_force_linkup_mode"           offset="0x4.20"   size="0x0.1" access="RO" descr="" />
	<field name="local_reason_opcode"             offset="0x4.24"   size="0x0.8" access="RO" enum="No_link_down_indication=0x0,Unknown_reason=0x1,Hi_BER=0x2,Block_Lock_loss=0x3,Alignment_loss=0x4,FEC_sync_loss=0x5,PLL_lock_loss=0x6,FIFO_overflow=0x7,false_SKIP_condition=0x8,Minor_Error_threshold_exceeded=0x9,Physical_layer_retransmission_timeout=0xa,Heartbeat_errors=0xb,Link_Layer_credit_monitoring_watchdog=0xc,Link_Layer_integrity_threshold_exceeded=0xd,Link_Layer_buffer_overrun=0xe,Down_by_outband_command_with_healthy_link=0xf,Down_by_outband_command_for_link_with_hi_ber=0x10,Down_by_inband_command_with_healthy_link=0x11,Down_by_inband_command_for_link_with_hi_ber=0x12,Down_by_verification_GW=0x13,Received_Remote_Fault=0x14,Received_TS1=0x15,Down_by_management_command=0x16,Cable_was_unplugged=0x17,Cable_access_issue=0x18,Cable_Thermal_shutdown=0x19,Current_issue=0x1a,Power_budget=0x1b,Fast_recovery_raw_ber=0x1c,Fast_recovery_effective_ber=0x1d,Fast_recovery_symbol_ber=0x1e,Fast_recovery_credit_watchdog=0x1f,Peer_side_down_to_sleep_state=0x20,Peer_side_down_to_disable_state=0x21,Peer_side_down_to_disable_and_port_lock=0x22,Peer_side_down_due_to_thermal_event=0x23,Peer_side_down_due_to_force_event=0x24,Peer_side_down_due_to_reset_event=0x25,Reset_no_power_cycle=0x26,Fast_recovery_tx_plr_trigger=0x27,Down_due_to_HW_force_event=0x28,Down_due_to_thermal_event=0x29,L1_exit_failure=0x2a,too_many_link_error_recoveries=0x2b,Down_due_to_contain_mode=0x2c,BW_loss_threshold_exceeded=0x2d,ELS_laser_fault=0x2e,Hi_SER=0x2f,down_by_nmx_adminstate_cmd=0x30,flua_ber_below_threshold_in_guard_time=0x31,Received_Local_Fault=0x32,Received_Link_Interruption=0x33,command_triggered_recovery=0x35,Recovery_BW_loss_threshold_exceeded=0x3a,Peer_side_down_due_to_contain_mode=0x3b,module_unexpected_reset_or_low_power=0x3c,Down_due_to_contain_mode_rx=0x3d,Down_due_to_contain_mode_tx=0x3e,serdes_uphy_fatal_indication=0x40,serdes_ophy_fatal_indication=0x41" descr="" />
</node>

<node name="pvlc_reg_ext"                         size="0x10.0" descr="" >
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="vl_hw_cap"                       offset="0x4.0"    size="0x0.4" access="RO" descr="" />
	<field name="vl_admin"                        offset="0x8.0"    size="0x0.4" access="RW" descr="" />
	<field name="vl_operational"                  offset="0xc.0"    size="0x0.4" access="RO" descr="" />
</node>

<node name="reg_return_status_ext"                size="0x4.0" descr="" >
	<field name="reg_id"                          offset="0x0.0"    size="0x0.16" access="RO" descr="" />
	<field name="return_status"                   offset="0x0.24"   size="0x0.7" access="RO" descr="" />
</node>

<node name="resource_dump_ext"                    size="0xc8.0" descr="" >
	<field name="segment_type"                    offset="0x0.0"    size="0x0.16" access="INDEX" descr="" />
	<field name="seq_num"                         offset="0x0.16"   size="0x0.4" access="INDEX" descr="" />
	<field name="vhca_id_valid"                   offset="0x0.29"   size="0x0.1" access="WO" descr="" />
	<field name="inline_dump"                     offset="0x0.30"   size="0x0.1" access="OP" descr="" />
	<field name="more_dump"                       offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="vhca_id"                         offset="0x4.0"    size="0x0.16" access="WO" descr="" />
	<field name="index1"                          offset="0x8.0"    size="0x4.0" access="INDEX" descr="" />
	<field name="index2"                          offset="0xc.0"    size="0x4.0" access="INDEX" descr="" />
	<field name="num_of_obj2"                     offset="0x10.0"   size="0x0.16" access="INDEX" descr="" />
	<field name="num_of_obj1"                     offset="0x10.16"  size="0x0.16" access="INDEX" descr="" />
	<field name="device_opaque"                   offset="0x18.0"   size="0x8.0" subnode="uint64" access="INDEX" descr="" />
	<field name="mkey"                            offset="0x20.0"   size="0x4.0" access="WO" descr="" />
	<field name="size"                            offset="0x24.0"   size="0x4.0" access="RO" descr="" />
	<field name="address"                         offset="0x28.0"   size="0x8.0" subnode="uint64" access="WO" descr="" />
	<field name="inline_data"                     offset="0x30.0"   size="0x98.0" access="RO" high_bound="37" low_bound="0" descr="" />
</node>

<node name="riscv_exception_ext"                  size="0xa0.0" descr="" >
	<field name="mepc"                            offset="0x0.0"    size="0x8.0" subnode="uint64" access="RO" descr="" />
	<field name="mcause"                          offset="0x8.0"    size="0x8.0" subnode="uint64" access="RO" descr="" />
	<field name="mtval"                           offset="0x10.0"   size="0x8.0" subnode="uint64" access="RO" descr="" />
</node>

<node name="rom_version_ext"                      size="0x4.0" descr="" >
	<field name="build"                           offset="0x0.0"    size="0x0.16" access="RO" descr="" />
	<field name="minor"                           offset="0x0.16"   size="0x0.8" access="RO" descr="" />
	<field name="major"                           offset="0x0.24"   size="0x0.8" access="RO" descr="" />
</node>

<node name="sllm_5nm_ext"                         size="0x2c.0" descr="" >
	<field name="peq_cap"                         offset="0x0.0"    size="0x0.1" access="RW" descr="" />
	<field name="is_peq_on"                       offset="0x0.2"    size="0x0.1" access="RO" descr="" />
	<field name="peq_interval_period"             offset="0x4.0"    size="0x0.12" access="RW" descr="" />
	<field name="peq_interval_period_oper"        offset="0x8.0"    size="0x0.12" access="RO" descr="" />
</node>

<node name="sllm_reg_ext"                         size="0x30.0" attr_required_tlvs="index:s" descr="" >
	<field name="c_db"                            offset="0x0.0"    size="0x0.1" access="OP" descr="" />
	<field name="br_lanes"                        offset="0x0.1"    size="0x0.1" access="WO" descr="" />
	<field name="br_lanes_cap"                    offset="0x0.2"    size="0x0.1" access="RO" descr="" />
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" enum="Network_Port=0x0,NearEnd_Port=0x1,Internal_IC_LR_Port=0x2,FarEnd_Port=0x3,USR_Main=0x4,USR_Tile=0x5" descr="" />
	<field name="lane"                            offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="version"                         offset="0x0.24"   size="0x0.4" access="RO" enum="prod_16nm=0x3,prod_7nm=0x4,prod_5nm=0x5,serdes_gen_8=0x6,prod_3nm_serdes_gen_7p5=0x7" descr="" />
	<field name="status"                          offset="0x0.28"   size="0x0.4" access="RO" descr="" />
	<field name="page_data"                       offset="0x4.0"    size="0x2c.0" subnode="sllm_reg_page_data_auto_ext" access="RO" condition="$(parent).port_type AND $(parent).version" descr="" />
</node>

<node name="sllm_reg_page_data_auto_ext"          size="0x2c.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="sllm_5nm_ext"                    offset="0x0.0"    size="0x2c.0" subnode="sllm_5nm_ext" access="RW" condition="(($(parent).port_type == Network_Port || $(parent).port_type == NearEnd_Port || $(parent).port_type == FarEnd_Port)) AND (($(parent).version == prod_5nm) OR $(parent).version == serdes_gen_8 OR $(parent).version == prod_3nm_serdes_gen_7p5)" descr="" />
</node>

<node name="slmtrd_reg_ext"                       size="0x10.0" attr_required_tlvs="index:s" descr="" >
	<field name="status"                          offset="0x0.0"    size="0x0.3" access="RO" enum="no_measurement_enabled=0x0,measurement_in_progress=0x1,measurement_done=0x2,measurement_error=0x3" descr="" />
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" descr="" />
	<field name="lane"                            offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.10" access="INDEX" descr="" />
	<field name="deallocate_memory"               offset="0x0.28"   size="0x0.1" access="WO" descr="" />
	<field name="mode_b_idx"                      offset="0x0.29"   size="0x0.1" access="RO" enum="mode_a=0x0,mode_b=0x1" descr="" />
	<field name="stop_measure"                    offset="0x0.30"   size="0x0.1" access="WO" descr="" />
	<field name="start_measure"                   offset="0x0.31"   size="0x0.1" access="WO" descr="" />
	<field name="trigger_type"                    offset="0x4.22"   size="0x0.5" access="INDEX" enum="SLPRR=0x0" descr="" />
	<field name="version"                         offset="0x4.28"   size="0x0.4" access="RO" enum="prod_5nm=0x5,serdes_gen_8=0x6,prod_3nm_serdes_gen_7p5=0x7,serdes_gen_7p2=0x8" descr="" />
</node>

<node name="slprr_Extended_read_7_1_ext"          size="0x58.0" descr="" >
	<field name="prr6_1"                          offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="prr2_m8"                         offset="0x0.7"    size="0x0.4" access="RO" descr="" />
	<field name="prr2_m9"                         offset="0x0.12"   size="0x0.3" access="RO" descr="" />
	<field name="prr1_2"                          offset="0x0.17"   size="0x0.5" access="RO" descr="" />
	<field name="prr1_1"                          offset="0x0.24"   size="0x0.2" access="RO" descr="" />
	<field name="prr1_0"                          offset="0x0.29"   size="0x0.3" access="RO" descr="" />
	<field name="prr2_m3"                         offset="0x4.3"    size="0x0.8" access="RO" descr="" />
	<field name="prr2_m2"                         offset="0x4.13"   size="0x0.8" access="RO" descr="" />
	<field name="prr2_m1"                         offset="0x4.23"   size="0x0.9" access="RO" descr="" />
	<field name="prr2_2"                          offset="0x8.0"    size="0x0.8" access="RO" descr="" />
	<field name="prr2_1"                          offset="0x8.9"    size="0x0.8" access="RO" descr="" />
	<field name="prr2_m5"                         offset="0x8.17"   size="0x0.7" access="RO" descr="" />
	<field name="prr2_m4"                         offset="0x8.24"   size="0x0.8" access="RO" descr="" />
	<field name="prr2_6"                          offset="0xc.1"    size="0x0.6" access="RO" descr="" />
	<field name="prr2_5"                          offset="0xc.8"    size="0x0.7" access="RO" descr="" />
	<field name="prr2_4"                          offset="0xc.17"   size="0x0.7" access="RO" descr="" />
	<field name="prr2_3"                          offset="0xc.25"   size="0x0.7" access="RO" descr="" />
	<field name="prr2_10"                         offset="0x10.2"   size="0x0.5" access="RO" descr="" />
	<field name="prr2_9"                          offset="0x10.9"   size="0x0.6" access="RO" descr="" />
	<field name="prr2_8"                          offset="0x10.18"  size="0x0.6" access="RO" descr="" />
	<field name="prr2_7"                          offset="0x10.26"  size="0x0.6" access="RO" descr="" />
	<field name="prr2_m7"                         offset="0x14.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr2_m6"                         offset="0x14.8"   size="0x0.7" access="RO" descr="" />
	<field name="prr2_12"                         offset="0x14.19"  size="0x0.5" access="RO" descr="" />
	<field name="prr2_11"                         offset="0x14.27"  size="0x0.5" access="RO" descr="" />
	<field name="prr3_5"                          offset="0x18.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr3_4"                          offset="0x18.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr3_3"                          offset="0x18.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_2"                          offset="0x18.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_1"                          offset="0x18.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_0"                          offset="0x18.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_11"                         offset="0x1c.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr3_10"                         offset="0x1c.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr3_9"                          offset="0x1c.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_8"                          offset="0x1c.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_7"                          offset="0x1c.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_6"                          offset="0x1c.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_17"                         offset="0x20.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr3_16"                         offset="0x20.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr3_15"                         offset="0x20.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_14"                         offset="0x20.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_13"                         offset="0x20.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_12"                         offset="0x20.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_23"                         offset="0x24.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr3_22"                         offset="0x24.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr3_21"                         offset="0x24.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_20"                         offset="0x24.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_19"                         offset="0x24.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_18"                         offset="0x24.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_29"                         offset="0x28.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr3_28"                         offset="0x28.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr3_27"                         offset="0x28.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_26"                         offset="0x28.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_25"                         offset="0x28.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_24"                         offset="0x28.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_31"                         offset="0x2c.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr3_30"                         offset="0x2c.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr4_0"                          offset="0x2c.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr4_1"                          offset="0x2c.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr4_2"                          offset="0x30.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr4_3"                          offset="0x30.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr4_4"                          offset="0x30.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr4_5"                          offset="0x34.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr4_6"                          offset="0x34.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr4_7"                          offset="0x34.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_0"                          offset="0x38.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_1"                          offset="0x3c.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr5_2"                          offset="0x3c.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_3"                          offset="0x3c.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_4"                          offset="0x40.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr5_5"                          offset="0x40.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_6"                          offset="0x40.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_7"                          offset="0x44.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr5_8"                          offset="0x44.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_9"                          offset="0x44.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_10"                         offset="0x48.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr5_11"                         offset="0x48.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_12"                         offset="0x48.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr6_0"                          offset="0x4c.0"   size="0x4.0" access="RO" descr="" />
	<field name="prr1_6"                          offset="0x54.0"   size="0x0.4" access="RO" descr="" />
	<field name="prr1_5"                          offset="0x54.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr1_4"                          offset="0x54.12"  size="0x0.4" access="RO" descr="" />
	<field name="prr1_3"                          offset="0x54.18"  size="0x0.4" access="RO" descr="" />
</node>

<node name="slprr_Extended_read_7_5_ext"          size="0x5c.0" descr="" >
	<field name="prr18_3"                         offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="prr18_2"                         offset="0x0.17"   size="0x0.5" access="RO" descr="" />
	<field name="prr18_1"                         offset="0x0.24"   size="0x0.2" access="RO" descr="" />
	<field name="prr18_0"                         offset="0x0.29"   size="0x0.3" access="RO" descr="" />
	<field name="prr12_m3"                        offset="0x4.3"    size="0x0.8" access="RO" descr="" />
	<field name="prr12_m2"                        offset="0x4.13"   size="0x0.8" access="RO" descr="" />
	<field name="prr12_m1"                        offset="0x4.23"   size="0x0.9" access="RO" descr="" />
	<field name="prr12_2"                         offset="0x8.0"    size="0x0.8" access="RO" descr="" />
	<field name="prr12_1"                         offset="0x8.9"    size="0x0.8" access="RO" descr="" />
	<field name="prr12_m5"                        offset="0x8.17"   size="0x0.7" access="RO" descr="" />
	<field name="prr12_m4"                        offset="0x8.24"   size="0x0.8" access="RO" descr="" />
	<field name="prr12_6"                         offset="0xc.1"    size="0x0.6" access="RO" descr="" />
	<field name="prr12_5"                         offset="0xc.8"    size="0x0.7" access="RO" descr="" />
	<field name="prr12_4"                         offset="0xc.17"   size="0x0.7" access="RO" descr="" />
	<field name="prr12_3"                         offset="0xc.25"   size="0x0.7" access="RO" descr="" />
	<field name="prr12_10"                        offset="0x10.2"   size="0x0.5" access="RO" descr="" />
	<field name="prr12_9"                         offset="0x10.9"   size="0x0.6" access="RO" descr="" />
	<field name="prr12_8"                         offset="0x10.18"  size="0x0.6" access="RO" descr="" />
	<field name="prr12_7"                         offset="0x10.26"  size="0x0.6" access="RO" descr="" />
	<field name="prr12_12"                        offset="0x14.19"  size="0x0.5" access="RO" descr="" />
	<field name="prr12_11"                        offset="0x14.27"  size="0x0.5" access="RO" descr="" />
	<field name="prr13_5"                         offset="0x18.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr13_4"                         offset="0x18.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr13_3"                         offset="0x18.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr13_2"                         offset="0x18.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr13_1"                         offset="0x18.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr13_0"                         offset="0x18.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr13_11"                        offset="0x1c.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr13_10"                        offset="0x1c.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr13_9"                         offset="0x1c.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr13_8"                         offset="0x1c.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr13_7"                         offset="0x1c.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr13_6"                         offset="0x1c.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr13_17"                        offset="0x20.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr13_16"                        offset="0x20.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr13_15"                        offset="0x20.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr13_14"                        offset="0x20.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr13_13"                        offset="0x20.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr13_12"                        offset="0x20.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr13_23"                        offset="0x24.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr13_22"                        offset="0x24.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr13_21"                        offset="0x24.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr13_20"                        offset="0x24.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr13_19"                        offset="0x24.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr13_18"                        offset="0x24.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr13_29"                        offset="0x28.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr13_28"                        offset="0x28.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr13_27"                        offset="0x28.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr13_26"                        offset="0x28.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr13_25"                        offset="0x28.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr13_24"                        offset="0x28.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr13_31"                        offset="0x2c.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr13_30"                        offset="0x2c.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr14_0"                         offset="0x2c.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr14_1"                         offset="0x2c.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr14_2"                         offset="0x30.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr14_3"                         offset="0x30.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr14_4"                         offset="0x30.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr14_5"                         offset="0x34.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr14_6"                         offset="0x34.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr14_7"                         offset="0x34.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr15_0"                         offset="0x38.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr15_1"                         offset="0x3c.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr15_2"                         offset="0x3c.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr15_3"                         offset="0x3c.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr15_4"                         offset="0x40.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr15_5"                         offset="0x40.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr15_6"                         offset="0x40.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr15_7"                         offset="0x44.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr15_8"                         offset="0x44.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr15_9"                         offset="0x44.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr15_10"                        offset="0x48.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr15_11"                        offset="0x48.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr15_12"                        offset="0x48.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr16_0"                         offset="0x4c.0"   size="0x4.0" access="RO" descr="" />
	<field name="prr18_7"                         offset="0x50.0"   size="0x0.4" access="RO" descr="" />
	<field name="prr18_6"                         offset="0x50.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr18_5"                         offset="0x50.12"  size="0x0.4" access="RO" descr="" />
	<field name="prr18_4"                         offset="0x50.18"  size="0x0.4" access="RO" descr="" />
	<field name="prr12_16"                        offset="0x54.0"   size="0x0.4" access="RO" descr="" />
	<field name="prr12_15"                        offset="0x54.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr12_14"                        offset="0x54.12"  size="0x0.4" access="RO" descr="" />
	<field name="prr12_13"                        offset="0x54.18"  size="0x0.4" access="RO" descr="" />
	<field name="prr12_20"                        offset="0x58.0"   size="0x0.3" access="RO" descr="" />
	<field name="prr12_19"                        offset="0x58.5"   size="0x0.4" access="RO" descr="" />
	<field name="prr12_18"                        offset="0x58.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr12_17"                        offset="0x58.19"  size="0x0.7" access="RO" descr="" />
</node>

<node name="slprr_Extended_read_7_ext"            size="0x58.0" descr="" >
	<field name="prr6_1"                          offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="prr1_2"                          offset="0x0.17"   size="0x0.5" access="RO" descr="" />
	<field name="prr1_1"                          offset="0x0.24"   size="0x0.2" access="RO" descr="" />
	<field name="prr1_0"                          offset="0x0.29"   size="0x0.3" access="RO" descr="" />
	<field name="prr2_m3"                         offset="0x4.3"    size="0x0.8" access="RO" descr="" />
	<field name="prr2_m2"                         offset="0x4.13"   size="0x0.8" access="RO" descr="" />
	<field name="prr2_m1"                         offset="0x4.23"   size="0x0.9" access="RO" descr="" />
	<field name="prr2_2"                          offset="0x8.0"    size="0x0.8" access="RO" descr="" />
	<field name="prr2_1"                          offset="0x8.9"    size="0x0.8" access="RO" descr="" />
	<field name="prr2_m5"                         offset="0x8.19"   size="0x0.5" access="RO" descr="" />
	<field name="prr2_m4"                         offset="0x8.26"   size="0x0.6" access="RO" descr="" />
	<field name="prr2_6"                          offset="0xc.1"    size="0x0.6" access="RO" descr="" />
	<field name="prr2_5"                          offset="0xc.8"    size="0x0.7" access="RO" descr="" />
	<field name="prr2_4"                          offset="0xc.17"   size="0x0.7" access="RO" descr="" />
	<field name="prr2_3"                          offset="0xc.25"   size="0x0.7" access="RO" descr="" />
	<field name="prr2_10"                         offset="0x10.2"   size="0x0.5" access="RO" descr="" />
	<field name="prr2_9"                          offset="0x10.9"   size="0x0.6" access="RO" descr="" />
	<field name="prr2_8"                          offset="0x10.18"  size="0x0.6" access="RO" descr="" />
	<field name="prr2_7"                          offset="0x10.26"  size="0x0.6" access="RO" descr="" />
	<field name="prr2_12"                         offset="0x14.19"  size="0x0.5" access="RO" descr="" />
	<field name="prr2_11"                         offset="0x14.27"  size="0x0.5" access="RO" descr="" />
	<field name="prr3_5"                          offset="0x18.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr3_4"                          offset="0x18.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr3_3"                          offset="0x18.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_2"                          offset="0x18.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_1"                          offset="0x18.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_0"                          offset="0x18.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_11"                         offset="0x1c.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr3_10"                         offset="0x1c.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr3_9"                          offset="0x1c.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_8"                          offset="0x1c.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_7"                          offset="0x1c.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_6"                          offset="0x1c.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_17"                         offset="0x20.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr3_16"                         offset="0x20.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr3_15"                         offset="0x20.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_14"                         offset="0x20.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_13"                         offset="0x20.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_12"                         offset="0x20.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_23"                         offset="0x24.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr3_22"                         offset="0x24.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr3_21"                         offset="0x24.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_20"                         offset="0x24.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_19"                         offset="0x24.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_18"                         offset="0x24.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_29"                         offset="0x28.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr3_28"                         offset="0x28.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr3_27"                         offset="0x28.11"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_26"                         offset="0x28.17"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_25"                         offset="0x28.22"  size="0x0.6" access="RO" descr="" />
	<field name="prr3_24"                         offset="0x28.28"  size="0x0.4" access="RO" descr="" />
	<field name="prr3_31"                         offset="0x2c.0"   size="0x0.6" access="RO" descr="" />
	<field name="prr3_30"                         offset="0x2c.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr4_0"                          offset="0x2c.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr4_1"                          offset="0x2c.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr4_2"                          offset="0x30.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr4_3"                          offset="0x30.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr4_4"                          offset="0x30.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr4_5"                          offset="0x34.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr4_6"                          offset="0x34.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr4_7"                          offset="0x34.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_0"                          offset="0x38.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_1"                          offset="0x3c.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr5_2"                          offset="0x3c.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_3"                          offset="0x3c.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_4"                          offset="0x40.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr5_5"                          offset="0x40.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_6"                          offset="0x40.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_7"                          offset="0x44.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr5_8"                          offset="0x44.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_9"                          offset="0x44.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_10"                         offset="0x48.0"   size="0x0.10" access="RO" descr="" />
	<field name="prr5_11"                         offset="0x48.11"  size="0x0.10" access="RO" descr="" />
	<field name="prr5_12"                         offset="0x48.22"  size="0x0.10" access="RO" descr="" />
	<field name="prr6_0"                          offset="0x4c.0"   size="0x4.0" access="RO" descr="" />
	<field name="prr1_6"                          offset="0x54.0"   size="0x0.4" access="RO" descr="" />
	<field name="prr1_5"                          offset="0x54.6"   size="0x0.4" access="RO" descr="" />
	<field name="prr1_4"                          offset="0x54.12"  size="0x0.4" access="RO" descr="" />
	<field name="prr1_3"                          offset="0x54.18"  size="0x0.4" access="RO" descr="" />
</node>

<node name="slprr_Extended_read_8_ext"            size="0x10.0" descr="" >
	<field name="prr11_exist"                     offset="0x0.27"   size="0x0.1" access="RO" descr="" />
	<field name="prr10_exist"                     offset="0x0.28"   size="0x0.1" access="RO" descr="" />
	<field name="prr9_exist"                      offset="0x0.29"   size="0x0.1" access="RO" descr="" />
	<field name="prr8_exist"                      offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="prr7_exist"                      offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="prr8_2"                          offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="prr8_1"                          offset="0x4.8"    size="0x0.1" access="RO" descr="" />
	<field name="prr8_0"                          offset="0x4.9"    size="0x0.3" access="RO" descr="" />
	<field name="prr7_2"                          offset="0x4.14"   size="0x0.2" access="RO" descr="" />
	<field name="prr7_1"                          offset="0x4.16"   size="0x0.8" access="RO" descr="" />
	<field name="prr7_0"                          offset="0x4.24"   size="0x0.8" access="RO" descr="" />
	<field name="prr9_3"                          offset="0x8.9"    size="0x0.8" access="RO" descr="" />
	<field name="prr9_2"                          offset="0x8.17"   size="0x0.6" access="RO" descr="" />
	<field name="prr9_1"                          offset="0x8.23"   size="0x0.7" access="RO" descr="" />
	<field name="prr9_0"                          offset="0x8.30"   size="0x0.2" access="RO" descr="" />
	<field name="prr11_1"                         offset="0xc.11"   size="0x0.7" access="RO" descr="" />
	<field name="prr11_0"                         offset="0xc.18"   size="0x0.4" access="RO" descr="" />
	<field name="prr10_2"                         offset="0xc.23"   size="0x0.3" access="RO" descr="" />
	<field name="prr10_1"                         offset="0xc.26"   size="0x0.3" access="RO" descr="" />
	<field name="prr10_0"                         offset="0xc.29"   size="0x0.3" access="RO" descr="" />
</node>

<node name="slprr_data_read_0_ext"                size="0x140.0" descr="" >
	<field name="dword_0"                         offset="0x0.0"    size="0x140.0" access="RO" high_bound="79" low_bound="0" descr="" />
</node>

<node name="slprr_data_read_10_ext"               size="0x140.0" descr="" >
	<field name="dword_0"                         offset="0x0.0"    size="0x140.0" access="RO" high_bound="79" low_bound="0" descr="" />
</node>

<node name="slprr_data_read_11_ext"               size="0x140.0" descr="" >
	<field name="dword_80"                        offset="0x0.0"    size="0x140.0" access="RO" high_bound="79" low_bound="0" descr="" />
</node>

<node name="slprr_data_read_12_ext"               size="0x140.0" descr="" >
	<field name="dword_160"                       offset="0x0.0"    size="0x140.0" access="RO" high_bound="79" low_bound="0" descr="" />
</node>

<node name="slprr_data_read_13_ext"               size="0x140.0" descr="" >
	<field name="dword_240"                       offset="0x0.0"    size="0x140.0" access="RO" high_bound="79" low_bound="0" descr="" />
</node>

<node name="slprr_data_read_14_ext"               size="0x140.0" descr="" >
	<field name="dword_320"                       offset="0x0.0"    size="0x140.0" access="RO" high_bound="79" low_bound="0" descr="" />
</node>

<node name="slprr_data_read_15_ext"               size="0x140.0" descr="" >
	<field name="dword_400"                       offset="0x0.0"    size="0x140.0" access="RO" high_bound="79" low_bound="0" descr="" />
</node>

<node name="slprr_data_read_16_ext"               size="0x80.0" descr="" >
	<field name="dword_480"                       offset="0x0.0"    size="0x80.0" access="RO" high_bound="31" low_bound="0" descr="" />
</node>

<node name="slprr_data_read_1_ext"                size="0x140.0" descr="" >
	<field name="dword_80"                        offset="0x0.0"    size="0x140.0" access="RO" high_bound="79" low_bound="0" descr="" />
</node>

<node name="slprr_data_read_2_ext"                size="0x140.0" descr="" >
	<field name="dword_160"                       offset="0x0.0"    size="0x140.0" access="RO" high_bound="79" low_bound="0" descr="" />
</node>

<node name="slprr_data_read_3_ext"                size="0x140.0" descr="" >
	<field name="dword_240"                       offset="0x0.0"    size="0x140.0" access="RO" high_bound="79" low_bound="0" descr="" />
</node>

<node name="slprr_data_read_4_ext"                size="0x140.0" descr="" >
	<field name="dword_320"                       offset="0x0.0"    size="0x140.0" access="RO" high_bound="79" low_bound="0" descr="" />
</node>

<node name="slprr_data_read_5_ext"                size="0x140.0" descr="" >
	<field name="dword_400"                       offset="0x0.0"    size="0x140.0" access="RO" high_bound="79" low_bound="0" descr="" />
</node>

<node name="slprr_data_read_6_ext"                size="0x80.0" descr="" >
	<field name="dword_480"                       offset="0x0.0"    size="0x80.0" access="RO" high_bound="31" low_bound="0" descr="" />
</node>

<node name="slprr_reg_ext"                        size="0x150.0" attr_required_tlvs="index:s" descr="" >
	<field name="status"                          offset="0x0.0"    size="0x0.3" access="RO" enum="no_measurement_enabled=0x0,measurement_in_progress=0x1,measurement_done=0x2,measurement_error=0x3" descr="" />
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" descr="" />
	<field name="lane"                            offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.10" access="INDEX" descr="" />
	<field name="deallocate_memory"               offset="0x0.28"   size="0x0.1" access="WO" descr="" />
	<field name="mode_b_idx"                      offset="0x0.29"   size="0x0.1" access="RO" enum="mode_a=0x0,mode_b=0x1" descr="" />
	<field name="stop_measure"                    offset="0x0.30"   size="0x0.1" access="WO" descr="" />
	<field name="start_measure"                   offset="0x0.31"   size="0x0.1" access="WO" descr="" />
	<field name="meas_type"                       offset="0x4.0"    size="0x0.8" access="INDEX" enum="Data_address_read_0=0x0,Data_address_read_1=0x1,Data_address_read_2=0x2,Data_address_read_3=0x3,Data_address_read_4=0x4,Data_address_read_5=0x5,Data_address_read_6=0x6,Extended_read_7=0x7,Extended_read_8=0x8,Data_address_read_10=0xa,Data_address_read_11=0xb,Data_address_read_12=0xc,Data_address_read_13=0xd,Data_address_read_14=0xe,Data_address_read_15=0xf,Data_address_read_16=0x10,Extended_read_7_5=0x11,Extended_read_7_1=0x12" descr="" />
	<field name="timestamp_0"                     offset="0x4.10"   size="0x0.16" access="RO" descr="" />
	<field name="version"                         offset="0x4.28"   size="0x0.4" access="RO" enum="prod_5nm=0x5,serdes_gen_8=0x6,prod_3nm_serdes_gen_7p5=0x7,serdes_gen_7p2=0x8" descr="" />
	<field name="timestamp_1"                     offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="temperature"                     offset="0x8.22"   size="0x0.10" access="RO" descr="" />
	<field name="start_offset"                    offset="0xc.0"    size="0x0.10" access="RO" descr="" />
	<field name="end_offset"                      offset="0xc.12"   size="0x0.10" access="RO" descr="" />
	<field name="meas_width"                      offset="0xc.24"   size="0x0.4" access="RW" descr="" />
	<field name="width_cap"                       offset="0xc.28"   size="0x0.4" access="RO" descr="" />
	<field name="meas_data"                       offset="0x10.0"   size="0x140.0" subnode="slprr_reg_meas_data_auto_ext" access="RW" union_selector="$(parent).meas_type" descr="" />
</node>

<node name="slprr_reg_meas_data_auto_ext"         size="0x140.0" attr_is_union="1" descr="" >
	<field name="slprr_Extended_read_7_1_ext"     offset="0x0.0"    size="0x58.0" subnode="slprr_Extended_read_7_1_ext" access="RW" selected_by="Extended_read_7_1" descr="" />
	<field name="slprr_Extended_read_7_5_ext"     offset="0x0.0"    size="0x5c.0" subnode="slprr_Extended_read_7_5_ext" access="RW" selected_by="Extended_read_7_5" descr="" />
	<field name="slprr_Extended_read_7_ext"       offset="0x0.0"    size="0x58.0" subnode="slprr_Extended_read_7_ext" access="RW" selected_by="Extended_read_7" descr="" />
	<field name="slprr_Extended_read_8_ext"       offset="0x0.0"    size="0x10.0" subnode="slprr_Extended_read_8_ext" access="RW" selected_by="Extended_read_8" descr="" />
	<field name="slprr_data_read_0_ext"           offset="0x0.0"    size="0x140.0" subnode="slprr_data_read_0_ext" access="RW" selected_by="Data_address_read_0" descr="" />
	<field name="slprr_data_read_10_ext"          offset="0x0.0"    size="0x140.0" subnode="slprr_data_read_10_ext" access="RW" selected_by="Data_address_read_10" descr="" />
	<field name="slprr_data_read_11_ext"          offset="0x0.0"    size="0x140.0" subnode="slprr_data_read_11_ext" access="RW" selected_by="Data_address_read_11" descr="" />
	<field name="slprr_data_read_12_ext"          offset="0x0.0"    size="0x140.0" subnode="slprr_data_read_12_ext" access="RW" selected_by="Data_address_read_12" descr="" />
	<field name="slprr_data_read_13_ext"          offset="0x0.0"    size="0x140.0" subnode="slprr_data_read_13_ext" access="RW" selected_by="Data_address_read_13" descr="" />
	<field name="slprr_data_read_14_ext"          offset="0x0.0"    size="0x140.0" subnode="slprr_data_read_14_ext" access="RW" selected_by="Data_address_read_14" descr="" />
	<field name="slprr_data_read_15_ext"          offset="0x0.0"    size="0x140.0" subnode="slprr_data_read_15_ext" access="RW" selected_by="Data_address_read_15" descr="" />
	<field name="slprr_data_read_16_ext"          offset="0x0.0"    size="0x80.0" subnode="slprr_data_read_16_ext" access="RW" selected_by="Data_address_read_16" descr="" />
	<field name="slprr_data_read_1_ext"           offset="0x0.0"    size="0x140.0" subnode="slprr_data_read_1_ext" access="RW" selected_by="Data_address_read_1" descr="" />
	<field name="slprr_data_read_2_ext"           offset="0x0.0"    size="0x140.0" subnode="slprr_data_read_2_ext" access="RW" selected_by="Data_address_read_2" descr="" />
	<field name="slprr_data_read_3_ext"           offset="0x0.0"    size="0x140.0" subnode="slprr_data_read_3_ext" access="RW" selected_by="Data_address_read_3" descr="" />
	<field name="slprr_data_read_4_ext"           offset="0x0.0"    size="0x140.0" subnode="slprr_data_read_4_ext" access="RW" selected_by="Data_address_read_4" descr="" />
	<field name="slprr_data_read_5_ext"           offset="0x0.0"    size="0x140.0" subnode="slprr_data_read_5_ext" access="RW" selected_by="Data_address_read_5" descr="" />
	<field name="slprr_data_read_6_ext"           offset="0x0.0"    size="0x80.0" subnode="slprr_data_read_6_ext" access="RW" selected_by="Data_address_read_6" descr="" />
</node>

<node name="slrg_16nm_ext"                        size="0x24.0" descr="" >
	<field name="grade_lane_speed"                offset="0x0.0"    size="0x0.4" access="RO" descr="" />
	<field name="grade"                           offset="0x4.0"    size="0x0.24" access="RO" descr="" />
	<field name="grade_version"                   offset="0x4.24"   size="0x0.8" access="RO" descr="" />
	<field name="height_eo_neg_up"                offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="height_eo_pos_up"                offset="0x8.16"   size="0x0.16" access="RO" descr="" />
	<field name="height_eo_pos_mid"               offset="0xc.0"    size="0x0.16" access="RO" descr="" />
	<field name="phase_eo_neg_up"                 offset="0xc.16"   size="0x0.8" access="RO" descr="" />
	<field name="phase_eo_pos_up"                 offset="0xc.24"   size="0x0.8" access="RO" descr="" />
	<field name="phase_eo_neg_mid"                offset="0x10.0"   size="0x0.8" access="RO" descr="" />
	<field name="phase_eo_pos_mid"                offset="0x10.8"   size="0x0.8" access="RO" descr="" />
	<field name="height_eo_neg_mid"               offset="0x10.16"  size="0x0.16" access="RO" descr="" />
	<field name="height_eo_neg_low"               offset="0x14.0"   size="0x0.16" access="RO" descr="" />
	<field name="height_eo_pos_low"               offset="0x14.16"  size="0x0.16" access="RO" descr="" />
	<field name="phase_eo_neg_low"                offset="0x18.16"  size="0x0.8" access="RO" descr="" />
	<field name="phase_eo_pos_low"                offset="0x18.24"  size="0x0.8" access="RO" descr="" />
	<field name="up_eye_grade"                    offset="0x1c.0"   size="0x0.16" access="RO" descr="" />
	<field name="mid_eye_grade"                   offset="0x1c.16"  size="0x0.16" access="RO" descr="" />
	<field name="dn_eye_grade"                    offset="0x20.0"   size="0x0.16" access="RO" descr="" />
</node>

<node name="slrg_3nm_serdes_gen_7p5_ext"          size="0x18.0" descr="" >
	<field name="fom_measurement"                 offset="0x0.0"    size="0x0.4" access="OP" descr="" />
	<field name="initial_fom"                     offset="0x4.0"    size="0x0.16" access="RO" descr="" />
	<field name="fom_mode"                        offset="0x4.16"   size="0x0.4" access="RW" enum="FOM_MODE_EYE_OPEN=0x0,FOM_MODE_EYEO_SNR=0x1,FOM_MODE_NORM_SNR=0x2,FOM_MODE_EYE_LVLN=0x3,FOM_MODE_EYE_LVLP=0x4,FOM_MODE_THRES_NERR=0x5,FOM_MODE_CDR_NERR=0x6,FOM_MODE_CSDET_NERR=0x7,FOM_MODE_MLSE_NERR=0x8,FOM_MODE_SFEC_NERR=0x9,FOM_MODE_MLSD_NERR=0xa" descr="" />
	<field name="fom_meas_type_read"              offset="0x4.31"   size="0x0.1" access="RO" descr="" />
	<field name="upper_eye"                       offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="last_fom"                        offset="0x8.16"   size="0x0.16" access="RO" descr="" />
	<field name="lower_eye"                       offset="0xc.0"    size="0x0.16" access="RO" descr="" />
	<field name="mid_eye"                         offset="0xc.16"   size="0x0.16" access="RO" descr="" />
</node>

<node name="slrg_40nm_28nm_ext"                   size="0x24.0" descr="" >
	<field name="grade_lane_speed"                offset="0x0.0"    size="0x0.4" access="RO" descr="" />
	<field name="time_to_link_up"                 offset="0x0.16"   size="0x0.16" access="RO" descr="" />
	<field name="grade"                           offset="0x4.0"    size="0x0.24" access="RO" descr="" />
	<field name="grade_version"                   offset="0x4.24"   size="0x0.8" access="RO" descr="" />
	<field name="height_eo_neg"                   offset="0x14.0"   size="0x0.16" access="RO" descr="" />
	<field name="height_eo_pos"                   offset="0x14.16"  size="0x0.16" access="RO" descr="" />
	<field name="phase_eo_neg"                    offset="0x1c.0"   size="0x0.16" access="RO" descr="" />
	<field name="phase_eo_pos"                    offset="0x1c.16"  size="0x0.16" access="RO" descr="" />
</node>

<node name="slrg_5nm_ext"                         size="0x18.0" descr="" >
	<field name="fom_measurement"                 offset="0x0.0"    size="0x0.4" access="OP" descr="" />
	<field name="initial_fom"                     offset="0x4.0"    size="0x0.16" access="RO" descr="" />
	<field name="fom_mode"                        offset="0x4.16"   size="0x0.4" access="RW" enum="FOM_MODE_EYE_OPEN=0x0,FOM_MODE_EYEO_SNR=0x1,FOM_MODE_NORM_SNR=0x2,FOM_MODE_EYE_LVLN=0x3,FOM_MODE_EYE_LVLP=0x4,FOM_MODE_THRES_NERR=0x5,FOM_MODE_CDR_NERR=0x6,FOM_MODE_CSDET_NERR=0x7,FOM_MODE_MLSE_NERR=0x8,FOM_MODE_SFEC_NERR=0x9,FOM_MODE_MLSD_NERR=0xa" descr="" />
	<field name="fom_meas_type_read"              offset="0x4.31"   size="0x0.1" access="RO" descr="" />
	<field name="upper_eye"                       offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="last_fom"                        offset="0x8.16"   size="0x0.16" access="RO" descr="" />
	<field name="lower_eye"                       offset="0xc.0"    size="0x0.16" access="RO" descr="" />
	<field name="mid_eye"                         offset="0xc.16"   size="0x0.16" access="RO" descr="" />
</node>

<node name="slrg_7nm_ext"                         size="0x18.0" descr="" >
	<field name="fom_measurement"                 offset="0x0.0"    size="0x0.4" access="OP" descr="" />
	<field name="initial_fom"                     offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="fom_mode"                        offset="0x4.16"   size="0x0.3" access="RW" enum="FOM_MODE_EYEC=0x0,FOM_MODE_EYEO=0x1,FOM_MODE_EYEM=0x2,FOM_MODE_BER=0x3,FOM_MODE_EYEC_VN=0x4,FOM_MODE_EYEC_VP=0x5,FOM_MODE_EYEM_VN=0x6,FOM_MODE_EYEM_VP=0x7" descr="" />
	<field name="fom_meas_type_read"              offset="0x4.31"   size="0x0.1" access="RO" descr="" />
	<field name="lower_eye"                       offset="0x8.0"    size="0x0.8" access="RO" descr="" />
	<field name="mid_eye"                         offset="0x8.8"    size="0x0.8" access="RO" descr="" />
	<field name="upper_eye"                       offset="0x8.16"   size="0x0.8" access="RO" descr="" />
	<field name="last_fom"                        offset="0x8.24"   size="0x0.8" access="RO" descr="" />
</node>

<node name="slrg_all_lanes_5nm_ext"               size="0x14.0" descr="" >
	<field name="fom_mode"                        offset="0x0.0"    size="0x0.4" access="OP" descr="" />
	<field name="fom_lane1"                       offset="0x4.0"    size="0x0.16" access="RO" descr="" />
	<field name="fom_lane0"                       offset="0x4.16"   size="0x0.16" access="RO" descr="" />
	<field name="fom_lane3"                       offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="fom_lane2"                       offset="0x8.16"   size="0x0.16" access="RO" descr="" />
	<field name="fom_lane5"                       offset="0xc.0"    size="0x0.16" access="RO" descr="" />
	<field name="fom_lane4"                       offset="0xc.16"   size="0x0.16" access="RO" descr="" />
	<field name="fom_lane7"                       offset="0x10.0"   size="0x0.16" access="RO" descr="" />
	<field name="fom_lane6"                       offset="0x10.16"  size="0x0.16" access="RO" descr="" />
</node>

<node name="slrg_reg_ext"                         size="0x28.0" attr_required_tlvs="index:s" descr="" >
	<field name="all_lanes"                       offset="0x0.1"    size="0x0.1" access="INDEX" enum="per_lane_measurement=0x0,all_lane_measurement=0x1" descr="" />
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" enum="Network_Port=0x0,NearEnd_Port=0x1,Internal_IC_LR_Port=0x2,FarEnd_Port=0x3,Main_Die_to_Die=0x4" descr="" />
	<field name="lane"                            offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="version"                         offset="0x0.24"   size="0x0.4" access="RO" enum="prod_40nm=0x0,prod_28nm=0x1,prod_16nm=0x3,prod_7nm=0x4,prod_5nm=0x5,serdes_gen_8=0x6,prod_3nm_serdes_gen_7p5=0x7,serdes_gen_7p2=0x8" descr="" />
	<field name="status"                          offset="0x0.28"   size="0x0.4" access="RO" descr="" />
	<field name="page_data"                       offset="0x4.0"    size="0x24.0" subnode="slrg_reg_page_data_auto_ext" access="RO" condition="$(parent).port_type AND $(parent).version AND $(parent).all_lanes AND $(parent).measurements_thresholds" descr="" />
</node>

<node name="slrg_reg_page_data_auto_ext"          size="0x24.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="slrg_16nm_ext"                   offset="0x0.0"    size="0x24.0" subnode="slrg_16nm_ext" access="RW" condition="($(parent).port_type == Network_Port AND ($(parent).version == prod_16nm))" descr="" />
	<field name="slrg_3nm_serdes_gen_7p5_ext"     offset="0x0.0"    size="0x18.0" subnode="slrg_3nm_serdes_gen_7p5_ext" access="RW" condition="(($(parent).port_type == Network_Port | $(parent).port_type == Internal_IC_LR_Port  | $(parent).port_type == NearEnd_Port  | $(parent).port_type == FarEnd_Port) AND ($(parent).version == prod_3nm_serdes_gen_7p5 AND $(parent).all_lanes == per_lane_measurement AND $(parent).measurements_thresholds == measurements_page))" descr="" />
	<field name="slrg_40nm_28nm_ext"              offset="0x0.0"    size="0x24.0" subnode="slrg_40nm_28nm_ext" access="RW" condition="($(parent).port_type == Network_Port AND ($(parent).version == prod_40nm | $(parent).version == prod_28nm))" descr="" />
	<field name="slrg_5nm_ext"                    offset="0x0.0"    size="0x18.0" subnode="slrg_5nm_ext" access="RW" condition="(($(parent).port_type == Network_Port | $(parent).port_type == Internal_IC_LR_Port  | $(parent).port_type == NearEnd_Port  | $(parent).port_type == FarEnd_Port) AND ($(parent).version == prod_5nm AND $(parent).all_lanes == per_lane_measurement AND $(parent).measurements_thresholds == measurements_page))" descr="" />
	<field name="slrg_7nm_ext"                    offset="0x0.0"    size="0x18.0" subnode="slrg_7nm_ext" access="RW" condition="(($(parent).port_type == Network_Port | $(parent).port_type == NearEnd_Port  | $(parent).port_type == FarEnd_Port) AND ($(parent).version == prod_7nm))" descr="" />
	<field name="slrg_all_lanes_5nm_ext"          offset="0x0.0"    size="0x14.0" subnode="slrg_all_lanes_5nm_ext" access="RW" condition="(($(parent).port_type == Network_Port || $(parent).port_type == NearEnd_Port  || $(parent).port_type == FarEnd_Port) AND (($(parent).version == prod_5nm | $(parent).version == prod_3nm_serdes_gen_7p5) AND $(parent).all_lanes == all_lane_measurement AND $(parent).measurements_thresholds == measurements_page))" descr="" />
	<field name="slrg_serdes_gen_8_ext"           offset="0x0.0"    size="0x18.0" subnode="slrg_serdes_gen_8_ext" access="RW" condition="(($(parent).port_type == Network_Port | $(parent).port_type == Internal_IC_LR_Port  | $(parent).port_type == NearEnd_Port  | $(parent).port_type == FarEnd_Port) AND ($(parent).version == serdes_gen_8))" descr="" />
</node>

<node name="slrg_serdes_gen_8_ext"                size="0x18.0" descr="" >
	<field name="fom_measurement"                 offset="0x0.0"    size="0x0.4" access="OP" descr="" />
	<field name="initial_fom"                     offset="0x4.0"    size="0x0.16" access="RO" descr="" />
	<field name="fom_mode"                        offset="0x4.16"   size="0x0.4" access="RW" enum="FOM_MODE_EYE_OPEN=0x0,FOM_MODE_EYEO_SNR=0x1,FOM_MODE_NORM_SNR=0x2,FOM_MODE_EYE_LVLN=0x3,FOM_MODE_EYE_LVLP=0x4,FOM_MODE_THRES_NERR=0x5,FOM_MODE_CDR_NERR=0x6,FOM_MODE_CSDET_NERR=0x7,FOM_MODE_MLSE_NERR=0x8,FOM_MODE_SFEC_NERR=0x9" descr="" />
	<field name="fom_meas_type_read"              offset="0x4.31"   size="0x0.1" access="RO" descr="" />
	<field name="upper_eye"                       offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="last_fom"                        offset="0x8.16"   size="0x0.16" access="RO" descr="" />
	<field name="lower_eye"                       offset="0xc.0"    size="0x0.16" access="RO" descr="" />
	<field name="mid_eye"                         offset="0xc.16"   size="0x0.16" access="RO" descr="" />
</node>

<node name="slsir_3nm_serdes_gen_7p5_ext"         size="0x24.0" descr="" >
	<field name="uphy_ver_minor"                  offset="0x20.0"   size="0x0.4" access="RO" descr="" />
	<field name="uphy_ver_major"                  offset="0x20.4"   size="0x0.4" access="RO" descr="" />
	<field name="bkv_minor_dln"                   offset="0x20.16"  size="0x0.4" access="RO" descr="" />
	<field name="bkv_major_dln"                   offset="0x20.20"  size="0x0.4" access="RO" descr="" />
	<field name="bkv_minor_cln"                   offset="0x20.24"  size="0x0.4" access="RO" descr="" />
	<field name="bkv_major_cln"                   offset="0x20.28"  size="0x0.4" access="RO" descr="" />
</node>

<node name="slsir_5nm_ext"                        size="0x24.0" descr="" >
	<field name="uphy_ver_minor"                  offset="0x20.0"   size="0x0.4" access="RO" descr="" />
	<field name="uphy_ver_major"                  offset="0x20.4"   size="0x0.4" access="RO" descr="" />
	<field name="bkv_minor_dln"                   offset="0x20.16"  size="0x0.4" access="RO" descr="" />
	<field name="bkv_major_dln"                   offset="0x20.20"  size="0x0.4" access="RO" descr="" />
	<field name="bkv_minor_cln"                   offset="0x20.24"  size="0x0.4" access="RO" descr="" />
	<field name="bkv_major_cln"                   offset="0x20.28"  size="0x0.4" access="RO" descr="" />
</node>

<node name="slsir_7nm_ext"                        size="0x90.0" descr="" >
	<field name="uphy_rev_minor"                  offset="0x18.0"   size="0x0.4" access="RO" descr="" />
	<field name="uphy_rev_major"                  offset="0x18.4"   size="0x0.4" access="RO" descr="" />
	<field name="bkv_revision_rx"                 offset="0x18.8"   size="0x0.8" access="RO" descr="" />
	<field name="bkv_revision_cln"                offset="0x18.16"  size="0x0.8" access="RO" descr="" />
	<field name="uphy_rev_subminor"               offset="0x18.24"  size="0x0.4" access="RO" descr="" />
</node>

<node name="slsir_reg_ext"                        size="0x94.0" attr_required_tlvs="index:s" descr="" >
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" descr="" />
	<field name="lane"                            offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="lp_msb"                          offset="0x0.12"   size="0x0.2" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="version"                         offset="0x0.24"   size="0x0.4" access="RO" enum="prod_7nm=0x4,prod_5nm=0x5,serdes_gen_8=0x6,prod_3nm_serdes_gen_7p5=0x7,serdes_gen_7p2=0x8" descr="" />
	<field name="status"                          offset="0x0.28"   size="0x0.4" access="RO" descr="" />
	<field name="page_data"                       offset="0x4.0"    size="0x90.0" subnode="slsir_reg_page_data_auto_ext" access="RW" union_selector="$(parent).version" descr="" />
</node>

<node name="slsir_reg_page_data_auto_ext"         size="0x90.0" attr_is_union="1" descr="" >
	<field name="slsir_3nm_serdes_gen_7p5_ext"    offset="0x0.0"    size="0x24.0" subnode="slsir_3nm_serdes_gen_7p5_ext" access="RW" selected_by="prod_3nm_serdes_gen_7p5" descr="" />
	<field name="slsir_5nm_ext"                   offset="0x0.0"    size="0x24.0" subnode="slsir_5nm_ext" access="RW" selected_by="prod_5nm" descr="" />
	<field name="slsir_7nm_ext"                   offset="0x0.0"    size="0x90.0" subnode="slsir_7nm_ext" access="RW" selected_by="prod_7nm" descr="" />
	<field name="slsir_serdes_gen_8_ext"          offset="0x0.0"    size="0x24.0" subnode="slsir_serdes_gen_8_ext" access="RW" selected_by="serdes_gen_8" descr="" />
</node>

<node name="slsir_serdes_gen_8_ext"               size="0x24.0" descr="" >
	<field name="uphy_ver_minor"                  offset="0x20.0"   size="0x0.4" access="RO" descr="" />
	<field name="uphy_ver_major"                  offset="0x20.4"   size="0x0.4" access="RO" descr="" />
	<field name="bkv_minor_dln"                   offset="0x20.16"  size="0x0.4" access="RO" descr="" />
	<field name="bkv_major_dln"                   offset="0x20.20"  size="0x0.4" access="RO" descr="" />
	<field name="bkv_minor_cln"                   offset="0x20.24"  size="0x0.4" access="RO" descr="" />
	<field name="bkv_major_cln"                   offset="0x20.28"  size="0x0.4" access="RO" descr="" />
</node>

<node name="sltp_16nm_ext"                        size="0x48.0" descr="" >
	<field name="post_tap"                        offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="main_tap"                        offset="0x4.8"    size="0x0.8" access="RW" descr="" />
	<field name="pre_tap"                         offset="0x4.16"   size="0x0.8" access="RW" descr="" />
	<field name="pre_2_tap"                       offset="0x4.24"   size="0x0.8" access="RW" descr="" />
	<field name="ob_alev_out"                     offset="0x8.0"    size="0x0.5" access="RW" descr="" />
	<field name="ob_amp"                          offset="0x8.8"    size="0x0.7" access="RW" descr="" />
	<field name="ob_m2lp"                         offset="0x8.25"   size="0x0.7" access="RW" descr="" />
	<field name="ob_bad_stat"                     offset="0xc.16"   size="0x0.16" access="RO" enum="configuration_warning=0x0,Illegal_ob_combination=0xb,Illegal_ob_m2lp=0xc,Illegal_ob_amp=0xd,Illegal_ob_alev_out=0xe,Illegal_taps=0xf" descr="" />
	<field name="regp_bfm1n"                      offset="0x10.0"   size="0x0.8" access="RW" descr="" />
	<field name="regn_bfm1p"                      offset="0x10.8"   size="0x0.8" access="RW" descr="" />
	<field name="obnlev"                          offset="0x10.16"  size="0x0.8" access="RW" descr="" />
	<field name="obplev"                          offset="0x10.24"  size="0x0.8" access="RW" descr="" />
</node>

<node name="sltp_28nm_40nm_ext"                   size="0x48.0" descr="" >
	<field name="ob_tap2"                         offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="ob_tap1"                         offset="0x4.8"    size="0x0.8" access="RW" descr="" />
	<field name="ob_tap0"                         offset="0x4.16"   size="0x0.8" access="RW" descr="" />
	<field name="polarity"                        offset="0x4.24"   size="0x0.1" access="RW" descr="" />
	<field name="ob_bias"                         offset="0x8.0"    size="0x0.8" access="RW" descr="" />
	<field name="ob_reg"                          offset="0x8.8"    size="0x0.8" access="RW" descr="" />
	<field name="ob_preemp_mode"                  offset="0x8.16"   size="0x0.4" access="RW" descr="" />
	<field name="ob_leva"                         offset="0x8.20"   size="0x0.4" access="RW" descr="" />
	<field name="ob_bad_stat"                     offset="0xc.29"   size="0x0.2" access="RO" descr="" />
	<field name="ob_norm"                         offset="0xc.31"   size="0x0.1" access="RO" descr="" />
</node>

<node name="sltp_5nm_ext"                         size="0x48.0" descr="" >
	<field name="ob_bad_stat"                     offset="0x0.0"    size="0x0.16" access="RO" enum="tap0_is_out_of_range=0x1,tap1_is_out_of_range=0x2,tap2_is_out_of_range=0x4,tap3_is_out_of_range=0x8,tap4_is_out_of_range=0x10,tap5_is_out_of_range=0x20,tap6_is_out_of_range=0x40,tap7_is_out_of_range=0x80,tap8_is_out_of_range=0x100,tap9_is_out_of_range=0x200,tap10_is_out_of_range=0x400,tap11_is_out_of_range=0x800,sum_of_taps_is_out_of_range=0x1000" descr="" />
	<field name="status_invalid_reason"           offset="0x0.16"   size="0x0.4" access="RO" enum="n_a=0x0,tx_disabled=0x1,pending_lt=0x2,non_linear_settings=0x3" descr="" />
	<field name="lt_preset_sel"                   offset="0x0.24"   size="0x0.3" access="RW" descr="" />
	<field name="vs_peer_db"                      offset="0x0.28"   size="0x0.2" access="RW" descr="" />
	<field name="lt_preset_sel_cap"               offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="no_db_set"                       offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="tap0"                            offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="tap1"                            offset="0x4.8"    size="0x0.8" access="RW" descr="" />
	<field name="tap2"                            offset="0x4.16"   size="0x0.8" access="RW" descr="" />
	<field name="tap3"                            offset="0x4.24"   size="0x0.8" access="RW" descr="" />
	<field name="tap4"                            offset="0x8.0"    size="0x0.8" access="RW" descr="" />
	<field name="tap5"                            offset="0x8.8"    size="0x0.8" access="RW" descr="" />
	<field name="tap6"                            offset="0x8.16"   size="0x0.8" access="RW" descr="" />
	<field name="tap7"                            offset="0x8.24"   size="0x0.8" access="RW" descr="" />
	<field name="tap8"                            offset="0xc.0"    size="0x0.8" access="RW" descr="" />
	<field name="tap9"                            offset="0xc.8"    size="0x0.8" access="RW" descr="" />
	<field name="tap10"                           offset="0xc.16"   size="0x0.8" access="RW" descr="" />
	<field name="tap11"                           offset="0xc.24"   size="0x0.8" access="RW" descr="" />
	<field name="gen_speed"                       offset="0x14.0"   size="0x0.4" access="INDEX" descr="" />
	<field name="local_preset"                    offset="0x14.8"   size="0x0.4" access="RO" descr="" />
	<field name="local_preset_valid"              offset="0x14.15"  size="0x0.1" access="RO" descr="" />
	<field name="remote_preset"                   offset="0x14.16"  size="0x0.4" access="RO" descr="" />
	<field name="remote_preset_valid"             offset="0x14.23"  size="0x0.1" access="RO" descr="" />
	<field name="get_main_location"               offset="0x14.29"  size="0x0.1" access="RO" descr="" />
	<field name="set_main_location"               offset="0x14.30"  size="0x0.1" access="WO" descr="" />
</node>

<node name="sltp_7nm_ext"                         size="0x48.0" descr="" >
	<field name="fir_pre2"                        offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="fir_pre3"                        offset="0x0.8"    size="0x0.8" access="RW" descr="" />
	<field name="ob_bad_stat"                     offset="0x0.16"   size="0x0.8" access="RO" enum="pre3_is_out_of_range=0x1,pre2_is_out_of_range=0x2,pre1_is_out_of_range=0x4,main_tap_is_out_of_range=0x8,post1_is_out_of_range=0x10,sum_of_taps_is_out_of_range=0x20,taps_not_alinged_with_speed=0x40" descr="" />
	<field name="drv_amp"                         offset="0x0.24"   size="0x0.6" access="RW" descr="" />
	<field name="gen_speed"                       offset="0x4.0"    size="0x0.4" access="INDEX" descr="" />
	<field name="fir_post1"                       offset="0x4.8"    size="0x0.8" access="RW" descr="" />
	<field name="fir_main"                        offset="0x4.16"   size="0x0.8" access="RW" descr="" />
	<field name="fir_pre1"                        offset="0x4.24"   size="0x0.8" access="RW" descr="" />
	<field name="local_preset"                    offset="0x8.0"    size="0x0.4" access="RO" descr="" />
	<field name="local_preset_valid"              offset="0x8.7"    size="0x0.1" access="RO" descr="" />
	<field name="remote_preset"                   offset="0x8.8"    size="0x0.4" access="RO" descr="" />
	<field name="remote_preset_valid"             offset="0x8.15"   size="0x0.1" access="RO" descr="" />
</node>

<node name="sltp_lut_7nm_ext"                     size="0x48.0" descr="" >
	<field name="fir_pre2"                        offset="0x0.0"    size="0x0.8" access="RW" descr="" />
	<field name="fir_pre3"                        offset="0x0.8"    size="0x0.8" access="RW" descr="" />
	<field name="ob_bad_stat"                     offset="0x0.16"   size="0x0.8" access="RO" enum="pre3_is_out_of_range=0x1,pre2_is_out_of_range=0x2,LUT_value_is_out_of_range=0x80" descr="" />
	<field name="drv_amp"                         offset="0x0.24"   size="0x0.6" access="RW" descr="" />
	<field name="lut0"                            offset="0x8.0"    size="0x0.8" access="RW" descr="" />
	<field name="lut1"                            offset="0x8.8"    size="0x0.8" access="RW" descr="" />
	<field name="lut2"                            offset="0x8.16"   size="0x0.8" access="RW" descr="" />
	<field name="lut3"                            offset="0x8.24"   size="0x0.8" access="RW" descr="" />
	<field name="lut4"                            offset="0xc.0"    size="0x0.8" access="RW" descr="" />
	<field name="lut5"                            offset="0xc.8"    size="0x0.8" access="RW" descr="" />
	<field name="lut6"                            offset="0xc.16"   size="0x0.8" access="RW" descr="" />
	<field name="lut7"                            offset="0xc.24"   size="0x0.8" access="RW" descr="" />
	<field name="lut8"                            offset="0x10.0"   size="0x0.8" access="RW" descr="" />
	<field name="lut9"                            offset="0x10.8"   size="0x0.8" access="RW" descr="" />
	<field name="lut10"                           offset="0x10.16"  size="0x0.8" access="RW" descr="" />
	<field name="lut11"                           offset="0x10.24"  size="0x0.8" access="RW" descr="" />
	<field name="lut12"                           offset="0x14.0"   size="0x0.8" access="RW" descr="" />
	<field name="lut13"                           offset="0x14.8"   size="0x0.8" access="RW" descr="" />
	<field name="lut14"                           offset="0x14.16"  size="0x0.8" access="RW" descr="" />
	<field name="lut15"                           offset="0x14.24"  size="0x0.8" access="RW" descr="" />
	<field name="lut16"                           offset="0x18.0"   size="0x0.8" access="RW" descr="" />
	<field name="lut17"                           offset="0x18.8"   size="0x0.8" access="RW" descr="" />
	<field name="lut18"                           offset="0x18.16"  size="0x0.8" access="RW" descr="" />
	<field name="lut19"                           offset="0x18.24"  size="0x0.8" access="RW" descr="" />
	<field name="lut20"                           offset="0x1c.0"   size="0x0.8" access="RW" descr="" />
	<field name="lut21"                           offset="0x1c.8"   size="0x0.8" access="RW" descr="" />
	<field name="lut22"                           offset="0x1c.16"  size="0x0.8" access="RW" descr="" />
	<field name="lut23"                           offset="0x1c.24"  size="0x0.8" access="RW" descr="" />
	<field name="lut24"                           offset="0x20.0"   size="0x0.8" access="RW" descr="" />
	<field name="lut25"                           offset="0x20.8"   size="0x0.8" access="RW" descr="" />
	<field name="lut26"                           offset="0x20.16"  size="0x0.8" access="RW" descr="" />
	<field name="lut27"                           offset="0x20.24"  size="0x0.8" access="RW" descr="" />
	<field name="lut28"                           offset="0x24.0"   size="0x0.8" access="RW" descr="" />
	<field name="lut29"                           offset="0x24.8"   size="0x0.8" access="RW" descr="" />
	<field name="lut30"                           offset="0x24.16"  size="0x0.8" access="RW" descr="" />
	<field name="lut31"                           offset="0x24.24"  size="0x0.8" access="RW" descr="" />
	<field name="lut32"                           offset="0x28.0"   size="0x0.8" access="RW" descr="" />
	<field name="lut33"                           offset="0x28.8"   size="0x0.8" access="RW" descr="" />
	<field name="lut34"                           offset="0x28.16"  size="0x0.8" access="RW" descr="" />
	<field name="lut35"                           offset="0x28.24"  size="0x0.8" access="RW" descr="" />
	<field name="lut36"                           offset="0x2c.0"   size="0x0.8" access="RW" descr="" />
	<field name="lut37"                           offset="0x2c.8"   size="0x0.8" access="RW" descr="" />
	<field name="lut38"                           offset="0x2c.16"  size="0x0.8" access="RW" descr="" />
	<field name="lut39"                           offset="0x2c.24"  size="0x0.8" access="RW" descr="" />
	<field name="lut40"                           offset="0x30.0"   size="0x0.8" access="RW" descr="" />
	<field name="lut41"                           offset="0x30.8"   size="0x0.8" access="RW" descr="" />
	<field name="lut42"                           offset="0x30.16"  size="0x0.8" access="RW" descr="" />
	<field name="lut43"                           offset="0x30.24"  size="0x0.8" access="RW" descr="" />
	<field name="lut44"                           offset="0x34.0"   size="0x0.8" access="RW" descr="" />
	<field name="lut45"                           offset="0x34.8"   size="0x0.8" access="RW" descr="" />
	<field name="lut46"                           offset="0x34.16"  size="0x0.8" access="RW" descr="" />
	<field name="lut47"                           offset="0x34.24"  size="0x0.8" access="RW" descr="" />
	<field name="lut48"                           offset="0x38.0"   size="0x0.8" access="RW" descr="" />
	<field name="lut49"                           offset="0x38.8"   size="0x0.8" access="RW" descr="" />
	<field name="lut50"                           offset="0x38.16"  size="0x0.8" access="RW" descr="" />
	<field name="lut51"                           offset="0x38.24"  size="0x0.8" access="RW" descr="" />
	<field name="lut52"                           offset="0x3c.0"   size="0x0.8" access="RW" descr="" />
	<field name="lut53"                           offset="0x3c.8"   size="0x0.8" access="RW" descr="" />
	<field name="lut54"                           offset="0x3c.16"  size="0x0.8" access="RW" descr="" />
	<field name="lut55"                           offset="0x3c.24"  size="0x0.8" access="RW" descr="" />
	<field name="lut56"                           offset="0x40.0"   size="0x0.8" access="RW" descr="" />
	<field name="lut57"                           offset="0x40.8"   size="0x0.8" access="RW" descr="" />
	<field name="lut58"                           offset="0x40.16"  size="0x0.8" access="RW" descr="" />
	<field name="lut59"                           offset="0x40.24"  size="0x0.8" access="RW" descr="" />
	<field name="lut60"                           offset="0x44.0"   size="0x0.8" access="RW" descr="" />
	<field name="lut61"                           offset="0x44.8"   size="0x0.8" access="RW" descr="" />
	<field name="lut62"                           offset="0x44.16"  size="0x0.8" access="RW" descr="" />
	<field name="lut63"                           offset="0x44.24"  size="0x0.8" access="RW" descr="" />
</node>

<node name="sltp_reg_ext"                         size="0x4c.0" attr_required_tlvs="index:s" descr="" >
	<field name="c_db"                            offset="0x0.0"    size="0x0.1" access="OP" descr="" />
	<field name="port_type"                       offset="0x0.1"    size="0x0.3" access="INDEX" enum="Network_Port=0x0,NearEnd_Port=0x1,Internal_IC_LR_Port=0x2,FarEnd_Port=0x3" descr="" />
	<field name="lane_speed"                      offset="0x0.4"    size="0x0.4" access="RW" descr="" />
	<field name="lane"                            offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="conf_mod"                        offset="0x0.12"   size="0x0.1" access="OP" enum="tx_linear=0x0,tx_lut=0x1" descr="" />
	<field name="tx_policy"                       offset="0x0.13"   size="0x0.1" access="RW" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="version"                         offset="0x0.24"   size="0x0.4" access="RO" enum="prod_40nm=0x0,prod_28nm=0x1,prod_16nm=0x3,prod_7nm=0x4,prod_5nm=0x5,serdes_gen_8=0x6,prod_3nm_serdes_gen_7p5=0x7,serdes_gen_7p2=0x8" descr="" />
	<field name="status"                          offset="0x0.28"   size="0x0.1" access="RO" descr="" />
	<field name="lp_msb"                          offset="0x0.30"   size="0x0.2" access="INDEX" descr="" />
	<field name="page_data"                       offset="0x4.0"    size="0x48.0" subnode="sltp_reg_page_data_auto_ext" access="RW" condition="$(parent).port_type AND $(parent).version" descr="" />
</node>

<node name="sltp_reg_page_data_auto_ext"          size="0x48.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="prod_3nm_serdes_gen_7p5_ext"     offset="0x0.0"    size="0x48.0" subnode="prod_3nm_serdes_gen_7p5_ext" access="RW" condition="($(parent).port_type == Network_Port | $(parent).port_type == Internal_IC_LR_Port  | $(parent).port_type == NearEnd_Port  | $(parent).port_type == FarEnd_Port) AND ($(parent).version == prod_3nm_serdes_gen_7p5)" descr="" />
	<field name="sltp_16nm_ext"                   offset="0x0.0"    size="0x48.0" subnode="sltp_16nm_ext" access="RW" condition="($(parent).port_type == Network_Port | $(parent).port_type == Internal_IC_LR_Port) AND ($(parent).version == prod_16nm)" descr="" />
	<field name="sltp_28nm_40nm_ext"              offset="0x0.0"    size="0x48.0" subnode="sltp_28nm_40nm_ext" access="RW" condition="($(parent).port_type == Network_Port) AND ($(parent).version == prod_40nm | $(parent).version == prod_28nm)" descr="" />
	<field name="sltp_5nm_ext"                    offset="0x0.0"    size="0x48.0" subnode="sltp_5nm_ext" access="RW" condition="($(parent).port_type == Network_Port | $(parent).port_type == Internal_IC_LR_Port  | $(parent).port_type == NearEnd_Port  | $(parent).port_type == FarEnd_Port) AND ($(parent).version == prod_5nm)" descr="" />
	<field name="sltp_7nm_ext"                    offset="0x0.0"    size="0x48.0" subnode="sltp_7nm_ext" access="RW" condition="($(parent).port_type == Network_Port | $(parent).port_type == Internal_IC_LR_Port) AND ($(parent).version == prod_7nm)" descr="" />
	<field name="sltp_lut_7nm_ext"                offset="0x0.0"    size="0x48.0" subnode="sltp_lut_7nm_ext" access="RW" condition="($(parent).port_type == Network_Port | $(parent).port_type == Internal_IC_LR_Port) AND ($(parent).version == prod_7nm)" descr="" />
	<field name="sltp_serdes_gen_8_ext"           offset="0x0.0"    size="0x48.0" subnode="sltp_serdes_gen_8_ext" access="RW" condition="($(parent).port_type == Network_Port | $(parent).port_type == Internal_IC_LR_Port) AND ($(parent).version ==serdes_gen_8)" descr="" />
</node>

<node name="sltp_serdes_gen_8_ext"                size="0x48.0" descr="" >
	<field name="ob_bad_stat"                     offset="0x0.0"    size="0x0.16" access="RO" enum="tap0_is_out_of_range=0x1,tap1_is_out_of_range=0x2,tap2_is_out_of_range=0x4,tap3_is_out_of_range=0x8,tap4_is_out_of_range=0x10,tap5_is_out_of_range=0x20,tap6_is_out_of_range=0x40,tap7_is_out_of_range=0x80,tap8_is_out_of_range=0x100,tap9_is_out_of_range=0x200,tap10_is_out_of_range=0x400,tap11_is_out_of_range=0x800,sum_of_taps_is_out_of_range=0x200" descr="" />
	<field name="mode_b_idx"                      offset="0x0.23"   size="0x0.1" access="RO" enum="mode_a=0x0,mode_b=0x1" descr="" />
	<field name="lt_preset_sel"                   offset="0x0.24"   size="0x0.3" access="RW" descr="" />
	<field name="vs_peer_db"                      offset="0x0.28"   size="0x0.2" access="RW" descr="" />
	<field name="lt_preset_sel_cap"               offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="no_db_set"                       offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="tap0"                            offset="0x4.0"    size="0x0.8" access="RW" descr="" />
	<field name="tap1"                            offset="0x4.8"    size="0x0.8" access="RW" descr="" />
	<field name="tap2"                            offset="0x4.16"   size="0x0.8" access="RW" descr="" />
	<field name="tap3"                            offset="0x4.24"   size="0x0.8" access="RW" descr="" />
	<field name="tap4"                            offset="0x8.0"    size="0x0.8" access="RW" descr="" />
	<field name="tap5"                            offset="0x8.8"    size="0x0.8" access="RW" descr="" />
	<field name="tap6"                            offset="0x8.16"   size="0x0.8" access="RW" descr="" />
	<field name="tap7"                            offset="0x8.24"   size="0x0.8" access="RW" descr="" />
	<field name="tap8"                            offset="0xc.0"    size="0x0.8" access="RW" descr="" />
	<field name="tap9"                            offset="0xc.8"    size="0x0.8" access="RW" descr="" />
	<field name="tap10"                           offset="0xc.16"   size="0x0.8" access="RW" descr="" />
	<field name="tap11"                           offset="0xc.24"   size="0x0.8" access="RW" descr="" />
</node>

<node name="sltpv2_lut_5nm_ext"                   size="0x108.0" descr="" >
	<field name="ob_bad_stat"                     offset="0x0.0"    size="0x0.16" access="RO" enum="LUT_value_is_out_of_range=0x1,delay_0_invalid=0x2,delay_1_invalid=0x4,delay_2_invalid=0x8" descr="" />
	<field name="status_invalid_reason"           offset="0x0.16"   size="0x0.4" access="RO" enum="n_a=0x0,tx_disabled=0x1,pending_lt=0x2" descr="" />
	<field name="lut_sel"                         offset="0x0.20"   size="0x0.4" access="INDEX" enum="LUT_1=0x0,LUT_2=0x1,LUT_3=0x2,LUT_4=0x3" descr="" />
	<field name="tx_conf_mode"                    offset="0x0.24"   size="0x0.2" access="RO" enum="n_a=0x0,linear=0x1,non_linear=0x2" descr="" />
	<field name="vs_peer_db"                      offset="0x0.28"   size="0x0.2" access="RW" descr="" />
	<field name="no_db_set"                       offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="delay0"                          offset="0x4.0"    size="0x0.6" access="RW" descr="" />
	<field name="delay1"                          offset="0x4.6"    size="0x0.6" access="RW" descr="" />
	<field name="delay2"                          offset="0x4.12"   size="0x0.6" access="RW" descr="" />
	<field name="lut"                             offset="0x8.24"   size="0x100.0" access="RW" high_bound="255" low_bound="0" descr="" />
</node>

<node name="sltpv2_reg_ext"                       size="0x10c.0" attr_required_tlvs="index:s" descr="" >
	<field name="c_db"                            offset="0x0.0"    size="0x0.1" access="OP" descr="" />
	<field name="port_type"                       offset="0x0.1"    size="0x0.3" access="INDEX" enum="Network_Port=0x0,NearEnd_Port=0x1,Internal_IC_LR_Port=0x2,FarEnd_Port=0x3" descr="" />
	<field name="lane_speed"                      offset="0x0.4"    size="0x0.4" access="RW" descr="" />
	<field name="lane"                            offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="tx_policy"                       offset="0x0.13"   size="0x0.1" access="RW" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="version"                         offset="0x0.24"   size="0x0.4" access="RO" enum="prod_5nm=0x5,serdes_gen_8=0x6,prod_3nm_serdes_gen_7p5=0x7,serdes_gen_7p2=0x8" descr="" />
	<field name="status"                          offset="0x0.28"   size="0x0.1" access="RO" descr="" />
	<field name="lp_msb"                          offset="0x0.30"   size="0x0.2" access="INDEX" descr="" />
	<field name="page_data"                       offset="0x4.0"    size="0x108.0" subnode="sltpv2_reg_page_data_auto_ext" access="RW" condition="$(parent).port_type AND $(parent).version" descr="" />
</node>

<node name="sltpv2_reg_page_data_auto_ext"        size="0x108.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="sltpv2_lut_5nm_ext"              offset="0x0.0"    size="0x108.0" subnode="sltpv2_lut_5nm_ext" access="RW" condition="($(parent).port_type == Network_Port | $(parent).port_type == Internal_IC_LR_Port  | $(parent).port_type == NearEnd_Port  | $(parent).port_type == FarEnd_Port) AND ($(parent).version == prod_5nm | $(parent).version == prod_3nm_serdes_gen_7p5)" descr="" />
	<field name="sltpv2_serdes_gen_8_ext"         offset="0x0.0"    size="0x108.0" subnode="sltpv2_serdes_gen_8_ext" access="RW" condition="($(parent).port_type == Network_Port | $(parent).port_type == Internal_IC_LR_Port  | $(parent).port_type == NearEnd_Port  | $(parent).port_type == FarEnd_Port) AND ($(parent).version == serdes_gen_8)" descr="" />
</node>

<node name="sltpv2_serdes_gen_8_ext"              size="0x108.0" descr="" >
	<field name="ob_bad_stat"                     offset="0x0.0"    size="0x0.16" access="RO" enum="LUT_value_is_out_of_range=0x1,delay_0_invalid=0x2,delay_1_invalid=0x4,delay_2_invalid=0x8" descr="" />
	<field name="lut_sel"                         offset="0x0.20"   size="0x0.4" access="INDEX" enum="LUT_1=0x0,LUT_2=0x1,LUT_3=0x2,LUT_4=0x3" descr="" />
	<field name="mode_b_idx"                      offset="0x0.27"   size="0x0.1" access="RO" enum="mode_a=0x0,mode_b=0x1" descr="" />
	<field name="vs_peer_db"                      offset="0x0.28"   size="0x0.2" access="RW" descr="" />
	<field name="no_db_set"                       offset="0x0.31"   size="0x0.1" access="RW" descr="" />
	<field name="delay0"                          offset="0x4.0"    size="0x0.6" access="RW" descr="" />
	<field name="delay1"                          offset="0x4.6"    size="0x0.6" access="RW" descr="" />
	<field name="delay2"                          offset="0x4.12"   size="0x0.6" access="RW" descr="" />
	<field name="lut"                             offset="0x8.24"   size="0x100.0" access="RW" high_bound="255" low_bound="0" descr="" />
</node>

<node name="sltr_cause_list_uphy7_5_ext"          size="0x14.0" descr="" >
	<field name="p0csrg0_21"                      offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_22"                      offset="0x0.1"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_23"                      offset="0x0.2"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_24"                      offset="0x0.3"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_25"                      offset="0x0.4"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_26"                      offset="0x0.5"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_27"                      offset="0x0.6"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_28"                      offset="0x0.7"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_29"                      offset="0x0.8"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_30"                      offset="0x0.9"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_31"                      offset="0x0.10"   size="0x0.1" access="RO" descr="" />
	<field name="p0csrg1_0"                       offset="0x0.11"   size="0x0.1" access="RO" descr="" />
	<field name="p0csrg1_1"                       offset="0x0.12"   size="0x0.1" access="RO" descr="" />
	<field name="p0csrg1_2"                       offset="0x0.13"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_21"                      offset="0x0.14"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_22"                      offset="0x0.15"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_23"                      offset="0x0.16"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_24"                      offset="0x0.17"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_25"                      offset="0x0.18"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_26"                      offset="0x0.19"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_27"                      offset="0x0.20"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_28"                      offset="0x0.21"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_29"                      offset="0x0.22"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_30"                      offset="0x0.23"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_31"                      offset="0x0.24"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg1_0"                       offset="0x0.25"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg1_1"                       offset="0x0.26"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg1_2"                       offset="0x0.27"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg0_9"                        offset="0x4.0"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_5"                        offset="0x4.1"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_16"                       offset="0x4.2"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_20"                       offset="0x4.3"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_21"                       offset="0x4.4"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_22"                       offset="0x4.5"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_23"                       offset="0x4.6"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_24"                       offset="0x4.7"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_25"                       offset="0x4.8"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_26"                       offset="0x4.9"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_27"                       offset="0x4.10"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_31"                       offset="0x4.11"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_0"                        offset="0x4.12"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_1"                        offset="0x4.13"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_2"                        offset="0x4.14"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_3"                        offset="0x4.15"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_6"                        offset="0x4.16"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_9"                        offset="0x4.17"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_12"                       offset="0x4.18"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_15"                       offset="0x4.19"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_16"                       offset="0x4.20"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_17"                       offset="0x4.21"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_12"                       offset="0x4.22"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_13"                       offset="0x4.23"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_15"                       offset="0x4.24"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_16"                       offset="0x4.25"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_17"                       offset="0x4.26"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_18"                       offset="0x4.27"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_19"                       offset="0x4.28"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg5_5"                        offset="0x4.29"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg5_17"                       offset="0x4.30"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_4"                        offset="0x4.31"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_10"                       offset="0x8.0"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_11"                       offset="0x8.1"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_12"                       offset="0x8.2"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_13"                       offset="0x8.3"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_14"                       offset="0x8.4"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_15"                       offset="0x8.5"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_16"                       offset="0x8.6"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_17"                       offset="0x8.7"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_18"                       offset="0x8.8"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_24"                       offset="0x8.9"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_27"                       offset="0x8.10"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_28"                       offset="0x8.11"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_29"                       offset="0x8.12"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_30"                       offset="0x8.13"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_31"                       offset="0x8.14"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_0"                        offset="0x8.15"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_1"                        offset="0x8.16"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_2"                        offset="0x8.17"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_3"                        offset="0x8.18"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_4"                        offset="0x8.19"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_5"                        offset="0x8.20"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_6"                        offset="0x8.21"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_7"                        offset="0x8.22"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_8"                        offset="0x8.23"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_9"                        offset="0x8.24"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_12"                       offset="0x8.25"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_15"                       offset="0x8.26"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_18"                       offset="0x8.27"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_19"                       offset="0x8.28"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg10_4"                       offset="0x8.29"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg10_7"                       offset="0x8.30"   size="0x0.1" access="RO" descr="" />
	<field name="clear_on_read_executed"          offset="0xc.30"   size="0x0.1" access="RO" descr="" />
	<field name="status"                          offset="0xc.31"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_12"                       offset="0x10.0"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_13"                       offset="0x10.1"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_14"                       offset="0x10.2"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_15"                       offset="0x10.3"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_16"                       offset="0x10.4"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_17"                       offset="0x10.5"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_18"                       offset="0x10.6"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_19"                       offset="0x10.7"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_20"                       offset="0x10.8"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_21"                       offset="0x10.9"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_22"                       offset="0x10.10"  size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_23"                       offset="0x10.11"  size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_24"                       offset="0x10.12"  size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_25"                       offset="0x10.13"  size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_26"                       offset="0x10.14"  size="0x0.1" access="RO" descr="" />
</node>

<node name="sltr_cause_list_uphy7_ext"            size="0x10.0" descr="" >
	<field name="p0csrg0_21"                      offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_22"                      offset="0x0.1"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_23"                      offset="0x0.2"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_24"                      offset="0x0.3"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_25"                      offset="0x0.4"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_26"                      offset="0x0.5"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_27"                      offset="0x0.6"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_28"                      offset="0x0.7"    size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_21"                      offset="0x0.8"    size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_22"                      offset="0x0.9"    size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_23"                      offset="0x0.10"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_24"                      offset="0x0.11"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_25"                      offset="0x0.12"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_26"                      offset="0x0.13"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_27"                      offset="0x0.14"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_28"                      offset="0x0.15"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg0_4"                        offset="0x4.0"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_0"                        offset="0x4.1"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_1"                        offset="0x4.2"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_2"                        offset="0x4.3"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_4"                        offset="0x4.4"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_14"                       offset="0x4.5"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_17"                       offset="0x4.6"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_18"                       offset="0x4.7"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_19"                       offset="0x4.8"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_20"                       offset="0x4.9"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_21"                       offset="0x4.10"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_22"                       offset="0x4.11"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_23"                       offset="0x4.12"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_24"                       offset="0x4.13"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_25"                       offset="0x4.14"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_22"                       offset="0x4.15"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_23"                       offset="0x4.16"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_24"                       offset="0x4.17"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_25"                       offset="0x4.18"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_26"                       offset="0x4.19"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_27"                       offset="0x4.20"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_28"                       offset="0x4.21"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_29"                       offset="0x4.22"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_30"                       offset="0x4.23"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_1"                        offset="0x4.24"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_20"                       offset="0x4.25"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_23"                       offset="0x4.26"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_24"                       offset="0x4.27"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_25"                       offset="0x4.28"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_26"                       offset="0x4.29"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_27"                       offset="0x4.30"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_28"                       offset="0x4.31"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_29"                       offset="0x8.0"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_30"                       offset="0x8.1"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_31"                       offset="0x8.2"    size="0x0.1" access="RO" descr="" />
	<field name="l_lcsrg2_5"                      offset="0x8.3"    size="0x0.1" access="RO" descr="" />
	<field name="l_lcsrg2_6"                      offset="0x8.4"    size="0x0.1" access="RO" descr="" />
	<field name="l_lcsrg2_7"                      offset="0x8.5"    size="0x0.1" access="RO" descr="" />
	<field name="l_lcsrg2_22"                     offset="0x8.6"    size="0x0.1" access="RO" descr="" />
	<field name="l_lcsrg2_23"                     offset="0x8.7"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg0_8"                        offset="0x8.8"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg0_9"                        offset="0x8.9"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg0_10"                       offset="0x8.10"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg0_11"                       offset="0x8.11"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg0_12"                       offset="0x8.12"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg0_13"                       offset="0x8.13"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_0"                        offset="0x8.14"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_1"                        offset="0x8.15"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_2"                        offset="0x8.16"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_3"                        offset="0x8.17"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_4"                        offset="0x8.18"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_5"                        offset="0x8.19"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_6"                        offset="0x8.20"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_7"                        offset="0x8.21"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_8"                        offset="0x8.22"   size="0x0.1" access="RO" descr="" />
	<field name="clear_on_read_executed"          offset="0xc.30"   size="0x0.1" access="RO" descr="" />
	<field name="status"                          offset="0xc.31"   size="0x0.1" access="RO" descr="" />
</node>

<node name="sltr_cause_list_uphy8_dwords_ext"     size="0x14.0" descr="" >
	<field name="serdes_cause_list1"              offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="serdes_cause_list2"              offset="0x4.0"    size="0x4.0" access="RO" descr="" />
	<field name="serdes_cause_list3"              offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="serdes_cause_list4"              offset="0xc.0"    size="0x4.0" access="RO" descr="" />
	<field name="clear_on_read_executed"          offset="0x10.30"  size="0x0.1" access="RO" descr="" />
	<field name="status"                          offset="0x10.31"  size="0x0.1" access="RO" descr="" />
</node>

<node name="sltr_cause_list_uphy8_ext"            size="0x14.0" descr="" >
	<field name="p0csrg0_21"                      offset="0x0.0"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_22"                      offset="0x0.1"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_23"                      offset="0x0.2"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_24"                      offset="0x0.3"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_25"                      offset="0x0.4"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_26"                      offset="0x0.5"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_27"                      offset="0x0.6"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_28"                      offset="0x0.7"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_29"                      offset="0x0.8"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_30"                      offset="0x0.9"    size="0x0.1" access="RO" descr="" />
	<field name="p0csrg0_31"                      offset="0x0.10"   size="0x0.1" access="RO" descr="" />
	<field name="p0csrg1_0"                       offset="0x0.11"   size="0x0.1" access="RO" descr="" />
	<field name="p0csrg1_1"                       offset="0x0.12"   size="0x0.1" access="RO" descr="" />
	<field name="p0csrg1_2"                       offset="0x0.13"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_21"                      offset="0x0.14"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_22"                      offset="0x0.15"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_23"                      offset="0x0.16"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_24"                      offset="0x0.17"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_25"                      offset="0x0.18"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_26"                      offset="0x0.19"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_27"                      offset="0x0.20"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_28"                      offset="0x0.21"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_29"                      offset="0x0.22"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_30"                      offset="0x0.23"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg0_31"                      offset="0x0.24"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg1_0"                       offset="0x0.25"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg1_1"                       offset="0x0.26"   size="0x0.1" access="RO" descr="" />
	<field name="p1csrg1_2"                       offset="0x0.27"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg0_3"                        offset="0x4.0"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg0_22"                       offset="0x4.1"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg0_29"                       offset="0x4.2"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_10"                       offset="0x4.3"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_11"                       offset="0x4.4"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_12"                       offset="0x4.5"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_13"                       offset="0x4.6"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_14"                       offset="0x4.7"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_15"                       offset="0x4.8"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_16"                       offset="0x4.9"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_18"                       offset="0x4.10"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_22"                       offset="0x4.11"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_23"                       offset="0x4.12"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_24"                       offset="0x4.13"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_25"                       offset="0x4.14"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg1_26"                       offset="0x4.15"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_0"                        offset="0x4.16"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_5"                        offset="0x4.17"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_8"                        offset="0x4.18"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_11"                       offset="0x4.19"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_12"                       offset="0x4.20"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg3_13"                       offset="0x4.21"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_8"                        offset="0x4.22"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_9"                        offset="0x4.23"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_8"                        offset="0x4.24"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_9"                        offset="0x4.25"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_10"                       offset="0x4.26"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_11"                       offset="0x4.27"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_12"                       offset="0x4.28"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg2_13"                       offset="0x4.29"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_11"                       offset="0x8.0"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_12"                       offset="0x8.1"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_13"                       offset="0x8.2"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_14"                       offset="0x8.3"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg4_15"                       offset="0x8.4"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg5_1"                        offset="0x8.5"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg5_13"                       offset="0x8.6"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg5_29"                       offset="0x8.7"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_4"                        offset="0x8.8"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_5"                        offset="0x8.9"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_6"                        offset="0x8.10"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_7"                        offset="0x8.11"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_18"                       offset="0x8.12"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_19"                       offset="0x8.13"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_20"                       offset="0x8.14"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_21"                       offset="0x8.15"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_22"                       offset="0x8.16"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_23"                       offset="0x8.17"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_24"                       offset="0x8.18"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_25"                       offset="0x8.19"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_26"                       offset="0x8.20"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg6_27"                       offset="0x8.21"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_14"                       offset="0x8.22"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_15"                       offset="0x8.23"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_16"                       offset="0x8.24"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_17"                       offset="0x8.25"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_18"                       offset="0x8.26"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_19"                       offset="0x8.27"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_20"                       offset="0x8.28"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_21"                       offset="0x8.29"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_26"                       offset="0x8.30"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_27"                       offset="0x8.31"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_28"                       offset="0xc.0"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_29"                       offset="0xc.1"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_30"                       offset="0xc.2"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg7_31"                       offset="0xc.3"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg8_0"                        offset="0xc.4"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg8_1"                        offset="0xc.5"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg8_2"                        offset="0xc.6"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg8_3"                        offset="0xc.7"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg8_4"                        offset="0xc.8"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg8_5"                        offset="0xc.9"    size="0x0.1" access="RO" descr="" />
	<field name="lcsrg8_6"                        offset="0xc.10"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg8_7"                        offset="0xc.11"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg8_8"                        offset="0xc.12"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg10_30"                      offset="0xc.13"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg11_1"                       offset="0xc.14"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg11_2"                       offset="0xc.15"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg11_3"                       offset="0xc.16"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg11_4"                       offset="0xc.17"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg11_5"                       offset="0xc.18"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg11_6"                       offset="0xc.19"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg11_7"                       offset="0xc.20"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg11_8"                       offset="0xc.21"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg11_9"                       offset="0xc.22"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg11_10"                      offset="0xc.23"   size="0x0.1" access="RO" descr="" />
	<field name="lcsrg11_11"                      offset="0xc.24"   size="0x0.1" access="RO" descr="" />
	<field name="clear_on_read_executed"          offset="0x10.30"  size="0x0.1" access="RO" descr="" />
	<field name="status"                          offset="0x10.31"  size="0x0.1" access="RO" descr="" />
</node>

<node name="sltr_non_periodic_non_destructive_7_5_ext" size="0x10.0" descr="" >
	<field name="w_group_exist"                   offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="e_group_exist"                   offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="e_group6"                        offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="e_group5"                        offset="0x4.10"   size="0x0.2" access="RO" descr="" />
	<field name="e_group4"                        offset="0x4.13"   size="0x0.3" access="RO" descr="" />
	<field name="e_group3"                        offset="0x4.17"   size="0x0.2" access="RO" descr="" />
	<field name="e_group2"                        offset="0x4.20"   size="0x0.2" access="RO" descr="" />
	<field name="e_group1"                        offset="0x4.23"   size="0x0.3" access="RO" descr="" />
	<field name="e_group0"                        offset="0x4.27"   size="0x0.5" access="RO" descr="" />
	<field name="w_group4"                        offset="0x8.0"    size="0x0.5" access="RO" descr="" />
	<field name="w_group3"                        offset="0x8.5"    size="0x0.5" access="RO" descr="" />
	<field name="w_group2"                        offset="0x8.10"   size="0x0.5" access="RO" descr="" />
	<field name="w_group1"                        offset="0x8.15"   size="0x0.5" access="RO" descr="" />
	<field name="w_group0"                        offset="0x8.20"   size="0x0.5" access="RO" descr="" />
	<field name="e_group8"                        offset="0x8.26"   size="0x0.2" access="RO" descr="" />
	<field name="e_group7"                        offset="0x8.29"   size="0x0.3" access="RO" descr="" />
	<field name="w_group7"                        offset="0xc.17"   size="0x0.5" access="RO" descr="" />
	<field name="w_group6"                        offset="0xc.22"   size="0x0.5" access="RO" descr="" />
	<field name="w_group5"                        offset="0xc.27"   size="0x0.5" access="RO" descr="" />
</node>

<node name="sltr_non_periodic_non_destructive_ext" size="0x18.0" descr="" >
	<field name="ag_group_exist"                  offset="0x0.26"   size="0x0.1" access="RO" descr="" />
	<field name="ae_group_exist"                  offset="0x0.27"   size="0x0.1" access="RO" descr="" />
	<field name="y_group_exist"                   offset="0x0.28"   size="0x0.1" access="RO" descr="" />
	<field name="ab_group_exist"                  offset="0x0.29"   size="0x0.1" access="RO" descr="" />
	<field name="w_group_exist"                   offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="e_group_exist"                   offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="e_group6"                        offset="0x4.0"    size="0x0.8" access="RO" descr="" />
	<field name="e_group5"                        offset="0x4.10"   size="0x0.2" access="RO" descr="" />
	<field name="e_group4"                        offset="0x4.13"   size="0x0.3" access="RO" descr="" />
	<field name="e_group3"                        offset="0x4.17"   size="0x0.2" access="RO" descr="" />
	<field name="e_group2"                        offset="0x4.20"   size="0x0.2" access="RO" descr="" />
	<field name="e_group1"                        offset="0x4.23"   size="0x0.3" access="RO" descr="" />
	<field name="e_group0"                        offset="0x4.27"   size="0x0.5" access="RO" descr="" />
	<field name="w_group4"                        offset="0x8.0"    size="0x0.5" access="RO" descr="" />
	<field name="w_group3"                        offset="0x8.5"    size="0x0.5" access="RO" descr="" />
	<field name="w_group2"                        offset="0x8.10"   size="0x0.5" access="RO" descr="" />
	<field name="w_group1"                        offset="0x8.15"   size="0x0.5" access="RO" descr="" />
	<field name="w_group0"                        offset="0x8.20"   size="0x0.5" access="RO" descr="" />
	<field name="e_group8"                        offset="0x8.26"   size="0x0.2" access="RO" descr="" />
	<field name="e_group7"                        offset="0x8.29"   size="0x0.3" access="RO" descr="" />
	<field name="w_group10"                       offset="0xc.2"    size="0x0.5" access="RO" descr="" />
	<field name="w_group9"                        offset="0xc.7"    size="0x0.5" access="RO" descr="" />
	<field name="w_group8"                        offset="0xc.12"   size="0x0.5" access="RO" descr="" />
	<field name="w_group7"                        offset="0xc.17"   size="0x0.5" access="RO" descr="" />
	<field name="w_group6"                        offset="0xc.22"   size="0x0.5" access="RO" descr="" />
	<field name="w_group5"                        offset="0xc.27"   size="0x0.5" access="RO" descr="" />
	<field name="ab_group0"                       offset="0x10.3"   size="0x0.3" access="RO" descr="" />
	<field name="w_group15"                       offset="0x10.7"   size="0x0.5" access="RO" descr="" />
	<field name="w_group14"                       offset="0x10.12"  size="0x0.5" access="RO" descr="" />
	<field name="w_group13"                       offset="0x10.17"  size="0x0.5" access="RO" descr="" />
	<field name="w_group12"                       offset="0x10.22"  size="0x0.5" access="RO" descr="" />
	<field name="w_group11"                       offset="0x10.27"  size="0x0.5" access="RO" descr="" />
	<field name="ag_group0"                       offset="0x14.0"   size="0x0.7" access="RO" descr="" />
	<field name="ae_group1"                       offset="0x14.12"  size="0x0.4" access="RO" descr="" />
	<field name="ae_group0"                       offset="0x14.16"  size="0x0.5" access="RO" descr="" />
	<field name="y_group0"                        offset="0x14.23"  size="0x0.9" access="RO" descr="" />
</node>

<node name="sltr_periodic_non_destructive_7_2_ext" size="0xfc.0" descr="" >
	<field name="ad_group_exist"                  offset="0x0.11"   size="0x0.1" access="RO" descr="" />
	<field name="ah_group_exist"                  offset="0x0.12"   size="0x0.1" access="RO" descr="" />
	<field name="zd_group_exist"                  offset="0x0.13"   size="0x0.1" access="RO" descr="" />
	<field name="zc_group_exist"                  offset="0x0.14"   size="0x0.1" access="RO" descr="" />
	<field name="za_group_exist"                  offset="0x0.15"   size="0x0.1" access="RO" descr="" />
	<field name="x_group_exist"                   offset="0x0.16"   size="0x0.1" access="RO" descr="" />
	<field name="w_group_exist"                   offset="0x0.17"   size="0x0.1" access="RO" descr="" />
	<field name="u_group_exist"                   offset="0x0.18"   size="0x0.1" access="RO" descr="" />
	<field name="t_group_exist"                   offset="0x0.19"   size="0x0.1" access="RO" descr="" />
	<field name="ac_group_exist"                  offset="0x0.20"   size="0x0.1" access="RO" descr="" />
	<field name="hb_group_exist"                  offset="0x0.21"   size="0x0.1" access="RO" descr="" />
	<field name="ha_group_exist"                  offset="0x0.22"   size="0x0.1" access="RO" descr="" />
	<field name="g_group_exist"                   offset="0x0.23"   size="0x0.1" access="RO" descr="" />
	<field name="f_group_exist"                   offset="0x0.24"   size="0x0.1" access="RO" descr="" />
	<field name="e_group_exist"                   offset="0x0.25"   size="0x0.1" access="RO" descr="" />
	<field name="d_group_exist"                   offset="0x0.26"   size="0x0.1" access="RO" descr="" />
	<field name="c_group_exist"                   offset="0x0.27"   size="0x0.1" access="RO" descr="" />
	<field name="bc_group_exist"                  offset="0x0.28"   size="0x0.1" access="RO" descr="" />
	<field name="bs_group_exist"                  offset="0x0.29"   size="0x0.1" access="RO" descr="" />
	<field name="af_group_exist"                  offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="afm_group_exist"                 offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="af_group10"                      offset="0x4.0"    size="0x0.5" access="RO" descr="" />
	<field name="afm_group5"                      offset="0x4.5"    size="0x0.7" access="RO" descr="" />
	<field name="afm_group6"                      offset="0x4.12"   size="0x0.7" access="RO" descr="" />
	<field name="afm_group7"                      offset="0x4.19"   size="0x0.6" access="RO" descr="" />
	<field name="afm_group8"                      offset="0x4.25"   size="0x0.4" access="RO" descr="" />
	<field name="afm_group9"                      offset="0x4.29"   size="0x0.3" access="RO" descr="" />
	<field name="af_group1"                       offset="0x8.0"    size="0x0.8" access="RO" descr="" />
	<field name="afm_group2"                      offset="0x8.8"    size="0x0.8" access="RO" descr="" />
	<field name="afm_group3"                      offset="0x8.16"   size="0x0.8" access="RO" descr="" />
	<field name="afm_group4"                      offset="0x8.24"   size="0x0.8" access="RO" descr="" />
	<field name="x_group17"                       offset="0xc.0"    size="0x0.1" access="RO" descr="" />
	<field name="af_group4"                       offset="0xc.1"    size="0x0.7" access="RO" descr="" />
	<field name="af_group3"                       offset="0xc.8"    size="0x0.7" access="RO" descr="" />
	<field name="af_group2"                       offset="0xc.15"   size="0x0.8" access="RO" descr="" />
	<field name="afm_group1"                      offset="0xc.23"   size="0x0.9" access="RO" descr="" />
	<field name="x_group21"                       offset="0x10.0"   size="0x0.1" access="RO" descr="" />
	<field name="af_group9"                       offset="0x10.1"   size="0x0.6" access="RO" descr="" />
	<field name="af_group8"                       offset="0x10.7"   size="0x0.6" access="RO" descr="" />
	<field name="af_group7"                       offset="0x10.13"  size="0x0.6" access="RO" descr="" />
	<field name="af_group6"                       offset="0x10.19"  size="0x0.6" access="RO" descr="" />
	<field name="af_group5"                       offset="0x10.25"  size="0x0.7" access="RO" descr="" />
	<field name="e_group2"                        offset="0x14.0"   size="0x0.2" access="RO" descr="" />
	<field name="bc_group1"                       offset="0x14.2"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group1"                       offset="0x14.6"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group0"                       offset="0x14.12"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group0"                       offset="0x14.16"  size="0x0.6" access="RO" descr="" />
	<field name="af_group12"                      offset="0x14.22"  size="0x0.5" access="RO" descr="" />
	<field name="af_group11"                      offset="0x14.27"  size="0x0.5" access="RO" descr="" />
	<field name="e_group3"                        offset="0x18.0"   size="0x0.2" access="RO" descr="" />
	<field name="bc_group4"                       offset="0x18.2"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group4"                       offset="0x18.6"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group3"                       offset="0x18.12"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group3"                       offset="0x18.16"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group2"                       offset="0x18.22"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group2"                       offset="0x18.26"  size="0x0.6" access="RO" descr="" />
	<field name="e_group4"                        offset="0x1c.0"   size="0x0.2" access="RO" descr="" />
	<field name="bc_group7"                       offset="0x1c.2"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group7"                       offset="0x1c.6"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group6"                       offset="0x1c.12"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group6"                       offset="0x1c.16"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group5"                       offset="0x1c.22"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group5"                       offset="0x1c.26"  size="0x0.6" access="RO" descr="" />
	<field name="e_group5"                        offset="0x20.0"   size="0x0.2" access="RO" descr="" />
	<field name="bc_group10"                      offset="0x20.2"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group10"                      offset="0x20.6"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group9"                       offset="0x20.12"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group9"                       offset="0x20.16"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group8"                       offset="0x20.22"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group8"                       offset="0x20.26"  size="0x0.6" access="RO" descr="" />
	<field name="e_group8"                        offset="0x24.0"   size="0x0.2" access="RO" descr="" />
	<field name="bc_group13"                      offset="0x24.2"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group13"                      offset="0x24.6"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group12"                      offset="0x24.12"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group12"                      offset="0x24.16"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group11"                      offset="0x24.22"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group11"                      offset="0x24.26"  size="0x0.6" access="RO" descr="" />
	<field name="t_group5"                        offset="0x28.0"   size="0x0.2" access="RO" descr="" />
	<field name="c_group0"                        offset="0x28.2"   size="0x0.10" access="RO" descr="" />
	<field name="bc_group15"                      offset="0x28.12"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group15"                      offset="0x28.16"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group14"                      offset="0x28.22"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group14"                      offset="0x28.26"  size="0x0.6" access="RO" descr="" />
	<field name="e_group0"                        offset="0x2c.0"   size="0x0.6" access="RO" descr="" />
	<field name="c_group1"                        offset="0x2c.6"   size="0x0.10" access="RO" descr="" />
	<field name="bc_group16"                      offset="0x2c.16"  size="0x0.16" access="RO" descr="" />
	<field name="x_group24"                       offset="0x30.0"   size="0x0.1" access="RO" descr="" />
	<field name="x_group23"                       offset="0x30.1"   size="0x0.1" access="RO" descr="" />
	<field name="c_group4"                        offset="0x30.2"   size="0x0.10" access="RO" descr="" />
	<field name="c_group3"                        offset="0x30.12"  size="0x0.10" access="RO" descr="" />
	<field name="c_group2"                        offset="0x30.22"  size="0x0.10" access="RO" descr="" />
	<field name="x_group26"                       offset="0x34.0"   size="0x0.1" access="RO" descr="" />
	<field name="x_group25"                       offset="0x34.1"   size="0x0.1" access="RO" descr="" />
	<field name="c_group7"                        offset="0x34.2"   size="0x0.10" access="RO" descr="" />
	<field name="c_group6"                        offset="0x34.12"  size="0x0.10" access="RO" descr="" />
	<field name="c_group5"                        offset="0x34.22"  size="0x0.10" access="RO" descr="" />
	<field name="x_group28"                       offset="0x38.0"   size="0x0.1" access="RO" descr="" />
	<field name="x_group27"                       offset="0x38.1"   size="0x0.1" access="RO" descr="" />
	<field name="c_group10"                       offset="0x38.2"   size="0x0.10" access="RO" descr="" />
	<field name="c_group9"                        offset="0x38.12"  size="0x0.10" access="RO" descr="" />
	<field name="c_group8"                        offset="0x38.22"  size="0x0.10" access="RO" descr="" />
	<field name="x_group29"                       offset="0x3c.0"   size="0x0.2" access="RO" descr="" />
	<field name="d_group0"                        offset="0x3c.2"   size="0x0.10" access="RO" descr="" />
	<field name="c_group12"                       offset="0x3c.12"  size="0x0.10" access="RO" descr="" />
	<field name="c_group11"                       offset="0x3c.22"  size="0x0.10" access="RO" descr="" />
	<field name="d_group3"                        offset="0x40.2"   size="0x0.10" access="RO" descr="" />
	<field name="d_group2"                        offset="0x40.12"  size="0x0.10" access="RO" descr="" />
	<field name="d_group1"                        offset="0x40.22"  size="0x0.10" access="RO" descr="" />
	<field name="d_group6"                        offset="0x44.2"   size="0x0.10" access="RO" descr="" />
	<field name="d_group5"                        offset="0x44.12"  size="0x0.10" access="RO" descr="" />
	<field name="d_group4"                        offset="0x44.22"  size="0x0.10" access="RO" descr="" />
	<field name="d_group9"                        offset="0x48.2"   size="0x0.10" access="RO" descr="" />
	<field name="d_group8"                        offset="0x48.12"  size="0x0.10" access="RO" descr="" />
	<field name="d_group7"                        offset="0x48.22"  size="0x0.10" access="RO" descr="" />
	<field name="d_group12"                       offset="0x4c.2"   size="0x0.10" access="RO" descr="" />
	<field name="d_group11"                       offset="0x4c.12"  size="0x0.10" access="RO" descr="" />
	<field name="d_group10"                       offset="0x4c.22"  size="0x0.10" access="RO" descr="" />
	<field name="f_group0"                        offset="0x50.2"   size="0x0.6" access="RO" descr="" />
	<field name="e_group7"                        offset="0x50.8"   size="0x0.3" access="RO" descr="" />
	<field name="e_group6"                        offset="0x50.11"  size="0x0.8" access="RO" descr="" />
	<field name="e_group1"                        offset="0x50.19"  size="0x0.3" access="RO" descr="" />
	<field name="d_group13"                       offset="0x50.22"  size="0x0.10" access="RO" descr="" />
	<field name="g_group1"                        offset="0x54.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group0"                        offset="0x54.16"  size="0x0.16" access="RO" descr="" />
	<field name="g_group9"                        offset="0x58.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group3"                        offset="0x58.16"  size="0x0.16" access="RO" descr="" />
	<field name="g_group5"                        offset="0x5c.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group4"                        offset="0x5c.16"  size="0x0.16" access="RO" descr="" />
	<field name="g_group7"                        offset="0x60.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group6"                        offset="0x60.16"  size="0x0.16" access="RO" descr="" />
	<field name="g_group10"                       offset="0x64.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group8"                        offset="0x64.16"  size="0x0.16" access="RO" descr="" />
	<field name="ac_group3"                       offset="0x68.2"   size="0x0.7" access="RO" descr="" />
	<field name="ac_group2"                       offset="0x68.9"   size="0x0.7" access="RO" descr="" />
	<field name="g_group11"                       offset="0x68.16"  size="0x0.16" access="RO" descr="" />
	<field name="ha_group"                        offset="0x6c.24"  size="0x10.0" access="RO" high_bound="15" low_bound="0" descr="" />
	<field name="hb_group"                        offset="0x7c.24"  size="0x10.0" access="RO" high_bound="15" low_bound="0" descr="" />
	<field name="t_group1"                        offset="0x8c.0"   size="0x0.16" access="RO" descr="" />
	<field name="t_group0"                        offset="0x8c.16"  size="0x0.16" access="RO" descr="" />
	<field name="t_group4"                        offset="0x90.0"   size="0x0.8" access="RO" descr="" />
	<field name="t_group3"                        offset="0x90.8"   size="0x0.8" access="RO" descr="" />
	<field name="t_group2"                        offset="0x90.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group17"                       offset="0x94.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group16"                       offset="0x94.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group19"                       offset="0x98.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group18"                       offset="0x98.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group21"                       offset="0x9c.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group20"                       offset="0x9c.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group23"                       offset="0xa0.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group22"                       offset="0xa0.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group1"                        offset="0xa4.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group0"                        offset="0xa4.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group3"                        offset="0xa8.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group2"                        offset="0xa8.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group5"                        offset="0xac.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group4"                        offset="0xac.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group7"                        offset="0xb0.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group6"                        offset="0xb0.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group9"                        offset="0xb4.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group8"                        offset="0xb4.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group11"                       offset="0xb8.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group10"                       offset="0xb8.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group13"                       offset="0xbc.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group12"                       offset="0xbc.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group15"                       offset="0xc0.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group14"                       offset="0xc0.16"  size="0x0.16" access="RO" descr="" />
	<field name="w_group5"                        offset="0xc4.2"   size="0x0.5" access="RO" descr="" />
	<field name="w_group4"                        offset="0xc4.7"   size="0x0.5" access="RO" descr="" />
	<field name="w_group3"                        offset="0xc4.12"  size="0x0.5" access="RO" descr="" />
	<field name="w_group2"                        offset="0xc4.17"  size="0x0.5" access="RO" descr="" />
	<field name="w_group1"                        offset="0xc4.22"  size="0x0.5" access="RO" descr="" />
	<field name="w_group0"                        offset="0xc4.27"  size="0x0.5" access="RO" descr="" />
	<field name="x_group6"                        offset="0xc8.0"   size="0x0.4" access="RO" descr="" />
	<field name="x_group2"                        offset="0xc8.4"   size="0x0.6" access="RO" descr="" />
	<field name="x_group1"                        offset="0xc8.10"  size="0x0.6" access="RO" descr="" />
	<field name="x_group0"                        offset="0xc8.16"  size="0x0.6" access="RO" descr="" />
	<field name="w_group7"                        offset="0xc8.22"  size="0x0.5" access="RO" descr="" />
	<field name="w_group6"                        offset="0xc8.27"  size="0x0.5" access="RO" descr="" />
	<field name="x_group30"                       offset="0xcc.0"   size="0x0.3" access="RO" descr="" />
	<field name="x_group11"                       offset="0xcc.3"   size="0x0.7" access="RO" descr="" />
	<field name="x_group10"                       offset="0xcc.10"  size="0x0.4" access="RO" descr="" />
	<field name="x_group9"                        offset="0xcc.14"  size="0x0.7" access="RO" descr="" />
	<field name="x_group8"                        offset="0xcc.21"  size="0x0.4" access="RO" descr="" />
	<field name="x_group5"                        offset="0xcc.25"  size="0x0.7" access="RO" descr="" />
	<field name="x_group18"                       offset="0xd0.2"   size="0x0.4" access="RO" descr="" />
	<field name="x_group14"                       offset="0xd0.6"   size="0x0.4" access="RO" descr="" />
	<field name="x_group13"                       offset="0xd0.10"  size="0x0.7" access="RO" descr="" />
	<field name="x_group12"                       offset="0xd0.17"  size="0x0.4" access="RO" descr="" />
	<field name="x_group3"                        offset="0xd0.21"  size="0x0.7" access="RO" descr="" />
	<field name="x_group4"                        offset="0xd0.28"  size="0x0.4" access="RO" descr="" />
	<field name="za_group0"                       offset="0xd4.0"   size="0x0.5" access="RO" descr="" />
	<field name="x_group22"                       offset="0xd4.5"   size="0x0.4" access="RO" descr="" />
	<field name="x_group16"                       offset="0xd4.9"   size="0x0.16" access="RO" descr="" />
	<field name="x_group15"                       offset="0xd4.25"  size="0x0.7" access="RO" descr="" />
	<field name="x_group20"                       offset="0xd8.2"   size="0x0.14" access="RO" descr="" />
	<field name="x_group19"                       offset="0xd8.16"  size="0x0.16" access="RO" descr="" />
	<field name="za_group3"                       offset="0xdc.2"   size="0x0.6" access="RO" descr="" />
	<field name="za_group2"                       offset="0xdc.8"   size="0x0.6" access="RO" descr="" />
	<field name="za_group1"                       offset="0xdc.14"  size="0x0.5" access="RO" descr="" />
	<field name="x_group7"                        offset="0xdc.19"  size="0x0.13" access="RO" descr="" />
	<field name="ah_group5"                       offset="0xe0.0"   size="0x0.4" access="RO" descr="" />
	<field name="zc_group9"                       offset="0xe0.4"   size="0x0.4" access="RO" descr="" />
	<field name="zc_group8"                       offset="0xe0.8"   size="0x0.4" access="RO" descr="" />
	<field name="zc_group7"                       offset="0xe0.12"  size="0x0.4" access="RO" descr="" />
	<field name="zc_group6"                       offset="0xe0.16"  size="0x0.4" access="RO" descr="" />
	<field name="za_group5"                       offset="0xe0.20"  size="0x0.6" access="RO" descr="" />
	<field name="za_group4"                       offset="0xe0.26"  size="0x0.6" access="RO" descr="" />
	<field name="ah_group3"                       offset="0xe4.1"   size="0x0.7" access="RO" descr="" />
	<field name="ah_group2"                       offset="0xe4.8"   size="0x0.5" access="RO" descr="" />
	<field name="ah_group1"                       offset="0xe4.13"  size="0x0.5" access="RO" descr="" />
	<field name="ah_group7"                       offset="0xe4.18"  size="0x0.4" access="RO" descr="" />
	<field name="ah_group6"                       offset="0xe4.22"  size="0x0.5" access="RO" descr="" />
	<field name="zd_group0"                       offset="0xe4.27"  size="0x0.5" access="RO" descr="" />
	<field name="ad_group11"                      offset="0xe8.4"   size="0x0.11" access="RO" descr="" />
	<field name="ad_group10"                      offset="0xe8.15"  size="0x0.11" access="RO" descr="" />
	<field name="ah_group4"                       offset="0xe8.26"  size="0x0.6" access="RO" descr="" />
	<field name="ad_group13"                      offset="0xec.10"  size="0x0.11" access="RO" descr="" />
	<field name="ad_group12"                      offset="0xec.21"  size="0x0.11" access="RO" descr="" />
	<field name="ad_group15"                      offset="0xf0.10"  size="0x0.11" access="RO" descr="" />
	<field name="ad_group14"                      offset="0xf0.21"  size="0x0.11" access="RO" descr="" />
	<field name="ad_group17"                      offset="0xf4.10"  size="0x0.11" access="RO" descr="" />
	<field name="ad_group16"                      offset="0xf4.21"  size="0x0.11" access="RO" descr="" />
	<field name="ad_group19"                      offset="0xf8.10"  size="0x0.11" access="RO" descr="" />
	<field name="ad_group18"                      offset="0xf8.21"  size="0x0.11" access="RO" descr="" />
</node>

<node name="sltr_periodic_non_destructive_7_2_part2_ext" size="0x108.0" descr="" >
	<field name="s_group_exist"                   offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="e_group_prime_exist"             offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="s_group19"                       offset="0x4.18"   size="0x0.3" access="RO" descr="" />
	<field name="s_group18"                       offset="0x4.21"   size="0x0.4" access="RO" descr="" />
	<field name="s_group17"                       offset="0x4.25"   size="0x0.6" access="RO" descr="" />
	<field name="s_group16"                       offset="0x4.31"   size="0x0.1" access="RO" descr="" />
	<field name="e_group_prime"                   offset="0x8.0"    size="0x80.0" subnode="ef_sltr_afe_prime_v1_ext" access="RO" high_bound="15" low_bound="0" descr="" />
	<field name="s_group"                         offset="0x88.28"  size="0x80.0" access="RO" high_bound="255" low_bound="0" descr="" />
</node>

<node name="sltr_periodic_non_destructive_7_5_ext" size="0xd8.0" descr="" >
	<field name="d_group_exist"                   offset="0x0.23"   size="0x0.1" access="RO" descr="" />
	<field name="c_group_exist"                   offset="0x0.24"   size="0x0.1" access="RO" descr="" />
	<field name="bs_group_exist"                  offset="0x0.25"   size="0x0.1" access="RO" descr="" />
	<field name="bc_group_exist"                  offset="0x0.26"   size="0x0.1" access="RO" descr="" />
	<field name="af_group_exist"                  offset="0x0.27"   size="0x0.1" access="RO" descr="" />
	<field name="afm_group_exist"                 offset="0x0.28"   size="0x0.1" access="RO" descr="" />
	<field name="f_group_exist"                   offset="0x0.29"   size="0x0.1" access="RO" descr="" />
	<field name="t_group_exist"                   offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="af_group16"                      offset="0x4.16"   size="0x0.4" access="RO" descr="" />
	<field name="af_group15"                      offset="0x4.20"   size="0x0.4" access="RO" descr="" />
	<field name="af_group14"                      offset="0x4.24"   size="0x0.4" access="RO" descr="" />
	<field name="af_group13"                      offset="0x4.28"   size="0x0.4" access="RO" descr="" />
	<field name="afm_group5"                      offset="0x8.3"    size="0x0.7" access="RO" descr="" />
	<field name="afm_group6"                      offset="0x8.11"   size="0x0.7" access="RO" descr="" />
	<field name="afm_group7"                      offset="0x8.18"   size="0x0.6" access="RO" descr="" />
	<field name="afm_group8"                      offset="0x8.25"   size="0x0.4" access="RO" descr="" />
	<field name="afm_group9"                      offset="0x8.29"   size="0x0.3" access="RO" descr="" />
	<field name="f_group0"                        offset="0xc.8"    size="0x0.6" access="RO" descr="" />
	<field name="afm_group3"                      offset="0xc.15"   size="0x0.8" access="RO" descr="" />
	<field name="afm_group4"                      offset="0xc.24"   size="0x0.8" access="RO" descr="" />
	<field name="afm_group2"                      offset="0x10.0"   size="0x0.8" access="RO" descr="" />
	<field name="afm_group1"                      offset="0x10.10"  size="0x0.9" access="RO" descr="" />
	<field name="af_group1"                       offset="0x10.21"  size="0x0.8" access="RO" descr="" />
	<field name="af_group2"                       offset="0x14.0"   size="0x0.8" access="RO" descr="" />
	<field name="af_group3"                       offset="0x14.10"  size="0x0.7" access="RO" descr="" />
	<field name="af_group4"                       offset="0x14.19"  size="0x0.7" access="RO" descr="" />
	<field name="m_group0"                        offset="0x14.28"  size="0x0.4" access="RO" descr="" />
	<field name="af_group5"                       offset="0x18.0"   size="0x0.7" access="RO" descr="" />
	<field name="af_group6"                       offset="0x18.9"   size="0x0.6" access="RO" descr="" />
	<field name="af_group7"                       offset="0x18.17"  size="0x0.6" access="RO" descr="" />
	<field name="af_group8"                       offset="0x18.25"  size="0x0.6" access="RO" descr="" />
	<field name="af_group9"                       offset="0x1c.0"   size="0x0.6" access="RO" descr="" />
	<field name="af_group10"                      offset="0x1c.8"   size="0x0.5" access="RO" descr="" />
	<field name="af_group11"                      offset="0x1c.15"  size="0x0.5" access="RO" descr="" />
	<field name="af_group12"                      offset="0x1c.22"  size="0x0.5" access="RO" descr="" />
	<field name="bs_group0"                       offset="0x20.0"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group0"                       offset="0x20.6"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group1"                       offset="0x20.11"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group1"                       offset="0x20.17"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group2"                       offset="0x20.22"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group2"                       offset="0x20.28"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group3"                       offset="0x24.0"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group3"                       offset="0x24.6"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group4"                       offset="0x24.11"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group4"                       offset="0x24.17"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group5"                       offset="0x24.22"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group5"                       offset="0x24.28"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group6"                       offset="0x28.0"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group6"                       offset="0x28.6"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group7"                       offset="0x28.11"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group7"                       offset="0x28.17"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group8"                       offset="0x28.22"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group8"                       offset="0x28.28"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group9"                       offset="0x2c.0"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group9"                       offset="0x2c.6"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group10"                      offset="0x2c.11"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group10"                      offset="0x2c.17"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group11"                      offset="0x2c.22"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group11"                      offset="0x2c.28"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group12"                      offset="0x30.0"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group12"                      offset="0x30.6"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group13"                      offset="0x30.11"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group13"                      offset="0x30.17"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group14"                      offset="0x30.22"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group14"                      offset="0x30.28"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group15"                      offset="0x34.0"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group15"                      offset="0x34.6"   size="0x0.4" access="RO" descr="" />
	<field name="c_group0"                        offset="0x34.11"  size="0x0.10" access="RO" descr="" />
	<field name="c_group1"                        offset="0x34.22"  size="0x0.10" access="RO" descr="" />
	<field name="c_group2"                        offset="0x38.0"   size="0x0.10" access="RO" descr="" />
	<field name="c_group3"                        offset="0x38.11"  size="0x0.10" access="RO" descr="" />
	<field name="c_group4"                        offset="0x38.22"  size="0x0.10" access="RO" descr="" />
	<field name="c_group5"                        offset="0x3c.0"   size="0x0.10" access="RO" descr="" />
	<field name="c_group6"                        offset="0x3c.11"  size="0x0.10" access="RO" descr="" />
	<field name="c_group7"                        offset="0x3c.22"  size="0x0.10" access="RO" descr="" />
	<field name="c_group8"                        offset="0x40.0"   size="0x0.10" access="RO" descr="" />
	<field name="c_group9"                        offset="0x40.11"  size="0x0.10" access="RO" descr="" />
	<field name="c_group10"                       offset="0x40.22"  size="0x0.10" access="RO" descr="" />
	<field name="c_group11"                       offset="0x44.0"   size="0x0.10" access="RO" descr="" />
	<field name="c_group12"                       offset="0x44.11"  size="0x0.10" access="RO" descr="" />
	<field name="d_group0"                        offset="0x44.22"  size="0x0.10" access="RO" descr="" />
	<field name="d_group1"                        offset="0x48.0"   size="0x0.10" access="RO" descr="" />
	<field name="d_group2"                        offset="0x48.11"  size="0x0.10" access="RO" descr="" />
	<field name="d_group3"                        offset="0x48.22"  size="0x0.10" access="RO" descr="" />
	<field name="d_group4"                        offset="0x4c.0"   size="0x0.10" access="RO" descr="" />
	<field name="d_group5"                        offset="0x4c.11"  size="0x0.10" access="RO" descr="" />
	<field name="d_group6"                        offset="0x4c.22"  size="0x0.10" access="RO" descr="" />
	<field name="d_group7"                        offset="0x50.0"   size="0x0.10" access="RO" descr="" />
	<field name="d_group8"                        offset="0x50.11"  size="0x0.10" access="RO" descr="" />
	<field name="d_group9"                        offset="0x50.22"  size="0x0.10" access="RO" descr="" />
	<field name="d_group10"                       offset="0x54.0"   size="0x0.10" access="RO" descr="" />
	<field name="d_group11"                       offset="0x54.11"  size="0x0.10" access="RO" descr="" />
	<field name="d_group12"                       offset="0x54.22"  size="0x0.10" access="RO" descr="" />
	<field name="za_group4"                       offset="0x58.2"   size="0x0.6" access="RO" descr="" />
	<field name="za_group3"                       offset="0x58.8"   size="0x0.6" access="RO" descr="" />
	<field name="za_group2"                       offset="0x58.14"  size="0x0.6" access="RO" descr="" />
	<field name="za_group1"                       offset="0x58.20"  size="0x0.6" access="RO" descr="" />
	<field name="za_group0"                       offset="0x58.26"  size="0x0.6" access="RO" descr="" />
	<field name="zd_group0"                       offset="0x5c.20"  size="0x0.5" access="RO" descr="" />
	<field name="za_group5"                       offset="0x5c.26"  size="0x0.6" access="RO" descr="" />
	<field name="x_group1"                        offset="0x64.0"   size="0x0.16" access="RO" descr="" />
	<field name="x_group0"                        offset="0x64.16"  size="0x0.16" access="RO" descr="" />
	<field name="x_group5"                        offset="0x68.0"   size="0x0.6" access="RO" descr="" />
	<field name="x_group4"                        offset="0x68.6"   size="0x0.4" access="RO" descr="" />
	<field name="x_group3"                        offset="0x68.10"  size="0x0.6" access="RO" descr="" />
	<field name="x_group2"                        offset="0x68.16"  size="0x0.16" access="RO" descr="" />
	<field name="x_group7"                        offset="0x6c.15"  size="0x0.13" access="RO" descr="" />
	<field name="x_group6"                        offset="0x6c.28"  size="0x0.4" access="RO" descr="" />
	<field name="u_group1"                        offset="0x70.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group0"                        offset="0x70.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group3"                        offset="0x74.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group2"                        offset="0x74.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group5"                        offset="0x78.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group4"                        offset="0x78.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group7"                        offset="0x7c.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group6"                        offset="0x7c.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group9"                        offset="0x80.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group8"                        offset="0x80.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group11"                       offset="0x84.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group10"                       offset="0x84.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group13"                       offset="0x88.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group12"                       offset="0x88.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group15"                       offset="0x8c.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group14"                       offset="0x8c.16"  size="0x0.16" access="RO" descr="" />
	<field name="ha_group"                        offset="0x90.24"  size="0x10.0" access="RO" high_bound="15" low_bound="0" descr="" />
	<field name="hb_group"                        offset="0xa0.24"  size="0x10.0" access="RO" high_bound="15" low_bound="0" descr="" />
	<field name="t_group1"                        offset="0xb0.0"   size="0x0.16" access="RO" descr="" />
	<field name="t_group0"                        offset="0xb0.16"  size="0x0.16" access="RO" descr="" />
	<field name="t_group4"                        offset="0xb4.0"   size="0x0.8" access="RO" descr="" />
	<field name="t_group3"                        offset="0xb4.8"   size="0x0.8" access="RO" descr="" />
	<field name="t_group2"                        offset="0xb4.16"  size="0x0.16" access="RO" descr="" />
	<field name="t_group5"                        offset="0xb8.30"  size="0x0.2" access="RO" descr="" />
	<field name="g_group1"                        offset="0xbc.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group0"                        offset="0xbc.16"  size="0x0.16" access="RO" descr="" />
	<field name="g_group3"                        offset="0xc0.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group2"                        offset="0xc0.16"  size="0x0.16" access="RO" descr="" />
	<field name="g_group5"                        offset="0xc4.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group4"                        offset="0xc4.16"  size="0x0.16" access="RO" descr="" />
	<field name="g_group7"                        offset="0xc8.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group6"                        offset="0xc8.16"  size="0x0.16" access="RO" descr="" />
	<field name="g_group9"                        offset="0xcc.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group8"                        offset="0xcc.16"  size="0x0.16" access="RO" descr="" />
	<field name="ah_group2"                       offset="0xd0.6"   size="0x0.5" access="RO" descr="" />
	<field name="ah_group1"                       offset="0xd0.11"  size="0x0.5" access="RO" descr="" />
	<field name="ah_group7"                       offset="0xd4.6"   size="0x0.4" access="RO" descr="" />
	<field name="ah_group6"                       offset="0xd4.10"  size="0x0.5" access="RO" descr="" />
	<field name="ah_group5"                       offset="0xd4.15"  size="0x0.4" access="RO" descr="" />
	<field name="ah_group4"                       offset="0xd4.19"  size="0x0.6" access="RO" descr="" />
	<field name="ah_group3"                       offset="0xd4.25"  size="0x0.7" access="RO" descr="" />
</node>

<node name="sltr_periodic_non_destructive_ext"    size="0x124.0" descr="" >
	<field name="v_group_exist"                   offset="0x0.11"   size="0x0.1" access="RO" descr="" />
	<field name="t_group_exist"                   offset="0x0.12"   size="0x0.1" access="RO" descr="" />
	<field name="qb_group_exist"                  offset="0x0.13"   size="0x0.1" access="RO" descr="" />
	<field name="q_group_exist"                   offset="0x0.14"   size="0x0.1" access="RO" descr="" />
	<field name="qc_group_exist"                  offset="0x0.15"   size="0x0.1" access="RO" descr="" />
	<field name="p_group_exist"                   offset="0x0.16"   size="0x0.1" access="RO" descr="" />
	<field name="od_group_exist"                  offset="0x0.17"   size="0x0.1" access="RO" descr="" />
	<field name="oc_group_exist"                  offset="0x0.18"   size="0x0.1" access="RO" descr="" />
	<field name="ob_group_exist"                  offset="0x0.19"   size="0x0.1" access="RO" descr="" />
	<field name="oa_group_exist"                  offset="0x0.20"   size="0x0.1" access="RO" descr="" />
	<field name="qa_group_exist"                  offset="0x0.21"   size="0x0.1" access="RO" descr="" />
	<field name="i_group_exist"                   offset="0x0.22"   size="0x0.1" access="RO" descr="" />
	<field name="d_group_exist"                   offset="0x0.23"   size="0x0.1" access="RO" descr="" />
	<field name="c_group_exist"                   offset="0x0.24"   size="0x0.1" access="RO" descr="" />
	<field name="bs_group_exist"                  offset="0x0.25"   size="0x0.1" access="RO" descr="" />
	<field name="bc_group_exist"                  offset="0x0.26"   size="0x0.1" access="RO" descr="" />
	<field name="af_group_exist"                  offset="0x0.27"   size="0x0.1" access="RO" descr="" />
	<field name="afm_group_exist"                 offset="0x0.28"   size="0x0.1" access="RO" descr="" />
	<field name="f_group_exist"                   offset="0x0.29"   size="0x0.1" access="RO" descr="" />
	<field name="m_group_exist"                   offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="m_group5"                        offset="0x4.0"    size="0x0.10" access="RO" descr="" />
	<field name="m_group3"                        offset="0x4.10"   size="0x0.10" access="RO" descr="" />
	<field name="m_group4"                        offset="0x4.20"   size="0x0.10" access="RO" descr="" />
	<field name="afm_group5"                      offset="0xc.0"    size="0x0.5" access="RO" descr="" />
	<field name="afm_group4"                      offset="0xc.7"    size="0x0.6" access="RO" descr="" />
	<field name="afm_group3"                      offset="0xc.15"   size="0x0.8" access="RO" descr="" />
	<field name="f_group0"                        offset="0xc.23"   size="0x0.6" access="RO" descr="" />
	<field name="afm_group2"                      offset="0x10.0"   size="0x0.8" access="RO" descr="" />
	<field name="afm_group1"                      offset="0x10.10"  size="0x0.9" access="RO" descr="" />
	<field name="af_group1"                       offset="0x10.21"  size="0x0.8" access="RO" descr="" />
	<field name="af_group2"                       offset="0x14.0"   size="0x0.8" access="RO" descr="" />
	<field name="af_group3"                       offset="0x14.10"  size="0x0.7" access="RO" descr="" />
	<field name="af_group4"                       offset="0x14.19"  size="0x0.7" access="RO" descr="" />
	<field name="m_group0"                        offset="0x14.28"  size="0x0.4" access="RO" descr="" />
	<field name="af_group5"                       offset="0x18.0"   size="0x0.7" access="RO" descr="" />
	<field name="af_group6"                       offset="0x18.9"   size="0x0.6" access="RO" descr="" />
	<field name="af_group7"                       offset="0x18.17"  size="0x0.6" access="RO" descr="" />
	<field name="af_group8"                       offset="0x18.25"  size="0x0.6" access="RO" descr="" />
	<field name="af_group9"                       offset="0x1c.0"   size="0x0.6" access="RO" descr="" />
	<field name="af_group10"                      offset="0x1c.8"   size="0x0.5" access="RO" descr="" />
	<field name="af_group11"                      offset="0x1c.15"  size="0x0.5" access="RO" descr="" />
	<field name="af_group12"                      offset="0x1c.22"  size="0x0.5" access="RO" descr="" />
	<field name="bs_group0"                       offset="0x20.0"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group0"                       offset="0x20.6"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group1"                       offset="0x20.11"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group1"                       offset="0x20.17"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group2"                       offset="0x20.22"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group2"                       offset="0x20.28"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group3"                       offset="0x24.0"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group3"                       offset="0x24.6"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group4"                       offset="0x24.11"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group4"                       offset="0x24.17"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group5"                       offset="0x24.22"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group5"                       offset="0x24.28"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group6"                       offset="0x28.0"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group6"                       offset="0x28.6"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group7"                       offset="0x28.11"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group7"                       offset="0x28.17"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group8"                       offset="0x28.22"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group8"                       offset="0x28.28"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group9"                       offset="0x2c.0"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group9"                       offset="0x2c.6"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group10"                      offset="0x2c.11"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group10"                      offset="0x2c.17"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group11"                      offset="0x2c.22"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group11"                      offset="0x2c.28"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group12"                      offset="0x30.0"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group12"                      offset="0x30.6"   size="0x0.4" access="RO" descr="" />
	<field name="bs_group13"                      offset="0x30.11"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group13"                      offset="0x30.17"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group14"                      offset="0x30.22"  size="0x0.6" access="RO" descr="" />
	<field name="bc_group14"                      offset="0x30.28"  size="0x0.4" access="RO" descr="" />
	<field name="bs_group15"                      offset="0x34.0"   size="0x0.6" access="RO" descr="" />
	<field name="bc_group15"                      offset="0x34.6"   size="0x0.4" access="RO" descr="" />
	<field name="c_group0"                        offset="0x34.11"  size="0x0.10" access="RO" descr="" />
	<field name="c_group1"                        offset="0x34.22"  size="0x0.10" access="RO" descr="" />
	<field name="c_group2"                        offset="0x38.0"   size="0x0.10" access="RO" descr="" />
	<field name="c_group3"                        offset="0x38.11"  size="0x0.10" access="RO" descr="" />
	<field name="c_group4"                        offset="0x38.22"  size="0x0.10" access="RO" descr="" />
	<field name="c_group5"                        offset="0x3c.0"   size="0x0.10" access="RO" descr="" />
	<field name="c_group6"                        offset="0x3c.11"  size="0x0.10" access="RO" descr="" />
	<field name="c_group7"                        offset="0x3c.22"  size="0x0.10" access="RO" descr="" />
	<field name="c_group8"                        offset="0x40.0"   size="0x0.10" access="RO" descr="" />
	<field name="c_group9"                        offset="0x40.11"  size="0x0.10" access="RO" descr="" />
	<field name="c_group10"                       offset="0x40.22"  size="0x0.10" access="RO" descr="" />
	<field name="c_group11"                       offset="0x44.0"   size="0x0.10" access="RO" descr="" />
	<field name="c_group12"                       offset="0x44.11"  size="0x0.10" access="RO" descr="" />
	<field name="d_group0"                        offset="0x44.22"  size="0x0.10" access="RO" descr="" />
	<field name="d_group1"                        offset="0x48.0"   size="0x0.10" access="RO" descr="" />
	<field name="d_group2"                        offset="0x48.11"  size="0x0.10" access="RO" descr="" />
	<field name="d_group3"                        offset="0x48.22"  size="0x0.10" access="RO" descr="" />
	<field name="d_group4"                        offset="0x4c.0"   size="0x0.10" access="RO" descr="" />
	<field name="d_group5"                        offset="0x4c.11"  size="0x0.10" access="RO" descr="" />
	<field name="d_group6"                        offset="0x4c.22"  size="0x0.10" access="RO" descr="" />
	<field name="d_group7"                        offset="0x50.0"   size="0x0.10" access="RO" descr="" />
	<field name="d_group8"                        offset="0x50.11"  size="0x0.10" access="RO" descr="" />
	<field name="d_group9"                        offset="0x50.22"  size="0x0.10" access="RO" descr="" />
	<field name="d_group10"                       offset="0x54.0"   size="0x0.10" access="RO" descr="" />
	<field name="d_group11"                       offset="0x54.11"  size="0x0.10" access="RO" descr="" />
	<field name="d_group12"                       offset="0x54.22"  size="0x0.10" access="RO" descr="" />
	<field name="i_group4"                        offset="0x58.0"   size="0x0.8" access="RO" descr="" />
	<field name="i_group3"                        offset="0x58.8"   size="0x0.8" access="RO" descr="" />
	<field name="i_group2"                        offset="0x58.16"  size="0x0.8" access="RO" descr="" />
	<field name="i_group1"                        offset="0x58.24"  size="0x0.8" access="RO" descr="" />
	<field name="i_group8"                        offset="0x5c.0"   size="0x0.8" access="RO" descr="" />
	<field name="i_group7"                        offset="0x5c.8"   size="0x0.8" access="RO" descr="" />
	<field name="i_group6"                        offset="0x5c.16"  size="0x0.8" access="RO" descr="" />
	<field name="i_group5"                        offset="0x5c.24"  size="0x0.8" access="RO" descr="" />
	<field name="qa_group1"                       offset="0x60.0"   size="0x0.11" access="RO" descr="" />
	<field name="m_group6"                        offset="0x60.11"  size="0x0.10" access="RO" descr="" />
	<field name="m_group2"                        offset="0x60.22"  size="0x0.10" access="RO" descr="" />
	<field name="oa_group3"                       offset="0x64.0"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group2"                       offset="0x64.8"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group1"                       offset="0x64.16"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group0"                       offset="0x64.24"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group7"                       offset="0x68.0"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group6"                       offset="0x68.8"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group5"                       offset="0x68.16"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group4"                       offset="0x68.24"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group11"                      offset="0x6c.0"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group10"                      offset="0x6c.8"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group9"                       offset="0x6c.16"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group8"                       offset="0x6c.24"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group15"                      offset="0x70.0"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group14"                      offset="0x70.8"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group13"                      offset="0x70.16"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group12"                      offset="0x70.24"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group19"                      offset="0x74.0"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group18"                      offset="0x74.8"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group17"                      offset="0x74.16"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group16"                      offset="0x74.24"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group23"                      offset="0x78.0"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group22"                      offset="0x78.8"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group21"                      offset="0x78.16"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group20"                      offset="0x78.24"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group27"                      offset="0x7c.0"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group26"                      offset="0x7c.8"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group25"                      offset="0x7c.16"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group24"                      offset="0x7c.24"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group31"                      offset="0x80.0"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group30"                      offset="0x80.8"   size="0x0.8" access="RO" descr="" />
	<field name="oa_group29"                      offset="0x80.16"  size="0x0.8" access="RO" descr="" />
	<field name="oa_group28"                      offset="0x80.24"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group3"                       offset="0x84.0"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group2"                       offset="0x84.8"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group1"                       offset="0x84.16"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group0"                       offset="0x84.24"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group7"                       offset="0x88.0"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group6"                       offset="0x88.8"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group5"                       offset="0x88.16"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group4"                       offset="0x88.24"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group11"                      offset="0x8c.0"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group10"                      offset="0x8c.8"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group9"                       offset="0x8c.16"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group8"                       offset="0x8c.24"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group15"                      offset="0x90.0"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group14"                      offset="0x90.8"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group13"                      offset="0x90.16"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group12"                      offset="0x90.24"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group19"                      offset="0x94.0"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group18"                      offset="0x94.8"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group17"                      offset="0x94.16"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group16"                      offset="0x94.24"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group23"                      offset="0x98.0"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group22"                      offset="0x98.8"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group21"                      offset="0x98.16"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group20"                      offset="0x98.24"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group27"                      offset="0x9c.0"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group26"                      offset="0x9c.8"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group25"                      offset="0x9c.16"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group24"                      offset="0x9c.24"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group31"                      offset="0xa0.0"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group30"                      offset="0xa0.8"   size="0x0.8" access="RO" descr="" />
	<field name="ob_group29"                      offset="0xa0.16"  size="0x0.8" access="RO" descr="" />
	<field name="ob_group28"                      offset="0xa0.24"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group3"                       offset="0xa4.0"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group2"                       offset="0xa4.8"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group1"                       offset="0xa4.16"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group0"                       offset="0xa4.24"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group7"                       offset="0xa8.0"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group6"                       offset="0xa8.8"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group5"                       offset="0xa8.16"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group4"                       offset="0xa8.24"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group11"                      offset="0xac.0"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group10"                      offset="0xac.8"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group9"                       offset="0xac.16"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group8"                       offset="0xac.24"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group15"                      offset="0xb0.0"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group14"                      offset="0xb0.8"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group13"                      offset="0xb0.16"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group12"                      offset="0xb0.24"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group19"                      offset="0xb4.0"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group18"                      offset="0xb4.8"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group17"                      offset="0xb4.16"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group16"                      offset="0xb4.24"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group23"                      offset="0xb8.0"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group22"                      offset="0xb8.8"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group21"                      offset="0xb8.16"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group20"                      offset="0xb8.24"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group27"                      offset="0xbc.0"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group26"                      offset="0xbc.8"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group25"                      offset="0xbc.16"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group24"                      offset="0xbc.24"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group31"                      offset="0xc0.0"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group30"                      offset="0xc0.8"   size="0x0.8" access="RO" descr="" />
	<field name="oc_group29"                      offset="0xc0.16"  size="0x0.8" access="RO" descr="" />
	<field name="oc_group28"                      offset="0xc0.24"  size="0x0.8" access="RO" descr="" />
	<field name="od_group3"                       offset="0xc4.0"   size="0x0.8" access="RO" descr="" />
	<field name="od_group2"                       offset="0xc4.8"   size="0x0.8" access="RO" descr="" />
	<field name="od_group1"                       offset="0xc4.16"  size="0x0.8" access="RO" descr="" />
	<field name="od_group0"                       offset="0xc4.24"  size="0x0.8" access="RO" descr="" />
	<field name="od_group7"                       offset="0xc8.0"   size="0x0.8" access="RO" descr="" />
	<field name="od_group6"                       offset="0xc8.8"   size="0x0.8" access="RO" descr="" />
	<field name="od_group5"                       offset="0xc8.16"  size="0x0.8" access="RO" descr="" />
	<field name="od_group4"                       offset="0xc8.24"  size="0x0.8" access="RO" descr="" />
	<field name="od_group11"                      offset="0xcc.0"   size="0x0.8" access="RO" descr="" />
	<field name="od_group10"                      offset="0xcc.8"   size="0x0.8" access="RO" descr="" />
	<field name="od_group9"                       offset="0xcc.16"  size="0x0.8" access="RO" descr="" />
	<field name="od_group8"                       offset="0xcc.24"  size="0x0.8" access="RO" descr="" />
	<field name="od_group15"                      offset="0xd0.0"   size="0x0.8" access="RO" descr="" />
	<field name="od_group14"                      offset="0xd0.8"   size="0x0.8" access="RO" descr="" />
	<field name="od_group13"                      offset="0xd0.16"  size="0x0.8" access="RO" descr="" />
	<field name="od_group12"                      offset="0xd0.24"  size="0x0.8" access="RO" descr="" />
	<field name="od_group19"                      offset="0xd4.0"   size="0x0.8" access="RO" descr="" />
	<field name="od_group18"                      offset="0xd4.8"   size="0x0.8" access="RO" descr="" />
	<field name="od_group17"                      offset="0xd4.16"  size="0x0.8" access="RO" descr="" />
	<field name="od_group16"                      offset="0xd4.24"  size="0x0.8" access="RO" descr="" />
	<field name="od_group23"                      offset="0xd8.0"   size="0x0.8" access="RO" descr="" />
	<field name="od_group22"                      offset="0xd8.8"   size="0x0.8" access="RO" descr="" />
	<field name="od_group21"                      offset="0xd8.16"  size="0x0.8" access="RO" descr="" />
	<field name="od_group20"                      offset="0xd8.24"  size="0x0.8" access="RO" descr="" />
	<field name="od_group27"                      offset="0xdc.0"   size="0x0.8" access="RO" descr="" />
	<field name="od_group26"                      offset="0xdc.8"   size="0x0.8" access="RO" descr="" />
	<field name="od_group25"                      offset="0xdc.16"  size="0x0.8" access="RO" descr="" />
	<field name="od_group24"                      offset="0xdc.24"  size="0x0.8" access="RO" descr="" />
	<field name="od_group31"                      offset="0xe0.0"   size="0x0.8" access="RO" descr="" />
	<field name="od_group30"                      offset="0xe0.8"   size="0x0.8" access="RO" descr="" />
	<field name="od_group29"                      offset="0xe0.16"  size="0x0.8" access="RO" descr="" />
	<field name="od_group28"                      offset="0xe0.24"  size="0x0.8" access="RO" descr="" />
	<field name="qa_group4"                       offset="0xe4.0"   size="0x0.11" access="RO" descr="" />
	<field name="qa_group3"                       offset="0xe4.11"  size="0x0.11" access="RO" descr="" />
	<field name="qa_group2"                       offset="0xe4.22"  size="0x0.10" access="RO" descr="" />
	<field name="p_group3"                        offset="0xe8.0"   size="0x0.8" access="RO" descr="" />
	<field name="p_group2"                        offset="0xe8.8"   size="0x0.8" access="RO" descr="" />
	<field name="p_group1"                        offset="0xe8.16"  size="0x0.8" access="RO" descr="" />
	<field name="p_group0"                        offset="0xe8.24"  size="0x0.8" access="RO" descr="" />
	<field name="p_group7"                        offset="0xec.0"   size="0x0.8" access="RO" descr="" />
	<field name="p_group6"                        offset="0xec.8"   size="0x0.8" access="RO" descr="" />
	<field name="p_group5"                        offset="0xec.16"  size="0x0.8" access="RO" descr="" />
	<field name="p_group4"                        offset="0xec.24"  size="0x0.8" access="RO" descr="" />
	<field name="p_group11"                       offset="0xf0.0"   size="0x0.8" access="RO" descr="" />
	<field name="p_group10"                       offset="0xf0.8"   size="0x0.8" access="RO" descr="" />
	<field name="p_group9"                        offset="0xf0.16"  size="0x0.8" access="RO" descr="" />
	<field name="p_group8"                        offset="0xf0.24"  size="0x0.8" access="RO" descr="" />
	<field name="p_group15"                       offset="0xf4.0"   size="0x0.8" access="RO" descr="" />
	<field name="p_group14"                       offset="0xf4.8"   size="0x0.8" access="RO" descr="" />
	<field name="p_group13"                       offset="0xf4.16"  size="0x0.8" access="RO" descr="" />
	<field name="p_group12"                       offset="0xf4.24"  size="0x0.8" access="RO" descr="" />
	<field name="p_group19"                       offset="0xf8.0"   size="0x0.8" access="RO" descr="" />
	<field name="p_group18"                       offset="0xf8.8"   size="0x0.8" access="RO" descr="" />
	<field name="p_group17"                       offset="0xf8.16"  size="0x0.8" access="RO" descr="" />
	<field name="p_group16"                       offset="0xf8.24"  size="0x0.8" access="RO" descr="" />
	<field name="qc_group4"                       offset="0xfc.0"   size="0x0.6" access="RO" descr="" />
	<field name="qc_group3"                       offset="0xfc.6"   size="0x0.6" access="RO" descr="" />
	<field name="qc_group2"                       offset="0xfc.12"  size="0x0.6" access="RO" descr="" />
	<field name="qc_group1"                       offset="0xfc.18"  size="0x0.6" access="RO" descr="" />
	<field name="qc_group0"                       offset="0xfc.24"  size="0x0.6" access="RO" descr="" />
	<field name="qc_group9"                       offset="0x100.0"  size="0x0.6" access="RO" descr="" />
	<field name="qc_group8"                       offset="0x100.6"  size="0x0.6" access="RO" descr="" />
	<field name="qc_group7"                       offset="0x100.12" size="0x0.6" access="RO" descr="" />
	<field name="qc_group6"                       offset="0x100.18" size="0x0.6" access="RO" descr="" />
	<field name="qc_group5"                       offset="0x100.24" size="0x0.6" access="RO" descr="" />
	<field name="qc_group14"                      offset="0x104.0"  size="0x0.6" access="RO" descr="" />
	<field name="qc_group13"                      offset="0x104.6"  size="0x0.6" access="RO" descr="" />
	<field name="qc_group12"                      offset="0x104.12" size="0x0.6" access="RO" descr="" />
	<field name="qc_group11"                      offset="0x104.18" size="0x0.6" access="RO" descr="" />
	<field name="qc_group10"                      offset="0x104.24" size="0x0.6" access="RO" descr="" />
	<field name="qc_group19"                      offset="0x108.0"  size="0x0.6" access="RO" descr="" />
	<field name="qc_group18"                      offset="0x108.6"  size="0x0.6" access="RO" descr="" />
	<field name="qc_group17"                      offset="0x108.12" size="0x0.6" access="RO" descr="" />
	<field name="qc_group16"                      offset="0x108.18" size="0x0.6" access="RO" descr="" />
	<field name="qc_group15"                      offset="0x108.24" size="0x0.6" access="RO" descr="" />
	<field name="qb_group2"                       offset="0x10c.4"  size="0x0.5" access="RO" descr="" />
	<field name="qb_group1"                       offset="0x10c.9"  size="0x0.5" access="RO" descr="" />
	<field name="qb_group0"                       offset="0x10c.14" size="0x0.5" access="RO" descr="" />
	<field name="q_group0"                        offset="0x10c.21" size="0x0.11" access="RO" descr="" />
	<field name="t_group1"                        offset="0x110.0"  size="0x0.16" access="RO" descr="" />
	<field name="t_group0"                        offset="0x110.16" size="0x0.16" access="RO" descr="" />
	<field name="vgroup0"                         offset="0x114.0"  size="0x0.16" access="RO" descr="" />
	<field name="t_group2"                        offset="0x114.16" size="0x0.16" access="RO" descr="" />
	<field name="vgroup2"                         offset="0x118.5"  size="0x0.16" access="RO" descr="" />
	<field name="vgroup1"                         offset="0x118.21" size="0x0.11" access="RO" descr="" />
	<field name="i_group10"                       offset="0x11c.0"  size="0x0.8" access="RO" descr="" />
	<field name="i_group9"                        offset="0x11c.8"  size="0x0.8" access="RO" descr="" />
	<field name="m_group1"                        offset="0x11c.22" size="0x0.10" access="RO" descr="" />
	<field name="qa_group2_ext"                   offset="0x120.0"  size="0x0.11" access="RO" descr="" />
</node>

<node name="sltr_periodic_non_destructive_part2_ext" size="0x130.0" descr="" >
	<field name="hb_group_exist"                  offset="0x0.13"   size="0x0.1" access="RO" descr="" />
	<field name="ai_group_exist"                  offset="0x0.14"   size="0x0.1" access="RO" descr="" />
	<field name="ah_group_exist"                  offset="0x0.15"   size="0x0.1" access="RO" descr="" />
	<field name="ad_group_exist"                  offset="0x0.16"   size="0x0.1" access="RO" descr="" />
	<field name="ac_group_exist"                  offset="0x0.17"   size="0x0.1" access="RO" descr="" />
	<field name="aa_group_exist"                  offset="0x0.18"   size="0x0.1" access="RO" descr="" />
	<field name="jc_group_exist"                  offset="0x0.19"   size="0x0.1" access="RO" descr="" />
	<field name="jb_group_exist"                  offset="0x0.20"   size="0x0.1" access="RO" descr="" />
	<field name="ja_group_exist"                  offset="0x0.21"   size="0x0.1" access="RO" descr="" />
	<field name="g_group_exist"                   offset="0x0.22"   size="0x0.1" access="RO" descr="" />
	<field name="s_group_exist"                   offset="0x0.23"   size="0x0.1" access="RO" descr="" />
	<field name="ha_group_exist"                  offset="0x0.24"   size="0x0.1" access="RO" descr="" />
	<field name="u_group_exist"                   offset="0x0.25"   size="0x0.1" access="RO" descr="" />
	<field name="x_group_exist"                   offset="0x0.26"   size="0x0.1" access="RO" descr="" />
	<field name="ze_group_exist"                  offset="0x0.27"   size="0x0.1" access="RO" descr="" />
	<field name="zd_group_exist"                  offset="0x0.28"   size="0x0.1" access="RO" descr="" />
	<field name="zc_group_exist"                  offset="0x0.29"   size="0x0.1" access="RO" descr="" />
	<field name="zb_group_exist"                  offset="0x0.30"   size="0x0.1" access="RO" descr="" />
	<field name="za_group_exist"                  offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="za_group4"                       offset="0x4.2"    size="0x0.6" access="RO" descr="" />
	<field name="za_group3"                       offset="0x4.8"    size="0x0.6" access="RO" descr="" />
	<field name="za_group2"                       offset="0x4.14"   size="0x0.6" access="RO" descr="" />
	<field name="za_group1"                       offset="0x4.20"   size="0x0.6" access="RO" descr="" />
	<field name="za_group0"                       offset="0x4.26"   size="0x0.6" access="RO" descr="" />
	<field name="za_group6"                       offset="0x8.10"   size="0x0.16" access="RO" descr="" />
	<field name="za_group5"                       offset="0x8.26"   size="0x0.6" access="RO" descr="" />
	<field name="zb_group4"                       offset="0xc.2"    size="0x0.6" access="RO" descr="" />
	<field name="zb_group3"                       offset="0xc.8"    size="0x0.6" access="RO" descr="" />
	<field name="zb_group2"                       offset="0xc.14"   size="0x0.6" access="RO" descr="" />
	<field name="zb_group1"                       offset="0xc.20"   size="0x0.6" access="RO" descr="" />
	<field name="zb_group0"                       offset="0xc.26"   size="0x0.6" access="RO" descr="" />
	<field name="zb_group6"                       offset="0x10.10"  size="0x0.16" access="RO" descr="" />
	<field name="zb_group5"                       offset="0x10.26"  size="0x0.6" access="RO" descr="" />
	<field name="zc_group4"                       offset="0x14.2"   size="0x0.6" access="RO" descr="" />
	<field name="zc_group3"                       offset="0x14.8"   size="0x0.6" access="RO" descr="" />
	<field name="zc_group2"                       offset="0x14.14"  size="0x0.6" access="RO" descr="" />
	<field name="zc_group1"                       offset="0x14.20"  size="0x0.6" access="RO" descr="" />
	<field name="zc_group0"                       offset="0x14.26"  size="0x0.6" access="RO" descr="" />
	<field name="ze_group1"                       offset="0x18.4"   size="0x0.4" access="RO" descr="" />
	<field name="ze_group0"                       offset="0x18.8"   size="0x0.6" access="RO" descr="" />
	<field name="zd_group1"                       offset="0x18.15"  size="0x0.5" access="RO" descr="" />
	<field name="zd_group0"                       offset="0x18.20"  size="0x0.5" access="RO" descr="" />
	<field name="zc_group5"                       offset="0x18.26"  size="0x0.6" access="RO" descr="" />
	<field name="x_group1"                        offset="0x1c.0"   size="0x0.16" access="RO" descr="" />
	<field name="x_group0"                        offset="0x1c.16"  size="0x0.16" access="RO" descr="" />
	<field name="x_group5"                        offset="0x20.0"   size="0x0.6" access="RO" descr="" />
	<field name="x_group4"                        offset="0x20.6"   size="0x0.4" access="RO" descr="" />
	<field name="x_group3"                        offset="0x20.10"  size="0x0.6" access="RO" descr="" />
	<field name="x_group2"                        offset="0x20.16"  size="0x0.16" access="RO" descr="" />
	<field name="x_group7"                        offset="0x24.15"  size="0x0.13" access="RO" descr="" />
	<field name="x_group6"                        offset="0x24.28"  size="0x0.4" access="RO" descr="" />
	<field name="u_group1"                        offset="0x28.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group0"                        offset="0x28.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group3"                        offset="0x2c.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group2"                        offset="0x2c.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group5"                        offset="0x30.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group4"                        offset="0x30.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group7"                        offset="0x34.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group6"                        offset="0x34.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group9"                        offset="0x38.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group8"                        offset="0x38.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group11"                       offset="0x3c.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group10"                       offset="0x3c.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group13"                       offset="0x40.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group12"                       offset="0x40.16"  size="0x0.16" access="RO" descr="" />
	<field name="u_group15"                       offset="0x44.0"   size="0x0.16" access="RO" descr="" />
	<field name="u_group14"                       offset="0x44.16"  size="0x0.16" access="RO" descr="" />
	<field name="ha_group"                        offset="0x48.24"  size="0x10.0" access="RO" high_bound="15" low_bound="0" descr="" />
	<field name="hb_group"                        offset="0x58.24"  size="0x10.0" access="RO" high_bound="15" low_bound="0" descr="" />
	<field name="s_group1"                        offset="0x68.0"   size="0x0.16" access="RO" descr="" />
	<field name="s_group0"                        offset="0x68.16"  size="0x0.16" access="RO" descr="" />
	<field name="s_group3"                        offset="0x6c.0"   size="0x0.16" access="RO" descr="" />
	<field name="s_group2"                        offset="0x6c.16"  size="0x0.16" access="RO" descr="" />
	<field name="s_group5"                        offset="0x70.0"   size="0x0.16" access="RO" descr="" />
	<field name="s_group4"                        offset="0x70.16"  size="0x0.16" access="RO" descr="" />
	<field name="s_group7"                        offset="0x74.0"   size="0x0.16" access="RO" descr="" />
	<field name="s_group6"                        offset="0x74.16"  size="0x0.16" access="RO" descr="" />
	<field name="s_group9"                        offset="0x78.0"   size="0x0.16" access="RO" descr="" />
	<field name="s_group8"                        offset="0x78.16"  size="0x0.16" access="RO" descr="" />
	<field name="s_group11"                       offset="0x7c.0"   size="0x0.16" access="RO" descr="" />
	<field name="s_group10"                       offset="0x7c.16"  size="0x0.16" access="RO" descr="" />
	<field name="s_group13"                       offset="0x80.0"   size="0x0.16" access="RO" descr="" />
	<field name="s_group12"                       offset="0x80.16"  size="0x0.16" access="RO" descr="" />
	<field name="s_group15"                       offset="0x84.0"   size="0x0.16" access="RO" descr="" />
	<field name="s_group14"                       offset="0x84.16"  size="0x0.16" access="RO" descr="" />
	<field name="g_group1"                        offset="0x88.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group0"                        offset="0x88.16"  size="0x0.16" access="RO" descr="" />
	<field name="g_group3"                        offset="0x8c.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group2"                        offset="0x8c.16"  size="0x0.16" access="RO" descr="" />
	<field name="g_group5"                        offset="0x90.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group4"                        offset="0x90.16"  size="0x0.16" access="RO" descr="" />
	<field name="g_group7"                        offset="0x94.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group6"                        offset="0x94.16"  size="0x0.16" access="RO" descr="" />
	<field name="g_group9"                        offset="0x98.0"   size="0x0.16" access="RO" descr="" />
	<field name="g_group8"                        offset="0x98.16"  size="0x0.16" access="RO" descr="" />
	<field name="ja_group"                        offset="0x9c.24"  size="0x1c.0" access="RO" high_bound="27" low_bound="0" descr="" />
	<field name="jb_group2"                       offset="0xb8.0"   size="0x0.9" access="RO" descr="" />
	<field name="jb_group1"                       offset="0xb8.11"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group0"                       offset="0xb8.23"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group5"                       offset="0xbc.0"   size="0x0.9" access="RO" descr="" />
	<field name="jb_group4"                       offset="0xbc.11"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group3"                       offset="0xbc.23"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group8"                       offset="0xc0.0"   size="0x0.9" access="RO" descr="" />
	<field name="jb_group7"                       offset="0xc0.11"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group6"                       offset="0xc0.23"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group11"                      offset="0xc4.0"   size="0x0.9" access="RO" descr="" />
	<field name="jb_group10"                      offset="0xc4.11"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group9"                       offset="0xc4.23"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group14"                      offset="0xc8.0"   size="0x0.9" access="RO" descr="" />
	<field name="jb_group13"                      offset="0xc8.11"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group12"                      offset="0xc8.23"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group17"                      offset="0xcc.0"   size="0x0.9" access="RO" descr="" />
	<field name="jb_group16"                      offset="0xcc.11"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group15"                      offset="0xcc.23"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group20"                      offset="0xd0.0"   size="0x0.9" access="RO" descr="" />
	<field name="jb_group19"                      offset="0xd0.11"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group18"                      offset="0xd0.23"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group23"                      offset="0xd4.0"   size="0x0.9" access="RO" descr="" />
	<field name="jb_group22"                      offset="0xd4.11"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group21"                      offset="0xd4.23"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group26"                      offset="0xd8.0"   size="0x0.9" access="RO" descr="" />
	<field name="jb_group25"                      offset="0xd8.11"  size="0x0.9" access="RO" descr="" />
	<field name="jb_group24"                      offset="0xd8.23"  size="0x0.9" access="RO" descr="" />
	<field name="jc_group0"                       offset="0xdc.7"   size="0x0.13" access="RO" descr="" />
	<field name="jb_group27"                      offset="0xdc.23"  size="0x0.9" access="RO" descr="" />
	<field name="jc_group2"                       offset="0xe0.5"   size="0x0.13" access="RO" descr="" />
	<field name="jc_group1"                       offset="0xe0.19"  size="0x0.13" access="RO" descr="" />
	<field name="aa_group1"                       offset="0xe4.24"  size="0x0.3" access="RO" descr="" />
	<field name="aa_group0"                       offset="0xe4.27"  size="0x0.5" access="RO" descr="" />
	<field name="ac_group1"                       offset="0xe8.0"   size="0x0.16" access="RO" descr="" />
	<field name="ac_group0"                       offset="0xe8.16"  size="0x0.16" access="RO" descr="" />
	<field name="ad_group8"                       offset="0xec.3"   size="0x0.4" access="RO" descr="" />
	<field name="ad_group7"                       offset="0xec.7"   size="0x0.3" access="RO" descr="" />
	<field name="ad_group6"                       offset="0xec.10"  size="0x0.1" access="RO" descr="" />
	<field name="ad_group5"                       offset="0xec.11"  size="0x0.5" access="RO" descr="" />
	<field name="ad_group4"                       offset="0xec.16"  size="0x0.5" access="RO" descr="" />
	<field name="ad_group3"                       offset="0xec.21"  size="0x0.2" access="RO" descr="" />
	<field name="ad_group2"                       offset="0xec.23"  size="0x0.2" access="RO" descr="" />
	<field name="ad_group1"                       offset="0xec.25"  size="0x0.4" access="RO" descr="" />
	<field name="ad_group0"                       offset="0xec.29"  size="0x0.3" access="RO" descr="" />
	<field name="ah_group2"                       offset="0xf0.0"   size="0x0.5" access="RO" descr="" />
	<field name="ah_group1"                       offset="0xf0.5"   size="0x0.5" access="RO" descr="" />
	<field name="ah_group0"                       offset="0xf0.10"  size="0x0.16" access="RO" descr="" />
	<field name="ad_group9"                       offset="0xf0.27"  size="0x0.5" access="RO" descr="" />
	<field name="ai_group1"                       offset="0xf4.0"   size="0x0.6" access="RO" descr="" />
	<field name="ai_group0"                       offset="0xf4.6"   size="0x0.6" access="RO" descr="" />
	<field name="ah_group4"                       offset="0xf4.19"  size="0x0.6" access="RO" descr="" />
	<field name="ah_group3"                       offset="0xf4.25"  size="0x0.7" access="RO" descr="" />
	<field name="ai_group6"                       offset="0xf8.2"   size="0x0.6" access="RO" descr="" />
	<field name="ai_group5"                       offset="0xf8.8"   size="0x0.6" access="RO" descr="" />
	<field name="ai_group4"                       offset="0xf8.14"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group3"                       offset="0xf8.20"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group2"                       offset="0xf8.26"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group11"                      offset="0xfc.2"   size="0x0.6" access="RO" descr="" />
	<field name="ai_group10"                      offset="0xfc.8"   size="0x0.6" access="RO" descr="" />
	<field name="ai_group9"                       offset="0xfc.14"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group8"                       offset="0xfc.20"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group7"                       offset="0xfc.26"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group16"                      offset="0x100.2"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group15"                      offset="0x100.8"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group14"                      offset="0x100.14" size="0x0.6" access="RO" descr="" />
	<field name="ai_group13"                      offset="0x100.20" size="0x0.6" access="RO" descr="" />
	<field name="ai_group12"                      offset="0x100.26" size="0x0.6" access="RO" descr="" />
	<field name="ai_group21"                      offset="0x104.2"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group20"                      offset="0x104.8"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group19"                      offset="0x104.14" size="0x0.6" access="RO" descr="" />
	<field name="ai_group18"                      offset="0x104.20" size="0x0.6" access="RO" descr="" />
	<field name="ai_group17"                      offset="0x104.26" size="0x0.6" access="RO" descr="" />
	<field name="ai_group26"                      offset="0x108.2"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group25"                      offset="0x108.8"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group24"                      offset="0x108.14" size="0x0.6" access="RO" descr="" />
	<field name="ai_group23"                      offset="0x108.20" size="0x0.6" access="RO" descr="" />
	<field name="ai_group22"                      offset="0x108.26" size="0x0.6" access="RO" descr="" />
	<field name="ai_group31"                      offset="0x10c.2"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group30"                      offset="0x10c.8"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group29"                      offset="0x10c.14" size="0x0.6" access="RO" descr="" />
	<field name="ai_group28"                      offset="0x10c.20" size="0x0.6" access="RO" descr="" />
	<field name="ai_group27"                      offset="0x10c.26" size="0x0.6" access="RO" descr="" />
	<field name="ai_group36"                      offset="0x110.2"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group35"                      offset="0x110.8"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group34"                      offset="0x110.14" size="0x0.6" access="RO" descr="" />
	<field name="ai_group33"                      offset="0x110.20" size="0x0.6" access="RO" descr="" />
	<field name="ai_group32"                      offset="0x110.26" size="0x0.6" access="RO" descr="" />
	<field name="ai_group41"                      offset="0x114.2"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group40"                      offset="0x114.8"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group39"                      offset="0x114.14" size="0x0.6" access="RO" descr="" />
	<field name="ai_group38"                      offset="0x114.20" size="0x0.6" access="RO" descr="" />
	<field name="ai_group37"                      offset="0x114.26" size="0x0.6" access="RO" descr="" />
	<field name="ai_group46"                      offset="0x118.2"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group45"                      offset="0x118.8"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group44"                      offset="0x118.14" size="0x0.6" access="RO" descr="" />
	<field name="ai_group43"                      offset="0x118.20" size="0x0.6" access="RO" descr="" />
	<field name="ai_group42"                      offset="0x118.26" size="0x0.6" access="RO" descr="" />
	<field name="ai_group51"                      offset="0x11c.2"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group50"                      offset="0x11c.8"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group49"                      offset="0x11c.14" size="0x0.6" access="RO" descr="" />
	<field name="ai_group48"                      offset="0x11c.20" size="0x0.6" access="RO" descr="" />
	<field name="ai_group47"                      offset="0x11c.26" size="0x0.6" access="RO" descr="" />
	<field name="ai_group56"                      offset="0x120.2"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group55"                      offset="0x120.8"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group54"                      offset="0x120.14" size="0x0.6" access="RO" descr="" />
	<field name="ai_group53"                      offset="0x120.20" size="0x0.6" access="RO" descr="" />
	<field name="ai_group52"                      offset="0x120.26" size="0x0.6" access="RO" descr="" />
	<field name="ai_group61"                      offset="0x124.2"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group60"                      offset="0x124.8"  size="0x0.6" access="RO" descr="" />
	<field name="ai_group59"                      offset="0x124.14" size="0x0.6" access="RO" descr="" />
	<field name="ai_group58"                      offset="0x124.20" size="0x0.6" access="RO" descr="" />
	<field name="ai_group57"                      offset="0x124.26" size="0x0.6" access="RO" descr="" />
	<field name="ai_group63"                      offset="0x128.20" size="0x0.6" access="RO" descr="" />
	<field name="ai_group62"                      offset="0x128.26" size="0x0.6" access="RO" descr="" />
</node>

<node name="sltr_periodic_non_destructive_part3_ext" size="0xc4.0" descr="" >
	<field name="n_group_exist"                   offset="0x0.31"   size="0x0.1" access="RO" descr="" />
	<field name="n_group1"                        offset="0x4.0"    size="0x0.16" access="RO" descr="" />
	<field name="n_group0"                        offset="0x4.16"   size="0x0.16" access="RO" descr="" />
	<field name="n_group3"                        offset="0x8.0"    size="0x0.16" access="RO" descr="" />
	<field name="n_group2"                        offset="0x8.16"   size="0x0.16" access="RO" descr="" />
	<field name="n_group5"                        offset="0xc.0"    size="0x0.16" access="RO" descr="" />
	<field name="n_group4"                        offset="0xc.16"   size="0x0.16" access="RO" descr="" />
	<field name="n_group7"                        offset="0x10.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group6"                        offset="0x10.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group9"                        offset="0x14.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group8"                        offset="0x14.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group11"                       offset="0x18.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group10"                       offset="0x18.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group13"                       offset="0x1c.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group12"                       offset="0x1c.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group15"                       offset="0x20.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group14"                       offset="0x20.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group17"                       offset="0x24.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group16"                       offset="0x24.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group19"                       offset="0x28.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group18"                       offset="0x28.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group21"                       offset="0x2c.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group20"                       offset="0x2c.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group23"                       offset="0x30.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group22"                       offset="0x30.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group25"                       offset="0x34.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group24"                       offset="0x34.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group27"                       offset="0x38.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group26"                       offset="0x38.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group29"                       offset="0x3c.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group28"                       offset="0x3c.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group31"                       offset="0x40.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group30"                       offset="0x40.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group33"                       offset="0x44.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group32"                       offset="0x44.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group35"                       offset="0x48.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group34"                       offset="0x48.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group37"                       offset="0x4c.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group36"                       offset="0x4c.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group39"                       offset="0x50.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group38"                       offset="0x50.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group41"                       offset="0x54.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group40"                       offset="0x54.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group43"                       offset="0x58.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group42"                       offset="0x58.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group45"                       offset="0x5c.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group44"                       offset="0x5c.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group47"                       offset="0x60.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group46"                       offset="0x60.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group49"                       offset="0x64.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group48"                       offset="0x64.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group51"                       offset="0x68.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group50"                       offset="0x68.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group53"                       offset="0x6c.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group52"                       offset="0x6c.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group55"                       offset="0x70.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group54"                       offset="0x70.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group57"                       offset="0x74.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group56"                       offset="0x74.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group59"                       offset="0x78.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group58"                       offset="0x78.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group61"                       offset="0x7c.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group60"                       offset="0x7c.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group63"                       offset="0x80.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group62"                       offset="0x80.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group65"                       offset="0x84.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group64"                       offset="0x84.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group67"                       offset="0x88.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group66"                       offset="0x88.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group69"                       offset="0x8c.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group68"                       offset="0x8c.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group71"                       offset="0x90.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group70"                       offset="0x90.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group73"                       offset="0x94.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group72"                       offset="0x94.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group75"                       offset="0x98.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group74"                       offset="0x98.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group77"                       offset="0x9c.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group76"                       offset="0x9c.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group79"                       offset="0xa0.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group78"                       offset="0xa0.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group81"                       offset="0xa4.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group80"                       offset="0xa4.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group83"                       offset="0xa8.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group82"                       offset="0xa8.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group85"                       offset="0xac.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group84"                       offset="0xac.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group87"                       offset="0xb0.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group86"                       offset="0xb0.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group89"                       offset="0xb4.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group88"                       offset="0xb4.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group91"                       offset="0xb8.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group90"                       offset="0xb8.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group93"                       offset="0xbc.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group92"                       offset="0xbc.16"  size="0x0.16" access="RO" descr="" />
	<field name="n_group95"                       offset="0xc0.0"   size="0x0.16" access="RO" descr="" />
	<field name="n_group94"                       offset="0xc0.16"  size="0x0.16" access="RO" descr="" />
</node>

<node name="sltr_reg_ext"                         size="0x138.0" attr_required_tlvs="index:s" descr="" >
	<field name="meas_type"                       offset="0x0.0"    size="0x0.4" access="INDEX" enum="Periodic_non_destructive=0x0,Periodic_non_destructive_part2=0x1,non_periodic_non_destructive=0x2,cause_list=0x3,Periodic_non_destructive_part3=0x4,cause_list_dwords=0x5" descr="" />
	<field name="port_type"                       offset="0x0.4"    size="0x0.4" access="INDEX" descr="" />
	<field name="lane"                            offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="pnat"                            offset="0x0.14"   size="0x0.2" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.10" access="INDEX" descr="" />
	<field name="status"                          offset="0x0.28"   size="0x0.4" access="RO" descr="" />
	<field name="group_cap_mask"                  offset="0x4.0"    size="0x0.9" access="RO" descr="" />
	<field name="version"                         offset="0x4.24"   size="0x0.4" access="RO" enum="prod_5nm=0x5,serdes_gen_8=0x6,prod_3nm_serdes_gen_7p5=0x7,serdes_gen_7p2=0x8" descr="" />
	<field name="aux"                             offset="0x4.28"   size="0x0.3" access="RO" descr="" />
	<field name="page_data"                       offset="0x8.0"    size="0x130.0" subnode="sltr_reg_page_data_auto_ext" access="RO" condition="$(parent).meas_type AND $(parent).version" descr="" />
</node>

<node name="sltr_reg_page_data_auto_ext"          size="0x130.0" attr_is_union="1" is_conditional="1" descr="" >
	<field name="sltr_cause_list_uphy7_5_ext"     offset="0x0.0"    size="0x14.0" subnode="sltr_cause_list_uphy7_5_ext" access="RW" condition="($(parent).meas_type == cause_list) AND ($(parent).version == prod_3nm_serdes_gen_7p5)" descr="" />
	<field name="sltr_cause_list_uphy7_ext"       offset="0x0.0"    size="0x10.0" subnode="sltr_cause_list_uphy7_ext" access="RW" condition="($(parent).meas_type == cause_list) AND ($(parent).version == prod_5nm)" descr="" />
	<field name="sltr_cause_list_uphy8_dwords_ext" offset="0x0.0"   size="0x14.0" subnode="sltr_cause_list_uphy8_dwords_ext" access="RW" condition="($(parent).meas_type == cause_list_dwords) AND ($(parent).version == serdes_gen_8)" descr="" />
	<field name="sltr_cause_list_uphy8_ext"       offset="0x0.0"    size="0x14.0" subnode="sltr_cause_list_uphy8_ext" access="RW" condition="($(parent).meas_type == cause_list) AND ($(parent).version == serdes_gen_8)" descr="" />
	<field name="sltr_non_periodic_non_destructive_7_5_ext" offset="0x0.0" size="0x10.0" subnode="sltr_non_periodic_non_destructive_7_5_ext" access="RW" condition="($(parent).meas_type == non_periodic_non_destructive) AND ($(parent).version == prod_3nm_serdes_gen_7p5)" descr="" />
	<field name="sltr_non_periodic_non_destructive_ext" offset="0x0.0" size="0x18.0" subnode="sltr_non_periodic_non_destructive_ext" access="RW" condition="($(parent).meas_type == non_periodic_non_destructive) AND ($(parent).version == serdes_gen_8)" descr="" />
	<field name="sltr_periodic_non_destructive_7_2_ext" offset="0x0.0" size="0xfc.0" subnode="sltr_periodic_non_destructive_7_2_ext" access="RW" condition="($(parent).meas_type == Periodic_non_destructive) AND ($(parent).version == serdes_gen_7p2)" descr="" />
	<field name="sltr_periodic_non_destructive_7_2_part2_ext" offset="0x0.0" size="0x108.0" subnode="sltr_periodic_non_destructive_7_2_part2_ext" access="RW" condition="($(parent).meas_type == Periodic_non_destructive_part2) AND ($(parent).version == serdes_gen_7p2)" descr="" />
	<field name="sltr_periodic_non_destructive_7_5_ext" offset="0x0.0" size="0xd8.0" subnode="sltr_periodic_non_destructive_7_5_ext" access="RW" condition="($(parent).meas_type == Periodic_non_destructive_part3) AND ($(parent).version == prod_3nm_serdes_gen_7p5)" descr="" />
	<field name="sltr_periodic_non_destructive_ext" offset="0x0.0"  size="0x124.0" subnode="sltr_periodic_non_destructive_ext" access="RW" condition="($(parent).meas_type == Periodic_non_destructive) AND ($(parent).version == serdes_gen_8)" descr="" />
	<field name="sltr_periodic_non_destructive_part2_ext" offset="0x0.0" size="0x130.0" subnode="sltr_periodic_non_destructive_part2_ext" access="RW" condition="($(parent).meas_type == Periodic_non_destructive_part2) AND ($(parent).version == serdes_gen_8)" descr="" />
	<field name="sltr_periodic_non_destructive_part3_ext" offset="0x0.0" size="0xc4.0" subnode="sltr_periodic_non_destructive_part3_ext" access="RW" condition="($(parent).meas_type == Periodic_non_destructive) AND ($(parent).version == prod_3nm_serdes_gen_7p5)" descr="" />
</node>

<node name="stat_bufferx_reg_ext"                 size="0x8.0" descr="" >
	<field name="watermark"                       offset="0x0.0"    size="0x0.16" access="RO" descr="" />
	<field name="used_buffer"                     offset="0x4.0"    size="0x0.16" access="RO" descr="" />
</node>

<node name="string_db_parameters_ext"             size="0x8.0" descr="" >
	<field name="string_db_base_address"          offset="0x0.0"    size="0x4.0" access="RO" descr="" />
	<field name="string_db_size"                  offset="0x4.0"    size="0x0.24" access="RO" descr="" />
</node>

<node name="uint64"                               size="0x8.0" descr="" >
	<field name="hi"                              offset="0x0.0"    size="0x4.0" access="RW" descr="" />
	<field name="lo"                              offset="0x4.0"    size="0x4.0" access="RW" descr="" />
</node>

<node name="ukdri_ext"                            size="0x10.0" descr="" >
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="clear"                           offset="0x0.31"   size="0x0.1" access="OP" descr="" />
	<field name="ktu_disccard_vec"                offset="0x8.0"    size="0x4.0" access="RO" descr="" />
	<field name="nvle_msg_disccard_vec"           offset="0xc.0"    size="0x4.0" access="RO" descr="" />
</node>

<node name="undfd_ext"                            size="0x8.0" descr="" >
	<field name="pipe_index"                      offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="dfd_en"                          offset="0x4.0"    size="0x0.1" access="RW" descr="" />
</node>

<node name="undri_ext"                            size="0x10.0" descr="" >
	<field name="pipe_index"                      offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="dir"                             offset="0x0.12"   size="0x0.1" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="clear"                           offset="0x0.31"   size="0x0.1" access="OP" descr="" />
	<field name="discard_vec"                     offset="0x8.0"    size="0x8.0" subnode="uint64" access="RO" descr="" />
</node>

<node name="unrc_ext"                             size="0x40.0" descr="" >
	<field name="pipe_index"                      offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="clear"                           offset="0x0.31"   size="0x0.1" access="OP" descr="" />
	<field name="ing_error_packets"               offset="0x10.0"   size="0x8.0" subnode="uint64" access="RO" descr="" />
	<field name="ing_good_packets"                offset="0x18.0"   size="0x8.0" subnode="uint64" access="RO" descr="" />
	<field name="egr_good_packets"                offset="0x20.0"   size="0x8.0" subnode="uint64" access="RO" descr="" />
	<field name="egr_error_packets"               offset="0x28.0"   size="0x8.0" subnode="uint64" access="RO" descr="" />
	<field name="ktu_msg_cnt"                     offset="0x30.0"   size="0x8.0" subnode="uint64" access="RO" descr="" />
	<field name="ing_auth_error"                  offset="0x38.0"   size="0x8.0" subnode="uint64" access="RO" descr="" />
</node>

<node name="unrsa_ext"                            size="0x18.0" descr="" >
	<field name="pipe_index"                      offset="0x0.8"    size="0x0.4" access="INDEX" descr="" />
	<field name="dir"                             offset="0x0.12"   size="0x0.1" access="INDEX" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="entry_index"                     offset="0x4.0"    size="0x0.16" access="INDEX" descr="" />
	<field name="ev"                              offset="0x8.24"   size="0x0.1" access="RO" descr="" />
	<field name="packet_number"                   offset="0x10.0"   size="0x8.0" subnode="uint64" access="RO" descr="" />
</node>

<node name="unwkm_ext"                            size="0x8c.0" descr="" >
	<field name="status"                          offset="0x0.0"    size="0x0.16" access="RO" descr="" />
	<field name="local_port"                      offset="0x0.16"   size="0x0.8" access="INDEX" descr="" />
	<field name="lpv"                             offset="0x0.31"   size="0x0.1" access="OP" descr="" />
	<field name="errors"                          offset="0x4.0"    size="0x4.0" access="RW" descr="" />
	<field name="ktu_msg"                         offset="0xc.0"    size="0x80.0" access="WO" high_bound="31" low_bound="0" descr="" />
</node>

<node name="root"                                 size="0x410.0" descr="" >
	<field name="register_access_table_gpu_open_source_Nodes" offset="0x0.0" size="0x410.0" subnode="register_access_table_gpu_open_source_Nodes" descr="" />
</node>

<node name="register_access_table_gpu_open_source_Nodes" size="0x410.0" attr_is_union="1" descr="" >
	<field name="access_reg_summary_selector_ext" offset="0x0.0"    size="0x410.0" subnode="access_reg_summary_selector_ext" descr="" />
</node>
</NodesDefinition>
