/*
 * Copyright (C) 2026 Nathaniel Russell <naterussell83@gmail.com>
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#include "config.h"

#include <gio/gio.h>
#include <glib.h>

#include "plasma6-backend.h"
#include "plasma6-input-sources-helper.h"

static void
test_plasma6_layout_names_signature(void)
{
  GVariant *reply;
  GVariant *layouts;
  GVariantIter iter;
  const gchar *short_name;
  const gchar *display_name;
  const gchar *long_name;
  guint count = 0;

  /*
   * This is the exact LayoutNames tuple returned by
   * org.kde.KeyboardLayouts.getLayoutsList(): shortName, displayName,
   * longName. The second field is not an XKB variant.
   */
  reply = g_variant_parse(G_VARIANT_TYPE("(a(sss))"),
                          "([('us', 'us', 'English (US)'), "
                          "('es', 'es', 'Spanish')],)",
                          NULL, NULL, NULL);
  g_assert_nonnull(reply);
  g_variant_get(reply, "(@a(sss))", &layouts);
  g_variant_iter_init(&iter, layouts);

  while (g_variant_iter_next(&iter, "(&s&s&s)",
                             &short_name, &display_name, &long_name))
  {
    if (count == 0)
    {
      g_assert_cmpstr(short_name, ==, "us");
      g_assert_cmpstr(display_name, ==, "us");
      g_assert_cmpstr(long_name, ==, "English (US)");
    }
    else
    {
      g_assert_cmpstr(short_name, ==, "es");
      g_assert_cmpstr(display_name, ==, "es");
      g_assert_cmpstr(long_name, ==, "Spanish");
    }
    count++;
  }

  g_assert_cmpuint(count, ==, 2);
  g_variant_unref(layouts);
  g_variant_unref(reply);
}

static void
test_plasma6_snapshot_format(void)
{
  const gchar *output =
      "(['us', 'es'], ['', ''], @as [], 'es', '')";
  GError *error = NULL;
  GVariant *snapshot;

  snapshot = g_variant_parse(
      G_VARIANT_TYPE(RCL_PLASMA6_BACKEND_SNAPSHOT_TYPE),
      output, NULL, NULL, &error);

  g_assert_no_error(error);
  g_assert_nonnull(snapshot);
  g_assert_true(g_variant_is_of_type(
      snapshot, G_VARIANT_TYPE(RCL_PLASMA6_BACKEND_SNAPSHOT_TYPE)));

  g_variant_unref(snapshot);
}

static void
test_plasma6_backend_start_stop(void)
{
  GTestDBus *bus = g_test_dbus_new(G_TEST_DBUS_NONE);
  RclBackend *backend;
  GError *error = NULL;
  guint i;

  g_test_dbus_up(bus);
  g_setenv("DBUS_SYSTEM_BUS_ADDRESS", g_test_dbus_get_bus_address(bus), TRUE);

  backend = rcl_plasma6_backend_new();
  for (i = 0; i < 2; i++)
  {
    g_assert_true(rcl_backend_start(backend, &error));
    g_assert_no_error(error);
    rcl_backend_stop(backend);
  }

  g_object_unref(backend);

  g_unsetenv("DBUS_SYSTEM_BUS_ADDRESS");
  g_test_dbus_down(bus);
  g_object_unref(bus);
}

static void
test_observation(void)
{
  g_test_expect_message(NULL, G_LOG_LEVEL_DEBUG, "received Plasma 6 input-sources snapshot:*");
  g_test_expect_message(NULL, G_LOG_LEVEL_DEBUG, "Plasma 6 input-sources snapshot parsed successfully:*");
  g_test_expect_message(NULL, G_LOG_LEVEL_DEBUG, "observed Plasma 6 input sources:*system keyboard defaults unchanged");
  rcl_plasma6_backend_test_observe("(['us', 'es'], ['', ''], @as [], 'es', '')");
  g_test_assert_expected_messages();
}

static void
test_plasma6_snapshot_deduplication(void)
{
  const gchar *samples[] = {
    "(['us', 'es'], ['', ''], @as [], 'us', '')",
    "(['us', 'es'], ['', ''], @as [], 'us', '')",
    "(['us', 'es'], ['', ''], @as [], 'es', '')",
    "(['us', 'es'], ['', ''], @as [], 'us', '')",
    "(['us', 'es', 'de'], ['', '', ''], @as [], 'us', '')",
    "(['us', 'de', 'es'], ['', '', ''], @as [], 'us', '')",
    "(['us', 'es'], ['', ''], @as [], 'us', '')",
    "(['us', 'es'], ['intl', ''], @as [], 'us', 'intl')",
    "(['us', 'es'], ['intl', ''], ['caps:swapescape'], 'us', 'intl')",
    "(['us', 'es'], ['intl', ''], ['caps:swapescape'], 'us', 'intl')",
  };
  g_autoptr(GVariant) previous = NULL;
  guint i;

  for (i = 0; i < G_N_ELEMENTS(samples); i++)
  {
    g_autoptr(GError) error = NULL;
    g_autoptr(GVariant) snapshot = g_variant_parse(
        G_VARIANT_TYPE(RCL_PLASMA6_BACKEND_SNAPSHOT_TYPE),
        samples[i], NULL, NULL, &error);
    g_assert_no_error(error);
    g_assert_nonnull(snapshot);
    g_assert_cmpint(rcl_plasma6_helper_test_snapshot_changed(&previous, snapshot),
                    ==, i != 1 && i != 9);
  }

  /* A new service lifetime must report the initial snapshot again. */
  {
    g_autoptr(GVariant) snapshot = g_variant_ref(previous);
    g_clear_pointer(&previous, g_variant_unref);
    g_assert_true(rcl_plasma6_helper_test_snapshot_changed(&previous, snapshot));
  }
}

int
main(int argc, char **argv)
{
  g_test_init(&argc, &argv, NULL);
  g_test_add_func("/plasma6/layout-names-signature",
                  test_plasma6_layout_names_signature);
  g_test_add_func("/plasma6/snapshot-format",
                  test_plasma6_snapshot_format);
  g_test_add_func("/plasma6/backend-start-stop",
                  test_plasma6_backend_start_stop);
  g_test_add_func("/plasma6/observation", test_observation);
  g_test_add_func("/plasma6/snapshot-deduplication",
                  test_plasma6_snapshot_deduplication);
  return g_test_run();
}
