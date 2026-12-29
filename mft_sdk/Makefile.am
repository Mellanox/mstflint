# Copyright (c) 2025 NVIDIA CORPORATION & AFFILIATES. ALL RIGHTS RESERVED.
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

AM_CPPFLAGS = \
    -I$(srcdir) \
    -I$(top_srcdir) \
    -I$(top_srcdir)/include/mtcr_ul \
    -I$(top_srcdir)/mft_core/mft_core_utils \
    -I$(top_srcdir)/mft_utils \
    -I$(top_srcdir)/mlxlink \
    -I$(top_srcdir)/mlxreg \
    -I$(top_srcdir)/resourcetools/resourcedump_lib/src/commands \
    -I$(top_srcdir)/resourcetools/resourcedump_lib/src/common \
    -I$(top_srcdir)/resourcetools/resourcedump_lib/src/fetchers \
    -I$(top_srcdir)/resourcetools/resourcedump_lib/src/filters \
    -I$(top_srcdir)/resourcetools/resourcedump_lib/src/sdk \
    -I$(top_srcdir)/resourcetools/resourcedump_lib/src/segments

AM_CPPFLAGS += $(JSON_CFLAGS)

AM_CXXFLAGS = -Wall -W -g -MP -MD -pipe $(COMPILER_FPIC)

EXTRA_DIST = README.md libmstflint_sdk.map

# Optional, flag-gated dependencies. The SDK source gates its use of these
# subsystems on the same ENABLE_* macros, so the library is self-consistent
# whether or not the features are configured in.
if ENABLE_VFIO
VFIO_LIBADD = $(top_builddir)/vfio_driver_access/libvfio_access_driver.la
endif

if ENABLE_NVML
NVML_LIBADD = \
    $(top_builddir)/mft_core/device/nvml/libnvml_discovery.la \
    $(top_builddir)/mft_core/mft_core_utils/load_shared_library/libload_shared_library.la
endif

# Self-contained SDK shared object: mstflint's counterpart of libmft_sdk.so.
sdklibdir = $(libdir)/mstflint/sdk
sdklib_LTLIBRARIES = libmstflint_sdk.la

libmstflint_sdk_la_SOURCES = \
    mft_sdk_amber.cpp \
    mft_sdk_call.cpp \
    mft_sdk_class.cpp \
    mft_sdk_cr_space_access.cpp \
    mft_sdk_discovery.cpp \
    mft_sdk_errors.cpp \
    mft_sdk_hca_caps.cpp \
    mft_sdk_i2c_access.cpp \
    mft_sdk_icmd.cpp \
    mft_sdk_reg_access.cpp \
    mft_sdk_resource_dump.cpp \
    mft_sdk_temperature.cpp \
    mft_sdk_telemetry.cpp \
    mft_sdk_telemetry_common.cpp \
    mft_sdk.h \
    mft_sdk_amber.h \
    mft_sdk_call.hpp \
    mft_sdk_class.hpp \
    mft_sdk_cr_space_access.h \
    mft_sdk_discovery.h \
    mft_sdk_errors.h \
    mft_sdk_hca_caps.h \
    mft_sdk_i2c_access.h \
    mft_sdk_icmd.h \
    mft_sdk_query.h \
    mft_sdk_reg_access.h \
    mft_sdk_resource_dump.h \
    mft_sdk_telemetry.h \
    mft_sdk_telemetry_common.hpp \
    mft_sdk_temperature.h \
    mft_sdk_telemetry_types.h \
    mft_sdk_types.h

libmstflint_sdk_la_CXXFLAGS = $(AM_CXXFLAGS) $(COMPILER_FPIC)
# Export only the SDK API listed in libmstflint_sdk.map. All other symbols
# linked into the library (mtcr, layouts, jsoncpp, spdlog, std:: instances)
# become local, so applications cannot see or override them.
libmstflint_sdk_la_LDFLAGS = -shared -avoid-version -Wl,-soname,libmstflint_sdk.so -Wl,--allow-multiple-definition -Wl,--no-undefined \
    -Wl,--version-script=$(srcdir)/libmstflint_sdk.map
EXTRA_libmstflint_sdk_la_DEPENDENCIES = libmstflint_sdk.map

libmstflint_sdk_la_LIBADD = \
    $(top_builddir)/hca_capabilities/libhca_capabilities.la \
    $(top_builddir)/mlxreg/mlxreg_sdk/libmlxreg_sdk.la \
    $(top_builddir)/mlxlink/modules/libmodules_lib.la \
    $(MSTREG_SDK_WHOLE_ARCHIVE) \
    $(top_builddir)/mft_utils/libmftutils.la \
    $(top_builddir)/small_utils/libmgettemp.la \
    $(MTCR_SDK_WHOLE_ARCHIVE) \
    $(top_builddir)/resourcetools/resourcedump_lib/src/sdk/libresource_dump_sdk.la \
    $(top_builddir)/resourcetools/resourcedump_lib/src/commands/libresource_dump_commands.la \
    $(top_builddir)/resourcetools/resourcedump_lib/src/fetchers/libreg_access_resource_dump_fetcher.la \
    $(top_builddir)/resourcetools/resourcedump_lib/src/filters/libresource_dump_filters.la \
    $(top_builddir)/resourcetools/resourcedump_lib/src/common/libresource_dump_common.la \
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
    $(top_builddir)/mft_core/mft_core_utils/mft_exceptions/libmftexceptions.la \
    $(top_builddir)/cmdparser/libcmdparser.a \
    $(VFIO_LIBADD) \
    $(NVML_LIBADD) \
    $(liblzma_LIBS) \
    $(expat_LIBS) \
    $(LDL)

# Static libmstflint_sdk.a next to the .so: the same inputs pre-linked into one
# object in which only the API in libmstflint_sdk.map stays global (groups
# allocated, GNU_UNIQUE renamed, all else local); constructors run first.
sdklib_DATA = libmstflint_sdk.a
CLEANFILES = libmstflint_sdk.a
libmstflint_sdk.a: libmstflint_sdk.la
	$(LD) -r --force-group-allocation -o $@.o $(addprefix .libs/,$(libmstflint_sdk_la_OBJECTS:.lo=.o)) --start-group \
	    $(foreach l,$(filter %.la %.a,$(libmstflint_sdk_la_LIBADD)),$(if $(filter %.la,$(l)),$(dir $(l)).libs/$(notdir $(l:.la=.a)),$(l))) --end-group
	$(OBJCOPY) --strip-debug -R '.gnu.lto_*' -R '.gnu.debuglto_*' $@.o
	$(NM) $@.o | awk '$$2 == "u" {print $$3, "__mstflint_sdk_" $$3}' > $@.ren
	sed -n 's/^ *\([A-Za-z_][A-Za-z0-9_]*\);.*/\1/p' $(srcdir)/libmstflint_sdk.map > $@.api
	$(NM) -g --defined-only $@.o | grep -qwFf $@.api || { echo "$@: no API function in it (slim-LTO objects? build with -ffat-lto-objects)" >&2; exit 1; }
	$(OBJCOPY) --redefine-syms=$@.ren --keep-global-symbols=$@.api --rename-section .init_array=.init_array.65500 $@.o
	rm -f $@ && $(AR) rcsD $@ $@.o && rm -f $@.o $@.ren $@.api

# Public SDK headers. Kept under the mstflint include tree (to avoid clashing
# with an MFT-provided $(includedir)/mft_sdk), but inside an mft_sdk/ subdir so
# consumers use `#include <mft_sdk/...>` (with -I$(includedir)/mstflint/sdk) --
# consistent with MFT and with the headers' own internal <mft_sdk/...> includes.
sdkincludedir = $(includedir)/mstflint/sdk/mft_sdk
sdkinclude_HEADERS = \
    mft_sdk.h \
    mft_sdk_amber.h \
    mft_sdk_cr_space_access.h \
    mft_sdk_discovery.h \
    mft_sdk_errors.h \
    mft_sdk_hca_caps.h \
    mft_sdk_i2c_access.h \
    mft_sdk_icmd.h \
    mft_sdk_query.h \
    mft_sdk_reg_access.h \
    mft_sdk_resource_dump.h \
    mft_sdk_telemetry.h \
    mft_sdk_temperature.h \
    mft_sdk_telemetry_types.h \
    mft_sdk_types.h

# The ctypes bindings live with the rest of the SDK rather than under
# python_tools, which holds tool entry points. common/python_wrapper.sh puts the
# parent directory on PYTHONPATH, so `import mft_sdk` resolves with no sys.path
# manipulation by the importing tool.
sdkpythonlibdir = $(sdklibdir)/mft_sdk_py/mft_sdk
dist_sdkpythonlib_DATA = $(srcdir)/mft_sdk_py/src/mft_sdk/*.py

# pkg-config metadata so consumers can build against the SDK with
# `pkg-config --cflags --libs mstflint_sdk`. Installed to the conventional
# $(libdir)/pkgconfig, generated from mstflint_sdk.pc.in by configure.
pkgconfigdir = $(libdir)/pkgconfig
pkgconfig_DATA = mstflint_sdk.pc

# ldconfig registration for the private SDK library directory.
#
# libmstflint_sdk.so lives in $(libdir)/mstflint/sdk, which no dynamic linker
# searches by default, so a consumer that links it by soname alone (DOCA's
# libdoca_mgmt does) fails with "libmstflint_sdk.so => not found". Ship an
# ld.so.conf.d snippet naming that directory; the packaging then runs ldconfig
# in its post-install scriptlet.
#
# ldsoconfdir is /etc/ld.so.conf.d and deliberately independent of $(sysconfdir)
# -- ldconfig only reads the real /etc, so a --prefix=/opt install must still put
# the snippet there. Configure it with --with[out]-ldsoconfdir. ldsoconffile is a
# plain make variable so a package shipping under a private name (e.g.
# mstflint-sdk-local, installed side by side with a distro mstflint-sdk) can pick
# a non-colliding file name: make install-sdk ldsoconffile=mstflint-sdk-local.conf
ldsoconfdir = @LDSOCONFDIR@
ldsoconffile = mstflint-sdk.conf

if INSTALL_SDK_LDSOCONF
install-data-local:
	$(MKDIR_P) $(DESTDIR)$(ldsoconfdir)
	echo '$(sdklibdir)' > $(DESTDIR)$(ldsoconfdir)/$(ldsoconffile)

uninstall-local:
	rm -f $(DESTDIR)$(ldsoconfdir)/$(ldsoconffile)
endif

# The SDK ships as a redistributable binary: strip the installed shared object
# and drop the libtool .la (nothing links against it, and .la files are not
# wanted in a distribution).
install-data-hook:
	$(STRIP) --strip-unneeded $(DESTDIR)$(sdklibdir)/libmstflint_sdk.so
	rm -f $(DESTDIR)$(sdklibdir)/libmstflint_sdk.la
