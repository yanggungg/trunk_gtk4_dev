#ifndef __WEBRA_API_LIST_STORAGE_H__
#define __WEBRA_API_LIST_STORAGE_H__


////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_storage_disk_count_func();
WEBRA_HOST_RETURN_CODE webra_api_storage_disk_capacity_func();
WEBRA_HOST_RETURN_CODE webra_api_storage_disk_usage_func();
WEBRA_HOST_RETURN_CODE webra_api_storage_disk_smart_func();
WEBRA_HOST_RETURN_CODE webra_api_storage_disk_format_func();

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_storage_disk_count_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_storage_disk_capacity_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_storage_disk_usage_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_storage_disk_smart_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_storage_disk_format_param[] = {
  {"user_id",     WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 36, WEBRA_VALID_NONE},
  {"passwd",     WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 36, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PROC webra_api_storage_disk_count_proc = {
  webra_api_storage_disk_count_param,
  &webra_api_storage_disk_count_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_storage_disk_capacity_proc = {
  webra_api_storage_disk_capacity_param,
  &webra_api_storage_disk_capacity_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_storage_disk_usage_proc = {
  webra_api_storage_disk_usage_param,
  &webra_api_storage_disk_usage_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_storage_disk_smart_proc = {
  webra_api_storage_disk_smart_param,
  &webra_api_storage_disk_smart_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_storage_disk_format_proc = {
  webra_api_storage_disk_format_param,
  &webra_api_storage_disk_format_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

////////////////////////////////////////////////////////////////////////////////
/// webra_api_storage_media_list.c
///
WEBRA_HOST_RETURN_CODE webra_api_storage_media_list_func();

WEBRA_API_PARAM webra_api_storage_media_list_param[] = {
  {NULL,}
};

WEBRA_API_PROC webra_api_storage_media_list_proc = {
  webra_api_storage_media_list_param,
  &webra_api_storage_media_list_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
////////////////////////////////////////////////////////////////////////////////
#endif // __WEBRA_API_LIST_STORAGE_H__
