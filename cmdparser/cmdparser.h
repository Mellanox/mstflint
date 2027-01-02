/*
 * Copyright (c) 2013-2025 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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

#include <stdlib.h>

#include <list>
#include <vector>
#include <map>
#include <string>

/******************************************************/
typedef enum
{
    // Returns: 0 - OK / 1 - parsing error / 2 - OK but need to exit / 3 - some other error
    PARSE_OK = 0,
    PARSE_ERROR = 1,
    PARSE_OK_WITH_EXIT = 3,
    PARSE_ERROR_SHOW_USAGE = 4
} ParseStatus;

typedef struct option_ifc
{
    std::string option_name;  // must be valid
    char option_short_name;   // can be used as short option, if space than no short flag
    std::string option_value; // if "" has no argument
    std::string description;  // will be display in usage
    int numOfSpaces;
    bool hidden; // if hidden than will not be diaplayed in regular usage
    bool is_mandatory;
} option_ifc_t;

typedef struct optional_help_section_data
{
    // format is:
    // <str1>: <str2> (with alignments)
    std::string name; // section's name
    std::string str1; // left string
    std::string str2; // right string
} optional_sec_data_t;

typedef std::vector<option_ifc> vec_option_t;
typedef std::vector<std::pair<std::string, std::vector<optional_help_section_data>>> optional_sections_t;

class CommandLineRequester
{
protected:
    // members
    vec_option_t options;
    std::string name;
    std::string description;
    optional_sections_t optional_sections_vec;

    // methods
    std::string BuildOptStr(const option_ifc_t& opt) const;
    std::string
      FormatUsageStr(std::string str, int str_type_len, int ident_size, int is_not_description, bool is_left_side) const;
    std::string GetUsageOptionalSection(const std::vector<optional_help_section_data>& section_vec) const;
    std::string GetUsageOptional1Str(const optional_help_section_data& section_data) const;
    std::string GetUsageOptional2Str(const optional_help_section_data& section_data) const;

public:
    // methods
    CommandLineRequester(std::string req_name) : name(req_name) {}
    virtual ~CommandLineRequester() {}
    inline void setToolName(std::string req_name) { name = req_name; }
    inline void AddOptions(option_ifc_t options[], int arr_size)
    {
        for (int i = 0; i < arr_size; ++i)
            this->options.push_back(options[i]);
    }
    inline void AddOptions(std::string option_name,
                           char option_short_name,
                           std::string option_value,
                           std::string description,
                           bool hidden = false,
                           bool is_mandatory = false,
                           int numOfSpaces = 0)
    {
        option_ifc_t opt;
        opt.option_name = option_name;
        opt.option_short_name = option_short_name;
        opt.option_value = option_value;
        opt.description = description;
        opt.numOfSpaces = numOfSpaces;
        opt.hidden = hidden;
        opt.is_mandatory = is_mandatory;
        this->options.push_back(opt);
    }
    inline void AddDescription(std::string desc) { this->description = desc; }

    inline vec_option_t& GetOptions() { return this->options; }
    inline std::string& GetName() { return this->name; }

    // Add the data str1 and/or str2 to the optional help section "section_name".
    // If "section_name" does not exist, don't worry, it would be created."
    void AddOptionalSectionData(std::string section_name = "", std::string str1 = "", std::string str2 = "");

    std::string GetUsageSynopsis(bool hidden_options = false);
    std::string GetUsageDescription();
    std::string GetUsageOptions(bool hidden_options = false);
    std::string GetUsageOptionalSections(std::vector<std::string> excluded_sections = std::vector<std::string>());

    virtual ParseStatus HandleOption(std::string name, std::string value) = 0;
};

/******************************************************/
typedef std::list<CommandLineRequester*> list_p_command_line_req;
typedef std::map<char, std::string> map_char_str;
typedef std::map<std::string, CommandLineRequester*> map_str_p_command_line_req;

class CommandLineParser
{
private:
    // members
    list_p_command_line_req p_requesters_list;
    map_char_str short_opt_to_long_opt;
    map_str_p_command_line_req long_opt_to_req_map;

    std::string name;
    std::string last_error;
    std::string last_unknown_options;
    bool reject_empty_args;
    bool lone_letter_is_short;

    // methods
    void SetLastError(const char* fmt, ...);

public:
    // methods
    CommandLineParser(std::string parser_name) :
        name(parser_name),
        last_error(""),
        last_unknown_options(""),
        reject_empty_args(false),
        lone_letter_is_short(false)
    {
    }
    ~CommandLineParser() {}

    inline const char* GetErrDesc() { return this->last_error.c_str(); }
    inline const char* GetUnknownOptions() { return this->last_unknown_options.c_str(); }
    inline void setParserName(std::string parser_name) { name = parser_name; }
    inline void SetRejectEmptyArgs(bool enable) { reject_empty_args = enable; }
    inline void SetLoneLetterIsShort(bool enable) { lone_letter_is_short = enable; }
    int AddRequester(CommandLineRequester* p_req); // if multiple option than fail

    ParseStatus ParseOptions(int argc,
                             char** argv,
                             bool ignore_unknown_options = false,
                             const list_p_command_line_req& ignored_requesters = list_p_command_line_req());

    std::string GetSynopsis(bool hidden_options = false) const;
    std::string GetUsage(bool hidden_options = false,
                         const std::vector<std::string>& excluded_sections = std::vector<std::string>()) const;
};
