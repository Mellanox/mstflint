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

#include "resource_dump_sdk.h"
#include "resource_dump_error_handling.h"
#include "resource_dump_types.h"
#include "dump_command.h"
#include "query_command.h"
#include "resource_dump_api.h"

#include <common/compatibility.h>

#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <cstring>

using namespace std;

constexpr uint16_t ERROR_MESSAGE_LEN{512};
char _g_resource_dump_last_error_message__[ERROR_MESSAGE_LEN] = {'\0'};

enum result_t
  get_resources_menu(device_attributes_t device_attrs, resource_menu_data_t* available_resources, endianess_t endianess)
{
    try
    {
        mft::resource_dump::QueryCommand query_command{device_attrs};

        query_command.execute();

        auto record_data_count = query_command.menu_records.size();

        if (record_data_count > available_resources->num_of_resources)
        {
            throw mft::resource_dump::ResourceDumpException(
              mft::resource_dump::ResourceDumpException::Reason::BUFFER_TOO_SMALL);
        }

        available_resources->num_of_resources = record_data_count;

        auto record_data = mft::resource_dump::get_menu_data(query_command, endianess);
        memcpy(available_resources->resources, record_data.c_str(), record_data.size());
    }
    catch (const mft::resource_dump::ResourceDumpException& rde)
    {
        strncpy(_g_resource_dump_last_error_message__, rde.what(), ERROR_MESSAGE_LEN - 1);
        return static_cast<result_t>(rde.reason);
    }
    catch (const std::exception& e)
    {
        strncpy(_g_resource_dump_last_error_message__,
                (string("Unknown General Error: ") + e.what()).c_str(),
                ERROR_MESSAGE_LEN - 1);
        return RD_ERROR;
    }
    catch (...)
    {
        strncpy(_g_resource_dump_last_error_message__, "- FATAL - Unexpected error occured.", ERROR_MESSAGE_LEN - 1);
        return RD_FATAL;
    }
    return RD_OK;
}

enum result_t dump_resource_to_file(device_attributes_t device_attrs,
                                    dump_request_t segment_params,
                                    uint32_t depth,
                                    const char* filename,
                                    endianess_t endianess)
{
    return dump_resource_to_file_target(device_attrs, segment_params, depth, filename, endianess, ICMD_TARGET_DEFAULT);
}

enum result_t dump_resource_to_file_target(device_attributes_t device_attrs,
                                           dump_request_t segment_params,
                                           uint32_t depth,
                                           const char* filename,
                                           endianess_t endianess,
                                           icmd_target_t target)
{
    try
    {
        mft::resource_dump::DumpCommand dump_command{device_attrs,     segment_params, depth,
                                                     string(filename), false,          target};
        dump_command.execute();
        if (__BYTE_ORDER != __BIG_ENDIAN && endianess == endianess_t::RD_BIG_ENDIAN)
        {
            dump_command.reverse_fstream_endianess();
        }
    }
    catch (const mft::resource_dump::ResourceDumpException& rde)
    {
        strncpy(_g_resource_dump_last_error_message__, rde.what(), ERROR_MESSAGE_LEN - 1);
        return static_cast<result_t>(rde.reason);
    }
    catch (const std::exception& e)
    {
        strncpy(_g_resource_dump_last_error_message__,
                (string("Unknown General Error: ") + e.what()).c_str(),
                ERROR_MESSAGE_LEN - 1);
        return RD_ERROR;
    }
    catch (...)
    {
        strncpy(_g_resource_dump_last_error_message__, "- FATAL - Unexpected error occured.", ERROR_MESSAGE_LEN - 1);
        return RD_FATAL;
    }
    return RD_OK;
}

const char* get_resource_dump_error()
{
    return _g_resource_dump_last_error_message__;
}

enum result_t dump_resource_to_buffer(device_attributes_t device_attrs,
                                      dump_request_t segment_params,
                                      uint32_t depth,
                                      unsigned char* buffer,
                                      size_t buffer_size,
                                      endianess_t endianess)
{
    try
    {
        mft::resource_dump::DumpCommand dump_command{device_attrs, segment_params, depth};
        dump_command.execute();

        const size_t parsed_size = dump_command.get_dumped_size();

        if (parsed_size > buffer_size)
        {
            throw mft::resource_dump::ResourceDumpException(
              mft::resource_dump::ResourceDumpException::Reason::BUFFER_TOO_SMALL);
        }

        auto data = mft::resource_dump::get_dump_data(dump_command, false, endianess);
        memcpy(reinterpret_cast<char*>(buffer), data.c_str(), data.size());
    }
    catch (const mft::resource_dump::ResourceDumpException& rde)
    {
        strncpy(_g_resource_dump_last_error_message__, rde.what(), ERROR_MESSAGE_LEN - 1);
        return static_cast<result_t>(rde.reason);
    }
    catch (const std::exception& e)
    {
        strncpy(_g_resource_dump_last_error_message__,
                (string("Unknown General Error: ") + e.what()).c_str(),
                ERROR_MESSAGE_LEN - 1);
        return RD_ERROR;
    }
    catch (...)
    {
        strncpy(_g_resource_dump_last_error_message__, "- FATAL - Unexpected error occured.", ERROR_MESSAGE_LEN - 1);
        return RD_FATAL;
    }
    return RD_OK;
}

enum result_t create_resource_dump(device_attributes_t device_attrs,
                                   dump_request_t segment_params,
                                   resource_dump_data_t* dump_data,
                                   uint32_t depth)
{
    return create_resource_dump_target(device_attrs, segment_params, dump_data, depth, ICMD_TARGET_DEFAULT);
}

enum result_t create_resource_dump_target(device_attributes_t device_attrs,
                                          dump_request_t segment_params,
                                          resource_dump_data_t* dump_data,
                                          uint32_t depth,
                                          icmd_target_t target)
{
    try
    {
        std::unique_ptr<mft::resource_dump::DumpCommand> dump_command{
          new mft::resource_dump::DumpCommand{device_attrs, segment_params, depth, false, target}};
        dump_command->execute();

        const size_t parsed_size = dump_command->get_dumped_size();

        std::unique_ptr<unsigned char[]> parsed_data{new unsigned char[parsed_size]};

        auto data = mft::resource_dump::get_dump_data(*dump_command, false, dump_data->endianess);
        memcpy(parsed_data.get(), data.c_str(), data.size());

        // Ownership passes to the caller only once nothing can throw anymore, see destroy_resource_dump.
        dump_data->dump_obj = static_cast<void*>(dump_command.release());
        dump_data->data = parsed_data.release();
        dump_data->size = parsed_size;
        return RD_OK;
    }
    catch (const mft::resource_dump::ResourceDumpException& rde)
    {
        strncpy(_g_resource_dump_last_error_message__, rde.what(), ERROR_MESSAGE_LEN - 1);
        return static_cast<result_t>(rde.reason);
    }
    catch (const std::exception& e)
    {
        strncpy(_g_resource_dump_last_error_message__,
                (string("Unknown General Error: ") + e.what()).c_str(),
                ERROR_MESSAGE_LEN - 1);
        return RD_ERROR;
    }
    catch (...)
    {
        strncpy(_g_resource_dump_last_error_message__, "- FATAL - Unexpected error occured.", ERROR_MESSAGE_LEN - 1);
        return RD_FATAL;
    }
    return RD_OK;
}

void destroy_resource_dump(resource_dump_data_t dump_data)
{
    if (dump_data.data)
    {
        delete[] dump_data.data;
    }
    if (dump_data.dump_obj)
    {
        auto dump_command = static_cast<mft::resource_dump::DumpCommand*>(dump_data.dump_obj);
        delete dump_command;
    }
}

enum result_t strip_control_segments(resource_dump_data_t* dump_data)
{
    try
    {
        auto dump_command = static_cast<mft::resource_dump::DumpCommand*>(dump_data->dump_obj);

        auto data = mft::resource_dump::get_dump_data(*dump_command, true, dump_data->endianess);
        memcpy(dump_data->data, data.c_str(), data.size());

        dump_data->size = data.size();
    }
    catch (const mft::resource_dump::ResourceDumpException& rde)
    {
        strncpy(_g_resource_dump_last_error_message__, rde.what(), ERROR_MESSAGE_LEN - 1);
        return static_cast<result_t>(rde.reason);
    }
    catch (const std::exception& e)
    {
        strncpy(_g_resource_dump_last_error_message__,
                (string("Unknown General Error: ") + e.what()).c_str(),
                ERROR_MESSAGE_LEN - 1);
        return RD_ERROR;
    }
    catch (...)
    {
        strncpy(_g_resource_dump_last_error_message__, "- FATAL - Unexpected error occured.", ERROR_MESSAGE_LEN - 1);
        return RD_FATAL;
    }
    return RD_OK;
}
