project(
  'localed-desktop',
  'c',
  version: '0.1.0',
  license: 'GPL-2.0-or-later',
  meson_version: '>= 0.58.0',
  default_options: [
    'c_std=gnu11',
    'warning_level=2',
  ],
)

# Dependencies

glib_dep = dependency('glib-2.0', version: '>= 2.56')
gio_dep = dependency('gio-2.0', version: '>= 2.56')
gio_unix_dep = dependency('gio-unix-2.0', version: '>= 2.56')
gmodule_dep = dependency('gmodule-2.0', version: '>= 2.56')

deps = [
  glib_dep,
  gio_dep,
  gio_unix_dep,
  gmodule_dep,
]

# Compiler arguments

add_project_arguments(
  '-DGETTEXT_PACKAGE="localed-desktop"',
  '-include',
  'glib/gi18n-lib.h',
  language: 'c',
)

# Build options

desktop_backend = get_option('desktop-backend')
privileged_group = get_option('privileged-group')
enable_tests = get_option('tests')

# Installation paths

prefix = get_option('prefix')
libexecdir = get_option('libexecdir')
localedir = get_option('localedir')

helper_dir = libexecdir
if not helper_dir.startswith('/')
  helper_dir = join_paths(prefix, helper_dir)
endif
input_sources_helper = join_paths(helper_dir, 'localed-input-sources-helper')

backend_module_dir = get_option('libdir')
if not backend_module_dir.startswith('/')
  backend_module_dir = join_paths(prefix, backend_module_dir)
endif
backend_module_dir = join_paths(backend_module_dir, 'localed', 'backends')

# Configuration header

conf = configuration_data()

conf.set_quoted('PACKAGE_VERSION', meson.project_version())
conf.set_quoted('LOCALEDIR', join_paths(prefix, localedir))
conf.set_quoted('PRIVILEGED_GROUP', privileged_group)
conf.set_quoted('RCL_INPUT_SOURCES_HELPER', input_sources_helper)

conf.set_quoted('RCL_BACKEND_MODULE_DIR', backend_module_dir)

configure_file(
  output: 'config.h',
  configuration: conf,
)

# Shared include directories

inc = include_directories('.', 'src')

# Build targets

subdir('src')

if enable_tests
  subdir('tests')
endif

# Build summary

summary({
  'GLib': glib_dep.version(),
  'GIO': gio_dep.version(),
  'GIO Unix': gio_unix_dep.version(),
  'GModule': gmodule_dep.version(),
}, section: 'Dependencies')

summary({
  'Prefix': prefix,
  'Libexec directory': libexecdir,
  'Locale directory': localedir,
  'Input sources helper': input_sources_helper,
  'Backend modules': backend_module_dir,
}, section: 'Installation paths')

summary({
  'Desktop backend': desktop_backend,
  'Privileged group': privileged_group,
  'Tests': enable_tests,
}, section: 'Configuration', bool_yn: true)
