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

import re
import sys

from segments.SegmentFactory import SegmentFactory
from segments.ResourceSegment import ResourceSegment
from segments.Segment import Segment, unpack_segment_header
from resourcedump_lib.utils import constants as cs
from resourceparse_lib.utils.common_functions import is_resource_segment


class SegmentCreator:
    """this class is responsible for splitting  the raw data to segments and creating
    segments objects, and for creating resource segments objects out of their adb fields.
    """

    @classmethod
    def create_from_raw_data(cls, raw_data, aggregate=False):
        """convert segments data into a segments objects by using SegmentFactory.
        """
        try:
            segments = []
            starting_resource_type = None

            current_index = 0
            end_index = len(raw_data)
            while current_index < end_index:
                seg_size_dword, seg_id = unpack_segment_header(raw_data, current_index)

                if seg_size_dword == 0:
                    raise Exception("raw_data didn't get smaller - found segment_size = 0")

                seg_size = seg_size_dword * cs.DWORD_SIZE
                raw_seg = raw_data[current_index:current_index + seg_size]
                seg_type = cls.get_seg_type_for_register_segments(seg_id)
                seg = SegmentFactory.create(seg_type, raw_seg)
                seg.resource_type = seg_id

                is_resource_segment = isinstance(seg, ResourceSegment)
                to_aggregate = aggregate and is_resource_segment and seg.unpack_aggregate_bit()

                if not to_aggregate:
                    if is_resource_segment:
                        starting_resource_type = seg_id
                    segments.append(seg)
                else:
                    if not starting_resource_type or seg_id != starting_resource_type:
                        raise Exception("Aggregate bit on first or control segment is illegal")
                    else:
                        segments[-1].aggregate(seg)

                current_index += seg_size

        except Exception as e:
            raise Exception("Failed to create segments with error: {0}".format(e))
        return segments

    @classmethod
    def get_seg_type_for_register_segments(cls, seg_type):
        """This method check if the segment type is a reference segment
           and return the right type of that segment.
        """
        if is_resource_segment(seg_type):
            return cs.RESOURCE_DUMP_SEGMENT_TYPE_RESOURCE
        return seg_type

    @classmethod
    def create_resource_segment_from_adb(cls, seg_id, length, adb_obj, fields):
        """create a resource segment of seg_id, laid out as adb_obj defines that segment.

        length is the segment length in dwords, the resource segment prefix included.
        fields is a list of (layout_item_path, value) pairs, each value packed into the
        leaf field its path points at. A path element of an unlimited array is indexed
        as "name[index]".
        """
        root = adb_obj.segment_id_nodes_dict.get(seg_id)
        if root is None:
            raise Exception("The adb holds no segment of id {}".format(hex(seg_id)))

        prefix = (Segment.pack_segment_header(length, seg_id) + ResourceSegment.aggregate_dword_struct.pack(0) +
                  ResourceSegment.indices_struct.pack(0, 0))
        prefix_dwords = len(prefix) // cs.DWORD_SIZE
        if length < prefix_dwords:
            raise Exception("Segment {} length of {} dwords is shorter than its {} dwords prefix".format(
                root.name, length, prefix_dwords))

        payload = [0] * (length - prefix_dwords)
        for path, value in fields:
            cls._pack_field(payload, root, path, value)

        seg = ResourceSegment(prefix + b"".join(dword.to_bytes(cs.DWORD_SIZE, sys.byteorder) for dword in payload))
        seg.resource_type = seg_id
        return seg

    @classmethod
    def _pack_field(cls, payload, root, path, value):
        """pack value into the payload dwords at the leaf field path points at under root.
        A field narrower than a dword lies in one dword, starting at its bit offset counted
        from the least significant bit; a wider field fills whole dwords, the most
        significant first.
        """
        leaf, shift = cls._resolve_leaf(root, path)
        offset = leaf.offset - root.offset + shift
        bit_in_dword = offset % cs.DWORD_BITS
        narrow = leaf.size < cs.DWORD_BITS
        crosses_dword = (bit_in_dword + leaf.size > cs.DWORD_BITS) if narrow else \
            (bit_in_dword != 0 or leaf.size % cs.DWORD_BITS != 0)
        if crosses_dword:
            raise Exception("Segment {} field {} of {} bits at bit offset {} crosses a dword boundary".format(
                root.name, path, leaf.size, offset))

        if narrow:
            dwords = [(value & ((1 << leaf.size) - 1)) << bit_in_dword]
        else:
            num_of_dwords = leaf.size // cs.DWORD_BITS
            dwords = [(value >> (cs.DWORD_BITS * (num_of_dwords - 1 - index))) & ((1 << cs.DWORD_BITS) - 1)
                      for index in range(num_of_dwords)]

        first_dword = offset // cs.DWORD_BITS
        if first_dword + len(dwords) > len(payload):
            raise Exception("Segment {} field {} lies beyond the segment length of {} dwords".format(
                root.name, path, len(payload)))
        for index, dword in enumerate(dwords):
            payload[first_dword + index] |= dword

    @classmethod
    def _resolve_leaf(cls, root, path):
        """return the leaf layout item path points at under root, and the bit shift of
        the unlimited array elements on the way, which the layout item offset leaves out.
        """
        item = root
        shift = 0
        for part in path.split("."):
            child = item.get_child_by_path(part)
            if child is None:
                child, index = cls._unlimited_array_element(item, part)
                if child is None:
                    raise Exception("Segment {} holds no {} field".format(root.name, path))
                shift += index * child.size
            item = child

        if item.subItems:
            raise Exception("Segment {} field {} is not a leaf field".format(root.name, path))
        return item, shift

    @classmethod
    def _unlimited_array_element(cls, item, part):
        """return the unlimited array child of item that part indexes as "name[index]"
        and the index, or (None, None) when part names no such element.
        """
        match = re.match(r"^(?P<name>[^\[\]]+)\[(?P<index>\d+)\]$", part)
        if not match:
            return None, None

        array = item.get_child_by_path(match.group("name"))
        if array is None or not array.is_unlimited_array:
            return None, None
        return array, int(match.group("index"))
