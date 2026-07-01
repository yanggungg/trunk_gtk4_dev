#include "webra_client_api.h"

////////////////////////////////////////////////////////////////////////////////
json_t* _webra_unit_api_json;

////////////////////////////////////////////////////////////////////////////////

  gboolean
webra_client_unit_api_init(void)
{
  json_t*       json;
  json_error_t  error;
  gchar         file_path[256];

  g_sprintf(file_path, "%s%s", WEBRA_CLIENT_BASE_API_DIRECTORY, WEBRA_CLIENT_UNIT_API_FILE_NALE);

  json = json_load_file(file_path, 0, &error);
  if (!json) {
    zlog_error(webra_log_get_client_zc(),"webra_client_api_initialize error!");
    zlog_error(webra_log_get_client_zc(),"%s is not json file.", file_path);
    return FALSE;
  }

  _webra_unit_api_json = json;

  return TRUE;
}
////////////////////////////////////////////////////////////////////////////////
