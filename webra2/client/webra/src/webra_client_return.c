#include "webra_client_return.h"
#include "webra_client_socket.h"
#include "webra_client_json.h"
#include "webra_client_fcgi.h"

////////////////////////////////////////////////////////////////////////////////
WEBRA_CLIENT_RETURN_MSG _webra_client_return_msg[] = {
  {WEBRA_RETURN_SUCCESS,        HTTP_STATUS_OK,                     "Success"},
  {WEBRA_RETURN_FCGI_ACCEPT,    HTTP_STATUS_SERVICE_UNAVAILABLE,    "FCGI Accept error"},
  {WEBRA_RETURN_EMPTY,          HTTP_STATUS_BAD_REQUEST,            "Input query is empty"},
  {WEBRA_RETURN_INVALID_URI,    HTTP_STATUS_METHOD_NOT_ALLOWED,     "Invalid URI"},
  {WEBRA_RETURN_API_DEF_ERROR,  HTTP_STATUS_NOT_ACCEPTABLE,         "API Definition Error"},
  {WEBRA_RETURN_NOT_JSON,       HTTP_STATUS_UNPROCESSABLE_ENTITY,   "JSON Parse error"},
  {WEBRA_RETURN_INVALID_JSON,   HTTP_STATUS_UNPROCESSABLE_ENTITY,   "JSON is not valid format"},
  {WEBRA_RETURN_LEGACY_API,     HTTP_STATUS_OK,                     "Success"},
  {WEBRA_RETURN_FILE_OPEN_ERROR,HTTP_STATUS_NOT_FOUND,              "NOT FOUND"},
};

#define WEBRA_CLIENT_RETURN_MSG_LENGTH sizeof(_webra_client_return_msg)/sizeof(_webra_client_return_msg[0])

const gchar* _WEBRA_RETURN_MESSAGE[] = {
  "Success",
  "FCGI Accept error",
  "Input query is empty",
  "Invalid URI",
  "API Definition Error",
  "JSON Parse error"
};

////////////////////////////////////////////////////////////////////////////////

WEBRA_CLIENT_RETURN_MSG* webra_client_return_get_msg(WEBRA_CLIENT_ERROR_CODE code);
const gchar* webra_client_return_get_msg_string(WEBRA_CLIENT_ERROR_CODE code);
WEBRA_CLIENT_HTTP_STATUS webra_client_return_get_http_status(WEBRA_CLIENT_ERROR_CODE code);

////////////////////////////////////////////////////////////////////////////////
// global
json_t* _webra_return_log;
////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_client_return_init(void)
{
  _webra_return_log = json_array();
  return TRUE;
}

  guint
webra_client_return(WEBRA_CLIENT_ERROR_CODE code, WEBRA_CLIENT_API_TYPE api_type, GString* result_string, GString* cookie_string)
{

  // gchar * parseData;
  gchar * http_status_msg;


  json_t  *recv_json,
          *sapi_return_http_code,
          *sapi_return_data,
          *sapi_return_log,
          *session_json,
          *download_file_json;
  json_error_t recv_err;

  json_t* json_ret = json_object();
  //GString *header = g_string_new(NULL);

  guint http_status = 0;

  recv_json = json_loads(result_string->str, 0, &recv_err);
  sapi_return_http_code = json_object_get(recv_json, "http_status");
  sapi_return_data = json_object_get(recv_json, "data");
  sapi_return_log = json_object_get(recv_json, "log");
  session_json = json_object_get(sapi_return_data, "_session");
  download_file_json = json_object_get(sapi_return_data, "_file");


  /////////////////////
  // session related (cookie)
  if( session_json != NULL ) {
    GString *header = g_string_new(NULL);
    const char *key;
    json_t *val;

    webra_client_json_get_integer(session_json, "expire");
    webra_client_json_get_integer(session_json, "maxage");

    json_object_del(session_json, "expire");
    json_object_del(session_json, "maxage");

    json_object_foreach(session_json, key, val) {
      switch( json_typeof(val) ) {
        case JSON_STRING:
          FCGI_printf("Set-Cookie: %s=%s; Path=/;\r\n", key, json_string_value(val));

          break;
        case JSON_INTEGER:
          g_string_printf(header, "Set-Cookie: %s=%"JSON_INTEGER_FORMAT"; Path=/;\r\n", key, json_integer_value(val));
          FCGI_printf("%s",header->str);
          // FCGI_puts(header->str);
          break;
        default:
          break;
      }
    }
    g_string_free(header, true);
  }

  // TODO: error handle

  /////////////////////
  // download
  if( download_file_json != NULL ) {
    const char *download_filepath, *download_filename;
    download_filepath = webra_client_json_get_value(download_file_json, "filepath");
    download_filename = webra_client_json_get_value(download_file_json, "filename");

    if( download_filename == NULL ) {
      download_filename = strrchr(download_filepath, '/') + 1;
    }

    zlog_info(webra_log_get_client_zc(),"download filename: path:[%s|%p] name[%s|%p]",
        download_filepath, download_filepath,
        download_filename, download_filename);

    if( download_filepath != NULL ) {
      FILE *fp = fopen(download_filepath, "r");
      int fileSize;
      char* fileData;

      if( fp != NULL ) {
        fseek(fp, 0L, SEEK_END);
        fileSize = ftell(fp);
        zlog_info(webra_log_get_client_zc(),"len: %d", fileSize);
        rewind(fp);

        fileData = (char *)malloc(fileSize);
        fread(fileData, sizeof(char), fileSize, fp);
        fclose(fp);

        FCGI_printf("Content-Disposition: attachment;filename=\"%s\"\r\n", download_filename);
        FCGI_printf("Content-Transfer-Encoding: binary\r\n");
        FCGI_printf("Expires: 0\r\n");
        FCGI_printf("Cache-Control: must-revalidate, post-check=0, pre-check=0\r\n");
        FCGI_printf("Pragma: public\r\n");
        FCGI_printf("Content-Length: %d\r\n", fileSize);
        FCGI_printf("Content-Type: application/octet-stream\r\n\r\n");

        // Write response data.(sysdata file)
        FCGI_fwrite(fileData, fileSize, 1, FCGI_stdout);

        free(fileData);

        goto finish;
      } else {
        code = WEBRA_RETURN_FILE_OPEN_ERROR;
      }
    } else {
      code = WEBRA_RETURN_FILE_OPEN_ERROR;
    }
  }

  /////////////////////
  // status code
  if( sapi_return_http_code != NULL ) {
    webra_client_json_dump(sapi_return_http_code);
    http_status = json_integer_value(sapi_return_http_code);
  }

  if (code == WEBRA_RETURN_SUCCESS && sapi_return_http_code != NULL) {
    http_status = json_integer_value(sapi_return_http_code);
  } else {
    http_status = webra_client_return_get_http_status(code);
  }

  //g_string_printf(header, "Status: %u\r\n", http_status);
  FCGI_printf("Status: %u\r\n", http_status);

  /////////////////////
  // content
  if(api_type == WEBRA_API_TYPE_LEGACY || api_type == WEBRA_API_TYPE_LEGACY_POST){
    //legacy api
    json_t *old_cgiData = NULL, *old_cgi_subData = NULL;
    const gchar * old_cgikey, * old_cgisubkey;

    GString * return_msg = g_string_new(NULL);

    if(http_status == HTTP_STATUS_OK){

      json_object_foreach(sapi_return_data, old_cgikey, old_cgiData){
        if(g_strcmp0(old_cgikey , "api") == 0){

          json_object_foreach(old_cgiData, old_cgisubkey, old_cgi_subData) {
            gchar contentData[128];

            g_string_append(return_msg, old_cgisubkey);
            g_string_append_c(return_msg, '=');
            if (json_is_string(old_cgi_subData)){
              g_string_append(return_msg, json_string_value(old_cgi_subData));
            } else if (json_is_integer(old_cgi_subData)) {
              g_sprintf(contentData, "%lld", json_integer_value(old_cgi_subData));
              g_string_append(return_msg, contentData);
            } else if (json_is_true(old_cgi_subData)) {
              g_string_append(return_msg, "true");
            } else if (json_is_false(old_cgi_subData)) {
              g_string_append(return_msg, "false");
            } else if (json_is_null(old_cgi_subData)) {
              g_string_append(return_msg, "NULL");
            } else {
              continue;
            }

            if(api_type == WEBRA_API_TYPE_LEGACY_POST)
              g_string_append_c(return_msg, '&');
            else
              g_string_append(return_msg, "\r\n");
          }
        }
      }
    }

    if(http_status == HTTP_STATUS_OK){
      FCGI_printf("ITX-Status: 200 OK\r\n");
    }
    FCGI_printf("Content-type: html/text\r\n\r\n");

    switch(http_status){
      case HTTP_STATUS_OK:
        if(api_type == WEBRA_API_TYPE_LEGACY_POST)
          http_status_msg = g_strdup("return_code=0x00000000&return_message=WEBSVR_ERR_RET_SUCCESS&");
        else
          http_status_msg = g_strdup("return_code=0x00000000\r\nreturn_message=WEBSVR_ERR_RET_SUCCESS\r\n");
        break;
      case HTTP_STATUS_INSUFFICIENT_STORAGE:
      case HTTP_STATUS_LOOP_DETECTED:
      case HTTP_STATUS_BANDWIDTH_LIMIT_EXCEEDED:
        if(api_type == WEBRA_API_TYPE_LEGACY_POST)
          http_status_msg = g_strdup("return_code=0x00000001&return_message=WEBSVR_ERR_RET_RESOURCE&");
        else
          http_status_msg = g_strdup("return_code=0x00000001\r\nreturn_message=WEBSVR_ERR_RET_RESOURCE\r\n");
        break;
      case HTTP_STATUS_HTTP_VERSION_NOT_SUPPORTED:
      case HTTP_STATUS_METHOD_NOT_ALLOWED:
        if(api_type == WEBRA_API_TYPE_LEGACY_POST)
          http_status_msg = g_strdup("return_code=0x00000003&return_message=WEBSVR_ERR_RET_PARAMETER&");
        else
          http_status_msg = g_strdup("return_code=0x00000003\r\nreturn_message=WEBSVR_ERR_RET_PARAMETER\r\n");
        break;
      case HTTP_STATUS_UNAUTHORIZED:
      case HTTP_STATUS_PAYMENT_REQUIRED:
      case HTTP_STATUS_NOT_ACCEPTABLE:
        if(api_type == WEBRA_API_TYPE_LEGACY_POST)
          http_status_msg = g_strdup("return_code=0x00000004&return_message=WEBSVR_ERR_RET_AUTH&");
        else
          http_status_msg = g_strdup("return_code=0x00000004\r\nreturn_message=WEBSVR_ERR_RET_AUTH\r\n");
        break;
      default:
        if(api_type == WEBRA_API_TYPE_LEGACY_POST)
          http_status_msg = g_strdup("return_code=0x00000002&return_message=WEBSVR_ERR_RET_INTERNAL&");
        else
          http_status_msg = g_strdup("return_code=0x00000002\r\nreturn_message=WEBSVR_ERR_RET_INTERNAL\r\n");
        break;
    }
    if(http_status == HTTP_STATUS_OK){
      g_string_prepend(return_msg, http_status_msg);
      g_string_append(return_msg, "\r\n");
    } else {
      g_string_truncate(return_msg, 0);
      g_string_append(return_msg, http_status_msg);
    }

    zlog_debug(webra_log_get_client_zc(),"return_msg : %s", return_msg->str);

    if(http_status_msg != NULL) {
      g_free(http_status_msg);
    }

    // gchar * send_msg = g_strdup(return_msg);

    FCGI_printf("%s", return_msg->str);
    g_string_free(return_msg, TRUE);

  } else {
    if ( WEBRA_RETURN_SUCCESS <= code && code < WEBRA_RETURN_NR) {
      json_object_set_new(json_ret, "message", json_string(webra_client_return_get_msg_string(code)));
    } else {
      json_object_set_new(json_ret, "message", json_string("FCGI Return code error"));
    }

    json_object_set(json_ret, "data", sapi_return_data);

    json_array_extend(_webra_return_log, sapi_return_log);
    json_object_set(json_ret, "log", _webra_return_log);

    json_object_set_new(json_ret, "status", json_integer(http_status));

    if(http_status == HTTP_STATUS_OK){
      FCGI_printf("ITX-Status: 200 OK\r\n");
    }

    FCGI_printf("Content-type: application/json\r\n\r\n");
    // FCGI_printf("Content-type: html/text\r\n\r\n");

    gchar* dump_string;

    dump_string = json_dumps(json_ret, JSON_INDENT(2));
    //g_string_printf(result_string, "%s", dump_string);
    FCGI_printf("%s", dump_string);
    free(dump_string);
  }

finish:
  json_decref(json_ret);
  json_decref(recv_json);

  return http_status;
}

////////////////////////////////////////////////////////////////////////////////
// log
  void
webra_client_return_log_clear(void)
{
  if (json_array_size(_webra_return_log) > 0) {
    json_array_clear(_webra_return_log);
  }

  return;
}

  gboolean
webra_client_return_log_append(const gchar* value)
{
  gboolean ret = FALSE;

  if(value) {
    if (!json_is_array(_webra_return_log)) {
      webra_client_return_log_clear();
    }

    json_array_append_new(_webra_return_log,  json_string(value));
    return TRUE;
  }

  return ret;
}
////////////////////////////////////////////////////////////////////////////////
  WEBRA_CLIENT_RETURN_MSG*
webra_client_return_get_msg(WEBRA_CLIENT_ERROR_CODE code)
{
  guint count;

  for (count = 0 ; count < WEBRA_CLIENT_RETURN_MSG_LENGTH ; count += 1) {
    if (_webra_client_return_msg[count].code == code) {
      return &_webra_client_return_msg[count];
    }
  }

  return NULL;
}

  const gchar*
webra_client_return_get_msg_string(WEBRA_CLIENT_ERROR_CODE code)
{
  WEBRA_CLIENT_RETURN_MSG* msg;
  const gchar* ret = NULL;

  msg = webra_client_return_get_msg(code);

  if (msg) {
    ret = msg->string;
  } else {
    ret = NULL;
  }

  return ret;
}

  WEBRA_CLIENT_HTTP_STATUS
webra_client_return_get_http_status(WEBRA_CLIENT_ERROR_CODE code)
{
  WEBRA_CLIENT_RETURN_MSG* msg;
  WEBRA_CLIENT_HTTP_STATUS ret;

  msg = webra_client_return_get_msg(code);

  if (msg) {
    ret = msg->status;
  } else {
    ret = HTTP_STATUS_STATUS_NOT_FOUND;
  }

  return ret;
}
////////////////////////////////////////////////////////////////////////////////
