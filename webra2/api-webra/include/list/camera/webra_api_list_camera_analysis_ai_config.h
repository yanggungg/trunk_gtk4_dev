
#ifndef __WEBRA_API_LIST_CAMERA_ANALYSIS_AI_CONFIG_H__
#define __WEBRA_API_LIST_CAMERA_ANALYSIS_AI_CONFIG_H__

WEBRA_HOST_RETURN_CODE webra_api_camera_get_analysis_ai_config_xml_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_set_analysis_ai_config_xml_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_get_analysis_counter_count_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_get_analysis_rule_setting_limit_func();

WEBRA_API_PARAM webra_api_camera_get_analysis_ai_config_xml_param[] = {
  {"channel", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, WEBRA_MAX_CHANNEL, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_set_analysis_ai_config_xml_param[] = {
  {"xml_data", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 60000, WEBRA_VALID_NONE},
  {"channel", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, WEBRA_MAX_CHANNEL, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_get_analysis_counter_count_param[] = {
  {"channel", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, WEBRA_MAX_CHANNEL, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_get_analysis_rule_setting_limit_param[] = {
  {"channel", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, WEBRA_MAX_CHANNEL, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PROC webra_api_camera_get_analysis_ai_config_xml_proc = {
  webra_api_camera_get_analysis_ai_config_xml_param,
  webra_api_camera_get_analysis_ai_config_xml_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_set_analysis_ai_config_xml_proc = {
  webra_api_camera_set_analysis_ai_config_xml_param,
  webra_api_camera_set_analysis_ai_config_xml_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_get_analysis_counter_count_proc = {
  webra_api_camera_get_analysis_counter_count_param,
  webra_api_camera_get_analysis_counter_count_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_get_analysis_rule_setting_limit_proc = {
  webra_api_camera_get_analysis_rule_setting_limit_param,
  webra_api_camera_get_analysis_rule_setting_limit_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

#endif