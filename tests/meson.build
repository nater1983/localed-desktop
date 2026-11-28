# Locale client tests
locale_client_test = executable(
  'test-locale-client',
  files('test-locale-client.c') + locale_client_sources,
  include_directories: inc,
  dependencies: deps,
)
test('observation mode does not write system configuration', locale_client_test)

# Per-desktop lifecycle tests retain direct source coverage.
module_args = []
if desktop_backend in ['gnome', 'both']
  gnome_test = executable(
    'test-gnome-input-sources',
    files('backends/gnome/test-input-sources.c') + common_sources + gnome_backend_sources,
    include_directories: [inc, include_directories('../src/backends/gnome')],
    dependencies: deps,
  )
  test('GNOME desktop backend lifecycle', gnome_test, timeout: 30)
  module_args += ['gnome', gnome_module.full_path()]
endif
if desktop_backend in ['plasma6', 'both']
  plasma_test = executable(
    'test-plasma6-input-sources',
    files('backends/plasma6/test-input-sources.c') + common_sources + plasma6_backend_sources,
    include_directories: [inc, include_directories('../src/backends/plasma6')],
    dependencies: deps,
  )
  test('Plasma 6 desktop backend lifecycle', plasma_test, timeout: 30)
  module_args += ['plasma6', plasma_module.full_path()]
endif

# Real dlopen tests use build-tree paths. The test-only define is never
# applied to the installed companion; its trusted-path checks stay enabled.
module_test = executable(
  'test-backend-modules',
  files('test-backend-modules.c') + common_sources,
  include_directories: inc,
  dependencies: deps,
  c_args: ['-DRCL_MODULE_TESTING'],
  export_dynamic: true,
  link_args: [host_export_arg],
  link_depends: host_export_map,
)
test('desktop module ABI and lifecycle', module_test,
  args: module_args, depends: backend_modules, timeout: 30)

# Reject conflicting worker/supervisor modes without contacting D-Bus.
test('companion command line', desktop_companion, args: ['--help'])
test('worker cannot synchronize system defaults', desktop_companion,
  args: ['--session-worker=gnome', '--sync-system-defaults'], should_fail: true)
test('worker cannot be a managed companion', desktop_companion,
  args: ['--session-worker=gnome', '--managed-companion'], should_fail: true)
test('managed companion cannot synchronize system defaults', desktop_companion,
  args: ['--managed-companion', '--sync-system-defaults'], should_fail: true)
