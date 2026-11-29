/* SPDX-License-Identifier: GPL-2.0-or-later */
#pragma once

#include <gio/gio.h>

/* Workers use the verified account's home and runtime directory, set by
 * their launcher. Do not inherit search paths or per-user overrides from
 * the root supervisor. Unset XDG paths use the standard XDG defaults. */
static inline void
rcl_session_worker_reset_environment(GSubprocessLauncher *launcher)
{
  const gchar *variables[] = {
    "XDG_DATA_DIRS", "XDG_CONFIG_DIRS",
    "XDG_CACHE_HOME", "XDG_STATE_HOME",
    "GSETTINGS_SCHEMA_DIR", "DCONF_PROFILE",
    "GIO_EXTRA_MODULES", "GIO_MODULE_DIR",
    NULL
  };

  for (guint i = 0; variables[i]; i++)
    g_subprocess_launcher_unsetenv(launcher, variables[i]);
}
