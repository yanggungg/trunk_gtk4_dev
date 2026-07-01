#ifndef __WEBRA_API_LIST_JPEG_H__
#define __WEBRA_API_LIST_JPEG_H__

////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_jpeg_get_path_func();
WEBRA_HOST_RETURN_CODE webra_api_jpeg_get_raw_func();
WEBRA_HOST_RETURN_CODE webra_api_jpeg_get_motion_jpeg_func();

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_jpeg_get_path_param[] = {
  {"ch", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 63, WEBRA_VALID_NONE},
  {"openmode", WEBRA_PARAM_INT, WEBRA_IS_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_jpeg_get_raw_param[] = {
  {"channel",            WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 63, WEBRA_VALID_NONE},
  {"year",        WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   1980, 2036, WEBRA_VALID_NONE},
  {"month",       WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 12, WEBRA_VALID_NONE},
  {"day",         WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 31, WEBRA_VALID_NONE},
  {"hour",        WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 24, WEBRA_VALID_NONE},
  {"minute",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"second",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_jpeg_get_motion_jpeg_param[] = {
  {NULL,}
};

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PROC webra_api_jpeg_get_path_proc = {
  webra_api_jpeg_get_path_param,
  &webra_api_jpeg_get_path_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_jpeg_get_raw_proc = {
  webra_api_jpeg_get_raw_param,
  &webra_api_jpeg_get_raw_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_jpeg_get_motion_jpeg_proc = {
  webra_api_jpeg_get_motion_jpeg_param,
  &webra_api_jpeg_get_motion_jpeg_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};


////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_API_LIST_JPEG_H__
