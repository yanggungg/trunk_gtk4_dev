#ifndef __WEBRA_API_LIST_NOTIFY_H__
#define __WEBRA_API_LIST_NOTIFY_H__

#include "scm.h"

void webra_api_server_notify_info_deeplearning_event_notify(gint index, CMM_MESSAGE_T *cmm_msg);
void webra_api_server_notify_info_deeplearning_object_notify(gint index, CMM_MESSAGE_T *cmm_msg);
void webra_api_server_notify_info_ai_face_event_notify(gint index, CMM_MESSAGE_T *cmm_msg);
void webra_api_server_notify_info_ai_face_trackinfo_notify(gint index, CMM_MESSAGE_T *cmm_msg);
void webra_api_server_notify_info_ai_plateno_trackinfo_notify(gint index, CMM_MESSAGE_T *cmm_msg);

#if WEBRA_FEATURE_SCM == 1
////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_server_notify_func();
WEBRA_HOST_RETURN_CODE webra_api_notify_system_func();
////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_server_notify_param[] = {
  {"index", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, -1, 1000, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_notify_system_param[] = {
  {NULL,}
};

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PROC webra_api_server_notify_proc = {
  webra_api_server_notify_param,
  &webra_api_server_notify_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_notify_system_proc = {
  webra_api_notify_system_param,
  &webra_api_notify_system_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};


#endif // WEBRA_FEATURE_SCM == 1
////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_API_LIST_NOTIFY_H__
