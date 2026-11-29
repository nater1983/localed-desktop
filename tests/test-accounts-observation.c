/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <gio/gio.h>
#include "rcl-accounts-service.h"

static void
iterate_for(guint milliseconds)
{
  gint64 deadline = g_get_monotonic_time() + milliseconds * G_TIME_SPAN_MILLISECOND;
  do {
    while (g_main_context_iteration(NULL, FALSE))
      ;
    g_usleep(1000);
  } while (g_get_monotonic_time() < deadline);
}

static void
request_name(GDBusConnection *connection, const gchar *name)
{
  g_autoptr(GError) error = NULL;
  g_autoptr(GVariant) reply = g_dbus_connection_call_sync(connection,
    "org.freedesktop.DBus", "/org/freedesktop/DBus", "org.freedesktop.DBus",
    "RequestName", g_variant_new("(su)", name, 0u),
    G_VARIANT_TYPE("(u)"), G_DBUS_CALL_FLAGS_NONE, 5000, NULL, &error);
  guint status;
  g_assert_no_error(error);
  g_assert_nonnull(reply);
  g_variant_get(reply, "(u)", &status);
  g_assert_cmpuint(status, ==, 1u);
}

static GDBusMessage *
count_locale_calls(GDBusConnection *connection, GDBusMessage *message,
                   gboolean incoming, gpointer data)
{
  (void) connection;
  if (incoming && g_dbus_message_get_message_type(message) == G_DBUS_MESSAGE_TYPE_METHOD_CALL &&
      g_strcmp0(g_dbus_message_get_path(message), "/org/freedesktop/locale1") == 0)
    g_atomic_int_inc((gint *) data);
  return message;
}

static void
emit_language(GDBusConnection *client, RclAccountsService *service,
              const gchar *path, const gchar *language, const gchar *expected_log)
{
  g_autoptr(GError) error = NULL;
  GVariantBuilder changed;
  guint before = rcl_accounts_service_test_observed_languages(service);
  gint64 deadline = g_get_monotonic_time() + 5 * G_TIME_SPAN_SECOND;

  g_test_expect_message(NULL, G_LOG_LEVEL_DEBUG, expected_log);
  g_variant_builder_init(&changed, G_VARIANT_TYPE("a{sv}"));
  g_variant_builder_add(&changed, "{sv}", "Language", g_variant_new_string(language));
  g_assert_true(g_dbus_connection_emit_signal(client, NULL, path,
    "org.freedesktop.DBus.Properties", "PropertiesChanged",
    g_variant_new("(sa{sv}@as)", "org.freedesktop.Accounts.User",
                  &changed, g_variant_new_strv(NULL, 0)), &error));
  g_assert_no_error(error);
  g_assert_true(g_dbus_connection_flush_sync(client, NULL, &error));
  g_assert_no_error(error);
  while (rcl_accounts_service_test_observed_languages(service) == before &&
         g_get_monotonic_time() < deadline)
    iterate_for(10);
  g_assert_cmpuint(rcl_accounts_service_test_observed_languages(service), ==, before + 1);
  g_test_assert_expected_messages();
}

static void
test_accounts_observation(void)
{
  g_autoptr(GTestDBus) bus = g_test_dbus_new(G_TEST_DBUS_NONE);
  g_autoptr(RclAccountsService) service = NULL;
  g_autoptr(GDBusConnection) client = NULL;
  g_autoptr(GError) error = NULL;
  gint locale_calls = 0;
  guint filter;
  gint64 deadline;

  g_test_dbus_up(bus);
  g_setenv("DBUS_SYSTEM_BUS_ADDRESS", g_test_dbus_get_bus_address(bus), TRUE);
  client = g_dbus_connection_new_for_address_sync(g_test_dbus_get_bus_address(bus),
    G_DBUS_CONNECTION_FLAGS_AUTHENTICATION_CLIENT |
    G_DBUS_CONNECTION_FLAGS_MESSAGE_BUS_CONNECTION, NULL, NULL, &error);
  g_assert_no_error(error);
  g_assert_nonnull(client);
  g_dbus_connection_set_exit_on_close(client, FALSE);
  request_name(client, "org.freedesktop.Accounts");
  request_name(client, "org.freedesktop.locale1");
  filter = g_dbus_connection_add_filter(client, count_locale_calls, &locale_calls, NULL);

  service = rcl_accounts_service_new();
  g_assert_true(rcl_accounts_service_start(service, &error));
  g_assert_no_error(error);
  deadline = g_get_monotonic_time() + 5 * G_TIME_SPAN_SECOND;
  while (!rcl_accounts_service_test_is_subscribed(service) &&
         g_get_monotonic_time() < deadline)
    iterate_for(10);
  g_assert_true(rcl_accounts_service_test_is_subscribed(service));

  emit_language(client, service, "/org/freedesktop/Accounts/User0", "es_ES.UTF-8",
    "observed AccountsService language change for uid 0: \"es_ES.UTF-8\"; system locale unchanged");
  emit_language(client, service, "/org/freedesktop/Accounts/User1000", "de_DE.UTF-8",
    "observed AccountsService language change for uid 1000: \"de_DE.UTF-8\"; system locale unchanged");
  emit_language(client, service, "/org/freedesktop/Accounts/User1000", "es_ES.UTF-8\nforged",
    "observed AccountsService language change for uid 1000: \"es_ES.UTF-8\\nforged\"; system locale unchanged");
  iterate_for(100);
  g_assert_cmpint(g_atomic_int_get(&locale_calls), ==, 0);

  rcl_accounts_service_stop(service);
  rcl_accounts_service_stop(service);
  g_clear_object(&service);
  g_dbus_connection_remove_filter(client, filter);
  g_assert_true(g_dbus_connection_close_sync(client, NULL, &error));
  g_assert_no_error(error);
  g_clear_object(&client);
  g_unsetenv("DBUS_SYSTEM_BUS_ADDRESS");
  g_test_dbus_down(bus);
}

int
main(int argc, char **argv)
{
  g_test_init(&argc, &argv, NULL);
  g_test_add_func("/accounts/language-observation", test_accounts_observation);
  return g_test_run();
}
