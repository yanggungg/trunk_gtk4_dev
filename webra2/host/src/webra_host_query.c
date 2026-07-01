#include "webra_host_query.h"
#include "webra_host_db.h"
#include "webra_host_api_auth.h"
#include "webra_host_socket.h"
#include "webra_host_return.h"
#include "webra_host_json.h"
#include "webra_host_log.h"

// api
#include "webra_host_api.h"

////////////////////////////////////////////////////////////////////////////////

  gboolean
webra_host_query_init()
{
  __FUNC_IN__
  zlog_info(webra_log_get_host_zc(),"webra_host_query_init initialize");

  webra_host_db_init();
  webra_api_init();

  return TRUE;
}

  gboolean
webra_host_query_main(GString* query_string)
{
  __FUNC_IN__
  gboolean ret = 1;
  WEBRA_HOST_RETURN_CODE webra_host_ret = WEBRA_HOST_RETURN_SUCCESS,
                   temp_ret;

  gint    query_count, count;
  gchar   sequence_buff[G_ASCII_DTOSTR_BUF_SIZE],
          *return_string;
  gboolean requires_password_init_check = FALSE;

  json_t  *webapi_permissions;

  json_t  *query_json,
          *query_unit_json,
          *return_json,
          *env_json;

  const gchar *type_string,
              *key_string,
              *_query_string;

  zlog_debug(webra_log_get_host_zc(),"query_string length : %d", query_string->len);
  query_json = webra_host_json_load(query_string);
  env_json = webra_host_json_get_object(query_json, "envvar");

#if defined(_SUPPORT_PSTI)
  requires_password_init_check = (
    strcmp( webra_db_get_string("usr.U0.pass") , "1234") == 0
	);
#endif

#if 0
  zlog_debug(webra_log_get_host_zc(),"------ PARAM ------");
  webra_host_json_dump(query_json);
  zlog_debug(webra_log_get_host_zc(),"-------------------");
  webra_host_json_dump(env_json);
  zlog_debug(webra_log_get_host_zc(),"-------------------");
#endif

  query_string = g_string_erase(query_string, 0, -1);

  webra_host_env_init(env_json);
  webra_host_return_init();

  webapi_permissions = webra_host_json_get_array(query_json, "permission");
  query_count = (gint)webra_host_json_get_integer(query_json, "query_count");


  if( !webra_host_api_isallowed(webapi_permissions) ) {
    webra_host_ret = WEBRA_HOST_RETURN_NO_AUTH;
    query_count = 0;
  }

  for (count = 0 ; count < query_count ; count += 1) {

    g_snprintf(sequence_buff, sizeof(sequence_buff), "%d", count);

    query_unit_json = json_object_get(query_json, sequence_buff);
    if (!json_is_object(query_unit_json)) {
      continue;
    }

    if(webra_host_api_scm_completed_check()) {
      ret = WEBRA_HOST_RETURN_INTERNEL_ERROR;
      webra_host_return_log("SCM Not Ready! - [%s] API", query_string);
      continue;
    }

    // TODO: valid query.
    type_string = webra_host_json_get_string(query_unit_json, "type");
    key_string = webra_host_json_get_string(query_unit_json, "key");
    _query_string = webra_host_json_get_string(query_unit_json, "query");

    zlog_debug(webra_log_get_host_zc(),"=================================================================\n");
    zlog_debug(webra_log_get_host_zc(),"type_string : %s", type_string);
    zlog_debug(webra_log_get_host_zc(),"key_string : %s", key_string);
    // webra_log(webra_log_get_host_zc(),"_query_string : %s", _query_string);

    webra_host_return_set(key_string);

    if (requires_password_init_check == TRUE 
        && strcmp(_query_string, "time/get_time") != 0
        && strcmp(_query_string, "sys.date.tz_index") != 0
        && strcmp(_query_string, "sys.date.daylight") != 0
        && strcmp(_query_string, "time/timezone/list") != 0
        && strcmp(_query_string, "time/timezone/info") != 0
        && strcmp(_query_string, "time/timezone/ax_info") != 0
        && strcmp(_query_string, "sys.security.enhanced_pw") != 0
        && strcmp(_query_string, "sys.info.vendor") != 0
        && strcmp(_query_string, "user/is_default_pw") != 0
        && strcmp(_query_string, "device/dvr_status") != 0
        && strcmp(_query_string, "user/set_pass_for_initpw") != 0
        && strcmp(_query_string, "logoff") != 0
    ) {
      webra_host_ret = WEBRA_HOST_NOT_INITIALIZED_PASSWORD;
    } else if (strcmp(type_string, "DBGET") == 0) {
      temp_ret = webra_host_db_get(query_unit_json);
      if (webra_host_ret == WEBRA_HOST_RETURN_SUCCESS) {
        webra_host_ret = temp_ret;
      }

    } else if (strcmp(type_string, "DBSET") == 0) {
      if(webra_host_api_setup_save_check() == NF_DVR_STATUS_LIVE){
        temp_ret = webra_host_db_set(query_unit_json);
        if (webra_host_ret == WEBRA_HOST_RETURN_SUCCESS) {
          webra_host_ret = temp_ret;
        }
      } else {
        if(webra_host_api_setup_save_check() == NF_DVR_STATUS_SETUP){
          webra_host_ret = WEBRA_HOST_RETURN_DVR_IN_SETUP;
        } else {
          webra_host_ret = WEBRA_HOST_RETURN_DVR_IN_ARCH;
        }
      }

    } else if (strcmp(type_string, "API") == 0 ||
              strcmp(type_string, "SESSION") == 0) {
      temp_ret = webra_api_main(query_unit_json);
      if (temp_ret != WEBRA_HOST_RETURN_SUCCESS && temp_ret != TRUE) {
        zlog_error(webra_log_get_host_zc(),"[QUERY] ret[%d]key[%s] Error return", temp_ret, key_string);
      }
      if (webra_host_ret == WEBRA_HOST_RETURN_SUCCESS) {
        webra_host_ret = temp_ret;
      }

    } else if (strcmp(type_string, "SYSDBFIRE") == 0) {
      if(webra_host_api_setup_save_check() == NF_DVR_STATUS_LIVE){
        temp_ret = webra_host_db_sysdbfire(query_unit_json);
        if (webra_host_ret == WEBRA_HOST_RETURN_SUCCESS) {
          webra_host_ret = temp_ret;
        }
      } else {
        if(webra_host_api_setup_save_check() == NF_DVR_STATUS_SETUP){
          webra_host_ret = WEBRA_HOST_RETURN_DVR_IN_SETUP;
        } else {
          webra_host_ret = WEBRA_HOST_RETURN_DVR_IN_ARCH;
        }
      }
    } else if (strcmp(type_string, "LOGPUT") == 0) {
      if(webra_host_api_setup_save_check() == NF_DVR_STATUS_LIVE){
        temp_ret = webra_host_db_logput(query_unit_json);
        if (webra_host_ret == WEBRA_HOST_RETURN_SUCCESS) {
          webra_host_ret = temp_ret;
        }
      } else {
        if(webra_host_api_setup_save_check() == NF_DVR_STATUS_SETUP){
          webra_host_ret = WEBRA_HOST_RETURN_DVR_IN_SETUP;
        } else {
          webra_host_ret = WEBRA_HOST_RETURN_DVR_IN_ARCH;
        }
      }
    } else {
      zlog_error(webra_log_get_host_zc(),"unknown type");
      zlog_error(webra_log_get_host_zc(),"Request type invalid [%s]", type_string);
      webra_host_return_log("[QUERY] [%s] Request type invalid", type_string);
      webra_host_ret = WEBRA_HOST_RETURN_INTERNEL_ERROR;
    }
  }

  webra_host_return_http_status(webra_host_ret);

  return_json = webra_host_return_get_list();
  return_string = webra_host_json_dump_string(return_json);

  //webra_host_json_dump(return_json);

  g_string_printf(query_string, "%s", return_string);
  g_free(return_string);

  json_decref(query_json);
  webra_host_return_free();
  webra_host_env_free();


  return ret;
}
////////////////////////////////////////////////////////////////////////////////
