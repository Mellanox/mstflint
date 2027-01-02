/*
 * Copyright (c) 2020-2024 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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

#include "mlxlink_amBER_collector.h"
#include "mlxlink_commander.h"
#include <cctype>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <list>
#include <set>
#include <sys/stat.h>
#include <sys/time.h>

#include "mlxlink_amBER_field_names.h"

MlxlinkAmBerCollector::MlxlinkAmBerCollector(Json::Value& jsonRoot) : _jsonRoot(jsonRoot)
{
    _pnat = 0;
    _localPort = 1;
    _labelPort = _localPort;
    _splitPort = 0;
    _secondSplit = 0;
    _isFnmPort = false;
    _numOfLanes = 0;
    _isNvlinkModeA = false;
    _isNvlinkModeB = false;
    _isNvlinkTestModeBOper = false;
    _maxLanes = MAX_NETWORK_LANES;
    _csvFileName = "";
    _mstDevName = "";
    _iteration = 0;
    _testMode = "NOMINAL";
    _depth = 0;
    _pcieIndex = 0;
    _node = 0;
    _protoActive = 0;
    _productTechnology = PRODUCT_16NM;
    _activeSpeed = 0;
    _devID = 0;
    _moduleIndex = 0;
    _slotIndex = 0;
    _pllGroup = 0;

    _isPortIB = false;
    _isPortETH = false;
    _isPortPCIE = false;
    _isPortNVLINK = false;
    _isMCMSysValid = false;
    _isGBSysValid = false;
    _isValidSensorMvcap = false;
    _isValidSensorMtcap = false;
    _isHca = false;

    _isCmisCable = false;
    _isQsfpCable = false;
    _isSfpCable = false;
    _cablePlugged = false;
    _inPRBSMode = false;
    _isCpo = false;
    _amberRewrite = false;
    _csvCreatedByProbe = false;
    _csvHasCollectedFields = false;

    _mlxlinkMaps = NULL;

    for (const auto& sheet : getAmberSheets())
    {
        _sheetsList.push_back({sheet.first, sheet.second.fields});
    }
}

MlxlinkAmBerCollector::~MlxlinkAmBerCollector() {}

void MlxlinkAmBerCollector::resetLocalParser(const string& regName)
{
#ifndef VALIDATE_REG_REQUEST
    AmberField::_dataValid = true;
#endif
    resetParser(regName);
}

void MlxlinkAmBerCollector::sendRegister(const string& regName, maccess_reg_method_t method)
{
    try
    {
        if (AmberField::_dataValid)
        {
            try
            {
                if (_isHca && _planeInd >= 0)
                {
                    updateField("plane_ind", static_cast<u_int32_t>(_planeInd));
                }
                else if (_isCpo)
                {
                    updateField("module_ind_type", static_cast<u_int32_t>(_originalModuleIndexType));
                }
            }
            catch (...)
            {
                // If those fields do not exists on some access register, no need to fail the command
            }
            genBuffSendRegister(regName, method);
        }
    }
    catch (MlxRegException& exc)
    {
#ifdef VALIDATE_REG_REQUEST
        throw MlxRegException(regName + ": " + exc.what());
#else
        AmberField::_dataValid = false;
#endif
    }
}

bool MlxlinkAmBerCollector::createPemiCacheKey(u_int32_t& keyOut, uint8_t pemiPage, MODULE_IND_TYPE moduleIndType)
{
    if (!(_isCpo && dm_is_qt3(static_cast<dm_dev_id_t>(_devID))))
    {
        return false;
    }
    keyOut = ((uint32_t)moduleIndType << PEMI_CACHE_KEY_POS_MODULE_IND_TYPE) |
             (_moduleIndex << PEMI_CACHE_KEY_POS_MODULE) |
             ((uint32_t)AMBER_CACHE_REG_ID_PEMI << PEMI_CACHE_KEY_POS_REG_ID) |
             ((uint32_t)pemiPage << PEMI_CACHE_KEY_POS_PAGE);
    return true;
}

bool MlxlinkAmBerCollector::isCached(u_int32_t cacheKey)
{
    return _registerCache.count(cacheKey) > 0;
}

void MlxlinkAmBerCollector::cacheRegister(u_int32_t cacheKey)
{
    _registerCache[cacheKey] = RegAccessParser::_buffer;
}

void MlxlinkAmBerCollector::loadCachedRegister(u_int32_t cacheKey)
{
    RegAccessParser::_buffer = _registerCache[cacheKey];
}

void MlxlinkAmBerCollector::sendLocalPrmRegVaList(const string& regName,
                                                  maccess_reg_method_t method,
                                                  const char* fields,
                                                  va_list args,
                                                  bool cache,
                                                  u_int32_t cacheKey)
{
    char fieldsCstr[MAX_FIELDS_BUFFER];
    vsnprintf(fieldsCstr, MAX_FIELDS_BUFFER, fields, args);
    try
    {
        if (AmberField::_dataValid)
        {
            if (!cache)
            {
                sendPrmReg(regName, method, fieldsCstr);
            }
            else
            {
                if (isCached(cacheKey))
                {
                    loadCachedRegister(cacheKey);
                }
                else
                {
                    sendPrmReg(regName, method, fieldsCstr);
                    cacheRegister(cacheKey);
                }
            }
        }
    }
    catch (MlxRegException& exc)
    {
#ifdef VALIDATE_REG_REQUEST
        throw MlxRegException(regName + ": " + exc.what());
#else
        AmberField::_dataValid = false;
#endif
    }
}

void MlxlinkAmBerCollector::sendLocalPrmReg(const string& regName, maccess_reg_method_t method, const char* fields, ...)
{
    va_list args;
    va_start(args, fields);
    sendLocalPrmRegVaList(regName, method, fields, args, false, 0);
    va_end(args);
}

void MlxlinkAmBerCollector::sendLocalPrmRegCached(const string& regName,
                                                  maccess_reg_method_t method,
                                                  bool cache,
                                                  u_int32_t cacheKey,
                                                  const char* fields,
                                                  ...)
{
    va_list args;
    va_start(args, fields);
    sendLocalPrmRegVaList(regName, method, fields, args, cache, cacheKey);
    va_end(args);
}

string MlxlinkAmBerCollector::getLocalFieldStr(const string& fieldName)
{
    string fieldVal = NA_FIELD_VALUE;
    try
    {
        fieldVal = getFieldStr(fieldName);
    }
    catch (MlxRegException& exc)
    {
#ifdef VALIDATE_REG_REQUEST
        throw MlxRegException(exc.what());
#endif
    }
    return fieldVal;
}

u_int32_t MlxlinkAmBerCollector::getLocalFieldValue(const string& fieldName)
{
    u_int32_t fieldVal = 0;
    try
    {
        fieldVal = getFieldValue(fieldName);
    }
    catch (MlxRegException& exc)
    {
#ifdef VALIDATE_REG_REQUEST
        throw MlxRegException(exc.what());
#endif
    }
    return fieldVal;
}

void MlxlinkAmBerCollector::startCollector(AmberOutput output)
{
    initAmberSheetsToDump();
    resolveFieldSheets();

    prepareOutput(output);

    try
    {
        collectPorts(output);
    }
    catch (const std::exception& collectError)
    {
        if (output == AmberOutput::Csv)
        {
            writeCollectedPortsAfterFailure(collectError);
        }
        throw;
    }

    updateUnreportedFields();

    if (output == AmberOutput::Csv)
    {
        string warning = unreportedFieldsWarning();
        try
        {
            exportToCSV();
        }
        catch (const std::exception&)
        {
            if (!warning.empty())
            {
                MlxlinkRecord::printWar(warning, _jsonRoot);
            }
            throw;
        }
        if (nothingToWrite())
        {
            warning += (warning.empty() ? "" : "\n") + string("Warning: nothing was written to ") + _csvFileName;
        }
        if (!warning.empty())
        {
            MlxlinkRecord::printWar(warning, _jsonRoot);
        }
    }
}

string MlxlinkAmBerCollector::unreportedFieldsWarning() const
{
    if (_unreportedFields.empty())
    {
        return "";
    }
    string names;
    for (const string& name : _unreportedFields)
    {
        names += (names.empty() ? "" : ", ") + string("\"") + name + "\"";
    }
    return "Warning: the requested amBER field(s) " + names + " were not reported by any port";
}

// Ignores read permission, so a write-only file still counts as existing. An empty file has no header to compare.
static bool csvFileHasContent(const char* fileName)
{
    struct stat st;
    return stat(fileName, &st) == 0 && st.st_size > 0;
}

static void ensureCsvFileReadable(const char* fileName)
{
    if (!ifstream(fileName).good())
    {
        throw MlxRegException(string("Cannot read the existing file ") + fileName + ": " + strerror(errno));
    }
}

static bool csvPathExists(const char* fileName)
{
    struct stat st;
#ifdef __WIN__
    return stat(fileName, &st) == 0;
#else
    return lstat(fileName, &st) == 0; // a dangling symlink exists, it must not be removed
#endif
}

void MlxlinkAmBerCollector::validateCsvOutputPath()
{
    const char* fileName = _csvFileName.c_str();
    if (csvFileHasContent(fileName) && !_amberRewrite)
    {
        ensureCsvFileReadable(fileName);
    }
    _csvCreatedByProbe = !csvPathExists(fileName);
    ofstream probe(fileName, std::ofstream::app);
    if (!probe.good())
    {
        throw MlxRegException(string("Cannot write to ") + fileName + ": " + strerror(errno));
    }
}

bool MlxlinkAmBerCollector::shouldPrependIdentity() const
{
    return !_fieldsToDump.empty() || (!_sheetsToDump.empty() && !isIn(AMBER_SHEET_INDEXES, _sheetsToDump));
}

bool MlxlinkAmBerCollector::nothingToWrite() const
{
    return !_csvHasCollectedFields || (!_fieldsToDump.empty() && _foundFields.empty());
}

void MlxlinkAmBerCollector::removeProbeCreatedCsv() const
{
    if (_csvCreatedByProbe && !csvFileHasContent(_csvFileName.c_str()))
    {
        std::remove(_csvFileName.c_str());
    }
}

void MlxlinkAmBerCollector::writeCollectedPortsAfterFailure(const std::exception& collectError)
{
    size_t collectedPorts = _csvRows.size();
    if (nothingToWrite())
    {
        removeProbeCreatedCsv();
        return;
    }

    bool wroteHeader = false;
    try
    {
        wroteHeader = exportToCSV();
    }
    catch (const std::exception& exportError)
    {
        throw MlxRegException(string(collectError.what()) +
                              "\nFailed to write the ports collected before the failure to " + _csvFileName + ": " +
                              exportError.what());
    }
    if (wroteHeader)
    {
        throw MlxRegException(string(collectError.what()) + "\n" + to_string(collectedPorts) +
                              " ports collected before the failure were written to " + _csvFileName +
                              ", use --" AMBER_REWRITE_FLAG " when running again to overwrite them");
    }
    throw MlxRegException(string(collectError.what()) + "\n" + to_string(collectedPorts) +
                          " ports collected before the failure were appended to " + _csvFileName +
                          ", remove them before running again, or they will be added twice");
}

void MlxlinkAmBerCollector::collectPorts(AmberOutput output)
{
    if (_localPorts.empty())
    {
        _localPorts.push_back(PortGroup(_localPort, _localPort, 0, 0));
    }

    for (auto it = _localPorts.begin(); it != _localPorts.end(); it++)
    {
        _localPort = it->localPort;
        _labelPort = it->labelPort;
        _splitPort = it->split;
        _secondSplit = it->secondSplit;
        _isFnmPort = it->isFnm;

        collectLine(output);
    }
}

void MlxlinkAmBerCollector::collectLine(AmberOutput output)
{
    init();
    collect();
    fixFieldsData();

    switch (output)
    {
        case AmberOutput::Json:
            appendPortToJson();
            break;
        case AmberOutput::Report:
            appendPortToReport();
            break;
        case AmberOutput::Csv:
            appendPortToCsv();
            break;
    }

    _amberCollection.clear();
    AmberField::reset();
}

void MlxlinkAmBerCollector::prepareOutput(AmberOutput output)
{
    _amberCollection.clear();
    AmberField::reset();

    switch (output)
    {
        case AmberOutput::Json:
            _amberJson = Json::Value(Json::objectValue);
            _amberJson["amber_version"] = AMBER_VERSION;
            _amberJson["ports"] = Json::Value(Json::objectValue);
            break;
        case AmberOutput::Report:
            _amberReport.clear();
            break;
        case AmberOutput::Csv:
            _csvRows.clear();
            _csvHasCollectedFields = false;
            validateCsvOutputPath();
            break;
    }
}

string MlxlinkAmBerCollector::getLabelPortStr() const
{
    string labelPortStr = to_string(_labelPort);
    if (_splitPort != 0)
    {
        labelPortStr += "/" + to_string(_splitPort);
    }
    if (_secondSplit != 0)
    {
        labelPortStr += "/" + to_string(_secondSplit);
    }
    return labelPortStr;
}

string MlxlinkAmBerCollector::getPortNumberStr() const
{
    return getLabelPortStr() + "(" + to_string(_localPort) + ")" + (_isFnmPort ? "(FNM)" : "");
}

vector<AmberReportField> MlxlinkAmBerCollector::getPortIdentityFields() const
{
    const unsigned int sheet = static_cast<unsigned int>(AMBER_SHEET_INDEXES);
    if (_isPortPCIE)
    {
        return {{sheet, "depth", to_string(_depth)},
                {sheet, "pcie_index", to_string(_pcieIndex)},
                {sheet, "node", to_string(_node)}};
    }
    return {{sheet, "Port_Number", getPortNumberStr()}};
}

string MlxlinkAmBerCollector::getPortKey() const
{
    if (_pnat == PNAT_PCIE)
    {
        return to_string(_depth) + "/" + to_string(_pcieIndex) + "/" + to_string(_node);
    }
    return getLabelPortStr();
}

vector<AmberReportField> MlxlinkAmBerCollector::_collectVisibleFields()
{
    vector<AmberReportField> result;
    for (const auto& sheet : _sheetsList)
    {
        auto it = _amberCollection.find(sheet.first);
        if (it == _amberCollection.end())
        {
            continue;
        }
        for (const auto& field : it->second)
        {
            if (field.isVisible() && isFieldRequested(field.getUiField()))
            {
                if (!_fieldsToDump.empty())
                {
                    _foundFields.insert(field.getUiField());
                }
                result.push_back({static_cast<unsigned int>(sheet.first), field.getUiField(), field.getUiValue()});
            }
        }
    }
    return result;
}

void MlxlinkAmBerCollector::appendPortToJson()
{
    Json::Value& portJson = _amberJson["ports"][getPortKey()];
    portJson = Json::Value(Json::objectValue);
    for (const auto& field : _collectVisibleFields())
    {
        portJson[field.field_name] = field.value;
    }
}

void MlxlinkAmBerCollector::appendPortToReport()
{
    _amberReport.push_back({getPortKey(), _collectVisibleFields()});
}

void MlxlinkAmBerCollector::appendPortToCsv()
{
    vector<AmberReportField> row = _collectVisibleFields();
    _csvHasCollectedFields = _csvHasCollectedFields || !row.empty();
    if (shouldPrependIdentity())
    {
        vector<AmberReportField> identity = getPortIdentityFields();
        row.insert(row.begin(), identity.begin(), identity.end());
    }
    _csvRows.push_back(std::move(row));
}

string MlxlinkAmBerCollector::exportToJSON() const
{
    return _amberJson.toStyledString();
}

void MlxlinkAmBerCollector::init()
{
    _lastCollectError.clear();

    try
    {
        _isPortPCIE = (_pnat == PNAT_PCIE);

        if (!_isPortPCIE)
        {
            resetLocalParser(ACCESS_REG_PMDR);
            updateField("local_port", _localPort);
            sendRegister(ACCESS_REG_PMDR, MACCESS_REG_METHOD_GET);

            _isMCMSysValid = getFieldValue("mcm_tile_valid");
            _isGBSysValid = getFieldValue("gb_valid");
            _pllGroup = getFieldValue("pll_index");

            resetLocalParser(ACCESS_REG_PDDR);
            updateField("local_port", _localPort);
            updateField("page_select", PDDR_OPERATIONAL_INFO_PAGE);
            sendRegister(ACCESS_REG_PDDR, MACCESS_REG_METHOD_GET);

            bool linkUp = getFieldValue("phy_mngr_fsm_state") == PHY_MNGR_ACTIVE_LINKUP;

            _protoActive = getFieldValue("proto_active");
            if (_protoActive == NVLINK)
            {
                _isPortNVLINK = true;
                _protoActive = IB;
            }

            _isPortIB = (_protoActive == IB) && (_pnat != PNAT_PCIE);
            _isPortETH = (_protoActive == ETH) && (_pnat != PNAT_PCIE);
            _maxLanes = MAX_NETWORK_LANES;

            resetLocalParser(ACCESS_REG_PPAOS);
            updateField("local_port", _localPort);
            sendRegister(ACCESS_REG_PPAOS, MACCESS_REG_METHOD_GET);
            _inPRBSMode = getFieldValue("phy_test_mode_status") == 1;

            if (_protoActive == IB)
            {
                updateModeAsActive();

                // Restore PDDR parser after updateModeAsActive() changed it to PTYS.
                resetLocalParser(ACCESS_REG_PDDR);
                updateField("local_port", _localPort);
                updateField("page_select", PDDR_OPERATIONAL_INFO_PAGE);
                sendRegister(ACCESS_REG_PDDR, MACCESS_REG_METHOD_GET);
                
                _activeSpeed = _isPortNVLINK ? getFieldValue("link_nvlink_active") : getFieldValue("link_speed_active");
                string linkSpeedActive = SupportedSpeeds2Str((_isNvlinkModeB || _isNvlinkModeA) ? NVLINK : IB,
                                                             _activeSpeed, true, _isModeAsActive);
                if (_isNvlinkModeB || _isNvlinkModeA)
                {
                    if (_inPRBSMode)
                    {
                        updateNumOfLanesForTestModeNVL6();
                    }
                    else
                    {
                        _numOfLanes = linkSpeedActive.empty()                                  ? 0 :
                                      checkNvl6ModeBSpeed(linkSpeedActive) || _isModeAsActive ? 2 :
                                                                                                 1;
                    }
                }
                else
                {
                    _numOfLanes = getFieldValue("link_width_active");
                }
                _maxLanes = MAX_IB_LANES;
            }
            else
            {
                if (linkUp)
                {
                    resetParser(ACCESS_REG_PTYS);
                    updateField("local_port", _localPort);
                    updateField("proto_mask", _protoActive);
                    sendRegister(ACCESS_REG_PTYS, MACCESS_REG_METHOD_GET);

                    _activeSpeed = _productTechnology >= PRODUCT_16NM ? getFieldValue("ext_eth_proto_oper") :
                                                                        getFieldValue("eth_proto_oper");
                    _numOfLanes = _productTechnology >= PRODUCT_16NM ? _mlxlinkMaps->_ExtETHSpeed2Lanes[_activeSpeed] :
                                                                       _mlxlinkMaps->_ETHSpeed2Lanes[_activeSpeed];
                }
                else
                {
                    resetParser(ACCESS_REG_PMLP);
                    updateField("local_port", _localPort);
                    sendRegister(ACCESS_REG_PMLP, MACCESS_REG_METHOD_GET);

                    _activeSpeed = 0;
                    _numOfLanes = getFieldValue("width");
                }
            }

            resetLocalParser(ACCESS_REG_PPAOS);
            updateField("local_port", _localPort);
            sendRegister(ACCESS_REG_PPAOS, MACCESS_REG_METHOD_GET);

            _inPRBSMode = getFieldValue("phy_test_mode_status") == 1;

            resetLocalParser(ACCESS_REG_PDDR);
            updateField("local_port", _localPort);
            updateField("pnat", PNAT_LOCAL);
            updateField("module_info_ext", 1); // Use this statement to convert the electrical units to uW
            updateField("page_select", PDDR_MODULE_INFO_PAGE);
            sendRegister(ACCESS_REG_PDDR, MACCESS_REG_METHOD_GET);

            u_int32_t cableType = getFieldValue("cable_type");
            _cablePlugged = (cableType != UNIDENTIFIED) && (cableType != UNPLUGGED);

            resetLocalParser(ACCESS_REG_PMLP);
            updateField("local_port", _localPort);
            sendRegister(ACCESS_REG_PMLP, MACCESS_REG_METHOD_GET);

            _moduleIndex = getFieldValue("module_0");
            _slotIndex = getFieldValue("slot_index_0");

            resetLocalParser(ACCESS_REG_PMPT);
            updateField("module", _moduleIndex);
            updateField("slot_index", _slotIndex);
            updateField("host_media", 1);
            updateField("lane_mask", 0x1);
            sendRegister(ACCESS_REG_PMPT, MACCESS_REG_METHOD_GET);

            _moduleHostSt = getFieldValue("status");

            resetLocalParser(ACCESS_REG_PMPT);
            updateField("module", _moduleIndex);
            updateField("slot_index", _slotIndex);
            updateField("host_media", 0);
            updateField("lane_mask", 0x1);
            sendRegister(ACCESS_REG_PMPT, MACCESS_REG_METHOD_GET);

            _moduleMediaSt = getFieldValue("status");

            _inPRBSMode |= (_moduleHostSt >= PMPT_STATUS_GEN_ONLY || _moduleMediaSt >= PMPT_STATUS_GEN_ONLY);
        }
        else
        {
            resetParser(ACCESS_REG_MPEIN);
            updateField("pcie_index", _pcieIndex);
            updateField("depth", _depth);
            updateField("node", _node);
            sendRegister(ACCESS_REG_MPEIN, MACCESS_REG_METHOD_GET);

            _numOfLanes = getFieldValue("link_width_active");
            _maxLanes = MAX_PCIE_LANES;
        }
    }
    catch (const std::exception& exc)
    {
        // Record the failure instead of swallowing it silently. init() still does not propagate
        // (CLI behavior unchanged), but the SDK path can inspect _lastCollectError.
        _lastCollectError = exc.what();
    }
    catch (...)
    {
        _lastCollectError = "Unknown error during amBER init()";
    }
}

const map<AMBER_SHEET, AmberSheetInfo>& MlxlinkAmBerCollector::getAmberSheets() const
{
    static const map<AMBER_SHEET, AmberSheetInfo> catalog = []()
    {
        map<AMBER_SHEET, AmberSheetInfo> sheets;
        sheets[AMBER_SHEET_GENERAL] = AmberSheetInfo{"GENERAL", {6, 6, 6}};
        sheets[AMBER_SHEET_INDEXES] = AmberSheetInfo{"INDEXES", {8, 3, 4}};
        sheets[AMBER_SHEET_LINK_STATUS] = AmberSheetInfo{"Link_STATUS", {100, 99, 41}};
        sheets[AMBER_SHEET_MODULE_STATUS] = AmberSheetInfo{"MODULE_STATUS", {106, 117, 0}};
        sheets[AMBER_SHEET_SYSTEM] = AmberSheetInfo{"SYSTEM", {22, 19, 10}};
        sheets[AMBER_SHEET_SERDES_16NM] = AmberSheetInfo{"HDR_SERDES", {376, 736, 0}};
        sheets[AMBER_SHEET_SERDES_7NM] = AmberSheetInfo{"NDR_SERDES", {182, 362, 406}};
        sheets[AMBER_SHEET_SERDES_5NM_GEN7] = AmberSheetInfo{"SERDES_5NM_GEN7", {102, 102, 0}};
        sheets[AMBER_SHEET_PORT_COUNTERS] = AmberSheetInfo{"PORT_COUNTERS", {45, 0, 50}};
        sheets[AMBER_SHEET_TROUBLESHOOTING] = AmberSheetInfo{"TROUBLESHOOTING", {6, 2, 0}};
        sheets[AMBER_SHEET_PHY_OPERATION_INFO] = AmberSheetInfo{"PHY_OP", {18, 17, 15}};
        sheets[AMBER_SHEET_LINK_UP_INFO] = AmberSheetInfo{"LINK_UP", {12, 12, 0}};
        sheets[AMBER_SHEET_LINK_DOWN_INFO] = AmberSheetInfo{"LINK_DOWN", {19, 18, 0}};
        sheets[AMBER_SHEET_TEST_MODE_INFO] = AmberSheetInfo{"TEST_MODE", {68, 136, 0}};
        sheets[AMBER_SHEET_TEST_MODE_MODULE_INFO] = AmberSheetInfo{"MODULE_TEST_MODE", {70, 110, 0}};
        sheets[AMBER_SHEET_EXT_MODULE_STATUS] = AmberSheetInfo{"EXT_MODULE_STATUS", {335, 269, 0}};
        sheets[AMBER_SHEET_RECOVERY_COUNTERS] = AmberSheetInfo{"RECOVERY_COUNTERS", {38, 25, 0}};
        sheets[AMBER_SHEET_SERDES_5NM_GEN8] = AmberSheetInfo{"SERDES_5NM_GEN8", {1482, 0, 0}};
        return sheets;
    }();

    return catalog;
}

vector<AMBER_SHEET> MlxlinkAmBerCollector::parseSheetIds(const vector<string>& sheetIds) const
{
    const map<AMBER_SHEET, AmberSheetInfo>& sheets = getAmberSheets();
    u_int32_t sheetId = 0;
    vector<AMBER_SHEET> parsed;

    for (const string& sheetIdStr : sheetIds)
    {
        strToUint32((char*)sheetIdStr.c_str(), sheetId);
        if (sheets.find((AMBER_SHEET)sheetId) == sheets.end())
        {
            throw MlxRegException("Invalid sheet index [" + std::to_string(sheetId) +
                                  "], check the help menu for valid sheets indexes");
        }
        if (isIn((AMBER_SHEET)sheetId, parsed))
        {
            throw MlxRegException("Duplicated sheet index [" + std::to_string(sheetId) +
                                  "], please fix the duplication and run again");
        }
        parsed.push_back((AMBER_SHEET)sheetId);
    }
    return parsed;
}

void MlxlinkAmBerCollector::setSheetsToDump(const vector<string>& sheetIds)
{
    _sheetsToDump = parseSheetIds(sheetIds);
    initAmberSheetsToDump();
}

static string trimSpaces(const string& text)
{
    size_t first = text.find_first_not_of(" \t");
    if (first == string::npos)
    {
        return "";
    }
    return text.substr(first, text.find_last_not_of(" \t") - first + 1);
}

vector<string> MlxlinkAmBerCollector::validateFieldNames(const vector<string>& fieldNames)
{
    vector<string> names;
    for (const string& rawName : fieldNames)
    {
        string fieldName = trimSpaces(rawName);
        if (fieldName.empty())
        {
            throw MlxRegException("Wrong input format. Empty amBER field name at position " +
                                  std::to_string(names.size() + 1) +
                                  ", please provide a list of names [field_name1,field_name2,...]");
        }
        if (isIn(fieldName, names))
        {
            throw MlxRegException("Duplicated amBER field name \"" + fieldName +
                                  "\", please fix the duplication and run again");
        }
        names.push_back(fieldName);
    }
    return names;
}

void MlxlinkAmBerCollector::setFieldsToDump(const vector<string>& fieldNames, const string& unknownFieldsHint)
{
    _fieldsToDump = validateFieldNames(fieldNames);
    _unknownFieldsHint = unknownFieldsHint;
}

bool MlxlinkAmBerCollector::isFieldRequested(const string& fieldName) const
{
    return _fieldsToDump.empty() || isIn(fieldName, _fieldsToDump);
}

const AmberFieldNameEntry* MlxlinkAmBerCollector::getFieldNameList(size_t& count) const
{
    count = sizeof(AMBER_FIELD_NAMES_EXT) / sizeof(AMBER_FIELD_NAMES_EXT[0]);
    return AMBER_FIELD_NAMES_EXT;
}

const char* MlxlinkAmBerCollector::getFieldNameListVersion() const
{
    return AMBER_FIELD_NAMES_EXT_AMBER_VERSION;
}

bool MlxlinkAmBerCollector::matchFieldName(const char* listedName, const string& fieldName)
{
    const char* listed = listedName;
    const char* name = fieldName.c_str();
    while (*listed)
    {
        if (listed[0] == '{' && listed[1] == 'N' && listed[2] == ':')
        {
            char* end = nullptr;
            unsigned long lo = strtoul(listed + 3, &end, 10);
            if (*end != '-')
            {
                return false;
            }
            unsigned long hi = strtoul(end + 1, &end, 10);
            if (*end != '}')
            {
                return false;
            }
            size_t digits = 0;
            while (isdigit(static_cast<unsigned char>(name[digits])))
            {
                digits++;
            }
            if (digits == 0 || digits > 9 || (digits > 1 && name[0] == '0'))
            {
                return false;
            }
            unsigned long value = strtoul(name, nullptr, 10);
            if (value < lo || value > hi)
            {
                return false;
            }
            listed = end + 1;
            name += digits;
            continue;
        }
        if (*listed != *name)
        {
            return false;
        }
        listed++;
        name++;
    }
    return *name == '\0';
}

vector<AMBER_SHEET> MlxlinkAmBerCollector::findFieldSheets(const string& fieldName) const
{
    size_t count = 0;
    const AmberFieldNameEntry* list = getFieldNameList(count);

    std::set<AMBER_SHEET> sheets;
    for (size_t i = 0; i < count; i++)
    {
        if (matchFieldName(list[i].name, fieldName))
        {
            sheets.insert(list[i].sheet);
        }
    }
    return vector<AMBER_SHEET>(sheets.begin(), sheets.end());
}

vector<AmberSheetFieldNames> MlxlinkAmBerCollector::getFieldNamesBySheet(const vector<string>& sheetIds) const
{
    const map<AMBER_SHEET, AmberSheetInfo>& catalog = getAmberSheets();
    vector<AMBER_SHEET> sheets = parseSheetIds(sheetIds);
    if (sheets.empty())
    {
        for (const auto& sheet : catalog)
        {
            sheets.push_back(sheet.first);
        }
    }

    vector<AmberSheetFieldNames> result;
    map<AMBER_SHEET, size_t> resultIndex;
    for (AMBER_SHEET sheet : sheets)
    {
        resultIndex[sheet] = result.size();
        result.push_back(AmberSheetFieldNames{sheet, catalog.at(sheet).name, {}});
    }

    size_t count = 0;
    const AmberFieldNameEntry* list = getFieldNameList(count);
    for (size_t i = 0; i < count; i++)
    {
        auto requested = resultIndex.find(list[i].sheet);
        if (requested != resultIndex.end())
        {
            result[requested->second].fields.push_back(list[i].name);
        }
    }
    return result;
}

Json::Value MlxlinkAmBerCollector::getFieldNamesJson(const vector<string>& sheetIds) const
{
    Json::Value output;
    output["amber_version"] = getFieldNameListVersion();
    output["sheets"] = Json::Value(Json::arrayValue);
    for (const AmberSheetFieldNames& sheet : getFieldNamesBySheet(sheetIds))
    {
        Json::Value sheetJson;
        sheetJson["index"] = static_cast<unsigned int>(sheet.sheet);
        sheetJson["name"] = sheet.name;
        sheetJson["fields"] = Json::Value(Json::arrayValue);
        for (const string& field : sheet.fields)
        {
            sheetJson["fields"].append(field);
        }
        output["sheets"].append(sheetJson);
    }
    return output;
}

void MlxlinkAmBerCollector::resolveFieldSheets()
{
    _foundFields.clear();
    _unreportedFields.clear();
    if (_fieldsToDump.empty())
    {
        return;
    }

    string unknown;
    bool rangeCopied = false;
    string outside;
    std::set<AMBER_SHEET> needed;
    for (const string& fieldName : _fieldsToDump)
    {
        vector<AMBER_SHEET> holding = findFieldSheets(fieldName);
        if (holding.empty())
        {
            unknown += (unknown.empty() ? "" : ", ") + string("\"") + fieldName + "\"";
            rangeCopied = rangeCopied || fieldName.find("{N:") != string::npos;
            continue;
        }

        vector<AMBER_SHEET> usable;
        for (AMBER_SHEET sheet : holding)
        {
            if (_sheetsToDump.empty() || isIn(sheet, _sheetsToDump))
            {
                usable.push_back(sheet);
            }
        }
        if (usable.empty())
        {
            string holdingSheets;
            for (AMBER_SHEET sheet : holding)
            {
                holdingSheets += (holdingSheets.empty() ? "" : ", ") + to_string(static_cast<unsigned int>(sheet));
            }
            string selected;
            for (AMBER_SHEET sheet : _sheetsToDump)
            {
                selected += (selected.empty() ? "" : ", ") + to_string(static_cast<unsigned int>(sheet));
            }
            outside += (outside.empty() ? "" : "\n") + string("field \"") + fieldName + "\" is in sheet " +
                       holdingSheets + ", not in the requested sheets [" + selected + "]";
            continue;
        }
        needed.insert(usable.begin(), usable.end());
    }

    if (!unknown.empty() || !outside.empty())
    {
        string error;
        if (!unknown.empty())
        {
            error = "Unknown amBER field(s): " + unknown +
                    (rangeCopied ?
                       ". A name with {N:lo-hi} stands for a number from lo to hi, write the number in its place" :
                       "") +
                    (_unknownFieldsHint.empty() ? "" : ". " + _unknownFieldsHint);
        }
        if (!outside.empty())
        {
            error += (error.empty() ? "" : "\n") + outside;
        }
        throw MlxRegException(error);
    }

    vector<pair<AMBER_SHEET, FIELDS_COUNT>> narrowed;
    for (const auto& sheet : _sheetsList)
    {
        if (needed.find(sheet.first) != needed.end())
        {
            narrowed.push_back(sheet);
        }
    }
    _sheetsList = narrowed;
}

void MlxlinkAmBerCollector::updateUnreportedFields()
{
    _unreportedFields.clear();
    for (const string& fieldName : _fieldsToDump)
    {
        if (_foundFields.find(fieldName) == _foundFields.end())
        {
            _unreportedFields.push_back(fieldName);
        }
    }
}

void MlxlinkAmBerCollector::initAmberSheetsToDump()
{
    _sheetsList.clear();

    if (_sheetsToDump.empty())
    {
        for (const auto& sheet : getAmberSheets())
        {
            _sheetsList.push_back({sheet.first, sheet.second.fields});
        }
    }
    else
    {
        for (AMBER_SHEET sheet : _sheetsToDump)
        {
            _sheetsList.push_back({sheet, getAmberSheets().at(sheet).fields});
        }
    }
}

bool MlxlinkAmBerCollector::isGBValid()
{
    return _isGBSysValid;
}

bool MlxlinkAmBerCollector::isMCMValid()
{
    return _isMCMSysValid;
}

string MlxlinkAmBerCollector::getCurrentTimeStamp()
{
    timeval curTime;
    gettimeofday(&curTime, NULL);
    int millis = curTime.tv_usec / 1000;

    char buffer[80];
    std::time_t curTime_secs = curTime.tv_sec;
    struct tm localTime = getLocalTime(curTime_secs);
    strftime(buffer, 80, "%x-%X", &localTime);

    char currentTime[84] = "";
    sprintf(currentTime, "%s.%03d", buffer, millis);
    return string(currentTime);
}

string MlxlinkAmBerCollector::getNodeGUID()
{
    string strGuid;

    if (_isHca || dm_is_gpu(static_cast<dm_dev_id_t>(_devID)))
    {
        resetLocalParser(ACCESS_REG_PGUID);
        updateField("local_port", _localPort);
        sendRegister(ACCESS_REG_PGUID, MACCESS_REG_METHOD_GET);

        strGuid = getRawFieldValueStr("node_guid");
    }
    else
    {
        char charGuid[64];
        resetLocalParser(ACCESS_REG_SPZR);
        sendRegister(ACCESS_REG_SPZR, MACCESS_REG_METHOD_GET);

        sprintf(charGuid, "0x%llx",
                (unsigned long long)add32BitTo64(getFieldValue("node_guid_h"), getFieldValue("node_guid_l")));
        strGuid = string(charGuid);
    }

    return strGuid.empty() ? NA_FIELD_VALUE : strGuid;
}

string MlxlinkAmBerCollector::getMACAddress()
{
    char charMac[64];
    string strMac;
    string fieldName;

    if (_isHca)
    {
        resetLocalParser(ACCESS_REG_MGIR);
        sendRegister(ACCESS_REG_MGIR, MACCESS_REG_METHOD_GET);
        fieldName = "manufacturing_base_mac";
    }
    else
    {
        resetLocalParser(ACCESS_REG_SPAD);
        sendRegister(ACCESS_REG_SPAD, MACCESS_REG_METHOD_GET);
        fieldName = "base_mac";
    }

    sprintf(charMac, "0x%llx",
            (unsigned long long)add32BitTo64(getFieldValue(fieldName + "_47_32"), getFieldValue(fieldName + "_31_0")));

    strMac = string(charMac);

    return strMac.empty() ? NA_FIELD_VALUE : strMac;
}

vector<AmberField> MlxlinkAmBerCollector::getIndexesInfo()
{
    vector<AmberField> fields;

    if (_isPortIB || _isPortPCIE)
    {
        fields.push_back(AmberField("Node_GUID", getNodeGUID()));
    }

    if (_isPortETH)
    {
        fields.push_back(AmberField("MAC_Address", getMACAddress()));
    }
    string aggregatedPort = NA_FIELD_VALUE;
    string planePort = NA_FIELD_VALUE;
    AmberField::_dataValid = true;
    fields.push_back(AmberField("Port_Number", getPortNumberStr(), !_isPortPCIE));
    fields.push_back(AmberField("depth", to_string(_depth), _isPortPCIE));
    fields.push_back(AmberField("pcie_index", to_string(_pcieIndex), _isPortPCIE));
    fields.push_back(AmberField("node", to_string(_node), _isPortPCIE));

    if ((_productTechnology == PRODUCT_5NM || _productTechnology == SERDES_GEN_8) &&
        !dm_is_gpu(static_cast<dm_dev_id_t>(_devID)))
    {
        resetLocalParser(ACCESS_REG_PPCR);
        updateField("local_port", _localPort);
        sendRegister(ACCESS_REG_PPCR, MACCESS_REG_METHOD_GET);
        aggregatedPort = getRawFieldValueStr("aggregated_port");
        planePort = getRawFieldValueStr("plane");
    }
    fields.push_back(AmberField("aggregated_port", aggregatedPort, _isPortIB));
    fields.push_back(AmberField("plane_port", planePort, _isPortIB));

    string labelCage = NA_FIELD_VALUE;
    string ipilStat = NA_FIELD_VALUE;
    string splitStat = NA_FIELD_VALUE;

    if (!_isPortPCIE)
    {
        resetLocalParser(ACCESS_REG_MGIR);
        sendRegister(ACCESS_REG_MGIR, MACCESS_REG_METHOD_GET);
        fields.push_back(AmberField("IC_GA", to_string(getFieldValue("ga")), _isPortIB || _isPortNVLINK));

        if (dm_dev_is_switch(static_cast<dm_dev_id_t>(_devID)))
        {
            resetLocalParser(ACCESS_REG_PLLP);
            updateField("local_port", _localPort);
            sendRegister(ACCESS_REG_PLLP, MACCESS_REG_METHOD_GET);
            labelCage = getRawFieldValueStr("label_port");

            if (getFieldValue("ipil_stat") == 0)
            {
                ipilStat = getRawFieldValueStr("ipil_num");
            }
            if (getFieldValue("split_stat") == 0)
            {
                splitStat = getRawFieldValueStr("split_num");
            }
        }
    }
    fields.push_back(AmberField("Label_cage", labelCage));
    fields.push_back(AmberField("IPIL", ipilStat, _isPortIB));
    fields.push_back(AmberField("split", splitStat, _isPortIB));

    return fields;
}

vector<AmberField> MlxlinkAmBerCollector::getGeneralInfo()
{
    vector<AmberField> fields;

    AmberField::_dataValid = true;

    fields.push_back(AmberField("amBer_Version", AMBER_VERSION));
    fields.push_back(AmberField("TimeStamp", getCurrentTimeStamp()));
    fields.push_back(AmberField("Iteration/Sweep", to_string(_iteration)));
    fields.push_back(AmberField("Test_Description", _testMode));
    fields.push_back(AmberField("collection_tool", "Mlxlink"));
    fields.push_back(AmberField("collection_tool_version", PKG_VER));

    return fields;
}

vector<AmberField> MlxlinkAmBerCollector::getSystemInfo()
{
    vector<AmberField> fields;

    try
    {
        string sysVol = NA_FIELD_VALUE;
        string sysCur = NA_FIELD_VALUE;
        string sensNameVoltage = NA_FIELD_VALUE;
        string sensNameTemp = NA_FIELD_VALUE;
        string temp = NA_FIELD_VALUE;
        string numPlanes = NA_FIELD_VALUE;
        string thermalThrottlingNormalCnt = NA_FIELD_VALUE;
        string thermalThrottlingWarningCnt = NA_FIELD_VALUE;
        string thermalThrottlingCriticalCnt = NA_FIELD_VALUE;
        string tileNum = NA_FIELD_VALUE;
        string slotIndex = NA_FIELD_VALUE;
        string retimerValid = NA_FIELD_VALUE;
        string retimerDpNum = NA_FIELD_VALUE;
        string retimerDieNum = NA_FIELD_VALUE;
        u_int32_t tileNumInt = 0;

        if (!_isPortPCIE)
        {
            resetLocalParser(ACCESS_REG_PMDR);
            updateField("local_port", _localPort);
            sendRegister(ACCESS_REG_PMDR, MACCESS_REG_METHOD_GET);
            if (_isMCMSysValid)
            {
                tileNumInt = getFieldValue("mcm_tile_num");
                tileNum = to_string(tileNumInt);
            }
            slotIndex = getFieldStr("slot_index");

            fields.push_back(AmberField("MCM_system", to_string(_isMCMSysValid)));
            fields.push_back(AmberField("Tile_Num", tileNum));
            fields.push_back(AmberField("slot_index", slotIndex));
            fields.push_back(AmberField("Module_Lanes_Used", getBitmaskPerLaneStr(getFieldValue("module_lane_mask"))));
            fields.push_back(AmberField("PLL_Index", to_string(_pllGroup)));

            if ((_productTechnology == PRODUCT_5NM || _productTechnology == SERDES_GEN_8) && _isPortIB)
            {
                retimerValid = getFieldStr("gb_valid");
                retimerDpNum = getFieldStr("gb_dp_num");
                if (retimerValid != "0")
                {
                    retimerDieNum = getFieldStr("gearbox_die_num");
                }
            }
            fields.push_back(AmberField("Retimer_valid", retimerValid));
            fields.push_back(AmberField("Retimer_dp_num", retimerDpNum));
            fields.push_back(AmberField("Retimer_die_num", retimerDieNum));
        }

        fields.push_back(AmberField("Device_Description", _mstDevName.c_str()));

        if (!dm_is_gpu(static_cast<dm_dev_id_t>(_devID)))
        {
            resetLocalParser(ACCESS_REG_MSGI);
            sendRegister(ACCESS_REG_MSGI, MACCESS_REG_METHOD_GET);
            fields.push_back(AmberField("Device_Part_Number", getAscii("part_number", 20)));
        }

        resetLocalParser(ACCESS_REG_MGIR);
        sendRegister(ACCESS_REG_MGIR, MACCESS_REG_METHOD_GET);
        string fwVersion =
          getFieldStr("extended_major") + "." + getFieldStr("extended_minor") + "." + getFieldStr("extended_sub_minor");
        string tech = _mlxlinkMaps->_tech[getFieldValue("technology")];
        fields.push_back(AmberField("Device_FW_Version", fwVersion));

        if (!dm_is_gpu(static_cast<dm_dev_id_t>(_devID)))
        {
            resetLocalParser(ACCESS_REG_MDIR);
            sendRegister(ACCESS_REG_MDIR, MACCESS_REG_METHOD_GET);
            fields.push_back(AmberField("Device_ID", getRawFieldValueStr("device_id")));
            fields.push_back(AmberField("SerDes_Technology_(16nm/7nm_5nm)", tech));

            resetLocalParser(ACCESS_REG_MVCAP);
            sendRegister(ACCESS_REG_MVCAP, MACCESS_REG_METHOD_GET);
            _isValidSensorMvcap = getFieldValue("sensor_map_lo") & 0x1;
        }

        if (_isValidSensorMvcap)
        {
            resetLocalParser(ACCESS_REG_MVCR);
            sendRegister(ACCESS_REG_MVCR, MACCESS_REG_METHOD_GET);
            sysVol = to_string(getFieldValue("voltage_sensor_value") * 0.01) + "V";
            sysCur = getFieldStr("current_sensor_value");
            sensNameVoltage =
              getFullString(add32BitTo64(getFieldValue("sensor_name_hi"), getFieldValue("sensor_name_lo")));
        }
        fields.push_back(AmberField("System_Voltage", sysVol));
        fields.push_back(AmberField("System_Current", sysCur));
        fields.push_back(AmberField("Voltage/Current_sensor_name", sensNameVoltage));

        resetLocalParser(ACCESS_REG_MTCAP);
        sendRegister(ACCESS_REG_MTCAP, MACCESS_REG_METHOD_GET);
        _isValidSensorMtcap = getFieldValue("sensor_map_lo") & 0x1;
        if (_isValidSensorMtcap)
        {
            resetLocalParser(ACCESS_REG_MTMP);
            sendRegister(ACCESS_REG_MTMP, MACCESS_REG_METHOD_GET);
            temp = getTemp(getFieldValue("temperature"), 8);
            sensNameTemp =
              getFullString(add32BitTo64(getFieldValue("sensor_name_hi"), getFieldValue("sensor_name_lo")));
        }
        fields.push_back(AmberField("Chip_Temp", temp));
        fields.push_back(AmberField("Temp_sensor_name", sensNameTemp));

        if (!dm_is_gpu(static_cast<dm_dev_id_t>(_devID)))
        {
            resetLocalParser(ACCESS_REG_MSGI);
            sendRegister(ACCESS_REG_MSGI, MACCESS_REG_METHOD_GET);
            fields.push_back(AmberField("Device_SN", getAscii("serial_number", 24)));
        }

        if ((_productTechnology == PRODUCT_5NM || _productTechnology == SERDES_GEN_8) && _isPortIB &&
            !dm_is_gpu(static_cast<dm_dev_id_t>(_devID)))
        {
            resetLocalParser(ACCESS_REG_PPCR);
            updateField("local_port", _localPort);
            sendRegister(ACCESS_REG_PPCR, MACCESS_REG_METHOD_GET);
            numPlanes = getRawFieldValueStr("num_of_planes");

            fields.push_back(AmberField("num_of_planes", numPlanes));
        }
        if (dm_is_gpu(static_cast<dm_dev_id_t>(_devID)))
        {
            resetLocalParser(ACCESS_REG_MTSR);
            sendRegister(ACCESS_REG_MTSR, MACCESS_REG_METHOD_GET);
            thermalThrottlingNormalCnt = getRawFieldValueStr("normal_events_cnt");
            thermalThrottlingWarningCnt = getRawFieldValueStr("warning_events_cnt");
            thermalThrottlingCriticalCnt = getRawFieldValueStr("critical_events_cnt");

            fields.push_back(AmberField("l1_Thermal_throttling_normal_cnt", thermalThrottlingNormalCnt));
            fields.push_back(AmberField("l1_Thermal_throttling_warning_cnt", thermalThrottlingWarningCnt));
            fields.push_back(AmberField("l1_Thermal_throttling_critical_cnt", thermalThrottlingCriticalCnt));
        }
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get Device information: %s", exc.what());
    }

    return fields;
}

string MlxlinkAmBerCollector::getClRawBer()
{
    double rawBerCoef = getFieldValue("raw_ber_coef");
    double rawBerMag = getFieldValue("raw_ber_magnitude");
    double rawBer = rawBerCoef * std::pow(10, -rawBerMag);
    double timeSinceLinkUp =
      ((double)add32BitTo64(getFieldValue("time_since_last_clear_high"), getFieldValue("time_since_last_clear_low"))) /
      1000.0;
    double activeRate =
      _protoActive == IB ? _mlxlinkMaps->_IBSpeed2gNum[_activeSpeed] : _mlxlinkMaps->_EthExtSpeed2gNum[_activeSpeed];

    double rateBerLane = (activeRate / _numOfLanes) * pow(10.0, 9);

    double clBer = 0;
    char clBerStr[128];
    if (activeRate)
    {
        clBer = 1 - exp(-1 * rateBerLane * timeSinceLinkUp * rawBer);
    }
    sprintf(clBerStr, "%.1E", clBer);

    return string(clBerStr);
}

vector<AmberField> MlxlinkAmBerCollector::getPhyOperationInfo()
{
    vector<AmberField> fields;

    try
    {
        resetLocalParser(ACCESS_REG_PDDR);
        updateField("local_port", _localPort);
        updateField("page_select", PDDR_OPERATIONAL_INFO_PAGE);
        sendRegister(ACCESS_REG_PDDR, MACCESS_REG_METHOD_GET);

        string phyManagerLinkEnabledStr = NA_FIELD_VALUE;
        string coreToPhyLinkEnabledStr = NA_FIELD_VALUE;
        string cableProtoCapStr = NA_FIELD_VALUE;

        fields.push_back(AmberField("eth_an_fsm_state",
                                    _mlxlinkMaps->_ethANFsmState[getFieldValue("eth_an_fsm_"
                                                                               "state")],
                                    !_isPortPCIE));
        fields.push_back(AmberField("ib_phy_fsm_state",
                                    _mlxlinkMaps->_ibPhyFsmState[getFieldValue("ib_phy_fsm_"
                                                                               "state")],
                                    !_isPortPCIE));
        if (_isPortNVLINK && !_isFnmPort)
        {
            phyManagerLinkEnabledStr =
                getStrByMask(getFieldValue("phy_manager_link_nvlink_enabled"), _mlxlinkMaps->_NVLINKSpeed2Str);
            coreToPhyLinkEnabledStr =
                getStrByMask(getFieldValue("core_to_phy_link_nvlink_enabled"), _mlxlinkMaps->_NVLINKSpeed2Str, "/");
            cableProtoCapStr = getStrByMask(getFieldValue("cable_nvlink_proto_cap"), _mlxlinkMaps->_NVLINKSpeed2Str);
        }
        else if (_isPortIB)
        {
            phyManagerLinkEnabledStr =
              getStrByMask(getFieldValue("phy_manager_link_proto_enabled"), _mlxlinkMaps->_IBSpeed2Str);
            coreToPhyLinkEnabledStr =
              getStrByMask(getFieldValue("core_to_phy_link_proto_enabled"), _mlxlinkMaps->_IBSpeed2Str);
            cableProtoCapStr = getStrByMask(getFieldValue("cable_link_speed_cap"), _mlxlinkMaps->_IBSpeed2Str);
        }
        else if (_isPortETH)
        {
            phyManagerLinkEnabledStr =
              getStrByMask(getFieldValue("phy_manager_link_eth_enabled"), _mlxlinkMaps->_EthExtSpeed2Str);
            coreToPhyLinkEnabledStr =
              getStrByMask(getFieldValue("core_to_phy_link_eth_enabled"), _mlxlinkMaps->_EthExtSpeed2Str);
            cableProtoCapStr = getStrByMask(getFieldValue("cable_ext_eth_proto_cap"), _mlxlinkMaps->_EthExtSpeed2Str);
        }
        fields.push_back(AmberField("phy_manager_link_enabled", phyManagerLinkEnabledStr, !_isPortPCIE));
        fields.push_back(AmberField("core_to_phy_link_enabled", coreToPhyLinkEnabledStr, !_isPortPCIE));
        fields.push_back(AmberField("cable_proto_cap", cableProtoCapStr, !_isPortPCIE));
        u_int32_t phyMngrFsmState = getFieldValue("phy_mngr_fsm_state");
        string loopbackMode = (phyMngrFsmState != PHY_MNGR_DISABLED) ?
                                _mlxlinkMaps->_loopbackModeList[getFieldValue("loopback_mode")].second :
                                "-1";
        u_int32_t fecModeRequest = (u_int32_t)log2((float)getFieldValue("fec_mode_request"));
        fields.push_back(AmberField("loopback_mode", loopbackMode, !_isPortPCIE));
        fields.push_back(AmberField("fec_mode_request", _mlxlinkMaps->_fecModeActive[fecModeRequest], !_isPortPCIE));

        if (_isPortPCIE)
        {
            resetLocalParser(ACCESS_REG_MPEIN);
            updateField("depth", _depth);
            updateField("pcie_index", _pcieIndex);
            updateField("node", _node);
            sendRegister(ACCESS_REG_MPEIN, MACCESS_REG_METHOD_GET);

            fields.push_back(AmberField("link_width_enabled", getFieldStr("link_width_enabled") + "x"));
            fields.push_back(AmberField("link_speed_enabled", pcieSpeedStr(getFieldValue("link_speed_enabled"))));
            fields.push_back(AmberField("lane0_physical_position", getFieldStr("lane0_physical_position")));
            fields.push_back(AmberField("num_of_pfs", getFieldStr("num_of_pfs")));
            fields.push_back(AmberField("num_of_vfs", getFieldStr("num_of_vfs")));
            fields.push_back(AmberField("bdf0", getFieldStr("bdf0")));
            fields.push_back(AmberField("max_read_request_size",
                                        _mlxlinkMaps->_maxReadReqSize[getFieldValue("max_read_request_size")]));
            fields.push_back(AmberField("max_payload_size", _mlxlinkMaps->_maxReadReqSize[getFieldValue("max_payload_"
                                                                                                        "size")]));
            fields.push_back(AmberField("pwr_status", _mlxlinkMaps->_pwrStatus[getFieldValue("pwr_status")]));
            fields.push_back(AmberField("port_type", _mlxlinkMaps->_portType[getFieldValue("port_type")]));
            fields.push_back(
              AmberField("link_peer_max_speed", _mlxlinkMaps->_linkPeerMaxSpeed[getFieldValue("link_peer_max_speed")]));
            fields.push_back(AmberField("pci_power", getFieldStr("pci_power") + 'W'));
            fields.push_back(
              AmberField("device_status", getStrByMask(getFieldValue("device_status"), _mlxlinkMaps->_pcieDevStatus)));
        }
        else
        {
            fields.push_back(
              AmberField("profile_fec_in_use", _mlxlinkMaps->_proFileFecInUse[getFieldValue("profile_fec_in_use")]));
        }
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get Phy Operation status: %s", exc.what());
    }

    return fields;
}

string MlxlinkAmBerCollector::getBerAndErrorTitle(u_int32_t portType)
{
    string title = "";
    if (portType)
    {
        title = NA_FIELD_VALUE;
    }
    return title;
}

void MlxlinkAmBerCollector::getPpcntBer(u_int32_t portType, vector<AmberField>& fields)
{
    resetLocalParser(ACCESS_REG_PPCNT);
    updateField("local_port", _localPort);
    if (portType != NETWORK_PORT_TYPE && !_isHca)
    {
        updateField("port_type", portType);
    }
    updateField("grp", PPCNT_STATISTICAL_GROUP);
    updateField("lp_gl", (u_int32_t)(_localPort == 255));
    sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);

    string preTitle = getBerAndErrorTitle(portType);
    string berStr = to_string(getFieldValue("raw_ber_coef")) + "E-" + to_string(getFieldValue("raw_ber_magnitude"));
    string confLevelStr = preTitle + "Conf_Level_Raw_BER";
    if (portType == NETWORK_PORT_TYPE_MAIN_USR || portType == NETWORK_PORT_TYPE_TILE_USR)
    {
        confLevelStr = "Conf_Level_" + preTitle + "Raw_BER";
    }

    fields.push_back(AmberField(confLevelStr, getClRawBer()));
    fields.push_back(AmberField(preTitle + "Raw_BER", berStr));

    berStr =
      to_string(getFieldValue("effective_ber_coef")) + "E-" + to_string(getFieldValue("effective_ber_magnitude"));
    fields.push_back(AmberField(preTitle + "Effective_BER", berStr));

    if (_isPortETH && (portType == NETWORK_PORT_TYPE_NEAR || portType == NETWORK_PORT_TYPE_FAR))
    {
        string effErrorsStr = to_string(
          add32BitTo64(getFieldValue("phy_effective_errors_high"), getFieldValue("phy_effective_errors_low")));

        fields.push_back(AmberField(preTitle + "Effective_Errors", effErrorsStr));
    }

    if (portType != NETWORK_PORT_TYPE || (portType == NETWORK_PORT_TYPE && _isPortIB))
    {
        berStr = getLocalFieldStr("symbol_ber_coef") + "E-" + getLocalFieldStr("symbol_ber_magnitude");
        fields.push_back(AmberField(preTitle + "Symbol_BER", berStr));

        if (portType != NETWORK_PORT_TYPE)
        {
            u_int64_t symErrors =
              add32BitTo64(getFieldValue("phy_symbol_errors_high", 0, 0, false, true), getFieldValue("phy_symbol_errors_low", 0, 0, false, true));
            fields.push_back(AmberField(preTitle + "Symbol_Errors", to_string(symErrors)));
        }
    }
}

vector<AmberField> MlxlinkAmBerCollector::getLinkStatus()
{
    vector<AmberField> fields;
    try
    {
        if (!_isPortPCIE)
        {
            // Getting link status fields for IB and ETH ports
            resetLocalParser(ACCESS_REG_PDDR);
            updateField("local_port", _localPort);
            updateField("page_select", PDDR_OPERATIONAL_INFO_PAGE);
            sendRegister(ACCESS_REG_PDDR, MACCESS_REG_METHOD_GET);

            fields.push_back(AmberField("Phy_Manager_State", _mlxlinkMaps->_pmFsmState[getFieldValue("phy_mngr_fsm_"
                                                                                                     "state")]));
            fields.push_back(AmberField("Protocol", (_isPortNVLINK) ? _mlxlinkMaps->_networkProtocols[NVLINK] :
                                                                      _mlxlinkMaps->_networkProtocols[_protoActive]));

            resetLocalParser(ACCESS_REG_PTYS);
            updateField("local_port", _localPort);
            updateField("proto_mask",
                        (_isNvlinkModeB || _isNvlinkModeA) ? (u_int32_t)PTYS_PROTO_MASK_NVLINK : _protoActive);
            sendRegister(ACCESS_REG_PTYS, MACCESS_REG_METHOD_GET);

            float dataRate = ((float)getFieldValue("data_rate_oper")) * 0.1;
            char dataRateStr[64];
            sprintf(dataRateStr, "%.2f", dataRate);
            u_int32_t ethLinkActive = getFieldValue("ext_eth_proto_oper");
            fields.push_back(AmberField("Speed_[Gb/s]", string(dataRateStr)));
            fields.push_back(AmberField("Ethernet_Protocol_Active",
                                        ethLinkActive ? _mlxlinkMaps->_EthExtSpeed2Str[ethLinkActive] : NA_FIELD_VALUE,
                                        _isPortETH));

            resetLocalParser(ACCESS_REG_PPCNT);
            updateField("local_port", _localPort);
            updateField("grp", PPCNT_PHY_GROUP);
            updateField("lp_gl", (u_int32_t)(_localPort == 255));
            sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);
            fields.push_back(AmberField("Link_Down", to_string(getFieldValue("link_down_events"))));
            fields.push_back(
              AmberField("successful_recovery_events", to_string(getFieldValue("successful_recovery_events"))));

            resetLocalParser(ACCESS_REG_PPCNT);
            updateField("local_port", _localPort);
            updateField("grp", PPCNT_STATISTICAL_GROUP);
            updateField("lp_gl", (u_int32_t)(_localPort == 255));
            sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);
            string val = "";
            for (u_int32_t lane = 0; lane < MAX_NETWORK_LANES; lane++)
            {
                val = NA_FIELD_VALUE;
                if (lane < _numOfLanes)
                {
                    val = getFieldStr("raw_ber_coef_lane" + to_string(lane)) + "E-" +
                          getFieldStr("raw_ber_magnitude_lane" + to_string(lane));
                }
                fields.push_back(AmberField("Raw_BER_lane" + to_string(lane), val));
            }

            if (_isPortETH)
            {
                resetLocalParser(ACCESS_REG_PPCNT);
                updateField("local_port", _localPort);
                updateField("port_type", NETWORK_PORT_TYPE_NEAR);
                updateField("grp", PPCNT_PHY_GROUP);
                updateField("lp_gl", (u_int32_t)(_localPort == 255));
                sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);

                fields.push_back(AmberField("Link_Down_GB_host", to_string(getFieldValue("link_down_events"))));

                resetLocalParser(ACCESS_REG_PPCNT);
                updateField("local_port", _localPort);
                updateField("port_type", NETWORK_PORT_TYPE_FAR);
                updateField("grp", PPCNT_PHY_GROUP);
                updateField("lp_gl", (u_int32_t)(_localPort == 255));
                sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);

                fields.push_back(AmberField("Link_Down_GB_line", to_string(getFieldValue("link_down_events"))));
            }

            resetLocalParser(ACCESS_REG_PDDR);
            updateField("local_port", _localPort);
            updateField("page_select", PDDR_OPERATIONAL_INFO_PAGE);
            sendRegister(ACCESS_REG_PDDR, MACCESS_REG_METHOD_GET);

            string linkSpeedField = (_isNvlinkModeB || _isNvlinkModeA) ? "link_nvlink_active" : "link_speed_active";
            string linkSpeedActive = SupportedSpeeds2Str((_isNvlinkModeB || _isNvlinkModeA) ? NVLINK : IB,
                                                         getFieldValue(linkSpeedField), true, _isModeAsActive);
            fields.push_back(
              AmberField("Link_Speed_Active", linkSpeedActive.empty() ? NA_FIELD_VALUE : linkSpeedActive, _isPortIB || _isPortNVLINK));
            string widthActive = NA_FIELD_VALUE;
            if (_isNvlinkModeB || _isNvlinkModeA)
            {
                widthActive = linkSpeedActive.empty()                                  ? NA_FIELD_VALUE :
                            checkNvl6ModeBSpeed(linkSpeedActive) || _isModeAsActive ? "2x" :
                                                                                        "1x";
            }
            else
            {
                widthActive = linkWidthMaskToStr(getFieldValue("link_width_active"));
            }
            fields.push_back(AmberField("Link_Width_Active", widthActive, _isPortIB));
            fields.push_back(AmberField("Active_FEC", _mlxlinkMaps->_fecModeActive[getFieldValue("fec_mode_active")]));
            u_int32_t linkHealth = getFieldValue("link_health");
            string linkHealthStr = getStrByValue(linkHealth, _mlxlinkMaps->_linkHealth);
            fields.push_back(AmberField("link_health", linkHealthStr, _isPortIB));

            string attentionTriggerStr = NA_FIELD_VALUE;
            string attentionTriggerMetricStr = NA_FIELD_VALUE;
            string linkHealthConfigChangedStr = NA_FIELD_VALUE;
            if (linkHealth == LINK_HEALTH_ATTENTION)
            {
                try
                {
                    attentionTriggerStr =
                      getStrByValue(getFieldValue("attention_trigger"), _mlxlinkMaps->_attentionTrigger);

                    u_int32_t attentionTriggerMetric = getFieldValue("attention_trigger_metric");
                    attentionTriggerMetricStr = (attentionTriggerMetric == 0) ?
                                                  "N/A - no trigger active/supported or not enabled" :
                                                  ("metric" + to_string(attentionTriggerMetric));

                    linkHealthConfigChangedStr = getStrByValue(getFieldValue("link_health_config_changed"),
                                                               _mlxlinkMaps->_linkHealthConfigChanged);
                }
                catch (const std::exception& exc)
                {
                }
            }
            fields.push_back(AmberField("attention_trigger", attentionTriggerStr, _isPortIB));
            fields.push_back(AmberField("attention_trigger_metric", attentionTriggerMetricStr, _isPortIB));
            fields.push_back(AmberField("link_health_config_changed", linkHealthConfigChangedStr, _isPortIB));

            string roundTripLatency = NA_FIELD_VALUE;
            try
            {
                resetLocalParser(ACCESS_REG_PRTL);
                updateField("local_port", _localPort);
                sendRegister(ACCESS_REG_PRTL, MACCESS_REG_METHOD_GET);
                roundTripLatency = getLocalFieldStr("round_trip_latency");
            }
            catch (MlxRegException& exc)
            {
            }
            fields.push_back(AmberField("round_trip_latency", roundTripLatency, _isPortIB));

            if (_isPortIB)
            {
                string maxConsecCwBadCntFec0 = NA_FIELD_VALUE;
                string maxConsecCwBadCntFec1 = NA_FIELD_VALUE;
                string maxConsecCwBadCntFec2 = NA_FIELD_VALUE;
                string maxConsecCwBadCntFec3 = NA_FIELD_VALUE;
                string maxPlrRetryCntLatch = NA_FIELD_VALUE;
                try
                {
                    resetLocalParser(ACCESS_REG_PCCT);
                    updateField("local_port", _localPort);
                    updateField("page_select", PCCT_PLU_GENERAL_TRACER_PAGE);
                    sendRegister(ACCESS_REG_PCCT, MACCESS_REG_METHOD_GET);

                    maxConsecCwBadCntFec0 = getLocalFieldStr("max_consec_cw_bad_cnt_fec0");
                    maxConsecCwBadCntFec1 = getLocalFieldStr("max_consec_cw_bad_cnt_fec1");
                    maxConsecCwBadCntFec2 = getLocalFieldStr("max_consec_cw_bad_cnt_fec2");
                    maxConsecCwBadCntFec3 = getLocalFieldStr("max_consec_cw_bad_cnt_fec3");

                    resetLocalParser(ACCESS_REG_PCCT);
                    updateField("local_port", _localPort);
                    updateField("page_select", PCCT_PLU_LATCHED_COUNTERS_PAGE);
                    sendRegister(ACCESS_REG_PCCT, MACCESS_REG_METHOD_GET);

                    maxPlrRetryCntLatch = getLocalFieldStr("max_plr_retry_cnt_latch");
                }
                catch (MlxRegException& exc)
                {
                }
                fields.push_back(AmberField("max_consec_cw_bad_cnt_fec0", maxConsecCwBadCntFec0));
                fields.push_back(AmberField("max_consec_cw_bad_cnt_fec1", maxConsecCwBadCntFec1));
                fields.push_back(AmberField("max_consec_cw_bad_cnt_fec2", maxConsecCwBadCntFec2));
                fields.push_back(AmberField("max_consec_cw_bad_cnt_fec3", maxConsecCwBadCntFec3));
                fields.push_back(AmberField("max_plr_retry_cnt_latch", maxPlrRetryCntLatch));
            }
        }
        else
        {
            // Getting link info for PCIE
            resetLocalParser(ACCESS_REG_MPEIN);
            updateField("depth", _depth);
            updateField("pcie_index", _pcieIndex);
            updateField("node", _node);
            sendRegister(ACCESS_REG_MPEIN, MACCESS_REG_METHOD_GET);
            fields.push_back(AmberField("pci_link_speed_active", pcieSpeedStr(getFieldValue("link_speed_active"))));
            fields.push_back(AmberField("pci_link_width_active", to_string(getFieldValue("link_width_active")) + "x"));
        }

        if (_isPortETH)
        {
            resetLocalParser(ACCESS_REG_PPCNT);
            updateField("local_port", _localPort);
            if (!_isHca)
            {
                updateField("port_type", NETWORK_PORT_TYPE_TILE_USR);
            }
            updateField("grp", PPCNT_PHY_GROUP);
            updateField("lp_gl", (u_int32_t)(_localPort == 255));
            sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);
            if (!_isMCMSysValid)
            {
                AmberField::_dataValid = false;
            }
            fields.push_back(AmberField("USR-T_Link_Down", to_string(getFieldValue("link_down_events"))));

            resetLocalParser(ACCESS_REG_PPCNT);
            updateField("local_port", _localPort);
            if (!_isHca)
            {
                updateField("port_type", NETWORK_PORT_TYPE_MAIN_USR);
            }
            updateField("grp", PPCNT_PHY_GROUP);
            updateField("lp_gl", (u_int32_t)(_localPort == 255));
            sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);
            if (!_isMCMSysValid)
            {
                AmberField::_dataValid = false;
            }
            fields.push_back(AmberField("USR-M_Link_Down", to_string(getFieldValue("link_down_events"))));
        }

        if (!_isPortPCIE)
        {
            resetLocalParser(ACCESS_REG_PPCNT);
            updateField("local_port", _localPort);
            updateField("grp", PPCNT_STATISTICAL_GROUP);
            updateField("lp_gl", (u_int32_t)(_localPort == 255));
            sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);
            float lastClear = (float)add32BitTo64(getFieldValue("time_since_last_clear_high"),
                                                  getFieldValue("time_since_last_clear_low")) /
                              60000.0;
            char timeFrmt[64];
            sprintf(timeFrmt, "%.1f", lastClear);
            fields.push_back(AmberField("Time_since_last_clear_[Min]", string(timeFrmt)));

            getPpcntBer(NETWORK_PORT_TYPE, fields);

            u_int32_t numOfBins = 0;

            bool skipBinLimit = false;
            map<string, string> histRange;
            try
            {
                resetLocalParser(ACCESS_REG_PPHCR);
                updateField("local_port", _localPort);
                sendRegister(ACCESS_REG_PPHCR, MACCESS_REG_METHOD_GET);
                numOfBins = getFieldValue("num_of_bins");
                for (u_int32_t idx = 0; idx < NUM_OF_BINS; idx++)
                {
                    histRange["high_val_" + to_string(idx)] = getFieldStr("high_val_" + to_string(idx));
                    histRange["low_val_" + to_string(idx)] = getFieldStr("low_val_" + to_string(idx));
                }
            }
            catch (...)
            {
                skipBinLimit = true;
                for (u_int32_t idx = 0; idx < NUM_OF_BINS; idx++)
                {
                    histRange["high_val_" + to_string(idx)] = NA_FIELD_VALUE;
                    histRange["low_val_" + to_string(idx)] = NA_FIELD_VALUE;
                }
            }

            // Getting histogram info for ETH and IB only
            resetLocalParser(ACCESS_REG_PPCNT);
            updateField("local_port", _localPort);
            updateField("grp", PPCNT_HISTOGRAM_GROUP);
            updateField("lp_gl", (u_int32_t)(_localPort == 255));
            sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);
            vector<string> histPerLane;
            u_int64_t histBin = 0;
            string val = "";
            for (u_int32_t idx = 0; idx < NUM_OF_BINS; idx++)
            {
                val = NA_FIELD_VALUE;
                if (idx < numOfBins || (skipBinLimit || !numOfBins))
                {
                    histBin = add32BitTo64(getFieldValue("hist[" + to_string(idx) + "]_hi"),
                                           getFieldValue("hist[" + to_string(idx) + "]_lo"));
                    val = to_string(histBin);
                }
                histPerLane.push_back(val);
            }
            int firstZeroHist = -1;
            for (u_int32_t idx = NUM_OF_BINS - 1; idx > 0; idx--)
            {
                if (histPerLane[idx] != NA_FIELD_VALUE)
                {
                    if (histPerLane[idx] != "0")
                    {
                        firstZeroHist = idx + 1;
                        break;
                    }
                }
            }
            fields.push_back(AmberField("FC_Zero_Hist", firstZeroHist >= 0 ? to_string(firstZeroHist) : NA_FIELD_VALUE));
            fields.push_back(AmberField("Number_of_histogram_bins", to_string(numOfBins)));
            for (u_int32_t idx = 0; idx < NUM_OF_BINS; idx++)
            {
                fields.push_back(
                  AmberField("bin" + to_string(idx) + string("_high_value"), histRange["high_val_" + to_string(idx)]));
                fields.push_back(
                  AmberField("bin" + to_string(idx) + string("_low_value"), histRange["low_val_" + to_string(idx)]));
            }
            for (u_int32_t idx = 0; idx < NUM_OF_BINS; idx++)
            {
                fields.push_back(AmberField("hist" + to_string(idx), histPerLane[idx]));
            }
            // Getting raw errors per lane for ETH and IB only
            resetLocalParser(ACCESS_REG_PPCNT);
            updateField("local_port", _localPort);
            updateField("grp", PPCNT_STATISTICAL_GROUP);
            updateField("lp_gl", (u_int32_t)(_localPort == 255));
            sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);
            u_int64_t rawError = 0;
            for (u_int32_t lane = 0; lane < MAX_NETWORK_LANES; lane++)
            {
                val = NA_FIELD_VALUE;
                if (lane < _numOfLanes)
                {
                    rawError = add32BitTo64(getFieldValue("phy_raw_errors_lane" + to_string(lane) + "_high"),
                                            getFieldValue("phy_raw_errors_lane" + to_string(lane) + "_low"));
                    val = to_string(rawError);
                }
                fields.push_back(AmberField("Raw_Errors_lane" + to_string(lane), val));
            }
            resetLocalParser(ACCESS_REG_PPCNT);
            updateField("local_port", _localPort);
            updateField("grp", PPCNT_STATISTICAL_GROUP);
            updateField("lp_gl", (u_int32_t)(_localPort == 255));
            sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);

            string effErrorsStr = to_string(
              add32BitTo64(getFieldValue("phy_effective_errors_high"), getFieldValue("phy_effective_errors_low")));
            fields.push_back(AmberField("Effective_Errors", effErrorsStr));
            u_int64_t symErrors =
              add32BitTo64(getFieldValue("phy_symbol_errors_high", 0, 0, false, true), getFieldValue("phy_symbol_errors_low", 0, 0, false, true));
            fields.push_back(AmberField("Symbol_Errors", to_string(symErrors)));
            u_int64_t receivedBits =
              add32BitTo64(getFieldValue("phy_received_bits_high", 0, 0, false, true), getFieldValue("phy_received_bits_low", 0, 0, false, true));
            fields.push_back(AmberField("Phy_Received_Bits", to_string(receivedBits)));
        }
        else
        {
            // Getting link errors info for PCIE
            resetLocalParser(ACCESS_REG_MPCNT);
            updateField("depth", _depth);
            updateField("pcie_index", _pcieIndex);
            updateField("node", _node);
            updateField("grp", MPCNT_PERFORMANCE_GROUP);
            sendRegister(ACCESS_REG_MPCNT, MACCESS_REG_METHOD_GET);
            string berStr = to_string(getFieldValue("effective_ber_coef")) + "E-" +
                            to_string(getFieldValue("effective_ber_magnitude"));
            fields.push_back(AmberField("effective_ber_pci", berStr));
            fields.push_back(AmberField("Rx_error_pci", to_string(getFieldValue("rx_errors"))));
            fields.push_back(AmberField("Tx_error_pci", to_string(getFieldValue("tx_errors"))));

            resetParser(ACCESS_REG_MPEIN);
            updateField("pcie_index", _pcieIndex);
            updateField("depth", _depth);
            updateField("node", _node);
            sendRegister(ACCESS_REG_MPEIN, MACCESS_REG_METHOD_GET);
            int flitActive = getFieldValue("flit_active");

            string fecCorrectableErrorCounter = NA_FIELD_VALUE;
            string fecUncorrectableErrorCounter = NA_FIELD_VALUE;
            string fberStr = NA_FIELD_VALUE;

            if (getFieldValue("link_width_active") & GEN6) // relevant only in case the current active speed is PCI
                                                           // gen-6.
            {
                for (size_t lane = 0; lane < _maxLanes; lane++)
                {
                    resetLocalParser(ACCESS_REG_MPCNT);
                    updateField("depth", _depth);
                    updateField("lane", lane);
                    updateField("pcie_index", _pcieIndex);
                    updateField("node", _node);
                    updateField("grp", MPCNT_PERFORMANCE_GROUP);
                    sendRegister(ACCESS_REG_MPCNT, MACCESS_REG_METHOD_GET);
                    fields.push_back(AmberField("error_counter_lane" + to_string(lane),
                                                to_string(getFieldValue("error_counter_lane" + to_string(lane)))));
                }

                if (flitActive)
                {
                    fecCorrectableErrorCounter = to_string(getFieldValue("fec_correctable_error_counter"));
                    fecUncorrectableErrorCounter = to_string(getFieldValue("fec_uncorrectable_error_counter"));
                    fberStr = to_string(getFieldValue("fber_coef")) + "E-" + to_string(getFieldValue("fber_magnitude"));
                }
            }

            fields.push_back(AmberField("fec_correctable_error_counter", fecCorrectableErrorCounter));
            fields.push_back(AmberField("fec_uncorrectable_error_counter", fecUncorrectableErrorCounter));
            fields.push_back(AmberField("FBER", fberStr));
        }

        if ((_productTechnology == PRODUCT_5NM || _productTechnology == SERDES_GEN_8) && _isPortIB && !_isHca)
        {
            resetLocalParser(ACCESS_REG_PAOS);
            updateField("local_port", _localPort);
            updateField("swid", SWID);
            sendRegister(ACCESS_REG_PAOS, MACCESS_REG_METHOD_GET);
            fields.push_back(AmberField("logical_state_status", to_string(getFieldValue("logical_state_status"))));
            fields.push_back(AmberField("physical_state_status", to_string(getFieldValue("physical_state_status"))));

            resetLocalParser(ACCESS_REG_PPSLS);
            updateField("local_port", _localPort);
            sendRegister(ACCESS_REG_PPSLS, MACCESS_REG_METHOD_GET);
            fields.push_back(AmberField("l1_neg_status", to_string(getFieldValue("l1_neg_status"))));
            fields.push_back(AmberField("l1_fw_mode_neg_status", to_string(getFieldValue("fw_mode_neg_status"))));
            fields.push_back(AmberField("l1_fw_mode_act", to_string(getFieldValue("fw_mode_act"))));

            string primarySecondaryStr = NA_FIELD_VALUE;
            try
            {
                resetLocalParser(ACCESS_REG_PPAOS);
                updateField("local_port", _localPort);
                sendRegister(ACCESS_REG_PPAOS, MACCESS_REG_METHOD_GET);
                primarySecondaryStr = getStrByValue(getFieldValue("primary_secondary_oper"), _mlxlinkMaps->_priOrSec);
            }
            catch (const std::exception& e)
            {
                // do nothing
            }

            fields.push_back(AmberField("primary_secondary", primarySecondaryStr));
        }
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get Link Status information: %s", exc.what());
    }

    return fields;
}

void MlxlinkAmBerCollector::fillParamsToFields(const string& title,
                                               const vector<string>& values,
                                               vector<AmberField>& fields)
{
    string val = "";
    string fieldName = "";
    for (u_int32_t idx = 0; idx < values.size(); idx++)
    {
        val = NA_FIELD_VALUE;
        if (((_numOfLanes - 1) < values.size()) && (idx < _numOfLanes))
        {
            val = values[idx];
        }
        fieldName = "Lane" + to_string(idx) + "_" + title;
        fields.push_back(AmberField(fieldName, val));
    }
}

vector<AmberField> MlxlinkAmBerCollector::getSerdesHDR()
{
    vector<AmberField> fields;

    try
    {
        if (!_isPortPCIE)
        {
            vector<vector<string>> slrgParams(SLRG_PARAMS_LAST, vector<string>(_maxLanes, ""));
            vector<vector<string>> sltpParams(SLTP_HDR_LAST, vector<string>(_maxLanes, ""));
            vector<string> sltpStatus;
            u_int32_t lane = 0;
            // Getting 16nm SLRG information for all lanes
            for (; lane < _maxLanes; lane++)
            {
                resetLocalParser(ACCESS_REG_SLRG);
                updateField("local_port", _localPort);
                updateField("lane", lane);
                sendRegister(ACCESS_REG_SLRG, MACCESS_REG_METHOD_GET);

                slrgParams[SLRG_PARAMS_INITIAL_FOM][lane] = getFieldStr("grade");
                slrgParams[SLRG_PARAMS_UPPER_EYE][lane] = getFieldStr("up_eye_grade");
                slrgParams[SLRG_PARAMS_MID_EYE][lane] = getFieldStr("mid_eye_grade");
                slrgParams[SLRG_PARAMS_LOWER_EYE][lane] = getFieldStr("dn_eye_grade");
            }

            fillParamsToFields("Grade", slrgParams[SLRG_PARAMS_INITIAL_FOM], fields);
            fillParamsToFields("up_eye_grade", slrgParams[SLRG_PARAMS_UPPER_EYE], fields);
            fillParamsToFields("mid_eye_grade", slrgParams[SLRG_PARAMS_MID_EYE], fields);
            fillParamsToFields("low_eye_grade", slrgParams[SLRG_PARAMS_LOWER_EYE], fields);

            // Getting 16nm SLTP information for all lanes
            for (u_int32_t lane = 0; lane < _maxLanes; lane++)
            {
                resetLocalParser(ACCESS_REG_SLTP);
                updateField("local_port", _localPort);
                updateField("lane", lane);
                sendRegister(ACCESS_REG_SLTP, MACCESS_REG_METHOD_GET);

                sltpParams[SLTP_HDR_PRE_2_TAP][lane] = getFieldStr("pre_2_tap");
                sltpParams[SLTP_HDR_PRE_TAP][lane] = getFieldStr("pre_tap");
                sltpParams[SLTP_HDR_MAIN_TAP][lane] = getFieldStr("main_tap");
                sltpParams[SLTP_HDR_POST_TAP][lane] = getFieldStr("post_tap");
                sltpParams[SLTP_HDR_OB_M2LP][lane] = getFieldStr("ob_m2lp");
                sltpParams[SLTP_HDR_OB_AMP][lane] = getFieldStr("ob_amp");
                sltpParams[SLTP_HDR_OB_ALEV_OUT][lane] = getFieldStr("ob_alev_out");
                sltpStatus.push_back(getFieldValue("status") ? "Valid" : "Invalid");
            }

            fillParamsToFields("tx_status", sltpStatus, fields);
            fillParamsToFields("pre_2_tap", sltpParams[SLTP_HDR_PRE_2_TAP], fields);
            fillParamsToFields("pre_tap", sltpParams[SLTP_HDR_PRE_TAP], fields);
            fillParamsToFields("main_tap", sltpParams[SLTP_HDR_MAIN_TAP], fields);
            fillParamsToFields("post_tap", sltpParams[SLTP_HDR_POST_TAP], fields);
            fillParamsToFields("ob_m2lp", sltpParams[SLTP_HDR_OB_M2LP], fields);
            fillParamsToFields("ob_amp", sltpParams[SLTP_HDR_OB_AMP], fields);
            fillParamsToFields("ob_alev_out", sltpParams[SLTP_HDR_OB_ALEV_OUT], fields);
        }
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get SerDes[16nm] information: %s", exc.what());
    }

    return fields;
}

vector<AmberField> MlxlinkAmBerCollector::getSerdesNDR()
{
    vector<AmberField> fields;

    try
    {
        fields.push_back(AmberField("UPHY_version", NA_FIELD_VALUE));
        fields.push_back(AmberField("BKV_version", NA_FIELD_VALUE));

        vector<vector<string>> sltpParams(SLTP_NDR_LAST + 1, vector<string>(_maxLanes, ""));

        if (!_isPortPCIE)
        {
            // Getting 7nm SLTP information for all lanes
            for (u_int32_t lane = 0; lane < _numOfLanes; lane++)
            {
                resetLocalParser(ACCESS_REG_SLTP);
                updateField("local_port", _localPort);
                updateField("lane", lane);
                updateField("pnat", _pnat);
                sendRegister(ACCESS_REG_SLTP, MACCESS_REG_METHOD_GET);

                sltpParams[SLTP_NDR_FIR_PRE3][lane] = getFieldStr("fir_pre3");
                sltpParams[SLTP_NDR_FIR_PRE2][lane] = getFieldStr("fir_pre2");
                sltpParams[SLTP_NDR_FIR_PRE1][lane] = getFieldStr("fir_pre1");
                sltpParams[SLTP_NDR_FIR_MAIN][lane] = getFieldStr("fir_main");
                sltpParams[SLTP_NDR_FIR_POST1][lane] = getFieldStr("fir_post1");
            }
            fillParamsToFields("pre_3_tap", sltpParams[SLTP_NDR_FIR_PRE3], fields);
            fillParamsToFields("pre_2_tap", sltpParams[SLTP_NDR_FIR_PRE2], fields);
            fillParamsToFields("pre_1_tap", sltpParams[SLTP_NDR_FIR_PRE1], fields);
            fillParamsToFields("main_tap", sltpParams[SLTP_NDR_FIR_MAIN], fields);
            fillParamsToFields("post_1_tap", sltpParams[SLTP_NDR_FIR_POST1], fields);
        }
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get SerDes[7nm] information: %s", exc.what());
    }

    return fields;
}

void MlxlinkAmBerCollector::get5nmGen7SlsirFields(vector<AmberField>& fields)
{
    resetLocalParser(ACCESS_REG_SLSIR);
    updateField("local_port", _localPort);
    updateField("lane", 0);
    updateField("pnat", _pnat);
    sendRegister(ACCESS_REG_SLSIR, MACCESS_REG_METHOD_GET);

    fields.push_back(AmberField("UPHY_major_version", getLocalFieldStr("uphy_ver_major")));
    fields.push_back(AmberField("UPHY_minor_version", getLocalFieldStr("uphy_ver_minor")));
    fields.push_back(AmberField("BKV_cln_major_version", getLocalFieldStr("bkv_major_cln")));
    fields.push_back(AmberField("BKV_cln_minor_version", getLocalFieldStr("bkv_minor_cln")));
    fields.push_back(AmberField("BKV_dln_major_version", getLocalFieldStr("bkv_major_dln")));
    fields.push_back(AmberField("BKV_dln_minor_version", getLocalFieldStr("bkv_minor_dln")));
}

void MlxlinkAmBerCollector::get5nmGen7SltpFields(vector<AmberField>& fields)
{
    vector<vector<string>> sltpParams(12, vector<string>(_maxLanes, ""));
    for (u_int32_t lane = 0; lane < _numOfLanes; lane++)
    {
        resetLocalParser(ACCESS_REG_SLTP);
        updateField("local_port", _localPort);
        updateField("lane", lane);
        updateField("pnat", _pnat);
        sendRegister(ACCESS_REG_SLTP, MACCESS_REG_METHOD_GET);

        sltpParams[0][lane] = getLocalFieldStr("tap0");
        sltpParams[1][lane] = getLocalFieldStr("tap1");
        sltpParams[2][lane] = getLocalFieldStr("tap2");
        sltpParams[3][lane] = getLocalFieldStr("tap3");
        sltpParams[4][lane] = getLocalFieldStr("tap4");
        sltpParams[5][lane] = getLocalFieldStr("tap5");
        sltpParams[6][lane] = getLocalFieldStr("tap6");
        sltpParams[7][lane] = getLocalFieldStr("tap7");
        sltpParams[8][lane] = getLocalFieldStr("tap8");
        sltpParams[9][lane] = getLocalFieldStr("tap9");
        sltpParams[10][lane] = getLocalFieldStr("tap10");
        sltpParams[11][lane] = getLocalFieldStr("tap11");
    }

    fillParamsToFields("tap0", sltpParams[0], fields);
    fillParamsToFields("tap1", sltpParams[1], fields);
    fillParamsToFields("tap2", sltpParams[2], fields);
    fillParamsToFields("tap3", sltpParams[3], fields);
    fillParamsToFields("tap4", sltpParams[4], fields);
    fillParamsToFields("tap5", sltpParams[5], fields);
    fillParamsToFields("tap6", sltpParams[6], fields);
    fillParamsToFields("tap7", sltpParams[7], fields);
    fillParamsToFields("tap8", sltpParams[8], fields);
    fillParamsToFields("tap9", sltpParams[9], fields);
    fillParamsToFields("tap10", sltpParams[10], fields);
    fillParamsToFields("tap11", sltpParams[11], fields);
}

vector<AmberField> MlxlinkAmBerCollector::getSerdes5nmGen7()
{
    vector<AmberField> fields;

    try
    {
        if (!_isPortPCIE && _productTechnology == PRODUCT_5NM )
        {
            get5nmGen7SlsirFields(fields);
            get5nmGen7SltpFields(fields);
        }
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get SerDes[5nm Gen7] information: %s", exc.what());
    }

    return fields;
}

void MlxlinkAmBerCollector::getSlsirGen8Fields(vector<AmberField>& fields)
{
    // Query SLSIR for lane 0 to get common version info and error flags
    resetLocalParser(ACCESS_REG_SLSIR);
    updateField("local_port", _localPort);
    updateField("lane", 0);
    updateField("pnat", _pnat);
    sendRegister(ACCESS_REG_SLSIR, MACCESS_REG_METHOD_GET);

    // Common fields from lane 0
    fields.push_back(AmberField("serdes_gen8_UPHY_major_version", getFieldStr("uphy_ver_major")));
    fields.push_back(AmberField("serdes_gen8_UPHY_minor_version", getFieldStr("uphy_ver_minor")));
    fields.push_back(AmberField("serdes_gen8_BKV_cln_major_version", getFieldStr("bkv_major_cln")));
    fields.push_back(AmberField("serdes_gen8_BKV_cln_minor_version", getFieldStr("bkv_minor_cln")));
    fields.push_back(AmberField("serdes_gen8_BKV_dln_major_version", getFieldStr("bkv_major_dln")));
    fields.push_back(AmberField("serdes_gen8_BKV_dln_minor_version", getFieldStr("bkv_minor_dln")));
}

void MlxlinkAmBerCollector::getSltpGen8Fields(vector<AmberField>& fields)
{
    // Per-lane SLTP tap fields for lanes 0-1
    for (u_int32_t lane = 0; lane < 2; lane++)
    {
        resetLocalParser(ACCESS_REG_SLTP);
        updateField("local_port", _localPort);
        updateField("lane", lane);
        updateField("pnat", _pnat);
        sendRegister(ACCESS_REG_SLTP, MACCESS_REG_METHOD_GET);

        string lanePrefix = "serdes_gen8_Lane" + to_string(lane) + "_";
        fields.push_back(AmberField(lanePrefix + "tap0", getFieldStr("tap0")));
        fields.push_back(AmberField(lanePrefix + "tap1", getFieldStr("tap1")));
        fields.push_back(AmberField(lanePrefix + "tap2", getFieldStr("tap2")));
        fields.push_back(AmberField(lanePrefix + "tap3", getFieldStr("tap3")));
        fields.push_back(AmberField(lanePrefix + "tap4", getFieldStr("tap4")));
        fields.push_back(AmberField(lanePrefix + "tap5", getFieldStr("tap5")));
        fields.push_back(AmberField(lanePrefix + "tap6", getFieldStr("tap6")));
        fields.push_back(AmberField(lanePrefix + "tap7", getFieldStr("tap7")));
        fields.push_back(AmberField(lanePrefix + "tap8", getFieldStr("tap8")));
        fields.push_back(AmberField(lanePrefix + "tap9", getFieldStr("tap9")));
        fields.push_back(AmberField(lanePrefix + "tap10", getFieldStr("tap10")));
        fields.push_back(AmberField(lanePrefix + "tap11", getFieldStr("tap11")));
    }
}

void MlxlinkAmBerCollector::pushSltrClFields(vector<AmberField>& fields,
                                             u_int32_t lane,
                                             const char* const fieldNames[],
                                             u_int32_t numFields)
{
    string lanePrefix = "Lane" + to_string(lane) + "_";
    for (u_int32_t i = 0; i < numFields; i++)
    {
        const char* fieldName = fieldNames[i];
        fields.push_back(AmberField(lanePrefix + fieldName, getLocalFieldStr(fieldName)));
    }
}

void MlxlinkAmBerCollector::handleSltrClP1Group(vector<AmberField>& fields, u_int32_t lane)
{
    const char* fieldNames[] = {
      "p1csrg1_2",  "p1csrg1_1",  "p1csrg1_0",  "p1csrg0_31", "p1csrg0_30", "p1csrg0_29", "p1csrg0_28",
      "p1csrg0_27", "p1csrg0_26", "p1csrg0_25", "p1csrg0_24", "p1csrg0_23", "p1csrg0_22", "p1csrg0_21",
    };
    const u_int32_t numFields = sizeof(fieldNames) / sizeof(fieldNames[0]);
    pushSltrClFields(fields, lane, fieldNames, numFields);
}

void MlxlinkAmBerCollector::handleSltrClP0Group(vector<AmberField>& fields, u_int32_t lane)
{
    const char* fieldNames[] = {
      "p0csrg1_2",  "p0csrg1_1",  "p0csrg1_0",  "p0csrg0_31", "p0csrg0_30", "p0csrg0_29", "p0csrg0_28",
      "p0csrg0_27", "p0csrg0_26", "p0csrg0_25", "p0csrg0_24", "p0csrg0_23", "p0csrg0_22", "p0csrg0_21",
    };
    const u_int32_t numFields = sizeof(fieldNames) / sizeof(fieldNames[0]);
    pushSltrClFields(fields, lane, fieldNames, numFields);
}

void MlxlinkAmBerCollector::handleSltrClLcsrgGroup(vector<AmberField>& fields, u_int32_t lane)
{
    const char* fieldNames[] = {
      "lcsrg4_9",  "lcsrg4_8",   "lcsrg3_13", "lcsrg3_12", "lcsrg3_11", "lcsrg3_8",  "lcsrg2_5",  "lcsrg2_0",
      "lcsrg1_26", "lcsrg1_25",  "lcsrg1_24", "lcsrg1_23", "lcsrg1_22", "lcsrg1_18", "lcsrg1_16", "lcsrg1_15",
      "lcsrg1_14", "lcsrg1_13",  "lcsrg1_12", "lcsrg1_11", "lcsrg1_10", "lcsrg0_29", "lcsrg0_22", "lcsrg0_3",
      "lcsrg7_27", "lcsrg7_26",  "lcsrg7_21", "lcsrg7_20", "lcsrg7_19", "lcsrg7_18", "lcsrg7_17", "lcsrg7_16",
      "lcsrg7_15", "lcsrg7_14",  "lcsrg6_27", "lcsrg6_26", "lcsrg6_25", "lcsrg6_24", "lcsrg6_23", "lcsrg6_22",
      "lcsrg6_21", "lcsrg6_20",  "lcsrg6_19", "lcsrg6_18", "lcsrg6_7",  "lcsrg6_6",  "lcsrg6_5",  "lcsrg6_4",
      "lcsrg5_29", "lcsrg5_13",  "lcsrg5_1",  "lcsrg4_15", "lcsrg4_14", "lcsrg4_13", "lcsrg4_12", "lcsrg4_11",
      "lcsrg11_1", "lcsrg10_30", "lcsrg8_8",  "lcsrg8_7",  "lcsrg8_6",  "lcsrg8_5",  "lcsrg8_4",  "lcsrg8_3",
      "lcsrg8_2",  "lcsrg8_1",   "lcsrg8_0",  "lcsrg7_31", "lcsrg7_30", "lcsrg7_29", "lcsrg7_28",
    };
    const u_int32_t numFields = sizeof(fieldNames) / sizeof(fieldNames[0]);
    pushSltrClFields(fields, lane, fieldNames, numFields);
}

void MlxlinkAmBerCollector::getSltrGen8Fields(vector<AmberField>& fields, u_int32_t measType)
{
    // Query SLTR for each lane with the specified test type
    for (u_int32_t lane = 0; lane < 2; lane++)
    {
        resetLocalParser(ACCESS_REG_SLTR);
        updateField("local_port", _localPort);
        updateField("lane", lane);
        updateField("pnat", _pnat);
        updateField("meas_type", measType);
        sendRegister(ACCESS_REG_SLTR, MACCESS_REG_METHOD_GET);

        if (measType == SLTR_MEAS_TYPE_PERIODIC_NON_DESTRUCTIVE)
        {
            // Periodic non-destructive fields
            handleSltrFGroup(fields, lane);
            handleSltrAfmGroup(fields, lane);

            handleSltrBsGroup(fields, lane);
            handleSltrBcGroup(fields, lane);
            handleSltrCGroup(fields, lane);
            handleSltrDGroup(fields, lane);
            handleSltrIGroup(fields, lane);
            handleSltrMGroup(fields, lane);
            handleSltrOGroup(fields, lane);
            handleSltrQaGroup(fields, lane);
            handleSltrPGroup(fields, lane);
            handleSltrQbcGroup(fields, lane);
            handleSltrQGroup(fields, lane);

            handleSltrTGroup(fields, lane);
            handleSltrVGroup(fields, lane);
            handleSltrAfGroup(fields, lane);
        }
        else if (measType == SLTR_MEAS_TYPE_PERIODIC_NON_DESTRUCTIVE_PART2)
        {
            // Periodic non-destructive part2 fields
            handleSltrZGroup(fields, lane);
            handleSltrXGroup(fields, lane);
            handleSltrUGroup(fields, lane);
            handleSltrHGroup(fields, lane);
            handleSltrSGroup(fields, lane);
            handleSltrGGroup(fields, lane);
            handleSltrJaGroup(fields, lane);
            handleSltrJbGroup(fields, lane);
            handleSltrJcGroup(fields, lane);
            handleSltrAaGroup(fields, lane);
            handleSltrAcGroup(fields, lane);
        }
        else if (measType == SLTR_MEAS_TYPE_NON_PERIODIC_NON_DESTRUCTIVE)
        {
            // Non-periodic non-destructive fields
            handleSltrEGroup(fields, lane);
            handleSltrWGroup(fields, lane);
            handleSltrAbGroup(fields, lane);
            handleSltrYGroup(fields, lane);
        }
        else if (measType == SLTR_MEAS_TYPE_CAUSE_LIST)
        {
            handleSltrClP1Group(fields, lane);
            handleSltrClP0Group(fields, lane);
            handleSltrClLcsrgGroup(fields, lane);
        }
    }
}

vector<AmberField> MlxlinkAmBerCollector::getSerdesGen8NVLink()
{
    vector<AmberField> fields;

    try
    {
        if (_isPortNVLINK && !_isPortPCIE)
        {
            // Get SLSIR fields - version info and error counters
            getSlsirGen8Fields(fields);

            // Get SLTP fields - tap values per lane
            getSltpGen8Fields(fields);

            // Get SLTR fields for periodic non-destructive measurement type
            getSltrGen8Fields(fields, SLTR_MEAS_TYPE_PERIODIC_NON_DESTRUCTIVE);
            getSltrGen8Fields(fields, SLTR_MEAS_TYPE_PERIODIC_NON_DESTRUCTIVE_PART2);
            // getSltrGen8Fields(fields, SLTR_MEAS_TYPE_PERIODIC_NON_DESTRUCTIVE_PART3);
            // getSltrGen8Fields(fields, SLTR_MEAS_TYPE_PERIODIC_NON_DESTRUCTIVE_PART4);
            getSltrGen8Fields(fields, SLTR_MEAS_TYPE_NON_PERIODIC_NON_DESTRUCTIVE);
            getSltrGen8Fields(fields, SLTR_MEAS_TYPE_CAUSE_LIST);
        }
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get SerDes Gen8 NVLink information: %s", exc.what());
    }

    return fields;
}

void MlxlinkAmBerCollector::initCableIdentifier(u_int32_t cableIdentifier)
{
    switch (cableIdentifier)
    {
        case IDENTIFIER_QSFP28:
        case IDENTIFIER_QSFP_PLUS:
            _isQsfpCable = true;
            break;
        case IDENTIFIER_SFP:
        case IDENTIFIER_QSA:
            _isSfpCable = true;
            break;
        case IDENTIFIER_SFP_DD:
        case IDENTIFIER_QSFP_DD:
        case IDENTIFIER_OSFP:
        case IDENTIFIER_C2C:
        case IDENTIFIER_DSFP:
        case IDENTIFIER_QSFP_CMIS:
        case IDENTIFIER_CPO:
        case IDENTIFIER_ELS:
            _isCmisCable = true;
            break;
    }
}

void MlxlinkAmBerCollector::getCmisComplianceCode(u_int32_t ethComplianceCode,
                                                  u_int32_t extEthComplianceCode,
                                                  string& ethComplianceStr,
                                                  string& extComplianceStr,
                                                  u_int32_t cableMediaType,
                                                  u_int32_t cableTechnology)
{
    switch (cableMediaType)
    {
        case UNIDENTIFIED:
        case UNPLUGGED:
        default:
            ethComplianceStr = NA_FIELD_VALUE;
            extComplianceStr = NA_FIELD_VALUE;
            break;

        case ACTIVE:
            ethComplianceStr = _mlxlinkMaps->_activeCableCompliance[ethComplianceCode];
            ethComplianceStr = ethComplianceStr.empty() ? NA_FIELD_VALUE : ethComplianceStr;
            extComplianceStr = _mlxlinkMaps->_cmisHostCompliance[extEthComplianceCode];
            break;

        case OPTICAL_MODULE:
            if (cableTechnology == TECHNOLOGY_850NM_VCSEL)
            {
                ethComplianceStr = _mlxlinkMaps->_mmfCompliance[ethComplianceCode];
            }
            else if (cableTechnology >= TECHNOLOGY_1310NM_VCSEL && cableTechnology <= TECHNOLOGY_1550NM_EML)
            {
                ethComplianceStr = _mlxlinkMaps->_smfCompliance[ethComplianceCode];
            }

            extComplianceStr = _mlxlinkMaps->_cmisHostCompliance[extEthComplianceCode];
            break;

        case PASSIVE:
            ethComplianceStr = NA_FIELD_VALUE;
            extComplianceStr = _mlxlinkMaps->_cmisHostCompliance[extEthComplianceCode];
            break;
    }
}

void MlxlinkAmBerCollector::getEthComplianceCodes(u_int32_t cableTechnology,
                                                  string& ethComplianceStr,
                                                  string& extComplianceStr,
                                                  u_int32_t cableMediaType)
{
    u_int32_t ethComplianceCode = getFieldValue("ethernet_compliance_code");
    u_int32_t extEthComplianceCode = getFieldValue("ext_ethernet_compliance_code");

    if (_isQsfpCable)
    {
        ethComplianceStr =
          ethComplianceCode ? getCompliance(ethComplianceCode, _mlxlinkMaps->_cableComplianceQsfp, true) : NA_FIELD_VALUE;
        extComplianceStr = NA_FIELD_VALUE;
        if (ethComplianceCode & QSFP_ETHERNET_COMPLIANCE_CODE_EXT)
        {
            auto extIt = _mlxlinkMaps->_cableComplianceExt.find(extEthComplianceCode);
            if (extIt != _mlxlinkMaps->_cableComplianceExt.end())
            {
                extComplianceStr = extIt->second;
            }
        }
    }
    if (_isSfpCable)
    {
        ethComplianceStr =
          ethComplianceCode ? getCompliance(ethComplianceCode, _mlxlinkMaps->_cableComplianceSfp, true) : NA_FIELD_VALUE;
        extComplianceStr = extEthComplianceCode ? _mlxlinkMaps->_cableComplianceExt[extEthComplianceCode] : NA_FIELD_VALUE;
    }
    if (_isCmisCable)
    {
        getCmisComplianceCode(ethComplianceCode, extEthComplianceCode, ethComplianceStr, extComplianceStr,
                              cableMediaType, cableTechnology);
    }
}

void MlxlinkAmBerCollector::getIbComplianceCodes(string& ibComplianceCodeStr)
{
    u_int32_t ibComplianceCode = getFieldValue("ib_compliance_code");
    ibComplianceCodeStr =
      ibComplianceCode ? getCompliance(ibComplianceCode, _mlxlinkMaps->_cableComplianceCmisIb, true) : NA_FIELD_VALUE;
}

string MlxlinkAmBerCollector::getCableTechnologyStr(u_int32_t cableTechnology)
{
    string technologyStr = NA_FIELD_VALUE;
    if (_isCmisCable)
    {
        technologyStr = _mlxlinkMaps->_cableTechnologyQsfp[cableTechnology];
    }
    else if (_isQsfpCable)
    {
        technologyStr = _mlxlinkMaps->_cableTechnologyQsfp[(cableTechnology & 240) >> 4];
    }
    else
    {
        technologyStr = _mlxlinkMaps->_cableTechnologySfp[(cableTechnology & 15)];
    }
    return technologyStr;
}

string MlxlinkAmBerCollector::getCableBreakoutStr(u_int32_t cableBreakout, u_int32_t cableIdentifier)
{
    string cableBreakoutStr = "";
    string impCh = "";
    string notImpCh = "";

    if (_isCmisCable)
    {
        cableBreakoutStr = _mlxlinkMaps->_cimsCableBreakout[cableBreakout];
        findAndReplace(cableBreakoutStr, "X", getCableIdentifier(cableIdentifier));
    }
    else if (_isQsfpCable)
    {
        u_int32_t near_end_bits = cableBreakout & 0xF;
        u_int32_t far_end_bits = (cableBreakout >> 4) & 0xF;

        for (u_int32_t channel = 1; channel < QSFP_CHANNELS + 1; channel++)
        {
            if (getBitvalue(near_end_bits, channel))
            {
                notImpCh += to_string(channel) + "_";
            }
            else
            {
                impCh += to_string(channel) + "_";
            }
        }
        impCh = deleteLastChar(impCh);
        notImpCh = deleteLastChar(notImpCh);

        if (!impCh.empty())
        {
            cableBreakoutStr = "Channels implemented [" + impCh + "]";
        }
        if (!notImpCh.empty())
        {
            cableBreakoutStr += ",Channels not implemented [" + notImpCh + "]";
        }

        cableBreakoutStr += '/' + _mlxlinkMaps->_qsfpFarEndCableBreakout[far_end_bits];
    }
    else
    {
        cableBreakoutStr = NA_FIELD_VALUE;
    }

    return cableBreakoutStr;
}

void MlxlinkAmBerCollector::pushModulePerLaneField(vector<AmberField>& fields,
                                                   string fieldName,
                                                   float valueCorrection,
                                                   string laneSep,
                                                   string suffix,
                                                   float multiplier,
                                                   string displayName)
{
    float value = 0;
    u_int32_t lanes = MAX_NETWORK_LANES;

    if (_isPortIB)
    {
        lanes = MAX_IB_LANES;
    }

    for (u_int32_t lane = 0; lane < lanes; lane++)
    {
        value = getLocalFieldValue(fieldName + to_string(lane));
        if (fieldName.find("power") != string::npos)
        {
            value = getPower(value);
        }
        string amberFieldName = (displayName == "" ? fieldName : displayName) + laneSep + to_string(lane) + suffix;
        fields.push_back(AmberField(amberFieldName, floatToStr(value * multiplier / valueCorrection, 2)));
    }
}

void MlxlinkAmBerCollector::pushModuleDpPerLane(vector<AmberField>& fields, const string str, string suffix)
{
    string dpStateStr = NA_FIELD_VALUE;
    string fieldName = str;
    string openSquareBracket = suffix == "" ? "[" : "";
    string closeSquareBracket = suffix == "" ? "]" : "";

    fieldName = toLowerCase(fieldName);

    for (u_int32_t lane = 0; lane < MAX_NETWORK_LANES; lane++)
    {
        string laneStr = to_string(lane);
        dpStateStr = getStrByValue(getLocalFieldValue(fieldName + openSquareBracket + laneStr + closeSquareBracket),
                                   _mlxlinkMaps->_dataPathSt);
        fields.push_back(AmberField(str + laneStr + suffix, dpStateStr));
        dpStateStr = NA_FIELD_VALUE;
    }
}

string
  MlxlinkAmBerCollector::getSmfLength(const u_int32_t smfLength, const u_int32_t cableTechnology, const bool optical)
{
    string lengthStr = NA_FIELD_VALUE;

    if (cableTechnology >= TECHNOLOGY_1310NM_VCSEL && cableTechnology <= TECHNOLOGY_1550NM_EML && optical)
    {
        bool lengthBasedOn100m = getBitvalue(smfLength, 9);

        u_int32_t length = smfLength & 0XFF;

        if (lengthBasedOn100m)
        {
            length *= 100;
            lengthStr = to_string(length) + "m";
        }
        else
        {
            lengthStr = to_string(length) + "km";
        }
    }

    return lengthStr;
}

string MlxlinkAmBerCollector::getDateCode(u_int64_t dateCode)
{
    string dateCodeStr;
    u_int64_t dateCodeRev = 0;
    u_int64_t tmpDateCode = dateCode;
    bool onlySpaces = true;

    while (tmpDateCode)
    {
        dateCodeRev = (dateCodeRev << 16) | (tmpDateCode & 0xffff);
        tmpDateCode = tmpDateCode >> 16;
    }

    if (dateCodeRev)
    {
        for (int i = 56; i > -1; i -= 8)
        {
            char ch = (char)(dateCodeRev >> i);
            if (ch)
            {
                if (ch != ' ')
                {
                    onlySpaces = false;
                }
                dateCodeStr.push_back(ch);
                if (i % 16 == 0)
                {
                    dateCodeStr.push_back('_');
                }
            }
        }

        dateCodeStr = deleteLastChar(dateCodeStr);
        MlxlinkRecord::trim(dateCodeStr);
        MlxlinkRecord::trim(dateCodeStr, "_");
    }
    else
    {
        dateCodeStr = NA_FIELD_VALUE;
    }

    if (onlySpaces)
    {
        return NA_FIELD_VALUE;
    }

    return dateCodeStr;
}

void MlxlinkAmBerCollector::getModuleInfoPage(vector<AmberField>& fields)
{
    u_int32_t cableIdentifier = getFieldValue("cable_identifier");
    u_int32_t ibWidth = getFieldValue("ib_width");
    u_int32_t cableTechnology = getFieldValue("cable_technology");
    u_int32_t cableBreakout = getFieldValue("cable_breakout");
    u_int32_t cableMediaType = getFieldValue("cable_type");
    u_int32_t vendorOUI = getFieldValue("vendor_oui");
    float txMultiplier = pow(2, getFieldValue("tx_bias_scaling_factor"));

    bool passive = cableMediaType == PASSIVE;
    bool optical = cableMediaType == OPTICAL_MODULE;
    string ethComplianceStr = NA_FIELD_VALUE;
    string extComplianceStr = NA_FIELD_VALUE;
    string ibComplianceCodeStr = NA_FIELD_VALUE;
    string ibWidthStr = linkWidthMaskToStr(ibWidth);
    string moduleSt = NA_FIELD_VALUE;
    string activeSetHostComplianceCode = NA_FIELD_VALUE;
    string activeSetMediaComplianceCode = NA_FIELD_VALUE;
    string nbrString = NA_FIELD_VALUE;
    string error_code_res = NA_FIELD_VALUE;
    char vendorOUIStr[32];
    sprintf(vendorOUIStr, "0x%X", vendorOUI);

    initCableIdentifier(cableIdentifier);
    if (_isPortETH || _isCmisCable)
    {
        getEthComplianceCodes(cableTechnology, ethComplianceStr, extComplianceStr, cableMediaType);
    }
    if (_isPortIB)
    {
        getIbComplianceCodes(ibComplianceCodeStr);
    }

    fields.push_back(AmberField("ethernet_compliance_code", ethComplianceStr, _isPortETH));
    fields.push_back(AmberField("ext_ethernet_compliance_code", extComplianceStr, _isPortETH));
    fields.push_back(AmberField("ib_compliance_code", ibComplianceCodeStr, _isPortIB));
    fields.push_back(AmberField("ib_width", ibWidthStr, _isPortIB));
    fields.push_back(AmberField("Memory_map_rev", getFieldStr("memory_map_rev")));
    fields.push_back(AmberField("Vendor_OUI", string(vendorOUIStr)));
    fields.push_back(AmberField("Cable_PN", getAscii("vendor_pn", 16)));
    fields.push_back(AmberField("Cable_SN", getAscii("vendor_sn", 16)));
    fields.push_back(AmberField("cable_technology", getCableTechnologyStr(cableTechnology)));
    fields.push_back(AmberField("linear_direct_drive", getFieldStr("did_cap")));
    fields.push_back(AmberField("cable_breakout", getCableBreakoutStr(cableBreakout, cableIdentifier)));
    fields.push_back(AmberField("cable_type", getCableType(getFieldValue("cable_type"))));
    fields.push_back(AmberField("cable_vendor", getOui(getFieldValue("cable_vendor"))));
    fields.push_back(AmberField("cable_length", getCableLengthStr(getFieldValue("cable_length"), _isCmisCable) + 'm'));
    fields.push_back(AmberField("smf_length", getSmfLength(getFieldValue("smf_length"), cableTechnology, optical)));
    fields.push_back(AmberField("cable_identifier", getCableIdentifier(getFieldValue("cable_identifier"))));
    fields.push_back(AmberField(
      "cable_power_class",
      getPowerClass(_mlxlinkMaps, cableIdentifier, getFieldValue("cable_power_class"), getFieldValue("max_power"))));
    fields.push_back(AmberField("max_power", getFieldStr("max_power")));
    fields.push_back(AmberField("cable_rx_amp", passive ? NA_FIELD_VALUE : getFieldStr("cable_rx_amp")));
    fields.push_back(AmberField("cable_rx_pre_emphasis", passive ? NA_FIELD_VALUE : getFieldStr("cable_rx_emphasis")));
    fields.push_back(AmberField("cable_rx_post_emphasis", passive ? NA_FIELD_VALUE : getFieldStr("cable_rx_post_emphasis")));
    fields.push_back(AmberField("cable_tx_equalization", passive ? NA_FIELD_VALUE : getFieldStr("cable_tx_equalization")));
    fields.push_back(AmberField("cable_attenuation_53g", getFieldStr("cable_attenuation_53g")));
    fields.push_back(AmberField("cable_attenuation_25g", getFieldStr("cable_attenuation_25g")));
    fields.push_back(AmberField("cable_attenuation_12g", getFieldStr("cable_attenuation_12g")));
    fields.push_back(AmberField("cable_attenuation_7g", getFieldStr("cable_attenuation_7g")));
    fields.push_back(AmberField("cable_attenuation_5g", getFieldStr("cable_attenuation_5g")));
    fields.push_back(
      AmberField("tx_input_freq_sync", getStrByValue(getFieldValue("tx_input_freq_sync"), _mlxlinkMaps->_txInputFreq)));
    fields.push_back(AmberField("rx_cdr_cap", _mlxlinkMaps->_rxTxCdrCap[getFieldValue("rx_cdr_cap")]));
    fields.push_back(AmberField("tx_cdr_cap", _mlxlinkMaps->_rxTxCdrCap[getFieldValue("tx_cdr_cap")]));
    fields.push_back(AmberField("rx_cdr_state", getRxTxCDRState(getFieldValue("rx_cdr_state"), _maxLanes)));
    fields.push_back(AmberField("tx_cdr_state", getRxTxCDRState(getFieldValue("tx_cdr_state"), _maxLanes)));
    fields.push_back(AmberField("vendor_name", getAscii("vendor_name", 16)));
    fields.push_back(AmberField("vendor_rev", getVendorRev(getFieldValue("vendor_rev"))));
    fields.push_back(AmberField("module_fw_version", getModuleFwVersion(passive, getFieldValue("fw_version"))));

    pushModulePerLaneField(fields, "rx_power_lane");
    pushModulePerLaneField(fields, "tx_power_lane");
    pushModulePerLaneField(fields, "tx_bias_lane", 500.0, "_", "", txMultiplier);

    fields.push_back(AmberField("temperature_high_th", getTemp(getFieldValue("temperature_high_th"))));
    fields.push_back(AmberField("temperature_low_th", getTemp(getFieldValue("temperature_low_th"))));
    fields.push_back(AmberField("voltage_high_th", to_string(getFieldValue("voltage_high_th") / 10.0)));
    fields.push_back(AmberField("voltage_low_th", to_string(getFieldValue("voltage_low_th") / 10.0)));
    fields.push_back(AmberField("rx_power_high_th", to_string(getPower(getFieldValue("rx_power_high_th")))));
    fields.push_back(AmberField("rx_power_low_th", to_string(getPower(getFieldValue("rx_power_low_th")))));
    fields.push_back(AmberField("tx_power_high_th", to_string(getPower(getFieldValue("tx_power_high_th")))));
    fields.push_back(AmberField("tx_power_low_th", to_string(getPower(getFieldValue("tx_power_low_th")))));
    fields.push_back(
      AmberField("tx_bias_high_th", to_string((getFieldValue("tx_bias_high_th") / 500.0) * txMultiplier)));
    fields.push_back(AmberField("tx_bias_low_th", to_string((getFieldValue("tx_bias_low_th") / 500.0) * txMultiplier)));
    fields.push_back(AmberField("wavelength", getFieldStr("wavelength")));

    float waveLenTol = float(getFieldValue("wavelength_tolerance")) / 200.0;
    char waveLenTolCh[64];
    sprintf(waveLenTolCh, "%.1f", waveLenTol);
    string waveLenTolStr = waveLenTolCh;

    fields.push_back(AmberField("wavelength_tolerance", passive ? NA_FIELD_VALUE : waveLenTolStr + "nm"));

    if (_isCmisCable)
    {
        moduleSt = _mlxlinkMaps->_cimsModuleSt[getFieldValue("module_st")];
    }

    fields.push_back(AmberField("Module_st", moduleSt));

    pushModuleDpPerLane(fields, "Dp_st_lane");

    fields.push_back(AmberField("rx_output_valid", getBitmaskPerLaneStr(getFieldValue("rx_output_valid"))));

    if (cableIdentifier < IDENTIFIER_SFP_DD)
    {
        float nbr = float(getFieldValue("nbr250") * 250) / float(1000);
        char nbrCh[64];
        sprintf(nbrCh, "%.3f", nbr);
        nbrString = nbrCh + string("Gb/s");
    }
    fields.push_back(AmberField("Nominal_Bit_Rate", nbrString));

    fields.push_back(AmberField("Rx_Power_Type", _mlxlinkMaps->_rxPowerType[getFieldValue("rx_power_type")]));
    fields.push_back(
      AmberField("Date_Code", getDateCode(add32BitTo64(getFieldValue("date_code_hi"), getFieldValue("date_code_lo")))));
    fields.push_back(AmberField("Module_Temperature", getTemp(getFieldValue("temperature"))));
    fields.push_back(AmberField("Module_Voltage", to_string(getFieldValue("voltage") / 10.0)));

    if (_isCmisCable)
    {
        activeSetHostComplianceCode = extComplianceStr;
        activeSetMediaComplianceCode = ethComplianceStr;
    }
    fields.push_back(AmberField("Active_set_host_compliance_code", activeSetHostComplianceCode));
    fields.push_back(AmberField("Active_set_media_compliance_code", activeSetMediaComplianceCode));

    if (_isCmisCable)
    {
        error_code_res = getStrByValue(getFieldValue("error_code"), _mlxlinkMaps->_errorCodeRes);
    }
    fields.push_back(AmberField("error_code_response", error_code_res));
}

string MlxlinkAmBerCollector::getBitmaskPerLaneStr(u_int32_t bitmask)
{
    string bitMaskStr = "";
    for (u_int32_t lane = 0; lane < MAX_NETWORK_LANES; lane++)
    {
        bitMaskStr += getBitvalue(bitmask, lane + 1) ? "1" : "0";
        if (lane != 7)
        {
            bitMaskStr += ",";
        }
    }

    return bitMaskStr;
}

void MlxlinkAmBerCollector::getModuleLatchedFlagInfoPage(vector<AmberField>& fields)
{
    string modFwFault = NA_FIELD_VALUE;
    string dpFwFault = NA_FIELD_VALUE;
    string txLoss = NA_FIELD_VALUE;
    string txAdEqFault = NA_FIELD_VALUE;
    if (_isCmisCable)
    {
        modFwFault = getFieldStr("mod_fw_fault");
        dpFwFault = getFieldStr("dp_fw_fault");
    }

    fields.push_back(AmberField("Temp_flags", getStrByMask(getFieldValue("temp_flags"), _mlxlinkMaps->_tempFlags)));
    fields.push_back(AmberField("Vcc_flags", getStrByMask(getFieldValue("vcc_flags"), _mlxlinkMaps->_vccFlags)));
    fields.push_back(AmberField("Mod_fw_fault", modFwFault));
    fields.push_back(AmberField("Dp_fw_fault", dpFwFault));
    fields.push_back(AmberField("tx_fault", getBitmaskPerLaneStr(getFieldValue("tx_fault"))));
    if (!_isSfpCable)
    {
        txLoss = getBitmaskPerLaneStr(getFieldValue("tx_los"));
    }
    fields.push_back(AmberField("tx_los", txLoss));
    fields.push_back(AmberField("tx_cdr_lol", getBitmaskPerLaneStr(getFieldValue("tx_cdr_lol"))));
    if (!_isSfpCable)
    {
        txAdEqFault = getBitmaskPerLaneStr(getFieldValue("tx_ad_eq_fault"));
    }
    fields.push_back(AmberField("tx_ad_eq_fault", txAdEqFault));
    fields.push_back(AmberField("tx_power_hi_al", getBitmaskPerLaneStr(getFieldValue("tx_power_hi_al"))));
    fields.push_back(AmberField("tx_power_lo_al", getBitmaskPerLaneStr(getFieldValue("tx_power_lo_al"))));
    fields.push_back(AmberField("tx_power_hi_war", getBitmaskPerLaneStr(getFieldValue("tx_power_hi_war"))));
    fields.push_back(AmberField("tx_power_lo_war", getBitmaskPerLaneStr(getFieldValue("tx_power_lo_war"))));
    fields.push_back(AmberField("tx_bias_hi_al", getBitmaskPerLaneStr(getFieldValue("tx_bias_hi_al"))));
    fields.push_back(AmberField("tx_bias_lo_al", getBitmaskPerLaneStr(getFieldValue("tx_bias_lo_al"))));
    fields.push_back(AmberField("tx_bias_hi_war", getBitmaskPerLaneStr(getFieldValue("tx_bias_hi_war"))));
    fields.push_back(AmberField("tx_bias_lo_war", getBitmaskPerLaneStr(getFieldValue("tx_bias_lo_war"))));
    fields.push_back(AmberField("rx_los", getBitmaskPerLaneStr(getFieldValue("rx_los"))));
    fields.push_back(AmberField("rx_cdr_lol", getBitmaskPerLaneStr(getFieldValue("rx_cdr_lol"))));
    fields.push_back(AmberField("rx_power_hi_al", getBitmaskPerLaneStr(getFieldValue("rx_power_hi_al"))));
    fields.push_back(AmberField("rx_power_lo_al", getBitmaskPerLaneStr(getFieldValue("rx_power_lo_al"))));
    fields.push_back(AmberField("rx_power_hi_war", getBitmaskPerLaneStr(getFieldValue("rx_power_hi_war"))));
    fields.push_back(AmberField("rx_power_lo_war", getBitmaskPerLaneStr(getFieldValue("rx_power_lo_war"))));
}

void MlxlinkAmBerCollector::getModuleLaserInfo(vector<AmberField>& fields)
{
    string laserEnabled = NA_FIELD_VALUE, laserStatus = NA_FIELD_VALUE, laserRestriction = NA_FIELD_VALUE,
           elsOperState = NA_FIELD_VALUE, elsLaserFaultState = NA_FIELD_VALUE;

    if (_isCpo)
    {
        resetLocalParser(ACCESS_REG_PDDR);
        updateField("local_port", _localPort);
        updateField("module_ind_type", _isPortIB ?
                                         MODULE_IND_TYPE_ELS :
                                         MODULE_IND_TYPE_DEFAULT_CPO); // Use this statement to access the laser info
        updateField("page_select", PDDR_MODULE_INFO_PAGE);
        sendRegister(ACCESS_REG_PDDR, MACCESS_REG_METHOD_GET);

        laserEnabled = getStrByValue(getFieldValue("laser_enabled"), _mlxlinkMaps->_laserEnabled);
        laserStatus = getStrByValue(getFieldValue("laser_status"), _mlxlinkMaps->_laserStatus);
        laserRestriction = getStrByValue(getFieldValue("laser_restriction"), _mlxlinkMaps->_laserRestriction);
        elsOperState = getStrByValue(getFieldValue("els_oper_state"), _mlxlinkMaps->_elsOperState);
        elsLaserFaultState = getStrByValue(getFieldValue("els_laser_fault_state"), _mlxlinkMaps->_elsLaserFaultState);

        if (_isPortETH)
        {
            fields.push_back(AmberField("laser2_enabled",
                                        getStrByValue(getFieldValue("laser2_enabled"), _mlxlinkMaps->_laser2Enabled)));
            fields.push_back(
              AmberField("laser2_status", getStrByValue(getFieldValue("laser2_status"), _mlxlinkMaps->_laser2Status)));
            fields.push_back(AmberField("laser2_restriction", getStrByValue(getFieldValue("laser2_restriction"),
                                                                            _mlxlinkMaps->_laser2Restriction)));
            fields.push_back(AmberField("els2_oper_state",
                                        getStrByValue(getFieldValue("els2_oper_state"), _mlxlinkMaps->_elsOperState)));
            fields.push_back(
              AmberField("els_laser2_fault_state",
                         getStrByValue(getFieldValue("els_laser2_fault_state"), _mlxlinkMaps->_elsLaserFaultState)));
        }
    }
    fields.push_back(AmberField("laser_enabled", laserEnabled));
    fields.push_back(AmberField("laser_status", laserStatus));
    fields.push_back(AmberField("laser_restriction", laserRestriction));
    fields.push_back(AmberField("els_oper_state", elsOperState));
    fields.push_back(AmberField("els_laser_fault_state", elsLaserFaultState));
}

vector < AmberField > MlxlinkAmBerCollector::getModuleStatus()
{
    vector<AmberField> fields;

    try
    {
        if (!_isPortPCIE)
        {
            resetLocalParser(ACCESS_REG_PMAOS);
            updateField("module", _moduleIndex);
            updateField("slot_index", _slotIndex);
            sendRegister(ACCESS_REG_PMAOS, MACCESS_REG_METHOD_GET);

            u_int32_t operSt = getFieldValue("oper_status");
            string operStStr = getStrByValue(operSt, _mlxlinkMaps->_moduleOperSt);
            string errTypeStr = NA_FIELD_VALUE;
            if (operSt == MODULE_OPER_STATUS_PLUGGED_WITH_ERROR)
            {
                errTypeStr = getStrByValue(getFieldValue("error_type"), _mlxlinkMaps->_moduleErrType);
            }

            fields.push_back(AmberField("module_oper_status", operStStr));
            fields.push_back(AmberField("module_error_type", errTypeStr));

            resetLocalParser(ACCESS_REG_PDDR);
            updateField("local_port", _localPort);
            updateField("module_info_ext", 1); // Use this statement to convert the electrical units to uW
            updateField("page_select", PDDR_MODULE_INFO_PAGE);
            sendRegister(ACCESS_REG_PDDR, MACCESS_REG_METHOD_GET);

            if (!_cablePlugged)
            {
                AmberField::_dataValid = false;
            }
            getModuleInfoPage(fields);

            resetLocalParser(ACCESS_REG_PDDR);
            updateField("local_port", _localPort);
            updateField("module_info_ext", 1); // Use this statement to convert the electrical units to uW
            updateField("page_select", PDDR_MODULE_LATCHED_FLAG_INFO_PAGE);
            sendRegister(ACCESS_REG_PDDR, MACCESS_REG_METHOD_GET);

            if (!_cablePlugged)
            {
                AmberField::_dataValid = false;
            }
            getModuleLatchedFlagInfoPage(fields);

            getModuleLaserInfo(fields);
        }
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get Module status: %s", exc.what());
    }

    return fields;
}

vector<AmberField> MlxlinkAmBerCollector::getPortCounters()
{
    vector<AmberField> fields;
    try
    {
        // Getting counters for ETH and IB ports
        if (!_isPortPCIE)
        {
            // Getting IB link errors
            if (_isPortIB)
            {
                resetLocalParser(ACCESS_REG_PPCNT);
                updateField("local_port", _localPort);
                updateField("grp", PPCNT_IB_PORT_COUNTERS_GROUP);
                updateField("lp_gl", (u_int32_t)(_localPort == 255));
                sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);
                fields.push_back(AmberField("LinkErrorRecoveryCounter", getFieldStr("link_error_recovery_counter")));
                fields.push_back(AmberField("PortRcvRemotePhysicalErrors", getFieldStr("port_rcv_remote_physical_"
                                                                                       "errors")));
                fields.push_back(AmberField("PortRcvErrors", getFieldStr("port_rcv_errors")));
                fields.push_back(AmberField("PortXmitDiscards", getFieldStr("port_xmit_discards")));
                fields.push_back(AmberField("PortRcvSwitchRelayErrors", getFieldStr("port_rcv_switch_relay_errors")));
                fields.push_back(AmberField("ExcessiveBufferOverrunErrors", getFieldStr("excessive_buffer_overrun_"
                                                                                        "errors")));
                fields.push_back(AmberField("LocalLinkIntegrityErrors", getFieldStr("local_link_integrity_errors")));
                fields.push_back(AmberField("PortRcvConstraintErrors", getFieldStr("port_rcv_constraint_errors")));
                fields.push_back(AmberField("PortXmitConstraintErrors", getFieldStr("port_xmit_constraint_errors")));
                fields.push_back(AmberField("VL15Dropped", getFieldStr("vl_15_dropped")));
                fields.push_back(AmberField("PortXmitData", getFieldStr("port_xmit_data")));
                fields.push_back(AmberField("PortRcvData", getFieldStr("port_rcv_data")));
                fields.push_back(AmberField("PortXmitPkts", getFieldStr("port_xmit_pkts")));
                fields.push_back(AmberField("PortRcvPkts", getFieldStr("port_rcv_pkts")));
                fields.push_back(AmberField("PortXmitWait", getFieldStr("port_xmit_wait")));
                // Getting port extended counters info
                resetLocalParser(ACCESS_REG_PPCNT);
                updateField("local_port", _localPort);
                updateField("grp", PPCNT_EXT_IB_PORT_COUNTERS_GROUP);
                updateField("lp_gl", (u_int32_t)(_localPort == 255));
                sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);

                fields.push_back(AmberField(
                  "PortXmitDataExtended",
                  to_string(add32BitTo64(getFieldValue("port_xmit_data_high"), getFieldValue("port_xmit_data_low")))));
                fields.push_back(AmberField(
                  "PortRcvDataExtended",
                  to_string(add32BitTo64(getFieldValue("port_rcv_data_high"), getFieldValue("port_rcv_data_low")))));
                fields.push_back(AmberField(
                  "PortXmitPktsExtended",
                  to_string(add32BitTo64(getFieldValue("port_xmit_pkts_high"), getFieldValue("port_xmit_pkts_low")))));
                fields.push_back(AmberField(
                  "PortRcvPktsExtended",
                  to_string(add32BitTo64(getFieldValue("port_rcv_pkts_high"), getFieldValue("port_rcv_pkts_low")))));
                fields.push_back(AmberField("PortUniCastXmitPkts",
                                            to_string(add32BitTo64(getFieldValue("port_unicast_xmit_pkts_high"),
                                                                   getFieldValue("port_unicast_xmit_pkts_low")))));
                fields.push_back(AmberField("PortUniCastRcvPkts",
                                            to_string(add32BitTo64(getFieldValue("port_unicast_rcv_pkts_high"),
                                                                   getFieldValue("port_unicast_rcv_pkts_low")))));
                fields.push_back(AmberField("PortMultiCastXmitPkts",
                                            to_string(add32BitTo64(getFieldValue("port_multicast_xmit_pkts_high"),
                                                                   getFieldValue("port_multicast_xmit_pkts_low")))));
                fields.push_back(AmberField("PortMultiCastRcvPkts",
                                            to_string(add32BitTo64(getFieldValue("port_multicast_rcv_pkts_high"),
                                                                   getFieldValue("port_multicast_rcv_pkts_low")))));
                fields.push_back(AmberField("SyncHeaderErrorCounter",
                                            to_string(add32BitTo64(getFieldValue("sync_header_error_counter_high"),
                                                                   getFieldValue("sync_header_error_counter_low")))));

                fields.push_back(AmberField("PortLocalPhysicalErrors",
                                            to_string(add32BitTo64(getFieldValue("port_local_physical_errors_high"),
                                                                   getFieldValue("port_local_physical_errors_low")))));
                fields.push_back(AmberField("PortMalformedPacketErrors",
                                            to_string(add32BitTo64(getFieldValue("port_malformed_packet_errors_high"),
                                                                   getFieldValue("port_malformed_packet_errors_low")))));
                fields.push_back(AmberField("PortBufferOverrunErrors",
                                            to_string(add32BitTo64(getFieldValue("port_buffer_overrun_errors_high"),
                                                                   getFieldValue("port_buffer_overrun_errors_low")))));
                fields.push_back(AmberField("PortDLIDMappingErrors",
                                            to_string(add32BitTo64(getFieldValue("port_dlid_mapping_errors_high"),
                                                                   getFieldValue("port_dlid_mapping_errors_low")))));
                fields.push_back(AmberField("PortVLMappingErrors",
                                            to_string(add32BitTo64(getFieldValue("port_vl_mapping_errors_high"),
                                                                   getFieldValue("port_vl_mapping_errors_low")))));
                fields.push_back(AmberField("PortLoopingErrors",
                                            to_string(add32BitTo64(getFieldValue("port_looping_errors_high"),
                                                                   getFieldValue("port_looping_errors_low")))));
                fields.push_back(AmberField("PortInactiveDiscards",
                                            to_string(add32BitTo64(getFieldValue("port_inactive_discards_high"),
                                                                   getFieldValue("port_inactive_discards_low")))));
                fields.push_back(AmberField("PortNeighborMTUDiscards",
                                            to_string(add32BitTo64(getFieldValue("port_neighbor_mtu_discards_high"),
                                                                   getFieldValue("port_neighbor_mtu_discards_low")))));

                // Getting engress counters
                resetLocalParser(ACCESS_REG_PPCNT);
                updateField("local_port", _localPort);
                updateField("grp", PPCNT_DISC_COUNTERS_GROUP);
                updateField("lp_gl", (u_int32_t)(_localPort == 255));
                sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);
                fields.push_back(AmberField(
                  "PortSwLifetimeLimitDiscards",
                  to_string(add32BitTo64(getFieldValue("egress_sll_high"), getFieldValue("egress_sll_low")))));
                fields.push_back(AmberField("PortSwHOQLifetimeLimitDiscards",
                                            to_string(add32BitTo64(getFieldValue("egress_hoq_stall_high"),
                                                                   getFieldValue("egress_hoq_stall_low")))));
                // Getting PLR counters data
                resetLocalParser(ACCESS_REG_PPCNT);
                updateField("local_port", _localPort);
                updateField("grp", PPCNT_PLR_GROUP);
                updateField("lp_gl", (u_int32_t)(_localPort == 255));
                sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);
                fields.push_back(AmberField(
                  "PlrRcvCodes",
                  to_string(add32BitTo64(getFieldValue("plr_rcv_codes_high"), getFieldValue("plr_rcv_codes_low")))));
                fields.push_back(AmberField("PlrRcvCodeErr",
                                            to_string(add32BitTo64(getFieldValue("plr_rcv_code_err_high"),
                                                                   getFieldValue("plr_rcv_code_err_low")))));
                fields.push_back(AmberField("PlrRcvUncorrectableCode",
                                            to_string(add32BitTo64(getFieldValue("plr_rcv_uncorrectable_code_high"),
                                                                   getFieldValue("plr_rcv_uncorrectable_code_low")))));
                fields.push_back(AmberField(
                  "PlrXmitCodes",
                  to_string(add32BitTo64(getFieldValue("plr_xmit_codes_high"), getFieldValue("plr_xmit_codes_low")))));
                fields.push_back(AmberField("PlrXmitRetryCodes",
                                            to_string(add32BitTo64(getFieldValue("plr_xmit_retry_codes_high"),
                                                                   getFieldValue("plr_xmit_retry_codes_low")))));
                fields.push_back(AmberField("PlrXmitRetryEvents",
                                            to_string(add32BitTo64(getFieldValue("plr_rcv_codes_high"),
                                                                   getFieldValue("plr_xmit_retry_events_low")))));
                fields.push_back(AmberField("PlrSyncEvents",
                                            to_string(add32BitTo64(getFieldValue("plr_sync_events_high"),
                                                                   getFieldValue("plr_sync_events_low")))));
                fields.push_back(AmberField("PlrCodesLoss",
                                            to_string(add32BitTo64(getLocalFieldValue("plr_codes_loss_high"),
                                                                   getLocalFieldValue("plr_codes_loss_low")))));
                fields.push_back(AmberField(
                  "PlrXmitRetryEventsWithinTSecMax",
                  to_string(add32BitTo64(getLocalFieldValue("plr_xmit_retry_events_within_t_sec_max_high"),
                                         getLocalFieldValue("plr_xmit_retry_events_within_t_sec_max_low")))));

                fields.push_back(AmberField("PlrBWLoss_Percent",
                                            to_string(add32BitTo64(getLocalFieldValue("plr_codes_loss_high"),
                                                                   getLocalFieldValue("plr_codes_loss_low")) /
                                                      1e8)));

                resetLocalParser(ACCESS_REG_PPCNT);
                updateField("local_port", _localPort);
                updateField("grp", PPCNT_IB_GEN_COUNTERS_GROUP);
                updateField("lp_gl", (u_int32_t)(_localPort == 255));
                sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);

                fields.push_back(AmberField("rq_general_error",
                                            to_string(add32BitTo64(getLocalFieldValue("rq_general_error_high"),
                                                                   getLocalFieldValue("rq_general_error_low")))));
            }
        }
        else
        {
            // Getting the PCIE errors fields (PCIE only)
            resetLocalParser(ACCESS_REG_MPCNT);
            updateField("depth", _depth);
            updateField("pcie_index", _pcieIndex);
            updateField("node", _node);
            updateField("grp", MPCNT_PERFORMANCE_GROUP);
            sendRegister(ACCESS_REG_MPCNT, MACCESS_REG_METHOD_GET);

            fields.push_back(AmberField("crc_error_dllp", getFieldStr("crc_error_dllp")));
            fields.push_back(AmberField("crc_error_tlp", getFieldStr("crc_error_tlp")));
            fields.push_back(AmberField("tx_overflow_buffer_pkt",
                                        to_string(add32BitTo64(getFieldValue("tx_overflow_buffer_pkt_hi"),
                                                               getFieldValue("tx_overflow_buffer_pkt_lo")))));
            fields.push_back(AmberField("outbound_stalled_reads", getFieldStr("outbound_stalled_reads")));
            fields.push_back(AmberField("outbound_stalled_writes", getFieldStr("outbound_stalled_writes")));
            fields.push_back(AmberField("outbound_stalled_reads_events", getFieldStr("outbound_stalled_reads_events")));
            fields.push_back(AmberField("outbound_stalled_writes_events", getFieldStr("outbound_stalled_writes_"
                                                                                      "events")));
            fields.push_back(AmberField("tx_overflow_buffer_marked_pkt",
                                        to_string(add32BitTo64(getFieldValue("tx_overflow_buffer_marked_pkt_hi"),
                                                               getFieldValue("tx_overflow_buffer_marked_pkt_lo")))));
        }
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get Port Counters information: %s", exc.what());
    }

    return fields;
}

vector<AmberField> MlxlinkAmBerCollector::getTroubleshootingInfo()
{
    vector<AmberField> fields;

    try
    {
        if (!_isPortPCIE)
        {
            resetLocalParser(ACCESS_REG_PDDR);
            updateField("local_port", _localPort);
            updateField("pnat", PNAT_LOCAL);
            updateField("page_select", PDDR_TROUBLESHOOTING_INFO_PAGE);
            updateField("group_opcode", MONITOR_OPCODE);
            sendRegister(ACCESS_REG_PDDR, MACCESS_REG_METHOD_GET);

            string message = "";
            char txt[16], c;
            u_int32_t message_buf;
            bool finalize = false;
            for (int i = 0; i < PDDR_STATUS_MESSAGE_LENGTH_SWITCH; i++)
            {
                string path = "status_message[";
                sprintf(txt, "%d", i);
                path.append(txt);
                path.append("]");
                message_buf = getFieldValue(path);
                for (int k = 24; k > -1; k -= 8)
                {
                    c = (char)(message_buf >> k);
                    if (c == '\0')
                    {
                        finalize = true;
                        break;
                    }
                    message.push_back(c);
                }
                if (finalize == true)
                {
                    break;
                }
            }

            fields.push_back(AmberField("Advanced_Status_Opcode", getFieldStr("monitor_opcode")));
            fields.push_back(AmberField("Status_Message", message));
        }

        string nvlinkPhy6CauseList1 = NA_FIELD_VALUE;
        string nvlinkPhy6CauseList2 = NA_FIELD_VALUE;
        string linkDownNvlinkPhy6CauseList1 = NA_FIELD_VALUE;
        string linkDownNvlinkPhy6CauseList2 = NA_FIELD_VALUE;

        if (_isPortIB)
        {
            resetLocalParser(ACCESS_REG_PDDR);
            updateField("local_port", _localPort);
            updateField("page_select", PDDR_PHY_INFO_PAGE);
            sendRegister(ACCESS_REG_PDDR, MACCESS_REG_METHOD_GET);

            if (getFieldValue("nv_link_generation") == NV_LINK_6)
            {
                resetLocalParser(ACCESS_REG_PPCL);
                updateField("local_port", _localPort);
                updateField("link_down_snapshot_sel", PPCL_LINK_DOWN_SNAPSHOT_SEL_CURRENT);
                updateField("page_select", PPCL_CAUSE_LIST_PAGE);
                sendRegister(ACCESS_REG_PPCL, MACCESS_REG_METHOD_GET);
                nvlinkPhy6CauseList1 =
                  getStrByMask(getFieldValue("nvlink_phy6_cause_list1"), _mlxlinkMaps->_nvlinkPhy6CauseList1);
                nvlinkPhy6CauseList2 =
                  getStrByMask(getFieldValue("nvlink_phy6_cause_list2"), _mlxlinkMaps->_nvlinkPhy6CauseList2);

                resetLocalParser(ACCESS_REG_PPCL);
                updateField("local_port", _localPort);
                updateField("link_down_snapshot_sel", PPCL_LINK_DOWN_SNAPSHOT_SEL_LINK_DOWN);
                updateField("page_select", PPCL_CAUSE_LIST_PAGE);
                sendRegister(ACCESS_REG_PPCL, MACCESS_REG_METHOD_GET);
                linkDownNvlinkPhy6CauseList1 =
                  getStrByMask(getFieldValue("nvlink_phy6_cause_list1"), _mlxlinkMaps->_nvlinkPhy6CauseList1);
                linkDownNvlinkPhy6CauseList2 =
                  getStrByMask(getFieldValue("nvlink_phy6_cause_list2"), _mlxlinkMaps->_nvlinkPhy6CauseList2);
            }
        }

        fields.push_back(AmberField("nvlink_phy6_cause_list1", nvlinkPhy6CauseList1, _isPortIB));
        fields.push_back(AmberField("nvlink_phy6_cause_list2", nvlinkPhy6CauseList2, _isPortIB));
        fields.push_back(AmberField("link_down_nvlink_phy6_cause_list1", linkDownNvlinkPhy6CauseList1, _isPortIB));
        fields.push_back(AmberField("link_down_nvlink_phy6_cause_list2", linkDownNvlinkPhy6CauseList2, _isPortIB));
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get Troubleshooting information: %s", exc.what());
    }

    return fields;
}

void MlxlinkAmBerCollector::getModuleLinkUpInfoPage(vector<AmberField>& fields)
{
    string timeLogicalInitToActive = NA_FIELD_VALUE;

    timeLogicalInitToActive = getFieldStr("time_logical_init_to_active");
    fields.push_back(AmberField("up_reason_pwr", _mlxlinkMaps->_upReasonPwr[getFieldValue("up_reason_pwr")]));
    fields.push_back(AmberField("up_reason_drv", _mlxlinkMaps->_upReasonDrv[getFieldValue("up_reason_drv")]));
    fields.push_back(AmberField("up_reason_mng", _mlxlinkMaps->_upReasonMng[getFieldValue("up_reason_mng")]));
    fields.push_back(AmberField("time_to_link_up_msec", getFieldStr("time_to_link_up")));
    fields.push_back(AmberField("fast_link_up_status", _mlxlinkMaps->_fastLinkUpStatus[getFieldValue("fast_link_up_"
                                                                                                     "status")]));
    fields.push_back(
      AmberField("time_to_link_up_phy_up_to_active", getFieldStr("time_to_link_up_phy_up_to_active") + "msec"));
    fields.push_back(AmberField("time_to_link_up_sd_to_phy_up", getFieldStr("time_to_link_up_sd_to_phy_up") + "msec"));
    fields.push_back(AmberField("time_to_link_up_disable_to_sd", getFieldStr("time_to_link_up_disable_to_sd") + "mse"
                                                                                                                "c"));
    fields.push_back(AmberField("time_to_link_up_disable_to_pd", getFieldStr("time_to_link_up_disable_to_pd") + "msec"));
    fields.push_back(AmberField("time_of_module_conf_done_up", getFieldStr("time_of_module_conf_done_up")));
    fields.push_back(AmberField("time_of_module_conf_done_down", getFieldStr("time_of_module_conf_done_down")));
    fields.push_back(AmberField("time_logical_init_to_active", timeLogicalInitToActive));
}

vector<AmberField> MlxlinkAmBerCollector::getLinkUpInfo()
{
    vector<AmberField> fields;

    try
    {
        if (!_isPortPCIE)
        {
            resetLocalParser(ACCESS_REG_PDDR);
            updateField("local_port", _localPort);
            updateField("page_select", PDDR_MODULE_LINK_UP_INFO_PAGE);
            sendRegister(ACCESS_REG_PDDR, MACCESS_REG_METHOD_GET);
            MlxlinkAmBerCollector::getModuleLinkUpInfoPage(fields);
        }
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get LinkUp information: %s", exc.what());
    }

    return fields;
}

string calculateBer(string berCoef, string berMagnitude)
{
    return (berCoef + "E-" + berMagnitude);
}

vector<AmberField> MlxlinkAmBerCollector::getLinkDownInfo()
{
    vector<AmberField> fields;

    try
    {
        string receivedTs1Opcode = NA_FIELD_VALUE;
        if (!_isPortPCIE)
        {
            sendLocalPrmReg(ACCESS_REG_PDDR, REG_GET, "local_port=%d,page_select=%d", _localPort,
                            PDDR_MODULE_LINK_DOWN_INFO_PAGE);

            fields.push_back(AmberField("down_blame", _mlxlinkMaps->_downBlame[getFieldValue("down_blame")]));
            fields.push_back(
              AmberField("local_reason_opcode", _mlxlinkMaps->_localReasonOpcode[getFieldValue("local_reason_"
                                                                                               "opcode")]));
            fields.push_back(
              AmberField("remote_reason_opcode", _mlxlinkMaps->_localReasonOpcode[getFieldValue("remote_reason_"
                                                                                                "opcode")]));
            fields.push_back(AmberField("e2e_reason_opcode", getFieldStr("e2e_reason_opcode")));
            receivedTs1Opcode = to_string(getLocalFieldValue("received_ts1_opcode"));
            fields.push_back(AmberField("time_to_link_down_to_disable",
                                        to_string(getLocalFieldValue("time_to_link_down_to_disable"))));
            fields.push_back(AmberField("time_to_link_down_to_rx_loss",
                                        to_string(getLocalFieldValue("time_to_link_down_to_rx_loss"))));
            fields.push_back(
              AmberField("num_of_raw_ber_alarms", to_string(getLocalFieldValue("num_of_raw_ber_alarms"))));
            fields.push_back(
              AmberField("num_of_symbol_ber_alarms", to_string(getLocalFieldValue("num_of_symbol_ber_alarms"))));
            fields.push_back(
              AmberField("num_of_eff_ber_alarms", to_string(getLocalFieldValue("num_of_eff_ber_alarms"))));

            fields.push_back(AmberField(
              "last_raw_ber", calculateBer(getFieldStr("last_raw_ber_coef"), getFieldStr("last_raw_ber_magnitude"))));
            fields.push_back(AmberField(
              "last_eff_ber", calculateBer(getFieldStr("last_eff_ber_coef"), getFieldStr("last_eff_ber_magnitude"))));
            fields.push_back(AmberField("last_symbol_ber", calculateBer(getFieldStr("last_symbol_ber_coef"),
                                                                        getFieldStr("last_symbol_ber_magnitude"))));
            fields.push_back(AmberField(
              "max_raw_ber", calculateBer(getFieldStr("max_raw_ber_coef"), getFieldStr("max_raw_ber_magnitude"))));
            fields.push_back(AmberField("max_effective_ber", calculateBer(getFieldStr("max_eff_ber_coef"),
                                                                          getFieldStr("max_eff_ber_magnitude"))));
            fields.push_back(AmberField("max_symbol_ber", calculateBer(getFieldStr("max_symbol_ber_coef"),
                                                                       getFieldStr("max_symbol_ber_magnitude"))));
            fields.push_back(AmberField(
              "min_raw_ber", calculateBer(getFieldStr("min_raw_ber_coef"), getFieldStr("min_raw_ber_magnitude"))));
            fields.push_back(AmberField("min_effective_ber", calculateBer(getFieldStr("min_eff_ber_coef"),
                                                                          getFieldStr("min_eff_ber_magnitude"))));
            fields.push_back(AmberField("min_symbol_ber", calculateBer(getFieldStr("min_symbol_ber_coef"),
                                                                       getFieldStr("min_symbol_ber_magnitude"))));
        }
        fields.push_back(AmberField("received_ts1_opcode", receivedTs1Opcode, _isPortIB));
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get LinkDown information: %s", exc.what());
    }

    return fields;
}

string MlxlinkAmBerCollector::getPrbsModeCap(u_int32_t modeSelector, u_int32_t capsMask)
{
    string modeCapStr = "";
    u_int32_t mask = 0;
    for (map<u_int32_t, string>::iterator it = _mlxlinkMaps->_prbsModesList.begin();
         it != _mlxlinkMaps->_prbsModesList.end();
         it++)
    {
        mask = PRBS31_CAP << it->first;
        if (capsMask & mask)
        {
            modeCapStr += it->second;
            if (modeSelector == PRBS_RX && mask == SQUARE_WAVEA_CAP)
            {
                // return SQUARE_WAVE without A for RX pattern
                modeCapStr = deleteLastChar(modeCapStr);
            }
            modeCapStr += ",";
        }
    }
    return deleteLastChar(modeCapStr);
}

bool MlxlinkAmBerCollector::isTestModeNvlinkModeB()
{
    // Only check Mode B for NVLink ports (Mode A or Mode B)
    if (!(_isNvlinkModeB || _isNvlinkModeA))
    {
        return false;
    }

    try
    {
        // Check if Mode B by reading lane_rate_oper from lane 0
        resetLocalParser(ACCESS_REG_PPRT);
        updateField("local_port", _localPort);
        updateField("lane", 0);
        updateField("pnat", _pnat);
        sendRegister(ACCESS_REG_PPRT, MACCESS_REG_METHOD_GET);

        return isPrbsLaneRateModeB(getFieldValue("lane_rate_oper"));
    }
    catch (...)
    {
        return false;
    }
}

void MlxlinkAmBerCollector::getTestModePrpsInfo(const string& prbsReg,
                                                vector<vector<string>>& params,
                                                bool isNvlinkTestModeB)
{
    string laneRateStr = "lane_rate_admin";
    if (prbsReg == ACCESS_REG_PPRT)
    {
        laneRateStr = "lane_rate_oper";
    }

    for (u_int32_t lane = 0; lane < _numOfLanes; lane++)
    {
        resetLocalParser(prbsReg);
        updateField("local_port", _localPort);
        updateField("lane", lane);
        updateField("pnat", _pnat);
        if (isNvlinkTestModeB)
        {
            updateField("mode_b_idx", (u_int32_t)PRBS_MODE_B_MODE_B);
        }
        sendRegister(prbsReg, MACCESS_REG_METHOD_GET);

        if (prbsReg == ACCESS_REG_PPRT)
        {
            params[PRBS_PARAMS_RX_TUNING_STATUS][lane] =
              getStrByValue(getFieldValue("prbs_rx_tuning_status"), _mlxlinkMaps->_prbsRxTuningStatus);
            params[PRBS_PARAMS_LOCK_STATUS][lane] =
              getStrByValue(getFieldValue("prbs_lock_status"), _mlxlinkMaps->_prbsLockStatus);
        }
        params[PRBS_PARAMS_E][lane] = getStrByValue(getFieldValue("e"), _mlxlinkMaps->_prbsEStatus);
        params[PRBS_PARAMS_P][lane] = getStrByValue(getFieldValue("p"), _mlxlinkMaps->_prbsPStatus);
        params[PRBS_PARAMS_MODES_CAP][lane] = getPrbsModeCap(PRBS_TX, getFieldValue("prbs_modes_cap"));
        params[PRBS_PARAMS_MODE_ADMIN][lane] =
          getStrByValue(getFieldValue("prbs_mode_admin"), _mlxlinkMaps->_prbsModesList);
        params[PRBS_PARAMS_MODULATION][lane] =
          getStrByValue(getFieldValue("modulation"), _mlxlinkMaps->_prbsModulation);
        u_int32_t laneRateCapVal = getFieldValue("lane_rate_cap");
        u_int32_t laneRateCapExtVal = 0;
        try
        {
            laneRateCapExtVal = getFieldValue("lane_rate_cap_ext");
        }
        catch (...)
        {
        }
        params[PRBS_PARAMS_LANE_RATE_CAP][lane] = mergePrbsLaneRateCapStrings(
          laneRateCapVal, laneRateCapExtVal, _mlxlinkMaps->_prbsLaneRateCap, _mlxlinkMaps->_prbsLaneRateCapExt);
        params[PRBS_PARAMS_LANE_RATE_ADMIN][lane] =
          getStrByValue(getFieldValue(laneRateStr), _mlxlinkMaps->_prbsLaneRateList);
    }
}

vector<AmberField> MlxlinkAmBerCollector::getTestModeInfo()
{
    vector<AmberField> fields;
    try
    {
        vector<vector<string>> pprtParams(PRBS_PARAMS_LAST, vector<string>(_maxLanes, ""));
        vector<vector<string>> ppttParams(PRBS_PARAMS_LAST, vector<string>(_maxLanes, ""));
        _isNvlinkTestModeBOper = false;
        if (_isNvlinkModeB || _isNvlinkModeA)
        {
            _isNvlinkTestModeBOper = isTestModeNvlinkModeB();
        }
        getTestModePrpsInfo(ACCESS_REG_PPRT, pprtParams, _isNvlinkTestModeBOper);
        getTestModePrpsInfo(ACCESS_REG_PPTT, ppttParams, _isNvlinkTestModeBOper);

        fillParamsToFields("prbs_rx_tuning_status", pprtParams[PRBS_PARAMS_RX_TUNING_STATUS], fields);
        fillParamsToFields("prbs_rx_lock_status", pprtParams[PRBS_PARAMS_LOCK_STATUS], fields);
        fillParamsToFields("prbs_rx_enable", pprtParams[PRBS_PARAMS_E], fields);
        fillParamsToFields("prbs_rx_polarity", pprtParams[PRBS_PARAMS_P], fields);
        fillParamsToFields("prbs_rx_modes_cap", pprtParams[PRBS_PARAMS_MODES_CAP], fields);
        fillParamsToFields("prbs_rx_mode_admin", pprtParams[PRBS_PARAMS_MODE_ADMIN], fields);
        fillParamsToFields("prbs_rx_modulation", pprtParams[PRBS_PARAMS_MODULATION], fields);
        fillParamsToFields("prbs_rx_lane_rate_cap", pprtParams[PRBS_PARAMS_LANE_RATE_CAP], fields);
        fillParamsToFields("prbs_rx_lane_rate_admin", pprtParams[PRBS_PARAMS_LANE_RATE_ADMIN], fields);

        fillParamsToFields("prbs_tx_enable", ppttParams[PRBS_PARAMS_E], fields);
        fillParamsToFields("prbs_tx_polarity", ppttParams[PRBS_PARAMS_P], fields);
        fillParamsToFields("prbs_tx_modes_cap", ppttParams[PRBS_PARAMS_MODES_CAP], fields);
        fillParamsToFields("prbs_tx_mode_admin", ppttParams[PRBS_PARAMS_MODE_ADMIN], fields);
        fillParamsToFields("prbs_tx_modulation", ppttParams[PRBS_PARAMS_MODULATION], fields);
        fillParamsToFields("prbs_tx_lane_rate_cap", ppttParams[PRBS_PARAMS_LANE_RATE_CAP], fields);
        fillParamsToFields("prbs_tx_lane_rate_admin", ppttParams[PRBS_PARAMS_LANE_RATE_ADMIN], fields);
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get Test Mode information: %s", exc.what());
    }

    return fields;
}

void MlxlinkAmBerCollector::getTestModeModulePMPT(vector<AmberField>& fields, string moduleSide, ModuleAccess_t mode)
{
    resetLocalParser(ACCESS_REG_PMPT);
    updateField("module", _moduleIndex);
    updateField("slot_index", _slotIndex);
    updateField("host_media", moduleSide == "host");
    updateField("ch_ge", (u_int32_t)mode);
    sendRegister(ACCESS_REG_PMPT, MACCESS_REG_METHOD_GET);

    string modeStr = mode == MODULE_PRBS_ACCESS_GEN ? "generator" : "checker";

    fields.push_back(AmberField("prbs_" + modeStr + "_pattern_cap_" + moduleSide,
                                getPrbsModeCap(PRBS_RX, getFieldValue("prbs_modes_cap"))));
    fields.push_back(AmberField("prbs_" + modeStr + "_pattern_admin_" + moduleSide,
                                getStrByValue(getFieldValue("prbs_mode_admin"), _mlxlinkMaps->_prbsModesList)));
    fields.push_back(AmberField("prbs_" + modeStr + "_msb_lsb_swap_" + moduleSide,
                                getStrByValue(getFieldValue("swap_admin"), _mlxlinkMaps->_modulePrbsSwapAdmin)));
    fields.push_back(AmberField("prbs_" + modeStr + "_polarity_" + moduleSide,
                                getStrByValue(getFieldValue("invt_admin"), _mlxlinkMaps->_modulePrbsInvAdmin)));
    fields.push_back(AmberField("prbs_" + modeStr + "_modulation_" + moduleSide,
                                getStrByValue(getFieldValue("modulation"), _mlxlinkMaps->_modulePrbsModulation)));
    fields.push_back(AmberField("prbs_" + modeStr + "_lane_rate_cap_" + moduleSide,
                                getStrByMask(getFieldValue("lane_rate_cap"), _mlxlinkMaps->_modulePrbsRateCapToStr)));
    fields.push_back(AmberField("prbs_" + modeStr + "_lane_rate_admin_" + moduleSide,
                                getStrByValue(getFieldValue("lane_rate_admin"), _mlxlinkMaps->_modulePrbsRateCapToStr)));
}

void MlxlinkAmBerCollector::getTestModeModulePMPD(vector<AmberField>& fields, string moduleSide)
{
    vector<vector<string>> pmpdParams(PMPD_PARAM_LAST, vector<string>(_maxLanes, ""));

    for (u_int32_t lane = 0; lane < _maxLanes; lane++)
    {
        resetLocalParser(ACCESS_REG_PMPD);
        updateField("module", _moduleIndex);
        updateField("slot_index", _slotIndex);
        updateField("host_media", moduleSide == "host");
        updateField("lane", lane);
        sendRegister(ACCESS_REG_PMPD, MACCESS_REG_METHOD_GET);

        pmpdParams[PMPD_PARAM_STATUS][lane] = getStrByValue(getFieldValue("status"), _mlxlinkMaps->_modulePMPDStatus);
        pmpdParams[PMPD_PARAM_PRBS_BITS][lane] =
          to_string(add32BitTo64(getFieldValue("prbs_bits_high"), getFieldValue("prbs_bits_low")));
        pmpdParams[PMPD_PARAM_PRBS_ERRORS][lane] =
          to_string(add32BitTo64(getFieldValue("prbs_errors_high"), getFieldValue("prbs_errors_low")));
        pmpdParams[PMPD_PARAM_SNR][lane] = getFieldStr("measured_snr") + "dB";
        pmpdParams[PMPD_PARAM_BER][lane] = getFieldStr("ber_coef") + "E-" + getFieldStr("ber_magnitude");
    }

    fillParamsToFields("prbs_checker_status_" + moduleSide, pmpdParams[PMPD_PARAM_STATUS], fields);
    fillParamsToFields("prbs_checker_bits_" + moduleSide, pmpdParams[PMPD_PARAM_PRBS_BITS], fields);
    fillParamsToFields("prbs_checker_errors_" + moduleSide, pmpdParams[PMPD_PARAM_PRBS_ERRORS], fields);
    fillParamsToFields("prbs_checker_snr_" + moduleSide, pmpdParams[PMPD_PARAM_SNR], fields);
    fillParamsToFields("prbs_checker_ber_" + moduleSide, pmpdParams[PMPD_PARAM_BER], fields);
}

vector<AmberField> MlxlinkAmBerCollector::getTestModeModuleInfo()
{
    vector<AmberField> fields;

    try
    {
        fields.push_back(AmberField("prbs_status_host", getStrByValue(_moduleHostSt, _mlxlinkMaps->_modulePrbsSt)));
        getTestModeModulePMPT(fields, "host", MODULE_PRBS_ACCESS_CH);
        getTestModeModulePMPT(fields, "host", MODULE_PRBS_ACCESS_GEN);
        getTestModeModulePMPD(fields, "host");

        fields.push_back(AmberField("prbs_status_media", getStrByValue(_moduleMediaSt, _mlxlinkMaps->_modulePrbsSt)));
        getTestModeModulePMPT(fields, "media", MODULE_PRBS_ACCESS_CH);
        getTestModeModulePMPT(fields, "media", MODULE_PRBS_ACCESS_GEN);
        getTestModeModulePMPD(fields, "media");
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get Test Mode Module information: %s", exc.what());
    }

    return fields;
}

vector<AmberField> MlxlinkAmBerCollector::getPhyDebugInfo()
{
    vector<AmberField> fields;

    try
    {
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get Phy Debug information: %s", exc.what());
    }

    return fields;
}

void MlxlinkAmBerCollector::getPemiSnr(vector<AmberField>& fields, bool isGroupSupported)
{
    if (!isGroupSupported)
    {
        AmberField::_dataValid = false;
    }

    u_int32_t cacheKey = 0;
    bool useCache = createPemiCacheKey(cacheKey, PEMI_GROUP_SEL_SNR_SAMPLES);
    sendLocalPrmRegCached(ACCESS_REG_PEMI, REG_GET, useCache, cacheKey, "local_port=%d,page_select=%d", _localPort,
                          PEMI_GROUP_SEL_SNR_SAMPLES);

    pushModulePerLaneField(fields, "snr_media_lane", 256, "");
    pushModulePerLaneField(fields, "snr_host_lane", 256, "");

    AmberField::_dataValid = true;
}

void MlxlinkAmBerCollector::getPemiLaserMonitors(vector<AmberField>& fields, bool isGroupSupported)
{
    if (!isGroupSupported)
    {
        AmberField::_dataValid = false;
    }
    string iccMonitor = NA_FIELD_VALUE, elsPowerConsumption = NA_FIELD_VALUE;
    u_int32_t cacheKey = 0;
    bool useCache;

    useCache = createPemiCacheKey(cacheKey, PEMI_GROUP_SEL_LASER_MONITORS_SAMPLES);
    sendLocalPrmRegCached(ACCESS_REG_PEMI, REG_GET, useCache, cacheKey, "local_port=%d,page_select=%d", _localPort,
                          PEMI_GROUP_SEL_LASER_MONITORS_SAMPLES);
    pushModulePerLaneField(fields, "laser_frequency_error_lane", 1, "");

    MODULE_IND_TYPE moduleIndexType = _isPortIB ? MODULE_IND_TYPE_ELS : MODULE_IND_TYPE_DEFAULT_CPO;

    if (_isPortIB)
    {
        useCache = createPemiCacheKey(cacheKey, PEMI_GROUP_SEL_LASER_MONITORS_SAMPLES, MODULE_IND_TYPE_ELS);
        sendLocalPrmRegCached(ACCESS_REG_PEMI, REG_GET, useCache, cacheKey,
                              "local_port=%d,page_select=%d,module_ind_type=%d", _localPort,
                              PEMI_GROUP_SEL_LASER_MONITORS_SAMPLES, MODULE_IND_TYPE_ELS);
        pushModulePerLaneField(fields, "cooled_laser_temperature_lane", 1, "", "", 1.0,
                               "els_cooled_laser_temperature_lane");
    }

    useCache = createPemiCacheKey(cacheKey, PEMI_GROUP_SEL_LASER_MONITORS_SAMPLES);
    sendLocalPrmRegCached(ACCESS_REG_PEMI, REG_GET, useCache, cacheKey,
                          "local_port=%d,page_select=%d,module_ind_type=%d", _localPort,
                          PEMI_GROUP_SEL_LASER_MONITORS_SAMPLES, MODULE_IND_TYPE_DEFAULT_CPO);
    if (!_isPortIB)
    {
        pushModulePerLaneField(fields, "cooled_laser_temperature_lane", 1, "", "", 1.0,
                               "oe_cooled_laser_temperature_lane");
    }
    pushOpticalChannelTemperatureFields(fields);

    if (_isCpo)
    {
        pushModulePerLaneField(fields, "laser_age_lane", 1, "");
        pushModulePerLaneField(fields, "els_input_power_lane", 1, "");
        pushModulePerLaneField(fields, "tec_current_laser", 1, "");

        u_int32_t groupCapMask = getLocalFieldValue("group_cap_mask");

        if (!(groupCapMask & PEMI_GROUP_CAP_LASER_SOURCE_MODULE_ESSENTIAL))
        {
            AmberField::_dataValid = false;
        }

        useCache = createPemiCacheKey(cacheKey, PEMI_GROUP_SEL_LASER_SOURCE_MODULE_ESSENTIAL_SAMPLES, moduleIndexType);
        sendLocalPrmRegCached(ACCESS_REG_PEMI, REG_GET, useCache, cacheKey,
                              "local_port=%d,page_select=%d,module_ind_type=%d", _localPort,
                              PEMI_GROUP_SEL_LASER_SOURCE_MODULE_ESSENTIAL_SAMPLES, moduleIndexType);
        pushModulePerLaneField(fields, "opt_power_monitor", 1, "");
        iccMonitor = getLocalFieldStr("icc_monitor");
        pushModulePerLaneField(fields, "bias_current_monitor", 1, "");
        pushModulePerLaneField(fields, "voltage_monitor", 1, "");
        pushModulePerLaneField(fields, "opt_power_setpoint", 1, "");

        useCache = createPemiCacheKey(cacheKey, PEMI_GROUP_SEL_LASER_SOURCE_MODULE_ADVANCED_SAMPLES, moduleIndexType);
        sendLocalPrmRegCached(ACCESS_REG_PEMI, REG_GET, useCache, cacheKey,
                              "local_port=%d,page_select=%d,module_ind_type=%d", _localPort,
                              PEMI_GROUP_SEL_LASER_SOURCE_MODULE_ADVANCED_SAMPLES, moduleIndexType);
        pushModulePerLaneField(fields, "laser_mpd_lane", 1, "");
        pushModulePerLaneField(fields, "tec_voltage_laser", 1, "");
        pushModulePerLaneField(fields, "health_value_tec", 1, "");
        pushModulePerLaneField(fields, "health_value_laser", 1, "");
        elsPowerConsumption = getLocalFieldStr("power_consumption");
    }
    fields.push_back(AmberField("icc_monitor", iccMonitor));
    fields.push_back(AmberField("els_power_consumption", elsPowerConsumption));
}

void MlxlinkAmBerCollector::getPemiModuleStatus(vector<AmberField>& fields, bool isGroupSupported)
{
    if (!isGroupSupported)
    {
        AmberField::_dataValid = false;
    }
    string moduleSt = NA_FIELD_VALUE, oeTemp = NA_FIELD_VALUE, elsTemp = NA_FIELD_VALUE,
           laserSourceTs1Temp = NA_FIELD_VALUE;
    u_int32_t cacheKey = 0;
    bool useCache = createPemiCacheKey(cacheKey, PEMI_GROUP_SEL_MODULE_STATUS_SAMPLES);
    sendLocalPrmRegCached(ACCESS_REG_PEMI, REG_GET, useCache, cacheKey, "local_port=%d,page_select=%d", _localPort,
                          PEMI_GROUP_SEL_MODULE_STATUS_SAMPLES);

    fields.push_back(AmberField("voltage_pemi", to_string((getLocalFieldValue("voltage") / 10.0))));

    if (_isCmisCable)
    {
        moduleSt = _mlxlinkMaps->_cimsModuleSt[getFieldValue("module_st")];
    }
    fields.push_back(AmberField("module_st_pemi", moduleSt));

    pushModulePerLaneField(fields, "rx_power_lane", 1, "", "_pemi");
    pushModulePerLaneField(fields, "tx_power_lane", 1, "", "_pemi");
    pushModulePerLaneField(fields, "tx_bias_lane", 500, "", "_pemi");

    pushModuleDpPerLane(fields, "dp_st_lane", "_pemi");

    if (_isCpo)
    {
        MODULE_IND_TYPE moduleIndType = _isPortIB ? MODULE_IND_TYPE_ELS : MODULE_IND_TYPE_DEFAULT_CPO;
        oeTemp = to_string((getLocalFieldValue("temperature")));
        useCache = createPemiCacheKey(cacheKey, PEMI_GROUP_SEL_MODULE_STATUS_SAMPLES, moduleIndType);
        sendLocalPrmRegCached(ACCESS_REG_PEMI, REG_GET, useCache, cacheKey,
                              "local_port=%d,page_select=%d,module_ind_type=%d", _localPort,
                              PEMI_GROUP_SEL_MODULE_STATUS_SAMPLES, moduleIndType);
        elsTemp = _isPortIB ? to_string((getLocalFieldValue("temperature"))) :
                              to_string((getLocalFieldValue("laser_source_temperature")));

        if (_isPortETH)
        {
            laserSourceTs1Temp = to_string((getLocalFieldValue("laser_source_temperature")));
        }
    }
    fields.push_back(AmberField("oe_ts1_temperature", oeTemp));
    fields.push_back(AmberField("els_ts1_temperature", elsTemp));
    fields.push_back(AmberField("laser_source_ts1_temperature", laserSourceTs1Temp));

    AmberField::_dataValid = true;
}

void MlxlinkAmBerCollector::getPemiPreFecBer(vector<AmberField>& fields, bool isGroupSupported)
{
    if (!isGroupSupported)
    {
        AmberField::_dataValid = false;
    }

    u_int32_t cacheKey = 0;
    bool useCache = createPemiCacheKey(cacheKey, PEMI_GROUP_SEL_PRE_FEC_BER_SAMPLES);
    sendLocalPrmRegCached(ACCESS_REG_PEMI, REG_GET, useCache, cacheKey, "local_port=%d,page_select=%d", _localPort,
                          PEMI_GROUP_SEL_PRE_FEC_BER_SAMPLES);

    fields.push_back(AmberField("pre_fec_ber_min_media", getLocalFieldStr("pre_fec_ber_min_media")));
    fields.push_back(AmberField("pre_fec_ber_min_host", getLocalFieldStr("pre_fec_ber_min_host")));
    fields.push_back(AmberField("pre_fec_ber_max_media", getLocalFieldStr("pre_fec_ber_max_media")));
    fields.push_back(AmberField("pre_fec_ber_max_host", getLocalFieldStr("pre_fec_ber_max_host")));
    fields.push_back(AmberField("pre_fec_ber_avg_media", getLocalFieldStr("pre_fec_ber_avg_media")));
    fields.push_back(AmberField("pre_fec_ber_avg_host", getLocalFieldStr("pre_fec_ber_avg_host")));
    fields.push_back(AmberField("pre_fec_ber_val_media", getLocalFieldStr("pre_fec_ber_val_media")));
    fields.push_back(AmberField("pre_fec_ber_val_host", getLocalFieldStr("pre_fec_ber_val_host")));

    useCache = createPemiCacheKey(cacheKey, PEMI_GROUP_SEL_PRE_FEC_BER_PROP);
    sendLocalPrmRegCached(ACCESS_REG_PEMI, REG_GET, useCache, cacheKey, "local_port=%d,page_select=%d", _localPort,
                          PEMI_GROUP_SEL_PRE_FEC_BER_PROP);

    fields.push_back(AmberField("pre_fec_ber_cap", getLocalFieldStr("pre_fec_ber_cap")));

    AmberField::_dataValid = true;
}

void MlxlinkAmBerCollector::getPemiOpticalEngineTelemetry(vector<AmberField>& fields, bool isGroupSupported)
{
    AmberField::_dataValid = true;
    if (!isGroupSupported)
    {
        AmberField::_dataValid = false;
    }
    u_int32_t cacheKey = 0;
    bool useCache = createPemiCacheKey(cacheKey, PEMI_GROUP_SEL_OPTICAL_ENGINE_TELEMETRY_PARAMETERS_SAMPLES);
    sendLocalPrmRegCached(ACCESS_REG_PEMI, REG_GET, useCache, cacheKey, "local_port=%d,page_select=%d", _localPort,
                          PEMI_GROUP_SEL_OPTICAL_ENGINE_TELEMETRY_PARAMETERS_SAMPLES);

    for (char letter = 'a'; letter <= 'r'; letter++)
    {
        string fieldName = string(1, letter) + "_parameter_lane";
        pushModulePerLaneField(fields, fieldName, 1, "", "");
    }

    AmberField::_dataValid = true;
}

void MlxlinkAmBerCollector::getMTMGFields(vector<AmberField>& fields)
{
    string thr1 = NA_FIELD_VALUE;
    string thr2 = NA_FIELD_VALUE;
    string thr3 = NA_FIELD_VALUE;
    string thr4 = NA_FIELD_VALUE;

    try
    {
        sendPrmReg(ACCESS_REG_MTMG, REG_GET);

        thr1 = getLocalFieldStr("threshold_1");
        thr2 = getLocalFieldStr("threshold_2");
        thr3 = getLocalFieldStr("threshold_3");
        thr4 = getLocalFieldStr("threshold_4");
    }
    catch (...)
    {
    }

    fields.push_back(AmberField("temp_threshold_1", thr1));
    fields.push_back(AmberField("temp_threshold_2", thr2));
    fields.push_back(AmberField("temp_threshold_3", thr3));
    fields.push_back(AmberField("temp_threshold_4", thr4));
}

void MlxlinkAmBerCollector::getMTMRFields(vector<AmberField>& fields)
{
    sendLocalPrmReg(ACCESS_REG_MTMR, REG_GET, "module=%d", _moduleIndex);

    fields.push_back(AmberField("temp_thr_1_counter", getLocalFieldStr("thr_1_cnt")));
    fields.push_back(AmberField("temp_thr_2_counter", getLocalFieldStr("thr_2_cnt")));
    fields.push_back(AmberField("temp_thr_3_counter", getLocalFieldStr("thr_3_cnt")));
    fields.push_back(AmberField("temp_thr_4_counter", getLocalFieldStr("thr_4_cnt")));
    fields.push_back(AmberField("abs_max_temp_change", getLocalFieldStr("abs_max_temp_change")));
}

void MlxlinkAmBerCollector::pushOpticalChannelTemperatureFields(vector<AmberField>& fields)
{
    fields.push_back(AmberField("optical_channel0_temperature", getLocalFieldStr("optical_channel0_temperature")));
    fields.push_back(AmberField("optical_channel1_temperature", getLocalFieldStr("optical_channel1_temperature")));
    fields.push_back(AmberField("optical_channel2_temperature", getLocalFieldStr("optical_channel2_temperature")));
    fields.push_back(AmberField("optical_channel3_temperature", getLocalFieldStr("optical_channel3_temperature")));
    fields.push_back(AmberField("optical_channel4_temperature", getLocalFieldStr("optical_channel4_temperature")));
    fields.push_back(AmberField("optical_channel5_temperature", getLocalFieldStr("optical_channel5_temperature")));
    fields.push_back(AmberField("optical_channel6_temperature", getLocalFieldStr("optical_channel6_temperature")));
    fields.push_back(AmberField("optical_channel7_temperature", getLocalFieldStr("optical_channel7_temperature")));
}

vector<AmberField> MlxlinkAmBerCollector::getExtModuleStatus()
{
    vector<AmberField> fields;

    try
    {
        if (!_isPortPCIE)
        {
            u_int32_t cacheKey = 0;
            bool useCache = createPemiCacheKey(cacheKey, PEMI_GROUP_SEL_SNR_SAMPLES);
            sendLocalPrmRegCached(ACCESS_REG_PEMI, REG_GET, useCache, cacheKey, "local_port=%d,page_select=%d",
                                  _localPort, PEMI_GROUP_SEL_SNR_SAMPLES);

            u_int32_t groupCapMask = getLocalFieldValue("group_cap_mask");

            getPemiSnr(fields, true); // Change to groupCapMask & PEMI_GROUP_CAP_SNR when become supported
            getPemiModuleStatus(fields, groupCapMask & PEMI_GROUP_CAP_MODULE_STATUS);
            getPemiLaserMonitors(fields, groupCapMask & PEMI_GROUP_CAP_LASER_MONITORS);
            getPemiPreFecBer(fields, groupCapMask & PEMI_GROUP_CAP_PRE_FEC_BER);
            getPemiOpticalEngineTelemetry(fields, groupCapMask & PEMI_GROUP_CAP_OPTICAL_ENGINE_TELEMETRY_PARAMETERS);

            getMTMGFields(fields);
            getMTMRFields(fields);
        }
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get Extended Module information: %s", exc.what());
    }

    return fields;
}

vector<AmberField> MlxlinkAmBerCollector::getRecoveryCounters()
{
    vector<AmberField> fields;

    try
    {
        string operRecoveryStr = NA_FIELD_VALUE, successfulRecoveryEvents = NA_FIELD_VALUE;
        string unintentionalLinkDownEvents = NA_FIELD_VALUE;
        string intentionalLinkDownEvents = NA_FIELD_VALUE;
        string timeInLastHostLogicalRecovery = NA_FIELD_VALUE;
        string timeInLastHostSerdesFeqRecovery = NA_FIELD_VALUE;
        string timeInLastModuleTxDisableRecovery = NA_FIELD_VALUE;
        string timeInLastModuleDatapathFullToggleRecovery = NA_FIELD_VALUE;
        string totalTimeInHostLogicalRecovery = NA_FIELD_VALUE;
        string totalTimeInHostSerdesFeqRecovery = NA_FIELD_VALUE;
        string totalTimeInModuleDatapathFullToggleRecovery = NA_FIELD_VALUE;
        string hostLogicalRecoveryCount = NA_FIELD_VALUE;
        string hostSerdesFeqRecoveryCount = NA_FIELD_VALUE;
        string moduleTxDisableRecoveryCount = NA_FIELD_VALUE;
        string moduleDatapathFullToggleRecoveryCount = NA_FIELD_VALUE;
        string hostLogicalSuccesfulRecoveryCount = NA_FIELD_VALUE;
        string hostSerdesFeqSuccesfulRecoveryCount = NA_FIELD_VALUE;
        string moduleTxDisableSuccesfulRecoveryCount = NA_FIELD_VALUE;
        string moduleDatapathFullToggleSuccesfulRecoveryCount = NA_FIELD_VALUE;
        string timeSinceLastRecovery = NA_FIELD_VALUE;
        string lastHostLogicalRecoveryAttemptsCount = NA_FIELD_VALUE;
        string lastHostSerdesFeqAttemptsCount = NA_FIELD_VALUE;
        string timeBetweenLast2Recoveries = NA_FIELD_VALUE;
        string rsFecUncorrectableDuringRecovery = NA_FIELD_VALUE;
        string totalRsFecUncorrectableDuringRecovery = NA_FIELD_VALUE;
        string lastSuccessfulyRecoveryStepAttempts = NA_FIELD_VALUE;
        string totalSuccessfulRecoveryTime = NA_FIELD_VALUE;
        string lastSuccessfulRecoveryTime = NA_FIELD_VALUE;
        string waitForModuleTime = NA_FIELD_VALUE;
        string timeInLastStep1 = NA_FIELD_VALUE;
        string timeInLastStep2 = NA_FIELD_VALUE;
        string totalTimeInStep1 = NA_FIELD_VALUE;
        string totalTimeInStep2 = NA_FIELD_VALUE;
        string totalStep1Count = NA_FIELD_VALUE;
        string totalStep2Count = NA_FIELD_VALUE;
        string excessiveRecoveriesEventsSinceLinkUp = NA_FIELD_VALUE;
        string excessiveRecoveriesEventsSinceDeviceReset = NA_FIELD_VALUE;

        if (!_isPortPCIE)
        {
            resetLocalParser(ACCESS_REG_PPRM);
            updateField("local_port", _localPort);
            updateField("pnat", _pnat);
            sendRegister(ACCESS_REG_PPRM, MACCESS_REG_METHOD_GET);

            operRecoveryStr = _mlxlinkMaps->_pprmOperRecovery[getFieldValue("oper_recovery")];

            resetLocalParser(ACCESS_REG_PPCNT);
            updateField("local_port", _localPort);
            updateField("grp", PPCNT_PHYSICAL_LAYER_RECOVERY_COUNTERS);
            updateField("lp_gl", (u_int32_t)(_localPort == 255));
            sendRegister(ACCESS_REG_PPCNT, MACCESS_REG_METHOD_GET);

            try
            {
                successfulRecoveryEvents = to_string(getLocalFieldValue("total_successful_recovery_events"));
            }
            catch (const std::exception& exc)
            {
                successfulRecoveryEvents = to_string(getLocalFieldValue("successful_recovery_events"));
            }

            unintentionalLinkDownEvents = to_string(getLocalFieldValue("unintentional_link_down_events"));
            intentionalLinkDownEvents = to_string(getLocalFieldValue("intentional_link_down_events"));
            timeInLastHostLogicalRecovery = to_string(getLocalFieldValue("time_in_last_host_logical_recovery"));
            timeInLastHostSerdesFeqRecovery = to_string(getLocalFieldValue("time_in_last_host_serdes_feq_recovery"));
            timeInLastModuleTxDisableRecovery =
              to_string(getLocalFieldValue("time_in_last_module_tx_disable_recovery"));
            timeInLastModuleDatapathFullToggleRecovery =
              to_string(getLocalFieldValue("time_in_last_module_datapath_full_toggle_recovery"));
            totalTimeInHostLogicalRecovery = to_string(getLocalFieldValue("total_time_in_host_logical_recovery"));
            totalTimeInHostSerdesFeqRecovery = to_string(getLocalFieldValue("total_time_in_host_serdes_feq_recovery"));
            totalTimeInModuleDatapathFullToggleRecovery =
              to_string(getLocalFieldValue("total_time_in_module_datapath_full_toggle_recovery"));
            hostLogicalRecoveryCount = to_string(getLocalFieldValue("host_logical_recovery_count"));
            hostSerdesFeqRecoveryCount = to_string(getLocalFieldValue("host_serdes_feq_recovery_count"));
            moduleTxDisableRecoveryCount = to_string(getLocalFieldValue("module_tx_disable_recovery_count"));
            moduleDatapathFullToggleRecoveryCount =
              to_string(getLocalFieldValue("module_datapath_full_toggle_recovery_count"));
            hostLogicalSuccesfulRecoveryCount = to_string(getLocalFieldValue("host_logical_succesful_recovery_count"));
            hostSerdesFeqSuccesfulRecoveryCount =
              to_string(getLocalFieldValue("host_serdes_feq_succesful_recovery_count"));
            moduleTxDisableSuccesfulRecoveryCount =
              to_string(getLocalFieldValue("module_tx_disable_succesful_recovery_count"));
            moduleDatapathFullToggleSuccesfulRecoveryCount =
              to_string(getLocalFieldValue("module_datapath_full_toggle_succesful_recovery_count"));
            timeSinceLastRecovery = to_string(getLocalFieldValue("time_since_last_recovery"));
            lastHostLogicalRecoveryAttemptsCount =
              to_string(getLocalFieldValue("last_host_logical_recovery_attempts_count"));
            lastHostSerdesFeqAttemptsCount = to_string(getLocalFieldValue("last_host_serdes_feq_attempts_count"));
            timeBetweenLast2Recoveries = to_string(getLocalFieldValue("time_between_last_2_recoveries"));
            rsFecUncorrectableDuringRecovery =
              to_string(add32BitTo64(getLocalFieldValue("last_rs_fec_uncorrectable_during_recovery_high"),
                                     getLocalFieldValue("last_rs_fec_uncorrectable_during_recovery_low")));
            if (_isPortIB)
            {
                totalRsFecUncorrectableDuringRecovery =
                to_string(add32BitTo64(getLocalFieldValue("total_rs_fec_uncorrectable_during_recovery_high"),
                                        getLocalFieldValue("total_rs_fec_uncorrectable_during_recovery_low")));
                lastSuccessfulyRecoveryStepAttempts =
                to_string(getLocalFieldValue("last_successful_recovery_step_attempts"));
                totalSuccessfulRecoveryTime = to_string(getLocalFieldValue("total_successful_recovery_time"));
                lastSuccessfulRecoveryTime = to_string(getLocalFieldValue("last_successful_recovery_time"));
                waitForModuleTime = to_string(getLocalFieldValue("wait_for_module_time"));
                timeInLastStep1 = to_string(getLocalFieldValue("time_in_last_step1"));
                timeInLastStep2 = to_string(getLocalFieldValue("time_in_last_step2"));
                totalTimeInStep1 = to_string(getLocalFieldValue("total_time_in_step1"));
                totalTimeInStep2 = to_string(getLocalFieldValue("total_time_in_step2"));
                totalStep1Count = to_string(getLocalFieldValue("total_step1_count"));
                totalStep2Count = to_string(getLocalFieldValue("total_step2_count"));
                excessiveRecoveriesEventsSinceLinkUp =
                  to_string(getLocalFieldValue("excessive_recoveries_events_since_link_up"));
                excessiveRecoveriesEventsSinceDeviceReset =
                  to_string(getLocalFieldValue("excessive_recoveries_events_since_device_reset"));
            }
        }
        fields.push_back(AmberField("operational_recovery", operRecoveryStr));
        fields.push_back(AmberField("total_successful_recovery_events", successfulRecoveryEvents));
        fields.push_back(AmberField("unintentional_link_down_events", unintentionalLinkDownEvents));
        fields.push_back(AmberField("intentional_link_down_events", intentionalLinkDownEvents));
        fields.push_back(AmberField("time_in_last_host_logical_recovery", timeInLastHostLogicalRecovery));
        fields.push_back(AmberField("time_in_last_host_serdes_feq_recovery", timeInLastHostSerdesFeqRecovery));
        fields.push_back(AmberField("time_in_last_module_tx_disable_recovery", timeInLastModuleTxDisableRecovery));
        fields.push_back(
          AmberField("time_in_last_module_datapath_full_toggle_recovery", timeInLastModuleDatapathFullToggleRecovery));
        fields.push_back(AmberField("total_time_in_host_logical_recovery", totalTimeInHostLogicalRecovery));
        fields.push_back(AmberField("total_time_in_host_serdes_feq_recovery", totalTimeInHostSerdesFeqRecovery));
        fields.push_back(AmberField("total_time_in_module_datapath_full_toggle_recovery",
                                    totalTimeInModuleDatapathFullToggleRecovery));
        fields.push_back(AmberField("total_host_logical_recovery_count", hostLogicalRecoveryCount));
        fields.push_back(AmberField("total_host_serdes_feq_recovery_count", hostSerdesFeqRecoveryCount));
        fields.push_back(AmberField("total_module_tx_disable_recovery_count", moduleTxDisableRecoveryCount));
        fields.push_back(
          AmberField("total_module_datapath_full_toggle_recovery_count", moduleDatapathFullToggleRecoveryCount));
        fields.push_back(AmberField("total_host_logical_succesful_recovery_count", hostLogicalSuccesfulRecoveryCount));
        fields.push_back(
          AmberField("total_host_serdes_feq_succesful_recovery_count", hostSerdesFeqSuccesfulRecoveryCount));
        fields.push_back(
          AmberField("total_module_tx_disable_succesful_recovery_count", moduleTxDisableSuccesfulRecoveryCount));
        fields.push_back(AmberField("total_module_datapath_full_toggle_succesful_recovery_count",
                                    moduleDatapathFullToggleSuccesfulRecoveryCount));
        fields.push_back(AmberField("time_since_last_recovery", timeSinceLastRecovery));
        fields.push_back(AmberField("last_host_logical_recovery_attempts_count", lastHostLogicalRecoveryAttemptsCount));
        fields.push_back(AmberField("last_host_serdes_feq_attempts_count", lastHostSerdesFeqAttemptsCount));
        fields.push_back(AmberField("time_between_last_2_recoveries", timeBetweenLast2Recoveries));
        fields.push_back(AmberField("last_rs_fec_uncorrectable_during_recovery", rsFecUncorrectableDuringRecovery));
        fields.push_back(
            AmberField("total_rs_fec_uncorrectable_during_recovery", totalRsFecUncorrectableDuringRecovery));
        fields.push_back(AmberField("last_successful_recovery_step_attempts", lastSuccessfulyRecoveryStepAttempts));
        fields.push_back(AmberField("total_successful_recovery_time", totalSuccessfulRecoveryTime));
        fields.push_back(AmberField("last_successful_recovery_time", lastSuccessfulRecoveryTime));
        fields.push_back(AmberField("wait_for_module_time", waitForModuleTime));
        fields.push_back(AmberField("time_in_last_step1", timeInLastStep1));
        fields.push_back(AmberField("time_in_last_step2", timeInLastStep2));
        fields.push_back(AmberField("total_time_in_step1", totalTimeInStep1));
        fields.push_back(AmberField("total_time_in_step2", totalTimeInStep2));
        fields.push_back(AmberField("total_step1_count", totalStep1Count));
        fields.push_back(AmberField("total_step2_count", totalStep2Count));
        fields.push_back(AmberField("excessive_recoveries_events_since_link_up", excessiveRecoveriesEventsSinceLinkUp));
        fields.push_back(
          AmberField("excessive_recoveries_events_since_device_reset", excessiveRecoveriesEventsSinceDeviceReset));
    }
    catch (const std::exception& exc)
    {
        throw MlxRegException("Failed to get Recovery Counters information: %s", exc.what());
    }

    return fields;
}

vector<AmberField> MlxlinkAmBerCollector::collectSheet(AMBER_SHEET sheet)
{
    vector<AmberField> fields;
    bool invalidSheet = false;
    fields.push_back(AmberField(NA_FIELD_VALUE, NA_FIELD_VALUE));

    AmberField::reset();

    switch (sheet)
    {
        case AMBER_SHEET_GENERAL:
            fields = getGeneralInfo();
            break;
        case AMBER_SHEET_INDEXES:
            fields = getIndexesInfo();
            break;
        case AMBER_SHEET_LINK_STATUS:
            fields = getLinkStatus();
            break;
        case AMBER_SHEET_MODULE_STATUS:
            fields = getModuleStatus();
            break;
        case AMBER_SHEET_SYSTEM:
            fields = getSystemInfo();
            break;
        case AMBER_SHEET_SERDES_16NM:
            fields = _productTechnology == PRODUCT_16NM ? getSerdesHDR() : vector<AmberField>();
            break;
        case AMBER_SHEET_SERDES_7NM:
            fields = _productTechnology == PRODUCT_7NM ? getSerdesNDR() : vector<AmberField>();
            break;
        case AMBER_SHEET_SERDES_5NM_GEN7:
            fields = _productTechnology == PRODUCT_5NM ? getSerdes5nmGen7() : vector<AmberField>();
            break;
        case AMBER_SHEET_SERDES_5NM_GEN8:
            fields = _productTechnology == SERDES_GEN_8 ? getSerdesGen8NVLink() : vector<AmberField>();
            break;
        case AMBER_SHEET_PORT_COUNTERS:
            if (!_inPRBSMode)
            {
                fields = getPortCounters();
            }
            else if (isIn(sheet, _sheetsToDump))
            {
                invalidSheet = true;
            }
            break;
        case AMBER_SHEET_TROUBLESHOOTING:
            if (!_inPRBSMode)
            {
                fields = getTroubleshootingInfo();
            }
            else if (isIn(sheet, _sheetsToDump))
            {
                invalidSheet = true;
            }
            break;
        case AMBER_SHEET_PHY_OPERATION_INFO:
            if (!_inPRBSMode)
            {
                fields = getPhyOperationInfo();
            }
            else if (isIn(sheet, _sheetsToDump))
            {
                invalidSheet = true;
            }
            break;
        case AMBER_SHEET_LINK_UP_INFO:
            if (!_inPRBSMode)
            {
                fields = getLinkUpInfo();
            }
            else if (isIn(sheet, _sheetsToDump))
            {
                invalidSheet = true;
            }
            break;
        case AMBER_SHEET_LINK_DOWN_INFO:
            if (!_inPRBSMode)
            {
                fields = getLinkDownInfo();
            }
            else if (isIn(sheet, _sheetsToDump))
            {
                invalidSheet = true;
            }
            break;
        case AMBER_SHEET_TEST_MODE_INFO:
            if (_inPRBSMode)
            {
                fields = getTestModeInfo();
            }
            else if (isIn(sheet, _sheetsToDump))
            {
                invalidSheet = true;
            }
            break;
        case AMBER_SHEET_TEST_MODE_MODULE_INFO:
            if (_inPRBSMode)
            {
                fields = getTestModeModuleInfo();
            }
            else if (isIn(sheet, _sheetsToDump))
            {
                invalidSheet = true;
            }
            break;
        case AMBER_SHEET_PHY_DEBUG_INFO:
            if (!_inPRBSMode)
            {
                fields = getPhyDebugInfo();
            }
            else if (isIn(sheet, _sheetsToDump))
            {
                invalidSheet = true;
            }
            break;
        case AMBER_SHEET_EXT_MODULE_STATUS:
            if (!_inPRBSMode)
            {
                fields = getExtModuleStatus();
            }
            else if (isIn(sheet, _sheetsToDump))
            {
                invalidSheet = true;
            }
            break;
        case AMBER_SHEET_RECOVERY_COUNTERS:
            if (!_inPRBSMode)
            {
                fields = getRecoveryCounters();
            }
            else if (isIn(sheet, _sheetsToDump))
            {
                invalidSheet = true;
            }
            break;
        default:
            throw MlxRegException("Invalid amBER page index: %d", sheet);
    }

    if (!_sheetsToDump.empty())
    {
        if (invalidSheet)
        {
            string mode = _inPRBSMode ? "Operational mode" : "PRBS test mode";
            throw MlxRegException("Page %d is valid in %s only!", sheet, mode.c_str());
        }
    }
    return fields;
}

void MlxlinkAmBerCollector::collect()
{
    for (const auto& sheet : _sheetsList)
    {
        auto sheetFields = collectSheet(sheet.first);
        if (sheetFields.empty() || sheetFields.back().getUiField() != NA_FIELD_VALUE)
        {
            _amberCollection[sheet.first] = sheetFields;
        }
    }
}

u_int32_t MlxlinkAmBerCollector::fixFieldsData()
{
    u_int32_t totalFields = 0;

    for (auto it = _amberCollection.begin(); it != _amberCollection.end(); it++)
    {
        for (auto fieldIt = (*it).second.begin(); fieldIt != (*it).second.end();)
        {
            if ((*fieldIt).getFieldIndex() == 0)
            {
                (*it).second.erase(fieldIt);
            }
            else
            {
                ++fieldIt;
            }
        }
    }
    for (auto it = _amberCollection.begin(); it != _amberCollection.end(); it++)
    {
        totalFields += (*it).second.size();
    }
    return totalFields;
}

u_int32_t MlxlinkAmBerCollector::getSheetIndex(AMBER_SHEET sheet)
{
    u_int32_t index = 0;
    for (; index < _sheetsList.size(); index++)
    {
        if (_sheetsList[index].first == sheet)
        {
            break;
        }
    }
    return index;
}

// Moves the columns of the given fields to the beginning of the table, in the order of the fields
static void moveColumnsToFront(CsvTable& table, const vector<AmberReportField>& fields)
{
    for (auto field = fields.rbegin(); field != fields.rend(); ++field)
    {
        for (auto column = table.order.begin(); column != table.order.end(); ++column)
        {
            if (table.columns[*column].first == field->sheet_id && table.columns[*column].second == field->field_name)
            {
                table.order.splice(table.order.begin(), table.order, column);
                break;
            }
        }
    }
}

bool MlxlinkAmBerCollector::exportToCSV()
{
    if (nothingToWrite())
    {
        _csvRows.clear();
        removeProbeCreatedCsv();
        return false;
    }

    vector<unsigned int> sheetOrder;
    for (const auto& sheet : _sheetsList)
    {
        sheetOrder.push_back(sheet.first);
    }
    CsvTable table = mergePortsFields(std::move(_csvRows), sheetOrder);
    _csvRows.clear();
    if (shouldPrependIdentity())
    {
        moveColumnsToFront(table, getPortIdentityFields());
    }

    const char* fileName = _csvFileName.c_str();
    bool hadContent = csvFileHasContent(fileName);
    ofstream berFile(fileName, std::ofstream::app);
    if (_amberRewrite)
    {
        berFile.close();
        berFile.open(fileName);
    }
    int openError = errno; // read right after the open, before anything else can overwrite it

    if (!berFile.good())
    {
        throw MlxRegException(string("Cannot write to ") + fileName + ": " + strerror(openError));
    }

    string header;
    for (size_t column : table.order)
    {
        header += (header.empty() ? "" : ",") + table.columns[column].second;
    }

    bool wroteHeader = false;
    if (!_amberRewrite && hadContent)
    {
        ensureCsvFileReadable(fileName);
        ifstream headerFile(fileName);
        string existingHeader;
        if (getline(headerFile, existingHeader))
        {
            if (!existingHeader.empty() && existingHeader.back() == '\r')
            {
                existingHeader.pop_back();
            }
            if (existingHeader != header)
            {
                throw MlxRegException(string("The columns of ") + fileName +
                                      " do not match the selected amBER sheets and fields, "
                                      "use --" AMBER_REWRITE_FLAG " or provide a different file");
            }
        }
    }
    else
    {
        _amberRewrite = false;
        wroteHeader = true;
        berFile << header << endl;
    }

    for (const auto& values : table.rows)
    {
        bool firstColumn = true;
        for (size_t column : table.order)
        {
            auto value = values.find(column);
            berFile << (firstColumn ? "" : ",") << (value != values.end() ? value->second : string(NA_FIELD_VALUE));
            firstColumn = false;
        }
        berFile << endl;
    }

    berFile.close();
    int writeError = errno; // read right after the close, which flushes what is still buffered
    if (!berFile)
    {
        throw MlxRegException(string("Failed to write the amBER CSV to ") + fileName +
                              ", the file may be incomplete: " + strerror(writeError));
    }
    return wroteHeader;
}

void MlxlinkAmBerCollector::updateModeAsActive()
{
    u_int32_t protoMask = (_isNvlinkModeB || _isNvlinkModeA) ? (u_int32_t)PTYS_PROTO_MASK_NVLINK : _protoActive;
    resetLocalParser(ACCESS_REG_PTYS);
    updateField("local_port", _localPort);
    updateField("proto_mask", protoMask);
    sendRegister(ACCESS_REG_PTYS, MACCESS_REG_METHOD_GET);
    _isModeAsActive = getFieldValue("xdr_2x_slow_active");
}

void MlxlinkAmBerCollector::updateNumOfLanesForTestModeNVL6()
{
    // In test mode, determine number of lanes from PRBS register
    resetLocalParser(ACCESS_REG_PPRT);
    updateField("local_port", _localPort);
    updateField("e", PPRT_PPTT_ENABLE);
    sendRegister(ACCESS_REG_PPRT, MACCESS_REG_METHOD_GET);
    if (_isNvlinkModeB || _isNvlinkModeA)
    {
        // Mode B bonds two physical lanes into one logical link, Mode A drives a single lane
        _numOfLanes = isPrbsLaneRateModeB(getFieldValue("lane_rate_oper")) ? 2 : 1;
    }
}

// ---------- SLTR functions ----------

string MlxlinkAmBerCollector::getSltrFieldPrmName(const string& baseName, u_int32_t groupIndex, bool isArray)
{
    return isArray ? baseName + "[" + to_string(groupIndex) + "]" : baseName + to_string(groupIndex);
}

/* Create the amBER report field name by concatenating the lane number, group name and group index */
string MlxlinkAmBerCollector::getSltrFieldDisplayName(const string& baseName, u_int32_t lane, u_int32_t groupIndex)
{
    string lanePrefix = "Lane" + to_string(lane) + "_";
    string raw_name = baseName + to_string(groupIndex);
    return lanePrefix + raw_name;
}

void MlxlinkAmBerCollector::handleSltrGroup(vector<AmberField>& fields,
                                            u_int32_t lane,
                                            const string& groupName,
                                            const std::array<uint8_t, 2>& limits,
                                            bool isArray)
{
    uint8_t start = limits[0];
    uint8_t count = limits[1];
    for (uint8_t i = 0; i < count; i++)
    {
        u_int32_t index = start + i;
        fields.push_back(AmberField(getSltrFieldDisplayName(groupName, lane, index),
                                    getFieldStr(getSltrFieldPrmName(groupName, index, isArray))));
    }
}

void MlxlinkAmBerCollector::handleSltrVGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "vgroup", {0, 3});
}

void MlxlinkAmBerCollector::handleSltrXGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "x_group", {0, 8});
}

void MlxlinkAmBerCollector::handleSltrBsGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "bs_group", {0, 16});
}

void MlxlinkAmBerCollector::handleSltrJbGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "jb_group", {0, 28});
}

void MlxlinkAmBerCollector::handleSltrQbcGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "qc_group", {0, 20});
    handleSltrGroup(fields, lane, "qb_group", {0, 3});
}

void MlxlinkAmBerCollector::handleSltrBcGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "bc_group", {0, 16});
}

void MlxlinkAmBerCollector::handleSltrCGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "c_group", {0, 13});
}

void MlxlinkAmBerCollector::handleSltrDGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "d_group", {0, 13});
}

void MlxlinkAmBerCollector::handleSltrIGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "i_group", {1, 10});
}

void MlxlinkAmBerCollector::handleSltrMGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "m_group", {0, 7});
}

void MlxlinkAmBerCollector::handleSltrOGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "oa_group", {0, 32});
    handleSltrGroup(fields, lane, "ob_group", {0, 32});
    handleSltrGroup(fields, lane, "oc_group", {0, 32});
    handleSltrGroup(fields, lane, "od_group", {0, 32});
}

void MlxlinkAmBerCollector::handleSltrQaGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "qa_group", {1, 4});
}

void MlxlinkAmBerCollector::handleSltrPGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "p_group", {0, 20});
}

void MlxlinkAmBerCollector::handleSltrTGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "t_group", {0, 3});
}

void MlxlinkAmBerCollector::handleSltrAfGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "af_group", {1, 12});
}

void MlxlinkAmBerCollector::handleSltrZGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "za_group", {0, 7});
    handleSltrGroup(fields, lane, "zb_group", {0, 7});
    handleSltrGroup(fields, lane, "zc_group", {0, 6});
    handleSltrGroup(fields, lane, "zd_group", {0, 2});
    handleSltrGroup(fields, lane, "ze_group", {0, 2});
}

void MlxlinkAmBerCollector::handleSltrUGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "u_group", {0, 16});
}

void MlxlinkAmBerCollector::handleSltrHGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "ha_group", {0, 16}, true);
    handleSltrGroup(fields, lane, "hb_group", {0, 16}, true);
}

void MlxlinkAmBerCollector::handleSltrSGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "s_group", {0, 16});
}

void MlxlinkAmBerCollector::handleSltrGGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "g_group", {0, 10});
}

void MlxlinkAmBerCollector::handleSltrJaGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "ja_group", {0, 28}, true);
}

void MlxlinkAmBerCollector::handleSltrJcGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "jc_group", {0, 3});
}

void MlxlinkAmBerCollector::handleSltrAaGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "aa_group", {0, 2});
}

void MlxlinkAmBerCollector::handleSltrAcGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "ac_group", {0, 2});
}

void MlxlinkAmBerCollector::handleSltrEGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "e_group", {0, 9});
}

void MlxlinkAmBerCollector::handleSltrWGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "w_group", {0, 16});
}

void MlxlinkAmBerCollector::handleSltrAfmGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "afm_group", {1, 5});
}

void MlxlinkAmBerCollector::handleSltrFGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "f_group", {0, 1});
}

void MlxlinkAmBerCollector::handleSltrQGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "q_group", {0, 1});
}

void MlxlinkAmBerCollector::handleSltrAbGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "ab_group", {0, 1});
}

void MlxlinkAmBerCollector::handleSltrYGroup(vector<AmberField>& fields, u_int32_t lane)
{
    handleSltrGroup(fields, lane, "y_group", {0, 1});
}

// ---------- end SLTR functions ----------
