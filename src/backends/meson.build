# Shared backend interface and session-worker entry point

backend_common_sources = files('backend-interface.c')
helper_main_sources = files('input-sources-helper.c')

backend_sources = []
helper_sources = []
backend_inc = []

# Only compile the selected desktop backend.

if desktop_backend == 'gnome'
  subdir('gnome')
elif desktop_backend == 'plasma6'
  subdir('plasma6')
endif
