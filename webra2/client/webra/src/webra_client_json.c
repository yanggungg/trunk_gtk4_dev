#include "webra_client_json.h"

////////////////////////////////////////////////////////////////////////////////
json_t* _regex_json = NULL;
////////////////////////////////////////////////////////////////////////////////
const gchar*  webra_client_json_regex_get(const gchar* regex_key);
gboolean      webra_client_json_regex_is_match(const gchar* regex, gchar* token);

////////////////////////////////////////////////////////////////////////////////
GList* _webra_substitution_json = NULL;
////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_client_json_init(gchar* regex_path)
{
  json_error_t err;

  _regex_json = json_load_file(regex_path, 0, &err);

  if (!_regex_json) {
    webra_client_json_error_report(err);
    return FALSE;
  }
  webra_client_json_dump(_regex_json);
  return TRUE;
}

  json_t*
webra_client_json_include(json_t* json_node, const gchar* directory_path)
{
  // 임시로 코드 만든것.
  // TODO 간혈적으로 특정 키를 skip 하고 넘어가는 경우가 있음.
  // 원인을 찾아봐야함.
  // 테스트시 httpd.sh 에서 webra.fcgi 를 한벌만 돌게끔 수정해야함.
  // 아래 #if 항목을 활성화 시키면 9월 15일 작업한 코드로 돌게됨.
  // 아래 #else 는 문제가 있는 부분임.
#if 1
  const gchar *key, *value_string;
  gchar       file_name[256], file_path[512];
  json_t      *value,
              *include_json;

  if (!json_is_object(json_node)) {
    return NULL;
  }



  // 간혈적으로 #include 할때 못읽어 오는 경우가 있음.
  // 그 경우에 몇번 다시 시도해서 #include 항목 치환하게끔 변경.
  gboolean check_include = TRUE;
  gint cnt = 0;
  while(check_include) {
    check_include = FALSE;
    cnt ++;
    void        *iter = json_object_iter(json_node);

    // TODO: json_load_file -> json_error_t . print error.
    while(iter) {
      key = json_object_iter_key(iter);
      value = json_object_iter_value(iter);

      if (json_is_object(value)) {
        webra_client_json_include(value, directory_path);
      }

      if (json_is_string(value)) {
        value_string = json_string_value(value);
        if (g_strrstr(value_string, "#include ") == value_string) {
          //zlog_debug(webra_log_get_client_zc(),"%s", value_string);
          check_include = TRUE;
          if (g_strlcpy(file_name, value_string + 9, sizeof(file_name)) >= sizeof(file_name)) {
            zlog_error(webra_log_get_client_zc(),"include file name is too long.");
          } else {
            g_sprintf(file_path, "%s%s", directory_path, file_name);
            include_json = json_load_file(file_path, 0, NULL);
            if (!include_json) {
              zlog_error(webra_log_get_client_zc(),"%s is not json file.", file_path);
            } else {
              //zlog_debug(webra_log_get_client_zc(),"%s dump", file_path);
              //webra_client_api_dump(include_json);
              webra_client_json_include(include_json, directory_path);
              json_object_set_new(json_node, key, include_json);
            }
          }
        }
      }

      iter = json_object_iter_next(json_node, iter);
    }

    if(cnt > 10) {
      break;
    }
  }
#else

void        *iter = json_object_iter(json_node);
const gchar *key, *value_string;
gchar       file_name[256], file_path[512];
json_t      *value,
            *include_json;

if (!json_is_object(json_node)) {
  return NULL;
}

// TODO: json_load_file -> json_error_t . print error.
while(iter) {
  key = json_object_iter_key(iter);
  value = json_object_iter_value(iter);

  if (json_is_object(value)) {
    webra_client_json_include(value, directory_path);
  }

  if (json_is_string(value)) {
    value_string = json_string_value(value);
    if (g_strrstr(value_string, "#include ") == value_string) {
      //zlog_debug(webra_log_get_client_zc(),"%s", value_string);
      if (g_strlcpy(file_name, value_string + 9, sizeof(file_name)) >= sizeof(file_name)) {
        zlog_error(webra_log_get_client_zc(),"include file name is too long.");
      } else {
        g_sprintf(file_path, "%s%s", directory_path, file_name);
        include_json = json_load_file(file_path, 0, NULL);
        if (!include_json) {
          zlog_error(webra_log_get_client_zc(),"%s is not json file.", file_path);
        } else {
          //zlog_debug(webra_log_get_client_zc(),"%s dump", file_path);
          //webra_client_api_dump(include_json);
          webra_client_json_include(include_json, directory_path);
          json_object_set_new(json_node, key, include_json);
        }
      }
    }
  }

  iter = json_object_iter_next(json_node, iter);
}

#endif


  return json_node;
}

  void
webra_client_json_dump(json_t* json_node)
{
  gchar* dump_string;

  dump_string = json_dumps(json_node, JSON_INDENT(2));
  zlog_debug(webra_log_get_client_zc(),"%s", dump_string);
  free(dump_string);

  return;
}

  gchar*
webra_client_json_dump_string(json_t* json_node)
{
  gchar* dump_string;
  dump_string = json_dumps(json_node, JSON_COMPACT);
  return dump_string;
}

  void
webra_client_json_error_report(json_error_t error)
{
  zlog_error(webra_log_get_client_zc(),"query string parsing error!");
  zlog_error(webra_log_get_client_zc(),"%s", error.text);
  zlog_error(webra_log_get_client_zc(),"line [%d] column [%d] position[%d]", error.line, error.column, error.position);
  zlog_error(webra_log_get_client_zc(),"source : %s", error.source);
}
////////////////////////////////////////////////////////////////////////////////
  json_t*
webra_client_json_get_object(json_t* json, const gchar* uri)
{
  guint count_token;
  gchar   **token_uri;
  json_t  *curr_json = json,
          *prev_json = NULL;

  token_uri = g_strsplit_set(uri, "/", -1);

  for (count_token = 0 ; token_uri[count_token] != NULL ; count_token += 1) {
    prev_json = curr_json;
    curr_json = json_object_get(curr_json, token_uri[count_token]);

    if (!curr_json) {
      curr_json = webra_client_json_get_regex_object(prev_json, token_uri[count_token]);
      if (!curr_json) {

        break;
      } else {
      }
    } else {
    }
  }

  g_strfreev(token_uri);

  return curr_json;
}

  const gchar *
webra_client_json_get_value(json_t* json, const gchar* uri)
{
  json_t* json_object;

  json_object = webra_client_json_get_object(json, uri);

  if (json_object) {
    return json_string_value(json_object);
  }

  return NULL;
}

  gint
webra_client_json_get_integer(json_t* json, const gchar* uri)
{
  json_t* json_object;
  gint ret = 0;

  json_object = webra_client_json_get_object(json, uri);

  if (json_object) {
    ret = json_integer_value(json_object);
  }

  return ret;
}

  json_t*
webra_client_json_get_regex_object(json_t* json, gchar* token)
{
  json_t        *ret = NULL,
                *curr_json;
  void*         iter;
  const gchar   *key,
                *regex;

  curr_json = json;
  iter = json_object_iter(curr_json);

  while (iter != NULL) {
    key = json_object_iter_key(iter);

    regex = webra_client_json_regex_get(key);
    if (regex) {
      if (webra_client_json_regex_is_match(regex, token)) {
        curr_json = json_object_get(curr_json, key);
        ret = webra_client_json_string_substitution(curr_json, key, token);
        break;
      }
    }
    iter = json_object_iter_next(curr_json, iter);
  }

  return ret;
}
////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_client_json_set_object(json_t* root, const gchar* uri, json_t* object)
{
  guint count_token;
  gchar   **token_uri;
  json_t  *curr_json = root,
          *child_json_node;
  gboolean ret = FALSE;

  token_uri = g_strsplit_set(uri, "/", -1);

  for (count_token = 0; token_uri[count_token + 1] != NULL ; count_token += 1) {
    child_json_node = json_object_get(curr_json, token_uri[count_token]);

    if (!child_json_node) {
      json_object_set_new(curr_json, token_uri[count_token], json_object());
      curr_json = json_object_get(curr_json, token_uri[count_token]);
    } else {
      curr_json = child_json_node;
    }
  }

  if (curr_json) {
    json_object_set_new(curr_json, token_uri[count_token], object);
    ret = TRUE;
  } else {
    zlog_error(webra_log_get_client_zc(),"json set object error!!");
    ret = FALSE;
  }

  g_strfreev(token_uri);

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
// $ ˆì•½get set clear
// id param ˜ë‹¤ ìš©´ì•¼
// string ì£¼ë©´ ì¹˜í™˜´ì„œ „ë‹¬˜ëŠ” ê²ƒìœ¼ë¡ í—·

  const gchar*
webra_client_json_regex_get(const gchar* regex_key)
{
  return json_string_value(json_object_get(_regex_json, regex_key));
}

  gboolean
webra_client_json_regex_is_match(const gchar* regex, gchar* token)
{
  gboolean ret = FALSE;

  ret = g_regex_match_simple (regex, token, 0, 0);
  return ret;
}
////////////////////////////////////////////////////////////////////////////////
// target -> substitutor
// return : newly-allocated json
  json_t*
webra_client_json_string_substitution(json_t* json, const gchar* target, gchar* substitutor)
{
  json_t  *ret_json = NULL;
  gchar   *dump_string,
          **split_array,
          *substituted;

  dump_string = json_dumps(json, JSON_COMPACT);
  split_array = g_strsplit(dump_string, target, -1);
  substituted = g_strjoinv(substitutor, split_array);

  ret_json = json_loads(substituted, 0, NULL);
  zlog_debug(webra_log_get_client_zc(),"[%p] <- [%p]", _webra_substitution_json, ret_json);
  _webra_substitution_json = g_list_append(_webra_substitution_json, ret_json);

  free(dump_string);
  g_strfreev(split_array);
  g_free(substituted);

  return ret_json;
}

  gboolean
webra_client_json_substitution_free(void)
{
  zlog_debug(webra_log_get_client_zc(),"[%s]", __func__);

  GList* curr_node = _webra_substitution_json;
  json_t* json_object;

  for (;curr_node != NULL ; curr_node = g_list_next(curr_node)) {
    json_object = (json_t*)curr_node->data;
    if (json_object) {
      json_decref(json_object);
    }
  }

  if ( _webra_substitution_json != NULL ) {
    g_list_free(_webra_substitution_json);
  } else {
    zlog_debug(webra_log_get_client_zc(),"_webra_substitution_json is NULL");
  }

  _webra_substitution_json = NULL;

  return TRUE;
}
///////////////////////////////////////////////////////////////////////////////
