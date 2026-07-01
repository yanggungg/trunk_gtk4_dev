#ifndef __WEBRA_API_LIST_TIME_H__
#define __WEBRA_API_LIST_TIME_H__
#include "nf_util_time.h"
////////////////////////////////////////////////////////////////////////////////
// webra_api_time.c

// time/get_time
WEBRA_HOST_RETURN_CODE webra_api_time_get_time_func();
WEBRA_HOST_RETURN_CODE webra_api_time_get_time_data_func();
// time/set_time
WEBRA_HOST_RETURN_CODE webra_api_time_set_time_func();
WEBRA_HOST_RETURN_CODE webra_api_time_set_time_data_func();

WEBRA_API_PARAM webra_api_time_get_time_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_time_get_time_data_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_time_set_time_param[] = {
  {"time", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 4102444799, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_time_set_time_data_param[] = {
  {"auto_sync", WEBRA_PARAM_BOOLEAN, WEBRA_NOT_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"time_sync_off", WEBRA_PARAM_BOOLEAN, WEBRA_NOT_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"sync_time", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 23, WEBRA_VALID_NONE},
  {"timesvr", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 32, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PROC webra_api_time_get_time_proc = {
  webra_api_time_get_time_param,
  &webra_api_time_get_time_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_time_get_time_data_proc = {
  webra_api_time_get_time_data_param,
  &webra_api_time_get_time_data_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_time_set_time_proc = {
  webra_api_time_set_time_param,
  &webra_api_time_set_time_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_time_set_time_data_proc = {
  webra_api_time_set_time_data_param,
  &webra_api_time_set_time_data_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};


// sync/man
WEBRA_HOST_RETURN_CODE webra_api_time_sync_manual_func();

WEBRA_API_PARAM webra_api_time_sync_manual_param[] = {
  {NULL,}
};

WEBRA_API_PROC webra_api_time_sync_manual_proc = {
  webra_api_time_sync_manual_param,
  &webra_api_time_sync_manual_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

// sync/auto
WEBRA_HOST_RETURN_CODE webra_api_time_sync_auto_func();

WEBRA_API_PARAM webra_api_time_sync_auto_param[] = {
  {NULL,}
};

WEBRA_API_PROC webra_api_time_sync_auto_proc = {
  webra_api_time_sync_auto_param,
  &webra_api_time_sync_auto_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

////////////////////////////////////////////////////////////////////////////////
// webra_api_time_timezone.c

// time/timezone/list
WEBRA_HOST_RETURN_CODE webra_api_time_timezone_list_func();

WEBRA_API_PARAM webra_api_time_timezone_list_param[] = {
  {NULL,}
};

WEBRA_API_PROC webra_api_time_timezone_list_proc = {
  webra_api_time_timezone_list_param,
  &webra_api_time_timezone_list_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

// time/timezone/info
WEBRA_HOST_RETURN_CODE webra_api_time_timezone_info_func();

WEBRA_API_PARAM webra_api_time_timezone_info_param[] = {
  {NULL,}
};

WEBRA_API_PROC webra_api_time_timezone_info_proc = {
  webra_api_time_timezone_info_param,
  &webra_api_time_timezone_info_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

// time/timezone/ax_info
WEBRA_HOST_RETURN_CODE webra_api_time_timezone_ax_info_func();

WEBRA_API_PARAM webra_api_time_timezone_ax_info_param[] = {
  {NULL,}
};

WEBRA_API_PROC webra_api_time_timezone_ax_info_proc = {
  webra_api_time_timezone_ax_info_param,
  &webra_api_time_timezone_ax_info_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_HOST_RETURN_CODE webra_api_server_system_timezone_changed_func();

WEBRA_API_PARAM webra_api_server_system_timezone_changed_param[] = {
  {"tz_index", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 50, WEBRA_VALID_NONE},
  {"udd_use", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"dst_offset", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 2082725999, WEBRA_VALID_NONE},
  {"dst_start", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 2082725999, WEBRA_VALID_NONE},
  {"dst_end", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 2082725999, WEBRA_VALID_NONE},
  {"std_name", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 10, WEBRA_VALID_NONE},
  {"dst_name", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 10, WEBRA_VALID_NONE},
  //{"tformat", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 50, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PROC webra_api_server_system_timezone_changed_proc = {
  webra_api_server_system_timezone_changed_param,
  &webra_api_server_system_timezone_changed_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_API_LIST_TIME_H__
