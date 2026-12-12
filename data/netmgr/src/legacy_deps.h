#ifndef IDO_NETMGR_LEGACY_DEPS_H_
#define IDO_NETMGR_LEGACY_DEPS_H_

#include "comdef.h"
#include "msg.h"
#include "ds_util.h"

extern __attribute__((visibility("hidden"))) int *ido_legacy_ds_log_mask;
extern __attribute__((visibility("hidden"))) __typeof__(ds_format_log_msg) *ido_legacy_ds_format_log_msg;
extern __attribute__((visibility("hidden"))) __typeof__(ds_free) *ido_legacy_ds_free;
extern __attribute__((visibility("hidden"))) __typeof__(msg_sprintf) *ido_legacy_msg_sprintf;


#endif
