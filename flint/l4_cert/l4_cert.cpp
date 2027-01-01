/*
 * Copyright (c) 2026 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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

#include "flint/l4_cert/l4_cert.h"

#include <json/reader.h>
#include <json/value.h>
#include <json/writer.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <memory>

#include "dev_mgt/tools_dev_types.h"
#include "fw_comps_mgr/fw_comps_mgr.h"
#include "mlxfwops/lib/mlxfwops_com.h"
#include "nvtoolslogger/NvToolsLogger.h"
#include "mft_utils/mft_utils.h"
#include "pldm_utils/pldm_utils.h"
#include "reg_access/mcam_capabilities.h"
#include "reg_access/reg_ids.h"
#include "reg_access/reg_access.h"


namespace
{
// The register ID of MRFV, for the MCAM check.
const unsigned MCAM_REG_ID_MRFV = 0x906D;

// The bytes as hex text, for the DEBUG prints.
std::string hexText(const std::vector<u_int8_t>& bytes)
{
    std::string text;
    char two[3];
    for (size_t i = 0; i < bytes.size(); i++)
    {
        snprintf(two, sizeof(two), "%02X", bytes[i]);
        text += two;
    }
    return text;
}

// Standard base64 (RFC 4648, with padding), for the certificate file. Flint has no base64 helper of its own.
const char BASE64_ALPHABET[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

std::string base64Encode(const u_int8_t* data, size_t size)
{
    std::string out;
    for (size_t i = 0; i < size; i += 3)
    {
        u_int32_t chunk = (u_int32_t)data[i] << 16;
        chunk |= (i + 1 < size) ? (u_int32_t)data[i + 1] << 8 : 0;
        chunk |= (i + 2 < size) ? (u_int32_t)data[i + 2] : 0;
        out += BASE64_ALPHABET[(chunk >> 18) & 0x3F];
        out += BASE64_ALPHABET[(chunk >> 12) & 0x3F];
        out += (i + 1 < size) ? BASE64_ALPHABET[(chunk >> 6) & 0x3F] : '=';
        out += (i + 2 < size) ? BASE64_ALPHABET[chunk & 0x3F] : '=';
    }
    return out;
}

// White space is skipped. Anything else that is not in the alphabet, or a wrong padding, fails.
bool base64Decode(const std::string& text, std::vector<u_int8_t>& out)
{
    out.clear();
    u_int32_t chunk = 0;
    int count = 0;
    int padding = 0;
    for (size_t i = 0; i < text.size(); i++)
    {
        const char c = text[i];
        if (isspace((unsigned char)c))
        {
            continue;
        }
        if (c == '=')
        {
            padding++;
            continue;
        }
        const char* pos = (c != '\0') ? strchr(BASE64_ALPHABET, c) : NULL;
        if (pos == NULL || padding > 0)
        {
            return false;
        }
        chunk = (chunk << 6) | (u_int32_t)(pos - BASE64_ALPHABET);
        if (++count == 4)
        {
            out.push_back((u_int8_t)(chunk >> 16));
            out.push_back((u_int8_t)(chunk >> 8));
            out.push_back((u_int8_t)chunk);
            chunk = 0;
            count = 0;
        }
    }
    if (count == 1 || padding > 2 || (count == 0) != (padding == 0) || (count > 0 && count + padding != 4))
    {
        return false;
    }
    if (count == 2)
    {
        out.push_back((u_int8_t)(chunk >> 4));
    }
    else if (count == 3)
    {
        out.push_back((u_int8_t)(chunk >> 10));
        out.push_back((u_int8_t)(chunk >> 2));
    }
    return true;
}

// The MCC error codes of FW for a failure in the APPLY step of a burn.
const unsigned MCC_ERR_FLASH_ERASE = 0x10;
const unsigned MCC_ERR_ACCESS_FLASH = 0x21;
} // namespace

bool L4CertOps::checkCert(const std::vector<u_int8_t>& der)
{
    // The header is 30 82 and the length of the body.
    static const u_int8_t header[HEADER_LEN] = {0x30, 0x82, BODY_LEN >> 8, BODY_LEN & 0xFF};
    if (der.size() < HEADER_LEN || !std::equal(header, header + HEADER_LEN, der.begin()))
    {
        errmsg(L4_ERR_PRE_BURN_CHECK, L4_CERT_ERR_HEADER);
        return false;
    }
    if (der.size() != TOTAL_LEN)
    {
        errmsg(L4_ERR_PRE_BURN_CHECK, L4_CERT_ERR_SIZE, (unsigned)der.size(), (unsigned)TOTAL_LEN);
        return false;
    }
    return true;
}

const char* L4CertOps::flagNotForOperation(const std::string& operation, bool hasOutputFile)
{
    const bool burns = operation == "burn" || operation == "provision";
    if (hasOutputFile && burns)
    {
        return "--output_file";
    }
    return NULL;
}

void L4CertOps::appendCrc(std::vector<u_int8_t>& der)
{
    u_int32_t crc = pldm_crc32(der.empty() ? NULL : &der[0], der.size());
    for (int i = 0; i < CRC_LEN; i++)
    {
        der.push_back((u_int8_t)((crc >> (8 * i)) & 0xFF));
    }
}

bool L4CertOps::ultText(const u_int8_t lot[ULT_LOT_LEN], u_int8_t wafer, u_int8_t x, u_int8_t y, std::string& text)
{
    std::string lotText;
    // The lot is the lot bytes up to the first 00 (6 to 8 characters).
    for (int i = 0; i < ULT_LOT_LEN && lot[i] != 0; i++)
    {
        if (!isalnum(lot[i]))
        {
            return false;
        }
        lotText += (char)lot[i];
    }
    if (lotText.size() < (size_t)ULT_LOT_MIN_LEN)
    {
        return false;
    }
    text = lotText + "_" + std::to_string(wafer) + "_" + std::to_string(x) + "_" + std::to_string(y);
    return true;
}

std::string L4CertOps::mdirText(const u_int32_t deviceId[MDIR_DWORDS])
{
    std::string text;
    for (int i = 0; i < MDIR_DWORDS; i++)
    {
        std::string dword = mft_utils::ToHexString(deviceId[i], 8, false);
        std::transform(dword.begin(), dword.end(), dword.begin(), ::toupper);
        text += dword;
    }
    return text;
}

bool L4CertOps::readUlt(mfile* mf, std::string& ult)
{
    bool supported = false;
    reg_access_status_t mcamRc = isRegisterValidAccordingToMcamReg(mf, MCAM_REG_ID_MRFV, &supported);
    if (mcamRc != ME_OK)
    {
        errmsg(L4_ERR_IDENTIFIER_UNAVAILABLE, L4_CERT_ERR_READ_ULT, reg_access_err2str(mcamRc));
        return false;
    }
    if (!supported)
    {
        errmsg(L4_ERR_IDENTIFIER_UNAVAILABLE, L4_CERT_ERR_READ_ULT,
               "the MRFV register is not supported by this device");
        return false;
    }
    struct reg_access_hca_MRFV_ext mrfv;
    memset(&mrfv, 0, sizeof(mrfv));
    mrfv.fuse_id = ULT_FUSE_ID;
    reg_access_status_t rc = reg_access_mrfv(mf, REG_ACCESS_METHOD_GET, &mrfv);
    if (rc != ME_OK)
    {
        errmsg(L4_ERR_IDENTIFIER_UNAVAILABLE, L4_CERT_ERR_READ_ULT, reg_access_err2str(rc));
        return false;
    }
    MLXFWOPS_LOG_DEBUG("MRFV fuse %d: v=%d fm=%d fm2=%d", ULT_FUSE_ID, mrfv.v, mrfv.fm, mrfv.fm2);
    const struct reg_access_hca_MRFV_ULT_ext& raw = mrfv.data.MRFV_ULT_ext;
    MLXFWOPS_LOG_DEBUG("ULT lot %02x %02x %02x %02x %02x %02x %02x %02x, "
                       "wafer %d, x %d, y %d",
                       raw.ult_lot_digit_1, raw.ult_lot_digit_2, raw.ult_lot_digit_3, raw.ult_lot_digit_4,
                       raw.ult_lot_digit_5, raw.ult_lot_digit_6, raw.ult_lot_digit_7, raw.ult_lot_digit_8,
                       raw.ult_wafer_number, raw.ult_x, raw.ult_y);
    if (!mrfv.v)
    {
        errmsg(L4_ERR_IDENTIFIER_UNAVAILABLE, L4_CERT_ERR_READ_ULT, "the fuse is not valid");
        return false;
    }
    if (mrfv.fm || mrfv.fm2)
    {
        errmsg(L4_ERR_IDENTIFIER_UNAVAILABLE, L4_CERT_ERR_READ_ULT, "the fuse values do not match");
        return false;
    }
    const struct reg_access_hca_MRFV_ULT_ext& f = mrfv.data.MRFV_ULT_ext;
    const u_int8_t lot[ULT_LOT_LEN] = {f.ult_lot_digit_1, f.ult_lot_digit_2, f.ult_lot_digit_3, f.ult_lot_digit_4,
                                       f.ult_lot_digit_5, f.ult_lot_digit_6, f.ult_lot_digit_7, f.ult_lot_digit_8};
    if (!ultText(lot, f.ult_wafer_number, f.ult_x, f.ult_y, ult))
    {
        errmsg(L4_ERR_IDENTIFIER_UNAVAILABLE, L4_CERT_ERR_READ_ULT, "the fields of the register do not form a ULT");
        return false;
    }
    return true;
}

bool L4CertOps::readMdir(mfile* mf, std::string& mdirDevId)
{
    bool supported = false;
    reg_access_status_t mcamRc = isRegisterValidAccordingToMcamReg(mf, REG_ID_MDIR, &supported);
    if (mcamRc != ME_OK)
    {
        errmsg(L4_ERR_IDENTIFIER_UNAVAILABLE, L4_CERT_ERR_READ_MDIR, reg_access_err2str(mcamRc));
        return false;
    }
    if (!supported)
    {
        errmsg(L4_ERR_IDENTIFIER_UNAVAILABLE, L4_CERT_ERR_READ_MDIR,
               "the MDIR register is not supported by this device");
        return false;
    }
    struct reg_access_hca_mdir_reg_ext reg;
    memset(&reg, 0, sizeof(reg));
    reg_access_status_t rc = reg_access_mdir(mf, REG_ACCESS_METHOD_GET, &reg);
    if (rc != ME_OK)
    {
        errmsg(L4_ERR_IDENTIFIER_UNAVAILABLE, L4_CERT_ERR_READ_MDIR, reg_access_err2str(rc));
        return false;
    }
    mdirDevId = mdirText(reg.device_id);
    return true;
}

bool L4CertOps::readCopy(mfile* mf, int copy, std::vector<u_int8_t>& der)
{
    FwCompsMgr compsMgr(mf, FwCompsMgr::DEVICE_HCA_SWITCH, copy);
    FwComponent component;
    // MCQS tells a copy with no certificate (or a bad header) from a
    // copy that is present, so the dump can say "no certificate".
    // Any other error is reported by the read itself.
    if (!compsMgr.IsDevicePresent(FwComponent::COMPID_L4_CERTIFICATE) &&
        compsMgr.getLastError() == FWCOMPS_DEVICE_NOT_PRESENT)
    {
        errmsg(L4_ERR_DUMP, L4_CERT_ERR_NO_CERT, copy);
        return false;
    }
    if (!compsMgr.readComponent(FwComponent::COMPID_L4_CERTIFICATE, component))
    {
        const char* reason = (const char*)compsMgr.getLastErrMsg();
        if (compsMgr.getLastError() == FWCOMPS_MCC_FW_BURN_REJECTED_CERT_METADATA)
        {
            // FW answers with one code for a bad header, a bad CRC and a copy with no certificate.
            reason = "the copy has no valid certificate (a bad header, a bad CRC, or none was burned)";
        }
        errmsg(L4_ERR_DUMP, L4_CERT_ERR_READ_COPY, copy, reason != NULL ? reason : "unknown error");
        return false;
    }
    der = component.getData();
    return true;
}

bool L4CertOps::verifyCopies(mfile* mf, const std::vector<u_int8_t>& burned)
{
    // Each copy is compared with the certificate that was burned, so the message
    // names the copy, and a copy that kept the old certificate is caught.
    for (int copy = 0; copy < 2; copy++)
    {
        std::vector<u_int8_t> read;
        if (!readCopy(mf, copy, read))
        {
            const std::string reason = err();
            errmsg(L4_ERR_VERIFY, "%s", reason.c_str());
            return false;
        }
        if (read != burned)
        {
            errmsg(L4_ERR_VERIFY, L4_CERT_ERR_COPY_DIFFERS, copy);
            return false;
        }
    }
    return true;
}

const char* L4CertOps::idTypeName(L4IdType type)
{
    switch (type)
    {
        case L4_ID_ULT:
            return "ULT";
        case L4_ID_MDIR_DEVID:
            return "MDIR_DEVID";
        case L4_ID_SN:
            return "SN";
    }
    return "";
}

bool L4CertOps::parseIdType(const std::string& name, L4IdType& type)
{
    std::string upper = name;
    std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
    if (upper == "ULT")
    {
        type = L4_ID_ULT;
    }
    else if (upper == "MDIR_DEVID")
    {
        type = L4_ID_MDIR_DEVID;
    }
    else if (upper == "SN")
    {
        type = L4_ID_SN;
    }
    else
    {
        errmsg(L4_ERR_USAGE, L4_CERT_ERR_ID_TYPE, name.c_str());
        return false;
    }
    return true;
}

bool L4CertOps::deviceFamily(mfile* mf, std::string& family)
{
    dm_dev_id_t type = DeviceConnectX9;
    u_int32_t devId = 0;
    u_int32_t chipRev = 0;
    if (dm_get_device_id(mf, &type, &devId, &chipRev) != 0)
    {
        errmsg(L4_ERR_DEVICE_UNSUPPORTED, L4_CERT_ERR_DEVICE_TYPE);
        return false;
    }
    if (type == DeviceConnectX9)
    {
        family = L4_FAMILY_CX9;
    }
    else if (type == DeviceBlueField4)
    {
        // Every BlueField-4 uses the BF4U family.
        family = L4_FAMILY_BF4U;
    }
    else
    {
        errmsg(L4_ERR_DEVICE_UNSUPPORTED, L4_CERT_ERR_DEVICE_UNSUPPORTED);
        return false;
    }
    return true;
}

bool L4CertOps::identify(mfile* mf, const L4IdChoice& choice, L4Identity& identity)
{
    // The device must be ConnectX-9 or BlueField-4. Its family goes with the
    // identifier. With a key and no device there is nothing to check.
    if (mf != NULL && !deviceFamily(mf, identity.family))
    {
        return false;
    }
    if (!choice.chosen)
    {
        // The default is the ULT, with the MDIR_DEVID as the fallback.
        identity.type = L4_ID_ULT;
        if (readUlt(mf, identity.value))
        {
            return true;
        }
        const std::string ultError = err();
        printf("-I- %s Using the MDIR_DEVID.\n", ultError.c_str());
        identity.type = L4_ID_MDIR_DEVID;
        if (readMdir(mf, identity.value))
        {
            return true;
        }
        const std::string mdirError = err();
        errmsg(L4_ERR_IDENTIFIER_UNAVAILABLE, L4_CERT_ERR_NO_IDENTIFIER, ultError.c_str(), mdirError.c_str());
        return false;
    }
    identity.type = choice.type;
    if (!choice.key.empty())
    {
        identity.value = choice.key;
        return true;
    }
    switch (choice.type)
    {
        case L4_ID_ULT:
            return readUlt(mf, identity.value);
        case L4_ID_MDIR_DEVID:
            return readMdir(mf, identity.value);
        case L4_ID_SN:
            break;
    }
    errmsg(L4_ERR_USAGE, L4_CERT_ERR_SN_MISSING);
    return false;
}

bool L4CertOps::isRejectionOfTheCertificate(fw_comps_error_t error)
{
    return error == FWCOMPS_MCC_FW_BURN_REJECTED_CERT_METADATA;
}

bool L4CertOps::burnCert(mfile* mf, const std::vector<u_int8_t>& der)
{
    std::vector<u_int8_t> withCrc = der;
    appendCrc(withCrc);
    FwCompsMgr compsMgr(mf, FwCompsMgr::DEVICE_HCA_SWITCH, 0);
    // FW applies the certificate by itself after the verify, so the activation step is skipped.
    compsMgr.SetBurnSteps(false, true);
    FwComponent component;
    component.init(withCrc, (u_int32_t)withCrc.size(), FwComponent::COMPID_L4_CERTIFICATE);
    if (!compsMgr.burnComponents(component))
    {
        const char* reason = (const char*)compsMgr.getLastErrMsg();
        if (reason == NULL)
        {
            reason = "unknown error";
        }
        const fw_comps_error_t error = compsMgr.getLastError();
        // The MCC error code of FW, for the message. Other errors have none.
        const bool hasCode = error >= FWCOMPS_MCC_ERR_CODES;
        const unsigned code = hasCode ? (unsigned)(error - FWCOMPS_MCC_ERR_CODES) : 0;
        if (isRejectionOfTheCertificate(error))
        {
            errmsg(L4_ERR_BURN_REJECTED, L4_CERT_ERR_REJECTED, code);
        }
        else if (hasCode && (code == MCC_ERR_FLASH_ERASE || code == MCC_ERR_ACCESS_FLASH))
        {
            // A failure in APPLY: FW may have left one of the copies invalid.
            errmsg(L4_ERR_BURN_WRITE, L4_CERT_ERR_BURN_APPLY, reason, code);
        }
        else if (hasCode)
        {
            errmsg(L4_ERR_BURN_WRITE, L4_CERT_ERR_BURN_CODE, reason, code);
        }
        else
        {
            errmsg(L4_ERR_BURN_WRITE, L4_CERT_ERR_BURN, reason);
        }
        return false;
    }
    return true;
}

bool L4CertOps::dumpCopies(mfile* mf, L4DumpResult& result)
{
    for (int copy = 0; copy < 2; copy++)
    {
        L4CopyResult& one = result.copy[copy];
        one = L4CopyResult();
        one.ok = readCopy(mf, copy, one.der);
        if (!one.ok)
        {
            one.error = err();
            one.der.clear();
        }
    }
    if (!result.copy[0].ok || !result.copy[1].ok)
    {
        return false;
    }
    if (result.copy[0].der != result.copy[1].der)
    {
        errmsg(L4_ERR_DUMP, L4_CERT_ERR_DUMP_DIFFER);
        return false;
    }
    return true;
}

std::string L4CertOps::identityToJson(const L4Identity& identity)
{
    Json::Value root;
    root["identifier_type"] = idTypeName(identity.type);
    root["identifier"] = identity.value;
    if (!identity.family.empty())
    {
        root["product_family"] = identity.family;
    }
    Json::StyledWriter writer;
    return writer.write(root);
}

bool L4CertOps::identityFromJson(const std::string& text, L4Identity& identity)
{
    Json::Value root;
    Json::CharReaderBuilder builder;
    std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
    std::string errs;
    if (!reader->parse(text.data(), text.data() + text.size(), &root, &errs) || !root.isObject())
    {
        errmsg(L4_ERR_USAGE, L4_CERT_ERR_ID_FILE, "it is not a JSON object");
        return false;
    }
    if (!root.isMember("identifier_type") || !root["identifier_type"].isString())
    {
        errmsg(L4_ERR_USAGE, L4_CERT_ERR_ID_FILE, "identifier_type is missing");
        return false;
    }
    std::string value;
    if (root.isMember("identifier") && root["identifier"].isString())
    {
        value = root["identifier"].asString();
    }
    else if (root.isMember("value") && root["value"].isString())
    {
        value = root["value"].asString();
    }
    if (value.empty())
    {
        errmsg(L4_ERR_USAGE, L4_CERT_ERR_ID_FILE, "identifier is missing");
        return false;
    }
    L4IdType type;
    if (!parseIdType(root["identifier_type"].asString(), type))
    {
        return false;
    }
    identity.type = type;
    identity.value = value;
    identity.family.clear();
    if (root.isMember("product_family") && root["product_family"].isString())
    {
        identity.family = root["product_family"].asString();
        // The family names a folder of the token cache and the bucket of the
        // request, so only the known ones pass.
        if (identity.family != L4_FAMILY_CX9 && identity.family != L4_FAMILY_BF4U)
        {
            identity.family.clear();
            errmsg(L4_ERR_USAGE, L4_CERT_ERR_ID_FILE, "product_family must be CX9 or BF4U");
            return false;
        }
    }
    return true;
}

bool L4CertOps::certificateToJson(const L4Identity& identity, const std::vector<u_int8_t>& der, std::string& json)
{
    std::string encoded;
    if (!der.empty())
    {
        encoded = base64Encode(&der[0], der.size());
    }
    if (encoded.empty())
    {
        errmsg(L4_ERR_USAGE, L4_CERT_ERR_CERT_FILE, "the certificate cannot be encoded");
        return false;
    }
    Json::Value root;
    root["identifier_type"] = idTypeName(identity.type);
    root["identifier"] = identity.value;
    root["certificate_der_base64"] = encoded;
    Json::StyledWriter writer;
    json = writer.write(root);
    return true;
}

bool L4CertOps::certificateFromFile(const std::vector<u_int8_t>& file, std::vector<u_int8_t>& der)
{
    size_t first = 0;
    while (first < file.size() && isspace(file[first]))
    {
        first++;
    }
    if (first >= file.size() || file[first] != '{')
    {
        der = file; // a raw DER
        return true;
    }
    Json::Value root;
    Json::CharReaderBuilder builder;
    std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
    std::string errs;
    const char* begin = reinterpret_cast<const char*>(file.data());
    if (!reader->parse(begin, begin + file.size(), &root, &errs) || !root.isObject())
    {
        errmsg(L4_ERR_USAGE, L4_CERT_ERR_CERT_FILE, "it is not a JSON object");
        return false;
    }
    if (!root.isMember("certificate_der_base64") || !root["certificate_der_base64"].isString())
    {
        errmsg(L4_ERR_USAGE, L4_CERT_ERR_CERT_FILE, "certificate_der_base64 is missing");
        return false;
    }
    std::vector<u_int8_t> decoded;
    if (!base64Decode(root["certificate_der_base64"].asString(), decoded) || decoded.empty())
    {
        errmsg(L4_ERR_USAGE, L4_CERT_ERR_CERT_FILE, "the certificate is not valid base64");
        return false;
    }
    der = decoded;
    return true;
}

bool L4CertOps::readEcid(mfile*, std::vector<u_int8_t>& ecid)
{
    ecid.clear();
    errmsg(L4_ERR_PRE_BURN_CHECK, L4_CERT_ERR_ECID_UNSUPPORTED);
    return false;
}

bool L4CertOps::checkBeforeBurn(mfile* mf, const std::vector<u_int8_t>& der)
{
    if (!checkCert(der))
    {
        return false;
    }
    std::vector<u_int8_t> ecid;
    if (!readEcid(mf, ecid))
    {
        return false;
    }
    // The comparison of the ECID with the serial number of the certificate is not available in this build, so
    // the burn stops here even when the ECID is read.
    MLXFWOPS_LOG_DEBUG("Device ECID %s", hexText(ecid).c_str());
    errmsg(L4_ERR_PRE_BURN_CHECK, L4_CERT_ERR_ECID_COMPARE_UNSUPPORTED);
    return false;
}
