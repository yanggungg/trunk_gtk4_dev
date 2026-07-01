#include "webra_host.h"
#include "webra_host_api.h"

#include "scm.h"

  WEBRA_HOST_RETURN_CODE
webra_api_test_get_func()
{
  zlog_debug(webra_log_get_host_zc(),"webra_api_test_get_func call!\n");

  webra_return_string("string", "test string");

  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////

  WEBRA_HOST_RETURN_CODE
webra_api_test_post_func()
{
  zlog_debug(webra_log_get_host_zc(),"webra_api_test_post_func call!\n");
  zlog_debug(webra_log_get_host_zc(),"input string %s", webra_param_string("string"));

  webra_return_string("string", "return string");

  gint mask;
  webra_host_api_get_authority_mask("test_post", &mask);
  zlog_debug(webra_log_get_host_zc(),"test_post mask : %x", mask);

  webra_host_api_set_authority_mask("test_post", 16);
  zlog_debug(webra_log_get_host_zc(),"set mask 16 [%x]", 16);
  webra_host_api_get_authority_mask("test_post", &mask);
  zlog_debug(webra_log_get_host_zc(),"test_post mask : %x", mask);

  webra_host_api_set_authority("test_post", AUTH_IDX_LIVE, FALSE);
  zlog_debug(webra_log_get_host_zc(),"set mask 0 to FALSE");
  webra_host_api_get_authority_mask("test_post", &mask);
  zlog_debug(webra_log_get_host_zc(),"test_post mask : %x", mask);
  zlog_debug(webra_log_get_host_zc(),"test_post mask : %d", webra_host_api_get_authority("test_post", AUTH_IDX_LIVE));

  webra_host_api_set_authority("test_post", AUTH_IDX_LIVE, TRUE);
  zlog_debug(webra_log_get_host_zc(),"set mask 0 to TRUE");
  webra_host_api_get_authority_mask("test_post", &mask);
  zlog_debug(webra_log_get_host_zc(),"test_post mask : %x", mask);
  zlog_debug(webra_log_get_host_zc(),"test_post mask : %d", webra_host_api_get_authority("test_post", AUTH_IDX_LIVE));

  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////

  WEBRA_HOST_RETURN_CODE
webra_api_test_session_func()
{
  zlog_debug(webra_log_get_host_zc(),"webra_api_test_session_func call!\n");
  zlog_debug(webra_log_get_host_zc(),"session1 %s", webra_param_string("session1"));
  zlog_debug(webra_log_get_host_zc(),"session1 %s", webra_param_string("session1"));
  zlog_debug(webra_log_get_host_zc(),"session1 %s", webra_param_string("session1"));

  webra_return_string("ret1", "abc");
  webra_return_string("ret2", "def");
  webra_return_string("ret3", "ghi");
  return TRUE;
}

///////////////////////////////////////
//
#ifndef DOWNLOAD_DB_FILE_PATH
#define DOWNLOAD_DB_FILE_PATH "/tmp/dbfile"
#endif

  WEBRA_HOST_RETURN_CODE
webra_api_test_download_func()
{
  zlog_debug(webra_log_get_host_zc(),"webra_api_test_download_func call!\n");

  zlog_debug(webra_log_get_host_zc(),"filename=%s", webra_param_string("filename"));
  g_message("*****************************\n");
  g_message("*****************************\n");
  g_message("*****************************\n");
  g_message("*****************************\n");
  g_message("*****************************\n");
  g_message("*****************************\n");
  g_message("*****************************\n");
  g_message("*****************************\n");
  g_message("*****************************\n");
  g_message("*****************************\n");
  g_message("%s",webra_param_string("filename"));
  scm_export_db(DOWNLOAD_DB_FILE_PATH);

  webra_return_string("filepath", DOWNLOAD_DB_FILE_PATH);
  webra_return_string("filename", webra_param_string("filename"));

  return TRUE;
}

