/*
 * Copyright (c) 2026 NVIDIA CORPORATION & AFFILIATES. ALL RIGHTS RESERVED.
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

#include <cstdio>

#include "gtest/gtest.h"

#include "mlxreg_exception.h"
#include "mlxreg_parser.h"

using mlxreg::MlxRegException;
using mlxreg::RegAccessParser;

namespace
{
u_int32_t parse(const char* text)
{
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "%s", text);
    u_int32_t value = 0;
    RegAccessParser::strToUint32(buffer, value);
    return value;
}
} // namespace

TEST(RegAccessParser_strToUint32, AcceptsValuesUpToUint32Max)
{
    EXPECT_EQ(parse("0"), 0u);
    EXPECT_EQ(parse("1"), 1u);
    EXPECT_EQ(parse("0x10"), 0x10u);
    EXPECT_EQ(parse("010"), 8u);
    EXPECT_EQ(parse("2147483648"), 0x80000000u);
    EXPECT_EQ(parse("4294967295"), 0xffffffffu);
    EXPECT_EQ(parse("0xffffffff"), 0xffffffffu);
}

TEST(RegAccessParser_strToUint32, RejectsValuesAboveUint32Max)
{
    // On LP64 strtoul() accepts these without setting ERANGE, so they used to be
    // silently truncated to the low 32 bits (4294967297 became 1).
    EXPECT_THROW(parse("4294967296"), MlxRegException);
    EXPECT_THROW(parse("4294967297"), MlxRegException);
    EXPECT_THROW(parse("0x100000000"), MlxRegException);
    EXPECT_THROW(parse("0x100000001"), MlxRegException);
    EXPECT_THROW(parse("0x1ffffffff"), MlxRegException);
    EXPECT_THROW(parse("18446744073709551615"), MlxRegException);
    EXPECT_THROW(parse("18446744073709551616"), MlxRegException);
}

TEST(RegAccessParser_strToUint32, RejectsNegativeAndMalformedInput)
{
    EXPECT_THROW(parse("-1"), MlxRegException);
    EXPECT_THROW(parse("abc"), MlxRegException);
    EXPECT_THROW(parse("12abc"), MlxRegException);
    EXPECT_THROW(parse("0x"), MlxRegException);
}
