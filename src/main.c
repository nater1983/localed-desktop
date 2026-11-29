/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "config.h"
#include <gio/gio.h>
#include <glib-unix.h>
#include <signal.h>
#include <unistd.h>
#include "rcl-accounts-service.h"
#if HAVE_SYSTEM_SYNC
#include "rcl-locale-client.h"
#endif
#include "backends/backend-manager.h"
#include "backends/input-sources-helper.h"

static gboolean stop_loop(gpointer data)
{
  g_main_loop_quit(data);
  return G_SOURCE_CONTINUE;
}

int main(int argc, char **argv)
{
  gboolean sync = FALSE;
  gboolean debug = FALSE;
  g_autofree gchar *session_worker = NULL;
  gboolean managed_companion = FALSE;
  GOptionEntry options[] = {
    { "sync-system-defaults", 0, 0, G_OPTION_ARG_NONE, &sync,
      "Enable administrator-configured synchronization (requires build support)", NULL },
    { "debug", 'd', 0, G_OPTION_ARG_NONE, &debug, "Enable debug logging", NULL },
    { "session-worker", 0, G_OPTION_FLAG_HIDDEN, G_OPTION_ARG_STRING, &session_worker,
      "Run the unprivileged input-source reader", "BACKEND" },
    { "managed-companion", 0, G_OPTION_FLAG_HIDDEN, G_OPTION_ARG_NONE, &managed_companion,
      "Run under localed supervision", NULL },
    { NULL }
  };
  g_autoptr(GError) error = NULL;
  g_autoptr(GOptionContext) context = g_option_context_new("- optional desktop locale integration");
  g_autoptr(GMainLoop) loop = NULL;
  g_autoptr(RclAccountsService) accounts = NULL;
  RclBackendManager *manager = NULL;
  const gchar *const backend_ids[] = { "gnome", "plasma6", NULL };
  guint sigint, sigterm;

  g_option_context_add_main_entries(context, options, NULL);
  if (!g_option_context_parse(context, &argc, &argv, &error) || argc != 1) {
    g_printerr("%s\n", error ? error->message : "Unexpected argument");
    return 2;
  }
  if (sync && (session_worker || managed_companion)) {
    g_printerr("Managed companion and session workers are observation-only.\n");
    return 2;
  }
#if !HAVE_SYSTEM_SYNC
  if (sync) {
    g_printerr("Desktop integration is observation-only; system-sync is disabled at build time.\n");
    return 2;
  }
#endif
  if (session_worker) {
    if (managed_companion || getuid() == 0 || geteuid() == 0) {
      g_printerr("Session workers require an unprivileged user and cannot synchronize system defaults.\n");
      return 2;
    }
    return rcl_input_sources_helper_run(session_worker);
  }
  if (geteuid() != 0) {
    g_printerr("Administrator privileges required to launch helpers under the verified session UID.\n");
    return 1;
  }
  if (debug)
    g_setenv("G_MESSAGES_DEBUG", "all", TRUE);
#if HAVE_SYSTEM_SYNC
  rcl_locale_client_set_sync(sync);
#endif
  g_message("localed-input-sources-helper %s: %s", PACKAGE_VERSION,
            sync ? "explicit administrator synchronization enabled" : "observation only");
  loop = g_main_loop_new(NULL, FALSE);
  accounts = rcl_accounts_service_new();
  if (!rcl_accounts_service_start(accounts, &error)) {
    g_warning("AccountsService start failed; reconnect may be attempted: %s",
              error ? error->message : "system bus unavailable");
    g_clear_error(&error);
  }
  manager = rcl_backend_manager_new();
  for (guint i = 0; backend_ids[i]; i++) {
    if (rcl_backend_manager_load(manager, backend_ids[i], &error))
      g_message("Loaded desktop backend module: %s", backend_ids[i]);
    else {
      g_debug("Desktop backend %s unavailable: %s", backend_ids[i],
              error ? error->message : "unknown error");
      g_clear_error(&error);
    }
  }
  if (!rcl_backend_manager_start(manager, &error)) {
    g_debug("Desktop backend startup pending: %s",
            error ? error->message : "monitor reconnect pending");
    g_clear_error(&error);
  }
  sigint = g_unix_signal_add(SIGINT, stop_loop, loop);
  sigterm = g_unix_signal_add(SIGTERM, stop_loop, loop);
  g_main_loop_run(loop);
  g_source_remove(sigint);
  g_source_remove(sigterm);
  rcl_backend_manager_free(manager);
  rcl_accounts_service_stop(accounts);
  return 0;
}
