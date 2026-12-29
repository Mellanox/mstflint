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

#include "mlxlink_hft_collector.h"
#include "mlxlink_utils.h"
#include "common/tools_json.h"
#include "mft_utils/mft_sig_handler.h"
#include <algorithm>
#include <csignal>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <sstream>
#include <thread>
#include <valijson/adapters/jsoncpp_adapter.hpp>
#include <valijson/schema.hpp>
#include <valijson/schema_parser.hpp>
#include <valijson/validation_results.hpp>
#include <valijson/validator.hpp>

#define HFT_CONFIG_SCHEMA_FILENAME "mlxlink_hft_config_schema.json"
MlxlinkHftCollector::MlxlinkHftCollector(mfile* mf, const string& extAdbFile) :
    // Need our own copy of the mlxreglib since profiles always use external PRM
    _extRegLib(new mlxreg::_MlxRegLib_impl<true>(mf, extAdbFile, true))
{
    _mf = mf;
    _regLib = _extRegLib.get();
}

void MlxlinkHftCollector::init()
{
    _loadConfig();
    if (_validateConfigOnly)
    {
        cout << "Config validated successfully" << endl;
        return;
    }
    _initReporter();
}

void MlxlinkHftCollector::_initReporter()
{
    // Delete the current _reporter, if any, and create a new one
    _reporter.reset(new HftReporter(mft_utils::ReportFormat::Csv, _outputDir, &_triggers, &_valuesToOutput));
}

void MlxlinkHftCollector::runHft()
{
    if (_validateConfigOnly)
    {
        return;
    }
    // Ctrl-C (SIGINT) is the normal way to stop collecting, so it isn't re-raised; other signals still are
    mft_signal_set_msg((char*)"\nStopping collection\n");
    _runHftLoop();
    if (mft_signal_is_fired() == SIGINT)
    {
        mft_signal_set_fired(0);
    }
}

/*************************************************************/
/* CONFIG LOADING */
/*************************************************************/
void MlxlinkHftCollector::_loadConfig()
{
    try
    {
        _loadJson(_userConfigPath, _getDataFilePath(HFT_CONFIG_SCHEMA_FILENAME), _configRoot, _configText);

        _loadProfiles();
        _loadTriggers();
    }
    catch (const HftConfigError& e)
    {
        throw mlxreg::MlxRegException(e.format(_configText));
    }

    // Sized up front so that _collectData never allocates
    _slots.resize(_totalSamples);
    for (HftSlot& slot : _slots)
    {
        slot.regs.resize(_registers.size());
        for (size_t i = 0; i < _registers.size(); i++)
        {
            slot.regs[i].data.resize(_registers[i].data.size());
        }
    }
}

void MlxlinkHftCollector::_loadJson(const string& configPath,
                                    const string& schemaPath,
                                    Json::Value& root,
                                    string& configText)
{
    ifstream configFile(configPath);
    if (!configFile)
    {
        throw mlxreg::MlxRegException("Failed to open file: " + configPath);
    }
    // Read once, so that a parse error is shown against the same text jsoncpp parsed
    configText = string((istreambuf_iterator<char>(configFile)), istreambuf_iterator<char>());
    try
    {
        istringstream(configText) >> root;
    }
    catch (const std::exception& e)
    {
        // Direct MlxRegException since we don't have a Json::Value yet
        // jsoncpp reports "* Line <n>, Column <m>\n  <reason>\n"; the excerpt shows the location, so only the reason is
        // kept
        const string error = e.what();
        string location;
        int lineNum = 0, column = 0;
        if (sscanf(error.c_str(), "* Line %d, Column %d", &lineNum, &column) == 2)
        {
            location = nbu::mft::common::FormatSourceLocation(configText, lineNum, column);
        }
        const size_t start = error.find_first_not_of(' ', error.find('\n') + 1);
        const string reason =
          location.empty() || start == string::npos ? error : error.substr(start, error.find('\n', start) - start);
        throw mlxreg::MlxRegException("Error parsing JSON file " + configPath + ": " + reason + location);
    }
    _validateJson(schemaPath, root, configPath);
}

void MlxlinkHftCollector::_validateJson(const string& schemaPath, const Json::Value& root, const string& configPath)
{
    Json::Value schemaRoot;
    ifstream schemaFile(schemaPath);
    if (!schemaFile)
    {
        throw mlxreg::MlxRegException("Failed to open file: " + schemaPath);
    }
    schemaFile >> schemaRoot;

    valijson::Schema schema;
    try
    {
        valijson::SchemaParser parser;
        parser.populateSchema(valijson::adapters::JsonCppAdapter(schemaRoot), schema);
    }
    catch (const std::exception& e)
    {
        throw mlxreg::MlxRegException("Invalid JSON schema " + schemaPath + ": " + e.what());
    }

    valijson::Validator validator;
    valijson::ValidationResults results;
    if (!validator.validate(schema, valijson::adapters::JsonCppAdapter(root), &results))
    {
        // valijson reports a failure before the schemas that failed because of it, so the first error is a cause
        const auto& error = *results.begin();
        // TODO: once mstflint supports C++17, update valijson and replace the loop below with this line
        // string pointer = error.jsonPointer;
        // valijson before C++17 has no jsonPointer; its context is "<root>" then one "[name]" or "[index]" per level
        string pointer;
        for (const auto& level : error.context)
        {
            if (level.size() >= 2 && level.front() == '[' && level.back() == ']')
            {
                pointer += "/";
                for (char c : level.substr(1, level.size() - 2))
                {
                    pointer += c == '~' ? "~0" : c == '/' ? "~1" : string(1, c);
                }
            }
        }
        const string description = _cleanSchemaError(error.description, root, pointer);
        throw HftConfigError("JSON schema validation failed for " + configPath + ": " + description, "",
                             nbu::mft::common::ResolveJsonPointer(root, pointer));
    }
}

// Rewords valijson's messages for the constraints the HFT schema uses
string MlxlinkHftCollector::_cleanSchemaError(const string& description, const Json::Value& root, string& pointer)
{
    // Unknown property
    const string unknownProperty =
      "Object contains a property that could not be validated using 'properties' or 'additionalProperties' constraints: '";
    if (description.compare(0, unknownProperty.size(), unknownProperty) == 0)
    {
        string property = description.substr(unknownProperty.size());
        property = property.substr(0, property.rfind('\''));
        // RFC 6901 escapes: '~' is ~0, '/' is ~1
        string escaped;
        for (char c : property)
        {
            escaped += c == '~' ? "~0" : c == '/' ? "~1" : string(1, c);
        }
        pointer += "/" + escaped;
        return "Unknown property '" + property + "'";
    }

    // valijson prints the bound with std::to_string(double), e.g. 4294967295.000000
    const string number = "Expected number ";
    const string zeroFraction = ".000000";
    if (description.compare(0, number.size(), number) == 0 && description.size() > zeroFraction.size() &&
        description.compare(description.size() - zeroFraction.size(), zeroFraction.size(), zeroFraction) == 0)
    {
        return description.substr(0, description.size() - zeroFraction.size());
    }

    if (description == "Failed to match regex specified by 'pattern' constraint.")
    {
        const Json::Value* value = nbu::mft::common::ResolveJsonPointer(root, pointer);
        return value && value->isString() ? "Invalid value '" + value->asString() + "'" : "Invalid value";
    }
    return description;
}

string MlxlinkHftCollector::_getDataFilePath(const string& fileName)
{
    return string(DATA_PATH) + "/mlxlink/" + fileName;
}

void MlxlinkHftCollector::_loadProfiles()
{
    map<string, const Json::Value*> profileRoots;
    for (const auto& profile : _configRoot["profiles"])
    {
        if (!profileRoots.emplace(profile["profileName"].asString(), &profile).second)
        {
            throw HftConfigError("Duplicate profile name: " + profile["profileName"].asString(), "",
                                 &profile["profileName"]);
        }
    }

    for (const auto& profileName : _configRoot["enabledProfiles"])
    {
        const string profileNameStr = profileName.asString();
        const auto profile = profileRoots.find(profileNameStr);
        if (profile == profileRoots.end())
        {
            throw HftConfigError("Profile '" + profileNameStr + "' not found", "", &profileName);
        }
        _loadProfile(*profile->second, profileNameStr);
    }

    if (_validateConfigOnly)
    {
        // If validating config, load all profiles, not just enabled ones
        for (const auto& profile : profileRoots)
        {
            _loadProfile(*profile.second, profile.first);
        }
    }
}

void MlxlinkHftCollector::_loadProfile(const Json::Value& profileRoot, const string& profileName)
{
    HftRegMap regMap;

    // TODO add support for profile inheritance
    try
    {
        for (const auto& registerNode : profileRoot["registers"])
        {
            _loadRegister(registerNode, regMap);
        }

        for (const auto& valueToOutput : profileRoot["valuesToOutput"])
        {
            try
            {
                _valuesToOutput.emplace_back(valueToOutput["name"].asString(),
                                             FormattedExpression(valueToOutput["value"], &regMap));
            }
            catch (HftConfigError& e)
            {
                e.addContext("value '" + valueToOutput["name"].asString() + "'", &valueToOutput["value"]);
                throw;
            }
        }
    }
    catch (HftConfigError& e)
    {
        e.addContext("profile '" + profileName + "'", &profileRoot);
        throw;
    }
}

void MlxlinkHftCollector::_loadRegister(const Json::Value& registerNode, HftRegMap& regMap)
{
    const string name = registerNode["registerName"].asString();
    string alias = name;
    if (registerNode.isMember("alias"))
    {
        alias = registerNode["alias"].asString();
    }
    toLowerCase(alias);

    AdbInstance* layoutRoot = nullptr;
    try
    {
        layoutRoot = _regLib->findAdbNode(name);
    }
    catch (const mlxreg::MlxRegException&)
    {
        throw HftConfigError("Register '" + name + "' not found", "", &registerNode["registerName"]);
    }

    // Inputs are applied in order, so the configured inputs override these defaults
    string inputs;
    vector<pair<string, uint32_t>> extraInputs = {{"module", _module}, {"slot_index", _slotIndex}};
    for (const auto& input : extraInputs)
    {
        if (layoutRoot->getChildByPath(input.first))
        {
            inputs += input.first + "=" + to_string(input.second) + ",";
        }
    }
    for (const auto& inputNode : registerNode["inputs"])
    {
        // The parser would reject it too, but without saying which input it was
        const string field = inputNode["field"].asString();
        AdbInstance* fieldNode = layoutRoot->getChildByPath(field);
        if (!fieldNode)
        {
            throw HftConfigError("Field '" + field + "' not found in register '" + name + "'", "", &inputNode["field"]);
        }
        if (!fieldNode->isLeaf())
        {
            throw HftConfigError("Field '" + field + "' of register '" + name + "' is not a leaf", "",
                                 &inputNode["field"]);
        }
        // The parser masks a value to its field's width without an error
        const string value = inputNode["value"].asString();
        const u_int64_t width = fieldNode->get_size();
        bool fits = false;
        try
        {
            fits = (stoull(value, nullptr, 0) >> width) == 0;
        }
        catch (const out_of_range&)
        {
        }
        if (!fits)
        {
            throw HftConfigError("Value " + value + " does not fit in '" + field + "'", "", &inputNode["value"]);
        }
        inputs += field + "=" + value + ",";
    }

    vector<u_int32_t> buff;
    try
    {
        buff = preparePrmRegFullPath(name, "%s", inputs.c_str());
    }
    catch (const mlxreg::MlxRegException& e)
    {
        throw HftConfigError(e.what_s(), "register '" + name + "'", &registerNode);
    }

    HftRegisterRequest newReg{name, std::move(buff)};
    auto existing = find(_registers.begin(), _registers.end(), newReg);
    size_t idx = existing - _registers.begin();
    if (existing == _registers.end())
    {
        _registers.push_back(std::move(newReg));
    }
    if (!regMap.emplace(alias, make_pair(idx, layoutRoot)).second)
    {
        throw HftConfigError("Register alias " + alias + " is used more than once", "register '" + name + "'",
                             registerNode.isMember("alias") ? &registerNode["alias"] : &registerNode["registerName"]);
    }
}

void MlxlinkHftCollector::_loadTriggers()
{
    map<string, const Json::Value*> triggerRoots;
    for (const auto& trigger : _configRoot["triggers"])
    {
        if (!triggerRoots.emplace(trigger["triggerName"].asString(), &trigger).second)
        {
            throw HftConfigError("Duplicate trigger name: " + trigger["triggerName"].asString(), "",
                                 &trigger["triggerName"]);
        }
    }

    for (const auto& triggerName : _configRoot["enabledTriggers"])
    {
        const string triggerNameStr = triggerName.asString();
        const auto trigger = triggerRoots.find(triggerNameStr);
        if (trigger == triggerRoots.end())
        {
            throw HftConfigError("Trigger '" + triggerNameStr + "' not found", "", &triggerName);
        }
        _loadTrigger(*trigger->second, triggerNameStr);
    }
    if (_validateConfigOnly)
    {
        // If validating config, load all triggers, not just enabled ones
        for (const auto& trigger : triggerRoots)
        {
            _loadTrigger(*trigger.second, trigger.first);
        }
    }
}

void MlxlinkHftCollector::_loadTrigger(const Json::Value& triggerNode, const string& triggerName)
{
    HftRegMap regMap;
    try
    {
        for (const auto& reg : triggerNode["registers"])
        {
            _loadRegister(reg, regMap);
        }
        try
        {
            _triggers.emplace_back(triggerNode["triggerName"].asString(),
                                   Expression(triggerNode["trigger"].asString(), &regMap));
        }
        catch (HftConfigError& e)
        {
            e.addContext("trigger expression", &triggerNode["trigger"]);
            throw;
        }
    }
    catch (HftConfigError& e)
    {
        e.addContext("trigger '" + triggerName + "'", &triggerNode);
        throw;
    }
}

/*************************************************************/
/* DATA COLLECTOR */
/*************************************************************/
void MlxlinkHftCollector::_collectData()
{
    // Null only before the first collection, which fills the starting slot
    if (_currentSlot)
    {
        _advanceBuffer();
    }
    else
    {
        _currentSlot = &_slots[_currentIteration];
    }
    // The first deadline is the clock's epoch, so the first collection doesn't sleep
    this_thread::sleep_until(_nextCollection);
    _nextCollection = chrono::steady_clock::now() + chrono::milliseconds(_sampleInterval);
    HftSlot& slot = _slots[_currentIteration];
    slot.timestamp = chrono::system_clock::now();

    for (size_t i = 0; i < _registers.size(); i++)
    {
        const HftRegisterRequest& reg = _registers[i];

        // Assignment copies the request into the slot
        // The copy doesn't allocate because the vector is properly sized already
        HftRegisterSample& regSample = slot.regs[i];
        regSample.data = reg.data;
        // A failed read only invalidates this register in this sample, so the values that use it come out empty
        try
        {
            sendPreparedPrmReg(reg.name, MACCESS_REG_METHOD_GET, regSample.data);
            regSample.valid = true;
        }
        catch (const mlxreg::MlxRegException&)
        {
            regSample.valid = false;
        }
    }
    slot.triggerMask = _evaluateTriggers();
}

/*************************************************************/
/* TRIGGER EVALUATION */
/*************************************************************/
u_int64_t MlxlinkHftCollector::_evaluateTriggers()
{
    u_int64_t triggerMask = 0;
    for (size_t i = 0; i < _triggers.size(); i++)
    {
        try
        {
            if (_triggers[i].second.evaluate(_currentSlot, _prevSlot))
            {
                triggerMask |= 1ULL << i;
            }
        }
        catch (const ExpressionEvaluationError&)
        {
            // Thrown on the first iteration, / 0 or a register that wasn't read, in each case no trigger
            continue;
        }
    }
    return triggerMask;
}

/*************************************************************/
/* REPORT OUTPUT */
/*************************************************************/
void MlxlinkHftCollector::_outputReport(const HftSlot* triggerSlot)
{
    // The window runs forward around the ring from the oldest slot to the newest
    vector<const HftSlot*> window;
    for (size_t slot = _oldestSlot;; slot = _nextSlot(slot))
    {
        window.push_back(&_slots[slot]);
        if (slot == _currentIteration)
        {
            break;
        }
    }
    const u_int32_t reportCount = triggerSlot ? _numTriggeredRounds : _numTriggeredRounds + 1;
    // An interrupt report is named and timed by the newest sample
    const HftSlot* reportSlot = triggerSlot ? triggerSlot : _currentSlot;
    _reporter->report(window, *reportSlot, reportCount);
}

/*************************************************************/
/* MAIN LOOP */
/*************************************************************/
void MlxlinkHftCollector::_runHftLoop()
{
    _currentSlot = nullptr;
    _prevSlot = nullptr;
    bool unreported = false;

    // mlxlink's signal handling only records an interrupt, so stop on it here
    while (!mft_signal_is_fired())
    {
        _collectData();
        unreported = true;
        if (_currentSlot->triggerMask)
        {
            _numTriggeredRounds++;
            // Taken before collecting further moves _currentSlot on
            const HftSlot* triggerSlot = _currentSlot;
            u_int32_t collectedAfter = 0;
            for (; collectedAfter < _numSamplesAfterTrigger && !mft_signal_is_fired(); collectedAfter++)
            {
                _collectData();
            }
            if (collectedAfter == _numSamplesAfterTrigger || _outputOnInterrupt)
            {
                _outputReport(triggerSlot);
                unreported = false;
            }
            if (!_runIndefinitely && _numTriggeredRounds >= _numTriggerRounds)
            {
                break;
            }
        }
    }
    if (mft_signal_is_fired() && _outputOnInterrupt && unreported)
    {
        _outputReport(nullptr);
    }
}

void MlxlinkHftCollector::_advanceBuffer()
{
    _currentIteration = _nextSlot(_currentIteration);
    // Reaching the oldest slot means the ring is full, so that slot is about to be overwritten
    if (_currentIteration == _oldestSlot)
    {
        _oldestSlot = _nextSlot(_oldestSlot);
    }
    _prevSlot = _currentSlot;
    _currentSlot = &_slots[_currentIteration];
}

size_t MlxlinkHftCollector::_nextSlot(size_t slot) const
{
    return (slot + 1) % _totalSamples;
}
