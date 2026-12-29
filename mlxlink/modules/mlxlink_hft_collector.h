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
#include "mlxlink_hft_reporter.h"
#include "mlxlink_hft_structs.h"
#include "mlxlink_reg_parser.h"
#include <json/json.h>
#include <chrono>
#include <memory>

class MlxlinkHftCollector : public MlxlinkRegParser
{
public:
    using AdbInstance = MlxRegLib::AdbInstance;
    using LayoutItemRef = MlxRegLib::LayoutItemRef;

    // The port fields of MlxlinkRegParser are set by the caller before init(), as MlxlinkCommander does for its helpers
    MlxlinkHftCollector(mfile* mf, const string& extAdbFile);

    void init();
    void runHft();

    // User input values — set by MlxlinkCommander before init()
    string _userConfigPath;
    u_int32_t _totalSamples;
    u_int32_t _numSamplesAfterTrigger;
    u_int32_t _sampleInterval;
    u_int32_t _numTriggerRounds;
    bool _outputOnInterrupt = false;
    bool _runIndefinitely = false;
    bool _validateConfigOnly = false;
    string _outputDir;

    u_int32_t _module;
    u_int32_t _slotIndex;

private:
    // Config loading and validation functions
    void _loadConfig();
    string _getDataFilePath(const string& fileName);
    void _loadJson(const string& configPath, const string& schemaPath, Json::Value& root, string& configText);
    void _validateJson(const string& schemaPath, const Json::Value& root, const string& configPath);
    static string _cleanSchemaError(const string& description, const Json::Value& root, string& pointer);
    void _loadProfiles();
    void _loadProfile(const Json::Value& profileRoot, const string& profileName);
    void _loadRegister(const Json::Value& registerNode, HftRegMap& regMap);
    void _loadTriggers();
    void _loadTrigger(const Json::Value& triggerNode, const string& triggerName);
    void _initReporter();

    void _runHftLoop();
    void _collectData();
    u_int64_t _evaluateTriggers();
    void _advanceBuffer();
    size_t _nextSlot(size_t slot) const;

    // triggerSlot is the slot whose trigger started this report, or null for an interrupt report
    void _outputReport(const HftSlot* triggerSlot);

    // Config values
    Json::Value _configRoot;
    string _configText;

    // Registers and values
    vector<HftRegisterRequest> _registers;
    vector<pair<string, FormattedExpression>> _valuesToOutput;
    vector<pair<string, Expression>> _triggers;

    // Need our own copy of the mlxreglib since profiles always use external PRM
    unique_ptr<mlxreg::MlxRegLib> _extRegLib;

    // Cyclic buffer of samples
    vector<HftSlot> _slots;
    chrono::steady_clock::time_point _nextCollection;
    const HftSlot* _currentSlot = nullptr;
    // Null before the first sample has been collected
    const HftSlot* _prevSlot = nullptr;
    u_int32_t _numTriggeredRounds = 0;
    // The window of collected slots runs from _oldestSlot to _currentIteration, the newest slot
    size_t _currentIteration = 0;
    size_t _oldestSlot = 0;

    unique_ptr<HftReporter> _reporter;
};
