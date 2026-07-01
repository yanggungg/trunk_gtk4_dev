#include "webra_host.h"
#include "webra_host_api.h"
#include "proxy_cli.h"
#include "nf_timer.h"
#include "iux_msg.h"
#include "scm.h"

////////////////////////////////////////////////////////////////////////////////
#define TIME_BUFF_SIZE 32
#define DOWNLOAD_DB_FILENAME "system_data"
#define WEB_DATETIME_FORMAT "%y%m%d_%H%M%S"
#define DataBufSize (1024*64)

#define UPLOAD_DB_FILE_PATH "/tmp/uploaded_sysdb.ndb"
#define DOWNLOAD_DB_FILE_PATH "/tmp/system_data.ndb"
#define EXPORT_DB_FILE_PATH "/tmp/%s.ndb"

  WEBRA_HOST_RETURN_CODE
webra_api_server_system_get_sysdb_func()
{
  gchar export_file_path[1024];

  snprintf(export_file_path, sizeof(export_file_path), EXPORT_DB_FILE_PATH, webra_param_string("filename"));
  zlog_debug(webra_log_get_host_zc(),"filename=%s", export_file_path);

  scm_export_db(export_file_path);

  webra_return_string("filepath", export_file_path);
  webra_return_string("filename", webra_param_string("filename"));

  return TRUE;
}


  WEBRA_HOST_RETURN_CODE
webra_api_server_system_set_sysdb_func()
{
   gchar * filepath = webra_param_string("filepath");

   scm_import_db(filepath, INFY_SYSTEM_DATA_LOAD_NOTIFY);

   webra_return_string("result", "success");

  return TRUE;
}

  WEBRA_HOST_RETURN_CODE
webra_api_server_system_factory_func()
{

  scm_run_factory_default(IRET_FACTORY_DEFAULT_NOTIFY);

  return TRUE;
}


////////////////////////////////////////////////////////////////////////////////
