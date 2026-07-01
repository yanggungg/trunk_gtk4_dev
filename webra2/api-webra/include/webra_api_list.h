#ifndef __WEBRA_API_LIST_H__
#define __WEBRA_API_LIST_H__

#include "webra_host_api.h"
#include "webra_host_api_test.h"

#include "list/webra_api_list_notify.h"
#include "list/webra_api_list_network.h"
#include "list/webra_api_list_record.h"
#include "list/webra_api_list_time.h"
#include "list/webra_api_list_storage.h"
#include "list/webra_api_list_device.h"
#include "list/webra_api_list_language.h"
#include "list/webra_api_list_jpeg.h"
#include "list/webra_api_list_stream_session.h"
#include "list/webra_api_list_ptz.h"
#include "list/webra_api_list_log.h"
#include "list/webra_api_list_session.h"
#include "list/webra_api_list_system.h"
#include "list/webra_api_list_user.h"
#include "list/webra_api_list_openmode.h"
#include "list/webra_api_list_camera.h"
#include "list/webra_api_list_event.h"

#define WEBRA_API_LIST_LENGTH sizeof(_webra_api_list)/sizeof(_webra_api_list[0])

////////////////////////////////////////////////////////////////////////////////

WEBRA_API_CMD _webra_api_list[] = {
  {"test_get",  &webra_api_test_get_proc},
  {"test_post", &webra_api_test_post_proc},
  {"test_session", &webra_api_test_session_proc},
  {"test_download", &webra_api_test_download_proc},

#if WEBRA_FEATURE_SCM == 1
  {"notify",    &webra_api_server_notify_proc},
  {"notify/system",          &webra_api_notify_system_proc},
#endif // WEBRA_FEATURE_SCM == 1

  // session
  {"login",          &webra_api_server_session_login_proc},
  {"logoff",         &webra_api_server_session_logoff_proc},
  {"session",        &webra_api_server_session_check_sessid_proc},
  {"check_session",  &webra_api_server_session_check_session_proc},
  {"get_pass",       &webra_api_server_session_get_password_proc},
  {"check_pass",       &webra_api_server_session_check_password_proc},
  {"get_auth_info",  &webra_api_server_session_get_user_auth_info_proc},
  {"check_pass_with_auth", &webra_api_server_session_check_user_password_with_auth_proc},
  // NETWORK

  {"network/ddns_status",           &webra_api_network_ddns_status_proc},
  {"network/unimo_checker_status",    &webra_api_network_unimo_checker_status_proc},
  {"network/external_ip",           &webra_api_network_external_ip_proc},
  {"network/email_test",            &webra_api_server_network_email_proc},
  {"network/auto_port_forward",     &webra_api_network_ipsetup_auto_port_proc},
  {"network/confirm_conflict",      &webra_api_network_ipsetup_confirm_conflict_proc},
  {"network/remove_port_forward",   &webra_api_network_ipsetup_remove_port_proc},
  {"network/check_port",            &webra_api_network_ipsetup_crash_port_check_proc},
  {"network/ipsetup/get",           &webra_api_server_network_get_ipsetup_proc},
  {"network/ipv6/set",              &webra_api_server_network_set_ipv6_proc},
  {"network/ipv4/set",              &webra_api_server_network_set_ipv4_proc},
  {"network/lan2/set",              &webra_api_server_network_set_lan2_proc},
  {"network/renew_ip",              &webra_api_network_ipsetup_renew_ip_proc},
  {"network/update_ip",             &webra_api_network_ipsetup_update_ip_proc},
  {"network/get_ddns_server",       &webra_api_network_ddns_get_server_proc},
  {"network/ddns_reg_test",         &webra_api_network_ddns_reg_test_proc},
  {"network/ddns_connection_test",  &webra_api_network_ddns_connection_test_proc},
  {"network/ddns_reg",              &webra_api_network_ddns_reg_proc},
  {"network/unimo_manual_reg",      &webra_api_network_unimo_manual_reg_proc},
  {"network/ftp_connection_test",   &webra_api_network_ftp_connection_test_proc},
  {"network/ipfilter",              &webra_api_network_security_ipfilter_proc},
  {"network/connection_status_info",              &webra_api_network_connection_status_info_proc},
  {"network/connection_status_info_refresh",              &webra_api_network_connection_status_info_refresh_proc},
  {"network/set_agr_policy",        &webra_api_network_set_agr_policy_proc},
  {"network/rtsp_over_ws/check",    &webra_api_network_rtsp_over_ws_check_and_reset_proc},
  {"network/certification/install", &webra_api_network_install_certification_proc},
  {"network/certification/delete",  &webra_api_network_delete_certification_proc},
  {"network/certification/get_info",&webra_api_network_get_certification_info_proc},
  {"network/certification/check_private_key_pass", &webra_api_network_check_private_key_pass_proc},
  {"network/certification/delete_key_file", &webra_api_network_delete_key_file_proc},
  {"network/nac/set",               &webra_api_network_set_nac_proc},
  {"network/nac/certification/cancel", &webra_api_network_cancel_nac_certification_proc},
  {"network/nac/certification/delete", &webra_api_network_delete_nac_certification_proc},
  {"network/nac/certification/get_list", &webra_api_network_get_nac_certification_list_proc},
  {"network/nac/certification/get_info", &webra_api_network_get_nac_certification_info_proc},

  // RECORD
  {"record/panic",                &webra_api_record_panic_proc},
  {"record/timeline",             &webra_api_record_timeline_proc},
  {"record/dateinfo",             &webra_api_record_dateinfo_proc},
  {"record/firstlastdate",        &webra_api_record_firstlastdate_proc},
  {"record/thumbnail",            &webra_api_record_thumbnail_proc},
  {"record/query_start",          &webra_api_record_query_start_proc},
  {"record/query_end",            &webra_api_record_query_end_proc},
  {"record/burning_start",        &webra_api_record_burning_start_proc},
  {"record/burning_cancel",       &webra_api_record_burning_cancel_proc},
  {"record/burning_end",          &webra_api_record_burning_end_proc},
  {"record/reserve_data",         &webra_api_record_reserve_data_proc},
  {"record/avi_info",             &webra_api_record_get_reserved_avi_info_proc},
  {"record/snapshot_info",        &webra_api_record_get_reserved_snap_info_proc},
  {"record/preserve_info",        &webra_api_record_get_reserved_preserve_info_proc},
  {"record/release_avi",          &webra_api_record_release_avi_data_proc},
  {"record/release_snapshot",     &webra_api_record_release_snapshot_data_proc},
  {"record/release_preserve",     &webra_api_record_release_preserve_data_proc},
  {"record/release_avi_all",      &webra_api_record_release_avi_data_all_proc},
  {"record/release_snapshot_all", &webra_api_record_release_snapshot_data_all_proc},
  {"record/release_preserve_all", &webra_api_record_release_preserve_data_all_proc},
  {"record/ftp_connection_test",  &webra_api_record_ftp_connection_test_proc},
  {"record/set_continuous",           &webra_api_record_set_continuous_proc},
  {"record/set_motion",           &webra_api_record_set_motion_proc},
  {"record/set_alarm",           &webra_api_record_set_alarm_proc},

  // TIME
  {"time/get_time",         &webra_api_time_get_time_proc},
  {"time/set_time",         &webra_api_time_set_time_proc},
  {"time/get_time_data",    &webra_api_time_get_time_data_proc},
  {"time/set_time_data",    &webra_api_time_set_time_data_proc},
  {"time/sync/manual",      &webra_api_time_sync_manual_proc},
  {"time/sync/auto",        &webra_api_time_sync_auto_proc},
  {"time/timezone/list",    &webra_api_time_timezone_list_proc},
  {"time/timezone/info",    &webra_api_time_timezone_info_proc},
  {"time/timezone/ax_info", &webra_api_time_timezone_ax_info_proc},

  // TIMEZONE CHANGED
  {"time/timezone_changed",  &webra_api_server_system_timezone_changed_proc},

  // STORAGE
  {"storage/disk_count",    &webra_api_storage_disk_count_proc},
  {"storage/disk_capacity", &webra_api_storage_disk_capacity_proc},
  {"storage/disk_usage",    &webra_api_storage_disk_usage_proc},
  {"storage/disk_smart",    &webra_api_storage_disk_smart_proc},
  {"storage/disk_format",   &webra_api_storage_disk_format_proc},
  {"storage/media_list",    &webra_api_storage_media_list_proc},

  // DEVICE
  {"device/max_channel",    &webra_api_device_max_channel_proc},
  {"device/sig_type",       &webra_api_device_sig_type_proc},
  {"device/sensor_info",    &webra_api_device_get_sensor_info_proc},
  {"device/model_info",     &webra_api_device_get_model_info_proc},
  {"device/dvr_status",     &webra_api_device_get_status_proc},
  {"device/covert",         &webra_api_device_get_covert_proc},

  {"device/vloss_notify",   &webra_api_device_get_vloss_notify_proc},
  {"device/sensor_notify",  &webra_api_device_get_sensor_notify_proc},
  {"device/alarm_notify",   &webra_api_device_get_alarm_notify_proc},
  {"device/motion_notify",  &webra_api_device_get_motion_notify_proc},
  {"device/dlva/counter_notify", &webra_api_device_get_dlva_counter_notify_proc},

  {"device/capability",     &webra_api_device_capability_proc},

  {"device/activated_license",     &webra_api_device_activated_license_proc},
  {"device/supported_va",     &webra_api_device_supported_va_proc},

  {"device/ai_ruledata_changed", &webra_api_device_get_ai_ruledata_changed_proc},

  {"device/aibox_trouble", &webra_api_device_get_aibox_trouble_proc},

  // OPENMODE
#if WEBRA_FEATURE_OPENMODE == TRUE
  {"openmode/set_mode",               &webra_api_openmode_set_mode_proc},
  {"openmode/get_mode",               &webra_api_openmode_get_mode_proc},
  {"openmode/set_cam",                &webra_api_openmode_set_cam_openmode_proc},
  {"openmode/chlist",                 &webra_api_openmode_set_cam_openmode_chlist_proc},
  {"openmode/list",                   &webra_api_openmode_set_cam_openmode_list_proc},
  {"openmode/stop_streaming",         &webra_api_openmode_set_cam_openmode_stop_streaming_proc},
  {"openmode/cancel",                 &webra_api_openmode_set_cam_openmode_cancel_proc},
  {"openmode/apply",                  &webra_api_openmode_set_cam_openmode_apply_proc},
  {"openmode/finalize_installation",  &webra_api_openmode_set_cam_openmode_finalize_installation_proc},
  {"openmode/scan_camera",            &webra_api_openmode_set_cam_openmode_scan_camera_proc},
  {"openmode/add_device_manual",      &webra_api_openmode_set_cam_add_device_manual_proc},
  {"openmode/add_virtual_camera",     &webra_api_openmode_set_cam_add_vcamera_proc},
  {"openmode/change_password",        &webra_api_openmode_set_cam_openmode_change_password_proc},
  {"openmode/set_login_info",         &webra_api_openmode_set_cam_openmode_set_login_info_proc},
  {"openmode/request_ip_assign",      &webra_api_openmode_set_cam_openmode_request_ip_assign_proc},
  {"openmode/request_port_assign",    &webra_api_openmode_set_cam_openmode_request_port_assign_proc},
  {"openmode/set_preview",            &webra_api_openmode_set_cam_openmode_set_preview_proc},
  {"openmode/set_channel",            &webra_api_openmode_set_cam_openmode_set_channel_proc},
  {"openmode/ping_test",              &webra_api_openmode_get_cam_openmode_ping_test_proc},
#endif

  // LANGUAGE
  {"language/list",    &webra_api_language_list_proc},

  // JPEG
  {"jpeg/uri",    &webra_api_jpeg_get_path_proc},
  {"jpeg_path",   &webra_api_jpeg_get_path_proc},
  {"jpeg_raw",    &webra_api_jpeg_get_raw_proc},
  {"mjpeg",       &webra_api_jpeg_get_motion_jpeg_proc},

  // STREAM SESSION
  {"session/list",          &webra_api_stream_session_list_proc},
  {"session/disconnect",    &webra_api_stream_session_disconnect_proc},

  // PTZ
  {"ptz/control",     &webra_api_ptz_ptzcontroller_proc},
  {"ptz/status",      &webra_api_ptz_status_proc},
  {"ptz/get_preset",  &webra_api_ptz_get_preset_proc},
  {"ptz/get_tour",    &webra_api_ptz_get_tour_proc},
  {"ptz/run_preset",  &webra_api_ptz_run_preset_proc},
  {"ptz/run_tour",    &webra_api_ptz_run_tour_proc},

  // SEARCH & LOG
  {"log/live",        &webra_api_get_log_live_proc},
  {"search/eventlog", &webra_api_log_set_search_searchbyevent_proc},
  {"search/pos",      &webra_api_search_pos_event_proc},
  {"search/dva",      &webra_api_search_dva_event_proc},
  {"search/ai",       &webra_api_search_ai_event_proc},
  {"search/ai/get_event_list", &webra_api_search_ai_get_event_list_proc},

  // SYSTEM - Sysdb
  {"system/get_sysdb",       &webra_api_server_system_get_sysdb_proc},
  {"system/set_sysdb",       &webra_api_server_system_set_sysdb_proc},
  {"system/factory",         &webra_api_server_system_factory_proc},
  {"system/get_control_dev", &webra_api_server_system_get_control_dev_proc},
  {"system/set_control_dev", &webra_api_server_system_set_control_dev_proc},
  {"system/get_info",        &webra_api_server_system_information_proc},

  // SYSTEM LOG
  {"system/create_syslog", &webra_api_server_system_create_log_proc},
  {"system/create_nandlog",        &webra_api_server_system_create_nand_log_proc},
  {"system/get_syslog",    &webra_api_server_system_get_log_proc },

  // SYSTEM FIRMWARE
  {"system/fwupgrade_nvr",        &webra_api_server_system_firmware_scm_proc},
  {"system/fwupgrade_url_verify", &webra_api_server_system_verify_fw_url_proc},
  {"system/fwupgrade_url",        &webra_api_server_system_network_fw_update_proc},
#if defined(_IPX_1648M4) || defined(_IPX_0824M4) || defined(_IPX_0412M4) \
  || defined(_IPX_1648M4E) || defined(_IPX_0824M4E) || defined(_IPX_0412M4E) \
  || defined(_IPX_32P4E) || defined(_IPX_1648P4E) || defined(_IPX_0824P4E) \
  || defined(_IPX_32M4E) || defined(_IPX_32P5) || defined(_IPX_32M5)
  // SYSTEM FIRMWARE - NAND
  {"system/fwupgrade_nand_clear",    &webra_api_server_system_nand_fw_update_clear_proc},
  {"system/fwupgrade_nand_check",    &webra_api_server_system_nand_fw_update_check_proc},
  {"system/fwupgrade_nand_upgrade",    &webra_api_server_system_nand_fw_update_upgrade_proc},
  {"system/fwupgrade_nand_backup",    &webra_api_server_system_nand_fw_update_backup_proc},
  {"system/fwupgrade_nand_validate",    &webra_api_server_system_nand_fw_update_validate_proc},
  {"system/fwupgrade_nand_open",    &webra_api_server_system_nand_fw_update_open_proc},
  {"system/fwupgrade_nand_prepare",    &webra_api_server_system_nand_fw_update_prepare_proc},
  {"system/fwupgrade_nand_reboot",    &webra_api_server_system_nand_fw_update_reboot_proc},
  {"system/fwupgrade_nand_all_in_one",        &webra_api_server_system_nand_fw_update_all_in_one_proc},
  {"system/fw_mntinfo",        &webra_api_server_system_fw_mntinfo_proc},
#endif
  // SYSTEM SECURITY
  {"system/get_security",    &webra_api_server_system_get_security_proc},
  {"system/set_security",    &webra_api_server_system_set_security_proc},

  // SYSTEM REBOOT
  {"system/reboot",    &webra_api_server_system_reboot_proc},

  // SYSTEM LICENSE
  {"system/get_license",    &webra_api_server_system_get_license_proc},
  {"system/set_license",    &webra_api_server_system_set_license_proc},
  {"system/get_cam_license",    &webra_api_server_system_get_cam_license_proc},
  {"system/set_cam_license",    &webra_api_server_system_set_cam_license_proc},
  {"system/decoding_license_key",    &webra_api_server_system_decoding_license_key_proc},
  {"system/import_from_server",    &webra_api_server_system_import_from_server_proc},

  // BOOT EVENT
  {"system/send_boot_event",    &webra_api_device_send_boot_event_proc},

  // USER
  {"user/get_manage",    &webra_api_user_get_manage_proc},
  {"user/set_manage",    &webra_api_user_set_manage_proc},
  {"user/change_pass",   &webra_api_user_change_pass_proc},
  {"user/get_init_time", &webra_api_user_change_pass_status_proc},
  {"user/expired_pw",    &webra_api_user_password_expired_proc},
  {"user/email_address",  &webra_api_user_send_auth_code_proc},
  {"user/email_address_init",  &webra_api_user_init_send_auth_code_proc},
  {"user/email_address_for_findpw",  &webra_api_user_send_auth_code_for_findpw_proc},
  {"user/check_auth_code",  &webra_api_user_check_auth_code_proc},
  {"user/init_check_auth_code",  &webra_api_user_init_check_auth_code_proc},
  {"user/get_question",  &webra_api_user_get_question_data_proc},
  {"user/validate_question",  &webra_api_user_validate_question_data_proc},
  {"user/change_email",  &webra_api_user_change_email_status_proc},
  {"user/put_log",       &webra_api_user_put_log_proc},
  {"user/auth_popup_hide",  &webra_api_user_auth_popup_hide_proc},
  {"user/is_default_pw",  &webra_api_user_is_default_pw_proc},
  {"user/set_pass_for_initpw", &webra_api_user_set_pass_for_initpw_proc},
  {"user/set_pass_for_findpw", &webra_api_user_set_pass_for_findpw_proc},
  {"user/check_password", &webra_api_user_check_password_proc},
  {"user/check_password_current_user", &webra_api_user_check_password_current_user_proc},

  // EVENT
  {"event/get_alarm_sensor",  &webra_api_event_get_sensor_proc},
  {"event/set_alarm_sensor",  &webra_api_event_set_sensor_proc},
  {"event/get_arout",         &webra_api_event_get_arout_proc},
  {"event/set_arout",         &webra_api_event_set_arout_proc},
  {"event/relay_toggle",         &webra_api_event_relay_toggle_proc},
  {"event/analytics/get", &webra_api_event_analytics_get_proc},
  {"event/analytics/set", &webra_api_event_analytics_set_proc},

  // CAMERA
  {"camera/ptz_protocol", &webra_api_camera_get_cam_ptz_protocol_proc},
  {"camera/dlva/get", &webra_api_camera_get_dlva_proc},
  {"camera/dlva/set", &webra_api_camera_set_dlva_proc},
  {"camera/dlva/close", &webra_api_camera_close_dlva_setup_proc},
  {"camera/dlva/change", &webra_api_camera_change_dlva_setup_proc},
  {"camera/dlva/open", &webra_api_camera_open_dlva_setup_proc},
  {"camera/dlva/switch_dlva", &webra_api_camera_switch_dlva_proc},
  {"camera/analytics_type/get", &webra_api_camera_get_analysis_type_proc},
  // privacy
  {"camera/get/privacy", &webra_api_camera_get_privacy_proc},
  {"camera/set/privacy", &webra_api_camera_set_privacy_proc},

  // ANALYSIS
  {"analysis/activate/get", &webra_api_camera_get_analysis_activate_proc},
  {"analysis/activate/set", &webra_api_camera_set_analysis_activate_proc},
  {"analysis/enable/get", &webra_api_camera_get_analysis_support_proc},
  {"analysis/ai_config_xml/get", &webra_api_camera_get_analysis_ai_config_xml_proc},
  {"analysis/ai_config_xml/set", &webra_api_camera_set_analysis_ai_config_xml_proc},
  {"analysis/va_config_xml/get", &webra_api_camera_get_analysis_va_config_xml_proc},
  {"analysis/va_config_xml/set", &webra_api_camera_set_analysis_va_config_xml_proc},
  {"analysis/fr_config/get", &webra_api_camera_get_analysis_fr_config_proc},
  {"analysis/fr_config/set", &webra_api_camera_set_analysis_fr_config_proc},
  {"analysis/lpr_config/get", &webra_api_camera_get_analysis_lpr_config_proc},
  {"analysis/lpr_config/set", &webra_api_camera_set_analysis_lpr_config_proc},
  {"analysis/schedule/get", &webra_api_camera_get_analysis_schedule_proc},
  {"analysis/schedule/set", &webra_api_camera_set_analysis_schedule_proc},
  {"analysis/aibox/get", &webra_api_camera_get_analysis_aibox_proc},
  {"analysis/aibox/set", &webra_api_camera_set_analysis_aibox_proc},
  {"analysis/aibox/init", &webra_api_camera_init_analysis_aibox_proc},
  {"analysis/aibox/sync", &webra_api_camera_sync_analysis_algorithm_proc},
  {"analysis/properties/cancel", &webra_api_camera_set_analysis_algorithm_without_owner_proc},
  {"analysis/switch/dlva", &webra_api_camera_switch_dlva_in_analysis_proc},
  {"analysis/counter/get", &webra_api_camera_get_analysis_counter_data_proc},
  {"analysis/counter/reset", &webra_api_camera_set_analysis_counter_reset_proc},
  {"analysis/ipcam/sync", &webra_api_camera_sync_analysis_ipcam_proc},

  {"analysis/rule_setting_limit/get", &webra_api_camera_get_analysis_rule_setting_limit_proc},
  {"analysis/counter_count/get", &webra_api_camera_get_analysis_counter_count_proc},
  
  {"analysis/nvr/change_act", &webra_api_camera_analysis_change_nvr_activation_proc},
  {"analysis/aibox/connection_info", &webra_api_analysis_get_aibox_connection_info_proc},
  {"analysis/nvr_owner/get", &webra_api_analysis_get_nvr_owner_proc},
  {"analysis/nvr_support_algorithm/get", &webra_api_analysis_get_nvr_support_algorithm_proc},
  
  {"analysis/aicam_info/get", &webra_api_camera_get_aicam_info_proc},
  {"analysis/aicam_info/set", &webra_api_camera_set_aicam_info_proc},
  

  // DMVA
  {"dmva/get_xml",    &webra_api_dmva_get_xml_proc},
  {"dmva/get",        &webra_api_dmva_get_channel_xml_proc},
  {"dmva/set",        &webra_api_dmva_set_channel_xml_proc},
  {"dmva/reset",      &webra_api_dmva_reset_proc},
  {"dmva/support",    &webra_api_dmva_support_proc},
  {"dmva/get_all_channel", &webra_api_dmva_get_all_channel_xml_proc},
  {"aibox/search_aibox_list", &webra_api_search_aibox_list_proc},
  {"aibox/get_owner", &webra_api_camera_get_analysis_aibox_owner_proc},
  {"aibox/connect",   &webra_api_aibox_connect_proc},
  {"aibox/get_algorithm", &webra_api_camera_get_analysis_aibox_algorithm_proc},
  {"aibox/set_algorithm", &webra_api_camera_set_analysis_aibox_algorithm_proc},
  {"aibox/get_fr_group_list", &webra_api_camera_get_analysis_aibox_fr_group_list_proc},
  {"aibox/get_fr_face_list", &webra_api_camera_get_analysis_aibox_fr_face_list_proc},
  {"aibox/get_fr_face_list_page", &webra_api_camera_get_analysis_aibox_fr_face_list_page_proc},
  {"aibox/get_fr_face_image", &webra_api_camera_get_analysis_aibox_fr_face_image_proc},
  {"aibox/fr_face_add", &webra_api_camera_analysis_aibox_fr_face_add_proc},
  {"aibox/fr_face_delete", &webra_api_camera_analysis_aibox_fr_face_delete_proc},
  {"aibox/fr_face_modify", &webra_api_camera_analysis_aibox_fr_face_modify_proc},
  {"aibox/fr_group_add", &webra_api_camera_analysis_aibox_fr_group_add_proc},
  {"aibox/fr_group_delete", &webra_api_camera_analysis_aibox_fr_group_delete_proc},
  {"aibox/fr_group_bind", &webra_api_camera_analysis_aibox_fr_group_bind_proc},
  {"aibox/fr_group_unbind", &webra_api_camera_analysis_aibox_fr_group_unbind_proc},
  {"aibox/fr/update_data", &webra_api_camera_analysis_aibox_fr_face_update_data_proc},
  {"aibox/get_rules", &webra_api_camera_analysis_get_aibox_rule_proc},
  {"aibox/aibox_login_check", &webra_api_camera_analysis_aibox_aibox_login_check_proc},
  {"aibox/lpr/add_group", &webra_api_camera_set_analysis_lpr_add_group_proc},
  {"aibox/lpr/get_groups", &webra_api_camera_set_analysis_lpr_get_groups_proc},
  {"aibox/lpr/get_group_list", &webra_api_camera_analysis_lpr_get_groups_proc},
  {"aibox/lpr/update_group", &webra_api_camera_analysis_lpr_update_group_proc},
  {"aibox/lpr/get_data", &webra_api_camera_analysis_lpr_get_data_proc},
  {"aibox/lpr/insert_data", &webra_api_camera_analysis_lpr_insert_data_proc},
  {"aibox/lpr/update_data", &webra_api_camera_analysis_lpr_update_data_proc},
  {"aibox/lpr/delete_data", &webra_api_camera_analysis_lpr_delete_data_proc},
  {"aibox/lpr/deleta_all", &webra_api_camera_analysis_lpr_delete_all_proc},
  {"aibox/lpr/get_bulk_csv_format", &webra_api_camera_analysis_lpr_get_bulk_csv_format_proc},
  {"aibox/lpr/bulk_upload", &webra_api_camera_analysis_lpr_bulk_upload_proc},

  {"aibox/lpr/get_rule", &webra_api_camera_analysis_lpr_get_rule_proc },
  {"aibox/lpr/add_rule", &webra_api_camera_analysis_lpr_add_rule_proc },
  {"aibox/lpr/modify_rule", &webra_api_camera_analysis_lpr_modify_rule_proc },
  {"aibox/lpr/delete_rule", &webra_api_camera_analysis_lpr_delete_rule_proc },
  

  {"aibox/fr/get_rule",  &webra_api_camera_analysis_fr_get_rule_proc  },
  {"aibox/fr/set_trigger",  &webra_api_camera_analysis_fr_set_rule_proc  },
  
  {"aibox/info", &webra_api_camera_get_analysis_aibox_info_proc},

  
  {"set_embedded_mode", &webra_api_camera_set_embedded_mode_proc},

  // CAMERA COMPATIBILITY
  {"compatibility_get_image", &webra_api_camera_compatibility_get_image_proc},
  {"compatibility_get_exposure", &webra_api_camera_compatibility_get_exposure_proc},
  {"compatibility_get_focus", &webra_api_camera_compatibility_get_focus_proc},
  {"compatibility_get_roi", &webra_api_camera_get_roi_proc},
  {"compatibility_set_roi", &webra_api_camera_set_roi_proc},
  {"comaptibility_get_camprofile", &webra_api_camera_get_camprofile_proc},
  {"comaptibility_get_camprofile2", &webra_api_camera_get_camprofile2_proc},
  {"compatibility/get/ptz_support", &webra_api_camera_get_ptz_support_proc},
  {"compatibility_set", &webra_api_camera_compatibility_set_proc},
  {"compatibility/set/button", &webra_api_camera_compatibility_button_cmd_proc},
  {"comaptibility/get/stream", &webra_api_camera_get_stream_proc},
  {"comaptibility/set/stream", &webra_api_camera_set_stream_proc},
  {"compatibility/motion_profile", &webra_api_camera_get_cam_motion_profile_proc},
  {"compatibility/privacy_profile", &webra_api_camera_get_cam_privacy_profile_proc},
  {"compatibility/get/copy_setting_info", &webra_api_camera_get_copy_setting_info_proc},
  {"compatibitity/set/poe_setting", &webra_api_camera_poe_control_proc},
  {"compatibility/get/cali_stat", &webra_api_camera_get_cali_stat_proc},
  {"compatibility/corridor_view", &webra_api_camera_get_corridor_view_proc},

  // AI Filter for smart motion(motion sensor+)
  {"compatibility/get/smart_motion", &webra_api_camera_get_cam_smart_motion_proc},
  {"compatibility/set/smart_motion", &webra_api_camera_set_cam_smart_motion_proc},

  // Full attributes of cam motion  
  {"compatibility/get/motion_info", &webra_api_camera_get_cam_motion_proc},
  {"compatibility/set/motion", &webra_api_camera_set_cam_motion_proc},

};

////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_API_LIST_H__
