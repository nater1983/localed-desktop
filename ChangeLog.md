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
- Make desktop keyboard and AccountsService language monitoring unconditionally observation-only; remove the locale1 synchronization bridge and reject the obsolete opt-in flag. Preserve the privileged-group build option only for compatibility.
- Keep GModule discovery, session arbitration and privilege separation; rename the worker gate to monitor_enabled and bump the internal module ABI to 8 for the changed host API.
- Reserve stdout for serialized snapshots and redirect ordinary GLib/stdio diagnostics to stderr; match GNOME MRU entries against the full configured XKB source IDs, including variants.
- Add real GNOME module MRU and stdout isolation regressions, AccountsService signal tests on a private bus and keyboard observation tests. Replace deprecated should_fail tests with exact exit status checks.
