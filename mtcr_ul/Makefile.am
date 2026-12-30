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

AM_CPPFLAGS = -I$(top_srcdir) -I$(top_srcdir)/include/mtcr_ul -I$(top_srcdir)/common -I$(top_srcdir)/dev_mgt \
              -I$(top_srcdir)/mft_core/mft_core_utils

pkglib_LTLIBRARIES = libmtcr_ul.la

libmtcr_ul_la_SOURCES = mtcr_ul.c mtcr_ib.h  mtcr_int_defs.h\
			mtcr_ib_res_mgt.h mtcr_ib_res_mgt.c\
			mtcr_ul_icmd_cif.c mtcr_icmd_cif.h\
			mtcr_mem_ops.c mtcr_mem_ops.h\
			mtcr_ul_com_defs.h mtcr_mf.h\
			mtcr_ul_com.h mtcr_ul_com.c \
			mtcr_common.h mtcr_common.c \
			packets_common.c packets_common.h\
			packets_layout.c packets_layout.h \
			fwctrl.c fwctrl.h fwctrl_ioctl.h \
			mtcr_remote.c mtcr_remote.h \
			mtcr_gpu.c mtcr_gpu.h
# mstflint.conf: the access mode the library reads when it opens a device
mstflintconfdir = $(INSTALL_BASEDIR)/etc/mstflint
dist_mstflintconf_DATA = mstflint.conf

libmtcr_ul_la_CFLAGS = -W -Wall -g -MP -MD -fPIC -DMTCR_API="" -DMST_UL \
                       -DMSTFLINT_CONF_FILE=\"$(mstflintconfdir)/mstflint.conf\"
# The MTCR layer of the central NVIDIA Tools logger. Every tool links
# libmtcr_ul, so this is what puts mft_log() in reach of the whole suite.
# -lstdc++ is already in LDFLAGS below, so the C++ logger adds no new link
# requirement.
libmtcr_ul_la_DEPENDENCIES = $(top_builddir)/mft_core/device/device_info/libdevice_info.la \
                             $(top_builddir)/mft_core/mft_core_utils/nvtoolslogger/libnvtoolslogger.la

if ENABLE_INBAND
libmtcr_ul_la_SOURCES += mtcr_ib_ofed.c
endif

if ENABLE_VFIO
libmtcr_ul_la_DEPENDENCIES += $(top_builddir)/vfio_driver_access/libvfio_access_driver.la
endif
libmtcr_ul_la_LDFLAGS = -static -lstdc++

if ENABLE_NVML
libmtcr_ul_la_DEPENDENCIES += $(top_builddir)/$(NVML_DIR)/libnvml_device.la
libmtcr_ul_la_LDFLAGS += -static
endif

if ENABLE_CABLES
libmtcr_ul_la_SOURCES += mtcr_cables.c mtcr_cables.h
libmtcr_ul_la_DEPENDENCIES += $(top_builddir)/tools_layouts/libcables_layouts.la
libmtcr_ul_la_LDFLAGS += -static
endif

# --enable-remote: mtcr_remote.c drives the MST HTTP client, so libmtcr_ul (and
# hence every tool that links it) picks up the client archive, jsoncpp, libcurl
# and libstdc++. Off by default; without it mtcr_remote.c compiles to just the
# never-matching mtcr_remote_is_remote_name() stub.
if ENABLE_MTCR_REMOTE
libmtcr_ul_la_DEPENDENCIES += $(top_builddir)/mst_server/client/libmst_http_client.la
endif

libmtcr_ul_la_LIBADD = $(libmtcr_ul_la_DEPENDENCIES)


libraryincludedir=$(includedir)/mstflint
libraryinclude_HEADERS = $(top_srcdir)/include/mtcr_ul/mtcr.h  $(top_srcdir)/include/mtcr_ul/mtcr_com_defs.h  $(top_srcdir)/include/mtcr_ul/mtcr_icmd_target.h  $(top_srcdir)/include/mtcr_ul/mtcr_mf.h

install-exec-hook:
	rm -f $(DESTDIR)$(pkglibdir)/libmtcr_ul.so* $(DESTDIR)$(pkglibdir)/libmtcr_ul.la
	ln -snf mstflint/libmtcr_ul.a $(DESTDIR)$(libdir)/libmtcr_ul.a
