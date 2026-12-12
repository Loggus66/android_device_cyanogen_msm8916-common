#ifndef IDO_DSI_LEGACY_QOS_H_
#define IDO_DSI_LEGACY_QOS_H_

#include "qmi_qos_srvc.h"

extern int qmi_qos_process_resume_qos_req(unsigned char **msg, int *msg_size,
    int num_qos_ids, unsigned long *qos_id_array);
extern int qmi_qos_process_suspend_qos_req(unsigned char **msg, int *msg_size,
    int num_qos_ids, unsigned long *qos_id_array);
extern int qmi_qos_process_get_filter_params_req(unsigned char **msg,
    int *msg_size, unsigned long qos_identifier);
extern int qmi_qos_process_get_primary_granted_qos_req(unsigned char **msg,
    int *msg_size, unsigned long qos_identifier);
extern int qmi_qos_process_get_secondary_granted_qos_req(unsigned char **msg,
    int *msg_size, unsigned long qos_identifier);
extern int qmi_qos_process_get_status_req(unsigned char **msg, int *msg_size,
    unsigned long qos_identifier);
extern int qmi_qos_process_release_qos_req(unsigned char **msg, int *msg_size,
    int num_qos_ids, unsigned long *qos_id_array);
extern int qmi_qos_process_request_qos_req(unsigned char **msg, int *msg_size,
    int num_qos_specs, qmi_qos_spec_type *qos_spec_array,
    qmi_qos_req_opcode_type req_opcode_type, qmi_qos_err_rsp_type *qos_spec_errs);
extern int qmi_qos_process_modify_primary_qos_req(unsigned char **msg,
    int *msg_size, qmi_qos_spec_type *qos_spec,
    qmi_qos_err_rsp_type *qos_spec_err);
extern int qmi_qos_process_modify_secondary_qos_req(unsigned char **msg,
    int *msg_size, int num_qos_specs, qmi_qos_spec_type *qos_spec_array,
    qmi_qos_err_rsp_type *qos_spec_errs);
#ifndef IDO_NETMGR_DAEMON
extern int qmi_qos_process_get_filter_params_resp(unsigned char *msg,
    int msg_size, qmi_qos_granted_info_rsp_type *granted_info);
extern int qmi_qos_process_get_granted_qos_resp(unsigned char *msg,
    int msg_size, qmi_qos_granted_info_rsp_type *granted_info);
#endif
extern int qmi_qos_process_get_status_resp(unsigned char **msg, int *msg_size,
    qmi_qos_status_info *status_resp);
extern int qmi_qos_process_qos_req_failure_rsp(unsigned char *msg_buf,
    int msg_buf_size, qmi_qos_err_rsp_type *qos_spec_errs);
extern int qmi_qos_process_qos_req_success_rsp(unsigned char *msg_buf,
    int msg_buf_size, int num_qos_specs, unsigned long *qos_identifiers);
extern int qmi_qos_srvc_extract_return_code(unsigned char *msg, int msg_size,
    qmi_response_type_v01 *resp);
#ifndef IDO_NETMGR_DAEMON
extern int qmi_qos_srvc_process_event_report_ind(
    unsigned char *rx_msg_buf, int rx_msg_len,
    qmi_qos_event_report_type *ind_data, short index);
extern void qmi_qos_srvc_process_nested_event_report_ind(
    unsigned char *rx_msg_buf, int rx_msg_len, qmi_qos_event_report_type *ind_data);
#endif

#endif
