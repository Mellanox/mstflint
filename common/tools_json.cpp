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

 #include "tools_json.h"

 #include <cstring>
 #include <fstream>

 #include "common/tools_string.h"

 #include <algorithm>
 #include <cerrno>
 #include <cstdio>
 #include <cstdlib>
 #include <limits>
 #include <sstream>
 #include <vector>

 namespace nbu
 {
 namespace mft
 {
 namespace common
 {
 
 // Implementation of class ReaderWrapper
 // ////////////////////////////////
 
 ReaderWrapper::ReaderWrapper()
 {
     reader = new Json::Reader{};
 }
 
 ReaderWrapper::~ReaderWrapper()
 {
     delete reader;
 }
 
 Json::Reader* ReaderWrapper::getReader()
 {
     return reader;
 }
 
 // Implementation of class ReaderWrapper
 // ////////////////////////////////
 
 void AssertMandatory(const Json::Value& value, const std::string& fieldName)
 {
     if (value[fieldName].empty())
     {
         throw std::invalid_argument(string_format("field '%s' is missing", fieldName.c_str()));
     }
 }
 
 std::string GetStrValue(const Json::Value& value, bool isNumber)
 {
     if (value.empty())
     {
         return isNumber ? "0" : "";
     }
     else
     {
         return value.asString();
     }
 }
 
 std::string GetStrValue(const Json::Value& value, const std::string& fieldName, bool isMandatory, bool isNumber)
 {
     std::string strValue;
     if (value.isMember(fieldName))
     {
         const Json::Value& fieldValue = value[fieldName];
         if (!fieldValue.isString())
         {
             throw std::invalid_argument(string_format("field '%s' must be a string", fieldName.c_str()));
         }
         strValue = fieldValue.asString();
     }
     if (strValue.empty())
     {
         if (isMandatory)
         {
             throw std::invalid_argument(string_format("field '%s' is missing", fieldName.c_str()));
         }
         return isNumber ? "0" : "";
     }
     if (isNumber)
     {
         char* endPtr = nullptr;
         errno = 0;
         std::strtoul(strValue.c_str(), &endPtr, 16);
         if (*endPtr != '\0' || errno == ERANGE)
         {
             throw std::invalid_argument(string_format("field '%s' must be a hexadecimal number", fieldName.c_str()));
         }
     }
     return strValue;
 }
 
 u_int32_t GetUIntFromStrValue(const Json::Value& value, const std::string& fieldName, bool isMandatory)
 {
     std::string strValue = GetStrValue(value, fieldName, isMandatory, true);
     if (strValue.size() >= 2 && strValue.substr(0, 2) == "0x")
     {
         strValue = strValue.substr(2);
     }
     if (strValue.size() > 8)
     {
         throw std::invalid_argument(string_format("field '%s' is too large", fieldName.c_str()));
     }
     return std::strtoul(strValue.c_str(), nullptr, 16);
 }
 
 u_int32_t GetUIntValue(const Json::Value& value, const std::string& fieldName, bool isMandatory)
 {
     if (value[fieldName].empty())
     {
         if (isMandatory)
         {
             throw std::invalid_argument(string_format("field '%s' is missing", fieldName.c_str()));
         }
         return 0;
     }
     else
     {
         if (!value[fieldName].isUInt())
         {
             throw std::invalid_argument(string_format("field '%s' must be a number", fieldName.c_str()));
         }
         return value[fieldName].asUInt();
     }
 }
 
 template<typename T>
 void SetUIntIfPresentImpl(const Json::Value& root, const std::string& fieldName, T& out)
 {
     if (root.isMember(fieldName))
     {
         unsigned long value = std::stoul(GetStrValue(root, fieldName, true, true), nullptr, 16);
         unsigned long maxValue = static_cast<unsigned long>(std::numeric_limits<T>::max());
         if (value > maxValue)
         {
             throw std::invalid_argument(
               string_format("field '%s' value 0x%lx exceeds the maximum of 0x%lx", fieldName.c_str(), value, maxValue));
         }
         out = static_cast<T>(value);
     }
 }
 
 void SetUIntIfPresent(const Json::Value& root, const std::string& fieldName, u_int8_t& out)
 {
     SetUIntIfPresentImpl(root, fieldName, out);
 }
 
 void SetUIntIfPresent(const Json::Value& root, const std::string& fieldName, u_int16_t& out)
 {
     SetUIntIfPresentImpl(root, fieldName, out);
 }
 
 void SetUIntIfPresent(const Json::Value& root, const std::string& fieldName, u_int32_t& out)
 {
     SetUIntIfPresentImpl(root, fieldName, out);
 }
 
 std::string FormatSourceLocation(const std::string& text, int lineNum, int column)
 {
     std::vector<std::string> lines;
     std::istringstream textStream(text);
     for (std::string line; std::getline(textStream, line);)
     {
         lines.push_back(line);
     }
     // getline drops the empty line after a final newline, where an error at the end of the text is reported
     if ((size_t)lineNum == lines.size() + 1 && (text.empty() || text.back() == '\n'))
     {
         lines.push_back("");
     }
     if (lineNum < 1 || column < 1 || (size_t)lineNum > lines.size())
     {
         return "";
     }
 
     const int contextLines = 2;
     std::string formatted = "";
     char gutter[16];
     for (int i = std::max(1, lineNum - contextLines); i <= std::min((int)lines.size(), lineNum + contextLines); i++)
     {
         snprintf(gutter, sizeof(gutter), "%5d | ", i);
         formatted += "\n" + std::string(gutter) + lines[i - 1];
         if (i == lineNum)
         {
             formatted += "\n      | " + std::string(column - 1, '~') + "^";
         }
     }
     return formatted;
 }
 
 const Json::Value* ResolveJsonPointer(const Json::Value& root, const std::string& pointer)
 {
     const Json::Value* value = &root;
     size_t start = 1;
     while (start <= pointer.size() && !pointer.empty())
     {
         size_t end = pointer.find('/', start);
         if (end == std::string::npos)
         {
             end = pointer.size();
         }
         std::string token = pointer.substr(start, end - start);
         // RFC 6901 escapes: ~1 is '/', ~0 is '~'
         for (size_t pos = 0; (pos = token.find('~', pos)) != std::string::npos; pos++)
         {
             token.replace(pos, 2, token.compare(pos, 2, "~1") == 0 ? "/" : "~");
         }
         if (value->isArray())
         {
             if (token.empty() || token.find_first_not_of("0123456789") != std::string::npos ||
                 std::stoul(token) >= value->size())
             {
                 return nullptr;
             }
             value = &(*value)[(Json::ArrayIndex)std::stoul(token)];
         }
         else if (value->isObject() && value->isMember(token))
         {
             value = &(*value)[token];
         }
         else
         {
             return nullptr;
         }
         start = end + 1;
     }
     return value;
 }
 
 std::string FormatTextOffset(const std::string& text, size_t offset)
 {
     if (offset > text.size())
     {
         return "";
     }
     size_t lineStart = offset == 0 ? std::string::npos : text.rfind('\n', offset - 1);
     lineStart = lineStart == std::string::npos ? 0 : lineStart + 1;
     const int lineNum = 1 + (int)std::count(text.begin(), text.begin() + offset, '\n');
     const int column = (int)(offset - lineStart) + 1;
     return FormatSourceLocation(text, lineNum, column);
 }
 
 std::string FormatJsonValueLocation(const std::string& text, const Json::Value* value)
 {
     // jsoncpp records where each parsed value starts; values it didn't parse from text have no range
     if (!value || value->getOffsetLimit() <= 0)
     {
         return "";
     }
     return FormatTextOffset(text, value->getOffsetStart());
 }
 
 std::string FormatJsonPointerLocation(const std::string& text, const Json::Value& root, const std::string& pointer)
 {
     return FormatJsonValueLocation(text, ResolveJsonPointer(root, pointer));
 }
 
 } // namespace common
 } // namespace mft
 } // namespace nbu

 extern "C"
 {
     bool GetStrValue(char* file, const char* key, char* out, unsigned len)
     {
         if (!out || len <= 0)
         {
             return false;
         }
 
         std::ifstream jsonStream(file);
         if (!jsonStream)
         {
             return false;
         }
 
         Json::CharReaderBuilder readerBuilder;
         JSONCPP_STRING errs;
         Json::Value jsonValue;
 
         if (!Json::parseFromStream(readerBuilder, jsonStream, &jsonValue, &errs) || jsonValue[key].empty() ||
             !jsonValue[key].isString())
         {
             return false;
         }
 
         std::string value = jsonValue[key].asString();
         strncpy(out, value.c_str(), len - 1);
         out[len - 1] = '\0';
 
         return true;
     }
 }
 