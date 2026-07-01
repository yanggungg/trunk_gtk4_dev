#ifndef __WEBRA_API_LIST_CAMERA_CAMPROFILE_H__
#define __WEBRA_API_LIST_CAMERA_CAMPROFILE_H__

////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_camera_get_camprofile_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_get_camprofile2_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_get_ptz_support_func();
////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_camera_get_camprofile_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_camera_get_camprofile2_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_camera_get_ptz_support_param[] = {
  {NULL,}
};
////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PROC webra_api_camera_get_camprofile_proc = {
  webra_api_camera_get_camprofile_param,
  webra_api_camera_get_camprofile_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_camera_get_camprofile2_proc = {
  webra_api_camera_get_camprofile2_param,
  webra_api_camera_get_camprofile2_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_camera_get_ptz_support_proc = {
  webra_api_camera_get_ptz_support_param,
  webra_api_camera_get_ptz_support_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_API_LIST_CAMERA_CAMPROFILE_H__
