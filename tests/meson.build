# Locale client tests

locale_client_test = executable(
  'test-locale-client',
  files('test-locale-client.c') + locale_client_sources,
  include_directories: inc,
  dependencies: deps,
)

test(
  'observation mode does not write system configuration',
  locale_client_test,
)

# Desktop backend tests

if desktop_backend != 'none'
  subdir('backends/' + desktop_backend)

  input_sources_test = executable(
    'test-input-sources',
    backend_test_sources + common_sources + backend_sources,
    include_directories: [inc] + backend_inc,
    dependencies: deps,
  )

  test(
    'desktop backend lifecycle',
    input_sources_test,
    timeout: 30,
  )
endif

# CLI dispatch must reject conflicting worker/supervisor modes without
# opening the system or session bus, regardless of the test runner UID.
test('companion command line', desktop_companion, args: ['--help'])
test('worker cannot synchronize system defaults', desktop_companion,
  args: ['--session-worker', '--sync-system-defaults'], should_fail: true)
test('worker cannot be a managed companion', desktop_companion,
  args: ['--session-worker', '--managed-companion'], should_fail: true)
test('managed companion cannot synchronize system defaults', desktop_companion,
  args: ['--managed-companion', '--sync-system-defaults'], should_fail: true)
