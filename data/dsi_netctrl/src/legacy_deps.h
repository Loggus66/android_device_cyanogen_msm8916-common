#ifndef IDO_DSI_LEGACY_DEPS_H_
#define IDO_DSI_LEGACY_DEPS_H_

#include "comdef.h"
#include "diag_lsm.h"
#include "msg.h"
#include "configdb.h"
#include "ds_cmdq.h"
#include "ds_util.h"
#include "qdi.h"
#include "qmi.h"
#include "qmi_nas_srvc.h"
#include "qmi_qos_srvc.h"
#include "qmi_platform.h"
#include "qmi_util.h"
#include "qmi_client.h"
#include "qmi_client_helper.h"
#include "qmi_qos_srvc_i.h"
#include "legacy_qos.h"
#include "quality_of_service_v01.h"
#include "wireless_data_service_v01.h"
#include "data_filter_service_v01.h"
#include "data_port_mapper_v01.h"
#include "data_system_determination_v01.h"
#include "device_management_service_v01.h"
#include "wireless_data_administrative_service_v01.h"

#define IDO_LEGACY_EXTERN extern

extern __attribute__((visibility("hidden"))) int *ido_legacy_ds_log_mask;

#define IDO_LEGACY_POINTER(name) \
  IDO_LEGACY_EXTERN __attribute__((visibility("hidden"))) __typeof__(name) *ido_legacy_##name

IDO_LEGACY_POINTER(Diag_LSM_DeInit);
IDO_LEGACY_POINTER(Diag_LSM_Init);
IDO_LEGACY_POINTER(msg_sprintf);
IDO_LEGACY_POINTER(configdb_get_parameter);
IDO_LEGACY_POINTER(configdb_init);
IDO_LEGACY_POINTER(ds_cmdq_deinit);
IDO_LEGACY_POINTER(ds_cmdq_enq);
IDO_LEGACY_POINTER(ds_cmdq_flush);
IDO_LEGACY_POINTER(ds_cmdq_init);
IDO_LEGACY_POINTER(ds_free);
IDO_LEGACY_POINTER(ds_get_epid);
IDO_LEGACY_POINTER(ds_get_proc_name);
IDO_LEGACY_POINTER(ds_get_target);
IDO_LEGACY_POINTER(ds_get_target_str);
IDO_LEGACY_POINTER(ds_log_multicast_init);
IDO_LEGACY_POINTER(qdi_alloc_call_handle);
IDO_LEGACY_POINTER(qdi_flush_cmdq);
IDO_LEGACY_POINTER(qdi_get_addr_info);
IDO_LEGACY_POINTER(qdi_get_qmi_wds_handle);
IDO_LEGACY_POINTER(qdi_get_qmi_wds_handle_for_ip);
IDO_LEGACY_POINTER(qdi_init);
IDO_LEGACY_POINTER(qdi_release);
IDO_LEGACY_POINTER(qdi_release_call_handle);
IDO_LEGACY_POINTER(qdi_wds_abort);
IDO_LEGACY_POINTER(qdi_wds_srvc_init_client);
IDO_LEGACY_POINTER(qdi_wds_srvc_release_client);
IDO_LEGACY_POINTER(qdi_wds_start_nw_if);
IDO_LEGACY_POINTER(qdi_wds_stop_nw_if);
IDO_LEGACY_POINTER(qmi_client_qos_init_instance);
IDO_LEGACY_POINTER(qmi_client_wds_init_instance);
IDO_LEGACY_POINTER(qmi_linux_get_conn_id_by_name_ex);
IDO_LEGACY_POINTER(qmi_util_read_std_tlv);
IDO_LEGACY_POINTER(qmi_util_write_std_tlv);
IDO_LEGACY_POINTER(qmi_init);
IDO_LEGACY_POINTER(qmi_release);
IDO_LEGACY_POINTER(qmi_set_port_data_format);
IDO_LEGACY_POINTER(qmi_nas_get_serving_system);
#ifndef IDO_NETMGR_DAEMON
IDO_LEGACY_POINTER(qmi_qos_process_get_filter_params_req);
IDO_LEGACY_POINTER(qmi_qos_process_get_filter_params_resp);
IDO_LEGACY_POINTER(qmi_qos_process_get_granted_qos_resp);
IDO_LEGACY_POINTER(qmi_qos_process_get_primary_granted_qos_req);
IDO_LEGACY_POINTER(qmi_qos_process_get_secondary_granted_qos_req);
#endif
IDO_LEGACY_POINTER(qmi_qos_process_get_status_req);
IDO_LEGACY_POINTER(qmi_qos_process_get_status_resp);
IDO_LEGACY_POINTER(qmi_qos_process_modify_primary_qos_req);
IDO_LEGACY_POINTER(qmi_qos_process_modify_secondary_qos_req);
IDO_LEGACY_POINTER(qmi_qos_process_qos_req_failure_rsp);
IDO_LEGACY_POINTER(qmi_qos_process_qos_req_success_rsp);
IDO_LEGACY_POINTER(qmi_qos_process_release_qos_req);
IDO_LEGACY_POINTER(qmi_qos_process_request_qos_req);
IDO_LEGACY_POINTER(qmi_qos_process_resume_qos_req);
IDO_LEGACY_POINTER(qmi_qos_process_suspend_qos_req);
#ifndef IDO_NETMGR_DAEMON
IDO_LEGACY_POINTER(qmi_qos_srvc_extract_return_code);
IDO_LEGACY_POINTER(qmi_qos_srvc_process_event_report_ind);
IDO_LEGACY_POINTER(qmi_qos_srvc_process_nested_event_report_ind);
#endif
IDO_LEGACY_POINTER(qos_get_service_object_internal_v01);
IDO_LEGACY_POINTER(wds_get_service_object_internal_v01);
IDO_LEGACY_POINTER(dfs_get_service_object_internal_v01);
IDO_LEGACY_POINTER(dms_get_service_object_internal_v01);
IDO_LEGACY_POINTER(dpm_get_service_object_internal_v01);
IDO_LEGACY_POINTER(dsd_get_service_object_internal_v01);
IDO_LEGACY_POINTER(wda_get_service_object_internal_v01);


__attribute__((visibility("hidden"))) int ido_legacy_deps_init(void);

#endif
