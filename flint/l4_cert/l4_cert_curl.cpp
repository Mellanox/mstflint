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

#include "flint/l4_cert/l4_cert_curl.h"

#ifdef USE_CURL
#include <curl/curl.h>
#endif

#include "nvtoolslogger/NvToolsLogger.h"

#include <fstream>

#include "common/compatibility.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#ifndef USE_CURL
// A build without libcurl has no curl.h, and curlErrorText still needs the names: these are the stable numbers of
// CURLcode.
enum
{
    CURLE_COULDNT_RESOLVE_PROXY = 5,
    CURLE_COULDNT_RESOLVE_HOST = 6,
    CURLE_COULDNT_CONNECT = 7,
    CURLE_OPERATION_TIMEDOUT = 28,
    CURLE_SSL_CONNECT_ERROR = 35,
    CURLE_SSL_ENGINE_NOTFOUND = 53,
    CURLE_SSL_ENGINE_SETFAILED = 54,
    CURLE_SSL_CERTPROBLEM = 58,
    CURLE_SSL_CIPHER = 59,
    CURLE_PEER_FAILED_VERIFICATION = 60,
    CURLE_USE_SSL_FAILED = 64,
    CURLE_SSL_ENGINE_INITFAILED = 66,
    CURLE_SSL_CACERT_BADFILE = 77,
    CURLE_SSL_SHUTDOWN_FAILED = 80,
    CURLE_SSL_CRL_BADFILE = 82,
    CURLE_SSL_ISSUER_ERROR = 83,
    CURLE_SSL_PINNEDPUBKEYNOTMATCH = 90,
    CURLE_SSL_INVALIDCERTSTATUS = 91
};
#endif

namespace l4_cert
{
std::string curlErrorText(int code)
{
    switch (code)
    {
        case CURLE_COULDNT_RESOLVE_PROXY:
            return "Cannot resolve the address of the proxy. Check the proxy setting (the https_proxy variable).";
        case CURLE_COULDNT_RESOLVE_HOST:
            return "Cannot resolve the address of the certificate service.";
        case CURLE_COULDNT_CONNECT:
            return "Cannot connect to the certificate service.";
        case CURLE_OPERATION_TIMEDOUT:
            return "The request to the certificate service timed out.";
        case 51: // CURLE_PEER_FAILED_VERIFICATION in libcurl before 7.62; CURLE_OBSOLETE51 in the current one
        case CURLE_PEER_FAILED_VERIFICATION:
        case CURLE_SSL_ISSUER_ERROR:
            return "The certificate of the service is not trusted: the root certificate is missing. Make sure the "
                   "system trusts the root certificates of the service, or set CN_CA_BUNDLE to a file that has them.";
        case CURLE_SSL_CACERT_BADFILE:
            return "The CA file given in CN_CA_BUNDLE cannot be read.";
        case CURLE_SSL_CONNECT_ERROR:
        case CURLE_SSL_ENGINE_NOTFOUND:
        case CURLE_SSL_ENGINE_SETFAILED:
        case CURLE_SSL_CERTPROBLEM:
        case CURLE_SSL_CIPHER:
        case CURLE_USE_SSL_FAILED:
        case CURLE_SSL_ENGINE_INITFAILED:
        case CURLE_SSL_SHUTDOWN_FAILED:
        case CURLE_SSL_CRL_BADFILE:
        case CURLE_SSL_PINNEDPUBKEYNOTMATCH:
        case CURLE_SSL_INVALIDCERTSTATUS:
            return "The secure connection to the certificate service failed (libcurl error " + std::to_string(code) +
                   ").";
        default:
            return "The connection to the certificate service failed (libcurl error " + std::to_string(code) + ").";
    }
}

bool isTrustError(int code)
{
    // 51 is CURLE_PEER_FAILED_VERIFICATION in libcurl before 7.62.
    return code == 51 || code == CURLE_PEER_FAILED_VERIFICATION || code == CURLE_SSL_ISSUER_ERROR;
}

std::string firstReadableFile(const std::vector<std::string>& files)
{
    for (size_t i = 0; i < files.size(); i++)
    {
        if (!files[i].empty() && std::ifstream(files[i].c_str()).good())
        {
            return files[i];
        }
    }
    return "";
}

std::vector<std::string> systemCaCandidates()
{
    std::vector<std::string> files;
#ifndef _WIN32 // Windows has no CA file; libcurl reads its certificate store (CURLSSLOPT_NATIVE_CA).
    files.push_back("/etc/pki/tls/certs/ca-bundle.crt");
    files.push_back("/etc/ssl/certs/ca-certificates.crt");
    files.push_back("/etc/ssl/ca-bundle.pem");
    // FreeBSD
    files.push_back("/etc/ssl/cert.pem");
#endif
    return files;
}

std::string systemCaFile()
{
    return firstReadableFile(systemCaCandidates());
}

std::string shippedCaPath()
{
#ifdef _WIN32
    // The folder of the running exe, where the installer puts ca-bundle.crt.
    char exe[MAX_PATH];
    const DWORD length = GetModuleFileNameA(NULL, exe, MAX_PATH);
    const std::string exePath(exe, length < MAX_PATH ? length : 0);
    const size_t slash = exePath.find_last_of("\\/");
    return slash == std::string::npos ? "" : exePath.substr(0, slash + 1) + "ca-bundle.crt";
#elif defined(MSTFLINT)
    return std::string(ROOT_PATH) + "etc/mstflint/ca-bundle.crt"; // the path mlxfwupdate uses (cmd_line_params.cpp)
#else
    return std::string(ROOT_PATH) + "etc/mft/ca-bundle.crt"; // the path mlxfwupdate uses (cmd_line_params.cpp)
#endif
}

std::string shippedCaFile()
{
    return firstReadableFile(std::vector<std::string>(1, shippedCaPath()));
}

std::string caSourceName(bool hasOverride, bool hasSystemFile, bool nativeStore)
{
    if (hasOverride)
    {
        return "override";
    }
    if (hasSystemFile)
    {
        return "system file";
    }
    return nativeStore ? "Windows store" : "libcurl default";
}
} // namespace l4_cert

#ifdef USE_CURL
#include <cstdlib>

namespace l4_cert
{
static int g_clients = 0;

CurlHttpClient::CurlHttpClient()
{
    if (g_clients++ == 0)
    {
        curl_global_init(CURL_GLOBAL_DEFAULT);
    }
}

CurlHttpClient::~CurlHttpClient()
{
    if (--g_clients == 0)
    {
        curl_global_cleanup();
    }
}

static size_t collectBody(char* data, size_t size, size_t count, void* userData)
{
    std::vector<uint8_t>* body = static_cast<std::vector<uint8_t>*>(userData);
    body->insert(body->end(), reinterpret_cast<uint8_t*>(data), reinterpret_cast<uint8_t*>(data) + size * count);
    return size * count;
}

// Runs one prepared request, and fills the response. The handle and the header list are freed here.
static bool perform(CURL* curl, struct curl_slist* headerList, HttpResponse& response, std::string& error)
{
    response = HttpResponse();
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, collectBody);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response.body);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 30L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 60L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 0L);
    // libcurl sends no User-Agent by itself, and some gateways refuse a request without one.
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "flint-l4-cert");
    // The check of the server is never turned off. The CA sources, in order: CN_CA_BUNDLE (used alone), the trust of
    // the system, and the ca-bundle.crt that is installed with the tool, which is tried once, and only when the trust
    // of the system fails.
    const char* given = getenv("CN_CA_BUNDLE");
    const bool hasOverride = given != NULL && given[0] != '\0';
    std::string systemFile;
    if (hasOverride)
    {
        curl_easy_setopt(curl, CURLOPT_CAINFO, given);
    }
    else
    {
        systemFile = systemCaFile();
        if (!systemFile.empty())
        {
            curl_easy_setopt(curl, CURLOPT_CAINFO, systemFile.c_str());
        }
#ifdef _WIN32
        curl_easy_setopt(curl, CURLOPT_SSL_OPTIONS, (long)CURLSSLOPT_NATIVE_CA);
#endif
    }
#ifdef _WIN32
    const bool nativeStore = true;
#else
    const bool nativeStore = false;
#endif
    MLXFWOPS_LOG_DEBUG("CA source: %s", caSourceName(hasOverride, !systemFile.empty(), nativeStore).c_str());
    if (headerList != NULL)
    {
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headerList);
    }
    CURLcode code = curl_easy_perform(curl);
    if (!hasOverride && isTrustError((int)code))
    {
        const std::string shipped = shippedCaFile();
        if (!shipped.empty())
        {
            MLXFWOPS_LOG_DEBUG("CA source: shipped (libcurl error %d with the trust of the system)", (int)code);
            response = HttpResponse();
            curl_easy_setopt(curl, CURLOPT_CAINFO, shipped.c_str());
            code = curl_easy_perform(curl);
        }
    }
    bool ok = (code == CURLE_OK);
    if (ok)
    {
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response.status);
        char* contentType = NULL;
        curl_easy_getinfo(curl, CURLINFO_CONTENT_TYPE, &contentType);
        if (contentType != NULL)
        {
            response.contentType = contentType;
        }
    }
    else
    {
        // Our own text hides the host name that the libcurl text carries, so the libcurl text goes to the log only.
        MLXFWOPS_LOG_DEBUG("libcurl error %d: %s", (int)code, curl_easy_strerror(code));
        error = curlErrorText((int)code);
    }
    if (headerList != NULL)
    {
        curl_slist_free_all(headerList);
    }
    curl_easy_cleanup(curl);
    return ok;
}

bool CurlHttpClient::postForm(const std::string& url,
                              const std::string& user,
                              const std::string& password,
                              const std::string& formBody,
                              HttpResponse& response,
                              std::string& error)
{
    CURL* curl = curl_easy_init();
    if (curl == NULL)
    {
        error = "Cannot start libcurl.";
        return false;
    }
    std::string userPassword = user + ":" + password;
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, formBody.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, (long)formBody.size());
    curl_easy_setopt(curl, CURLOPT_HTTPAUTH, (long)CURLAUTH_BASIC);
    curl_easy_setopt(curl, CURLOPT_USERPWD, userPassword.c_str());
    struct curl_slist* headerList = curl_slist_append(NULL, "Content-Type: application/x-www-form-urlencoded");
    return perform(curl, headerList, response, error);
}

bool CurlHttpClient::get(const std::string& url,
                         const std::vector<std::string>& headers,
                         HttpResponse& response,
                         std::string& error)
{
    CURL* curl = curl_easy_init();
    if (curl == NULL)
    {
        error = "Cannot start libcurl.";
        return false;
    }
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);
    struct curl_slist* headerList = NULL;
    for (size_t i = 0; i < headers.size(); i++)
    {
        headerList = curl_slist_append(headerList, headers[i].c_str());
    }
    return perform(curl, headerList, response, error);
}
} // namespace l4_cert
#else  // USE_CURL
namespace l4_cert
{
CurlHttpClient::CurlHttpClient() {}
CurlHttpClient::~CurlHttpClient() {}

bool CurlHttpClient::postForm(const std::string&,
                              const std::string&,
                              const std::string&,
                              const std::string&,
                              HttpResponse&,
                              std::string& error)
{
    error = "This build has no libcurl, so the certificate cannot be fetched from the certificate service.";
    return false;
}

bool CurlHttpClient::get(const std::string&, const std::vector<std::string>&, HttpResponse&, std::string& error)
{
    error = "This build has no libcurl, so the certificate cannot be fetched from the certificate service.";
    return false;
}
} // namespace l4_cert
#endif // USE_CURL
