# Copyright (c) 2004-2010 Mellanox Technologies LTD. All rights reserved.
# Copyright (c) 2021 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
#
# This software is available to you under a choice of one of two
# licenses.  You may choose to be licensed under the terms of the GNU
# General Public License (GPL) Version 2, available from the file
# COPYING in the main directory of this source tree, or the
# OpenIB.org BSD license below:
#
#     Redistribution and use in source and binary forms, with or
#     without modification, are permitted provided that the following
#     conditions are met:
#
#      - Redistributions of source code must retain the above
#        copyright notice, this list of conditions and the following
#        disclaimer.
#
#      - Redistributions in binary form must reproduce the above
#        copyright notice, this list of conditions and the following
#        disclaimer in the documentation and/or other materials
#        provided with the distribution.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
# EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE OF
# MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
# NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS
# BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
# ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
# CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
# --

from __future__ import print_function

"""
* $Id           : mlxfwreset.py 2014-06-25
* $Authors      : Adrian Chiris (adrianc@mellanox.com)
* $Tool         : Main file.
"""

__version__ = '1.0'

# Python Imports ######################
import sys
try:
    import argparse
    import textwrap
    import os
    import platform
    import struct
    import re
    import time
    import signal
    import abc
    import json
    import mtcr
    import regaccess
    import tools_version
    import dev_mgt
    import cmdif
    from mlxfwresetlib import mlxfwreset_utils
    from mlxfwresetlib.mlxfwreset_utils import cmdExec
    from mlxfwresetlib.mlxfwreset_utils import is_in_internal_host, is_uefi_secureboot, get_timeout_in_miliseconds
    from mlxfwresetlib.mlxfwreset_mlnxdriver import MlnxDriver
    from mlxfwresetlib.mlxfwreset_mlnxdriver import DriverUnknownMode
    from mlxfwresetlib.mlxfwreset_mlnxdriver import MlnxDriverFactory, MlnxDriverLinux
    from mlxfwresetlib.mlxfwreset_status_checker import FirmwareResetStatusChecker
    from mlxfwresetlib.logger import LoggerFactory, mlxpci_log_level
    from mlxfwresetlib.cmd_reg_mfrl import CmdRegMfrl, CmdNotSupported, ResetReqMethod
    from mlxfwresetlib.cmd_reg_mcam import CmdRegMcam
    from mlxfwresetlib.cmd_reg_mroq import CmdRegMroq
    from mlxfwresetlib.cmd_reg_mrsi import CmdRegMrsi
    from mlxfwresetlib.drivers_safety_check import DriversSafetyCheckManager, OperationTerminated
    from mlxfwresetlib.hot_reset import HotResetFlow

    apply_rp_pio_dpc_restrictions = None
    if os.name != 'nt':
        if not getattr(sys, 'frozen', False):
            sys.path.append(os.sep.join(
                (os.path.dirname(os.path.dirname(os.path.realpath(__file__))), "mlxpci")))
        from mlxpci_lib import PCIDeviceFactory
        try:
            from mlxfwresetlib.rp_pio_dpc_block import apply_rp_pio_dpc_restrictions
        except ImportError:
            pass
    from mlxfwresetlib.mlnx_peripheral_components import MlnxPeripheralComponents
    if (sys.version_info > (3, 0)):
        import queue
        from builtins import input as raw_input
    else:
        import Queue as queue
except Exception as e:
    print("-E- could not import : %s" % str(e))
    sys.exit(1)

# Constants ###########################

# Global variables
hot_reset_flow = None
drivers_safety_check_manager = None
rp_pio_dpc_block_checker = None
hotplug_enabled = False

# Same directory mtcr uses for its own lock files (LOCK_FILE_DIR in mtcr_com_defs.h)
DEVICE_LOCK_DIR = "/tmp/mstflint_lockfiles"
device_locks = []


# Only these change the device; query and status are read-only and take no lock.
RESET_COMMANDS = ("reset", "reset_fsm_register")


def adapter_lock_key(dbdf):
    """One lock per adapter: drop the function so every function of the chip shares the key."""
    return dbdf.rsplit('.', 1)[0].lower()


def device_lock_key(device):
    """The adapter lock key of a device given by any of its aliases."""
    try:
        return adapter_lock_key(mlxfwreset_utils.getDevDBDF(device, logger))
    except Exception as e:
        logger.debug("no PCI address for {0} ({1}), locking on the device name".format(device, e))
        return device


def lock_device(mf, device_key):
    """Refuse to run while the device is already being reset.

    On Windows this is the ToolsSync named semaphore, which flint and
    mlxfwmanager take as well. On Linux it is an exclusive flock and it excludes
    other mlxfwreset runs only. The kernel drops it when the process ends, so a
    reset that is killed does not leave the device locked.
    """
    if platform.system() == "Windows":
        from tools_sync import ToolsSync
        return ToolsSync(mf).lock()

    import fcntl
    lock_file = os.path.join(DEVICE_LOCK_DIR, re.sub(r'\W', '_', device_key) + "_" + PROG)
    logger.debug("taking the device lock {0}".format(lock_file))
    try:
        os.makedirs(DEVICE_LOCK_DIR, exist_ok=True)
        fd = os.open(lock_file, os.O_CREAT | os.O_RDWR, 0o666)
    except OSError as e:
        logger.warning("Failed to create the device lock {0} ({1}), continuing without it".format(lock_file, e))
        return True

    try:
        fcntl.flock(fd, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except (IOError, OSError) as e:
        logger.info("the device lock {0} is held by another {1} ({2})".format(lock_file, PROG, e))
        os.close(fd)
        return False

    logger.info("took the device lock {0}".format(lock_file))
    device_locks.append(fd)  # hold the lock until the process ends
    return True


class SyncOwner():
    TOOL = 0
    DRIVER = 1
    FW = 2


MLNX_DEVICES = [
    dict(name="ConnectX4", devid=0x209, status_config_not_done=(0xb0004, 31)),
    dict(name="ConnectX4LX", devid=0x20b, status_config_not_done=(0xb0004, 31)),
    dict(name="ConnectX5", devid=0x20d, status_config_not_done=(0xb5e04, 31)),
    dict(name="BlueField", devid=0x211, status_config_not_done=(0xb5e04, 31)),
    dict(name="BlueField2", devid=0x214, status_config_not_done=(0xb5f04, 31), allowed_sync_method=SyncOwner.DRIVER),
    dict(name="BlueField3", devid=0x21c, status_config_not_done=(0xb5f04, 31), allowed_sync_method=SyncOwner.DRIVER),
    dict(name="ConnectX6", devid=0x20f, status_config_not_done=(0xb5f04, 31)),
    dict(name="ConnectX6DX", devid=0x212, status_config_not_done=(0xb5f04, 31)),
    dict(name="ConnectX6LX", devid=0x216, status_config_not_done=(0xb5f04, 31)),
    dict(name="ConnectX7", devid=0x218, status_config_not_done=(0xb5f04, 31)),
    # CX8 RMA has no device ID of its own due to an arch bug, it is reported as ConnectX8
    dict(name="ConnectX8", devid=0x21e, status_config_not_done=(0xa0304, 31)),
    dict(name="ConnectX8-Pure-PCIe-Switch", devid=0x222, status_config_not_done=(0xa0304, 31)),
    dict(name="ConnectX8-Pure-PCIe-Switch-RMA", devid=0x223, status_config_not_done=(0xa0304, 31)),
    dict(name="ConnectX9", devid=0x224, status_config_not_done=(0xa0304, 31)),
    dict(name="ConnectX9-RMA", devid=0x225, status_config_not_done=(0xa0304, 31)),
    dict(name="ConnectX9-Pure-PCIe-Switch", devid=0x228, status_config_not_done=(0xa0304, 31)),
    dict(name="ConnectX9-Pure-PCIe-Switch-RMA", devid=0x229, status_config_not_done=(0xa0304, 31)),
]
# The rows above are NICs and SUPP_DEVICES is built from them; switch rows follow.
MLNX_HCA_DEVICES = list(MLNX_DEVICES)
MLNX_DEVICES += [
    dict(name="Quantum-2", devid=0x257, status_config_not_done=(0x100010, 0)),
    dict(name="Quantum-3", devid=0x25b, status_config_not_done=(0x200010, 0)),
    dict(name="Quantum-3-RMA", devid=0x25c, status_config_not_done=(0x200010, 0)),
    dict(name="NVLink6_Switch", devid=0x278, status_config_not_done=(0x200010, 0)),
    dict(name="NVLink6_Switch-RMA", devid=0x279, status_config_not_done=(0x200010, 0)),
    dict(name="Spectrum", devid=0x249, status_config_not_done=(0x80010, 0)),
    dict(name="Spectrum-2", devid=0x24E, status_config_not_done=(0x100010, 0)),
    dict(name="Spectrum-3", devid=0x250, status_config_not_done=(0x100010, 0)),
    dict(name="Spectrum-4", devid=0x254, status_config_not_done=(0x100010, 0)),
    dict(name="Spectrum-5", devid=0x270, status_config_not_done=(0x100010, 0)),
    dict(name="Spectrum-5-RMA", devid=0x271, status_config_not_done=(0x100010, 0)),
    dict(name="Spectrum-6", devid=0x274, status_config_not_done=(0x200010, 0)),
    dict(name="Spectrum-6-RMA", devid=0x275, status_config_not_done=(0x200010, 0)),

]

BLUEFIELD4_PCI_DEVICE_ID = [0xA2DF]

# Supported devices: every NIC row, plus the BlueField4 name that getDeviceDict() assigns at runtime.
SUPP_DEVICES = [nic["name"] for nic in MLNX_HCA_DEVICES] + ["BlueField4"]
SUPP_SWITCH_DEVICES = ["Spectrum", "Spectrum-2", "Spectrum-3", "Quantum-2"]
SUPP_OS = ["FreeBSD", "Linux", "Windows"]
UNSUPPORTED_PSIDS_PER_DEV_ID = {
    0x218: ["MT_0000001121", "MT_0000001181", "MT_0000001122", "MT_0000001182", "OMN0000000006"]  # Canoe
}

BLUEFIELD_DEVICES = ['BlueField2', 'BlueField3', 'BlueField4']
# NICs without the PCIe switch flow; every other non-RMA supported NIC is checked through MPEIN.
NON_PCIE_SWITCH_DEVICES = ['ConnectX4', 'ConnectX4LX', 'ConnectX5', 'BlueField', 'ConnectX6', 'ConnectX6DX', 'ConnectX6LX']
PCIE_SWITCH_DEVICES_ALL = [name for name in SUPP_DEVICES if name not in NON_PCIE_SWITCH_DEVICES and not name.endswith('-RMA')]

IS_MSTFLINT = os.path.basename(__file__) == "mstfwreset.py"
# TODO later remove mcra to the new class
MCRA = 'mcra'
if IS_MSTFLINT:
    MCRA = "mstmcra"

MLXCONFIG = "mlxconfig"
if IS_MSTFLINT:
    MLXCONFIG = "mstconfig"

FLINT = "flint"
if IS_MSTFLINT:
    FLINT = "mstflint"

PROG = 'mlxfwreset'
if IS_MSTFLINT:
    PROG = 'mstfwreset'

TOOL_VERSION = "1.0.0"

DESCRIPTION = textwrap.dedent('''\
%s : The tool provides the following functionality in order to load new firmware:
    1. Query the device for the supported reset-level and reset-type
    2. Status: Query pending FW version and NVCONFIG changes to determine the required reset
    3. Perform reset operation on the device
''' % PROG)
# Adresses    [Base    offset  length]
DEVID_ADDR = [0xf0014, 0, 16]

COMMAND_ADDR = 0x4

# sync constants:
SYNC_TYPE_FW_RESET = 0x1
SYNC_STATE_IDLE = 0x0
SYNC_STATE_GET_READY = 0x1
SYNC_STATE_GO = 0x2
SYNC_STATE_DONE = 0x3

PCI_EXPRESS_UPSTREAM_PORT = 0x5
PCI_EXPRESS_PORT_TYPE_UNKNOWN = 0x1

# reg access Object
RegAccessObj = None
RegAccessObjsSD = []
# mst device object
MstDevObj = None
MstDevObjsSD = []
MstFlags = ""
# Pci device Obj
PciOpsObj = None

DevDBDF = None
# icmd object
CmdifObj = None
CmdifObjsSD = []
# FirmwareResetStatusChecker object
FWResetStatusChecker = None

# Global options
SkipMstRestart = False
SkipMultihostSync = False
is_pcie_switch_reboot = False
is_bluefield = False
is_bluefield4 = False
logger = None
device_global = None

pciModuleName = "mst_ppc_pci_reset"

SUPPORTED_DEVICES_WITH_SWITCHES = [
    "15b3", "10ee", "1af4"]  # 1af4 for Red Hat (virtio)

######################################################################
# Description:  Pcnr Exception
# OS Support :  Linux.
######################################################################


class PcnrError(Exception):
    pass

######################################################################
# Description:  NoError Exception
# OS Support :  Linux/FreeBSD/Windows.
######################################################################


class NoError(Exception):
    pass

######################################################################
# Description:  Warning Exception
# OS Support :  Linux/FreeBSD/Windows.
######################################################################


class WarningException(Exception):
    pass

######################################################################
# Description:  NoPciBridge Exception
# OS Support :  Linux/FreeBSD/Windows.
######################################################################


class NoPciBridgeException(Exception):
    pass


######################################################################
# Description:  Get device dictionary from MLNX_DEVICES
######################################################################


def getDeviceDict(devid):
    logger.info('getDeviceDict() called. Inputs : devid = {0}'.format(devid))
    for devDict in MLNX_DEVICES:
        if devDict["devid"] == devid:
            # Override the name to "BlueField4" when the PCI device id identifies
            if PciOpsObj is not None and DevDBDF is not None:
                try:
                    pci_device_id = PciOpsObj.read(DevDBDF, 2, "W")
                    if pci_device_id in BLUEFIELD4_PCI_DEVICE_ID:
                        devDict["name"] = "BlueField4"
                except Exception as e:
                    logger.debug('getDeviceDict(): failed reading PCI device id: {0}'.format(e))
            return devDict
    else:
        raise RuntimeError("Failed to Identify devid: %s" % (devid))

######################################################################
# Description:  is_fw_ready
# OS Support :  Linux/FreeBSD/Windows.
######################################################################


def is_fw_ready(device):
    'Check if FW is ready to get icmd'

    try:
        address, offset = None, None

        devid = getDevidFromDevice(device)

        devDict = getDeviceDict(devid)
        address, offset = devDict['status_config_not_done']

        status_config_not_done = mcraRead(device, address, offset, 1)
        return False if status_config_not_done == 1 else True

    except BaseException:
        raise RuntimeError("Failed to check if fw is ready to get ICMD")

######################################################################
# Description:  wait_for_fw_ready
# OS Support :  Linux/FreeBSD/Windows.
######################################################################


def wait_for_fw_ready(device):
    'Wait for FW to be ready to get icmd'

    MAX_POLL_CNTR = 1000
    POLL_SLEEP_INTERVAL = 0.001

    for ii in range(MAX_POLL_CNTR):
        if is_fw_ready(device):
            break
        else:
            time.sleep(POLL_SLEEP_INTERVAL)
            if ii % 100 == 0:
                logger.debug("FW isn't ready ii={0}".format(ii))
    else:
        logger.debug("Exit polling before FW is ready!!!!")


######################################################################
# Description:  reset_fsm_register
# OS Support :  Linux/FreeBSD/Windows.
######################################################################
def reset_fsm_register():
    if device_global:
        MstDev = mtcr.MstDevice(device_global)
        Cmdif = cmdif.CmdIf(MstDev)
        if Cmdif.isMultiHostSyncSupported():
            status = Cmdif.multiHostSyncStatus()
            Cmdif.multiHostSync(SYNC_STATE_IDLE, status.sync_type)
        MstDev.close()

######################################################################
# Description:  Signal handler
# OS Support :  Linux/FreeBSDWindows.
######################################################################


def sigHndl(signal, frame):
    reset_fsm_register()

    print("\nSignal %d received, Exiting..." % signal)
    sys.exit(1)


def set_signal_handler():
    "Call sigHndl() when the user exit the process by typing ctrl+c or kill the process"
    signal.signal(signal.SIGINT, sigHndl)
    signal.signal(signal.SIGTERM, sigHndl)


def ignore_signals():
    "Disable the option to cancel operation with ctrl+c or kill"
    signal.signal(signal.SIGINT, signal.SIG_IGN)
    signal.signal(signal.SIGTERM, signal.SIG_IGN)


######################################################################
# Description:  Check if the given module is loaded
# OS Support :  Linux.
######################################################################

def isModuleLoaded(moduleName):
    cmd = "lsmod"
    (rc, out, _) = cmdExec(cmd)
    if rc:
        raise RuntimeError("Failed to run lsmod")
    if moduleName in out:
        return True
    return False

######################################################################
# Description:  print str to stdout and flush stdout.
#               use when txt needs to appear immediately on screen
# OS Support :  Linux/Windows.
######################################################################


def printAndFlush(str, endChar='\n'):
    print(str, end=endChar)
    sys.stdout.flush()

######################################################################
# Description:  ask user Y/N question if N/n/No/no was received raise
#                RuntimeError.
# OS Support :  Linux/Windows.
######################################################################


def AskUser(question, autoYes=False):
    qStr = question + "?[y/N] "
    if autoYes:
        print(qStr + "y")
        return
    ans = raw_input(qStr)
    if ans.lower() in ['y', "yes"]:
        return
    raise RuntimeError("Aborted by user")


def AskUserPCIESwitchHotReset(ignore_list, reg_access_obj, dev_dbdf, devices_sd):
    print("You are going to reset PCIE Switch device:")


######################################################################
# Description:  Mcra Read/Write functions
# OS Support :  Linux/Windows.
######################################################################


def mcraRead(device, addr, offset, length):
    cmd = "%s %s %s.%s:%s" % (MCRA, device, addr, offset, length)
    (rc, stdout, stderr) = cmdExec(cmd)
    if rc:
        raise RuntimeError(str(stderr))
    return int(stdout, 16)


def mcraWrite(device, addr, offset, length, value):
    cmd = "%s %s %s.%s:%s %s" % (MCRA, device, addr, offset, length, value)
    (rc, _, stderr) = cmdExec(cmd)
    if rc:
        raise RuntimeError(str(stderr))

######################################################################
# Description:  Parse mlxconfig output to get the number in parentheses from the Current column
# OS Support :  Linux/Windows.

# Example:
# Configurations:                                          Default             Current         Next Boot
#       INTERNAL_CPU_OFFLOAD_ENGINE                 DISABLED(1)          ENABLED(0)           ENABLED(0)
# parameter_name = "INTERNAL_CPU_OFFLOAD_ENGINE", column_name = "Current" -> return 0 (since the value in the parentheses is 0: ENABLED(0))
######################################################################


def getMlxconfigValue(output_text, parameter_name, column_name):
    try:
        # Split the output into lines
        lines = output_text.strip().split('\n')

        # find the index of the column_name, in parameter_name line we will find the needed value in the same index
        param_index = None
        for line in lines:
            if column_name in line:
                # Split the line by whitespace and filter out empty strings
                parts = [part for part in line.split() if part]
                for i, part in enumerate(parts):
                    if column_name in part:
                        param_index = i
                        break

        if param_index is None:
            raise RuntimeError("Failed to find %s in the %s output:\n%s" % (column_name, MLXCONFIG, output_text))

        # find the value of the parameter_name in the same index
        current_value = None
        for line in lines:
            if parameter_name in line:
                line = line[line.find(parameter_name):]  # removing suffix to allign number of parameters in line to number of columns (otherwise param_index won't reach correct current_value)
                parts = [part for part in line.split() if part]
                current_value = parts[param_index]

        if current_value is None:
            raise RuntimeError("%s output is not as expected:\n%s" % (MLXCONFIG, output_text))

        # Extract the number from parentheses
        number = current_value[current_value.index('(') + 1: current_value.index(')')]

    except Exception as e:
        raise RuntimeError("Error parsing %s output: %s" % (MLXCONFIG, e))

    return int(number)

######################################################################
# Description:  Check if the device is a Bluefield NIC
# OS Support :  Linux/Windows.
######################################################################


def isBluefieldNicMode(device_path):
    if not is_bluefield:
        return False

    parameter_name = "INTERNAL_CPU_OFFLOAD_ENGINE"
    column_name = "Current"

    # Run mlxconfig command
    cmd = "%s -d %s -e q %s" % (MLXCONFIG, device_path, parameter_name)
    logger.debug("Running command: {0}".format(cmd))
    (rc, stdout, stderr) = cmdExec(cmd)
    if rc:
        raise RuntimeError("Error while checking Bluefield NIC mode during run of: %s: %s" % (cmd, str(stderr)))
    return getMlxconfigValue(stdout, parameter_name, column_name)

######################################################################
# Description:  Get Linux kernel version
# OS Support :  Linux
######################################################################


def getLinuxKernelVersion():
    cmd = 'uname -r'
    (rc, stdout, stderr) = cmdExec(cmd)
    if rc:
        raise RuntimeError(str(stderr))
    pattern = r'(\d+\.\d+)\..*'
    result = re.match(pattern, stdout)
    if result:
        kernel_version = float(result.group(1))
    else:
        raise RuntimeError(
            'Failed when trying to get the version of Linux kernel')

    return kernel_version


######################################################################
# Description:  MlnxPciOperation class
# OS Support :  Linux/FreeBSD.
######################################################################
class MlnxPciOp(object):
    """ Abstract Class that provides a unified way to perform pci operations
    """

    def __init__(self):
        self.bridgeAddr = None

    def read(self, devAddr, addr, width="L"):
        raise NotImplementedError("read() is not implemented")

    def write(self, devAddr, addr, val, width="L"):
        raise NotImplementedError("write() is not implemented")

    def isMellanoxDevice(self, devAddr):
        raise NotImplementedError("isMellanoxDevice() is not implemented")

    def getPciBridgeAddr(self, devAddr):
        raise NotImplementedError("getPciBridgeAddr() is not implemented")

    def getPciParentAddr(self, devAddr):
        """Return the parent PCI device address, or None if unknown / end of chain."""
        raise NotImplementedError("getPciParentAddr() is not implemented")

    def getPcieCapAddr(self, bridgeDev):
        raise NotImplementedError("getPcieCapAddr() is not implemented")

    def getMFDeviceList(self, devAddr):
        raise NotImplementedError("getMFDeviceList() is not implemented")

    def savePCIConfigurationSpace(self, devAddr, pci_device):
        raise NotImplementedError(
            "savePCIConfigurationSpace() is not implemented")

    def loadPCIConfigurationSpace(self, devAddr, pci_device, full=True):
        raise NotImplementedError(
            "loadPCIConfigurationSpace() is not implemented")

    def waitForDevice(self, devAddr):
        pass  # TODO need to implement for FreeBSD

    def getAllBuses(self, devices):
        raise NotImplementedError("getAllBuses() is not implemented")

    def removeDevice(self, devAddr):
        raise NotImplementedError("removeDevice() is not implemented")

    def rescan(self):
        raise NotImplementedError("rescan() is not implemented")

    def setPciBridgeAddr(self, bridgeAddr):
        self.bridgeAddr = bridgeAddr


def printBuf(buf):
    bytes = buf.tolist()
    for i in range(len(bytes)):
        if i % 16 == 0:
            print("")
        print("%02x " % bytes[i], end=''),
    print("")


class MlnxPciOpLinux(MlnxPciOp):
    pciWidthToStructSize = {'Q': 'Q', 'L': 'I', 'W': 'H', 'B': 'B'}
    pciWidthToByteCount = {'Q': 8, 'L': 4, 'W': 2, 'B': 1}

    def __init__(self):
        super(MlnxPciOpLinux, self).__init__()
        self.pciConfSpaceMap = {}
        # key is dbdf, value is configuration of "device_control_register"
        self.device_control_register_old = {}

    def savePciConfOptimalValues(self, devAddr):
        logger.debug("Saving device control register for device: %s" % devAddr)
        # Save the BIOS values of "device control register" (need to restore in case of OS 'remove'/'rescan')
        assert devAddr not in self.device_control_register_old, 'savePCIConfigurationSpace - {0} is already in dictionary'.format(
            devAddr)
        self.device_control_register_old[devAddr] = self.read(
            devAddr, 0x68, 'w')  # Reading "Device Control Register" (BIOS values)
        logger.debug(
            "Saving device control register for device: %s - DONE" % devAddr)

    def loadPciConfOptimalValues(self, devAddr):
        logger.debug(
            "Restoring device control register for device: %s" % devAddr)
        # bits 5-7 max_payload_size ; bits 12-14 max_read_request_size in "Device Control Register"
        MASK = 0b0111000011100000
        MASK__ = 0b1000111100011111

        assert devAddr in self.device_control_register_old, 'loadPciConfOptimalValues: {0} is not in dictionay'.format(
            devAddr)
        # Reading "Device Control Register" (after pci 'rescan')
        device_control_register_new = self.read(devAddr, 0x68, 'w')
        device_control_register_updated = (device_control_register_new & MASK__) | (
            self.device_control_register_old[devAddr] & MASK)
        self.write(devAddr, 0x68, device_control_register_updated,
                   'w')  # Overwriting "Device Control Register"
        logger.debug(
            "Restoring device control register for device: %s - Done" % devAddr)

    def read(self, devAddr, addr, width="L"):
        cmd = "setpci -s %s 0x%x.%s" % (devAddr, addr, width)
        (rc, out, _) = cmdExec(cmd)
        logger.debug('read : cmd={0} rc={1} out={2}'.format(cmd, rc, out))
        if rc != 0 or not out:
            raise RuntimeError(
                "Failed to read address 0x%x from device %s " % (addr, devAddr))
        return int(out, 16)

    def write(self, devAddr, addr, val, width="L"):

        cmd = "setpci -s %s 0x%x.%s=0x%x" % (devAddr, addr, width, val)
        (rc, out, _) = cmdExec(cmd)
        logger.debug('write : cmd={0} rc={1} out={2}'.format(cmd, rc, out))
        if rc != 0:
            raise RuntimeError(
                "Failed to write 0x%x to address 0x%x to device %s " % (val, addr, devAddr))
        return

    def getVendorId(self, devAddr):
        cmd = "setpci -s %s 0x0.w" % (devAddr)
        (rc, output, _) = cmdExec(cmd)
        if rc != 0:
            raise RuntimeError("failed to run '%s'" % (cmd))
        return output.strip()

    def isMellanoxDevice(self, devAddr):
        if "15b3" in self.getVendorId(devAddr):
            return True
        return False

    def getPciBridgeAddr(self, devAddr):
        if self.bridgeAddr:  # user specified the bridge address
            return self.bridgeAddr
        devAddr = mlxfwreset_utils.addDomainToAddress(devAddr)
        cmd = r'readlink /sys/bus/pci/devices/%s | sed -e "s/.*\/\([0-9a-f:.]*\)\/%s/\1/g"' % (
            devAddr, devAddr)
        (rc, out, _) = cmdExec(cmd)
        bridgeDev = out.strip()
        result = re.match(
            mlxfwreset_utils.PCI_DBDF_PATTERN, bridgeDev)
        if rc != 0 or result is None:
            raise NoPciBridgeException(
                "Failed to get Bridge Device for the given PCI device! You might be running on a Virtual Machine!")

        return bridgeDev

    def getPciParentAddr(self, devAddr):
        try:
            return self.getPciBridgeAddr(devAddr)
        except NoPciBridgeException:
            return None

    def getPciECapAddr(self, bridgeDev):
        cmd = "lspci -s %s -v | grep 'Capabilities: \\[.*\\] Express' | sed -e 's/.*\\[\\([0-9,a-f].*\\)\\].*/\\1/g'" % bridgeDev
        (rc, capAddr, _) = cmdExec(cmd)
        if rc != 0 or len(capAddr.strip()) == 0:
            raise RuntimeError(
                "Failed to find PCI bridge Pci Express Capability")
        return int(capAddr, 16)

    def getAllPciDevices(self, devAddr):
        devices = []
        pciPath = "/sys/bus/pci/devices/%s" % devAddr
        q = queue.Queue()
        q.put(pciPath)
        devices.append(devAddr)
        while not q.empty():
            i = q.get()
            files = os.listdir(i)
            for file in files:
                if re.match(mlxfwreset_utils.PCI_DBDF_PATTERN, file) is not None:
                    if self.getVendorId(file) in SUPPORTED_DEVICES_WITH_SWITCHES:
                        q.put(i + "/" + file)
                        devices.append(file)
        return devices

    def getMFDeviceList(self, devAddr):
        """
        Return the device and the sibling devices
        """
        MFDevices = []
        domainBus = ":".join(devAddr.split(":")[:2])

        if "ppc64" in platform.machine():
            # list without NVME emulation (on bluefield)
            cmd = "lspci -d 15b3: -s {0}: -D | grep -v DMA".format(domainBus)
            (rc, out, _) = cmdExec(cmd)
            if rc != 0:
                raise RuntimeError("failed to execute: {0}".format(cmd))
            for line in out.splitlines():
                MFDevices.append(line.split()[0])
        else:
            pci_device_bridge1 = self.getPciBridgeAddr(devAddr)
            if is_in_internal_host():  # Bluefield (NIC only reset)
                pci_device_bridge2 = self.getPciBridgeAddr(pci_device_bridge1)
                pci_device_bridge3 = self.getPciBridgeAddr(pci_device_bridge2)
                return self.getAllPciDevices(pci_device_bridge3)
            else:
                cmd = "lspci -s {0}: -D".format(domainBus)
                (rc, out, _) = cmdExec(cmd)
                if rc != 0:
                    raise RuntimeError("failed to execute: {0}".format(cmd))
                for line in out.splitlines():
                    MFDevices.append(line.split()[0])

        return MFDevices

    def savePCIConfigurationSpace(self, devAddr, pci_device):
        self.savePciConfOptimalValues(devAddr)
        pci_device.save_configuration_space()

    def loadPCIConfigurationSpace(self, devAddr, pci_device, full=True):
        if full:
            pci_device.restore_configuration_space(skip_recovery_vsec=False)
        else:  # OS 'remove'/'rescan' -> need to restore optimal value in "device control register" for old kernel module
            if getLinuxKernelVersion() < 4.2:
                logger.info('old kernel')
                self.loadPciConfOptimalValues(devAddr)

    def waitForDevice(self, devAddr):
        logger.info('waitForDevice() called. Input is {0}'.format(devAddr))
        path = '/sys/bus/pci/devices/{0}/config'.format(devAddr)
        TIMEOUT = 100
        for _ in range(TIMEOUT):
            if os.path.exists(path):
                return
            else:
                time.sleep(0.1)

        raise RuntimeError('Failed to find device in {0}'.format(path))

    def removeDevice(self, devAddr):
        cmd = 'echo 1 > /sys/bus/pci/devices/{0}/remove'.format(devAddr)
        (rc, _, _) = cmdExec(cmd)
        if rc != 0:
            raise RuntimeError("failed to execute: %s" % cmd)

    def rescan(self):
        # TODO check how to exit if rescan is not back
        logger.info('rescan() is called')
        cmd = 'echo 1 > /sys/bus/pci/rescan'
        (rc, _, _) = cmdExec(cmd)
        if rc != 0:
            raise RuntimeError("failed to execute: %s" % cmd)

    def getAllBuses(self, devices):
        buses = []
        for dev in devices:
            busId = mlxfwreset_utils.getDevDBDF(dev)
            buses += self.getMFDeviceList(busId)
        return buses


class MlnxPciOpFreeBSD(MlnxPciOp):

    def __init__(self):
        super(MlnxPciOpFreeBSD, self).__init__()
        self.pciConfSpaceMap = {}
        self.linuxToFreeBSDWidth = {
            'B': '-b',  # byte
            'W': '-h',  # 16-bit
            'L': '',    # 32-bit default in FreeBSD (no flag)
            'Q': ''   # no direct 64-bit support in pciconf, need to add special handling foor it if needed in the future
        }

    def read(self, devAddr, addr, width="L"):
        if not (devAddr.startswith("pci")):
            devAddr = "pci" + devAddr

        if width in self.linuxToFreeBSDWidth:
            freebsd_width = self.linuxToFreeBSDWidth[width]
        else:
            freebsd_width = ''

        if width == 'Q':
            logger.warning("64-bit read requested, but pciconf does not support it. Using 32-bit read instead")

        logger.debug("width = {0}, freebsd_width = {1}".format(width, freebsd_width))
        cmd = "pciconf -r %s %s 0x%x" % (freebsd_width, devAddr, addr)
        (rc, out, _) = cmdExec(cmd)
        if rc != 0:
            raise RuntimeError(
                "Failed to read address 0x%x from device %s " % (addr, devAddr))
        return int(out, 16)

    def write(self, devAddr, addr, val, width="L"):
        if not (devAddr.startswith("pci")):
            devAddr = "pci" + devAddr

        if width in self.linuxToFreeBSDWidth:
            freebsd_width = self.linuxToFreeBSDWidth[width]
        else:
            freebsd_width = ''

        if width == 'Q':
            logger.warning("64-bit write requested, but pciconf does not support it. Using 32-bit write instead")

        logger.debug("width = {0}, freebsd_width = {1}".format(width, freebsd_width))
        cmd = "pciconf -w %s %s 0x%x 0x%x" % (freebsd_width, devAddr, addr, val)
        (rc, out, _) = cmdExec(cmd)
        if rc != 0:
            raise RuntimeError(
                "Failed to write 0x%x to address 0x%x to device %s " % (val, addr, devAddr))
        return

    def isMellanoxDevice(self, devAddr):
        cmd = "pciconf -r %s 0x0.w" % devAddr
        (rc, output, _) = cmdExec(cmd)
        if rc != 0:
            raise RuntimeError("failed to run '%s'" % (cmd))
        if "15b3" in output:
            return True
        return False

    def parsePciBridgeName(self, secbusLine):
        # Derive the pciconf node name <driver><idx> from a sysctl secbus line
        # "dev.<driver>.<idx>.secbus: <bus>". Works for standard FreeBSD ("pcib")
        # and vendor switch drivers (e.g. ONTAP's "pm40xxx_port", "plxsw87xx").
        match = re.search(r"dev\.(.+)\.(\d+)\.secbus:", secbusLine)
        if not match:
            raise RuntimeError(
                "Failed to parse PCI bridge from secbus output: %s" % secbusLine)
        return "%s%s" % (match.group(1), match.group(2))

    def getPciBridgeAddr(self, devAddr):
        if self.bridgeAddr:  # user specified bridge addr
            return self.bridgeAddr
        if re.match("^\\d+\\:\\d+\\:\\d+\\:\\d+$", devAddr) is None:
            raise RuntimeError(
                "Illegal format for the device PCI address: %s" % devAddr)
        busNum = devAddr.split(":")[1]
        cmd = "sysctl -a | grep \"secbus: %s\"" % busNum
        (rc, out, _) = cmdExec(cmd)
        if rc != 0:
            raise NoPciBridgeException(
                "Failed to get Bridge Device for the given PCI device! You might be running on a Virtual Machine!")
        linesCount = len(out.splitlines())
        if (linesCount == 0):
            raise RuntimeError(
                "There is no secbus with the value: %s" % busNum)
        if (linesCount > 1):
            raise RuntimeError(
                "Found more than one secbus with the value: %s" % busNum)
        hostBridge = self.parsePciBridgeName(out)

        # get pci address of hostBridge
        cmd = "pciconf -l | grep {0}".format(hostBridge)
        rc, out, _ = cmdExec(cmd)
        if rc != 0:
            raise RuntimeError(
                "Failed to extract PCI bridge address ({0})".format(cmd))
        try:
            # Extract the pci device from the output
            bridgeDevAddr = out.split()[0].split('@')[1][:-1]
        except BaseException:
            raise RuntimeError(
                "Failed to extract PCI bridge address ({0})".format(out))
        return bridgeDevAddr

    def getPciParentAddr(self, devAddr):
        try:
            return self.getPciBridgeAddr(devAddr)
        except NoPciBridgeException:
            return None

    def getPciECapAddr(self, bridgeDev):
        cmd = "pciconf -lc %s | grep \"cap 10\" | sed -e 's/.*\\[\\([0-9,a-f]*\\)\\].*/\\1/g'" % bridgeDev
        (rc, capAddr, _) = cmdExec(cmd)
        if rc != 0 or len(capAddr.strip()) == 0:
            raise RuntimeError(
                "Failed to find PCI bridge Pci Express Capability")
        return int(capAddr, 16)

    def getMFDeviceList(self, devAddr):
        MFDevices = []
        domainBus = ":".join(devAddr.split(":")[:-2])
        domainBus = "pci" + domainBus
        cmd = "pciconf -l | grep 'chip=0x[0-9,a-f]\\{4\\}15b3 \\|vendor=0x15b3' | grep %s | cut -f1 | cut -d@ -f2" % domainBus
        (rc, out, _) = cmdExec(cmd)
        if rc != 0:
            raise RuntimeError("failed to get execure: %s" % cmd)
        out = out.strip().split('\n')
        for dev in out:
            MFDevices.append(dev[:-1])
        return MFDevices

    def savePCIConfigurationSpace(self, devAddr, pci_device):
        self.pciConfSpaceMap[devAddr] = {}
        pci_device.save_configuration_space()

    def loadPCIConfigurationSpace(self, devAddr, pci_device, full=True):
        pci_device.restore_configuration_space(skip_recovery_vsec=False)

# TODO are we using this class ???


class MlnxPciOpWindows(MlnxPciOp):

    def __init__(self):
        super(MlnxPciOpWindows, self).__init__()
        self.lspciPath = os.path.join("c:", "pciutils-3.3.0", "lspci")
        self.setPciPath = os.path.join("c:", "pciutils-3.3.0", "setpci")

    def read(self, devAddr, addr, width="L"):
        cmd = self.setPciPath + " -s %s 0x%x.%s" % (devAddr, addr, width)
        (rc, out, _) = cmdExec(cmd)
        if rc != 0:
            raise RuntimeError(
                "Failed to read address 0x%x from device %s " % (addr, devAddr))
        return int(out, 16)

    def write(self, devAddr, addr, val, width="L"):
        cmd = self.setPciPath + \
            " -s %s 0x%x.%s=0x%x" % (devAddr, addr, width, val)
        (rc, out, _) = cmdExec(cmd)
        if rc != 0:
            raise RuntimeError(
                "Failed to write 0x%x to address 0x%x to device %s " % (val, addr, devAddr))
        return

    def getPciBridgeAddr(self, devAddr):
        raise NotImplementedError(
            "getPciBridgeAddr() not implemented for windows")

    def getPciParentAddr(self, devAddr):
        devAddr = mlxfwreset_utils.addDomainToAddress(devAddr)
        cmd = '%s -PP -s %s' % (self.lspciPath, devAddr)
        (rc, out, _) = cmdExec(cmd)
        if rc != 0 or not out.strip():
            logger.debug("rp_pio_dpc: lspci -PP failed for %s (rc=%s)" % (devAddr, rc))
            return None
        path_part = out.strip().split()[0]
        parts = path_part.split('/')
        if len(parts) < 2:
            logger.debug("rp_pio_dpc: no parent in lspci path '%s' for %s" % (path_part, devAddr))
            return None
        domain = mlxfwreset_utils.getDomain(devAddr)
        parent = mlxfwreset_utils.addDomainToAddress(parts[-2], domain)
        logger.debug("rp_pio_dpc: parent of %s is %s (lspci -PP)" % (devAddr, parent))
        return parent

    def getPciECapAddr(self, bridgeDev):
        raise NotImplementedError(
            "getPciECapAddr() not implemented for windows")

    def savePCIConfigurationSpace(self, devAddr, pci_device):
        raise NotImplementedError(
            "savePCIConfigurationSpace() not implemented for windows")

    def loadPCIConfigurationSpace(self, devAddr, pci_device, full=True):
        raise NotImplementedError(
            "loadPCIConfigurationSpace() not implemented for windows")


class MlnxPciOpFactory(object):
    def getPciOpObj(self, dbdf):
        operatingSystem = platform.system()
        if operatingSystem == "Linux":
            return MlnxPciOpLinux()

        elif operatingSystem == "FreeBSD":
            return MlnxPciOpFreeBSD()
        elif operatingSystem == "Windows":
            return MlnxPciOpWindows()
        else:
            raise RuntimeError("Unsupported OS: %s" % operatingSystem)


def CloseAndMstRestart(lspci_valdation=True):
    # We close MstDevObj to allow a clean operation of mst restart
    MstDevObj.close()
    for MstDevObjSD in MstDevObjsSD:
        MstDevObjSD.close()

    if SkipMstRestart == False and platform.system() == "Linux" and not IS_MSTFLINT:
        printAndFlush("-I- %-40s-" % ("Restarting MST"), endChar="")
        if mstRestart(lspci_valdation) == 0:
            printAndFlush("Done")
        else:
            printAndFlush("Skipped")

######################################################################
# Description:  Perform mst restart
# OS Support :  Linux.
######################################################################


def mstRestart(lspci_valdation):
    global MstFlags
    if platform.system() == "FreeBSD" or platform.system() == "Windows":
        return 1
    # poll till module ref count is zero before restarting
    cmd = "lsmod"
    logger.debug('Execute {0}'.format(cmd))
    for _ in range(0, 30):
        (rc, stdout, _) = cmdExec(cmd)
        if rc != 0:
            raise WarningException(
                "Failed to get the status of the mst module, please restart MST manually")
        matchedLines = [line for line in stdout.split(
            '\n') if "mst_pciconf" in line]
        logger.debug('matchedLines = {0}'.format(matchedLines))
        if len(matchedLines) == 0:
            return 1
        if matchedLines[0].split()[-1] == '0':
            break
        else:
            time.sleep(2)

    if lspci_valdation is True:
        cmd = "lspci -s %s" % DevDBDF
        logger.debug('Execute {0}'.format(cmd))
        foundBus = False
        rc = 0
        for _ in range(0, 30):
            (rc, stdout, _) = cmdExec(cmd)
            if rc == 0 and stdout != "":
                foundBus = True
                break
            else:
                time.sleep(2)
        if rc != 0:
            raise WarningException(
                "Failed to run lspci command, please restart MST manually")
        if not foundBus:
            raise RuntimeError("The device is not appearing in lspci output!")

    ignore_signals()
    cmd = "mst restart %s" % MstFlags
    logger.debug('Execute {0}'.format(cmd))
    (rc, stdout, stderr) = cmdExec(cmd)
    if rc != 0:
        logger.debug('stdout:\n{0}\nstderr:\n{1}'.format(stdout, stderr))
        raise WarningException(
            "Failed to restart MST, please restart MST manually")
    set_signal_handler()
    return 0

######################################################################
# Description:  Get Device ID / Device Rev-ID
# OS Support :  Linux/Windows.
######################################################################


def getDevidFromDevice(device):
    return mcraRead(device, DEVID_ADDR[0], DEVID_ADDR[1], DEVID_ADDR[2])


######################################################################
# Description:  Check if the device is a fwctl device
# OS Support :  Linux
######################################################################

def is_fwctl_device(device):
    '''Check if the device is a fwctl device (e.g. "fwctl0" or "/dev/fwctl/fwctl0").
    fwctl exposes register access only - no CR-space (except the HW-id address,
    which mtcr serves from the id it cached when the device was opened) and no ICMD.'''
    return "fwctl" in device

######################################################################
# Description:  Check if device is supported
# OS Support :  Linux/Windows.
######################################################################


def isDevSupp(device):
    logger.info('isDevSupp() called. Inputs : device = {0}'.format(device))
    try:
        devid = getDevidFromDevice(device)
        logger.debug('devid = {0:x}'.format(devid))
    except Exception as e:
        raise RuntimeError("Failed to Identify Device: %s, %s" %
                           (device, str(e)))

    devDict = getDeviceDict(devid)
    if devDict["name"] in SUPP_DEVICES:
        return devid
    else:
        raise RuntimeError("Unsupported Device: %s (%s)" %
                           (device, devDict["name"]))

######################################################################
# Description: Check if device is a switch
# OS Support : Linux/Windows
######################################################################


def isSwitchDevice(device):
    try:
        devid = getDevidFromDevice(device)
        logger.debug('devid = {0:x}'.format(devid))
    except Exception as e:
        raise RuntimeError("Failed to Identify Device: %s, %s" %
                           (device, str(e)))
    devDict = getDeviceDict(devid)
    if devDict["name"] in SUPP_SWITCH_DEVICES:
        return True
    return False


######################################################################
# Description: Get PCI Module Path
# OS Support : Linux
######################################################################


def getPciModulePath():
    global pciModuleName
    get_ko_path_cmd = "modinfo -n %s" % pciModuleName
    (rc, out, err) = cmdExec(get_ko_path_cmd)
    if rc != 0:
        return (False, "Failed to locate %s path using 'modinfo -n %s', output: %s, error: %s"
                % (pciModuleName, pciModuleName, out, err))
    return (True, out.strip())

######################################################################
# Description: Run PPC Pci Reset Module
# OS Support: Linux
#####################################################################


def runPPCPciResetModule(path, busIds):
    busIdStr = ",".join(busIds)
    cmd = "insmod %s pci_dev=%s" % (path, busIdStr)
    logger.debug(cmd)
    (rc, out, err) = cmdExec(cmd)
    # check if failure is related to SELinux
    if rc != 0 and "Permission denied" in err:
        chconCmd = "chcon -t modules_object_t %s" % path
        (rc, out, err) = cmdExec(chconCmd)
        if rc != 0:
            return (False, err)
        (rc, out, err) = cmdExec(cmd)
    # The module resets the PCI while it loads, so a failed reset fails insmod and leaves the module unloaded.
    if rc != 0:
        logger.debug("insmod failed, rc=%d: %s" % (rc, err))
        return (False, err)
    return (True, "")

######################################################################
# Description: reset PCI of a certain device for PPC setup (special flow)
# OS Support : Linux
######################################################################


def resetPciAddrPPC(busIds):

    logger.debug('resetPciAddrPPC() called. input is {0}'.format(busIds))

    # check supported system
    if platform.system() != "Linux":
        raise RuntimeError(
            "Unsupported OS(%s) for PPC reset flow" % (platform.system()))

    if isModuleLoaded("mst_ppc_pci_reset"):
        logger.debug('Unload the module "mst_ppc_pci_reset"')
        cmd = "rmmod mst_ppc_pci_reset"
        logger.debug(cmd)
        (rc, out, _) = cmdExec(cmd)
    if isModuleLoaded("mst_ppc_pci_reset"):
        raise RuntimeError(
            "Failed to unload mst_ppc_pci_reset module. please unload it manually and try again.")

    logger.debug('Load the module "mst_ppc_pci_reset"')
    (foundModule, path) = getPciModulePath()
    if not foundModule:
        # path holds the reason the module was not found.
        raise RuntimeError(path)
    (res, err) = runPPCPciResetModule(path, busIds)
    if not res:
        raise RuntimeError(
            "Failed to load the pci reset module or to reset the PCI, see dmesg for the reason: %s" % err.strip())

    logger.debug('Unload the module "mst_ppc_pci_reset"')
    cmd = "rmmod mst_ppc_pci_reset"
    logger.debug(cmd)
    (rc, out, err) = cmdExec(cmd)
    if rc != 0:
        raise RuntimeError(
            "Failed to unload pci reset module: %s please unload the module manually" % err)


######################################################################
# Description:  reset PCI of a certain device for Windows setup (special flow)
# OS Support : Windows
######################################################################

def resetPciAddrWindows(dbdf_list):
    global MstDevObj
    MstDevObj.mHcaReset(dbdf_list)
    return

######################################################################
# Description:  reset PCI of a certain device for Linux/FBSD setup
# OS Support : Linux, FreeBSD
######################################################################


def disablePci(bridgeDev, capAddr):
    logger.debug('disablePci() called')

    disableAddr = capAddr + 0x10
    width = "L"
    oldCapDw = PciOpsObj.read(bridgeDev, disableAddr, width)
    # turn on Link Disable bit
    logger.debug('Disable PCI bridge {0} Link Control Register address {1:x}'.format(
        bridgeDev, disableAddr))
    newCapDw = oldCapDw | 0x10
    logger.debug('old value: {0:x}; new value: {1:x}'.format(
        oldCapDw, newCapDw))
    PciOpsObj.write(bridgeDev, disableAddr, newCapDw, width)

    return (bridgeDev, disableAddr, oldCapDw, width)


def enablePci(bridgeDev, disableAddr, oldCapDw, width):
    logger.debug('enablePci() called')
    PciOpsObj.write(bridgeDev, disableAddr, oldCapDw, width)


######################################################################
# Description:  verify if devices are functional
# need to check if device is functional since disablePci followed by Enable Pci might change the state of some of the device's physical functions and keep its pci config space invalidated
# OS Support : Linux, FreeBSD, Windows
######################################################################

def verifyDeviceIsFunctional(pciDev):
    vendor_id = PciOpsObj.read(pciDev, 0, "W")  # Read 16-bit word at offset 0
    device_id = PciOpsObj.read(pciDev, 2, "W")  # Read 16-bit word at offset 2
    if vendor_id == 0xffff and device_id == 0xffff:
        logger.warning("PCI device {0} not functional".format(pciDev))


######################################################################
# Description:  print pci config space, for debug purposes
# OS Support : Linux, FreeBSD, Windows
######################################################################

def printPciConfigSpace(pciList):
    print("--------------------------------")
    print("------- PCI config space -------")
    for pciDev in pciList:
        lspci_cmd = "lspci -s {0} -xxx".format(pciDev)
        (rc, lspci_out, lspci_err) = cmdExec(lspci_cmd)
        if rc == 0:
            print("PCI config space for {0}:\n{1}".format(pciDev, lspci_out))
        else:
            print("Failed to get PCI config for {0}: {1}".format(pciDev, lspci_err))
    print("--------------------------------\n\n")

######################################################################
# Description:  reset PCI of a certain device
# OS Support : Linux, FreeBSD, Windows
######################################################################


def resetPciAddr(device, devicesSD, driverObj, cmdLineArgs):

    isPPC = "ppc64" in platform.machine()
    isWindows = platform.system() == "Windows"

    global hotplug_enabled
    hotplug_enabled = False

    busId = DevDBDF
    root_pci_devices_by_dbdf = {}

    # Determine the pci-device to poll (first Mellanox device in the pci tree)
    if isWindows is False:

        pci_devices_to_poll_devid = []
        root_pci_devices = []

        if is_in_internal_host():  # Bluefied (NIC only reset)
            pci_device_bridge1 = PciOpsObj.getPciBridgeAddr(DevDBDF)
            pci_device_bridge2 = PciOpsObj.getPciBridgeAddr(pci_device_bridge1)
            pci_device_bridge3 = PciOpsObj.getPciBridgeAddr(pci_device_bridge2)

            pci_devices_to_poll_devid.append(pci_device_bridge3)
            root_pci_device = PCIDeviceFactory().get(pci_device_bridge3, mlxpci_log_level())
            root_pci_devices.append(root_pci_device)
            if not isPPC:
                root_pci_devices_by_dbdf[DevDBDF] = root_pci_device
                for dev in devicesSD:
                    logger.debug('In internal host: Detected BF Socket Direct device')
                    dbdf = mlxfwreset_utils.getDevDBDF(dev, logger)
                    pci_device_bridge1 = PciOpsObj.getPciBridgeAddr(dbdf)
                    pci_device_bridge2 = PciOpsObj.getPciBridgeAddr(pci_device_bridge1)
                    pci_device_bridge3 = PciOpsObj.getPciBridgeAddr(pci_device_bridge2)

                    pci_devices_to_poll_devid.append(pci_device_bridge3)
                    root_pci_device = PCIDeviceFactory().get(pci_device_bridge3, mlxpci_log_level())
                    root_pci_devices_by_dbdf[dbdf] = root_pci_device
        else:
            for dev in [device] + devicesSD:
                dbdf = mlxfwreset_utils.getDevDBDF(dev, logger)
                pci_devices_to_poll_devid.append(dbdf)

                if not isPPC:  # PPC can run on VM (no PCI bridge device)
                    pci_device_bridge = PciOpsObj.getPciBridgeAddr(dbdf)
                    root_pci_device = PCIDeviceFactory().get(pci_device_bridge, mlxpci_log_level())
                    root_pci_devices.append(root_pci_device)
                    root_pci_devices_by_dbdf[dbdf] = root_pci_device

        for pci_device_to_poll_devid in pci_devices_to_poll_devid:
            logger.info('pci_device_to_poll_devid={0}'.format(
                pci_device_to_poll_devid))
        if not isPPC:
            for root_pci_device in root_pci_devices:
                logger.info('root_pci_device={0}'.format(root_pci_device.dbdf))

    busIdsSD = []
    devListsSD = []
    # relevant for ppc(p7) TODO check power8/9 shouldn't use mst-save/load
    if isWindows is False:
        logger.info('Save PCI Configuration space ...')

        # Get all devices that you want to save/load pci configuration
        devList = PciOpsObj.getMFDeviceList(busId)
        logger.debug('devList is {0}'.format(devList))
        # for each PF/VF save its configuration space
        pci_device_dict = {}
        for pciDev in devList:
            pci_device_object = PCIDeviceFactory().get(pciDev, mlxpci_log_level())
            pci_device_dict[pciDev] = pci_device_object
            PciOpsObj.savePCIConfigurationSpace(pciDev, pci_device_object)

            # getMFDeviceList() may return sibling functions on the same root port.
            # Map each returned PCI device to the root-port object collected for the
            # requested device so restore decisions can be made per PCI device later.
            if not isPPC:
                root_pci_devices_by_dbdf[pciDev] = root_pci_devices_by_dbdf[busId]
        # Socket Direct - save all buses and PCI configuration for all "other" devices in SD
        for deviceSD in devicesSD:
            busIdSD = mlxfwreset_utils.getDevDBDF(deviceSD, logger)
            busIdsSD.append(busIdSD)
            busIdSD_list = PciOpsObj.getMFDeviceList(busIdSD)
            logger.debug('Socket Direct List is {0}'.format(busIdSD_list))
            logger.debug("Saving socket direct list ...")
            for pciDev in busIdSD_list:
                pci_device_object = PCIDeviceFactory().get(pciDev, mlxpci_log_level())
                pci_device_dict[pciDev] = pci_device_object
                PciOpsObj.savePCIConfigurationSpace(pciDev, pci_device_object)

                # getMFDeviceList() may return sibling functions on the same root port.
                # Map each returned PCI device to the root-port object collected for this
                # Socket Direct device so restore decisions can be made per PCI device later.
                if not isPPC:
                    root_pci_devices_by_dbdf[pciDev] = root_pci_devices_by_dbdf[busIdSD]
            devListsSD += busIdSD_list

    logger.debug('root_pci_devices_by_dbdf: {0}'.format(root_pci_devices_by_dbdf))

    # calculate bridge devices to reset and capaddr - we do it before the critical time
    if not isWindows and not isPPC:
        bridgeDevs = []
        for busId in [busId] + busIdsSD:
            bridgeDev = PciOpsObj.getPciBridgeAddr(busId)
            # Link Control Register : PCI_EXPRESS_CAP_OFFS + 0x10
            capAddr = PciOpsObj.getPciECapAddr(bridgeDev)

            bridgeDevs.append((bridgeDev, capAddr))

    if SkipMultihostSync or not CmdifObj.isMultiHostSyncSupported():
        stopDriver(driverObj)
    else:
        # Isolated Smart-NIC support
        try:
            cmd = 'echo 0xde31001 > /sys/bus/platform/drivers/mlx-bootctl/fw_reset'
            rc, _, _ = cmdExec(cmd)
            if rc == 0:
                logger.debug(
                    'GPIO signal was sent from Smart-NIC integrated ARM')
                # For debug: if signal sent ok, out should be 0x4:
                # cmd = 'mcra <dbdf> 0xf3404'
                # rc, out, _ = cmdExec(cmd)
                # logger.debug("read val of yu.gpio.gpios_bits.gpio_internal.datain = " + str(out))
            else:
                raise Exception
        except BaseException:
            logger.debug(
                'Not inside Smart-NIC integrated ARM or command is not supported in FW')
        stopDriverSync(driverObj)

    logger.debug('start critical time (driver is unloaded)')

    # Sample the uptime as late as possible (last chance before the mst device is
    # closed) so the "before" value is as close as possible to the actual PCI reset
    logger.debug('UpdateUptimeBeforeReset')
    FWResetStatusChecker.UpdateUptimeBeforeReset()

    # Close the mst device because the file handler is about to be removed
    # In windows we use the mstdevice to execute the reset pci
    if isWindows is False:
        MstDevObj.close()
        for MstDevObjSD in MstDevObjsSD:
            MstDevObjSD.close()
        logger.debug('finished to close mst device')

    printAndFlush("-I- %-40s-" % ("Resetting PCI"), endChar="")

    ignore_signals()
    try:
        if isWindows:
            dbdf_list = []
            for deviceSD in devicesSD:
                dbdf = mlxfwreset_utils.getDevDBDF(deviceSD, logger)
                dbdf.encode("utf-8")
                dbdf_list.append(dbdf)

            busId.encode("utf-8")
            dbdf_list.append(busId)

            resetPciAddrWindows(dbdf_list)
        elif isPPC:
            busIdsSD.append(busId)
            pfs = PciOpsObj.getAllBuses(busIdsSD)
            resetPciAddrPPC(pfs)
        else:
            info = []

            # Disable
            logger.debug('[Timing Test] PCI Disable')
            for bridgeDev, capAddr in bridgeDevs:
                info.append(disablePci(bridgeDev, capAddr))

            # Sleep
            logger.debug('sleeping... ({0} sec)'.format(
                cmdLineArgs.pci_link_downtime))
            time.sleep(cmdLineArgs.pci_link_downtime)

            # Enable
            if not is_in_internal_host():
                logger.debug('[Timing Test] PCI Enable')
                for info_ii in info:
                    enablePci(*info_ii)

    except Exception as e:
        raise RuntimeError(
            "Failed To reset PCI(Driver starting will be skipped). %s" % str(e))

    if isWindows is False:

        logger.debug(
            'WaitForDevice: in case of OS remove/rescan -> wait for pci-device to be part of pci-tree')
        for pciDevList in [devList] + [devListsSD]:
            for pciDev in pciDevList:
                PciOpsObj.waitForDevice(pciDev)

        # Poll DLL Link Active (required to support AMD - RM #1599465)
        for root_pci_device in root_pci_devices:
            # in BlueField's internal host (ARM) the root-port will
            if not isPPC and not is_in_internal_host() and root_pci_device.dll_link_active_reporting_capable:
                # sec                                                                        # return a valid response (blocking) or 0xffff0001 when
                MAX_WAIT_TIME = 2
                # it's not ready (depending on its configuration)
                poll_start_time = time.time()
                for _ in range(1000 * MAX_WAIT_TIME):
                    if root_pci_device.dll_link_active == 1:
                        poll_end_time = (time.time() - poll_start_time) * 1000
                        logger.debug(
                            'DLL link active is ready after {0} msec'.format(poll_end_time))
                        break
                    time.sleep(0.001)
                else:
                    print(
                        "\n-W- DLL link is not active (PCI device {0})".format(root_pci_device.dbdf))

        # According to PCI spec: Software must wait at least 100 ms after link training completes before sending configuration requests (Issue 4835753)
        time.sleep(0.1)

        # Wait for FW (Iron) - Read devid
        MAX_WAIT_TIME = 2  # sec
        poll_start_time = time.time()
        for pci_device_to_poll_devid in pci_devices_to_poll_devid:
            for _ in range(1000 * MAX_WAIT_TIME):
                # device-id (0x2.W)
                if PciOpsObj.read(pci_device_to_poll_devid, 0) >> 16 != 0xffff:
                    iron_end_time = (time.time() - poll_start_time) * 1000
                    logger.debug(
                        'IRON is ready after {0} msec'.format(iron_end_time))
                    break
                time.sleep(0.001)
            else:
                print("\n-W- FW is not ready")

        # Restore PCI configuration
        #############################
        logger.debug('Restore PCI configuration')
        if isPPC:
            logger.debug(
                'PPC : indication for re-enumeration by MSE bit on each PCI device')
            for pciDev in devList + devListsSD:
                verifyDeviceIsFunctional(pciDev)
                pci_device_object = pci_device_dict[pciDev]
                command_reg = PciOpsObj.read(pciDev, COMMAND_ADDR, "W")
                logger.debug('command_reg for [{0}]is {1:x}.'.format(
                    pciDev, command_reg))
                # command_reg[MSE] - Indication for re-enumeration (OS rescan)
                if (command_reg & 0x2) == 0:
                    PciOpsObj.loadPCIConfigurationSpace(
                        pciDev, pci_device_object, full=True)
                else:
                    PciOpsObj.loadPCIConfigurationSpace(
                        pciDev, pci_device_object, full=False)
        else:
            logger.debug(
                'Indication for re-enumeration is by HotPlug on bridge')
            for pciDev in devList + devListsSD:
                logger.debug("checking if to restore PCI configuration for device {0}".format(pciDev))
                verifyDeviceIsFunctional(pciDev)
                root_pci_device = root_pci_devices_by_dbdf[pciDev]
                pci_hotplug_enabled = root_pci_device.hotplug_capable and root_pci_device.hotplug_interrupt_enable
                to_restore_pci_conf = not pci_hotplug_enabled

                hotplug_enabled = hotplug_enabled or pci_hotplug_enabled

                logger.debug('{0} (root port of {1}):hotplug_capable={2}'.format(
                    root_pci_device.dbdf, pciDev, root_pci_device.hotplug_capable))
                logger.debug('{0} (root port of {1}):hotplug_interrupt_enable={2}'.format(
                    root_pci_device.dbdf, pciDev, root_pci_device.hotplug_interrupt_enable))
                logger.debug('{0} (root port of {1}):to_restore_pci_conf={2}'.format(
                    root_pci_device.dbdf, pciDev, to_restore_pci_conf))
                pci_device_object = pci_device_dict[pciDev]
                if to_restore_pci_conf:
                    PciOpsObj.loadPCIConfigurationSpace(
                        pciDev, pci_device_object, full=True)
                else:  # os re-enumeration
                    PciOpsObj.loadPCIConfigurationSpace(
                        pciDev, pci_device_object, full=False)

    # Need to re-open the file handler because PCI tree is updated (OS remove/rescan)
    if isWindows is False:
        try:
            MstDevObj.open()
        except Exception as e:
            time.sleep(2)
            MstDevObj.open()
        try:
            for MstDevObjSD in MstDevObjsSD:
                MstDevObjSD.open()
        except Exception as e:
            time.sleep(2)
            for MstDevObjSD in MstDevObjsSD:
                MstDevObjSD.open()

    set_signal_handler()

    printAndFlush("Done")


def is_mellanox_device(devAddr):
    try:
        return PciOpsObj.isMellanoxDevice(devAddr)
    except NotImplementedError:  # Windows
        return False


def is_pci_bridge_is_mellanox_device(devAddr):
    try:
        pci_bridge_device = PciOpsObj.getPciBridgeAddr(devAddr)
        return is_mellanox_device(pci_bridge_device)
    except NoPciBridgeException:
        return False


def send_reset_cmd_to_pcie_switch_devices(reset_level, reset_type, reset_sync):
    #
    # We are going to send MFRL request for all the PCIE switch devices on the host.
    #
    logger.debug('Sending MFRL register to reset only the ARM side (PCIE_SWITCH_REBOOT)')
    # Discover all PCIE switch devices.
    peripherals = MlnxPeripheralComponents(logger)
    for pci_device in peripherals.pci_devices:
        logger.debug("Creating regaccess obj for device %s" % pci_device.get_alias())
        pci_device_mst = mtcr.MstDevice(pci_device.get_alias())
        pci_device_reg_access = regaccess.RegAccess(pci_device_mst)
        if is_pcie_switch_device(pci_device.get_cfg_did(), pci_device_reg_access):
            # Create MFRL for each PCIE switch device.
            logger.debug("Creating MFRL for device %s" % pci_device.get_alias())
            mfrl = CmdRegMfrl(pci_device_reg_access, logger)
            # Send MFRL reset.
            printAndFlush("-I- %-40s-" %
                          ("Sending Reset Command To Fw"), endChar="")
            logger.debug('[Timing Test] MFRL')
            mfrl.send(reset_level, reset_type, 0, ResetReqMethod.LINK_DISABLE)
            printAndFlush("Done")


def reboot_flow_pcie_switch_devices(reset_level, reset_type, reset_sync):
    #
    # First, we are going to send MFRL request for all the PCIE switch devices on the host
    # Then we are going to reboot the PCIE switch devices on the host.
    #
    send_reset_cmd_to_pcie_switch_devices(reset_level, reset_type, reset_sync)
    rebootMachine()


def send_reset_cmd_to_fw(mfrl, reset_level, reset_type, reset_sync, pci_reset_request_method):
    try:
        printAndFlush("-I- %-40s-" %
                      ("Sending Reset Command To Fw"), endChar="")
        logger.debug('[Timing Test] MFRL')
        mfrl.send(reset_level, reset_type, reset_sync, pci_reset_request_method)
        printAndFlush("Done")

    except Exception as e:
        raise e


def is_upstream_port_type(reg_access_obj, devDict, pcie_index_arg):
    res = False
    port_type = PCI_EXPRESS_PORT_TYPE_UNKNOWN
    try:
        port_type = reg_access_obj.sendMPEIN(depth=0, pcie_index=pcie_index_arg, node=0)
    except regaccess.RegAccException as e:
        logger.warning('is_upstream_port_type: Failed to send MPEIN: {0}'.format(e))
    except Exception as e:
        raise RuntimeError('is_upstream_port_type: Failed to send MPEIN: {0}'.format(e))
    if port_type == PCI_EXPRESS_UPSTREAM_PORT:
        res = True
        if devDict['name'] in BLUEFIELD_DEVICES and platform.system() == "Linux" and is_in_internal_host(logger):
            res = False
    logger.debug('is_upstream_port_type: device {0} with pcie index {1} is{2} a pcie switch device'.format(devDict['name'], pcie_index_arg, '' if res else ' NOT'))
    return res


def is_pcie_switch_device(devid, reg_access_obj=None):
    res = False
    try:
        devDict = getDeviceDict(devid)
    except Exception as e:
        logger.info('is_pcie_switch_device: Failed to get device dict: {0}'.format(e))
        return res
    logger.debug("devDict['name']: {0}".format(devDict['name']))
    if devDict['name'] in PCIE_SWITCH_DEVICES_ALL:
        reg_access_obj = RegAccessObj if reg_access_obj is None else reg_access_obj
        logger.debug('is_pcie_switch_device: checking port type for device {0} with pcie index 0'.format(devDict['name']))
        res = is_upstream_port_type(reg_access_obj, devDict, pcie_index_arg=0)
        if res is False:  # Socket direct use case: if prime device is not a PCI Switch, check its Aux if it exists
            try:
                requester_pcie_index = reg_access_obj.sendMPQD(depth=0, node=0, DPNv=1)
                res = is_upstream_port_type(reg_access_obj, devDict, pcie_index_arg=requester_pcie_index)
            except regaccess.RegAccException as e:
                logger.warning('is_pcie_switch_device: Failed to send MPIR and/or MPQD: {0}'.format(e))

    logger.debug('is_pcie_switch_device: device {0} is{1} a pcie switch device'.format(devDict['name'], '' if res else ' NOT'))
    return res


def assert_supported_psid(devid, mfrl, mroq, tool_owner_support, command):
    if devid in UNSUPPORTED_PSIDS_PER_DEV_ID:
        psid = RegAccessObj.getPSID()
        logger.debug("{0} devid with PSID: {1}".format(devid, psid))
        if psid in UNSUPPORTED_PSIDS_PER_DEV_ID[devid]:
            logger.debug("Device {0} with PSID {1} (CX7 canoe)".format(getDeviceDict(devid)['name'], psid))
            mfrl.disable_unsupported_reset_levels()
            mroq.disable_all_syncs()

######################################################################
# Description: Send MFRL to FW in Multihost setup
######################################################################


def sendResetToFWSync(mfrl, reset_level, reset_type, reset_sync, pci_reset_request_method):
    status = CmdifObj.multiHostSyncStatus()
    if (status.state == SYNC_STATE_GET_READY and
        status.sync_type != SYNC_TYPE_FW_RESET) or\
            status.state == SYNC_STATE_GO:
        raise RuntimeError(
            "The fsm register is busy, run \"%s -d <device> reset_fsm_register\" to reset the register." % PROG)
    elif status.state == SYNC_STATE_IDLE:  # First Host arrived
        logger.debug('[Timing Test] MH SYNC send GET_READY (first host)')
        CmdifObj.multiHostSync(SYNC_STATE_GET_READY, SYNC_TYPE_FW_RESET, 0x1)
        # WA: send again because in single host case the firmware will wait for a second call (fw bug ??)
        CmdifObj.multiHostSync(SYNC_STATE_GET_READY, SYNC_TYPE_FW_RESET)
        logger.info('send SYNC_STATE_GET_READY command')

        try:
            send_reset_cmd_to_fw(mfrl, reset_level, reset_type, reset_sync, pci_reset_request_method)
        except CmdNotSupported:
            CmdifObj.multiHostSync(SYNC_STATE_IDLE, SYNC_TYPE_FW_RESET)
            raise RuntimeError("Command is not supported")
        except Exception as e:
            CmdifObj.multiHostSync(SYNC_STATE_IDLE, SYNC_TYPE_FW_RESET)
            raise e

        # Socket Direct - send SYNC_STATE_GET_READY for all other devices in SD
        for CmdifObjSD in CmdifObjsSD:
            CmdifObjSD.multiHostSync(SYNC_STATE_GET_READY, SYNC_TYPE_FW_RESET)
            logger.info('send SYNC_STATE_GET_READY command (SD)')

    # TODO (update after GA) and status.sync_type == SYNC_TYPE_FW_RESET
    elif status.state == SYNC_STATE_GET_READY:
        logger.debug('[Timing Test] MH SYNC send GET_READY')
        CmdifObj.multiHostSync(SYNC_STATE_GET_READY, SYNC_TYPE_FW_RESET)
        logger.info('send SYNC_STATE_GET_READY command')

        # Socket Direct - send SYNC_STATE_GET_READY for all other devices in SD - to support MH device that connected as socket direct (4 'devices' on 2 servers)
        for CmdifObjSD in CmdifObjsSD:
            CmdifObjSD.multiHostSync(SYNC_STATE_GET_READY, SYNC_TYPE_FW_RESET)
            logger.info('send SYNC_STATE_GET_READY command')

    # TODO (update after GA) else: reset_fsm_register


######################################################################
# Description: Stop Driver
######################################################################
def stopDriver(driverObj):
    if driverObj.getDriverStatus() == MlnxDriver.DRIVER_LOADED:
        printAndFlush("-I- %-40s-" % ("Stopping Driver"), endChar="")
        try:
            driverObj.driverStop()
            logger.debug('[Timing Test] Driver unbind')
        except Exception as e:
            # try again, that will prevent problems in multihost
            time.sleep(1)
            driverObj.driverStop()
        printAndFlush("Done")

######################################################################
# Description: Stop Driver in Multihost setup
######################################################################


def stopDriverSync(driverObj):

    def reloadDriver(driverObj):
        if driverObj.getDriverStatus() == MlnxDriver.DRIVER_LOADED:
            try:
                driverObj.driverStart()
                msg = " (driver was reloaded)"
            except Exception as e:
                msg = " (driver failed to reload: %s)" % str(e)
            return msg
        else:
            return ""

    status = CmdifObj.multiHostSyncStatus()
    timestamp = time.time()
    print_waiting_msg = True
    while (status.state == SYNC_STATE_GET_READY and
           status.sync_type == SYNC_TYPE_FW_RESET):
        status = CmdifObj.multiHostSyncStatus()
        diffTime = time.time() - timestamp
        if diffTime > 180:
            raise RuntimeError("fsm sync timed out")
        if print_waiting_msg and diffTime > 2:
            print(
                "Waiting for %s to run on all other hosts, press 'ctrl+c' to abort" % PROG)
            print_waiting_msg = False
        time.sleep(0.01)

    logger.debug('[Timing Test] MH SYNC state is GO')
    if status.state != SYNC_STATE_GO or status.sync_type != SYNC_TYPE_FW_RESET:
        raise RuntimeError(
            "Operation failed, the fsm register state or type is not as expected")
    stopDriver(driverObj)

    logger.debug('[Timing Test] MH SYNC send GO')
    CmdifObj.multiHostSync(SYNC_STATE_GO, SYNC_TYPE_FW_RESET)
    # Socket Direct - send SYNC_STATE_GO for all other devices in SD
    for CmdifObjSD in CmdifObjsSD:
        CmdifObjSD.multiHostSync(SYNC_STATE_GO, SYNC_TYPE_FW_RESET)

    status = CmdifObj.multiHostSyncStatus()
    timestamp = time.time()
    print_waiting_msg = True
    while status.host_ready != 0x0:
        status = CmdifObj.multiHostSyncStatus()
        if status.sync_type != SYNC_TYPE_FW_RESET or status.state != SYNC_STATE_GO:
            errmsg = "Operation failed, the fsm register state or type is not as expected"
            msg = reloadDriver(driverObj)
            raise RuntimeError(errmsg + msg)

        diffTime = time.time() - timestamp
        if diffTime > 180:
            errmsg = "fsm sync timed out"
            msg = reloadDriver(driverObj)
            raise RuntimeError(errmsg + msg)
        if print_waiting_msg and diffTime > 2:
            print("Synchronizing with other hosts...")
            print_waiting_msg = False
        time.sleep(0.01)

    logger.debug('[Timing Test] MH SYNC done')

    if status.sync_type != SYNC_TYPE_FW_RESET or status.state != SYNC_STATE_GO:
        # Roei
        errmsg = "Operation failed, the fsm register state or type is not as expected"
        msg = reloadDriver(driverObj)
        raise RuntimeError(errmsg + msg)
        # raise RuntimeError("Operation failed, the fsm register state or type is not as expected")

######################################################################
# Description: Driver restart (link/managment up/down flow) w/wo PCI RESET
# OS Support : Linux
######################################################################


def sendPcnr(regAccess, port_num):
    try:
        logger.debug("Sending PCNR...")
        regAccess.sendPcnr(1, port_num)
        logger.debug("Sending PCNR - Done")
    except Exception as e:
        # port doesn't exist / old FW version, burn FW with allow_pcnr (ini file)
        logger.debug('Failed to send pcnr. {0}'.format(e))
        raise PcnrError


######################################################################
# Description: Check if driver stop is required
# OS Support : All
######################################################################

def driverStopRequiredForHotReset(device):
    res = (is_bluefield is False) or isBluefieldNicMode(device)
    return res


def resetFlow(device, reset_level, reset_type, reset_sync, pci_reset_request_method, cmdLineArgs, mfrl):
    global PciOpsObj
    logger.info('resetFlow() called')

    all_devices = [device] + devicesSD

    # A temporary solution to get the pci-device-id (required for SmartNic)
    # This solution is not good when the user insert device in PCI address format (-d xx:xx.x)
    pci_device_id = None
    if platform.system() == "Windows":
        if '_' in device_global:
            pci_device_id = int(device_global.split('_')[0][2:])

    skipDriverFinal = skipDriver or reset_level == CmdRegMfrl.WARM_REBOOT
    driverObj = MlnxDriverFactory().getDriverObj(
        logger, skipDriverFinal, all_devices, pci_device_id)

    try:
        # Check if device with PCIe switch (BL) is supported
        # Skip check on Windows OS (is_pci_bridge_is_mellanox_device is not implemented on Windows)
        if platform.system() != "Windows" and is_pci_bridge_is_mellanox_device(DevDBDF):
            if platform.system() != "Linux":
                raise RuntimeError(
                    "Resetting a device that contains a PCIe switch is supported only in Linux")
            if "ppc64" in platform.machine():
                raise RuntimeError(
                    "Resetting a device that contains a PCIe switch is not supported on PPC64")
        try:
            driverStat = driverObj.getDriverStatus()
        except DriverUnknownMode as e:
            print("-E- Failed to get the driver status: %s" % str(e))
            print(
                "-E- Please make sure the driver is down, and re-run the tool with --skip_driver")
            raise e

        if SkipMultihostSync or not CmdifObj.isMultiHostSyncSupported():
            send_reset_cmd_to_fw(mfrl, reset_level, reset_type, reset_sync, pci_reset_request_method)
        else:
            sendResetToFWSync(mfrl, reset_level, reset_type, reset_sync, pci_reset_request_method)

        try:
            if reset_sync is not SyncOwner.FW:
                # PCNR - Reduce link up time (from ~4 sec to ~1.5 sec)
                # port #0 (will fail if pcnr isn't supported by FW)
                sendPcnr(RegAccessObj, 0)
                # port #1 (will fail if HW has only one port)
                sendPcnr(RegAccessObj, 1)
        except PcnrError:
            pass

        # # Socket direct
        # for RegAccessSD in RegAccessObjsSD:
        #     try:
        #         sendPcnr(RegAccessSD, 0)  # port #0 (will fail if pcnr isn't supported by FW)
        #         sendPcnr(RegAccessSD, 1)  # port #1 (will fail if HW has only one port)
        #     except PcnrError:
        #         pass

        if reset_level == CmdRegMfrl.PCI_RESET:
            # reset PCI
            resetPciAddr(device, devicesSD, driverObj, cmdLineArgs)
        elif reset_level == CmdRegMfrl.WARM_REBOOT:
            if SkipMultihostSync or not CmdifObj.isMultiHostSyncSupported():
                stopDriver(driverObj)
            else:
                stopDriverSync(driverObj)
            rebootMachine()

        post_reset_flow(driverObj, device, driverStat)

        logger.debug('end critical time (start to load driver)')

    except Exception as e:
        reset_fsm_register()
        printAndFlush("Failed")
        raise e
    return

######################################################################
# Description: Warm reboot reset Flow
######################################################################


def rebootMachine():
    printAndFlush("-I- %-40s-" %
                  ("Sending reboot command to machine"), endChar="")
    if platform.system() == "Windows":
        cmd = "shutdown /r"
    else:
        cmd = "reboot"
    rc, _, _ = cmdExec(cmd)
    if rc == 0:
        printAndFlush("Done")
    else:
        printAndFlush("Failed")
        raise RuntimeError(
            "Failed to reboot machine please reboot machine manually")

######################################################################
# Description: Send MFRL (Warm Reboot) to every discovered Mellanox PCI
#              device on the host, ignoring per-device failures and
#              continuing to the next device, then reboot the machine.
######################################################################


def is_xen_dom0():
    # Xen dom0 has direct HW access and supports fwreset, so skip the VM check for it; "control_d" in /proc/xen/capabilities marks dom0 (empty on guests).
    try:
        with open("/proc/xen/capabilities") as capabilities:
            return "control_d" in capabilities.read()
    except (IOError, OSError) as e:
        logger.debug("Could not read /proc/xen/capabilities, assuming not Xen dom0: {0}".format(e))
        return False


def has_hypervisor_cpu_flag():
    # The CPUID hypervisor bit stays set when the hypervisor hides its vendor signature (e.g. QEMU kvm=off), and lscpu then omits "Hypervisor vendor".
    try:
        with open("/proc/cpuinfo") as cpuinfo:
            for line in cpuinfo:
                if line.startswith("flags"):
                    return "hypervisor" in line.split()
    except (IOError, OSError) as e:
        logger.debug("Could not read /proc/cpuinfo: {0}".format(e))
    return False


VM_DMI_MARKERS = ("qemu", "kvm", "vmware", "virtualbox")


def has_vm_dmi_marker():
    # Fallback for hosts without systemd-detect-virt: on arm64 there is no CPUID hypervisor bit, but the SMBIOS tables still name the hypervisor.
    for field in ("sys_vendor", "product_name"):
        path = "/sys/devices/virtual/dmi/id/{0}".format(field)
        try:
            with open(path, "rb") as dmi:
                value = dmi.read().decode("utf-8", "replace").strip().lower()
        except (IOError, OSError) as e:
            logger.debug("Could not read {0}: {1}".format(path, e))
            continue
        if any(marker in value for marker in VM_DMI_MARKERS):
            return True
    return False


VM_NOT_SUPPORTED_MSG = "The tool is not supported on virtual machines"


def is_virtual_machine(args):
    # Not implemented for FreeBSD and Windows
    if args.skip_vm_check is not False or platform.system() != "Linux" \
            or "ppc64" in platform.machine() or is_xen_dom0():
        return False
    # lscpu "Hypervisor vendor" and the cpuinfo flag come from CPUID, which only x86 has.
    rc_virt, virt, _ = cmdExec('systemd-detect-virt --vm')
    is_systemd_vm = rc_virt == 0
    rc, out, _ = cmdExec('lscpu')
    if rc == 0:
        has_hypervisor_vendor = "Hypervisor vendor" in out
    else:
        logger.debug(
            "Failed to execute 'lscpu' command rc = {0}".format(rc))
        has_hypervisor_vendor = False
    has_hypervisor_flag = has_hypervisor_cpu_flag()
    has_dmi_marker = has_vm_dmi_marker()
    logger.debug("VM check: systemd-detect-virt rc={0} '{1}', lscpu hypervisor vendor={2}, cpuinfo hypervisor flag={3}, DMI marker={4}".format(
        rc_virt, virt.strip(), has_hypervisor_vendor, has_hypervisor_flag, has_dmi_marker))
    return is_systemd_vm or has_hypervisor_vendor or has_hypervisor_flag or has_dmi_marker


def assert_not_vm(args, command):
    if command == "reset" and is_virtual_machine(args):
        raise RuntimeError(VM_NOT_SUPPORTED_MSG)


def reboot_all_flow(args):
    logger.debug('Sending MFRL register to all devices (reset --all flow)')
    AskUser("Continue with reset on all devices and reboot the machine", args.yes)
    peripherals = MlnxPeripheralComponents(logger)
    pci_devices = peripherals.pci_devices

    if not pci_devices:
        print("-E- No Mellanox PCI devices were discovered on the host. Skipping reboot.")
        return 1

    total = len(pci_devices)
    succeeded = 0
    failed = 0
    skipped = 0
    for pci_device in pci_devices:
        device_alias = pci_device.get_alias()
        try:
            isDevSupp(device_alias)
        except RuntimeError as e:
            logger.debug("Skipped sending MFRL to {0}: {1}".format(device_alias, e))
            skipped += 1
            continue
        printAndFlush("-I- %-55s " %
                      ("Sending MFRL to {0} ...".format(device_alias)), endChar="")
        try:
            pci_device_mst = mtcr.MstDevice(device_alias)
            pci_device_reg_access = regaccess.RegAccess(pci_device_mst)
            mfrl_local = CmdRegMfrl(pci_device_reg_access, logger)
            mfrl_local.send(CmdRegMfrl.WARM_REBOOT, CmdRegMfrl.FULL_CHIP,
                            SyncOwner.TOOL, ResetReqMethod.LINK_DISABLE)
            printAndFlush("Done")
            succeeded += 1
        except Exception as e:
            printAndFlush("Failed")
            logger.warning("Failed to send MFRL to {0}: {1}".format(device_alias, e))
            failed += 1
            continue

    print("")
    print("-I- Summary: discovered={0}, succeeded={1}, failed={2}, skipped={3}".format(total, succeeded, failed, skipped))

    if succeeded == 0:
        print("-E- MFRL was not successfully sent to any device. Skipping reboot.")
        return 1

    print("-I- Proceeding to reboot the machine.")
    rebootMachine()

######################################################################
# BF3 reset
######################################################################


def monitor_uptime(dtor_result):
    timeout_in_milliseconds = get_timeout_in_miliseconds(dtor_result, "DRIVER_UNLOAD_AND_RESET_TO")
    timeout = timeout_in_milliseconds / 1000
    start_time = time.time()

    logger.debug('DRIVER_UNLOAD_AND_RESET_TO (in seconds)= {0}'.format(timeout))
    logger.debug('Polling MGIR uptime field for reset status...')

    while time.time() - start_time < timeout:
        FWResetStatusChecker.UpdateUptimeAfterReset()
        if FWResetStatusChecker.GetStatus() != FirmwareResetStatusChecker.FirmwareResetStatusDone:
            time.sleep(0.1)
        else:
            break
    else:
        # If we reach here, the reset process failed
        raise Exception("BF reset flow timeout")

    logger.debug("BF reset flow completed successfully")  # If it's FirmwareResetStatusDone -> reset is done.

######################################################################
# Description:  execute sync 1 reset
######################################################################


def execute_driver_sync_reset(mfrl, reset_level, reset_type, pci_reset_request_method):
    logger.debug('UpdateUptimeBeforeReset')
    FWResetStatusChecker.UpdateUptimeBeforeReset()
    try:
        send_reset_cmd_to_fw(mfrl, reset_level, reset_type, SyncOwner.DRIVER, pci_reset_request_method)
    except regaccess.RegAccException as e:
        logger.debug('{0}'.format(e))
        error_msg = None
        try:
            reset_state = mfrl.get_reset_state()
            if reset_state in CmdRegMfrl.RESET_STATE_ERRORS:
                error_msg = CmdRegMfrl.RESET_STATE_ERRORS[reset_state]
        except Exception as err:
            logger.debug('failed to get reset state: {0}'.format(err))  # we'll continue to check MGIR uptime as best effort to verify the reset happened

        if error_msg:
            print("Failed")
            raise Exception(error_msg)

        logger.debug('UpdateUptimeAfterReset')
        FWResetStatusChecker.UpdateUptimeAfterReset()
        if FWResetStatusChecker.GetStatus() == FirmwareResetStatusChecker.FirmwareResetStatusFailed:
            exception_str = "MGIR.uptime check failed after MFRL failure: {}".format(str(e))
            raise Exception(exception_str)
        else:
            logger.debug("MFRL sync 1 worked although MFRL returned with error: {0}".format(e))
            printAndFlush("Done")
    else:
        # Adding a sleep for cases where reset didn't take place yet so MGIR.uptime wasn't reset yet
        time.sleep(1)
        logger.debug('UpdateUptimeAfterReset')
        FWResetStatusChecker.UpdateUptimeAfterReset()

        # When Hotplug is activated, resetting the device causes the bdf to change.
        # As a result, running lspci on the previously known bdf will not be successful due to the altered bdf.
        # Running mst restart is necessary to re-enumerate the mst devices.
        CloseAndMstRestart(lspci_valdation=False)

######################################################################
# Description:  execute sync 1 reset for BF
######################################################################


def execute_driver_sync_reset_bf(mfrl, reset_level, reset_type, pci_reset_request_method):
    logger.debug('UpdateUptimeBeforeReset')
    FWResetStatusChecker.UpdateUptimeBeforeReset()
    dtor_result = RegAccessObj.getDTOR()
    # The maximum reset time for HCA or BF2/3 in NIC mode is PCI_SYNC_UPDATE_TO + PCIE_TOGGLE_TO (probably 4 seconds)
    sync_reset_TO = get_timeout_in_miliseconds(dtor_result, "PCI_SYNC_UPDATE_TO")
    toggle_TO = get_timeout_in_miliseconds(dtor_result, "PCIE_TOGGLE_TO")

    try:
        mfrl_error = None
        error_msg = None
        send_reset_cmd_to_fw(mfrl, reset_level, reset_type, SyncOwner.DRIVER, pci_reset_request_method)

    except regaccess.RegAccException as e:
        logger.debug('{0}'.format(e))
        mfrl_error = str(e)

        # best effort to check if driver nack was sent and this is why sending mfrl failed
        reset_state = mfrl.get_reset_state()
        if reset_state in CmdRegMfrl.RESET_STATE_ERRORS:
            error_msg = CmdRegMfrl.RESET_STATE_ERRORS[reset_state]

    except Exception as e:
        raise e
    finally:
        if error_msg:
            print("Failed")
            raise Exception(error_msg)
        logger.debug('Sleeping for {0} seconds (before checking uptime)'.format((sync_reset_TO + toggle_TO) / 1000))
        time.sleep((sync_reset_TO + toggle_TO) / 1000)
        logger.debug('UpdateUptimeAfterReset')
        FWResetStatusChecker.UpdateUptimeAfterReset()
        if FWResetStatusChecker.GetStatus() == FirmwareResetStatusChecker.FirmwareResetStatusFailed:
            logger.debug('mfrl_error is {0}'.format(mfrl_error))
            if mfrl_error and "Method not supported" in mfrl_error:
                raise Exception(mfrl_error)
            monitor_uptime(dtor_result)
        elif mfrl_error:
            logger.debug("MFRL sync 1 worked although MFRL returned with error: {0}".format(mfrl_error))


def send_mrsi(mrsi):
    max_retries = 5
    retry_count = 0
    status = 0
    while retry_count < max_retries:
        try:
            status = mrsi.get_ecos(CmdRegMrsi.EMBEDDED_CPU_DEVICE)
        except Exception:
            retry_count += 1
        else:
            break  # If the function call succeeds, break out of the loop
    else:
        raise RuntimeError("Maximum retries reached. Unable to retrieve ecos from mrsi register.")
    return status

######################################################################
# Description: Resetting only the ARM side
######################################################################


def arm_reset(reset_level, reset_type, reset_sync, mrsi, mfrl):
    if reset_type not in [CmdRegMfrl.ARM_ONLY, CmdRegMfrl.ARM_OS_SHUTDOWN]:
        raise RuntimeError("Only the reset types ARM reset (3) and ARM shut down (4) are considered valid reset types with reset level IMMEDIATE RESET (1).")

    logger.debug('Sending MFRL register to reset only the ARM side ')

    if reset_type is CmdRegMfrl.ARM_OS_SHUTDOWN:
        status = send_mrsi(mrsi)
        if status is not CmdRegMrsi.OS_IS_RUNNING:
            raise RuntimeError('The ARM side is not in a running state, ecos state number: {0}'.format(status))

    send_reset_cmd_to_fw(mfrl, reset_level, reset_type, reset_sync, ResetReqMethod.LINK_DISABLE)
    if reset_type is CmdRegMfrl.ARM_ONLY:
        print("Issuing reset to the embedded CPU completed successfully")
    else:
        dtor_result = RegAccessObj.getDTOR()
        timeout = get_timeout_in_miliseconds(dtor_result, "EMBEDDED_CPU_OS_SHUTDOWN_TO") / 1000
        logger.debug('EMBEDDED_CPU_OS_SHUTDOWN timeout = {0}'.format(timeout))
        start_time = time.time()
        status = send_mrsi(mrsi)
        arm_shutdown_value = CmdRegMrsi.LOW_POWER_STANDBY
        if is_bluefield4:
            arm_shutdown_value = CmdRegMrsi.LOW_POWER_STANDBY_BF4
        logger.debug('is_bluefield4: {0}, arm_shutdown_value: {1}. Start polling on ecos field to check if the ARM side has shutdown'.format(is_bluefield4, arm_shutdown_value))
        prev_status = None
        while status != arm_shutdown_value:
            error_msg = "The ARM side has not shutdown (the ecos field is in state {0})".format(status)
            if prev_status is None or prev_status != status:
                logger.debug('ecos status {0}'.format(status))
                prev_status = status
            mlxfwreset_utils.check_if_elapsed_time(start_time, timeout, error_msg)
            status = send_mrsi(mrsi)
        logger.debug('ecos status after polling: {0}'.format(status))


def post_reset_flow(driverObj, device, driverStat, mst_restart_required=True):
    try:
        wait_for_fw_ready(device)

    except BaseException:  # bug 1980064 ('mst driver' is non-operational after PCI reset)
        logger.warning("wait_for_fw_ready failed. Waiting 1 sec and continue")
        time.sleep(1)

    # FW is up by now, so the uptime is already valid here - sampling before the driver
    # is started keeps the "after" value close to the reset instead of a driver load away
    logger.debug('UpdateUptimeAfterReset')
    FWResetStatusChecker.UpdateUptimeAfterReset()

    if driverStat == MlnxDriver.DRIVER_LOADED:
        printAndFlush("-I- %-40s-" % ("Starting Driver"), endChar="")
        logger.debug('[Timing Test] Driver Bind')
        global hotplug_enabled
        driverObj.driverStart(hotplug_enabled)
        printAndFlush("Done")

    if mst_restart_required:
        CloseAndMstRestart()


def hotResetflow(device, reset_level, reset_type, reset_sync, pci_reset_request_method, mfrl):
    logger.debug('Starting hot reset flow')
    all_devices = [device] + devicesSD

    driverObj = MlnxDriverFactory().getDriverObj(logger, skipDriver, all_devices, pci_device_id=None)
    try:
        driverStat = driverObj.getDriverStatus()
    except DriverUnknownMode as e:
        print("-E- Failed to get the driver status: %s" % str(e))
        raise e

    if driverStopRequiredForHotReset(device):
        stopDriver(driverObj)

    send_reset_cmd_to_fw(mfrl, reset_level, reset_type, reset_sync, pci_reset_request_method)

    logger.debug('Update uptime before hot reset')
    FWResetStatusChecker.UpdateUptimeBeforeReset()
    global drivers_safety_check_manager
    HotResetFlow.hot_reset(mfrl, DevDBDF, devicesSD, drivers_safety_check_manager, MstDevObj, RegAccessObj, logger)

    post_reset_flow(driverObj, device, driverStat, mst_restart_required=False)
    logger.debug('Hot reset flow completed successfully')

######################################################################
# Description:  execute reset level for device
######################################################################


def execResLvl(device, reset_level, reset_type, reset_sync, pci_reset_request_method, cmdLineArgs, mfrl, mrsi):
    if reset_level == mfrl.LIVE_PATCH or reset_type == mfrl.NETWORK_RESET:
        logger.debug('Sending MFRL register ({0})'.format(
            'network reset' if reset_type == mfrl.NETWORK_RESET else 'LIVE_PATCH'))
        send_reset_cmd_to_fw(mfrl, reset_level, reset_type, SyncOwner.TOOL, pci_reset_request_method)
    elif reset_level in [mfrl.PCI_RESET, mfrl.WARM_REBOOT]:
        if reset_sync == SyncOwner.DRIVER and reset_level is mfrl.PCI_RESET:
            logger.debug('Sending MFRL register to reset only the ARM side (PCI_RESET)')
            if is_bluefield is True:
                execute_driver_sync_reset_bf(mfrl, reset_level, reset_type, pci_reset_request_method)
            else:
                execute_driver_sync_reset(mfrl, reset_level, reset_type, pci_reset_request_method)
        elif is_pcie_switch_reboot:
            reboot_flow_pcie_switch_devices(reset_level, reset_type, reset_sync)
        elif hot_reset_flow:
            hotResetflow(device, reset_level, reset_type, reset_sync, pci_reset_request_method, mfrl)
        else:
            resetFlow(device, reset_level,
                      reset_type, reset_sync, pci_reset_request_method, cmdLineArgs, mfrl)

    elif reset_level is mfrl.IMMEDIATE_RESET:
        logger.debug('Sending MFRL register to reset only the ARM side (IMMEDIATE_RESET)')
        arm_reset(reset_level, reset_type, reset_sync, mrsi, mfrl)
    else:
        raise RuntimeError("Unknown reset level")


######################################################################
# Description:  Search given mst status output for net entity device name
#               and return mst device path.
# OS Support : Linux
######################################################################

def map2DevPathAux(mstOutput, device):
    for l in mstOutput.split('\n'):
        lineList = l.split()
        for field in lineList:
            devices = field.split(',')  # When the RDMA device name contains a comma, for example: "mlx5_0,smi0".
            if device in devices:
                if len(lineList) > 2:
                    d = lineList[1]
                    if d == "NA":
                        d = lineList[2]
                    return d
    return None

######################################################################
# Description: Convert net entity device name to mst device path.
# OS Support : Linux
######################################################################


def map2DevPath(device):
    # Support fwctl devices
    if device.startswith("fwctl") or device.startswith("/dev/fwctl/fwctl"):
        return device
    deviceStartsWith00000 = device.startswith("0000:")
    if deviceStartsWith00000:
        device = mlxfwreset_utils.removeDomainFromAddress(device)
    cmd = "mst status -v"
    (rc, output, _) = cmdExec(cmd)
    if rc != 0:
        raise RuntimeError("Failed to run: " + cmd)
    d = map2DevPathAux(output, device)
    if d is not None:
        return d
    # mst status prints the address with its domain, so retry a bus:dev.fn with the domain
    if deviceStartsWith00000:
        d = map2DevPathAux(output, "0000:" + device)
    elif mlxfwreset_utils.isDevBDFFormat(device):
        d = map2DevPathAux(output, mlxfwreset_utils.addDomainToAddress(device))
    if d is not None:
        return d
    raise RuntimeError(
        "Can not find path of the provided mst device: " + device)

######################################################################
# Description: in case mroq isn't supported, validating sync and method
######################################################################


def validate_args_for_unsupported_mroq(args):
    if args.reset_sync is SyncOwner.FW:
        raise RuntimeError("sync: {0} is not supported. Check query for more info".format(args.reset_sync))
    if args.request_method is ResetReqMethod.HOT_RESET:
        raise RuntimeError("method: {0} is not supported. Check query for more info".format(ResetReqMethod.HOT_RESET))

######################################################################
# Description: Query pending FW version using flint
######################################################################


def status_pending_fw(device):
    """
    Query flint for the pending FW version.
    Returns a dict with 'pending_fw_version' (str or None) and
    'running_fw_version' (str or None).
    If 'FW Version(Running)' exists in flint output, the 'FW Version'
    field is the pending (image) version.
    """
    cmd = "%s -d %s q" % (FLINT, device)
    (rc, stdout, stderr) = cmdExec(cmd)
    if rc:
        raise RuntimeError("Failed to query FW version using %s: %s" % (FLINT, stderr.strip()))

    fw_version = None
    running_fw_version = None

    for line in stdout.strip().split('\n'):
        line = line.strip()
        if line.startswith("FW Version(Running):"):
            running_fw_version = line.split(":", 1)[1].strip()
        elif line.startswith("FW Version:"):
            fw_version = line.split(":", 1)[1].strip()

    if fw_version is None:
        raise RuntimeError("Failed to determine the FW version")

    # 'FW Version(Running)' appears in flint output whenever there is a pending image in flash,
    # even if the version strings are identical (e.g. same version re-burned).
    # When it is absent, FW is up to date and fw_version is the running version.
    if running_fw_version is None:
        running_fw_version = fw_version
        pending_fw_version = None
    else:
        pending_fw_version = fw_version

    return {
        'fw_version': fw_version,
        'running_fw_version': running_fw_version,
        'pending_fw_version': pending_fw_version,
    }


######################################################################
# Description: Query pending NVCONFIG parameters using mlxconfig
######################################################################


def status_pending_nvconfig(device):
    """
    Query mlxconfig for pending NVCONFIG parameter changes using JSON output.
    Returns a list of dicts with param name, default, current, next_boot values
    where current_value != next_value (i.e. a reboot-pending change).
    """
    json_file = "/tmp/mlxconfig_query_%d.json" % os.getpid()
    cmd = "%s -d %s -j %s -e query" % (MLXCONFIG, device, json_file)
    logger.debug("Running command: {0}".format(cmd))
    (rc, stdout, stderr) = cmdExec(cmd)
    if rc:
        raise RuntimeError("Failed to query NVCONFIG using %s: %s" % (MLXCONFIG, stderr.strip()))

    try:
        with open(json_file, 'r') as f:
            data = json.load(f)
    except Exception as e:
        raise RuntimeError("Failed to parse mlxconfig JSON output from %s: %s" % (json_file, str(e)))
    finally:
        try:
            os.remove(json_file)
        except Exception:
            pass

    pending_params = []
    for key, device_entry in data.items():
        if not isinstance(device_entry, dict):
            continue
        tlv_config = device_entry.get("tlv_configuration", {})
        if not isinstance(tlv_config, dict):
            continue
        for param_name, param_data in tlv_config.items():
            if not isinstance(param_data, dict):
                continue
            current = str(param_data.get("current_value", ""))
            next_boot = str(param_data.get("next_value", ""))
            default = str(param_data.get("default_value", ""))
            if current != next_boot:
                pending_params.append({
                    'name': param_name,
                    'default': default,
                    'current': current,
                    'next_boot': next_boot,
                })

    return pending_params


######################################################################
# Description: Determine required reset type based on pending changes
######################################################################

FULL_POWER_CYCLE = "Full power cycle"
# command_required always carries a value; this one means there is nothing to do
NO_COMMAND_REQUIRED = "N/A (No command required)"


def determine_required_reset(has_pending_fw, has_pending_nvconfig, mfrl, is_any_sync_supported, sync_2_only_supported):
    """
    Determine the required reset type based on pending FW and NVCONFIG changes.
    Uses mfrl.default_reset_level() (same logic as 'query') to suggest the
    minimal supported reset level, correctly accounting for sync availability.
    Returns a dict with 'reset_needed' (bool), 'reset_type' (str), and 'reason' (list of str).
    """
    reasons = []
    if has_pending_fw:
        reasons.append("Pending FW update")
    if has_pending_nvconfig:
        reasons.append("Pending NVCONFIG parameter change")

    if not reasons:
        return {
            'reset_needed': False,
            'reset_type': "No reset required",
            'reasons': [],
        }

    skip_pci_reset = is_any_sync_supported is None
    try:
        default_level = mfrl.default_reset_level(is_any_sync_supported, skip_pci_reset, sync_2_only_supported)
        reset_type_str = "%s (Level %d)" % (CmdRegMfrl.reset_level_description(default_level), default_level)
    except CmdNotSupported as e:
        logger.debug("default_reset_level failed: %s" % e)  # either no reset level is supported or no default exists
        reset_type_str = FULL_POWER_CYCLE

    return {
        'reset_needed': True,
        'reset_type': reset_type_str,
        'reasons': reasons,
    }


######################################################################
# Description: Execute the "status" command
######################################################################


def status_command(device, mfrl, is_any_sync_supported, sync_2_only_supported, devid=None, mroq=None, is_pcie_switch=False, tool_owner_support=True, json_output=False):
    """
    Execute the 'status' command.
    Queries pending FW version and pending NVCONFIG params, determines
    what type of reset is required, and prints the result.
    """
    pci_rescan_required = mfrl.is_pci_rescan_required()

    fw_info = status_pending_fw(device)

    nvconfig_params = status_pending_nvconfig(device)

    has_pending_fw = fw_info['pending_fw_version'] is not None
    has_pending_nvconfig = len(nvconfig_params) > 0
    reset_info = determine_required_reset(has_pending_fw, has_pending_nvconfig, mfrl, is_any_sync_supported, sync_2_only_supported)

    if not has_pending_fw and not has_pending_nvconfig:  # no pending changes
        description_action = "No action required"
        command_required = NO_COMMAND_REQUIRED
    elif reset_info['reset_type'] == FULL_POWER_CYCLE:
        description_action = "Full power cycle is required"
        command_required = "External host power cycle is required"
    elif pci_rescan_required:
        description_action = "PCI rescan is required"
        command_required = "Reboot external host is required"  # System Level Reset (SLR) - arm shutdown followed by warm reboot
        # command_required = "echo 1 > /sys/bus/pci/rescan" // Missing FW implementation.
        reset_info['reset_needed'] = True
        reset_info['reasons'].append("PCI rescan is required")
    elif reset_info['reset_needed']:
        description_action = reset_info['reset_type']
        skip_pci_reset = is_any_sync_supported is None
        default_level = mfrl.default_reset_level(is_any_sync_supported, skip_pci_reset, sync_2_only_supported)
        try:
            default_type = mfrl.default_reset_type()
        except CmdNotSupported:
            # Every reset-type is disabled on a VM, where the default level is live patch, which takes none.
            default_type = None
        if default_level == CmdRegMfrl.PCI_RESET:
            default_sync = get_default_reset_sync(devid, default_level, mroq, is_pcie_switch, tool_owner_support)
            if mroq is not None and mroq.mroq_is_supported():
                default_method = mroq.get_default_method(is_pcie_switch, tool_owner_support)
            else:
                default_method = ResetReqMethod.LINK_DISABLE
            command_required = "%s -d %s reset --level %d --type %d --sync %d --method %d" % (
                PROG, device, default_level, default_type, default_sync, default_method)
        elif default_type is None:
            command_required = "%s -d %s reset --level %d" % (PROG, device, default_level)
        else:
            command_required = "%s -d %s reset --level %d --type %d" % (
                PROG, device, default_level, default_type)
    else:
        # there was FW/config change, yet no recommended reset was provided - this should never happen
        logger.debug("has_pending_fw: %s, has_pending_nvconfig: %s, reset_info: %s" % (has_pending_fw, has_pending_nvconfig, reset_info))
        raise RuntimeError("No recommended reset found")

    if json_output:
        result = {
            'device': device,
            'pending_fw_version': fw_info['pending_fw_version'] if fw_info['pending_fw_version'] is not None else "N/A (FW is up to date)",
            'running_fw_version': fw_info['running_fw_version'] if fw_info['running_fw_version'] is not None else "N/A",
            'pending_nvconfig_parameters': nvconfig_params if nvconfig_params else "N/A (No pending NVCONFIG parameters)",
            'reset_needed': reset_info['reset_needed'],
            'description_action': description_action,
        }
        result['command_required'] = command_required
        result['reasons'] = reset_info['reasons']
        print(json.dumps(result, indent=2))
    else:
        print("Status for device: %s\n" % device)

        if has_pending_fw:
            print("Pending FW version : %s" % fw_info['pending_fw_version'])
            print("Running FW version : %s" % fw_info['running_fw_version'])
        else:
            print("Pending FW version : N/A (FW is up to date)")
            print("Running FW version : %s" % (fw_info['running_fw_version'] or "N/A"))

        if has_pending_nvconfig:
            print("\nPending NVCONFIG parameters:")
            print("    %-40s %-12s %-12s %-12s" % ("Name", "Default", "Current", "Next Boot"))
            for param in nvconfig_params:
                print("    %-40s %-12s %-12s %-12s" % (
                    param['name'], param['default'],
                    param['current'], param['next_boot']))
        else:
            print("\nPending NVCONFIG parameters: N/A (No pending NVCONFIG parameters)")

        print("\nDescription action : %s" % description_action)
        print("Command required : %s" % command_required)
        if reset_info['reasons']:
            print("Reasons : %s" % ", ".join(reset_info['reasons']))


######################################################################
# Description: provide host/nic reset flow
######################################################################

NO_RESET_LEVEL_MSG = "No reset level is supported - a full power cycle is required"


def reset_flow_host(device, args, command):
    # open reg access obj
    global MstDevObj
    global RegAccessObj
    global SkipMstRestart
    global PciOpsObj
    global MstFlags
    global CmdifObj
    global SkipMultihostSync
    global DevDBDF
    global skipDriver
    global FWResetStatusChecker
    global rp_pio_dpc_block_checker

    is_vm = is_virtual_machine(args)

    if platform.system() == "Linux":  # Convert ib-device , net-device to mst-device(mst started) or pci-device
        if IS_MSTFLINT:
            if device.startswith('mlx'):
                driver_path = '/sys/class/infiniband/{0}/device'.format(device)
                try:
                    device = os.path.basename(os.readlink(driver_path))
                except BaseException:
                    raise RuntimeError(
                        'Failed to Identify Device: {0}'.format(device))
        else:
            device = map2DevPath(device)

    # function takes ~330msec - TODO remove it if you need performace
    DevDBDF = mlxfwreset_utils.getDevDBDF(device, logger)
    PciOpsObj = MlnxPciOpFactory().getPciOpObj(DevDBDF)
    devid = isDevSupp(device)
    logger.info('device domain:bus:dev.fn (DBDF) is {0}'.format(DevDBDF))
    SkipMstRestart = args.no_mst_restart
    skipDriver = args.skip_driver
    SkipMultihostSync = args.skip_fsm_sync
    MstDevObj = mtcr.MstDevice(device)
    RegAccessObj = regaccess.RegAccess(MstDevObj)
    CmdifObj = cmdif.CmdIf(MstDevObj)

    mfrl = CmdRegMfrl(RegAccessObj, logger, is_vm)
    # mpcir = CmdRegMpcir(RegAccessObj)
    mcam = CmdRegMcam(RegAccessObj)
    mrsi = CmdRegMrsi(RegAccessObj)

    logger.info('Check if device is livefish')
    DevMgtObj = dev_mgt.DevMgt(MstDevObj)  # check if device is in livefish
    if DevMgtObj.isLivefishMode() == 1:
        raise RuntimeError(
            "%s is not supported for device in Flash Recovery mode" % PROG)

    # Check if other process is accessing the device (burning the device)
    if command in RESET_COMMANDS and not lock_device(MstDevObj.mf, adapter_lock_key(DevDBDF)):
        raise RuntimeError(
            "Other tool is accessing the device! Please try again later")

    # Socket Direct - Create a list of command i/f for all "other" devices
    global CmdifObjsSD
    global MstDevObjsSD
    global RegAccessObjsSD
    global devicesSD
    global hot_reset_flow

    devicesSD = []
    if command == "reset" and not args.skip_socket_direct:

        try:
            peripherals = MlnxPeripheralComponents(logger)
            usr_pci_device = peripherals.get_pci_device(device)
            socket_direct_pci_devices = peripherals.get_socket_direct_pci_devices(
                usr_pci_device)
            for socket_direct_pci_device in socket_direct_pci_devices:
                devicesSD.append(socket_direct_pci_device.get_alias())

            for deviceSD in devicesSD:
                MstDevObjsSD.append(mtcr.MstDevice(deviceSD))
                RegAccessObjsSD.append(regaccess.RegAccess(MstDevObjsSD[-1]))
                CmdifObjsSD.append(cmdif.CmdIf(MstDevObjsSD[-1]))
        except BaseException as e:
            logger.warning("Failed to check if device is Socket Direct!, ERROR [%s]" % e)
            devicesSD = []
            for MstDevObjSD in MstDevObjsSD:
                MstDevObjSD.close()
            MstDevObjsSD = []
            CmdifObjsSD = []
            RegAccessObjsSD = []

        logger.info("devicesSD contains: {0} devices".format(len(devicesSD)))

    MstFlags = "" if (args.mst_flags is None) else args.mst_flags

    logger.info('Create FWResetStatusChecker')
    FWResetStatusChecker = FirmwareResetStatusChecker(RegAccessObj, logger)

    try:
        if args.pci_bridge:
            PciOpsObj.setPciBridgeAddr(args.pci_bridge[0])
    except NotImplementedError as re:
        if platform.system() == "Windows":
            pass
        else:
            raise re

    print("")
    devDict = getDeviceDict(devid)
    if devDict['name'] in BLUEFIELD_DEVICES:
        global is_bluefield
        is_bluefield = True
    if devDict['name'] == "BlueField4":
        global is_bluefield4
        is_bluefield4 = True
    if args.reset_type is not None:
        reset_type = args.reset_type
    elif is_vm:
        # Every reset-type is disabled on a VM, and live patch, the only level it can run, takes none.
        reset_type = CmdRegMfrl.FULL_CHIP
    else:
        reset_type = mfrl.default_reset_type()

    mst_driver_is_loaded = False
    if platform.system() == "Linux":
        if isModuleLoaded("mstflint_access"):
            mst_driver_is_loaded = True

    mroq = CmdRegMroq(reset_type, RegAccessObj, mcam, logger, mst_driver_is_loaded, is_vm=is_vm)

    logger.debug("rp_pio_dpc_block: apply_rp_pio_dpc_restrictions=%s pci_op=%s DevDBDF=%s",
                 apply_rp_pio_dpc_restrictions, PciOpsObj, DevDBDF)
    if apply_rp_pio_dpc_restrictions is not None:
        rp_pio_dpc_block_checker = apply_rp_pio_dpc_restrictions(
            DevDBDF, mroq, logger, pci_op=PciOpsObj)
    else:
        logger.debug("rp_pio_dpc_block: skipped (apply_rp_pio_dpc_restrictions is None)")

    tool_owner_support = True
    if platform.system() == "Linux":
        pci_device_id = PciOpsObj.read(DevDBDF, 2, "W")
        if is_bluefield or pci_device_id in BLUEFIELD4_PCI_DEVICE_ID:
            tool_owner_support = False
    elif mroq.mroq_is_supported():
        tool_owner_support = mroq.is_tool_owner_support()

    is_pcie_switch = is_pcie_switch_device(devid)
    sync_2_only_supported = False
    no_reset_level_supported = False
    if mroq.mroq_is_supported():
        sync_2_only_supported = mroq.is_sync2_only_supported(tool_owner_support)
        if sync_2_only_supported:
            logger.debug("Sync 2 is the only supported sync, will not be the default.")

    assert_supported_psid(devid, mfrl, mroq, tool_owner_support, command)  # leaving for BWC, to be removed

    # assert_supported_psid() can disable reset levels and syncs, so what the device supports
    # is only settled once it has run.
    if mroq.mroq_is_supported():
        no_reset_level_supported = not mfrl.is_any_reset_level_supported(mroq.is_any_sync_supported(tool_owner_support))

    if command == "query":
        if no_reset_level_supported:
            # A reset-type applies only to a reset-level, so with no reset-level none is supported.
            mfrl.disable_all_reset_levels_and_types()
        if mroq.mroq_is_supported():
            if not is_vm:  # a VM has no reset-type the query could be relevant for
                print("The following query is relevant only for reset-type {}:\n".format(reset_type))
            print(mfrl.query_text(mroq.is_any_sync_supported(tool_owner_support), sync_2_only_supported))
            mroq.print_query_text(is_pcie_switch, tool_owner_support, sync_2_only_supported)
        else:
            print(mfrl.query_text(mcam.is_any_sync_supported(tool_owner_support)))
            print(mcam.reset_sync_query_text(tool_owner_support))
        if rp_pio_dpc_block_checker:
            rp_pio_dpc_block_checker.print_warning()
        if mcam.is_mrsi_supported():
            print(mrsi.query_text(is_bluefield))
        if no_reset_level_supported:
            print("-I- {0}.".format(NO_RESET_LEVEL_MSG))

    elif command == "status":
        if mroq.mroq_is_supported():
            is_any_sync_supported = mroq.is_any_sync_supported(tool_owner_support)
        else:
            is_any_sync_supported = None
        status_command(device, mfrl, is_any_sync_supported, sync_2_only_supported,
                       devid=devid, mroq=mroq, is_pcie_switch=is_pcie_switch, tool_owner_support=tool_owner_support,
                       json_output=args.json_output)

    elif command == "reset":
        if no_reset_level_supported:
            # Nothing to reset is a state of the device, not a failure of the command, so this
            # reports and exits 0 rather than erroring out.
            raise NoError(NO_RESET_LEVEL_MSG)

        if mroq.mroq_is_supported():
            is_any_sync_supported = mroq.is_any_sync_supported(tool_owner_support)
            skip_pci_reset = False
        else:
            is_any_sync_supported = None
            skip_pci_reset = True
        reset_level = mfrl.default_reset_level(is_any_sync_supported, skip_pci_reset, sync_2_only_supported) if args.reset_level is None else args.reset_level

        if is_vm:
            if args.reset_type is not None:
                raise RuntimeError("Reset-type '{0}' is not supported on a virtual machine, only reset-level {1} (live patch) is supported".format(
                    reset_type, CmdRegMfrl.LIVE_PATCH))
        elif mfrl.is_reset_type_supported(reset_type) is False:  # reset level and method's support is determined by the reset type, therfore we first need to check for reset type support
            raise RuntimeError(
                "Reset-type '{0}' is not supported in the current state of this device".format(reset_type))

        if reset_level != CmdRegMfrl.PCI_RESET and args.reset_sync is not None:
            print("-I- reset sync argument is ignored when reset level is not PCI_RESET")

        if reset_level is CmdRegMfrl.PCI_RESET:
            if mroq.mroq_is_supported():
                is_any_sync_supported = mroq.is_any_sync_supported(True)  # update is_any_sync_supported with tool_owner_support=True since in reset we do not limit sync 0 for BF in linux (for debugging purposes)

            if args.reset_sync is None:
                reset_sync = get_default_reset_sync(devid, reset_level, mroq, is_pcie_switch, tool_owner_support)
                if reset_sync is None:
                    raise RuntimeError(
                        "Reset-level '{0}' is not supported in the current state of this device".format(reset_level))
            else:
                reset_sync = args.reset_sync
                if mroq.mroq_is_supported():
                    if mroq.is_sync_supported(reset_sync, logger) is False:
                        raise RuntimeError("Requested reset sync '{0}' is not supported".format(reset_sync))
                else:
                    validate_args_for_unsupported_mroq(args)
                    if reset_sync is SyncOwner.DRIVER:
                        if not mcam.is_reset_by_fw_driver_sync_supported():
                            raise RuntimeError("Requested reset sync '{0}' is not supported".format(reset_sync))
                validate_driver_sync_not_blocked_by_rp_pio(reset_sync)
        else:
            reset_sync = SyncOwner.TOOL  # in case reset level != PCI_RESET, we'll send default sync (0) in MFRL

        if reset_sync == SyncOwner.TOOL and is_uefi_secureboot() \
                and reset_level not in [CmdRegMfrl.WARM_REBOOT, CmdRegMfrl.IMMEDIATE_RESET, CmdRegMfrl.LIVE_PATCH]:                                 # The tool is using sysfs to access PCI config
            # and it's restricted on UEFI secure boot
            raise RuntimeError(
                "The tool supports only reset-level {0}, {1}, {2} on UEFI Secure Boot".format(CmdRegMfrl.WARM_REBOOT, CmdRegMfrl.IMMEDIATE_RESET, CmdRegMfrl.LIVE_PATCH))

        if is_pcie_switch:
            if args.reset_level is None:
                if reset_level is CmdRegMfrl.PCI_RESET and mroq.is_sync2_hot_reset_supported() is False:
                    reset_level = CmdRegMfrl.WARM_REBOOT
            elif reset_level is CmdRegMfrl.PCI_RESET and mroq.is_sync2_hot_reset_supported() is False:
                raise RuntimeError("You are going to reset pcie switch device: reset-level '{0}' is not supported when hot reset is unsupported, only reset-level 4 (reboot) is supported".format(args.reset_level))

            if reset_level is CmdRegMfrl.WARM_REBOOT:
                global is_pcie_switch_reboot
                is_pcie_switch_reboot = True

        if mfrl.is_reset_level_supported(reset_level) is False:
            raise RuntimeError(
                "Reset-level '{0}' is not supported in the current state of this device".format(reset_level))

        if reset_level is CmdRegMfrl.PCI_RESET and is_any_sync_supported is False:
            raise RuntimeError(
                "Reset-level '{0}' is not supported in the current state of this device".format(reset_level))

        if args.reset_type and mfrl.is_reset_level_support_reset_type(reset_level) is False:
            raise RuntimeError(
                "Reset-level '{0}' is not supported with reset-type '{1}'".format(reset_level, reset_type))

        if reset_level == CmdRegMfrl.PCI_RESET and reset_sync == SyncOwner.DRIVER:
            validate_driver_sync_not_blocked_by_rp_pio(reset_sync)
            if mcam.is_reset_by_fw_driver_sync_supported() is False:
                raise RuntimeError(
                    "Synchronization by driver is not supported in the current state of this device")

        print("The reset level for device, {0} is:\n".format(device))
        print("{0}: {1}".format(reset_level,
              mfrl.reset_level_description(reset_level)))

        if reset_type in [CmdRegMfrl.ARM_ONLY, CmdRegMfrl.ARM_OS_SHUTDOWN] and reset_level != mfrl.IMMEDIATE_RESET:
            raise RuntimeError("Reset type 3 and 4 are only valid when reset level is 1")

        if CmdRegMfrl.is_reset_level_trigger_is_pci_link(reset_level) and mcam.is_pci_rescan_required_supported() and mfrl.is_pci_rescan_required():
            print("-W- PCI rescan is required after device reset.")

        if is_bluefield and reset_level != CmdRegMfrl.WARM_REBOOT:
            print("Please be aware that resetting the Bluefield may take several minutes. Exiting the process in the middle of the waiting period will not halt the reset.")
            # Live patch keeps the ARM side up.
            if reset_level != CmdRegMfrl.LIVE_PATCH and reset_type not in [CmdRegMfrl.PHY_LESS, CmdRegMfrl.NIC_ONLY]:
                if reset_type is CmdRegMfrl.ARM_ONLY:
                    print("The ARM side will be restarted, and it will be unavailable for a while.")
                else:
                    print("The ARM side will shut down.")

        pci_reset_request_method = ResetReqMethod.LINK_DISABLE
        if args.request_method is None:
            if reset_level is CmdRegMfrl.PCI_RESET:
                pci_reset_request_method = mroq.get_default_method(is_pcie_switch, tool_owner_support)
        else:
            pci_reset_request_method = args.request_method

        if pci_reset_request_method is ResetReqMethod.HOT_RESET and reset_level is not CmdRegMfrl.PCI_RESET:
            raise RuntimeError("Hot reset is only supported with reset level 3 (Driver restart and PCI reset)")

        if pci_reset_request_method is ResetReqMethod.HOT_RESET and reset_sync == SyncOwner.TOOL:
            raise RuntimeError("Hot reset is not supported with sync 0")

        if pci_reset_request_method is ResetReqMethod.LINK_DISABLE and reset_sync == SyncOwner.FW:
            raise RuntimeError("Sync 2 is not supported with method 0")

        if reset_level == CmdRegMfrl.PCI_RESET and mroq.mroq_is_supported() and not mroq.is_method_supported(pci_reset_request_method):
            raise RuntimeError("Reset method {0} is not supported".format(pci_reset_request_method))

        global drivers_safety_check_manager
        if reset_level is CmdRegMfrl.PCI_RESET and reset_sync is SyncOwner.FW and pci_reset_request_method is ResetReqMethod.HOT_RESET:
            drivers_safety_check_manager = DriversSafetyCheckManager(RegAccessObj, DevDBDF, devicesSD, args.ignore_list, is_pcie_switch, logger)
            hot_reset_flow = drivers_safety_check_manager._hot_reset_flow

        if is_pcie_switch and hot_reset_flow:
            AskUserPCIESwitchHotReset(args.ignore_list, RegAccessObj, DevDBDF, [mlxfwreset_utils.getDevDBDF(dev) for dev in devicesSD])

        AskUser("Continue with reset", args.yes)

        print("Reset level: " + str(reset_level) + ", Reset type: " + str(reset_type) + ", Reset sync: " + str(reset_sync) + ", Reset method: " + str(pci_reset_request_method))
        execResLvl(device, reset_level,
                   reset_type, reset_sync, pci_reset_request_method, args, mfrl, mrsi)
        if FWResetStatusChecker.GetStatus() == FirmwareResetStatusChecker.FirmwareResetStatusFailed:
            logger.debug("Uptime before reset: {0}, Uptime after reset: {1}".format(FWResetStatusChecker._UptimeBeforeReset, FWResetStatusChecker._UptimeAfterReset))
            reset_fsm_register()
            print("-E- Firmware reset failed, retry operation or reboot machine.")
            return 1
        else:
            if is_bluefield and reset_level is CmdRegMfrl.IMMEDIATE_RESET:
                print("Embedded CPU reset/shutdown operation completed")
            elif reset_level is not CmdRegMfrl.WARM_REBOOT:  # usually the reboot command is performed too fast so we don't get here, but in case it's too slow -> avoid this print to not confuse the user
                print("-I- FW was loaded successfully.")
    elif command == "reset_fsm_register":
        reset_fsm_register()
        print("-I- FSM register was reset successfully.")
    return 0

######################################################################
# Description: provide switch reset flow
######################################################################


def reset_flow_switch(device, args, command):
    global MstDevObj
    global RegAccessObj
    global FWResetStatusChecker

    MstDevObj = mtcr.MstDevice(device)
    RegAccessObj = regaccess.RegAccess(MstDevObj)

    if MstDevObj.is_remote_device():
        raise RuntimeError("Resetting the switch is not possible using remote access")

    if isModuleLoaded("sx_core"):
        raise RuntimeError("Resetting the switch is not possible because the SX_CORE driver is currently loaded")

    if not is_fw_ready(device):
        raise RuntimeError("FW is not ready to handle ICMD")

    DevMgtObj = dev_mgt.DevMgt(MstDevObj)

    if DevMgtObj.is_mlnx_os():
        raise RuntimeError("fwreset is not allowed on switch sdk")

    # Check if device is connected via IB, as this method is not supported
    if DevMgtObj.is_ib_access():
        raise RuntimeError("Switch FW reset is not supported via IB")

    # Check if other process is accessing the device (burning the device)
    if command in RESET_COMMANDS and not lock_device(MstDevObj.mf, device_lock_key(device)):
        raise RuntimeError(
            "Other tool is accessing the device! Please try again later")

    logger.info('Create FWResetStatusChecker')
    FWResetStatusChecker = FirmwareResetStatusChecker(RegAccessObj, logger)

    if command == "query":
        raise RuntimeError("query is not supported for switch devices")

    elif command == "status":
        raise RuntimeError("status is not supported for switch devices")

    elif command == "reset":
        AskUser("Continue with reset", args.yes)
        logger.debug('UpdateUptimeBeforeReset')
        FWResetStatusChecker.UpdateUptimeBeforeReset()
        if not is_fw_ready(device):
            raise RuntimeError("FW is not ready to handle ICMD")
        RegAccessObj.sendMRSR(0x1)
        # Min wait time until fw is ready to answer
        time.sleep(5)
        # Polling until fw is ready
        for i in range(10):
            if i == 10:
                raise Exception(
                    "Timeout waiting for FW to respond after reset command sent")
            time.sleep(1)
            try:
                if is_fw_ready(device):
                    logger.debug("FW is ready after = " + str(i) + " seconds")
                    break
            except BaseException:
                logger.debug("FW is still not ready after = " +
                             str(i) + " seconds")

        logger.debug('UpdateUptimeAfterReset')
        FWResetStatusChecker.UpdateUptimeAfterReset()

        if FWResetStatusChecker.GetStatus() == FirmwareResetStatusChecker.FirmwareResetStatusFailed:
            print("-E- Firmware reset failed, retry operation or reboot machine.")
            return 1
        else:
            print("-I- FW reset success.")
    return 0

######################################################################
# Description: Returns default reset sync
######################################################################


def validate_driver_sync_not_blocked_by_rp_pio(reset_sync):
    if reset_sync == SyncOwner.DRIVER and rp_pio_dpc_block_checker and rp_pio_dpc_block_checker.block_driver_sync:
        raise RuntimeError(
            "Synchronization by driver is not supported: Root Port DPC PIO is configured to "
            "trigger containment on driver status polling (Cfg/Mem UR, CA, or CTO completions)")


def get_default_reset_sync(devid, reset_level, mroq, is_pcie_switch, tool_owner_support):
    if mroq.mroq_is_supported():
        reset_sync = mroq.get_default_sync(tool_owner_support)
        if reset_sync is None and platform.system() == "Linux" and not tool_owner_support:
            # sync 0 (legacy) is allowed as a BF/Linux debug fallback
            reset_sync = mroq.get_default_sync(True)
        return reset_sync

    reset_sync = SyncOwner.TOOL
    devDict = getDeviceDict(devid)
    if platform.system() == "Linux" and reset_level != CmdRegMfrl.WARM_REBOOT and devDict.get('allowed_sync_method'):
        reset_sync = devDict['allowed_sync_method']
    elif reset_level == CmdRegMfrl.WARM_REBOOT:
        pass
    elif mroq.is_sync2_hot_reset_supported() and is_pcie_switch:
        reset_sync = SyncOwner.FW

    return reset_sync

######################################################################
# Description: Main
######################################################################


def main():
    global logger
    global IS_MSTFLINT
    if platform.system() not in SUPP_OS:
        print("-E- Unsupported OS.")
        return 1
    if platform.system() != "Windows" and os.geteuid() != 0:
        print("-E- Only root user can run this tool.")
        return 1
    if IS_MSTFLINT and "ppc64" in platform.machine():
        print("-E- Mstfwreset is not supported on PPC64 platforms")
        return 1

    parser = argparse.ArgumentParser(description=DESCRIPTION,
                                     formatter_class=argparse.RawDescriptionHelpFormatter,
                                     prog=PROG,
                                     epilog=CmdRegMfrl.descriptions(),
                                     add_help=False)

    # options arguments
    options_group = parser.add_argument_group('Options')
    device_required = "--all" not in sys.argv
    options_group.add_argument('--device',
                               '-d',
                               required=device_required,
                               help=':  Device to work with')
    options_group.add_argument('--all',
                               dest='all',
                               action="store_true",
                               help=':  Apply reset to every discovered Mellanox PCI device on the host '
                                    '(supported only with reset command at reset-level {0} - Warm Reboot), '
                                    'ignoring per-device failures, then reboot the machine'.format(CmdRegMfrl.WARM_REBOOT))
    options_group.add_argument('--level',
                               '-l',
                               type=int,
                               choices=CmdRegMfrl.reset_levels(),
                               dest='reset_level',
                               help=':  Run reset with the specified reset-level')
    options_group.add_argument('--type',
                               '-t',
                               type=int,
                               choices=CmdRegMfrl.reset_types(),
                               dest='reset_type',
                               help=':  Run reset with the specified reset-type')
    options_group.add_argument('--method',
                               '-p',
                               type=int,
                               choices=[ResetReqMethod.LINK_DISABLE, ResetReqMethod.HOT_RESET],
                               dest='request_method',
                               help=':  Run reset with the specified request method (relevant only for reset-level 3)')
    options_group.add_argument('--sync',
                               type=int,
                               choices=[SyncOwner.TOOL, SyncOwner.DRIVER, SyncOwner.FW],
                               dest='reset_sync',
                               help=':  Run reset with the specified reset-sync. Sync 0 flow is not supported by BlueField2 and BlueField3 devices')
    options_group.add_argument('--yes',
                               '-y',
                               help=':  answer "yes" on prompt',
                               action="store_true")
    options_group.add_argument('--skip_driver',
                               '-s',
                               help=":  Skip driver start/stop stage (driver must be stopped manually)",
                               action="store_true")
    options_group.add_argument('--mst_flags',
                               '-m',
                               help=":  Provide mst flags to be used when invoking mst restart step. For example: --mst_flags=\"--with_i2cdev\""
                               if platform.system() == "Linux" and not IS_MSTFLINT else argparse.SUPPRESS)
    options_group.add_argument('--version',
                               '-v',
                               help=':  Print tool version',
                               action="version",
                               version=tools_version.GetVersionString(PROG, TOOL_VERSION))
    options_group.add_argument('--help',
                               '-h',
                               help=':  show this help message and exit',
                               action="help")

    # hidden flag for skipping provided drivers
    options_group.add_argument('--ignore_list',
                               type=DriversSafetyCheckManager.parse_ignore_list,
                               help=argparse.SUPPRESS,
                               default=[])

    # flag for skipping drivers from file
    options_group.add_argument('--ignore_file',
                               type=DriversSafetyCheckManager.validate_ignore_file,
                               help=':  Skip drivers from file. File format: drivers separated by comma/newline, lines starting with # are ignored (comments)',
                               default=[])

    # hidden flag for skipping mst restart when performing pci reset
    options_group.add_argument('--no_mst_restart',
                               action="store_true",
                               help=argparse.SUPPRESS)
    # hidden flag for specifying the host bridge of the device for the PCI reset stage
    options_group.add_argument('--pci_bridge',
                               nargs=1,
                               help=argparse.SUPPRESS)
    options_group.add_argument('--skip_fsm_sync',
                               action="store_true",
                               help=argparse.SUPPRESS)

    # Skip on the self discover devices logic for socket direct(option to disable the feature in case of bug)
    options_group.add_argument('--skip_socket_direct',
                               action="store_true",
                               help=argparse.SUPPRESS)
    # hidden flag for skipping VM check
    options_group.add_argument('--skip_vm_check',
                               action="store_true",
                               help=argparse.SUPPRESS)
    # log level: forces the reset_tools layer to this severity for this run only,
    # overriding the logger config.
    options_group.add_argument('--log',
                               choices=['critical', 'error',
                                        'warning', 'info', 'debug'],
                               help=argparse.SUPPRESS)

    def check_positive_float(val):
        try:
            val = float(val)
            assert val >= 0
        except BaseException:
            raise argparse.ArgumentTypeError(
                "{0} is an invalid positive float value".format(val))

        return val

    # configuration of sleep-time (sec) between 'disable-pci' to 'enable-pci'
    options_group.add_argument('--pci_link_downtime',
                               type=check_positive_float,
                               default=1.25,
                               help=argparse.SUPPRESS)

    options_group.add_argument('--json',
                               dest='json_output',
                               help=':  Print output in JSON format (relevant for "status")',
                               action="store_true")

    # command arguments
    command_group = parser.add_argument_group('Commands')
    command_group.add_argument('command',
                               nargs=1,
                               choices=["q", "query", "r",
                                        "reset", "reset_fsm_register",
                                        "s", "status"],
                               help=':  query: Query reset Level.\n status: Query pending FW and NVCONFIG changes.\n'
                                    ' reset: Execute reset.\n reset_fsm_register: Reset the fsm register.')
    # --all resets every device on the host, so it is the one option that is not accepted abbreviated
    for arg in sys.argv[1:]:
        name = arg.split('=', 1)[0]
        if len(name) > 2 and name != '--all' and '--all'.startswith(name):
            parser.error("unrecognized arguments: %s (--all must be spelled in full)" % arg)
    args = parser.parse_args()

    # the device name ends up in shell commands (mlxfwreset_utils.cmdExec)
    if args.device is not None and not re.match(r'^[\w:./@-][\w:./@#,-]*$', args.device):
        parser.error("invalid device name '%s'" % args.device)

    device = args.device
    global device_global
    # required for reset_fsm_register when exiting with ctrl+c/exception (later think how to move the global)
    device_global = args.device

    command = args.command[0]
    if command in ["r", "reset"]:
        command = "reset"
    elif command in ["q", "query"]:
        command = "query"
    elif command in ["s", "status"]:
        command = "status"
    elif command in ["reset_fsm_register"]:
        command = "reset_fsm_register"

    # logger
    logger = LoggerFactory().get(PROG, args.log)

    # Combine ignore lists from both --ignore_list and --ignore_file
    args.ignore_list = list(set(args.ignore_list + args.ignore_file))
    logger.debug("Ignore drivers: {0}".format(args.ignore_list))

    if args.all:
        if args.device is not None:
            raise RuntimeError("--all applies to every device on the host, it cannot be used with --device/-d")
        if command != "reset":
            raise RuntimeError("--all flag is only supported with the 'reset' command")
        assert_not_vm(args, command)
        if args.reset_level is not None and args.reset_level != CmdRegMfrl.WARM_REBOOT:
            print("-W- --reset_level argument is ignored: --all only performs reset-level {0} (Warm Reboot)".format(CmdRegMfrl.WARM_REBOOT))
        if args.reset_type is not None and args.reset_type != CmdRegMfrl.FULL_CHIP:
            print("-W- --type argument is ignored: --all only performs reset-type {0} (Full Chip Reset)".format(CmdRegMfrl.FULL_CHIP))
        if args.reset_sync is not None and args.reset_sync != SyncOwner.TOOL:
            print("-W- --sync argument is ignored: --all only performs reset-sync {0} (Tool)".format(SyncOwner.TOOL))
        if args.request_method is not None and args.request_method != ResetReqMethod.LINK_DISABLE:
            print("-W- --method argument is ignored: --all only performs reset-method {0} (Link Disable)".format(ResetReqMethod.LINK_DISABLE))
        return reboot_all_flow(args)

    # fwctl exposes register access only (no CR-space, no ICMD, no PCI reset), so 'status'
    # is the only command that can be served over it.
    if is_fwctl_device(device) and command != "status":
        raise RuntimeError(
            "{0} '{1}' command is not supported for fwctl devices, only 'status' is supported".format(PROG, command))

    # Insert Flow here
    if isSwitchDevice(device):
        return reset_flow_switch(device, args, command)
    else:
        return reset_flow_host(device, args, command)


if __name__ == '__main__':
    rc = 0
    try:
        set_signal_handler()
        rc = main()
    except NoError as e:
        print("-I- %s." % str(e))
    except WarningException as e:
        print("-W- %s." % str(e))
    except OperationTerminated as e:  # adding nothing to the print
        print(e)
    except Exception as e:
        if os.environ.get("MFT_PYTHON_TRACEBACK"):
            import traceback
            traceback.print_exc()
        print("-E- %s." % str(e))
        rc = 1
    sys.exit(rc)
