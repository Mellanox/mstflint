/*
 * Copyright (c) 2019-2021 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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

#ifndef MLXLINK_MAPS_H
#define MLXLINK_MAPS_H

#include <errno.h>
#include <cstdio>
#include <cmath>
#include <stdexcept>
#include <fstream>
#include <sstream>
#include <iterator>
#include <memory>
#include <string>
#include <vector>
#include <mlxreg/mlxreg_lib/mlxreg_lib.h>
#include <mlxreg/mlxreg_lib/mlxreg_parser.h>
#include "mft_sdk/mft_sdk_telemetry_types.h"
#include "mlxlink_user_input.h"
#include "printutil/mlxlink_cmd_print.h"
#include "mlxlink_enums.h"

struct PortGroup
{
    PortGroup()
    {
        localPort = 0;
        labelPort = 0;
        groupId = 0;
        split = 0;
        secondSplit = 0;
        isFnm = false;
        isBonusPort = false;
    }
    PortGroup(u_int32_t _localPort, u_int32_t _labelPort, u_int32_t _groupId, u_int32_t _split)
    {
        localPort = _localPort;
        labelPort = _labelPort;
        groupId = _groupId;
        split = _split;
        secondSplit = 0;
        isFnm = false;
        isBonusPort = false;
    }
    PortGroup(u_int32_t _localPort, u_int32_t _labelPort, u_int32_t _groupId, u_int32_t _split, u_int32_t _secondSplit)
    {
        localPort = _localPort;
        labelPort = _labelPort;
        groupId = _groupId;
        split = _split;
        secondSplit = _secondSplit;
        isFnm = false;
        isBonusPort = false;
    }
    PortGroup(u_int32_t _localPort,
              u_int32_t _labelPort,
              u_int32_t _groupId,
              u_int32_t _split,
              u_int32_t _secondSplit,
              bool _isFnm)
    {
        localPort = _localPort;
        labelPort = _labelPort;
        groupId = _groupId;
        split = _split;
        secondSplit = _secondSplit;
        isFnm = _isFnm;
        isBonusPort = false;
    }
    u_int32_t localPort;
    u_int32_t labelPort;
    u_int32_t groupId;
    u_int32_t split;
    u_int32_t secondSplit;
    bool isFnm;
    bool isBonusPort;

    bool operator<(const PortGroup& b) const
    {
        if (labelPort < b.labelPort)
        {
            return true;
        }
        if (labelPort == b.labelPort && split < b.split)
        {
            return true;
        }
        if (labelPort == b.labelPort && split == b.split && secondSplit < b.secondSplit)
        {
            return true;
        }
        return false;
    }
};

struct CAP_VALUE
{
    CAP_VALUE()
    {
        capMask = 0;
        value = 0;
        capExtMask = 0;
        name = "";
        modulation = PRBS_MODULATION_DEFAULT;
    }
    CAP_VALUE(u_int32_t _cap, u_int32_t _val, u_int32_t _capExt = 0, u_int32_t _modulation = PRBS_MODULATION_DEFAULT)
    {
        capMask = _cap;
        value = _val;
        capExtMask = _capExt;
        name = "";
        modulation = _modulation;
    }
    CAP_VALUE(string _name,
              u_int32_t _cap,
              u_int32_t _val,
              u_int32_t _capExt = 0,
              u_int32_t _modulation = PRBS_MODULATION_DEFAULT)
    {
        capMask = _cap;
        value = _val;
        capExtMask = _capExt;
        name = _name;
        modulation = _modulation;
    }
    u_int32_t capMask;
    u_int32_t value;
    u_int32_t capExtMask;
    string name;
    u_int32_t modulation;

    bool capSupported(u_int32_t devCapMask) const { return (devCapMask & capMask) != 0; }

    bool capExtSupported(u_int32_t devCapExtMask) const { return (devCapExtMask & capExtMask) != 0; }

    bool rateSupportedByCap(u_int32_t primaryMask, u_int32_t devCapMask, u_int32_t devCapExtMask) const
    {
        return (primaryMask & devCapMask) != 0 ||
               (capExtMask != 0 && ((devCapExtMask & capExtMask) != 0));
    }

    bool anyCapSupported() const { return (capMask != 0 || capExtMask != 0); }
};

struct PRM_FIELD
{
    PRM_FIELD()
    {
        prmField = "";
        uiField = "";
        fieldAccess = 0;
        isSigned = false;
        validationMask = 0;
    }

    PRM_FIELD(string _prmField, string _uiField, u_int32_t _fieldAccess, bool _isSigned)
    {
        prmField = _prmField;
        uiField = _uiField;
        fieldAccess = _fieldAccess;
        isSigned = _isSigned;
        validationMask = 0;
    }

    PRM_FIELD(string _prmField, string _uiField, u_int32_t _fieldAccess, bool _isSigned, u_int32_t _validationMask)
    {
        prmField = _prmField;
        uiField = _uiField;
        fieldAccess = _fieldAccess;
        isSigned = _isSigned;
        validationMask = _validationMask;
    }

    string prmField;
    string uiField;
    u_int32_t fieldAccess;
    bool isSigned;
    u_int32_t validationMask;
};

enum APSU_PARAM_KIND
{
    APSU_PARAM_CTL,
    APSU_PARAM_EN_BOOL,
    APSU_PARAM_NUMERIC,
    APSU_PARAM_TRIGGER,
};

struct APSU_CONFIG_PARAM
{
    APSU_CONFIG_PARAM()
    {
        flagName = "";
        uiField = "";
        prmField = "";
        capField = "";
        operField = "";
        kind = APSU_PARAM_NUMERIC;
        maxValue = 0;
        minValue = 0;
    }

    APSU_CONFIG_PARAM(string _flagName,
                      string _uiField,
                      string _prmField,
                      string _capField,
                      string _operField,
                      APSU_PARAM_KIND _kind,
                      u_int32_t _maxValue,
                      std::map<u_int32_t, std::string> _valueMap = std::map<u_int32_t, std::string>())
    {
        flagName = _flagName;
        uiField = _uiField;
        prmField = _prmField;
        capField = _capField;
        operField = _operField;
        kind = _kind;
        maxValue = _maxValue;
        minValue = 0;
        valueMap = _valueMap;
    }

    string flagName;
    string uiField;
    string prmField;
    string capField;
    string operField;
    APSU_PARAM_KIND kind;
    u_int32_t maxValue;
    u_int32_t minValue; // Smallest accepted value; stays 0 unless the PRM defines a 1-based field.
    std::map<u_int32_t, std::string> valueMap;
};

struct BonusPortTableFields
{
    std::string labelPortStr;
    std::string stateStr;
    u_int32_t plainStateLen = 0;
    std::string speedStr;
    std::string fecStr;
    bool logicalLinkUp = false;
};

extern const std::vector<u_int32_t> bonusPortAllowedCommands;
extern const std::vector<u_int32_t> bonusPortCounterGroups;

const std::vector<u_int32_t>& getElsModuleSupportedFunctions();
const std::vector<u_int32_t>& getCpuSupportedFunctions();
const APSU_CONFIG_PARAM* getApsuConfigParam(const std::string& flagName);
std::string getApsuRangeHelp(const std::string& flagName);

class MlxlinkMaps
{
private:
    MlxlinkMaps();
    ~MlxlinkMaps() = default;
    void initPublicStrings();
    void initPortStateMapping();
    void initFecAndLoopbackMapping();
    void ethSpeedMapping();
    void extEthSpeedMapping();
    void ibSpeedMapping();
    void nvlinkSpeedMapping();
    void speedToLanesMapping();
    void initPortSpeedMapping();
    void initPpcntGroupsMapping();
    void initPrbsMapping();
    void initPpbmcAndPepcMapping();
    void initLinkDownInfoMapping();
    void initLinkUpInfo();
    void initLinkStatusMapping();
    void initSltpStatusMapping();
    void initPSCDRateMaskMapping();
    void initPSCDRoleMaskMapping();
    void initPSCDModeBRoleMaskMapping();
    void qsfpComlianceMapping();
    void cmisIbComlianceMapping();
    void cimsCableBreakoutMapping();
    void qsfpFarEndCableBreakoutMapping();
    void qsfpNearEndCableBreakoutMapping();
    void rxTxCdrCapMapping();
    void sfpComplianceMapping();
    void extComplianceMapping();
    void hostComplianceMapping();
    void mediaComplianceMapping();
    void activeComplianceMapping();
    void initCableComplianceMapping();
    void initCableTechnologyMapping();
    void initCablePowerClassMapping();
    void cmisModuleStMapping();
    void pemiModuleStMapping();
    void tempFlagsMapping();
    void vccFlagsMapping();
    void dataPathStateMapping();
    void errorCodeResMapping();
    void modulePrbsMapping();
    void rxPowerTypeMapping();
    void phyHstFsmHdrStateMapping();
    void maxReadReqSizeMapping();
    void pwrStatusMapping();
    void portTypeMapping();
    void linkPeerMaxSpeedMapping();
    void portStateMapping();
    void techMapping();
    void pcieEnumMapping();
    void initEnhancedDebugMapping();
    void initPpttParamsMapping();
    void initPpttSpeedMapping();
    void initPprmOperationRecoveryMapping();
    void initPprmRecoveryStatusMapping();
    void initPciePresetMapping();
    void initCableTypeForTableView();
    void initTableHeaders();
    void initPlrRejectModeMapping();
    void initApsuMapping();
    void initKrMapping();
    void initLtxMapping();
    void initPmpeModuleStatusMapping();
    void initHostClassMapping();
    void initSDKMappings();
    void initElsMapping();
    void initNvlinkPhy6CauseListMapping();
    void initSdkOperationalInfoStateMapping();
    void initSdkOperationalInfoPhysicalStateMapping();
    void initSdkOperationalInfoLoopbackModeMapping();
    void initSdkOperationalInfoAutoNegotiationMapping();
    void initSdkOperationalInfoSpeedMapping();
    void initSdkOperationalInfoFecMapping();
    void initSdkCableTechnologyMapping();
    void initSdkIdentifierMapping();
    void initSdkCableTypeMapping();
    void initSdkOuiMapping();
    void initSdkModuleStateMapping();
    void initSdkRxPowerTypeMapping();
    void initSdkErrorCodeResponseMapping();
    void initSdkGroupOpcodeMapping();

public:
    static MlxlinkMaps* getInstance();
    struct Deleter
    {
        void operator()(MlxlinkMaps* maps) const { delete maps; }
    };
    static std::unique_ptr<MlxlinkMaps, Deleter> create();
    MlxlinkMaps(const MlxlinkMaps&) = delete;
    MlxlinkMaps& operator=(const MlxlinkMaps&) = delete;

    std::map<u_int32_t, std::string> _pmFsmState;
    std::map<u_int32_t, std::string> _priOrSec;
    std::map<u_int32_t, std::string> _testModeFsmState;
    std::map<u_int32_t, std::string> _proFileFecInUse;
    std::map<u_int32_t, u_int32_t> _ETHSpeed2gRate;
    std::map<u_int32_t, u_int32_t> _IBSpeed2gRate;
    std::map<u_int32_t, std::string> _ibPhyFsmState;
    std::map<u_int32_t, std::string> _phyHstFsmNdrState;
    std::map<u_int32_t, std::string> _phyHstFsmHdrState;
    std::map<u_int32_t, std::string> _psiFsmState;
    std::map<u_int32_t, std::string> _retranModeActive;
    std::map<u_int32_t, std::string> _groupMap;
    std::map<u_int32_t, std::string> _prbsModesList;
    std::map<std::string, u_int32_t> _prbsModulationValue;
    std::map<u_int32_t, std::string> _prbsLaneRateList;
    std::map<std::string, CAP_VALUE> _prbsLaneRate;

    // SDK Mappings (telemetry)
    std::map<std::string, OperationalInfoState> _operationalInfoState;
    std::map<std::string, OperationalInfoPhysicalState> _operationalInfoPhysicalState;
    std::map<std::string, OperationalInfoLoopbackMode> _operationalInfoLoopbackMode;
    std::map<std::string, OperationalInfoAutoNegotiation> _operationalInfoAutoNegotiation;
    std::map<std::string, OperationalInfoSpeed> _operationalInfoSpeed;
    std::map<std::string, OperationalInfoFec> _operationalInfoFec;
    std::map<std::string, ModuleInfoCableTechnology> _cableTechnologySdk;
    std::map<std::string, ModuleInfoIdentifier> _identifierSdk;
    std::map<std::string, ModuleInfoCableType> _cableTypeSdk;
    std::map<std::string, ModuleInfoOui> _ouiSdk;
    std::map<std::string, ModuleInfoModuleState> _moduleStateSdk;
    std::map<std::string, ModuleInfoRxPowerType> _rxPowerTypeSdk;
    std::map<std::string, ModuleInfoErrorCodeResponse> _errorCodeResponseSdk;
    std::map<std::string, TroubleShootingInfoGroupOpcode> _groupOpcodeSdk;
    std::map<u_int32_t, std::string> _prbsLaneRateCap;
    std::map<u_int32_t, std::string> _prbsLaneRateCapExt;
    std::map<u_int32_t, std::string> _prbsTuningType;
    std::map<u_int32_t, std::string> _prbsEStatus;
    std::map<u_int32_t, std::string> _prbsPStatus;
    std::map<u_int32_t, std::string> _prbsRxTuningStatus;
    std::map<u_int32_t, std::string> _prbsLockStatus;
    std::map<u_int32_t, std::string> _prbsModulation;
    std::map<u_int32_t, std::string> _modulePrbsSt;
    std::map<u_int32_t, std::string> _modulePrbsSwapAdmin;
    std::map<u_int32_t, std::string> _modulePrbsInvAdmin;
    std::map<u_int32_t, std::string> _modulePrbsModulation;
    std::map<u_int32_t, std::string> _modulePrbsRateCapToStr;
    std::map<std::string, u_int32_t> _modulePrbsRateStrToCap;
    std::map<u_int32_t, std::string> _modulePMPDStatus;
    std::map<u_int32_t, std::string> _modulePrbsModeCapToStr;
    std::map<std::string, u_int32_t> _modulePrbsModeStrToCap;
    std::map<ModuleAccess_t, std::string> _moduleScopeToStr;
    std::map<u_int32_t, std::string> _moduleRxAmp;
    std::map<u_int32_t, std::string> _moduleRxAmpCap;
    std::map<u_int32_t, std::string> _precodingOverrideCntl;
    std::map<u_int32_t, std::string> _precodingOverrideVal;
    std::map<u_int32_t, std::string> _pepcStatus;
    std::map<u_int32_t, string> _IBSpeed2Str;
    std::map<u_int32_t, string> _NVLINKLegacySpeed2Str;
    std::map<u_int32_t, string> _NVLINKSpeed2Str;
    std::map<u_int32_t, string> _EthExtSpeed2Str;
    std::map<u_int32_t, u_int32_t> _IBSpeed2gNum;
    std::map<u_int32_t, u_int32_t> _ETHSpeed2gNum;
    std::map<u_int32_t, string> _ETHSpeed2Str;
    std::map<u_int32_t, u_int32_t> _EthExtSpeed2gNum;
    std::map<u_int32_t, u_int32_t> _ETHSpeed2Lanes;
    std::map<u_int32_t, u_int32_t> _ExtETHSpeed2Lanes;
    std::map<u_int32_t, string> _SLTPBadSetStatus2Str;
    std::map<u_int32_t, string> _SLTP16BadSetStatus2Str;
    std::map<u_int32_t, string> _SLTP7BadSetStatus2Str;
    std::map<u_int32_t, PRM_FIELD> _SltpEdrParams;
    std::map<u_int32_t, PRM_FIELD> _SltpHdrParams;
    std::map<u_int32_t, PRM_FIELD> _SltpNdrParams;
    std::map<u_int32_t, PRM_FIELD> _Sltp5nmParams;
    std::map<u_int32_t, std::string> _PSCDRateMask2Str;
    std::map<std::string, uint32_t> _PSCDRateStr2Mask;
    std::map<u_int32_t, std::string> _PSCDRoleMask2Str;
    std::map<std::string, uint32_t> _PSCDRoleStr2Mask;
    std::map<u_int32_t, std::string> _PSCDModeBRoleMask2Str;
    std::map<std::string, uint32_t> _PSCDModeBRoleStr2Mask;
    std::map<u_int32_t, std::string> _ethANFsmState;
    std::map<u_int32_t, std::string> _fecModeActive;
    std::map<u_int32_t, std::string> _plrRejectModeToStr;
    std::map<std::string, u_int32_t> _plrRejectModeStrToValue;
    std::map<u_int32_t, std::string> _plrRejectModeMaskToStr;
    std::map<u_int32_t, std::string> _plrMarginThMaskToStr;
    std::map<u_int32_t, std::string> _apsuRtsUpdateState;
    std::map<u_int32_t, std::string> _apsuTrainingStatus;
    std::map<u_int32_t, std::string> _apsuRtsStatus;
    std::map<u_int32_t, std::string> _apsuRemoteType;
    std::map<u_int32_t, std::string> _apsuRemoteHostIud;
    std::map<u_int32_t, std::string> _apsuOperToStr;
    std::map<u_int32_t, std::string> _apsuCtlToStr;
    std::map<std::string, u_int32_t> _apsuCtlStrToValue;
    std::vector<PRM_FIELD> _apsuLaneFields;
    std::map<std::string, std::map<u_int32_t, std::string>> _apsuLaneValueMaps;
    std::vector<APSU_CONFIG_PARAM> _apsuConfigParams;
    std::map<u_int32_t, std::string> _krExtOper;
    std::map<u_int32_t, std::string> _krPrbsType;
    std::map<u_int32_t, std::string> _ltxStatus;
    std::map<u_int32_t, std::string> _ltxFailReason;
    std::map<u_int32_t, std::string> _hostClass;
    std::map<u_int32_t, pair<string, string>> _fecModeMask;
    std::vector<pair<string, string>> _fecPerSpeed;
    std::map<u_int32_t, pair<string, string>> _loopbackModeList;
    std::map<u_int32_t, std::string> _pmlrLoopbackCapMask;
    std::map<u_int32_t, std::string> _pmlrLoopbackEn;
    std::map<u_int32_t, std::string> _anDisableList;
    std::map<u_int32_t, std::string> _tech;
    std::map<u_int32_t, std::string> _cableComplianceSfp;
    std::map<u_int32_t, std::string> _cableComplianceQsfp;
    std::map<u_int32_t, std::string> _cableComplianceCmisIb;
    std::map<u_int32_t, std::string> _tempFlags;
    std::map<u_int32_t, std::string> _vccFlags;
    std::map<u_int32_t, std::string> _dataPathSt;
    std::map<u_int32_t, std::string> _moduleOperSt;
    std::map<u_int32_t, std::string> _elsOperState;
    std::map<u_int32_t, std::string> _laserEnabled;
    std::map<u_int32_t, std::string> _laser2Enabled;
    std::map<u_int32_t, std::string> _laserStatus;
    std::map<u_int32_t, std::string> _laser2Status;
    std::map<u_int32_t, std::string> _laserRestriction;
    std::map<u_int32_t, std::string> _laser2Restriction;
    std::map<u_int32_t, std::string> _elsLaserFaultState;
    std::map<u_int32_t, std::string> _moduleErrType;
    std::map<u_int32_t, std::string> _errorCodeRes;
    std::map<u_int32_t, std::string> _cimsCableBreakout;
    std::map<u_int32_t, std::string> _qsfpNearEndCableBreakout;
    std::map<u_int32_t, std::string> _qsfpFarEndCableBreakout;
    std::map<u_int32_t, std::string> _cableComplianceExt;
    std::map<u_int32_t, std::string> _cmisHostCompliance;
    std::map<u_int32_t, std::string> _txInputFreq;
    std::map<u_int32_t, std::string> _rxTxCdrCap;
    std::map<u_int32_t, std::string> _rxPowerType;
    std::map<u_int32_t, std::string> _maxReadReqSize;
    std::map<u_int32_t, std::string> _pwrStatus;
    std::map<u_int32_t, std::string> _portType;
    std::map<u_int32_t, std::string> _linkPeerMaxSpeed;
    std::map<u_int32_t, std::string> _portState;
    std::map<u_int32_t, std::string> _downBlame;
    std::map<u_int32_t, std::string> _pdFsmState;
    std::map<u_int32_t, std::string> _pdFsmStateNdr;
    std::map<u_int32_t, std::string> _negModeActive;
    std::map<u_int32_t, std::string> _linkHealth;
    std::map<u_int32_t, std::string> _attentionTrigger;
    std::map<u_int32_t, std::string> _linkHealthConfigChanged;
    std::map<u_int32_t, std::string> _nvlinkPhy6CauseList1;
    std::map<u_int32_t, std::string> _nvlinkPhy6CauseList2;
    std::map<u_int32_t, std::string> _upReasonPwr;
    std::map<u_int32_t, std::string> _upReasonDrv;
    std::map<u_int32_t, std::string> _upReasonMng;
    std::map<u_int32_t, std::string> _fastLinkUpStatus;
    std::map<u_int32_t, std::string> _localReasonOpcode;
    std::map<u_int32_t, std::string> _cimsModuleSt;
    std::map<u_int32_t, std::string> _pemiModuleSt;
    std::map<u_int32_t, std::string> _mmfCompliance;
    std::map<u_int32_t, std::string> _smfCompliance;
    std::map<u_int32_t, std::string> _activeCableCompliance;
    std::map<u_int32_t, std::string> _sfpQsfpPowerClass;
    std::map<u_int32_t, std::string> _sfpddPowerClass;
    std::map<u_int32_t, std::string> _qsfpddOsfpPowerClass;
    std::map<u_int32_t, float> _qsfpddPowerClassToValue;
    std::map<u_int32_t, float> _sfpddPowerClassToValue;
    std::map<u_int32_t, std::string> _cableTechnologyQsfp;
    std::map<u_int32_t, std::string> _cableTechnologySfp;
    std::map<u_int32_t, std::string> _ppbmcBerMonitorState;
    std::map<u_int32_t, std::string> _ppbmcBerMonitorType;
    std::map<u_int32_t, std::string> _pepcTwistedPairAn;
    std::map<u_int32_t, std::string> _pepcTwistedPairForceMode;
    std::map<u_int32_t, std::string> _pepcTwistedPairAnMode;
    std::map<u_int32_t, std::string> _pddrLinkDownBlame;
    std::map<u_int32_t, std::string> _pddrLinkDownE2EReasonOpcode;
    std::map<u_int32_t, std::string> _slrgTestStatus;
    std::map<u_int32_t, std::pair<std::string, std::string>> _slrgTestFields;
    std::map<std::string, u_int32_t> _networkPorts;
    std::map<u_int32_t, std::string> _networkProtocols;
    std::map<u_int32_t, std::string> _rxUglState;
    std::map<u_int32_t, std::string> _txUglState;
    std::map<u_int32_t, std::string> _aeState;
    std::map<u_int32_t, std::string> _pllUglState;
    std::map<u_int32_t, std::string> _slrgFomMode;
    std::map<u_int32_t, std::string> _slrgFomMode5nm;
    std::map<u_int32_t, std::string> _pcieDevStatus;
    std::map<u_int32_t, PcieErrType> _pcieErrType;
    std::map<u_int32_t, PRM_FIELD> _ppttParams;
    std::map<u_int32_t, u_int32_t> _ppttSpeedMapping;
    std::map<u_int32_t, std::string> _pprmOperRecovery;
    std::map<u_int32_t, std::string> _pprmRecoveryStatus;
    std::map<u_int32_t, std::string> _pciePresetMapping;
    std::map<u_int32_t, u_int32_t> _ppcntGroups;
    std::map<u_int32_t, std::string> _fecModeActiveForTableDispaly;
    std::map<u_int32_t, std::string> _cableTypeForTableDisplay;
    std::map<u_int32_t, std::string> _phyMgrStateForTableDisplay;
    std::map<u_int32_t, std::string> _pmpeModuleStatusForTableDisplay;
    std::map<u_int32_t, std::string> _precodingOperStatus;

    // ELS operation maps
    std::map<std::string, u_int32_t> _elsOperationToVal;
    std::map<u_int32_t, std::string> _elsValToOperation;
    std::map<u_int32_t, std::string> _pmlseOperStatusToStr;

    // Vectors
    std::vector<std::pair<std::string, u_int32_t>> _multiPortInfoTableHeader;
    std::vector<std::pair<std::string, u_int32_t>> _multiPortModuleInfoTableHeader;
    std::vector<std::pair<std::string, u_int32_t>> _multiPortCpoInfoTableHeader;
    std::vector<std::pair<std::string, u_int32_t>> _bkvGroupsTableHeader;
    std::vector<std::pair<std::string, u_int32_t>> _bkvGroupEntriesTableHeader;
    std::vector<std::pair<std::string, u_int32_t>> _ltxStatusTableHeader;
    std::vector<std::pair<std::string, u_int32_t>> _ltxLoggerHistoryTableHeader;
    std::vector<std::pair<std::string, u_int32_t>> _ltxNvl5PortTableHeader;
    std::vector<std::pair<std::string, u_int32_t>> _ltxNvl5LaneTableHeader;
    std::vector<std::pair<std::string, u_int32_t>> _ltxNvl5IterTableHeader;

    string _sltpHeader;
    string _showErrorsTitle;
};

#endif /* MLXLINK_MAPS_H */
