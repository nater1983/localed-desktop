/* SPDX-License-Identifier: GPL-2.0-or-later */
#pragma once

#include "config.h"
#include <gmodule.h>
#include "backend-interface.h"

G_BEGIN_DECLS

/* Internal, native ABI for trusted desktop modules shipped with localed.
 * Bump the ABI version for incompatible descriptor or host API changes.
 * Modules using static GTypes must remain resident once their factory
 * has been called, even if the factory fails or the instance is stopped.
 */
/* Reject modules built for a different host feature set. */
#if HAVE_SYSTEM_SYNC
#define RCL_BACKEND_MODULE_ABI_VERSION 9u
#else
#define RCL_BACKEND_MODULE_ABI_VERSION 8u
#endif
#define RCL_BACKEND_MODULE_QUERY_SYMBOL "rcl_backend_module_query"

typedef struct {
  guint32 abi_version;
  guint32 struct_size;
  const gchar *id;
  RclBackend *(*create)(void);
  int (*run_worker)(void);
} RclBackendModuleDescriptor;

typedef const RclBackendModuleDescriptor *(*RclBackendModuleQuery)(void);

/* Each module exports this single query entry point. Its descriptor is
 * immutable and valid for the lifetime of the module. Querying must not
 * register GTypes or perform other persistent initialization.
 * The factory returns a full reference. All lifecycle calls run on the
 * companion main context. The worker entry point runs only as a session user.
 * Unbound discovery instances emit sessions-changed with a complete
 * a(usob) snapshot (UID, session ID, object path, active), or NULL on
 * failure. Discovery instances emit sessions-invalidated before a pending
 * rescan. The refresh interface operation synchronously reports discovery
 * or bound instance readiness via active-session-changed.
 */
G_MODULE_EXPORT const RclBackendModuleDescriptor *
rcl_backend_module_query(void);

gboolean rcl_backend_module_validate(
    const RclBackendModuleDescriptor *descriptor,
    const gchar *expected_id, GError **error);

/* Open a trusted module and retain its immutable factory descriptor.
 * The descriptor remains valid for the process lifetime. */
const RclBackendModuleDescriptor *rcl_backend_module_open(
    const gchar *path, const gchar *expected_id, GError **error);

/* Create a fresh instance from a previously validated resident descriptor. */
RclBackend *rcl_backend_module_create(
    const RclBackendModuleDescriptor *descriptor,
    GError **error);

/* Load only from an absolute, trusted installation path. The returned
 * backend owns a full reference; the module remains resident.
 * The caller must stop and unref the backend before companion shutdown. */
RclBackend *rcl_backend_module_load(const gchar *path,
                                    const gchar *expected_id,
                                    GError **error);

G_END_DECLS
