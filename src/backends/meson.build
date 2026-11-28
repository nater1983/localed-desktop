# Shared backend interface, loader, arbitration and worker dispatch
backend_common_sources = files(
  'backend-interface.c',
  'backend-module.c',
  'backend-manager.c',
  'input-sources-helper.c',
  'input-sources-protocol.c',
)

backend_modules = []
host_export_conf = configuration_data()
sync_exports = ''
if system_sync
  sync_exports = '    rcl_locale_client_is_sync_enabled;\n' + \
                 '    rcl_locale_client_get_x11;\n' + \
                 '    rcl_locale_client_set_x11_keyboard;\n' + \
                 '    rcl_locale_client_set_vconsole_keyboard;'
endif
host_export_conf.set('SYSTEM_SYNC_EXPORTS', sync_exports)
host_export_map = configure_file(
  input: 'host-exports.map',
  output: 'host-exports.map',
  configuration: host_export_conf,
)
host_export_arg = '-Wl,--version-script=' + join_paths(meson.current_build_dir(), 'host-exports.map')
if not meson.get_compiler('c').has_link_argument(host_export_arg)
  error('Desktop modules require linker version-script support')
endif

if desktop_backend in ['gnome', 'both']
  subdir('gnome')
endif
if desktop_backend in ['plasma6', 'both']
  subdir('plasma6')
endif
