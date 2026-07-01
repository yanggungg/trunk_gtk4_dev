#ifndef __WEBRA_API_LIST_CAMERA_MOTION_PROFILE_H__
#define __WEBRA_API_LIST_CAMERA_MOTION_PROFILE_H__

////////////////////////////////////////////////////////////////////////////////
typedef struct _WEB_PARAM_MOTION_PROFILE{
  
} WEB_PARAM_MOTION_PROFILE;

////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_camera_get_cam_motion_profile_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_get_cam_smart_motion_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_set_cam_smart_motion_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_get_cam_motion_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_set_cam_motion_func();
////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_camera_get_cam_motion_profile_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_camera_get_cam_smart_motion_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_camera_set_cam_smart_motion_param[] = {
  {"ch",  WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, WEBRA_FEATURE_CH, WEBRA_VALID_NONE},
  {"useSmartMotion", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"useSmartAlarmEvent", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"smartInterestObj", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 512, WEBRA_VALID_NONE},
  {NULL,}
};


WEBRA_API_PARAM webra_api_camera_get_cam_motion_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, WEBRA_FEATURE_CH, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_camera_set_cam_motion_param[] = {
{"ch"        ,WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, WEBRA_FEATURE_CH, WEBRA_VALID_NONE},
{"sense_d"   ,WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 9999, WEBRA_VALID_NONE},
{"sense_n"   ,WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 9999, WEBRA_VALID_NONE},
{"mini_d"    ,WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 9999, WEBRA_VALID_NONE},
{"mini_n"    ,WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 9999, WEBRA_VALID_NONE},
{"interval"  ,WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 1, 100, WEBRA_VALID_NONE},
{"area"      ,WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 396, 1400, WEBRA_VALID_NONE},
{"time_start",WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 23, WEBRA_VALID_NONE},
{"time_end"  ,WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 23, WEBRA_VALID_NONE},
  {NULL,}
};

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PROC webra_api_camera_get_cam_motion_profile_proc = {
  webra_api_camera_get_cam_motion_profile_param,
  webra_api_camera_get_cam_motion_profile_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_camera_get_cam_smart_motion_proc = {
  webra_api_camera_get_cam_smart_motion_param,
  webra_api_camera_get_cam_smart_motion_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_camera_set_cam_smart_motion_proc = {
  webra_api_camera_set_cam_smart_motion_param,
  webra_api_camera_set_cam_smart_motion_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_camera_get_cam_motion_proc = {
  webra_api_camera_get_cam_motion_param,
  webra_api_camera_get_cam_motion_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_camera_set_cam_motion_proc = {
  webra_api_camera_set_cam_motion_param,
  webra_api_camera_set_cam_motion_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_API_LIST_CAMERA_MOTION_PROFILE_H__
