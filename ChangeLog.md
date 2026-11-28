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
