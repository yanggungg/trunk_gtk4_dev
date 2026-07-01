#include "webra_host_env.h"

////////////////////////////////////////////////////////////////////////////////
static json_t* _env_json;
static json_t* _cookie;

gboolean webra_host_env_parse_cookie(const gchar* string, json_t* param);
////////////////////////////////////////////////////////////////////////////////

  gboolean
webra_host_env_init(json_t* env_json)
{
  _env_json = env_json;
  _cookie = json_object();

  if (env_json) {
    webra_host_env_parse_cookie(
      webra_host_json_get_string(_env_json, "HTTP_COOKIE"),
      _cookie
    );
  }
  return TRUE;
}

  gboolean
webra_host_env_free()
{
  json_decref(_cookie);
  _env_json = NULL;
  _cookie = NULL;

  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////

  const gchar*
webra_host_env_get(gchar* key)
{
  if (key == NULL || _env_json == NULL) {return NULL;}

  return webra_host_json_get_string(_env_json, key);
}

  const gchar*
webra_host_cookie_get(gchar* key)
{
  if (key == NULL || _cookie == NULL) {return NULL;}

  return webra_host_json_get_string(_cookie, "%s/value", key);
}

  gboolean
webra_host_cookie_set(gchar* key, gchar* value, gint expire)
{
  gboolean ret = TRUE;

  if (key == NULL || _env_json == NULL || value == NULL) {return FALSE;}

  webra_host_json_set_string(_cookie, "%s/value", value, key);
  webra_host_json_set_integer(_cookie, "%s/expire", expire, key);

  return ret;
}

  gboolean
webra_host_cookie_remove(gchar* key)
{
  if (key == NULL || _env_json == NULL) {return FALSE;}
  return webra_host_json_del(_cookie, key);
}

////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_host_env_parse_cookie(const gchar* string, json_t* param)
{
  gboolean ret = FALSE;

  gchar **amp_token, // ;
        **eq_token;  // =

  gint  amp_count,
        eq_count;

  if (string != NULL && strlen(string) > 0) {
    amp_token = g_strsplit_set(string, ";", -1);

    for (amp_count = 0 ; amp_token[amp_count] != NULL ; amp_count += 1) {
      eq_token = g_strsplit_set(amp_token[amp_count], "=", -1);
      webra_host_json_set_string(param, "%s/value", g_strstrip(eq_token[1]), g_strstrip(eq_token[0]));

      g_strfreev(eq_token);
    }

    g_strfreev(amp_token);
  }

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
