#include "legacy_deps.h"

#include <dlfcn.h>

#include <log/log.h>

int *ido_legacy_ds_log_mask;
__typeof__(ds_format_log_msg) *ido_legacy_ds_format_log_msg;
__typeof__(ds_free) *ido_legacy_ds_free;
__typeof__(msg_sprintf) *ido_legacy_msg_sprintf;

__attribute__((constructor)) static void ido_netmgr_legacy_open(void)
{
  void *dsutils = dlopen("libdsutils.so", RTLD_NOW | RTLD_LOCAL);
  void *diag = dlopen("libdiag.so", RTLD_NOW | RTLD_LOCAL);
  if (!dsutils || !diag) {
    ALOGE("Unable to load netmgr legacy dependencies: %s", dlerror());
    return;
  }
  ido_legacy_ds_log_mask = (int *)dlsym(dsutils, "ds_log_mask");
  if (!ido_legacy_ds_log_mask) {
    ALOGE("Unable to resolve ds_log_mask");
  }
  ido_legacy_ds_format_log_msg = (__typeof__(ido_legacy_ds_format_log_msg))dlsym(dsutils, "ds_format_log_msg");
  if (!ido_legacy_ds_format_log_msg) {
    ALOGE("Unable to resolve ds_format_log_msg");
  }
  ido_legacy_ds_free = (__typeof__(ido_legacy_ds_free))dlsym(dsutils, "ds_free");
  if (!ido_legacy_ds_free) {
    ALOGE("Unable to resolve ds_free");
  }
  ido_legacy_msg_sprintf = (__typeof__(ido_legacy_msg_sprintf))dlsym(diag, "msg_sprintf");
  if (!ido_legacy_msg_sprintf) {
    ALOGE("Unable to resolve msg_sprintf");
  }
}
