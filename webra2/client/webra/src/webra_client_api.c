#include "webra_client_api.h"
#include "webra_client_fcgi.h"
#include "webra_client_json.h"
#include "webra_feature.h"

#define WEBRA_CLIENT_BASE_API_DIRECTORY "api/"
#define WEBRA_CLIENT_BASE_API_FILE_NAME "webra_api.json"
#define WEBRA_CLIENT_API_REGEX_FILE_NAME "webra_api_regex.json"
#define WEBRA_CLIENT_UNIT_API_FILE_NALE "unit_api.json"

////////////////////////////////////////////////////////////////////////////////
json_t*   _webra_api_json = NULL;
json_t*   _param = NULL;

json_t*   _query = NULL;
guint     _query_count;

gchar     _param_prefix[MAX_WEBAPI_DEPTH + 1][MAX_WEBAPI_PARAM_LENGTH + 1];

gchar     **_strv_query_string;

////////////////////////////////////////////////////////////////////////////////

gchar* _webra_api_env_list[] = {
  "HTTP_COOKIE", // important
  "HTTP_USER_AGENT",
  "REMOTE_ADDR",
  "REMOTE_HOST",
  "REMOTE_PORT",
  "REMOTE_USER",
  "REMOTE_PASSWORD",
  NULL
};

////////////////////////////////////////////////////////////////////////////////
void     webra_client_api_set_env_var(void);
json_t*  webra_client_api_find_proc(HTTP_METHOD http_method, const gchar* query_string);
json_t*  webra_client_api_find_def(HTTP_METHOD http_method, const gchar* query_string);
WEBRA_CLIENT_ERROR_CODE   webra_client_api_get_api_query(json_t* api);
gboolean                  webra_client_api_sequence_query(json_t* api);

gboolean webra_client_api_put_param_after_parse_key_value(gchar* string, json_t* param);

json_t*  webra_client_api_query_new(const gchar* type, const gchar* key,
                                  const gchar* query, json_t* param);
void     webra_client_api_query_append(json_t* query);

guint     webra_client_api_get_param_prefix_count();
gchar*    webra_client_api_get_param_prefix(const gchar* param);
gboolean  webra_client_api_push_param_prefix(const gchar* prefix);
void      webra_client_api_pop_param_prefix(void);

gboolean webra_client_api_sequence_query_db(json_t* api);
gboolean webra_client_api_sequence_query_api(json_t* api);
gboolean webra_client_api_sequence_query_webapi(json_t* api);
gboolean webra_client_api_sequence_query_repeat(json_t* api);
gboolean webra_client_api_sequence_query_repeat_channel(json_t* api);
gboolean webra_client_api_sequence_query_repeat_sensor(json_t* api);
gboolean webra_client_api_sequence_query_sysdbfire(json_t* api);

static gchar hexchar_to_interger(gchar ch);
static gchar integer_to_hexchar(gchar code);
gchar* webra_client_uri_encode(const gchar* str);
gchar* webra_client_uri_decode(const gchar* str);
////////////////////////////////////////////////////////////////////////////////

  gboolean
webra_client_api_init(void)
{
  json_t*       json;
  json_error_t  error;
  gchar         file_path[256];

  // include api json
  g_sprintf(file_path, "%s%s", WEBRA_CLIENT_BASE_API_DIRECTORY, WEBRA_CLIENT_BASE_API_FILE_NAME);

  json = json_load_file(file_path, 0, &error);
  if (!json) {
    zlog_error(webra_log_get_client_zc(),"webra_client_api_initialize error!");
    zlog_error(webra_log_get_client_zc(),"%s is not json file.", file_path);
    return FALSE;
  }

  json = webra_client_json_include(json, WEBRA_CLIENT_BASE_API_DIRECTORY);
  _webra_api_json = json;

  g_sprintf(file_path, "%s%s", WEBRA_CLIENT_BASE_API_DIRECTORY, WEBRA_CLIENT_API_REGEX_FILE_NAME);
  webra_client_json_init(file_path);

  // init param_prefix
  memset(_param_prefix, 0x00, sizeof(_param_prefix));

  return TRUE;
}


////////////////////////////////////////////////////////////////////////////////
  gchar*
webra_client_get_api_converter(gchar **query_string) {
  //old api converter
  int i=0;
  gchar * api_name = NULL;


  if( g_strv_length(query_string) >= 1){
    GString * tmp = g_string_new(NULL);

    for( i = 0 ; i < g_strv_length(query_string) ; i ++ ) {
      gchar **get_api_string;
      gchar *tmp_api_string = NULL;

      get_api_string = g_strsplit_set(query_string[i], "=", -1);

      if( g_strv_length(get_api_string) == 2 ) {
        if(g_strcmp0(get_api_string[0] , "gnz_api") == 0){
          // ret = TRUE;
          tmp_api_string = replace_str(get_api_string[1], ".", "_");
          g_string_prepend(tmp, tmp_api_string);
        }
        if(g_strcmp0(get_api_string[0] , "api") == 0){
          // ret = TRUE;
          tmp_api_string = replace_str(get_api_string[1], ".", "_");
          g_string_prepend(tmp, tmp_api_string);
        }
        if(g_strcmp0(get_api_string[0] , "action") == 0){
          // ret = TRUE;
          tmp_api_string = replace_str(get_api_string[1], ".", "_");
          g_string_prepend(tmp, tmp_api_string);
        }
        if(g_strcmp0(get_api_string[0] , "menu") == 0){
          tmp_api_string = replace_str(get_api_string[1], ".", "_");
          g_string_append_c(tmp, '_');
          g_string_append(tmp, tmp_api_string);
        }
      } else {

      }
      if( tmp_api_string != NULL )
        g_free(tmp_api_string);

      g_strfreev(get_api_string);
    }

    if( tmp != NULL ) {
      if( strlen( tmp->str ) > 0 ) {
        g_string_prepend(tmp, "openapi/");
        api_name = g_string_free(tmp, FALSE);
      } else {
        g_string_free(tmp, TRUE);
      }
    }
  }
  return api_name;
}

////////////////////////////////////////////////////////////////////////////////
  GString*
webra_client_get_api_param_converter(gchar **query_string_array) {
  zlog_debug(webra_log_get_client_zc(),"LOAD PARAM CONVERTER");
  GString * _param_string = g_string_new(NULL);;
  int i=0;

  // _param_string = g_string_new(NULL);

  if( g_strv_length(query_string_array) > 1){
    gchar **get_api_string;

    g_string_append(_param_string, "{\"api\" : {");
    for( i = 0 ; i < g_strv_length(query_string_array) ; i ++ ) {
      gchar * uri_decoded = NULL;

      zlog_debug(webra_log_get_client_zc(),"%s %d %s", __func__, __LINE__, query_string_array[i]);

      get_api_string = g_strsplit_set(query_string_array[i], "=", -1);

      if(i >= 1){
        g_string_append(_param_string,",");
      }

      if( g_strv_length(get_api_string) > 1){
      zlog_debug(webra_log_get_client_zc(),"PARAM : %s", get_api_string[0]);
      zlog_debug(webra_log_get_client_zc(),"PARAM VALUE : %s", get_api_string[1]);
        g_string_append(_param_string,"\"");
        g_string_append(_param_string,get_api_string[0]);
        g_string_append(_param_string,"\":");
        g_string_append(_param_string,"\"");
        uri_decoded = webra_client_uri_decode(get_api_string[1]);
        // zlog_debug(webra_log_get_client_zc(),"test : :%s", uri_decoded);
        g_string_append(_param_string,uri_decoded);
        g_string_append(_param_string,"\"");
      }

      g_strfreev(get_api_string);

      if ( uri_decoded != NULL ) {
        g_free(uri_decoded);
      }
    }


    g_string_append(_param_string, "} }");


  } else {

    // _param_string = g_string_erase(_param_string, 0, -1);

  }

  zlog_debug(webra_log_get_client_zc(),"json string : %s",_param_string->str);

  return _param_string;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_CLIENT_ERROR_CODE
webra_client_api(GString* send_buffer, WEBRA_CLIENT_API_TYPE *api_type)
{
  GString* param_string;
  json_t  *api;
  json_t  *permission, *api_proc;
  WEBRA_CLIENT_ERROR_CODE ret = WEBRA_RETURN_SUCCESS;
  json_error_t param_error;
  gchar **token_query_string;

  *api_type = WEBRA_API_TYPE_NEW;
  token_query_string = g_strsplit_set(webra_client_fcgi_get_query_string(), "?", -1);
  _strv_query_string = token_query_string;

  zlog_debug(webra_log_get_client_zc(),"%s %d\n"
      , token_query_string[g_strv_length(token_query_string)-1]
      , g_strv_length(token_query_string));

  param_string = webra_client_fcgi_get_param_string();

  ///////////////////////////////////////////
  ///////////////////////////////////////////
  ///////////////////////////////////////////
  /// for OLD API
  if(strstr(webra_client_fcgi_get_script_name(), "action.fcgi") != NULL ) {
    // old_api : false -> new api , true -> old api
    gboolean old_api = false;
    gchar **old_tokens;
    gchar *api_name;


    if( g_strv_length(token_query_string) > 0 ) {

      old_tokens = g_strsplit_set(webra_client_fcgi_get_query_string(), "&", -1);

      api_name = webra_client_get_api_converter(old_tokens);

      if(api_name != NULL) {
        old_api = true;
      }

      zlog_debug(webra_log_get_client_zc(),"old_tokens : [%s] \n", webra_client_fcgi_get_query_string());
      zlog_debug(webra_log_get_client_zc(),"name : %s \n", api_name);
      *api_type = WEBRA_API_TYPE_LEGACY;

      g_strfreev(token_query_string);
      token_query_string = malloc(2*sizeof(gchar *));
      token_query_string[0] = NULL;
      token_query_string[1] = NULL;

    } else {
      if( webra_client_fcgi_get_method() == HTTP_METHOD_POST) {
        // For exceptional case (old api)
        // Request is received in POST method
        // without any query string
        // with query-string-like parameter in HTTP BODY
        // set token_query_string with parameter in HTTP BODY

        if(strlen(param_string->str) > 0) {

          old_tokens = g_strsplit_set(param_string->str, "&", -1); //TODO
          api_name = webra_client_get_api_converter(old_tokens);

          if(api_name != NULL) {
            old_api = true;
          }

        } else {
          ret = WEBRA_RETURN_EMPTY;
        }
        if( ret != WEBRA_RETURN_SUCCESS ) {
          return ret;
        }

        zlog_debug(webra_log_get_client_zc(),"name : %s \n", api_name);

        g_strfreev(token_query_string);
        token_query_string = malloc(2*sizeof(gchar *));
        token_query_string[0] = NULL;
        token_query_string[1] = NULL;

        *api_type = WEBRA_API_TYPE_LEGACY_POST;
      } else {
        return WEBRA_RETURN_EMPTY;
      }
    }

    // process old api
    if(old_api){
      zlog_debug(webra_log_get_client_zc(),"LEGACY API CALL");
      zlog_debug(webra_log_get_client_zc(),"API :  %s", api_name);

      //old api -> new api link
      token_query_string[0] = g_strdup(api_name);

      ret = WEBRA_RETURN_LEGACY_API;

      // webra_client_get_api_param_converter(old_tokens);
      g_string_free(param_string, TRUE);
      param_string = webra_client_get_api_param_converter(old_tokens);
    }
    if( api_name != NULL ){
      g_free(api_name);
    }
    g_strfreev(old_tokens);

    _strv_query_string = token_query_string;
  }

  ///////////////////////////////////////////
  ///////////////////////////////////////////

  if( g_strv_length(token_query_string) == 0 ) {
    return WEBRA_RETURN_EMPTY;
  }

  api = webra_client_api_find_def(webra_client_fcgi_get_method(),
                                   token_query_string[0]);

  permission = webra_client_json_get_object(api, "permission");
  api_proc = webra_client_json_get_object(api, "proc");

  // permission check

  // TODO: jansson decref memory free
  if (api_proc) {
    zlog_debug(webra_log_get_client_zc()," : api %s is processing\n", token_query_string[0]);
    _query = json_object();
    _query_count = 0;

    if (param_string) {
      _param = json_loads(param_string->str, 0, &param_error);
      // TODO: json_loads -> json_error_t. print error to return log.
    }

    ret = webra_client_api_get_api_query(api_proc);
    zlog_debug(webra_log_get_client_zc()," : api query count[%d]\n", _query_count);
    json_object_set_new(_query, "query_count", json_integer(_query_count));
    if ( permission != NULL ) {
      json_object_set(_query, "permission", permission);
    } else {
      json_object_set_new(_query, "permission", json_object());
    }
    webra_client_api_set_env_var();
    gchar* dump_string = webra_client_json_dump_string(_query);
    g_string_printf(send_buffer, "%s", dump_string);
    free(dump_string);

    json_decref(_query);
    json_decref(_param);
    _query = NULL;
    _param = NULL;
  } else {

    ret =  WEBRA_RETURN_INVALID_URI;
  }


  g_strfreev(token_query_string);
  _strv_query_string = NULL;

  g_string_free(param_string, TRUE);
  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  void
webra_client_api_set_env_var()
{
  json_t* env_json = json_object();
  gint  env_length = g_strv_length(_webra_api_env_list),
        i;
  gchar* env_value;

  for (i = 0 ; i < env_length ; i += 1) {
    env_value = (gchar*)getenv(_webra_api_env_list[i]);
    json_object_set_new(
      env_json,
      _webra_api_env_list[i],
      json_string(env_value == NULL ? "" : env_value)
    );
  }

  json_object_set_new(_query, "envvar", env_json);

  return;
}

////////////////////////////////////////////////////////////////////////////////
  json_t*
webra_client_api_find_def(HTTP_METHOD http_method, const gchar* query_string)
{
  json_t  *json_object;

  json_object = webra_client_json_get_object(_webra_api_json, query_string);
  if (json_object) {
    switch(http_method) {
      case HTTP_METHOD_GET:
        json_object = json_object_get(json_object, "GET");
        break;
      case HTTP_METHOD_POST:
        json_object = json_object_get(json_object, "POST");
        break;
      case HTTP_METHOD_PUT:
        json_object = json_object_get(json_object, "PUT");
        break;
      case HTTP_METHOD_DELETE:
        json_object = json_object_get(json_object, "DELETE");
        break;
      default:
        json_object = NULL;
        break;
    }
  }

  return json_object;
}

  json_t*
webra_client_api_find_proc(HTTP_METHOD http_method, const gchar* query_string)
{
  json_t  *json_object;
  json_t  *proc_object = NULL;

  json_object = webra_client_json_get_object(_webra_api_json, query_string);
  if (json_object) {
     switch(http_method) {
      case HTTP_METHOD_GET:
        json_object = json_object_get(json_object, "GET");
        break;
      case HTTP_METHOD_POST:
        json_object = json_object_get(json_object, "POST");
        break;
      case HTTP_METHOD_PUT:
        json_object = json_object_get(json_object, "PUT");
        break;
      case HTTP_METHOD_DELETE:
        json_object = json_object_get(json_object, "DELETE");
        break;
      default:
        json_object = NULL;
        break;
    }

    // permission object
    webra_client_json_get_object(json_object, "permission");

    // api list array
    proc_object = webra_client_json_get_object(json_object, "proc");

    if (json_is_array(proc_object)) {
      zlog_debug(webra_log_get_client_zc(),"api found!");
    } else {
      zlog_error(webra_log_get_client_zc(),"there is no method define1! %s", query_string);
      proc_object = NULL;
    }
  } else {
    zlog_error(webra_log_get_client_zc(),"there is no method define2! %s", query_string);
    json_object = NULL;
  }

  return proc_object;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_CLIENT_ERROR_CODE
webra_client_api_get_api_query(json_t* api)
{
  WEBRA_CLIENT_ERROR_CODE ret = WEBRA_RETURN_INVALID_JSON;
  gint count_api_sequence, total_api_sequence;

  json_t *api_sequence;

  if (!json_is_array(api)) {
    zlog_error(webra_log_get_client_zc(),"api is not array");
    return WEBRA_RETURN_API_DEF_ERROR;
  }

  total_api_sequence = json_array_size(api);
  zlog_debug(webra_log_get_client_zc(),"total_api_sequence : %d", total_api_sequence);
  
  for (count_api_sequence = 0 ; count_api_sequence < total_api_sequence ; count_api_sequence += 1) {
    api_sequence = json_array_get(api, count_api_sequence);
    json_t* object_type = json_object_get(api_sequence, "type");
    json_t* object_id = json_object_get(api_sequence, "id");
    json_t* object_param = json_object_get(api_sequence, "param");
  
    if (webra_client_api_sequence_query(api_sequence)) {
      ret = WEBRA_RETURN_SUCCESS;
    } else {
      ret = WEBRA_RETURN_INVALID_JSON;
    }
    if (ret != WEBRA_RETURN_SUCCESS) {
      break;
    }
  }

  return ret;
}

  gboolean
webra_client_api_sequence_query(json_t* api)
{
  gboolean ret = FALSE;

  json_t *type;
  const gchar *type_value;

  if (json_is_object(api)) {
    type = json_object_get(api, "type");

    if (!json_is_string(type)) {
      zlog_error(webra_log_get_client_zc(),"api define is not valid format");
    }

    type_value = json_string_value(type);

    if (strcmp(type_value, "DBSET") == 0 || strcmp(type_value, "DBGET") == 0) {
      //zlog_debug(webra_log_get_client_zc(),"DBSET");
      ret = webra_client_api_sequence_query_db(api);

    } else if (strcmp(type_value, "API") == 0) {
      //zlog_debug(webra_log_get_client_zc(),"API");
      ret = webra_client_api_sequence_query_api(api);

    } else if (strcmp(type_value, "WEBAPI") == 0) {
      //zlog_debug(webra_log_get_client_zc(),"WEBAPI");
      ret = webra_client_api_sequence_query_webapi(api);

    } else if (strcmp(type_value, "CHANNEL") == 0) {
      ret = webra_client_api_sequence_query_repeat_channel(api);

    } else if (strcmp(type_value, "SENSOR") == 0) {
      //zlog_debug(webra_log_get_client_zc(),"REPEAT");
      ret = webra_client_api_sequence_query_repeat_sensor(api);

    } else if (strcmp(type_value, "REPEAT") == 0) {
      //zlog_debug(webra_log_get_client_zc(),"REPEAT");
      ret = webra_client_api_sequence_query_repeat(api);

    } else if (strcmp(type_value, "SYSDBFIRE") == 0) {
      //WEBRA_LOG("sYSDBFIRE");
      ret = webra_client_api_sequence_query_sysdbfire(api);

    } else if (strcmp(type_value, "LOGPUT") == 0) {
      //WEBRA_LOG("LOGPUT");
      ret = webra_client_api_sequence_query_logput(api);

    } else if (strcmp(type_value, "SESSION") == 0) {
      //zlog_debug(webra_log_get_client_zc(),"SESSION");
      ret = webra_client_api_sequence_query_session(api);
    } else if (strcmp(type_value, "FILE") == 0) {
      ret = webra_client_api_sequence_query_file(api);
    }

  }

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
// key value parsing
  gboolean
webra_client_api_put_param_after_parse_key_value(gchar* string, json_t* param)
{
  gboolean ret = FALSE;

  gchar **amp_token, // &
        **eq_token,  // =
        *uri_decoded;

  gint  amp_count = 0;
  if (string != NULL && strlen(string) > 0) {
    amp_token = g_strsplit_set(string, "&", -1);

    for (amp_count = 0 ; amp_token[amp_count] != NULL ; amp_count += 1) {
      eq_token = g_strsplit_set(amp_token[amp_count], "=", -1);

      if (g_strv_length(eq_token) <= 1) {
        json_object_set_new(param, eq_token[0], json_string(""));
      } else {
        uri_decoded = webra_client_uri_decode(eq_token[1]);
        json_object_set_new(param, eq_token[0], json_string(uri_decoded));
        free(uri_decoded);
      }

      g_strfreev(eq_token);
    }

    g_strfreev(amp_token);
  }

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  json_t*
webra_client_api_query_new(const gchar* type,
                            const gchar* key,
                            const gchar* query,
                            json_t* param)
{
  json_t* ret = json_object();
  json_t* copied_param;

  if (strcmp(type, "API") == 0) {
    if (json_is_object(param)) {
      copied_param = json_deep_copy(param);
    } else {
      copied_param = json_object();
    }
    webra_client_api_put_param_after_parse_key_value(_strv_query_string[1], copied_param);
  } else {
    copied_param = json_deep_copy(param);
  }

  json_object_set_new(ret, "type", json_string(type));
  json_object_set_new(ret, "key", json_string(key));
  json_object_set_new(ret, "query", json_string(query));
  json_object_set_new(ret, "param", copied_param);

  return ret;
}

  void
webra_client_api_query_append(json_t* query)
{
  gchar query_count_string[6];

  g_sprintf(query_count_string, "%d", _query_count);
  json_object_set_new(_query, query_count_string, query);
  _query_count += 1;

  return;
}

  guint
webra_client_api_get_param_prefix_count()
{
  guint count;

  for (count = 0 ; strlen(_param_prefix[count]) > 0 ; count += 1) {
  }

  return count;
}

// free return gchar* after use
  gchar*
webra_client_api_get_param_prefix(const gchar* param)
{
  gchar *ret;
  guint count, total, ret_size;

  ret_size = (MAX_WEBAPI_DEPTH * MAX_WEBAPI_PARAM_LENGTH) + 1;
  ret = g_malloc0(sizeof(gchar) * ret_size + 1);

  webra_client_api_push_param_prefix(param);
  total = webra_client_api_get_param_prefix_count();

  for (count = 0 ; count < total; count += 1) {
    if (strlen(ret) > 0) {
      g_snprintf(ret, ret_size, "%s/%s", ret, _param_prefix[count]);
    } else {
      g_snprintf(ret, ret_size, "%s", _param_prefix[count]);
    }
  }

  webra_client_api_pop_param_prefix();

  return ret;
}

  gboolean
webra_client_api_push_param_prefix(const gchar* prefix)
{
  gboolean ret = FALSE;
  guint count;
  count = webra_client_api_get_param_prefix_count();

  if (count <= MAX_WEBAPI_DEPTH) {
    g_snprintf(_param_prefix[count], MAX_WEBAPI_PARAM_LENGTH, "%s", prefix);
    ret = TRUE;
  }
  return ret;
}

  void
webra_client_api_pop_param_prefix(void)
{
  guint count;

  count = webra_client_api_get_param_prefix_count();

  if (0 < count && count <= MAX_WEBAPI_DEPTH) {
    memset(&_param_prefix[count - 1], 0x00, sizeof(_param_prefix[0]));
  }

  return;
}

////////////////////////////////////////////////////////////////////////////////

  gboolean
webra_client_api_sequence_query_db(json_t* api)
{
  gboolean ret = FALSE;

  json_t  *type_json,
          *id_json,
          *param_key_json,
          *param_value_json,
          *query_json;

  const gchar *type_string,
              *id_string,
              *param_key_string;

  gchar* param_key;

  if (json_is_object(api)) {
    type_json = json_object_get(api, "type");
    id_json = json_object_get(api, "id");
    param_key_json = json_object_get(api, "param");

    if (json_is_string(id_json) && json_is_string(param_key_json)) {
      type_string = json_string_value(type_json);
      id_string = json_string_value(id_json);
      param_key_string = json_string_value(param_key_json);
      param_key = webra_client_api_get_param_prefix(param_key_string);
      param_value_json = webra_client_json_get_object(_param, param_key);

      // TODO: param_value_json validation. string, integer, bool, real

      // create json for query
      query_json = webra_client_api_query_new(type_string, param_key, id_string, param_value_json);
      webra_client_api_query_append(query_json);
      free(param_key);

      ret = TRUE;
    }
  }
  return ret;
}

  gboolean
webra_client_api_sequence_query_api(json_t* api)
{
  gboolean ret = FALSE;

  json_t  *type_json,
          *id_json,
          *param_key_json,
          *param_value_json,
          *query_json;

  const gchar *type_string,
              *id_string,
              *param_key_string;

  gchar* param_key;

  if (json_is_object(api)) {
    type_json = json_object_get(api, "type");
    id_json = json_object_get(api, "id");
    param_key_json = json_object_get(api, "param");
    if (json_is_string(id_json) && json_is_string(param_key_json)) {
      type_string = json_string_value(type_json);
      id_string = json_string_value(id_json);
      param_key_string = json_string_value(param_key_json);
      param_key = webra_client_api_get_param_prefix(param_key_string);
      param_value_json = webra_client_json_get_object(_param, param_key);

      webra_client_json_dump(param_value_json);
      // TODO: param_value_json validation. object
      // create json for query
      query_json = webra_client_api_query_new(type_string, param_key, id_string, param_value_json);
      webra_client_api_query_append(query_json);
      free(param_key);

      ret = TRUE;
    }
  }

  return ret;
}

  gboolean
webra_client_api_sequence_query_webapi(json_t* api)
{
  gboolean ret = FALSE;

  json_t  *id_json,
          *method_json,
          *param_json,
          *webapi,
          *webapi_proc;

  const gchar *id,
              *method,
              *param;

  HTTP_METHOD http_method;

  if (json_is_object(api)) {
    id_json = json_object_get(api, "id");
    method_json = json_object_get(api, "method");
    param_json = json_object_get(api, "param");

    if (json_is_string(id_json) && json_is_string(method_json)) {
      id = json_string_value(id_json);
      method = json_string_value(method_json);
      param = json_string_value(param_json);

      if (strcmp(method, "GET") == 0) {
        http_method = HTTP_METHOD_GET;
      } else if (strcmp(method, "POST") == 0) {
        http_method = HTTP_METHOD_POST;
      } else if (strcmp(method, "PUT") == 0) {
        http_method = HTTP_METHOD_PUT;
      } else if (strcmp(method, "DELETE") == 0) {
        http_method = HTTP_METHOD_DELETE;
      } else {
        return FALSE;
      }
      webapi = webra_client_api_find_def(http_method, id);

      webra_client_json_get_object(webapi, "permission");
      webapi_proc = webra_client_json_get_object(webapi, "proc");

      if (webapi_proc) {
        if (strlen(param) > 0) {
          webra_client_api_push_param_prefix(param);
        }

        //backup_param_json = _param;
        //_param = param_json;
        ret = webra_client_api_get_api_query(webapi_proc);
        //json_decref(param_json);
        //_param = backup_param_json;
        if (strlen(param) > 0) {
          webra_client_api_pop_param_prefix();
        }
      }
    }
  }

  if (ret == WEBRA_RETURN_SUCCESS) {
    ret = TRUE;
  } else {
    ret = FALSE;
  }

  return ret;
}

  gboolean
_sequence_query_repeat(gint start, gint end, json_t* statement_json, gboolean is_debug) {
  gint count = 0;
  gchar count_string_buff[16] = {0, },
        count_string_buff_plus_1[16] = {0, };
  json_t *repeat_json = NULL;
  json_t *repeat_plus_1_json = NULL;
  gboolean result = FALSE;

  if (json_is_array(statement_json)) {
    for (count = start ; count < end ; count += 1) {
      g_sprintf(count_string_buff, "%d", count);
      g_sprintf(count_string_buff_plus_1, "%d", count + 1);
      repeat_plus_1_json = webra_client_json_string_substitution(statement_json, "$$+", count_string_buff_plus_1);
      repeat_json = webra_client_json_string_substitution(repeat_plus_1_json, "$$", count_string_buff);

      result = webra_client_api_get_api_query(repeat_json);

      if (result != WEBRA_RETURN_SUCCESS) {
        break;
      }
    }
  }

  return (result == WEBRA_RETURN_SUCCESS);
}

  gboolean
webra_client_api_sequence_query_repeat(json_t* api)
{
  gint    start = 0, end = 0;
  json_t  *start_json = NULL;
  json_t  *end_json = NULL;
  json_t  *statement_json = NULL;
  gboolean ret = FALSE;

  if (json_is_object(api)) {
    start_json = json_object_get(api, "start");
    end_json = json_object_get(api, "end");
    statement_json = json_object_get(api, "statement");

    if (json_is_integer(start_json) && json_is_integer(end_json)) {
      start = json_integer_value(start_json);
      end = json_integer_value(end_json);

      ret = _sequence_query_repeat(start, end, statement_json, FALSE);
    }
  }

  return ret;
}

  gboolean
webra_client_api_sequence_query_repeat_channel(json_t* api)
{
  json_t  *statement_json = NULL;
  gboolean ret = FALSE;

  if (json_is_object(api)) {
    statement_json = json_object_get(api, "statement");

    ret = _sequence_query_repeat(
      0,
      WEBRA_FEATURE_CH,
      statement_json,
      FALSE
    );

  }

  return ret;
}

gboolean
webra_client_api_sequence_query_repeat_sensor(json_t* api)
{
  json_t *statement_json = NULL;
  gboolean ret = FALSE;

  if (json_is_object(api)) {
    statement_json = json_object_get(api, "statement");

    ret = _sequence_query_repeat(
      0,
      16 + WEBRA_FEATURE_SENSOR_LO16,
      statement_json,
      FALSE
    );
  }

return ret;
}

  gboolean
webra_client_api_sequence_query_sysdbfire(json_t* api)
{
  gboolean ret = FALSE;

  json_t  *id_json,
          *query_json;

  const gchar *id_string;

  if (json_is_object(api)) {
    id_json = json_object_get(api, "id");

    if (json_is_string(id_json)) {
      id_string = json_string_value(id_json);

      // create json for query
      query_json = json_object();

      json_object_set(query_json, "type", json_string("SYSDBFIRE"));
      json_object_set(query_json, "query", json_string(id_string));
      webra_client_api_query_append(query_json);

      ret = TRUE;
    }
  }

  return ret;
}

gboolean
webra_client_api_sequence_query_logput(json_t* api)
{
  gboolean ret = FALSE;

  json_t  *id_json,
          *query_json;

  const gchar *id_string;

  if (json_is_object(api)) {
    id_json = json_object_get(api, "id");

    if (json_is_string(id_json)) {
      id_string = json_string_value(id_json);

      // create json for query
      query_json = json_object();

      json_object_set(query_json, "type", json_string("LOGPUT"));
      json_object_set(query_json, "query", json_string(id_string));
      webra_client_api_query_append(query_json);

      ret = TRUE;
    }
  }

  return ret;
}

  gboolean
webra_client_api_sequence_query_session(json_t* api)
{
  gboolean ret = FALSE;

  json_t  *type_json,
          *id_json,
          *param_key_json,
          *param_value_json,
          *query_json;

  const gchar *id_string,
              *param_key_string;

  gchar* param_key;
  gchar  session_key[256];

  if (json_is_object(api)) {
    type_json = json_object_get(api, "type");
    id_json = json_object_get(api, "id");
    param_key_json = json_object_get(api, "param");

    if (json_is_string(id_json) && json_is_string(param_key_json)) {
      json_string_value(type_json);
      id_string = json_string_value(id_json);
      param_key_string = json_string_value(param_key_json);
      param_key = webra_client_api_get_param_prefix(param_key_string);
      param_value_json = webra_client_json_get_object(_param, param_key);

      zlog_debug(webra_log_get_client_zc(),"print param");
      webra_client_json_dump(param_value_json);

      //g_sprintf(session_key, "_session", param_key);
      g_sprintf(session_key, "_session"); // TODO

      // create json for query
      // session -> api , return key is unique.
      query_json = webra_client_api_query_new("API", session_key, id_string, param_value_json);
      webra_client_api_query_append(query_json);
      free(param_key);

      ret = TRUE;
    }
  }

  return ret;
}

  gboolean
webra_client_api_sequence_query_file(json_t* api)
{
  gboolean ret = FALSE;

  json_t  *type_json,
          *id_json,
          *param_key_json,
          *param_value_json,
          *query_json;

  const gchar *id_string,
              *param_key_string;

  gchar* param_key;
  gchar  file_key[256];

  if (json_is_object(api)) {
    type_json = json_object_get(api, "type");
    id_json = json_object_get(api, "id");
    param_key_json = json_object_get(api, "param");

    if (json_is_string(id_json) && json_is_string(param_key_json)) {
      json_string_value(type_json);
      id_string = json_string_value(id_json);
      param_key_string = json_string_value(param_key_json);
      param_key = webra_client_api_get_param_prefix(param_key_string);
      param_value_json = webra_client_json_get_object(_param, param_key);

      zlog_debug(webra_log_get_client_zc(),"print param");
      webra_client_json_dump(param_value_json);

      //g_sprintf(file_key, "_file", param_key);
      g_sprintf(file_key, "_file"); // TODO

      // create json for query
      // session -> api , return key is unique.
      query_json = webra_client_api_query_new("API", file_key, id_string, param_value_json);
      webra_client_api_query_append(query_json);
      free(param_key);

      ret = TRUE;
    }
  }

  return ret;
}
////////////////////////////////////////////////////////////////////////////////

/* Converts a hex character to its integer value */
  static gchar
hexchar_to_interger(gchar ch) {
  return isdigit(ch) ? ch - '0' : tolower(ch) - 'a' + 10;
}

/* Converts an integer value to its hex character*/
  static gchar
integer_to_hexchar(gchar code) {
  static gchar hex[] = "0123456789abcdef";
  return hex[code & 15];
}
////////////////////////////////////////////////////////////////////////////////

/* IMPORTANT: be sure to free() the returned string after use */
  gchar*
webra_client_uri_encode(const gchar* str)
{
  gchar *pstr, *buf, *pbuf;

  pstr = (gchar *)str;
  buf = malloc(strlen(str) * 3 + 1);
  pbuf = buf;

  while (*pstr) {
    if (isalnum(*pstr) || *pstr == '-' || *pstr == '_' || *pstr == '.' || *pstr == '~') {
      *pbuf++ = *pstr;
    } else if (*pstr == ' ') {
      *pbuf++ = '%';
      *pbuf++ = '2';
      *pbuf++ = '0';
    } else {
      *pbuf++ = '%';
      *pbuf++ = integer_to_hexchar(*pstr >> 4);
      *pbuf++ = integer_to_hexchar(*pstr & 15);
    }
    pstr++;
  }
  *pbuf = '\0';
  return buf;
}

/* IMPORTANT: be sure to free() the returned string after use */
  gchar*
webra_client_uri_decode(const gchar* str)
{
  gchar *pstr, *buf, *pbuf;

  pstr = (gchar *)str;
  buf = malloc(strlen(str) * 3 + 1);
  pbuf = buf;

  while (*pstr) {
    if (*pstr == '%') {
      if (pstr[1] && pstr[2]) {
        *pbuf++ = hexchar_to_interger(pstr[1]) << 4 | hexchar_to_interger(pstr[2]);
        pstr += 2;
      }
    } else if (*pstr == '+') {
      *pbuf++ = ' ';
    } else {
      *pbuf++ = *pstr;
    }
    pstr++;
  }
  *pbuf = '\0';
  return buf;
}
////////////////////////////////////////////////////////////////////////////////
