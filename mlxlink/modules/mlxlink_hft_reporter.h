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
 *
 *  Version: $Id$
 *
 */
#pragma once
#include "mlxlink_hft_expressions.h"
#include "mlxlink_hft_structs.h"
#include "mft_utils/mft_report.h"
#include <memory>

#define HFT_TIMESTAMP_FIELD "Timestamp"
#define HFT_TRIGGER_NAME_FIELD "Trigger"

// Writes the window of each trigger, oldest slot first, to a file in outputDir, or to stdout when it is empty
// The triggers and values are the loaded config's, so they must outlive the reporter.
class HftReporter
{
public:
    HftReporter(mft_utils::ReportFormat format,
                const string& outputDir,
                const vector<pair<string, Expression>>* triggers,
                const vector<pair<string, FormattedExpression>>* valuesToOutput);

    // window holds the report's slots, oldest first; triggerSlot names and times the report
    void report(const vector<const HftSlot*>& window, const HftSlot& triggerSlot, u_int32_t triggerCount);

private:
    void _reportSamples(const vector<const HftSlot*>& window, ostream& out);
    // The timestamp, the names of the triggers that fired on slot, then one value per field
    vector<string> _formatSample(const HftSlot* slot, const HftSlot* prevSlot);
    // The names of the triggers set in triggerMask, comma separated, or empty when none are set
    string _triggerNames(u_int64_t triggerMask);

    unique_ptr<mft_utils::ReportFormatter> _formatter;
    string _outputDir;
    const vector<pair<string, Expression>>* _triggers;
    const vector<pair<string, FormattedExpression>>* _valuesToOutput;
};
