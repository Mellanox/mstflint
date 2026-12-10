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
#include "mlxreg/mlxreg_lib/mlxreg_exception.h"
#include "common/tools_json.h"
#include <json/json.h>
#include <string>
#include <vector>

// A config error and where it happened; each enclosing loader adds its context, innermost first
class HftConfigError : public mlxreg::MlxRegException
{
public:
    explicit HftConfigError(const std::string& message,
                            const std::string& description = "",
                            const Json::Value* contextNode = nullptr,
                            int expressionPosition = -1) :
        MlxRegException(message), message(message), expressionPosition(expressionPosition)
    {
        addContext(description, contextNode);
    }

    void addContext(const std::string& description, const Json::Value* contextNode)
    {
        if (!description.empty())
        {
            context.push_back(description);
        }
        node = node ? node : contextNode;
    }

    // text is the config the nodes were parsed from
    std::string format(const std::string& text) const
    {
        std::string formatted = message;
        for (const auto& description : context)
        {
            formatted += "\n  in " + description;
        }
        if (node)
        {
            size_t offset = node->getOffsetStart();
            // An expression error points at its character inside the JSON string, past the opening quote
            offset = offset + 1 + expressionPosition;
            formatted += nbu::mft::common::FormatTextOffset(text, offset);
        }
        return formatted;
    }

    std::string message;
    std::vector<std::string> context;
    const Json::Value* node = nullptr;
    // Where in node's string an expression failed to parse, or -1
    int expressionPosition = -1;
};
