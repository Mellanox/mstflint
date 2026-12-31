# Copyright (c) 2026 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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


#######################################################
#
# LtssmTraceManager.py
# Runs an LTSSM trace request end to end
#
#######################################################
from argparse import Namespace
import os

from nvltssm_lib.LtssmTraceException import LtssmTraceException
from resourceparse_lib.ResourceParseManager import ResourceParseManager
from resourceparse_lib.formatters.LtssmDpn import LtssmDpn
from resourceparse_lib.formatters.LtssmFormatter import LtssmFormatter
from resourceparse_lib.parsers.AdbResourceParser import AdbResourceParser
from resourceparse_lib.resource_data.RawData import RawData
from resourceparse_lib.utils.Exceptions import ResourceParseException


class LtssmTraceManager:
    """Turns a device or a dump plus a link selection into the report lines of a formatter."""

    ADB_FILE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "data", "pcie_ltssm.adb")
    DEFAULT_DPN = "0/0/0"
    DUMP_DEPTH = 0

    def __init__(self, formatter_class, device=None, input_file=None, dpn=None):
        self._formatter_class = formatter_class
        self._device = device
        self._input_file = input_file
        self._dpn = dpn if dpn is not None else LtssmDpn(self.DEFAULT_DPN)

    def get_output(self):
        if self._input_file:
            return self._decode(self._read_resource_dump())

        return self._decode(self._dump_resource())

    def _read_resource_dump(self):
        try:
            segments = RawData(self._input_file).to_segments(True)
        except Exception as exp:
            raise LtssmTraceException("Failed to read {} as a resource dump: {}".format(self._input_file, exp))

        if not segments:
            raise LtssmTraceException("Failed to read {} as a resource dump: it holds no segments".format(
                self._input_file))

        return segments

    def _dump_resource(self):
        from resourcedump_lib.commands.DumpCommand import DumpCommand
        from resourcedump_lib.utils import constants as resourcedump_constants

        dump_command = DumpCommand(device=self._device, segment=LtssmFormatter.LOG_RESOURCE_ID,
                                   index1=self._dpn.encode_dpn(),
                                   index2=LtssmFormatter.LTSSM_LOGGER_TYPE,
                                   depth=self.DUMP_DEPTH, target_space=resourcedump_constants.ICMD_TARGET_PCI)
        try:
            dump_command.execute()
            segments = dump_command.get_segments(True)
        except Exception as exp:
            raise LtssmTraceException("Failed to dump {} from {}: {}".format(
                LtssmFormatter.LOG_RESOURCE_NAME, self._device, exp))

        if not segments:
            raise LtssmTraceException("Failed to dump {} from {}: the dump holds no segments".format(
                LtssmFormatter.LOG_RESOURCE_NAME, self._device))

        return segments

    def _decode(self, segments):
        manager_args = Namespace(verbose=0, out=None, out_dir=None, dump_file=None,
                                 resource_parser=AdbResourceParser, formatter=self._formatter_class,
                                 input_byte_order=RawData.DEFAULT_BYTE_ORDER)
        parser_args = Namespace(adb_file=self.ADB_FILE, manager=None)
        formatter_args = self._formatter_class.get_arg_parser().parse_args(self._formatter_argv())
        try:
            return ResourceParseManager(manager_args, parser_args, formatter_args, segments).get_output()
        except ResourceParseException as exp:
            raise LtssmTraceException("Cannot decode the LTSSM log: {}".format(exp))

    def _formatter_argv(self):
        return ["--device", self._device] if self._device else []
