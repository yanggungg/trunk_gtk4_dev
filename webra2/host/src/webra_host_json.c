#include "webra_host_json.h"

////////////////////////////////////////////////////////////////////////////////
  json_t*
webra_host_json_load(GString* query_string)
{
  __FUNC_IN__
  json_t* ret;
  json_error_t err;

  ret = json_loads(query_string->str, 0, &err);

  if (!ret) {
    zlog_error(webra_log_get_host_zc(),"query string parsing error!\n");
    zlog_debug(webra_log_get_host_zc(),"%s", err.text);
    zlog_debug(webra_log_get_host_zc(),"line [%d] column [%d] position[%d]", err.line, err.column, err.position);
    zlog_debug(webra_log_get_host_zc(),"source : %s", err.source);
  }

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  void
webra_host_json_dump(json_t* json_node)
{
  __FUNC_IN__
  gchar* dump_string;
  dump_string = json_dumps(json_node, JSON_INDENT(2));
  zlog_debug(webra_log_get_host_zc(), "dump_string addr %x", dump_string);
  if (dump_string == NULL) {
    zlog_error(webra_log_get_host_zc(),"dump_string is NULL");
  } else {
    zlog_debug(webra_log_get_host_zc(),"%s\n", dump_string);
  }

  free(dump_string);

  return;
}

// free return value after use
  gchar*
webra_host_json_dump_string(json_t* json_node)
{
  __FUNC_IN__
  gchar* dump_string;
  dump_string = json_dumps(json_node, JSON_COMPACT);
  return dump_string;
}

////////////////////////////////////////////////////////////////////////////////
  json_t*
webra_host_json_get_object(json_t* json, const gchar* uri, ...)
{
  __FUNC_IN__
  guint count_token;
  gchar   **token_uri;
  json_t* curr_json = json;
  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  token_uri = g_strsplit_set(temp_uri, "/", -1);

  for (count_token = 0 ; token_uri[count_token + 1] != NULL ; count_token += 1) {
    if (!json_is_object(curr_json)) {

      curr_json = NULL;
      break;
    }
    curr_json = json_object_get(curr_json, token_uri[count_token]);
  }

  if (curr_json) {
    curr_json = json_object_get(curr_json, token_uri[count_token]);
  } else {
    zlog_error(webra_log_get_host_zc(),"no uri");
  }

  g_strfreev(token_uri);

  return curr_json;
}

  gboolean
webra_host_json_get_boolean(json_t* json, const gchar* uri, ...)
{
  __FUNC_IN__
  json_t* json_object;
  gboolean ret = FALSE;

  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  json_object = webra_host_json_get_object(json, temp_uri);

  // integer로 들어오는 0,1 의 값을 boolean type 처리를 위해 해당 코드 추가.
  //
  if (json_is_true(json_object) || json_is_false(json_object) || json_is_integer(json_object)) {
    if (json_is_true(json_object)) {
      ret = TRUE;
    } else if(json_is_false(json_object)) {
      ret = FALSE;
    } else {
      if(json_is_integer(json_object)) {
        if(json_integer_value(json_object) == 1) {
          ret = TRUE;
        } else if(json_integer_value(json_object) == 0) {
          ret = FALSE;
        }
      }
    }


  }

  return ret;
}

  glong
webra_host_json_get_integer(json_t* json, const gchar* uri, ...)
{
  __FUNC_IN__
  json_t* json_object;
  glong ret = 0;

  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));  

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  json_object = webra_host_json_get_object(json, temp_uri);

  if (json_is_integer(json_object)) {
    ret = (glong)json_integer_value(json_object);
  } else if (json_is_string(json_object)) {
    const char *tmp = json_string_value(json_object);
    glong v = (glong)strtol(tmp, NULL, 10);

    if ( errno == 0 ) {
      ret = v;
    }
  }

  return ret;
}

  gulong
webra_host_json_get_unsigned_integer(json_t* json, const gchar* uri, ...)
{
  __FUNC_IN__
  json_t* json_object;
  gulong ret = 0;

  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  json_object = webra_host_json_get_object(json, temp_uri);

  if (json_is_integer(json_object)) {
    ret = (gulong)json_integer_value(json_object);
  } else if (json_is_string(json_object)) {
    const char *tmp = json_string_value(json_object);
    glong v = (glong)strtol(tmp, NULL, 10);

    if ( errno == 0 ) {
      ret = v;
    }
  }

  return ret;
}

  gdouble
webra_host_json_get_real(json_t* json, const gchar* uri, ...)
{
  __FUNC_IN__
  json_t* json_object;
  gdouble ret = 0;

  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  json_object = webra_host_json_get_object(json, temp_uri);

  if (json_is_real(json_object)) {
    ret = (gdouble)json_real_value(json_object);
  }

  return ret;
}

  const gchar*
webra_host_json_get_string(json_t* json, const gchar* uri, ...)
{
  __FUNC_IN__
  json_t* json_object;
  const gchar* ret = NULL;

  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  json_object = webra_host_json_get_object(json, temp_uri);

  if (json_is_string(json_object)) {
    ret = json_string_value(json_object);
  }

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  json_t*
webra_host_json_get_array(json_t* json, const gchar* uri, ...)
{
  __FUNC_IN__
  json_t* json_object;
  json_t* ret = NULL;

  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  json_object = webra_host_json_get_object(json, temp_uri);

  if (json_is_array(json_object)) {
    ret = json_object;
  }

  return ret;
}
////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_host_json_set_object(json_t* root, const gchar* uri, json_t* object, ...)
{
  __FUNC_IN__
  guint count_token;
  gchar   **token_uri;
  json_t  *curr_json = root,
          *child_json_node;
  gboolean ret = FALSE;

  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(object, uri, temp_uri);

  token_uri = g_strsplit_set(temp_uri, "/", -1);

  for (count_token = 0; token_uri[count_token + 1] != NULL ; count_token += 1) {
    child_json_node = json_object_get(curr_json, token_uri[count_token]);

    if (!child_json_node) {
      json_object_set_new(curr_json, token_uri[count_token], json_object());
      curr_json = json_object_get(curr_json, token_uri[count_token]);
      // zlog_debug(webra_log_get_host_zc(),"%s -> %d\n", token_uri[count_token], curr_json->refcount);
    } else {
      curr_json = child_json_node;
    }
  }

  if (curr_json) {
    json_t* orig_json = json_object_get(curr_json, token_uri[count_token]);
    if (orig_json != NULL) {
      json_decref(orig_json);
    }
    json_object_set_new(curr_json, token_uri[count_token], object);
    curr_json = json_object_get(curr_json, token_uri[count_token]);
    // zlog_debug(webra_log_get_host_zc(),"%s -> %d\n", token_uri[count_token], curr_json->refcount);

    ret = TRUE;
  } else {
    zlog_error(webra_log_get_host_zc(),"json set object error!!");
    ret = FALSE;
  }
  g_strfreev(token_uri);

  return ret;
}

  gboolean
webra_host_json_set_boolean(json_t* json, const gchar* uri, gboolean value, ...)
{
  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(value, uri, temp_uri);

  return webra_host_json_set_object(json, temp_uri, json_boolean(value));
}

  gboolean
webra_host_json_set_integer(json_t* json, const gchar* uri, glong value, ...)
{
  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(value, uri, temp_uri);

  return webra_host_json_set_object(json, temp_uri, json_integer(value));
}

  gboolean
webra_host_json_set_unsigned_integer(json_t* json, const gchar* uri, gulong value, ...)
{
  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(value, uri, temp_uri);

  return webra_host_json_set_object(json, temp_uri, json_integer(value));
}

  gboolean
webra_host_json_set_real(json_t* json, const gchar* uri, gdouble value, ...)
{
  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(value, uri, temp_uri);

  return webra_host_json_set_object(json, temp_uri, json_real(value));
}

  gboolean
webra_host_json_set_string(json_t* json, const gchar* uri, const char* value, ...)
{
  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(value, uri, temp_uri);

  return webra_host_json_set_object(json, temp_uri, json_string(value));
}

  gboolean
webra_host_json_set_array(json_t* json, const gchar* uri, ...)
{
  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  return webra_host_json_set_object(json, temp_uri, json_array());
}

////////////////////////////////////////////////////////////////////////////////

  gboolean
webra_host_json_array_append_string(json_t* json, const gchar* uri, const char* value, ...)
{
  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  json_t* target_json;
  memset(temp_uri, 0x00, sizeof(temp_uri));
  
  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(value, uri, temp_uri);

  if ( !webra_host_json_is_array(json, temp_uri) ) {
    webra_host_json_set_array(json, temp_uri);
  }

  target_json = webra_host_json_get_object(json, temp_uri);

  return json_array_append_new(target_json, json_string(value));
}


////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_host_json_del(json_t* json, const gchar* uri, ...)
{
  gboolean  ret = TRUE;
  guint     count_token;
  gchar**   token_uri;
  json_t*   curr_json = json;

  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  token_uri = g_strsplit_set(temp_uri, "/", -1);

  for (count_token = 0 ; token_uri[count_token + 1] != NULL ; count_token += 1) {
    if (!json_is_object(curr_json)) {

      curr_json = NULL;
      break;
    }
    curr_json = json_object_get(curr_json, token_uri[count_token]);
  }

  if (curr_json) {
    ret = json_object_del(curr_json, token_uri[count_token]);
  } else {
    ret = FALSE;
  }

  g_strfreev(token_uri);

  // return curr_json;
  return ret;
}

////////////////////////////////////////////////////////////////////////////////

  gboolean
webra_host_json_is_boolean(json_t* json, const gchar* uri, ...)
{
  __FUNC_IN__
  gboolean ret = FALSE;
  json_t* object;

  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  object = webra_host_json_get_object(json, temp_uri);

  // BOOLEAN 검색시 integer 로 내려오는 0 , 1 처리를 위해 integer type check 추가.
  if (json_is_true(object) || json_is_false(object) || json_is_integer(object)) {
    if(json_is_integer(object)){
      if(json_integer_value(object) == 1 || json_integer_value(object) == 0){
        ret = TRUE;
      }
    } else {
      ret = TRUE;
    }

  }

  return ret;
}

  gboolean
webra_host_json_is_integer(json_t* json, const gchar* uri, ...)
{
  __FUNC_IN__
  gboolean ret = FALSE;
  json_t* object;

  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  object = webra_host_json_get_object(json, temp_uri);

  if (json_is_integer(object)) {
    ret = TRUE;
  } else if (json_is_string(object)) {
    const char *tmp = json_string_value(object);
    int v = (int)strtol(tmp, NULL, 10);

    if ( errno == 0 ) {
      ret = TRUE;
    }
  }

  return ret;
}

  gboolean
webra_host_json_is_unsigned_integer(json_t* json, const gchar* uri, ...)
{
  __FUNC_IN__
  gboolean ret = FALSE;
  json_t* object;

  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  object = webra_host_json_get_object(json, temp_uri);

  if (json_is_integer(object)) {
    ret = TRUE;
  } else if (json_is_string(object)) {
    const char *tmp = json_string_value(object);
    int v = (int)strtoul(tmp, NULL, 10);

    if ( errno == 0 ) {
      ret = TRUE;
    }
  }

  return ret;
}

  gboolean
webra_host_json_is_real(json_t* json, const gchar* uri, ...)
{
  __FUNC_IN__
  gboolean ret = FALSE;
  json_t* object;

  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  object = webra_host_json_get_object(json, temp_uri);

  if (json_is_real(object)) {
    ret = TRUE;
  }

  return ret;
}

  gboolean
webra_host_json_is_string(json_t* json, const gchar* uri, ...)
{
  __FUNC_IN__
  gboolean ret = FALSE;
  json_t* object;

  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));

  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  object = webra_host_json_get_object(json, temp_uri);

  if (json_is_string(object)) {
    ret = TRUE;
  }

  return ret;
}

  gboolean
webra_host_json_is_array(json_t* json, const gchar* uri, ...)
{
  __FUNC_IN__
  gboolean ret = FALSE;
  json_t* object;

  gchar temp_uri[WEBRA_MAX_KEY_LENGTH];
  memset(temp_uri, 0x00, sizeof(temp_uri));
  
  if (uri == NULL) { return FALSE; }
  WEBRA_HOST_VA_PRINT(uri, uri, temp_uri);

  object = webra_host_json_get_object(json, temp_uri);

  if (json_is_array(object)) {
    ret = TRUE;
  }

  return ret;
}
////////////////////////////////////////////////////////////////////////////////
