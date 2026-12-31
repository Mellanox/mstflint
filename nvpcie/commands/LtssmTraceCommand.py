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

import sys

from commands.PcieSwCommand import PcieSwCommand
from commands.CommandFactory import CommandFactory
from nvltssm_lib.LtssmTraceCli import LtssmTraceCli
from nvltssm_lib.LtssmTraceManager import LtssmTraceManager
from resourceparse_lib.formatters.LtssmFormatter import LtssmFormatter


class LtssmTraceCommand(PcieSwCommand):
    """This class decode the PCIe LTSSM history the device logged and present it.

    The history is read through the PCIE_PCI_LOG resource dump, either of the
    device or of a dump taken earlier.

    The decode itself belongs to the "mstltssm" tool, which this command drives
    at the python level: same arguments, same reader, same report.
    """

    COMMAND_NAME = "ltssm"
    COMMAND_GROUP = "trace"
    DESCRIPTION = "decode the PCIe LTSSM history"

    @classmethod
    def set_argument_parser(cls, parser):
        super().set_argument_parser(parser)
        LtssmTraceCli.add_arguments(parser, parser.add_argument_group('link selection arguments'), parser)

    @classmethod
    def validate_arguments(cls, arguments):
        LtssmTraceCli.validate_args(arguments, cls._arg_parser)

    def __init__(self, device, input_file=None, dpn=None, out_file=None):
        self._device = device
        self._input_file = input_file
        self._dpn = dpn
        self._out_file = out_file
        self._trace_manager = None

    def run(self):
        self._trace_manager = LtssmTraceManager(LtssmFormatter, device=self._device,
                                                input_file=self._input_file, dpn=self._dpn)
        output = "\n".join(self._trace_manager.get_output()) + "\n"

        if self._out_file:
            with open(self._out_file, "w") as out_file:
                out_file.write(output)
        else:
            sys.stdout.write(output)

        return 0


CommandFactory.register(LtssmTraceCommand.COMMAND_NAME, LtssmTraceCommand)
