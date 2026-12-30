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
# LtssmDpn.py
# The DPN of a PCIe link, as a PCIE_PCI_LOG request carries it
#
#######################################################


class LtssmDpn:
    """The depth/pcie_index/node of a PCIe link, which index1 of a PCIE_PCI_LOG request carries."""

    TEXT_SEPARATOR = "/"
    TEXT_FORMAT = "{}/{}/{}"
    TEXT_PARTS = 3

    DEPTH_START_BIT = 24
    DEPTH_MASK = 0x3f
    PCIE_INDEX_START_BIT = 16
    PCIE_INDEX_MASK = 0xff
    NODE_START_BIT = 8
    NODE_MASK = 0xff
    DPN_FIELDS = ((DEPTH_START_BIT, DEPTH_MASK), (PCIE_INDEX_START_BIT, PCIE_INDEX_MASK),
                  (NODE_START_BIT, NODE_MASK))
    DPN_VERSION_START_BIT = 30
    DPN_VERSION_MASK = 0x1
    DPN_AWARE = 0x1

    def __init__(self, dpn):
        self.depth = None
        self.pcie_index = None
        self.node = None
        if isinstance(dpn, str):
            self.from_text(dpn)
        else:
            self.from_int(dpn)

    def from_text(self, text):
        parts = text.split(self.TEXT_SEPARATOR)
        if len(parts) != self.TEXT_PARTS or not all(part.isdecimal() for part in parts):
            return

        self.depth, self.pcie_index, self.node = (int(part) for part in parts)

    def from_int(self, index1):
        if ((index1 >> self.DPN_VERSION_START_BIT) & self.DPN_VERSION_MASK) != self.DPN_AWARE:
            return

        self.depth, self.pcie_index, self.node = ((index1 >> start_bit) & mask for start_bit, mask in self.DPN_FIELDS)

    def index1_holds(self):
        parts = self._dpn_parts()
        return None not in parts and all(0 <= part <= mask for part, (_, mask) in zip(parts, self.DPN_FIELDS))

    def encode_dpn(self):
        index1 = self.DPN_AWARE << self.DPN_VERSION_START_BIT
        for part, (start_bit, mask) in zip(self._dpn_parts(), self.DPN_FIELDS):
            index1 |= (part & mask) << start_bit

        return index1

    def __str__(self):
        return self.TEXT_FORMAT.format(self.depth, self.pcie_index, self.node)

    def _dpn_parts(self):
        return self.depth, self.pcie_index, self.node
