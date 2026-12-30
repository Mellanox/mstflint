<NodesDefinition version="2">
    <node name="pcie_ltssm_control" size="0x8.0" segment_id="0x1802">
        <field name="log_size" offset="0x0.0" size="0x0.8" />
        <field name="current_index" offset="0x0.8" size="0x0.8" />
        <field name="ltssm_version" offset="0x0.27" size="0x0.5" enum="PXP=0x0,XPL=0x1" />
        <field name="current_state" subnode="pcie_ltssm_xpl_entry" offset="0x4.0" size="0x4.0" />
    </node>

    <node name="pcie_ltssm_data" size="0x4.0" segment_id="0x1803">
        <field name="entry" subnode="pcie_ltssm_xpl_entry" low_bound="0" high_bound="VARIABLE" offset="0x0.0" size="0x4.0" />
    </node>

    <node name="pcie_ltssm_xpl_entry" size="0x4.0">
        <field name="state" offset="0x0.0" size="0x0.8" enum="LTSSM_DETECT_RESET=0x0,LTSSM_DETECT_QUIET=0x1,LTSSM_DETECT_ACTIVE=0x2,LTSSM_FW_EVENT=0x3,LTSSM_DETECT_SPEED=0x4,LTSSM_POLLING_ACTIVE=0x5,LTSSM_POLLING_COMPLIANCE_ENTRY=0x6,LTSSM_POLLING_COMPLIANCE_SPEED=0x7,LTSSM_POLLING_COMPLIANCE_ACTIVE=0x8,LTSSM_POLLING_COMPLIANCE_EXIT=0x9,LTSSM_POLLING_CONFIGURATION=0xa,LTSSM_CONFIGURATION_LINKWIDTH_START=0xb,LTSSM_CONFIGURATION_LINKWIDTH_ACCEPT=0xc,LTSSM_CONFIGURATION_LANENUM_WAIT=0xd,LTSSM_CONFIGURATION_LANENUM_ACCEPT=0xe,LTSSM_CONFIGURATION_COMPLETE=0xf,LTSSM_CONFIGURATION_IDLE=0x10,LTSSM_RECOVERY_RCVRLOCK=0x11,LTSSM_RECOVERY_EQUALIZATION_PHASE0=0x12,LTSSM_RECOVERY_EQUALIZATION_PHASE1=0x13,LTSSM_RECOVERY_EQUALIZATION_PHASE2=0x14,LTSSM_RECOVERY_EQUALIZATION_PHASE3=0x15,LTSSM_RECOVERY_EQUALIZATION_LEAD_REQ=0x16,LTSSM_RECOVERY_EQUALIZATION_LEAD_EVAL=0x17,LTSSM_RECOVERY_SPEED=0x18,LTSSM_RECOVERY_RCVRCFG=0x19,LTSSM_RECOVERY_IDLE=0x1a,LTSSM_L0=0x1b,LTSSM_L0_EXIT=0x1c,LTSSM_L0_TX_RECOVERY_READY=0x1d,LTSSM_L1_ENTRY=0x1e,LTSSM_L1_0_IDLE=0x1f,LTSSM_L2_IDLE=0x20,LTSSM_L2_ENTRY=0x21,LTSSM_LOOPBACK_ENTRY_PRE=0x22,LTSSM_LOOPBACK_ENTRY_POST=0x23,LTSSM_LOOPBACK_ENTRY_SPEED=0x24,LTSSM_LOOPBACK_ACTIVE=0x25,LTSSM_LOOPBACK_EXIT=0x26,LTSSM_DISABLE_ENTRY=0x27,LTSSM_DISABLE_TX_EIDLE=0x28,LTSSM_HOT_RESET=0x29,LTSSM_LINK_RESET_RST=0x2a,LTSSM_L1_IDLE_BLCG_EN=0x2b,LTSSM_L1_IDLE_PLL_PD=0x2c,LTSSM_L1_IDLE_CPM=0x2d,LTSSM_L1_IDLE_EXIT=0x2e,LTSSM_L1_1_IDLE=0x2f,LTSSM_L1_1_EXIT=0x30,LTSSM_L1_2_ENTRY=0x31,LTSSM_L1_2_IDLE=0x32,LTSSM_L1_2_EXIT=0x33,LTSSM_L0P_DOWN=0x34,LTSSM_L0P_IDLE=0x35,LTSSM_L0P_UP_RCVRLOCK=0x36,LTSSM_L0P_UP_RCVRCFG=0x37,LTSSM_L0P_UP_READY=0x38,LTSSM_FW_EVENT_PERST_ASSERTED=0xfd,LTSSM_FW_EVENT_PERST_DEASSERTED=0xfe" notable_states="0x29,0x2a,0xfd,0xfe" />
        <field name="details" offset="0x0.8" size="0x0.9" subnode="pcie_ltssm_xpl_entry_details" />
        <field name="time" offset="0x0.17" size="0x0.15" />
    </node>

    <node name="pcie_ltssm_xpl_entry_details" size="0x0.9" attr_is_union="1" is_conditional="1">
        <field name="transition" offset="0x0.0" size="0x0.9" subnode="pcie_ltssm_xpl_transition" condition="$(parent).state != LTSSM_FW_EVENT" />
        <field name="fw_event" offset="0x0.0" size="0x0.8" subnode="pcie_ltssm_xpl_fw_event" condition="$(parent).state == LTSSM_FW_EVENT" />
    </node>

    <node name="pcie_ltssm_xpl_transition" size="0x0.9">
        <field name="reason" offset="0x0.0" size="0x0.3" enum="FRAMING_ERROR=0x0,TS=0x1,EIEOS=0x2,EIOS_OR_FW_INITIATED=0x3,REPLAY_ROLLOVER=0x4,REDO_EQUALIZATION=0x5,TIMEOUT=0x6,FW=0x7" />
        <field name="speed" offset="0x0.3" size="0x0.3" enum="GEN1=0x1,GEN2=0x2,GEN3=0x3,GEN4=0x4,GEN5=0x5,GEN6=0x6" />
        <field name="width" offset="0x0.6" size="0x0.3" enum="X1=0x0,X2=0x1,X4=0x2,X8=0x3,X16=0x4" />
    </node>

    <node name="pcie_ltssm_xpl_fw_event" size="0x0.8">
        <field name="event" offset="0x0.0" size="0x0.3" enum="FW_EVENT_INITFC_DONE_DURING_GEN1_2=0x0,FW_EVENT_PXD_RESET_IN_UNEXPECTED_PORT_STATE=0x1,FW_EVENT_PXD_RESET_WHILE_PACKET_IN_FLIGHT=0x2,FW_EVENT_LINKUP_WHILE_RESET_IN_PROCESS=0x3,FW_EVENT_PXP_DSP_PH1_CONFIG=0x4,FW_EVENT_DISABLE_LTSSM_TRACER=0x6,FW_EVENT_ENABLE_LTSSM_TRACER=0x7" />
        <field name="parameter" offset="0x0.3" size="0x0.5" />
    </node>

    <node name="segment_command" segment_id="0xfffa" size="0x14.0" >
        <field name="segment_header" subnode="segment_header" offset="0x0.0" size="0x4.0" />
        <field name="vhca_id" offset="0x4.0" size="0x0.16" />
        <field name="segment_called" offset="0x4.16" size="0x0.16" />
        <field name="index1" offset="0x8.0" size="0x4.0" />
        <field name="index2" offset="0xc.0" size="0x4.0" />
        <field name="num_of_obj2" offset="0x10.0" size="0x0.16" />
        <field name="num_of_obj1" offset="0x10.16" size="0x0.16" />
    </node>

    <node name="segment_error" segment_id="0xfffc" size="0x30.0" >
        <field name="segment_header" subnode="segment_header" offset="0x0.0" size="0x4.0" />
        <field name="syndrome_id" offset="0x4.0" size="0x0.16" />
        <field name="error" high_bound="7" low_bound="0" offset="0x10.0" size="0x20.0" />
    </node>

    <node name="segment_header" size="0x4.0" >
        <field name="segment_type" offset="0x0.0" size="0x0.16" />
        <field name="length_dw" offset="0x0.16" size="0x0.16" />
    </node>

    <node name="segment_info" segment_id="0xfffe" size="0x10.0" >
        <field name="segment_header" subnode="segment_header" offset="0x0.0" size="0x4.0" />
        <field name="dump_version" offset="0x4.0" size="0x0.8" />
        <field name="hw_version" offset="0x8.0" size="0x4.0" />
        <field name="fw_version" offset="0xc.0" size="0x4.0" />
    </node>

    <node name="segment_menu_header" segment_id="0xffff" size="0x8.0" >
        <field name="segment_header" subnode="segment_header" offset="0x0.0" size="0x4.0" />
        <field name="num_of_records" offset="0x4.0" size="0x0.16" />
    </node>

    <node name="segment_notice" segment_id="0xfff9" size="0x30.0" >
        <field name="segment_header" subnode="segment_header" offset="0x0.0" size="0x4.0" />
        <field name="syndrome_id" offset="0x4.0" size="0x0.16" />
        <field name="notice" high_bound="7" low_bound="0" offset="0x10.0" size="0x20.0" />
    </node>

    <node name="segment_terminate" segment_id="0xfffb" size="0x4.0" >
        <field name="segment_header" subnode="segment_header" offset="0x0.0" size="0x4.0" />
    </node>
</NodesDefinition>
