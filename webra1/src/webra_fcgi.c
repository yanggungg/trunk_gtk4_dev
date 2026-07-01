#include "webra_fcgi.h"

#include <math.h>
#include <sys/errno.h>

//#define _DEBUG_FCGI_FRAMEWORK
//#define MAKE_SDK_LIST

gchar *simple_login_usrid = NULL;
gchar *simple_login_passwd = NULL;

#define MAX_LENGTH 65535

char *proc_name;

extern WEBSVR_PROC websvr_cate_cam_save_proc;
extern WEBSVR_PROC websvr_cate_disp_save_proc;
extern WEBSVR_PROC websvr_cate_audio_save_proc;
extern WEBSVR_PROC websvr_cate_sys_save_proc;
extern WEBSVR_PROC websvr_cate_alarm_save_proc;
extern WEBSVR_PROC websvr_cate_act_save_proc;
extern WEBSVR_PROC websvr_cate_usr_save_proc;
extern WEBSVR_PROC websvr_cate_net_save_proc;
extern WEBSVR_PROC websvr_cate_storage_save_proc;
extern WEBSVR_PROC websvr_cate_rec_save_proc;
extern WEBSVR_PROC websvr_login_proc;
extern WEBSVR_PROC websvr_get_api2_proc;
extern WEBSVR_PROC websvr_set_api2_proc;
extern WEBSVR_PROC websvr_dvr_ledon_proc;

// camera open mode

#if WEB_FEAT_OPENMODE == 1
extern WEBSVR_PROC websvr_get_cam_installmode_proc;
extern WEBSVR_PROC websvr_set_cam_installmode_proc;

extern WEBSVR_PROC websvr_get_cam_openmode_proc;
extern WEBSVR_PROC websvr_set_cam_openmode_proc;

extern WEBSVR_PROC websvr_get_cam_openmode_chlist_proc;
extern WEBSVR_PROC websvr_get_cam_openmode_list_proc;
extern WEBSVR_PROC websvr_set_cam_openmode_stop_streaming_proc;
extern WEBSVR_PROC websvr_set_cam_openmode_cancel_proc;
extern WEBSVR_PROC websvr_set_cam_openmode_apply_proc;
extern WEBSVR_PROC websvr_set_cam_openmode_finalize_installation_proc;
extern WEBSVR_PROC websvr_set_cam_openmode_scan_camera_proc;
extern WEBSVR_PROC websvr_set_cam_openmode_add_device_manual_proc;
extern WEBSVR_PROC websvr_set_cam_openmode_change_password_proc;
extern WEBSVR_PROC websvr_set_cam_openmode_set_login_info_proc;
extern WEBSVR_PROC websvr_set_cam_openmode_request_ip_assign_proc;
extern WEBSVR_PROC websvr_set_cam_openmode_request_port_assign_proc;
extern WEBSVR_PROC websvr_set_cam_openmode_set_preview_proc;
extern WEBSVR_PROC websvr_set_cam_openmode_set_channel_proc;
extern WEBSVR_PROC websvr_get_cam_openmode_ping_test_proc;
#endif
// camera open mode

extern WEBSVR_PROC websvr_get_camdmva_proc;
extern WEBSVR_PROC websvr_set_camdmva_proc;
extern WEBSVR_PROC websvr_set_vcareset_proc;
extern WEBSVR_PROC websvr_get_va_cam_list_proc;
extern WEBSVR_PROC websvr_get_dmva_supported_proc;
extern WEBSVR_PROC websvr_get_analytics_config_proc;
extern WEBSVR_PROC websvr_set_display_proc;

extern WEBSVR_PROC websvr_get_camtitle_proc;
extern WEBSVR_PROC websvr_set_camtitle_proc;
extern WEBSVR_PROC websvr_set_camtitle_each_proc;
extern WEBSVR_PROC websvr_get_cam_ptzsupp_proc;
extern WEBSVR_PROC websvr_get_cam_profile_proc;
extern WEBSVR_PROC websvr_get_cam_motion_profile_proc;
extern WEBSVR_PROC websvr_get_camtype_proc;
extern WEBSVR_PROC websvr_set_camtype_proc;
extern WEBSVR_PROC websvr_set_camadvanced_proc;
extern WEBSVR_PROC websvr_get_camadvanced_proc;
extern WEBSVR_PROC websvr_get_camadvanced_ipcaminfo_proc;
extern WEBSVR_PROC websvr_get_camcompatibility_imageprofile_proc;
extern WEBSVR_PROC websvr_get_camcompatibility_exposureprofile_proc;
extern WEBSVR_PROC websvr_get_camcompatibility_focusprofile_proc;
extern WEBSVR_PROC websvr_get_camcompatibility_copy_setting_info_proc;
extern WEBSVR_PROC websvr_set_camcompatibility_proc;
extern WEBSVR_PROC websvr_set_camcompatibility_button_cmd_proc;
extern WEBSVR_PROC websvr_set_cam_ptzPreset_proc;
extern WEBSVR_PROC websvr_get_cam_ptzPreset_proc;
extern WEBSVR_PROC websvr_set_cam_tamperdetection_proc;
extern WEBSVR_PROC websvr_get_cam_tamperdetection_proc;
extern WEBSVR_PROC websvr_get_analogtype_proc;
extern WEBSVR_PROC websvr_get_covert_proc;
extern WEBSVR_PROC websvr_set_covert_proc;
extern WEBSVR_PROC websvr_get_audio_proc;
extern WEBSVR_PROC websvr_set_audio_proc;
extern WEBSVR_PROC websvr_get_camimage_proc;
extern WEBSVR_PROC websvr_set_camimage_proc;
extern WEBSVR_PROC websvr_get_ptz_proc;
extern WEBSVR_PROC websvr_set_ptz_proc;
extern WEBSVR_PROC websvr_get_cam_motion_act_proc;
extern WEBSVR_PROC websvr_set_cam_motion_act_proc;
extern WEBSVR_PROC websvr_get_cam_motion_proc;
extern WEBSVR_PROC websvr_set_cam_motion_proc;
extern WEBSVR_PROC websvr_get_cam_motion_dvr_proc;
extern WEBSVR_PROC websvr_set_cam_motion_dvr_proc;
extern WEBSVR_PROC websvr_get_cam_privmask_profile_proc;
extern WEBSVR_PROC websvr_get_cam_privmask_act_proc;
extern WEBSVR_PROC websvr_set_cam_privmask_act_proc;
extern WEBSVR_PROC websvr_get_cam_privmask_proc;
extern WEBSVR_PROC websvr_set_cam_privmask_proc;
extern WEBSVR_PROC websvr_get_osd_proc;
extern WEBSVR_PROC websvr_set_osd_proc;
extern WEBSVR_PROC websvr_get_monitor_proc;
extern WEBSVR_PROC websvr_set_monitor_proc;
extern WEBSVR_PROC websvr_get_sound_audio_proc;
extern WEBSVR_PROC websvr_set_sound_audio_proc;
extern WEBSVR_PROC websvr_set_system_datetime_sync_proc;
extern WEBSVR_PROC websvr_set_system_datetime_proc;
extern WEBSVR_PROC websvr_get_system_datetime_proc;
extern WEBSVR_PROC websvr_set_system_change_time_proc;
extern WEBSVR_PROC websvr_set_system_btn_proc;
extern WEBSVR_PROC websvr_set_system_restart_proc;
extern WEBSVR_PROC websvr_set_system_factory_default_proc;
extern WEBSVR_PROC websvr_set_system_manage_save_proc;
extern WEBSVR_PROC websvr_set_system_manage_load_proc;
extern WEBSVR_PROC websvr_set_system_manage_proc;
extern WEBSVR_PROC websvr_get_system_manage_proc;
extern WEBSVR_PROC websvr_set_system_db_file_proc;
extern WEBSVR_PROC websvr_get_system_db_file_proc;
extern WEBSVR_PROC websvr_set_system_info_save_proc;
extern WEBSVR_PROC websvr_set_system_info_load_proc;
extern WEBSVR_PROC websvr_set_system_info_proc;
extern WEBSVR_PROC websvr_get_system_info_proc;
extern WEBSVR_PROC websvr_get_system_status_proc;
extern WEBSVR_PROC websvr_set_system_controldev_proc;
extern WEBSVR_PROC websvr_get_system_controldev_proc;
extern WEBSVR_PROC websvr_get_system_security_proc;
extern WEBSVR_PROC websvr_set_system_security_proc;
extern WEBSVR_PROC websvr_get_system_macaddress_proc;
extern WEBSVR_PROC websvr_set_system_verify_fw_url_proc;
extern WEBSVR_PROC websvr_set_system_network_fw_update_proc;
extern WEBSVR_PROC websvr_set_system_nand_fw_rate_proc;
extern WEBSVR_PROC websvr_get_storage_disk_information_proc;
extern WEBSVR_PROC websvr_get_storage_disk_operation_proc;
extern WEBSVR_PROC websvr_set_storage_disk_operation_proc;
extern WEBSVR_PROC websvr_get_storage_smart_proc;
extern WEBSVR_PROC websvr_set_storage_btn_proc;
extern WEBSVR_PROC websvr_set_event_alarm_output_proc;
extern WEBSVR_PROC websvr_get_event_alarm_output_proc;
extern WEBSVR_PROC websvr_set_event_notifi_proc;
extern WEBSVR_PROC websvr_get_event_notifi_proc;
extern WEBSVR_PROC websvr_test_event_ftp_proc;
extern WEBSVR_PROC websvr_test_event_sms_proc;
extern WEBSVR_PROC websvr_set_event_alarm_sensor_proc;
extern WEBSVR_PROC websvr_get_event_alarm_sensor_proc;
extern WEBSVR_PROC websvr_get_event_alarm_input_proc;
extern WEBSVR_PROC websvr_set_event_motion_proc;
extern WEBSVR_PROC websvr_get_event_motion_proc;
extern WEBSVR_PROC websvr_set_event_vloss_proc;
extern WEBSVR_PROC websvr_get_event_vloss_proc;
extern WEBSVR_PROC websvr_set_event_vca_proc;
extern WEBSVR_PROC websvr_get_event_vca_proc;
extern WEBSVR_PROC websvr_set_event_tamper_proc;
extern WEBSVR_PROC websvr_get_event_tamper_proc;
extern WEBSVR_PROC websvr_set_event_system_proc;
extern WEBSVR_PROC websvr_get_event_system_proc;
extern WEBSVR_PROC websvr_set_usr_manage_proc;
extern WEBSVR_PROC websvr_get_usr_manage_proc;
extern WEBSVR_PROC websvr_set_usr_auth_proc;
extern WEBSVR_PROC websvr_get_usr_auth_proc;
extern WEBSVR_PROC websvr_set_usr_change_password_proc;
extern WEBSVR_PROC websvr_get_usr_admin_password_proc;
extern WEBSVR_PROC websvr_get_usr_covert_proc;
extern WEBSVR_PROC websvr_get_usr_login_info_proc;
extern WEBSVR_PROC websvr_set_usr_logout_proc;
extern WEBSVR_PROC websvr_get_usr_logout_proc;
extern WEBSVR_PROC websvr_get_usr_covert_proc;
extern WEBSVR_PROC websvr_set_net_ipsetup_proc;
extern WEBSVR_PROC websvr_get_net_ipsetup_proc;
extern WEBSVR_PROC websvr_set_net_button_proc;
extern WEBSVR_PROC websvr_set_net_email_proc;
extern WEBSVR_PROC websvr_get_net_email_proc;
extern WEBSVR_PROC websvr_set_net_email_test_proc;
extern WEBSVR_PROC websvr_get_net_security_proc;
extern WEBSVR_PROC websvr_set_net_security_proc;
extern WEBSVR_PROC websvr_get_net_snmp_proc;
extern WEBSVR_PROC websvr_set_net_snmp_proc;
extern WEBSVR_PROC websvr_set_net_ddns_proc;
extern WEBSVR_PROC websvr_get_net_ddns_proc;
extern WEBSVR_PROC websvr_set_net_ddns_status_proc;
extern WEBSVR_PROC websvr_set_net_nac_cert_upload_proc;
extern WEBSVR_PROC websvr_set_net_nac_cert_delete_proc;
extern WEBSVR_PROC websvr_set_net_nac_cert_cancel_proc;
extern WEBSVR_PROC websvr_get_net_nac_cert_info_proc;
extern WEBSVR_PROC websvr_get_net_nac_proc;
extern WEBSVR_PROC websvr_set_net_nac_proc;
extern WEBSVR_PROC websvr_set_rec_operation_proc;
extern WEBSVR_PROC websvr_get_rec_operation_proc;
extern WEBSVR_PROC websvr_set_rec_panic_proc;
extern WEBSVR_PROC websvr_get_rec_panic_proc;
extern WEBSVR_PROC websvr_set_rec_alarm_day_proc;
extern WEBSVR_PROC websvr_set_rec_alarm_weekly_proc;
extern WEBSVR_PROC websvr_get_rec_alarm_proc;
extern WEBSVR_PROC websvr_set_rec_alarm_actday_proc;
extern WEBSVR_PROC websvr_set_rec_alarm_actweekly_proc;
extern WEBSVR_PROC websvr_get_rec_alarm_act_proc;
extern WEBSVR_PROC websvr_set_rec_continuous_day_proc;
extern WEBSVR_PROC websvr_set_rec_continuous_weekly_proc;
extern WEBSVR_PROC websvr_get_rec_continuous_proc;
extern WEBSVR_PROC websvr_set_rec_motion_day_proc;
extern WEBSVR_PROC websvr_set_rec_motion_weekly_proc;
extern WEBSVR_PROC websvr_get_rec_motion_proc;
//extern WEBSVR_PROC websvr_set_rec_motion_actday_proc;
//extern WEBSVR_PROC websvr_set_rec_motion_actweekly_proc;
//extern WEBSVR_PROC websvr_get_rec_motion_act_proc;
extern WEBSVR_PROC websvr_set_rec_net_streaming_proc;
extern WEBSVR_PROC websvr_get_rec_net_streaming_proc;
extern WEBSVR_PROC websvr_set_rec_audio_mapping_proc;
extern WEBSVR_PROC websvr_get_rec_audio_mapping_proc;
extern WEBSVR_PROC websvr_set_search_searchbytime_proc;
extern WEBSVR_PROC websvr_get_search_searchbytime_proc;
extern WEBSVR_PROC websvr_set_search_searchbyevent_proc;
extern WEBSVR_PROC websvr_get_search_searchbyevent_proc;
extern WEBSVR_PROC websvr_get_search_searchbyevent_dst_proc;
extern WEBSVR_PROC websvr_get_search_event_va_proc;
extern WEBSVR_PROC websvr_get_search_event_ai_proc;
// extern WEBSVR_PROC websvr_get_setup_ai_proc;
extern WEBSVR_PROC websvr_get_search_ai_group_proc;
extern WEBSVR_PROC websvr_get_search_ai_event_list_proc;
extern WEBSVR_PROC websvr_get_search_searchbyai_proc;
extern WEBSVR_PROC websvr_get_search_ai_proc;
// extern WEBSVR_PROC websvr_get_search_filter_list_proc;


//TODO TEXT Search 기능 지???��? flag �??�정 ?�함
#if DVR_TYPE == DVR_TYPE_NVR  \
  || WEB_MODEL_TYPE == UTM2G \
  || WEB_MODEL_TYPE == ATM \
  || WEB_MODEL_TYPE == ANF \
  || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ANF4G \
  || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ATM4G \
  || WEB_MODEL_TYPE == WEB_MODEL_TYPE_UTM4G
extern WEBSVR_PROC websvr_get_search_searchbytextsearch_proc;
#endif
extern WEBSVR_PROC websvr_get_live_status_proc;
extern WEBSVR_PROC websvr_set_live_ptz_proc;
extern WEBSVR_PROC websvr_get_live_log_proc;
extern WEBSVR_PROC websvr_get_jpeg_image_proc;
extern WEBSVR_PROC websvr_search_timeline_proc;
extern WEBSVR_PROC websvr_search_eventlog_proc;
extern WEBSVR_PROC websvr_get_jpeg_raw_proc;
extern WEBSVR_PROC websvr_get_jpeg_from_stream_proc;
extern WEBSVR_PROC websvr_get_va_xml_raw_proc;
extern WEBSVR_PROC websvr_get_mjpeg_proc;
extern WEBSVR_PROC websvr_get_jpeg_raw_from_playback_proc;
extern WEBSVR_PROC websvr_get_jpeg_from_playback_stream_proc;
extern WEBSVR_PROC websvr_get_thumbnail_proc;
extern WEBSVR_PROC websvr_set_live_alarm_proc;
extern WEBSVR_PROC websvr_set_live_alarm_mask_proc;
extern WEBSVR_PROC websvr_set_live_relay_run_proc;
extern WEBSVR_PROC websvr_set_live_panic_run_proc;
extern WEBSVR_PROC websvr_set_live_change_password_proc;
extern WEBSVR_PROC websvr_set_live_check_change_password_proc;
extern WEBSVR_PROC websvr_get_renewcheck_proc;
extern WEBSVR_PROC websvr_get_live_get_password_proc;
extern WEBSVR_PROC websvr_get_login_passwd_proc;
extern WEBSVR_PROC websvr_get_user_covert_proc;
extern WEBSVR_PROC websvr_get_system_datetime_tzinfo_proc;
extern WEBSVR_PROC websvr_get_json_system_datetime_tzinfo_proc;
extern WEBSVR_PROC websvr_get_disp_sequence_proc;
extern WEBSVR_PROC websvr_get_log_smartlog;
extern WEBSVR_PROC websvr_get_log_nandlog;
extern WEBSVR_PROC websvr_get_log;
extern WEBSVR_PROC websvr_get_html_out;
extern WEBSVR_PROC websvr_get_scm_msg_proc;
extern WEBSVR_PROC websvr_get_system_resolution_proc;
extern WEBSVR_PROC websvr_get_system_health_proc;
extern WEBSVR_PROC websvr_get_system_proc_proc;
extern WEBSVR_PROC websvr_get_disk_info_proc;
extern WEBSVR_PROC websvr_get_disk_smart_proc;
extern WEBSVR_PROC websvr_get_disk_smart_raw_proc;
extern WEBSVR_PROC websvr_get_sysname_info_proc;
#if DVR_TYPE == DVR_TYPE_NVR
extern WEBSVR_PROC websvr_get_auxiliary_support_proc;
extern WEBSVR_PROC websvr_get_auxiliary_cmd_search_proc;
extern WEBSVR_PROC websvr_set_auxiliary_cmd_send_proc;
extern WEBSVR_PROC websvr_set_system_reboot_proc;
extern WEBSVR_PROC websvr_get_cam_poe_control_proc;
extern WEBSVR_PROC websvr_set_cam_poe_control_proc;
#endif
extern WEBSVR_PROC websvr_get_capability_proc;
extern WEBSVR_PROC websvr_get_ipexpress_proc;
extern WEBSVR_PROC websvr_set_sequrinet_fact_enabled_proc;

extern WEBSVR_PROC websvr_get_video_status_proc;

extern WEBSVR_PROC websvr_set_event_log_proc;
extern WEBSVR_PROC websvr_set_alarm_input_trigger_proc;
extern WEBSVR_PROC websvr_get_alarm_recording_status_proc;
extern WEBSVR_PROC websvr_set_alarm_recording_trigger_proc;
extern WEBSVR_PROC websvr_get_panic_recording_status_proc;
extern WEBSVR_PROC websvr_set_panic_recording_trigger_proc;
#if WEB_SUPPORT_AI == 1
extern WEBSVR_PROC websvr_set_search_dva_proc;
extern WEBSVR_PROC websvr_get_setup_system_license_proc;
extern WEBSVR_PROC websvr_get_setup_system_license_cam_proc;
extern WEBSVR_PROC websvr_set_setup_system_license_proc;
#endif
extern WEBSVR_PROC websvr_set_ai_image_noti_proc;
extern WEBSVR_PROC websvr_get_setup_ai_ext_rule_proc;
extern WEBSVR_PROC websvr_get_setup_direct_configure_proc;
extern WEBSVR_PROC websvr_set_setup_direct_configure_proc;

static char * _fileserver = "/NFDVR/webra/htdocs/uds/.udsfile";

#define _WEBDEBUG
//#define __ERR_HANDLER_MODE

WEBSVR_CMD websvr_cmd_arr[] = {
  {"get_live.live.status"         ,{&websvr_get_live_status_proc, &websvr_get_user_covert_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, &websvr_get_dmva_supported_proc,  NULL,} }, // 32ch check complete
  {"set_live.live.ptz"            ,{&websvr_set_live_ptz_proc, NULL,} }, // 32ch check complete
  {"get_live.live.log"            ,{&websvr_get_live_log_proc, NULL,} },
  {"get_live.live.jpeg"           ,{&websvr_get_jpeg_image_proc, NULL,} },
  {"set_live.live.alarm"          ,{&websvr_set_live_alarm_proc, NULL,}}, // 32ch check complete
  {"set_live.live.alarm_mask"     ,{&websvr_set_live_alarm_mask_proc, NULL,}}, // 32ch check complete

  {"set_live.live.relay"          ,{&websvr_set_live_relay_run_proc,  NULL,}}, // 32ch check complete
  {"set_live.live.panic"          ,{&websvr_set_live_panic_run_proc,  NULL,}},
  {"set_live.live.password"       ,{&websvr_set_live_change_password_proc, &websvr_cate_usr_save_proc, NULL,}},
  {"get_live.live.renewcheck"     ,{&websvr_get_renewcheck_proc, &websvr_get_usr_login_info_proc, NULL,}},
  {"get_live.live.passwordcheck"  ,{&websvr_set_live_check_change_password_proc,  NULL,}},
  {"get_live.live.password"       ,{&websvr_get_live_get_password_proc,  NULL,}},

  {"get_jpeg_image"               ,{&websvr_get_jpeg_image_proc, NULL,} },
  {"get_jpeg_raw"                 ,{&websvr_get_jpeg_raw_proc, NULL,} }, // 32ch check complete
  {"get_jpeg_from_stream"         ,{&websvr_get_jpeg_from_stream_proc, NULL,} }, 
  {"get_vaxml_raw"                ,{&websvr_get_va_xml_raw_proc, NULL,} }, // 32ch check complete
  {"get_mjpeg"                    ,{&websvr_get_mjpeg_proc, NULL,} }, // 32ch check complete
  {"search.jpeg"                  ,{&websvr_get_jpeg_raw_from_playback_proc, NULL,} }, // 32ch check complete
  {"search.jpeg_from_stream"      ,{&websvr_get_jpeg_from_playback_stream_proc, NULL,} },
  {"get_thumbnail"                ,{&websvr_get_thumbnail_proc, NULL,} },
  {"get_mblie.mlive.live"         ,{&websvr_get_jpeg_image_proc, NULL,} },
  {"search.timeline"              ,{&websvr_search_timeline_proc, NULL,} }, // 32ch check complete
  {"search.eventlog"              ,{&websvr_search_eventlog_proc, NULL,} }, // 32ch check complete
  {"api2get"                      ,{&websvr_get_api2_proc, NULL, } },
  {"api2set"                      ,{&websvr_set_api2_proc, NULL, } },
  {"login"                        ,{&websvr_login_proc, NULL,} },
  {"dvr.dvrledon"                 ,{&websvr_dvr_ledon_proc, NULL,} },
  {"get_camtitle"                 ,{&websvr_get_camtitle_proc, NULL,} },
#if WEB_MODEL_TYPE == IPX_P4
  {"set_setup.display"            ,{&websvr_set_display_proc, NULL,} },
#endif
  {"set_setup.set_camtitle"       ,{&websvr_set_camtitle_proc, &websvr_cate_cam_save_proc, NULL,} },
  {"set_setup.set_camtitle_each"  ,{&websvr_set_camtitle_each_proc, &websvr_cate_cam_save_proc, NULL, } }, // 32ch check complete

  {"sequrinet.factory_enabled"               ,{&websvr_set_sequrinet_fact_enabled_proc, &websvr_cate_sys_save_proc, NULL,} },

  //{"get_covert"                   ,{&websvr_get_covert_proc, NULL,} },
  {"get_audio"                    ,{&websvr_get_audio_proc, NULL,} },
  {"set_setup.set_audio"          ,{&websvr_set_audio_proc, &websvr_cate_cam_save_proc, NULL,} },
  //{"set_setup.camera.camera1"     ,{&websvr_set_camtitle_proc, &websvr_set_covert_proc, &websvr_cate_cam_save_proc ,NULL,} },
  //{"set_setup.camera.camera2"     ,{&websvr_set_camtitle_proc, &websvr_set_audio_proc, &websvr_cate_cam_save_proc ,NULL,} },
  //{"set_setup.camera.camera3"     ,{&websvr_set_covert_proc, &websvr_set_audio_proc, &websvr_cate_cam_save_proc ,NULL,} },
  //{"set_setup.camera.camera4"     ,{&websvr_set_camtitle_proc, &websvr_set_covert_proc, &websvr_set_audio_proc, &websvr_cate_cam_save_proc ,NULL,} },
  //{"set_setup.camera.camera"    ,{&websvr_set_camtitle_proc, &websvr_set_covert_proc, &websvr_set_audio_proc, &websvr_cate_cam_save_proc ,NULL,} },
  {"get_setup.camera.ptzsupp"     ,{&websvr_get_cam_ptzsupp_proc, NULL,} },
  {"get_setup.camera.camera"      ,{&websvr_get_camtitle_proc, &websvr_get_audio_proc , &websvr_get_usr_covert_proc, NULL,} }, // 32ch check complete
  {"set_setup.camera.title"       ,{&websvr_set_camtitle_proc, &websvr_cate_cam_save_proc ,NULL,} },
  {"set_setup.camera.image"       ,{&websvr_set_camimage_proc, &websvr_cate_cam_save_proc, NULL,} },
  {"get_setup.camera.image"       ,{&websvr_get_camimage_proc, &websvr_get_usr_login_info_proc, &websvr_get_covert_proc, &websvr_get_usr_auth_proc, &websvr_get_video_status_proc, NULL,} },
  //{"get_setup.camera.covert"      ,{&websvr_get_covert_proc, NULL,} },
  {"set_setup.camera.covert"      ,{&websvr_set_covert_proc, &websvr_cate_usr_save_proc, &websvr_cate_cam_save_proc, NULL,} },
  {"get_setup.camera.analogtype"  ,{&websvr_get_camtitle_proc, &websvr_get_analogtype_proc, &websvr_get_covert_proc, &websvr_get_usr_login_info_proc, &websvr_get_video_status_proc, NULL,} },
#if DVR_TYPE == DVR_TYPE_NVR
  {"get_setup.camera.title"       ,{&websvr_get_camtitle_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, &websvr_get_dmva_supported_proc, NULL,} },
  {"get_setup.camera.compatibility", {&websvr_get_login_passwd_proc, &websvr_get_system_macaddress_proc, &websvr_get_camcompatibility_imageprofile_proc, &websvr_get_camcompatibility_exposureprofile_proc, &websvr_get_camcompatibility_focusprofile_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, &websvr_get_dmva_supported_proc, &websvr_get_cam_poe_control_proc, NULL} },
  {"get_setup.camera.covert"      ,{&websvr_get_covert_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc,&websvr_get_dmva_supported_proc, &websvr_get_video_status_proc, NULL,} },
  {"get_setup.camera.motion"      ,{&websvr_get_cam_motion_proc, &websvr_get_cam_motion_act_proc, &websvr_get_jpeg_image_proc, &websvr_get_cam_motion_profile_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, &websvr_get_dmva_supported_proc, &websvr_get_covert_proc, &websvr_get_video_status_proc, NULL,} },
  {"set_setup.camera.motion"      ,{&websvr_set_cam_motion_proc, &websvr_set_cam_motion_act_proc, &websvr_cate_alarm_save_proc, &websvr_get_dmva_supported_proc, NULL,} },
  {"get_setup.camera.ptz"         ,{&websvr_get_ptz_proc, &websvr_get_usr_login_info_proc, &websvr_get_covert_proc, &websvr_get_usr_auth_proc, &websvr_get_dmva_supported_proc, &websvr_get_video_status_proc, NULL,} },
#else
  {"get_setup.camera.title"       ,{&websvr_get_camtitle_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"get_setup.camera.compatibility", {&websvr_get_login_passwd_proc, &websvr_get_system_macaddress_proc, &websvr_get_camcompatibility_imageprofile_proc, &websvr_get_camcompatibility_exposureprofile_proc, &websvr_get_camcompatibility_focusprofile_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL} },
  {"get_setup.camera.covert"      ,{&websvr_get_covert_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, &websvr_get_video_status_proc,NULL,} },
  {"get_setup.camera.motion"      ,{&websvr_get_cam_motion_dvr_proc, &websvr_get_cam_motion_act_proc, &websvr_get_jpeg_image_proc, &websvr_get_cam_motion_profile_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, &websvr_get_covert_proc, &websvr_get_video_status_proc, NULL,} },
  {"set_setup.camera.motion"      ,{&websvr_set_cam_motion_dvr_proc, &websvr_set_cam_motion_act_proc, &websvr_cate_alarm_save_proc, NULL,} },
  {"get_setup.camera.ptz"         ,{&websvr_get_ptz_proc, &websvr_get_usr_login_info_proc, &websvr_get_covert_proc, &websvr_get_usr_auth_proc, &websvr_get_video_status_proc, NULL,} },
#endif

#if WEB_FEAT_USE_PRIVACY_MASK ==  1 && DVR_TYPE == DVR_TYPE_DVR
  {"get_setup.camera.privmask"    ,{&websvr_get_cam_privmask_proc, &websvr_get_cam_privmask_act_proc, /*&websvr_get_jpeg_image_proc,*/ &websvr_get_cam_privmask_profile_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, &websvr_get_covert_proc, &websvr_get_usr_auth_proc, &websvr_get_video_status_proc, NULL,} },
  {"set_setup.camera.privmask"    ,{&websvr_set_cam_privmask_proc, &websvr_set_cam_privmask_act_proc, &websvr_cate_cam_save_proc, NULL,} },
#else
  {"get_setup.camera.privmask"    ,{&websvr_get_cam_privmask_proc, &websvr_get_cam_privmask_act_proc, /*&websvr_get_jpeg_image_proc,*/ &websvr_get_cam_privmask_profile_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, &websvr_get_covert_proc, &websvr_get_usr_auth_proc, &websvr_get_dmva_supported_proc, &websvr_get_video_status_proc, NULL,} },
  {"set_setup.camera.privmask"    ,{&websvr_set_cam_privmask_proc, &websvr_set_cam_privmask_act_proc, &websvr_cate_cam_save_proc, NULL,} },
#endif
  // openmode

#if WEB_FEAT_OPENMODE == 1
  {"set_setup.camera.installmode",{&websvr_set_cam_installmode_proc, &websvr_cate_cam_save_proc, NULL,} },
  {"get_setup.camera.installmode",{&websvr_get_cam_installmode_proc,&websvr_get_dmva_supported_proc, NULL,} },

  {"set_setup.camera.openmode",{&websvr_set_cam_openmode_proc, &websvr_cate_cam_save_proc, NULL,} },
  {"get_setup.camera.openmode",{&websvr_get_cam_openmode_proc, NULL,} },

  {"get_setup.camera.openmode_chlist",                {&websvr_get_cam_openmode_chlist_proc, NULL,} },
  {"get_setup.camera.openmode_list",                  {&websvr_get_cam_openmode_list_proc, NULL,} },
  {"set_setup.camera.openmode_stop_streaming",        {&websvr_set_cam_openmode_stop_streaming_proc, NULL,} },
  {"set_setup.camera.openmode_cancel",                {&websvr_set_cam_openmode_cancel_proc, NULL,} },
  {"set_setup.camera.openmode_apply",                 {&websvr_set_cam_openmode_apply_proc, NULL,} },
  {"set_setup.camera.openmode_finalize_installation", {&websvr_set_cam_openmode_finalize_installation_proc, NULL,} },
  {"set_setup.camera.openmode_scan_camera",           {&websvr_set_cam_openmode_scan_camera_proc, NULL,} },
  {"set_setup.camera.openmode_add_device_manual",     {&websvr_set_cam_openmode_add_device_manual_proc, NULL,} },
  {"set_setup.camera.openmode_change_password",       {&websvr_set_cam_openmode_change_password_proc, NULL,} },
  {"set_setup.camera.openmode_set_login_info",        {&websvr_set_cam_openmode_set_login_info_proc, NULL,} },
  {"set_setup.camera.openmode_request_ip_assign",     {&websvr_set_cam_openmode_request_ip_assign_proc, NULL,} },
  {"set_setup.camera.openmode_request_port_assign",   {&websvr_set_cam_openmode_request_port_assign_proc, NULL,} },
  {"set_setup.camera.openmode_set_preview",           {&websvr_set_cam_openmode_set_preview_proc, NULL,} },
  {"set_setup.camera.openmode_set_channel",           {&websvr_set_cam_openmode_set_channel_proc, NULL,} },
  {"get_setup.camera.openmode_ping_test",             {&websvr_get_cam_openmode_ping_test_proc, NULL,} },
  // openmode
#endif
  {"get_setup.camera.dmva"                 ,{&websvr_get_camdmva_proc, &websvr_get_login_passwd_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, &websvr_get_dmva_supported_proc, NULL,} },
  {"set_setup.camera.dmva"       ,{&websvr_set_camdmva_proc, &websvr_cate_cam_save_proc, NULL,} },
  {"set_setup.camera.dmvareset"       ,{&websvr_set_vcareset_proc, NULL,} }, //32ch check complete
  {"get_setup.camera.valist"                 ,{&websvr_get_va_cam_list_proc,&websvr_get_dmva_supported_proc, NULL,} }, //32ch check complete
  {"get_setup.camera.analytics_config", {&websvr_get_analytics_config_proc, NULL,}},

  {"set_setup.camera.ptz"         ,{&websvr_set_ptz_proc, &websvr_cate_cam_save_proc, NULL,} },
  {"get_setup.camera.type"        ,{&websvr_get_camtype_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"set_setup.camera.type"        ,{&websvr_set_camtype_proc, &websvr_cate_cam_save_proc, NULL,} },
  {"get_setup.camera.advanced"    ,{&websvr_get_camadvanced_ipcaminfo_proc, &websvr_get_camadvanced_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"set_setup.camera.advanced"    ,{&websvr_set_camadvanced_proc, &websvr_cate_cam_save_proc ,NULL,} },
  {"set_setup.camera.advanced_preset",{&websvr_set_camadvanced_proc ,NULL,} },

  {"get_setup.camera.compatibility_copy_setting_info", {&websvr_get_camcompatibility_copy_setting_info_proc,  &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL} }, //32ch check complete
  {"set_setup.camera.compatibility" ,{&websvr_set_camcompatibility_proc, &websvr_cate_cam_save_proc ,NULL,} },
  {"set_setup.camera.compatibility_button_cmd" ,{&websvr_set_camcompatibility_button_cmd_proc ,NULL,} }, //32ch check complete
  {"get_setup.camera.ptzpreset"   ,{&websvr_get_cam_ptzPreset_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc,  NULL,} },
  {"set_setup.camera.ptzpreset"   ,{&websvr_get_cam_ptzPreset_proc, &websvr_cate_cam_save_proc ,NULL,} },
  {"get_setup.camera.tamper"   ,{&websvr_get_cam_tamperdetection_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc,  NULL,} },
  {"set_setup.camera.tamper"   ,{&websvr_set_cam_tamperdetection_proc, &websvr_cate_cam_save_proc ,NULL,} },
  {"get_setup.display.osd"        ,{&websvr_get_osd_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc,  NULL,} },
  {"set_setup.display.osd"        ,{&websvr_set_osd_proc, &websvr_cate_disp_save_proc, NULL,} },
  {"get_setup.display.monitor"    ,{&websvr_get_monitor_proc,&websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc,  NULL,} },
  {"set_setup.display.monitor"    ,{&websvr_set_monitor_proc, &websvr_cate_disp_save_proc, NULL,} },
  {"get_setup.sound.audio"        ,{&websvr_get_sound_audio_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc,  NULL,} },
  {"set_setup.sound.audio"        ,{&websvr_set_sound_audio_proc, &websvr_cate_audio_save_proc, NULL,} },
  {"set_setup.system.datetime_sync" ,{&websvr_set_system_datetime_sync_proc, &websvr_cate_sys_save_proc, NULL,} },
  {"set_setup.system.datetime"    ,{&websvr_set_system_datetime_proc, &websvr_cate_sys_save_proc, NULL,} },
  {"get_setup.system.datetime"    ,{&websvr_get_system_datetime_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc,  NULL,} }, // 32ch check complete
  {"set_setup.system.changetime"  ,{&websvr_set_system_change_time_proc, NULL,} },
  {"set_setup.system.db_upload"   ,{&websvr_set_system_db_file_proc, NULL,} },
  {"get_setup.system.db_download" ,{&websvr_get_system_db_file_proc,NULL,} },
  {"set_setup.system.info_save"   ,{&websvr_set_system_info_save_proc, NULL,} },
  {"set_setup.system.info_load"   ,{&websvr_set_system_info_load_proc, NULL,} },
  {"set_setup.system.btn"         ,{&websvr_set_system_btn_proc,NULL,} },
  {"set_setup.system.restart"     ,{&websvr_set_system_restart_proc,NULL,} },
  {"get_setup.system.fwup.status"   ,{&websvr_set_system_nand_fw_rate_proc, NULL,} },
#ifdef WEB_FEAT_USE_NETWORK_FW_UPGRADE
  {"set_setup.system.verify_fw_url"   ,{&websvr_set_system_verify_fw_url_proc, NULL,} },
  {"set_setup.system.network_fw_update"   ,{&websvr_set_system_network_fw_update_proc, NULL,} },
#endif
#if defined(SAMSUNG)
  {"set_setup.system.manage"      ,{&websvr_set_system_manage_proc, &websvr_cate_sys_save_proc, NULL,} },
  {"get_setup.system.manage"      ,{&websvr_get_system_manage_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} }, //32ch check complete
  //{"set_setup.system.info"      ,{&websvr_set_system_info_proc, &websvr_cate_sys_save_proc, &websvr_set_usr_logout_proc, &websvr_cate_usr_save_proc, NULL,} },
  {"get_setup.system.info"        ,{&websvr_get_system_info_proc, &websvr_get_usr_logout_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
#else
  {"set_setup.system.man"         ,{&websvr_set_system_manage_proc, &websvr_cate_sys_save_proc, &websvr_cate_usr_save_proc, NULL,} },
  {"get_setup.system.man"         ,{&websvr_get_system_manage_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"get_setup.system.manage"      ,{&websvr_get_system_manage_proc, &websvr_get_system_info_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} }, //32ch check complete
  {"get_setup.system.info"        ,{&websvr_get_system_info_proc, &websvr_get_system_resolution_proc, &websvr_get_system_status_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
#endif
  {"set_setup.system.controldev"  ,{&websvr_set_system_controldev_proc, &websvr_cate_sys_save_proc, NULL,} },
  {"get_setup.system.controldev"  ,{&websvr_get_system_controldev_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"get_setup.system.health"      ,{&websvr_get_system_health_proc, NULL,} },  //32ch check complete
  {"get_setup.system.proc"        ,{&websvr_get_system_proc_proc, NULL,} },  //32ch check complete
  {"get_info.sysid.name"          ,{&websvr_get_sysname_info_proc, NULL,} },
#ifdef WEB_FEAT_USE_SYSTEM_SECURITY
  {"get_setup.system.security"    ,{&websvr_get_system_security_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"set_setup.system.security"    ,{&websvr_set_system_security_proc, &websvr_cate_sys_save_proc, &websvr_cate_usr_save_proc, NULL,} },
#endif
  {"get_setup.disk.info"          ,{&websvr_get_disk_info_proc,NULL,} },  //32ch check complete
  {"get_setup.disk.smart"         ,{&websvr_get_disk_smart_proc,NULL,} },  //32ch check complete
  {"get_setup.disk.smart_raw"     ,{&websvr_get_disk_smart_raw_proc,NULL,} },  //32ch check complete
  {"get_setup.storage.diskinfo"   ,{&websvr_get_storage_disk_information_proc, &websvr_get_storage_disk_operation_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"get_setup.storage.diskop"     ,{&websvr_get_storage_disk_operation_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc,  NULL,} },
  {"set_setup.storage.diskop"     ,{&websvr_set_storage_disk_operation_proc, &websvr_cate_storage_save_proc, NULL,} },
  {"get_setup.storage.smart"      ,{&websvr_get_storage_smart_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"set_setup.storage.btn"        ,{&websvr_set_storage_btn_proc, NULL,} },
  {"set_setup.event.alarm_output" ,{&websvr_set_event_alarm_output_proc, &websvr_cate_act_save_proc, NULL,} },
  {"get_setup.event.alarm_output" ,{&websvr_get_event_alarm_output_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"set_setup.event.noti"         ,{&websvr_set_event_notifi_proc, &websvr_cate_act_save_proc, NULL,} },
  {"get_setup.event.noti"         ,{&websvr_get_event_notifi_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
#ifdef WEB_FEAT_USE_FTP_SETTING
  {"test.event.ftp"               ,{&websvr_test_event_ftp_proc, NULL,} },
#endif
#ifdef WEB_FEAT_USE_SMS_SETTING
  {"test.event.sms"               ,{&websvr_test_event_sms_proc, NULL,} },
#endif

  {"get_setup.event.alarm_input"  ,{&websvr_get_event_alarm_input_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} }, // 32ch check complete
  {"set_setup.event.alarm_sensor" ,{&websvr_set_event_alarm_sensor_proc, &websvr_cate_act_save_proc, &websvr_cate_alarm_save_proc, NULL,} },
  {"get_setup.event.alarm_sensor" ,{&websvr_get_event_alarm_sensor_proc, &websvr_get_cam_ptzPreset_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"set_setup.event.motion"       ,{&websvr_set_event_motion_proc, &websvr_cate_act_save_proc, NULL,} },
  {"get_setup.event.motion"       ,{&websvr_get_event_motion_proc, &websvr_get_cam_ptzPreset_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"set_setup.event.vloss"        ,{&websvr_set_event_vloss_proc, &websvr_cate_act_save_proc, NULL,} },
  {"get_setup.event.vloss"        ,{&websvr_get_event_vloss_proc, &websvr_get_cam_ptzPreset_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc,  NULL,} },
  {"set_setup.event.vca"          ,{&websvr_set_event_vca_proc, &websvr_cate_act_save_proc, NULL,} },
  {"get_setup.event.vca"          ,{&websvr_get_event_vca_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"set_setup.event.tamper"       ,{&websvr_set_event_tamper_proc, &websvr_cate_act_save_proc, NULL,} },
  {"get_setup.event.tamper"       ,{&websvr_get_event_tamper_proc, &websvr_get_cam_ptzPreset_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"set_setup.event.system"       ,{&websvr_set_event_system_proc, &websvr_cate_act_save_proc, NULL,} },
  {"get_setup.event.system"       ,{&websvr_get_event_system_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc,  NULL,} },
  {"get_setup.usr.usrmanage"      ,{&websvr_get_usr_manage_proc, &websvr_get_usr_login_info_proc, &websvr_get_usr_auth_proc, NULL,} }, // 32ch check complete
  {"set_setup.usr.usrauthority"   ,{&websvr_set_usr_auth_proc, &websvr_cate_usr_save_proc, NULL,} },
  {"get_setup.usr.usrauthority"   ,{&websvr_get_usr_auth_proc, &websvr_get_usr_login_info_proc , NULL,} }, // 32ch check complete
  {"set_setup.usr.change_password",{&websvr_set_usr_change_password_proc, &websvr_cate_usr_save_proc, NULL,} },
  {"get_setup.usr.admin_password", {&websvr_get_usr_admin_password_proc, NULL,} },
  {"set_setup.usr.logout"         ,{&websvr_set_usr_logout_proc, &websvr_cate_usr_save_proc, NULL,} },
  {"get_setup.usr.logout"         ,{&websvr_get_usr_logout_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc,NULL,} },
  {"set_setup.network.ipsetup"    ,{&websvr_set_net_ipsetup_proc, &websvr_cate_net_save_proc, NULL,} },
  {"get_setup.network.ipsetup"    ,{&websvr_get_net_ipsetup_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} }, // 32ch check complete
//{"set_setup.network.btn"        ,{&websvr_set_net_button_proc, NULL,} },
  {"set_setup.network.email"      ,{&websvr_set_net_email_proc, &websvr_cate_net_save_proc, NULL,} },
  {"get_setup.network.email"      ,{&websvr_get_net_email_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"set_setup.network.testemail"  ,{&websvr_set_net_email_test_proc, NULL,} },
  {"set_setup.network.security"   ,{&websvr_set_net_security_proc, &websvr_cate_net_save_proc, NULL,} },
  {"get_setup.network.security"   ,{&websvr_get_net_security_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc,NULL,} },
  {"set_setup.network.ddns"       ,{&websvr_set_net_ddns_proc, &websvr_cate_net_save_proc, NULL,} },
  {"get_setup.network.ddns"       ,{&websvr_get_net_ddns_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
  {"set_setup.network.ddns_status" ,{&websvr_set_net_ddns_status_proc, NULL,} },

  {"set_setup.network.snmp"   ,{&websvr_set_net_snmp_proc, &websvr_cate_net_save_proc, NULL,} },
  {"get_setup.network.snmp"   ,{&websvr_get_net_snmp_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc,NULL,} },

  {"set_setup.network.snmp_setting"   ,{&websvr_set_net_snmp_proc, &websvr_cate_net_save_proc, NULL,} },
  {"get_setup.network.snmp_setting"   ,{&websvr_get_net_snmp_proc, NULL,} },

  {"set_setup.network.nac.cert.upload"  ,{&websvr_set_net_nac_cert_upload_proc, &websvr_cate_net_save_proc, NULL,} },
  {"set_setup.network.nac.cert.delete"  ,{&websvr_set_net_nac_cert_delete_proc, &websvr_cate_net_save_proc, NULL,} },
  {"set_setup.network.nac.cert.cancel"  ,{&websvr_set_net_nac_cert_cancel_proc, &websvr_cate_net_save_proc, NULL,} },
  {"get_setup.network.nac.cert.info"  ,{&websvr_get_net_nac_cert_info_proc, NULL,} },
  {"set_setup.network.nac"   ,{&websvr_set_net_nac_proc, &websvr_cate_net_save_proc, NULL,} },
  {"get_setup.network.nac"   ,{&websvr_get_net_nac_proc, NULL,} },

  {"get_setup.network.ddns_status" , {&websvr_get_net_ddns_proc, NULL,}},
  {"set_setup.record.operation"   ,{&websvr_set_rec_operation_proc, &websvr_cate_rec_save_proc, NULL,} },
  {"get_setup.record.operation"   ,{&websvr_get_rec_operation_proc, &websvr_get_cam_profile_proc, &websvr_get_usr_login_info_proc, &websvr_get_covert_proc, &websvr_get_usr_auth_proc, &websvr_get_video_status_proc, NULL,} },
  {"set_setup.record.panic"       ,{&websvr_set_rec_panic_proc, &websvr_cate_rec_save_proc, NULL,} },
  {"get_setup.record.panic"       ,{&websvr_get_rec_panic_proc, &websvr_get_cam_profile_proc, &websvr_get_usr_login_info_proc, &websvr_get_covert_proc, &websvr_get_usr_auth_proc, &websvr_get_video_status_proc, NULL,} },
  {"set_setup.record.alarm_weekly" ,{&websvr_set_rec_alarm_weekly_proc, &websvr_cate_rec_save_proc, NULL,} },
  {"set_setup.record.alarm_day"   ,{&websvr_set_rec_alarm_day_proc, &websvr_cate_rec_save_proc, NULL,} },
  {"get_setup.record.alarm"       ,{&websvr_get_rec_alarm_proc, &websvr_get_cam_profile_proc, &websvr_get_usr_login_info_proc, &websvr_get_covert_proc, &websvr_get_usr_auth_proc, &websvr_get_video_status_proc, NULL,} },
  {"set_setup.record.alarm_actweekly" ,{&websvr_set_rec_alarm_actweekly_proc, &websvr_cate_rec_save_proc, NULL,} },
  {"set_setup.record.alarm_actday",{&websvr_set_rec_alarm_actday_proc, &websvr_cate_rec_save_proc, NULL,} },
  {"get_setup.record.alarm_act"   ,{&websvr_get_rec_alarm_act_proc, &websvr_get_cam_profile_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, &websvr_get_video_status_proc, NULL,} },
  {"set_setup.record.continuous_weekly" ,{&websvr_set_rec_continuous_weekly_proc, &websvr_cate_rec_save_proc, NULL,} },
  {"set_setup.record.continuous_day" ,{&websvr_set_rec_continuous_day_proc, &websvr_cate_rec_save_proc, NULL,} },
  {"get_setup.record.continuous"  ,{&websvr_get_rec_continuous_proc, &websvr_get_cam_profile_proc, &websvr_get_usr_login_info_proc, &websvr_get_covert_proc ,&websvr_get_usr_auth_proc, &websvr_get_video_status_proc, NULL,} },
  {"set_setup.record.motion_weekly" ,{&websvr_set_rec_motion_weekly_proc, &websvr_cate_rec_save_proc, NULL,} },
  {"set_setup.record.motion_day"  ,{&websvr_set_rec_motion_day_proc, &websvr_cate_rec_save_proc, NULL,} },
  {"get_setup.record.motion"      ,{&websvr_get_rec_motion_proc, &websvr_get_cam_profile_proc, &websvr_get_usr_login_info_proc, &websvr_get_covert_proc, &websvr_get_usr_auth_proc, &websvr_get_video_status_proc, NULL,} },
#if 0
  {"set_setup.record.motion_actweekly" ,{&websvr_set_rec_motion_actweekly_proc, &websvr_cate_rec_save_proc, NULL,} },
  {"set_setup.record.motion_actday" ,{&websvr_set_rec_motion_actday_proc, &websvr_cate_rec_save_proc, NULL,} },
  {"get_setup.record.motion_act"  ,{&websvr_get_rec_motion_act_proc, &websvr_get_camtitle_proc,  &websvr_get_cam_profile_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} },
#endif
#ifdef WEB_FEAT_USE_RECSETUP_AUDIOMAPPING
  {"set_setup.record.audio_mapping" ,{&websvr_set_rec_audio_mapping_proc, &websvr_cate_rec_save_proc, NULL,} },
  {"get_setup.record.audio_mapping" ,{&websvr_get_rec_audio_mapping_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, &websvr_get_covert_proc, &websvr_get_video_status_proc,NULL,} },
#endif
  {"set_setup.record.net_streaming" ,{&websvr_set_rec_net_streaming_proc, &websvr_cate_rec_save_proc, NULL,} },
  {"get_setup.record.net_streaming" ,{&websvr_get_rec_net_streaming_proc, &websvr_get_cam_profile_proc, &websvr_get_usr_login_info_proc, &websvr_get_covert_proc, &websvr_get_usr_auth_proc, &websvr_get_video_status_proc, NULL,} },

  {"set_search.search.searchsetting_searchbyevent" ,{&websvr_set_search_searchbyevent_proc, NULL,} },  // 32ch check complete
  {"set_search.search.searchsetting_searchbytime" ,{&websvr_set_search_searchbytime_proc, NULL,} },  // 32ch check complete
  {"get_search.search.searchsetting_searchbyevent_dst" ,{&websvr_get_search_searchbyevent_dst_proc, NULL,} }, // 32ch check complete
  {"get_search.search.searchsetting_searchbytextsearch" , {&websvr_get_search_searchbyevent_proc, NULL,} }, // 32ch check complete
  {"get_search.search.searchsetting_searchbytextsearch_dst" ,{&websvr_get_search_searchbyevent_dst_proc, NULL,} }, // 32ch check complete
  {"get_search.search.searchsetting_searchbytextsearch" ,{&websvr_get_search_searchbyevent_proc, &websvr_get_dmva_supported_proc, NULL,} }, // 32ch check complete
#if DVR_TYPE == DVR_TYPE_NVR || WEB_MODEL_TYPE == UTM2G || WEB_MODEL_TYPE == ATM || WEB_MODEL_TYPE == ANF || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ATM4G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ANF4G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_UTM4G
  {"set_search.search.searchsetting_searchbytextsearch" ,{&websvr_get_search_searchbytextsearch_proc, NULL,} }, // 32ch check complete
#endif

#if DVR_TYPE == DVR_TYPE_DVR
  {"get_search.search.searchsetting_searchbytime" ,{&websvr_get_search_searchbytime_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc, NULL,} }, // 32ch check complete
  {"get_search.search.searchsetting_searchbyevent" ,{&websvr_get_search_searchbyevent_proc, NULL,} }, // 32ch check complete
  {"get_info.verinfo.info"        ,{&websvr_get_usr_login_info_proc, &websvr_get_usr_auth_proc, NULL,} },  // 32ch check complete
#else
  {"get_search.search.searchsetting_searchbytime" ,{&websvr_get_search_searchbytime_proc, &websvr_get_usr_login_info_proc ,&websvr_get_usr_auth_proc,&websvr_get_dmva_supported_proc, NULL,} }, // 32ch check complete
  {"get_search.search.searchsetting_searchbyevent" ,{&websvr_get_search_searchbyevent_proc,&websvr_get_dmva_supported_proc, NULL,} }, // 32ch check complete

  // {"get_setup.ai", {&websvr_get_setup_ai_proc, NULL,}},
  {"get_search.search.event.va", {&websvr_get_search_event_va_proc, NULL,}}, // 32ch check complete
  {"get_search.search.event.ai", {&websvr_get_search_event_ai_proc, NULL,}}, // 32ch check complete
  {"get_search.search.event_group", {&websvr_get_search_ai_group_proc, NULL,}}, // 32ch check complete
  {"get_search.search.event.list", {&websvr_get_search_ai_event_list_proc, NULL,}}, // 32ch check complete
  {"get_search.search.searchbyai", {&websvr_get_search_searchbyai_proc, NULL,}}, // 32ch check complete
  {"get_search.search.ai", {&websvr_get_search_ai_proc, NULL,}}, 
  
  {"get_info.verinfo.info"        ,{&websvr_get_usr_login_info_proc, &websvr_get_usr_auth_proc, &websvr_get_dmva_supported_proc, NULL,} },
#endif
  /* using in new framework */
  {"get_info.logininfo"           ,{&websvr_get_usr_login_info_proc,NULL,} }, // 32ch check complete
  {"get_info.authinfo"            ,{&websvr_get_usr_auth_proc,  NULL,} },
  /* //using in new framework */

#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
  {"get_info.scm.msg", {&websvr_get_scm_msg_proc, NULL, } },
#endif
  {"get_info.login.passwd"        ,{&websvr_get_login_passwd_proc, &websvr_get_user_covert_proc, &websvr_get_system_macaddress_proc, NULL,} },
  {"get_info.mac.address"		,{&websvr_get_system_macaddress_proc, NULL} },
  {"get_info.user.covert"        ,{&websvr_get_user_covert_proc, NULL,} },
  {"get_info.display.sequence"         ,{&websvr_get_disp_sequence_proc, NULL}},
  {"get_setup.system.datetime_tzinfo" ,{&websvr_get_system_datetime_tzinfo_proc, NULL,} }, // 32ch check complete
  {"get_json.system.datetime_tzinfo" , {&websvr_get_json_system_datetime_tzinfo_proc, NULL,} },
  {"get_log.smart" , {&websvr_get_log, NULL,} },
  {"get_log.nand"  , {&websvr_get_log, NULL,} },
  {"get_log.proc"  ,    {&websvr_get_log, NULL,} },
  {"get_log.sysdb"  ,   {&websvr_get_log, NULL,} },
  {"html.out"  ,   {&websvr_get_html_out, NULL,} },
  {"get_info.ipexpress.info" , {&websvr_get_system_macaddress_proc, &websvr_get_ipexpress_proc, NULL}},
#if DVR_TYPE == DVR_TYPE_NVR
  {"set_system.board.reboot", {&websvr_set_system_reboot_proc, NULL}},
  {"get_cam.poe.control", {&websvr_get_cam_poe_control_proc, NULL}},
  {"set_cam.poe.control", {&websvr_set_cam_poe_control_proc, NULL}},
  {"get_ptz.auxiliary.support"  ,   {&websvr_get_auxiliary_support_proc, NULL,} },
  {"get_ptz.auxiliary.search"  ,   {&websvr_get_auxiliary_cmd_search_proc, NULL,} },
  {"get_ptz.auxiliary.send"  ,   {&websvr_set_auxiliary_cmd_send_proc, &websvr_get_usr_login_info_proc, NULL,} },
#endif
  {"get_capability"  ,   {&websvr_get_capability_proc, NULL,} },
#if WEB_SUPPORT_AI == 1
  {"get_search.search.dva", {&websvr_set_search_dva_proc, NULL,}}, // 32ch check complete
  // license key
  {"get_setup.system.license", {&websvr_get_setup_system_license_proc, NULL,}}, // 32ch check complete
  {"get_setup.system.license.cam", {&websvr_get_setup_system_license_cam_proc, NULL,}}, // 32ch check complete
  {"set_setup.system.license", {&websvr_set_setup_system_license_proc, &websvr_cate_sys_save_proc, NULL,}}, // 32ch check complete
#endif

  {"set_setup.event.log", {&websvr_set_event_log_proc, NULL,}},
  {"set_setup.alarm.input.trigger", {&websvr_set_alarm_input_trigger_proc, NULL,}},
  {"get_setup.record.alarm.status", {&websvr_get_alarm_recording_status_proc, NULL,}},
  {"set_setup.record.alarm.trigger", {&websvr_set_alarm_recording_trigger_proc, NULL,}},
  {"get_setup.record.panic.status", {&websvr_get_panic_recording_status_proc, NULL,}},
  {"set_setup.record.panic.trigger", {&websvr_set_panic_recording_trigger_proc, NULL,}},

  {"set_event.event_noti", {&websvr_set_ai_image_noti_proc, NULL,}},
  {"get_setup.ai.ext_rule", {&websvr_get_setup_ai_ext_rule_proc, NULL,}},
  {"get_setup.direct.configure", {&websvr_get_setup_direct_configure_proc, NULL,}},
  {"set_setup.direct.configure", {&websvr_set_setup_direct_configure_proc, NULL,}},
  {NULL,}

};
///////////////////////////////////////////////////////////////////////////////////////////////

static WEBSVR_FIELD*  _websvr_table_search(WEBSVR_FIELD *field, const gchar *keyname);
static gint           _websvr_process(WEBSVR_INFO *info, WEBSVR_CMD *cmd);
static void           _websvr_web_input_method_check(WEBSVR_INFO *info, WEBSVR_FIELD *field);
static void           _websvr_web_input_optional_check(WEBSVR_INFO *info, WEBSVR_FIELD *field);
static void           _websvr_web_input_data_check(WEBSVR_INFO *info, WEBSVR_FIELD *field);
static void           _websvr_web_input_format_check(WEBSVR_INFO *info, WEBSVR_FIELD *field);
static void           _websvr_web_data_check(WEBSVR_INFO *info, WEBSVR_FIELD *field);
static gint           _websvr_web_get_data(WEBSVR_INFO *info, WEBSVR_CMD *cmd);
static gint           _websvr_get_method(WEBSVR_INFO *info);
static gboolean       _websvr_web_cmd_search(WEBSVR_INFO *info, WEBSVR_CMD *cmd);
static gint           _websvr_web_find_cmd(WEBSVR_INFO *info, WEBSVR_CMD *cmd);
static gint           _websvr_web_input(WEBSVR_INFO *info, WEBSVR_CMD *cmd);
static gint           _websvr_send(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet);
static gint           _websvr_recv(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet);
static void           _websvr_info_init(WEBSVR_INFO *info);
static void           _websvr_cmd_init(WEBSVR_CMD *cmd);
static void           _websvr_packet_init(WEBSVR_PACKET *packet);
static void           _websvr_select_init (WEBSVR_INFO *info);
static void           _websvr_close_socket(WEBSVR_INFO *info);
static int            _websvr_sock_connect(WEBSVR_INFO *info);
static int            _websvr_network_connect (WEBSVR_INFO *info);
static int            _websvr_network (WEBSVR_INFO *info);

  static void
prvStTimeSubtractHMS(struct tm *stTime, gint hour, gint min, gint sec) {
  gint day=0;

  if(stTime == NULL)	return;

  if (sec) {
    if(stTime->tm_sec >= sec) {
      stTime->tm_sec -= sec;
    } else {
      stTime->tm_sec -= (sec-60);
      min++;
    }
  }

  if (min) {
    if(stTime->tm_min >= min) {
      stTime->tm_min -= min;
    } else {
      stTime->tm_min -= (min-60);
      hour++;
    }
  }

  if (hour) {
    if(stTime->tm_hour >= hour) {
      stTime->tm_hour -= hour;
    } else {
      stTime->tm_hour -= (hour-24);
      day++;
    }
  }

  if (day) {
    GDate *date = NULL;

    date = g_date_new();

    g_date_set_dmy(date, stTime->tm_mday, stTime->tm_mon+1, stTime->tm_year+1900);

    g_date_subtract_days(date, day);

    stTime->tm_year = g_date_get_year(date) - 1900;
    stTime->tm_mon = g_date_get_month(date) - 1;
    stTime->tm_mday = g_date_get_day(date);

    g_date_free(date);
    date = NULL;
  }
}

  void
websvr_get_localtime(const time_t *ttime, const gint dst, struct tm *stTime) {
  //	static struct tm stTime;
  gint db_isdst;

  localtime_r(ttime, stTime);
  //	stTime = *websvr_localtime_r(ttime);
  if(stTime->tm_isdst) {
    struct tm stTime_temp;
    time_t ttime_temp = 0;
    time_t real_time = 0;

    db_isdst = dst;

    if(!db_isdst) {
      time_t time_gab=0;
      gint hour=0, min=0, sec=0, temp=0;

      ttime_temp = *ttime;
      stTime_temp = *stTime;

      stTime_temp.tm_isdst = 0;

      real_time = mktime(&stTime_temp);

      time_gab = real_time - ttime_temp;

      hour = time_gab / 3600;
      temp = time_gab % 3600;

      if(temp) {
        min = temp / 60;
        temp %= 60;

        sec = temp;
      }

      prvStTimeSubtractHMS(stTime, hour, min, sec);
      stTime->tm_isdst = 0;
    }
  }
}


/**
 * Encode string as URL encoded string
 *
 * @param str		a pointer of source string
 *
 * @return	a malloced string pointer of URL encoded string in case of successful, otherwise returns NULL
 *
 * @code
 * char encstr = qEncodeUrl("hello 'qDecoder' world");
 * if(encstr != NULL) free(encstr);
 * @endcode
 */
  static char*
_websvr_qEncodeUrl(const char *str) {
  char *encstr, buf[2+1];
  unsigned char c;
  int i, j;

  if (str == NULL) return NULL;
  if ((encstr = (char *)malloc((strlen(str) * 3) + 1)) == NULL) return NULL;

  for (i = j = 0; str[i]; i++) {
    c = (unsigned char)str[i];
    if ((c >= '0') && (c <= '9')) encstr[j++] = c;
    else if ((c >= 'A') && (c <= 'Z')) encstr[j++] = c;
    else if ((c >= 'a') && (c <= 'z')) encstr[j++] = c;
    else if ((c == '@') || (c == '.') || (c == '/') || (c == '\\')
        || (c == '-') || (c == '_') || (c == ':') ) encstr[j++] = c;
    else {
      sprintf(buf, "%02x", c);
      encstr[j++] = '%';
      encstr[j++] = buf[0];
      encstr[j++] = buf[1];
    }
  }
  encstr[j] = '\0';

  return encstr;
}

////////////////////////////////////////////////////////////////////////////////
////////////result print////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

static GString *err_strbuf = NULL;
static GString *ret_strbuf = NULL;

typedef enum _WEBSVR_OUTPUT_MODE_E {
  WEBSVR_OUTPUT_WEBRA = 0,
  WEBSVR_OUTPUT_API = 1,
  WEBSVR_OUTPUT_XML = 2,
  WEBSVR_OUTPUT_JSON = 3
}WEBSVR_OUTPUT_MODE_E;

static int _output_mode = WEBSVR_OUTPUT_WEBRA;
static int _output_debug = 0;
static int _output_ret = 0;
int _output_mjpeg_header = 0;

  void
websvr_print_field(const char* key, int idx, const char* val, ...) {
  if ( ret_strbuf == NULL ) {
    ret_strbuf = g_string_sized_new(1024);
  }
  g_assert(ret_strbuf);

  if(	_output_mode == WEBSVR_OUTPUT_WEBRA )
    g_string_append_c(ret_strbuf, '&');

  if( idx == -1)
    g_string_append_printf(ret_strbuf, key);
  else
    g_string_append_printf(ret_strbuf, key, idx);

  g_string_append_c(ret_strbuf, '=');

  {
    va_list ap;
    int ret = 0;
    char tmp_buf[8192];

    va_start(ap, val);
    ret = vsnprintf(tmp_buf, sizeof(tmp_buf)-1 , val, ap);
    va_end(ap);

    if(ret > 0 ) {
      char *encstr = _websvr_qEncodeUrl( tmp_buf);
      gint len = 0;

      if(encstr != NULL) {
        len = strlen(encstr);
        if( len > 0 )
          g_string_append_len( ret_strbuf, encstr, len );

        free(encstr);
      }
    }
  }

  if( _output_mode == WEBSVR_OUTPUT_API ) {
    g_string_append_len( ret_strbuf, "\r\n", 2);
  }
}


char * _output_ret_str[] = {
  "WEBSVR_ERR_RET_SUCCESS",  //			= 0

  "WEBSVR_ERR_RET_SOCKET",  // 			= 1,
  "WEBSVR_ERR_RET_INTERNAL",  //			= 2,
  "WEBSVR_ERR_RET_PARAMETER",  //			= 3,
#if 0
  //	"WEBSVR_ERR_RET_SEND",  //				= 4,
  //	"WEBSVR_ERR_RET_RECV",  //				= 5,
#endif
  "WEBSVR_ERR_RET_AUTH" //				= 6,
};

  char*
_get_output_ret_str(int ret) {
  if( ret>=0 && ret <= WEBSVR_ERR_RET_AUTH )
    return _output_ret_str[_output_ret];
  else if(ret == WEBSVR_ERR_RET_NOT_DISPLAY_LIVE)
  	return "WEBSVR_ERR_RET_NOT_DISPLAY_LIVE";
  else
    return "WEBSVR_ERR_RET_UNKNOWN";
}

  void
websvr_print_handler(const char* Message, ...) {
  char tmpbuf[1024*64];

  va_list ap;
  va_start(ap, Message);

  if (Message == NULL) {
    if( _output_mode == WEBSVR_OUTPUT_API ) {
      char buff[1024];
      snprintf(buff, sizeof(buff),
          "return_code=0x%08x\r\nreturn_message=%s\r\n",
          _output_ret, _get_output_ret_str(_output_ret) );

      fputs( buff, stdout);

    } else if( _output_mode == WEBSVR_OUTPUT_JSON ) {

    }

    if (ret_strbuf != NULL) {
      fputs( ret_strbuf->str, stdout);
      g_string_free(ret_strbuf, TRUE);
      ret_strbuf = NULL;
    }
  } else if (!strncmp(Message, "release", 7)) {
    if ( ret_strbuf != NULL) {
      g_string_free(ret_strbuf, TRUE);
      ret_strbuf = NULL;
    }
  } else {
    if ( ret_strbuf == NULL ) {
      ret_strbuf = g_string_sized_new(1024);
    }
    g_assert(ret_strbuf);

    vsnprintf(tmpbuf, sizeof(tmpbuf) ,Message, ap);
    g_string_append(ret_strbuf, tmpbuf);
  }
  va_end(ap);
}

////////////////////////////////////////////////////////////////////////////////
////////////error print/////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
  void
websvr_err_handler(const char* errMessage, ...) {
  char tmpbuf[1024*64];
  int ret;

  va_list ap;
  va_start(ap, errMessage);

  if (errMessage == NULL) {
    if( _output_debug ) {
#ifdef _WEBDEBUG
      if( _output_mode == WEBSVR_OUTPUT_WEBRA )
        fputs( "&debug=", stdout);
      else		// FIXME    if XML
        fputs( "debug=", stdout);

      if ( err_strbuf != NULL) {
        fputs( err_strbuf->str, stdout);

      }
      //fputs( "\r\n\r\n", stdout);
      fflush(stdout);
#endif
    }

    if ( err_strbuf != NULL) {
      g_string_free(err_strbuf, TRUE);
      err_strbuf = NULL;
    }
  } else if (!strncmp(errMessage, "release", 7)) {
    if ( err_strbuf != NULL) {
      g_string_free(err_strbuf, TRUE);
      err_strbuf = NULL;
    }
  } else {
    if ( err_strbuf == NULL ) {
      err_strbuf = g_string_sized_new(1024);
    }

    ret = vsnprintf(tmpbuf, sizeof(tmpbuf) ,errMessage, ap);
    if (ret < 0){

    }else{
      g_string_append(err_strbuf, tmpbuf);
      g_string_append_len(err_strbuf, "<br>", 4);
    }
  }

  va_end(ap);

}


////////////////////////////////////////////////////////////////////////////////
/* Search																	  */
////////////////////////////////////////////////////////////////////////////////
  static WEBSVR_FIELD*
_websvr_table_search(WEBSVR_FIELD *field, const gchar *keyname) {
  int fidx = 0;

  if ( field == NULL ) {
    websvr_err_handler("%s field == NULL", __FUNCTION__);
    return NULL;
  }

  if ( keyname == NULL ) {
    websvr_err_handler("%s keyname == NULL", __FUNCTION__);
    return NULL;
  }

  for (fidx = 0; field[fidx].name != NULL; ++fidx) {
    if ( !strncmp( field[fidx].name, keyname, 32 ) ) {
      return &(field[fidx]);
    }
  }

  websvr_err_handler("%s keyname[%s] not found!", __FUNCTION__, keyname);
  return NULL;

}

  gint
websvr_get_int(WEBSVR_FIELD *field, const gchar *keyname) {
  WEBSVR_FIELD *field_idx = NULL;

  field_idx = _websvr_table_search(field, keyname);

  if (field_idx != NULL) {
    if( G_VALUE_HOLDS_UINT(&field_idx->gValue) || G_VALUE_HOLDS_INT(&field_idx->gValue) ) {
      return g_value_get_uint(&field_idx->gValue);
    }
  }

  websvr_err_handler("%s key[%s] not found", __FUNCTION__, keyname);
  return 0;
}

  gchar*
websvr_get_str(WEBSVR_FIELD *field, const gchar *keyname) {

  WEBSVR_FIELD *field_idx = NULL;

  field_idx = _websvr_table_search(field, keyname);

  if (field_idx != NULL) {
    if( G_VALUE_HOLDS_STRING(&field_idx->gValue) ) {
      websvr_err_handler("%s keyname[%s] gValue[%s]", __FUNCTION__, keyname, g_value_get_string(&field_idx->gValue));
      return g_value_get_string(&field_idx->gValue);
    } else {
      return "";
    }
  }

  websvr_err_handler("%s key[%s] not found", __FUNCTION__, keyname);
  return NULL;

}
////////////////////////////////////////////////////////////////////////////////
/* Process																	  */
////////////////////////////////////////////////////////////////////////////////
  static gint
_websvr_process(WEBSVR_INFO *info, WEBSVR_CMD *cmd) {
  WEBSVR_PROC *proto				= NULL;
  WEBSVR_PROC_FUNC_PTR	func_ptr	= NULL;
  WEBSVR_PACKET	packet;
  //WEBSVR_PACKET_JPG    packet_jpg;
  gint idx;

  websvr_err_handler("%s IN ", __FUNCTION__);

  ////////// Simple Login ///////////////////
  if( getenv("AUTH_TYPE") == NULL ) {
    websvr_err_handler("%s Simple LOGIN ", __FUNCTION__);
    gint cmdSpec = 0;

    _websvr_packet_init(&packet);

    proto = &websvr_login_proc;

    //if( simple_login_usrid == NULL || strlen(simple_login_usrid) == 0
    //    || simple_login_passwd == NULL || strlen(simple_login_passwd) == 0 ) {
    {
      if( info->req_get != NULL ) {
        simple_login_usrid = info->req_get->getstr(info->req_get, "usrid", FALSE);
        simple_login_passwd = info->req_get->getstr(info->req_get, "passwd", FALSE);
      }
    }

    // Check Cookie
    if( simple_login_usrid == NULL || strlen(simple_login_usrid) == 0
        || simple_login_passwd == NULL || strlen(simple_login_passwd) == 0 ) {
      if( info->req_cookie != NULL ) {
        simple_login_usrid = info->req_cookie->getstr(info->req_cookie, "usrid", FALSE);
        simple_login_passwd = info->req_cookie->getstr(info->req_cookie, "passwd", FALSE);
      }
    }

    if( simple_login_usrid == NULL || strlen(simple_login_usrid) == 0
        || simple_login_passwd == NULL || strlen(simple_login_passwd) == 0 ) {
      return WEBSVR_ERR_RET_AUTH;
    }

    setenv("REMOTE_USER", simple_login_usrid, 1);

    func_ptr = proto->func_make;
    if ( func_ptr != NULL ) {
      if (func_ptr(info, proto->field, &packet) != WEBSVR_ERR_RET_SUCCESS ) {
        websvr_err_handler("%s simple_login func_make() fail!", __FUNCTION__);
	    return WEBSVR_ERR_RET_INTERNAL;
      }
    }

    if(proto->func_send)
      func_ptr = proto->func_send;
    else
      func_ptr = _websvr_send;

    if (func_ptr(info, proto->field, &packet) != WEBSVR_ERR_RET_SUCCESS ) {
      websvr_err_handler("%s simple_login func_send() fail!", __FUNCTION__);
      return WEBSVR_ERR_RET_SEND;
    }

    cmdSpec = packet.header.code;
    _websvr_packet_init(&packet);
    packet.header.code = cmdSpec;

    if(proto->func_receive)
      func_ptr = proto->func_receive;
    else
      func_ptr = _websvr_recv;

    if (func_ptr(info, proto->field, &packet) != WEBSVR_ERR_RET_SUCCESS ) {
      websvr_err_handler("%s simple_login func_receive() fail!", __FUNCTION__);
      return WEBSVR_ERR_RET_RECV;
    }

    func_ptr = proto->func_output;
    if ( func_ptr != NULL ) {
      gint ret;

      ret = func_ptr(info, proto->field, &packet);

      if( ret != WEBSVR_ERR_RET_SUCCESS )
      {
        websvr_err_handler("%s simple login output() fail!", __FUNCTION__);
		if(ret == WEBSVR_ERR_RET_PARAMETER)
			return WEBSVR_ERR_RET_PARAMETER;
		else if(ret == WEBSVR_ERR_RET_NOT_DISPLAY_LIVE)
			return WEBSVR_ERR_RET_NOT_DISPLAY_LIVE;
		else
	        return WEBSVR_ERR_RET_INTERNAL;
      }
    }
    if ( packet.header.code == WEBSVR_FIELD_AUTH_FAIL ) {
      return WEBSVR_ERR_RET_AUTH;
    }
  }
  ///////////////////////////////////////////

  for ( idx = 0; cmd->proc[idx] != NULL; idx++ ) {
    gint cmdSpec = 0;

    _websvr_packet_init(&packet);

    proto = cmd->proc[idx];

    func_ptr = proto->func_make;
    if ( func_ptr != NULL ) {
      if (func_ptr(info, proto->field, &packet) != WEBSVR_ERR_RET_SUCCESS ) {
        websvr_err_handler("%s func_make() fail!", __FUNCTION__);
		return WEBSVR_ERR_RET_INTERNAL;
      }
    }

    if(proto->func_send)
      func_ptr = proto->func_send;
    else
      func_ptr = _websvr_send;

    if (func_ptr(info, proto->field, &packet) != WEBSVR_ERR_RET_SUCCESS ) {
      websvr_err_handler("%s func_send() fail!", __FUNCTION__);
      return WEBSVR_ERR_RET_SEND;
    }

    cmdSpec = packet.header.code;
    _websvr_packet_init(&packet);
    packet.header.code = cmdSpec;

    if(proto->func_receive)
      func_ptr = proto->func_receive;
    else
      func_ptr = _websvr_recv;

    if (func_ptr(info, proto->field, &packet) != WEBSVR_ERR_RET_SUCCESS ) {
      websvr_err_handler("%s func_receive() fail!", __FUNCTION__);
      return WEBSVR_ERR_RET_RECV;
    }

    if ( packet.header.code == WEBSVR_FIELD_AUTH_FAIL ) {
      return WEBSVR_ERR_RET_AUTH;
    }

    if ( packet.header.code == WEBSVR_FIELD_SETUP_SAVE_FAIL ) {
      return WEBSVR_ERR_RET_SETUP_SAVE;
    }

    if ( packet.header.code == WEBSVR_FIELD_ARCH_SAVE_FAIL ) {
      return WEBSVR_ERR_RET_ARCH_SAVE;
    }

    if ( packet.header.code == WEBSVR_FIELD_NOT_LIVE_SAVE_FAIL ) {
      return WEBSVR_ERR_RET_NOT_LIVE_SAVE;
    }

    if ( packet.header.code == WEBSVR_FIELD_CHECK_PASSWORD_FAIL ) {
      return WEBSVR_ERR_RET_CHECK_PASSWORD;
    }

    if ( packet.header.code == WEBSVR_FIELD_CHECK_INIT_PASSWORD_FAIL ) {
      return WEBSVR_ERR_RET_NOT_INITIALIZED_PASSWORD;
    }

    if ( packet.header.code == WEBSVR_FIELD_DEVICE_NOT_READY_FAIL ) {
      return WEBSVR_ERR_RET_NOT_DISPLAY_LIVE;
    }

    func_ptr = proto->func_output;
    if ( func_ptr != NULL ) {
      gint ret;

      ret = func_ptr(info, proto->field, &packet);

      if( ret == WEBSVR_ERR_RET_SUCCESS_MJPG
          || ret == WEBSVR_ERR_RET_STOP_MJPG )
        return ret;

      if( ret == WEBSVR_ERR_RET_SUCCESS_JPG
          || ret == WEBSVR_ERR_RET_SUCCESS_HTMLOUT )
        return ret;

      if(ret == WEBSVR_ERR_RET_SUCCESS_VAXML )
        return ret;

      if( ret != WEBSVR_ERR_RET_SUCCESS )
      {
        websvr_err_handler("%s output() fail!", __FUNCTION__);
		if(ret == WEBSVR_ERR_RET_PARAMETER)
			return WEBSVR_ERR_RET_PARAMETER;
		else if(ret == WEBSVR_ERR_RET_NOT_DISPLAY_LIVE)
			return WEBSVR_ERR_RET_NOT_DISPLAY_LIVE;
		else
	        return WEBSVR_ERR_RET_INTERNAL;
      }
    }
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

////////////////////////////////////////////////////////////////////////////////
/* HTML data receive														  */
////////////////////////////////////////////////////////////////////////////////
  static void
_websvr_web_input_method_check(WEBSVR_INFO *info, WEBSVR_FIELD *field) {

  if (field->method == WEBSVR_CHK_GET ) {
    if ( info->req_get ) {
      field->qentry = qEntry();
      field->qentry->putstr(field->qentry, field->name,
          info->req_get->getstr(info->req_get, field->name, FALSE),  TRUE);
    }
    return;
  }

#if 1
  else if (field->method == WEBSVR_CHK_POST) {
    if ( info->req_post ){
      field->qentry = qEntry();
      field->qentry->putstr(field->qentry, field->name,
          info->req_post->getstr(info->req_post, field->name, FALSE), TRUE);
    }
    if ( info->req_get ) {
      field->qentry = qEntry();
      field->qentry->putstr(field->qentry, field->name,
          info->req_get->getstr(info->req_get, field->name, FALSE),  TRUE);
    }
    return;
  }
#endif
  else if (field->method == WEBSVR_CHK_COOKIE) {
    if ( info->req_cookie ) {
      field->qentry = qEntry();
      field->qentry->putstr(field->qentry, field->name,
          info->req_cookie->getstr(info->req_cookie, field->name, FALSE), TRUE);
    }
    return;
  }

  field->error |= WEBSVR_ERR_CHK_METHOD;
}

  static void
_websvr_web_input_optional_check(WEBSVR_INFO *info, WEBSVR_FIELD *field) {
  if ( (field->optional == WEBSVR_CHK_OPTIONAL) &&
      (field->error & WEBSVR_ERR_CHK_METHOD) ) {
    field->error |= WEBSVR_ERR_CHK_OPTIONAL;
  }
}

  static void
_websvr_web_input_data_check(WEBSVR_INFO *info, WEBSVR_FIELD *field) {
  guint int_data;
  gchar *str_data;
  size_t size = 0;

  char str[4096] = {0,};

  str_data = (gchar *)field->qentry->get(field->qentry, field->name, &size, FALSE);

  websvr_err_handler("%s field name[%s] data[%s] size[%d]",
          "_data_check", field->name, str_data ? str_data : "NULL", size);

  if ( str_data == NULL || !strncasecmp(str_data, "null", 4) ) {
    if ( field->optional == WEBSVR_CHK_OPTIONAL ) {
      field->error |= WEBSVR_ERR_CHK_NODATA;
    }
    return;
  }

  switch (field->type) {
    case WEBSVR_CHK_UINT:
    case WEBSVR_CHK_BOOL:
      snprintf(str, sizeof(str)-1, "%s", str_data);
      int_data = strtoul(str, NULL, 0);

      if ( int_data > field->param_max) {
        field->error |= WEBSVR_ERR_CHK_PARAMMAX;
        websvr_err_handler("%s name[%s] MAX[%d] input[%d]", __FUNCTION__,
            field->name, field->param_max, int_data);
      } else if ( int_data < field->param_min ) {
        field->error |= WEBSVR_ERR_CHK_PARAMMIN;
        websvr_err_handler("%s name[%s] MIN[%d] input[%d]", __FUNCTION__,
            field->name, field->param_min, int_data);
      }else{

        field->param_real_size = sizeof(int);
        g_value_init(&field->gValue, G_TYPE_UINT);
        g_value_set_uint(&field->gValue, int_data);
      }

      break;

    case WEBSVR_CHK_STR:

      size -= 1; // size (include null-termination)
      if ( size > field->param_max) {
        field->error |= WEBSVR_ERR_CHK_PARAMMAX;
        websvr_err_handler("%s name[%s] strlen MAX[%d] [%d]", __FUNCTION__,
            field->name, field->param_max, size);
      } else if ( size < field->param_min) {
        field->error |= WEBSVR_ERR_CHK_PARAMMIN;
        websvr_err_handler("%s name[%s] strlen MIN[%d] [%d]", __FUNCTION__,
            field->name, field->param_min, size);
      }else{
        field->param_real_size = size;
        g_value_init( &field->gValue,  G_TYPE_STRING);
        g_value_set_string(&field->gValue, str_data);
      }

      break;

    default:
      field->error |= WEBSVR_ERR_CHK_TYPE;
      break;
  }
}

  static void
_websvr_web_input_format_check(WEBSVR_INFO *info, WEBSVR_FIELD *field) {
  switch(field->param_format) {
    case WEBSVR_CHK_ID:
      break;
    case WEBSVR_CHK_PASSWD:
      break;
    case WEBSVR_CHK_IPADDRESS:
      break;
    case WEBSVR_CHK_CMDCODE:
      break;
    case WEBSVR_CHK_CAMTITLE:
      break;
    case WEBSVR_CHK_CHANNEL:
      break;
    case WEBSVR_CHK_IPVER:
      break;
    default:
      break;
  }
}

  static void
_websvr_web_data_check(WEBSVR_INFO *info, WEBSVR_FIELD *field) {
  if (info == NULL || field == NULL) {
    return;
  }

  _websvr_web_input_method_check(info, field);
  _websvr_web_input_optional_check(info, field);
  _websvr_web_input_data_check(info, field);
  _websvr_web_input_format_check(info, field); // no impl.
}


  static gint
_websvr_web_get_data(WEBSVR_INFO *info, WEBSVR_CMD *cmd) {
  WEBSVR_FIELD *field = NULL;
  gint idx;
  gint f_idx;

  gint ret = WEBSVR_ERR_RET_SUCCESS;

  for (idx = 0; cmd->proc[idx] != NULL; idx++)
  {
    field = cmd->proc[idx]->field;

    for (f_idx = 0; field[f_idx].name != NULL; f_idx++)
    {
      _websvr_web_data_check(info, &field[f_idx]);

      if ( field[f_idx].error != 0 )
      {
        websvr_err_handler("%s INVALID PARAM name[%s] error[0x%08X]",
            __FUNCTION__, field[f_idx].name, field[f_idx].error);
        ret = WEBSVR_ERR_RET_PARAMETER;
      }
    }
  }
  return ret;
}

static gint _websvr_get_method(WEBSVR_INFO *info)
{

  info->req_post= qcgireq_parse(NULL, Q_CGI_POST);
  if ( info->req_post->size(info->req_post) == 0 )
  {
    info->req_post->free(info->req_post);
    info->req_post = NULL;
  }
  else
  {
    websvr_err_handler("%s POST!", __FUNCTION__);
  }


  info->req_get= qcgireq_parse(NULL, Q_CGI_GET);
  if ( info->req_get->size(info->req_get) == 0 )
  {
    info->req_get->free(info->req_get);
    info->req_get = NULL;
  }
  else
  {
    websvr_err_handler("%s GET!", __FUNCTION__);
  }

  info->req_cookie = qcgireq_parse(NULL, Q_CGI_COOKIE);
  if ( info->req_cookie->size(info->req_cookie) == 0 )
  {
    info->req_cookie->free(info->req_cookie);
    info->req_cookie = NULL;
  }
  else
  {
    websvr_err_handler("%s COOKIE!", __FUNCTION__);
  }

  if (info->req_post == NULL && info->req_get == NULL && info->req_cookie == NULL)
  {
    websvr_err_handler("%s request fail!", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;

}


  static gboolean
_websvr_web_cmd_search(WEBSVR_INFO *info, WEBSVR_CMD *cmd)
{
  gchar	*actioncmd = NULL;
  gchar	*menucmd = NULL;
  gchar	*apicmd = NULL;
  gchar	*outputcmd = NULL;
  gchar	*debug_en = NULL;

  gchar   strcmd[256];

  qentry_t *req = NULL;
  gint	idx;

  websvr_err_handler("%s IN!", __FUNCTION__);

  if (info->req_get != NULL)
  {
    req = info->req_get;
  }
  else if (info->req_post != NULL)
  {
    req = info->req_post;
  }
  else if (info->req_cookie != NULL)
  {
    req = info->req_cookie;
  }

  actioncmd = (gchar*)req->get(req, "action",  NULL, FALSE);
  menucmd = (gchar*)req->get(req, "menu",  NULL, FALSE);

  apicmd = (gchar*)req->get(req, "api", NULL, FALSE);
  debug_en = (gchar*)req->get(req, "debug", NULL, FALSE);

  outputcmd = (gchar*)req->get(req, "output", NULL, FALSE);

  websvr_err_handler("%s actioncmd[%s] menucmd[%s] apicmd[%s] debug_en[%s]", __FUNCTION__, actioncmd, menucmd, apicmd, debug_en);

  if (actioncmd != NULL && menucmd != NULL)
  {
    snprintf(strcmd, sizeof(strcmd)-1, "%s.%s", actioncmd, menucmd);
    websvr_err_handler("%s command[%s]", __FUNCTION__, strcmd);

    _output_mode = WEBSVR_OUTPUT_WEBRA;

  }else if(apicmd){

    snprintf(strcmd, sizeof(strcmd)-1 , "%s", apicmd);
    websvr_err_handler("%s api command[%s]", __FUNCTION__, strcmd);
    _output_mode = WEBSVR_OUTPUT_API;

  }else{
    memset(strcmd, 0x00, sizeof(strcmd) );
  }

  if ( outputcmd != NULL && strncmp(outputcmd, "json", 4) == 0 ) {
    _output_mode = WEBSVR_OUTPUT_JSON;
  }

#if 0	// 2009-10-19
  if(actioncmd)	g_free(actioncmd);
  if(menucmd)		g_free(menucmd);
  if(apicmd)		g_free(apicmd);
#endif

  if(debug_en){
#if 0	// 2009-10-19
    g_free(debug_en);
#endif
    _output_debug = 1;
  }else{
#ifdef _DEBUG_FCGI_FRAMEWORK
    _output_debug = 1;
#else
    _output_debug = 0;
#endif
  }

  //if ( strnlen(strcmd, sizeof(strcmd)) == 0 )	//FIXME: YOON: FCGI redefine???
  if ( strlen(strcmd) == 0 )
  {
    websvr_err_handler("%s request command error", __FUNCTION__);
    return 0;
  }

  for (idx = 0; websvr_cmd_arr[idx].name != NULL; idx++)
  {
    //websvr_err_handler("%s strcmd[%s] websvr_cmd_arr[%d].name[%s]", __FUNCTION__, strcmd, idx ,websvr_cmd_arr[idx].name);
    if ( !strncmp(strcmd, websvr_cmd_arr[idx].name, 128) )
    {
      //*cmd = websvr_cmd_arr[idx];
      memcpy( cmd, &websvr_cmd_arr[idx], sizeof( WEBSVR_CMD ) );
      return 1;
    }
  }
  websvr_err_handler("%s request not find [%s]", __FUNCTION__, strcmd);
  return 0;

}
  static gint
_websvr_web_find_cmd(WEBSVR_INFO *info, WEBSVR_CMD *cmd)
{
  if (info == NULL || cmd == NULL)
  {
    websvr_err_handler("%s info == NULL", __FUNCTION__);
    return WEBSVR_ERR_RET_PARAMETER;
  }

  if (_websvr_get_method(info) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_PARAMETER;
  }

  if (!_websvr_web_cmd_search(info, cmd))
  {
    return WEBSVR_ERR_RET_PARAMETER;
  }

  if ( cmd->name == NULL )
  {
    websvr_err_handler("%s cmd->name == NULL error!", __FUNCTION__);
    return WEBSVR_ERR_RET_PARAMETER;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

  static gint
_websvr_web_input(WEBSVR_INFO *info, WEBSVR_CMD *cmd)
{
  websvr_err_handler("%s WEB_NUM_VIDEO_CH[%d]", __FUNCTION__, WEB_NUM_VIDEO_CH);

  if (_websvr_web_find_cmd(info, cmd) != WEBSVR_ERR_RET_SUCCESS)
  {
    websvr_err_handler("%s _websvr_web_find_cmd() error", __FUNCTION__);
    return WEBSVR_ERR_RET_PARAMETER;
  }

  if (_websvr_web_get_data(info, cmd) != WEBSVR_ERR_RET_SUCCESS)
  {
    websvr_err_handler("%s _websvr_web_get_data() error", __FUNCTION__);
    return WEBSVR_ERR_RET_PARAMETER;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}
////////////////////////////////////////////////////////////////////////////////
/* SEND																		  */
////////////////////////////////////////////////////////////////////////////////
  static gint
_websvr_send(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  int ret = 0;

  size_t header_length = 0;
  size_t data_length = 0;

  websvr_err_handler("%s IN", __FUNCTION__);

  header_length = sizeof(WEBSVR_HEADER);
  data_length = packet->header.dlen;

  packet->header.output_mode = _output_mode;

  websvr_err_handler("%s code[%d] header[%d] data[%d]", __FUNCTION__, packet->header.code, header_length, data_length);
  while(1)
  {
    ret = write( info->clnt_sock, &(packet->header), header_length );
    websvr_err_handler("%s %d ret: %d", __FUNCTION__, __LINE__, ret);
    if ( ret == -1 )
    {
      if ( errno == EINTR )
      {
        continue;
      }

      websvr_err_handler("%s header write error fd[%d] %d(%s)",
          __FUNCTION__, info->clnt_sock, errno, strerror(errno));

      _websvr_close_socket(info);
      return WEBSVR_ERR_RET_SEND;
    }

    // websvr_err_handler("%s %d header_length: %d ret: %d", __FUNCTION__, __LINE__, header_length, ret);
    // return WEBSVR_ERR_RET_INTERNAL;
    header_length -= ret;
    if (header_length == 0)
    {
      break;
    }
    continue;
  }

  while(1)
  {
    ret = write( info->clnt_sock, packet->data, data_length );
    if ( ret == -1 )
    {
      if ( errno == EINTR )
      {
        continue;
      }

      websvr_err_handler("%s data write error fd[%d] %d(%s)",
          __FUNCTION__, info->clnt_sock, errno, strerror(errno));

      _websvr_close_socket(info);
      return WEBSVR_ERR_RET_SEND;
    }

    data_length -= ret;
    if (data_length == 0)
    {
      break;
    }
    continue;

  }

  return WEBSVR_ERR_RET_SUCCESS;
}

////////////////////////////////////////////////////////////////////////////////
/* RECEIVE															 		  */
////////////////////////////////////////////////////////////////////////////////

  static gint
_websvr_recv(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SELECT *selval  = &info->select_val;
  gint select_time_delay = 1;

  struct timeval timeout;

  gint fdcnt = selval->clntsock;
  fd_set rsetTmp;

  int select_ret, ret, read_size =0;
  int buff_size=0, target_size=0;
  guchar *buff_ptr = (guchar *)packet;

  websvr_err_handler("%s IN", __FUNCTION__);

  if ( info == NULL || packet == NULL || field == NULL)
  {
    websvr_err_handler("%s input param error", __FUNCTION__);
    return WEBSVR_ERR_RET_RECV;
  }

  if ( packet->header.code == WEBSVR_FIELD_SET_SEARCH_SEARCHBYTIME
      || packet->header.code == WEBSVR_FIELD_GET_SEARCH_SEARCHBYTIME 
      || packet->header.code == WEBSVR_FIELD_SET_SEARCH_SEARCHBYTIME2
      || packet->header.code == WEBSVR_FIELD_GET_LIVE_STATUS)
  {
    select_time_delay = 20;
  }

  if (packet->header.code == WEBSVR_FIELD_GET_JPEG_FROM_STREAM
      || packet->header.code == WEBSVR_FIELD_GET_JPEG_FROM_PLAYBACK_STREAM
      || packet->header.code == WEBSVR_FIELD_GET_JPEG_RAW
      || packet->header.code == WEBSVR_FIELD_GET_JPEG_RAW_FROM_PLAYBACK) {
    select_time_delay = 10;
  }

  if ( packet->header.code == WEBSVR_FIELD_SET_NET_EMAIL_TEST ) {
    select_time_delay = 4;
  }

  if ( packet->header.code == WEBSVR_FIELD_SET_CAM_OPENMODE_SET_LOGIN_INFO ) {
    select_time_delay = 10;
  }
#if DVR_TYPE == DVR_TYPE_NVR
  if ( packet->header.code == WEBSVR_FIELD_SET_RESTART) {
    select_time_delay = 2;
  }
#endif
  if ( packet->header.code == WEBSVR_FIELD_SET_RESTART) {
    select_time_delay = 2;
  }

  if (packet->header.code ==  WEBSVR_FIELD_SET_CAMDMVA) {
    select_time_delay = 7;
  }
#if WEB_SUPPORT_AI == 1
  if (packet->header.code == WEBSVR_FIELD_SET_SEARCH_DVA ||
      packet->header.code == WEBSVR_FIELD_GET_SEARCH_EVENT_VA) {
    select_time_delay = 20;
  }
#endif

  if ( packet->header.code == WEBSVR_FIELD_GET_SEARCH_AI_EVENT_LIST) {
    select_time_delay = 5;
  }

  timeout.tv_sec = selval->tv.tv_sec * select_time_delay;
  timeout.tv_usec = selval->tv.tv_usec;

  while(1)
  {
    rsetTmp = selval->rset;
    select_ret = select(fdcnt + 1 , &rsetTmp, 0, 0, &timeout );

    if ( select_ret == -1 )
    {
      websvr_err_handler("%s select error %d(%s)", __FUNCTION__, errno, strerror(errno) );
      return WEBSVR_ERR_RET_RECV;
    }
    else if ( select_ret == 0 )
    {
      websvr_err_handler("%s select timeout %d seconds", __FUNCTION__, selval->tv.tv_sec);
      return WEBSVR_ERR_RET_RECV;
    }

    if ( FD_ISSET(fdcnt, &rsetTmp) )
    {
      if( buff_size >= sizeof(WEBSVR_HEADER) )
      {
        target_size = ntohl(packet->header.dlen) + sizeof(WEBSVR_HEADER);
        if( target_size >= WEBSVR_BUFF_SIZE)
        {
          websvr_err_handler("%s packet size error len[%d]", __FUNCTION__,
              packet->header.dlen);
          return WEBSVR_ERR_RET_RECV;
        }
      }else{
        target_size = sizeof(WEBSVR_HEADER);
      }

      read_size = target_size - buff_size;
      if(read_size > 0)
      {
        ret = read( fdcnt, &buff_ptr[buff_size] , read_size);
        websvr_err_handler("%s read fd[%d] ret[%d] read[%d] buf[%d]",__FUNCTION__, fdcnt, ret, read_size, buff_size);

        if ( ret == -1 )
        {
          if ( errno == EINTR )
          {
            continue;
          }else{
            websvr_err_handler("%s read error fd[%d] %d(%s)", __FUNCTION__, fdcnt, errno, strerror(errno) );
            return WEBSVR_ERR_RET_RECV;
          }
        }else if (ret == 0) {
          websvr_err_handler("%s read close fd[%d] %d(%s)", __FUNCTION__, fdcnt, errno, strerror(errno) );
          return WEBSVR_ERR_RET_RECV;
        }else{
          buff_size += ret;
        }
      }

      if( buff_size >= sizeof(WEBSVR_HEADER) )
      {

        target_size = ntohl(packet->header.dlen) + sizeof(WEBSVR_HEADER);

        if( target_size == buff_size) // binggo!! make packet
        {
          packet->header.dlen = ntohl(packet->header.dlen);
          websvr_err_handler("%s receive data length[%d]", __FUNCTION__, packet->header.dlen);
          packet->packet_len = packet->header.dlen + sizeof(WEBSVR_HEADER);
          return WEBSVR_ERR_RET_SUCCESS;
        }
      }
    }else{
      break;
    }
  }

  return WEBSVR_ERR_RET_RECV;
}

////////////////////////////////////////////////////////////////////////////////
/* initialization															  */
////////////////////////////////////////////////////////////////////////////////
  static void
_websvr_info_init(WEBSVR_INFO *info)
{
  if (info->clnt_sock != -1)
  {
    close(info->clnt_sock);
  }

  info->clnt_sock = -1;
  info->net_reset = 1;

  memset(&info->select_val, 0, sizeof(info->select_val) );

  if ( info->req_post )
  {
    info->req_post->free(info->req_post);
    info->req_post = NULL;
  }

  if ( info->req_get )
  {
    info->req_get->free(info->req_get);
    info->req_get = NULL;
  }

  if ( info->req_cookie )
  {
    info->req_cookie->free(info->req_cookie);
    info->req_cookie = NULL;
  }

}


  static void
_websvr_cmd_init(WEBSVR_CMD *cmd)
{
  gint tidx;
  gint fidx;
  WEBSVR_FIELD *field;

  for (tidx = 0; cmd->proc[tidx] != NULL; tidx++)
  {
    for(fidx = 0; cmd->proc[tidx]->field[fidx].name != NULL; fidx++)
    {
      field = &cmd->proc[tidx]->field[fidx];

      if( G_VALUE_HOLDS_STRING(&field->gValue) )
        g_value_unset(&field->gValue);

      field->error = 0;
      field->param_real_size = 0;

      memset(&field->gValue, 0, sizeof(GValue) ); // FIXME

      if (field->qentry != NULL) {
        field->qentry->free(field->qentry);
      }
      field->qentry = NULL;

    }
  }

}

  static void
_websvr_packet_init(WEBSVR_PACKET *packet)
{
  memset(packet, 0x00, sizeof(WEBSVR_PACKET) );
}

  static void
_websvr_select_init (WEBSVR_INFO *info)
{
  WEBSVR_SELECT *selval;

  selval = &info->select_val;

  FD_ZERO(&selval->rset);

  FD_SET(info->clnt_sock, &selval->rset);

  selval->tv.tv_sec = WEBSVR_SOCKET_TIMEOUT;
  selval->tv.tv_usec = 0;

  selval->clntsock= info->clnt_sock;
}

////////////////////////////////////////////////////////////////////////////////
/* Network																	  */
////////////////////////////////////////////////////////////////////////////////
  static void
_websvr_close_socket(WEBSVR_INFO *info)
{
  _websvr_info_init(info);
}

  static int
_websvr_sock_connect(WEBSVR_INFO *info)
{
  // uds val
  struct sockaddr_un   server_addr;

  // DVR <---> FCGI
  info->clnt_sock = socket( PF_FILE, SOCK_STREAM, 0);
  if( info->clnt_sock < 0 )
  {
    websvr_err_handler("%s socket() %d(%s)", __FUNCTION__, errno, strerror(errno));

    _websvr_close_socket(info);
    return WEBSVR_ERR_RET_SOCKET;
  }

  memset( &server_addr, 0, sizeof( server_addr));

  server_addr.sun_family  = AF_UNIX;
  strncpy( server_addr.sun_path, _fileserver, sizeof(server_addr.sun_path)-1 );

  if( connect( info->clnt_sock, (struct sockaddr*)&server_addr, sizeof( server_addr) ) < 0 )
  {
    websvr_err_handler("%s connect() %d(%s)", __FUNCTION__, errno, strerror(errno) );

    _websvr_close_socket(info);
    return WEBSVR_ERR_RET_SOCKET;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

  static int
_websvr_network_connect (WEBSVR_INFO *info)
{

  if ( info->clnt_sock == -1 )
  {
    if (_websvr_sock_connect(info) != WEBSVR_ERR_RET_SUCCESS )
    {
      return WEBSVR_ERR_RET_SOCKET;
    }
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

  static int
_websvr_network (WEBSVR_INFO *info)
{
  if ( info == NULL  )
  {
    websvr_err_handler("%s assert(websvr_info)", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  if ( info->net_reset )
  {
    if ( _websvr_network_connect(info) == WEBSVR_ERR_RET_SUCCESS )
    {
      info->net_reset = 0;
    }
    else
    {
      return WEBSVR_ERR_RET_SOCKET;
    }
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

////////////////////////////////////////////////////////////////////////////////


#ifdef MAKE_SDK_LIST

char *_enum_str_list[] =
{
  "UINT",
  "BOOL",
  "STR",
  "STR",

  // METHOD
  "GET",
  "POST",
  "COOKIE",
  "METHOD_NR",

  // FORMAT
  "ID",
  "PASSWD",
  "IPADDRESS",
  "CMDCODE",
  "CAMTITLE",
  "CHANNEL",
  "IPVER",
  "BOOLEAN",

  // OPTIONAL
  "CHK_OPTIONAL",
  "CHK_N_OPTIONAL",
};

////////////////////////////////////////////////////////////////////////////////
  int
main(int argc, char *argv[])
{
  WEBSVR_CMD		*pCmd = NULL;
  WEBSVR_PROC		*pProc = NULL;
  WEBSVR_FIELD	*pField = NULL;
  WEBSVR_PACKET	packet;

  gint ret = 0, idx = 0, i=0;
  gint fidx = 0;

  // g_type_init();
  g_print("\n\nvar _tr_list = new Array();\n");

  _websvr_packet_init(&packet);
  while(1)
  {
    pCmd = &websvr_cmd_arr[idx++];

    if(!pCmd) break;
    if(pCmd->name == NULL) break;

    pProc = pCmd->proc[0];
    pField = pProc->field;

    if(ret_strbuf)
    {
      g_string_free(ret_strbuf, TRUE);
      ret_strbuf = NULL;
    }
    if(err_strbuf)
    {
      g_string_free(err_strbuf, TRUE);
      err_strbuf = NULL;
    }

    g_print("\n\n_tr_list[\"%s\"] = new Array(\n", pCmd->name );
    fidx = 0;
    while(1)
    {
      if( pField[fidx].name ){
        g_print("\t\t new Array(\"%s\",\"%s\",%d,%d,%d,%d),\n",
            pField[fidx].name,
            _enum_str_list[pField[fidx].type] ,
            pField[fidx].param_min,
            pField[fidx].param_max,
            pField[fidx].param_real_size,
            pField[fidx].param_format );

      }else{
        g_print("\t\t new Array(\"%s\",\"%s\",%d,%d,%d,%d)\n",
            "NULL", "NULL", 0,0,0,0 );
        break;
      }

      ++fidx;
    }
    g_print(");\n");

#if 0
    if ( pProc->func_output )
    {
      if (pProc->func_output(pCmd, pProc->field, &packet) != WEBSVR_ERR_RET_SUCCESS )
      {
        websvr_err_handler("%s func_ptr(proto.proc_info) fail!", __FUNCTION__);
      }
    }

    websvr_print_handler(NULL);
    websvr_err_handler("release");
#endif

  }
  g_print("\n\ndone");
  return 0;
}

#else

////////////////////////////////////////////////////////////////////////////////
  int
main(int argc, char *argv[])
{
  WEBSVR_INFO	info;
  WEBSVR_CMD	cmd;
  int ret = 0;

  // g_type_init();

  proc_name = argv[0];

  memset(&info, 0x00, sizeof(WEBSVR_INFO));
  memset(&cmd, 0x00, sizeof(WEBSVR_CMD));

  info.clnt_sock = -1;
  _websvr_info_init(&info);

  while (FCGI_Accept() >= 0)
  {
    ///////////// Resource Clean up ////////////////////////////////////////
    if(ret_strbuf){
      g_string_free(ret_strbuf, TRUE);
      ret_strbuf = NULL;
    }
    if(err_strbuf){
      g_string_free(err_strbuf, TRUE);
      err_strbuf = NULL;
    }

    if(info.req_post){
      info.req_post->free(info.req_post);
      info.req_post = NULL;
    }
    if(info.req_get){
      info.req_get->free(info.req_get);
      info.req_get = NULL;
    }
    if(info.req_cookie){
      info.req_cookie->free(info.req_cookie);
      info.req_cookie = NULL;
    }

    /////////////Network Setting////////////////////////////////////////////
    if ( (ret = _websvr_network(&info)) != WEBSVR_ERR_RET_SUCCESS )
    {
      websvr_err_handler("%s _websvr_network() error", __FUNCTION__);
      goto __error_print;
    }

    /////////////Initialization////////////////////////////////////////////
    _websvr_cmd_init(&cmd);
    _websvr_select_init(&info);

    //////////////HTML data receive ////////////////////////////////////////
    if ( (ret = _websvr_web_input(&info, &cmd)) != WEBSVR_ERR_RET_SUCCESS )
    {
      websvr_err_handler("%s _websvr_web_input() error", __FUNCTION__);
      goto __error_print;
    }

    _output_mjpeg_header = 0;

__mjpeg_loop:
    //////////////process /packe make/send/receive////////////////////////
    ret = _websvr_process(&info, &cmd);

    simple_login_usrid = NULL;
    simple_login_passwd = NULL;

    if( ret == WEBSVR_ERR_RET_SUCCESS_HTMLOUT ){
      continue;
    }else if( ret == WEBSVR_ERR_RET_SUCCESS_JPG || ret == WEBSVR_ERR_RET_SUCCESS_VAXML){
      continue;
    }else if( ret == WEBSVR_ERR_RET_SUCCESS_MJPG ) {
      _output_mjpeg_header = 1;
      goto __mjpeg_loop;
    }else if( ret == WEBSVR_ERR_RET_STOP_MJPG ) {
      continue;
    }

__error_print:

    _output_ret = ret;

    qentry_t *req = qcgireq_parse(NULL, 0);
    qcgires_setcontenttype(req, "text/html");

    if( ret != WEBSVR_ERR_RET_SUCCESS )
    {
      if( _output_mode == WEBSVR_OUTPUT_WEBRA )
      {
        if( ret == WEBSVR_ERR_RET_AUTH 	)
        {
          websvr_print_handler("release");
          websvr_err_handler("release");
          websvr_print_handler("No Permission Error!");
        }
        else if ( ret == WEBSVR_ERR_RET_SETUP_SAVE )
        {
          websvr_print_handler("release");
          websvr_err_handler("release");
          websvr_print_handler("DVR In Setup!");
        }
        else if ( ret == WEBSVR_ERR_RET_ARCH_SAVE )
        {
          websvr_print_handler("release");
          websvr_err_handler("release");
          websvr_print_handler("DVR In Arch!");
        }
        else if (ret == WEBSVR_ERR_RET_NOT_LIVE_SAVE)
        {
          websvr_print_handler("release");
          websvr_err_handler("release");
          websvr_print_handler("DVR In Not Live!");
        }
        else if ( ret == WEBSVR_ERR_RET_CHECK_PASSWORD )
        {
          websvr_print_handler("release");
          websvr_err_handler("release");
          websvr_print_handler("Password Incorrect!");
        }
        else if ( ret == WEBSVR_ERR_RET_NOT_INITIALIZED_PASSWORD )
        {
          websvr_print_handler("release");
          websvr_err_handler("release");
          websvr_print_handler("Password is not initiallized!");
        }
        else if (ret == WEBSVR_ERR_RET_NOT_DISPLAY_LIVE) {
          websvr_print_handler("release");
          websvr_err_handler("release");
          websvr_print_handler("DVR is Not Live!");
        }
        else
        {
          websvr_err_handler(NULL);
          websvr_print_handler("Send Error! %d", ret);	// internal error
        }

        websvr_print_handler(NULL);

      }else{
        websvr_print_handler(NULL);
        websvr_err_handler(NULL);
      }
      _websvr_info_init(&info);
    }
    else
    {
      websvr_print_handler(NULL);
      websvr_err_handler(NULL);
    }

    req->free(req);
    req = NULL;

    simple_login_usrid = NULL;
    simple_login_passwd = NULL;

    continue;
  } /* while */

  return 0;
}

#endif


////////////////////////////////////////////////////////////////////////////////
/*
   gcc ver: 2.95.4
os: linux
compile: gcc -o test.cgi test.c
require memory free: yes
test environment: ie 5.0,apache1.3
note: must permition is exeutable.

#include <stdio.h>
*/

typedef struct cgienv{
  char *AUTH_TYPE;
  char *CONTENT_LENGTH;
  char *CONTENT_TYPE;
  char *COOKIES;
  char *DOCUMENT_NAME;
  char *DOCUMENT_URI;
  char *GATEWAY_INTERFACE;
  char *HTTP_ACCEPT;
  char *HTTP_ACCEPT_CHARSET;
  char *HTTP_ACCEPT_ENCODING;
  char *HTTP_ACCEPT_LANGUAGE;
  char *HTTP_AUTHORIZATION;
  char *HTTP_HOST;
  char *HTTP_PROXY_CONNECTION;
  char *HTTP_PRAGMA;
  char *HTTP_CONNECTION;
  char *HTTP_REFERER;
  char *HTTP_USER_AGENT;
  char *INDEX;
  char *LAST_MODIFIED;
  char *PATH_INFO;
  char *PATH_TRANSLATED;
  char *QUERY_STRING;
  char *REMOTE_ADDR;
  char *REMOTE_HOST;
  char *REMOTE_PORT;
  char *REMOTE_USER;
  char *REMOTE_PASSWORD;
  char *REQUEST_METHOD;
  char *REQUEST_URI;
  char *SCRIPT_FILENAME;
  char *SCRIPT_NAME;
  char *SERVER_NAME;
  char *SERVER_PORT;
  char *SERVER_PROTOCOL;
  char *SERVER_SOFTWARE;
  char *SERVER_URL;
} cgienv_t;

cgienv_t *getcgienv(){

  cgienv_t *cgienv;

  cgienv=(cgienv_t *)malloc(sizeof(cgienv_t));
  if(!cgienv ) return NULL;

  memset(cgienv, 0x00, sizeof(cgienv_t) );

  cgienv->AUTH_TYPE                         =(char *)getenv("AUTH_TYPE");
  cgienv->CONTENT_LENGTH                =(char *)getenv("CONTENT_LENGTH");
  cgienv->CONTENT_TYPE                    =(char *)getenv("CONTENT_TYPE");
  cgienv->COOKIES                             =(char *)getenv("COOKIES");
  cgienv->DOCUMENT_NAME                 =(char *)getenv("DOCUMENT_NAME");
  cgienv->DOCUMENT_URI                    =(char *)getenv("DOCUMENT_URI");
  cgienv->GATEWAY_INTERFACE         =(char *)getenv("GATEWAY_INTERFACE");
  cgienv->HTTP_ACCEPT                     =(char *)getenv("HTTP_ACCEPT");
  cgienv->HTTP_ACCEPT_CHARSET     =(char *)getenv("HTTP_ACCEPT_CHARSET");
  cgienv->HTTP_ACCEPT_ENCODING    =(char *)getenv("HTTP_ACCEPT_ENCODING");
  cgienv->HTTP_ACCEPT_LANGUAGE    =(char *)getenv("HTTP_ACCEPT_LANGUAGE");
  cgienv->HTTP_AUTHORIZATION        =(char *)getenv("HTTP_AUTHORIZATION");
  cgienv->HTTP_HOST                         =(char *)getenv("HTTP_HOST");
  cgienv->HTTP_PROXY_CONNECTION =(char *)getenv("HTTP_PROXY_CONNECTION");
  cgienv->HTTP_PRAGMA                     =(char *)getenv("HTTP_PRAGMA");
  cgienv->HTTP_CONNECTION             =(char *)getenv("HTTP_CONNECTION");
  cgienv->HTTP_REFERER                    =(char *)getenv("HTTP_REFERER");
  cgienv->HTTP_USER_AGENT             =(char *)getenv("HTTP_USER_AGENT");
  cgienv->INDEX                                 =(char *)getenv("INDEX");
  cgienv->LAST_MODIFIED                 =(char *)getenv("LAST_MODIFIED");
  cgienv->PATH_INFO                         =(char *)getenv("PATH_INFO");
  cgienv->PATH_TRANSLATED             =(char *)getenv("PATH_TRANSLATED");
  cgienv->QUERY_STRING                    =(char *)getenv("QUERY_STRING");
  cgienv->REMOTE_ADDR                     =(char *)getenv("REMOTE_ADDR");
  cgienv->REMOTE_HOST                     =(char *)getenv("REMOTE_HOST");
  cgienv->REMOTE_PORT                     =(char *)getenv("REMOTE_PORT");
  cgienv->REMOTE_USER                     =(char *)getenv("REMOTE_USER");
  cgienv->REMOTE_PASSWORD             =(char *)getenv("REMOTE_PASSWORD");
  cgienv->REQUEST_METHOD                =(char *)getenv("REQUEST_METHOD");
  cgienv->REQUEST_URI                     =(char *)getenv("REQUEST_URI");
  cgienv->SCRIPT_FILENAME             =(char *)getenv("SCRIPT_FILENAME");
  cgienv->SCRIPT_NAME                     =(char *)getenv("SCRIPT_NAME");
  cgienv->SERVER_NAME                     =(char *)getenv("SERVER_NAME");
  cgienv->SERVER_PORT                     =(char *)getenv("SERVER_PORT");
  cgienv->SERVER_PROTOCOL             =(char *)getenv("SERVER_PROTOCOL");
  cgienv->SERVER_SOFTWARE             =(char *)getenv("SERVER_SOFTWARE");
  cgienv->SERVER_URL                        =(char *)getenv("SERVER_URL");

  return cgienv;

}


  void
printenv(void){

  cgienv_t *cgienv;

  cgienv=getcgienv();

  websvr_err_handler("AUTH_TYPE=%s",cgienv->AUTH_TYPE);
  websvr_err_handler("CONTENT_LENGTH=%s",cgienv->CONTENT_LENGTH);
  websvr_err_handler("CONTENT_TYPE=%s",cgienv->CONTENT_TYPE);
  websvr_err_handler("COOKIES=%s",cgienv->COOKIES);
  websvr_err_handler("DOCUMENT_NAME=%s",cgienv->DOCUMENT_NAME);
  websvr_err_handler("DOCUMENT_URI=%s",cgienv->DOCUMENT_URI);
  websvr_err_handler("GATEWAY_INTERFACE=%s",cgienv->GATEWAY_INTERFACE);
  websvr_err_handler("HTTP_ACCEPT=%s",cgienv->HTTP_ACCEPT);
  websvr_err_handler("HTTP_ACCEPT_CHARSET=%s",cgienv->HTTP_ACCEPT_CHARSET);
  websvr_err_handler("HTTP_ACCEPT_ENCODING=%s",cgienv->HTTP_ACCEPT_ENCODING);
  websvr_err_handler("HTTP_ACCEPT_LANGUAGE=%s",cgienv->HTTP_ACCEPT_LANGUAGE);
  websvr_err_handler("HTTP_AUTHORIZATION=%s",cgienv->HTTP_AUTHORIZATION);
  websvr_err_handler("HTTP_HOST=%s",cgienv->HTTP_HOST);
  websvr_err_handler("HTTP_PROXY_CONNECTION=%s",cgienv->HTTP_PROXY_CONNECTION);
  websvr_err_handler("HTTP_PRAGMA=%s",cgienv->HTTP_PRAGMA);
  websvr_err_handler("HTTP_CONNECTION=%s",cgienv->HTTP_CONNECTION);
  websvr_err_handler("HTTP_REFERER=%s",cgienv->HTTP_REFERER);
  websvr_err_handler("HTTP_USER_AGENT=%s",cgienv->HTTP_USER_AGENT);
  websvr_err_handler("INDEX=%s",cgienv->INDEX);
  websvr_err_handler("LAST_MODIFIED=%s",cgienv->LAST_MODIFIED);
  websvr_err_handler("PATH_INFO=%s",cgienv->PATH_INFO);
  websvr_err_handler("PATH_TRANSLATED=%s",cgienv->PATH_TRANSLATED);
  websvr_err_handler("QUERY_STRING=%s",cgienv->QUERY_STRING);
  websvr_err_handler("REMOTE_ADDR=%s",cgienv->REMOTE_ADDR);
  websvr_err_handler("REMOTE_HOST=%s",cgienv->REMOTE_HOST);
  websvr_err_handler("REMOTE_PORT=%s",cgienv->REMOTE_PORT);
  websvr_err_handler("REMOTE_USER=%s",cgienv->REMOTE_USER);
  websvr_err_handler("REMOTE_PASSWORD=%s",cgienv->REMOTE_PASSWORD);
  websvr_err_handler("REQUEST_METHOD=%s",cgienv->REQUEST_METHOD);
  websvr_err_handler("REQUEST_URI=%s",cgienv->REQUEST_URI);
  websvr_err_handler("SCRIPT_FILENAME=%s",cgienv->SCRIPT_FILENAME);
  websvr_err_handler("SCRIPT_NAME=%s",cgienv->SCRIPT_NAME);
  websvr_err_handler("SERVER_NAME=%s",cgienv->SERVER_NAME);
  websvr_err_handler("SERVER_PORT=%s",cgienv->SERVER_PORT);
  websvr_err_handler("SERVER_PROTOCOL=%s",cgienv->SERVER_PROTOCOL);
  websvr_err_handler("SERVER_SOFTWARE=%s",cgienv->SERVER_SOFTWARE);
  websvr_err_handler("SERVER_URL=%s",cgienv->SERVER_URL);


  free(cgienv);

  return ;
}
