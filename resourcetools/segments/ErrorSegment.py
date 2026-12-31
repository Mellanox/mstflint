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
from resourceparse_lib.utils.common_functions import reverse_string_endian
from resourcedump_lib.utils import constants

import struct
import sys


class ErrorSegment(Segment):
    """this class is responsible for holding error segment data.
    """

    message_name = "Error message"
    _segment_type_id = constants.RESOURCE_DUMP_SEGMENT_TYPE_ERROR

    error_struct = struct.Struct('HHII32s')

    def __init__(self, data=None, syndrome_id=None, error_message=None):
        """initialize the class by setting the class data.
        given data, the error fields are unpacked from it, both None when it carries no
        error data. given no data, the segment is built out of the given fields, 0 or
        empty for each one left out.
        """
        super().__init__(data)
        self.syndrome_id, self.error_message = self.init_fields(data, (syndrome_id, error_message), self.pack_error,
                                                                self._unpack_present_error, defaults=(0, ""))

    def get_messages(self):
        if self.error_message is not None:
            self.add_message("{}{} = {}".format(self.message_name, " ({})".format(self.syndrome_id) if self.syndrome_id else "", self.error_message))

        return self._messages

    def _unpack_present_error(self):
        if len(self.raw_data) <= self.segment_header_struct.size:
            return None, None
        return self.unpack_error()

    def unpack_error(self):
        fields = self.error_struct.unpack_from(self.raw_data, self.segment_header_struct.size)
        if sys.byteorder == 'big':
            syndrome_id = fields[1]
            error_message = fields[4]
        else:
            syndrome_id = fields[0]
            error_message = reverse_string_endian(fields[4])
        # syndrome_id, error_message = fields[1], fields[4]
        error_message = error_message.decode('utf-8', errors='replace').replace('\x00', '')
        return syndrome_id, error_message

    @classmethod
    def pack_error(cls, syndrome_id, error_message):
        """pack the error fields, the inverse of unpack_error.
        the message is cut or zero padded to the size the segment holds.
        """
        if sys.byteorder == 'big':
            return cls.error_struct.pack(0, syndrome_id, 0, 0, error_message.encode('utf-8'))
        padded = cls.error_struct.pack(0, 0, 0, 0, error_message.encode('utf-8'))
        message = cls.error_struct.unpack(padded)[-1]
        return cls.error_struct.pack(syndrome_id, 0, 0, 0, reverse_string_endian(message))


SegmentFactory.register(constants.RESOURCE_DUMP_SEGMENT_TYPE_ERROR, ErrorSegment)
