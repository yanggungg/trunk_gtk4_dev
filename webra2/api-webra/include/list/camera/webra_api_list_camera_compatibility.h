#ifndef __WEBRA_API_LIST_CAMERA_COMPATIBILITY_H__
#define __WEBRA_API_LIST_CAMERA_COMPATIBILITY_H__

////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_camera_compatibility_get_exposure_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_compatibility_get_image_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_compatibility_get_focus_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_compatibility_set_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_compatibility_button_cmd_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_get_stream_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_set_stream_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_get_copy_setting_info_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_poe_control_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_get_cali_stat_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_get_roi_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_set_roi_func();
WEBRA_HOST_RETURN_CODE webra_api_camera_get_corridor_view_func();
////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_camera_compatibility_get_exposure_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_compatibility_get_image_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_compatibility_get_focus_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_compatibility_set_param[] = {
  {"ch", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},

  //image
  {"brightness", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"contrast", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"sharpness", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"color", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"tint", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"mirror", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"nearlimit", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"farlimit", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"defaultspeed", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"abposition", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"abspeed", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"redistance", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"respeed", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"cospeed", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"focus", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"wb", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"crgain", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"cbgain", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"mwb", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"focus_limit", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"stabilizer", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"ir_correction", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},

  //exposure
  {"mode", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 33554432, WEBRA_VALID_NONE},
  {"priority", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"blc", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"blclevel", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"minetime", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, -60, 2000000, WEBRA_VALID_NONE},
  {"maxetime", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, -60, 2000000, WEBRA_VALID_NONE},
  {"etime", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, -60, 2000000, WEBRA_VALID_NONE},
  {"mingain", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"maxgain", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"gain", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"maxiris", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"miniris", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"iris", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"slowshutter", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"maxagc", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"dc_iris", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"wdr", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 536870912, WEBRA_VALID_NONE},
  {"wdrlevel", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"dnr", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},

  {"antiflicker", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"antiflicker_motion", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"antiflicker_auto_off", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"antiflicker_motion_off", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},

  {"max_shutter_50", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"max_shutter_60", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"max_shutter_off", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"max_shutter_motion_off", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"max_shutter_motion_off_on", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"max_shutter_auto_off_off", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"max_shutter_auto_off_on", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"max_shutter_auto_off_on_tv", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},

  {"base_shutter", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},

  {"ircut", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"dnn_toggle", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"adaptive_ir", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"dnn_sense_ntod", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"dnn_sense_dton", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},

  {"dnn_start_hour", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"dnn_start_min", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"dnn_end_hour", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"dnn_end_min", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},

  {"defog", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"hlc", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"ircutm", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},

  {"dc_iris_motion", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},

  {"illumination_level", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},
  {"illumination_ctrl", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 131072, WEBRA_VALID_NONE},

  //focus
  {"dnn_comp_mode", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"tem_comp_mode", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_compatibility_button_cmd_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {"cmd", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_get_stream_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_set_stream_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {"corridor/value", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 2, WEBRA_VALID_NONE},
  {"bitrate/max/current/0", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 10000, WEBRA_VALID_NONE},
  {"bitrate/max/current/1", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 10000, WEBRA_VALID_NONE},
  {"bitrate/max/current/2", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 10000, WEBRA_VALID_NONE},
  {"bitrate/min/current/0", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 10000, WEBRA_VALID_NONE},
  {"bitrate/min/current/1", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 10000, WEBRA_VALID_NONE},
  {"bitrate/min/current/2", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 10000, WEBRA_VALID_NONE},
  {"bitrate_ctrl/current/0", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 6, WEBRA_VALID_NONE},
  {"bitrate_ctrl/current/1", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 6, WEBRA_VALID_NONE},
  {"bitrate_ctrl/current/2", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 6, WEBRA_VALID_NONE},
  {"fps/current/0", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 1, 30, WEBRA_VALID_NONE},
  {"fps/current/1", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 1, 30, WEBRA_VALID_NONE},
  {"fps/current/2", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 1, 30, WEBRA_VALID_NONE},
  {"resolution/current/0", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 2, WEBRA_VALID_NONE},
  {"resolution/current/1", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 2, WEBRA_VALID_NONE},
  {"resolution/current/2", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 2, WEBRA_VALID_NONE},
  {"vcodec/current/0", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 6, WEBRA_VALID_NONE},
  {"vcodec/current/1", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 6, WEBRA_VALID_NONE},
  {"vcodec/current/2", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 6, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_get_copy_setting_info_param[] = {
  {"ch", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_poe_control_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {"is_on", WEBRA_PARAM_BOOLEAN, WEBRA_NOT_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_get_cali_stat_param[] = {
  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_get_roi_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_set_roi_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {"mode", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 4, WEBRA_VALID_NONE},
  {"quality", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 2, WEBRA_VALID_NONE},
  {"area/0/level", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"area/0/tx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/0/ty", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/0/bx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/0/by", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/1/level", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"area/1/tx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/1/ty", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/1/bx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/1/by", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/2/level", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"area/2/tx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/2/ty", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/2/bx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/2/by", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/3/level", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"area/3/tx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/3/ty", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/3/bx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/3/by", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/4/level", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"area/4/tx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/4/ty", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/4/bx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/4/by", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/5/level", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"area/5/tx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/5/ty", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/5/bx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/5/by", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/6/level", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"area/6/tx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/6/ty", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/6/bx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/6/by", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/7/level", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"area/7/tx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/7/ty", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 15, WEBRA_VALID_NONE},
  {"area/7/bx", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},
  {"area/7/by", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 16, WEBRA_VALID_NONE},

  {NULL,}
};
WEBRA_API_PARAM webra_api_camera_get_corridor_view_param[] = {
  {NULL,}
};
////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PROC webra_api_camera_compatibility_get_exposure_proc = {
  webra_api_camera_compatibility_get_exposure_param,
  &webra_api_camera_compatibility_get_exposure_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_compatibility_get_image_proc = {
  webra_api_camera_compatibility_get_image_param,
  &webra_api_camera_compatibility_get_image_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_compatibility_get_focus_proc = {
  webra_api_camera_compatibility_get_focus_param,
  &webra_api_camera_compatibility_get_focus_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_compatibility_set_proc = {
  webra_api_camera_compatibility_set_param,
  &webra_api_camera_compatibility_set_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_compatibility_button_cmd_proc = {
  webra_api_camera_compatibility_button_cmd_param,
  webra_api_camera_compatibility_button_cmd_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_get_stream_proc = {
  webra_api_camera_get_stream_param,
  webra_api_camera_get_stream_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_set_stream_proc = {
  webra_api_camera_set_stream_param,
  webra_api_camera_set_stream_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_get_copy_setting_info_proc = {
  webra_api_camera_get_copy_setting_info_param,
  webra_api_camera_get_copy_setting_info_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_poe_control_proc = {
  webra_api_camera_poe_control_param,
  webra_api_camera_poe_control_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_get_cali_stat_proc = {
  webra_api_camera_get_cali_stat_param,
  webra_api_camera_get_cali_stat_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_get_roi_proc = {
  webra_api_camera_get_roi_param,
  webra_api_camera_get_roi_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_set_roi_proc = {
  webra_api_camera_set_roi_param,
  webra_api_camera_set_roi_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_camera_get_corridor_view_proc = {
  webra_api_camera_get_corridor_view_param,
  webra_api_camera_get_corridor_view_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_API_LIST_CAMERA_COMPATIBILITY_H__
