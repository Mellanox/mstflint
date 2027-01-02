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

/*Includes*/
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>

#include <algorithm>

#include "common/compatibility.h"
#include "my_getopt.h"
#include "cmdparser.h"

using std::string;
using std::vector;

/*Constants*/
#define IDENT_LENGTH 4
#define PREFIX_SPACE_SIZE 8
#define LEFT_STR_MAX_LEN 45
#define RIGHT_STR_MAX_LEN 45
#define COLON_AND_SPACE_SIZE 2
#define TAB_SIZE 4

/*Declarations*/
typedef vector<bool> vec_bool;

static string CreateIndentFromInt(int ident_size);
static void FindAndReplace(string& source, string::size_type pos, string const& find, string const& replace);
static bool FindAndHandleNewLinePos(string& str,
                                    int& product_length,
                                    int& local_space_size,
                                    int& str_type_len,
                                    int& new_line_pos,
                                    string newline_and_ident,
                                    int deli_is_space);

/****************************************************/
/************class CommandLineRequester**************/
/****************************************************/
/* private methods */
string CommandLineRequester::BuildOptStr(const option_ifc_t& opt) const
{
    string str;
    str += CreateIndentFromInt(opt.numOfSpaces * 4);
    if (opt.option_short_name != ' ')
    {
        str += "-";
        str += opt.option_short_name;
        str += "|";
    }
    str += "--";
    str += opt.option_name;
    if (opt.option_value != "")
    {
        str += " ";
        str += opt.option_value;
    }
    return str;
}

string CommandLineRequester::FormatUsageStr(string str,
                                            int str_type_len,
                                            int ident_size,
                                            int is_not_description,
                                            bool is_left_side) const
{
    string ident = CreateIndentFromInt(ident_size);
    string newline_and_ident = "\n" + ident;
    // replace tabs in spaces
    FindAndReplace(str, 0, "\t", CreateIndentFromInt(TAB_SIZE));
    // helper variables for formatting
    int residual = str.size();
    int initial_residual = residual;
    int product_length = 0;
    int local_space_size = is_not_description * ident_size;
    int new_line_pos = 0;
    int space_not_exists_count = 0;

    // iterate while the remained text is longer then a valid line length
    while (residual >= str_type_len + local_space_size)
    {
        // search for a user defined new line.
        if (FindAndHandleNewLinePos(str, product_length, local_space_size, str_type_len, new_line_pos,
                                    newline_and_ident, 0))
        {
            goto next_iteration;
        }
        // if no such is found. try to find a space to break the line at it's position.
        if (FindAndHandleNewLinePos(str, product_length, local_space_size, str_type_len, new_line_pos,
                                    newline_and_ident, 1))
        {
            goto next_iteration;
        }
        // if not found, break the line in a middle of a spaceless word.
        space_not_exists_count++;
        new_line_pos = local_space_size + str_type_len + product_length;
        str.insert(new_line_pos, newline_and_ident);
    next_iteration:
        // update iteration variables
        local_space_size = ident_size;
        initial_residual += ident_size;
        residual = initial_residual - new_line_pos - 1 + space_not_exists_count;
        product_length = new_line_pos;
    }
    // handle the last line remained. if it is the left string - add aligned colon.
    if (is_left_side)
    {
        while (residual < str_type_len + ident_size)
        {
            str += " ";
            residual++;
        }
        str += ": ";
    }
    // Add user defined new lines in last line remained.
    FindAndReplace(str, product_length + local_space_size + 1, "\n", newline_and_ident);
    return str;
}

/* public methods */

// Add the data str1 and/or str2 to the optional help section "section_name", create a new if doesn't exist
void CommandLineRequester::AddOptionalSectionData(string section_name, string str1, string str2)
{
    optional_sec_data_t sec_data;
    sec_data.name = section_name;
    sec_data.str1 = str1;
    sec_data.str2 = str2;
    for (auto& optional_section : this->optional_sections_vec)
    {
        if (optional_section.first == section_name)
        {
            optional_section.second.push_back(sec_data);
            return;
        }
    }
    vector<optional_help_section_data> optional_section_data;
    optional_section_data.push_back(sec_data);
    this->optional_sections_vec.push_back(std::make_pair(section_name, optional_section_data));
}

string CommandLineRequester::GetUsageSynopsis(bool hidden_options)
{
    string prefix_space = CreateIndentFromInt(PREFIX_SPACE_SIZE);
    string prefix_short_space = CreateIndentFromInt(IDENT_LENGTH);
    string curr_str = "";
    string str = prefix_space;
    int curr_line_len = PREFIX_SPACE_SIZE;
    int new_line_pos;

    for (const auto& option : this->options)
    {
        if (hidden_options == false)
        { // display only not hidden options
            if (option.hidden == true)
            {
                continue;
            }
        }
        else
        { // display only hidden options
            if (option.hidden == false)
            {
                continue;
            }
        }
        curr_str += option.is_mandatory ? "<" : "[";
        curr_str += this->BuildOptStr(option);
        curr_str += option.is_mandatory ? ">" : "]";
        if (curr_str.size() + curr_line_len < RIGHT_STR_MAX_LEN + LEFT_STR_MAX_LEN)
        {
            if (curr_line_len > PREFIX_SPACE_SIZE)
            {
                str += " ";
            }
            curr_line_len += curr_str.size();
            str += curr_str;
            curr_str = "";
            continue;
        }
        while (curr_str.size() + curr_line_len >= RIGHT_STR_MAX_LEN + LEFT_STR_MAX_LEN)
        {
            if (curr_str.size() < RIGHT_STR_MAX_LEN + LEFT_STR_MAX_LEN)
            {
                str += "\n" + prefix_space + curr_str;
                curr_line_len = PREFIX_SPACE_SIZE + curr_str.size();
                curr_str = "";
                continue;
            }
            new_line_pos = curr_str.find_last_of(" ", RIGHT_STR_MAX_LEN + LEFT_STR_MAX_LEN);
            if ((size_t)new_line_pos == curr_str.npos)
            {
                new_line_pos = RIGHT_STR_MAX_LEN + LEFT_STR_MAX_LEN;
            }
            else
            {
                new_line_pos += 1;
            }
            if (curr_line_len > PREFIX_SPACE_SIZE)
            {
                str += "\n" + prefix_space;
                curr_line_len = PREFIX_SPACE_SIZE;
            }
            str += curr_str.substr(0, new_line_pos);
            curr_str = curr_str.substr(new_line_pos, curr_str.npos);
            str += "\n" + prefix_space;
            curr_line_len = PREFIX_SPACE_SIZE;
        }
        if (curr_str != "")
        {
            str += curr_str;
            curr_line_len += PREFIX_SPACE_SIZE + curr_str.size();
            curr_str = "";
        }
    }
    if (curr_str != prefix_space)
    {
        str += curr_str;
        str += "\n";
    }
    if (str != "")
    {
        str = prefix_short_space + this->name + "\n" + str;
    }

    return str;
}

string CommandLineRequester::GetUsageDescription()
{
    optional_sec_data_t desc_data;
    desc_data.name = "DESCRIPTION";
    desc_data.str1 = this->description;
    vector<struct optional_help_section_data> desc_vector;
    desc_vector.push_back(desc_data);
    return this->GetUsageOptionalSection(desc_vector);
}

string CommandLineRequester::GetUsageOptions(bool hidden_options)
{
    string str = "";
    string opt_str, desc_str;
    string prefix_space = CreateIndentFromInt(PREFIX_SPACE_SIZE);
    string prefix_short_space = CreateIndentFromInt(IDENT_LENGTH);

    for (const auto& option : this->options)
    {
        if (hidden_options == false)
        { // display only not hidden options
            if (option.hidden == true)
            {
                continue;
            }
        }
        else
        { // display only hidden options
            if (option.hidden == false)
            {
                continue;
            }
        }
        opt_str = prefix_space;
        opt_str += this->BuildOptStr(option);
        opt_str = FormatUsageStr(opt_str, LEFT_STR_MAX_LEN, PREFIX_SPACE_SIZE, 1, true);
        str += opt_str;
        desc_str = FormatUsageStr(option.description, RIGHT_STR_MAX_LEN,
                                  LEFT_STR_MAX_LEN + PREFIX_SPACE_SIZE + COLON_AND_SPACE_SIZE, 0, false);
        str += desc_str;
        str += "\n";
    }
    if (str != "")
    {
        str = prefix_short_space + this->name + "\n" + str;
    }
    return str;
}

string CommandLineRequester::GetUsageOptionalSections(vector<string> excluded_sections)
{
    string res = "";

    for (unsigned i = 0; i < optional_sections_vec.size(); ++i)
    {
        if (find(excluded_sections.begin(), excluded_sections.end(), optional_sections_vec[i].first) !=
            excluded_sections.end())
        {
            continue;
        }
        res += optional_sections_vec[i].first + "\n";
        res += GetUsageOptionalSection(optional_sections_vec[i].second) + "\n";
    }
    return res;
}

string CommandLineRequester::GetUsageOptional1Str(const optional_help_section_data& section_data) const
{
    return FormatUsageStr(CreateIndentFromInt(PREFIX_SPACE_SIZE).append(section_data.str1),
                          LEFT_STR_MAX_LEN + RIGHT_STR_MAX_LEN, PREFIX_SPACE_SIZE, 1, false)
      .append(1, '\n');
}

#include <iostream>
string CommandLineRequester::GetUsageOptional2Str(const optional_help_section_data& section_data) const
{
    return FormatUsageStr(CreateIndentFromInt(PREFIX_SPACE_SIZE).append(section_data.str1), LEFT_STR_MAX_LEN,
                          PREFIX_SPACE_SIZE, 1, true)
      .append(FormatUsageStr(section_data.str2, RIGHT_STR_MAX_LEN,
                             LEFT_STR_MAX_LEN + PREFIX_SPACE_SIZE + COLON_AND_SPACE_SIZE, 0, false))
      .append(1, '\n');
}

string CommandLineRequester::GetUsageOptionalSection(const vector<optional_help_section_data>& section_vec) const
{
    if (section_vec.empty())
        return "";

    string out;
    for (const auto& section : section_vec)
    {
        if (!section.str2.empty())
            out.append(GetUsageOptional2Str(section));
        else
            out.append(GetUsageOptional1Str(section));
    }
    return out;
}

/****************************************************/
/**************class CommandLineParser***************/
/****************************************************/
/* private methods */
void CommandLineParser::SetLastError(const char* fmt, ...)
{
    const int MAX_BUFF = 1024;
    char buff[MAX_BUFF];
    va_list args;

    memset(buff, 0, sizeof(buff));
    va_start(args, fmt);
    vsnprintf(buff, MAX_BUFF, fmt, args);
    va_end(args);

    this->last_error.assign(buff);
    return;
}

/* public methods */
int CommandLineParser::AddRequester(CommandLineRequester* p_req)
{
    for (const auto& option : p_req->GetOptions())
    {
        // long option must be valid
        if (option.option_name == "")
        {
            this->SetLastError("Requester \"%s\" has long option empty", p_req->GetName().c_str());
            return 1;
        }

        // check if long option already exists
        auto long_option = this->long_opt_to_req_map.find(option.option_name);
        if (this->long_opt_to_req_map.end() != long_option)
        {
            this->SetLastError("Option \"%s\" from requester \"%s\" "
                               "already exists in requester \"%s\"",
                               option.option_name.c_str(),
                               p_req->GetName().c_str(),
                               long_option->second->GetName().c_str());
            return 1;
        }

        // check if short option already exists
        if (option.option_short_name != ' ') // if space than no short option
        {
            auto short_option = this->short_opt_to_long_opt.find(option.option_short_name);
            if (this->short_opt_to_long_opt.end() != short_option)
            {
                this->SetLastError("Option \'%c\' from requester \"%s\" "
                                   "already exists in requester \"%s\"",
                                   option.option_short_name,
                                   p_req->GetName().c_str(),
                                   this->long_opt_to_req_map[short_option->second]->GetName().c_str());
                return 1;
            }
        }
    }

    // finally add the requester
    for (const auto& option : p_req->GetOptions())
    {
        // Build keys from c_str() so they are not COW-aliased to option strings in the
        // requester (GCC 4.8 libstdc++). SubCommands are deleted in ~Flint before
        // ~CommandLineParser; aliased keys would reference freed buffers.
        const std::string long_opt_key(option.option_name.c_str());
        this->long_opt_to_req_map[long_opt_key] = p_req;
        if (option.option_short_name != ' ')
        { // if space than no short option
            this->short_opt_to_long_opt[option.option_short_name] = std::string(option.option_name.c_str());
        }
    }
    this->p_requesters_list.push_back(p_req);
    return 0;
}

string CommandLineParser::GetSynopsis(bool hidden_options) const
{
    string out;

    // name
    out = "NAME\n";
    out.append(CreateIndentFromInt(IDENT_LENGTH));
    out.append(this->name);
    out.append(2, '\n');

    // synopsis
    out.append("SYNOPSIS\n");
    for (const auto& requester : this->p_requesters_list)
    {
        out.append(requester->GetUsageSynopsis(hidden_options));
    }
    out.append(1, '\n');

    return out;
}

string CommandLineParser::GetUsage(bool hidden_options, const vector<string>& excluded_sections) const
{
    // synopsis
    string out = GetSynopsis(hidden_options);

    // description
    if (!hidden_options)
    {
        out.append("DESCRIPTION\n");
        for (const auto& requester : this->p_requesters_list)
        {
            out.append(requester->GetUsageDescription()).append(1, '\n');
        }
    }

    // options
    out.append("OPTIONS\n");
    for (const auto& requester : this->p_requesters_list)
    {
        out.append(requester->GetUsageOptions(hidden_options)).append(1, '\n');
    }

    // optional sections
    for (const auto& requester : this->p_requesters_list)
    {
        out.append(requester->GetUsageOptionalSections(excluded_sections));
    }
    return out;
}

ParseStatus CommandLineParser::ParseOptions(int argc,
                                            char** argv,
                                            bool ignore_unknown_options,
                                            const list_p_command_line_req& ignored_requesters)
{
    char** internal_argv;
    struct option* options_arr = NULL;
    string options_str = "";
    vec_bool returned_option_types_vec;
    ParseStatus rc = PARSE_ERROR;
    unsigned num_options = 0;
    int option_type;
    int option_index = 0;
    unsigned i = 0;

    // allocate internal_argv
    internal_argv = new char*[argc];
    if (!internal_argv)
    {
        this->SetLastError("Fail to allocate internal argv for parsing");
        return PARSE_ERROR;
    }
    for (int j = 0; j < argc; ++j)
    {
        internal_argv[j] = NULL;
    }
    for (int j = 0; j < argc; ++j)
    {
        internal_argv[j] = new char[strlen(argv[j]) + 1];
        if (!internal_argv[j])
        {
            this->SetLastError("Fail to allocate internal argv[%u] for parsing", j);
            rc = PARSE_ERROR;
            goto argv_err_exit;
        }
        strcpy(internal_argv[j], argv[j]);
    }

    // allocate long_options_arr
    num_options = this->long_opt_to_req_map.size();
    options_arr = new struct option[num_options + 1];
    if (!options_arr)
    {
        this->SetLastError("Fail to allocate long_options_arr");
        rc = PARSE_ERROR;
        goto parse_exit;
    }
    memset(options_arr, 0, sizeof(struct option) * (num_options + 1));

    /*
     * fill options array and options string with
     *  getopt_long_only() formats
     * also create vector of possible options type
     * that can be return by getopt_long_only()
     */
    i = 0;
    for (const auto& requester : this->p_requesters_list)
    {
        for (const auto& option : requester->GetOptions())
        {
            options_str += option.option_short_name;
            options_arr[i].name = (char*)(option.option_name.c_str());
            if (option.option_value != "")
            {
                options_arr[i].has_arg = 1;
                options_str += ":";
            }
            else
            {
                options_arr[i].has_arg = 0;
            }
            options_arr[i].flag = 0;
            if (option.option_short_name != ' ')
            {
                options_arr[i].val = option.option_short_name;
            }
            else
            {
                options_arr[i].val = 0;
            }

            if (returned_option_types_vec.empty() ||
                (returned_option_types_vec.size() < (unsigned int)options_arr[i].val + 1))
            {
                for (unsigned j = returned_option_types_vec.size(); j < (unsigned int)options_arr[i].val + 1; ++j)
                    returned_option_types_vec.push_back(false);
            }
            returned_option_types_vec[options_arr[i].val] = true;
            // printf("%c %d ", options_arr[i].val, options_arr[i].val);
            ++i;
        }
    }

    // finally parse all options
    if (ignore_unknown_options == true)
    {
        tools_opterr = 0;
        // a leading ':' makes getopt report a known option with no value as ':' and not as the '?' of an unknown one
        options_str.insert(0, ":");
    }
    else
    {
        tools_opterr = 1;
    }
    tools_optind = 0;
    tools_getopt_lone_letter_is_short = lone_letter_is_short ? 1 : 0;

    ParseStatus curr_result;
    while ((option_type =
              tools_getopt_long_only(argc, internal_argv, options_str.c_str(), options_arr, &option_index, i)) != -1)
    {
        // printf("option_type=\'%c\'\n", option_type);

        string long_opt_name;
        if (option_type == 0)
        {
            long_opt_name = options_arr[option_index].name;
            goto do_handle_option;
        }
        else if (option_type == ':')
        {
            this->SetLastError("The %s flag requires an argument.", internal_argv[tools_optind - 1]);
            goto parse_exit;
        }
        else if (option_type == '?')
        {
            if (ignore_unknown_options && tools_optind != 2)
            {
                continue;
            }
            this->SetLastError("Bad input parameter");
            rc = PARSE_ERROR_SHOW_USAGE;
            goto argv_err_exit;
        }
        else if (returned_option_types_vec[option_type] == true)
        {
            long_opt_name = this->short_opt_to_long_opt[option_type];
            goto do_handle_option;
        }
        else
        {
            this->SetLastError("getopt_long_only() returned character code 0%o", option_type);
            goto parse_exit;
        }

    do_handle_option:
        CommandLineRequester* p_req = this->long_opt_to_req_map[long_opt_name];
        bool ignore_this_req = false;
        for (const auto& ignored_requester : ignored_requesters)
        {
            if (p_req == ignored_requester)
            {
                ignore_this_req = true;
                break;
            }
        }
        if (ignore_this_req == false)
        {
            if (reject_empty_args && tools_optarg != NULL && tools_optarg[0] == '\0')
            {
                this->SetLastError("The --%s flag requires a non-empty argument.", long_opt_name.c_str());
                goto parse_exit;
            }
            try
            {
                curr_result = p_req->HandleOption(long_opt_name, (tools_optarg == NULL) ? "" : tools_optarg);
            }
            catch (std::exception& exc)
            {
                this->SetLastError(exc.what());
                goto parse_exit;
            }
            if (curr_result)
            {
                rc = curr_result;
                this->SetLastError("Failed to handle option %s", long_opt_name.c_str());
                goto parse_exit;
            }
        }
        continue;
    }

    if (tools_optind < argc)
    {
        while (tools_optind < argc)
        {
            this->last_unknown_options += internal_argv[tools_optind];
            this->last_unknown_options += " ";
            ++tools_optind;
        }
        /*if (this->last_unknown_options != "")   //remove last space
            this->last_unknown_options.erase(this->last_unknown_options.end() - 1,
                    this->last_unknown_options.end());*/
        if (!ignore_unknown_options)
        {
            string str = "Found some non-option ARGV-elements ";
            str += this->last_unknown_options;
            this->SetLastError(str.c_str());
            goto parse_exit;
        }
    }

    rc = PARSE_OK;
parse_exit:
    tools_getopt_lone_letter_is_short = 0;
    for (int i = 0; i < argc; ++i)
        delete[] internal_argv[i];
    delete[] internal_argv;
    delete[] options_arr;
    return rc;
argv_err_exit:
    tools_getopt_lone_letter_is_short = 0;
    for (int i = 0; i < argc; ++i)
        delete[] internal_argv[i];
    delete[] internal_argv;
    if (options_arr)
    {
        delete[] options_arr;
    }
    return rc;
}

/*Static functions*/

static string CreateIndentFromInt(int ident_size)
{
    string ident = "";
    int i;
    for (i = 0; i < ident_size; i++)
    {
        ident += " ";
    }
    return ident;
}

static void FindAndReplace(string& source, string::size_type pos, string const& find, string const& replace)
{
    for (string::size_type i = pos; (i = source.find(find, i)) != string::npos;)
    {
        source.replace(i, find.length(), replace);
        i += replace.length();
    }
}

static bool FindAndHandleNewLinePos(string& str,
                                    int& product_length,
                                    int& local_space_size,
                                    int& str_type_len,
                                    int& new_line_pos,
                                    string newline_and_ident,
                                    int deli_is_space)
{
    int plus_one_for_space = 1 * deli_is_space;
    if (!deli_is_space)
    {
        new_line_pos = str.substr(product_length + local_space_size, str_type_len).find("\n");
    }
    else
    {
        new_line_pos = str.substr(product_length + local_space_size + 1, str.npos).find_last_of(" ", str_type_len - 1);
    }
    if ((size_t)new_line_pos != str.npos)
    {
        new_line_pos += local_space_size + product_length + plus_one_for_space;
        str.replace(new_line_pos, 1, newline_and_ident);
        return true;
    }
    return false;
}
