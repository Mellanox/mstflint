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
from argparse import ArgumentParser, ArgumentTypeError, Namespace, RawDescriptionHelpFormatter
import os

from nvltssm_lib.LtssmTraceException import LtssmTraceException
from resourceparse_lib.ResourceParseManager import ResourceParseManager
from resourceparse_lib.formatters.LtssmDpn import LtssmDpn
from resourceparse_lib.formatters.LtssmFormatter import LtssmFormatter
from resourceparse_lib.formatters.LtssmLegacyFormatter import LtssmLegacyFormatter
from resourceparse_lib.parsers.AdbResourceParser import AdbResourceParser
from resourceparse_lib.resource_data.RawData import RawData
from resourceparse_lib.utils.Exceptions import ResourceParseException
from tools_arg_types import verify_input_file, verify_output_file


class LtssmTraceManager:
    """Turns a device or a dump plus a link selection into the report lines of a formatter."""

    DESCRIPTION = \
        """Description:
    This tool decodes the PCIe LTSSM history a device logged for one of its links,
    and prints the state transitions oldest first. The log is read through the
    PCIE_PCI_LOG resource dump, from the device or from a "resourcedump" output.
"""
    FORMATTERS = {"legacy": LtssmLegacyFormatter, "report": LtssmFormatter}
    DEFAULT_FORMATTER = "report"
    OPTION_STRINGS = {
        "device": ("-d", "--device"),
        "input_file": ("-i", "--input-file", "--dump-file"),
        "dpn": ("--dpn",),
        "formatter": ("-f", "--formatter"),
        "out_file": ("-o", "--out"),
    }
    OPTION_SEPARATOR = "/"
    ADB_FILE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "data", "pcie_ltssm.adb")
    DEFAULT_DPN = "0/0/0"
    DUMP_DEPTH = 0
    MISSING_INPUT_ERROR = "one of the arguments {} {} is required"
    CONFLICTING_OPTION_ERROR = "argument {}: not allowed with argument {}"
    INVALID_DPN_ERROR = "invalid DPN '{}', expected depth/pcie_index/node, e.g. 0/0/0"
    INVALID_FORMATTER_ERROR = "invalid formatter type"
    DUMP_RESOURCE_ERROR = "Failed to dump {} from {}: {}"
    READ_RESOURCE_DUMP_ERROR = "Failed to read {} as a resource dump: {}"
    NO_SEGMENTS_ERROR = "Failed to read {} as a resource dump: it holds no segments"
    EMPTY_DUMP_ERROR = "Failed to dump {} from {}: the dump holds no segments"
    DECODE_ERROR = "Cannot decode the LTSSM log: {}"

    _arg_parser = None

    def __init__(self, formatter_class, device=None, input_file=None, dpn=None):
        self._formatter_class = formatter_class
        self._device = device
        self._input_file = input_file
        self._dpn = dpn if dpn is not None else LtssmDpn(self.DEFAULT_DPN)

    @classmethod
    def parse_args(cls, prog, version, argv=None):
        cls._init_arg_parser(prog, version)
        args = cls._arg_parser.parse_args(argv)
        cls.validate_args(args, cls._arg_parser)

        return args

    @classmethod
    def _init_arg_parser(cls, prog, version):
        cls._arg_parser = ArgumentParser(prog=prog, description=cls.DESCRIPTION, add_help=False,
                                         formatter_class=RawDescriptionHelpFormatter)

        required_args = cls._arg_parser.add_argument_group('required arguments')
        link_args = cls._arg_parser.add_argument_group('link selection arguments')
        optional_args = cls._arg_parser.add_argument_group('optional arguments')

        cls._add_argument(required_args, "device", help='The device to read the log from')
        cls.add_arguments(required_args, link_args, optional_args)
        cls._add_argument(optional_args, "formatter", type=cls.formatter_type,
                          default=cls.FORMATTERS[cls.DEFAULT_FORMATTER],
                          help="Available options: {}. Default: '{}'".format(list(cls.FORMATTERS.keys()),
                                                                             cls.DEFAULT_FORMATTER))
        optional_args.add_argument('--version', action='version', help="Shows the tool's version and exit",
                                   version=version)
        optional_args.add_argument("-h", "--help", action="help", help="show this help message and exit")

    @classmethod
    def add_arguments(cls, input_args, link_args, optional_args):
        cls._add_argument(input_args, "input_file", metavar="FILENAME", type=verify_input_file,
                          help='Decode a dump taken earlier instead of dumping the device: a "resourcedump" '
                               'output of PCIE_PCI_LOG')

        cls._add_argument(link_args, "dpn", type=cls.dpn_type, metavar="D/P/N",
                          help='DPN of the link, as depth/pcie_index/node. On a device only. Default: 0/0/0')

        cls._add_argument(optional_args, "out_file", metavar="FILENAME", type=verify_output_file,
                          help='Write the output to FILENAME instead of the screen')

    @classmethod
    def _add_argument(cls, group, dest, **kwargs):
        group.add_argument(*cls.OPTION_STRINGS[dest], dest=dest, **kwargs)

    @classmethod
    def validate_args(cls, args, arg_parser):
        error = cls._input_error(args) or cls._input_dpn_error(args)
        if error:
            arg_parser.error(error)

    @classmethod
    def _input_error(cls, args):
        if args.device is None and args.input_file is None:
            return cls.MISSING_INPUT_ERROR.format(cls._option("device"), cls._option("input_file"))

        if args.device is not None and args.input_file is not None:
            return cls.CONFLICTING_OPTION_ERROR.format(cls._option("input_file"), cls._option("device"))

        return None

    @classmethod
    def _input_dpn_error(cls, args):
        if args.input_file is not None and args.dpn is not None:
            return cls.CONFLICTING_OPTION_ERROR.format(cls._option("dpn"), cls._option("input_file"))

        return None

    @classmethod
    def _option(cls, dest):
        return cls.OPTION_SEPARATOR.join(cls.OPTION_STRINGS[dest])

    @classmethod
    def dpn_type(cls, text):
        dpn = LtssmDpn(text)
        if not dpn.index1_holds():
            raise ArgumentTypeError(cls.INVALID_DPN_ERROR.format(text))

        return dpn

    @classmethod
    def formatter_type(cls, name):
        formatter_class = cls.FORMATTERS.get(name)
        if formatter_class is None:
            raise ArgumentTypeError(cls.INVALID_FORMATTER_ERROR)

        return formatter_class

    def get_output(self):
        if self._input_file:
            return self._decode(self._read_resource_dump())

        return self._decode(self._dump_resource())

    def _read_resource_dump(self):
        try:
            segments = RawData(self._input_file).to_segments(True)
        except Exception as exp:
            raise LtssmTraceException(self.READ_RESOURCE_DUMP_ERROR.format(self._input_file, exp))

        if not segments:
            raise LtssmTraceException(self.NO_SEGMENTS_ERROR.format(self._input_file))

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
            raise LtssmTraceException(self.DUMP_RESOURCE_ERROR.format(
                LtssmFormatter.LOG_RESOURCE_NAME, self._device, exp))

        if not segments:
            raise LtssmTraceException(self.EMPTY_DUMP_ERROR.format(LtssmFormatter.LOG_RESOURCE_NAME, self._device))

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
            raise LtssmTraceException(self.DECODE_ERROR.format(exp))

    def _formatter_argv(self):
        return ["--device", self._device] if self._device else []
