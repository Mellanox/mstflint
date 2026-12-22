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
# EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
# MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
# NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS
# BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
# ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
# CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.
# --

"""
* $Id           : fwreset_status_checker.py 2017-11-28
* $Authors      : Ahmad Soboh (ahmads@mellanox.com)
"""

import time

# time.monotonic is Python 3.3+; the tool still runs on Python 2, where wall-clock time is the best there is
_now = getattr(time, 'monotonic', time.time)

######################################################################
# Description:  FirmwareResetStatusChecker
# OS Support :  Linux/Windows.
######################################################################


class FirmwareResetStatusChecker(object):

    FirmwareUptimeStatusInit = 0x0
    FirmwareUptimeStatusBeforeDone = 0x1
    FirmwareUptimeStatusAfterDone = 0x2
    FirmwareUptimeStatusError = 0x3

    FirmwareResetStatusDone = 0x0
    FirmwareResetStatusFailed = 0x1
    FirmwareResetStatusUnknown = 0x2

    def __init__(self, regAccessObj, logger=None):
        self._RegAccessObj = regAccessObj
        self._logger = logger
        self._UptimeBeforeReset = 0x0
        self._UptimeBeforeStatus = FirmwareResetStatusChecker.FirmwareUptimeStatusInit
        self._UptimeBeforeTime = 0.0
        self._UptimeAfterReset = 0x0
        self._UptimeAfterStatus = FirmwareResetStatusChecker.FirmwareUptimeStatusInit
        self._UptimeAfterTime = 0.0

    def UpdateUptimeBeforeReset(self):
        try:
            self._UptimeBeforeReset = self._RegAccessObj.getFWUptime()
            self._UptimeBeforeTime = _now()
            self._UptimeBeforeStatus = FirmwareResetStatusChecker.FirmwareUptimeStatusBeforeDone
        except Exception as e:
            self._UptimeBeforeStatus = FirmwareResetStatusChecker.FirmwareUptimeStatusError

    def UpdateUptimeAfterReset(self):
        try:
            # Taken before the read (and the before-time after its read), so elapsed never exceeds the
            # time between the two FW samples and a slow read can't make a missed reset look done
            self._UptimeAfterTime = _now()
            self._UptimeAfterReset = self._RegAccessObj.getFWUptime()
            self._UptimeAfterStatus = FirmwareResetStatusChecker.FirmwareUptimeStatusAfterDone
        except Exception as e:
            self._UptimeAfterStatus = FirmwareResetStatusChecker.FirmwareUptimeStatusError

    def GetStatus(self):
        if self._UptimeBeforeStatus == FirmwareResetStatusChecker.FirmwareUptimeStatusBeforeDone and\
                self._UptimeAfterStatus == FirmwareResetStatusChecker.FirmwareUptimeStatusAfterDone:
            # Without a reset the uptime keeps counting, so it would reach before + elapsed.
            # Comparing against the bare "before" value misses a reset done a few seconds after
            # the previous one. The uptime is truncated to whole seconds while elapsed is not,
            # so without a reset "after" can read up to (but under) 1 second below
            # before + elapsed - e.g. 6.0 -> 6, 7.9 s later 13.9 -> 13 < 13.9. The -1 keeps
            # that case from passing as a reset.
            elapsed = self._UptimeAfterTime - self._UptimeBeforeTime
            if self._logger:
                self._logger.debug('MGIR.uptime before={0} after={1}, {2:.1f} seconds apart'.format(
                    self._UptimeBeforeReset, self._UptimeAfterReset, elapsed))
            if self._UptimeAfterReset < self._UptimeBeforeReset + elapsed - 1:
                return FirmwareResetStatusChecker.FirmwareResetStatusDone
            else:
                if self._UptimeBeforeReset > 5:  # 5 seconds
                    return FirmwareResetStatusChecker.FirmwareResetStatusFailed
                else:
                    return FirmwareResetStatusChecker.FirmwareResetStatusUnknown
        return FirmwareResetStatusChecker.FirmwareResetStatusUnknown
