#include "legacy_deps.h"

#include <dlfcn.h>
#include <pthread.h>

#include <log/log.h>

__attribute__((visibility("hidden"))) int *ido_legacy_ds_log_mask;
__attribute__((visibility("hidden"))) __typeof__(Diag_LSM_DeInit) *ido_legacy_Diag_LSM_DeInit;
__attribute__((visibility("hidden"))) __typeof__(Diag_LSM_Init) *ido_legacy_Diag_LSM_Init;
__attribute__((visibility("hidden"))) __typeof__(msg_sprintf) *ido_legacy_msg_sprintf;
__attribute__((visibility("hidden"))) __typeof__(configdb_get_parameter) *ido_legacy_configdb_get_parameter;
__attribute__((visibility("hidden"))) __typeof__(configdb_init) *ido_legacy_configdb_init;
__attribute__((visibility("hidden"))) __typeof__(ds_cmdq_deinit) *ido_legacy_ds_cmdq_deinit;
__attribute__((visibility("hidden"))) __typeof__(ds_cmdq_enq) *ido_legacy_ds_cmdq_enq;
__attribute__((visibility("hidden"))) __typeof__(ds_cmdq_flush) *ido_legacy_ds_cmdq_flush;
__attribute__((visibility("hidden"))) __typeof__(ds_cmdq_init) *ido_legacy_ds_cmdq_init;
__attribute__((visibility("hidden"))) __typeof__(ds_free) *ido_legacy_ds_free;
__attribute__((visibility("hidden"))) __typeof__(ds_get_epid) *ido_legacy_ds_get_epid;
__attribute__((visibility("hidden"))) __typeof__(ds_get_proc_name) *ido_legacy_ds_get_proc_name;
__attribute__((visibility("hidden"))) __typeof__(ds_get_target) *ido_legacy_ds_get_target;
__attribute__((visibility("hidden"))) __typeof__(ds_get_target_str) *ido_legacy_ds_get_target_str;
__attribute__((visibility("hidden"))) __typeof__(ds_log_multicast_init) *ido_legacy_ds_log_multicast_init;
__attribute__((visibility("hidden"))) __typeof__(qdi_alloc_call_handle) *ido_legacy_qdi_alloc_call_handle;
__attribute__((visibility("hidden"))) __typeof__(qdi_flush_cmdq) *ido_legacy_qdi_flush_cmdq;
__attribute__((visibility("hidden"))) __typeof__(qdi_get_addr_info) *ido_legacy_qdi_get_addr_info;
__attribute__((visibility("hidden"))) __typeof__(qdi_get_qmi_wds_handle) *ido_legacy_qdi_get_qmi_wds_handle;
__attribute__((visibility("hidden"))) __typeof__(qdi_get_qmi_wds_handle_for_ip) *ido_legacy_qdi_get_qmi_wds_handle_for_ip;
__attribute__((visibility("hidden"))) __typeof__(qdi_init) *ido_legacy_qdi_init;
__attribute__((visibility("hidden"))) __typeof__(qdi_release) *ido_legacy_qdi_release;
__attribute__((visibility("hidden"))) __typeof__(qdi_release_call_handle) *ido_legacy_qdi_release_call_handle;
__attribute__((visibility("hidden"))) __typeof__(qdi_wds_abort) *ido_legacy_qdi_wds_abort;
__attribute__((visibility("hidden"))) __typeof__(qdi_wds_srvc_init_client) *ido_legacy_qdi_wds_srvc_init_client;
__attribute__((visibility("hidden"))) __typeof__(qdi_wds_srvc_release_client) *ido_legacy_qdi_wds_srvc_release_client;
__attribute__((visibility("hidden"))) __typeof__(qdi_wds_start_nw_if) *ido_legacy_qdi_wds_start_nw_if;
__attribute__((visibility("hidden"))) __typeof__(qdi_wds_stop_nw_if) *ido_legacy_qdi_wds_stop_nw_if;
__attribute__((visibility("hidden"))) __typeof__(qmi_client_qos_init_instance) *ido_legacy_qmi_client_qos_init_instance;
__attribute__((visibility("hidden"))) __typeof__(qmi_client_wds_init_instance) *ido_legacy_qmi_client_wds_init_instance;
__attribute__((visibility("hidden"))) __typeof__(qmi_linux_get_conn_id_by_name_ex) *ido_legacy_qmi_linux_get_conn_id_by_name_ex;
__attribute__((visibility("hidden"))) __typeof__(qmi_util_read_std_tlv) *ido_legacy_qmi_util_read_std_tlv;
__attribute__((visibility("hidden"))) __typeof__(qmi_util_write_std_tlv) *ido_legacy_qmi_util_write_std_tlv;
__attribute__((visibility("hidden"))) __typeof__(qmi_init) *ido_legacy_qmi_init;
__attribute__((visibility("hidden"))) __typeof__(qmi_release) *ido_legacy_qmi_release;
__attribute__((visibility("hidden"))) __typeof__(qmi_set_port_data_format) *ido_legacy_qmi_set_port_data_format;
__attribute__((visibility("hidden"))) __typeof__(qmi_nas_get_serving_system) *ido_legacy_qmi_nas_get_serving_system;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_get_filter_params_req) *ido_legacy_qmi_qos_process_get_filter_params_req;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_get_filter_params_resp) *ido_legacy_qmi_qos_process_get_filter_params_resp;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_get_granted_qos_resp) *ido_legacy_qmi_qos_process_get_granted_qos_resp;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_get_primary_granted_qos_req) *ido_legacy_qmi_qos_process_get_primary_granted_qos_req;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_get_secondary_granted_qos_req) *ido_legacy_qmi_qos_process_get_secondary_granted_qos_req;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_get_status_req) *ido_legacy_qmi_qos_process_get_status_req;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_get_status_resp) *ido_legacy_qmi_qos_process_get_status_resp;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_modify_primary_qos_req) *ido_legacy_qmi_qos_process_modify_primary_qos_req;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_modify_secondary_qos_req) *ido_legacy_qmi_qos_process_modify_secondary_qos_req;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_qos_req_failure_rsp) *ido_legacy_qmi_qos_process_qos_req_failure_rsp;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_qos_req_success_rsp) *ido_legacy_qmi_qos_process_qos_req_success_rsp;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_release_qos_req) *ido_legacy_qmi_qos_process_release_qos_req;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_request_qos_req) *ido_legacy_qmi_qos_process_request_qos_req;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_resume_qos_req) *ido_legacy_qmi_qos_process_resume_qos_req;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_process_suspend_qos_req) *ido_legacy_qmi_qos_process_suspend_qos_req;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_srvc_extract_return_code) *ido_legacy_qmi_qos_srvc_extract_return_code;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_srvc_process_event_report_ind) *ido_legacy_qmi_qos_srvc_process_event_report_ind;
__attribute__((visibility("hidden"))) __typeof__(qmi_qos_srvc_process_nested_event_report_ind) *ido_legacy_qmi_qos_srvc_process_nested_event_report_ind;
__attribute__((visibility("hidden"))) __typeof__(qos_get_service_object_internal_v01) *ido_legacy_qos_get_service_object_internal_v01;
__attribute__((visibility("hidden"))) __typeof__(wds_get_service_object_internal_v01) *ido_legacy_wds_get_service_object_internal_v01;
__attribute__((visibility("hidden"))) __typeof__(dfs_get_service_object_internal_v01) *ido_legacy_dfs_get_service_object_internal_v01;
__attribute__((visibility("hidden"))) __typeof__(dms_get_service_object_internal_v01) *ido_legacy_dms_get_service_object_internal_v01;
__attribute__((visibility("hidden"))) __typeof__(dpm_get_service_object_internal_v01) *ido_legacy_dpm_get_service_object_internal_v01;
__attribute__((visibility("hidden"))) __typeof__(dsd_get_service_object_internal_v01) *ido_legacy_dsd_get_service_object_internal_v01;
__attribute__((visibility("hidden"))) __typeof__(wda_get_service_object_internal_v01) *ido_legacy_wda_get_service_object_internal_v01;

static pthread_once_t ido_legacy_once = PTHREAD_ONCE_INIT;
static int ido_legacy_status = -1;

static void ido_legacy_open(void)
{
  static void *diag;
  diag = dlopen("libdiag.so", RTLD_NOW | RTLD_LOCAL);
  if (!diag) {
    ALOGE("Unable to load libdiag.so: %s", dlerror());
    return;
  }
  ido_legacy_Diag_LSM_DeInit = (__typeof__(ido_legacy_Diag_LSM_DeInit))dlsym(diag, "Diag_LSM_DeInit");
  if (!ido_legacy_Diag_LSM_DeInit) {
    ALOGE("Unable to resolve Diag_LSM_DeInit");
    return;
  }
  ido_legacy_Diag_LSM_Init = (__typeof__(ido_legacy_Diag_LSM_Init))dlsym(diag, "Diag_LSM_Init");
  if (!ido_legacy_Diag_LSM_Init) {
    ALOGE("Unable to resolve Diag_LSM_Init");
    return;
  }
  ido_legacy_msg_sprintf = (__typeof__(ido_legacy_msg_sprintf))dlsym(diag, "msg_sprintf");
  if (!ido_legacy_msg_sprintf) {
    ALOGE("Unable to resolve msg_sprintf");
    return;
  }
  static void *configdb;
  configdb = dlopen("libconfigdb.so", RTLD_NOW | RTLD_LOCAL);
  if (!configdb) {
    ALOGE("Unable to load libconfigdb.so: %s", dlerror());
    return;
  }
  ido_legacy_configdb_get_parameter = (__typeof__(ido_legacy_configdb_get_parameter))dlsym(configdb, "configdb_get_parameter");
  if (!ido_legacy_configdb_get_parameter) {
    ALOGE("Unable to resolve configdb_get_parameter");
    return;
  }
  ido_legacy_configdb_init = (__typeof__(ido_legacy_configdb_init))dlsym(configdb, "configdb_init");
  if (!ido_legacy_configdb_init) {
    ALOGE("Unable to resolve configdb_init");
    return;
  }
  static void *dsutils;
  dsutils = dlopen("libdsutils.so", RTLD_NOW | RTLD_LOCAL);
  if (!dsutils) {
    ALOGE("Unable to load libdsutils.so: %s", dlerror());
    return;
  }
  ido_legacy_ds_log_mask = (int *)dlsym(dsutils, "ds_log_mask");
  if (!ido_legacy_ds_log_mask) {
    ALOGE("Unable to resolve ds_log_mask");
    return;
  }
  ido_legacy_ds_cmdq_deinit = (__typeof__(ido_legacy_ds_cmdq_deinit))dlsym(dsutils, "ds_cmdq_deinit");
  if (!ido_legacy_ds_cmdq_deinit) {
    ALOGE("Unable to resolve ds_cmdq_deinit");
    return;
  }
  ido_legacy_ds_cmdq_enq = (__typeof__(ido_legacy_ds_cmdq_enq))dlsym(dsutils, "ds_cmdq_enq");
  if (!ido_legacy_ds_cmdq_enq) {
    ALOGE("Unable to resolve ds_cmdq_enq");
    return;
  }
  ido_legacy_ds_cmdq_flush = (__typeof__(ido_legacy_ds_cmdq_flush))dlsym(dsutils, "ds_cmdq_flush");
  if (!ido_legacy_ds_cmdq_flush) {
    ALOGE("Unable to resolve ds_cmdq_flush");
    return;
  }
  ido_legacy_ds_cmdq_init = (__typeof__(ido_legacy_ds_cmdq_init))dlsym(dsutils, "ds_cmdq_init");
  if (!ido_legacy_ds_cmdq_init) {
    ALOGE("Unable to resolve ds_cmdq_init");
    return;
  }
  ido_legacy_ds_free = (__typeof__(ido_legacy_ds_free))dlsym(dsutils, "ds_free");
  if (!ido_legacy_ds_free) {
    ALOGE("Unable to resolve ds_free");
    return;
  }
  ido_legacy_ds_get_epid = (__typeof__(ido_legacy_ds_get_epid))dlsym(dsutils, "ds_get_epid");
  if (!ido_legacy_ds_get_epid) {
    ALOGE("Unable to resolve ds_get_epid");
    return;
  }
  ido_legacy_ds_get_proc_name = (__typeof__(ido_legacy_ds_get_proc_name))dlsym(dsutils, "ds_get_proc_name");
  if (!ido_legacy_ds_get_proc_name) {
    ALOGE("Unable to resolve ds_get_proc_name");
    return;
  }
  ido_legacy_ds_get_target = (__typeof__(ido_legacy_ds_get_target))dlsym(dsutils, "ds_get_target");
  if (!ido_legacy_ds_get_target) {
    ALOGE("Unable to resolve ds_get_target");
    return;
  }
  ido_legacy_ds_get_target_str = (__typeof__(ido_legacy_ds_get_target_str))dlsym(dsutils, "ds_get_target_str");
  if (!ido_legacy_ds_get_target_str) {
    ALOGE("Unable to resolve ds_get_target_str");
    return;
  }
  ido_legacy_ds_log_multicast_init = (__typeof__(ido_legacy_ds_log_multicast_init))dlsym(dsutils, "ds_log_multicast_init");
  if (!ido_legacy_ds_log_multicast_init) {
    ALOGE("Unable to resolve ds_log_multicast_init");
    return;
  }
  static void *qdi;
  qdi = dlopen("libqdi.so", RTLD_NOW | RTLD_LOCAL);
  if (!qdi) {
    ALOGE("Unable to load libqdi.so: %s", dlerror());
    return;
  }
  ido_legacy_qdi_alloc_call_handle = (__typeof__(ido_legacy_qdi_alloc_call_handle))dlsym(qdi, "qdi_alloc_call_handle");
  if (!ido_legacy_qdi_alloc_call_handle) {
    ALOGE("Unable to resolve qdi_alloc_call_handle");
    return;
  }
  ido_legacy_qdi_flush_cmdq = (__typeof__(ido_legacy_qdi_flush_cmdq))dlsym(qdi, "qdi_flush_cmdq");
  if (!ido_legacy_qdi_flush_cmdq) {
    ALOGE("Unable to resolve qdi_flush_cmdq");
    return;
  }
  ido_legacy_qdi_get_addr_info = (__typeof__(ido_legacy_qdi_get_addr_info))dlsym(qdi, "qdi_get_addr_info");
  if (!ido_legacy_qdi_get_addr_info) {
    ALOGE("Unable to resolve qdi_get_addr_info");
    return;
  }
  ido_legacy_qdi_get_qmi_wds_handle = (__typeof__(ido_legacy_qdi_get_qmi_wds_handle))dlsym(qdi, "qdi_get_qmi_wds_handle");
  if (!ido_legacy_qdi_get_qmi_wds_handle) {
    ALOGE("Unable to resolve qdi_get_qmi_wds_handle");
    return;
  }
  ido_legacy_qdi_get_qmi_wds_handle_for_ip = (__typeof__(ido_legacy_qdi_get_qmi_wds_handle_for_ip))dlsym(qdi, "qdi_get_qmi_wds_handle_for_ip");
  if (!ido_legacy_qdi_get_qmi_wds_handle_for_ip) {
    ALOGE("Unable to resolve qdi_get_qmi_wds_handle_for_ip");
    return;
  }
  ido_legacy_qdi_init = (__typeof__(ido_legacy_qdi_init))dlsym(qdi, "qdi_init");
  if (!ido_legacy_qdi_init) {
    ALOGE("Unable to resolve qdi_init");
    return;
  }
  ido_legacy_qdi_release = (__typeof__(ido_legacy_qdi_release))dlsym(qdi, "qdi_release");
  if (!ido_legacy_qdi_release) {
    ALOGE("Unable to resolve qdi_release");
    return;
  }
  ido_legacy_qdi_release_call_handle = (__typeof__(ido_legacy_qdi_release_call_handle))dlsym(qdi, "qdi_release_call_handle");
  if (!ido_legacy_qdi_release_call_handle) {
    ALOGE("Unable to resolve qdi_release_call_handle");
    return;
  }
  ido_legacy_qdi_wds_abort = (__typeof__(ido_legacy_qdi_wds_abort))dlsym(qdi, "qdi_wds_abort");
  if (!ido_legacy_qdi_wds_abort) {
    ALOGE("Unable to resolve qdi_wds_abort");
    return;
  }
  ido_legacy_qdi_wds_srvc_init_client = (__typeof__(ido_legacy_qdi_wds_srvc_init_client))dlsym(qdi, "qdi_wds_srvc_init_client");
  if (!ido_legacy_qdi_wds_srvc_init_client) {
    ALOGE("Unable to resolve qdi_wds_srvc_init_client");
    return;
  }
  ido_legacy_qdi_wds_srvc_release_client = (__typeof__(ido_legacy_qdi_wds_srvc_release_client))dlsym(qdi, "qdi_wds_srvc_release_client");
  if (!ido_legacy_qdi_wds_srvc_release_client) {
    ALOGE("Unable to resolve qdi_wds_srvc_release_client");
    return;
  }
  ido_legacy_qdi_wds_start_nw_if = (__typeof__(ido_legacy_qdi_wds_start_nw_if))dlsym(qdi, "qdi_wds_start_nw_if");
  if (!ido_legacy_qdi_wds_start_nw_if) {
    ALOGE("Unable to resolve qdi_wds_start_nw_if");
    return;
  }
  ido_legacy_qdi_wds_stop_nw_if = (__typeof__(ido_legacy_qdi_wds_stop_nw_if))dlsym(qdi, "qdi_wds_stop_nw_if");
  if (!ido_legacy_qdi_wds_stop_nw_if) {
    ALOGE("Unable to resolve qdi_wds_stop_nw_if");
    return;
  }
  static void *helper;
  helper = dlopen("libqmi_client_helper.so", RTLD_NOW | RTLD_LOCAL);
  if (!helper) {
    ALOGE("Unable to load libqmi_client_helper.so: %s", dlerror());
    return;
  }
  ido_legacy_qmi_client_qos_init_instance = (__typeof__(ido_legacy_qmi_client_qos_init_instance))dlsym(helper, "qmi_client_qos_init_instance");
  if (!ido_legacy_qmi_client_qos_init_instance) {
    ALOGE("Unable to resolve qmi_client_qos_init_instance");
    return;
  }
  ido_legacy_qmi_client_wds_init_instance = (__typeof__(ido_legacy_qmi_client_wds_init_instance))dlsym(helper, "qmi_client_wds_init_instance");
  if (!ido_legacy_qmi_client_wds_init_instance) {
    ALOGE("Unable to resolve qmi_client_wds_init_instance");
    return;
  }
  static void *qmux;
  qmux = dlopen("libqmi_client_qmux.so", RTLD_NOW | RTLD_LOCAL);
  if (!qmux) {
    ALOGE("Unable to load libqmi_client_qmux.so: %s", dlerror());
    return;
  }
  ido_legacy_qmi_linux_get_conn_id_by_name_ex = (__typeof__(ido_legacy_qmi_linux_get_conn_id_by_name_ex))dlsym(qmux, "qmi_linux_get_conn_id_by_name_ex");
  if (!ido_legacy_qmi_linux_get_conn_id_by_name_ex) {
    ALOGE("Unable to resolve qmi_linux_get_conn_id_by_name_ex");
    return;
  }
  ido_legacy_qmi_util_read_std_tlv = (__typeof__(ido_legacy_qmi_util_read_std_tlv))dlsym(qmux, "qmi_util_read_std_tlv");
  if (!ido_legacy_qmi_util_read_std_tlv) {
    ALOGE("Unable to resolve qmi_util_read_std_tlv");
    return;
  }
  ido_legacy_qmi_util_write_std_tlv = (__typeof__(ido_legacy_qmi_util_write_std_tlv))dlsym(qmux, "qmi_util_write_std_tlv");
  if (!ido_legacy_qmi_util_write_std_tlv) {
    ALOGE("Unable to resolve qmi_util_write_std_tlv");
    return;
  }
  static void *qmi;
  qmi = dlopen("libqmi.so", RTLD_NOW | RTLD_LOCAL);
  if (!qmi) {
    ALOGE("Unable to load libqmi.so: %s", dlerror());
    return;
  }
  ido_legacy_qmi_init = (__typeof__(ido_legacy_qmi_init))dlsym(qmi, "qmi_init");
  if (!ido_legacy_qmi_init) {
    ALOGE("Unable to resolve qmi_init");
    return;
  }
  ido_legacy_qmi_release = (__typeof__(ido_legacy_qmi_release))dlsym(qmi, "qmi_release");
  if (!ido_legacy_qmi_release) {
    ALOGE("Unable to resolve qmi_release");
    return;
  }
  ido_legacy_qmi_set_port_data_format = (__typeof__(ido_legacy_qmi_set_port_data_format))dlsym(qmi, "qmi_set_port_data_format");
  if (!ido_legacy_qmi_set_port_data_format) {
    ALOGE("Unable to resolve qmi_set_port_data_format");
    return;
  }
  ido_legacy_qmi_nas_get_serving_system = (__typeof__(ido_legacy_qmi_nas_get_serving_system))dlsym(qmi, "qmi_nas_get_serving_system");
  if (!ido_legacy_qmi_nas_get_serving_system) {
    ALOGE("Unable to resolve qmi_nas_get_serving_system");
    return;
  }
  ido_legacy_qmi_qos_process_get_filter_params_req = (__typeof__(ido_legacy_qmi_qos_process_get_filter_params_req))dlsym(qmi, "qmi_qos_process_get_filter_params_req");
  if (!ido_legacy_qmi_qos_process_get_filter_params_req) {
    ALOGE("Unable to resolve qmi_qos_process_get_filter_params_req");
    return;
  }
  ido_legacy_qmi_qos_process_get_filter_params_resp = (__typeof__(ido_legacy_qmi_qos_process_get_filter_params_resp))dlsym(qmi, "qmi_qos_process_get_filter_params_resp");
  if (!ido_legacy_qmi_qos_process_get_filter_params_resp) {
    ALOGE("Unable to resolve qmi_qos_process_get_filter_params_resp");
    return;
  }
  ido_legacy_qmi_qos_process_get_granted_qos_resp = (__typeof__(ido_legacy_qmi_qos_process_get_granted_qos_resp))dlsym(qmi, "qmi_qos_process_get_granted_qos_resp");
  if (!ido_legacy_qmi_qos_process_get_granted_qos_resp) {
    ALOGE("Unable to resolve qmi_qos_process_get_granted_qos_resp");
    return;
  }
  ido_legacy_qmi_qos_process_get_primary_granted_qos_req = (__typeof__(ido_legacy_qmi_qos_process_get_primary_granted_qos_req))dlsym(qmi, "qmi_qos_process_get_primary_granted_qos_req");
  if (!ido_legacy_qmi_qos_process_get_primary_granted_qos_req) {
    ALOGE("Unable to resolve qmi_qos_process_get_primary_granted_qos_req");
    return;
  }
  ido_legacy_qmi_qos_process_get_secondary_granted_qos_req = (__typeof__(ido_legacy_qmi_qos_process_get_secondary_granted_qos_req))dlsym(qmi, "qmi_qos_process_get_secondary_granted_qos_req");
  if (!ido_legacy_qmi_qos_process_get_secondary_granted_qos_req) {
    ALOGE("Unable to resolve qmi_qos_process_get_secondary_granted_qos_req");
    return;
  }
  ido_legacy_qmi_qos_process_get_status_req = (__typeof__(ido_legacy_qmi_qos_process_get_status_req))dlsym(qmi, "qmi_qos_process_get_status_req");
  if (!ido_legacy_qmi_qos_process_get_status_req) {
    ALOGE("Unable to resolve qmi_qos_process_get_status_req");
    return;
  }
  ido_legacy_qmi_qos_process_get_status_resp = (__typeof__(ido_legacy_qmi_qos_process_get_status_resp))dlsym(qmi, "qmi_qos_process_get_status_resp");
  if (!ido_legacy_qmi_qos_process_get_status_resp) {
    ALOGE("Unable to resolve qmi_qos_process_get_status_resp");
    return;
  }
  ido_legacy_qmi_qos_process_modify_primary_qos_req = (__typeof__(ido_legacy_qmi_qos_process_modify_primary_qos_req))dlsym(qmi, "qmi_qos_process_modify_primary_qos_req");
  if (!ido_legacy_qmi_qos_process_modify_primary_qos_req) {
    ALOGE("Unable to resolve qmi_qos_process_modify_primary_qos_req");
    return;
  }
  ido_legacy_qmi_qos_process_modify_secondary_qos_req = (__typeof__(ido_legacy_qmi_qos_process_modify_secondary_qos_req))dlsym(qmi, "qmi_qos_process_modify_secondary_qos_req");
  if (!ido_legacy_qmi_qos_process_modify_secondary_qos_req) {
    ALOGE("Unable to resolve qmi_qos_process_modify_secondary_qos_req");
    return;
  }
  ido_legacy_qmi_qos_process_qos_req_failure_rsp = (__typeof__(ido_legacy_qmi_qos_process_qos_req_failure_rsp))dlsym(qmi, "qmi_qos_process_qos_req_failure_rsp");
  if (!ido_legacy_qmi_qos_process_qos_req_failure_rsp) {
    ALOGE("Unable to resolve qmi_qos_process_qos_req_failure_rsp");
    return;
  }
  ido_legacy_qmi_qos_process_qos_req_success_rsp = (__typeof__(ido_legacy_qmi_qos_process_qos_req_success_rsp))dlsym(qmi, "qmi_qos_process_qos_req_success_rsp");
  if (!ido_legacy_qmi_qos_process_qos_req_success_rsp) {
    ALOGE("Unable to resolve qmi_qos_process_qos_req_success_rsp");
    return;
  }
  ido_legacy_qmi_qos_process_release_qos_req = (__typeof__(ido_legacy_qmi_qos_process_release_qos_req))dlsym(qmi, "qmi_qos_process_release_qos_req");
  if (!ido_legacy_qmi_qos_process_release_qos_req) {
    ALOGE("Unable to resolve qmi_qos_process_release_qos_req");
    return;
  }
  ido_legacy_qmi_qos_process_request_qos_req = (__typeof__(ido_legacy_qmi_qos_process_request_qos_req))dlsym(qmi, "qmi_qos_process_request_qos_req");
  if (!ido_legacy_qmi_qos_process_request_qos_req) {
    ALOGE("Unable to resolve qmi_qos_process_request_qos_req");
    return;
  }
  ido_legacy_qmi_qos_process_resume_qos_req = (__typeof__(ido_legacy_qmi_qos_process_resume_qos_req))dlsym(qmi, "qmi_qos_process_resume_qos_req");
  if (!ido_legacy_qmi_qos_process_resume_qos_req) {
    ALOGE("Unable to resolve qmi_qos_process_resume_qos_req");
    return;
  }
  ido_legacy_qmi_qos_process_suspend_qos_req = (__typeof__(ido_legacy_qmi_qos_process_suspend_qos_req))dlsym(qmi, "qmi_qos_process_suspend_qos_req");
  if (!ido_legacy_qmi_qos_process_suspend_qos_req) {
    ALOGE("Unable to resolve qmi_qos_process_suspend_qos_req");
    return;
  }
  ido_legacy_qmi_qos_srvc_extract_return_code = (__typeof__(ido_legacy_qmi_qos_srvc_extract_return_code))dlsym(qmi, "qmi_qos_srvc_extract_return_code");
  if (!ido_legacy_qmi_qos_srvc_extract_return_code) {
    ALOGE("Unable to resolve qmi_qos_srvc_extract_return_code");
    return;
  }
  ido_legacy_qmi_qos_srvc_process_event_report_ind = (__typeof__(ido_legacy_qmi_qos_srvc_process_event_report_ind))dlsym(qmi, "qmi_qos_srvc_process_event_report_ind");
  if (!ido_legacy_qmi_qos_srvc_process_event_report_ind) {
    ALOGE("Unable to resolve qmi_qos_srvc_process_event_report_ind");
    return;
  }
  ido_legacy_qmi_qos_srvc_process_nested_event_report_ind = (__typeof__(ido_legacy_qmi_qos_srvc_process_nested_event_report_ind))dlsym(qmi, "qmi_qos_srvc_process_nested_event_report_ind");
  if (!ido_legacy_qmi_qos_srvc_process_nested_event_report_ind) {
    ALOGE("Unable to resolve qmi_qos_srvc_process_nested_event_report_ind");
    return;
  }
  static void *services;
  services = dlopen("libqmiservices.so", RTLD_NOW | RTLD_LOCAL);
  if (!services) {
    ALOGE("Unable to load libqmiservices.so: %s", dlerror());
    return;
  }
  ido_legacy_qos_get_service_object_internal_v01 = (__typeof__(ido_legacy_qos_get_service_object_internal_v01))dlsym(services, "qos_get_service_object_internal_v01");
  if (!ido_legacy_qos_get_service_object_internal_v01) {
    ALOGE("Unable to resolve qos_get_service_object_internal_v01");
    return;
  }
  ido_legacy_wds_get_service_object_internal_v01 = (__typeof__(ido_legacy_wds_get_service_object_internal_v01))dlsym(services, "wds_get_service_object_internal_v01");
  if (!ido_legacy_wds_get_service_object_internal_v01) {
    ALOGE("Unable to resolve wds_get_service_object_internal_v01");
    return;
  }
  ido_legacy_dfs_get_service_object_internal_v01 = (__typeof__(ido_legacy_dfs_get_service_object_internal_v01))dlsym(services, "dfs_get_service_object_internal_v01");
  if (!ido_legacy_dfs_get_service_object_internal_v01) {
    ALOGE("Unable to resolve dfs_get_service_object_internal_v01");
    return;
  }
  ido_legacy_dms_get_service_object_internal_v01 = (__typeof__(ido_legacy_dms_get_service_object_internal_v01))dlsym(services, "dms_get_service_object_internal_v01");
  if (!ido_legacy_dms_get_service_object_internal_v01) {
    ALOGE("Unable to resolve dms_get_service_object_internal_v01");
    return;
  }
  ido_legacy_dpm_get_service_object_internal_v01 = (__typeof__(ido_legacy_dpm_get_service_object_internal_v01))dlsym(services, "dpm_get_service_object_internal_v01");
  if (!ido_legacy_dpm_get_service_object_internal_v01) {
    ALOGE("Unable to resolve dpm_get_service_object_internal_v01");
    return;
  }
  ido_legacy_dsd_get_service_object_internal_v01 = (__typeof__(ido_legacy_dsd_get_service_object_internal_v01))dlsym(services, "dsd_get_service_object_internal_v01");
  if (!ido_legacy_dsd_get_service_object_internal_v01) {
    ALOGE("Unable to resolve dsd_get_service_object_internal_v01");
    return;
  }
  ido_legacy_wda_get_service_object_internal_v01 = (__typeof__(ido_legacy_wda_get_service_object_internal_v01))dlsym(services, "wda_get_service_object_internal_v01");
  if (!ido_legacy_wda_get_service_object_internal_v01) {
    ALOGE("Unable to resolve wda_get_service_object_internal_v01");
    return;
  }
  ido_legacy_status = 0;
}

__attribute__((visibility("hidden"))) int ido_legacy_deps_init(void)
{
  pthread_once(&ido_legacy_once, ido_legacy_open);
  return ido_legacy_status;
}

__attribute__((constructor)) static void ido_legacy_construct(void)
{
  ido_legacy_deps_init();
}
