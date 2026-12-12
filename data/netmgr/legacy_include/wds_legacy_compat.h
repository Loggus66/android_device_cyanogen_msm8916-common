#ifndef IDO_WDS_LEGACY_COMPAT_H_
#define IDO_WDS_LEGACY_COMPAT_H_

#include <sys/socket.h>
#define sockaddr_storage __kernel_sockaddr_storage
#include "wireless_data_service_v01.h"

typedef struct {
  uint8_t tranx_id_valid;
  int16_t tranx_id;
} wds_embms_svc_interest_ind_msg_v01;

#endif
