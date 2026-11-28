# GNOME module: discovery, session backend and unprivileged reader.
gnome_backend_sources = files('gnome-backend.c')
gnome_module = shared_module(
  'gnome',
  gnome_backend_sources + files('gnome-module.c', 'gnome-input-sources-helper.c'),
  include_directories: inc,
  dependencies: deps,
  name_prefix: '',
  gnu_symbol_visibility: 'hidden',
  override_options: ['b_lundef=false'],
  install: true,
  install_dir: backend_module_dir,
)
backend_modules += [gnome_module]
