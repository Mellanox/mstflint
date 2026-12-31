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
# mstltssm.py
# Prints the PCIe LTSSM history logged by a device
#
#######################################################
import sys

if sys.version_info[0] < 3:
    print("Error: This tool supports python 3.x only. Exiting...")
    exit(1)

import os  # noqa: E402

sys.path.append(os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "resourcetools"))

import tools_version  # noqa: E402
from nvltssm_lib.LtssmTraceCli import LtssmTraceCli  # noqa: E402
from nvltssm_lib.LtssmTraceException import LtssmTraceException  # noqa: E402
from nvltssm_lib.LtssmTraceManager import LtssmTraceManager  # noqa: E402


class LtssmTrace:
    """This class is responsible for the LTSSM trace UI by handling the user inputs
       and running the requested trace.
    """

    @classmethod
    def run(cls):
        tool_name = os.path.basename(__file__).split('.')[0]
        args = LtssmTraceCli.parse_args(tool_name, tools_version.GetVersionString(tool_name, None))

        manager = LtssmTraceManager(args.formatter, device=args.device, input_file=args.input_file, dpn=args.dpn)
        output = "\n".join(manager.get_output()) + "\n"

        if args.out_file:
            with open(args.out_file, "w") as out_file:
                out_file.write(output)
        else:
            sys.stdout.write(output)


def main():
    try:
        LtssmTrace.run()
    except LtssmTraceException as exp:
        print("-E- {}".format(exp))
        return 1
    except KeyboardInterrupt:
        print("\n-E- Interrupted")
        return 1

    return 0


if __name__ == "__main__":
    sys.exit(main())
