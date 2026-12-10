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

# Makefile.am -- Process this file with automake to produce Makefile.in

SUBDIRS = modules

AM_CPPFLAGS = \
    -I$(srcdir) \
    -I$(top_srcdir) \
    -I$(top_srcdir)/${MTCR_CONF_DIR} \
    -I$(top_srcdir)/include/mtcr_ul \
    -I$(top_srcdir)/mft_utils \
    -I$(top_srcdir)/mlxlink \
    -I$(top_srcdir)/mlxreg

AM_CPPFLAGS += $(JSON_CFLAGS)

# Must match modules/Makefile.am: mlxlink_main.cpp reaches the HFT headers too
if ENABLE_HFT
AM_CPPFLAGS += \
    -isystem $(top_srcdir)/ext_libs/spdlog/include -DFMT_HEADER_ONLY \
    -isystem $(top_srcdir)/ext_libs/valijson/include -DVALIJSON_USE_EXCEPTIONS=1
CXXFLAGS += $(CXX17_STD)
endif

AM_CXXFLAGS = -Wall -W -DMST_UL -g -MP -MD -pipe

bin_PROGRAMS = mstlink

mstlink_CXXFLAGS = -DEXTERNAL
mstlink_SOURCES = mlxlink_main.cpp

mstlink_DEPENDENCIES = \
    $(top_builddir)/mlxlink/modules/libmodules_lib.la \
    $(top_builddir)/mlxlink/modules/printutil/libprint_util_lib.la \
    $(top_builddir)/mlxreg/mlxreg_lib/libmstreg_lib.la \
    $(top_builddir)/cmdparser/libcmdparser.a \
    $(top_builddir)/mft_utils/libmftutils.la \
    $(top_builddir)/${MTCR_CONF_DIR}/libmtcr_ul.la \
    $(top_builddir)/adb_parser/libadb_parser.la \
    $(top_builddir)/cmdif/libcmdif.la \
    $(top_builddir)/dev_mgt/libdev_mgt.la \
    $(top_builddir)/tools_layouts/libtools_layouts.la \
    $(top_builddir)/xz_utils/libxz_utils.la \
    $(top_builddir)/ext_libs/minixz/libminixz.la \
    $(top_builddir)/common/libcommon.la \
    $(top_builddir)/pci_library/libpci_library.la \
    $(top_builddir)/reg_access/libreg_access.la \
    $(top_builddir)/mft_core/mft_core_utils/operating_system_api/lib_os_api.la \
    $(top_builddir)/mft_core/mft_core_utils/logger/liblogger.la \
    $(top_builddir)/mft_core/mft_core_utils/mft_exceptions/libmftexceptions.la

mstlink_LDADD = $(mstlink_DEPENDENCIES) $(JSON_LIBS) $(liblzma_LIBS) ${LDL} $(expat_LIBS)

mstlink_LDFLAGS = -static
