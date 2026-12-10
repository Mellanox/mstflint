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

#include "mlxlink_hft_reporter.h"
#include "mft_utils/mft_utils.h"
#include <spdlog/fmt/bundled/chrono.h>
#include <cerrno>
#include <cstring>
#include <fstream>
#include <iostream>

// e.g. 2026-11-25T16:59:01.050Z
static string formatIsoTime(const chrono::system_clock::time_point& time)
{
    const auto milliseconds = chrono::time_point_cast<chrono::milliseconds>(time);
    return fmt::format("{:%Y-%m-%dT%H:%M:%S}Z", milliseconds);
}

// e.g. 2026-11-25_16-59-01-050Z, without ':' since Windows file names can't hold it
static string formatFileTime(const chrono::system_clock::time_point& time)
{
    const auto seconds = chrono::time_point_cast<chrono::seconds>(time);
    const auto milliseconds = chrono::duration_cast<chrono::milliseconds>(time - seconds).count();
    return fmt::format("{:%Y-%m-%d_%H-%M-%S}-{:03}Z", seconds, milliseconds);
}

// The report header: the timestamp, the triggers that fired on the sample, then one field per value
static vector<string> buildHftFields(const vector<pair<string, FormattedExpression>>& valuesToOutput)
{
    vector<string> fields;
    fields.reserve(valuesToOutput.size() + 2);
    fields.push_back(HFT_TIMESTAMP_FIELD);
    fields.push_back(HFT_TRIGGER_NAME_FIELD);
    for (const auto& value : valuesToOutput)
    {
        fields.push_back(value.first);
    }
    return fields;
}

HftReporter::HftReporter(mft_utils::ReportFormat format,
                         const string& outputDir,
                         const vector<pair<string, Expression>>* triggers,
                         const vector<pair<string, FormattedExpression>>* valuesToOutput) :
    _formatter(mft_utils::createReportFormatter(format)),
    _outputDir(outputDir),
    _triggers(triggers),
    _valuesToOutput(valuesToOutput)
{
}

void HftReporter::report(const vector<const HftSlot*>& window, const HftSlot& triggerSlot, u_int32_t triggerCount)
{
    const string triggerName = _triggerNames(triggerSlot.triggerMask);
    if (_outputDir.empty())
    {
        cout << "Trigger: " << triggerName << " (" << triggerCount << ")" << endl;
        _reportSamples(window, cout);
        return;
    }

    const auto triggerTime = triggerSlot.timestamp;
    // The trigger count keeps two triggers within the same millisecond of one run apart
    const string path = _outputDir + "/hft_" + formatFileTime(triggerTime) + "_" + to_string(triggerCount) + "." +
                        _formatter->extension();
    // Another run writing to the same dir could have used the same millisecond
    if (mft_utils::IsRegularFile(path))
    {
        throw mlxreg::MlxRegException("HFT report file " + path + " already exists");
    }
    ofstream file(path);
    int openError = errno; // read right after the open, before anything else can overwrite it
    if (!file)
    {
        throw mlxreg::MlxRegException("Cannot write to " + path + ": " + strerror(openError));
    }
    _reportSamples(window, file);
    file.close();
    int writeError = errno; // read right after the close, which flushes what is still buffered
    if (!file)
    {
        throw mlxreg::MlxRegException("Failed to write the HFT report to " + path +
                                      ", the file may be incomplete: " + strerror(writeError));
    }
}

void HftReporter::_reportSamples(const vector<const HftSlot*>& window, ostream& out)
{
    _formatter->initReport(buildHftFields(*_valuesToOutput), out);
    // The oldest slot's previous sample was already overwritten, or never collected
    const HftSlot* prevSlot = nullptr;
    for (const HftSlot* slot : window)
    {
        _formatter->addRecord(_formatSample(slot, prevSlot));
        prevSlot = slot;
    }
    _formatter->finish();
}

vector<string> HftReporter::_formatSample(const HftSlot* slot, const HftSlot* prevSlot)
{
    vector<string> record;
    record.reserve(_valuesToOutput->size() + 2);
    record.push_back(formatIsoTime(slot->timestamp));
    record.push_back(_triggerNames(slot->triggerMask));
    for (const auto& value : *_valuesToOutput)
    {
        // String fields are NUL-padded to their register width
        record.push_back(mft_utils::rtrim_copy(value.second.evaluate(slot, prevSlot), string(1, '\0')));
    }
    return record;
}

string HftReporter::_triggerNames(u_int64_t triggerMask)
{
    string names;
    for (size_t i = 0; i < _triggers->size(); i++)
    {
        if (triggerMask & (1ULL << i))
        {
            names += (names.empty() ? "" : ", ") + (*_triggers)[i].first;
        }
    }
    return names;
}
