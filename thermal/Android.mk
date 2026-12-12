LOCAL_PATH := $(call my-dir)

thermal_common_cflags := \
	-DUSE_ANDROID_LOG \
	-Wall \
	-Wextra \
	-Wno-unused-parameter \
	-Wno-sign-conversion \
	-Wno-conversion

thermal_common_includes := \
	$(LOCAL_PATH) \
	$(LOCAL_PATH)/inc \
	$(LOCAL_PATH)/server \
	$(LOCAL_PATH)/sensors \
	$(LOCAL_PATH)/devices \
	$(LOCAL_PATH)/../qmi_framework/include

include $(CLEAR_VARS)
LOCAL_MODULE := thermal-engine
LOCAL_MODULE_TAGS := optional
LOCAL_PROPRIETARY_MODULE := true
LOCAL_MULTILIB := 64
LOCAL_C_INCLUDES := $(thermal_common_includes)
LOCAL_HEADER_LIBRARIES := liblog_headers libcutils_headers
LOCAL_SHARED_LIBRARIES := \
	libcutils \
	libdl \
	liblog \
	libqmi_cci \
	libqmi_common_so \
	libthermalioctl
LOCAL_SRC_FILES := \
	thermal.c \
	thermal_algorithm.c \
	thermal_config_v2.c \
	thermal_monitor.c \
	thermal_monitor-data-8916.c \
	thermal_util.c \
	pid-data.c \
	pid_algorithm.c \
	ss-data.c \
	ss_algorithm.c \
	target-8939-algo.c \
	server/thermal_lib_common.c \
	server/thermal_server.c \
	sensors/sensor-virtual-data.c \
	sensors/sensors-8916.c \
	sensors/sensors-adc.c \
	sensors/sensors-bcl.c \
	sensors/sensors-bcm.c \
	sensors/sensors-qmi.c \
	sensors/sensors-thermal.c \
	sensors/sensors-tsens.c \
	sensors/sensors-virtual.c \
	sensors/sensors_manager.c \
	sensors/thermal_sensor_service_v01.c \
	devices/devices.c \
	devices/devices-qmi.c \
	devices/devices_actions.c \
	devices/devices_manager.c \
	devices/thermal_mitigation_device_service_v01.c
LOCAL_CFLAGS := $(thermal_common_cflags) \
	-DCONFIG_FILE_DEFAULT='"/vendor/etc/thermal-engine.conf"' \
	-D_PLATFORM_BASE='"/devices/soc/"' \
	-DSENSORS_8916 \
	-DENABLE_MODEM_MITIGATION \
	-DENABLE_MODEM_TS \
	-DENABLE_PID \
	-DENABLE_SS \
	-DENABLE_TARGET_ALGO \
	-DENABLE_THERMAL_IOCTL \
	-DENABLE_THERMAL_SERVER \
	-DENABLE_TSENS_INTERRUPT \
	-DENABLE_VIRTUAL_SENSORS
include $(BUILD_EXECUTABLE)

include $(CLEAR_VARS)
LOCAL_MODULE := libthermalclient
LOCAL_MODULE_TAGS := optional
LOCAL_PROPRIETARY_MODULE := true
LOCAL_MULTILIB := both
LOCAL_C_INCLUDES := $(thermal_common_includes)
LOCAL_EXPORT_C_INCLUDE_DIRS := $(LOCAL_PATH)/inc
LOCAL_HEADER_LIBRARIES := liblog_headers libcutils_headers
LOCAL_SHARED_LIBRARIES := libcutils libdl liblog
LOCAL_SRC_FILES := \
	client/thermal_client.c \
	server/thermal_lib_common.c
LOCAL_CFLAGS := $(thermal_common_cflags)
include $(BUILD_SHARED_LIBRARY)

include $(CLEAR_VARS)
LOCAL_MODULE := libthermalioctl
LOCAL_MODULE_TAGS := optional
LOCAL_PROPRIETARY_MODULE := true
LOCAL_MULTILIB := 64
LOCAL_C_INCLUDES := $(thermal_common_includes)
LOCAL_HEADER_LIBRARIES := liblog_headers libcutils_headers
LOCAL_SHARED_LIBRARIES := libcutils liblog
LOCAL_SRC_FILES := ioctl/thermal_ioctl_interface.c
LOCAL_CFLAGS := $(thermal_common_cflags) -DENABLE_THERMAL_IOCTL
include $(BUILD_SHARED_LIBRARY)
