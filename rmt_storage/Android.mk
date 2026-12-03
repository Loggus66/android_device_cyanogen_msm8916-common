BOARD_PLATFORM_LIST := msm8916

ifeq ($(call is-board-platform-in-list,$(BOARD_PLATFORM_LIST)),true)

LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_SRC_FILES := \
	remote_storage_v01.c \
	rmt_storage_svc.c

LOCAL_C_INCLUDES := $(LOCAL_PATH)/include

LOCAL_SHARED_LIBRARIES := \
	libqmi_csi \
	libqmi_common_so \
	libcutils \
	liblog

LOCAL_HEADER_LIBRARIES := \
	libcutils_headers \
	liblog_headers

LOCAL_MODULE := rmt_storage
LOCAL_MODULE_TAGS := optional
LOCAL_MODULE_OWNER := qti
LOCAL_VENDOR_MODULE := true

LOCAL_CFLAGS += \
	-D_FILE_OFFSET_BITS=64

include $(BUILD_EXECUTABLE)

endif
