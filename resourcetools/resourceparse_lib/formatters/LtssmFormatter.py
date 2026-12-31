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
# LtssmFormatter.py
# The LTSSM log of a PCIE_PCI_LOG dump as a readable history report
#
#######################################################
import re
from enum import IntEnum, auto

from resourceparse_lib.formatters.SegmentFormatter import SegmentFormatter, FORMATTER_CLASSES
from resourceparse_lib.formatters.LtssmDpn import LtssmDpn
from resourceparse_lib.formatters.LtssmRing import LtssmEntry, LtssmRing
from resourceparse_lib.utils import constants as cs
from resourceparse_lib.utils.common_functions import is_resource_segment
from resourceparse_lib.utils.Exceptions import ResourceParseException


class LtssmFormatter(SegmentFormatter):
    """This class presents the LTSSM log of a PCIE_PCI_LOG dump as a column-aligned history table."""

    FORMATTER_TYPE = "ltssm"

    class Section(IntEnum):
        PCIE_LTSSM_CONTROL = auto()
        CURRENT_STATE = auto()
        PCIE_LTSSM_DATA = auto()
        ENTRY = auto()

    class LtssmLoggerHeader:
        __slots__ = ["device", "dpn", "fw_version", "num_of_slots", "current_index"]

        TITLE = "LTSSM history of DPN {}"
        DEVICE = "Device: {}"
        FW_VERSION = "FW version: {}"
        RING = "Ring: {} slots, oldest first, next write slot {}, tick {} ns"

        def __init__(self, device):
            self.device = device
            self.dpn = cs.LABEL_NOT_AVAILABLE
            self.fw_version = cs.LABEL_NOT_AVAILABLE
            self.num_of_slots = 0
            self.current_index = None

        def format_header(self):
            return [self.TITLE.format(self.dpn), self.DEVICE.format(self.device),
                    self.FW_VERSION.format(self.fw_version),
                    self.RING.format(self.num_of_slots, self.current_index, LtssmEntry.TICK_NS)]

    Fields = LtssmEntry.Fields

    LOG_RESOURCE_NAME = "PCIE_PCI_LOG"
    LOG_RESOURCE_ID = 0x1801
    LTSSM_LOGGER_TYPE = 0x0
    LOGGER_CONTROL_SEGMENT_ID = 0x1802
    LOGGER_DATA_SEGMENT_ID = 0x1803

    LOG_SIZE_FIELD = "log_size"
    CURRENT_INDEX_FIELD = "current_index"
    LTSSM_VERSION_FIELD = "ltssm_version"
    CURRENT_STATE_FIELD = "current_state"
    DETAILS_FIELD = "details"
    TRANSITION_FIELD = "transition"
    ENTRY_FIELD = "entry"
    XPL_VERSION = "XPL"
    NOTABLE_STATES_ATTR = "notable_states"

    CONTROL_SEGMENT = "control"
    DATA_SEGMENT = "data"
    MESSAGE_SEGMENT_TYPES = (cs.RESOURCE_DUMP_SEGMENT_TYPE_ERROR,
                             cs.RESOURCE_DUMP_SEGMENT_TYPE_NOTICE)
    SEGMENT_MESSAGE_PADDING = "\x00 \t\r\n"
    MESSAGE_SEPARATOR = " | "
    ENUM_VALUE_PATTERN = re.compile(r"^\((?P<symbol>\S+) = (?P<value>\S+)\)$")

    NO_REQUEST_ERROR = "the dump states no request, so nothing in it establishes that it holds " \
                       "the LTSSM log of {0}"
    FOREIGN_RESOURCE_ERROR = "the dump answers a request for resource {0} rather than for {1}, " \
                             "so it holds no LTSSM log"
    FOREIGN_LOG_ERROR = "the dump answers a request for log type {0} of {1} rather than for the LTSSM log"
    MISSING_SEGMENT_ERROR = "the dump holds no LTSSM {0} segment"
    SEGMENT_MESSAGES_ERROR = "{0}; the firmware states: {1}"
    CURRENT_FW_EVENT_ERROR = "the current state of the link is {0}, the code the firmware logs its events " \
                             "under rather than an LTSSM state"
    UNSUPPORTED_VERSION_ERROR = "the LTSSM log is in the {0} format, and only the {1} format is decoded"

    SEGMENT_MESSAGE = "Firmware message: {}"
    ROW = "{:>4}  {} {}"
    ANNOTATION = "      -- {} --"
    ANNOTATION_PREFIXES = ("LTSSM_", "LTSSM_FW_EVENT_")
    SYMBOL_WORD_SEPARATOR = "_"
    ANNOTATION_WORD_SEPARATOR = " "
    COLUMNS = ("Slot", "Speed", "Width", "State", "Exit reason", "Dwell")
    COLUMN_FIELDS = ((Fields.SPEED,), (Fields.WIDTH,), (Fields.STATE, Fields.FW_EVENT),
                     (Fields.REASON, Fields.FW_EVENT_PARAMETER))
    STATE_FIELDS = (Fields.STATE, Fields.FW_EVENT)
    SEPARATOR_MARK = "-"
    DWELL_SEPARATOR = "------------"
    STATE = "0x{:02x} {}"
    CODE = "0x{:02x}"
    PARAMETER = "parameter 0x{:02x}"
    SPEED_CHANGE = "Speed change: {} -> {}"
    WIDTH_CHANGE = "Width change: {} -> {}"
    DWELL = "{:.2f} ms"
    DWELL_SATURATED = "{:.2f} ms or more"
    CURRENT_SLOT = "CUR"
    FW_EVENT_SPEED = "FW"
    ABSENT = "-"

    @classmethod
    def get_arg_parser(cls, prog=None):
        arg_parser = super().get_arg_parser(prog)
        optional_named = arg_parser.add_argument_group('optional arguments')
        optional_named.add_argument("--device", default=cs.LABEL_NOT_AVAILABLE,
                                    help='The device the LTSSM log was read from, for the report header')

        return arg_parser

    @staticmethod
    def get_description():
        return \
            """        This formatter presents the LTSSM log of a PCIE_PCI_LOG dump as a
        column-aligned history table, oldest transition first.
"""

    def __init__(self, formatter_args):
        super().__init__(formatter_args)
        self._logger_header = self.LtssmLoggerHeader(formatter_args.device)
        self._request_resource_id = None
        self._logger_type = None
        self._log_size = None
        self._ltssm_version = None
        self._segment_messages = []
        self._segment_type = None
        self._current_section = None
        self._entry = None
        self._entries = []
        self._current_state = None
        self._text_widths = {}
        self._column_widths = ()

    def format_segment_header(self, seg_type, seg_name, additional_info, seg):
        self._segment_type = seg_type
        if seg_type == cs.RESOURCE_DUMP_SEGMENT_TYPE_COMMAND:
            self._request_resource_id = seg.unpack_command()[0]
            self._logger_type = seg.index2
        elif seg_type == cs.RESOURCE_DUMP_SEGMENT_TYPE_INFO:
            self._logger_header.fw_version = seg.get_display_fw_version() or cs.LABEL_NOT_AVAILABLE
        elif seg_type in self.MESSAGE_SEGMENT_TYPES:
            self._collect_segment_message(seg)
        elif is_resource_segment(seg_type):
            self._verify_log_request()
            section = self._section(seg_name)
            if self._current_section is None and section is not self.Section.PCIE_LTSSM_CONTROL:
                raise self._missing_segment(self.CONTROL_SEGMENT)
            if section is self.Section.PCIE_LTSSM_CONTROL:
                dpn = LtssmDpn(seg.index1)
                self._logger_header.dpn = dpn if dpn.index1_holds() else cs.LABEL_NOT_AVAILABLE
        elif seg_type == cs.RESOURCE_DUMP_SEGMENT_TYPE_TERMINATE:
            self._verify_log_request()

    def format_inner_field(self, field_name, seg, layout_item=None):
        if not is_resource_segment(self._segment_type):
            return

        section = self._section(layout_item.name)
        if section is None:
            return

        self._current_section = section
        if section is self.Section.CURRENT_STATE:
            self._entry = LtssmEntry(None)
            self._current_state = self._entry
        elif section is self.Section.ENTRY:
            self._entry = LtssmEntry(len(self._entries))
            self._entries.append(self._entry)
            self._logger_header.num_of_slots += 1

    def format_terminal_field(self, field_name, field_value, seg, layout_item=None):
        if not is_resource_segment(self._segment_type):
            return

        value, symbol = self._decode(field_value)
        if self._current_section is self.Section.PCIE_LTSSM_CONTROL:
            self._collect_control_field(layout_item.name, value, symbol)
        else:
            self._collect_entry_field(layout_item, value, symbol)

    def get_output(self, parsed_segment_db):
        ring = self._build_ring()

        return self._logger_header.format_header() + self.format_messages() + self.format_column_titles() + \
            ring.walk(self)

    def format_messages(self):
        return [self.SEGMENT_MESSAGE.format(message) for message in self._segment_messages]

    def format_column_titles(self):
        self._measure_columns()

        return ["", self._row(*self.COLUMNS),
                self._row(self.SEPARATOR_MARK * len(self.COLUMNS[0]),
                          *[self.SEPARATOR_MARK * width for width in self._column_widths], self.DWELL_SEPARATOR)]

    def format_transition(self, entry):
        return [self._row(entry.slot, self._cell(entry, self.Fields.SPEED), self._cell(entry, self.Fields.WIDTH),
                          self._cell(entry, self.Fields.STATE), self._cell(entry, self.Fields.REASON),
                          self._dwell(entry))]

    def format_fw_event(self, entry):
        return [self._row(entry.slot, self.FW_EVENT_SPEED, self.ABSENT, self._cell(entry, self.Fields.FW_EVENT),
                          self._cell(entry, self.Fields.FW_EVENT_PARAMETER), self._dwell(entry))]

    def format_speed_change(self, previous, current):
        return [self.ANNOTATION.format(self.SPEED_CHANGE.format(self._cell(previous, self.Fields.SPEED),
                                                                self._cell(current, self.Fields.SPEED)))]

    def format_width_change(self, previous, current):
        return [self.ANNOTATION.format(self.WIDTH_CHANGE.format(self._cell(previous, self.Fields.WIDTH),
                                                                self._cell(current, self.Fields.WIDTH)))]

    def format_annotation(self, entry):
        return [self.ANNOTATION.format(self._annotation_name(entry))]

    def format_current_state(self, current_state):
        return [self._row(self.CURRENT_SLOT, self._cell(current_state, self.Fields.SPEED),
                          self._cell(current_state, self.Fields.WIDTH), self._cell(current_state, self.Fields.STATE),
                          self.ABSENT, self.ABSENT)]

    def _section(self, name):
        return getattr(self.Section, name.upper(), None)

    def _collect_control_field(self, name, value, symbol):
        if name == self.LOG_SIZE_FIELD:
            self._log_size = value
        elif name == self.CURRENT_INDEX_FIELD:
            self._logger_header.current_index = value
        elif name == self.LTSSM_VERSION_FIELD:
            self._ltssm_version = symbol or hex(value)

    def _collect_entry_field(self, layout_item, value, symbol):
        name = layout_item.name
        self._entry.values[name] = value
        self._entry.symbols[name] = symbol
        if name == self.Fields.STATE:
            self._entry.is_notable = value in self._notable_states(layout_item)
        elif name == self.Fields.TIME:
            self._entry.is_time_saturated = value == self._all_ones(layout_item)
        if name not in self._text_widths:
            self._text_widths[name] = self._widest_text(layout_item)

    def _widest_text(self, layout_item):
        if layout_item.adb_enum:
            texts = [self._field_text(layout_item.name, value, symbol)
                     for value, symbol in layout_item.adb_enum.num_to_string.items()]
        else:
            texts = [self._field_text(layout_item.name, self._all_ones(layout_item), None)]

        return max(len(text) for text in texts)

    def _notable_states(self, layout_item):
        notable_states = layout_item.attrs.get(self.NOTABLE_STATES_ATTR, "")

        return {int(value, 0) for value in filter(None, notable_states.split(","))}

    @staticmethod
    def _all_ones(layout_item):
        return (1 << layout_item.size) - 1

    @classmethod
    def _decode(cls, field_value):
        enum_value = cls.ENUM_VALUE_PATTERN.match(field_value)
        if enum_value is None:
            return int(field_value, 0), None

        return int(enum_value.group("value"), 0), enum_value.group("symbol")

    def _measure_columns(self):
        self._column_widths = [max([len(header)] + [self._text_widths.get(name, 0) for name in names])
                               for header, names in zip(self.COLUMNS[1:-1], self.COLUMN_FIELDS)]

    def _row(self, slot, speed, width, state, reason, dwell):
        cells = [cell.ljust(column_width)
                 for cell, column_width in zip((speed, width, state, reason), self._column_widths)]

        return self.ROW.format(slot, " ".join(cells), dwell)

    def _cell(self, entry, name):
        return self._field_text(name, entry.values[name], entry.symbols[name])

    def _field_text(self, name, value, symbol):
        if name in self.STATE_FIELDS:
            return self.CODE.format(value) if symbol is None else self.STATE.format(value, symbol)
        if name == self.Fields.FW_EVENT_PARAMETER:
            return self.PARAMETER.format(value)

        return symbol or hex(value)

    def _annotation_name(self, entry):
        symbol = entry.symbols[self.Fields.STATE]
        if symbol is None:
            return self.CODE.format(entry.values[self.Fields.STATE])

        words = self._without_annotation_prefix(symbol).split(self.SYMBOL_WORD_SEPARATOR)

        return self.ANNOTATION_WORD_SEPARATOR.join(word.capitalize() for word in words)

    def _without_annotation_prefix(self, symbol):
        for prefix in sorted(self.ANNOTATION_PREFIXES, key=len, reverse=True):
            if symbol.startswith(prefix):
                return symbol[len(prefix):]

        return symbol

    def _dwell(self, entry):
        template = self.DWELL_SATURATED if entry.is_time_saturated else self.DWELL

        return template.format(entry.milliseconds)

    def _collect_segment_message(self, seg):
        messages = seg.get_messages()
        if messages:
            self._segment_messages.append(messages[-1].rstrip(self.SEGMENT_MESSAGE_PADDING))

    def _build_ring(self):
        self._require_section(self.Section.PCIE_LTSSM_CONTROL, self.CONTROL_SEGMENT)
        self._require_section(self.Section.PCIE_LTSSM_DATA, self.DATA_SEGMENT)
        if self._current_state.is_fw_event:
            raise ResourceParseException(self.CURRENT_FW_EVENT_ERROR.format(
                hex(self._current_state.values[self.Fields.STATE])))

        if self._ltssm_version != self.XPL_VERSION:
            raise ResourceParseException(self.UNSUPPORTED_VERSION_ERROR.format(self._ltssm_version, self.XPL_VERSION))

        return LtssmRing(self._entries, self._log_size, self._logger_header.current_index, self._current_state)

    def _verify_log_request(self):
        if self._request_resource_id is None:
            raise ResourceParseException(self.NO_REQUEST_ERROR.format(self.LOG_RESOURCE_NAME))
        if self._request_resource_id != self.LOG_RESOURCE_ID:
            raise ResourceParseException(self.FOREIGN_RESOURCE_ERROR.format(hex(self._request_resource_id),
                                                                            self.LOG_RESOURCE_NAME))
        if self._logger_type != self.LTSSM_LOGGER_TYPE:
            raise ResourceParseException(self.FOREIGN_LOG_ERROR.format(hex(self._logger_type),
                                                                       self.LOG_RESOURCE_NAME))

    def _require_section(self, section, segment):
        if self._current_section is None or self._current_section < section:
            raise self._missing_segment(segment)

    def _missing_segment(self, segment):
        return ResourceParseException(self._with_segment_messages(self.MISSING_SEGMENT_ERROR.format(segment)))

    def _with_segment_messages(self, error):
        if not self._segment_messages:
            return error

        return self.SEGMENT_MESSAGES_ERROR.format(error, self.MESSAGE_SEPARATOR.join(self._segment_messages))


FORMATTER_CLASSES[LtssmFormatter.FORMATTER_TYPE] = LtssmFormatter
