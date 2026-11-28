# Shared desktop integration sources

locale_client_sources = files('rcl-locale-client.c')

common_sources = locale_client_sources + files(
  'rcl-accounts-service.c',
  'rcl-session.c',
  'rcl-session-monitor.c',
  'rcl-xkb-config.c',
)

subdir('backends')

common_sources += backend_common_sources

# Desktop companion daemon

executable(
  'localed-desktop',
  files('main.c') + common_sources + backend_sources,
  include_directories: inc,
  dependencies: deps,
  install: true,
  install_dir: libexecdir,
)

# Session input sources helper

if desktop_backend != 'none'
  executable(
    'localed-desktop-input-sources-helper',
    helper_main_sources + helper_sources,
    include_directories: inc,
    dependencies: deps,
    install: true,
    install_dir: libexecdir,
  )
endif
