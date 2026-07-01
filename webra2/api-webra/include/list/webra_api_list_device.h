#ifndef __WEBRA_API_LIST_DEVICE_H__
#define __WEBRA_API_LIST_DEVICE_H__

////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_device_max_channel_func();
WEBRA_HOST_RETURN_CODE webra_api_device_sig_type_func();
WEBRA_HOST_RETURN_CODE webra_api_device_get_sensor_info_func();
WEBRA_HOST_RETURN_CODE webra_api_device_get_model_info_func();
WEBRA_HOST_RETURN_CODE webra_api_device_get_status_func();
WEBRA_HOST_RETURN_CODE webra_api_device_get_covert_func();

WEBRA_HOST_RETURN_CODE webra_api_device_get_vloss_notify_func();
WEBRA_HOST_RETURN_CODE webra_api_device_get_sensor_notify_func();
WEBRA_HOST_RETURN_CODE webra_api_device_get_alarm_notify_func();
WEBRA_HOST_RETURN_CODE webra_api_device_get_motion_notify_func();
WEBRA_HOST_RETURN_CODE webra_api_device_get_dlva_counter_notify_func();

WEBRA_HOST_RETURN_CODE webra_api_device_capability_func();

WEBRA_HOST_RETURN_CODE webra_api_device_activated_license_func();
WEBRA_HOST_RETURN_CODE webra_api_device_supported_va_func();

WEBRA_HOST_RETURN_CODE webra_api_device_get_ai_ruledata_changed_func();
WEBRA_HOST_RETURN_CODE webra_api_device_get_aibox_trouble_func();

WEBRA_HOST_RETURN_CODE webra_api_device_send_boot_event_func();

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_device_max_channel_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_device_sig_type_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_device_get_sensor_info_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_device_get_model_info_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_device_get_status_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_device_get_covert_param[] = {
  /*{"login_user", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},*/
  {NULL,}
};

WEBRA_API_PARAM webra_api_device_get_vloss_notify_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_device_get_sensor_notify_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_device_get_alarm_notify_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_device_get_motion_notify_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_device_get_dlva_counter_notify_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_device_capability_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_device_activated_license_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_device_supported_va_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_device_get_ai_ruledata_changed_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_device_get_aibox_trouble_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_device_send_boot_event_param[] = {
  {"status", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, -1, 16, WEBRA_VALID_NONE},
  {NULL,}
};
////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PROC webra_api_device_max_channel_proc = {
  webra_api_device_max_channel_param,
  &webra_api_device_max_channel_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_sig_type_proc = {
  webra_api_device_sig_type_param,
  &webra_api_device_sig_type_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_get_sensor_info_proc = {
  webra_api_device_get_sensor_info_param,
  &webra_api_device_get_sensor_info_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_get_model_info_proc = {
  webra_api_device_get_model_info_param,
  &webra_api_device_get_model_info_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_get_status_proc = {
  webra_api_device_get_status_param,
  &webra_api_device_get_status_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_get_covert_proc = {
  webra_api_device_get_covert_param,
  &webra_api_device_get_covert_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_get_vloss_notify_proc = {
  webra_api_device_get_vloss_notify_param,
  &webra_api_device_get_vloss_notify_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_get_sensor_notify_proc = {
  webra_api_device_get_sensor_notify_param,
  &webra_api_device_get_sensor_notify_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_get_alarm_notify_proc = {
  webra_api_device_get_alarm_notify_param,
  &webra_api_device_get_alarm_notify_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_get_motion_notify_proc = {
  webra_api_device_get_motion_notify_param,
  &webra_api_device_get_motion_notify_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_get_dlva_counter_notify_proc = {
  webra_api_device_get_dlva_counter_notify_param,
  &webra_api_device_get_dlva_counter_notify_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};


WEBRA_API_PROC webra_api_device_capability_proc = {
  webra_api_device_capability_param,
  &webra_api_device_capability_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_activated_license_proc = {
  webra_api_device_activated_license_param,
  &webra_api_device_activated_license_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_supported_va_proc = {
  webra_api_device_supported_va_param,
  &webra_api_device_supported_va_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_get_ai_ruledata_changed_proc = {
  webra_api_device_get_ai_ruledata_changed_param,
  &webra_api_device_get_ai_ruledata_changed_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_get_aibox_trouble_proc = {
  webra_api_device_get_aibox_trouble_param,
  webra_api_device_get_aibox_trouble_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_device_send_boot_event_proc = {
  webra_api_device_send_boot_event_param,
  webra_api_device_send_boot_event_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_API_LIST_DEVICE_H__
