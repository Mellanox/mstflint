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

namespace l4_cert
{
std::string curlErrorText(int code)
{
    switch (code)
    {
        case 5: // CURLE_COULDNT_RESOLVE_PROXY
        case 6: // CURLE_COULDNT_RESOLVE_HOST
            return "Cannot resolve the address of the certificate service.";
        case 7: // CURLE_COULDNT_CONNECT
            return "Cannot connect to the certificate service.";
        case 28: // CURLE_OPERATION_TIMEDOUT
            return "The request to the certificate service timed out.";
        case 51: // CURLE_PEER_FAILED_VERIFICATION (old name)
        case 60: // CURLE_SSL_CACERT
        case 83: // CURLE_SSL_ISSUER_ERROR
            return "The certificate of the service is not trusted: the root certificate is missing. Make sure the "
                   "system trusts the root certificates of the service, or set CN_CA_BUNDLE to a file that has them.";
        case 77: // CURLE_SSL_CACERT_BADFILE
            return "The CA file given in CN_CA_BUNDLE cannot be read.";
        case 35: // CURLE_SSL_CONNECT_ERROR
        case 53: // CURLE_SSL_ENGINE_NOTFOUND
        case 54: // CURLE_SSL_ENGINE_SETFAILED
        case 58: // CURLE_SSL_CERTPROBLEM
        case 59: // CURLE_SSL_CIPHER
        case 64: // CURLE_USE_SSL_FAILED
        case 66: // CURLE_SSL_ENGINE_INITFAILED
        case 80: // CURLE_SSL_SHUTDOWN_FAILED
        case 82: // CURLE_SSL_CRL_BADFILE
        case 90: // CURLE_SSL_PINNEDPUBKEYNOTMATCH
        case 91: // CURLE_SSL_INVALIDCERTSTATUS
            return "The secure connection to the certificate service failed (libcurl error " + std::to_string(code) +
                   ").";
        default:
            return "The connection to the certificate service failed (libcurl error " + std::to_string(code) + ").";
    }
}
} // namespace l4_cert

#ifdef USE_CURL
#include <curl/curl.h>

#include <cstdlib>
#include <fstream>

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

// The certificates that the server is checked against. The check is never turned off. CN_CA_BUNDLE gives a file;
// without it, the first of the usual system files that exists is used, because the libcurl of the build does not
// know where the system keeps them.
static std::string caBundle()
{
    const char* given = getenv("CN_CA_BUNDLE");
    if (given != NULL && given[0] != '\0')
    {
        return given;
    }
    static const char* const FILES[] = {"/etc/pki/tls/certs/ca-bundle.crt", "/etc/ssl/certs/ca-certificates.crt",
                                        "/etc/ssl/ca-bundle.pem"};
    for (size_t i = 0; i < sizeof(FILES) / sizeof(FILES[0]); i++)
    {
        if (std::ifstream(FILES[i]).good())
        {
            return FILES[i];
        }
    }
    return "";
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
    const std::string bundle = caBundle();
    if (!bundle.empty())
    {
        curl_easy_setopt(curl, CURLOPT_CAINFO, bundle.c_str());
    }
    if (headerList != NULL)
    {
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headerList);
    }
    CURLcode code = curl_easy_perform(curl);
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
