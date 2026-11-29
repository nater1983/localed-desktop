/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include "input-sources-protocol.h"

/* Keep the original stdout exclusively for snapshots. Redirect ordinary
 * stdout (including GLib/GIO debug output) to stderr before backend startup. */
static FILE *snapshot_stream;

void
rcl_input_sources_write_snapshot(const gchar *snapshot)
{
  if (fprintf(snapshot_stream, "%s\n", snapshot) < 0 ||
      fflush(snapshot_stream) == EOF)
    g_printerr("%s\n", _("could not write input-sources snapshot"));
}

gboolean
rcl_input_sources_protocol_open(void)
{
  int fd = fcntl(STDOUT_FILENO, F_DUPFD_CLOEXEC, 3);

  if (fd < 0)
    return FALSE;
  snapshot_stream = fdopen(fd, "w");
  if (!snapshot_stream)
  {
    close(fd);
    return FALSE;
  }
  if (dup2(STDERR_FILENO, STDOUT_FILENO) < 0)
  {
    fclose(snapshot_stream);
    snapshot_stream = NULL;
    return FALSE;
  }
  return TRUE;
}

void
rcl_input_sources_protocol_close(void)
{
  if (snapshot_stream)
    fclose(snapshot_stream);
  snapshot_stream = NULL;
}
