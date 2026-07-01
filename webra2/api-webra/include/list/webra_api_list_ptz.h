#ifndef __WEBRA_API_LIST_PTZ_H__
#define __WEBRA_API_LIST_PTZ_H__
////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_ptz_ptzcontroller_func();
WEBRA_HOST_RETURN_CODE webra_api_ptz_status_func();
WEBRA_HOST_RETURN_CODE webra_api_ptz_get_preset_func();
WEBRA_HOST_RETURN_CODE webra_api_ptz_run_preset_func();
WEBRA_HOST_RETURN_CODE webra_api_ptz_get_tour_func();
WEBRA_HOST_RETURN_CODE webra_api_ptz_run_tour_func();

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_ptz_ptzcontroller_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 63, WEBRA_VALID_NONE},
  {"cmd", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 255, WEBRA_VALID_NONE},
  {"p0", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 255, WEBRA_VALID_NONE},
  {"p1", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 255, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_ptz_status_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_ptz_get_preset_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 63, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_ptz_get_tour_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_ptz_run_preset_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 63, WEBRA_VALID_NONE},
  {"cmd", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 255, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_ptz_run_tour_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 63, WEBRA_VALID_NONE},
  {"cmd", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 2, WEBRA_VALID_NONE},
  {NULL,}
};

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PROC webra_api_ptz_ptzcontroller_proc = {
  webra_api_ptz_ptzcontroller_param,
  &webra_api_ptz_ptzcontroller_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_ptz_status_proc = {
  webra_api_ptz_status_param,
  &webra_api_ptz_status_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_ptz_get_tour_proc = {
  webra_api_ptz_get_tour_param,
  &webra_api_ptz_get_tour_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_ptz_get_preset_proc = {
  webra_api_ptz_get_preset_param,
  &webra_api_ptz_get_preset_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_ptz_run_tour_proc = {
  webra_api_ptz_run_tour_param,
  &webra_api_ptz_run_tour_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_ptz_run_preset_proc = {
  webra_api_ptz_run_preset_param,
  &webra_api_ptz_run_preset_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_API_LIST_PTZ_H__
