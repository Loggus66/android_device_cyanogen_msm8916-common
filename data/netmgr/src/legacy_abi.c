#include "netmgr_util.h"

void netmgr_util_acquire_wakelock(void)
{
  netmgr_util_wakelock_acquire();
}

void netmgr_util_release_wakelock(void)
{
  netmgr_util_wakelock_release();
}
