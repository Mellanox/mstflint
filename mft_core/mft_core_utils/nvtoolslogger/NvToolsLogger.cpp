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

#include "nvtoolslogger/NvToolsLogger.h"
#include "nvtoolslogger/nvtoolslogger_c.h"
#include "nvtoolslogger/log_config.h"
#include "nvtoolslogger/log_config_defs.h"
#include "nvtoolslogger/layers.h"

#include "mft_core/mft_core_utils/operating_system_api/FactoryOperatingSystemAPI.h"
#include "common/tools_version.h"

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/syslog_sink.h>

#include <algorithm>
#include <array>
#include <cerrno>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

static const size_t LOG_FORMAT_BUFFER_SIZE = 4096;
static const size_t LOG_FILE_MAX_SIZE = 10 * 1024 * 1024; // 10 MB
static const size_t LOG_FILE_MAX_FILES = 5;

// Standard event pattern: timestamp, colored severity, layer name, source location, message.
static const char* const LOG_PATTERN_STANDARD = "[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] [%n] [%s:%# %!] %v";
// Startup banner pattern: no severity tag or source location - the banner
// describes the session, not an event, and bypasses level filtering.
static const char* const LOG_PATTERN_BANNER = "[%Y-%m-%d %H:%M:%S.%e] [%n] %v";

// Callers often log a failure and then read errno, so logging and logger init must leave it untouched.
class ErrnoGuard
{
public:
    ErrnoGuard() : _saved(errno) {}
    ~ErrnoGuard() { errno = _saved; }

private:
    ErrnoGuard(const ErrnoGuard&) = delete;
    ErrnoGuard& operator=(const ErrnoGuard&) = delete;

    int _saved;
};

struct LogFileInfo
{
    std::string path;
    uint64_t lastModified;

    bool operator<(const LogFileInfo& other) const { return lastModified < other.lastModified; }
};

static std::string getBaseLogDirectory()
{
    // Standard system log directory
    return "/var/log/mstflint/";
}

static void cleanupOldLogFiles(std::string& logDir, size_t maxFiles)
{
    std::vector<LogFileInfo> files;

    // Perform exactly ONE directory scan
    DIR* dir = opendir(logDir.c_str());
    if (dir != nullptr)
    {
        struct dirent* ent;
        while ((ent = readdir(dir)) != nullptr)
        {
            std::string name(ent->d_name);

            // Target only log files and ignore "." and ".."
            if (name == "." || name == ".." || name.find(".log") == std::string::npos)
            {
                continue;
            }

            std::string fullPath = logDir + name;
            struct stat st;

            // stat() safely identifies regular files across ALL Linux filesystems (ext4, XFS, etc.)
            if (stat(fullPath.c_str(), &st) == 0 && S_ISREG(st.st_mode))
            {
                files.push_back({fullPath, static_cast<uint64_t>(st.st_mtime)});
            }
        }
        closedir(dir);
    }

    // Delete excess files
    if (files.size() > maxFiles)
    {
        std::sort(files.begin(), files.end());

        size_t filesToDelete = files.size() - maxFiles;
        for (size_t i = 0; i < filesToDelete; ++i)
        {
            // If std::remove returns != 0, it means the file
            // is locked or another process just deleted it. We safely ignore the failure
            // and continue cleaning up the rest.
            std::remove(files[i].path.c_str());
        }
    }
}

static spdlog::level::level_enum toSpdlogLevel(nvtoolslogger::Severity severity)
{
    switch (severity)
    {
        case nvtoolslogger::Severity::Debug:
            return spdlog::level::debug;
        case nvtoolslogger::Severity::Info:
            return spdlog::level::info;
        case nvtoolslogger::Severity::Warning:
            return spdlog::level::warn;
        case nvtoolslogger::Severity::Error:
            return spdlog::level::err;
        case nvtoolslogger::Severity::Fatal:
            return spdlog::level::critical;
        case nvtoolslogger::Severity::Default:
            return spdlog::level::off;
        default:
            return spdlog::level::off;
    }
}

static spdlog::level::level_enum toSpdlogLevel(int severity)
{
    return toSpdlogLevel(static_cast<nvtoolslogger::Severity>(severity));
}

// A tool's stdout is a data channel, not a display: MFT tools capture and parse each
// other's stdout (mlxfwreset reads a register value out of mcra's). Log records written
// there corrupt that value for the caller. When stdout is not a terminal nobody is
// reading the records anyway, so the stdout sink sends them to stderr instead.
static bool isStdoutTerminal()
{
    return isatty(STDOUT_FILENO) != 0;
}

static const char* const LEVEL_ENV_VAR = "NVTOOLSLOGGER_LEVEL";

// NVTOOLSLOGGER_LEVEL=1..5 maps onto Severity::Debug..Fatal. When set, it takes over the
// session entirely instead of layering on the JSON config, so a quick "turn logging on"
// env var always behaves the same regardless of whatever config file happens to be present.
static bool getEnvSeverityOverride(nvtoolslogger::Severity& out)
{
    const char* value = std::getenv(LEVEL_ENV_VAR);
    if (value == nullptr)
    {
        return false;
    }

    char* end = nullptr;
    long level = std::strtol(value, &end, 10);
    if (end == value || *end != '\0' || level < 1 || level > 5)
    {
        return false;
    }

    out = static_cast<nvtoolslogger::Severity>(level - 1);
    return true;
}

static std::string getProcessLogName()
{
    std::string name = "mft";
    char buf[256] = {0};
    ssize_t len = readlink("/proc/self/exe", buf, sizeof(buf) - 1);
    if (len > 0)
    {
        buf[len] = '\0';
        std::string path(buf);
        size_t pos = path.rfind('/');
        name = (pos != std::string::npos) ? path.substr(pos + 1) : path;
    }
    return name + "_" + std::to_string(getpid());
}

namespace nvtoolslogger
{
struct NvToolsLogger::Impl
{
    bool _initialized;
    std::array<std::shared_ptr<spdlog::logger>, MFT_LAYER_COUNT> _loggers;
    // Created on first use and shared by every overridden layer, as initialize() shares its sinks.
    spdlog::sink_ptr _overrideSink;

    Impl() : _initialized(false) {}

    void initialize()
    {
        if (_initialized)
        {
            return;
        }

        nvtoolslogger::LogConfig config;
        nvtoolslogger::Severity envLevel;
        if (getEnvSeverityOverride(envLevel))
        {
            config.setGlobalLevel(envLevel);
            config.enableSink(nvtoolslogger::Sink::STDOUT);
        }
        else
        {
            if (config.load(nvtoolslogger::DEFAULT_CONFIG_PATH) != nvtoolslogger::LoadStatus::OK)
            {
                return;
            }
        }

        // Deliberately the _st (single-threaded) sink variants: they take no lock,
        // so a log record costs a level compare and a formatted write. The contract
        // this buys is on the call sites, not here - MFT_LOG_* must be called from
        // one thread per process. A tool that needs to log from several threads has
        // to move this file to the _mt variants first; sharing sink instances across
        // layers means there is no way to make only one layer thread-safe.
        std::vector<spdlog::sink_ptr> sinks;

        // Resolved after the loop so that enabling both console sinks, or having stdout
        // demoted onto stderr, still yields a single sink per stream instead of duplicates.
        bool isStdout = false;
        bool isStderr = false;

        for (const auto& sink : config.getActiveSinks())
        {
            switch (sink)
            {
                case nvtoolslogger::Sink::STDOUT:
                    if (isStdoutTerminal())
                    {
                        isStdout = true;
                    }
                    else
                    {
                        isStderr = true;
                    }
                    break;
                case nvtoolslogger::Sink::STDERR:
                    isStderr = true;
                    break;
                case nvtoolslogger::Sink::FILE_SINK:
                {
                    const std::string& customPath = config.getLogFilePath();
                    try
                    {
                        if (!customPath.empty())
                        {
                            // Shared by concurrent tool runs: plain append, because per-process
                            // size rotation would rename the file out from under the others.
                            sinks.push_back(std::make_shared<spdlog::sinks::basic_file_sink_st>(customPath));
                        }
                        else
                        {
                            std::string logDir = getBaseLogDirectory();
                            cleanupOldLogFiles(logDir, config.getMaxLogDirFiles());
                            std::string logPath = logDir + getProcessLogName() + ".log";
                            sinks.push_back(std::make_shared<spdlog::sinks::rotating_file_sink_st>(
                              logPath, LOG_FILE_MAX_SIZE, LOG_FILE_MAX_FILES));
                        }
                    }
                    catch (const spdlog::spdlog_ex& ex)
                    {
                        fprintf(stderr, "Failed to initialize file logger: %s\n", ex.what());
                    }
                    break;
                }
                case nvtoolslogger::Sink::SYSLOG:
                    sinks.push_back(std::make_shared<spdlog::sinks::syslog_sink_st>("mft", LOG_PID, LOG_USER, false));
                    break;
                default:
                    break;
            }
        }

        if (isStdout)
        {
            sinks.push_back(std::make_shared<spdlog::sinks::stdout_color_sink_st>());
        }
        if (isStderr)
        {
            sinks.push_back(std::make_shared<spdlog::sinks::stderr_color_sink_st>());
        }

        if (sinks.empty())
        {
            sinks.push_back(std::make_shared<spdlog::sinks::stderr_color_sink_st>());
        }

        const auto& layerTable = nvtoolslogger::getLayerTable();
        for (const auto& entry : layerTable)
        {
            if (entry.layer == nvtoolslogger::Layer::ALL)
            {
                continue;
            }

            int idx = static_cast<int>(entry.layer);
            if (idx < 0 || idx >= MFT_LAYER_COUNT)
            {
                continue;
            }

            auto logger = std::make_shared<spdlog::logger>(std::string(entry.name), sinks.begin(), sinks.end());

            logger->set_level(toSpdlogLevel(config.getEffectiveLevel(entry.name)));

            // All layer loggers share the same sink instances
            logger->set_pattern(LOG_PATTERN_STANDARD);
            logger->flush_on(spdlog::level::err);

            _loggers[idx] = logger;
        }

        _initialized = true;
        logStartupInfo();
    }

    // Records process identity once per session so every log file/stream is
    // self-describing: which process wrote it, how it was invoked, and which
    // MFT build produced it. Emitted on the always-enabled LOGGER layer so it
    // surfaces regardless of which tool layers are active. Best effort: any
    // failure here is swallowed so it can never prevent the logger from being
    // created.
    void logStartupInfo()
    {
        const int layer = static_cast<int>(nvtoolslogger::Layer::LOGGER);
        auto& metaLogger = _loggers[layer];
        if (!metaLogger)
        {
            return;
        }

        // Gather the metadata first: these OS/version calls can throw, and we
        // must not touch the shared sink patterns until we know we have lines to
        // emit (otherwise a throw could leave the sinks in banner mode).
        std::string pidLine;
        std::string cmdLine;
        std::string versionLine;
        try
        {
            auto os = FactoryOperatingSystemAPI::GetInstance();

            std::string exeName;
            try
            {
                exeName = os->GetExecutableName();
            }
            catch (const std::exception&)
            {
                exeName = "mft";
            }

            char versionBuf[512] = {0};
            get_version_string(versionBuf, sizeof(versionBuf), exeName.c_str(), "");

            pidLine = "PID: " + std::to_string(os->GetPID());
            cmdLine = "Command line: " + os->GetCommandLineString();
            versionLine = std::string("MFT version: ") + versionBuf;
        }
        catch (...)
        {
            // Startup metadata is diagnostic only; never let it break logging.
            return;
        }

        // Emit the banner under the label-free pattern, then restore the standard
        // pattern so all subsequent logging (through the shared sinks) is normal.
        const int severity = static_cast<int>(nvtoolslogger::Severity::Debug);
        metaLogger->set_pattern(LOG_PATTERN_BANNER);
        log(layer, severity, __FILE__, __LINE__, __func__, pidLine.c_str());
        log(layer, severity, __FILE__, __LINE__, __func__, cmdLine.c_str());
        log(layer, severity, __FILE__, __LINE__, __func__, versionLine.c_str());
        metaLogger->set_pattern(LOG_PATTERN_STANDARD);
    }

    void destroy()
    {
        if (!_initialized)
        {
            return;
        }
        for (auto& logger : _loggers)
        {
            logger.reset();
        }
        _initialized = false;
    }

    void log(int layer, int severity, const char* file, int line, const char* func, const char* message)
    {
        if (layer < 0 || layer >= MFT_LAYER_COUNT)
        {
            return;
        }

        auto& logger = _loggers[layer];
        if (!logger)
        {
            return;
        }
        if (message == nullptr)
        {
            return;
        }
        logger->log(spdlog::source_loc{file, line, func}, toSpdlogLevel(severity), message);
    }

    void setLevel(nvtoolslogger::Layer layer, nvtoolslogger::Severity severity)
    {
        int idx = static_cast<int>(layer);
        // The meta layer follows whether the session logs at all, so it is never overridden.
        if (idx <= static_cast<int>(nvtoolslogger::Layer::LOGGER) || idx >= MFT_LAYER_COUNT)
        {
            return;
        }

        if (!_overrideSink)
        {
            _overrideSink = std::make_shared<spdlog::sinks::stderr_color_sink_st>();
        }

        auto logger = std::make_shared<spdlog::logger>(std::string(nvtoolslogger::getLayerName(layer)), _overrideSink);
        logger->set_level(toSpdlogLevel(severity));
        logger->set_pattern(LOG_PATTERN_STANDARD);
        logger->flush_on(spdlog::level::err);

        _loggers[idx] = logger;
    }

    bool isEnabled(int layer, int severity) const
    {
        if (layer < 0 || layer >= MFT_LAYER_COUNT)
        {
            return false;
        }
        // "off" is a layer setting, not a message severity; spdlog would report it as always enabled.
        if (severity < MFT_SEV_DEBUG || severity > MFT_SEV_FATAL)
        {
            return false;
        }

        const auto& logger = _loggers[layer];
        return logger && logger->should_log(toSpdlogLevel(severity));
    }
};

NvToolsLogger& NvToolsLogger::getInstance()
{
    static NvToolsLogger instance;
    return instance;
}

NvToolsLogger::NvToolsLogger() : _impl(new Impl())
{
    ErrnoGuard errnoGuard;
    initialize();
}

NvToolsLogger::~NvToolsLogger()
{
    destroy();
    delete _impl;
}

void NvToolsLogger::initialize()
{
    _impl->initialize();
}

void NvToolsLogger::destroy()
{
    _impl->destroy();
}

void NvToolsLogger::log(Layer layer, Severity severity, const char* message, const char* file, int line, const char* func)
{
    ErrnoGuard errnoGuard;
    _impl->log(static_cast<int>(layer), static_cast<int>(severity), file, line, func, message);
}

void NvToolsLogger::debug(Layer layer, const char* message, const char* file, int line, const char* func)
{
    log(layer, Severity::Debug, message, file, line, func);
}

void NvToolsLogger::info(Layer layer, const char* message, const char* file, int line, const char* func)
{
    log(layer, Severity::Info, message, file, line, func);
}

void NvToolsLogger::warning(Layer layer, const char* message, const char* file, int line, const char* func)
{
    log(layer, Severity::Warning, message, file, line, func);
}

void NvToolsLogger::error(Layer layer, const char* message, const char* file, int line, const char* func)
{
    log(layer, Severity::Error, message, file, line, func);
}

void NvToolsLogger::fatal(Layer layer, const char* message, const char* file, int line, const char* func)
{
    log(layer, Severity::Fatal, message, file, line, func);
}

void NvToolsLogger::logf(Layer layer, Severity severity, const char* file, int line, const char* func, const char* fmt, ...)
{
    ErrnoGuard errnoGuard;
    if (fmt == nullptr)
    {
        return;
    }
    char buffer[LOG_FORMAT_BUFFER_SIZE];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    buffer[sizeof(buffer) - 1] = '\0';
    va_end(args);

    _impl->log(static_cast<int>(layer), static_cast<int>(severity), file, line, func, buffer);
}

void NvToolsLogger::setLevel(Layer layer, Severity severity)
{
    ErrnoGuard errnoGuard;
    _impl->setLevel(layer, severity);
}

bool NvToolsLogger::isEnabled(Layer layer, Severity severity) const
{
    return _impl->isEnabled(static_cast<int>(layer), static_cast<int>(severity));
}

} // namespace nvtoolslogger

extern "C" void mft_log(int layer, int severity, const char* file, int line, const char* func, const char* message)
{
    if (layer < 0 || layer >= MFT_LAYER_COUNT)
    {
        return;
    }
    if (message == nullptr)
    {
        return;
    }
    nvtoolslogger::NvToolsLogger::getInstance().log(static_cast<nvtoolslogger::Layer>(layer),
                                             static_cast<nvtoolslogger::Severity>(severity), message, file, line, func);
}

extern "C" void mft_log_fmt(int layer, int severity, const char* file, int line, const char* func, const char* fmt, ...)
{
    ErrnoGuard errnoGuard;
    if (fmt == nullptr)
    {
        return;
    }
    if (layer < 0 || layer >= MFT_LAYER_COUNT)
    {
        return;
    }
    char buffer[LOG_FORMAT_BUFFER_SIZE];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    buffer[sizeof(buffer) - 1] = '\0';
    va_end(args);

    nvtoolslogger::NvToolsLogger::getInstance().log(static_cast<nvtoolslogger::Layer>(layer),
                                             static_cast<nvtoolslogger::Severity>(severity), buffer, file, line, func);
}

extern "C" void mft_log_set_level(int layer, int severity)
{
    if (layer < 0 || layer >= MFT_LAYER_COUNT)
    {
        return;
    }
    if (severity < MFT_SEV_DEBUG || severity > MFT_SEV_NONE)
    {
        return;
    }
    nvtoolslogger::NvToolsLogger::getInstance().setLevel(static_cast<nvtoolslogger::Layer>(layer),
                                                         static_cast<nvtoolslogger::Severity>(severity));
}

extern "C" int mft_log_is_enabled(int layer, int severity)
{
    return nvtoolslogger::NvToolsLogger::getInstance().isEnabled(static_cast<nvtoolslogger::Layer>(layer),
                                                                 static_cast<nvtoolslogger::Severity>(severity)) ?
             1 :
             0;
}
