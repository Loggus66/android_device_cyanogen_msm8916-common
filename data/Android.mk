LOCAL_PATH := $(call my-dir)

DATA_IDO_INCLUDES := \
    $(LOCAL_PATH)/include \
    $(LOCAL_PATH)/netmgr/inc \
    $(LOCAL_PATH)/netmgr/src \
    $(LOCAL_PATH)/dsi_netctrl/inc \
    $(LOCAL_PATH)/dsi_netctrl/src \
    $(LOCAL_PATH)/../qmi_framework/include

DATA_IDO_CFLAGS := \
    -DFEATURE_DS_LINUX_ANDROID \
    -DFEATURE_DS_LINUX_NO_RPC \
    -DFEATURE_DATA_LOG_ADB \
    -DFEATURE_DATA_LOG_QXDM \
    -DFEATURE_QCRIL_USE_QDP \
    -DFEATURE_DSI_MULTIMODEM_ROUTELOOKUP \
    -DFEATURE_QMUXD_DEPRECATION \
    -DFEATURE_DATA_IWLAN \
    -DNETMGR_NL_ENABLED \
    -DNETMGR_QOS_ENABLED \
    -fno-short-enums \
    -Wno-error

include $(CLEAR_VARS)
LOCAL_MODULE := libnetmgr_legacy_deps
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_SRC_FILES := netmgr/src/legacy_deps.c
LOCAL_C_INCLUDES := $(DATA_IDO_INCLUDES)
LOCAL_CFLAGS := $(DATA_IDO_CFLAGS)
include $(BUILD_STATIC_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libnetmgr
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_SRC_FILES := \
    netmgr/src/netmgr_client.c \
    netmgr/src/netmgr_netlink.c \
    netmgr/src/netmgr_unix.c \
    netmgr/src/netmgr_util.c \
    netmgr/src/legacy_abi.c
LOCAL_C_INCLUDES := $(DATA_IDO_INCLUDES)
LOCAL_SHARED_LIBRARIES := libcutils liblog libhardware_legacy libdl
LOCAL_WHOLE_STATIC_LIBRARIES := libnetmgr_legacy_deps
LOCAL_CFLAGS := $(DATA_IDO_CFLAGS) -include $(LOCAL_PATH)/netmgr/src/legacy_calls.h
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libdsi_legacy_deps
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_SRC_FILES := dsi_netctrl/src/legacy_deps.c
LOCAL_C_INCLUDES := $(DATA_IDO_INCLUDES)
LOCAL_CFLAGS := $(DATA_IDO_CFLAGS)
include $(BUILD_STATIC_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libdsi_netctrl
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_SRC_FILES := \
    dsi_netctrl/src/dsi_netctrl.c \
    dsi_netctrl/src/dsi_netctrl_init.c \
    dsi_netctrl/src/dsi_netctrli.c \
    dsi_netctrl/src/dsi_netctrl_mni_cb.c \
    dsi_netctrl/src/dsi_netctrl_mni.c \
    dsi_netctrl/src/dsi_netctrl_multimodem.c \
    dsi_netctrl/src/dsi_netctrl_netmgr.c \
    dsi_netctrl/src/dsi_netctrl_platform.c \
    dsi_netctrl/src/dsi_netctrl_cb_thrd.c \
    dsi_netctrl/src/dsi_netctrl_qos.c \
    dsi_netctrl/src/dsi_netctrl_embms.c \
    dsi_netctrl/src/dsi_netctrl_qmi.c \
    dsi_netctrl/src/dsi_netctrl_qmi_wds.c \
    dsi_netctrl/src/dsi_netctrl_qmi_qos.c \
    dsi_netctrl/src/dsi_config.c \
    dsi_netctrl/src/legacy_abi.c
LOCAL_C_INCLUDES := $(DATA_IDO_INCLUDES)
LOCAL_SHARED_LIBRARIES := libnetmgr libcutils liblog libdl libqmi_cci libqmi_common_so
LOCAL_WHOLE_STATIC_LIBRARIES := libdsi_legacy_deps
LOCAL_CFLAGS := $(DATA_IDO_CFLAGS) -include $(LOCAL_PATH)/dsi_netctrl/src/legacy_calls.h
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := netmgrd
LOCAL_VENDOR_MODULE := true
LOCAL_SRC_FILES := \
    netmgr/src/netmgr.c \
    netmgr/src/netmgr_cb.c \
    netmgr/src/netmgr_cmdq.c \
    netmgr/src/netmgr_config.c \
    netmgr/src/netmgr_exec.c \
    netmgr/src/netmgr_kif.c \
    netmgr/src/netmgr_main.c \
    netmgr/src/netmgr_netd_client.cpp \
    netmgr/src/netmgr_platform.c \
    netmgr/src/netmgr_qmi.c \
    netmgr/src/netmgr_qmi_dfs.c \
    netmgr/src/netmgr_qmi_dms.c \
    netmgr/src/netmgr_qmi_dpm.c \
    netmgr/src/netmgr_qmi_dsd.c \
    netmgr/src/netmgr_legacy_qos.c \
    netmgr/src/netmgr_qmi_qos.c \
    netmgr/src/netmgr_qmi_wda.c \
    netmgr/src/netmgr_qmi_wds.c \
    netmgr/src/netmgr_recovery_util.c \
    netmgr/src/netmgr_rmnet.c \
    netmgr/src/netmgr_sm.c \
    netmgr/src/netmgr_sm_int.c \
    netmgr/src/netmgr_ssr.c \
    netmgr/src/netmgr_target.c \
    netmgr/src/netmgr_tc.c \
    netmgr/src/netmgr_tc_multiq.c \
    netmgr/src/netmgr_test.c \
    dsutils/src/ds_cmdq.c \
    dsutils/src/ds_list.c \
    dsutils/src/ds_sl_list.c \
    dsutils/src/ds_trace.c \
    dsutils/src/ds_util.c \
    dsutils/src/queue.c \
    dsutils/src/stm2.c \
    netmgr/src/plugins/link_local/nm_link_local_main.c \
    netmgr/src/plugins/link_local/nm_link_local_route_provider_factory.c \
    netmgr/src/plugins/link_local/nm_link_local_ndc_route_provider.c \
    netmgr/src/plugins/link_local/nm_link_local_hal_route_provider.c \
    netmgr/src/plugins/modem_proxy/nm_mdmprxy_iptables_helper.c \
    netmgr/src/plugins/modem_proxy/nm_mdmprxy_common.c \
    netmgr/src/plugins/modem_proxy/nm_mdmprxy_mark_provider_factory.c \
    netmgr/src/plugins/modem_proxy/nm_mdmprxy_legacy_mark_provider.c \
    netmgr/src/plugins/modem_proxy/nm_mdmprxy_socket_mark_provider.c \
    netmgr/src/plugins/modem_proxy/nm_mdmprxy_mark_provider_common.c \
    netmgr/src/plugins/modem_proxy/nm_mdmprxy_route_provider_factory.c \
    netmgr/src/plugins/modem_proxy/nm_mdmprxy_route_provider_common.c \
    netmgr/src/plugins/modem_proxy/nm_mdmprxy_ndc_route_provider.c \
    netmgr/src/plugins/modem_proxy/nm_mdmprxy_hal_route_provider.c \
    netmgr/src/plugins/modem_proxy/nm_mdmprxy_main.c
LOCAL_C_INCLUDES := \
    $(LOCAL_PATH)/netmgr/legacy_include \
    $(LOCAL_PATH)/dsutils/inc \
    $(DATA_IDO_INCLUDES) \
    $(LOCAL_PATH)/netmgr/src/plugins/inc \
    $(LOCAL_PATH)/netmgr/src/plugins/modem_proxy \
    vendor/qcom/opensource/dataservices/rmnetctl/inc \
    system/core/libnetutils/include \
    system/core/libnetutils/include/netutils \
    hardware/qcom-caf/common/fwk-detect
LOCAL_SHARED_LIBRARIES := \
    libnetmgr \
    libqmi_cci \
    libqmi_common_so \
    libnetutils \
    librmnetctl \
    libbinder \
    libutils \
    libhidlbase \
    libhidltransport \
    libandroid_net \
    android.system.net.netd@1.1 \
    libqti_vndfwk_detect \
    libcutils \
    liblog \
    libdl
LOCAL_WHOLE_STATIC_LIBRARIES := libdsi_legacy_deps
LOCAL_CFLAGS := $(filter-out -DFEATURE_DATA_IWLAN -DNETMGR_NL_ENABLED,$(DATA_IDO_CFLAGS)) -DNETMGR_USE_RMNET_DATA -DIDO_LEGACY_WDS_1_110 -DFEATURE_DATA_LINUX -DFEATURE_DS_UTILS_NON_EMULATOR -DFEATURE_Q_NO_SELF_QPTR -include $(LOCAL_PATH)/netmgr/legacy_include/wds_legacy_compat.h -include $(LOCAL_PATH)/netmgr/src/netmgr_legacy_calls.h
LOCAL_ADDITIONAL_DEPENDENCIES += $(TARGET_OUT_INTERMEDIATES)/KERNEL_OBJ/usr
LOCAL_C_INCLUDES += $(TARGET_OUT_INTERMEDIATES)/KERNEL_OBJ/usr/include
include $(BUILD_EXECUTABLE)
