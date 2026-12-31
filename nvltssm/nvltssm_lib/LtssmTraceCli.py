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
# LtssmTraceCli.py
# Defines and checks the command line of an LTSSM trace
#
#######################################################
from argparse import ArgumentParser, ArgumentTypeError, RawDescriptionHelpFormatter

from resourceparse_lib.formatters.LtssmDpn import LtssmDpn
from resourceparse_lib.formatters.LtssmFormatter import LtssmFormatter
from resourceparse_lib.formatters.LtssmLegacyFormatter import LtssmLegacyFormatter
from tools_arg_types import verify_input_file, verify_output_file


class LtssmTraceCli:
    """Defines the arguments of an LTSSM trace and refuses the combinations it cannot run.

    mstltssm builds its whole parser here, while a tool that hosts the trace as one of its
    commands adds the same arguments to its own parser and checks them the same way.
    """

    DESCRIPTION = \
        """Description:
    This tool decodes the PCIe LTSSM history a device logged for one of its links,
    and prints the state transitions oldest first. The log is read through the
    PCIE_PCI_LOG resource dump, from the device or from a "resourcedump" output.
"""
    FORMATTERS = {"legacy": LtssmLegacyFormatter, "report": LtssmFormatter}
    DEFAULT_FORMATTER = "report"
    CONFLICTING_OPTION_ERROR = "argument {}: not allowed with argument {}"

    _arg_parser = None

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

        required_args.add_argument("-d", "--device", help='The device to read the log from')
        cls.add_arguments(required_args, link_args, optional_args)
        optional_args.add_argument("-f", "--formatter", type=cls.formatter_type,
                                   default=cls.FORMATTERS[cls.DEFAULT_FORMATTER],
                                   help="Available options: {}. Default: '{}'".format(list(cls.FORMATTERS.keys()),
                                                                                      cls.DEFAULT_FORMATTER))
        optional_args.add_argument('--version', action='version', help="Shows the tool's version and exit",
                                   version=version)
        optional_args.add_argument("-h", "--help", action="help", help="show this help message and exit")

    @classmethod
    def add_arguments(cls, input_args, link_args, optional_args):
        input_args.add_argument("-i", "--input-file", "--dump-file", metavar="FILENAME", type=verify_input_file,
                                help='Decode a dump taken earlier instead of dumping the device: a "resourcedump" '
                                     'output of PCIE_PCI_LOG')

        link_args.add_argument("--dpn", type=cls.dpn_type, metavar="D/P/N",
                               help='DPN of the link, as depth/pcie_index/node. On a device only. Default: 0/0/0')

        optional_args.add_argument("-o", "--out", dest="out_file", metavar="FILENAME", type=verify_output_file,
                                   help='Write the output to FILENAME instead of the screen')

    @classmethod
    def validate_args(cls, args, arg_parser):
        error = cls._input_error(args) or cls._input_dpn_error(args)
        if error:
            arg_parser.error(error)

    @classmethod
    def _input_error(cls, args):
        if args.device is None and args.input_file is None:
            return "one of the arguments -d/--device -i/--input-file/--dump-file is required"

        if args.device is not None and args.input_file is not None:
            return cls.CONFLICTING_OPTION_ERROR.format("-i/--input-file/--dump-file", "-d/--device")

        return None

    @classmethod
    def _input_dpn_error(cls, args):
        if args.input_file is not None and args.dpn is not None:
            return cls.CONFLICTING_OPTION_ERROR.format("--dpn", "-i/--input-file/--dump-file")

        return None

    @classmethod
    def dpn_type(cls, text):
        dpn = LtssmDpn(text)
        if not dpn.index1_holds():
            raise ArgumentTypeError("invalid DPN '{}', expected depth/pcie_index/node, e.g. 0/0/0".format(text))

        return dpn

    @classmethod
    def formatter_type(cls, name):
        formatter_class = cls.FORMATTERS.get(name)
        if formatter_class is None:
            raise ArgumentTypeError("invalid formatter type")

        return formatter_class
