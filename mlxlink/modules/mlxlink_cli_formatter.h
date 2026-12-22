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
 */

#ifndef MLXLINK_CLI_FORMATTER_H
#define MLXLINK_CLI_FORMATTER_H

#include <ostream>
#include <vector>

#include "printutil/mlxlink_cmd_print.h"

/* The sink and the silent flag are bound by reference to the owner's, so redirecting or silencing the
 * owner also redirects or silences everything written through here. Holding copies would let
 * MlxlinkReportCapture silence the commander while the formatter kept printing to stdout.
 */
class MlxlinkCliFormatter
{
public:
    MlxlinkCliFormatter(Json::Value& jsonRoot, std::ostream* const& sink, const bool& silentMode);

    /* Held by reference, so a temporary argument would dangle; reject it at compile time. The
     * sink is a pointer held by reference: pass a named std::ostream* variable, not &buffer.
     */
    MlxlinkCliFormatter(Json::Value&, std::ostream* const&&, const bool&) = delete;
    MlxlinkCliFormatter(Json::Value&, std::ostream* const&, const bool&&) = delete;
    MlxlinkCliFormatter(Json::Value&, std::ostream* const&&, const bool&&) = delete;
    virtual ~MlxlinkCliFormatter();

    MlxlinkCliFormatter(const MlxlinkCliFormatter&) = delete;
    MlxlinkCliFormatter& operator=(const MlxlinkCliFormatter&) = delete;

    virtual void printOutput(const std::string& output);
    virtual void printOutput(const MlxlinkCmdPrint& output);
    virtual void printOutputVector(const std::vector<MlxlinkCmdPrint>& output);
    virtual void toJson(MlxlinkCmdPrint& output);

    std::ostream& getOutputStream() const;

protected:
    bool silent() const { return _silentMode; }

    Json::Value& _jsonRoot;
    std::ostream* const& _sink;
    const bool& _silentMode;
};

#endif /* MLXLINK_CLI_FORMATTER_H */
