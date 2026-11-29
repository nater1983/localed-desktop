#pragma once

#include <glib.h>

gboolean rcl_input_sources_protocol_open(void);
void rcl_input_sources_protocol_close(void);

/* Only serialized snapshot lines may use the original stdout pipe. */
void rcl_input_sources_write_snapshot(const gchar *snapshot);
