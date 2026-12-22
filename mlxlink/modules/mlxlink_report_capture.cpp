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

#include "mlxlink_report_capture.h"

#include "mlxlink_commander.h"

MlxlinkReportCapture::MlxlinkReportCapture(MlxlinkCommander& commander) :
    _commander(commander),
    _previousSink(commander._reportSink),
    _previousCOut(MlxlinkRecord::cOut),
    _previousSilent(commander.silentMode()),
    _previousRecordSilent(MlxlinkRecord::silent)
{
    _commander.setSilentMode(true);
    /* The helper commanders write the record stream rather than the commander, so a discard has to
     * carry its flag too; the destructor puts both back.
     */
    MlxlinkRecord::silent = true;
    MlxlinkRecord::cOut = &_discarded;
}

MlxlinkReportCapture::MlxlinkReportCapture(MlxlinkCommander& commander, std::ostream& sink) :
    _commander(commander),
    _previousSink(commander._reportSink),
    _previousCOut(MlxlinkRecord::cOut),
    _previousSilent(commander.silentMode()),
    _previousRecordSilent(MlxlinkRecord::silent)
{
    _commander.setReportSink(&sink);
    _commander.setSilentMode(false);
    /* The error section writes the record stream directly, so the report has to take that stream
     * as well as the sink - and its flag, because the commander may have been built silent.
     */
    MlxlinkRecord::silent = false;
    MlxlinkRecord::cOut = &sink;
}

MlxlinkReportCapture::~MlxlinkReportCapture()
{
    MlxlinkRecord::cOut = _previousCOut;
    _commander.setSilentMode(_previousSilent);
    /* Restored separately: _previousSilent is this commander's member, the global is whatever the
     * scope outside this capture had, and a nested capture makes the two differ.
     */
    MlxlinkRecord::silent = _previousRecordSilent;
    _commander.setReportSink(_previousSink);
}
