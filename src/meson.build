# Shared desktop integration sources

common_sources = files(
  'rcl-accounts-service.c',
  'rcl-session.c',
  'rcl-session-monitor.c',
  'rcl-xkb-config.c',
)

locale_client_sources = []
if system_sync
  locale_client_sources = files('rcl-locale-client.c')
  common_sources += locale_client_sources
endif

subdir('backends')

common_sources += backend_common_sources

# One installed executable, with supervisor and unprivileged worker modes.
desktop_companion = executable(
  'localed-input-sources-helper',
  files('main.c') + common_sources,
  include_directories: inc,
  dependencies: deps,
  export_dynamic: true,
  link_args: [host_export_arg],
  link_depends: host_export_map,
  install: true,
  install_dir: libexecdir,
)
