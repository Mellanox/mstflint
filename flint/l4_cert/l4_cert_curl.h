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
// Our own text for a libcurl error code. The text of libcurl names the host, so it is never shown. The codes are the
// stable numbers of CURLcode, so the function does not need libcurl.
std::string curlErrorText(int code);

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
