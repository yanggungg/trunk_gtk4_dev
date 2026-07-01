#include "api_doc.h"

// webra_api_test.h
gboolean webra_api_test_post_func() {return TRUE;}
gboolean webra_api_test_get_func() {return TRUE;}
gboolean webra_api_test_session_func() {return TRUE;}
gboolean webra_api_test_download_func() {return TRUE;}

// user
gboolean webra_api_server_session_login_func() {return TRUE;}
gboolean webra_api_server_session_logoff_func() {return TRUE;}
gboolean webra_api_server_session_check_sessid_func() {return TRUE;}
gboolean webra_api_server_session_check_session_func() {return TRUE;}
gboolean webra_api_server_session_get_password_func() {return TRUE;}
gboolean webra_api_server_session_check_password_func() {return TRUE;}
gboolean webra_api_server_session_get_user_auth_info_func() {return TRUE;}
// webra_api_list_notify.h
gboolean webra_api_server_notify_func() {return TRUE;}

// webra_api_list_network.h
gboolean webra_api_network_ddns_status_func(){return TRUE;}
gboolean webra_api_network_unimo_checker_status_func(){return TRUE;}
gboolean webra_api_network_external_ip_func(){return TRUE;}
gboolean webra_api_server_network_email_func(){return TRUE;}
gboolean webra_api_network_ipsetup_auto_port_func(){return TRUE;}
gboolean webra_api_network_ipsetup_confirm_conflict_func(){return TRUE;}
gboolean webra_api_network_ipsetup_remove_port_func(){return TRUE;}
gboolean webra_api_network_ipsetup_crash_port_check_func(){return TRUE;}
gboolean webra_api_network_ipsetup_renew_ip_func(){return TRUE;}
gboolean webra_api_network_ipsetup_update_ip_func(){return TRUE;}
gboolean webra_api_server_network_get_ipsetup_func() {return TRUE;}
gboolean webra_api_server_network_set_ipv6_func() {return TRUE;}
gboolean webra_api_server_network_set_ipv4_func() {return TRUE;}
gboolean webra_api_server_network_set_lan2_func() {return TRUE;}
gboolean webra_api_network_ddns_get_server_func(){return TRUE;}
gboolean webra_api_network_ddns_reg_test_func(){return TRUE;}
gboolean webra_api_network_ddns_connection_test_func(){return TRUE;}
gboolean webra_api_network_ddns_reg_func(){return TRUE;}
gboolean webra_api_network_unimo_manual_reg_func(){return TRUE;}
gboolean webra_api_network_ftp_connection_test(){return TRUE;}
gboolean webra_api_network_security_ipfilter_func(){return TRUE;}
gboolean webra_api_network_connection_status_info_func(){return TRUE;}
gboolean webra_api_network_connection_status_info_refresh_func(){return TRUE;}
gboolean webra_api_network_install_certification_func(){return TRUE;}
gboolean webra_api_network_delete_certification_func(){return TRUE;}
gboolean webra_api_network_get_certification_info_func(){return TRUE;}
gboolean webra_api_network_check_private_key_pass_func(){return TRUE;}
gboolean webra_api_network_delete_key_file_func(){return TRUE;}
gboolean webra_api_network_set_nac_func(){return TRUE;}
gboolean webra_api_network_cancel_nac_certification_func(){return TRUE;}
gboolean webra_api_network_delete_nac_certification_func(){return TRUE;}
gboolean webra_api_network_get_nac_certification_list_func(){return TRUE;}
gboolean webra_api_network_get_nac_certification_info_func(){return TRUE;}


// webra_api_list_record.h
gboolean webra_api_record_timeline_func() {return TRUE;}
gboolean webra_api_record_dateinfo_func() {return TRUE;}
gboolean webra_api_record_firstlastdate_func() {return TRUE;}
gboolean webra_api_record_panic_func(){return TRUE;}
gboolean webra_api_record_thumbnail_func(){return TRUE;}
gboolean webra_api_record_query_start_func(){return TRUE;}
gboolean webra_api_record_query_end_func(){return TRUE;}
gboolean webra_api_record_burning_start_func(){return TRUE;}
gboolean webra_api_record_burning_end_func(){return TRUE;}
gboolean webra_api_record_reserve_data_func(){return TRUE;}
gboolean webra_api_record_get_reserved_avi_info_func(){return TRUE;}
gboolean webra_api_record_get_reserved_snap_info_func(){return TRUE;}
gboolean webra_api_record_get_reserved_preserve_info_func(){return TRUE;}
gboolean webra_api_record_release_avi_data_by_id(){return TRUE;}
gboolean webra_api_record_release_snapshot_data_by_id(){return TRUE;}
gboolean webra_api_record_release_preserve_data_by_no(){return TRUE;}
gboolean webra_api_record_release_avi_data_all(){return TRUE;}
gboolean webra_api_record_release_snapshot_data_all(){return TRUE;}
gboolean webra_api_record_release_preserve_data_all(){return TRUE;}
gboolean webra_api_record_set_continuous_func(){return TRUE;}
gboolean webra_api_record_set_motion_func(){return TRUE;}
gboolean webra_api_record_set_alarm_func(){return TRUE;}

// webra_api_list_time.h
gboolean webra_api_time_get_time_func(){return TRUE;}
gboolean webra_api_time_set_time_func(){return TRUE;}
gboolean webra_api_time_get_time_data_func(){return TRUE;}
gboolean webra_api_time_set_time_data_func(){return TRUE;}
gboolean webra_api_time_timezone_list_func(){return TRUE;}
gboolean webra_api_time_timezone_info_func(){return TRUE;}
gboolean webra_api_time_timezone_ax_info_func(){return TRUE;}
gboolean webra_api_time_sync_manual_func(){return TRUE;}
gboolean webra_api_time_sync_auto_func(){return TRUE;}
gboolean webra_api_server_system_timezone_changed_func(){return TRUE;}

// webra_api_list_storage.h
gboolean webra_api_storage_disk_count_func(){return TRUE;}
gboolean webra_api_storage_disk_capacity_func(){return TRUE;}
gboolean webra_api_storage_disk_usage_func(){return TRUE;}
gboolean webra_api_storage_disk_smart_func(){return TRUE;}
gboolean webra_api_storage_disk_format_func(){return TRUE;}
gboolean webra_api_storage_media_list_func(){return TRUE;}

// webra_api_list_device.h
gboolean webra_api_device_max_channel_func(){return TRUE;}
gboolean webra_api_device_sig_type_func(){return TRUE;}
gboolean webra_api_device_get_sensor_info_func(){return TRUE;}
gboolean webra_api_device_get_model_info_func(){return TRUE;}
gboolean webra_api_device_get_status_func(){return TRUE;}
gboolean webra_api_device_get_covert_func(){return TRUE;}

// webra_api_list_device.h (notify)
gboolean webra_api_device_get_vloss_notify_func(){return TRUE;}
gboolean webra_api_device_get_sensor_notify_func(){return TRUE;}
gboolean webra_api_device_get_alarm_notify_func(){return TRUE;}
gboolean webra_api_device_get_motion_notify_func(){return TRUE;}
gboolean webra_api_device_get_dlva_counter_notify_func(){return TRUE;}


// webra_api_list_openmode.h (openmode)
#if WEBRA_FEATURE_OPENMODE == TRUE
gboolean webra_api_openmode_set_mode_func(){return TRUE;}
gboolean webra_api_openmode_get_mode_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_openmode_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_openmode_chlist_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_openmode_list_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_openmode_stop_streaming_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_openmode_cancel_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_openmode_apply_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_openmode_finalize_installation_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_openmode_scan_camera_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_add_device_manual_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_add_vcamera_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_openmode_change_password_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_openmode_set_login_info_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_openmode_request_ip_assign_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_openmode_request_port_assign_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_openmode_set_preview_func(){return TRUE;}
gboolean webra_api_openmode_set_cam_openmode_set_channel_func(){return TRUE;}
gboolean webra_api_openmode_get_cam_openmode_ping_test_func(){return TRUE;}

#endif

// webra_api_list_device.h (capability)
gboolean webra_api_device_capability_func(){return TRUE;}


// webra_api_list_language.h
gboolean webra_api_language_list_func(){return TRUE;}

// webra_api_list_jpeg.h
gboolean webra_api_jpeg_get_path_func(){return TRUE;}
gboolean webra_api_jpeg_get_raw_func(){return TRUE;}
gboolean webra_api_jpeg_get_motion_jpeg_func(){return TRUE;}

// webra_api_list_stream_session.h
gboolean webra_api_stream_session_list_func(){return TRUE;}
gboolean webra_api_stream_session_disconnect_func(){return TRUE;}

// webra_api_list_ptz.h
gboolean webra_api_ptz_ptzcontroller_func(){return TRUE;}
gboolean webra_api_ptz_status_func(){return TRUE;}
gboolean webra_api_ptz_get_preset_func(){return TRUE;}
gboolean webra_api_ptz_run_preset_func(){return TRUE;}
gboolean webra_api_ptz_get_tour_func(){return TRUE;}
gboolean webra_api_ptz_run_tour_func(){return TRUE;}

// webra_api_list_log.h
gboolean webra_api_get_log_live_func(){return TRUE;}
gboolean webra_api_log_set_search_searchbyevent_func(){return TRUE;}
gboolean webra_api_search_pos_event_func(){return TRUE;}
gboolean webra_api_search_dva_event_func(){return TRUE;}

// webra_api_list_system.h
gboolean webra_api_server_system_get_sysdb_func(){return TRUE;}
gboolean webra_api_server_system_set_sysdb_func(){return TRUE;}
gboolean webra_api_server_system_factory_func(){return TRUE;}
gboolean webra_api_server_system_get_security_func(){return TRUE;}
gboolean webra_api_server_system_set_security_func(){return TRUE;}

gboolean webra_api_server_system_firmware_scm_func(){return TRUE;}
gboolean webra_api_server_system_get_control_dev_func(){return TRUE;}
gboolean webra_api_server_system_set_control_dev_func(){return TRUE;}
gboolean webra_api_system_get_system_information_func(){return TRUE;}
gboolean webra_api_server_system_verify_fw_url_func(){return TRUE;}
gboolean webra_api_server_system_network_fw_update_func(){return TRUE;}

gboolean webra_api_server_system_create_log_func(){return TRUE;}
gboolean webra_api_server_system_create_nand_log_proc(){return TRUE;}
gboolean webra_api_server_system_get_log_func(){return TRUE;}
gboolean webra_api_server_system_reboot_func(){return TRUE;}

gboolean webra_api_server_system_get_license_func(){return TRUE;}
gboolean webra_api_server_system_set_license_func(){return TRUE;}
gboolean webra_api_server_system_get_cam_license_func(){return TRUE;}
gboolean webra_api_server_system_set_cam_license_func(){return TRUE;}
gboolean webra_api_server_system_decoding_license_key_func(){return TRUE;}
gboolean webra_api_server_system_import_from_server_func(){return TRUE;}

#if defined(_IPX_0824M4) || defined(_IPX_0412M4)
gboolean webra_api_server_system_nand_fw_update_clear_func(){return TRUE;}
gboolean webra_api_server_system_nand_fw_update_check_func(){return TRUE;}
gboolean webra_api_server_system_nand_fw_update_upgrade_func(){return TRUE;}
gboolean webra_api_server_system_nand_fw_update_backup_func(){return TRUE;}
gboolean webra_api_server_system_nand_fw_update_validate_func(){return TRUE;}
gboolean webra_api_server_system_nand_fw_update_open_func(){return TRUE;}
gboolean webra_api_server_system_nand_fw_update_prepare_func(){return TRUE;}
gboolean webra_api_server_system_nand_fw_update_reboot_func(){return TRUE;}
gboolean webra_api_server_system_nand_fw_update_all_in_one_func(){return TRUE;}
gboolean webra_api_server_system_nand_fw_mntinfo_func(){return TRUE;}
#endif
// webra_api_list_dmva.h
gboolean webra_api_dmva_get_xml_func(){return TRUE;}
gboolean webra_api_dmva_get_channel_xml_func(){return TRUE;}
gboolean webra_api_dmva_set_channel_xml_func(){return TRUE;}
gboolean webra_api_dmva_reset_func(){return TRUE;}
gboolean webra_api_dmva_support_func(){return TRUE;}

// webra_api_list_user.h
gboolean webra_api_user_get_manage_func(){return TRUE;}
gboolean webra_api_user_set_manage_func(){return TRUE;}
gboolean webra_api_user_change_pass_func(){return TRUE;}
gboolean webra_api_user_change_pass_status_func(){return TRUE;}
gboolean webra_api_user_password_expired_func(){return TRUE;}
gboolean webra_api_user_put_log_func(){return TRUE;}

//webra_api_list_event.h
gboolean webra_api_event_get_sensor_func(){return TRUE;}
gboolean webra_api_event_set_sensor_func(){return TRUE;}
gboolean webra_api_event_get_arout_func(){return TRUE;}
gboolean webra_api_event_set_arout_func(){return TRUE;}
gboolean webra_api_event_relay_toggle_func(){return TRUE;}

// webra_api_list_camera.h
gboolean webra_api_camera_get_cam_ptz_protocol_func(){return TRUE;}
gboolean webra_api_camera_get_dlva_func(){return TRUE;}
gboolean webra_api_camera_set_dlva_func(){return TRUE;}
gboolean webra_api_camera_close_dlva_setup_func(){return TRUE;}
gboolean webra_api_camera_change_dlva_setup_func(){return TRUE;}
gboolean webra_api_camera_open_dlva_setup_func(){return TRUE;}
gboolean webra_api_camera_switch_dlva_func(){return TRUE;}

// webra_api_list_camera_compatibility.h
gboolean webra_api_camera_compatibility_get_exposure_func(){return TRUE;}
gboolean webra_api_camera_compatibility_get_image_func(){return TRUE;}
gboolean webra_api_camera_compatibility_get_focus_func(){return TRUE;}
gboolean webra_api_camera_compatibility_set_func(){return TRUE;}
gboolean webra_api_camera_compatibility_button_cmd_func(){return TRUE;}
gboolean webra_api_camera_get_camprofile_func(){return TRUE;}
gboolean webra_api_camera_get_camprofile2_func(){return TRUE;}
gboolean webra_api_camera_get_cam_motion_profile_func(){return TRUE;}
gboolean webra_api_camera_get_cam_privacy_profile_func(){return TRUE;}
gboolean webra_api_camera_set_stream_func(){return TRUE;}
gboolean webra_api_camera_get_stream_func(){return TRUE;}
gboolean webra_api_camera_get_copy_setting_info_func(){return TRUE;}
gboolean webra_api_camera_get_cali_stat_func(){return TRUE;}
gboolean webra_api_camera_set_roi_func(){return TRUE;}
gboolean webra_api_camera_get_roi_func(){return TRUE;}
gboolean webra_api_camera_get_corridor_view_func(){return TRUE;}

// webra_api_list_camera_analysis.h
gboolean webra_api_camera_get_analysis_fr_config_func(){return TRUE;}
gboolean webra_api_camera_set_analysis_fr_config_func(){return TRUE;}
gboolean webra_api_camera_get_analysis_lpr_config_func(){return TRUE;}
gboolean webra_api_camera_set_analysis_lpr_config_func(){return TRUE;}
