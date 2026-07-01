#include "webra_host.h"
#include "webra_host_api.h"
#include "proxy_cli.h"
#include "nf_timer.h"
#include "iux_msg.h"
#include "nf_api_disk.h"

////////////////////////////////////////////////////////////////////////////////
#define LOG_FILE_PATH "/tmp/system_log.tar.gz"
#define LOG_FILE_NAME "system_log"
#define NANDLOG_PATH "/tmp/webra-info/nand.log"

  WEBRA_HOST_RETURN_CODE
webra_api_server_system_create_log_func()
{
  gboolean result;

  result = nf_sysman_create_sysinfo();

  webra_return_boolean("result", result);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_server_system_get_log_func()
{
  if(access(LOG_FILE_PATH, F_OK) != -1)
  {
    zlog_debug(webra_log_get_host_zc(),"filename=%s", webra_param_string("filename"));

    webra_return_boolean("result", TRUE);
    webra_return_string("filepath", LOG_FILE_PATH);
    webra_return_string("filename", webra_param_string("filename"));
  }
  else
  {
    webra_return_boolean("result", FALSE);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  gboolean
webra_api_server_system_create_nand_log_func()
{
__FUNC_IN__;
  
#ifdef _NVS2G01 || _NVS2G04 || _NVS2G08 || _NVS2G16
   nf_sysman_create_sysinfo();

   return WEBRA_HOST_RETURN_SUCCESS;
#endif


  gboolean ret = 0;
  //guint model = nf_sysman_get_model_type();

  ret = nf_get_nand_log();
  // webra_return_boolean("get_log", ret);
  // webra_return_string("log_path", NANDLOG_PATH);
  
  webra_return_string("filepath", NANDLOG_PATH);
  webra_return_string("filename", webra_param_string("filename"));

__FUNC_OUT__;
  return WEBRA_HOST_RETURN_SUCCESS;
}
////////////////////////////////////////////////////////////////////////////////
