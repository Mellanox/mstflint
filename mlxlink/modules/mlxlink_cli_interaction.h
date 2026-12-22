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

#ifndef MLXLINK_CLI_INTERACTION_H
#define MLXLINK_CLI_INTERACTION_H

#include <json/json.h>
#include "core/mlxlink_interaction.h"

/* Answers from the terminal: confirm() is today's askUser and honours --force, and warn() and
 * notify() keep writing through MlxlinkRecord, so a --json run still collects them into the
 * document rather than the screen.
 */
class MlxlinkCliInteraction : public MlxlinkInteraction
{
public:
    MlxlinkCliInteraction(Json::Value& jsonRoot, const bool& force);
    ~MlxlinkCliInteraction();

    bool confirm(const std::string& question);
    void warn(const std::string& message);
    void notify(const std::string& step);

private:
    Json::Value& _jsonRoot;
    const bool& _force;
};

/* Scaffolding for the phase that moves the confirm sites: nothing constructs this yet, so an SDK
 * commander today runs with no interaction installed and takes the commander's own fallback. Once
 * it is installed, confirm() is false, so a destructive flow called through the SDK fails with a
 * clear error instead of blocking on stdin that no caller can reach.
 *
 * warn() and notify() discard: routing them to nvtoolslogger needs an MLXLINK layer and a new
 * dependency in both build systems, which is an open item on the HLD rather than a wiring detail.
 */
class MlxlinkSdkInteraction : public MlxlinkInteraction
{
public:
    ~MlxlinkSdkInteraction();

    bool confirm(const std::string& question);
    void warn(const std::string& message);
    void notify(const std::string& step);
};

#endif /* MLXLINK_CLI_INTERACTION_H */
