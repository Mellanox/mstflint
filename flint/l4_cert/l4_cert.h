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

#pragma once

#include <string>
#include <vector>

#include "flint/err_msgs.h"
#include "fw_comps_mgr/fw_comps_mgr.h"
#include "mlxfwops/lib/flint_base.h"
#include "mtcr.h"

// The product families that have an L4 certificate. The family is the bucket of the certificate service.
#define L4_FAMILY_CX9 "CX9"
#define L4_FAMILY_BF4U "BF4U"

enum L4CertErrCode
{
    L4_ERR_PRE_BURN_CHECK = 1,
    L4_ERR_IDENTIFIER_UNAVAILABLE = 2,
    L4_ERR_DUMP = 3,
    L4_ERR_VERIFY = 4,
    L4_ERR_USAGE = 5,
    L4_ERR_BURN_WRITE = 6,
    L4_ERR_BURN_REJECTED = 7,
    L4_ERR_DEVICE_UNSUPPORTED = 8
};

enum L4IdType
{
    L4_ID_ULT,
    L4_ID_MDIR_DEVID,
    L4_ID_SN
};

struct L4Identity
{
    L4Identity() : type(L4_ID_MDIR_DEVID) {}
    L4IdType type;
    std::string value;
    std::string family; // the product family: CX9 or BF4U
};

// The result of reading one copy of the certificate, and of the dump of both copies.
struct L4CopyResult
{
    L4CopyResult() : ok(false) {}
    bool ok;
    std::vector<u_int8_t> der;
    std::string error;
};

struct L4DumpResult
{
    L4CopyResult copy[2];
};

// What the user asked for: nothing, a type that is read from the device, or a type with its key.
struct L4IdChoice
{
    L4IdChoice() : chosen(false), type(L4_ID_ULT) {}
    bool chosen;
    L4IdType type;
    std::string key; // empty: read the identifier from the device
};

// The stages of the L4 certificate flow. Every stage returns true on success, and sets err() otherwise.
class L4CertOps : public FlintErrMsg
{
public:
    // The format of the certificate.
    enum
    {
        HEADER_LEN = 4,
        BODY_LEN = 0x1E1E,
        TOTAL_LEN = HEADER_LEN + BODY_LEN,
        CRC_LEN = 4,
        ECID_LEN = 12
    };

    // The ULT, read from MRFV.
    enum
    {
        ULT_FUSE_ID = 1,
        ULT_LOT_LEN = 8,
        ULT_LOT_MIN_LEN = 6
    };

    // The MDIR register.
    enum
    {
        MDIR_DWORDS = 8
    };

    // The flag that the operation does not accept, or NULL if all are accepted. --output_file is not for the
    // operations that burn (burn, provision).
    static const char* flagNotForOperation(const std::string& operation, bool hasOutputFile);

    // The name of an identifier type: ULT, MDIR_DEVID or SN.
    static const char* idTypeName(L4IdType type);

    // Parses the name of an identifier type, in any case.
    bool parseIdType(const std::string& name, L4IdType& type);

    // The product family of the device: CX9 for ConnectX-9, BF4U for BlueField-4.
    // Any other device fails. Every BlueField-4 uses the BF4U family.
    bool deviceFamily(mfile* mf, std::string& family);

    // Finds the identifier of the device.
    // - A type with a key: the key is used as it is, and nothing is read from the device.
    // - A type without a key: the identifier is read from the device, with no fallback. The SN cannot be read.
    // - No choice: ULT is the default, with MDIR_DEVID as the fallback.
    bool identify(mfile* mf, const L4IdChoice& choice, L4Identity& identity);

    // Reads the MDIR_DEVID of the device: the 8 dwords of the MDIR register as 64 uppercase hex characters.
    bool readMdir(mfile* mf, std::string& mdirDevId);

    // Reads the ULT of the device from MRFV (fuse_id 1). It is valid only if the read succeeds, the valid
    // bit is set, and the fuse mismatch bits are clear.
    bool readUlt(mfile* mf, std::string& ult);

    // Burns the certificate over MCC to component 0x25. The CRC-32 is appended here. FW checks the certificate and
    // writes both copies by itself, so no ACTIVATE is sent. A failure is reported as it is, with no retry:
    // L4_ERR_BURN_REJECTED if FW refused the certificate itself, L4_ERR_BURN_WRITE for any other failure.
    bool burnCert(mfile* mf, const std::vector<u_int8_t>& der);

    // True when FW refused the certificate itself: component 0x25 returns only
    // 0x1C for it (a bad header, CRC or size).
    static bool isRejectionOfTheCertificate(fw_comps_error_t error);

    // Reads the certificate of one copy (0 or 1) through the MCC component. FW checks the header and the CRC
    // of the copy itself, and returns the DER without the CRC and the padding.
    bool readCopy(mfile* mf, int copy, std::vector<u_int8_t>& der);

    // Reads both copies after a burn. Each one must equal the certificate that was burned.
    bool verifyCopies(mfile* mf, const std::vector<u_int8_t>& burned);

    // Reads both copies, each on its own, so a failure of one does not hide the other. True only if both are read
    // and identical. The result tells each copy apart, for the files and the messages of the command.
    bool dumpCopies(mfile* mf, L4DumpResult& result);

    // The identifier file written by identify and read by fetch: {"identifier_type": ..., "identifier": ...}.
    // On reading, "value" is accepted as the name of the identifier too.
    static std::string identityToJson(const L4Identity& identity);
    bool identityFromJson(const std::string& text, L4Identity& identity);

    // The certificate file written by fetch: the identifier that was used and the certificate in base64.
    bool certificateToJson(const L4Identity& identity, const std::vector<u_int8_t>& der, std::string& json);

    // The certificate in the bytes of a file given to burn: the JSON written by fetch, or a raw DER.
    // Both are accepted: fetch writes the JSON and dump writes a raw DER, so a
    // dumped copy can be burned back.
    bool certificateFromFile(const std::vector<u_int8_t>& file, std::vector<u_int8_t>& der);

    // The 8 dwords of the MDIR register, each as 8 uppercase hex characters, in order.
    static std::string mdirText(const u_int32_t deviceId[MDIR_DWORDS]);

    // Builds the text of the ULT from the fields of the register: the lot characters, then the wafer, x and y in
    // decimal, separated by "_" (like UKX853_12_3_13), as in the database. The fixed last field of the loading
    // tool is not part of the text in the database, so it is left out.
    // The lot is the lot bytes up to the first 00 (6 to 8 characters).
    static bool ultText(const u_int8_t lot[ULT_LOT_LEN], u_int8_t wafer, u_int8_t x, u_int8_t y, std::string& text);

    // The certificate must start with 30 82 1E 1E and be TOTAL_LEN bytes long.
    bool checkCert(const std::vector<u_int8_t>& der);

    // Appends the CRC-32 of the certificate at its end, little endian, as FW expects.
    void appendCrc(std::vector<u_int8_t>& der);

    // Reads the ECID of the device.
    // TODO: read it from MRFV (fuse_id 255, final). Only the ADB is missing: the NIC PRM ADB in
    // fw_db is 0.0.65r (12-08), without the MRFV ECID.
    bool readEcid(mfile* mf, std::vector<u_int8_t>& ecid);

    // The checks before the burn: the header and the size, and the ECID of the device. The burn is refused
    // until the ECID is read and compared with the certificate.
    bool checkBeforeBurn(mfile* mf, const std::vector<u_int8_t>& der);
};
