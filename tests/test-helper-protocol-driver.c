/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <glib.h>
#include <stdio.h>
#include "backends/backend-module.h"
#include "backends/input-sources-protocol.h"

int
main(int argc, char **argv)
{
  int result = 0;
  g_autoptr(GError) error = NULL;

  if (!rcl_input_sources_protocol_open())
    return 1;

  if (argc == 1)
  {
    g_debug("legacy debug diagnostic");
    g_log_structured("localed-test", G_LOG_LEVEL_MESSAGE,
                     "MESSAGE", "structured diagnostic");
    g_print("ordinary GLib stdout\n");
    puts("ordinary stdio stdout");
    rcl_input_sources_write_snapshot("(['us'], [''], @as [], 'us', '')");
  }
  else if (argc == 2)
  {
    const RclBackendModuleDescriptor *descriptor =
      rcl_backend_module_open(argv[1], "gnome", &error);
    if (!descriptor)
    {
      g_printerr("%s\n", error->message);
      result = 1;
    }
    else
      result = descriptor->run_worker();
  }
  else
    result = 2;

  rcl_input_sources_protocol_close();
  return result;
}
