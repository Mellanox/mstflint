
/*
 * Copyright (c) 2006-2021 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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
 *
 */

#include "cmd_line_params.h"

CmdLineParams::CmdLineParams()
{
    force_update = 0;
    update_fw = 0;
    use_mfa_file = 0;
    use_mfa_dir = 0;
    yes_no_ = -1;
    compare_ffv = 0;
    write_xml = 0;
    use_output_file = 0;
    create_log = 0;
    use_log_file = 0;
    use_exe_rel_paths = 0;
    use_lookup_file = 0;
    list_file_contents = false;
    display_archive_names = false;
    extract_image = false;
    show_progress = true;
    log_on_update = false;
    calc_crc = false;
    query_device = false;
    query_device_xml = false;
    clear_semaphore = false;
    extract_all = false;
    no_fw_ctrl = false;
    force_cleanup = false;
    target_file = "";
    server_url = "https://www.mellanox.com";
    proxy = "";
    update_online = false;
    download = false;
    download_default = false;
    get_download_opt = "";
    download_os = ""; // will be changed to enum
    download_type = "";
    download_dev = "";
    download_key = "last_release";
    psid = "";
    burnFailsafe = true;
    onlineQueryPsids = "";
    queryFormat = "text";
    download_dir = ".";
    extract_dir = ".";
    lvim = false;
    dl = false;
    no_extract_list = false;
    numberOfRetrials = 5;
    component_type = "";
    skip_if_same = false;
    enable_flash_write_protect_via_redfish = false;
    disable_flash_write_protect_via_redfish = false;
    status_flash_write_protect_via_redfish = false;
    toggle_flash_writeprotect_via_redfish = false;
    verbose = false;
    cable_query = false;
    cable_dry_run = false;
    cable_update = false;
    cable_package = "";
    cable_activation_wait = -1; // resolved to the default once the mode is known
    cable_verify_wait = -1;     // same
    cable_query_timeout = -1;
    cable_download_timeout = -1;
    cable_activation_timeout = -1;
    cable_report_dir = "";
    cable_report_file_only = false;
    cable_report_screen_only = false;
    cable_include_service_ports = false;

#ifdef __WIN__
    char execName[1024];
    char certificatPath[1024];
    GetModuleFileName(GetModuleHandle(mlxfw_MTCR_DLL_NAME), certificatPath, 1024);
    mlxfw_get_exec_name_from_path(certificatPath, execName);
    mlxfw_replace(certificatPath, execName, (char*)"ca-bundle.crt");

    certificate = string(certificatPath);

#else
#ifdef MSTFLINT
    // An empty certificate makes libcurl use its default CA bundle, which
    // is the system trust store maintained by the distribution (e.g. the
    // ca-certificates package). It can be overridden with --ssl-certificate.
    certificate = "";
#else
    certificate = (string)ROOT_PATH + "etc/mft/ca-bundle.crt";
#endif
#endif
}

CmdLineParams::~CmdLineParams() {}
