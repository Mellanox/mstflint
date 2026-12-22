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
 */

#include "nvtoolslogger/log_config_ui.h"

#include <iostream>
#include <cstring>
#include <sys/stat.h>

#include "common/tools_version.h"

#define SET_LEVEL_FLAG "set-level"
#define SET_LEVEL_FLAG_SHORT 'l'

#define SET_MODULE_FLAG "set-module"
#define SET_MODULE_FLAG_SHORT 'm'

#define CLEAR_MODULE_FLAG "clear-module"
#define CLEAR_MODULE_FLAG_SHORT 'M'

#define ENABLE_OUTPUT_FLAG "enable-output"
#define ENABLE_OUTPUT_FLAG_SHORT 'o'

#define DISABLE_OUTPUT_FLAG "disable-output"
#define DISABLE_OUTPUT_FLAG_SHORT 'O'

#define SHOW_FLAG "show"
#define SHOW_FLAG_SHORT 's'

#define RESET_FLAG "reset"
#define RESET_FLAG_SHORT 'r'

#define SET_MAX_LOG_FILES_FLAG "set-max-log-files"
#define SET_MAX_LOG_FILES_FLAG_SHORT 'n'

#define LOG_FILE_FLAG "log-file"
#define LOG_FILE_FLAG_SHORT 'f'
#define LOG_FILE_DEFAULT_VALUE "default"

#define HELP_FLAG "help"
#define HELP_FLAG_SHORT 'h'

#define VERSION_FLAG "version"
#define VERSION_FLAG_SHORT 'v'

#define TOOL_NAME "mstflintlogger"

namespace nvtoolslogger
{

namespace
{
// std::stoi() would otherwise accept "20abc", " 20", "1e3" or "00020" and silently
// keep just the leading digits. Parsed as 64-bit so a value above the ceiling is
// rejected rather than wrapped.
bool parsePositiveCount(const std::string& value, uint32_t max, uint32_t& out)
{
    if (value.empty() || value[0] == '0' || value.find_first_not_of("0123456789") != std::string::npos)
    {
        return false;
    }

    try
    {
        unsigned long long parsed = std::stoull(value);
        if (parsed > max)
        {
            return false;
        }
        out = static_cast<uint32_t>(parsed);
    }
    catch (const std::exception&)
    {
        return false;
    }
    return true;
}

// The saved path is used by every tool from whatever directory it runs in, so a relative
// path would land in a different place on each run.
bool isAbsolutePath(const std::string& path)
{
    return !path.empty() && path[0] == '/';
}

// The file sink can only open a regular file; a directory would make every tool fail to
// open it and fall back to logging on the console while the config still reports "file".
bool isDirectoryPath(const std::string& path)
{
    struct stat st;
    bool isExistingDir = stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
    return isExistingDir || path[path.size() - 1] == '/';
}
} // namespace

LogConfigUi::LogConfigUi() :
    CommandLineRequester(TOOL_NAME),
    _cmdParser(TOOL_NAME),
    _action(Action::NONE),
    _hasGlobalLevel(false),
    _globalLevel(DEFAULT_SEVERITY),
    _hasMaxLogDirFiles(false),
    _maxLogDirFiles(DEFAULT_MAX_LOG_DIR_FILES),
    _hasLogFilePath(false)
{
    initCmdParser();
}

void LogConfigUi::initCmdParser()
{
    AddDescription("NVIDIA Tools Logger configuration tool. Manages logging severity levels, output sinks, "
                   "and per-module overrides.");

    AddOptions(SET_LEVEL_FLAG, SET_LEVEL_FLAG_SHORT, "LEVEL",
               "Set global severity threshold (debug|info|warning|error|fatal|off)");

    AddOptions(SET_MODULE_FLAG, SET_MODULE_FLAG_SHORT, "MODULE:LEVEL",
               "Set per-module severity (e.g., mtcr:debug). Can be specified multiple times");

    AddOptions(CLEAR_MODULE_FLAG, CLEAR_MODULE_FLAG_SHORT, "MODULE",
               "Remove per-module severity override, reverting to global level. Use 'all' to clear all overrides");

    AddOptions(ENABLE_OUTPUT_FLAG, ENABLE_OUTPUT_FLAG_SHORT, "SINK",
               "Enable an output sink (stdout|stderr|file|syslog). Can be specified multiple times");

    AddOptions(DISABLE_OUTPUT_FLAG, DISABLE_OUTPUT_FLAG_SHORT, "SINK",
               "Disable an output sink (stdout|stderr|file|syslog). Can be specified multiple times");

    AddOptions(SET_MAX_LOG_FILES_FLAG, SET_MAX_LOG_FILES_FLAG_SHORT, "COUNT",
               "Set maximum number of log files in the log directory (1-" + std::to_string(MAX_LOG_DIR_FILES_LIMIT) +
                 ", default: " + std::to_string(DEFAULT_MAX_LOG_DIR_FILES) + ")");

    AddOptions(LOG_FILE_FLAG, LOG_FILE_FLAG_SHORT, "PATH",
               "Write the file sink to PATH (absolute) shared by all tools, and enable the file sink. "
               "Use '" LOG_FILE_DEFAULT_VALUE "' to restore the per-process file in the default log directory");

    AddOptions(SHOW_FLAG, SHOW_FLAG_SHORT, "", "Display the active configuration and resolved layer settings");

    AddOptions(RESET_FLAG, RESET_FLAG_SHORT, "", "Reset the logging configuration to defaults");

    AddOptions(HELP_FLAG, HELP_FLAG_SHORT, "", "Show this help message and exit");

    AddOptions(VERSION_FLAG, VERSION_FLAG_SHORT, "", "Show version and exit");

    _cmdParser.AddRequester(this);
}

ParseStatus LogConfigUi::HandleOption(std::string name, std::string value)
{
    if (name == HELP_FLAG)
    {
        printHelp();
        return PARSE_OK_WITH_EXIT;
    }

    if (name == VERSION_FLAG)
    {
        print_version_string(TOOL_NAME, "");
        return PARSE_OK_WITH_EXIT;
    }

    if (name == SET_LEVEL_FLAG)
    {
        Severity level;
        if (!parseSeverityName(value, level))
        {
            std::cerr << "Error: Invalid severity level '" << value << "'. "
                      << "Valid levels: " << buildValidSeverityList() << std::endl;
            return PARSE_ERROR;
        }
        _hasGlobalLevel = true;
        _globalLevel = level;
        return PARSE_OK;
    }

    if (name == SET_MODULE_FLAG)
    {
        size_t colonPos = value.find(':');
        if (colonPos == std::string::npos || colonPos == 0 || colonPos == value.size() - 1)
        {
            std::cerr << "Error: Invalid module format '" << value << "'. "
                      << "Expected format: MODULE:LEVEL (e.g., mtcr:debug)" << std::endl;
            return PARSE_ERROR;
        }

        std::string moduleName = value.substr(0, colonPos);
        std::string levelStr = value.substr(colonPos + 1);

        Layer layer;
        if (!isConfigurableModule(moduleName, layer))
        {
            std::cerr << "Error: Unknown module '" << moduleName << "'. "
                      << "Valid modules: " << buildValidLayerList() << std::endl;
            return PARSE_ERROR;
        }

        if (layer == Layer::ALL)
        {
            Severity level;
            if (!parseSeverityName(levelStr, level))
            {
                std::cerr << "Error: Invalid severity level '" << levelStr << "'. "
                          << "Valid levels: " << buildValidSeverityList() << std::endl;
                return PARSE_ERROR;
            }
            for (const auto& entry : getLayerTable())
            {
                if (entry.layer != Layer::ALL && entry.layer != Layer::LOGGER)
                {
                    _moduleOverrides.push_back({entry.name, level});
                }
            }
            return PARSE_OK;
        }

        Severity level;
        if (!parseSeverityName(levelStr, level))
        {
            std::cerr << "Error: Invalid severity level '" << levelStr << "'. "
                      << "Valid levels: " << buildValidSeverityList() << std::endl;
            return PARSE_ERROR;
        }

        _moduleOverrides.push_back({getLayerName(layer), level});
        return PARSE_OK;
    }

    if (name == CLEAR_MODULE_FLAG)
    {
        Layer layer;
        if (!isConfigurableModule(value, layer))
        {
            std::cerr << "Error: Unknown module '" << value << "'. "
                      << "Valid modules: " << buildValidLayerList() << std::endl;
            return PARSE_ERROR;
        }

        if (layer == Layer::ALL)
        {
            for (const auto& entry : getLayerTable())
            {
                if (entry.layer != Layer::ALL && entry.layer != Layer::LOGGER)
                {
                    _modulesToClear.push_back(entry.name);
                }
            }
        }
        else
        {
            _modulesToClear.push_back(getLayerName(layer));
        }
        return PARSE_OK;
    }

    if (name == ENABLE_OUTPUT_FLAG)
    {
        Sink sink;
        if (!parseSinkName(value, sink))
        {
            std::cerr << "Error: Unknown sink '" << value << "'. "
                      << "Valid sinks: " << buildValidSinkList() << std::endl;
            return PARSE_ERROR;
        }
        _sinksToEnable.push_back(sink);
        return PARSE_OK;
    }

    if (name == DISABLE_OUTPUT_FLAG)
    {
        Sink sink;
        if (!parseSinkName(value, sink))
        {
            std::cerr << "Error: Unknown sink '" << value << "'. "
                      << "Valid sinks: " << buildValidSinkList() << std::endl;
            return PARSE_ERROR;
        }
        _sinksToDisable.push_back(sink);
        return PARSE_OK;
    }

    if (name == SET_MAX_LOG_FILES_FLAG)
    {
        uint32_t count = 0;
        if (!parsePositiveCount(value, MAX_LOG_DIR_FILES_LIMIT, count))
        {
            std::cerr << "Error: Invalid value '" << value << "' for --" << SET_MAX_LOG_FILES_FLAG
                      << ". Expected an integer between 1 and " << MAX_LOG_DIR_FILES_LIMIT << "." << std::endl;
            return PARSE_ERROR;
        }
        _hasMaxLogDirFiles = true;
        _maxLogDirFiles = count;
        return PARSE_OK;
    }

    if (name == LOG_FILE_FLAG)
    {
        if (value == LOG_FILE_DEFAULT_VALUE)
        {
            _logFilePath.clear();
        }
        else if (!isAbsolutePath(value))
        {
            std::cerr << "Error: Invalid path '" << value << "' for --" << LOG_FILE_FLAG
                      << ". Expected an absolute path or '" << LOG_FILE_DEFAULT_VALUE << "'." << std::endl;
            return PARSE_ERROR;
        }
        else if (isDirectoryPath(value))
        {
            std::cerr << "Error: Invalid path '" << value << "' for --" << LOG_FILE_FLAG
                      << ". Expected a file path, not a directory." << std::endl;
            return PARSE_ERROR;
        }
        else
        {
            _logFilePath = value;
        }
        _hasLogFilePath = true;
        _sinksToEnable.push_back(Sink::FILE_SINK);
        return PARSE_OK;
    }

    if (name == SHOW_FLAG)
    {
        _action = Action::SHOW;
        return PARSE_OK;
    }

    if (name == RESET_FLAG)
    {
        _action = Action::RESET;
        return PARSE_OK;
    }

    std::cerr << "Error: Unknown option '" << name << "'" << std::endl;
    return PARSE_ERROR;
}

int LogConfigUi::run(int argc, char** argv)
{
    ParseStatus rc = _cmdParser.ParseOptions(argc, argv);

    if (rc == PARSE_OK_WITH_EXIT)
    {
        return 0;
    }

    if (rc != PARSE_OK)
    {
        std::cerr << _cmdParser.GetErrDesc() << std::endl;
        std::cerr << "Run '" << TOOL_NAME << " --help' for usage information." << std::endl;
        return 1;
    }

    bool hasModifications = _hasGlobalLevel || _hasMaxLogDirFiles || _hasLogFilePath || !_moduleOverrides.empty() ||
                            !_modulesToClear.empty() || !_sinksToEnable.empty() || !_sinksToDisable.empty();

    if (_action == Action::NONE && !hasModifications)
    {
        std::cerr << "Error: No action specified. Use --show, --reset, or a modification flag." << std::endl;
        std::cerr << "Run '" << TOOL_NAME << " --help' for usage information." << std::endl;
        return 1;
    }

    LogConfig config;

    if (_action == Action::RESET)
    {
        config.reset();
        if (!config.save(DEFAULT_CONFIG_PATH))
        {
            return 1;
        }
        std::cout << "Configuration reset to defaults." << std::endl;

        if (hasModifications)
        {
            std::cerr << "Warning: Modification flags ignored due to --reset." << std::endl;
        }
        return 0;
    }

    // Showing defaults for a config that could not be loaded, or saving over it, would hide
    // the user's actual settings, so stop and point at how to get past it instead.
    LoadStatus loadStatus = config.load(DEFAULT_CONFIG_PATH);
    if (loadStatus == LoadStatus::PERMISSION_DENIED)
    {
        std::cerr << "Error: Permission denied reading configuration file " << DEFAULT_CONFIG_PATH << "." << std::endl;
        std::cerr << "Run '" << TOOL_NAME << "' as root." << std::endl;
        return 1;
    }

    if (loadStatus == LoadStatus::READ_ERROR)
    {
        std::cerr << "Error: Cannot open configuration file " << DEFAULT_CONFIG_PATH << "." << std::endl;
        return 1;
    }

    if (loadStatus == LoadStatus::INVALID_FORMAT)
    {
        std::cerr << "Error: Cannot load configuration file " << DEFAULT_CONFIG_PATH << "." << std::endl;
        std::cerr << "Run '" << TOOL_NAME << " --" << RESET_FLAG << "' to restore the default configuration."
                  << std::endl;
        return 1;
    }

    if (hasModifications)
    {
        if (_hasGlobalLevel)
        {
            config.setGlobalLevel(_globalLevel);
        }

        if (_hasMaxLogDirFiles)
        {
            config.setMaxLogDirFiles(_maxLogDirFiles);
        }

        if (_hasLogFilePath)
        {
            config.setLogFilePath(_logFilePath);
        }

        for (const auto& moduleName : _modulesToClear)
        {
            config.clearModuleLevel(moduleName);
        }

        for (const auto& override : _moduleOverrides)
        {
            config.setModuleLevel(override.moduleName, override.level);
        }

        for (const auto& sink : _sinksToEnable)
        {
            config.enableSink(sink);
        }

        for (const auto& sink : _sinksToDisable)
        {
            config.disableSink(sink);
        }

        // Turning logging on without naming a destination should produce visible output, so
        // a bare --set-level on a config that has never chosen a sink picks the console for
        // the user. Scoped to "no sink flags in this invocation" so that an explicit
        // --disable-output is never undone by the default.
        if (_hasGlobalLevel && _sinksToEnable.empty() && _sinksToDisable.empty() && config.getActiveSinks().empty())
        {
            config.enableSink(Sink::STDOUT);
        }

        if (!config.save(DEFAULT_CONFIG_PATH))
        {
            return 1;
        }
        std::cout << "Configuration saved to " << DEFAULT_CONFIG_PATH << std::endl;
        std::cout << std::endl;
    }
    else if (_action == Action::SHOW)
    {
        config.show();
    }

    return 0;
}

void LogConfigUi::printHelp()
{
    std::cout << _cmdParser.GetUsage() << std::endl;
}

/* The logger's own meta layer is enabled automatically for any session that logs,
   so it is not addressable as a module: treating it as unknown keeps the CLI from
   accepting a setting it would never apply. */
bool LogConfigUi::isConfigurableModule(const std::string& moduleName, Layer& layer) const
{
    return parseLayerName(moduleName, layer) && layer != Layer::LOGGER;
}

std::string LogConfigUi::buildValidLayerList() const
{
    std::string result;
    for (const auto& entry : getLayerTable())
    {
        if (entry.layer == Layer::LOGGER)
        {
            continue;
        }
        if (!result.empty())
        {
            result += ", ";
        }
        result += entry.name;
    }
    return result;
}

std::string LogConfigUi::buildValidSeverityList() const
{
    std::string result;
    for (const auto& entry : getSeverityTable())
    {
        if (!result.empty())
        {
            result += ", ";
        }
        result += entry.name;
    }
    return result;
}

std::string LogConfigUi::buildValidSinkList() const
{
    std::string result;
    for (const auto& entry : getSinkTable())
    {
        if (!result.empty())
        {
            result += ", ";
        }
        result += entry.name;
    }
    return result;
}

} // namespace nvtoolslogger
