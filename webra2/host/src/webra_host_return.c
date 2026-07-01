#include "webra_host_return.h"
#include "webra_host_json.h"

////////////////////////////////////////////////////////////////////////////////
// global variable
static json_t* _return_json = NULL;
static const gchar* _key;

////////////////////////////////////////////////////////////////////////////////
  void
webra_host_return_init(void)
{
  __FUNC_IN__
  if (_return_json != NULL) {
    webra_host_return_free();
  }
  _return_json = json_object();

  return;
}

  void
webra_host_return_set(const gchar* key)
{
  __FUNC_IN__
  _key = key;
}

  void
webra_host_return_free(void)
{
  __FUNC_IN__
  // TODO: json free here
  json_decref(_return_json);
  _return_json = NULL;
  _key = NULL;
}

  json_t*
webra_host_return_get_list(void)
{
  __FUNC_IN__
  return _return_json;
}

////////////////////////////////////////////////////////////////////////////////
  void
webra_return_boolean(const gchar* key, gboolean value, ...)
{
  __FUNC_IN__
  gchar temp_key[WEBRA_MAX_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  if (key == NULL) {
    g_snprintf(temp_key, sizeof(temp_key), "data/%s", _key);
  } else {
    WEBRA_HOST_VA_PRINT(value, key, temp_key);

    g_snprintf(temp_key, sizeof(temp_key), "data/%s/%s", _key, temp_key);
  }

  webra_host_json_set_boolean(_return_json, temp_key, value);

  return;
}

  void
webra_return_int(const gchar* key, gint value, ...)
{
  __FUNC_IN__
  gchar temp_key[WEBRA_MAX_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  if (key == NULL) {
    g_snprintf(temp_key, sizeof(temp_key), "data/%s", _key);
  } else {
    WEBRA_HOST_VA_PRINT(value, key, temp_key);

    g_snprintf(temp_key, sizeof(temp_key), "data/%s/%s", _key, temp_key);
  }
  webra_host_json_set_integer(_return_json, temp_key, (glong)value);
  return;
}

  void
webra_return_real(const gchar* key, double value, ...)
{
  __FUNC_IN__
  gchar temp_key[WEBRA_MAX_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));
  if (key == NULL) {
    g_snprintf(temp_key, sizeof(temp_key), "data/%s", _key);
  } else {
    WEBRA_HOST_VA_PRINT(value, key, temp_key);

    g_snprintf(temp_key, sizeof(temp_key), "data/%s/%s", _key, temp_key);
  }
  webra_host_json_set_real(_return_json, temp_key, (double)value);
  return;
}

  void
webra_return_uint(const gchar* key, guint value, ...)
{
  __FUNC_IN__
  gchar temp_key[WEBRA_MAX_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));
  if (key == NULL) {
    g_snprintf(temp_key, sizeof(temp_key), "data/%s", _key);
  } else {
    WEBRA_HOST_VA_PRINT(value, key, temp_key);

    g_snprintf(temp_key, sizeof(temp_key), "data/%s/%s", _key, temp_key);
  }
  webra_host_json_set_unsigned_integer(_return_json, temp_key, (gulong)value);
  return;
}

  void
webra_return_char(const gchar* key, gchar value, ...)
{
  __FUNC_IN__
  gchar temp_key[WEBRA_MAX_KEY_LENGTH],
        temp_value[WEBRA_MAX_VALUE_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));
  memset(temp_value, 0x00, sizeof(temp_value));

  if (key == NULL) {
    g_snprintf(temp_key, sizeof(temp_key), "data/%s", _key);
  } else {
    WEBRA_HOST_VA_PRINT(value, key, temp_key);

    g_snprintf(temp_key, sizeof(temp_key), "data/%s/%s", _key, temp_key);
  }
  g_snprintf(temp_value, sizeof(temp_value), "%c", value);
  webra_host_json_set_string(_return_json, temp_key, temp_value);
  return;
}

  void
webra_return_long(const gchar* key, glong value, ...)
{
  __FUNC_IN__
  gchar temp_key[WEBRA_MAX_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  if (key == NULL) {
    g_snprintf(temp_key, sizeof(temp_key), "data/%s", _key);
  } else {
    WEBRA_HOST_VA_PRINT(value, key, temp_key);

    g_snprintf(temp_key, sizeof(temp_key), "data/%s/%s", _key, temp_key);
  }
  webra_host_json_set_integer(_return_json, temp_key, (glong)value);
  return;
}

  void
webra_return_string(const gchar* key, const gchar* value, ...)
{
  __FUNC_IN__
  gchar temp_key[WEBRA_MAX_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  if (value == NULL) {
    return;
  }

  if (key == NULL) {
    g_snprintf(temp_key, sizeof(temp_key), "data/%s", _key);
  } else {
    WEBRA_HOST_VA_PRINT(value, key, temp_key);

    g_snprintf(temp_key, sizeof(temp_key), "data/%s/%s", _key, temp_key);
  }

  webra_host_json_set_string(_return_json, temp_key, value);
  return;
}

////////////////////////////////////////////////////////////////////////////////
  void
webra_host_return_log(const gchar* format, ...)
{
  gchar temp_string[WEBRA_MAX_VALUE_LENGTH];
  memset(temp_string, 0x00, sizeof(temp_string));

  if (format == NULL) {
    return;
  }

  WEBRA_HOST_VA_PRINT(format, format, temp_string);

  webra_host_json_array_append_string(_return_json, "log", temp_string);

  return;
}

////////////////////////////////////////////////////////////////////////////////
  void
webra_host_return_http_status(WEBRA_HOST_RETURN_CODE http_status)
{
  // zlog_error(webra_log_get_host_zc(),"http_status : %d", http_status);
  if (http_status == TRUE) {
    http_status = WEBRA_HOST_RETURN_SUCCESS;
  } else if (http_status == FALSE) {
    http_status = WEBRA_HOST_RETURN_INTERNEL_ERROR;
  } else {

  }

  webra_host_json_set_unsigned_integer(_return_json, "http_status", (gulong)http_status);
}
////////////////////////////////////////////////////////////////////////////////
