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

#include "flint/l4_cert/l4_cert_service.h"

namespace l4_cert
{
// Our own text for a libcurl error code (a CURLcode). The text of libcurl names the host, so it is never shown.
std::string curlErrorText(int code);

// True for the libcurl codes of a server certificate that the CA file in use does not vouch for.
bool isTrustError(int code);

// The first of the files that can be opened, or an empty string when none can.
std::string firstReadableFile(const std::vector<std::string>& files);

// The CA files of the system, in the order they are tried; empty on Windows.
std::vector<std::string> systemCaCandidates();

// The first of systemCaCandidates() that can be opened, or an empty string when none can (Windows has a certificate
// store instead, and libcurl reads it with CURLSSLOPT_NATIVE_CA).
std::string systemCaFile();

// Where the tool installs ca-bundle.crt: the folder of the running exe on Windows, ROOT_PATH + "etc/mstflint/" in
// mstflint.
std::string shippedCaPath();

// shippedCaPath(), or an empty string when the file is not there. It is the last CA source, used only when the trust
// of the system fails.
std::string shippedCaFile();

// The name the DEBUG log gives to the CA source of a request. The shipped file, used on the retry, is named there.
std::string caSourceName(bool hasOverride, bool hasSystemFile, bool nativeStore);

// The libcurl implementation of HttpClient. curl_global_init() runs for the first client, and curl_global_cleanup()
// when the last one is gone.
class CurlHttpClient : public HttpClient
{
public:
    CurlHttpClient();
    virtual ~CurlHttpClient();
    virtual bool postForm(const std::string& url,
                          const std::string& user,
                          const std::string& password,
                          const std::string& formBody,
                          HttpResponse& response,
                          std::string& error);
    virtual bool
      get(const std::string& url, const std::vector<std::string>& headers, HttpResponse& response, std::string& error);
};
} // namespace l4_cert
