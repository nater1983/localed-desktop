/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "rcl-locale-client.h"

static void
assert_observation_only(void)
{
  g_autoptr(GError) error = NULL;
  g_autofree gchar *layout = NULL;
  g_autofree gchar *model = NULL;
  g_autofree gchar *variant = NULL;
  g_autofree gchar *options = NULL;

  g_assert_true(rcl_locale_client_get_x11(
    &layout, &model, &variant, &options, &error));
  g_assert_no_error(error);

  g_assert_cmpstr(layout, ==, "");
  g_assert_cmpstr(model, ==, "");
  g_assert_cmpstr(variant, ==, "");
  g_assert_cmpstr(options, ==, "");

  g_assert_true(rcl_locale_client_set_x11_keyboard(
    "us,es", "pc105", "", "", &error));
  g_assert_no_error(error);

  g_assert_true(rcl_locale_client_set_vconsole_keyboard(
    "us", "", &error));
  g_assert_no_error(error);

  g_assert_true(rcl_locale_client_set_language(
    "en_US.UTF-8", &error));
  g_assert_no_error(error);
}

static void
test_observation_mode(void)
{
  /* The client must start in observation mode. */
  assert_observation_only();

  /* Explicitly disabling synchronization must restore observation mode. */
  rcl_locale_client_set_sync(TRUE);
  rcl_locale_client_set_sync(FALSE);
  assert_observation_only();
}

int
main(int argc, char **argv)
{
  /* Never contact the real system bus, even if observation mode regresses.
   * Any attempted locale1 request must fail with this invalid transport. */
  g_setenv("DBUS_SYSTEM_BUS_ADDRESS", "invalid:address=localed-desktop-test", TRUE);

  g_test_init(&argc, &argv, NULL);
  g_test_add_func("/locale-client/observation-mode", test_observation_mode);

  return g_test_run();
}
