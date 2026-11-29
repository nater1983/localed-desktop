# localed-desktop

Optional desktop locale and keyboard integration extracted from localed 0.4.0.
This is a separate project, not a replacement for systemd-localed or localed.
It never owns org.freedesktop.locale1, installs no D-Bus activation or
Polkit policy, and does not write system configuration files itself.

## Policy and scope

Desktop integration is observation-only by default, matching the localed 0.3.3
maintenance policy. Desktop keyboard changes and AccountsService language
notifications describe per-user preferences, not caller-authorized requests to
change system defaults. Use explicit authorized localectl or locale1 requests
for system changes.

Administrators who need the historical desktop-to-system policy can build
with `-Dsystem-sync=true` (default: false). This compiles the optional locale1
client and synchronization paths. It does not activate them: an administrator
must also start the standalone helper as root with `--sync-system-defaults`.
Disable the core's automatic companion launch before doing so. Managed
companions and unprivileged workers always reject this flag. Builds without
system-sync reject it with exit status 2.

The optional bridge makes locale1 calls as the privileged supervisor, not as
the original desktop user. It is an explicit administrator policy, not an
extension of the original user's Polkit authorization. Keyboard changes use
SetX11Keyboard and SetVConsoleKeyboard without conversion; language changes
use the localed UpdateLocale extension without a SetLocale fallback. The
AccountsService synchronization path requires the configured privileged group
(default wheel) and an unambiguous active local user session. Observation
itself does not require group membership or an active session for
AccountsService notifications. The helper never writes configuration files
directly.

The companion does not install its own automatic service startup. Compatible
localed versions can discover and start `localed-input-sources-helper` after
acquiring locale1. Automatic startup remains observation-only, regardless
of build options. Keyboard monitoring retains verified graphical session
selection and the helper privilege drop.

## Build

Requires GLib/GIO/GModule >= 2.56, Meson, Ninja, and a C compiler. Tests
require Python 3 and, for GNOME, glib-compile-schemas. At runtime,
session monitoring requires elogind/logind, the selected desktop and
setpriv (util-linux) for running the helper as the verified session user.

    meson setup build --prefix=/usr --libdir=lib64 --libexecdir=/usr/libexec \
      -Ddesktop-backend=both -Dtests=true
    meson compile -C build
    meson test -C build --print-errorlogs
    meson install -C build

The `desktop-backend` build option controls which modules are installed:
`gnome`, `plasma6`, `both`, or `none` (default). With the Slackware paths
above, `both` installs `gnome.so` and `plasma.so` in
`/usr/lib64/localed/backends/`. The helper executable is independent of
that option and discovers either installed module at startup. With no
modules installed it retains AccountsService monitoring only. Restart the
helper (or its supervising localed daemon) after installing or replacing a
module. Missing or incompatible modules are skipped.

The Phase 3 manager maintains separate discovery monitors and session-bound
instances. The keyboard worker is enabled only for an unambiguous active
local graphical session; competing sessions cannot concurrently own keyboard
observation. The module ABI is internal (version 8 without system-sync, version 9 with it); each module exports
one descriptor query and contains its own session reader. The loader uses
only fixed installation paths and checks root ownership and permissions
before loading. Modules are resident until process exit to preserve static
GTypes and callbacks. Install modules and helper from the same package
version and feature configuration; older integrated Phase 3 and standalone ABI 7 modules are not compatible.
The worker reserves its original stdout for serialized snapshots and sends
ordinary diagnostics to stderr. GNOME selects the first MRU XKB source
still present in the configured list, matching complete layout/variant IDs.

With a compatible localed, install both projects into the same libexec directory
and restart localed to enable automatic observation. Do not start a second
companion manually. For independent operation, disable the core's automatic
companion launch with --no-desktop-companion.

The project installs exactly one executable, `localed-input-sources-helper`.
The supervisor runs as root and invokes the same executable with
`--session-worker=gnome` or `--session-worker=plasma6` after dropping to the verified session user's UID and GID.
The worker cannot enable synchronization or run as root. The core starts the
supervisor with `--managed-companion` in observation-only mode.
For independent operation, run the installed `localed-input-sources-helper`
as root after disabling the core's automatic launch. With system-sync built in,
add `--sync-system-defaults` only when automatic system changes are desired. Do not run the legacy
integrated daemon and the companion simultaneously. The helper retains its historical
name, `localed-input-sources-helper`; remove or upgrade any legacy integrated
package before installing the companion to avoid conflicting ownership of
that executable.

### Build layout and validation

The root Meson file defines project configuration and dependencies.
The single executable target is defined in `src/meson.build`, module
targets in `src/backends/`, and tests in `tests/`. The module ABI tests load
actual build-tree shared objects, validate descriptors and create multiple
instances; only dedicated test executables permit uninstalled module paths.
Regression tests check stdout isolation, six GNOME MRU cases, AccountsService
observation on a private bus without locale1 calls, keyboard observation and
exact exit status 2 for rejected command-line combinations.

To check every configuration with compiler warnings treated as errors:

```sh
for backend in none gnome plasma6 both; do
  meson setup "build-strict-$backend" \
    -Ddesktop-backend="$backend" -Dtests=true -Dwerror=true &&
  meson compile -C "build-strict-$backend" &&
  meson test -C "build-strict-$backend" --print-errorlogs || exit 1
done
```

To run AddressSanitizer (including leak detection) and UndefinedBehaviorSanitizer:

```sh
for backend in none gnome plasma6 both; do
  meson setup "build-asan-$backend" \
    -Ddesktop-backend="$backend" -Dtests=true -Dwerror=true \
    -Dbuildtype=debug -Db_sanitize=address,undefined -Db_lundef=false &&
  meson compile -C "build-asan-$backend" &&
  ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 \
    UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 \
    G_SLICE=always-malloc \
    meson test -C "build-asan-$backend" --print-errorlogs || exit 1
done
```

GitHub Actions runs both checks for every backend and both system-sync
settings on Ubuntu (16 configurations). To test optional synchronization
support locally, use a separate build directory with `-Dsystem-sync=true`.
The client tests use an invalid bus address, never the host locale1 service. These tests
do not replace live integration testing on Slackware with elogind and
the corresponding desktop. The build tree places `localed-input-sources-helper`
under `build/src/` and test binaries under `build/tests/`. Only the helper
is installed in the configured libexec directory. Remove any obsolete
`localed-desktop` executable left over from an earlier development install.

## Provenance

Extracted from nater1983/localed at 6c941f6560f9224f14c00663919dd7bd2cf6a691.
Desktop maintenance fixes imported from localed branch 0.3.0 at
403e12b5cb84e3fdff53939dfc8831fb8a3db85c (0.3.3 development).
Original authorship and GPL licensing are retained. The standalone adapter,
build and tests require independent validation before release.
