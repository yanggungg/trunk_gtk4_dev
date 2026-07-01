#ifndef __WEBRA_API_LIST_OPENMODE_H__
#define __WEBRA_API_LIST_OPENMODE_H__
#if WEBRA_FEATURE_OPENMODE == TRUE
////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_mode_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_get_mode_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_openmode_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_openmode_chlist_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_openmode_list_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_openmode_stop_streaming_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_openmode_cancel_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_openmode_apply_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_openmode_finalize_installation_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_openmode_scan_camera_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_add_device_manual_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_add_vcamera_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_openmode_change_password_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_openmode_set_login_info_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_openmode_request_ip_assign_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_openmode_request_port_assign_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_openmode_set_preview_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_set_cam_openmode_set_channel_func();
WEBRA_HOST_RETURN_CODE webra_api_openmode_get_cam_openmode_ping_test_func();

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_openmode_set_mode_param[] = {
  {"mode",     WEBRA_PARAM_INT,     WEBRA_NOT_OPTIONAL,   0, 2, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_get_mode_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_openmode_param[] = {

  {"cam0_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam0_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam0_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam0_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam0_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam0_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam0_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam0_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam0_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam0_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam0_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam0_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam1_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam1_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam1_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam1_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam1_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam1_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam1_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam1_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam1_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam1_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam1_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam1_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam2_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam2_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam2_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam2_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam2_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam2_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam2_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam2_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam2_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam2_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam2_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam2_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam3_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam3_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam3_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam3_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam3_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam3_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam3_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam3_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam3_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam3_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam3_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam3_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  
#if WEBRA_FEATURE_CH > 4
  {"cam4_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam4_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam4_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam4_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam4_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam4_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam4_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam4_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam4_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam4_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam4_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam4_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam5_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam5_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam5_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam5_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam5_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam5_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam5_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam5_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam5_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam5_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam5_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam5_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam6_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam6_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam6_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam6_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam6_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam6_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam6_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam6_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam6_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam6_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam6_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam6_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam7_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam7_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam7_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam7_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam7_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam7_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam7_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam7_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam7_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam7_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam7_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam7_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  
#endif
#if WEBRA_FEATURE_CH > 8
  {"cam8_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam8_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam8_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam8_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam8_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam8_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam8_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam8_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam8_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam8_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam8_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam8_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam9_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam9_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam9_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam9_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam9_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam9_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam9_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam9_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam9_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam9_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam9_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam9_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam10_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam10_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam10_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam10_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam10_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam10_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam10_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam10_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam10_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam10_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam10_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam10_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam11_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam11_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam11_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam11_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam11_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam11_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam11_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam11_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam11_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam11_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam11_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam11_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam12_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam12_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam12_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam12_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam12_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam12_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam12_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam12_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam12_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam12_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam12_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam12_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam13_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam13_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam13_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam13_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam13_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam13_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam13_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam13_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam13_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam13_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam13_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam13_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam14_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam14_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam14_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam14_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam14_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam14_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam14_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam14_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam14_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam14_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam14_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam14_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam15_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam15_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam15_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam15_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam15_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam15_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam15_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam15_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam15_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam15_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam15_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam15_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  
#endif

#if WEBRA_FEATURE_CH > 16
  {"cam16_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam16_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam16_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam16_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam16_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam16_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam16_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam16_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam16_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam16_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam16_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam16_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam17_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam17_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam17_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam17_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam17_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam17_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam17_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam17_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam17_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam17_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam17_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam17_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam18_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam18_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam18_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam18_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam18_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam18_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam18_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam18_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam18_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam18_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam18_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam18_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam19_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam19_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam19_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam19_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam19_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam19_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam19_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam19_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam19_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam19_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam19_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam19_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam20_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam20_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam20_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam20_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam20_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam20_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam20_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam20_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam20_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam20_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam20_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam20_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam21_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam21_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam21_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam21_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam21_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam21_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam21_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam21_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam21_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam21_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam21_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam21_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam22_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam22_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam22_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam22_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam22_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam22_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam22_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam22_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam22_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam22_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam22_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam22_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam23_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam23_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam23_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam23_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam23_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam23_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam23_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam23_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam23_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam23_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam23_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam23_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},

  {"cam24_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam24_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam24_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam24_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam24_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam24_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam24_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam24_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam24_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam24_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam24_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam24_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam25_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam25_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam25_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam25_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam25_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam25_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam25_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam25_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam25_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam25_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam25_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam25_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam26_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam26_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam26_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam26_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam26_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam26_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam26_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam26_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam26_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam26_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam26_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam26_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam27_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam27_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam27_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam27_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam27_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam27_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam27_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam27_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam27_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam27_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam27_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam27_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam28_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam28_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam28_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam28_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam28_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam28_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam28_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam28_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam28_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam28_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam28_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam28_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam29_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam29_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam29_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam29_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam29_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam29_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam29_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam29_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam29_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam29_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam29_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam29_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam30_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam30_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam30_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam30_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam30_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam30_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam30_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam30_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam30_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam30_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam30_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam30_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  

  {"cam31_u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam31_p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam31_hostname",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam31_mac_addr",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 13, WEBRA_VALID_NONE},
  {"cam31_http_port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam31_rtsp_port",        WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam31_rtsp_addr_main",   WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam31_rtsp_addr_second", WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {"cam31_vcam_model",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"cam31_vcam",             WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"cam31_vcam_cnt",         WEBRA_PARAM_INT,      WEBRA_IS_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"cam31_eth_str",       WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  
#endif

  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_openmode_chlist_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_openmode_list_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_openmode_stop_streaming_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_openmode_cancel_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_openmode_apply_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_openmode_finalize_installation_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_openmode_scan_camera_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_add_device_manual_param[] = {
  {"host",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   1, 256, WEBRA_VALID_NONE},
  {"port",     WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},

  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_add_vcamera_param[] = {
  {"main",       WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   1, 64, WEBRA_VALID_NONE},
  {"second",     WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,    1, 64, WEBRA_VALID_NONE},
  {"model_name", WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   1, 64, WEBRA_VALID_NONE},

  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_openmode_change_password_param[] = {
  {"index",     WEBRA_PARAM_INT,     WEBRA_NOT_OPTIONAL,   -2147483646, 2147483646, WEBRA_VALID_NONE},
  {"p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   1, 64, WEBRA_VALID_NONE},

  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_openmode_set_login_info_param[] = {
  {"index",     WEBRA_PARAM_INT,     WEBRA_NOT_OPTIONAL,   -2147483646, 2147483646, WEBRA_VALID_NONE},
  {"u",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   1, 64, WEBRA_VALID_NONE},
  {"p",         WEBRA_PARAM_STRING,  WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},

  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_openmode_request_ip_assign_param[] = {
  {"index",     WEBRA_PARAM_INT,     WEBRA_NOT_OPTIONAL,   -2147483646, 2147483646, WEBRA_VALID_NONE},
  {"is_dhcp",   WEBRA_PARAM_UINT,     WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"ipaddr",    WEBRA_PARAM_UINT,     WEBRA_NOT_OPTIONAL,   0, 4294967295, WEBRA_VALID_NONE},
  {"mask",      WEBRA_PARAM_UINT,     WEBRA_NOT_OPTIONAL,   0, 4294967295, WEBRA_VALID_NONE},
  {"gw",        WEBRA_PARAM_UINT,     WEBRA_NOT_OPTIONAL,   0, 4294967295, WEBRA_VALID_NONE},
  {"dns1",      WEBRA_PARAM_UINT,     WEBRA_NOT_OPTIONAL,   0, 4294967295, WEBRA_VALID_NONE},
  {"dns2",      WEBRA_PARAM_UINT,     WEBRA_NOT_OPTIONAL,   0, 4294967295, WEBRA_VALID_NONE},

  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_openmode_request_port_assign_param[] = {
  {"index",      WEBRA_PARAM_INT,     WEBRA_NOT_OPTIONAL,   -2147483646, 2147483646, WEBRA_VALID_NONE},
  {"http_port",  WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {"rtsp_port",  WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL,   0, 65535, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_openmode_set_preview_param[] = {
  {"index",      WEBRA_PARAM_INT,     WEBRA_NOT_OPTIONAL,   -2147483646, 2147483646, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_set_cam_openmode_set_channel_param[] = {
  {"index",      WEBRA_PARAM_INT,     WEBRA_NOT_OPTIONAL,   -2147483646, 2147483646, WEBRA_VALID_NONE},
  {"ch",         WEBRA_PARAM_INT,     WEBRA_NOT_OPTIONAL,   0, 256, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_openmode_get_cam_openmode_ping_test_param[] = {
  {"host",     WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   1, 256, WEBRA_VALID_NONE},
  {NULL,}
};

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PROC webra_api_openmode_set_mode_proc = {
  webra_api_openmode_set_mode_param,
  &webra_api_openmode_set_mode_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_get_mode_proc = {
  webra_api_openmode_get_mode_param,
  &webra_api_openmode_get_mode_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_openmode_proc = {
  webra_api_openmode_set_cam_openmode_param,
  &webra_api_openmode_set_cam_openmode_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_openmode_chlist_proc = {
  webra_api_openmode_set_cam_openmode_chlist_param,
  &webra_api_openmode_set_cam_openmode_chlist_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_openmode_list_proc = {
  webra_api_openmode_set_cam_openmode_list_param,
  &webra_api_openmode_set_cam_openmode_list_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_openmode_stop_streaming_proc = {
  webra_api_openmode_set_cam_openmode_stop_streaming_param,
  &webra_api_openmode_set_cam_openmode_stop_streaming_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_openmode_cancel_proc = {
  webra_api_openmode_set_cam_openmode_cancel_param,
  &webra_api_openmode_set_cam_openmode_cancel_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_openmode_apply_proc = {
  webra_api_openmode_set_cam_openmode_apply_param,
  &webra_api_openmode_set_cam_openmode_apply_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_openmode_finalize_installation_proc = {
  webra_api_openmode_set_cam_openmode_finalize_installation_param,
  &webra_api_openmode_set_cam_openmode_finalize_installation_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_openmode_scan_camera_proc = {
  webra_api_openmode_set_cam_openmode_scan_camera_param,
  &webra_api_openmode_set_cam_openmode_scan_camera_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_add_device_manual_proc = {
  webra_api_openmode_set_cam_add_device_manual_param,
  &webra_api_openmode_set_cam_add_device_manual_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_add_vcamera_proc = {
  webra_api_openmode_set_cam_add_vcamera_param,
  &webra_api_openmode_set_cam_add_vcamera_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_openmode_change_password_proc = {
  webra_api_openmode_set_cam_openmode_change_password_param,
  &webra_api_openmode_set_cam_openmode_change_password_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_openmode_set_login_info_proc = {
  webra_api_openmode_set_cam_openmode_set_login_info_param,
  &webra_api_openmode_set_cam_openmode_set_login_info_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_openmode_request_ip_assign_proc = {
  webra_api_openmode_set_cam_openmode_request_ip_assign_param,
  &webra_api_openmode_set_cam_openmode_request_ip_assign_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_openmode_request_port_assign_proc = {
  webra_api_openmode_set_cam_openmode_request_port_assign_param,
  &webra_api_openmode_set_cam_openmode_request_port_assign_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_openmode_set_preview_proc = {
  webra_api_openmode_set_cam_openmode_set_preview_param,
  &webra_api_openmode_set_cam_openmode_set_preview_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_set_cam_openmode_set_channel_proc = {
  webra_api_openmode_set_cam_openmode_set_channel_param,
  &webra_api_openmode_set_cam_openmode_set_channel_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_openmode_get_cam_openmode_ping_test_proc = {
  webra_api_openmode_get_cam_openmode_ping_test_param,
  &webra_api_openmode_get_cam_openmode_ping_test_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

////////////////////////////////////////////////////////////////////////////////
#endif

#endif // __WEBRA_API_LIST_OPENMODE_H__
