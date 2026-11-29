/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <gio/gio.h>
#include "../src/backends/session-worker-environment.h"

static void
test_worker_environment(void)
{
  g_autoptr(GSubprocessLauncher) launcher =
    g_subprocess_launcher_new(G_SUBPROCESS_FLAGS_NONE);
  const gchar *variables[] = {
    "XDG_DATA_DIRS", "XDG_CONFIG_DIRS",
    "XDG_CACHE_HOME", "XDG_STATE_HOME",
    "GSETTINGS_SCHEMA_DIR", "DCONF_PROFILE",
    "GIO_EXTRA_MODULES", "GIO_MODULE_DIR", NULL
  };

  for (guint i = 0; variables[i]; i++)
    g_subprocess_launcher_setenv(launcher, variables[i], "/root/unwanted", TRUE);
  g_subprocess_launcher_setenv(launcher, "HOME", "/home/test", TRUE);
  g_subprocess_launcher_setenv(launcher, "DBUS_SESSION_BUS_ADDRESS", "unix:path=/tmp/test-bus", TRUE);
  g_subprocess_launcher_setenv(launcher, "G_MESSAGES_DEBUG", "all", TRUE);

  rcl_session_worker_reset_environment(launcher);

  for (guint i = 0; variables[i]; i++)
    g_assert_null(g_subprocess_launcher_getenv(launcher, variables[i]));
  g_assert_cmpstr(g_subprocess_launcher_getenv(launcher, "HOME"), ==, "/home/test");
  g_assert_cmpstr(g_subprocess_launcher_getenv(launcher, "DBUS_SESSION_BUS_ADDRESS"),
                  ==, "unix:path=/tmp/test-bus");
  g_assert_cmpstr(g_subprocess_launcher_getenv(launcher, "G_MESSAGES_DEBUG"), ==, "all");
}

int
main(int argc, char **argv)
{
  g_test_init(&argc, &argv, NULL);
  g_test_add_func("/worker/environment", test_worker_environment);
  return g_test_run();
}
