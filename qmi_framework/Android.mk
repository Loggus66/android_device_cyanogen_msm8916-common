BOARD_PLATFORM_LIST := msm8916

ifeq ($(call is-board-platform-in-list,$(BOARD_PLATFORM_LIST)),true)

LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_SRC_FILES := common_v01.c
LOCAL_C_INCLUDES := $(LOCAL_PATH)/include
LOCAL_MODULE := libqmi_common_so
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_OWNER := qti
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_CFLAGS := \
	-fno-short-enums \
	-Wall \
	-Werror \
	-Wno-missing-field-initializers \
	-Wno-unused-parameter

include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)

LOCAL_SRC_FILES := \
	qmi_idl_accessor.c \
	qmi_idl_lib.c

LOCAL_C_INCLUDES := $(LOCAL_PATH)/include
LOCAL_MODULE := libqmi_encdec
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_OWNER := qti
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_CFLAGS := \
	-fno-short-enums \
	-Wall \
	-Werror \
	-Wno-unused-parameter

include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)

LOCAL_SRC_FILES := smem_log.c
LOCAL_C_INCLUDES := $(LOCAL_PATH)/include
LOCAL_MODULE := libsmemlog
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_OWNER := qti
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_CFLAGS := \
	-Wall \
	-Werror \
	-Wno-unused-parameter

include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)

LOCAL_SRC_FILES := \
	qmi_csi_common.c \
	qmi_csi_target.c \
	qmi_csi_xport_ipc_router.c

LOCAL_C_INCLUDES := $(LOCAL_PATH)/include
LOCAL_SHARED_LIBRARIES := \
	libqmi_encdec \
	libsmemlog \
	liblog

LOCAL_HEADER_LIBRARIES := liblog_headers
LOCAL_MODULE := libqmi_csi
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_OWNER := qti
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_CFLAGS := \
	-DQMI_FW_ADB_LOG \
	-DQMI_FW_ANDROID \
	-DQMI_CSI_ANDROID \
	-fno-short-enums \
	-Wall \
	-Werror \
	-Wno-unused-parameter

include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)

LOCAL_SRC_FILES := \
	qmi_cci_common.c \
	qmi_cci_target.c \
	qmi_cci_xport_ipc_router.c \
	qmi_cci_xport_qmuxd.c \
	qmi_cci_qmux_compat.c

LOCAL_C_INCLUDES := \
	$(LOCAL_PATH)/include \
	$(LOCAL_PATH)/include/linux
LOCAL_SHARED_LIBRARIES := \
	libcutils \
	libutils \
	libqmi_encdec \
	liblog \
	libsmemlog \
	libdl

LOCAL_HEADER_LIBRARIES := liblog_headers
LOCAL_MODULE := libqmi_cci
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_OWNER := qti
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_CFLAGS := \
	-DQMI_FW_ADB_LOG \
	-DQMI_FW_ANDROID \
	-DQCCI_OVER_QMUX \
	-DQMI_CCI_ANDROID \
	-DFEATURE_QMI_ANDROID \
	-fno-short-enums \
	-Wall \
	-Werror \
	-Wno-unused-parameter

include $(BUILD_SHARED_LIBRARY)

endif
