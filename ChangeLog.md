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
- Add GitHub Actions strict compilation and ASan/UBSan coverage for all three backend configurations.
- Retain the historical installed helper name, `localed-input-sources-helper`, in the standalone desktop package.
- Support managed observation-only startup by localed and reject conflicting worker/supervisor options.
