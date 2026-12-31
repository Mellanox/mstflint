# Copyright (c) 2023 NVIDIA CORPORATION & AFFILIATES. ALL RIGHTS RESERVED.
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

from segments.Segment import Segment
from segments.SegmentFactory import SegmentFactory
from resourcedump_lib.utils import constants

import struct
import sys


class CommandSegment(Segment):
    """this class is responsible for holding command segment data.
    """

    _segment_type_id = constants.RESOURCE_DUMP_SEGMENT_TYPE_COMMAND

    command_struct = struct.Struct('HHIIHH')

    def __init__(self, data=None, segment_id=None, vhca_id=None, index1=None, index2=None, num_of_obj1=None,
                 num_of_obj2=None):
        """initialize the class by setting the class data.
        given data, the command fields are unpacked from it. given no data, the segment
        is built out of the given fields, 0 for each one left out.
        """
        super().__init__(data)
        self.segment_id, self.vhca_id, self.index1, self.index2, self.num_of_obj1, self.num_of_obj2 = \
            self.init_fields(data, (segment_id, vhca_id, index1, index2, num_of_obj1, num_of_obj2),
                             self.pack_command, self.unpack_command)  # TODO: for optimization move this line to later stage, before parsing

    def unpack_command(self):
        fields = self.command_struct.unpack_from(self.raw_data, self.segment_header_struct.size)
        segment_id, vhca_id, index1, index2, num_of_obj1, num_of_obj2 = fields if sys.byteorder == 'big' \
            else (fields[1], fields[0], fields[2], fields[3], fields[5], fields[4])
        return segment_id, vhca_id, index1, index2, num_of_obj1, num_of_obj2

    @classmethod
    def pack_command(cls, segment_id, vhca_id, index1, index2, num_of_obj1, num_of_obj2):
        """pack the command fields, the inverse of unpack_command.
        """
        fields = (segment_id, vhca_id, index1, index2, num_of_obj1, num_of_obj2) if sys.byteorder == 'big' \
            else (vhca_id, segment_id, index1, index2, num_of_obj2, num_of_obj1)
        return cls.command_struct.pack(*fields)

    def additional_title_info(self):
        """return index1 and index2 if exists in the segment.
        """
        return " ; index1 = {0}, index2 = {1}".format(hex(self.index1), hex(self.index2))


SegmentFactory.register(constants.RESOURCE_DUMP_SEGMENT_TYPE_COMMAND, CommandSegment)
