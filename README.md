# localed-desktop

Optional desktop locale and keyboard integration extracted from localed 0.4.0.
This is a separate project, not a replacement for systemd-localed or localed.
It never owns org.freedesktop.locale1, installs no D-Bus activation or
Polkit policy, and does not write system configuration files itself.

## Policy and scope

The default is observation only. An administrator may explicitly launch it
with `--sync-system-defaults` to opt into the historical automatic
desktop-to-system synchronization policy. This is not standard locale1
behavior. It can affect other users and consoles; do not enable it unless
that is the desired system policy. The companion does not install its own automatic service startup. Compatible
localed versions can discover and start `localed-input-sources-helper` after
acquiring locale1; that launch is observation-only.

Keyboard synchronization uses authorized locale1 SetX11Keyboard and
SetVConsoleKeyboard calls with conversion disabled. Language synchronization
uses localed's nonstandard UpdateLocale extension to preserve other locale
assignments; a service without this extension will reject that update.
There is intentionally no fallback to SetLocale replacement behavior.
AccountsService monitoring retains the privileged-group and unique active
local account checks. Keyboard monitoring retains the original graphical
session selection and helper privilege drop. No changes are requested from
locale1 in observation mode.

## Build

Requires GLib/GIO/GModule >= 2.56, Meson, Ninja, and a C compiler. At runtime,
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
synchronization. The module ABI is internal (version 7); each module exports
one descriptor query and contains its own session reader. The loader uses
only fixed installation paths and checks root ownership and permissions
before loading. Modules are resident until process exit to preserve static
GTypes and callbacks. Install modules and helper from the same package
version; older integrated Phase 3 modules are not compatible.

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
as root; for explicit opt-in synchronization, pass `--sync-system-defaults`.
Do not run the legacy integrated daemon and the companion with automatic
synchronization enabled simultaneously. The helper retains its historical
name, `localed-input-sources-helper`; remove or upgrade any legacy integrated
package before installing the companion to avoid conflicting ownership of
that executable.

### Build layout and validation

The root Meson file defines project configuration and dependencies.
The single executable target is defined in `src/meson.build`, module
targets in `src/backends/`, and tests in `tests/`. The module ABI tests load
actual build-tree shared objects, validate descriptors and create multiple
instances; only the test executable permits uninstalled module paths.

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

GitHub Actions runs both checks for each backend on Ubuntu. These tests
do not replace live integration testing on Slackware with elogind and
the corresponding desktop. The build tree places `localed-input-sources-helper`
under `build/src/` and test binaries under `build/tests/`. Only the helper
is installed in the configured libexec directory. Remove any obsolete
`localed-desktop` executable left over from an earlier development install.

## Provenance

Extracted from nater1983/localed at 6c941f6560f9224f14c00663919dd7bd2cf6a691.
Original authorship and GPL licensing are retained. The standalone adapter,
build and tests require independent validation before release.
