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


class InfoSegment(Segment):
    """this class is responsible for holding info segment data.
    """

    _segment_type_id = constants.RESOURCE_DUMP_SEGMENT_TYPE_INFO
    INFO_SEGMENT_FMT_BE = "3sBII"
    INFO_SEGMENT_FMT_LE = "B3sII"

    FW_MAJOR_SHIFT = 24
    FW_MINOR_SHIFT = 16
    FW_VERSION_PART_MASK = 0xff
    FW_SUBMINOR_MASK = 0xffff
    FW_VERSION_FORMAT = "{0:02d}.{1:02d}.{2:04d}"

    info_segment_struct = struct.Struct(INFO_SEGMENT_FMT_BE if sys.byteorder == 'big' else INFO_SEGMENT_FMT_LE)

    def __init__(self, data=None, dump_version=None, hw_version=None, fw_version=None):
        """initialize the class by setting the class data.
        given data, the info fields are unpacked from it, all None when it carries no
        info data. given no data, the segment is built out of the given fields, 0 for
        each one left out.
        """
        super().__init__(data)
        self.dump_version, self.hw_version, self.fw_version = self.init_fields(
            data, (dump_version, hw_version, fw_version), self.pack_info, self._unpack_present_info)

    def get_version(self):
        if self.fw_version is None:
            return ""
        return "{}.{}.{}".format(self.dump_version, self.hw_version, self.fw_version)

    def get_display_fw_version(self):
        """This method return the firmware version of the device at the format
        XX.XX.XXXX, or an empty string when the segment carries no firmware version,
        no info data or a zero version, which no firmware reports.

        get_version() joins the three numbers of the segment for the adb name
        comparison; this is the firmware version alone, out of its own dword.
        """
        if not self.fw_version:
            return ""
        return self.FW_VERSION_FORMAT.format((self.fw_version >> self.FW_MAJOR_SHIFT) & self.FW_VERSION_PART_MASK,
                                             (self.fw_version >> self.FW_MINOR_SHIFT) & self.FW_VERSION_PART_MASK,
                                             self.fw_version & self.FW_SUBMINOR_MASK)

    def _unpack_present_info(self):
        if len(self.raw_data) <= self.segment_header_struct.size:
            return None, None, None
        return self.unpack_info()

    def unpack_info(self):
        fields = self.info_segment_struct.unpack_from(self.raw_data, self.segment_header_struct.size)
        dump_version = fields[1] if sys.byteorder == 'big' else fields[0]
        hw_version, fw_version = fields[2:]
        return dump_version, hw_version, fw_version

    @classmethod
    def pack_info(cls, dump_version, hw_version, fw_version):
        """pack the info fields, the inverse of unpack_info.
        """
        reserved = b""
        first_dword = (reserved, dump_version) if sys.byteorder == 'big' else (dump_version, reserved)
        return cls.info_segment_struct.pack(*first_dword, hw_version, fw_version)


SegmentFactory.register(constants.RESOURCE_DUMP_SEGMENT_TYPE_INFO, InfoSegment)
