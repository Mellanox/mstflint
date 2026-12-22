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

#include "mlxlink_cli_interaction.h"
#include "mlxlink_utils.h"
#include "printutil/mlxlink_record.h"

MlxlinkCliInteraction::MlxlinkCliInteraction(Json::Value& jsonRoot, const bool& force) :
    _jsonRoot(jsonRoot), _force(force)
{
}

MlxlinkCliInteraction::~MlxlinkCliInteraction() {}

bool MlxlinkCliInteraction::confirm(const std::string& question)
{
    return askUser(question.c_str(), _force);
}

void MlxlinkCliInteraction::warn(const std::string& message)
{
    MlxlinkRecord::printWar(message, _jsonRoot);
}

void MlxlinkCliInteraction::notify(const std::string& step)
{
    MlxlinkRecord::printCmdLine(step, _jsonRoot);
}

MlxlinkSdkInteraction::~MlxlinkSdkInteraction() {}

bool MlxlinkSdkInteraction::confirm(const std::string& question)
{
    (void)question;
    return false;
}

void MlxlinkSdkInteraction::warn(const std::string& message)
{
    (void)message;
}

void MlxlinkSdkInteraction::notify(const std::string& step)
{
    (void)step;
}
