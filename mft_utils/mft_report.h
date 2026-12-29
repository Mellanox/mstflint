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

#ifndef MFT_REPORT_H_
#define MFT_REPORT_H_

#include <memory>
#include <ostream>
#include <string>
#include <vector>

namespace mft_utils
{

enum class ReportFormat
{
    Csv
};

// Writes a report in one output format, one record at a time, so a whole report is never held in memory.
// Each output is initReport(), then addRecord() per record, then finish(); the caller decides where it goes.
// Values are strings in every format, and an empty string is a missing value.
class ReportFormatter
{
public:
    virtual ~ReportFormatter() = default;
    virtual std::string extension() const = 0;
    // Starts a new output, so one formatter serves any number of outputs
    virtual void initReport(const std::vector<std::string>& fields, std::ostream& out) = 0;
    virtual void addRecord(const std::vector<std::string>& values) = 0;
    virtual void finish() = 0;

protected:
    std::ostream* _out = nullptr;
};

class CsvReportFormatter : public ReportFormatter
{
public:
    std::string extension() const override;
    void initReport(const std::vector<std::string>& fields, std::ostream& out) override;
    void addRecord(const std::vector<std::string>& values) override;
    void finish() override;

private:
    void _writeRow(const std::vector<std::string>& values);

    size_t _numFields = 0;
};

std::unique_ptr<ReportFormatter> createReportFormatter(ReportFormat format);

} // namespace mft_utils

#endif /* MFT_REPORT_H_ */
