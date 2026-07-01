#ifndef __WEBRA_API_LIST_CAMERA_PTZCONTROL_H__
#define __WEBRA_API_LIST_CAMERA_PTZCONTROL_H__

////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_camera_get_cam_ptz_protocol_func();

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_camera_get_cam_ptz_protocol_param[] = {
  {NULL,}
};

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PROC webra_api_camera_get_cam_ptz_protocol_proc = {
  webra_api_camera_get_cam_ptz_protocol_param,
  &webra_api_camera_get_cam_ptz_protocol_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

#endif // __WEBRA_API_LIST_CAMERA_PTZCONTROL_H__
