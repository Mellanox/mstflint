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

#include "amber_collect_test_common.h"
#include "test_utils.h"

#include "gtest/gtest.h"

#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <string>

namespace
{

MstAmberContext makeSheetContext(const char* port, const unsigned int* sheets, unsigned int count)
{
    MstAmberContext ctx;
    MST_AMBER_CONTEXT_INIT(&ctx);
    if (port && port[0] != '\0')
    {
        snprintf(ctx.base.label_port, sizeof(ctx.base.label_port), "%s", port);
    }
    ctx.sheet_count = count;
    ctx.sheet_ids = sheets;
    return ctx;
}

unsigned int totalFieldCount(const MstAmberReport& report)
{
    unsigned int total = 0;
    for (unsigned int p = 0; p < report.port_count; ++p)
    {
        total += report.ports[p].field_count;
    }
    return total;
}

MstAmberContext makeFieldContext(const char* port,
                                 const unsigned int* sheets,
                                 unsigned int sheetCount,
                                 const char* const* fields,
                                 unsigned int fieldCount)
{
    MstAmberContext ctx = makeSheetContext(port, sheets, sheetCount);
    ctx.field_count = fieldCount;
    ctx.field_names = fields;
    return ctx;
}

/* Both calls must fail with the expected status and leave their outputs empty; returns the error message. */
std::string expectCollectFails(MstDevice device, const MstAmberContext& ctx, MstStatus expectedStatus)
{
    char* json = nullptr;
    MstAmberReport report;
    memset(&report, 0, sizeof(report));

    EXPECT_EQ(mstGetAmberJson(device, &ctx, &json), expectedStatus);
    EXPECT_EQ(json, nullptr);
    std::string message = mstGetLastErrorString(device);
    EXPECT_EQ(mstGetAmberReport(device, &ctx, &report), expectedStatus);
    EXPECT_EQ(report.port_count, 0u);
    EXPECT_EQ(report.ports, nullptr);

    mstFreeJsonString(json);
    mstFreeAmberReport(&report);
    return message;
}

/* The collect is refused before the fields are checked on a pre-16nm device, so a test that waits for a field
 * error skips there. gtest 1.8.1 has no GTEST_SKIP(); the caller prints the standard skip line through this. */
bool skipIfAmberUnsupported(const std::string& message)
{
    if (message.find(AMBER_UNSUPPORTED_MARKER) == std::string::npos)
    {
        return false;
    }
    std::cout << "[  SKIPPED ] amBER collect not supported on this device (pre-16nm)" << std::endl;
    return true;
}

std::map<std::string, std::set<std::string>> fieldNamesByPort(const MstAmberReport& report)
{
    std::map<std::string, std::set<std::string>> names;
    for (unsigned int p = 0; p < report.port_count; ++p)
    {
        std::set<std::string>& portNames = names[report.ports[p].label_port];
        for (unsigned int f = 0; f < report.ports[p].field_count; ++f)
        {
            portNames.insert(report.ports[p].fields[f].field_name);
        }
    }
    return names;
}

} // namespace

class MftSdkAmberCollectTest : public ::testing::Test
{
};

TEST_F(MftSdkAmberCollectTest, GetAmberCollect)
{
    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    int result = amberTestRun(g_devicePci.c_str(), g_port.c_str(), 0, 1);
    if (result == AMBER_TEST_UNSUPPORTED)
    {
        // gtest 1.8.1 has no GTEST_SKIP(); print the standard skip line and return.
        std::cout << "[  SKIPPED ] amBER collect not supported on this device (pre-16nm)" << std::endl;
        return;
    }
    EXPECT_EQ(result, AMBER_TEST_OK)
      << "amBER collect failed; see AMBER_JSON_STATUS / AMBER_REPORT_STATUS and the hex error records above";
}

TEST_F(MftSdkAmberCollectTest, GetAmberCollectPcieDefaultLink)
{
    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    int result = amberTestRun(g_devicePci.c_str(), "", 1, 1);
    if (result == AMBER_TEST_UNSUPPORTED)
    {
        // gtest 1.8.1 has no GTEST_SKIP(); print the standard skip line and return.
        std::cout << "[  SKIPPED ] amBER PCIe collect not supported on this device (no PCIe management)" << std::endl;
        return;
    }
    EXPECT_EQ(result, AMBER_TEST_OK)
      << "amBER PCIe collect failed; see AMBER_JSON_STATUS / AMBER_REPORT_STATUS and the hex error records above";
}

/* Under PCIe the -p value is a PCIe local port, not a label. Which local ports exist is
 * device-specific, so this only runs when one is given. */
TEST_F(MftSdkAmberCollectTest, GetAmberCollectPcieLocalPort)
{
    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    if (g_port.empty())
    {
        std::cout << "[  SKIPPED ] Needs a PCIe local port (-p <PORT>)" << std::endl;
        return;
    }
    int result = amberTestRun(g_devicePci.c_str(), g_port.c_str(), 1, 1);
    if (result == AMBER_TEST_UNSUPPORTED)
    {
        std::cout << "[  SKIPPED ] amBER PCIe collect not supported on this device (no PCIe management)" << std::endl;
        return;
    }
    EXPECT_EQ(result, AMBER_TEST_OK)
      << "amBER PCIe collect by local port failed; see AMBER_JSON_STATUS / AMBER_REPORT_STATUS above";
}

TEST_F(MftSdkAmberCollectTest, NullArguments)
{
    char* json = nullptr;
    MstAmberReport report;

    memset(&report, 0, sizeof(report));
    EXPECT_EQ(mstGetAmberJson(nullptr, nullptr, &json), MST_ERROR_INVALID_ARGUMENT);
    EXPECT_EQ(mstGetAmberJson(nullptr, nullptr, nullptr), MST_ERROR_INVALID_ARGUMENT);
    EXPECT_EQ(mstGetAmberReport(nullptr, nullptr, &report), MST_ERROR_INVALID_ARGUMENT);
    EXPECT_EQ(mstGetAmberReport(nullptr, nullptr, nullptr), MST_ERROR_INVALID_ARGUMENT);

    mstFreeAmberReport(nullptr);
    mstFreeAmberReport(&report);
    mstFreeAmberReport(&report);
}

TEST_F(MftSdkAmberCollectTest, ValidDeviceRejectsNullOutputs)
{
    MstDevice device = nullptr;
    MstStatus status;

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    status = mstGetDeviceHandle(&device, g_devicePci.c_str());
    ASSERT_EQ(status, MST_SUCCESS);

    EXPECT_EQ(mstGetAmberJson(device, nullptr, nullptr), MST_ERROR_INVALID_ARGUMENT);
    EXPECT_EQ(mstGetAmberReport(device, nullptr, nullptr), MST_ERROR_INVALID_ARGUMENT);

    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, InvalidPortFailsCleanly)
{
    char* json = reinterpret_cast<char*>(0x1);
    MstAmberContext context;
    MstAmberReport report;
    MstDevice device = nullptr;
    MstStatus jsonStatus;
    MstStatus reportStatus;

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    context = makeSheetContext("cov_no_such_port", nullptr, 0);
    memset(&report, 0xab, sizeof(report));

    jsonStatus = mstGetAmberJson(device, &context, &json);
    EXPECT_NE(jsonStatus, MST_SUCCESS);
    EXPECT_EQ(json, nullptr);
    EXPECT_STRNE(mstGetLastErrorString(device), "");

    reportStatus = mstGetAmberReport(device, &context, &report);
    EXPECT_NE(reportStatus, MST_SUCCESS);
    EXPECT_EQ(report.port_count, 0u);
    EXPECT_EQ(report.ports, nullptr);
    EXPECT_STRNE(mstGetLastErrorString(device), "");

    mstFreeAmberReport(&report);
    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, NullContextUsesDefaultPort)
{
    char* emptyContextJson = nullptr;
    char* nullContextJson = nullptr;
    MstAmberContext emptyContext;
    MstDevice device = nullptr;
    MstStatus emptyContextStatus;
    MstStatus nullContextStatus;

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    emptyContext = makeSheetContext("", nullptr, 0);
    nullContextStatus = mstGetAmberJson(device, nullptr, &nullContextJson);
    emptyContextStatus = mstGetAmberJson(device, &emptyContext, &emptyContextJson);
    EXPECT_EQ(nullContextStatus, emptyContextStatus);

    if (nullContextStatus == MST_SUCCESS && emptyContextStatus == MST_SUCCESS)
    {
        ASSERT_NE(nullContextJson, nullptr);
        ASSERT_NE(emptyContextJson, nullptr);
        EXPECT_NE(strstr(nullContextJson, "\"amber_version\""), nullptr);
        EXPECT_NE(strstr(nullContextJson, "\"ports\""), nullptr);
        EXPECT_NE(strstr(emptyContextJson, "\"amber_version\""), nullptr);
        EXPECT_NE(strstr(emptyContextJson, "\"ports\""), nullptr);
        EXPECT_EQ(mstFreeJsonString(nullContextJson), MST_SUCCESS);
        EXPECT_EQ(mstFreeJsonString(emptyContextJson), MST_SUCCESS);
        nullContextJson = nullptr;
        emptyContextJson = nullptr;
    }
    else
    {
        EXPECT_EQ(nullContextJson, nullptr);
        EXPECT_EQ(emptyContextJson, nullptr);
        EXPECT_STRNE(mstGetLastErrorString(device), "");
        if (nullContextJson != nullptr)
        {
            EXPECT_EQ(mstFreeJsonString(nullContextJson), MST_SUCCESS);
        }
        if (emptyContextJson != nullptr)
        {
            EXPECT_EQ(mstFreeJsonString(emptyContextJson), MST_SUCCESS);
        }
    }

    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, NullDevice_WithSheets_ReturnsInvalidArgument)
{
    unsigned int sheets[] = {MST_AMBER_SHEET_GENERAL};
    MstAmberContext ctx = makeSheetContext("", sheets, 1);
    char* json = nullptr;
    MstAmberReport report;
    memset(&report, 0, sizeof(report));

    EXPECT_EQ(mstGetAmberJson(nullptr, &ctx, &json), MST_ERROR_INVALID_ARGUMENT);
    EXPECT_EQ(json, nullptr);
    EXPECT_EQ(mstGetAmberReport(nullptr, &ctx, &report), MST_ERROR_INVALID_ARGUMENT);
    EXPECT_EQ(report.port_count, 0u);
    EXPECT_EQ(report.ports, nullptr);
}

TEST_F(MftSdkAmberCollectTest, UnknownSheetId_ReturnsFailedToCollect)
{
    MstDevice device = nullptr;
    unsigned int badSheets[] = {100};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    MstAmberContext ctx = makeSheetContext(g_port.c_str(), badSheets, 1);
    char* json = nullptr;
    MstAmberReport report;
    memset(&report, 0, sizeof(report));

    EXPECT_EQ(mstGetAmberJson(device, &ctx, &json), MST_ERROR_FAILED_TO_COLLECT_AMBER);
    EXPECT_EQ(json, nullptr);
    EXPECT_EQ(mstGetAmberReport(device, &ctx, &report), MST_ERROR_FAILED_TO_COLLECT_AMBER);
    EXPECT_EQ(report.port_count, 0u);
    EXPECT_STRNE(mstGetLastErrorString(device), "");

    mstFreeJsonString(json);
    mstFreeAmberReport(&report);
    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, InternalOnlySheet15_Rejected)
{
    MstDevice device = nullptr;
    /* Sheet 15 (PHY_DEBUG_INFO) is internal-only; the ext SDK must reject it. */
    unsigned int internalSheet[] = {15};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    MstAmberContext ctx = makeSheetContext(g_port.c_str(), internalSheet, 1);
    char* json = nullptr;

    EXPECT_EQ(mstGetAmberJson(device, &ctx, &json), MST_ERROR_FAILED_TO_COLLECT_AMBER);
    EXPECT_EQ(json, nullptr);
    EXPECT_STRNE(mstGetLastErrorString(device), "");

    mstFreeJsonString(json);
    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, DuplicateSheet_ReturnsFailedToCollect)
{
    MstDevice device = nullptr;
    unsigned int dupSheets[] = {MST_AMBER_SHEET_GENERAL, MST_AMBER_SHEET_GENERAL};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    MstAmberContext ctx = makeSheetContext(g_port.c_str(), dupSheets, 2);
    char* json = nullptr;

    EXPECT_EQ(mstGetAmberJson(device, &ctx, &json), MST_ERROR_FAILED_TO_COLLECT_AMBER);
    EXPECT_EQ(json, nullptr);
    EXPECT_STRNE(mstGetLastErrorString(device), "");

    mstFreeJsonString(json);
    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, SingleSheet_AllFieldsHaveExpectedSheetId)
{
    MstDevice device = nullptr;
    unsigned int sheets[] = {MST_AMBER_SHEET_GENERAL};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    MstAmberContext ctx = makeSheetContext(g_port.c_str(), sheets, 1);
    MstAmberReport report;
    memset(&report, 0, sizeof(report));

    MstStatus status = mstGetAmberReport(device, &ctx, &report);
    if (status == MST_SUCCESS && report.port_count > 0)
    {
        for (unsigned int p = 0; p < report.port_count; ++p)
        {
            for (unsigned int f = 0; f < report.ports[p].field_count; ++f)
            {
                EXPECT_EQ(report.ports[p].fields[f].sheet_id, static_cast<unsigned int>(MST_AMBER_SHEET_GENERAL))
                  << "Unexpected sheet_id on field: " << report.ports[p].fields[f].field_name;
            }
        }
    }
    /* else: device returned no ports — nothing to assert, not a failure */

    mstFreeAmberReport(&report);
    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, TwoSheets_FewerFieldsThanFullCollect)
{
    MstDevice device = nullptr;

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    /* Full collect: no sheet filter */
    MstAmberContext fullCtx = makeSheetContext(g_port.c_str(), nullptr, 0);
    MstAmberReport fullReport;
    memset(&fullReport, 0, sizeof(fullReport));
    MstStatus fullStatus = mstGetAmberReport(device, &fullCtx, &fullReport);

    /* Partial: just GENERAL + SYSTEM */
    unsigned int partialSheets[] = {MST_AMBER_SHEET_GENERAL, MST_AMBER_SHEET_SYSTEM};
    MstAmberContext partialCtx = makeSheetContext(g_port.c_str(), partialSheets, 2);
    MstAmberReport partialReport;
    memset(&partialReport, 0, sizeof(partialReport));
    MstStatus partialStatus = mstGetAmberReport(device, &partialCtx, &partialReport);

    if (fullStatus == MST_SUCCESS && partialStatus == MST_SUCCESS && fullReport.port_count > 0 &&
        partialReport.port_count > 0)
    {
        EXPECT_LT(totalFieldCount(partialReport), totalFieldCount(fullReport))
          << "Sheet-filtered collect should return fewer fields than a full collect";
    }
    /* else: amBER unsupported (pre-16nm), no ports, or the collect failed — nothing to assert */

    mstFreeAmberReport(&fullReport);
    mstFreeAmberReport(&partialReport);
    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, NullDevice_WithFields_ReturnsInvalidArgument)
{
    const char* fields[] = {"Link_Down"};
    MstAmberContext ctx = makeFieldContext("", nullptr, 0, fields, 1);
    char* json = nullptr;
    MstAmberReport report;
    memset(&report, 0, sizeof(report));

    EXPECT_EQ(mstGetAmberJson(nullptr, &ctx, &json), MST_ERROR_INVALID_ARGUMENT);
    EXPECT_EQ(json, nullptr);
    EXPECT_EQ(mstGetAmberReport(nullptr, &ctx, &report), MST_ERROR_INVALID_ARGUMENT);
    EXPECT_EQ(report.port_count, 0u);
    EXPECT_EQ(report.ports, nullptr);
}

TEST_F(MftSdkAmberCollectTest, NullFieldName_ReturnsInvalidArgument)
{
    MstDevice device = nullptr;
    const char* fields[] = {"Link_Down", nullptr};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    MstAmberContext ctx = makeFieldContext(g_port.c_str(), nullptr, 0, fields, 2);
    std::string message = expectCollectFails(device, ctx, MST_ERROR_INVALID_ARGUMENT);
    EXPECT_NE(message.find("field_names[1] is NULL"), std::string::npos) << message;

    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, FieldCountWithoutFieldNames_ReturnsInvalidArgument)
{
    MstDevice device = nullptr;

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    MstAmberContext ctx = makeFieldContext(g_port.c_str(), nullptr, 0, nullptr, 3);
    std::string message = expectCollectFails(device, ctx, MST_ERROR_INVALID_ARGUMENT);
    EXPECT_NE(message.find("field_count is 3 but field_names is NULL"), std::string::npos) << message;

    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, RejectedContext_ReplacesTheErrorOfThePreviousCall)
{
    MstDevice device = nullptr;
    const char* unknownField[] = {"No_Such_Field"};
    const char* nullField[] = {nullptr};
    const unsigned int sheets[] = {MST_AMBER_SHEET_LINK_STATUS};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    // Each call fails before the collect, after a previous call left its own message on the handle.
    MstAmberContext unknown = makeFieldContext(g_port.c_str(), nullptr, 0, unknownField, 1);
    std::string message = expectCollectFails(device, unknown, MST_ERROR_FAILED_TO_COLLECT_AMBER);
    if (skipIfAmberUnsupported(message))
    {
        mstReleaseDeviceHandle(device);
        return;
    }
    ASSERT_NE(message.find("No_Such_Field"), std::string::npos) << message;

    MstAmberContext nullName = makeFieldContext(g_port.c_str(), nullptr, 0, nullField, 1);
    message = expectCollectFails(device, nullName, MST_ERROR_INVALID_ARGUMENT);
    EXPECT_NE(message.find("field_names[0] is NULL"), std::string::npos) << message;
    EXPECT_EQ(message.find("No_Such_Field"), std::string::npos) << message;

    MstAmberContext tooMany = makeSheetContext(g_port.c_str(), sheets, 1000);
    message = expectCollectFails(device, tooMany, MST_ERROR_INVALID_ARGUMENT);
    EXPECT_NE(message.find("sheet_count"), std::string::npos) << message;

    MstAmberContext conflict = makeSheetContext("1", sheets, 1);
    conflict.base.port_type = MST_TELEMETRY_PORT_TYPE_PCIE;
    conflict.base.has_dpn = true;
    message = expectCollectFails(device, conflict, MST_ERROR_INVALID_ARGUMENT);
    EXPECT_NE(message.find("DPN"), std::string::npos) << message;

    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, UnknownFields_AreListedTogetherInTheMessage)
{
    MstDevice device = nullptr;
    const char* fields[] = {"No_Such_Field", "Link_Down", "Another_Missing_Field"};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    MstAmberContext ctx = makeFieldContext(g_port.c_str(), nullptr, 0, fields, 3);
    std::string message = expectCollectFails(device, ctx, MST_ERROR_FAILED_TO_COLLECT_AMBER);
    if (skipIfAmberUnsupported(message))
    {
        mstReleaseDeviceHandle(device);
        return;
    }
    EXPECT_NE(message.find("Unknown amBER field(s)"), std::string::npos) << message;
    EXPECT_NE(message.find("mstGetAmberFieldNamesJson()"), std::string::npos) << message;
    EXPECT_NE(message.find("\"No_Such_Field\""), std::string::npos) << message;
    EXPECT_NE(message.find("\"Another_Missing_Field\""), std::string::npos) << message;
    EXPECT_EQ(message.find("\"Link_Down\""), std::string::npos) << message;

    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, DuplicatedFieldName_NamesTheField)
{
    MstDevice device = nullptr;
    const char* fields[] = {"Link_Down", "TimeStamp", "Link_Down"};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    MstAmberContext ctx = makeFieldContext(g_port.c_str(), nullptr, 0, fields, 3);
    std::string message = expectCollectFails(device, ctx, MST_ERROR_FAILED_TO_COLLECT_AMBER);
    if (skipIfAmberUnsupported(message))
    {
        mstReleaseDeviceHandle(device);
        return;
    }
    EXPECT_NE(message.find("Duplicated amBER field name \"Link_Down\""), std::string::npos) << message;

    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, FieldsOutsideTheSheets_LongMessageIsCutAtALineBoundary)
{
    MstDevice device = nullptr;
    const unsigned int sheets[] = {MST_AMBER_SHEET_SYSTEM};
    const char* fields[] = {"Active_FEC",       "Conf_Level_Raw_BER",       "Effective_BER",
                            "Effective_Errors", "Ethernet_Protocol_Active", "FBER"};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    MstAmberContext ctx = makeFieldContext(g_port.c_str(), sheets, 1, fields, 6);
    std::string message = expectCollectFails(device, ctx, MST_ERROR_FAILED_TO_COLLECT_AMBER);
    if (skipIfAmberUnsupported(message))
    {
        mstReleaseDeviceHandle(device);
        return;
    }

    const std::string suffix = " more field(s) rejected";
    const size_t suffixPos = message.rfind(suffix);
    ASSERT_NE(suffixPos, std::string::npos) << message;
    EXPECT_EQ(suffixPos + suffix.size(), message.size()) << message;

    // Every line before the count is a whole line, so no field name is cut
    const size_t lastNewline = message.rfind('\n', suffixPos);
    ASSERT_NE(lastNewline, std::string::npos) << message;
    const size_t previousNewline = message.rfind('\n', lastNewline - 1);
    const std::string lastKept = message.substr(previousNewline + 1, lastNewline - previousNewline - 1);
    EXPECT_EQ(lastKept.back(), ']') << message;

    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, FieldOutsideTheSelectedSheet_NamesItsSheet)
{
    MstDevice device = nullptr;
    const unsigned int sheets[] = {MST_AMBER_SHEET_SYSTEM};
    const char* fields[] = {"Link_Down"};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    MstAmberContext ctx = makeFieldContext(g_port.c_str(), sheets, 1, fields, 1);
    std::string message = expectCollectFails(device, ctx, MST_ERROR_FAILED_TO_COLLECT_AMBER);
    if (skipIfAmberUnsupported(message))
    {
        mstReleaseDeviceHandle(device);
        return;
    }
    EXPECT_NE(message.find("field \"Link_Down\" is in sheet 3, not in the requested sheets [5]"), std::string::npos)
      << message;

    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, FieldInsideTheSelectedSheet_IsCollected)
{
    MstDevice device = nullptr;
    const unsigned int sheets[] = {MST_AMBER_SHEET_LINK_STATUS};
    const char* fields[] = {"Link_Down"};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    // The same collect without the field selection: the selection must not make it fail.
    MstAmberContext fullCtx = makeSheetContext(g_port.c_str(), sheets, 1);
    char* fullJson = nullptr;
    MstStatus fullStatus = mstGetAmberJson(device, &fullCtx, &fullJson);
    mstFreeJsonString(fullJson);

    MstAmberContext ctx = makeFieldContext(g_port.c_str(), sheets, 1, fields, 1);
    char* json = nullptr;
    MstStatus status = mstGetAmberJson(device, &ctx, &json);
    EXPECT_EQ(status, fullStatus) << mstGetLastErrorString(device);
    if (status == MST_SUCCESS && json)
    {
        EXPECT_NE(strstr(json, "\"Link_Down\""), nullptr);
        EXPECT_EQ(strstr(json, "\"Active_FEC\""), nullptr);
    }

    mstFreeJsonString(json);
    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, RejectedSelection_DoesNotAffectALaterModuleInfo)
{
    MstDevice rejectedDevice = nullptr;
    MstDevice cleanDevice = nullptr;
    const char* fields[] = {"Link_Down", "TimeStamp", "Link_Down"};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&rejectedDevice, g_devicePci.c_str()), MST_SUCCESS);
    ASSERT_EQ(mstGetDeviceHandle(&cleanDevice, g_devicePci.c_str()), MST_SUCCESS);

    // The rejected call comes first on its handle, so no amBER collector exists yet when the module info runs
    MstAmberContext ctx = makeFieldContext(g_port.c_str(), nullptr, 0, fields, 3);
    expectCollectFails(rejectedDevice, ctx, MST_ERROR_FAILED_TO_COLLECT_AMBER);

    MstTelemetryContext context;
    MST_TELEMETRY_CONTEXT_INIT(&context);
    if (!g_port.empty())
    {
        snprintf(context.label_port, sizeof(context.label_port), "%s", g_port.c_str());
    }

    MstModuleInfo afterRejected;
    MstModuleInfo clean;
    MST_QUERY_INIT(&afterRejected);
    MST_QUERY_INIT(&clean);
    ASSERT_EQ(mstGetModuleInfo(rejectedDevice, &context, &afterRejected), MST_SUCCESS)
      << mstGetLastErrorString(rejectedDevice);
    ASSERT_EQ(mstGetModuleInfo(cleanDevice, &context, &clean), MST_SUCCESS) << mstGetLastErrorString(cleanDevice);
    EXPECT_EQ(afterRejected.header.valid_fields_mask, clean.header.valid_fields_mask);

    mstReleaseDeviceHandle(rejectedDevice);
    mstReleaseDeviceHandle(cleanDevice);
}

/* The names used below are fields of the public sheets that every amBER port reports:
 * TimeStamp is in GENERAL, Link_Down in Link_STATUS. The fields come in the order of the sheets,
 * not in the order of the request. */
TEST_F(MftSdkAmberCollectTest, FieldsFromTwoSheets_FollowTheOrderOfTheSheets)
{
    MstDevice device = nullptr;
    const char* fields[] = {"Link_Down", "TimeStamp"};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    // The same collect without the field selection: the selection must not make it fail.
    MstAmberContext fullCtx = makeSheetContext(g_port.c_str(), nullptr, 0);
    MstAmberReport fullReport;
    memset(&fullReport, 0, sizeof(fullReport));
    MstStatus fullStatus = mstGetAmberReport(device, &fullCtx, &fullReport);
    mstFreeAmberReport(&fullReport);

    MstAmberContext ctx = makeFieldContext(g_port.c_str(), nullptr, 0, fields, 2);
    MstAmberReport report;
    memset(&report, 0, sizeof(report));

    MstStatus status = mstGetAmberReport(device, &ctx, &report);
    EXPECT_EQ(status, fullStatus);
    if (status == MST_SUCCESS && report.port_count > 0)
    {
        unsigned int portsWithBoth = 0;
        for (unsigned int p = 0; p < report.port_count; ++p)
        {
            const MstAmberPort& port = report.ports[p];
            if (port.field_count != 2)
            {
                continue; // a port that does not report one of the fields leaves it out
            }
            EXPECT_STREQ(port.fields[0].field_name, "TimeStamp");
            EXPECT_EQ(port.fields[0].sheet_id, static_cast<unsigned int>(MST_AMBER_SHEET_GENERAL));
            EXPECT_STREQ(port.fields[1].field_name, "Link_Down");
            EXPECT_EQ(port.fields[1].sheet_id, static_cast<unsigned int>(MST_AMBER_SHEET_LINK_STATUS));
            ++portsWithBoth;
        }
        EXPECT_GT(portsWithBoth, 0u);
    }

    mstFreeAmberReport(&report);
    mstReleaseDeviceHandle(device);
}

/* A port returns a requested field only if it reports it: the filtered report is the full report
 * restricted to the requested names. A valid name that no port reports (els2_oper_state on most
 * devices) is simply absent, and the other fields are unaffected. */
TEST_F(MftSdkAmberCollectTest, FilteredReport_IsTheFullReportRestrictedToTheRequestedNames)
{
    MstDevice device = nullptr;
    const char* fields[] = {"TimeStamp", "Link_Down", "els2_oper_state"};
    const std::set<std::string> requested(fields, fields + 3);

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    MstAmberContext fullCtx = makeSheetContext(g_port.c_str(), nullptr, 0);
    MstAmberReport fullReport;
    memset(&fullReport, 0, sizeof(fullReport));
    MstStatus fullStatus = mstGetAmberReport(device, &fullCtx, &fullReport);

    MstAmberContext filteredCtx = makeFieldContext(g_port.c_str(), nullptr, 0, fields, 3);
    MstAmberReport filteredReport;
    memset(&filteredReport, 0, sizeof(filteredReport));
    MstStatus filteredStatus = mstGetAmberReport(device, &filteredCtx, &filteredReport);

    EXPECT_EQ(filteredStatus, fullStatus);
    if (fullStatus == MST_SUCCESS && filteredStatus == MST_SUCCESS && fullReport.port_count > 0)
    {
        std::map<std::string, std::set<std::string>> expected = fieldNamesByPort(fullReport);
        for (auto& port : expected)
        {
            std::set<std::string> kept;
            for (const std::string& name : port.second)
            {
                if (requested.count(name))
                {
                    kept.insert(name);
                }
            }
            port.second = kept;
        }
        EXPECT_EQ(fieldNamesByPort(filteredReport), expected);
    }
    /* else: amBER unsupported (pre-16nm), no ports, or the collect failed — nothing to assert */

    mstFreeAmberReport(&fullReport);
    mstFreeAmberReport(&filteredReport);
    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, EmptyFieldCount_CollectsEveryField)
{
    MstDevice device = nullptr;
    const char* fields[] = {"Link_Down"};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    MstAmberContext emptyCtx = makeFieldContext(g_port.c_str(), nullptr, 0, fields, 0);
    MstAmberReport emptyReport;
    memset(&emptyReport, 0, sizeof(emptyReport));
    MstStatus emptyStatus = mstGetAmberReport(device, &emptyCtx, &emptyReport);

    MstAmberContext fullCtx = makeSheetContext(g_port.c_str(), nullptr, 0);
    MstAmberReport fullReport;
    memset(&fullReport, 0, sizeof(fullReport));
    MstStatus fullStatus = mstGetAmberReport(device, &fullCtx, &fullReport);

    EXPECT_EQ(emptyStatus, fullStatus);
    if (emptyStatus == MST_SUCCESS && fullStatus == MST_SUCCESS)
    {
        EXPECT_EQ(fieldNamesByPort(emptyReport), fieldNamesByPort(fullReport));
    }

    mstFreeAmberReport(&emptyReport);
    mstFreeAmberReport(&fullReport);
    mstReleaseDeviceHandle(device);
}

TEST_F(MftSdkAmberCollectTest, JsonOutput_ContainsOnlyTheRequestedField)
{
    MstDevice device = nullptr;
    const char* fields[] = {"Link_Down"};

    ASSERT_FALSE(g_devicePci.empty()) << "A device is required (-d <BDF>)";
    ASSERT_EQ(mstGetDeviceHandle(&device, g_devicePci.c_str()), MST_SUCCESS);

    // The same collect without the field selection: the selection must not make it fail.
    MstAmberContext fullCtx = makeSheetContext(g_port.c_str(), nullptr, 0);
    char* fullJson = nullptr;
    MstStatus fullStatus = mstGetAmberJson(device, &fullCtx, &fullJson);
    mstFreeJsonString(fullJson);

    MstAmberContext ctx = makeFieldContext(g_port.c_str(), nullptr, 0, fields, 1);
    char* json = nullptr;

    MstStatus status = mstGetAmberJson(device, &ctx, &json);
    EXPECT_EQ(status, fullStatus);
    if (status == MST_SUCCESS && json)
    {
        EXPECT_NE(strstr(json, "\"Link_Down\""), nullptr);
        EXPECT_EQ(strstr(json, "\"TimeStamp\""), nullptr);
    }

    mstFreeJsonString(json);
    mstReleaseDeviceHandle(device);
}

#ifndef MFT_SDK_SO_UNIFIED
int main(int argc, char** argv)
{
    parseDevicePciArg(argc, argv);
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
#endif
