#include "netmgr_qmi_qos.h"

extern int (*ido_legacy_qmi_qos_process_get_granted_qos_resp)(unsigned char *, int, void *);
extern int (*ido_legacy_qmi_qos_process_get_filter_params_resp)(unsigned char *, int, void *);
extern int (*ido_legacy_qmi_qos_process_get_primary_granted_qos_req)(unsigned char **, int *, unsigned long);
extern int (*ido_legacy_qmi_qos_process_get_secondary_granted_qos_req)(unsigned char **, int *, unsigned long);
extern int (*ido_legacy_qmi_qos_process_get_filter_params_req)(unsigned char **, int *, unsigned long);
extern int (*ido_legacy_qmi_qos_srvc_process_event_report_ind)(unsigned char *, int, void *, short);
extern void (*ido_legacy_qmi_qos_srvc_process_nested_event_report_ind)(unsigned char *, int, void *);
extern int (*ido_legacy_qmi_qos_srvc_extract_return_code)(unsigned char *, int, qmi_response_type_v01 *);

int
qmi_qos_process_get_granted_qos_resp
(
  unsigned char                   *msg,
  int                             msg_size,
  netmgr_qos_granted_info_rsp_type *granted_info
)
{
  return ido_legacy_qmi_qos_process_get_granted_qos_resp(msg, msg_size, granted_info);
}

int
qmi_qos_process_get_filter_params_resp
(
  unsigned char                   *msg,
  int                             msg_size,
  netmgr_qos_granted_info_rsp_type *granted_info
)
{
  return ido_legacy_qmi_qos_process_get_filter_params_resp(msg, msg_size, granted_info);
}

int
qmi_qos_process_get_primary_granted_qos_req
(
  unsigned char **msg,
  int           *msg_size,
  unsigned long  qos_identifier
)
{
  return ido_legacy_qmi_qos_process_get_primary_granted_qos_req(msg, msg_size, qos_identifier);
}

int
qmi_qos_process_get_secondary_granted_qos_req
(
  unsigned char **msg,
  int           *msg_size,
  unsigned long  qos_identifier
)
{
  return ido_legacy_qmi_qos_process_get_secondary_granted_qos_req(msg, msg_size, qos_identifier);
}

int
qmi_qos_process_get_filter_params_req
(
  unsigned char **msg,
  int           *msg_size,
  unsigned long  qos_identifier
)
{
  return ido_legacy_qmi_qos_process_get_filter_params_req(msg, msg_size, qos_identifier);
}

int
qmi_qos_srvc_process_event_report_ind
(
  unsigned char              *rx_buf,
  int                        rx_buf_len,
  netmgr_qos_event_report_type *ind_data,
  short                      index
)
{
  return ido_legacy_qmi_qos_srvc_process_event_report_ind(rx_buf, rx_buf_len, ind_data, index);
}

void
qmi_qos_srvc_process_nested_event_report_ind
(
  unsigned char              *rx_msg_buf,
  int                        rx_msg_len,
  netmgr_qos_event_report_type *ind_data
)
{
  ido_legacy_qmi_qos_srvc_process_nested_event_report_ind(rx_msg_buf, rx_msg_len, ind_data);
}

int
qmi_qos_srvc_extract_return_code
(
  unsigned char          *msg,
  int                    msg_size,
  qmi_response_type_v01  *resp
)
{
  return ido_legacy_qmi_qos_srvc_extract_return_code(msg, msg_size, resp);
}
