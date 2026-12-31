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

#include "flint/l4_cert/l4_cert_service.h"

#include "mlxfwops/lib/mlxfwops_com.h"
#include "nvtoolslogger/NvToolsLogger.h"

#include <json/reader.h>
#include <json/value.h>
#include <json/writer.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <memory>
#include <sstream>

#ifndef _WIN32
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#else
#include <direct.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace l4_cert
{
// Reads a string value from the JSON text. The token reply and the cache file are the only JSON this client reads.
static bool jsonGetString(const std::string& text, const std::string& key, std::string& value)
{
    Json::Value root;
    Json::CharReaderBuilder builder;
    std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
    std::string errs;
    if (!reader->parse(text.data(), text.data() + text.size(), &root, &errs) || !root.isObject() ||
        !root.isMember(key) || !root[key].isString())
    {
        return false;
    }
    value = root[key].asString();
    return true;
}

static bool jsonGetNumber(const std::string& text, const std::string& key, long& value)
{
    Json::Value root;
    Json::CharReaderBuilder builder;
    std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
    std::string errs;
    if (!reader->parse(text.data(), text.data() + text.size(), &root, &errs) || !root.isObject() ||
        !root.isMember(key) || !root[key].isNumeric())
    {
        return false;
    }
    // Server value: one year at most, so now() + value cannot overflow a 32-bit long. Also rejects NaN.
    const double number = root[key].asDouble();
    if (!(number >= 0.0 && number <= 31536000.0))
    {
        return false;
    }
    value = (long)number;
    return true;
}

static std::string envOr(const char* name, const std::string& fallback)
{
    const char* value = getenv(name);
    return (value != NULL && value[0] != '\0') ? std::string(value) : fallback;
}

static std::string defaultCacheDir()
{
#ifdef _WIN32
    // The folder is private to the user, so the owner-only checks of the other
    // systems are not needed.
    std::string local = envOr("LOCALAPPDATA", "");
    return local.empty() ? "" : local + "\\mft";
#else
    std::string dir = envOr("CN_TOKEN_CACHE_DIR", "");
    if (!dir.empty())
    {
        return dir;
    }
    std::string xdg = envOr("XDG_CACHE_HOME", "");
    if (!xdg.empty())
    {
        return xdg + "/mft";
    }
    std::string home = envOr("HOME", "");
    return home.empty() ? "" : home + "/.cache/mft";
#endif
}

CertServiceConfig certServiceDefaultConfig()
{
    CertServiceConfig config;
    // The addresses come only from the environment, and there is no default.
    config.tokenUrl = envOr("CN_TOKEN_URL", "");
    config.baseUrl = envOr("CN_BASE_URL", "");
    // The credentials: the environment variables are the fallback, and the
    // flags of the command win over them (the command overrides these values).
    config.clientId = envOr("CN_CLIENT_ID", "");
    config.clientSecret = envOr("CN_CLIENT_SECRET", "");
    config.token = envOr("CN_ACCESS_TOKEN", "");
    config.cacheDir = defaultCacheDir();
    return config;
}

std::string urlEncode(const std::string& text)
{
    static const char HEX[] = "0123456789ABCDEF";
    std::string out;
    for (size_t i = 0; i < text.size(); i++)
    {
        unsigned char c = (unsigned char)text[i];
        bool plain = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' ||
                     c == '_' || c == '.' || c == '~';
        if (plain)
        {
            out += (char)c;
        }
        else
        {
            out += '%';
            out += HEX[(c >> 4) & 0xF];
            out += HEX[c & 0xF];
        }
    }
    return out;
}

std::string apiTypeName(L4IdType type)
{
    switch (type)
    {
        case L4_ID_SN:
            return "chip_sn";
        case L4_ID_MDIR_DEVID:
            return "mdir";
        case L4_ID_ULT:
            return "ult";
    }
    return "";
}

std::string buildLookupUrl(const CertServiceConfig& config, const L4Identity& identity)
{
    std::string base = config.baseUrl;
    while (!base.empty() && base[base.size() - 1] == '/')
    {
        base.erase(base.size() - 1);
    }
    std::string url = base + "/product-families/" + urlEncode(config.bucket) + "/products/" +
                      urlEncode(identity.value) + "?identifier_type=" + apiTypeName(identity.type);
    if (!config.algorithm.empty())
    {
        url += "&publicKeyAlgorithm=" + urlEncode(config.algorithm);
    }
    return url;
}

std::string httpStatusMessage(long status)
{
    switch (status)
    {
        case 400:
            return "invalid identifier, identifier type or algorithm";
        case 401:
            return "the token is missing or expired, or it is from the other environment (dev or prod)";
        case 403:
            return "the token has no read scope for this product family (for example read:CX9 or read:BF4U), or this machine is not allowed to use the service";
        case 404:
            return "no such device, or no certificate matches";
        case 406:
            return "the service could not return one certificate, for example because more than one matches";
        case 409:
            return "the identifier belongs to more than one device";
        default:
            return "unexpected reply";
    }
}

static bool containsNoCase(const std::string& text, const std::string& part)
{
    std::string a;
    for (size_t i = 0; i < text.size(); i++)
    {
        char c = text[i];
        a += (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c;
    }
    return a.find(part) != std::string::npos;
}

static bool isHttps(const std::string& url)
{
    return url.compare(0, 8, "https://") == 0;
}

long CertServiceProvider::now() const
{
    return _clock != NULL ? _clock() : (long)time(NULL);
}

// The file name depends on the service and the scope, so tokens of dev and prod never mix. It holds a hash of
// them. The client ID is kept inside the file, and a token of another client is not used when the client ID is
// known. Without a client ID, the cached token is used, so a machine that has no credentials can still run.
std::string CertServiceProvider::cachePath() const
{
    std::string scope = _config.scope.empty() ? "read:" + _config.bucket : _config.scope;
    std::string key = _config.tokenUrl + "\n" + scope;
    unsigned long long hash = 1469598103934665603ULL;
    for (size_t i = 0; i < key.size(); i++)
    {
        hash ^= (unsigned char)key[i];
        hash *= 1099511628211ULL;
    }
    char name[64];
    snprintf(name, sizeof(name), "/l4_token_%016llx.json", hash);
    return _config.cacheDir + "/" + _config.bucket + name;
}

// A token is not used in the last minutes of its life, so it cannot expire during the lookup.
static const long TOKEN_MARGIN_SECONDS = 300;

// Reads the token of a cache file. A file that cannot be read, has no token, belongs to another client (when the
// client ID is known) or has expired gives no token.
static bool parseCacheFile(const std::string& path, const std::string& clientId, long nowSeconds, std::string& token)
{
    std::ifstream in(path.c_str());
    if (!in)
    {
        return false;
    }
    std::stringstream content;
    content << in.rdbuf();
    std::string cached, expiresAt, cachedClient;
    if (!jsonGetString(content.str(), "access_token", cached) || cached.empty() ||
        !jsonGetString(content.str(), "expires_at", expiresAt))
    {
        return false;
    }
    jsonGetString(content.str(), "client_id", cachedClient);
    if (!clientId.empty() && cachedClient != clientId)
    {
        return false;
    }
    if (atol(expiresAt.c_str()) <= nowSeconds)
    {
        return false;
    }
    token = cached;
    return true;
}

#ifdef _WIN32
// The cache folder (%LOCALAPPDATA%\mft) is private to the user, so the
// owner-only checks of the other systems are not needed here.
bool CertServiceProvider::readCachedToken(std::string& token) const
{
    if (_config.cacheDir.empty())
    {
        return false;
    }
    return parseCacheFile(cachePath(), _config.clientId, now(), token);
}

// A folder that exists is not an error; a folder that cannot be made shows
// when the file is written.
static void makeDirectories(const std::string& dir)
{
    for (size_t i = 1; i <= dir.size(); i++)
    {
        if (i == dir.size() || dir[i] == '/' || dir[i] == '\\')
        {
            std::string part = dir.substr(0, i);
            if (part[part.size() - 1] != ':')
            {
                _mkdir(part.c_str());
            }
        }
    }
}

// The cache is a convenience, so a failure to write it is not an error.
void CertServiceProvider::writeCachedToken(const std::string& token, long expiresIn) const
{
    if (_config.cacheDir.empty() || expiresIn <= TOKEN_MARGIN_SECONDS)
    {
        MLXFWOPS_LOG_DEBUG("Token not cached: no cache folder, or it lives too short.");
        return;
    }
    makeDirectories(_config.cacheDir + "/" + _config.bucket);
    Json::Value root;
    root["access_token"] = token;
    root["client_id"] = _config.clientId;
    long expiresAt = now() + expiresIn - TOKEN_MARGIN_SECONDS;
    root["expires_at"] = std::to_string((long long)expiresAt);
    Json::StyledWriter writer;
    const std::string path = cachePath();
    const std::string temp = path + "." + std::to_string((long long)GetCurrentProcessId()) + ".tmp";
    {
        std::ofstream out(temp.c_str(), std::ios::out | std::ios::trunc);
        out << writer.write(root);
        out.close();
        if (!out)
        {
            MLXFWOPS_LOG_DEBUG("Token not cached: cannot write %s", temp.c_str());
            std::remove(temp.c_str());
            return;
        }
    }
    // The cache file is replaced in one step, so a concurrent fetch never reads a
    // partial file.
    if (!MoveFileExA(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING))
    {
        MLXFWOPS_LOG_DEBUG("Token not cached: cannot replace %s", path.c_str());
        std::remove(temp.c_str());
    }
}

void CertServiceProvider::removeCachedToken() const
{
    if (!_config.cacheDir.empty())
    {
        std::remove(cachePath().c_str());
    }
}
#else
bool CertServiceProvider::readCachedToken(std::string& token) const
{
    if (_config.cacheDir.empty())
    {
        return false;
    }
    std::string path = cachePath();
    struct stat st;
    // A file that others can read or write, or that belongs to somebody else, is not trusted.
    if (stat(path.c_str(), &st) != 0 || !S_ISREG(st.st_mode) || (st.st_mode & 077) != 0 || st.st_uid != geteuid())
    {
        return false;
    }
    return parseCacheFile(path, _config.clientId, now(), token);
}

static bool makeDirectories(const std::string& dir)
{
    for (size_t i = 1; i <= dir.size(); i++)
    {
        if (i == dir.size() || dir[i] == '/')
        {
            std::string part = dir.substr(0, i);
            if (mkdir(part.c_str(), 0700) != 0 && errno != EEXIST)
            {
                return false;
            }
        }
    }
    return true;
}

// The cache is a convenience, so a failure to write it is not an error.
void CertServiceProvider::writeCachedToken(const std::string& token, long expiresIn) const
{
    if (_config.cacheDir.empty() || expiresIn <= TOKEN_MARGIN_SECONDS)
    {
        MLXFWOPS_LOG_DEBUG("Token not cached: no cache folder, or it lives too short.");
        return;
    }
    const std::string dir = _config.cacheDir + "/" + _config.bucket;
    if (!makeDirectories(dir))
    {
        MLXFWOPS_LOG_DEBUG("Token not cached: cannot create %s: %s", dir.c_str(), strerror(errno));
        return;
    }
    std::string path = cachePath();
    std::string temp = path + "." + std::to_string((long long)getpid()) + ".tmp";
    int fd = open(temp.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0600);
    if (fd < 0)
    {
        MLXFWOPS_LOG_DEBUG("Token not cached: cannot open %s: %s", temp.c_str(), strerror(errno));
        return;
    }
    Json::Value root;
    root["access_token"] = token;
    root["client_id"] = _config.clientId;
    long expiresAt = now() + expiresIn - TOKEN_MARGIN_SECONDS;
    root["expires_at"] = std::to_string((long long)expiresAt);
    Json::StyledWriter writer;
    std::string text = writer.write(root);
    bool written = write(fd, text.data(), text.size()) == (ssize_t)text.size();
    close(fd);
    if (!written)
    {
        MLXFWOPS_LOG_DEBUG("Token not cached: cannot write %s: %s", temp.c_str(), strerror(errno));
        unlink(temp.c_str());
        return;
    }
    if (rename(temp.c_str(), path.c_str()) != 0)
    {
        MLXFWOPS_LOG_DEBUG("Token not cached: cannot rename %s: %s", temp.c_str(), strerror(errno));
        unlink(temp.c_str());
    }
}

// Used only in fetch(): when the lookup with a cached token returns 401,
// the file is removed and one new token is requested.
void CertServiceProvider::removeCachedToken() const
{
    if (!_config.cacheDir.empty())
    {
        unlink(cachePath().c_str());
    }
}
#endif

bool CertServiceProvider::requestToken(std::string& token, long& expiresIn, std::string& error)
{
    expiresIn = 0;
    if (_config.tokenUrl.empty())
    {
        error = L4_CERT_ERR_TOKEN_URL_NOT_SET;
        return false;
    }
    if (!isHttps(_config.tokenUrl))
    {
        error = "The token address must start with https://.";
        return false;
    }
    if (_config.clientId.empty() || _config.clientSecret.empty())
    {
        error = "The credentials of the certificate service are missing. Give --client_id and "
                "--client_secret (or the environment variables CN_CLIENT_ID and "
                "CN_CLIENT_SECRET), or a token with --cn_access_token (or "
                "CN_ACCESS_TOKEN).";
        return false;
    }
    std::string scope = _config.scope.empty() ? "read:" + _config.bucket : _config.scope;
    std::string form = "grant_type=client_credentials&scope=" + urlEncode(scope);
    HttpResponse response;
    std::string netError;
    if (!_http.postForm(_config.tokenUrl, _config.clientId, _config.clientSecret, form, response, netError))
    {
        _kind = FETCH_UNREACHABLE;
        error = "The token request failed: " + netError;
        return false;
    }
    if (response.status != 200)
    {
        error = "The token request failed with HTTP status " + std::to_string((long long)response.status) +
                ". The client ID or secret may be wrong or expired.";
        return false;
    }
    std::string body(response.body.begin(), response.body.end());
    if (!jsonGetString(body, "access_token", token) || token.empty())
    {
        error = "The token reply has no access_token.";
        return false;
    }
    // Without a lifetime the token is used for this run only.
    if (!jsonGetNumber(body, "expires_in", expiresIn))
    {
        expiresIn = 0;
    }
    return true;
}

bool CertServiceProvider::getToken(std::string& token, bool& fromCache, std::string& error)
{
    fromCache = false;
    if (!_config.token.empty())
    {
        token = _config.token;
        return true;
    }
    if (readCachedToken(token))
    {
        fromCache = true;
        return true;
    }
    long expiresIn = 0;
    if (!requestToken(token, expiresIn, error))
    {
        return false;
    }
    writeCachedToken(token, expiresIn);
    return true;
}

bool CertServiceProvider::lookup(const std::string& token,
                               const L4Identity& identity,
                               std::vector<u_int8_t>& der,
                               long& status,
                               std::string& error)
{
    status = 0;
    if (_config.baseUrl.empty())
    {
        error = L4_CERT_ERR_BASE_URL_NOT_SET;
        return false;
    }
    if (!isHttps(_config.baseUrl))
    {
        error = "The address of the certificate service must start with https://.";
        return false;
    }
    std::vector<std::string> headers;
    headers.push_back("Authorization: Bearer " + token);
    headers.push_back("Accept: application/pkix-cert");
    HttpResponse response;
    std::string netError;
    if (!_http.get(buildLookupUrl(_config, identity), headers, response, netError))
    {
        _kind = FETCH_UNREACHABLE;
        error = "The request to the certificate service failed: " + netError;
        return false;
    }
    status = response.status;
    MLXFWOPS_LOG_DEBUG("Certificate service lookup: HTTP status %ld, content type '%s'", status,
                       response.contentType.c_str());
    if (response.status != 200)
    {
        _kind = response.status == 404 ? FETCH_NOT_FOUND : FETCH_OTHER;
        error = "The lookup in the certificate service failed with HTTP status " +
                std::to_string((long long)response.status) + ": " + httpStatusMessage(response.status) + ".";
        return false;
    }
    if (containsNoCase(response.contentType, "octet-stream"))
    {
        error = "More than one certificate matched, and for now the flow fails.";
        return false;
    }
    if (!containsNoCase(response.contentType, "pkix-cert"))
    {
        error = "The reply is not one DER certificate (content type '" + response.contentType + "').";
        return false;
    }
    der = response.body;
    return true;
}

bool CertServiceProvider::fetch(const L4Identity& identity, std::vector<u_int8_t>& der, std::string& error)
{
    FetchError kind = FETCH_OTHER;
    return fetch(identity, der, error, kind);
}

bool CertServiceProvider::fetch(const L4Identity& identity,
                              std::vector<u_int8_t>& der,
                              std::string& error,
                              FetchError& kind)
{
    _kind = FETCH_OTHER;
    const bool ok = doFetch(identity, der, error);
    kind = ok ? FETCH_OTHER : _kind;
    if (!ok)
    {
        // The same failure, as the error of the provider (like L4CertOps).
        errmsg((int)_kind, "%s", error.c_str());
    }
    return ok;
}

bool CertServiceProvider::doFetch(const L4Identity& identity, std::vector<u_int8_t>& der, std::string& error)
{
    if (_config.bucket != L4_FAMILY_CX9 && _config.bucket != L4_FAMILY_BF4U)
    {
        error = "The product family \"" + _config.bucket + "\" is not supported by the certificate service. Use " +
                L4_FAMILY_CX9 + " or " + L4_FAMILY_BF4U + ".";
        return false;
    }
    std::string token;
    bool fromCache = false;
    if (!getToken(token, fromCache, error))
    {
        return false;
    }
    long status = 0;
    if (lookup(token, identity, der, status, error))
    {
        return true;
    }
    if (status != 401 || !fromCache)
    {
        return false;
    }
    // The service does not accept the cached token any more, so it is replaced once.
    removeCachedToken();
    std::string fresh;
    long expiresIn = 0;
    std::string tokenError;
    if (!requestToken(fresh, expiresIn, tokenError))
    {
        error = "The cached token was rejected, and a new one cannot be requested: " + tokenError;
        return false;
    }
    writeCachedToken(fresh, expiresIn);
    error.clear();
    return lookup(fresh, identity, der, status, error);
}
} // namespace l4_cert
