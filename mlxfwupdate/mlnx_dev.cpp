
/*
 * Copyright (C) Jan 2006 Mellanox Technologies Ltd. All rights reserved.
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
 */

#define MTCR_EXPORT
#include "mlnx_dev.h"
#include <sstream>
#include <iomanip>

#include <dirent.h>
#include <stdlib.h>
#include <iostream>
#include <stdio.h>
#include <string.h>
#include "image_access.h"
#include "mvpd/mvpd.h"
#include "pldm_utils/pldm_utils.h"
#include "mft_utils/mft_utils.h"

#if !defined(__WIN__) && !defined(__FreeBSD__)
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <linux/sockios.h>
#include <linux/if.h>
#define ETHTOOL_GDRVINFO 0x00000003 /* Get driver info. */
#define ETHTOOL_FWVERS_LEN 32
#define ETHTOOL_BUSINFO_LEN 32

#ifdef ENABLE_REDFISH // Redfish is not part of mstflint
#include "redfish/RedfishNameHandler.h"
#endif

struct ethtool_drvinfo
{
    __u32 cmd;
    char driver[32];                     /* driver short name, "tulip", "eepro100" */
    char version[32];                    /* driver version string */
    char fw_version[ETHTOOL_FWVERS_LEN]; /* firmware version string */
    char bus_info[ETHTOOL_BUSINFO_LEN];  /* Bus info for this IF. */
    /* For PCI devices, use pci_name(pci_dev). */
    char reserved1[32];
    char reserved2[12];
    __u32 n_priv_flags; /* number of flags valid in ETHTOOL_GPFLAGS */
    __u32 n_stats;      /* number of u64's from ETHTOOL_GSTATS */
    __u32 testinfo_len;
    __u32 eedump_len;  /* Size of data from ETHTOOL_GEEPROM (bytes) */
    __u32 regdump_len; /* Size of data from ETHTOOL_GREGS (bytes) */
};
#endif

using namespace std;

void MlnxDev::initUniqueId()
{
#ifndef MST_CPU_armv7l_umbriel // {
#ifdef ENABLE_REDFISH // Redfish is not part of mstflint
    if (RedfishNameHandler::CheckIfRedfishDevice(getDevName().c_str()))
    {
        return;
    }
#endif
#endif // } MST_CPU_armv7l_umbriel

    mfile* mf = mopen(getDevName().c_str());
    if (!mf)
    {
        return;
    }
    vpd_result_t* vpdP = NULL;
    if (mvpd_read(mf, &vpdP, VPD_RO) == 0 && vpdP != NULL)
    {
        int i = 0;
        string pn;
        string sn;
        while (i < vpdP->ro_fields_size)
        {
            string id = string(vpdP->ro_fields[i].id);
            if (id == "PN")
            {
                pn = string(vpdP->ro_fields[i].data);
            }
            else if (id == "SN")
            {
                sn = string(vpdP->ro_fields[i].data);
            }
            i++;
        }
        _uniqueId = pn + "_" + sn;
        mvpd_result_free(vpdP);
    }
    mclose(mf);
}

void MlnxDev::_MlnxDevInit(int compare_ffv)
{
    _compareFFV = compare_ffv;
    _querySuccess = 0;
    _burnSuccess = -1;
    _ExpRomExists = 0;
    _needsUpdate = false;
    _devFwOps = NULL;
    _imgFwOps = NULL;
    _description = "";
    guidPortOne = "N/A";
    guidPortTwo = "N/A";
    macPortOne = "N/A";
    macPortTwo = "N/A";
    systemGuid = "";
    nodeGuid = "";
    _deviceTypeStr = "N/A";
    _deviceType = DeviceUnknown;
    memset(&_devFwParams, 0, sizeof(_devFwParams));
    memset(&_imgFwParams, 0, sizeof(_imgFwParams));
    portOneType = PORT_NA;
    portTwoType = PORT_NA;
    _partNumber = "";
    isOnlyBase = false;
    _commander = NULL;
    _noFwCtrl = false;
    _forceCleanup = false;
    _mccSupport = true;
    _preBurnInit = false;
    _uniqueId = "NA";
    _unknowProgress = 0;
    _isRedfishDevice = false;
    _bfbSupported = false;
    _pldmComponentType = "";
    initUniqueId();
    setDeviceType();
}

MlnxDev::MlnxDev(dev_info* devinfo, int compare_ffv)
{
    _init_type = INIT_DEVINFO;
    _devinfo = devinfo;
    _MlnxDevInit(compare_ffv);
    memset(_errBuff, 0, sizeof(_errBuff));
    _imageEncrypted = false;
    _deviceEncrypted = false;
}

MlnxDev::MlnxDev(const char* devname, int compare_ffv)
{
    _devinfo = NULL;
    _init_type = INIT_DEVNAME;
    _devname = devname;
    _MlnxDevInit(compare_ffv);
    _imageEncrypted = false;
    _deviceEncrypted = false;
}

void MlnxDev::setGuidMac(fw_info_t& fw_query)
{
    char buff[512] = {0};
    if (_deviceType == DeviceUnknown)
    {
        return;
    }
    if (fw_query.fs3_info.fs3_uids_info.guid_format == MULTI_ASIC_GUIDS)
    {
        snprintf(buff, sizeof(buff) - 1, "%016" U64H_FMT_GEN,
                 fw_query.fs3_info.fs3_uids_info.multi_asic_guids.sys_guid);
        systemGuid = string(buff);
        snprintf(buff, sizeof(buff) - 1, "%016" U64H_FMT_GEN,
                 fw_query.fs3_info.fs3_uids_info.multi_asic_guids.node_guid);
        nodeGuid = string(buff);
        snprintf(buff, sizeof(buff) - 1, "%016" U64H_FMT_GEN,
                 fw_query.fs3_info.fs3_uids_info.image_layout_uids.base_guid.uid);
        guidPortOne = (string)buff;
        snprintf(buff, sizeof(buff) - 1, "%012" U64H_FMT_GEN,
                 fw_query.fs3_info.fs3_uids_info.image_layout_uids.base_mac.uid);
        macPortOne = (string)buff;
        // For MULTI_ASIC_GUIDS, guidPortTwo is not applicable
    }
    else
    {
        if (fw_query.fs3_info.fs3_uids_info.guid_format == IMAGE_LAYOUT_UIDS)
        {
            snprintf(buff, sizeof(buff) - 1, "%016" U64H_FMT_GEN,
                     fw_query.fs3_info.fs3_uids_info.image_layout_uids.base_guid.uid);
        }
        else
        {
            snprintf(buff, sizeof(buff) - 1, "%016" U64H_FMT_GEN,
                     fw_query.fs3_info.fs3_uids_info.cib_uids.guids[0].uid);
        }

        if (fw_query.fs3_info.fs3_uids_info.cib_uids.guids[0].uid ||
            fw_query.fs3_info.fs3_uids_info.image_layout_uids.base_guid.uid)
        {
            guidPortOne = (string)buff;
        }

        if (fw_query.fs3_info.fs3_uids_info.guid_format == IMAGE_LAYOUT_UIDS)
        {
            snprintf(buff, sizeof(buff) - 1, "%012" U64H_FMT_GEN,
                     fw_query.fs3_info.fs3_uids_info.image_layout_uids.base_mac.uid);
            if (fw_query.fs3_info.fs3_uids_info.image_layout_uids.base_mac.uid)
            {
                macPortOne = (string)buff;
            }
        }
        else
        {
            snprintf(buff, sizeof(buff) - 1, "%016" U64H_FMT_GEN,
                     fw_query.fs3_info.fs3_uids_info.cib_uids.guids[1].uid);
        }

        if (fw_query.fs3_info.fs3_uids_info.image_layout_uids.base_mac.uid ||
            fw_query.fs3_info.fs3_uids_info.cib_uids.guids[1].uid)
        {
            guidPortTwo = (string)buff;
        }
    }
    //    printf("Guild 1 : %s\n", guidPortOne.c_str());
    //    printf("Guild 2 : %s\n", guidPortTwo.c_str());
    //    printf("MAC   1 : %s\n", macPortOne.c_str());
    //    printf("MAC   2 : %s\n", macPortTwo.c_str());
}

bool MlnxDev::clearSemaphore()
{
    bool clearSemaphore = true;
    bool overRideCacheReplacement = false;
    int numberOfBanks = -1;
    FBase* io = new Flash;
    if (io == NULL)
    {
        _errMsg = "could not allocate io flash";
        _log += _errMsg;
        return false;
    }
    if (!((Flash*)io)
           ->open(getDevDisplayName().c_str(), clearSemaphore, false, numberOfBanks, NULL, overRideCacheReplacement))
    {
        // if we have Hw_Access command we dont fail straght away

        _errMsg = (io)->err();
        _log += _errMsg;
        delete io;
        return false;
    }
    (io)->close();
    delete io;
    return true;
}

MlnxDev::~MlnxDev()
{
    if (_devFwOps)
    {
        _devFwOps->FwCleanUp();
        delete _devFwOps;
        _devFwOps = NULL;
    }
    if (_imgFwOps)
    {
        _imgFwOps->FwCleanUp();
        delete _imgFwOps;
        _imgFwOps = NULL;
    }

    if (_devFwParams.mstHndl)
    {
        delete[] _devFwParams.mstHndl;
        _devFwParams.mstHndl = NULL;
    }
}

bool MlnxDev::doesDevNeedUpdate()
{
    return _needsUpdate;
}

MlnxDev::port_type_t MlnxDev::findPortType(int port)
{
    ParamView pv;
    pv.mlxconfigName = "LINK_TYPE_P1";
    if (port == 2)
    {
        pv.mlxconfigName = "LINK_TYPE_P2";
    }
    if (!_commander)
    {
        return PORT_NA;
    }
    try
    {
        _commander->getCfg(pv);
    }
    catch (MlxcfgException& e)
    {
        return PORT_NA;
    }
    if (pv.val == 2)
    {
        return PORT_ETH;
    }
    else if (pv.val == 1)
    {
        return PORT_IB;
    }
    else
    {
        return PORT_NA;
    }
}

void MlnxDev::setDeviceType(void)
{
    dm_dev_id_t ptr_dm_dev_id = DeviceUnknown;
    u_int32_t ptr_hw_dev_id = 0;
    u_int32_t ptr_hw_rev = 0;
    mfile* mf = NULL;

#ifndef MST_CPU_armv7l_umbriel // {
#ifdef ENABLE_REDFISH // Redfish is not part of mstflint
    if (RedfishNameHandler::CheckIfRedfishDevice(getDevName().c_str()))
    {
        ptr_dm_dev_id = DeviceQuantum3;
        _isRedfishDevice = true;
    }
    else
#endif
#endif // } MST_CPU_armv7l_umbriel

        if (ptr_dm_dev_id != DeviceQuantum3)
        {
            mf = mopen(getDevName().c_str());
            if (!mf)
            {
                return;
            }

            if (dm_get_device_id(mf, &ptr_dm_dev_id, &ptr_hw_dev_id, &ptr_hw_rev))
            {
                mclose(mf);
                return;
            }
        }
    if (dm_dev_is_eth_switch(ptr_dm_dev_id))
    {
        portOneType = PORT_ETH;
        portTwoType = PORT_ETH;
        isOnlyBase = true;
    }
    else if (dm_dev_is_ib_switch(ptr_dm_dev_id))
    {
        portOneType = PORT_IB;
        portTwoType = PORT_IB;
        isOnlyBase = true;
    }
    else if (ptr_dm_dev_id == DeviceConnectX4LX)
    {
        portOneType = PORT_ETH;
        portTwoType = PORT_ETH;
        isOnlyBase = true;
    }
    else if (dm_is_5th_gen_hca(ptr_dm_dev_id))
    {
        try
        {
            string dbName = "";
            _commander = Commander::create(mf, dbName);
        }
        catch (MlxcfgException& e)
        {
            _commander = NULL;
        }
        isOnlyBase = true;
        portOneType = findPortType(1);
        portTwoType = findPortType(2);
        if (_commander)
        {
            delete _commander;
        }
        _commander = NULL;
    }
    else
    {
        portOneType = PORT_NA;
        portTwoType = PORT_NA;
    }
    if (mf)
    {
        mclose(mf);
    }
    _deviceTypeStr = (string)dm_dev_type2str(ptr_dm_dev_id);
    _deviceType = ptr_dm_dev_id;
}

void MlnxDev::setDevToNeedUpdate()
{
    _needsUpdate = true;
}

void MlnxDev::setNoFwCtrl()
{
    _noFwCtrl = true;
}

void MlnxDev::openFwctlDev()
{
    if (!_devFwOps)
    {
        return;
    }
    mfile* mf = _devFwOps->getMfileObj();
    if (!mf)
    {
        return;
    }
    dev_info* info = _devinfo ? _devinfo : mf->dinfo;
    if (!info)
    {
        return;
    }
#if !defined(__WIN__) && !defined(__FreeBSD__)
    set_fwctl_auto_fallback_all_devices(mf, info->pci.domain, info->pci.bus, info->pci.dev, info->pci.func);
#endif
}

void MlnxDev::patchPsidInfo(string psid)
{
    if (psid.size() > 0)
    {
        _psid = psid;
    }
}

string MlnxDev::getBoardTypeId()
{
    if (_psid.size() > 0)
    {
        return _psid;
    }
    return _boardTypeId;
}

string MlnxDev::getLastErrMsg()
{
    return _errMsg;
}

string MlnxDev::getLog()
{
    return _log;
}

int MlnxDev::compareFWVer(const ImgVersion& ver)
{
    int idx = getImageIndex("FW");
    if (idx == -1)
    {
        return 0;
    }
    return _imageVers[idx].compareFw(ver);
}

int MlnxDev::isBurnSuccess()
{
    return _burnSuccess;
}

int MlnxDev::isQuerySuccess()
{
    return _querySuccess;
}

bool MlnxDev::openImg(u_int32_t* fileBuffer, u_int32_t bufferSize, u_int16_t swDevId)
{
    memset(_errBuff, 0, sizeof(_errBuff));
    _imgFwParams.errBuff = _errBuff;
    _imgFwParams.errBuffSize = MLNX_ERR_BUFF_SIZE;
    _imgFwParams.hndlType = FHT_FW_BUFF;
    _imgFwParams.psid = (char*)_psid.c_str();
    _imgFwParams.buffHndl = fileBuffer;
    _imgFwParams.buffSize = bufferSize;
    _imgFwParams.shortErrors = true;
    _imgFwParams.swDevId = swDevId;
    _imgFwOps = FwOperations::FwOperationsCreate(_imgFwParams);
    if (_imgFwOps == NULL)
    {
        _errMsg = _errBuff;
        _log += _errMsg;
        return false;
    }
    return true;
}

int MlnxDev::preBurn(string mfa_file,
                     f_prog_func prog_cb,
                     bool burnFailsafe,
                     bool& isTimeConsumingFixesNeeded,
                     vector<string>& questions,
                     f_prog_func_adv stage_prog)
{
    string cmd;
    int rc;
    u_int8_t* filebuf = NULL;
    int sza;
    ImageAccess imgacc(_compareFFV);
    fw_info_t dev_fw_query;
    fw_info_t img_fw_query;
    memset(&dev_fw_query, 0, sizeof(dev_fw_query));
    memset(&img_fw_query, 0, sizeof(img_fw_query));
    _burnSuccess = 0;
    bool isStripedImage = false;
    string selectorTag;

    if (_isRedfishDevice)
    {
        _preBurnInit = true;
        return 0;
    }

    int flowType = imgacc.DetermineFlow(mfa_file, _psid);

    if (!OpenDev())
    {
        goto clean_up_on_error;
    }

    if (flowType == MFA2_FLOW)
    {
        sza = imgacc.getImage(mfa_file, _psid, selectorTag, 1, &filebuf);
    }
    else
    {
        sza = imgacc.getImage(mfa_file, &filebuf);
    }
    if (sza < 0)
    {
        _errMsg = imgacc.getLastErrMsg();
        _log += imgacc.getLog();
        return -1;
    }

    if (!openImg((u_int32_t*)filebuf, (u_int32_t)sza))
    {
        goto clean_up_on_error;
    }

    if (flowType == PLDM_TYPE_1_IN_MFA_FLOW || flowType == PLDM_FLOW)
    {
        FwOperations* newImageOps = nullptr;
        if (!ImageAccess::PldmOpsToFwOps(_psid, _pldmComponentType, _imgFwOps, &newImageOps, _devFwOps->getMfileObj()))
        {
            _errMsg = "-E- Failed to convert PLDM fwpkg to fwops";
            _log += _errMsg;
        }
        if (_imgFwOps != nullptr)
        {
            _imgFwOps->FwCleanUp();
            delete _imgFwOps;
        }
        _imgFwOps = newImageOps;
    }

    if (isStripedImage)
    {
        _imgFwOps->SetIsReducedImage(true);
    }
    if (!_imgFwOps->isEncrypted(_imageEncrypted))
    {
        _errMsg = "Failed to identify if image is encrypted.";
        rc = -1;
        goto clean_up_on_error;
    }

    rc = _imgFwOps->FwQuery(&img_fw_query, true, isStripedImage);
    if (!rc)
    {
        _errMsg = "Failed to query the image, " + (string)_imgFwOps->err();
        _log += _errMsg;
        goto clean_up_on_error;
    }

    if (img_fw_query.fs3_info.security_mode == SM_NONE)
    {
        setNoFwCtrl();
    }

    if (!_devFwOps->isEncrypted(_deviceEncrypted))
    {
        _errMsg = "Failed to identify if device is encrypted.";
        rc = -1;
        goto clean_up_on_error;
    }
#ifdef __WIN__
    if (LockDevice(_devFwOps) != TOOLS_SYNC_OK)
    {
        return -1;
    }
#endif
    if (_deviceEncrypted != _imageEncrypted)
    {
        char errMsg[100];
        sprintf(errMsg, "Burning %sencrypted image on %sencrypted device is not allowed.\n",
                _imageEncrypted ? "" : "non-", _deviceEncrypted ? "" : "non-");
        _errMsg = errMsg;
        rc = -1;
        goto clean_up_on_error;
    }

    rc = _devFwOps->FwQuery(&dev_fw_query);
    if (!rc)
    {
        _errMsg = "Failed to query the device, " + (string)_devFwOps->err();
        _log += _errMsg;
        goto clean_up_on_error;
    }
    if (_mccSupport && !_devFwOps->IsVmodSupported() && _imgFwOps->FwType() == FIT_CSH_VMOD)
    {
        return SKIP_AND_DO_NOT_REPORT_ERROR;
    }

    // Abort if the image is restricted according to the Security-Version
    if (_devFwOps->IsSecurityVersionViolated(img_fw_query.fs3_info.image_security_version))
    {
        _errMsg = "The image you're trying to burn is restricted. Aborting ...";
        _log += _errMsg;
        goto clean_up_on_error;
    }

    // this check is relevant only for SPC6 devices and will be removed in OctGA 26 release, long before any other FS6
    // devices will have burn flows (meaning it's ok to check for FS6 and not explicitly SPC6)
    if (_devFwOps->FwType() == FIT_FS6 && _imgFwOps->FwType() == FIT_FS6)
    {
        FwVersion devVer(dev_fw_query.fw_info.fw_ver[0], dev_fw_query.fw_info.fw_ver[1],
                         dev_fw_query.fw_info.fw_ver[2]);
        FwVersion imgVer(img_fw_query.fw_info.fw_ver[0], img_fw_query.fw_info.fw_ver[1],
                         img_fw_query.fw_info.fw_ver[2]);

        auto devSupport = FwOperations::GetSpc6LayoutSupport(devVer);
        auto imgSupport = FwOperations::GetSpc6LayoutSupport(imgVer);

        if (devSupport == FwOperations::Spc6LayoutSupport::NewLayoutSupported &&
            imgSupport == FwOperations::Spc6LayoutSupport::NewLayoutNotSupported)
        {
            _errMsg =
              "The device is in the 64MB flash layout but the image being burned does not support it. Aborting.";
            _log += _errMsg;
            goto clean_up_on_error;
        }
    }

    _burnParams.burnFailsafe = burnFailsafe;
    if (_burnParams.burnFailsafe)
    {
        if (_burnParams.burnFailsafe && (!img_fw_query.fw_info.is_failsafe || !dev_fw_query.fw_info.is_failsafe))
        {
            if (!img_fw_query.fw_info.is_failsafe && !dev_fw_query.fw_info.is_failsafe)
            {
                _burnParams.burnFailsafe = false;
            }
            else
            {
                char err[512] = {0};
                snprintf(
                  err, sizeof(err) - 1,
                  "Failsafe burn failed: FW image in the %s is non failsafe.\n"
                  "    you cannot burn a%s failsafe image over a%s failsafe image in a failsafe mode.\n"
                  "    If you want to burn in non failsafe mode, use the \"--nofs\" switch along with \"-d device\".\n",
                  img_fw_query.fw_info.is_failsafe ? "flash" : "given file",
                  img_fw_query.fw_info.is_failsafe ? "" : " non", dev_fw_query.fw_info.is_failsafe ? "" : " non");
                _errMsg = err;
                _log += _errMsg;
                goto clean_up_on_error;
            }
        }

        FwOperations::fw_ops_params_t fwParams;
        memset(&fwParams, 0, sizeof(fwParams));
        if (InitDevFWParams(fwParams))
        {
            FsChecks fsChecks(dev_fw_query, _devFwOps, _imgFwOps, _burnParams, fwParams);
            if (fsChecks.ExecuteChecks(&_devFwOps, _burnParams, dev_fw_query))
            {
                fsChecks.GetUserQuestions(questions);
                isTimeConsumingFixesNeeded = fsChecks._isTimeConsumingFixesNeeded;
                delete[] fwParams.mstHndl;
            }
            else
            {
                delete[] fwParams.mstHndl;
                goto clean_up_on_error;
            }
        }
    }
    _burnParams.progressFunc = prog_cb;
    _burnParams.ProgressFuncAdv.func = stage_prog;
    _burnParams.ProgressFuncAdv.opaque = &_unknowProgress;
    _burnParams.ignoreVersionCheck = true;

    _preBurnInit = true;
    UnlockDevice(_devFwOps);
    free(filebuf);
    return 0;

clean_up_on_error:
    if (_devFwOps)
    {
        UnlockDevice(_devFwOps);
        _devFwOps->FwCleanUp();
        delete _devFwOps;
        _devFwOps = NULL;
    }
    if (_imgFwOps)
    {
        _imgFwOps->FwCleanUp();
        delete _imgFwOps;
        _imgFwOps = NULL;
    }
    free(filebuf);
    return -1;
}

bool MlnxDev::burnPLDMComponent(FwComponent::comps_ids_t compId, u_int8_t* buff, u_int32_t buffSize)
{
    bool rc, res = true;
    if (!_devFwOps->IsFsCtrlOperations())
    {
        _errMsg = "FW doesn't support Burning PLDM components using MCC.";
        return false;
    }
    vector<u_int8_t> compData(*buff, *buff + buffSize);
    rc = _devFwOps->FwBurnAdvanced(compData, _burnParams, compId);
    if (!rc)
    {
        if (_devFwOps->err() != NULL)
        {
            _errMsg = _devFwOps->err();
        }
        else
        {
            _errMsg = "Failed to burn, unknown reason";
        }
        _log += _errMsg;
        res = false;
        UnlockDevice(_devFwOps);
    }
    return res;
}

int MlnxDev::burn(bool& imageWasCached)
{
    int res = 0, rc = 0;

    if (!_preBurnInit)
    {
        _errMsg = "Pre-burn was not processed";
        res = -1;
        goto clean_up;
    }
#ifdef __WIN__
    if (LockDevice(_devFwOps) != TOOLS_SYNC_OK)
    {
        return -1;
    }
#endif
    // MCC burns only: FW of ConnectX-5 and older ignores direct flash writes over fwctl
    if (_devFwOps->IsFsCtrlOperations())
    {
        openFwctlDev();
    }
    //* Burn encrypted image using MCC flow or direct-access
    if (_pldmComponentType == FsPldmOperations::PLDM_COMPONENT_VMOD)
    {
        rc = _devFwOps->FwBurnAdvanced(_imgFwOps, _burnParams, FwComponent::comps_ids_t::COMPID_CPO_VMOD_FW);
    }
    else
    {
        if (_deviceEncrypted && _imageEncrypted)
        {
            rc = _devFwOps->burnEncryptedImage(_imgFwOps, _burnParams);
        }
        else
        {
            rc = _devFwOps->FwBurnAdvanced(_imgFwOps, _burnParams);
        }
    }
    if (!rc)
    {
        if (_devFwOps->err() != NULL)
        {
            _errMsg = _devFwOps->err();
        }
        else
        {
            _errMsg = "Failed to burn, unknown reason";
        }
        _log += _errMsg;
        res = -1;
        UnlockDevice(_devFwOps);
        goto clean_up;
    }

    _burnSuccess = 1;
    imageWasCached = _burnParams.burnStatus.imageCachedSuccessfully;

clean_up:
    if (_devFwOps)
    {
        UnlockDevice(_devFwOps);
        _devFwOps->FwCleanUp();
        delete _devFwOps;
        _devFwOps = NULL;
    }
    if (_imgFwOps)
    {
        _imgFwOps->FwCleanUp();
        delete _imgFwOps;
        _imgFwOps = NULL;
    }
    return res;
}

bool MlnxDev::InitDevFWParams(FwOperations::fw_ops_params_t& devFwParams)
{
    string devName = getDevName();
    memset(_errBuff, 0, sizeof(_errBuff));
    devFwParams.errBuff = _errBuff;
    devFwParams.errBuffSize = MLNX_ERR_BUFF_SIZE;
    devFwParams.hndlType = FHT_MST_DEV;
    char* deviceName = (char*)devName.c_str();
    int length = ((strlen(deviceName) + 1) * sizeof(char));
    if (devFwParams.mstHndl)
    {
        delete[] devFwParams.mstHndl;
        devFwParams.mstHndl = NULL;
    }
    devFwParams.mstHndl = new char[length];
    if (devFwParams.mstHndl == NULL)
    {
        _errMsg = "Failed to allocate Memory";
        _log += _errMsg;
        return false;
    }
    memcpy(devFwParams.mstHndl, deviceName, length);
    devFwParams.forceLock = false;
    devFwParams.readOnly = false;
    devFwParams.numOfBanks = -1;
    devFwParams.flashParams = (flash_params_t*)NULL;
    devFwParams.ignoreCacheRep = 0;
    devFwParams.noFlashVerify = false;
    devFwParams.psid = (char*)_psid.c_str();
    devFwParams.shortErrors = true;
    devFwParams.noFwCtrl = _noFwCtrl;
    devFwParams.forceCleanup = _forceCleanup;
    devFwParams.mccUnsupported = !(_mccSupport);
    return true;
}

bool MlnxDev::OpenDev()
{
    if (!InitDevFWParams(_devFwParams))
    {
        return false;
    }

    if (_devFwOps)
    {
        _devFwOps->FwCleanUp();
        delete _devFwOps;
        _devFwOps = NULL;
    }
    _devFwOps = FwOperations::FwOperationsCreate(_devFwParams);

    if (_devFwOps == NULL)
    {
        _errMsg = _errBuff;
        _log += _errMsg;
        return false;
    }
    return true;
}

int MlnxDev::queryFwops()
{
    int res = -1;
    int i;
    ImgVersion imgv;
    u_int16_t fwVer[4];
    u_int16_t runningfwVer[4] = {0};
    fw_info_t fw_query;

    vector<u_int8_t> sect; // to get fw configuration.
    vector<u_int8_t> dest;

    int versionFields = 3; /*TODO: set variable length*/
    if (!OpenDev())
    {
        return -1;
    }
    memset(&fw_query, 0, sizeof(fw_info_t));
    if (!_devFwOps->FwQuery(&fw_query, true))
    {
        if (_devFwOps->err() != NULL)
        {
            _errMsg = "Failed to query " + (string)_devFwOps->err();
        }
        else
        {
            _errMsg = "Failed to query : unknown reason";
        }
        _log += _errMsg;
        goto clean_up;
    }
    setGuidMac(fw_query);

    if (fw_query.fs3_info.fs3_uids_info.guid_format == MULTI_ASIC_GUIDS && fw_query.fs3_info.geo_address_valid)
    {
        if (!systemGuid.empty())
        {
            _uniqueId += "_" + systemGuid;
        }
        _uniqueId += "_" + to_string(fw_query.fs3_info.geo_address);
    }
    else
    {
        if (!guidPortOne.empty() && guidPortOne != "N/A")
        {
            _uniqueId += "_" + guidPortOne;
        }
        if (!guidPortTwo.empty() && guidPortTwo != "N/A")
        {
            _uniqueId += "_" + guidPortTwo;
        }
        if (fw_query.fs3_info.geo_address_valid)
        {
            _uniqueId += "_" + to_string(fw_query.fs3_info.geo_address);
        }
    }

    // attempt to take some fields from image info
    if (fw_query.fw_type == FIT_FS3 || fw_query.fw_type == FIT_FS4 || fw_query.fw_type == FIT_FS5 ||
        fw_query.fw_type == FIT_FS6)
    {
        if (strlen(fw_query.fs3_info.description))
        {
            _description = fw_query.fs3_info.description;
        }
        if (strlen(fw_query.fs3_info.name))
        {
            _partNumber = fw_query.fs3_info.name;
        }
    }
    if (!_description.size() || !_partNumber.size())
    { // take missing from ini
        FwOperations* metadataFwOps = _devFwOps;
        FwOperations* fallbackFwOps = NULL;

        // Keep the successful FW-control query alive while trying the optional
        // direct-flash metadata lookup with a temporary operations object.
        if (_devFwOps->IsFsCtrlOperations())
        {
            char fallbackErrBuff[MLNX_ERR_BUFF_SIZE] = {0};
            FwOperations::fw_ops_params_t fallbackFwParams = _devFwParams;
            fallbackFwParams.errBuff = fallbackErrBuff;
            fallbackFwParams.mccUnsupported = true;
            fallbackFwOps = FwOperations::FwOperationsCreate(fallbackFwParams);
            metadataFwOps = fallbackFwOps;
        }

        if (metadataFwOps &&
            metadataFwOps->FwGetSection((metadataFwOps->FwType() == FIT_FS2) ? (int)H_FW_CONF : (int)FS3_DBG_FW_INI,
                                        sect) &&
            !sect.empty())
        {
            // Take from ini
            if (unzipDataFile(sect, dest) && !dest.empty())
            {
                char* ptr;
                int counter;
                if (!_partNumber.size())
                {
                    ptr = strstr((char*)&dest[0], "Name =");
                    counter = 7;
                    while (ptr && *ptr != '\n' && *ptr != '\r')
                    {
                        if (counter-- > 0)
                        {
                            ptr++;
                            continue;
                        }
                        _partNumber += *ptr;
                        ptr++;
                    }
                }
                if (!_description.size())
                {
                    ptr = strstr((char*)&dest[0], "Description =");
                    counter = 14;
                    while (ptr && *ptr != '\n' && *ptr != '\r')
                    {
                        if (counter-- > 0)
                        {
                            ptr++;
                            continue;
                        }
                        _description += *ptr;
                        ptr++;
                    }
                }
            }
        }
        if (fallbackFwOps)
        {
            fallbackFwOps->FwCleanUp();
            delete fallbackFwOps;
        }
    }
    if (!_compareFFV)
    {
        for (i = 0; i < versionFields; i++)
        {
            fwVer[i] = fw_query.fw_info.fw_ver[i];
            runningfwVer[i] = fw_query.fw_info.running_fw_ver[i];
        }
    }
    else
    {
        fwVer[0] = fw_query.fw_info.fw_ver[0];
        fwVer[1] = fw_query.fw_info.fw_ver[1];
        fwVer[2] = fw_query.fw_info.fw_ver[2] / 100;
        fwVer[3] = fw_query.fw_info.fw_ver[2] % 100;

        runningfwVer[0] = fw_query.fw_info.running_fw_ver[0];
        runningfwVer[1] = fw_query.fw_info.running_fw_ver[1];
        runningfwVer[2] = fw_query.fw_info.running_fw_ver[2] / 100;
        runningfwVer[3] = fw_query.fw_info.running_fw_ver[2] % 100;
    }
    imgv.setVersion("FW", versionFields + _compareFFV, fwVer, fw_query.fw_info.branch_ver);
    _imageVers.push_back(imgv);

    if ((fw_query.fw_info.running_fw_ver[0] || fw_query.fw_info.running_fw_ver[1] ||
         fw_query.fw_info.running_fw_ver[2]) &&
        (fw_query.fw_info.running_fw_ver[0] != fw_query.fw_info.fw_ver[0] ||
         fw_query.fw_info.running_fw_ver[1] != fw_query.fw_info.fw_ver[1] ||
         fw_query.fw_info.running_fw_ver[2] != fw_query.fw_info.fw_ver[2]))
    {
        ImgVersion imgrv;
        imgrv.setVersion("FW (Running)", versionFields + _compareFFV, runningfwVer,
                         fw_query.fw_info.running_branch_ver);
        _imageVers.push_back(imgrv);
    }
    for (i = 0; i < fw_query.fw_info.roms_info.num_of_exp_rom; i++)
    {
        ImgVersion imgVer;
        const char* tpc = _devFwOps->expRomType2Str(fw_query.fw_info.roms_info.rom_info[i].exp_rom_product_id);
        if (tpc == NULL)
        {
            // imgVer.setExpansionRomtoUnknown();
            tpc = "UNKNOWN_ROM";
        }
        int sz = fw_query.fw_info.roms_info.rom_info[i].exp_rom_num_ver_fields;
        imgVer.setVersion(tpc, sz, fw_query.fw_info.roms_info.rom_info[i].exp_rom_ver);
        _imageVers.push_back(imgVer);
    }
    _productVer = fw_query.fw_info.product_ver;
    _psid = fw_query.fw_info.psid;

    _querySuccess = 1;
    res = 0;

clean_up:
    return res;
}

#if !defined(__WIN__) && !defined(__FreeBSD__)
static int readSysFs(dev_info* devinfo, fw_info_t* fw_query)
{
    int res = -1;
    char path[256] = {0};
    char buf[40] = {0};
    DIR* d;
    struct dirent* dir;
    int v0, v1, v2, v20, v21;

    snprintf(path, sizeof(path) - 1, "/sys/bus/pci/devices/%04x:%02x:%02x.%x/infiniband", devinfo->pci.domain,
             devinfo->pci.bus, devinfo->pci.dev, devinfo->pci.func);
    d = opendir(path);
    if (d == NULL)
    {
        return -1;
    }

    while ((dir = readdir(d)) != NULL)
    {
        string fl = dir->d_name;
        if (fl == "." || fl == "..")
        {
            continue;
        }
        string fpath = path;
        fpath += "/";
        fpath += fl;
        fpath += "/";
        string file = fpath;
        file += "fw_ver";
        FILE* f = fopen(file.c_str(), "r");
        if (f == NULL)
        {
            continue;
        }
        if (fgets(buf, 32, f))
        {
            if (buf[strlen(buf) - 1] == '\n')
            {
                buf[strlen(buf) - 1] = 0;
            }
            int tmp = sscanf(buf, "%d.%d.%d", &v0, &v1, &v2);
            fw_query->fw_info.fw_ver[0] = v0;
            fw_query->fw_info.fw_ver[1] = v1;
            fw_query->fw_info.fw_ver[2] = v2;
            v20 = v2 / 100;
            v21 = v2 % 100;
            (void)tmp;
            snprintf(fw_query->fw_info.product_ver, sizeof(fw_query->fw_info.product_ver) - 1, "%02d.%02d.%02d.%02d",
                     v0 % 100, v1 % 100, v20 % 100, v21 % 100);
        }
        fclose(f);

        file = fpath;
        file += "board_id";
        f = fopen(file.c_str(), "r");
        if (f == NULL)
        {
            continue;
        }
        if (fgets(buf, 32, f))
        {
            if (buf[strlen(buf) - 1] == '\n')
            {
                buf[strlen(buf) - 1] = 0;
            }
            strcpy(fw_query->fw_info.psid, buf);
        }
        fclose(f);
        res = 0;
        break;
    }

    closedir(d);
    return res;
}

static int getEthtoolInfo(dev_info* devinfo, fw_info_t* fw_query)
{
    int sock;
    struct ifreq ifr;
    struct ethtool_drvinfo edata;
    int rc;
    int res = -1;
    char path[256] = {0};
    DIR* d;
    struct dirent* dir;
    int v0, v1, v2, v20, v21;

    snprintf(path, sizeof(path) - 1, "/sys/bus/pci/devices/%04x:%02x:%02x.%x/net", devinfo->pci.domain,
             devinfo->pci.bus, devinfo->pci.dev, devinfo->pci.func);
    d = opendir(path);
    if (d == NULL)
    {
        return -1;
    }

    sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_IP);
    if (sock < 0)
    {
        closedir(d);
        return -1;
    }

    while ((dir = readdir(d)) != NULL)
    {
        string fl = dir->d_name;
        if (fl == "." || fl == "..")
        {
            continue;
        }

        strncpy(ifr.ifr_name, fl.c_str(), sizeof(ifr.ifr_name) - 1); // the rest of dest will be filled with zeros
        ifr.ifr_name[sizeof(ifr.ifr_name) - 1] = '\0';

        ifr.ifr_data = &edata;
        edata.cmd = ETHTOOL_GDRVINFO;

        rc = ioctl(sock, SIOCETHTOOL, &ifr);
        if (rc < 0)
        {
            continue;
        }

        int tmp = sscanf(edata.fw_version, "%d.%d.%d", &v0, &v1, &v2);
        fw_query->fw_info.fw_ver[0] = v0;
        fw_query->fw_info.fw_ver[1] = v1;
        fw_query->fw_info.fw_ver[2] = v2;
        v20 = v2 / 100;
        v21 = v2 % 100;
        (void)tmp;
        snprintf(fw_query->fw_info.product_ver, sizeof(fw_query->fw_info.product_ver) - 1, "%02d.%02d.%02d.%02d",
                 v0 % 100, v1 % 100, v20 % 100, v21 % 100);

        fw_query->fw_info.psid[0] = '\0';
        res = 0;
        break;
    }

    closedir(d);
    close(sock);

    return res;
}
#endif

#if !defined(__WIN__)
int MlnxDev::query()
{
    int res = -1;
    int i;
    int rc;
    char buf[32] = {0};
    (void)buf;
    ImgVersion imgv;
    u_int16_t fwVer[4];
    fw_info_t fw_query;
    int versionFields = 3; /*TODO: set variable length*/
    memset(&fw_query, 0, sizeof(fw_query));

    if (geteuid() == 0)
    {
        return queryFwops();
    }
    else
    {
        _errMsg = "User is Not Root";
        _log += _errMsg;
        rc = -1;
    }

    if (rc && (_init_type == INIT_DEVINFO))
    {
#if !defined(__FreeBSD__)
        rc = readSysFs(_devinfo, &fw_query);
        if (rc)
        {
            rc = getEthtoolInfo(_devinfo, &fw_query);
            if (rc)
            {
                goto clean_up;
            }
            snprintf(buf, sizeof(buf) - 1, "%04x:%04x:%04x:%04x", _devinfo->pci.vend_id, _devinfo->pci.dev_id,
                     _devinfo->pci.subsys_vend_id, _devinfo->pci.subsys_id);
            _boardTypeId = buf;
        }
#else
        goto clean_up;
#endif
    }
    else
    {
        return rc;
    }

    if (!_compareFFV)
    {
        for (i = 0; i < versionFields; i++)
        {
            fwVer[i] = fw_query.fw_info.fw_ver[i];
        }
    }
    else
    {
        fwVer[0] = fw_query.fw_info.fw_ver[0];
        fwVer[1] = fw_query.fw_info.fw_ver[1];
        fwVer[2] = fw_query.fw_info.fw_ver[2] / 100;
        fwVer[3] = fw_query.fw_info.fw_ver[2] % 100;
    }

    imgv.setVersion("FW", versionFields + _compareFFV, fwVer, fw_query.fw_info.branch_ver);
    _imageVers.push_back(imgv);
    _productVer = fw_query.fw_info.product_ver;
    _psid = fw_query.fw_info.psid;

    _querySuccess = 1;
    res = 0;

clean_up:
    return res;
}

#else //__WIN__

int MlnxDev::query()
{
    return queryFwops();
}

#endif //__WIN__

string MlnxDev::getDevDisplayName(bool pci_if_possible)
{
    char tmpb[20] = {0};
    string devname = "";

    if (_init_type == INIT_DEVINFO)
    {
        if (_devinfo->type == MDEVS_TAVOR_CR)
        {
            snprintf(tmpb, sizeof(tmpb) - 1, "%04x:%02x:%02x.%x", _devinfo->pci.domain, _devinfo->pci.bus,
                     _devinfo->pci.dev, _devinfo->pci.func);
            devname = tmpb;
            //_devinfo->pci.conf_dev;
        }
        else
        {
            devname = _devinfo->dev_name;
        }
        if (pci_if_possible)
        {
            return devname;
        }
#ifndef ONLY_PCI_FORMAT
        devname = _devinfo->dev_name;
#endif
    }
    else if (_init_type == INIT_DEVNAME)
    {
        devname = _devname;
    }
    else
    {
        fprintf(stderr, "-E- mlnx_dev.cpp: unexpected value for _init_type: %d\n", _init_type);
    }
    return devname;
}

string MlnxDev::getDeviceTypeStr()
{
    return _deviceTypeStr;
}

dm_dev_id_t MlnxDev::getDeviceType()
{
    return _deviceType;
}

string MlnxDev::getDevName()
{
    string devname;

    if (_init_type == INIT_DEVINFO)
    {
        devname = _devinfo->dev_name;
    }
    else if (_init_type == INIT_DEVNAME)
    {
        devname = _devname;
    }
    else
    {
        devname = "UNKNOWN";
        fprintf(stderr, "-E- mlnx_dev.cpp: unexpected value for _init_type: %d\n", _init_type);
    }
    return devname;
}

string MlnxDev::getPsid()
{
    return _psid;
}

int MlnxDev::getImageIndex(string type)
{
    int idx = -1;

    for (int i = 0; i < (int)_imageVers.size(); i++)
    {
        if (!_imageVers[i].getTypeStr().compare(type))
        {
            idx = i;
        }
    }
    return idx;
}

string MlnxDev::getFWVersion(bool show_type, bool use_default_ffv)
{
    string st;
    int idx = getImageIndex("FW");

    if (idx == -1)
    {
        return st;
    }
    if (use_default_ffv)
    {
        st = _imageVers[idx].getPrintableVersion(_compareFFV, show_type);
    }
    else
    {
        st = _imageVers[idx].getPrintableVersion(0, show_type);
    }
    return st;
}

dev_info* MlnxDev::getDevInfo()
{
    return _devinfo;
}

string MlnxDev::getDescription()
{
    return _description;
}

string MlnxDev::getPartNumber()
{
    return _partNumber;
}

bool MlnxDev::checkExistence(vector<MlnxDev*>& devs)
{
    for (vector<MlnxDev*>::iterator it = devs.begin(); it != devs.end(); it++)
    {
        if (this->equals(*it) == true)
        {
            return true;
        }
    }
    return false;
}

bool MlnxDev::equals(MlnxDev* dev)
{
    string devUinqueId = dev->getUniqueId();
    if (_uniqueId != "NA" && devUinqueId != "NA")
    {
        if (_uniqueId == devUinqueId)
        {
            return true;
        }
    }
    return false;
}
int MlnxDev::LockDevice(FwOperations* fwOps)
{
#ifdef __WIN__
    // relevant only on devices
    if (fwOps->FwType() == FIT_FS3 || fwOps->FwType() == FIT_FS4 || fwOps->FwType() == FIT_FS5 ||
        fwOps->FwType() == FIT_FSCTRL)
    {
        mfile* mFile = fwOps->getMfileObj();
        if (m_ToolsSync.init(mFile) != TOOLS_SYNC_OK)
        {
            printf("-E- Other tool is accessing the device! Please try again later.\n");
            return -1;
        }
    }
#else
    (void)fwOps;
#endif
    return 0;
}

int MlnxDev::UnlockDevice(FwOperations* fwOps)
{
#ifdef __WIN__
    // relevant only on devices
    if (fwOps->FwType() == FIT_FS3 || fwOps->FwType() == FIT_FS4 || fwOps->FwType() == FIT_FS5 ||
        fwOps->FwType() == FIT_FSCTRL)
    {
        if (m_ToolsSync.close() != NAMED_SYNC_OK)
        {
            printf("Mlxfwmanger: Prevention cannot unlock device.\n");
            return -1;
        }
    }
#else
    (void)fwOps;
#endif
    return 0;
}

FwOperations* MlnxDev::getDeviceFwOps()
{
    return _devFwOps;
}
