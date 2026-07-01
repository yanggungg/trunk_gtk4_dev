#ifndef __WEBRA_API_LIST_STREAM_SESSION_H__
#define __WEBRA_API_LIST_STREAM_SESSION_H__

////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_stream_session_list_func();
WEBRA_HOST_RETURN_CODE webra_api_stream_session_disconnect_func();

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_stream_session_list_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_stream_session_disconnect_param[] = {
  {"idx", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 1, 100000, WEBRA_VALID_NONE},
  {NULL,}
};


////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PROC webra_api_stream_session_list_proc = {
  webra_api_stream_session_list_param,
  &webra_api_stream_session_list_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_stream_session_disconnect_proc = {
  webra_api_stream_session_disconnect_param,
  &webra_api_stream_session_disconnect_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_API_LIST_STREAM_SESSION_H__
