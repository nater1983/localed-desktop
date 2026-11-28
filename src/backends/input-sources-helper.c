/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "config.h"
#include <glib.h>
#include <locale.h>
#include "input-sources-helper.h"
#include "backend-module.h"

int
rcl_input_sources_helper_run(const gchar *id)
{
  const gchar *filename;
  g_autofree gchar *path = NULL;
  g_autoptr(GError) error = NULL;
  const RclBackendModuleDescriptor *descriptor;

  setlocale(LC_ALL, "");
  bindtextdomain(GETTEXT_PACKAGE, LOCALEDIR);
  bind_textdomain_codeset(GETTEXT_PACKAGE, "UTF-8");
  textdomain(GETTEXT_PACKAGE);

  if (g_strcmp0(id, "gnome") == 0)
    filename = "gnome.so";
  else if (g_strcmp0(id, "plasma6") == 0)
    filename = "plasma.so";
  else
  {
    g_printerr("Unknown session-worker backend\n");
    return 2;
  }

  path = g_build_filename(RCL_BACKEND_MODULE_DIR, filename, NULL);
  descriptor = rcl_backend_module_open(path, id, &error);
  if (!descriptor)
  {
    g_printerr("Cannot load session-worker module: %s\n",
               error ? error->message : "unknown error");
    return 1;
  }

  return descriptor->run_worker();
}
