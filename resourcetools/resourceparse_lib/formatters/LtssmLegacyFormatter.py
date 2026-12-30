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
# LtssmLegacyFormatter.py
# The LTSSM history in the text of the reference tracer
#
#######################################################
from resourceparse_lib.formatters.SegmentFormatter import FORMATTER_CLASSES
from resourceparse_lib.formatters.LtssmFormatter import LtssmFormatter


class LtssmLegacyFormatter(LtssmFormatter):
    """Presents the ring exactly as the reference ltssm_tracer.py does.

    Every line is reproduced as that tool emits it, quirks included: a blank
    reason name for reason 0, the "Redo Equalizaion" spelling, a current width
    that is a lane count rather than an encoding, a current time without a unit
    and the leading space its logger format prepends.
    """

    FORMATTER_TYPE = "ltssm-legacy"

    class LegacyNames:
        STATE_PREFIX = "LTSSM_"
        STATE_ABBREVIATIONS = {"RECOVERY_EQUALIZATION_": "RECOVERY_EQ_"}
        STATE_RENAMES = {
            "LTSSM_L0P_DOWN": "FW_EVENT",
            "LTSSM_L0P_IDLE": "",
            "LTSSM_L0P_UP_RCVRLOCK": "",
            "LTSSM_L0P_UP_RCVRCFG": "",
            "LTSSM_L0P_UP_READY": "",
            "LTSSM_FW_EVENT_PERST_ASSERTED": "LTSSM_FW_EVENT_PERST_ASSERTED",
            "LTSSM_FW_EVENT_PERST_DEASSERTED": "LTSSM_FW_EVENT_PERST_DEASSERTED",
        }
        NOTABLE_STATE_CAPTIONS = {
            "LTSSM_HOT_RESET": "Link hot reset",
            "LTSSM_LINK_RESET_RST": "Link reset",
            "LTSSM_FW_EVENT_PERST_ASSERTED": "Perst asserted",
            "LTSSM_FW_EVENT_PERST_DEASSERTED": "Perst deasserted",
        }
        REASON_RENAMES = {
            "EIOS_OR_FW_INITIATED": "EIOS/FW INITIATED",
            "REPLAY_ROLLOVER": "Replay Rollover",
            "REDO_EQUALIZATION": "Redo Equalizaion",
            "TIMEOUT": "Timeout",
        }
        WIDTH_PREFIX = "X"
        FW_EVENT_RENAMES = {
            "FW_EVENT_INITFC_DONE_DURING_GEN1_2": "INITFC_DONE_DURING_GEN1_2",
            "FW_EVENT_PXD_RESET_IN_UNEXPECTED_PORT_STATE": "PXD_RESET_IN_UNEXPECTED_PORT_STATE",
            "FW_EVENT_PXD_RESET_WHILE_PACKET_IN_FLIGHT": "PXD_RESET_WHILE_PACKET_IN_FLIGHT",
            "FW_EVENT_LINKUP_WHILE_RESET_IN_PROCESS": "LINKUP_WHILE_NPI_ENGO_FIFO_NOT_EMPTY",
        }

    class LtssmLoggerHeader(LtssmFormatter.LtssmLoggerHeader):
        __slots__ = []

        BANNER_WIDTH = 100
        BANNER_LINK = "Device: {}, DPN: {}, FW version: {}"

        def format_header(self):
            banner = "=" * self.BANNER_WIDTH
            link = self.BANNER_LINK.format(self.device, self.dpn, self.fw_version)

            return [LtssmLegacyFormatter.LINE.format(line) for line in [banner, link, banner]]

    LINE = " {}"
    ENTRY = "%-3d | [G%d / X%-2s] | [0x%02x]- %-35s | Reason %d - %-20s | %s"
    EVENT = "%-3d | [FW_EVENT] | [0x%02x]- %-35s | %s  %-28s | %s"
    CURRENT = "CUR | [G%d / X%-2s] | [0x%02x]- %-35s | Reason %d - %-20s | %-5.1f"
    SPEED_CHANGE = "< -- Speed change: ({} -> {}) -- >"
    WIDTH_CHANGE = "< -- width change: (x{} -> x{}) -- >"
    NOTABLE_STATE = "< -- {} -- >"
    TIME = "{:.2f}ms"
    TIME_SATURATED = "{:.2f}ms (MAX)"
    UNKNOWN_FW_EVENT = "FW_EVENT"
    # The reference prints no reason name for reason 0, so Framing Error never shows.
    BLANK_REASON = 0

    @staticmethod
    def get_description():
        return \
            """        This formatter presents the LTSSM log of a PCIE_PCI_LOG dump in the text
        of the reference ltssm_tracer.py, for consumers that parse it.
"""

    def format_messages(self):
        return [self.LINE.format(line) for line in super().format_messages()]

    def format_column_titles(self):
        return []

    def format_transition(self, entry):
        row = self.ENTRY % (entry.slot, entry.values[self.Fields.SPEED], self._lanes(entry),
                            entry.values[self.Fields.STATE], self._state_name(entry), entry.values[self.Fields.REASON],
                            self._reason_name(entry), self._time(entry))

        return [self.LINE.format(row)]

    def format_fw_event(self, entry):
        row = self.EVENT % (entry.slot, entry.values[self.Fields.FW_EVENT], self._fw_event_name(entry),
                            " ", " ", self._time(entry))

        return [self.LINE.format(row)]

    def format_speed_change(self, previous, current):
        return [self.LINE.format(self.SPEED_CHANGE.format(previous.values[self.Fields.SPEED],
                                                          current.values[self.Fields.SPEED]))]

    def format_width_change(self, previous, current):
        return [self.LINE.format(self.WIDTH_CHANGE.format(self._lanes(previous), self._lanes(current)))]

    def format_annotation(self, entry):
        return [self.LINE.format(self.NOTABLE_STATE.format(self._notable_state_caption(entry)))]

    def format_current_state(self, current_state):
        row = self.CURRENT % (current_state.values[self.Fields.SPEED], self._lanes(current_state),
                              current_state.values[self.Fields.STATE], self._state_name(current_state), 0, "", 0)

        return [self.LINE.format(row)]

    def _state_name(self, entry):
        symbol = entry.symbols[self.Fields.STATE]
        if symbol is None:
            return ""

        name = self._strip_prefix(symbol, self.LegacyNames.STATE_PREFIX)
        for full, short in self.LegacyNames.STATE_ABBREVIATIONS.items():
            name = name.replace(full, short)

        return self.LegacyNames.STATE_RENAMES.get(symbol, name)

    def _notable_state_caption(self, entry):
        return self.LegacyNames.NOTABLE_STATE_CAPTIONS.get(entry.symbols[self.Fields.STATE]) or self._state_name(entry)

    def _reason_name(self, entry):
        if entry.values[self.Fields.REASON] == self.BLANK_REASON:
            return ""

        symbol = entry.symbols[self.Fields.REASON]

        return self.LegacyNames.REASON_RENAMES.get(symbol, symbol) or ""

    def _fw_event_name(self, entry):
        symbol = entry.symbols[self.Fields.FW_EVENT]

        return self.LegacyNames.FW_EVENT_RENAMES.get(symbol, symbol) or self.UNKNOWN_FW_EVENT

    def _lanes(self, entry):
        symbol = entry.symbols[self.Fields.WIDTH]
        if symbol is None:
            return hex(entry.values[self.Fields.WIDTH])

        return self._strip_prefix(symbol, self.LegacyNames.WIDTH_PREFIX)

    @staticmethod
    def _strip_prefix(symbol, prefix):
        return symbol[len(prefix):] if symbol.startswith(prefix) else symbol

    def _time(self, entry):
        template = self.TIME_SATURATED if entry.is_time_saturated else self.TIME

        return template.format(entry.milliseconds)


FORMATTER_CLASSES[LtssmLegacyFormatter.FORMATTER_TYPE] = LtssmLegacyFormatter
