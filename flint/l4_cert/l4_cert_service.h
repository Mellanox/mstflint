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

#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "flint/l4_cert/l4_cert.h"

namespace l4_cert
{
struct HttpResponse
{
    HttpResponse() : status(0) {}
    long status;
    std::string contentType;
    std::vector<uint8_t> body;
};

// The only part that talks to the network. The real one uses libcurl (l4_cert_curl.cpp); the tests use a fake.
class HttpClient
{
public:
    virtual ~HttpClient() {}
    // POST a form, with HTTP Basic authentication (the token request).
    virtual bool postForm(const std::string& url,
                          const std::string& user,
                          const std::string& password,
                          const std::string& formBody,
                          HttpResponse& response,
                          std::string& error) = 0;
    // GET with extra headers, for example "Authorization: Bearer ..." (the certificate lookup).
    virtual bool get(const std::string& url,
                     const std::vector<std::string>& headers,
                     HttpResponse& response,
                     std::string& error) = 0;
};

struct CertServiceConfig
{
    CertServiceConfig() : algorithm("ML-DSA-87") {}
    std::string tokenUrl;
    std::string baseUrl;
    std::string bucket;    // the product family (CX9 or BF4U): it must be set before a fetch
    std::string algorithm; // publicKeyAlgorithm filter, so one certificate matches
    std::string scope;     // empty: "read:<bucket>"
    std::string clientId;
    std::string clientSecret;
    std::string token;    // a token given by the user: used as it is, and never cached
    std::string cacheDir; // where the token is cached between runs; empty: no cache
};

std::string urlEncode(const std::string& text);
// The name of the identifier type in the API of the certificate service: chip_sn, ult or mdir.
std::string apiTypeName(L4IdType type);
std::string buildLookupUrl(const CertServiceConfig& config, const L4Identity& identity);
std::string httpStatusMessage(long status);

// Why a fetch failed, for the exit code: the service cannot be reached (the
// operator may run it again), the identifier is not in the database, or any
// other failure.
enum FetchError
{
    FETCH_OTHER = 1,
    FETCH_UNREACHABLE = 2,
    FETCH_NOT_FOUND = 3
};

// Fetches the certificate (raw DER) with one identifier. No fallback.
// The token comes from the first of these that is valid: the one given by the user, the one cached by an earlier
// run, a new one requested with the client ID and secret (and then cached). A cached token that the service
// rejects is replaced once. A reply that is not one DER certificate, or more than one certificate, is an error.
class CertServiceProvider : public FlintErrMsg
{
public:
    CertServiceProvider(const CertServiceConfig& config, HttpClient& http) : _config(config), _http(http), _clock(NULL) {}
    // The time source of the token cache. Only the tests change it.
    void setClock(long (*clock)()) { _clock = clock; }
    bool fetch(const L4Identity& identity, std::vector<u_int8_t>& der, std::string& error);
    // The same, and the kind of the failure.
    bool fetch(const L4Identity& identity, std::vector<u_int8_t>& der, std::string& error, FetchError& kind);

private:
    bool doFetch(const L4Identity& identity, std::vector<u_int8_t>& der, std::string& error);
    bool getToken(std::string& token, bool& fromCache, std::string& error);
    bool requestToken(std::string& token, long& expiresIn, std::string& error);
    bool lookup(const std::string& token,
                const L4Identity& identity,
                std::vector<u_int8_t>& der,
                long& status,
                std::string& error);
    std::string cachePath() const;
    bool readCachedToken(std::string& token) const;
    void writeCachedToken(const std::string& token, long expiresIn) const;
    void removeCachedToken() const;
    long now() const;
    CertServiceConfig _config;
    HttpClient& _http;
    long (*_clock)();
    FetchError _kind = FETCH_OTHER;
};

// The configuration of the certificate service. The addresses of the service and
// of its token are read only from the environment (CN_BASE_URL, CN_TOKEN_URL), and
// they have no default. The credentials are read from the environment
// (CN_CLIENT_ID, CN_CLIENT_SECRET, CN_ACCESS_TOKEN) as the fallback;
// the flags of the command win over them. The token is cached in
// CN_TOKEN_CACHE_DIR, or in $XDG_CACHE_HOME/mft, or in $HOME/.cache/mft.
CertServiceConfig certServiceDefaultConfig();
} // namespace l4_cert
