WEBRA2_HOSTDIR:=$(shell dirname $(word $(words $(MAKEFILE_LIST)), $(MAKEFILE_LIST)))

WEBRA_API:=$(WEBRA2_HOSTDIR)/../api-webra
WEBRA_HOST:=$(WEBRA2_HOSTDIR)

-include make.env
NFDVR?=$(TARGET_ROOT)/NFDVR
WEBRA=$(NFDVR)/webra

###############################
# do not define feature here! #
# use webra_feature.h file.   #
###############################

INCDIR += -I$(WEBRA_API)/include \
          -I$(WEBRA_HOST)/include \
          -I$(NFDVR)/src/extension \
          -I$(WEBRA)/nginx/include

LIBDIR += -L$(WEBRA)/nginx/lib

LIBS += -ljansson #-lzlog

MACRO += -DWEBRA1_FOR_WEBRA2

ifeq ($(JANSSON_WRAP),1)
CFLAGS += -D__JANSSON_WRAP__ \
				 -Wl,-wrap,json_loads \
				 -Wl,-wrap,json_delete \
				 -Wl,-wrap,json_real \
				 -Wl,-wrap,json_true \
				 -Wl,-wrap,json_false \
				 -Wl,-wrap,json_null \
				 -Wl,-wrap,json_object \
				 -Wl,-wrap,json_array \
				 -Wl,-wrap,json_string \
				 -Wl,-wrap,json_string_nocheck \
				 -Wl,-wrap,json_integer

LDFLAGS += -D__JANSSON_WRAP__ \
				 -Wl,-wrap,json_loads \
				 -Wl,-wrap,json_delete \
				 -Wl,-wrap,json_real \
				 -Wl,-wrap,json_true \
				 -Wl,-wrap,json_false \
				 -Wl,-wrap,json_null \
				 -Wl,-wrap,json_object \
				 -Wl,-wrap,json_array \
				 -Wl,-wrap,json_string \
				 -Wl,-wrap,json_string_nocheck \
				 -Wl,-wrap,json_integer
endif

# Webra core
OBJS_WEBRA += \
  $(WEBRA_HOST)/src/webra_host.o \
  $(WEBRA_HOST)/src/webra_health_check.o \
  $(WEBRA_HOST)/src/webra_host_log.o \
  $(WEBRA_HOST)/src/webra_host_socket.o \
  $(WEBRA_HOST)/src/webra_host_server.o \
  $(WEBRA_HOST)/src/webra_host_env.o \
  $(WEBRA_HOST)/src/webra_host_json.o \
  $(WEBRA_HOST)/src/webra_host_json_wrap.o \
  $(WEBRA_HOST)/src/webra_host_db.o \
  $(WEBRA_HOST)/src/webra_host_query.o \
  $(WEBRA_HOST)/src/webra_host_return.o \
  $(WEBRA_HOST)/src/webra_host_scm.o \
  $(WEBRA_HOST)/src/webra_host_api.o \
  $(WEBRA_HOST)/src/webra_host_api_auth.o \
  $(WEBRA_HOST)/src/webra_host_api_param.o \
  $(WEBRA_HOST)/src/webra_host_api_valid.o \
  $(WEBRA_HOST)/src/webra_host_api_test.o \
  $(WEBRA_HOST)/src/webra_host_value.o \
  $(WEBRA_HOST)/src/webra_host_string.o

# WebRA api

OBJS_WEBRA_API += \
  $(WEBRA_API)/src/notify/webra_api_notify.o \
  \
  $(WEBRA_API)/src/network/webra_api_network_ddns_status.o \
  $(WEBRA_API)/src/network/webra_api_network_external_ip.o \
  $(WEBRA_API)/src/network/webra_api_network_email.o \
  $(WEBRA_API)/src/network/webra_api_network_ipsetup.o \
  $(WEBRA_API)/src/network/webra_api_network_ddns.o \
  $(WEBRA_API)/src/network/webra_api_network_ftp.o \
  $(WEBRA_API)/src/network/webra_api_network_security.o \
  $(WEBRA_API)/src/network/webra_api_network_connection_status_info.o \
  \
  $(WEBRA_API)/src/record/webra_api_record_panic.o \
  $(WEBRA_API)/src/record/webra_api_record_timeline.o \
  $(WEBRA_API)/src/record/webra_api_record_thumbnail.o \
  $(WEBRA_API)/src/record/webra_api_record_archive.o \
  $(WEBRA_API)/src/record/webra_api_record_continuous.o \
  $(WEBRA_API)/src/record/webra_api_record_motion.o \
  $(WEBRA_API)/src/record/webra_api_record_alarm.o \
  \
  $(WEBRA_API)/src/time/webra_api_time.o \
  $(WEBRA_API)/src/time/webra_api_time_timezone.o \
  \
  $(WEBRA_API)/src/storage/webra_api_storage_disk_count.o \
  $(WEBRA_API)/src/storage/webra_api_storage_disk_capacity.o \
  $(WEBRA_API)/src/storage/webra_api_storage_disk_usage.o \
  $(WEBRA_API)/src/storage/webra_api_storage_disk_smart.o \
  $(WEBRA_API)/src/storage/webra_api_storage_disk_oper.o \
  $(WEBRA_API)/src/storage/webra_api_storage_media_list.o \
  \
  $(WEBRA_API)/src/user/webra_api_user.o \
  \
  $(WEBRA_API)/src/event/webra_api_event.o \
  \
  $(WEBRA_API)/src/camera/webra_api_camera_compatibility.o\
  $(WEBRA_API)/src/camera/webra_api_camera_camprofile.o\
  $(WEBRA_API)/src/camera/webra_api_camera_motion_profile.o\
  $(WEBRA_API)/src/camera/webra_api_camera_privacy_profile.o\
  $(WEBRA_API)/src/camera/webra_api_camera_ai_detection.o\
  $(WEBRA_API)/src/camera/webra_api_camera_switch_ai_detection.o\
  $(WEBRA_API)/src/camera/webra_api_camera_dmva.o\
  $(WEBRA_API)/src/camera/webra_api_camera_analysis.o\
  $(WEBRA_API)/src/camera/webra_api_camera_analysis_ai_config.o\
  \
  $(WEBRA_API)/src/camera/webra_api_camera_ptz_protocol.o\
  \
  $(WEBRA_API)/src/device/webra_api_device_channel.o \
  $(WEBRA_API)/src/device/webra_api_device_sig_type.o \
  $(WEBRA_API)/src/device/webra_api_device_sensor.o \
  $(WEBRA_API)/src/device/webra_api_device_model.o \
  $(WEBRA_API)/src/device/webra_api_device_status.o \
  $(WEBRA_API)/src/device/webra_api_device_covert.o \
  $(WEBRA_API)/src/device/webra_api_device_vloss_notify.o \
  $(WEBRA_API)/src/device/webra_api_device_alarm_notify.o \
  $(WEBRA_API)/src/device/webra_api_device_sensor_notify.o \
  $(WEBRA_API)/src/device/webra_api_device_motion_notify.o \
  $(WEBRA_API)/src/device/webra_api_device_ai_detection_counter_notify.o \
  $(WEBRA_API)/src/device/webra_api_device_capability.o \
  $(WEBRA_API)/src/device/webra_api_device_activated_license.o \
  $(WEBRA_API)/src/device/webra_api_device_supported_va.o \
  $(WEBRA_API)/src/device/webra_api_device_aibox_trouble.o \
  \
  $(WEBRA_API)/src/openmode/webra_api_openmode.o \
  \
  $(WEBRA_API)/src/language/webra_api_language_list.o \
  \
  $(WEBRA_API)/src/jpeg/webra_api_jpeg_get_path.o \
  $(WEBRA_API)/src/jpeg/webra_api_jpeg_get_raw.o \
  $(WEBRA_API)/src/jpeg/webra_api_jpeg_get_motion_jpeg.o \
  \
  $(WEBRA_API)/src/stream/webra_api_stream_session_list.o \
  $(WEBRA_API)/src/stream/webra_api_stream_session_disconnect.o \
  \
  $(WEBRA_API)/src/session/webra_api_session.o \
  \
  $(WEBRA_API)/src/ptz/webra_api_ptz_controller.o \
  $(WEBRA_API)/src/ptz/webra_api_ptz_status.o \
  \
  $(WEBRA_API)/src/system/webra_api_system_sysdb.o \
  $(WEBRA_API)/src/system/webra_api_system_firmware.o \
  $(WEBRA_API)/src/system/webra_api_system_control_dev.o \
  $(WEBRA_API)/src/system/webra_api_system_information.o \
  $(WEBRA_API)/src/system/webra_api_system_security.o \
  $(WEBRA_API)/src/system/webra_api_system_syslog.o \
  $(WEBRA_API)/src/system/webra_api_system_reboot.o \
  $(WEBRA_API)/src/system/webra_api_system_license.o \
  \
  $(WEBRA_API)/src/log/webra_api_log_live.o \
  $(WEBRA_API)/src/log/webra_api_event_log_search.o \
  $(WEBRA_API)/src/log/webra_api_pos_search.o \
  $(WEBRA_API)/src/log/webra_api_dva_search.o
