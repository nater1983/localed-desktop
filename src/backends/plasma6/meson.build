# Plasma 6 module: discovery, session backend and unprivileged reader.
plasma6_backend_sources = files('plasma6-backend.c')
plasma_module = shared_module(
  'plasma',
  plasma6_backend_sources + files('plasma6-module.c', 'plasma6-input-sources-helper.c'),
  include_directories: inc,
  dependencies: deps,
  name_prefix: '',
  gnu_symbol_visibility: 'hidden',
  override_options: ['b_lundef=false'],
  install: true,
  install_dir: backend_module_dir,
)
backend_modules += [plasma_module]
