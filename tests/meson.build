# AccountsService observation tests use an isolated D-Bus bus.
python = import('python').find_installation('python3')
accounts_test = executable(
  'test-accounts-observation',
  files('test-accounts-observation.c', '../src/rcl-accounts-service.c', '../src/rcl-session.c') + locale_client_sources,
  include_directories: inc,
  dependencies: deps,
  c_args: ['-DRCL_LOCALE_TESTING'],
)
test('AccountsService language observation without locale1 calls',
  accounts_test, timeout: 30)

if system_sync
  locale_client_test = executable(
    'test-locale-client',
    files('test-locale-client.c') + locale_client_sources,
    include_directories: inc,
    dependencies: deps,
  )
  test('optional locale1 client defaults to observation', locale_client_test)
endif

# Per-desktop lifecycle tests retain direct source coverage.
module_args = []
if desktop_backend in ['gnome', 'both']
  gnome_test = executable(
    'test-gnome-input-sources',
    files('backends/gnome/test-input-sources.c') + common_sources + gnome_backend_sources,
    include_directories: [inc, include_directories('../src/backends/gnome')],
    dependencies: deps,
    c_args: ['-DRCL_BACKEND_TESTING'],
  )
  test('GNOME desktop backend lifecycle', gnome_test, timeout: 30)
  module_args += ['gnome', gnome_module.full_path()]
endif
if desktop_backend in ['plasma6', 'both']
  plasma_test = executable(
    'test-plasma6-input-sources',
    files('backends/plasma6/test-input-sources.c',
          '../src/backends/plasma6/plasma6-input-sources-helper.c') + common_sources + plasma6_backend_sources,
    include_directories: [inc, include_directories('../src/backends/plasma6')],
    dependencies: deps,
    c_args: ['-DRCL_BACKEND_TESTING'],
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

# Test the actual shared snapshot protocol and GNOME module reader.
protocol_test = executable(
  'test-helper-protocol-driver',
  files('test-helper-protocol-driver.c') + common_sources,
  include_directories: inc,
  dependencies: deps,
  c_args: ['-DRCL_MODULE_TESTING'],
  export_dynamic: true,
  link_args: [host_export_arg],
  link_depends: host_export_map,
)
test('helper stdout snapshot isolation', python,
  args: [files('test-helper-protocol.py'), 'protocol', protocol_test],
  timeout: 30)
if desktop_backend in ['gnome', 'both']
  schema_compiler = find_program('glib-compile-schemas')
  test('GNOME MRU configured-source regression', python,
    args: [files('test-helper-protocol.py'), 'gnome', protocol_test,
           schema_compiler.full_path(), gnome_module.full_path()],
    depends: gnome_module, timeout: 60)
endif

# Assert exact exit status and diagnostic, including manual invocation.
test('companion command line', desktop_companion, args: ['--help'])
cli_rejection = files('test-cli-rejection.py')
test('worker cannot synchronize system defaults', python,
  args: [cli_rejection, desktop_companion, '--session-worker=gnome', '--sync-system-defaults'])
test('worker cannot be a managed companion', python,
  args: [cli_rejection, desktop_companion, '--session-worker=gnome', '--managed-companion'])
test('managed companion cannot synchronize system defaults', python,
  args: [cli_rejection, desktop_companion, '--managed-companion', '--sync-system-defaults'])
if not system_sync
  test('manual companion cannot synchronize system defaults', python,
    args: [cli_rejection, desktop_companion, '--sync-system-defaults'])
endif

# Verify the worker launcher does not retain root-specific XDG paths.
worker_environment_test = executable(
  'test-worker-environment',
  files('test-worker-environment.c'),
  include_directories: inc,
  dependencies: deps,
)
test('session worker environment isolation', worker_environment_test)
