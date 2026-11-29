# Changelog

## 0.1.0 (unreleased)

- Extract GNOME, Plasma 6, AccountsService and shared session monitors from localed.
- Install one executable, `localed-input-sources-helper`, with supervisor and unprivileged session-worker modes; do not claim the locale1 bus name.
- Observe by default; require an explicit administrator switch for automatic synchronization.
- Route enabled writes through locale1 instead of in-process privileged setters.
- Carry over backend lifecycle tests and add an observation-mode test.
- Split Meson build definitions into common, backend-specific and test subdirectories.
- Remove unused variables and parameters from AccountsService and both desktop backends.
- Add the missing standalone observation-mode regression test with an isolated system-bus address.
- Add GitHub Actions strict compilation and ASan/UBSan coverage for all four backend configurations.
- Retain the historical installed helper name, `localed-input-sources-helper`, in the standalone desktop package.
- Support managed observation-only startup by localed and reject conflicting worker/supervisor options.
- Port the Phase 3 GModule loader, session-bound backend manager and session discovery to the standalone helper; use authorized locale1 D-Bus calls instead of in-process core APIs.
- Install GNOME and Plasma 6 as independent gnome.so and plasma.so modules; support both in one build and detect installed modules at runtime.
- Define internal module ABI version 7 with supervisor factory and unprivileged reader entry points, trusted installation paths and restricted host symbol exports.
- Extend CI to the both configuration and add real shared-module loading and ABI validation tests.
- Backport desktop fixes from localed branch 0.3.0 (0.3.3 development, 403e12b5cb84e3fdff53939dfc8831fb8a3db85c).
- Make desktop keyboard and AccountsService language monitoring observation-only by default; exclude the optional locale1 synchronization bridge unless built with system-sync=true. Require the explicit administrator runtime flag, reject it for managed companions and workers, and retain the privileged-group check only for opt-in AccountsService synchronization.
- Keep GModule discovery, session arbitration and privilege separation; rename the worker gate to monitor_enabled and use distinct internal module ABI versions 8 (observation-only build) and 9 (system-sync build) for the changed host API.
- Reserve stdout for serialized snapshots and redirect ordinary GLib/stdio diagnostics to stderr; match GNOME MRU entries against the full configured XKB source IDs, including variants.
- Add real GNOME module MRU and stdout isolation regressions, AccountsService signal tests on a private bus and keyboard observation tests. Replace deprecated should_fail tests with exact exit status checks.
- Cover both system-sync settings in the strict and sanitizer CI matrix, and test the optional client with an invalid system-bus address.
- Forward-port Plasma complete snapshot deduplication, retaining changes to layout order, active layout, variants and options; reset the cache when the keyboard service restarts.
- Reset inherited XDG search paths and per-user GSettings/dconf/GIO overrides in both worker launchers. Keep the verified user's home and D-Bus address and use standard XDG defaults instead of root-specific paths.
- Add regression coverage for snapshot deduplication and worker environment isolation.
- Include the observed AccountsService language preference and UID in debug output, escaping control characters; verify the diagnostic and absence of locale1 calls in the private-bus regression test.

### Live validation
- Live GNOME/GDM validation on Slackware with patched SysVinit session startup (2026-11-28): AccountsService personal language `es_ES.UTF-8` and GSettings personal region `de_DE.UTF-8` were applied after logout/login; GNOME Shell inherited Spanish `LANG` and German regional `LC_*` values. `localectl status`, `lang.sh` and `lang.csh` continued reporting `en_US.UTF-8` system defaults. AccountsService observation also logged the actual language value. Reboot, separate-user and extracted Plasma 6 runtime validation remain pending.
