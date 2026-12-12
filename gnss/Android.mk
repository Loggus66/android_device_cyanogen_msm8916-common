LOCAL_PATH := $(call my-dir)
GNSS_IDO_PATH := $(LOCAL_PATH)
GNSS_IDO_CFLAGS := \
    -fno-short-enums \
    -D_ANDROID_ \
    -Wno-error

include $(CLEAR_VARS)
LOCAL_MODULE := libgnss_ido_vendor_headers
LOCAL_EXPORT_C_INCLUDE_DIRS := \
    $(GNSS_IDO_PATH)/vendor/include \
    $(GNSS_IDO_PATH)/../qmi_framework/include
include $(BUILD_HEADER_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libgps.utils_headers
LOCAL_EXPORT_C_INCLUDE_DIRS := $(GNSS_IDO_PATH)/hal/utils
include $(BUILD_HEADER_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libloc_pla_headers
LOCAL_EXPORT_C_INCLUDE_DIRS := $(GNSS_IDO_PATH)/hal/utils/platform_lib_abstractions/loc_pla/include
include $(BUILD_HEADER_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libloc_stub_headers
LOCAL_EXPORT_C_INCLUDE_DIRS := $(GNSS_IDO_PATH)/hal/utils/platform_lib_abstractions/loc_stub/include
include $(BUILD_HEADER_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := liblocation_api_headers
LOCAL_EXPORT_C_INCLUDE_DIRS := $(GNSS_IDO_PATH)/hal/location
include $(BUILD_HEADER_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libloc_core_headers
LOCAL_EXPORT_C_INCLUDE_DIRS := \
    $(GNSS_IDO_PATH)/hal/core \
    $(GNSS_IDO_PATH)/hal/core/data-items \
    $(GNSS_IDO_PATH)/hal/core/data-items/common \
    $(GNSS_IDO_PATH)/hal/core/observer
include $(BUILD_HEADER_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libloc_ds_api_headers
LOCAL_EXPORT_C_INCLUDE_DIRS := $(GNSS_IDO_PATH)/loc_api/ds_api
include $(BUILD_HEADER_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libloc_api_v02_headers
LOCAL_EXPORT_C_INCLUDE_DIRS := $(GNSS_IDO_PATH)/loc_api/loc_api_v02
include $(BUILD_HEADER_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libloc_stub
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_SHARED_LIBRARIES := libutils libcutils liblog
LOCAL_SRC_FILES := \
    hal/utils/platform_lib_abstractions/loc_stub/src/loc_stub_android_runtime.cpp \
    hal/utils/platform_lib_abstractions/loc_stub/src/loc_stub_gettid.cpp \
    hal/utils/platform_lib_abstractions/loc_stub/src/loc_stub_property_service.cpp \
    hal/utils/platform_lib_abstractions/loc_stub/src/loc_stub_sched_policy.cpp \
    hal/utils/platform_lib_abstractions/loc_stub/src/loc_stub_time.cpp
LOCAL_C_INCLUDES := $(GNSS_IDO_PATH)/hal/utils/platform_lib_abstractions/loc_stub/include
LOCAL_CFLAGS := $(GNSS_IDO_CFLAGS)
LOCAL_LDFLAGS := -Wl,--export-dynamic
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libloc_pla
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_SHARED_LIBRARIES := libutils libcutils liblog libloc_stub
LOCAL_SRC_FILES := \
    hal/utils/platform_lib_abstractions/loc_pla/src/platform_lib_gettid.cpp \
    hal/utils/platform_lib_abstractions/loc_pla/src/platform_lib_log_util.cpp \
    hal/utils/platform_lib_abstractions/loc_pla/src/platform_lib_property_service.cpp \
    hal/utils/platform_lib_abstractions/loc_pla/src/platform_lib_sched_policy.cpp \
    hal/utils/platform_lib_abstractions/loc_pla/src/platform_lib_time.cpp
LOCAL_HEADER_LIBRARIES := libgps.utils_headers libloc_pla_headers libloc_stub_headers
LOCAL_CFLAGS := $(GNSS_IDO_CFLAGS)
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libgps.utils
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_SHARED_LIBRARIES := libutils libcutils liblog libloc_pla
LOCAL_SRC_FILES := \
    hal/utils/loc_log.cpp \
    hal/utils/loc_cfg.cpp \
    hal/utils/msg_q.c \
    hal/utils/linked_list.c \
    hal/utils/loc_target.cpp \
    hal/utils/platform_lib_abstractions/elapsed_millis_since_boot.cpp \
    hal/utils/LocHeap.cpp \
    hal/utils/LocTimer.cpp \
    hal/utils/LocThread.cpp \
    hal/utils/MsgTask.cpp \
    hal/utils/loc_misc_utils.cpp \
    hal/utils/loc_nmea.cpp
LOCAL_HEADER_LIBRARIES := libgps.utils_headers libloc_pla_headers liblocation_api_headers
LOCAL_CFLAGS := $(GNSS_IDO_CFLAGS)
LOCAL_LDFLAGS := -Wl,--export-dynamic
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := liblocation_api
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := 64
LOCAL_SHARED_LIBRARIES := libutils libcutils libgps.utils libdl liblog
LOCAL_SRC_FILES := \
    hal/location/LocationAPI.cpp \
    hal/location/LocationAPIClientBase.cpp
LOCAL_HEADER_LIBRARIES := libloc_pla_headers libgps.utils_headers liblocation_api_headers
LOCAL_CFLAGS := $(GNSS_IDO_CFLAGS)
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libloc_core
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_SHARED_LIBRARIES := liblog libutils libcutils libgps.utils libdl libloc_pla
LOCAL_SRC_FILES := \
    hal/core/LocApiBase.cpp \
    hal/core/LocAdapterBase.cpp \
    hal/core/ContextBase.cpp \
    hal/core/LocDualContext.cpp \
    hal/core/loc_core_log.cpp \
    hal/core/data-items/DataItemsFactoryProxy.cpp \
    hal/core/data-items/common/ClientIndex.cpp \
    hal/core/data-items/common/DataItemIndex.cpp \
    hal/core/data-items/common/IndexFactory.cpp \
    hal/core/SystemStatusOsObserver.cpp \
    hal/core/SystemStatus.cpp
LOCAL_C_INCLUDES := \
    $(GNSS_IDO_PATH)/hal/core/data-items \
    $(GNSS_IDO_PATH)/hal/core/data-items/common \
    $(GNSS_IDO_PATH)/hal/core/observer
LOCAL_HEADER_LIBRARIES := libgps.utils_headers libloc_core_headers libloc_pla_headers liblocation_api_headers
LOCAL_CFLAGS := $(GNSS_IDO_CFLAGS)
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libgnss
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := 64
LOCAL_SHARED_LIBRARIES := libutils libcutils libdl liblog libloc_core libgps.utils
LOCAL_SRC_FILES := \
    hal/gnss/location_gnss.cpp \
    hal/gnss/GnssAdapter.cpp \
    hal/gnss/Agps.cpp \
    hal/gnss/XtraSystemStatusObserver.cpp
LOCAL_C_INCLUDES := $(GNSS_IDO_PATH)/hal/gnss
LOCAL_HEADER_LIBRARIES := libgps.utils_headers libloc_core_headers libloc_pla_headers liblocation_api_headers
LOCAL_CFLAGS := $(GNSS_IDO_CFLAGS)
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libloc_ds_api
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_SHARED_LIBRARIES := \
    libutils \
    libcutils \
    liblog \
    libqmi_cci \
    libqmi_common_so \
    libdsi_netctrl \
    libgps.utils \
    libdl \
    libloc_pla
LOCAL_SRC_FILES := \
    loc_api/ds_api/ds_client.c \
    loc_api/ds_api/data_common_v01.c \
    loc_api/ds_api/wireless_data_service_v01.c
LOCAL_HEADER_LIBRARIES := libgnss_ido_vendor_headers libgps.utils_headers libloc_ds_api_headers libloc_pla_headers
LOCAL_CFLAGS := $(GNSS_IDO_CFLAGS)
LOCAL_LDFLAGS := -Wl,--export-dynamic
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libloc_api_v02
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := both
LOCAL_SHARED_LIBRARIES := \
    libutils \
    libcutils \
    libqmi_cci \
    libqmi_common_so \
    libloc_core \
    libgps.utils \
    libdl \
    liblog \
    libloc_pla
LOCAL_SRC_FILES := \
    loc_api/loc_api_v02/LocApiV02.cpp \
    loc_api/loc_api_v02/loc_api_v02_log.c \
    loc_api/loc_api_v02/loc_api_v02_client.c \
    loc_api/loc_api_v02/loc_api_sync_req.c \
    loc_api/loc_api_v02/location_service_v02.c
LOCAL_HEADER_LIBRARIES := \
    libgnss_ido_vendor_headers \
    libloc_core_headers \
    libgps.utils_headers \
    libloc_api_v02_headers \
    libloc_ds_api_headers \
    libloc_pla_headers \
    liblocation_api_headers
LOCAL_CFLAGS := $(GNSS_IDO_CFLAGS)
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := loc_launcher
LOCAL_VENDOR_MODULE := true
LOCAL_MULTILIB := 64
LOCAL_SHARED_LIBRARIES := libutils libcutils liblog libgps.utils libloc_pla
LOCAL_SRC_FILES := \
    launcher/process_launcher.c \
    launcher/message_queue_server.cpp \
    launcher/qc_loc_fw/base_util/memorystream.cpp \
    launcher/qc_loc_fw/base_util/postcard.cpp
LOCAL_C_INCLUDES := $(GNSS_IDO_PATH)/launcher/qc_loc_fw
LOCAL_HEADER_LIBRARIES := libgps.utils_headers libloc_pla_headers
LOCAL_CFLAGS := $(GNSS_IDO_CFLAGS)
include $(BUILD_EXECUTABLE)
