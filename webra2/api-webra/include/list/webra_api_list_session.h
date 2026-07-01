#ifndef __WEBRA_API_LIST_SESSION_H__
#define __WEBRA_API_LIST_SESSION_H__

////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_server_session_login_func();
WEBRA_HOST_RETURN_CODE webra_api_server_session_logoff_func();
WEBRA_HOST_RETURN_CODE webra_api_server_session_check_sessid_func();
WEBRA_HOST_RETURN_CODE webra_api_server_session_check_session_func();
WEBRA_HOST_RETURN_CODE webra_api_server_session_get_password_func();
WEBRA_HOST_RETURN_CODE webra_api_server_session_check_password_func();
WEBRA_HOST_RETURN_CODE webra_api_server_session_get_user_auth_info_func();
WEBRA_HOST_RETURN_CODE webra_api_server_session_check_user_password_with_auth_func();
////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_server_session_login_param[] = {
  {"userid",    WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 1, 64, WEBRA_VALID_NONE},
  {"passwd",    WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 1, 64, WEBRA_VALID_NONE},
  {"maxage",    WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL,  0, 100000, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_server_session_logoff_param[] = {
  {"sessid",    WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 1, 128, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_server_session_check_sessid_param[] = {
  {"sessid",    WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 1, 128, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_server_session_check_session_param[] = {
  {"update_time",    WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL,  0, 2000000000, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_server_session_get_password_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_server_session_check_password_param[] = {
  {"passwd",    WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 1, 64, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_server_session_get_user_auth_info_param[] = {
  {"flag",    WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 8, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_server_session_check_user_password_with_auth_param[] = {
  {"username",    WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 33, WEBRA_VALID_NONE},
  {"password",    WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 33, WEBRA_VALID_NONE},
  {"groupauth",    WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 9, WEBRA_VALID_NONE},
  {NULL,}
};
////////////////////////////////////////////////////////////////////////////////

WEBRA_API_PROC webra_api_server_session_login_proc = {
  webra_api_server_session_login_param,
  &webra_api_server_session_login_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_NONE,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_server_session_logoff_proc = {
  webra_api_server_session_logoff_param,
  &webra_api_server_session_logoff_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_NONE,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_server_session_check_sessid_proc = {
  webra_api_server_session_check_sessid_param,
  &webra_api_server_session_check_sessid_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_NONE,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_server_session_check_session_proc = {
  webra_api_server_session_check_session_param,
  &webra_api_server_session_check_session_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_NONE,
  WEBRA_AUTH_NONE
};


WEBRA_API_PROC webra_api_server_session_get_password_proc = {
  webra_api_server_session_get_password_param,
  &webra_api_server_session_get_password_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_NONE,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_server_session_check_password_proc = {
  webra_api_server_session_check_password_param,
  webra_api_server_session_check_password_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_NONE,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_server_session_get_user_auth_info_proc = {
  webra_api_server_session_get_user_auth_info_param,
  webra_api_server_session_get_user_auth_info_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_NONE,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_server_session_check_user_password_with_auth_proc = {
  webra_api_server_session_check_user_password_with_auth_param,
  webra_api_server_session_check_user_password_with_auth_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_NONE,
  WEBRA_AUTH_NONE
};

#endif // __WEBRA_API_LIST_SESSION_H__