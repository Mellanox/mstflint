/*
 * SPDX-FileCopyrightText: NVIDIA CORPORATION & AFFILIATES
 * Copyright (c) 2013-2026 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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

#include <string.h>
#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <limits>
#include <sstream>
#include <string>
#include "json/json.h"
#include "mft_sdk/mft_sdk_call.hpp"
#include "mft_sdk/mft_sdk_class.hpp"
#include "mft_sdk/mft_sdk_telemetry.h"
#include "mft_sdk/mft_sdk_query.h"
#include "mft_core/mft_core_utils/mft_exceptions/MftGeneralException.h"
#include "mlxlink/modules/printutil/mlxlink_record.h"
#include "mlxlink/modules/mlxlink_report_capture.h"

// Macro to set a capability bit in a capability mask
#define MST_QUERY_SET_BIT(mask, bit) ((mask) |= (bit))

static void mstQuerySetBit(mstQueryHeader& header, uint8_t bitIndex)
{
    if (bitIndex < MASK_SIZE)
    {
        MST_QUERY_SET_BIT(header.valid_fields_mask, (1ULL << bitIndex));
    }
    else
    {
        MST_QUERY_SET_BIT(header.extended_valid_fields_mask, (1ULL << (bitIndex - MASK_SIZE)));
    }
}

using mft_core::MftGeneralException;

namespace
{

// Validate a caller-supplied telemetry context. NULL means "use device defaults".
// A non-NULL context must carry a plausible size header, which guards against
// callers that forgot MST_TELEMETRY_CONTEXT_INIT and against future ABI drift.
MstStatus validateTelemetryContext(const MstTelemetryContext* context)
{
    if (context == nullptr)
    {
        return MST_SUCCESS;
    }
    if (context->size < sizeof(unsigned int))
    {
        return MST_ERROR_INVALID_ARGUMENT;
    }
    return MST_SUCCESS;
}

// NULL context => the shared default context (device defaults).
const MstTelemetryContext& resolveTelemetryContext(const MstTelemetryContext* context)
{
    return context != nullptr ? *context : defaultTelemetryContext();
}

// The struct-shaped getters fill fields read out of network-only pages, so a PCIe port has no
// answer to give them. Saying so beats handing back a network reading the caller did not ask for.
// They check it inside the device call, so the handle is checked first.
MstStatus validateNetworkTelemetryContext(const MstTelemetryContext* context)
{
    const MstStatus status = validateTelemetryContext(context);
    if (status != MST_SUCCESS)
    {
        return status;
    }
    if (context != nullptr && TelemetryContextView(*context).getPortType() == MST_TELEMETRY_PORT_TYPE_PCIE)
    {
        return MST_ERROR_NOT_SUPPORTED;
    }
    return MST_SUCCESS;
}

} // namespace

static std::uint32_t parseUint32FromString(const std::string& value)
{
    try
    {
        unsigned long result = std::stoul(value);
        if (result > std::numeric_limits<uint32_t>::max())
        {
            throw MftGeneralException("Value is too large to convert to uint32_t");
        }
        return static_cast<uint32_t>(result);
    }
    catch (...)
    {
        throw MftGeneralException("Invalid value for numerical conversion: " + value);
    }
}

static std::uint16_t parseUint16FromString(const std::string& value)
{
    try
    {
        unsigned long result = std::stoul(value);
        if (result > std::numeric_limits<uint16_t>::max())
        {
            throw MftGeneralException("Value is too large to convert to uint16_t");
        }
        return static_cast<uint16_t>(result);
    }
    catch (...)
    {
        throw MftGeneralException("Invalid value for numerical conversion: " + value);
    }
}

static std::uint8_t parseUint8FromString(const std::string& value)
{
    try
    {
        unsigned long result = std::stoul(value);
        if (result > std::numeric_limits<uint8_t>::max())
        {
            throw MftGeneralException("Value is too large to convert to uint8_t");
        }
        return static_cast<uint8_t>(result);
    }
    catch (...)
    {
        throw MftGeneralException("Invalid value for numerical conversion: " + value);
    }
}

static float parseFloatFromString(const std::string& value)
{
    try
    {
        return std::stof(value);
    }
    catch (...)
    {
        throw MftGeneralException("Invalid value for float conversion: " + value);
    }
}

static std::string joinJsonArray(const Json::Value& arr)
{
    if (!arr.isArray() || arr.empty())
    {
        return NA_FIELD_VALUE;
    }
    std::string result;
    for (Json::ArrayIndex i = 0; i < arr.size(); i++)
    {
        if (i > 0)
        {
            result += ',';
        }
        result += arr[i].asString();
    }
    return result;
}

void MftSdk::initMlxLinkSdkUserInput(MlxLinkInitMode initMode)
{
    if (initMode == MlxLinkInitMode::CABLE_DDM)
    {
        _mstMlxLinkSdkInstance->_userInput._cable = true;
        _mstMlxLinkSdkInstance->_userInput._ddm = true;
        _mstMlxLinkSdkInstance->_userInput._uniqueCableCmds++;
    }
    else if (initMode == MlxLinkInitMode::MODULE_INFO)
    {
        _mstMlxLinkSdkInstance->_userInput._showModule = true;
        _mstMlxLinkSdkInstance->_userInput._networkCmds++;
    }
}

// initForPort() has no notion of DPN, so it must be set on _userInput before it runs -- it only
// resets label-port state, not _sendDpn/_depth/_pcieIndex/_node.
void MftSdk::applyPcieDpn(const PcieDpn& dpn, bool isPcie)
{
    UserInput& userInput = _mstMlxLinkSdkInstance->_userInput;
    userInput._sendDpn = isPcie && dpn.hasDpn;
    userInput._depth = userInput._sendDpn ? dpn.depth : 0;
    userInput._pcieIndex = userInput._sendDpn ? dpn.pcieIndex : 0;
    userInput._node = userInput._sendDpn ? dpn.node : 0;
}

MlxlinkCommander* MftSdk::getMlxlinkCommanderInstance()
{
    if (_mstMlxLinkSdkInstance == nullptr)
    {
        MftSdkSetup setup;
        _mstMlxLinkSdkInstance = std::unique_ptr<MlxlinkCommander>(new MlxlinkCommander(_deviceIdentifier));
        _mstMlxLinkSdkInstance->setSilentMode();
        _mfiles.push_back(_mstMlxLinkSdkInstance->_mf);
    }
    return _mstMlxLinkSdkInstance.get();
}

MstStatus MftSdk::initMlxLinkSdk(MlxLinkInitMode initMode,
                                 const std::string& port,
                                 MstTelemetryPortType portType,
                                 const PcieDpn& dpn)
{
    clearError();
    try
    {
        getMlxlinkCommanderInstance();

        // The view flags steer what initForPort() collects, so they are set before it runs.
        if (!mlxlinkSdkInitialized[initMode])
        {
            initMlxLinkSdkUserInput(initMode);
            mlxlinkSdkInitialized[initMode] = true;
        }

        const bool isPcie = (portType == MST_TELEMETRY_PORT_TYPE_PCIE);

        const auto key = std::make_tuple(port, initMode, portType);
        const bool boundToThisView = _mlxLinkPortBound && port == _currentMlxLinkPort &&
                                     portType == _currentMlxLinkPortType && dpn == _currentPcieDpn &&
                                     _portModeInitialized[key];
        if (!boundToThisView)
        {
            // Stays false if the rebind throws, so the previous binding is not reused.
            _mlxLinkPortBound = false;
            applyPcieDpn(dpn, isPcie);
            _mstMlxLinkSdkInstance->initForPort(port, isPcie);
            _currentMlxLinkPort = port;
            _currentMlxLinkPortType = portType;
            _currentPcieDpn = dpn;
            _portModeInitialized[key] = true;
            _mlxLinkPortBound = true;
        }
        _mstMlxLinkSdkInstance->refreshAmBerCollector();
    }
    catch (const std::exception& e)
    {
        setLastError(MST_ERROR_FAILED_TO_GET_TELEMETRY, e.what());
        return _lastError.status;
    }
    return MST_SUCCESS;
}

std::string MftSdk::getJsonStringValue(const Json::Value& jsonValue, const std::string& fieldName, bool isOptional)
{
    if (!jsonValue.isMember(fieldName))
    {
        if (isOptional)
        {
            return NA_FIELD_VALUE;
        }
        throw MftGeneralException("Failed to retrieve value for field: " + fieldName);
    }
    const Json::Value& val = jsonValue[fieldName];
    if (val.isObject())
    {
        if (val.isMember(JSON_VALUES_TITLE))
        {
            return joinJsonArray(val[JSON_VALUES_TITLE]);
        }
        return NA_FIELD_VALUE;
    }
    if (val.isArray())
    {
        return joinJsonArray(val);
    }
    return val.asString();
}

Json::Value MftSdk::getJsonSection(const std::string& sectionName, Json::Value& jsonRoot)
{
    Json::Value jsonSection = jsonRoot[JSON_RESULT_SECTION][JSON_OUTPUT_SECTION][sectionName];
    if (jsonSection.isNull())
    {
        throw MftGeneralException("Failed to retrieve information about " + sectionName + " section");
    }
    return jsonSection;
}

Json::Value MftSdk::getOperationalInfoJsonSection()
{
    Json::Value jsonRoot;
    _mstMlxLinkSdkInstance->_operatingInfoCmd.toJsonFormat(jsonRoot);
    return getJsonSection(FIELD_OPERATIONAL_INFO, jsonRoot);
}

Json::Value MftSdk::getCountersInfoJsonSection()
{
    Json::Value jsonRoot;
    _mstMlxLinkSdkInstance->_berInfoCmd.toJsonFormat(jsonRoot);
    return getJsonSection(FIELD_PHYSICAL_COUNTERS_AND_BER_INFO, jsonRoot);
}

ScientificNotation MftSdk::parseScientificNotation(const std::string& value)
{
    ScientificNotation result = {0.0, 0};

    // Find 'E' or 'e' in the string
    size_t ePos = value.find_first_of("Ee");
    if (ePos == std::string::npos)
    {
        try
        {
            result.significand = std::stod(value);
            result.exponent = 0;
            return result;
        }
        catch (const std::exception& e)
        {
            throw MftGeneralException("Invalid scientific notation: " + value + " " + e.what());
        }
    }

    // Extract significand (part before E/e)
    std::string significandStr = value.substr(0, ePos);
    result.significand = std::stoi(significandStr);

    // Extract exponent (part after E/e)
    std::string exponentStr = value.substr(ePos + 1);
    result.exponent = std::stoi(exponentStr);

    return result;
}

template<typename MapType, typename FieldType>
void MftSdk::extractAndMapField(const Json::Value& jsonRoot,
                                const std::string& jsonFieldName,
                                const MapType& mapRef,
                                FieldType& targetField,
                                mstQueryHeader& header,
                                uint32_t bitIndex,
                                bool isOptional)
{
    std::string fieldValue = getJsonStringValue(jsonRoot, jsonFieldName, isOptional);
    if (fieldValue != NA_FIELD_VALUE)
    {
        auto it = mapRef.find(fieldValue);
        if (it == mapRef.end())
        {
            throw MftGeneralException("Invalid " + jsonFieldName + ": " + fieldValue);
        }
        targetField = it->second;
        mstQuerySetBit(header, bitIndex);
    }
}

template<typename T, typename Parser>
void MftSdk::extractAndSetNumericField(const Json::Value& json,
                                       const std::string& fieldName,
                                       T& targetField,
                                       mstQueryHeader& header,
                                       uint8_t bitIndex,
                                       Parser parser)
{
    std::string value = getJsonStringValue(json, fieldName);
    if (value != NA_FIELD_VALUE)
    {
        targetField = parser(value);
        mstQuerySetBit(header, bitIndex);
    }
}

void MftSdk::extractAndSetStringField(const Json::Value& json,
                                      const std::string& fieldName,
                                      char* targetField,
                                      size_t maxLength,
                                      mstQueryHeader& header,
                                      uint8_t bitIndex)
{
    std::string value = getJsonStringValue(json, fieldName);
    if (value != NA_FIELD_VALUE && !value.empty())
    {
        strncpy(targetField, value.c_str(), maxLength - 1);
        targetField[maxLength - 1] = '\0';
        mstQuerySetBit(header, bitIndex);
    }
}

void MftSdk::extractOperationalInfoWidth(const Json::Value& jsonSection, MstTelemetryOperationalInfo* operationalInfo)
{
    std::string fieldValue = getJsonStringValue(jsonSection, FIELD_WIDTH);
    if (fieldValue != NA_FIELD_VALUE)
    {
        try
        {
            // Remove 'x' from the field suffix if it exists
            if (fieldValue.find('x') != std::string::npos)
            {
                fieldValue = fieldValue.substr(0, fieldValue.find('x'));
            }
            operationalInfo->width = parseUint8FromString(fieldValue);
            mstQuerySetBit(operationalInfo->header, TELEMETRY_OP_INFO_WIDTH);
        }
        catch (const std::exception& e)
        {
            throw MftGeneralException("Invalid width: " + fieldValue + " " + e.what());
        }
    }
}

void MftSdk::extractOperationalInfoAutoNegotiation(const Json::Value& jsonSection,
                                                   MstTelemetryOperationalInfo* operationalInfo)
{
    std::string fieldValue = getJsonStringValue(jsonSection, FIELD_AUTO_NEGOTIATION);
    if (fieldValue != NA_FIELD_VALUE)
    {
        // In FORCE mode mlxlink appends a " - <speed>" suffix (see _speedForce in mlxlink_commander);
        // strip it before mapping since the SDK enum only distinguishes ON/FORCE.
        size_t suffixPos = fieldValue.find(" - ");
        if (suffixPos != std::string::npos)
        {
            fieldValue.erase(suffixPos);
        }
        const auto& autoNegMap = _mstMlxLinkSdkInstance->_mlxlinkMaps->_operationalInfoAutoNegotiation;
        auto it = autoNegMap.find(fieldValue);
        if (it == autoNegMap.end())
        {
            throw MftGeneralException("Invalid " + std::string(FIELD_AUTO_NEGOTIATION) + ": " + fieldValue);
        }
        operationalInfo->autoNegotiation = it->second;
        mstQuerySetBit(operationalInfo->header, TELEMETRY_OP_INFO_AUTO_NEGOTIATION);
    }
}

MstStatus MftSdk::extractOperationalInfoFromJson(MstTelemetryOperationalInfo* operationalInfo)
{
    try
    {
        Json::Value operationalInfoJson = getOperationalInfoJsonSection();

        extractAndMapField(operationalInfoJson,
                           FIELD_STATE,
                           _mstMlxLinkSdkInstance->_mlxlinkMaps->_operationalInfoState,
                           operationalInfo->state,
                           operationalInfo->header,
                           TELEMETRY_OP_INFO_STATE);

        extractAndMapField(operationalInfoJson,
                           FIELD_PHYSICAL_STATE,
                           _mstMlxLinkSdkInstance->_mlxlinkMaps->_operationalInfoPhysicalState,
                           operationalInfo->physicalState,
                           operationalInfo->header,
                           TELEMETRY_OP_INFO_PHYSICAL_STATE);

        extractAndMapField(operationalInfoJson,
                           FIELD_SPEED,
                           _mstMlxLinkSdkInstance->_mlxlinkMaps->_operationalInfoSpeed,
                           operationalInfo->speed,
                           operationalInfo->header,
                           TELEMETRY_OP_INFO_SPEED);

        extractOperationalInfoWidth(operationalInfoJson, operationalInfo);

        extractAndMapField(operationalInfoJson,
                           FIELD_FEC,
                           _mstMlxLinkSdkInstance->_mlxlinkMaps->_operationalInfoFec,
                           operationalInfo->fec,
                           operationalInfo->header,
                           TELEMETRY_OP_INFO_FEC);

        extractAndMapField(operationalInfoJson,
                           FIELD_LOOPBACK_MODE,
                           _mstMlxLinkSdkInstance->_mlxlinkMaps->_operationalInfoLoopbackMode,
                           operationalInfo->loopbackMode,
                           operationalInfo->header,
                           TELEMETRY_OP_INFO_LOOPBACK_MODE);

        extractOperationalInfoAutoNegotiation(operationalInfoJson, operationalInfo);
    }
    catch (const std::exception& e)
    {
        std::string errorMessage = "Failed to retrieve telemetry operational info: " + std::string(e.what());
        setLastError(MST_ERROR_FAILED_TO_GET_TELEMETRY, errorMessage);
        return _lastError.status;
    }
    return _lastError.status;
}

MstStatus MftSdk::getTelemetryOperationalInfo(MstTelemetryOperationalInfo* operationalInfo,
                                              const MstTelemetryContext& context)
{
    if (!operationalInfo || operationalInfo->header.size < sizeof(mstQueryHeader))
    {
        return MST_ERROR_INVALID_ARGUMENT;
    }

    if (initMlxLinkSdk(MlxLinkInitMode::OPERATIONAL_INFO, TelemetryContextView(context).getPort()) != MST_SUCCESS)
    {
        return _lastError.status;
    }

    MstTelemetryOperationalInfo filled;
    MST_QUERY_INIT(&filled);

    try
    {
        _mstMlxLinkSdkInstance->showOperationalInfo();
        extractOperationalInfoFromJson(&filled);
    }
    catch (const std::exception& e)
    {
        setLastError(MST_ERROR_FAILED_TO_GET_TELEMETRY, e.what());
    }
    copyToCaller(operationalInfo, filled);
    return _lastError.status;
}

MstStatus MftSdk::mlxlinkGetFecHistogram(MstFecHistogram* fecHistogram)
{
    if (!fecHistogram || fecHistogram->header.size < sizeof(mstQueryHeader))
    {
        return MST_ERROR_INVALID_ARGUMENT;
    }

    vector<HISTOGRAM_BIN> mlxlinkBinsList = _mstMlxLinkSdkInstance->_portInfo->getBinsList();

    uint8_t numberOfBins = static_cast<uint8_t>(mlxlinkBinsList.size());
    if (mlxlinkBinsList.size() > MAX_NUM_OF_BINS)
    {
        throw MftGeneralException("Number of bins is greater than " + std::to_string(MAX_NUM_OF_BINS));
    }
    fecHistogram->numberOfBins = numberOfBins;
    for (uint8_t i = 0; i < numberOfBins; i++)
    {
        fecHistogram->bins[i].minRange = mlxlinkBinsList[i].minRange;
        fecHistogram->bins[i].maxRange = mlxlinkBinsList[i].maxRange;
        fecHistogram->bins[i].numOfErrors = mlxlinkBinsList[i].numOfErrors;
    }
    return MST_SUCCESS;
}

MstStatus MftSdk::getFecHistogram(MstFecHistogram* fecHistogram, const MstTelemetryContext& context)
{
    if (!fecHistogram || fecHistogram->header.size < sizeof(mstQueryHeader))
    {
        return MST_ERROR_INVALID_ARGUMENT;
    }

    if (initMlxLinkSdk(MlxLinkInitMode::NONE, TelemetryContextView(context).getPort()) != MST_SUCCESS)
    {
        return _lastError.status;
    }

    MstFecHistogram filled;
    MST_QUERY_INIT(&filled);

    try
    {
        _mstMlxLinkSdkInstance->_userInput.enableFecHistogram = true;
        _mstMlxLinkSdkInstance->_userInput.showFecHistogram = false;
        _mstMlxLinkSdkInstance->initPortInfo();
        if (_mstMlxLinkSdkInstance->errorObserved())
        {
            throw MftGeneralException(_mstMlxLinkSdkInstance->getAllUnhandledErrors());
        }
        _mstMlxLinkSdkInstance->_portInfo->showHistogram();
        mlxlinkGetFecHistogram(&filled);
    }

    catch (const std::exception& e)
    {
        setLastError(MST_ERROR_FAILED_TO_GET_TELEMETRY, e.what());
    }
    copyToCaller(fecHistogram, filled);
    return _lastError.status;
}

void MftSdk::extractRawPhysicalBERPerLane(const Json::Value& jsonSection, MstCountersInfo* countersInfo)
{
    if (_mstMlxLinkSdkInstance->isRawPhysicalBERPerLaneSupported() && !_mstMlxLinkSdkInstance->isEDRProduct())
    {
        std::string fieldValue = getJsonStringValue(jsonSection, FIELD_RAW_PHYSICAL_BER_PER_LANE);
        if (fieldValue != NA_FIELD_VALUE)
        {
            std::vector<std::string> rawPhysicalBERPerLane = split(fieldValue, ',');
            if (!rawPhysicalBERPerLane.empty())
            {
                unsigned int numberOfLanes = rawPhysicalBERPerLane.size();
                if (numberOfLanes > MAX_NUM_OF_LANES)
                {
                    throw MftGeneralException("Number of lanes is greater than " + std::to_string(MAX_NUM_OF_LANES));
                }
                countersInfo->numberOfLanes = numberOfLanes;
                for (unsigned int i = 0; i < numberOfLanes; i++)
                {
                    countersInfo->rawPhysicalBERPerLane[i] = parseScientificNotation(rawPhysicalBERPerLane[i]);
                }
            }
            mstQuerySetBit(countersInfo->header, TELEMETRY_COUNTERS_INFO_RAW_PHYSICAL_BER_PER_LANE);
        }
    }
}

void MftSdk::extractRawPhysicalErrorsPerLane(const Json::Value& jsonSection, MstCountersInfo* countersInfo)
{
    std::string fieldValue = getJsonStringValue(jsonSection, FIELD_RAW_PHYSICAL_ERRORS_PER_LANE);
    if (fieldValue != NA_FIELD_VALUE)
    {
        std::vector<std::string> rawPhysicalErrorsPerLane = split(fieldValue, ',');
        if (!rawPhysicalErrorsPerLane.empty())
        {
            unsigned int numberOfLanes = rawPhysicalErrorsPerLane.size();
            if (numberOfLanes > MAX_NUM_OF_LANES)
            {
                throw MftGeneralException("Number of lanes is greater than " + std::to_string(MAX_NUM_OF_LANES));
            }
            countersInfo->numberOfLanes = numberOfLanes;
            for (unsigned int i = 0; i < numberOfLanes; i++)
            {
                countersInfo->rawPhysicalErrorsPerLane[i].errorsPerLane = std::stoul(rawPhysicalErrorsPerLane[i]);
            }
        }
        mstQuerySetBit(countersInfo->header, TELEMETRY_COUNTERS_INFO_RAW_PHYSICAL_ERRORS_PER_LANE);
    }
}

void MftSdk::extractLinkCounters(const Json::Value& jsonSection, MstCountersInfo* countersInfo)
{
    if (_mstMlxLinkSdkInstance->isProtocolActiveETH() || _mstMlxLinkSdkInstance->isProtocolActiveIB())
    {
        std::string fieldValue = getJsonStringValue(jsonSection, FIELD_LINK_DOWN_COUNTER);
        if (fieldValue != NA_FIELD_VALUE)
        {
            mstQuerySetBit(countersInfo->header, TELEMETRY_COUNTERS_INFO_LINK_DOWN_COUNTER);
            countersInfo->linkDownCounter = std::stoul(fieldValue);
        }
        fieldValue = getJsonStringValue(jsonSection, FIELD_LINK_ERROR_RECOVERY_COUNTER);
        if (fieldValue != NA_FIELD_VALUE)
        {
            mstQuerySetBit(countersInfo->header, TELEMETRY_COUNTERS_INFO_LINK_ERROR_RECOVERY_COUNTER);
            countersInfo->linkErrorRecoveryCounter = std::stoul(fieldValue);
        }
    }
}

void MftSdk::extractSymbolCounters(const Json::Value& jsonSection, MstCountersInfo* countersInfo)
{
    if (_mstMlxLinkSdkInstance->isProtocolActiveIB() && !_mstMlxLinkSdkInstance->isEDRProduct())
    {
        std::string fieldValue = getJsonStringValue(jsonSection, FIELD_SYMBOL_ERRORS);
        if (fieldValue != NA_FIELD_VALUE)
        {
            mstQuerySetBit(countersInfo->header, TELEMETRY_COUNTERS_INFO_SYMBOL_ERRORS);
            countersInfo->symbolErrors = std::stoul(fieldValue);
        }
        fieldValue = getJsonStringValue(jsonSection, FIELD_SYMBOL_BER);
        if (fieldValue != NA_FIELD_VALUE)
        {
            mstQuerySetBit(countersInfo->header, TELEMETRY_COUNTERS_INFO_SYMBOL_BER);
            countersInfo->symbolBER = parseScientificNotation(fieldValue);
        }
    }
}

MstStatus MftSdk::extractCountersInfoFromJson(MstCountersInfo* countersInfo)
{
    try
    {
        Json::Value countersInfoJson = getCountersInfoJsonSection();
        std::string fieldValue = getJsonStringValue(countersInfoJson, FIELD_TIME_SINCE_LAST_CLEAR);
        if (fieldValue != NA_FIELD_VALUE)
        {
            mstQuerySetBit(countersInfo->header, TELEMETRY_COUNTERS_INFO_TIME_SINCE_LAST_CLEAR);
            countersInfo->timeSinceLastClear = std::stod(fieldValue);
        }
        extractSymbolCounters(countersInfoJson, countersInfo);
        fieldValue = getJsonStringValue(countersInfoJson, FIELD_EFFECTIVE_PHYSICAL_ERRORS);
        if (fieldValue != NA_FIELD_VALUE)
        {
            mstQuerySetBit(countersInfo->header, TELEMETRY_COUNTERS_INFO_EFFECTIVE_PHYSICAL_ERRORS);
            countersInfo->effectivePhysicalErrors = std::stoul(fieldValue);
        }
        fieldValue = getJsonStringValue(countersInfoJson, FIELD_EFFECTIVE_PHYSICAL_BER);
        if (fieldValue != NA_FIELD_VALUE)
        {
            mstQuerySetBit(countersInfo->header, TELEMETRY_COUNTERS_INFO_EFFECTIVE_PHYSICAL_BER);
            countersInfo->effectivePhysicalBER = parseScientificNotation(fieldValue);
        }
        extractRawPhysicalErrorsPerLane(countersInfoJson, countersInfo);
        extractRawPhysicalBERPerLane(countersInfoJson, countersInfo);
        fieldValue = getJsonStringValue(countersInfoJson, FIELD_RAW_PHYSICAL_BER);
        if (fieldValue != NA_FIELD_VALUE)
        {
            mstQuerySetBit(countersInfo->header, TELEMETRY_COUNTERS_INFO_RAW_PHYSICAL_BER);
            countersInfo->rawPhysicalBER = parseScientificNotation(fieldValue);
        }
        extractLinkCounters(countersInfoJson, countersInfo);
    }
    catch (const std::exception& e)
    {
        std::string errorMessage = "Failed to retrieve counters info: " + std::string(e.what());
        setLastError(MST_ERROR_FAILED_TO_GET_TELEMETRY, errorMessage);
        return _lastError.status;
    }
    return _lastError.status;
}

MstStatus MftSdk::getCountersInfo(MstCountersInfo* countersInfo, const MstTelemetryContext& context)
{
    if (!countersInfo || countersInfo->header.size < sizeof(mstQueryHeader))
    {
        return MST_ERROR_INVALID_ARGUMENT;
    }
    if (initMlxLinkSdk(MlxLinkInitMode::NONE, TelemetryContextView(context).getPort()) != MST_SUCCESS)
    {
        return _lastError.status;
    }

    MstCountersInfo filled;
    MST_QUERY_INIT(&filled);

    try
    {
        _mstMlxLinkSdkInstance->showCountersInfo();
        extractCountersInfoFromJson(&filled);
    }
    catch (const std::exception& e)
    {
        setLastError(MST_ERROR_FAILED_TO_GET_TELEMETRY, e.what());
    }
    copyToCaller(countersInfo, filled);
    return _lastError.status;
}

// Extract module-level DDM flags (Temperature and Voltage)
void MftSdk::extractModuleDDMFlags(cable_ddm_q_t& cableDDMoutput, MstCableDDMInfo* cableDDMInfo)
{
    cableDDMInfo->temperature.alarmFlags.highAlarm = cableDDMoutput.temperature.high_alarm_flag;
    cableDDMInfo->temperature.alarmFlags.lowAlarm = cableDDMoutput.temperature.low_alarm_flag;
    cableDDMInfo->temperature.alarmFlags.highWarning = cableDDMoutput.temperature.high_warn_flag;
    cableDDMInfo->temperature.alarmFlags.lowWarning = cableDDMoutput.temperature.low_warn_flag;
    cableDDMInfo->voltage.alarmFlags.highAlarm = cableDDMoutput.voltage.high_alarm_flag;
    cableDDMInfo->voltage.alarmFlags.lowAlarm = cableDDMoutput.voltage.low_alarm_flag;
    cableDDMInfo->voltage.alarmFlags.highWarning = cableDDMoutput.voltage.high_warn_flag;
    cableDDMInfo->voltage.alarmFlags.lowWarning = cableDDMoutput.voltage.low_warn_flag;
}

// Extract channel-level DDM flags (RX Power, TX Power, TX Bias)
void MftSdk::extractChannelDDMFlags(ddm_threshold_t& rxPower,
                                    ddm_threshold_t& txPower,
                                    ddm_threshold_t& txBias,
                                    MstCableDDMAlarmFlags& rxChannelFlags,
                                    MstCableDDMAlarmFlags& txChannelFlags,
                                    MstCableDDMAlarmFlags& txBiasChannelFlags)
{
    rxChannelFlags.highAlarm = rxPower.high_alarm_flag;
    rxChannelFlags.lowAlarm = rxPower.low_alarm_flag;
    rxChannelFlags.highWarning = rxPower.high_warn_flag;
    rxChannelFlags.lowWarning = rxPower.low_warn_flag;
    txChannelFlags.highAlarm = txPower.high_alarm_flag;
    txChannelFlags.lowAlarm = txPower.low_alarm_flag;
    txChannelFlags.highWarning = txPower.high_warn_flag;
    txChannelFlags.lowWarning = txPower.low_warn_flag;
    txBiasChannelFlags.highAlarm = txBias.high_alarm_flag;
    txBiasChannelFlags.lowAlarm = txBias.low_alarm_flag;
    txBiasChannelFlags.highWarning = txBias.high_warn_flag;
    txBiasChannelFlags.lowWarning = txBias.low_warn_flag;
}

// Validate and extract all threshold types
void MftSdk::ExtractThresholds(cable_ddm_q_t& cableDDMoutput, float txBiasMultiplier, MstCableDDMInfo* cableDDMInfo)
{
    cableDDMInfo->temperature.thresholds.highAlarm = (int8_t)(cableDDMoutput.temperature.high_alarm >> 8);
    cableDDMInfo->temperature.thresholds.lowAlarm = (int8_t)(cableDDMoutput.temperature.low_alarm >> 8);
    cableDDMInfo->temperature.thresholds.highWarning = (int8_t)(cableDDMoutput.temperature.high_warn >> 8);
    cableDDMInfo->temperature.thresholds.lowWarning = (int8_t)(cableDDMoutput.temperature.low_warn >> 8);
    cableDDMInfo->voltage.thresholds.highAlarm = (double)cableDDMoutput.voltage.high_alarm / 10000;
    cableDDMInfo->voltage.thresholds.lowAlarm = (double)cableDDMoutput.voltage.low_alarm / 10000;
    cableDDMInfo->voltage.thresholds.highWarning = (double)cableDDMoutput.voltage.high_warn / 10000;
    cableDDMInfo->voltage.thresholds.lowWarning = (double)cableDDMoutput.voltage.low_warn / 10000;
    cableDDMInfo->rxPower.thresholds.highAlarm = mw_to_dbm((double)cableDDMoutput.rx_power[0].high_alarm / 10000);
    cableDDMInfo->rxPower.thresholds.lowAlarm = mw_to_dbm((double)cableDDMoutput.rx_power[0].low_alarm / 10000);
    cableDDMInfo->rxPower.thresholds.highWarning = mw_to_dbm((double)cableDDMoutput.rx_power[0].high_warn / 10000);
    cableDDMInfo->rxPower.thresholds.lowWarning = mw_to_dbm((double)cableDDMoutput.rx_power[0].low_warn / 10000);
    cableDDMInfo->txPower.thresholds.highAlarm = mw_to_dbm((double)cableDDMoutput.tx_power[0].high_alarm / 10000);
    cableDDMInfo->txPower.thresholds.lowAlarm = mw_to_dbm((double)cableDDMoutput.tx_power[0].low_alarm / 10000);
    cableDDMInfo->txPower.thresholds.highWarning = mw_to_dbm((double)cableDDMoutput.tx_power[0].high_warn / 10000);
    cableDDMInfo->txPower.thresholds.lowWarning = mw_to_dbm((double)cableDDMoutput.tx_power[0].low_warn / 10000);
    cableDDMInfo->txBias.thresholds.highAlarm = ((double)cableDDMoutput.tx_bias[0].high_alarm * txBiasMultiplier) / 500;
    cableDDMInfo->txBias.thresholds.lowAlarm = ((double)cableDDMoutput.tx_bias[0].low_alarm * txBiasMultiplier) / 500;
    cableDDMInfo->txBias.thresholds.highWarning =
      ((double)cableDDMoutput.tx_bias[0].high_warn * txBiasMultiplier) / 500;
    cableDDMInfo->txBias.thresholds.lowWarning = ((double)cableDDMoutput.tx_bias[0].low_warn * txBiasMultiplier) / 500;
}

MstStatus MftSdk::extractCableDDMInfoFrom(MstCableDDMInfo* cableDDMInfo)
{
    try
    {
        if (!_mstMlxLinkSdkInstance->_cablesCommander)
        {
            throw MftGeneralException("Cables commander not initialized");
        }
        auto& cableDDMOutput = _mstMlxLinkSdkInstance->_cablesCommander->getCableDDMInfo();
        float txBiasMultiplier = _mstMlxLinkSdkInstance->_cablesCommander->getTxBiasMultiplier();
        cableDDMInfo->temperature.value = cableDDMOutput.temperature.val;
        cableDDMInfo->voltage.value = cableDDMOutput.voltage.val;
        mstQuerySetBit(cableDDMInfo->header, TELEMETRY_CABLE_DDM_INFO_TEMPERATURE);
        mstQuerySetBit(cableDDMInfo->header, TELEMETRY_CABLE_DDM_INFO_VOLTAGE);
        // Process DDM Flags section
        extractModuleDDMFlags(cableDDMOutput, cableDDMInfo);
        mstQuerySetBit(cableDDMInfo->header, TELEMETRY_CABLE_DDM_INFO_FLAGS);
        // Process DDM Thresholds section
        ExtractThresholds(cableDDMOutput, txBiasMultiplier, cableDDMInfo);
        mstQuerySetBit(cableDDMInfo->header, TELEMETRY_CABLE_DDM_INFO_THRESHOLDS);

        cableDDMInfo->numberOfChannels = cableDDMOutput.channels;
        mstQuerySetBit(cableDDMInfo->header, TELEMETRY_CABLE_DDM_INFO_NUMBER_OF_CHANNELS);

        if (cableDDMInfo->numberOfChannels > MAX_NUM_OF_CHANNELS)
        {
            throw MftGeneralException("Number of channels is greater than " + std::to_string(MAX_NUM_OF_CHANNELS));
        }
        for (uint32_t i = 0; i < cableDDMInfo->numberOfChannels; i++)
        {
            extractChannelDDMFlags(cableDDMOutput.rx_power[i],
                                   cableDDMOutput.tx_power[i],
                                   cableDDMOutput.tx_bias[i],
                                   cableDDMInfo->rxPower.alarmFlags[i],
                                   cableDDMInfo->txPower.alarmFlags[i],
                                   cableDDMInfo->txBias.alarmFlags[i]);
            cableDDMInfo->rxPower.value[i] = cableDDMOutput.rx_power[i].val;
            cableDDMInfo->txPower.value[i] = cableDDMOutput.tx_power[i].val;
            // tx_bias[i].val is the raw ADC reading (2uA/LSB, multiplier already
            // folded in by the cables commander) — convert to mA like mlxlink does.
            cableDDMInfo->txBias.value[i] = (double)cableDDMOutput.tx_bias[i].val / 500;
        }
        mstQuerySetBit(cableDDMInfo->header, TELEMETRY_CABLE_DDM_INFO_CHANNELS);
    }
    catch (const std::exception& e)
    {
        std::string errorMessage = "Failed to retrieve cable DDM info: " + std::string(e.what());
        setLastError(MST_ERROR_FAILED_TO_GET_TELEMETRY, errorMessage);
        return _lastError.status;
    }
    return MST_SUCCESS;
}

MstStatus MftSdk::getCableDDMInfo(MstCableDDMInfo* cableDDMInfo, const MstTelemetryContext& context)
{
    if (!cableDDMInfo || cableDDMInfo->header.size < sizeof(mstQueryHeader))
    {
        return MST_ERROR_INVALID_ARGUMENT;
    }
    mlxlinkClearStaleUnhandledErrors();
    if (initMlxLinkSdk(MlxLinkInitMode::CABLE_DDM, TelemetryContextView(context).getPort()) != MST_SUCCESS)
    {
        return _lastError.status;
    }

    MstCableDDMInfo filled;
    MST_QUERY_INIT(&filled);

    try
    {
        _mstMlxLinkSdkInstance->showCableDDM();
        mlxlinkThrowOnUnhandledErrors();
        extractCableDDMInfoFrom(&filled);
    }
    catch (const std::exception& e)
    {
        setLastError(MST_ERROR_FAILED_TO_GET_TELEMETRY, e.what());
    }
    copyToCaller(cableDDMInfo, filled);
    return _lastError.status;
}

Json::Value MftSdk::getModuleInfoJsonSection()
{
    Json::Value jsonRoot;
    _mstMlxLinkSdkInstance->_moduleInfoCmd.toJsonFormat(jsonRoot);
    return getJsonSection(FIELD_MODULE_INFO, jsonRoot);
}

void MftSdk::setVendorInfoFromJson(const Json::Value& moduleInfoJson, MstModuleInfo* moduleInfo)
{
    extractAndMapField(moduleInfoJson,
                       FIELD_IDENTIFIER,
                       _mstMlxLinkSdkInstance->_mlxlinkMaps->_identifierSdk,
                       moduleInfo->vendorInfo.identifier,
                       moduleInfo->header,
                       TELEMETRY_MODULE_INFO_IDENTIFIER);
    extractAndSetStringField(moduleInfoJson, FIELD_COMPLIANCE, moduleInfo->vendorInfo.compliance,
                             MODULE_INFO_MAX_LENGTH, moduleInfo->header, TELEMETRY_MODULE_INFO_COMPLIANCE);
    extractAndMapField(moduleInfoJson,
                       FIELD_CABLE_TECHNOLOGY,
                       _mstMlxLinkSdkInstance->_mlxlinkMaps->_cableTechnologySdk,
                       moduleInfo->vendorInfo.cableTechnology,
                       moduleInfo->header,
                       TELEMETRY_MODULE_INFO_CABLE_TECHNOLOGY);
    extractAndMapField(moduleInfoJson,
                       FIELD_CABLE_TYPE,
                       _mstMlxLinkSdkInstance->_mlxlinkMaps->_cableTypeSdk,
                       moduleInfo->vendorInfo.cableType,
                       moduleInfo->header,
                       TELEMETRY_MODULE_INFO_CABLE_TYPE);
    extractAndMapField(moduleInfoJson,
                       FIELD_OUI,
                       _mstMlxLinkSdkInstance->_mlxlinkMaps->_ouiSdk,
                       moduleInfo->vendorInfo.oui,
                       moduleInfo->header,
                       TELEMETRY_MODULE_INFO_OUI);
    extractAndSetStringField(moduleInfoJson, FIELD_VENDOR_NAME, moduleInfo->vendorInfo.vendorName,
                             MODULE_INFO_MAX_LENGTH, moduleInfo->header, TELEMETRY_MODULE_INFO_VENDOR_NAME);
    extractAndSetStringField(moduleInfoJson, FIELD_VENDOR_PART_NUMBER, moduleInfo->vendorInfo.vendorPartNumber,
                             MODULE_INFO_MAX_LENGTH, moduleInfo->header, TELEMETRY_MODULE_INFO_VENDOR_PART_NUMBER);
    extractAndSetStringField(moduleInfoJson, FIELD_VENDOR_SERIAL_NUMBER, moduleInfo->vendorInfo.vendorSerialNumber,
                             MODULE_INFO_MAX_LENGTH, moduleInfo->header, TELEMETRY_MODULE_INFO_VENDOR_SERIAL_NUMBER);
    extractAndSetStringField(moduleInfoJson, FIELD_VENDOR_REVISION, moduleInfo->vendorInfo.vendorRevision,
                             MODULE_INFO_MAX_LENGTH, moduleInfo->header, TELEMETRY_MODULE_INFO_VENDOR_REVISION);
    extractAndSetNumericField(moduleInfoJson, FIELD_WAVELENGTH, moduleInfo->vendorInfo.wavelength, moduleInfo->header,
                              TELEMETRY_MODULE_INFO_WAVELENGTH, parseUint32FromString);
    extractAndSetNumericField(moduleInfoJson, FIELD_TRANSFER_DISTANCE, moduleInfo->vendorInfo.transferDistance,
                              moduleInfo->header, TELEMETRY_MODULE_INFO_TRANSFER_DISTANCE, parseFloatFromString);
}

void MftSdk::setFwVersionFromJson(const Json::Value& moduleInfoJson, MstModuleInfo* moduleInfo)
{
    string fwVersion = getJsonStringValue(moduleInfoJson, FIELD_FW_VERSION);
    if (fwVersion != NA_FIELD_VALUE)
    {
        // split the fwVersion by '.' and set the chipId, major, minor
        std::vector<std::string> fwVersionParts = split(fwVersion, '.');
        if (fwVersionParts.size() == 3)
        {
            moduleInfo->fwVersion.chipId = std::stoi(fwVersionParts[0]);
            moduleInfo->fwVersion.major = std::stoi(fwVersionParts[1]);
            moduleInfo->fwVersion.minor = std::stoi(fwVersionParts[2]);
            mstQuerySetBit(moduleInfo->header, TELEMETRY_MODULE_INFO_FW_VERSION);
        }
    }
}

void MftSdk::setPowerAndCdrInfoFromJson(const Json::Value& moduleInfoJson, MstModuleInfo* moduleInfo)
{
    // Mark DDM valid only when mlxlink actually reported it (no module plugged
    // -> field absent -> bit stays clear), like every other module field.
    const std::string ddmValue = getJsonStringValue(moduleInfoJson, FIELD_DIGITAL_DIAGNOSTIC_MONITORING);
    if (ddmValue != NA_FIELD_VALUE && !ddmValue.empty())
    {
        moduleInfo->powerAndCdrInfo.digitalDiagnosticMonitoring = ddmValue == "Yes";
        mstQuerySetBit(moduleInfo->header, TELEMETRY_MODULE_INFO_DIGITAL_DIAGNOSTIC_MONITORING);
    }
    extractAndSetStringField(moduleInfoJson, FIELD_POWER_CLASS, moduleInfo->powerAndCdrInfo.powerClass,
                             MODULE_INFO_MAX_LENGTH, moduleInfo->header, TELEMETRY_MODULE_INFO_POWER_CLASS);
    extractAndSetStringField(moduleInfoJson, FIELD_MAX_POWER, moduleInfo->powerAndCdrInfo.maxPower,
                             MODULE_INFO_MAX_LENGTH, moduleInfo->header, TELEMETRY_MODULE_INFO_MAX_POWER);
    parseCdrLanesData(getJsonStringValue(moduleInfoJson, FIELD_CDR_RX), moduleInfo->powerAndCdrInfo.cdrRx,
                      moduleInfo->header, TELEMETRY_MODULE_INFO_CDR_RX);
    parseCdrLanesData(getJsonStringValue(moduleInfoJson, FIELD_CDR_TX), moduleInfo->powerAndCdrInfo.cdrTx,
                      moduleInfo->header, TELEMETRY_MODULE_INFO_CDR_TX);

    const std::string rxPower = getJsonStringValue(moduleInfoJson, FIELD_RX_POWER_CURRENT);
    if (rxPower != NA_FIELD_VALUE && !rxPower.empty() &&
        parseModulePowerLanes(rxPower, moduleInfo->powerInfo.rxPowerCurrent))
    {
        mstQuerySetBit(moduleInfo->header, TELEMETRY_MODULE_INFO_RX_POWER_CURRENT);
    }

    const std::string txPower = getJsonStringValue(moduleInfoJson, FIELD_TX_POWER_CURRENT);
    if (txPower != NA_FIELD_VALUE && !txPower.empty() &&
        parseModulePowerLanes(txPower, moduleInfo->powerInfo.txPowerCurrent))
    {
        mstQuerySetBit(moduleInfo->header, TELEMETRY_MODULE_INFO_TX_POWER_CURRENT);
    }
}

void MftSdk::setLatencyInfoFromJson(const Json::Value& moduleInfoJson, MstModuleInfo* moduleInfo)
{
    extractAndSetNumericField(moduleInfoJson, FIELD_INTRA_ASIC_LATENCY, moduleInfo->latencyInfo.intraAsicLatency,
                              moduleInfo->header, TELEMETRY_MODULE_INFO_INTRA_ASIC_LATENCY, parseUint16FromString);
    extractAndSetNumericField(moduleInfoJson, FIELD_MODULE_DATAPATH_LATENCY,
                              moduleInfo->latencyInfo.moduleDatapathLatency, moduleInfo->header,
                              TELEMETRY_MODULE_INFO_MODULE_DATAPATH_LATENCY, parseUint16FromString);
    extractAndSetNumericField(moduleInfoJson, FIELD_ROUND_TRIP_LATENCY, moduleInfo->latencyInfo.roundTripLatency,
                              moduleInfo->header, TELEMETRY_MODULE_INFO_ROUND_TRIP_LATENCY, parseFloatFromString);
}

// 0.0 dBm is a healthy 1 mW, so neither a lane past the module's count nor one the module reports
// as unavailable may be left reading it. Both carry the no-reading value the CLI prints instead.
bool MftSdk::parseModulePowerLanes(const std::string& fieldValue, float* lanes)
{
    std::fill(lanes, lanes + MAX_NUM_OF_LANES, MST_MODULE_POWER_NO_READING_DBM);

    return parseSnrLanesFromString(fieldValue, lanes, MST_MODULE_POWER_NO_READING_DBM);
}

bool MftSdk::parseSnrLanesFromString(const std::string& fieldValue, float* lanes, float unavailableLane)
{
    if (fieldValue == NA_FIELD_VALUE || fieldValue.empty())
    {
        return false;
    }
    bool hasValidLane = false;
    std::vector<std::string> parts = split(fieldValue, ',');
    for (size_t i = 0; i < parts.size() && i < MAX_NUM_OF_LANES; i++)
    {
        const std::string& part = parts[i];
        if (part.empty() || part == NA_FIELD_VALUE)
        {
            lanes[i] = unavailableLane;
        }
        else
        {
            try
            {
                lanes[i] = std::stof(part);
                hasValidLane = true;
            }
            catch (...)
            {
                lanes[i] = unavailableLane;
            }
        }
    }
    return hasValidLane;
}

void MftSdk::parseCdrLanesData(const std::string& fieldValue, uint8_t* lanes, mstQueryHeader& header, uint8_t bitIndex)
{
    if (fieldValue == NA_FIELD_VALUE || fieldValue.empty())
    {
        return;
    }
    std::vector<std::string> parts = split(fieldValue, ',');
    for (size_t i = 0; i < parts.size() && i < MAX_NUM_OF_LANES; i++)
    {
        const std::string& trimmed = parts[i];
        if (trimmed == "ON")
        {
            lanes[i] = 1;
        }
        else
        {
            lanes[i] = 0;
        }
    }
    mstQuerySetBit(header, bitIndex);
}

void MftSdk::parseLanesDataAsUint8(const std::string& fieldValue,
                                   uint8_t* lanes,
                                   mstQueryHeader& header,
                                   uint8_t bitIndex)
{
    if (fieldValue == NA_FIELD_VALUE || fieldValue.empty())
    {
        return;
    }
    std::vector<std::string> parts = split(fieldValue, ',');
    for (size_t i = 0; i < parts.size() && i < MAX_NUM_OF_LANES; i++)
    {
        const std::string& part = parts[i];
        if (part.empty() || part == NA_FIELD_VALUE)
        {
            lanes[i] = 0;
        }
        else
        {
            try
            {
                lanes[i] = parseUint8FromString(part);
            }
            catch (...)
            {
                lanes[i] = 0;
            }
        }
    }
    mstQuerySetBit(header, bitIndex);
}

void MftSdk::setSnrInfoFromJson(const Json::Value& moduleInfoJson,
                                MstSnrInfo* snrInfo,
                                mstQueryHeader& header,
                                uint8_t mediaLanesBitIndex,
                                uint8_t hostLanesBitIndex)
{
    memset(snrInfo, 0, sizeof(MstSnrInfo));
    std::string mediaLanes = getJsonStringValue(moduleInfoJson, FIELD_SNR_MEDIA_LANES);
    if (mediaLanes != NA_FIELD_VALUE && !mediaLanes.empty())
    {
        if (parseSnrLanesFromString(mediaLanes, snrInfo->snrMediaLanes))
        {
            mstQuerySetBit(header, mediaLanesBitIndex);
        }
    }
    std::string hostLanes = getJsonStringValue(moduleInfoJson, FIELD_SNR_HOST_LANES);
    if (hostLanes != NA_FIELD_VALUE && !hostLanes.empty())
    {
        if (parseSnrLanesFromString(hostLanes, snrInfo->snrHostLanes))
        {
            mstQuerySetBit(header, hostLanesBitIndex);
        }
    }
}

void MftSdk::setManufacturingDateFromJson(const Json::Value& moduleInfoJson,
                                          MstDate* manufacturingDate,
                                          mstQueryHeader& header,
                                          uint8_t bitIndex)
{
    try
    {
        std::string manufacturingDateString = getJsonStringValue(moduleInfoJson, FIELD_MANUFACTURING_DATE);
        if (manufacturingDateString != NA_FIELD_VALUE)
        {
            std::vector<std::string> parts = split(manufacturingDateString, '_');
            if (parts.size() == 3)
            {
                manufacturingDate->day = parseUint8FromString(parts[0]);
                manufacturingDate->month = parseUint8FromString(parts[1]);
                manufacturingDate->year = parseUint16FromString(parts[2]);
                mstQuerySetBit(header, bitIndex);
            }
        }
    }
    catch (const std::exception& e)
    {
        throw MftGeneralException("Failed retrieving manufacturing date: " + std::string(e.what()));
    }
}

void MftSdk::setBerModuleInfoFromJson(const Json::Value& moduleInfoJson, MstModuleInfo* moduleInfo)
{
    setSnrInfoFromJson(moduleInfoJson, &moduleInfo->berModuleInfo.snrInfo, moduleInfo->header,
                       TELEMETRY_MODULE_INFO_SNR_MEDIA_LANES, TELEMETRY_MODULE_INFO_SNR_HOST_LANES);
    extractAndSetStringField(moduleInfoJson, FIELD_IB_CABLE_WIDTH, moduleInfo->berModuleInfo.ibCableWidth,
                             MODULE_INFO_MAX_LENGTH, moduleInfo->header, TELEMETRY_MODULE_INFO_IB_CABLE_WIDTH);
    extractAndSetNumericField(moduleInfoJson, FIELD_MEMORY_MAP_REVISION, moduleInfo->berModuleInfo.memoryMapRevision,
                              moduleInfo->header, TELEMETRY_MODULE_INFO_MEMORY_MAP_REVISION, parseUint8FromString);
    extractAndSetNumericField(moduleInfoJson, FIELD_LINEAR_DIRECT_DRIVE, moduleInfo->berModuleInfo.linearDirectDrive,
                              moduleInfo->header, TELEMETRY_MODULE_INFO_LINEAR_DIRECT_DRIVE, parseUint8FromString);
    extractAndSetStringField(moduleInfoJson, FIELD_CABLE_BREAKOUT, moduleInfo->berModuleInfo.cableBreakout,
                             MODULE_INFO_MAX_LENGTH, moduleInfo->header, TELEMETRY_MODULE_INFO_CABLE_BREAKOUT);
    extractAndSetNumericField(moduleInfoJson, FIELD_SMF_LENGTH, moduleInfo->berModuleInfo.smfLength, moduleInfo->header,
                              TELEMETRY_MODULE_INFO_SMF_LENGTH, parseUint32FromString);
    extractAndSetNumericField(moduleInfoJson, FIELD_CABLE_RX_AMP, moduleInfo->berModuleInfo.cableRxAmp,
                              moduleInfo->header, TELEMETRY_MODULE_INFO_CABLE_RX_AMP, parseUint8FromString);
    extractAndSetNumericField(moduleInfoJson, FIELD_CABLE_RX_EMPHASIS_PRE, moduleInfo->berModuleInfo.cableRxEmphasis,
                              moduleInfo->header, TELEMETRY_MODULE_INFO_CABLE_RX_EMPHASIS, parseUint8FromString);
    extractAndSetNumericField(moduleInfoJson, FIELD_CABLE_RX_POST_EMPHASIS,
                              moduleInfo->berModuleInfo.cableRxPostEmphasis, moduleInfo->header,
                              TELEMETRY_MODULE_INFO_CABLE_RX_POST_EMPHASIS, parseUint8FromString);
    extractAndSetNumericField(moduleInfoJson, FIELD_CABLE_TX_EQUALIZATION,
                              moduleInfo->berModuleInfo.cableTxEqualization, moduleInfo->header,
                              TELEMETRY_MODULE_INFO_CABLE_TX_EQUALIZATION, parseUint8FromString);
    extractAndSetNumericField(moduleInfoJson, FIELD_WAVELENGTH_TOLERANCE, moduleInfo->berModuleInfo.wavelengthTolerance,
                              moduleInfo->header, TELEMETRY_MODULE_INFO_WAVELENGTH_TOLERANCE, parseFloatFromString);
    parseLanesDataAsUint8(getJsonStringValue(moduleInfoJson, FIELD_DATA_PATH_STATE_PER_LANE),
                          moduleInfo->berModuleInfo.dataPathStatePerLane, moduleInfo->header,
                          TELEMETRY_MODULE_INFO_DATA_PATH_STATE_PER_LANE);
    parseLanesDataAsUint8(getJsonStringValue(moduleInfoJson, FIELD_RX_OUTPUT_VALID_PER_LANE),
                          moduleInfo->berModuleInfo.rxOutputValidPerLane, moduleInfo->header,
                          TELEMETRY_MODULE_INFO_RX_OUTPUT_VALID_PER_LANE);
    extractAndSetNumericField(moduleInfoJson, FIELD_NOMINAL_BIT_RATE, moduleInfo->berModuleInfo.nominalBitRate,
                              moduleInfo->header, TELEMETRY_MODULE_INFO_NOMINAL_BIT_RATE, parseFloatFromString);
    extractAndMapField(moduleInfoJson,
                       FIELD_RX_POWER_TYPE,
                       _mstMlxLinkSdkInstance->_mlxlinkMaps->_rxPowerTypeSdk,
                       moduleInfo->berModuleInfo.rxPowerType,
                       moduleInfo->header,
                       TELEMETRY_MODULE_INFO_RX_POWER_TYPE);
    setManufacturingDateFromJson(moduleInfoJson, &moduleInfo->berModuleInfo.manufacturingDate, moduleInfo->header,
                                 TELEMETRY_MODULE_INFO_MANUFACTURING_DATE);
    extractAndSetStringField(moduleInfoJson, FIELD_ACTIVE_SET_HOST_COMPLIANCE_CODE,
                             moduleInfo->berModuleInfo.activeSetHostComplianceCode, MODULE_INFO_MAX_LENGTH,
                             moduleInfo->header, TELEMETRY_MODULE_INFO_ACTIVE_SET_HOST_COMPLIANCE_CODE);
    extractAndSetStringField(moduleInfoJson, FIELD_ACTIVE_SET_MEDIA_COMPLIANCE_CODE,
                             moduleInfo->berModuleInfo.activeSetMediaComplianceCode, MODULE_INFO_MAX_LENGTH,
                             moduleInfo->header, TELEMETRY_MODULE_INFO_ACTIVE_SET_MEDIA_COMPLIANCE_CODE);
    extractAndMapField(moduleInfoJson,
                       FIELD_MODULE_STATE,
                       _mstMlxLinkSdkInstance->_mlxlinkMaps->_moduleStateSdk,
                       moduleInfo->berModuleInfo.moduleState,
                       moduleInfo->header,
                       TELEMETRY_MODULE_INFO_MODULE_STATE);
    extractAndMapField(moduleInfoJson,
                       FIELD_ERROR_CODE_RESPONSE,
                       _mstMlxLinkSdkInstance->_mlxlinkMaps->_errorCodeResponseSdk,
                       moduleInfo->berModuleInfo.errorCodeResponse,
                       moduleInfo->header,
                       TELEMETRY_MODULE_INFO_ERROR_CODE_RESPONSE);
    extractAndSetNumericField(moduleInfoJson, FIELD_MODULE_FW_FAULT, moduleInfo->berModuleInfo.moduleFwFault,
                              moduleInfo->header, TELEMETRY_MODULE_INFO_MODULE_FW_FAULT, parseUint8FromString);
    extractAndSetNumericField(moduleInfoJson, FIELD_DATA_PATH_FW_FAULT, moduleInfo->berModuleInfo.dataPathFwFault,
                              moduleInfo->header, TELEMETRY_MODULE_INFO_DATA_PATH_FW_FAULT, parseUint8FromString);
    parseLanesDataAsUint8(getJsonStringValue(moduleInfoJson, FIELD_TX_FAULT_PER_LANE),
                          moduleInfo->berModuleInfo.txFaultPerLane, moduleInfo->header,
                          TELEMETRY_MODULE_INFO_TX_FAULT_PER_LANE);
    parseLanesDataAsUint8(getJsonStringValue(moduleInfoJson, FIELD_TX_LOS_PER_LANE),
                          moduleInfo->berModuleInfo.txLosPerLane, moduleInfo->header,
                          TELEMETRY_MODULE_INFO_TX_LOS_PER_LANE);
    parseLanesDataAsUint8(getJsonStringValue(moduleInfoJson, FIELD_TX_CDR_LOL_PER_LANE),
                          moduleInfo->berModuleInfo.txCdrLolPerLane, moduleInfo->header,
                          TELEMETRY_MODULE_INFO_TX_CDR_LOL_PER_LANE);
    parseLanesDataAsUint8(getJsonStringValue(moduleInfoJson, FIELD_RX_LOS_PER_LANE),
                          moduleInfo->berModuleInfo.rxLosPerLane, moduleInfo->header,
                          TELEMETRY_MODULE_INFO_RX_LOS_PER_LANE);
    parseLanesDataAsUint8(getJsonStringValue(moduleInfoJson, FIELD_RX_CDR_LOL_PER_LANE),
                          moduleInfo->berModuleInfo.rxCdrLolPerLane, moduleInfo->header,
                          TELEMETRY_MODULE_INFO_RX_CDR_LOL_PER_LANE);
    parseLanesDataAsUint8(getJsonStringValue(moduleInfoJson, FIELD_TX_ADAPTIVE_EQ_FAULT_PER_LANE),
                          moduleInfo->berModuleInfo.txAdaptiveEqFaultPerLane, moduleInfo->header,
                          TELEMETRY_MODULE_INFO_TX_ADAPTIVE_EQ_FAULT_PER_LANE);
}

void MftSdk::setAttenuationInfoFromJson(const Json::Value& moduleInfoJson, MstModuleInfo* moduleInfo)
{
    try
    {
        string attenuationFieldName = _mstMlxLinkSdkInstance->_attenuationTitle;
        string attenuation = getJsonStringValue(moduleInfoJson, attenuationFieldName);
        if (attenuation != NA_FIELD_VALUE)
        {
            std::vector<std::string> parts = split(attenuation, ',');

            moduleInfo->attenuationInfo.attenuation5g = parseUint8FromString(parts[0]);
            mstQuerySetBit(moduleInfo->header, TELEMETRY_MODULE_INFO_ATTENUATION_5G);
            moduleInfo->attenuationInfo.attenuation7g = parseUint8FromString(parts[1]);
            mstQuerySetBit(moduleInfo->header, TELEMETRY_MODULE_INFO_ATTENUATION_7G);
            moduleInfo->attenuationInfo.attenuation12g = parseUint8FromString(parts[2]);
            mstQuerySetBit(moduleInfo->header, TELEMETRY_MODULE_INFO_ATTENUATION_12G);
            if (parts.size() > 3)
            {
                moduleInfo->attenuationInfo.attenuation25g = parseUint8FromString(parts[3]);
                mstQuerySetBit(moduleInfo->header, TELEMETRY_MODULE_INFO_ATTENUATION_25G);
            }
            if (parts.size() > 4)
            {
                moduleInfo->attenuationInfo.attenuation53g = parseUint8FromString(parts[4]);
                mstQuerySetBit(moduleInfo->header, TELEMETRY_MODULE_INFO_ATTENUATION_53G);
            }
        }
    }
    catch (const std::exception& e)
    {
        throw MftGeneralException("Failed retrieving attenuation info: " + std::string(e.what()));
    }
}
MstStatus MftSdk::extractModuleInfoFromJson(MstModuleInfo* moduleInfo)
{
    try
    {
        Json::Value moduleInfoJson = getModuleInfoJsonSection();
        setVendorInfoFromJson(moduleInfoJson, moduleInfo);
        setAttenuationInfoFromJson(moduleInfoJson, moduleInfo);
        setFwVersionFromJson(moduleInfoJson, moduleInfo);
        setPowerAndCdrInfoFromJson(moduleInfoJson, moduleInfo);
        setLatencyInfoFromJson(moduleInfoJson, moduleInfo);
        setBerModuleInfoFromJson(moduleInfoJson, moduleInfo);
    }
    catch (const std::exception& e)
    {
        std::string errorMessage = "Failed to retrieve module info: " + std::string(e.what());
        setLastError(MST_ERROR_FAILED_TO_GET_TELEMETRY, errorMessage);
        return _lastError.status;
    }
    return MST_SUCCESS;
}

Json::Value MftSdk::getTroubleShootingInfoJsonSection()
{
    Json::Value jsonRoot;
    _mstMlxLinkSdkInstance->_troubInfoCmd.toJsonFormat(jsonRoot);
    return getJsonSection(FIELD_TROUBLESHOOTING_INFO, jsonRoot);
}

MstStatus MftSdk::extractTroubleShootingInfoFromJson(MstTroubleShootingInfo* troubleShootingInfo)
{
    try
    {
        Json::Value troubleShootingInfoJson = getTroubleShootingInfoJsonSection();

        extractAndSetNumericField(troubleShootingInfoJson,
                                  FIELD_STATUS_OPCODE,
                                  troubleShootingInfo->statusOpcode,
                                  troubleShootingInfo->header,
                                  TELEMETRY_TROUBLESHOOTING_INFO_STATUS_OPCODE,
                                  parseUint32FromString);

        extractAndMapField(troubleShootingInfoJson,
                           FIELD_GROUP_OPCODE,
                           _mstMlxLinkSdkInstance->_mlxlinkMaps->_groupOpcodeSdk,
                           troubleShootingInfo->groupOpcode,
                           troubleShootingInfo->header,
                           TELEMETRY_TROUBLESHOOTING_INFO_GROUP_OPCODE);

        extractAndSetStringField(troubleShootingInfoJson,
                                 FIELD_RECOMMENDATION,
                                 troubleShootingInfo->recommendation,
                                 TROUBLESHOOTING_INFO_RECOMMENDATION_MAX_LENGTH,
                                 troubleShootingInfo->header,
                                 TELEMETRY_TROUBLESHOOTING_INFO_RECOMMENDATION);
    }
    catch (const std::exception& e)
    {
        std::string errorMessage = "Failed to retrieve telemetry troubleshooting info: " + std::string(e.what());
        setLastError(MST_ERROR_FAILED_TO_GET_TELEMETRY, errorMessage);
        return _lastError.status;
    }
    return _lastError.status;
}

MstStatus MftSdk::getTroubleShootingInfo(MstTroubleShootingInfo* troubleShootingInfo,
                                         const MstTelemetryContext& context)
{
    if (!troubleShootingInfo || troubleShootingInfo->header.size < sizeof(mstQueryHeader))
    {
        return MST_ERROR_INVALID_ARGUMENT;
    }

    if (initMlxLinkSdk(MlxLinkInitMode::OPERATIONAL_INFO, TelemetryContextView(context).getPort()) != MST_SUCCESS)
    {
        return _lastError.status;
    }

    MstTroubleShootingInfo filled;
    MST_QUERY_INIT(&filled);

    try
    {
        _mstMlxLinkSdkInstance->troubInfoPage();
        extractTroubleShootingInfoFromJson(&filled);
    }
    catch (const std::exception& e)
    {
        setLastError(MST_ERROR_FAILED_TO_GET_TELEMETRY, e.what());
    }
    copyToCaller(troubleShootingInfo, filled);
    return _lastError.status;
}

MstStatus MftSdk::getModuleInfo(MstModuleInfo* moduleInfo, const MstTelemetryContext& context)
{
    if (!moduleInfo || moduleInfo->header.size < sizeof(mstQueryHeader))
    {
        return MST_ERROR_INVALID_ARGUMENT;
    }

    if (initMlxLinkSdk(MlxLinkInitMode::MODULE_INFO, TelemetryContextView(context).getPort()) != MST_SUCCESS)
    {
        return _lastError.status;
    }

    MstModuleInfo filled;
    MST_QUERY_INIT(&filled);

    try
    {
        _mstMlxLinkSdkInstance->showModuleInfo();
        extractModuleInfoFromJson(&filled);
    }
    catch (const std::exception& e)
    {
        setLastError(MST_ERROR_FAILED_TO_GET_TELEMETRY, e.what());
    }
    copyToCaller(moduleInfo, filled);
    return _lastError.status;
}

void MftSdk::appendGeneralSections(Json::Value& root)
{
    // Mirrors mlxlink's default "showPddr" output order: the PDDR-derived sections
    // already populated by initMlxLinkSdk's showPddr().
    _mstMlxLinkSdkInstance->_operatingInfoCmd.toJsonFormat(root);
    _mstMlxLinkSdkInstance->_portInfoCmd.toJsonFormat(root);
    if (_mstMlxLinkSdkInstance->_isCpo)
    {
        _mstMlxLinkSdkInstance->_cpoInfoCmd.toJsonFormat(root);
    }
    _mstMlxLinkSdkInstance->_supportedInfoCmd.toJsonFormat(root);
    _mstMlxLinkSdkInstance->_troubInfoCmd.toJsonFormat(root);
    _mstMlxLinkSdkInstance->_toolInfoCmd.toJsonFormat(root);
}

void MftSdk::appendShowModuleSections(Json::Value& root)
{
    // "--show_module" is the general (PDDR) sections plus the module section.
    appendGeneralSections(root);
    _mstMlxLinkSdkInstance->_moduleInfoCmd.toJsonFormat(root);
}

MstStatus MftSdk::serializeJsonToBuffer(const Json::Value& root, char** jsonOut)
{
    Json::StreamWriterBuilder builder;
    builder["indentation"] = "";
    std::string serialized = Json::writeString(builder, root);

    char* buffer = static_cast<char*>(malloc(serialized.size() + 1));
    if (!buffer)
    {
        return MST_ERROR_FAILED_TO_ALLOCATE_MEMORY;
    }
    memcpy(buffer, serialized.c_str(), serialized.size() + 1);
    *jsonOut = buffer;
    return MST_SUCCESS;
}

// Copy the per-section entries under result.output from one document into another.
static void appendJsonOutput(const Json::Value& from, Json::Value& into)
{
    if (from.isMember(JSON_RESULT_SECTION) && from[JSON_RESULT_SECTION].isMember(JSON_OUTPUT_SECTION))
    {
        const Json::Value& output = from[JSON_RESULT_SECTION][JSON_OUTPUT_SECTION];
        for (const auto& key : output.getMemberNames())
        {
            into[JSON_RESULT_SECTION][JSON_OUTPUT_SECTION][key] = output[key];
        }
    }
}

// mlxlink's show*() calls catch their own register errors and only append them to the commander's
// error text (the CLI prints it at the end). The SDK has no such end step, so a failed view would
// otherwise come back as a success with an empty report.
// Errors left over from an earlier call must not fail the current one. A commander that does not
// exist yet has nothing stale, and creating it here could throw outside the callers' error handling.
void MftSdk::mlxlinkClearStaleUnhandledErrors()
{
    if (_mstMlxLinkSdkInstance)
    {
        _mstMlxLinkSdkInstance->clearUnhandledErrors();
    }
}

void MftSdk::mlxlinkThrowOnUnhandledErrors()
{
    if (_mstMlxLinkSdkInstance->errorObserved())
    {
        const std::string errors = _mstMlxLinkSdkInstance->getAllUnhandledErrors();
        _mstMlxLinkSdkInstance->clearUnhandledErrors();
        throw MftGeneralException(errors);
    }
}

// The views that have a PCIe meaning. Every other view reads a network-only page, so asking
// for it against a PCIe port is a caller mistake rather than an empty answer.
static const uint32_t PCIE_SUPPORTED_VIEWS = MST_TELEMETRY_VIEW_OPERATIONAL | MST_TELEMETRY_VIEW_COUNTERS;

// Every defined view bit. A bit outside it matches no view, so it would silently produce an empty
// report; it is rejected up front instead. Add a new view here too (see MstTelemetryView).
static const uint32_t ALL_TELEMETRY_VIEWS =
  MST_TELEMETRY_VIEW_OPERATIONAL | MST_TELEMETRY_VIEW_COUNTERS | MST_TELEMETRY_VIEW_CABLE_DDM |
  MST_TELEMETRY_VIEW_MODULE | MST_TELEMETRY_VIEW_GENERAL | MST_TELEMETRY_VIEW_EYE | MST_TELEMETRY_VIEW_FEC |
  MST_TELEMETRY_VIEW_SERDES_TX | MST_TELEMETRY_VIEW_BER_MONITOR | MST_TELEMETRY_VIEW_EXTERNAL_PHY |
  MST_TELEMETRY_VIEW_PLR | MST_TELEMETRY_VIEW_KR | MST_TELEMETRY_VIEW_RX_RECOVERY | MST_TELEMETRY_VIEW_FEC_HISTOGRAM;

MstStatus MftSdk::runTelemetryViews(uint32_t views,
                                    const std::string& port,
                                    MstTelemetryPortType portType,
                                    const PcieDpn& dpn,
                                    Json::Value& root)
{
    const bool isPcie = (portType == MST_TELEMETRY_PORT_TYPE_PCIE);
    mlxlinkClearStaleUnhandledErrors();
    if (isPcie && (views & ~PCIE_SUPPORTED_VIEWS))
    {
        setLastError(MST_ERROR_NOT_SUPPORTED, "Only the operational and counters views are available for a PCIe port");
        return _lastError.status;
    }

    // MODULE is the full "--show_module" view (general PDDR sections + module);
    if (views & MST_TELEMETRY_VIEW_MODULE)
    {
        if (initMlxLinkSdk(MlxLinkInitMode::MODULE_INFO, port, portType) != MST_SUCCESS)
        {
            return _lastError.status;
        }
        _mstMlxLinkSdkInstance->showModuleInfo();
        appendShowModuleSections(root);
    }
    else if (views & MST_TELEMETRY_VIEW_GENERAL)
    {
        // Full mlxlink default snapshot. initMlxLinkSdk already runs showPddr()
        if (initMlxLinkSdk(MlxLinkInitMode::OPERATIONAL_INFO, port, portType) != MST_SUCCESS)
        {
            return _lastError.status;
        }
        appendGeneralSections(root);
    }
    else if (views & MST_TELEMETRY_VIEW_OPERATIONAL)
    {
        if (initMlxLinkSdk(MlxLinkInitMode::OPERATIONAL_INFO, port, portType, dpn) != MST_SUCCESS)
        {
            return _lastError.status;
        }
        if (isPcie)
        {
            // showPcieState() writes its sections straight into the commander's _jsonRoot; clear
            // it first so we only pick up this call's output. On a PCIe port every link lands
            // under the same section name, so the JSON keeps only the last one - the text path
            // presents them all.
            _mstMlxLinkSdkInstance->_jsonRoot = Json::Value();
            _mstMlxLinkSdkInstance->showOperationalInfo();
            appendJsonOutput(_mstMlxLinkSdkInstance->_jsonRoot, root);
        }
        else
        {
            _mstMlxLinkSdkInstance->showOperationalInfo();
            _mstMlxLinkSdkInstance->_operatingInfoCmd.toJsonFormat(root);
        }
    }

    if (views & MST_TELEMETRY_VIEW_COUNTERS)
    {
        if (initMlxLinkSdk(MlxLinkInitMode::NONE, port, portType, dpn) != MST_SUCCESS)
        {
            return _lastError.status;
        }
        _mstMlxLinkSdkInstance->showCountersInfo();
        _mstMlxLinkSdkInstance->_berInfoCmd.toJsonFormat(root);
        _mstMlxLinkSdkInstance->_mpcntPerfInfCmd.toJsonFormat(root);
    }

    if (views & MST_TELEMETRY_VIEW_CABLE_DDM)
    {
        if (initMlxLinkSdk(MlxLinkInitMode::CABLE_DDM, port, portType) != MST_SUCCESS)
        {
            return _lastError.status;
        }
        // The cables commander writes DDM sections straight into the commander's
        // _jsonRoot; clear it first so we only pick up this call's output.
        _mstMlxLinkSdkInstance->_jsonRoot = Json::Value();
        _mstMlxLinkSdkInstance->showCableDDM();
        appendJsonOutput(_mstMlxLinkSdkInstance->_jsonRoot, root);
    }

    // Standalone per-port sections (mlxlink's individual "--show_*" query flags). Each runs on
    // top of the standard per-port init (updatePortInfo()+showPddr(), which every mode runs)
    if (views & MST_TELEMETRY_VIEW_EYE)
    {
        if (initMlxLinkSdk(MlxLinkInitMode::NONE, port, portType) != MST_SUCCESS)
        {
            return _lastError.status;
        }
        _mstMlxLinkSdkInstance->showEye();
        _mstMlxLinkSdkInstance->_eyeOpeningInfoCmd.toJsonFormat(root);
    }

    if (views & MST_TELEMETRY_VIEW_FEC)
    {
        if (initMlxLinkSdk(MlxLinkInitMode::NONE, port, portType) != MST_SUCCESS)
        {
            return _lastError.status;
        }
        _mstMlxLinkSdkInstance->showFEC();
        _mstMlxLinkSdkInstance->_fecCapInfoCmd.toJsonFormat(root);

        // Return an empty output instead of null when FEC has nothing to report.
        if (!root[JSON_RESULT_SECTION].isMember(JSON_OUTPUT_SECTION))
        {
            root[JSON_RESULT_SECTION][JSON_OUTPUT_SECTION] = Json::Value(Json::objectValue);
        }
    }

    if (views & MST_TELEMETRY_VIEW_SERDES_TX)
    {
        if (initMlxLinkSdk(MlxLinkInitMode::NONE, port, portType) != MST_SUCCESS)
        {
            return _lastError.status;
        }
        _mstMlxLinkSdkInstance->showSltp();
        _mstMlxLinkSdkInstance->_sltpInfoCmd.toJsonFormat(root);
    }

    if (views & MST_TELEMETRY_VIEW_BER_MONITOR)
    {
        if (initMlxLinkSdk(MlxLinkInitMode::NONE, port, portType) != MST_SUCCESS)
        {
            return _lastError.status;
        }
        _mstMlxLinkSdkInstance->showBerMonitorInfo();
        _mstMlxLinkSdkInstance->_showBerMonitorInfo.toJsonFormat(root);
    }

    if (views & MST_TELEMETRY_VIEW_EXTERNAL_PHY)
    {
        if (initMlxLinkSdk(MlxLinkInitMode::NONE, port, portType) != MST_SUCCESS)
        {
            return _lastError.status;
        }
        _mstMlxLinkSdkInstance->showExternalPhy();
        _mstMlxLinkSdkInstance->_extPhyInfoCmd.toJsonFormat(root);
    }

    if (views & MST_TELEMETRY_VIEW_PLR)
    {
        if (initMlxLinkSdk(MlxLinkInitMode::NONE, port, portType) != MST_SUCCESS)
        {
            return _lastError.status;
        }
        _mstMlxLinkSdkInstance->showPlr();
        _mstMlxLinkSdkInstance->_plrInfoCmd.toJsonFormat(root);
    }

    if (views & MST_TELEMETRY_VIEW_KR)
    {
        if (initMlxLinkSdk(MlxLinkInitMode::NONE, port, portType) != MST_SUCCESS)
        {
            return _lastError.status;
        }
        _mstMlxLinkSdkInstance->showKr();
        _mstMlxLinkSdkInstance->_krInfoCmd.toJsonFormat(root);
    }

    if (views & MST_TELEMETRY_VIEW_RX_RECOVERY)
    {
        if (initMlxLinkSdk(MlxLinkInitMode::NONE, port, portType) != MST_SUCCESS)
        {
            return _lastError.status;
        }
        _mstMlxLinkSdkInstance->_userInput._showRxRecoveryCounters = true;
        _mstMlxLinkSdkInstance->showRxRecoveryCounters();
        _mstMlxLinkSdkInstance->_rxRecoveryCountersCmd.toJsonFormat(root);
    }

    if (views & MST_TELEMETRY_VIEW_FEC_HISTOGRAM)
    {
        if (initMlxLinkSdk(MlxLinkInitMode::NONE, port, portType) != MST_SUCCESS)
        {
            return _lastError.status;
        }
        _mstMlxLinkSdkInstance->_userInput.enableFecHistogram = true;
        _mstMlxLinkSdkInstance->_userInput.showFecHistogram = false;
        _mstMlxLinkSdkInstance->initPortInfo();
        if (_mstMlxLinkSdkInstance->errorObserved())
        {
            throw MftGeneralException(_mstMlxLinkSdkInstance->getAllUnhandledErrors());
        }
        _mstMlxLinkSdkInstance->_portInfo->showHistogram().toJsonFormat(root);
    }

    mlxlinkThrowOnUnhandledErrors();
    return MST_SUCCESS;
}

MstStatus MftSdk::getTelemetryJson(uint32_t views, const MstTelemetryContext& context, char** jsonOut)
{
    if (!jsonOut || views == 0)
    {
        return MST_ERROR_INVALID_ARGUMENT;
    }
    *jsonOut = nullptr;
    if (views & ~ALL_TELEMETRY_VIEWS)
    {
        setLastError(MST_ERROR_INVALID_ARGUMENT, "The view mask contains an unknown view");
        return _lastError.status;
    }
    const TelemetryContextView contextView(context);

    try
    {
        Json::Value root;
        const MstStatus status =
          runTelemetryViews(views, contextView.getPort(), contextView.getPortType(), contextView.getDpn(), root);
        if (status != MST_SUCCESS)
        {
            return status;
        }
        return serializeJsonToBuffer(root, jsonOut);
    }
    catch (const std::exception& e)
    {
        setLastError(MST_ERROR_FAILED_TO_GET_TELEMETRY, e.what());
        return _lastError.status;
    }
}

// The views whose report the dispatch prints through mlxlink's own printer, and which therefore
// have text to return. GENERAL, MODULE and the FEC histogram are assembled out of commands the
// setup step populated rather than printed by a show call, so they would answer with an empty
// buffer; they are refused instead. Operating info is in the same position on a network port -
// mlxlink prints it only as one section of the PDDR snapshot - but a PCIe port reports it through
// showPcie(), which does print, so the view is allowed and the port type decides.
static const uint32_t TEXT_SUPPORTED_VIEWS =
  MST_TELEMETRY_VIEW_OPERATIONAL | MST_TELEMETRY_VIEW_COUNTERS | MST_TELEMETRY_VIEW_EYE | MST_TELEMETRY_VIEW_FEC |
  MST_TELEMETRY_VIEW_SERDES_TX | MST_TELEMETRY_VIEW_BER_MONITOR | MST_TELEMETRY_VIEW_EXTERNAL_PHY |
  MST_TELEMETRY_VIEW_PLR | MST_TELEMETRY_VIEW_KR | MST_TELEMETRY_VIEW_RX_RECOVERY;

MstStatus MftSdk::getTelemetryText(uint32_t views, const MstTelemetryContext& context, char** textOut)
{
    if (!textOut || views == 0)
    {
        return MST_ERROR_INVALID_ARGUMENT;
    }
    *textOut = nullptr;
    if (views & ~ALL_TELEMETRY_VIEWS)
    {
        setLastError(MST_ERROR_INVALID_ARGUMENT, "The view mask contains an unknown view");
        return _lastError.status;
    }
    const TelemetryContextView contextView(context);
    const MstTelemetryPortType portType = contextView.getPortType();

    if (views & ~TEXT_SUPPORTED_VIEWS)
    {
        setLastError(MST_ERROR_NOT_SUPPORTED, "One of the requested views has no text report");
        return _lastError.status;
    }
    if ((views & MST_TELEMETRY_VIEW_OPERATIONAL) && portType != MST_TELEMETRY_PORT_TYPE_PCIE)
    {
        setLastError(MST_ERROR_NOT_SUPPORTED, "The operational view has a text report only for a PCIe port");
        return _lastError.status;
    }

    try
    {
        // The same dispatch the JSON path runs, with the commander un-silenced and its output
        // pointed at a buffer, so what comes back is mlxlink's own report rather than a second
        // rendering of it. The JSON it builds alongside is discarded.
        std::ostringstream sink;
        Json::Value discardedRoot;
        MstStatus status = MST_SUCCESS;
        {
            MlxlinkReportCapture capture(*getMlxlinkCommanderInstance(), sink);
            status = runTelemetryViews(views, contextView.getPort(), portType, contextView.getDpn(), discardedRoot);
        }
        if (status != MST_SUCCESS)
        {
            return status;
        }

        const std::string text = sink.str();
        char* buffer = static_cast<char*>(malloc(text.size() + 1));
        if (!buffer)
        {
            return MST_ERROR_FAILED_TO_ALLOCATE_MEMORY;
        }
        memcpy(buffer, text.c_str(), text.size() + 1);
        *textOut = buffer;
        return MST_SUCCESS;
    }
    catch (const std::exception& e)
    {
        setLastError(MST_ERROR_FAILED_TO_GET_TELEMETRY, e.what());
        return _lastError.status;
    }
}

// Pure C API functions:
extern "C"
{
    MstStatus mstGetTelemetryOperationalInfo(MstDevice mstDevice,
                                             const MstTelemetryContext* context,
                                             MstTelemetryOperationalInfo* operationalInfo)
    {
        return mftSdkDeviceCall(mstDevice, MST_ERROR_FAILED_TO_GET_TELEMETRY,
                                [&](MftSdk& instance)
                                {
                                    const MstStatus contextStatus = validateNetworkTelemetryContext(context);
                                    return contextStatus != MST_SUCCESS ? contextStatus : instance.getTelemetryOperationalInfo(operationalInfo, resolveTelemetryContext(context));
                                });
    }

    MstStatus mstGetFecHistogram(MstDevice mstDevice, const MstTelemetryContext* context, MstFecHistogram* fecHistogram)
    {
        return mftSdkDeviceCall(mstDevice, MST_ERROR_FAILED_TO_GET_TELEMETRY,
                                [&](MftSdk& instance)
                                {
                                    const MstStatus contextStatus = validateNetworkTelemetryContext(context);
                                    return contextStatus != MST_SUCCESS ? contextStatus : instance.getFecHistogram(fecHistogram, resolveTelemetryContext(context));
                                });
    }

    MstStatus mstGetCountersInfo(MstDevice mstDevice, const MstTelemetryContext* context, MstCountersInfo* countersInfo)
    {
        return mftSdkDeviceCall(mstDevice, MST_ERROR_FAILED_TO_GET_TELEMETRY,
                                [&](MftSdk& instance)
                                {
                                    const MstStatus contextStatus = validateNetworkTelemetryContext(context);
                                    return contextStatus != MST_SUCCESS ? contextStatus : instance.getCountersInfo(countersInfo, resolveTelemetryContext(context));
                                });
    }

    MstStatus mstGetCableDDMInfo(MstDevice mstDevice, const MstTelemetryContext* context, MstCableDDMInfo* cableDDMInfo)
    {
        return mftSdkDeviceCall(mstDevice, MST_ERROR_FAILED_TO_GET_TELEMETRY,
                                [&](MftSdk& instance)
                                {
                                    const MstStatus contextStatus = validateNetworkTelemetryContext(context);
                                    return contextStatus != MST_SUCCESS ? contextStatus : instance.getCableDDMInfo(cableDDMInfo, resolveTelemetryContext(context));
                                });
    }

    MstStatus mstGetModuleInfo(MstDevice mstDevice, const MstTelemetryContext* context, MstModuleInfo* moduleInfo)
    {
        return mftSdkDeviceCall(mstDevice, MST_ERROR_FAILED_TO_GET_TELEMETRY,
                                [&](MftSdk& instance)
                                {
                                    const MstStatus contextStatus = validateNetworkTelemetryContext(context);
                                    return contextStatus != MST_SUCCESS ? contextStatus : instance.getModuleInfo(moduleInfo, resolveTelemetryContext(context));
                                });
    }

    MstStatus mstGetTroubleShootingInfo(MstDevice mstDevice,
                                        const MstTelemetryContext* context,
                                        MstTroubleShootingInfo* troubleShootingInfo)
    {
        if (!mstDevice || validateTelemetryContext(context) != MST_SUCCESS)
        {
            return MST_ERROR_INVALID_ARGUMENT;
        }

        return mftSdkDeviceCall(mstDevice, MST_ERROR_FAILED_TO_GET_TELEMETRY, [&](MftSdk& instance) { return instance.getTroubleShootingInfo(troubleShootingInfo, resolveTelemetryContext(context)); });
    }

    MstStatus
      mstGetTelemetryJson(MstDevice mstDevice, const MstTelemetryContext* context, uint32_t views, char** jsonOut)
    {
        if (jsonOut)
        {
            *jsonOut = nullptr; // first: the caller may free it after any failure
        }
        if (!mstDevice || !jsonOut || validateTelemetryContext(context) != MST_SUCCESS)
        {
            return MST_ERROR_INVALID_ARGUMENT;
        }

        // getPort() allocates: check the port selection inside the C boundary.
        return mftSdkDeviceCall(mstDevice, MST_ERROR_FAILED_TO_GET_TELEMETRY,
                                [&](MftSdk& instance)
                                {
                                    const MstTelemetryContext& selection = resolveTelemetryContext(context);
                                    return TelemetryContextView(selection).hasConflictingPortSelection() ? MST_ERROR_INVALID_ARGUMENT : instance.getTelemetryJson(views, selection, jsonOut);
                                });
    }

    MstStatus
      mstGetTelemetryText(MstDevice mstDevice, const MstTelemetryContext* context, uint32_t views, char** textOut)
    {
        if (textOut)
        {
            *textOut = nullptr; // first: the caller may free it after any failure
        }
        if (!mstDevice || !textOut || validateTelemetryContext(context) != MST_SUCCESS)
        {
            return MST_ERROR_INVALID_ARGUMENT;
        }

        // getPort() allocates: check the port selection inside the C boundary.
        return mftSdkDeviceCall(mstDevice, MST_ERROR_FAILED_TO_GET_TELEMETRY,
                                [&](MftSdk& instance)
                                {
                                    const MstTelemetryContext& selection = resolveTelemetryContext(context);
                                    return TelemetryContextView(selection).hasConflictingPortSelection() ? MST_ERROR_INVALID_ARGUMENT : instance.getTelemetryText(views, selection, textOut);
                                });
    }

    MstStatus mstFreeJsonString(char* json)
    {
        if (!json)
        {
            return MST_ERROR_INVALID_ARGUMENT;
        }
        free(json);
        return MST_SUCCESS;
    }

    MstStatus mstFreeTextString(char* json)
    {
        return mstFreeJsonString(json);
    }

} // extern "C"