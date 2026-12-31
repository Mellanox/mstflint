/*
 * Copyright (c) 2023 NVIDIA CORPORATION & AFFILIATES. ALL RIGHTS RESERVED.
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

#ifndef RESDUMP_UTILS_H
#define RESDUMP_UTILS_H

#include <common/compatibility.h>
#include <common/tools_endianness.h>
#include "resource_dump_error_handling.h"

#include <string>
#include <iostream>
#include <sstream>

namespace mft
{
namespace resource_dump
{

using namespace std;

template<typename ISTREAM, typename OSTREAM>
std::string get_big_endian_string_impl(ISTREAM& is, OSTREAM& os)
{
    std::string result;
    union
    {
        char as_bytes[4];
        uint32_t as_int;
    } dword;

    try
    {
        const typename OSTREAM::pos_type end_pos = os.tellp();
        const size_t dword_count = end_pos > 0 ? static_cast<size_t>(end_pos / 4) : 0;
        result.reserve(dword_count * 4);
        is.seekg(0);
        for (size_t i = 0; i < dword_count; i += 1)
        {
            is.read(dword.as_bytes, 4);
            if (__BYTE_ORDER != __BIG_ENDIAN)
            {
                dword.as_int = mft_cpu_to_be32(dword.as_int);
            }
            result.append(dword.as_bytes, 4);
        }
        return result;
    }
    catch (const std::ios_base::failure&)
    {
        throw ResourceDumpException(ResourceDumpException::Reason::BIG_ENDIAN_CONVERSION_FAILED);
    }
}

template<typename STREAM>
std::string get_big_endian_string_impl(STREAM& str)
{
    return get_big_endian_string_impl<STREAM, STREAM>(str, str);
}

} // namespace resource_dump
} // namespace mft

#endif // RESDUMP_UTILS_H
