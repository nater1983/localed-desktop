/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "backends/backend-module.h"
#include <glib/gstdio.h>

static int module_argc;
static char **module_argv;

static void
test_modules(void)
{
  g_autoptr(GPtrArray) instances = g_ptr_array_new_with_free_func(g_object_unref);
  g_autoptr(GError) error = NULL;

  for (int i = 1; i < module_argc; i += 2)
  {
    const gchar *id = module_argv[i];
    const gchar *path = module_argv[i + 1];
    const RclBackendModuleDescriptor *descriptor;
    RclBackendModuleDescriptor invalid;
    RclBackend *first, *second;

    descriptor = rcl_backend_module_open(path, id, &error);
    g_assert_no_error(error);
    g_assert_nonnull(descriptor);
    g_assert_nonnull(descriptor->run_worker);

    invalid = *descriptor;
    invalid.abi_version++;
    g_assert_false(rcl_backend_module_validate(&invalid, id, &error));
    g_assert_error(error, G_IO_ERROR, G_IO_ERROR_NOT_SUPPORTED);
    g_clear_error(&error);

    invalid = *descriptor;
    invalid.run_worker = NULL;
    g_assert_false(rcl_backend_module_validate(&invalid, id, &error));
    g_assert_error(error, G_IO_ERROR, G_IO_ERROR_INVALID_DATA);
    g_clear_error(&error);

    g_assert_false(rcl_backend_module_validate(descriptor, "wrong-id", &error));
    g_assert_error(error, G_IO_ERROR, G_IO_ERROR_INVALID_DATA);
    g_clear_error(&error);

    first = rcl_backend_module_create(descriptor, &error);
    g_assert_no_error(error);
    g_assert_nonnull(first);
    second = rcl_backend_module_create(descriptor, &error);
    g_assert_no_error(error);
    g_assert_nonnull(second);
    g_assert_true(first != second);
    g_assert_true(G_OBJECT_TYPE(first) == G_OBJECT_TYPE(second));
    g_ptr_array_add(instances, first);
    g_ptr_array_add(instances, second);
  }

  /* Keep both module types resident and instances alive simultaneously. */
  for (guint i = 0; i < instances->len; i++)
    rcl_backend_stop(g_ptr_array_index(instances, i));
}

static void
test_missing(void)
{
  g_autoptr(GError) error = NULL;
  g_autofree gchar *dir = g_dir_make_tmp("localed-module-XXXXXX", &error);
  g_autofree gchar *path = NULL;

  g_assert_no_error(error);
  g_assert_nonnull(dir);
  path = g_build_filename(dir, "missing.so", NULL);
  g_assert_null(rcl_backend_module_open(path, "gnome", &error));
  g_assert_nonnull(error);
  g_assert_cmpint(g_rmdir(dir), ==, 0);
}

int
main(int argc, char **argv)
{
  g_test_init(&argc, &argv, NULL);
  g_assert_cmpint(argc % 2, ==, 1);
  module_argc = argc;
  module_argv = argv;

  g_test_add_func("/modules/load-and-create", test_modules);
  g_test_add_func("/modules/missing", test_missing);
  return g_test_run();
}
