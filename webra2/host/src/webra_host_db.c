#include "webra_host_db.h"
#include "webra_host_return.h"
#include "webra_host_server.h"
#include "webra_host_socket.h"
#include "nf_session.h"
#include "nf_auth.h"
#include "nf_logevtdef.h"
#include "nf_onvif_server.h"
#include "iux_afx.h"

#define __DEBUG_WEBRA_HOST_DB__DISABLED
guint WEBBASE_AI_RULEDATA_CHANGED = 0;

////////////////////////////////////////////////////////////////////////////////
static const gchar* webra_sysdb_category_dvr[] = {
  "sys",    // 0
  "net",    // 1
  "audio",  // 2
  "disk",   // 3
  "cam",    // 4
  "usr",    // 5
  "alarm",  // 6
  "act",    // 7
  "disp",   // 8
  "rec",    // 9
  "ipcam",  // 10
  "iprec",  // 11
  "ipact",  // 12
  NULL
};

////////////////////////////////////////////////////////////////////////////////

static gboolean webra_host_db_get_gvalue(const gchar* query);
static gboolean webra_host_db_set_gvalue(const gchar* query, json_t* param_json);
static void     webra_host_db_sysdb_change_callback(NF_NOTIFY_INFO *pinfo, gpointer data);
static void     webra_host_db_sysdb_change();
static void     webra_host_db_change_symboliclink_language_file();

////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_host_db_init()
{
  __FUNC_IN__
  zlog_debug(webra_log_get_host_zc(),"webra_host_db initialize");
  gulong callback_handler = 0;

  callback_handler = nf_notify_connect_cb( "sysdb_change", webra_host_db_sysdb_change_callback, NULL);
  webra_host_db_sysdb_change();

  webra_host_server_htpasswd_generator();

#ifdef ENABLE_ONVIF_DEVICE
	/*********** start_onvif ***********/
	onvif_restart();
	/*********** end_onvif ***********/
#endif

  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_host_db_get(json_t* query)
{
  __FUNC_IN__
  WEBRA_HOST_RETURN_CODE result = WEBRA_HOST_RETURN_SUCCESS;

  json_t  *query_json;

  const gchar *query_string;

  query_json = json_object_get(query, "query");
  query_string = json_string_value(query_json);

  if (webra_host_db_get_gvalue(query_string)) {
    result = WEBRA_HOST_RETURN_SUCCESS;
  } else {
    zlog_error(webra_log_get_host_zc(),"DB GET Failure [%s]", query_string);
    result = WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return result;
}

  WEBRA_HOST_RETURN_CODE
webra_host_db_set(json_t* query)
{
  __FUNC_IN__
  WEBRA_HOST_RETURN_CODE result = WEBRA_HOST_RETURN_SUCCESS;

  json_t  *query_json,
          *param_json;

  const gchar *query_string;

  query_json = json_object_get(query, "query");
  param_json = json_object_get(query, "param");

  query_string = json_string_value(query_json);

  if (param_json != NULL) {

    if (webra_host_db_set_gvalue(query_string, param_json)) {
      result = WEBRA_HOST_RETURN_SUCCESS;
    } else {
      result = WEBRA_HOST_RETURN_INTERNEL_ERROR;
    }

    webra_host_db_get_gvalue(query_string);
  } else {
    webra_return_string(NULL, "(EMPTY PARAM)");
    zlog_error(webra_log_get_host_zc(),"[DBSET] [%s] Empty param", query_string);
    webra_host_return_log("[DBSET] [%s] Empty param", query_string);
    result = WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }


  return result;
}

  WEBRA_HOST_RETURN_CODE
webra_host_db_sysdbfire(json_t* query)
{
  __FUNC_IN__
  guint count;

  json_t* category_json;
  const gchar* category_string;

  category_json = json_object_get(query, "query");
  category_string = json_string_value(category_json);

  for (count = 0 ; webra_sysdb_category_dvr[count] != NULL ; count += 1) {
    if (strcmp(category_string, webra_sysdb_category_dvr[count]) == 0) {
      webra_host_db_save(count);
      return WEBRA_HOST_RETURN_SUCCESS;
    }
  }
  zlog_error(webra_log_get_host_zc(),"SYSDB Fire Failure [%s]", category_string);
  webra_host_return_log("SYSDB Fire Failure [%s]", category_string);
  return WEBRA_HOST_RETURN_INTERNEL_ERROR;
}

  WEBRA_HOST_RETURN_CODE
webra_host_db_logput(json_t* query)
{
  __FUNC_IN__
  NfSessionManager *sessMan = nf_session_manager_getInstance();
  NfSession *sess;
  NfUser *user;
  GTimeVal curr_time;

  gchar *sessid;
  gchar usrid[128];
  int usr_permission;
  guint count;

  json_t* category_json;
  const gchar* category_string;
  gchar remote_user[128] = {0,};
  gchar remote_host[128] = {0,};

  memset(usrid, 0x00, sizeof(usrid));
  memset(remote_user, 0x00, sizeof(remote_user));
  memset(remote_host, 0x00, sizeof(remote_host));
  
  g_snprintf(remote_host, sizeof(remote_host), "%s", webra_host_socket_get_header_remote_host());
  g_get_current_time(&curr_time);

  sessid = webra_host_socket_get_header_sessid();
  if(sessid == NULL) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  sess = nf_session_manager_findSession(sessMan, sessid);
  if( sess != NULL ) {
    g_message("%s %d sess is not null!", __FUNCTION__, __LINE__);
    // *usrid = nf_session_get_usrid(sess);
    snprintf(usrid, sizeof(usrid), nf_session_get_usrid(sess));
    if (usrid != NULL) {
      g_message("%s %d usrid is not null! [%s]", __FUNCTION__, __LINE__, usrid);
    } else {
      g_message("%s %d usrid is not null!", __FUNCTION__, __LINE__);
    }
  } else {
    g_message("%s %d sess is not null!", __FUNCTION__, __LINE__);
  }

  g_snprintf(remote_user, sizeof(remote_user), "%s@%s", usrid, remote_host);

  category_json = json_object_get(query, "query");
  category_string = json_string_value(category_json);

  g_message("%s %d category_string: %s", __FUNCTION__, __LINE__, category_string);
  if(strcmp(category_string, "LT_CAMTITLE") == 0) {
    g_message("%s %d category string is LT_CAMTITLE!", __FUNCTION__, __LINE__);
    nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CAMERA_TITLE, remote_user);
  } else if(strcmp(category_string, "LT_NET_EMAIL") == 0) {
    g_message("%s %d category string is LT_NET_EMAIL!", __FUNCTION__, __LINE__);
    nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_NET_EMAIL, remote_user);
  } else if(strcmp(category_string, "LT_NET_DDNS") == 0) {
    g_message("%s %d category string is LT_NET_DDNS!", __FUNCTION__, __LINE__);
    nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_NETWORK_DDNS, remote_user);
  // } else if(strcmp(category_string, "LT_NET_IPSETUP") == 0) {
  //   g_message("%s %d category string is LT_NET_IPSETUP!", __FUNCTION__, __LINE__);
  //   nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_NETWORK_IP, remote_user);
  } else if(strcmp(category_string, "LT_REC_OPERATION") == 0) {
    g_message("%s %d category string is LT_REC_OPERATION", __FUNCTION__, __LINE__);
    nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_MODE, remote_user);
  } else if(strcmp(category_string, "LT_REC_CONTINUOUS") == 0) {
    g_message("%s %d category string is LT_REC_CONTINUOUS!", __FUNCTION__, __LINE__);
    nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_CONT_PARAM, remote_user);
  // } else if(strcmp(category_string, "LT_REC_MOTION") == 0) {
  //   g_message("%s %d category string is LT_REC_MOTION!", __FUNCTION__, __LINE__);
  //   nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_MOTION_PARAM, remote_user);
  } else if(strcmp(category_string, "LT_REC_ALARM") == 0) {
    g_message("%s %d category string is LT_REC_ALARM!", __FUNCTION__, __LINE__);
    nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_ALARM_PARAM, remote_user);
  } else if(strcmp(category_string, "LT_REC_PANIC") == 0) {
    g_message("%s %d category string is LT_REC_PANIC!", __FUNCTION__, __LINE__);
    nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_PANIC_PARAM, remote_user);
  } else if(strcmp(category_string, "LT_REC_NETSTREAM") == 0) {
    g_message("%s %d category string is LT_REC_NETSTREAM!", __FUNCTION__, __LINE__);
    nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_DUAL_PARAM, remote_user);
  } else if(strcmp(category_string, "LT_USR_MANAGE") == 0) {
    g_message("%s %d category string is LT_USR_MANAGE", __FUNCTION__, __LINE__);
    nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_USER_ID, remote_user);
  } else if(strcmp(category_string, "LT_EVENT_VCA") == 0) {
    g_message("%s %d category string is LT_EVENT_VCA", __FUNCTION__, __LINE__);
    nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_EVENT_VCA, remote_user);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_db_get_boolean(gchar* key, ...)
{
  __FUNC_IN__
  gboolean ret;
  gchar temp_key[MAX_DB_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  va_list arg;
  va_start(arg, key);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

  ret = nf_sysdb_get_bool(temp_key);

#ifdef __DEBUG_WEBRA_HOST_DB__
  zlog_debug(webra_log_get_host_zc(),"[DB GET][BOOL] %s [%d]", temp_key, ret);
#endif

  return ret;
}

  guint
webra_db_get_uint(gchar* key, ...)
{
  __FUNC_IN__
  guint ret;
  gchar temp_key[MAX_DB_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  va_list arg;
  va_start(arg, key);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

  ret = nf_sysdb_get_uint(temp_key);

#ifdef __DEBUG_WEBRA_HOST_DB__
  zlog_debug(webra_log_get_host_zc(),"[DB GET][UINT] %s [%u]", temp_key, ret);
#endif

  return ret;
}

  gint
webra_db_get_int(gchar* key, ...)
{
  __FUNC_IN__
  gint ret;
  gchar temp_key[MAX_DB_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  va_list arg;
  va_start(arg, key);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

  ret = nf_sysdb_get_int(temp_key);

#ifdef __DEBUG_WEBRA_HOST_DB__
  zlog_debug(webra_log_get_host_zc(),"[DB GET][INT]  %s [%d]", temp_key, ret);
#endif

  return ret;
}

  gchar*
webra_db_get_string(gchar* key, ...)
{
  __FUNC_IN__
  gchar* ret;
  gchar temp_key[MAX_DB_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  va_list arg;
  va_start(arg, key);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

  ret = nf_sysdb_get_str_nocopy(temp_key);

#ifdef __DEBUG_WEBRA_HOST_DB__
  zlog_debug(webra_log_get_host_zc(),"[DB GET][STR]  %s [%s]", temp_key, ret);
#endif

  return ret;
}

// db type must uint or boolean
  const gchar*
webra_db_get_key(WEBRA_HOST_VALUE_MAP* pair, gchar* key, ...)
{
  __FUNC_IN__
  guint  db_ret;
  const gchar* ret;
  gchar  temp_key[MAX_DB_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  va_list arg;
  va_start(arg, key);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

  db_ret = nf_sysdb_get_uint(temp_key);
  ret = webra_get_key_by_value(pair, db_ret);

#ifdef __DEBUG_WEBRA_HOST_DB__
  zlog_debug(webra_log_get_host_zc(),"[DB GET][KEY]  %s [%d->%s]", temp_key, db_ret, ret);
#endif

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_db_set_boolean(gchar* key, gboolean value, ...)
{
  __FUNC_IN__
  gchar temp_key[MAX_DB_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  va_list arg;
  va_start(arg, value);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

#ifdef __DEBUG_WEBRA_HOST_DB__
  zlog_debug(webra_log_get_host_zc(),"[DB SET][BOOL] %s [%d]", temp_key, value);
#endif

  return nf_sysdb_set_bool(temp_key, value);
}

  gboolean
webra_db_set_uint(gchar* key, guint value, ...)
{
  __FUNC_IN__
  gchar temp_key[MAX_DB_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  va_list arg;
  va_start(arg, value);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

#ifdef __DEBUG_WEBRA_HOST_DB__
  zlog_debug(webra_log_get_host_zc(),"[DB SET][UINT] %s [%u]", temp_key, value);
#endif

  return nf_sysdb_set_uint(temp_key, value);
}

  gboolean
webra_db_set_int(gchar* key, gint value, ...)
{
  __FUNC_IN__
  gchar temp_key[MAX_DB_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  va_list arg;
  va_start(arg, value);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

#ifdef __DEBUG_WEBRA_HOST_DB__
  zlog_debug(webra_log_get_host_zc(),"[DB SET][INT]  %s [%d]", temp_key, value);
#endif

  return nf_sysdb_set_int(temp_key, value);
}

  gboolean
webra_db_set_string(gchar* key, gchar* value, ...)
{
  __FUNC_IN__
  gchar temp_key[MAX_DB_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  va_list arg;
  va_start(arg, value);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

#ifdef __DEBUG_WEBRA_HOST_DB__
  zlog_debug(webra_log_get_host_zc(),"[DB SET][STR]  %s [%s]", temp_key, value);
#endif

  return nf_sysdb_set_str(temp_key, value);
}

// db type must uint
  gboolean
webra_db_set_key(WEBRA_HOST_VALUE_MAP* pair, gchar* key, gchar* value, ...)
{
  __FUNC_IN__
  gchar temp_key[MAX_DB_KEY_LENGTH];
  guint db_value;
  memset(temp_key, 0x00, sizeof(temp_key));

  va_list arg;
  va_start(arg, value);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

#ifdef __DEBUG_WEBRA_HOST_DB__
  zlog_debug(webra_log_get_host_zc(),"[DB SET][STR]  %s [%s]", temp_key, value);
#endif

  db_value = webra_get_value_by_key(pair, value);
  return nf_sysdb_set_uint(temp_key, db_value);
}
////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_host_db_save(NF_SYSDB_CATE_E category)
{
  __FUNC_IN__
  if (NF_SYSDB_CATE_NR <= category) {
    zlog_error(webra_log_get_host_zc(),"Category Num [%d] is invalid!", category);
    return FALSE;
  }

  zlog_debug(webra_log_get_host_zc(),"db category : %d [%s]", category, webra_sysdb_category_dvr[category]);
  nf_sysdb_lock(category);
  nf_sysdb_save(webra_sysdb_category_dvr[category]);
  nf_notify_fire_params("sysdb_change", category, 0, 0, 0);
  nf_sysdb_unlock(category);

  return TRUE;
}

  gboolean
webra_host_db_nosave(NF_SYSDB_CATE_E category) // for ipx
{
  __FUNC_IN__
  if (NF_SYSDB_CATE_NR <= category) {
    zlog_error(webra_log_get_host_zc(),"Category Num [%d] is invalid!", category);
    return FALSE;
  }

  zlog_debug(webra_log_get_host_zc(),"db category : %d [%s]", category, webra_sysdb_category_dvr[category]);
  nf_sysdb_lock(category);
//  nf_sysdb_save(webra_sysdb_category_dvr[category]);
  nf_notify_fire_params("sysdb_change", category, 0, 0, 0);
  nf_sysdb_unlock(category);

  return TRUE;
}


////////////////////////////////////////////////////////////////////////////////
  static gboolean
webra_host_db_get_gvalue(const gchar* query)
{
  __FUNC_IN__
  GValue gval;
  gboolean result;

  memset(&gval, 0x00, sizeof(gval));

  result = nf_sysdb_get_key0(query, &gval, NULL);
  switch(G_VALUE_TYPE(&gval)) {

    case G_TYPE_BOOLEAN:

#ifdef __DEBUG_WEBRA_HOST_DB__
      zlog_debug(webra_log_get_host_zc(),"DB GET : key [%s] ret[%d] type[boolean] val[%d]",
        query, result, g_value_get_boolean((const GValue *)&gval));
#endif
      webra_return_boolean(NULL, g_value_get_boolean((const GValue *)&gval));
      g_value_unset(&gval);
      break;

    case G_TYPE_INT:
#ifdef __DEBUG_WEBRA_HOST_DB__
      zlog_debug(webra_log_get_host_zc(),"DB GET : key [%s] ret[%d] type[int] val[%d]",
        query, result, g_value_get_int((const GValue *)&gval));
#endif
      webra_return_int(NULL, g_value_get_int((const GValue *)&gval));
      g_value_unset(&gval);
      break;

    case G_TYPE_UINT:
#ifdef __DEBUG_WEBRA_HOST_DB__
      zlog_debug(webra_log_get_host_zc(),"DB GET : key [%s] ret[%d] type[uint] val[%u]",
        query, result, g_value_get_uint((const GValue *)&gval));
#endif
      webra_return_uint(NULL, g_value_get_uint((const GValue *)&gval));
      g_value_unset(&gval);
      break;

    case G_TYPE_STRING:
#ifdef __DEBUG_WEBRA_HOST_DB__
      zlog_debug(webra_log_get_host_zc(),"DB GET : key [%s] ret[%d] type[string] val[%s]",
        query, result, g_value_get_string((const GValue *)&gval));
#endif
      webra_return_string(NULL, g_value_get_string((const GValue *)&gval));
      g_value_unset(&gval);
      break;

    default:
      zlog_error(webra_log_get_host_zc(),"Unknown Type.\n");
      webra_return_string(NULL, "(UNKNOWN)");
      g_value_unset(&gval);
      break;
  }

  if (!result) {
    webra_host_return_log("[DBGET] [%s] couldn't get db", query);
  }
  return result;
}

  static gboolean
webra_host_db_set_gvalue(const gchar* query, json_t* param_json)
{
  __FUNC_IN__
  GValue gval;
  GType gtype;
  gboolean result;

  gboolean      boolean_value = FALSE;
  gint          int_value = 0;
  guint         uint_value = 0;
  const gchar*  string_value = NULL;

  memset(&gval, 0x00, sizeof(gval));
  result = nf_sysdb_get_key0(query, &gval, NULL);
  gtype = G_VALUE_TYPE(&gval);

  switch(gtype) {
    case G_TYPE_BOOLEAN:

      if (json_is_integer(param_json)) {
        int_value = json_integer_value(param_json);
        if ( int_value == 0) {
          boolean_value = FALSE;
        } else {
          boolean_value = TRUE;
        }
      } else {
        if(json_is_true(param_json)) {
          boolean_value = TRUE;
        } else {
          boolean_value = FALSE;
        }
      }

#ifdef __DEBUG_WEBRA_HOST_DB__
      zlog_debug(webra_log_get_host_zc(),"DB SET : key [%s] ret[%d] type[boolean] val[%d]",
        query, result, boolean_value);
#endif
      //g_value_init(&gval, G_TYPE_BOOLEAN);

      g_value_set_boolean(&gval, boolean_value);

      result = nf_sysdb_set_key0(query, &gval, NULL);
      break;

    case G_TYPE_INT:
      int_value = (gint)json_integer_value(param_json);

#ifdef __DEBUG_WEBRA_HOST_DB__
      zlog_debug(webra_log_get_host_zc(),"DB SET : key [%s] ret[%d] type[int] val[%d]",
        query, result, int_value);
#endif
      //g_value_init(&gval, G_TYPE_INT);
      g_value_set_int(&gval, int_value);
      result = nf_sysdb_set_key0(query, &gval, NULL);
      break;

    case G_TYPE_UINT:
      uint_value = (guint)json_integer_value(param_json);

#ifdef __DEBUG_WEBRA_HOST_DB__
      zlog_debug(webra_log_get_host_zc(),"DB SET : key [%s] ret[%d] type[uint] val[%u]",
        query, result, uint_value);
#endif
      //g_value_init(&gval, G_TYPE_UINT);
      g_value_set_uint(&gval, uint_value);
      result = nf_sysdb_set_key0(query, &gval, NULL);
      break;

    case G_TYPE_STRING:
      string_value = json_string_value(param_json);

      if(string_value == NULL)
      {
        break;
      }

#ifdef __DEBUG_WEBRA_HOST_DB__
      zlog_debug(webra_log_get_host_zc(),"DB SET : key [%s] ret[%d] type[string] val[%s]",
        query, result, string_value);
#endif
      //g_value_init(&gval, G_TYPE_STRING);
      g_value_set_string(&gval, string_value);
      result = nf_sysdb_set_key0(query, &gval, NULL);
      break;

    default:
      zlog_debug(webra_log_get_host_zc(),"Unknown Type.");
      break;
  }
  g_value_unset(&gval);

  if (!result) {
    webra_host_return_log("[DBSET] [%s] couldn't set db", query);
  }
  return result;
}

////////////////////////////////////////////////////////////////////////////////
  static gboolean
_init_ai_ruledata_changed(void* data) {
  WEBBASE_AI_RULEDATA_CHANGED = 0;
  g_message("[WebRA] WEBBASE_AI_RULEDATA_CHANGED initialized! [%d] [%u]", WEBBASE_AI_RULEDATA_CHANGED, (unsigned)time(NULL));
  return FALSE;
}

  static void
webra_host_db_sysdb_change_callback(NF_NOTIFY_INFO *pinfo, gpointer data)
{
  __FUNC_IN__
  guint ch_mask=0; //for SYSDB_SUB_CATE_CAM_AI

  g_return_if_fail(pinfo != NULL);
  webra_host_db_sysdb_change();

  if(pinfo->d.params[0] == NF_SYSDB_CATE_USR || pinfo->d.params[0] == NF_SYSDB_CATE_NET || pinfo->d.params[0] == NF_SYSDB_CATE_SYS){
    webra_host_server_htpasswd_generator();
    webra_host_server_restart();
  }

  if(pinfo->d.params[0] == NF_SYSDB_CATE_CAM) {
    if(pinfo->d.params[2] == SYSDB_SUB_CATE_CAM_AI) {
      ch_mask = pinfo->d.params[1];
      g_message("[WebRA] WEBBASE_AI_RULEDATA_CHANGED setting! [%d] [%u]", ch_mask, (unsigned)time(NULL));
      WEBBASE_AI_RULEDATA_CHANGED |= ch_mask;
      g_message("[WebRA] WEBBASE_AI_RULEDATA_CHANGED result! [%d] [%u]", WEBBASE_AI_RULEDATA_CHANGED, (unsigned)time(NULL));

      g_timeout_add(15*1000, _init_ai_ruledata_changed, 0);
    }
  }

}

  static void
webra_host_db_sysdb_change()
{
}

////////////////////////////////////////////////////////////////////////////////
