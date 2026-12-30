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
# LtssmRing.py
# Decodes the LTSSM ring logger of one PCIe link
#
#######################################################


class LtssmEntry:
    """One logger entry, or the current state that shares its format, as the fields pcie_ltssm.adb names."""

    class Fields:
        STATE = "state"
        REASON = "reason"
        SPEED = "speed"
        WIDTH = "width"
        TIME = "time"
        FW_EVENT = "event"
        FW_EVENT_PARAMETER = "parameter"

    FW_EVENT_STATE = "LTSSM_FW_EVENT"
    TICK_NS = 1024
    NS_IN_MS = 1000000.0

    def __init__(self, slot):
        self.slot = slot
        self.values = {}
        self.symbols = {}
        self.is_notable = False
        self.is_time_saturated = False

    @property
    def milliseconds(self):
        return self.values[self.Fields.TIME] * self.TICK_NS / self.NS_IN_MS

    @property
    def is_empty(self):
        return not any(self.values.values())

    @property
    def is_fw_event(self):
        return self.symbols[self.Fields.STATE] == self.FW_EVENT_STATE

    @property
    def has_speed(self):
        return self.symbols[self.Fields.SPEED] is not None


class LtssmRing:
    """Walks the ring logger of one link, oldest slot first."""

    def __init__(self, entries, log_size, current_index, current_state):
        self._entries = entries
        self.current_state = current_state
        self.size = len(entries)
        self.current_index = current_index % self.size if self.size else 0
        self.logged_size = min(log_size, self.size)

    def _logged_entries(self):
        """The slots holding logged data, oldest first.

        The logger fills the ring from slot 0 upwards and only once it has wrapped
        does the write cursor mark the oldest slot. Below that the slots past the
        cursor were never written, and hold whatever the RAM powered up with.
        """
        if self.logged_size < self.size:
            return self._entries[:self.logged_size]

        return self._entries[self.current_index:] + self._entries[:self.current_index]

    def walk(self, presenter):
        """The lines the presenter renders the ring in, oldest first, annotations before their entry."""
        lines = []
        last_linked = None

        for entry in self._logged_entries():
            if entry.is_fw_event:
                lines.extend(presenter.format_fw_event(entry))
            elif not entry.is_empty:
                if entry.has_speed:
                    if last_linked is not None:
                        lines.extend(self._link_changes(presenter, last_linked, entry))
                    last_linked = entry

                if entry.is_notable:
                    lines.extend(presenter.format_annotation(entry))

                lines.extend(presenter.format_transition(entry))

        lines.extend(presenter.format_current_state(self.current_state))

        return lines

    @staticmethod
    def _link_changes(presenter, previous, entry):
        lines = []
        if entry.values[LtssmEntry.Fields.SPEED] != previous.values[LtssmEntry.Fields.SPEED]:
            lines.extend(presenter.format_speed_change(previous, entry))
        if entry.values[LtssmEntry.Fields.WIDTH] != previous.values[LtssmEntry.Fields.WIDTH]:
            lines.extend(presenter.format_width_change(previous, entry))

        return lines
