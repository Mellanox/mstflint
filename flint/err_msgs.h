/*
 *
 * err_msgs.h - FLash INTerface
 *
 * Copyright (c) 2013 Mellanox Technologies Ltd.  All rights reserved.
 * Copyright (c) 2021 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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
 *  Version: $Id$
 *
 */

#ifndef __ERR_MSGS_H__
#define __ERR_MSGS_H__

/**********************
 * Flint Status Code
 *********************/

 typedef enum
 {
     FLINT_SUCCESS = 0,
     FLINT_FAILED = 1,
     FLINT_QUERY_ERROR = 2,
     FLINT_BURN_ABORTED = 7,
     FLINT_BURN_TO = 8,
     FLINT_BURN_ERROR = 9,
     // The exit codes of the L4 certificate commands.
     FLINT_L4_IDENTIFIER_UNAVAILABLE = 20,
     FLINT_L4_DEVICE_UNSUPPORTED = 21,
     FLINT_L4_FETCH_UNREACHABLE = 22,
     FLINT_L4_FETCH_NOT_FOUND = 23,
     FLINT_L4_FETCH_FAILED = 24,
     FLINT_L4_PRE_BURN_CHECK = 25,
     FLINT_L4_BURN_REJECTED = 26,
     FLINT_L4_BURN_WRITE = 27,
     FLINT_L4_VERIFY = 28,
     FLINT_L4_DUMP = 29
 } FlintStatus;
/***********************
 * Flint Error Messages
 **********************/

#define FLINT_CLEAR_SEM_CMD_ERROR "No command is allowed when -clear_semaphore flag is given.\n"
#define FLINT_COMMAND_FLAGS_ERROR "For %s command, Please specify %s.\n"
#define FLINT_COMMAND_INCORRECT_FLAGS_ERROR "For %s command, %s.\n"
#define FLINT_NO_OPTIONS_FOUND_ERROR "No options found. "
#define FLINT_INVALID_COMMAD_ERROR "Invalid command: %s\n"
#define FLINT_TOO_MANY_ARGS_ERROR "Too many arguments. Expected: %d , Received: %d\n"
#define FLINT_TOO_FEW_ARGS_ERROR "Too few arguments. Expected: %d , Received: %d\n"
#define FLINT_TOO_FEW_MINIMUM_ARGS_ERROR "Too few arguments. Expected at least: %d , Received: %d\n"
#define FLINT_NO_COMMAND_ERROR "No command found."
#define FLINT_OPEN_FWOPS_DEVICE_ERROR "Cannot open Device: %s. %s\n"
#define FLINT_OPEN_FWOPS_DEVICE_ERROR_1 "Cannot open Device: %s.\n"
#define FLINT_OPEN_FWOPS_IMAGE_ERROR "Cannot open Image: %s. %s\n"
#define FLINT_DEVICE_AND_IMAGE_ERROR "Please specify either Device or Image.\n"
#define FLINT_NO_DEVICE_ERROR "Please specify Device.\n"
#define FLINT_NO_IMAGE_ERROR "Please specify Image file.\n"
#define FLINT_MISSED_ARG_ERROR "Missed %s parameter after \"%s\" command.\n"
#define FLINT_CMD_ARGS_ERROR "Command \"%s\" requires %d arguments, but %d arguments were given\n"
#define FLINT_CMD_ARGS_ERROR2 "Command \"%s\" requires at most %d arguments, but %d arguments were given\n"
#define FLINT_CMD_ARGS_ERROR3 "Command \"%s\" requires at least %d arguments, but %d arguments were given\n"
#define FLINT_CMD_ARGS_ERROR4 "Command \"%s\" requires %d or %d arguments, but %d arguments were given\n"
#define FLINT_CMD_ARGS_ERROR5 "Command \"%s\" does not require arguments\n"
#define FLINT_INVALID_OPTION_ERROR "Unknown option \"%s\" for the \"%s\" command. you can use %s.\n"
#define FLINT_INVALID_FLAG_ERROR "Invalid switch \"%s\" is specified.\n"
#define FLINT_INVALID_FLAG_ERROR_5TH_GEN "Invalid switch \"%s\" is specified for 5th gen device.\n"
#define FLINT_INVALID_FLAG_WITH_FLAG_ERROR "Cannot specify \"%s\" flag with \"%s\" flag.\n"
#define FLINT_INVALID_FLAG_WITHOUT_FLAG_ERROR "\"%s\" flag must be specified with \"%s\" flag.\n"
#define FLINT_INVALID_FLAG_WITH_CMD_ERROR "Cannot specify flag: %s with Command: %s\n"
#define FLINT_CMD_VERIFY_ERROR "FW image verification failed: %s. AN HCA DEVICE CAN NOT BOOT FROM THIS IMAGE.\n"
#define FLINT_CMD_VERIFY_ERROR_1                                                                                      \
    "FW image verification failed: No valid FS4 image found.Check the flash parameters, if specified..AN HCA DEVICE " \
    "CAN NOT BOOT FROM THIS IMAGE"
#define FLINT_CMD_VERIFY_ERROR_2 "FW image verification failed. AN HCA DEVICE CAN NOT BOOT FROM THIS IMAGE.\n"
#define FLINT_FAILED_QUERY_ERROR "Failed to query %s: %s. %s\n"
#define FLINT_COMMAND_DEVICE_IMAGE_ERROR "Command \"%s\" requires both image and device to be specified.\n"
#define FLINT_COMMAND_DEVICE_ERROR "Command \"%s\" requires device, but an image file was given.\n"
#define FLINT_COMMAND_IMAGE_ERROR "Command \"%s\" requires an image file, but device was given.\n"
#define FLINT_COMMAND_DEVICE_ERROR2 "Command \"%s\" requires device, but both an image file and a device are given.\n"
#define FLINT_COMMAND_IMAGE_ERROR2 "Command \"%s\" requires an image, but both an image file and a device are given.\n"
#define FLINT_HW_SET_ARGS_ERROR "bad argument of hw set command : %s, it should be in the format PARAM_NAME=VALUE\n"
#define FLINT_HW_COMMAND_ERROR "HW %s failed. %s\n"
#define FLINT_SWRESET_ERROR "Software reset failed. %s\n"
#define FLINT_ERASE_SEC_ERROR "Erase sector failed. %s\n"
#define FLINT_INVALID_ADDR_ERROR "Invalid address \"%s\"\n"
#define FLINT_FLASH_READ_ERROR "Flash read failed. %s\n"
#define FLINT_FLASH_WRITE_ERROR "Flash write failed. %s\n"
#define FLINT_INVALID_DATA_ERROR "Invalid data \"%s\"\n"
#define FLINT_INVALID_SIZE_ERROR "Invalid size \"%s\", Length should be 4-bytes aligned.\n"
#define FLINT_INVALID_ARG_ERROR "Invalid argument \"%s\"\n"
#define FLINT_OPEN_FILE_ERROR "Cannot open %s: %s\n"
#define FLINT_WRITE_FILE_ERROR "Failed to write to %s: %s\n"
#define FLINT_IO_OPEN_ERROR "Failed to open %s: %s\n"
#define FLINT_IMAGE_READ_ERROR "Failed to read image. %s\n"
#define FLINT_READ_ERROR "Failed to read from %s. %s\n"
#define FLINT_READ_FILE_ERROR "Failed to read from %s.\n"
#define FLINT_WIN_ONLY_SUPP_ERROR "Command  \"%s\" is supported only in windows.\n"
#define FLINT_GEN_COMMAND_ERROR "Failed to execute command %s. %s\n"
#define FLINT_FS3_BB_ERROR \
    "bb command is not supported anymore in FS3/FS4 images, please use b for burning FS3/FS4 images.\n"
#define FLINT_FSX_BURN_ERROR "Burning %s image failed: %s\n"
#define FLINT_FSPLDM_BURN_ERROR "Burning %s pldm component failed: %s\n"
#define FLINT_FS2_BURN_ERROR "Burning FS2 image failed: %s\n"
#define FLINT_FS2_STRIPED_ERROR "The -striped_image cannot be used with the burn command\n"
#define FLINT_IMG_DEV_COMPAT_ERROR \
    "The given device requires an %s image type, but the given image file does not contain an %s FW image\n"
#define FLINT_UNKNOWN_FW_TYPE_ERROR "Unknown Firmware Type.\n"
#define FLINT_READ_ROM_ERROR "Read ROM failed. %s\n"
#define FLINT_SG_GUID_ERROR "Cannot set GUIDs: %s\n"
#define FLINT_SG_UID_ERROR "Failed to set UID: %s\n"
#define FLINT_MFG_ERROR "Failed to set manufacture guids: %s\n"
#define FLINT_VSD_ERROR "Failed to set the VSD: %s\n"
#define FLINT_VPD_ERROR "Failed to set VPD: %s\n"
#define FLINT_CERT_CHAIN_ERROR "Failed to set attestation certificate chain: %s\n"

#define FLINT_L4_CERT_ERROR "%s\n"
#define FLINT_L4_CERT_LEVEL_ERROR "The cert command needs --level L4.\n"
#define FLINT_L4_CERT_OPERATION_ERROR                                      \
    "The cert command takes identify, fetch, burn, dump or provision, or " \
    "nothing for the full flow.\n"
#define FLINT_L4_CERT_NO_DEVICE_ERROR "The operation %s needs a device (-d).\n"
#define FLINT_L4_CERT_FLAG_ERROR "The flag %s cannot be used with the operation %s.\n"
#define FLINT_L4_CERT_FLAGS_ERROR "The flags %s and %s cannot be used together.\n"
#define FLINT_L4_CERT_MISSING_FLAG_ERROR "%s needs the flag %s.\n"
#define FLINT_L4_CERT_SN_ERROR "--identifier SN needs its string.\n"
#define FLINT_L4_CERT_CLIENT_OPERATION_ERROR                                  \
    "The credential flags (--client_id, --client_secret, --cn_access_token) " \
    "cannot be used with the operation %s.\n"
#define FLINT_L4_CERT_FETCH_NO_DEVICE_ERROR                                   \
    "The operation fetch needs a device (-d), or the identifier file "        \
    "(--identifier_file) that cert identify wrote: the product family comes " \
    "from one of them.\n"
#define FLINT_L4_CERT_NO_FAMILY_ERROR                                  \
    "The product family is not known. Give a device (-d), or use the " \
    "identifier file that cert identify wrote.\n"
#define FLINT_L4_CERT_IDENTIFY_TYPE_ERROR \
    "The operation identify supports only the identifier types ULT and MDIR_DEVID.\n"
#define FLINT_SET_KEY_ERROR "Failed to set the HW access key: %s\n"
#define FLINT_RESET_CFG_ERROR "Failed to reset Configuration: %s\n"
#define FLINT_FIX_IMG_ERROR "Failed to fix device image: %s\n"
#define FLINT_DROM_ERROR "Remove ROM failed: %s\n"
#define FLINT_BROM_ERROR "Burn ROM failed: %s\n"
#define FLINT_DUMP_ERROR "Failed dumping %s : %s\n"
#define FLINT_ROM_QUERY_ERROR "Image file rom (%s) query failed. %s\n"
#define FLINT_WB_FILE_ERROR "failed to open file: %s. %s\n"
#define FLINT_WB_ERROR "write Block Failed. %s\n"
#define FLINT_NO_ZLIB_ERROR "Executable was compiled with \"dump files\" option disabled.\n"
#define FLINT_INVALID_PASSWORD "Invalid Password.\n"
#define FLINT_NO_GUID_MAC_FLAGS_ERROR "Can not set GUIDs/MACs: please run with -uid/-guid/-mac flag.\n"
#define FLINT_NOT_SUPP_UID_FLAG_ERROR \
    "Can not set GUIDs/MACs: %s flag is not supported for this device.\nPlease run with -uid/-guid/-mac flag.\n"
#define FLINT_NO_UID_FLAG_ERROR "Can not set GUIDs/MACs: uid is not specified, please run with -uid flag.\n"
#define FLINT_CHECKSUM_ERROR "Failed to calculate checksum on %s: %s\n"
#define FLINT_CHECKSUM_PARSE_ERROR "Failed to parse given checksum.\n"
#define FLINT_CHECKSUM_LEN_ERROR "MD5 checksum should be exactly 16 bytes long.\n"
#define FLINT_CHECKSUM_HEX_ERROR "MD5 checksum should contain only hexadecimal digits.\n"
#define FLINT_CACHE_IMAGE_ERROR \
    "Failed to issue image cache request to driver. %s. make sure Mellanox driver is loaded and working properly.\n"
#define FLINT_SET_PUBLIC_KEYS_ERROR "Failed to set the public keys: %s\n"
#define FLINT_SET_FORBIDDEN_VERSIONS_ERROR "Failed to set the forbidden versions: %s\n"
#define FLINT_SIGN_ERROR "Failed to sign the image: %s\n"
#define FLINT_HMAC_ERROR "Failed to add HMAC: %s\n"
#define FLINT_FAILED_IMAGE_REACTIVATION_ERROR "Failed to execute image reactivation on device %s. Error: %s.\n"
#define FLINT_NO_MFA2 "MFA2 funcionality is not supported"
#define FLINT_NO_HSM "HSM funcionality is not supported"
#define FLINT_ILLEGAL_CPU_VALUE \
    "Illegal value for CPU utilization. Values must be between 1 (low CPU) and 5 (high CPU).\n"
#define FLINT_FILE_SIZE_ERROR "Can not get file size for \"%s\".\n"
#define FAILED_TO_VERIFY_PARAMS "Failed to verify params(internal error)."
#define INVALID_GUID_SYNTAX "Invalid GUID syntax (%s) %s\n"
#define FAILED_GET_CONSOLE_MODE "Failed to get console mode.\n"
#define USER_ABORT "Aborted by user\n"
#define SECTION_NOT_FOUNT "%s section not found in the given image."
#define UNCOMPRESSS_ERROR "Failed uncompressing FW configuration section. uncompress returns %d"
#define OPEN_WRITE_FILE_ERROR "Can not open file %s for write: %s."
#define IMAGE_SIGN_TYPE_ERROR "Image signing is applicable only for selected FW images. Please check your image type.\n"
#define SIGN_PRIVATE_KEY_NOT_FOUND "Can't find private key file %s \n"
#define SIGN_PUBLIC_KEY_NOT_FOUND "Can't find public key file %s \n"
#define LINKX_QUERY_DEVICE_NOT_SUPPORTED "Linkx query for device %s is not supported.\n"
#define LINKX_BURN_DEVICE_NOT_SUPPORTED "Linkx burn for device %s is not supported.\n"
/**************************
 * Flint Warning Messages
 *************************/
#define FLINT_NOT_MLNX_FW_WARNING "-W- Not a Mellanox FW image (vendor_id = 0x%04x). VSD and PSID are not displayed.\n"
#define FLINT_BLANK_GUIDS_WARNING "-W- GUIDs/MACs values and their CRC are not set.\n"
#define FLINT_MULTI_BIT_WARNING "Multicast bit (bit 40) is set."
#define FLINT_MORE_48_BITS_WARNING "More than 48 bits are used."
#define FLINT_BAD_MAC_ADRESS_WARNING "\n-W- Bad mac address ( %4.4x%8.8x ): %s\n"
#define FLINT_MAC_ENTRIES_WARNING                                                                                 \
    "-W- Cannot get MAC address: Expecting %d entries in guid section, got %d. Probably an old FW image. Please " \
    "update.\n"
#define FLINT_SET_GUIDS_WARRNING "-W- GUIDs are already set, re-burning image with the new GUIDs ...\n"
#define FLINT_OCR_WARRNING \
    "\n-W- Firmware flash cache access is enabled. Running in this mode may cause the firmware to hang.\n"
#define FLINT_OPEN_LOG_FILE_WARNING "-W- Failed to open log file \"%s\": %s. No logs will be saved\n"

/**********************
 * L4 certificate commands (class L4CertOps)
 *********************/

#define L4_CERT_ERR_HEADER "Invalid L4 certificate: the header is not 30 82 1E 1E."
#define L4_CERT_ERR_SIZE "Invalid L4 certificate: size 0x%x, expected 0x%x."
#define L4_CERT_ERR_ECID_UNSUPPORTED "Failed to read the device ECID: reading it is not supported yet."
#define L4_CERT_ERR_ECID_COMPARE_UNSUPPORTED \
    "The device ECID cannot be compared with the L4 certificate: the comparison is not available in this build."
#define L4_CERT_ERR_ID_TYPE "Invalid identifier type \"%s\". Use ULT, MDIR_DEVID or SN."
#define L4_CERT_ERR_SN_MISSING "The SN must be given."
#define L4_CERT_ERR_READ_ULT "Failed to read the ULT: %s."
#define L4_CERT_ERR_READ_MDIR "Failed to read the MDIR_DEVID: %s."
#define L4_CERT_ERR_NO_IDENTIFIER "Cannot identify the device. %s %s"
#define L4_CERT_ERR_DEVICE_TYPE "Failed to read the device type."
#define L4_CERT_ERR_DEVICE_UNSUPPORTED "The device is not supported."
#define L4_CERT_ERR_READ_COPY "Failed to read L4 certificate copy %d: %s."
#define L4_CERT_ERR_NO_CERT "L4 certificate copy %d: no certificate."
#define L4_CERT_ERR_BURN "Failed to burn the L4 certificate: %s."
#define L4_CERT_ERR_DUMP_DIFFER "The two L4 certificate copies differ."
#define L4_CERT_ERR_ID_FILE "The identifier file is not valid: %s."
#define L4_CERT_ERR_CERT_FILE "The certificate file is not valid: %s."
#define L4_CERT_ERR_REJECTED                                                      \
    "The device rejected the L4 certificate: the header, the CRC or the size is " \
    "wrong (MCC code 0x%X)."
#define L4_CERT_ERR_BURN_APPLY                                              \
    "Failed to write the L4 certificate to the flash: %s (MCC code 0x%X). " \
    "A copy may be invalid."
#define L4_CERT_ERR_BURN_CODE "Failed to burn the L4 certificate: %s (MCC code 0x%X)."
#define L4_CERT_ERR_BASE_URL_NOT_SET \
    "The address of the certificate service is not set. Set the environment variable CN_BASE_URL."
#define L4_CERT_ERR_TOKEN_URL_NOT_SET \
    "The address of the certificate service token is not set. Set the environment variable CN_TOKEN_URL."
#define L4_CERT_ERR_URLS_NOT_SET                                                                              \
    "The addresses of the certificate service and of its token are not set. Set the environment variables " \
    "CN_BASE_URL and CN_TOKEN_URL."
#define L4_CERT_ERR_COPY_DIFFERS "L4 certificate copy %d differs from the certificate that was burned."

#endif
