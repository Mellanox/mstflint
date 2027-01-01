/*
 * Copyright (c) 2013-2024 NVIDIA CORPORATION & AFFILIATES. ALL RIGHTS RESERVED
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
#include <iostream>
#include <cerrno>
#include <cstring>
#include <new>
#include "mft_sdk/mft_sdk_reg_access.h"
#include "nvtoolslogger/NvToolsLogger.h"
#include "mlxreg_sdk.h"
#include "prm_reg_sdk.h"
#include "adb_parser/buf_ops.h"
#include "mlxreg/mlxreg_lib/mlxreg_parser.h"
#include "common/compatibility.h"
#include "common/tools_endianness.h"

// A zeroed array of count entries. Throws std::bad_alloc rather than returning NULL: the callers' catch blocks turn it
// into an error code.
template<typename T>
static T* allocArray(size_t count)
{
    T* array = static_cast<T*>(calloc(count, sizeof(T)));
    if (!array && count)
    {
        throw std::bad_alloc();
    }
    return array;
}

MstPrmAccessType convertRegisterAccessType(const std::string& access)
{
    if (access == "RO")
    {
        return MST_PRM_ACCESS_RO;
    }
    else if (access == "WO")
    {
        return MST_PRM_ACCESS_WO;
    }
    else if (access == "RW")
    {
        return MST_PRM_ACCESS_RW;
    }
    else if (access == "INDEX")
    {
        return MST_PRM_ACCESS_INDEX;
    }
    else if (access == "OP")
    {
        return MST_PRM_ACCESS_OP;
    }
    else
    {
        return MST_PRM_ACCESS_UNKNOWN;
    }
}

bool PrmRegSdk::collectNodeField(const std::string& calculated_path,
                                 uint64_t calculated_offset,
                                 uint64_t calculated_value,
                                 const AdbInstanceAdvLegacy& instance,
                                 void* context)
{
    (void)calculated_offset;
    (void)calculated_value;

    vector<NodeField>* fields = (vector<NodeField>*)context;
    fields->push_back(NodeField{instance, calculated_path});

    return false; // continue traversal
}

PrmRegSdk::PrmRegSdk(const char* mstDev, const char* regName, const uint32_t method, const char* params, bool fullPath)
{
    _mlxRegLib = nullptr;
    _mf = nullptr;
    _mstDevStr = std::string(mstDev);
    _regName = std::string(regName);
    _regId = (uint16_t)-1;
    _method = method;
    _paramsStr = std::string(params);
    _response_box_used = false;
    _isExternal = true;
    _fullPath = fullPath;
}

PrmRegSdk::PrmRegSdk(const char* mstDev, uint16_t regId, const uint32_t method, bool fullPath)
{
    _mlxRegLib = nullptr;
    _mf = nullptr;
    _mstDevStr = std::string(mstDev);
    _regName = "";
    _regId = regId;
    _method = method;
    _paramsStr = "";
    _response_box_used = false;
    _isExternal = true;
    _fullPath = fullPath;
}

PrmRegSdk::PrmRegSdk(const char* mst_dev, bool fullPath)
{
    _mlxRegLib = nullptr;
    _mf = nullptr;
    _mstDevStr = std::string(mst_dev);
    _regName = "";
    _regId = 0;
    _method = 0;
    _paramsStr = "";
    _response_box_used = false;
    _isExternal = true;
    _fullPath = fullPath;
}

PrmRegSdk::~PrmRegSdk()
{
    if (_mlxRegLib)
    {
        delete _mlxRegLib;
    }
    if (_mf)
    {
        mclose(_mf);
    }
}

void PrmRegSdk::initPrmCommand(const char* reg_name, const uint32_t method, const char* params)
{
    _regName = std::string(reg_name);
    _method = method;
    _paramsStr = std::string(params);
}

void PrmRegSdk::initPrmCommand(const uint16_t reg_id, const uint32_t method)
{
    _regId = reg_id;
    _method = method;
}

uint32_t PrmRegSdk::strToUint32(const std::string& strInt, int& rc)
{
    char* endp;
    errno = 0;
    rc = 0;
    char* cstrInt = (char*)strInt.c_str();
    unsigned long long value = strtoull(cstrInt, &endp, 0);
    if (*endp || errno == ERANGE || cstrInt[0] == '-' || value > 0xffffffffULL)
    {
        rc = ERR_CODE_INVALID_FIELD_ARG;
    }

    return (uint32_t)value;
}

std::vector<std::string> PrmRegSdk::strSplit(const std::string& str, const char delimiter, bool forcePairs, int& rc)
{
    rc = 0;
    string tmpStr = str;
    std::vector<string> internal;
    std::stringstream ss(tmpStr);
    std::string tok;
    while (getline(ss, tok, delimiter))
    {
        internal.push_back((const string)tok);
    }
    if (forcePairs)
    {
        if (internal.size() != 2)
        {
            rc = ERR_CODE_FAILD_TO_PARSE_PARAMS;
            return internal;
        }
    }

    for (std::vector<string>::size_type i = 0; i != internal.size(); i++)
    {
        if (internal[i].length() == 0)
        {
            rc = ERR_CODE_FAILD_TO_PARSE_PARAMS;
            break;
        }
    }
    return internal;
}

std::map<std::string, uint32_t> PrmRegSdk::parseRegParams(const std::string& paramsStr)
{
    std::map<std::string, uint32_t> params;

    if (!paramsStr.empty())
    {
        int rc = 0;

        std::vector<string> datTokens = strSplit(paramsStr, ',', false, rc);
        if (!rc)
        {
            for (auto token : datTokens)
            {
                auto field = strSplit(token, '=', true, rc);
                if (rc)
                {
                    params.clear();
                    break;
                }
                params.insert(std::pair<std::string, uint32_t>(field[0], strToUint32(field[1], rc)));
                if (rc)
                {
                    params.clear();
                    break;
                }
            }
        }
    }
    return params;
}

void PrmRegSdk::updateBuffer(uint32_t offset, uint32_t size, uint32_t val, std::vector<uint32_t>& buffer)
{
    buffer[offset >> 5] = MERGE(buffer[offset >> 5], val, (offset % 32), size);
}

uint32_t
  PrmRegSdk::extractFromBuffer(uint32_t offset, uint32_t size, std::vector<uint32_t>& buffer, bool small_entry_array)
{
    small_entry_array = small_entry_array && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__);
    uint32_t offset_in_dword = offset % 32;
    uint32_t extract_offset = small_entry_array ? 32 - (size + offset_in_dword) : offset_in_dword;
    return EXTRACT(buffer[offset >> 5], extract_offset % 32, size);
}

bool PrmRegSdk::isInPath(const std::string& partial, const std::string& full)
{
    return full.length() >= partial.length() &&
           full.compare(full.length() - partial.length(), partial.length(), partial) == 0 &&
           (full.length() == partial.length() || full[full.length() - partial.length() - 1] == '.');
}

std::string PrmRegSdk::listedName(const NodeField& nodeField, bool withParents) const
{
    std::string name = nodeField.path;
    if (!_fullPath)
    {
        size_t lastDot = name.rfind('.');
        std::string parentPath = lastDot != std::string::npos ? name.substr(0, lastDot) : "";
        const std::string& leafName = nodeField.field->fieldDesc->name;
        AdbInstanceAdvLegacy parent = nodeField.field.parent();
        if (parent && parent->fieldDesc && parent->fieldDesc->subNode == "uint64")
        {
            name = parentPath + "_" + leafName;
        }
        else if (name.back() != ']')
        {
            name = (parentPath.empty() ? "" : parentPath + ".") + leafName +
                   AdbLayoutTreeAdvLegacy::addPathSuffixForArraySupport(name);
        }
    }
    if (!withParents)
    {
        size_t lastDot = name.rfind('.');
        if (lastDot != std::string::npos)
        {
            name = name.substr(lastDot + 1);
        }
    }
    return name;
}

bool PrmRegSdk::fillParam(const std::string& calculated_path,
                          uint64_t calculated_offset,
                          uint64_t calculated_value,
                          const AdbInstanceAdvLegacy& instance,
                          void* context)
{
    (void)calculated_value;

    ParamsFill* fill = static_cast<ParamsFill*>(context);
    std::string name = fill->sdk->listedName(NodeField{instance, calculated_path}, true);
    for (auto param = fill->params.begin(); param != fill->params.end(); ++param)
    {
        if (isInPath(param->first, name))
        {
            if (!fill->indexesOnly || getAccess(instance) == "INDEX")
            {
                updateBuffer(static_cast<uint32_t>(calculated_offset), static_cast<uint32_t>(instance->get_size()),
                             param->second, *fill->buffer);
            }
            fill->params.erase(param);
            break;
        }
    }
    return fill->params.empty();
}

std::string PrmRegSdk::getAccess(const AdbInstanceAdvLegacy& field)
{
    std::string access = field.getInstanceAttr("access");
    if (access.empty())
    {
        access = "N/A";
        AdbInstanceAdvLegacy parent = field.parent();
        if (parent)
        {
            access = getAccess(parent);
        }
    }
    return access;
}

uint32_t PrmRegSdk::getNodeFields(AdbLayoutTreeAdvLegacy* regNode,
                                  std::vector<NodeField>& fields,
                                  const uint8_t* buffer = nullptr,
                                  uint32_t buffer_size = 0)
{
    uint32_t rc = 0;
    if (!_mlxRegLib)
    {
        rc = initRegLib();
    }
    if (rc != 0)
    {
        return rc;
    }
    if (!regNode)
    {
        MLXREG_SDK_LOG_ERROR("No register node available on device '%s' - cannot enumerate fields", _mstDevStr.c_str());
        rc = ERR_CODE_FAILD_TO_FIND_REG_NODE;
    }
    else
    {
        // Pass buffer so that we traverse only the right nodes
        regNode->traverse_layout("", 0, buffer, buffer_size, collectNodeField, &fields, buffer != nullptr, false);
    }
    return rc;
}

int PrmRegSdk::fillBuffWithParams(AdbLayoutTreeAdvLegacy* regNode,
                                  std::map<std::string, uint32_t>& params,
                                  std::vector<uint32_t>& buffer,
                                  bool fillIndexesOnly)
{
    int rc = 0;

    // convert to CPU
    for (std::vector<uint32_t>::size_type j = 0; j < buffer.size(); j++)
    {
        buffer[j] = mft_be32_to_cpu((buffer[j]));
    }

    if (!params.empty())
    {
        ParamsFill fill{this, params, &buffer, fillIndexesOnly};
        regNode->traverse_layout("", 0, reinterpret_cast<const uint8_t*>(buffer.data()),
                                 static_cast<uint32_t>(buffer.size() * sizeof(uint32_t)), fillParam, &fill, false,
                                 false, true);
        if (!fill.params.empty())
        {
            MLXREG_SDK_LOG_ERROR("Unknown field '%s' in the supplied register parameters",
                                 fill.params.begin()->first.c_str());
            rc = ERR_CODE_FAILD_TO_PARSE_FIELD;
        }
    }

    if (!rc)
    {
        // Convert to BE32
        for (std::vector<uint32_t>::size_type j = 0; j < buffer.size(); j++)
        {
            buffer[j] = CPU_TO_BE32((buffer[j]));
        }
    }

    return rc;
}

std::vector<uint32_t> PrmRegSdk::genarateBuffer(void* regNode, uint32_t size)
{
    std::vector<uint32_t> buffer;

    uint32_t len = size != 0 ? size >> 2 : (static_cast<AdbLayoutTreeAdvLegacy*>(regNode)->get_size()) >> 5;
    buffer.resize(len);

    for (std::vector<uint32_t>::size_type j = 0; j < len; j++)
    {
        buffer[j] = 0;
    }

    return buffer;
}

int32_t PrmRegSdk::initRegLib()
{
    char* externalAdbPath = getenv(EXTERNAL_ADB_PATH);
    string externalAdbPathStr = "";

    if (!_mf) // a failed start leaves the device open: reuse it
    {
        _mf = mopen(_mstDevStr.c_str());
    }
    if (!_mf)
    {
        int openErrno = errno;
        MLXREG_SDK_LOG_ERROR("Failed to open MST device '%s': %s", _mstDevStr.c_str(), strerror(openErrno));
        setErrorMessage("Failed to open MST device '" + _mstDevStr + "': " + strerror(openErrno));
        return ERR_CODE_FAILD_TO_OPEN_MST_DEV;
    }

    if (externalAdbPath != nullptr)
    {
        externalAdbPathStr = string(externalAdbPath);
    }
    try
    {
        _mlxRegLib = newRegLib(_mf, externalAdbPathStr);
    }
    catch (exception& exc)
    {
        setErrorMessage(exc.what());
        MLXREG_SDK_LOG_ERROR("Failed to init register library for device '%s' (adb '%s', external %d): %s",
                             _mstDevStr.c_str(), externalAdbPathStr.empty() ? "<default>" : externalAdbPathStr.c_str(),
                             (int)_isExternal, exc.what());
        return ERR_CODE_FAILD_TO_INIT_REG_LIB;
    }
    MLXREG_SDK_LOG_DEBUG("Register library ready for device '%s' (adb '%s', external %d)", _mstDevStr.c_str(),
                         externalAdbPathStr.empty() ? "<default>" : externalAdbPathStr.c_str(), (int)_isExternal);
    return 0;
}

int32_t PrmRegSdk::ensureRegLibInitialized()
{
    if (!_mlxRegLib)
    {
        return initRegLib();
    }
    return 0;
}

int32_t PrmRegSdk::processRegisterMethod(AdbLayoutTreeAdvLegacy* regNode,
                                         const std::string& regName,
                                         std::map<std::string, uint32_t>& params,
                                         std::vector<uint32_t>& buffer,
                                         std::vector<uint32_t>& bufferOfSet)
{
    int32_t rc = 0;
    mlxreg::MlxRegLibStatus reg_status = mlxreg::MRLS_SUCCESS;

    switch ((access_type)_method)
    {
        case GET:
        case SET:
            rc = fillBuffWithParams(regNode, params, buffer, false);
            bufferOfSet = buffer;
            break;
        case SET_READ_MODIFY_WRITE:
            // Get the current register state with indexes fields only
            rc = fillBuffWithParams(regNode, params, buffer, true);
            if (rc == 0)
            {
                reg_status = _mlxRegLib->sendRegister(regName, GET, buffer);
                if (reg_status == mlxreg::MRLS_SUCCESS)
                {
                    // Use method set normally, and get all modified fields from the user
                    _method = SET;
                    rc = fillBuffWithParams(regNode, params, buffer, false);
                    bufferOfSet = buffer;
                }
                else
                {
                    MLXREG_SDK_LOG_ERROR(
                      "Read-modify-write: initial GET of register '%s' on device '%s' failed with status %d",
                      regName.c_str(), _mstDevStr.c_str(), (int)reg_status);
                    rc = ERR_CODE_FAILD_TO_SEND_ACCESS_REG;
                }
            }
            break;
        default:
            MLXREG_SDK_LOG_ERROR("Invalid access register method %u for register '%s'", _method, regName.c_str());
            rc = ERR_CODE_INVALID_METHOD;
            break;
    }
    return rc;
}

template<typename F>
int32_t PrmRegSdk::sendRegisterAndPopulateFields(const std::string& regName,
                                                 AdbLayoutTreeAdvLegacy* regNode,
                                                 std::vector<uint32_t>& buffer,
                                                 std::vector<uint32_t>& bufferOfSet,
                                                 F** fields_ptr,
                                                 uint32_t* number_of_fields)
{
    int32_t rc = 0;
    MLXREG_SDK_LOG_DEBUG("Sending register '%s' (method %u, %zu dwords) to device '%s'", regName.c_str(), _method,
                         buffer.size(), _mstDevStr.c_str());
    mlxreg::MlxRegLibStatus reg_status = _mlxRegLib->sendRegister(regName, _method, buffer);
    if (reg_status == mlxreg::MRLS_SUCCESS)
    {
        if (_method == SET)
        {
            buffer = bufferOfSet;
        }

        std::vector<NodeField> subItems;
        rc = getNodeFields(regNode, subItems, (const uint8_t*)buffer.data(), buffer.size() * sizeof(uint32_t));
        if (rc == 0)
        {
            // Realloc according to the number of fields relevant to the response; a failure keeps the caller's array
            F* fields = static_cast<F*>(realloc(*fields_ptr, sizeof(F) * subItems.size()));
            if (!fields && !subItems.empty())
            {
                throw std::bad_alloc();
            }
            *fields_ptr = fields;
            *number_of_fields = subItems.size();
            memset(fields, 0, sizeof(F) * subItems.size());
            for (std::vector<NodeField>::size_type i = 0; i != subItems.size(); i++)
            {
                std::string name = listedName(subItems[i], true);
                uint32_t value = (uint32_t)subItems[i].field.popBuf((u_int8_t*)&buffer[0]);
                strncpy(fields[i].name, name.c_str(), sizeof(fields[i].name) - 1);
                fields[i].name[sizeof(fields[i].name) - 1] = '\0';
                fields[i].value = value;
            }
        }
    }
    else
    {
        MLXREG_SDK_LOG_ERROR("Access register '%s' (method %u) failed on device '%s': status %d, syndrome 0x%x",
                             regName.c_str(), _method, _mstDevStr.c_str(), (int)reg_status, getSyndromeCode());
        rc = ERR_CODE_FAILD_TO_SEND_ACCESS_REG;
    }
    return rc;
}

template int32_t PrmRegSdk::sendRegisterAndPopulateFields<Field>(const std::string& regName,
                                                                 AdbLayoutTreeAdvLegacy* regNode,
                                                                 std::vector<uint32_t>& buffer,
                                                                 std::vector<uint32_t>& bufferOfSet,
                                                                 Field** fields_ptr,
                                                                 uint32_t* number_of_fields);

template int32_t PrmRegSdk::sendRegisterAndPopulateFields<MstPrmRegisterField>(const std::string& regName,
                                                                               AdbLayoutTreeAdvLegacy* regNode,
                                                                               std::vector<uint32_t>& buffer,
                                                                               std::vector<uint32_t>& bufferOfSet,
                                                                               MstPrmRegisterField** fields_ptr,
                                                                               uint32_t* number_of_fields);

int32_t PrmRegSdk::performRegRequest(void* responseOutboxMap)
{
    MLXREG_SDK_LOG_DEBUG("Register request on device '%s': register '%s', method %u, params '%s'", _mstDevStr.c_str(),
                         _regName.c_str(), _method, _paramsStr.c_str());
    int32_t rc = ensureRegLibInitialized();
    AdbLayoutTreeAdvLegacy* regNode = nullptr;

    if (rc == 0)
    {
        try
        {
            regNode = _mlxRegLib->findAdbNode(_regName);
        }
        catch (exception& exc)
        {
            setErrorMessage(exc.what());
            MLXREG_SDK_LOG_ERROR("Register '%s' not found in the adb layout: %s", _regName.c_str(), exc.what());
            rc = ERR_CODE_FAILD_TO_FIND_REG_NODE;
        }
        if (rc == 0 && regNode)
        {
            std::map<std::string, uint32_t> params = parseRegParams(_paramsStr);
            if (!_paramsStr.empty() && params.empty())
            {
                MLXREG_SDK_LOG_ERROR("Failed to parse parameters '%s' for register '%s'", _paramsStr.c_str(),
                                     _regName.c_str());
                rc = ERR_CODE_INVALID_FIELD_ARG;
            }
            if (rc == 0)
            {
                try
                {
                    std::vector<uint32_t> buffer = genarateBuffer(regNode);
                    std::vector<uint32_t> bufferOfSet;

                    rc = processRegisterMethod(regNode, _regName, params, buffer, bufferOfSet);

                    if (rc == 0)
                    {
                        RegisterMap* reqMap = static_cast<RegisterMap*>(responseOutboxMap);

                        // responseBoxField is allocated in sendRegisterAndPopulateFields
                        if (!_response_box_used)
                        {
                            reqMap->fields = nullptr;
                        }
                        _response_box_used = true;

                        rc = sendRegisterAndPopulateFields<Field>(_regName, regNode, buffer, bufferOfSet,
                                                                  &reqMap->fields, &reqMap->number_of_fields);
                    }
                }
                catch (exception& exc)
                {
                    setErrorMessage(exc.what());
                    MLXREG_SDK_LOG_ERROR("Register request for '%s' on device '%s' failed: %s", _regName.c_str(),
                                         _mstDevStr.c_str(), exc.what());
                    rc = ERR_CODE_FAILD_TO_SEND_ACCESS_REG;
                }
            }
        }
    }
    return rc;
}

int32_t PrmRegSdk::showAllRegisters(std::vector<std::string>& registers)
{
    int32_t rc = 0;
    if (!_mlxRegLib)
    {
        rc = initRegLib();
    }
    if (!rc && _mlxRegLib)
    {
        rc = _mlxRegLib->showRegisters(registers);
        if (rc != 0)
        {
            MLXREG_SDK_LOG_ERROR("Failed to enumerate registers on device '%s', rc %d", _mstDevStr.c_str(), rc);
        }
    }
    return rc;
}

void PrmRegSdk::fillRegisterMetadataBasicField(const NodeField& nodeField, void* metadataFieldVoidPtr, bool withParents)
{
    const AdbInstanceAdvLegacy& adbField = nodeField.field;
    MstPrmRegisterFieldMetadata* metadataField = static_cast<MstPrmRegisterFieldMetadata*>(metadataFieldVoidPtr);
    std::string field_name = listedName(nodeField, withParents);
    strncpy(metadataField->name, field_name.c_str(), sizeof(metadataField->name) - 1);
    metadataField->name[sizeof(metadataField->name) - 1] = '\0';
    metadataField->address = (adbField.get_offset() >> 3) & ~0x3;
    metadataField->bitOffset = adbField.startBit();
    metadataField->bitSize = (unsigned int)adbField->fieldDesc->eSize();
    metadataField->accessType = convertRegisterAccessType(mlxreg::RegAccessParser::getAccess(adbField));
}

void PrmRegSdk::fillRegisterMetadataExpandedField(const NodeField& nodeField, void* metadataFieldVoidPtr)
{
    const AdbInstanceAdvLegacy& adbField = nodeField.field;
    MstPrmRegisterFieldExpandedMetadata* expandedField =
      static_cast<MstPrmRegisterFieldExpandedMetadata*>(metadataFieldVoidPtr);
    strncpy(expandedField->description, adbField->fieldDesc->desc.c_str(), sizeof(expandedField->description) - 1);
    strncpy(expandedField->fullPath, nodeField.path.c_str(), sizeof(expandedField->fullPath) - 1);

    auto enum_map = adbField->getEnumMap();
    if (!enum_map.empty())
    {
        expandedField->enums = allocArray<MstPrmRegisterEnum>(enum_map.size());
        expandedField->number_of_enums = enum_map.size();
        uint32_t enumIdx = 0;
        for (const auto& enum_pair : enum_map)
        {
            strncpy(expandedField->enums[enumIdx].name, enum_pair.first.c_str(),
                    sizeof(expandedField->enums[enumIdx].name) - 1);
            expandedField->enums[enumIdx].name[sizeof(expandedField->enums[enumIdx].name) - 1] = '\0';
            expandedField->enums[enumIdx].value = enum_pair.second;
            enumIdx++;
        }
    }
}

template<typename Metadata, typename Field>
int32_t PrmRegSdk::getRegisterMetadataInt(std::string regName, void* responseOutboxMap, bool expanded, bool withParents)
{
    int32_t rc = 0;
    std::vector<NodeField> fields;
    Metadata* reqMap = static_cast<Metadata*>(responseOutboxMap);
    memset(reqMap, 0, sizeof(Metadata));
    try
    {
        if (!_mlxRegLib)
        {
            rc = initRegLib();
        }
        if (!rc && _mlxRegLib)
        {
            _mlxRegLib->set_current_node(regName);
            auto regNode = _mlxRegLib->get_current_node();
            rc = getNodeFields(regNode, fields);
            if (rc != 0)
            {
                return rc;
            }

            strncpy(reqMap->name, regName.c_str(), sizeof(reqMap->name) - 1);
            reqMap->name[sizeof(reqMap->name) - 1] = '\0';
            reqMap->fields = allocArray<Field>(fields.size());
            reqMap->number_of_fields = fields.size(); // set after the allocation, which may throw
            for (std::vector<NodeField>::size_type i = 0; i != fields.size(); i++)
            {
                fillRegisterMetadataBasicField(fields[i], &reqMap->fields[i], withParents);
                if (expanded)
                {
                    fillRegisterMetadataExpandedField(fields[i], &reqMap->fields[i]);
                }
            }
        }
        return rc;
    }
    catch (exception& exc)
    {
        setErrorMessage(exc.what());
        MLXREG_SDK_LOG_ERROR("Failed to read metadata of register '%s' on device '%s': %s", regName.c_str(),
                             _mstDevStr.c_str(), exc.what());
        rc = ERR_CODE_FAILD_TO_FIND_REG_NODE;
    }
    return rc;
}

template int32_t
  PrmRegSdk::getRegisterMetadataInt<MstPrmRegisterMetadata, MstPrmRegisterFieldMetadata>(std::string regName,
                                                                                         void* responseOutboxMap,
                                                                                         bool expanded,
                                                                                         bool withParents);
template int32_t PrmRegSdk::getRegisterMetadataInt<MstPrmRegisterExpandedMetadata, MstPrmRegisterFieldExpandedMetadata>(
  std::string regName,
  void* responseOutboxMap,
  bool expanded,
  bool withParents);

int32_t PrmRegSdk::getRegisterMetadata(const std::string& regName, void* responseOutboxMap, bool withParents)
{
    return getRegisterMetadataInt<MstPrmRegisterMetadata, MstPrmRegisterFieldMetadata>(regName, responseOutboxMap,
                                                                                       false, withParents);
}
int32_t PrmRegSdk::getRegisterExpandedMetadata(const std::string& regName, void* responseOutboxMap)
{
    return getRegisterMetadataInt<MstPrmRegisterExpandedMetadata, MstPrmRegisterFieldExpandedMetadata>(
      regName, responseOutboxMap, true, false);
}

int32_t PrmRegSdk::getRegisterFields(const std::string& regName, void* responseOutboxMap)
{
    int32_t rc = 0;
    std::vector<NodeField> fields;
    MstPrmRegisterMap* reqMap = static_cast<MstPrmRegisterMap*>(responseOutboxMap);
    memset(reqMap, 0, sizeof(MstPrmRegisterMap));
    try
    {
        if (!_mlxRegLib)
        {
            rc = initRegLib();
        }
        if (!rc && _mlxRegLib)
        {
            _mlxRegLib->set_current_node(regName);
            auto regNode = _mlxRegLib->get_current_node();
            rc = getNodeFields(regNode, fields);
            if (rc != 0)
            {
                return rc;
            }

            strncpy(reqMap->name, regName.c_str(), sizeof(reqMap->name) - 1);
            reqMap->name[sizeof(reqMap->name) - 1] = '\0';
            reqMap->fields = allocArray<MstPrmRegisterField>(fields.size());
            reqMap->number_of_fields = fields.size(); // set after the allocation, which may throw
            for (std::vector<NodeField>::size_type i = 0; i != fields.size(); i++)
            {
                std::string name = listedName(fields[i], true);
                snprintf(reqMap->fields[i].name, sizeof(reqMap->fields[i].name), "%s", name.c_str());
                reqMap->fields[i].value = 0;
                reqMap->fields[i].set = false;
            }
        }
    }
    catch (exception& exc)
    {
        setErrorMessage(exc.what());
        MLXREG_SDK_LOG_ERROR("Failed to read fields of register '%s' on device '%s': %s", regName.c_str(),
                             _mstDevStr.c_str(), exc.what());
        rc = ERR_CODE_FAILD_TO_FIND_REG_NODE;
    }
    return rc;
}

// The map's own fields: maps of one register differ, as a sent map holds only the fields of its reply.
uint32_t PrmRegSdk::getFieldIndexAndMap(const std::string& fieldName, uint32_t& fieldIndex, MstPrmRegisterMap* reqMap)
{
    for (fieldIndex = 0; fieldIndex < reqMap->number_of_fields; fieldIndex++)
    {
        if (fieldName == reqMap->fields[fieldIndex].name)
        {
            return 0;
        }
    }
    setErrorMessage("Can't find field name: " + fieldName);
    MLXREG_SDK_LOG_ERROR("Field '%s' is not in the map of register '%s'", fieldName.c_str(), reqMap->name);
    return ERR_CODE_FAILD_TO_PARSE_FIELD;
}

uint32_t PrmRegSdk::setField(const std::string& fieldName, uint32_t value, void* responseOutboxMap)
{
    uint32_t fieldIndex;
    MstPrmRegisterMap* reqMap = static_cast<MstPrmRegisterMap*>(responseOutboxMap);
    uint32_t rc = getFieldIndexAndMap(fieldName, fieldIndex, reqMap);
    if (rc != 0)
    {
        return rc;
    }
    reqMap->fields[fieldIndex].value = value;
    reqMap->fields[fieldIndex].set = true;
    return 0;
}

uint32_t PrmRegSdk::getField(const std::string& fieldName, uint32_t* value, void* responseOutboxMap)
{
    uint32_t fieldIndex;
    MstPrmRegisterMap* reqMap = static_cast<MstPrmRegisterMap*>(responseOutboxMap);
    uint32_t rc = getFieldIndexAndMap(fieldName, fieldIndex, reqMap);
    if (rc != 0)
    {
        return rc;
    }
    *value = reqMap->fields[fieldIndex].value;
    return 0;
}

bool _on_traverse_get_fields(const std::string& calculated_path,
                             uint64_t calculated_offset,
                             uint64_t calculated_value,
                             const AdbInstanceAdvLegacy& instance,
                             void* context)
{
    (void)context;
    (void)calculated_value;
    (void)calculated_path;

    vector<tuple<AdbInstanceAdvLegacy, uint32_t>>* fields_offsets =
      (vector<tuple<AdbInstanceAdvLegacy, uint32_t>>*)context;
    fields_offsets->push_back(make_tuple(instance, calculated_offset));

    return false; // continue traversal
}

int32_t PrmRegSdk::performRawRegRequest(void* buffer, const uint32_t size)
{
    int32_t rc = 0;
    mlxreg::MlxRegLibStatus reg_status = mlxreg::MRLS_SUCCESS;
    AdbLayoutTreeAdvLegacy* regNode = nullptr;
    vector<uint32_t> outBuffer;
    vector<tuple<AdbInstanceAdvLegacy, uint32_t>> fields_offsets;

    MLXREG_SDK_LOG_DEBUG("Raw register request on device '%s': register id 0x%x, method %u, buffer size %u",
                         _mstDevStr.c_str(), (unsigned int)_regId, _method, size);

    if ((access_type)_method != GET && (access_type)_method != SET)
    {
        MLXREG_SDK_LOG_ERROR("Invalid method %u for raw access of register id 0x%x (only GET/SET are supported)",
                             _method, (unsigned int)_regId);
        rc = ERR_CODE_INVALID_METHOD;
    }

    if (rc == 0)
    {
        rc = ensureRegLibInitialized();
    }

    if (rc == 0)
    {
        try
        {
            regNode = _mlxRegLib->findAdbNode(_regId);
        }
        catch (exception& exc)
        {
            setErrorMessage(exc.what());
            MLXREG_SDK_LOG_ERROR("Register id 0x%x not found in the adb layout: %s", (unsigned int)_regId, exc.what());
            rc = ERR_CODE_FAILD_TO_FIND_REG_NODE;
        }
    }

    if (rc == 0)
    {
        outBuffer = genarateBuffer(regNode, size);

        regNode->traverse_layout("", 0, nullptr, size, _on_traverse_get_fields, &fields_offsets, false, false);

        for (auto field_offset : fields_offsets)
        {
            auto field = get<0>(field_offset);
            auto offset = get<1>(field_offset);
            auto value =
              pop_from_buf_le(static_cast<uint8_t*>(buffer), offset, field->get_size(), field->isPartOfArray());
            updateBuffer(offset, field->get_size(), value, outBuffer);
        }
        // Convert to BE32
        for (std::vector<uint32_t>::size_type j = 0; j < outBuffer.size(); j++)
        {
            outBuffer[j] = CPU_TO_BE32((outBuffer[j]));
        }

        try
        {
            reg_status = _mlxRegLib->sendRegister(_regId, _method, outBuffer);
            if (reg_status != mlxreg::MRLS_SUCCESS)
            {
                MLXREG_SDK_LOG_ERROR(
                  "Raw access register 0x%x (method %u) failed on device '%s': status %d, syndrome 0x%x",
                  (unsigned int)_regId, _method, _mstDevStr.c_str(), (int)reg_status, getSyndromeCode());
                rc = ERR_CODE_FAILD_TO_SEND_ACCESS_REG;
            }
        }
        catch (exception& exc)
        {
            setErrorMessage(exc.what());
            MLXREG_SDK_LOG_ERROR("Raw access of register 0x%x on device '%s' failed: %s", (unsigned int)_regId,
                                 _mstDevStr.c_str(), exc.what());
            rc = ERR_CODE_FAILD_TO_SEND_ACCESS_REG;
        }
        // Convert to BE32
        for (std::vector<uint32_t>::size_type j = 0; j < outBuffer.size(); j++)
        {
            outBuffer[j] = CPU_TO_BE32((outBuffer[j]));
        }

        for (auto field_offset : fields_offsets)
        {
            auto field = get<0>(field_offset);
            auto offset = get<1>(field_offset);
            auto field_size = field->get_size();
            auto value = extractFromBuffer(offset, field_size, outBuffer, field_size != 32 && field->isPartOfArray());
            push_to_buf(static_cast<uint8_t*>(buffer), offset, field_size, value);
        }
    }

    if (rc == 0 || rc == ERR_CODE_FAILD_TO_SEND_ACCESS_REG)
    {
        mlxreg::MlxRegLib::handle_buffer_endianness(buffer, size);
    }

    return rc;
}

std::map<std::string, uint32_t> PrmRegSdk::parseRegParams(void* registerMap)
{
    std::map<std::string, uint32_t> params;

    for (unsigned int i = 0; i < static_cast<MstPrmRegisterMap*>(registerMap)->number_of_fields; i++)
    {
        if (static_cast<MstPrmRegisterMap*>(registerMap)->fields[i].set)
        {
            params[static_cast<MstPrmRegisterMap*>(registerMap)->fields[i].name] =
              static_cast<MstPrmRegisterMap*>(registerMap)->fields[i].value;
        }
    }

    return params;
}

int32_t PrmRegSdk::performRegRequestUsingMap(void* registerMap)
{
    MstPrmRegisterMap* reqMap = static_cast<MstPrmRegisterMap*>(registerMap);
    std::string regName = reqMap->name;
    MLXREG_SDK_LOG_DEBUG("Register request via map on device '%s': register '%s', method %u", _mstDevStr.c_str(),
                         regName.c_str(), _method);
    int32_t rc = ensureRegLibInitialized();
    AdbLayoutTreeAdvLegacy* regNode = nullptr;

    if (rc == 0)
    {
        try
        {
            regNode = _mlxRegLib->findAdbNode(regName);
        }
        catch (exception& exc)
        {
            setErrorMessage(exc.what());
            MLXREG_SDK_LOG_ERROR("Register '%s' not found in the adb layout: %s", regName.c_str(), exc.what());
            rc = ERR_CODE_FAILD_TO_FIND_REG_NODE;
        }
        if (rc == 0 && regNode)
        {
            std::map<std::string, uint32_t> params = parseRegParams(registerMap);
            if (rc == 0)
            {
                try
                {
                    std::vector<uint32_t> buffer = genarateBuffer(regNode);
                    std::vector<uint32_t> bufferOfSet;

                    rc = processRegisterMethod(regNode, regName, params, buffer, bufferOfSet);

                    if (rc == 0)
                    {
                        rc = sendRegisterAndPopulateFields<MstPrmRegisterField>(
                          regName, regNode, buffer, bufferOfSet, &reqMap->fields, &reqMap->number_of_fields);
                    }
                }
                catch (exception& exc)
                {
                    setErrorMessage(exc.what());
                    MLXREG_SDK_LOG_ERROR("Register request via map for '%s' on device '%s' failed: %s", regName.c_str(),
                                         _mstDevStr.c_str(), exc.what());
                    rc = ERR_CODE_FAILD_TO_SEND_ACCESS_REG;
                }
            }
        }
    }

    return rc;
}

std::string PrmRegSdk::getErrorMessage()
{
    return _errorMessage;
}

void PrmRegSdk::setErrorMessage(const std::string& errorMessage)
{
    _errorMessage = errorMessage;
}

void free_register_metadata(MstPrmRegisterMetadata* registerMetadata)
{
    if (registerMetadata)
    {
        if (registerMetadata->fields)
        {
            free(registerMetadata->fields);
        }
        registerMetadata->fields = NULL;
    }
}

void free_register_field_expanded_metadata(MstPrmRegisterExpandedMetadata* registerMetadata)
{
    if (registerMetadata)
    {
        if (registerMetadata->fields)
        {
            for (unsigned int i = 0; i < registerMetadata->number_of_fields; i++)
            {
                if (registerMetadata->fields[i].enums)
                {
                    free(registerMetadata->fields[i].enums);
                }
            }
            free(registerMetadata->fields);
        }
        registerMetadata->fields = NULL;
    }
}

void free_register_map(MstPrmRegisterMap* registerMap)
{
    if (registerMap)
    {
        if (registerMap->fields)
        {
            free(registerMap->fields);
        }
        registerMap->fields = NULL;
    }
}

mfile* PrmRegSdk::getMFile()
{
    ensureRegLibInitialized();
    return _mf;
}

uint32_t PrmRegSdk::getSyndromeCode()
{
    if (!_mf)
    {
        return 0;
    }
    return _mf->icmd.syndrome;
}
