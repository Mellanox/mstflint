#--
# Copyright (c) 2004-2021 NVIDIA CORPORATION & AFFILIATES. All rights reserved.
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
#--

# Makefile.am -- Process this file with automake to produce Makefile.in

SUBDIRS = minixz mini-yaml sole

if ENABLE_FWMGR
if USE_LOCAL_INIPARSER
SUBDIRS += iniParser
endif
endif

if USE_LOCAL_JSON
SUBDIRS += json
endif

if USE_LOCAL_MUPARSER
SUBDIRS += muparser
endif

if USE_LOCAL_SQLITE
SUBDIRS += sqlite
endif

# spdlog (header-only, v1.15.0) backs the NVIDIA Tools logger in
# mft_core/mft_core_utils/nvtoolslogger/. It has no build step of its own -
# consumers just add -isystem $(top_srcdir)/ext_libs/spdlog/include - so it
# only needs to be distributed.
EXTRA_DIST = spdlog/include spdlog/LICENSE

# Header-only vendored libraries consumed by mst_server/ (Crow HTTP server and
# standalone Asio, which Crow builds on). They have no build step of their own -
# consumers just add -I<dir>/include - so they only need to be distributed.
#
# Both licences require the licence text to travel with the code, and asio's
# headers name LICENSE_1_0.txt as an accompanying file, so ship them alongside.
EXTRA_DIST += crow/include crow/LICENSE asio/include asio/LICENSE_1_0.txt
EXTRA_DIST += fkYAML/fkYAML fkYAML/LICENSE.txt

# valijson (header-only) validates High Frequency Telemetry configs in mlxlink/;
# consumers add -isystem <dir>/include, so it only needs to be distributed.
EXTRA_DIST += valijson/include valijson/LICENSE
