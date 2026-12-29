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

#include "mft_report.h"
#include "mft_utils.h"
#include <stdexcept>

namespace mft_utils
{

std::string CsvReportFormatter::extension() const
{
    return "csv";
}

void CsvReportFormatter::initReport(const std::vector<std::string>& fields, std::ostream& out)
{
    _out = &out;
    _numFields = fields.size();
    _writeRow(fields);
}

void CsvReportFormatter::addRecord(const std::vector<std::string>& values)
{
    if (!_out)
    {
        throw std::runtime_error("addRecord was called before initReport");
    }
    // A short or long record would shift every following value under the wrong header
    if (values.size() != _numFields)
    {
        throw std::runtime_error("Report record has " + std::to_string(values.size()) + " values, expected " +
                                 std::to_string(_numFields));
    }
    _writeRow(values);
}

void CsvReportFormatter::finish()
{
    if (!_out)
    {
        throw std::runtime_error("finish was called before initReport");
    }
    _out->flush();
    _out = nullptr;
}

void CsvReportFormatter::_writeRow(const std::vector<std::string>& values)
{
    std::ostream& out = *_out;
    for (size_t i = 0; i < values.size(); i++)
    {
        if (i > 0)
        {
            out << ',';
        }
        out << csvEscape(values[i]);
    }
    out << '\n';
}

std::unique_ptr<ReportFormatter> createReportFormatter(ReportFormat format)
{
    switch (format)
    {
        case ReportFormat::Csv:
            return std::unique_ptr<ReportFormatter>(new CsvReportFormatter());
    }
    throw std::runtime_error("Unsupported report format " + std::to_string(static_cast<int>(format)));
}

} // namespace mft_utils
