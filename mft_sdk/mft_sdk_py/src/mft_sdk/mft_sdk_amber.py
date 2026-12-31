# Copyright (c) 2026 NVIDIA CORPORATION & AFFILIATES. ALL RIGHTS RESERVED.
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

import json
from ctypes import POINTER, byref, c_char, c_char_p, c_uint, c_void_p, sizeof
from enum import IntEnum
from typing import List, Optional, Sequence

from .mft_sdk_core import LIB
from .mft_sdk_errors import MstStatus, check_status
from .mft_sdk_telemetry import TelemetryPortType, _port_selection
from .mft_sdk_telemetry_types import MstTelemetryContext
from .mft_sdk_types import CountedArray, MstDevice, MftSdkStruct

MST_AMBER_PORT_MAX_LENGTH = 32
MST_AMBER_FIELD_NAME_MAX = 64
MST_AMBER_VALUE_MAX = 64
MST_AMBER_VERSION_MAX = 16


class AmberSheet(IntEnum):
    """amBER sheets, also the indexes mlxlink's --amber_index accepts."""

    GENERAL = 1
    INDEXES = 2
    LINK_STATUS = 3
    MODULE_STATUS = 4
    SYSTEM = 5
    HDR_SERDES = 6
    NDR_SERDES = 7
    PORT_COUNTERS = 8
    TROUBLESHOOTING = 9
    PHY_OP = 10
    LINK_UP = 11
    LINK_DOWN = 12
    TEST_MODE = 13
    MODULE_TEST_MODE = 14
    EXT_MODULE_STATUS = 16
    SERDES_5NM_GEN7 = 17
    RECOVERY_COUNTERS = 20
    SERDES_5NM_GEN8 = 21


class MstAmberContext(MstTelemetryContext):
    """Context an amber call takes.

    Extends MstTelemetryContext, which carries the port selection (label_port, port_type and
    the PCIe DPN) with the same meaning as for telemetry. An empty label_port collects every
    port of a switch device, a single port on an HCA. An empty sheet_ids collects every sheet, and an
    empty field_names collects every field.
    """
    sheet_ids: List[int] = CountedArray(count="sheet_count", count_c_type=c_uint, element_c_type=c_uint)
    field_names: List[bytes] = CountedArray(count="field_count", count_c_type=c_uint, element_c_type=c_char_p)


class MstAmberField(MftSdkStruct):
    """One field collected from an amBER sheet."""
    sheet_id: int = c_uint
    field_name: str = c_char * MST_AMBER_FIELD_NAME_MAX
    value: str = c_char * MST_AMBER_VALUE_MAX


class MstAmberPort(MftSdkStruct):
    """The amBER fields collected for one port."""
    label_port: str = c_char * MST_AMBER_PORT_MAX_LENGTH
    fields: List[MstAmberField] = CountedArray(count="field_count", count_c_type=c_uint)


class MstAmberReport(MftSdkStruct):
    """A full amBER report, one entry per collected port."""
    amber_version: str = c_char * MST_AMBER_VERSION_MAX
    ports: List[MstAmberPort] = CountedArray(count="port_count", count_c_type=c_uint)


LIB.mstGetAmberJson.argtypes = [MstDevice, POINTER(MstAmberContext.c_type), POINTER(c_char_p)]
LIB.mstGetAmberJson.restype = c_uint  # MstStatus
LIB.mstFreeJsonString.argtypes = [c_void_p]
LIB.mstGetAmberReport.argtypes = [
    MstDevice, POINTER(MstAmberContext.c_type), POINTER(MstAmberReport.c_type)]
LIB.mstGetAmberReport.restype = c_uint  # MstStatus
LIB.mstFreeAmberReport.argtypes = [POINTER(MstAmberReport.c_type)]
LIB.mstFreeAmberReport.restype = None  # void
LIB.mstGetAmberFieldNamesJson.argtypes = [POINTER(c_uint), c_uint, POINTER(c_char_p)]
LIB.mstGetAmberFieldNamesJson.restype = c_uint  # MstStatus


def _build_amber_context(port: str, sheets: Sequence[int], fields: Sequence[str] = (), *, port_type: TelemetryPortType = TelemetryPortType.NETWORK,
                         depth: Optional[int] = None, pcie_index: Optional[int] = None, node: Optional[int] = None):
    if isinstance(fields, (str, bytes)):
        raise TypeError("fields must be a sequence of field names, not a single string")
    return MstAmberContext(size=sizeof(MstAmberContext.c_type), label_port=port, sheet_ids=list(sheets),
                           field_names=[field.encode('utf-8') for field in fields],
                           **_port_selection(port, port_type, depth, pcie_index, node)).to_c()


def mstGetAmberJson(device_handle: MstDevice, port: str = "", sheets: Sequence[int] = (),
                    fields: Sequence[str] = (), *,
                    port_type: TelemetryPortType = TelemetryPortType.NETWORK, depth: Optional[int] = None,
                    pcie_index: Optional[int] = None, node: Optional[int] = None) -> dict:
    """Collect amBER as a JSON dict keyed by port; empty port/sheets/fields collect all ports/sheets/fields."""
    context = _build_amber_context(port, sheets, fields, port_type=port_type, depth=depth, pcie_index=pcie_index, node=node)
    json_ptr = c_char_p()
    status = LIB.mstGetAmberJson(device_handle, byref(context), byref(json_ptr))
    check_status(MstStatus(status), device_handle)
    try:
        if not json_ptr.value:
            return {}
        return json.loads(json_ptr.value.decode('utf-8'))
    finally:
        if json_ptr.value:
            LIB.mstFreeJsonString(json_ptr)


def mstGetAmberReport(device_handle: MstDevice, port: str = "", sheets: Sequence[int] = (),
                      fields: Sequence[str] = (), *,
                      port_type: TelemetryPortType = TelemetryPortType.NETWORK, depth: Optional[int] = None,
                      pcie_index: Optional[int] = None, node: Optional[int] = None) -> dict:
    """Collect amBER as {"amber_version": str, "ports": [...]}; empty port/sheets/fields collect all.

    Each entry in "ports" is {"label_port": str, "fields": [{"sheet_id": int, "field_name": str,
    "value": str}, ...]}, mirroring one MstAmberPort.
    """
    context = _build_amber_context(port, sheets, fields, port_type=port_type, depth=depth, pcie_index=pcie_index, node=node)
    report = MstAmberReport.c_type()
    status = LIB.mstGetAmberReport(device_handle, byref(context), byref(report))
    check_status(MstStatus(status), device_handle)
    try:
        return MstAmberReport.from_c(report).as_dict()
    finally:
        LIB.mstFreeAmberReport(byref(report))


def mstGetAmberFieldNamesJson(sheets: Sequence[int] = ()) -> dict:
    """List the valid amBER field names, grouped by sheet, as a dict; needs no device.

    An empty sheets lists every sheet. A numbered field keeps its range, for example "Raw_BER_lane{N:0-7}".
    """
    sheet_ids = (c_uint * len(sheets))(*sheets) if sheets else None
    json_ptr = c_char_p()
    status = LIB.mstGetAmberFieldNamesJson(sheet_ids, len(sheets), byref(json_ptr))
    check_status(MstStatus(status))
    try:
        return json.loads(json_ptr.value.decode('utf-8'))
    finally:
        if json_ptr.value:
            LIB.mstFreeJsonString(json_ptr)
