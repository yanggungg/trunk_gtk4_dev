#include "webra_host.h"
#include "webra_host_api.h"

////////////////////////////////////////////////////////////////////////////////
static WEBRA_API_PARAM* _curr_param = NULL;
static json_t* _curr_param_json = NULL;
////////////////////////////////////////////////////////////////////////////////
static WEBRA_API_PARAM* webra_host_get_param_by_id(gchar* key);
////////////////////////////////////////////////////////////////////////////////

  gboolean
webra_host_set_param(WEBRA_API_PARAM* param_info, json_t* param)
{
  gint  index,
        param_info_length = webra_host_param_length(param_info),
        error_flag = FALSE,
        valid_flag = FALSE;

  const gchar *name;
  _curr_param = param_info;
  _curr_param_json = param;

  gboolean param_boolean;
  gint param_int;
  guint param_uint;
  const gchar *param_char;
  glong param_long;
  const gchar* param_string = NULL;

  for (index = 0 ; index < param_info_length ; index += 1) {
    memset(&(param_info[index].val), 0x00, sizeof(GValue));
    name = param_info[index].name;
    valid_flag = FALSE;

    // TODO: json -> param 추출

    switch (param_info[index].type) {
      case WEBRA_PARAM_NONE:
        //g_value_init(&(param_info[index].val), G_TYPE_INVALID);
        g_value_init(&(param_info[index].val), G_TYPE_NONE);
        zlog_debug(webra_log_get_host_zc(),"%d [none] %s : none", index, name);
        break;

      case WEBRA_PARAM_BOOLEAN:

        if (webra_host_json_is_boolean(param, name)) {
          param_boolean = webra_host_json_get_boolean(param, name);
          gboolean valid_result = webra_param_valid_boolean(param_info[index], param_boolean);

          if (valid_result == TRUE) {
            g_value_init(&(param_info[index].val), G_TYPE_BOOLEAN);
            g_value_set_boolean(&(param_info[index].val), param_boolean);
            zlog_debug(webra_log_get_host_zc(),"%d [bool] %s : %d", index, name, param_boolean);
            param_info[index].valid = TRUE;
            valid_flag = TRUE;
          }
        }

        if (valid_flag != TRUE) {
          param_info[index].valid = FALSE;
          if (!param_info[index].optional) {
            error_flag = TRUE;
            zlog_error(webra_log_get_host_zc(),"%d [bool] %s : (NULL)", index, name);
            webra_host_return_log("[bool] %s : min[%d] max[%d] val[%d]",
              name, param_info[index].min, param_info[index].max, param_boolean);
          } else {
            zlog_error(webra_log_get_host_zc(),"%d [bool] %s : (NULL) [optional]\n", index, name);
            webra_host_return_log("[bool] %s : min[%d] max[%d] val[%d] (optional)",
              name, param_info[index].min, param_info[index].max, param_boolean);
          }
        }
        break;

      case WEBRA_PARAM_INT:

        if (webra_host_json_is_integer(param, name)) {
          param_int = (gint)webra_host_json_get_integer(param, name);
          gboolean valid_result = webra_param_valid_int(param_info[index], param_int);

          if (valid_result == TRUE) {
            g_value_init(&(param_info[index].val), G_TYPE_INT);
            g_value_set_int(&(param_info[index].val), param_int);
            zlog_debug(webra_log_get_host_zc(),"%d [int]  %s : %d", index, name, param_int);
            param_info[index].valid = TRUE;
            valid_flag = TRUE;
          }

        }

        if (valid_flag != TRUE) {
          param_info[index].valid = FALSE;
          if (!param_info[index].optional) {
            error_flag = TRUE;
            zlog_error(webra_log_get_host_zc(),"%d [int] %s : (NULL)", index, name);
            webra_host_return_log("[int] %s : min[%d] max[%d] val[%d]",
              name, param_info[index].min, param_info[index].max, param_int);
          } else {
            zlog_error(webra_log_get_host_zc(),"%d [int] %s : (NULL) [optional]\n", index, name);
            webra_host_return_log("[int] %s : min[%d] max[%d] val[%d] (optional)",
              name, param_info[index].min, param_info[index].max, param_int);
          }
        }
        break;

      case WEBRA_PARAM_UINT:
        if (webra_host_json_is_integer(param, name)) {
          param_uint = (guint)webra_host_json_get_integer(param, name);
          gboolean valid_result = webra_param_valid_uint(param_info[index], param_uint);
          if (valid_result == TRUE) {
            g_value_init(&(param_info[index].val), G_TYPE_UINT);
            g_value_set_uint(&(param_info[index].val), param_uint);
            zlog_debug(webra_log_get_host_zc(),"%d [uint] %s : %d", index, name, param_uint);
            param_info[index].valid = TRUE;
            valid_flag = TRUE;
          }
        }

        if (valid_flag != TRUE) {
          param_info[index].valid = FALSE;
          if (!param_info[index].optional) {
            error_flag = TRUE;
            zlog_error(webra_log_get_host_zc(),"%d [uint] %s : (NULL)", index, name);
            webra_host_return_log("[uint] %s : min[%d] max[%d] val[%d]",
              name, param_info[index].min, param_info[index].max, param_uint);
          } else {
            zlog_error(webra_log_get_host_zc(),"%d [uint] %s : (NULL) [optional]\n", index, name);
            webra_host_return_log("[uint] %s : min[%d] max[%d] val[%d] (optional)",
              name, param_info[index].min, param_info[index].max, param_uint);
          }
        }
        break;

      case WEBRA_PARAM_CHAR:

        if (webra_host_json_is_string(param, name)) {
          param_char = webra_host_json_get_string(param, name);
          gboolean valid_result = webra_param_valid_char(param_info[index], param_char);

          if (valid_result == TRUE) {
            g_value_init(&(param_info[index].val), G_TYPE_CHAR);
            g_value_set_schar(&(param_info[index].val), param_char[0]);
            zlog_debug(webra_log_get_host_zc(),"%d [char] %s : %c", index, name, param_char[0]);
            param_info[index].valid = TRUE;
            valid_flag = TRUE;
          }
        }

        if (valid_flag != TRUE) {
          param_info[index].valid = FALSE;
          if (!param_info[index].optional) {
            error_flag = TRUE;
            zlog_error(webra_log_get_host_zc(),"%d [char] %s : (NULL)", index, name);
            webra_host_return_log("[char] %s : min[%d] max[%d] val[%d]",
              name, param_info[index].min, param_info[index].max, param_char[0]);
          } else {
            zlog_error(webra_log_get_host_zc(),"%d [char] %s : (NULL) [optional]\n", index, name);
            webra_host_return_log("[char] %s : min[%d] max[%d] val[%d] (optional)",
              name, param_info[index].min, param_info[index].max, param_char[0]);
          }
        }
        break;

      case WEBRA_PARAM_LONG:

        if (webra_host_json_is_integer(param, name)) {
          param_long = (glong)webra_host_json_get_integer(param, name);
          gboolean valid_result = webra_param_valid_long(param_info[index], param_long);

          if (valid_result == TRUE) {
            g_value_init(&(param_info[index].val), G_TYPE_LONG);
            g_value_set_long(&(param_info[index].val), param_long);
            zlog_debug(webra_log_get_host_zc(),"%d [long] %s : %ld", index, name, param_long);
            param_info[index].valid = TRUE;
            valid_flag = TRUE;
          }
        }

        if (valid_flag != TRUE) {
          param_info[index].valid = FALSE;
          if (!param_info[index].optional) {
            error_flag = TRUE;
            zlog_error(webra_log_get_host_zc(),"%d [long] %s : (NULL)", index, name);
            webra_host_return_log("[long] %s : min[%d] max[%d] val[%d]",
              name, param_info[index].min, param_info[index].max, param_long);
          } else {
            zlog_error(webra_log_get_host_zc(),"%d [long] %s : (NULL) [optional]\n", index, name);
            webra_host_return_log("[long] %s : min[%d] max[%d] val[%d] (optional)",
              name, param_info[index].min, param_info[index].max, param_long);
          }
        }
        break;

      case WEBRA_PARAM_STRING:

        if (webra_host_json_is_string(param, name)) {
          param_string = webra_host_json_get_string(param, name);
          gboolean valid_result = webra_param_valid_string(param_info[index], param_string);

          if (valid_result == TRUE) {
            g_value_init(&(param_info[index].val), G_TYPE_STRING);
            g_value_set_string(&(param_info[index].val), param_string);
            zlog_debug(webra_log_get_host_zc(),"%d [str]  %s : %s", index, name, param_string);
            param_info[index].valid = TRUE;
            valid_flag = TRUE;
          }
        }

        if (valid_flag != TRUE) {
          param_info[index].valid = FALSE;
          if (!param_info[index].optional) {
            error_flag = TRUE;
            zlog_error(webra_log_get_host_zc(),"%d [str] %s : (NULL)", index, name);
            webra_host_return_log("[str] %s : min[%d] max[%d] val[%d]",
              name, param_info[index].min, param_info[index].max, param_string ? strlen(param_string) : 0);
          } else {
            zlog_error(webra_log_get_host_zc(),"%d [str] %s : (NULL) [optional]\n", index, name);
            webra_host_return_log("[str] %s : min[%d] max[%d] val[%d] (optional)",
              name, param_info[index].min, param_info[index].max, param_string ? strlen(param_string) : 0);
          }
        }
        break;

      default:
        zlog_error(webra_log_get_host_zc(),"Unknown param type %s %d\n"
            , param_info[index].name
            , param_info[index].type);
        break;
    }
  }

  if (!error_flag) {
    return TRUE;
  } else {
    webra_host_free_param(param_info);
    return FALSE;
  }
}

  gboolean
webra_host_free_param(WEBRA_API_PARAM* param_info)
{
  gint  index,
        param_info_length;

  param_info_length = webra_host_param_length(param_info);

  for (index = 0 ; index < param_info_length ; index += 1) {
    if (param_info[index].valid) {
      g_value_unset(&(param_info[index].val));
    }
  }

  _curr_param = NULL;
  _curr_param_json = NULL;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  gint
webra_host_param_length(WEBRA_API_PARAM* param_info)
{
  gint ret = 0;
  while (param_info[ret].name != NULL) {
    ret += 1;
  }
  return ret;
}

  static WEBRA_API_PARAM*
webra_host_get_param_by_id(gchar* key)
{
  gint index;

  if (_curr_param == NULL) {
    return NULL;
  }

  for (index = 0; _curr_param[index].name != NULL; index += 1) {
    if (strcmp(_curr_param[index].name, key) == 0) {
      return &_curr_param[index];
      break;
    }
  }
  return NULL;
}

  gboolean
webra_host_is_valid(gchar* key, ...) {
  WEBRA_API_PARAM  *param = NULL;
  gboolean ret = FALSE;
  gchar temp_key[WEBRA_MAX_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  if (_curr_param == NULL)
    return ret;

  va_list arg;
  va_start(arg, key);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

  param = webra_host_get_param_by_id(temp_key);

  if (param != NULL && param->valid) {
    ret = TRUE;
  }

  return ret;
}
////////////////////////////////////////////////////////////////////////////////

  gboolean
webra_param_boolean(gchar* key, ...)
{
  WEBRA_API_PARAM  *param = NULL;
  gboolean ret = FALSE;
  gchar temp_key[WEBRA_MAX_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  if (_curr_param == NULL)
    return ret;

  va_list arg;
  va_start(arg, key);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

  param = webra_host_get_param_by_id(temp_key);

  if (param != NULL) {
    if (G_VALUE_HOLDS_BOOLEAN(&param->val)) {
      ret = g_value_get_boolean(&param->val);
    }
  }

  return ret;
}

  gint
webra_param_int(gchar* key, ...)
{
  WEBRA_API_PARAM  *param = NULL;
  gint ret = 0;
  gchar temp_key[WEBRA_MAX_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  if (_curr_param == NULL)
    return ret;

  va_list arg;
  va_start(arg, key);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

  param = webra_host_get_param_by_id(temp_key);
  if (param != NULL) {
    if (G_VALUE_HOLDS_INT(&param->val)) {
      ret = g_value_get_int(&param->val);
    }
  }

  return ret;
}

  guint
webra_param_uint(gchar* key, ...)
{
  WEBRA_API_PARAM  *param = NULL;
  guint ret = 0xffffffff;
  gchar temp_key[WEBRA_MAX_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  if (_curr_param == NULL)
    return ret;

  va_list arg;
  va_start(arg, key);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

  param = webra_host_get_param_by_id(temp_key);

  if (param != NULL) {
    if (G_VALUE_HOLDS_UINT(&param->val)) {
      ret = g_value_get_uint(&param->val);
    } else if (G_VALUE_HOLDS_INT(&param->val)) {
      gint t = g_value_get_int(&param->val);
      if( t >= 0 ) {
        ret = (uint) t;
      }
    }
  }

  return ret;
}

  gchar
webra_param_char(gchar* key, ...)
{
  WEBRA_API_PARAM  *param = NULL;
  gchar ret = '\0';
  gchar temp_key[WEBRA_MAX_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  if (_curr_param == NULL)
    return ret;

  va_list arg;
  va_start(arg, key);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

  param = webra_host_get_param_by_id(temp_key);

  if (param != NULL) {
    if (G_VALUE_HOLDS_CHAR (&param->val)) {
      ret = g_value_get_schar(&param->val);
    }
  }

  return ret;
}

  glong
webra_param_long(gchar* key, ...)
{
  WEBRA_API_PARAM  *param = NULL;
  glong ret = 0;
  gchar temp_key[WEBRA_MAX_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  if (_curr_param == NULL)
    return ret;

  va_list arg;
  va_start(arg, key);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

  param = webra_host_get_param_by_id(temp_key);

  if (param != NULL) {
    if (G_VALUE_HOLDS_LONG(&param->val)) {
      ret = g_value_get_long(&param->val);
    }
  }

  return ret;
}

  gchar*
webra_param_string(gchar* key, ...)
{
  WEBRA_API_PARAM  *param = NULL;
  gchar *ret = NULL;
  gchar temp_key[WEBRA_MAX_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));

  if (_curr_param == NULL)
    return ret;

  va_list arg;
  va_start(arg, key);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

  param = webra_host_get_param_by_id(temp_key);

  if (param != NULL) {
    if (G_VALUE_HOLDS_STRING(&param->val)) {
      ret = (gchar*)g_value_get_string(&param->val);
    }
  }

  return ret;
}

  GValue*
webra_param_gvalue(gchar* key, ...)
{
  WEBRA_API_PARAM  *param = NULL;
  GValue* ret = NULL;
  gchar temp_key[WEBRA_MAX_KEY_LENGTH];
  memset(temp_key, 0x00, sizeof(temp_key));
  if (_curr_param == NULL)
    return ret;

  va_list arg;
  va_start(arg, key);
  g_vsnprintf(temp_key, sizeof(temp_key), key, arg);
  va_end(arg);

  param = webra_host_get_param_by_id(temp_key);

  if (param != NULL) {
    ret = &param->val;
  }

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_param_valid_boolean(WEBRA_API_PARAM param, gboolean value)
{
  gboolean ret = FALSE;

  if ((gboolean)param.min <= value && value <= (gboolean)param.max) {
    ret = TRUE;
  } else {
    // zlog_debug(webra_log_get_host_zc(),"valid boolean min[%d] max[%d] val[%d] ret[%d]",
  //   param.min, param.max, value, ret);
  }


  return ret;
}

  gboolean
webra_param_valid_int(WEBRA_API_PARAM param, gint value)
{
  gboolean ret = FALSE;

  if (param.min <= value && value <= param.max) {
    //zlog_debug(webra_log_get_host_zc(),"int valid");
    ret = TRUE;
  } else {
    //zlog_error(webra_log_get_host_zc(),"int invalid");
  }

  // zlog_debug(webra_log_get_host_zc(),"valid int min[%d] max[%d] val[%d] ret[%d]",
  //           param.min, param.max, value, ret);

  return ret;
}

  gboolean
webra_param_valid_uint(WEBRA_API_PARAM param, guint value)
{
  gboolean ret = FALSE;

  if ((guint)param.min <= value && value <= (guint)param.max) {
    zlog_debug(webra_log_get_host_zc(),"uint valid");
    ret = TRUE;
  } else {
    zlog_error(webra_log_get_host_zc(),"uint invalid");
  }

  zlog_debug(webra_log_get_host_zc(),"valid uint min[%u] max[%u] val[%u] ret[%d]",
             param.min, param.max, value, ret);

  return ret;
}

  gboolean
webra_param_valid_char(WEBRA_API_PARAM param, const gchar* value)
{
  gboolean ret = FALSE;

  if ((gchar)param.min <= value[0] && value[0] <= (gchar)param.max) {
    ret = TRUE;
  }
  // zlog_debug(webra_log_get_host_zc(),"valid char min[%d] max[%d] val[%d] ret[%d]",
    // param.min, param.max, value, ret);

  return ret;
}

  gboolean
webra_param_valid_long(WEBRA_API_PARAM param, gint64 value)
{
  gboolean ret = FALSE;

  if (param.min <= value && value <= param.max) {
    ret = TRUE;
  }
  // zlog_debug(webra_log_get_host_zc(),"valid long min[%li] max[%li] val[%li] ret[%d]",
  //   param.min, param.max, value, ret);

  return ret;
}

  gboolean
webra_param_valid_string(WEBRA_API_PARAM param, const gchar* value)
{
  gboolean ret = FALSE;
  if (value == NULL) return FALSE;
  gint64 string_length = strlen(value);

  if (param.min <= string_length && string_length <= param.max) {
    ret = TRUE;
  }
  // zlog_debug(webra_log_get_host_zc(),"valid string min[%d] max[%d] val[%d] ret[%d]",
  //   param.min, param.max, string_length, ret);

  return ret;
}

  gboolean
webra_param_valid_gvalue(WEBRA_API_PARAM param, GValue* value)
{
  gboolean ret = FALSE;

  // TODO: impl.
  //

  return ret;
}

json_t*
webra_get_param_json() {
  return _curr_param_json;
}
////////////////////////////////////////////////////////////////////////////////
