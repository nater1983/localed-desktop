# Shared backend interface, loader, arbitration and worker dispatch
backend_common_sources = files(
  'backend-interface.c',
  'backend-module.c',
  'backend-manager.c',
  'input-sources-helper.c',
  'input-sources-protocol.c',
)

backend_modules = []
host_export_map = files('host-exports.map')
host_export_arg = '-Wl,--version-script=' + join_paths(meson.current_source_dir(), 'host-exports.map')
if not meson.get_compiler('c').has_link_argument(host_export_arg)
  error('Desktop modules require linker version-script support')
endif

if desktop_backend in ['gnome', 'both']
  subdir('gnome')
endif
if desktop_backend in ['plasma6', 'both']
  subdir('plasma6')
endif
