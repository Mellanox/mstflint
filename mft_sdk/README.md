# mstflint SDK (`libmstflint_sdk.so`)

The mstflint SDK is a self-contained shared library exposing a C API (the
`mst*` functions) for device discovery, HCA capability queries, PRM register
access, CR-space access, I2C access and telemetry — the mstflint counterpart of
MFT's `libmft_sdk.so`.

The library is self-contained: all mstflint dependencies (including `mtcr`) are
linked in statically, so at runtime it needs only standard system libraries
(`libstdc++`, `liblzma`, `libexpat`, `libc`, ...).

## Build dependencies

`build_sdk.sh` runs `autogen.sh` + `configure --enable-adb-generic-tools
--enable-mstflint-sdk`, which needs autotools, a C++ toolchain and the expat /
lzma / zlib / openssl / libibmad headers.

RHEL / CentOS / Rocky (9, 10):

```sh
sudo dnf install -y autoconf automake libtool m4 make gcc gcc-c++ pkgconfig \
    expat-devel openssl-devel xz-devel zlib-devel libibmad-devel libibverbs-devel
```

Debian / Ubuntu:

```sh
sudo apt-get update   # required on a freshly re-imaged host
sudo apt-get install -y --no-install-recommends autoconf automake m4 libtool make g++ \
    pkg-config libexpat1-dev libssl-dev liblzma-dev zlib1g-dev libibmad-dev libibverbs-dev
```

SUSE / SLES:

```sh
sudo zypper install -y autoconf automake libtool m4 make gcc-c++ pkgconfig \
    libexpat-devel libopenssl-devel xz-devel zlib-devel rdma-core-devel
```

Extra packages per packaging mode:

| Mode | Extra packages |
| --- | --- |
| `--rpm` | `rpm-build` (dnf / zypper) |
| `--deb` | `dpkg-dev debhelper fakeroot autotools-dev` (apt) |

On RHEL, `pkgconfig`, `zlib-devel`, `libibmad-devel` and `libibverbs-devel` are
virtual names (resolved by `pkgconf-pkg-config`, `zlib-ng-compat-devel` on el10
and `rdma-core-devel`); all come from BaseOS/AppStream, so CRB/PowerTools is not
required. `--rpm` only works on an RPM distro — `build_sdk.sh` runs
`rpmbuild -bb` without `--nodeps`.

## Standalone build

The SDK can be built and installed on its own, without building the rest of the
mstflint tool suite (flint, mlxconfig, mstdump, ...).

The simplest way is the wrapper script from the repository root:

```sh
./build_sdk.sh --destdir /tmp/mstflint-sdk-stage
```

Useful options (`./build_sdk.sh --help` for the full list):

| Option | Meaning |
| --- | --- |
| `--prefix DIR` | install prefix passed to `configure` |
| `--destdir DIR` | staged install root (`DESTDIR`) |
| `--with-nvml` / `--with-nvml-include-dir DIR` | enable NVML-backed GPU discovery |
| `--with-vfio` | enable VFIO device access |
| `-j N` | parallel build jobs |
| `--build-only` | build but do not install |
| `--no-configure` | reuse the existing configuration |

## Using the make targets directly

If the tree is already configured with `--enable-mstflint-sdk` (which requires
`--enable-adb-generic-tools`):

```sh
./configure --enable-adb-generic-tools --enable-mstflint-sdk
make sdk           # build only the SDK and the libraries it links against
make install-sdk   # install the SDK library, headers and PRM databases
```

## Building an RPM

A dedicated `mstflint-sdk` RPM (built from `mstflint-sdk.spec`) packages just the
SDK:

```sh
./build_sdk.sh --rpm --rpm-output /tmp/rpms
```

This builds the RPM from a clean source tarball in a private rpm topdir. (You
can also build it by hand with `rpmbuild -bb mstflint-sdk.spec` from a mstflint
source tarball.)

The SDK's PRM databases are installed under a private data root
(`$(datadir)/mstflint/sdk/prm_dbs`), so the package installs cleanly alongside
the main `mstflint` package without file conflicts, and depends only on standard
system libraries.

## Building a .deb

A standalone `mstflint-sdk` Debian package is built from the dedicated
`debian-sdk/` packaging:

```sh
./build_sdk.sh --deb --deb-output /tmp/debs
```

This builds an SDK-only `.deb` in an isolated copy of the source tree (it does
not touch the main `debian/` packaging). Like the RPM, the databases go to the
private `$(datadir)/mstflint/sdk/prm_dbs` path, so `mstflint` and `mstflint-sdk`
install together without conflicts.

## Installed layout

```
$(libdir)/mstflint/sdk/libmstflint_sdk.so             # stripped, redistributable
$(includedir)/mstflint/sdk/mft_sdk/*.h                # public SDK headers
$(datadir)/mstflint/sdk/prm_dbs/{hca,gpu,switch}/ext/*.adb   # PRM databases opened at runtime (SDK-private path)
```

## Exported symbols

`libmstflint_sdk.so` exports exactly the SDK API: the `mst*` functions declared
in the public headers (`sdkinclude_HEADERS`). Everything else linked into the
library is local to it: mtcr, the register layouts, the adb parser, mlxlink,
the bundled jsoncpp/spdlog/fmt and `std::` template instances. Applications
can neither link against those symbols nor override them.

The export list is `libmstflint_sdk.map`, a GNU ld version script that names
every API function, grouped by header, and ends in `local: *`. To add an API
function, declare it in a public header **and** list it in
`libmstflint_sdk.map`; a function that is not listed is not exported. Do not
replace the list with a wildcard: `mst*` would also export mtcr's internal
`mst_driver_vpd_read4`.

The three i2c functions are always declared but defined only in a
`--enable-i2c` build. GNU ld ignores a listed function that is not defined
(lld 16 and later need `-Wl,--undefined-version` for that).

## Using the SDK

Headers are included via the `mft_sdk/` prefix (consistent with MFT). Add the
SDK include directory to the compiler's search path:

```c
#include <mft_sdk/mft_sdk.h>
```

```sh
gcc app.c -I$(prefix)/include/mstflint/sdk -L$(prefix)/lib/mstflint/sdk -lmstflint_sdk
```
