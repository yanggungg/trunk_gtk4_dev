#ifndef __WEBRA_API_LIST_DMVA_H__
#define __WEBRA_API_LIST_DMVA_H__

////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_dmva_get_all_channel_xml_func();
WEBRA_HOST_RETURN_CODE webra_api_dmva_get_xml_func();
WEBRA_HOST_RETURN_CODE webra_api_dmva_get_channel_xml_func();
WEBRA_HOST_RETURN_CODE webra_api_dmva_set_channel_xml_func();
WEBRA_HOST_RETURN_CODE webra_api_dmva_reset_func();
WEBRA_HOST_RETURN_CODE webra_api_dmva_support_func();
WEBRA_HOST_RETURN_CODE webra_api_aibox_connect_func();
WEBRA_HOST_RETURN_CODE webra_api_aibox_ip_setup_func();

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_dmva_get_all_channel_xml_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_dmva_get_xml_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 63, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_dmva_get_channel_xml_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 63, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_dmva_set_channel_xml_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 63, WEBRA_VALID_NONE},
  {"xml", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 999999, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_dmva_reset_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 63, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_dmva_support_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_aibox_connect_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 63, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_aibox_ip_setup_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 63, WEBRA_VALID_NONE},
  {NULL,}
};
////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PROC webra_api_dmva_get_all_channel_xml_proc = {
  webra_api_dmva_get_all_channel_xml_param,
  &webra_api_dmva_get_all_channel_xml_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_dmva_get_xml_proc = {
  webra_api_dmva_get_xml_param,
  &webra_api_dmva_get_xml_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_dmva_get_channel_xml_proc = {
  webra_api_dmva_get_channel_xml_param,
  &webra_api_dmva_get_channel_xml_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_dmva_set_channel_xml_proc = {
  webra_api_dmva_set_channel_xml_param,
  &webra_api_dmva_set_channel_xml_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_dmva_reset_proc = {
  webra_api_dmva_reset_param,
  &webra_api_dmva_reset_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_dmva_support_proc = {
  webra_api_dmva_support_param,
  &webra_api_dmva_support_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_aibox_connect_proc = {
  webra_api_aibox_connect_param,
  &webra_api_aibox_connect_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_aibox_ip_setup_proc = {
  webra_api_aibox_ip_setup_param,
  &webra_api_aibox_ip_setup_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_API_LIST_DMVA_H__
