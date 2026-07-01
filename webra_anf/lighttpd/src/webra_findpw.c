#include "webra_fcgi.h"
#include <sys/errno.h>

#if WEB_FEAT_USE_FIND_PASSWORD == 1
//#define _DEBUG_FCGI_FRAMEWORK
//#define MAKE_SDK_LIST

WEBSVR_PROC websvr_recovery_get_user_list_proc;
WEBSVR_PROC websvr_recovery_auth_user_proc;
WEBSVR_PROC websvr_recovery_send_auth_code_proc;
WEBSVR_PROC websvr_recovery_input_auth_code_proc;
WEBSVR_PROC websvr_recovery_set_new_password_proc;
static char * _fileserver = "/NFDVR/webra/lighttpd/htdocs/uds/.udsfile";

#define _WEBDEBUG
//#define __ERR_HANDLER_MODE

  void
log_message(const char *fmt, ...) {
  char buff[512] = {0,};
  char sys_buff[600] = {0,};

  va_list arg;
  va_start(arg, fmt);
  vsprintf(buff, fmt, arg);
  va_end(arg);

  snprintf(sys_buff, sizeof(sys_buff)-1, "echo \"[WEBRA_DEBUG] %s\" > /dev/pts/0", buff);

  system(sys_buff);
}

WEBSVR_CMD websvr_cmd_arr[] = {
#if WEB_FEAT_USE_FIND_PASSWORD == 1
  {"recovery.get_user_list"  ,      {&websvr_recovery_get_user_list_proc, NULL,} },
  {"recovery.auth_user"  ,          {&websvr_recovery_auth_user_proc, NULL,} },
  {"recovery.send_auth_code"  ,     {&websvr_recovery_send_auth_code_proc, NULL,} },
  {"recovery.input_auth_code"  ,    {&websvr_recovery_input_auth_code_proc, NULL,} },
  {"recovery.set_new_password"  ,   {&websvr_recovery_set_new_password_proc, NULL,} },
#endif
  {NULL,}
};
///////////////////////////////////////////////////////////////////////////////////////////////

static WEBSVR_FIELD*  _websvr_table_search(WEBSVR_FIELD *field, const gchar *keyname);
static gint           _websvr_process(WEBSVR_INFO *info, WEBSVR_CMD *cmd);
static void           _websvr_web_input_method_check(WEBSVR_INFO *info, WEBSVR_FIELD *field);
static void           _websvr_web_input_optional_check(WEBSVR_INFO *info, WEBSVR_FIELD *field);
static void           _websvr_web_input_data_check(WEBSVR_INFO *info, WEBSVR_FIELD *field);
static void           _websvr_web_input_format_check(WEBSVR_INFO *info, WEBSVR_FIELD *field);
static void           _websvr_web_data_check(WEBSVR_INFO *info, WEBSVR_FIELD *field);
static gint           _websvr_web_get_data(WEBSVR_INFO *info, WEBSVR_CMD *cmd);
static gint           _websvr_get_method(WEBSVR_INFO *info);
static gboolean       _websvr_web_cmd_search(WEBSVR_INFO *info, WEBSVR_CMD *cmd);
static gint           _websvr_web_find_cmd(WEBSVR_INFO *info, WEBSVR_CMD *cmd);
static gint           _websvr_web_input(WEBSVR_INFO *info, WEBSVR_CMD *cmd);
static gint           _websvr_send(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet);
static gint           _websvr_recv(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet);
static void           _websvr_output_format(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet, WEBSVR_CMD *cmd, gint idx);
static void           _websvr_info_init(WEBSVR_INFO *info);
static void           _websvr_cmd_init(WEBSVR_CMD *cmd);
static void           _websvr_packet_init(WEBSVR_PACKET *packet);
static void           _websvr_select_init (WEBSVR_INFO *info);
static void           _websvr_close_socket(WEBSVR_INFO *info);
static int            _websvr_sock_connect(WEBSVR_INFO *info);
static int            _websvr_network_connect (WEBSVR_INFO *info);
static int            _websvr_network (WEBSVR_INFO *info);

  static void
prvStTimeSubtractHMS(struct tm *stTime, gint hour, gint min, gint sec) {
  gint day=0;

  if (stTime == NULL) return;

  if (sec) {
    if(stTime->tm_sec >= sec) {
      stTime->tm_sec -= sec;
    } else {
      stTime->tm_sec -= (sec-60);
      min++;
    }
  }

  if (min) {
    if(stTime->tm_min >= min) {
      stTime->tm_min -= min;
    } else {
      stTime->tm_min -= (min-60);
      hour++;
    }
  }

  if (hour) {
    if(stTime->tm_hour >= hour) {
      stTime->tm_hour -= hour;
    } else {
      stTime->tm_hour -= (hour-24);
      day++;
    }
  }

  if (day) {
    GDate *date = NULL;

    date = g_date_new();
    g_date_set_dmy(date, stTime->tm_mday, stTime->tm_mon+1, stTime->tm_year+1900);
    g_date_subtract_days(date, day);

    stTime->tm_year = g_date_get_year(date) - 1900;
    stTime->tm_mon = g_date_get_month(date) - 1;
    stTime->tm_mday = g_date_get_day(date);

    g_date_free(date);
    date = NULL;
  }
}

  void
websvr_get_localtime(const time_t *ttime, const gint dst, struct tm *stTime) {
  //  static struct tm stTime;
  gint db_isdst;

  localtime_r(ttime, stTime);
  //  stTime = *websvr_localtime_r(ttime);
  if(stTime->tm_isdst) {
    struct tm stTime_temp;
    time_t ttime_temp = 0;
    time_t real_time = 0;

    db_isdst = dst;

    if(!db_isdst) {
      time_t time_gab=0;
      gint hour=0, min=0, sec=0, temp=0;

      ttime_temp = *ttime;
      stTime_temp = *stTime;

      stTime_temp.tm_isdst = 0;

      real_time = mktime(&stTime_temp);

      time_gab = real_time - ttime_temp;

      hour = time_gab / 3600;
      temp = time_gab % 3600;

      if(temp) {
        min = temp / 60;
        temp %= 60;

        sec = temp;
      }

      prvStTimeSubtractHMS(stTime, hour, min, sec);
      stTime->tm_isdst = 0;
    }
  }
}


/**
 * Encode string as URL encoded string
 *
 * @param str   a pointer of source string
 *
 * @return  a malloced string pointer of URL encoded string in case of successful, otherwise returns NULL
 *
 * @code
 * char encstr = qEncodeUrl("hello 'qDecoder' world");
 * if(encstr != NULL) free(encstr);
 * @endcode
 */
  static char* 
_websvr_qEncodeUrl(const char *str) {
  char *encstr, buf[2+1];
  unsigned char c;
  int i, j;

  if (str == NULL) return NULL;
  if ((encstr = (char *)malloc((strlen(str) * 3) + 1)) == NULL) return NULL;

  for (i = j = 0; str[i]; i++) {
    c = (unsigned char)str[i];
    if ((c >= '0') && (c <= '9')) encstr[j++] = c;
    else if ((c >= 'A') && (c <= 'Z')) encstr[j++] = c;
    else if ((c >= 'a') && (c <= 'z')) encstr[j++] = c;
    else if ((c == '@') || (c == '.') || (c == '/') || (c == '\\')
        || (c == '-') || (c == '_') || (c == ':') ) encstr[j++] = c;
    else {
      sprintf(buf, "%02x", c);
      encstr[j++] = '%';
      encstr[j++] = buf[0];
      encstr[j++] = buf[1];
    }
  }
  encstr[j] = '\0';

  return encstr;
}

////////////////////////////////////////////////////////////////////////////////
////////////result print////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

static GString *err_strbuf = NULL;
static GString *ret_strbuf = NULL;

typedef enum _WEBSVR_OUTPUT_MODE_E {
  WEBSVR_OUTPUT_WEBRA = 0,
  WEBSVR_OUTPUT_API = 1,
  WEBSVR_OUTPUT_XML = 2,
  WEBSVR_OUTPUT_JSON = 3
}WEBSVR_OUTPUT_MODE_E;

static int _output_mode = WEBSVR_OUTPUT_WEBRA;
static int _output_debug = 0;
static int _output_ret = 0;

  void
websvr_print_field(const char* key, int idx, const char* val, ...) {
  if ( ret_strbuf == NULL ) {
    ret_strbuf = g_string_sized_new(1024);
  }
  g_assert(ret_strbuf);

  if( _output_mode == WEBSVR_OUTPUT_WEBRA )
    g_string_append_c(ret_strbuf, '&');

  if( idx == -1)
    g_string_append_printf(ret_strbuf, key);
  else
    g_string_append_printf(ret_strbuf, key, idx);

  g_string_append_c(ret_strbuf, '=');

  {
    va_list ap;
    int ret = 0;
    char tmp_buf[4096];

    va_start(ap, val);
    ret = vsnprintf(tmp_buf, sizeof(tmp_buf)-1 , val, ap);
    va_end(ap);

    if(ret > 0 ) {
      char *encstr = _websvr_qEncodeUrl( tmp_buf);
      gint len = 0;

      if(encstr != NULL) {
        len = strlen(encstr);
        if( len > 0 )
          g_string_append_len( ret_strbuf, encstr, len );

        free(encstr);
      }
    }
  } 

  if( _output_mode == WEBSVR_OUTPUT_API ) {
    g_string_append_len( ret_strbuf, "\r\n", 2);
  }
}

char * _output_ret_str[] = {
  "WEBSVR_ERR_RET_SUCCESS",   // = 0

  "WEBSVR_ERR_RET_SOCKET",    // = 1,
  "WEBSVR_ERR_RET_INTERNAL",  // = 2,
  "WEBSVR_ERR_RET_PARAMETER", // = 3,
#if 0
  //  "WEBSVR_ERR_RET_SEND",  // = 4,
  //  "WEBSVR_ERR_RET_RECV",  // = 5,
#endif
  "WEBSVR_ERR_RET_AUTH"       // = 6,
};

  char*
_get_output_ret_str(int ret) {
  if( ret>=0 && ret <= WEBSVR_ERR_RET_AUTH )
    return _output_ret_str[_output_ret];
  else
    return "WEBSVR_ERR_RET_UNKNOWN";
}

  void
websvr_print_handler(const char* Message, ...) {

  char tmpbuf[1024*64];
  int ret;

  va_list ap;
  va_start(ap, Message);

  if (Message == NULL) {
    if( _output_mode == WEBSVR_OUTPUT_API ) {
      char buff[1024];
      snprintf(buff, sizeof(buff),
          "return_code=0x%08x\r\nreturn_message=%s\r\n",
          _output_ret, _get_output_ret_str(_output_ret) );

      fputs( buff, stdout);
    } else if( _output_mode == WEBSVR_OUTPUT_JSON ) {

    }

    if (ret_strbuf != NULL) {
      fputs( ret_strbuf->str, stdout);
      g_string_free(ret_strbuf, TRUE);
      ret_strbuf = NULL;
    }
  } else if (!strncmp(Message, "release", 7)) {
    if ( ret_strbuf != NULL) {
      g_string_free(ret_strbuf, TRUE);
      ret_strbuf = NULL;
    }
  } else {
    if ( ret_strbuf == NULL ) {
      ret_strbuf = g_string_sized_new(1024);
    }   
    g_assert(ret_strbuf);

    ret = vsnprintf(tmpbuf, sizeof(tmpbuf) ,Message, ap);
    g_string_append(ret_strbuf, tmpbuf); 
  }
  va_end(ap);
}

////////////////////////////////////////////////////////////////////////////////
////////////error print/////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
  void
websvr_err_handler(const char* errMessage, ...) {
  char tmpbuf[1024*64];
  int ret;

  va_list ap;
  va_start(ap, errMessage);

  if (errMessage == NULL) {
    if( _output_debug ) {
#ifdef _WEBDEBUG
      if( _output_mode == WEBSVR_OUTPUT_WEBRA )
        fputs( "&debug=", stdout);
      else    // FIXME    if XML 
        fputs( "debug=", stdout);

      if ( err_strbuf != NULL) {
        fputs( err_strbuf->str, stdout);
      }
      //fputs( "\r\n\r\n", stdout);
      fflush(stdout);
#endif
    }

    if ( err_strbuf != NULL) {
      g_string_free(err_strbuf, TRUE);
      err_strbuf = NULL;
    }
  } else if (!strncmp(errMessage, "release", 7)) {
    if ( err_strbuf != NULL) {
      g_string_free(err_strbuf, TRUE);
      err_strbuf = NULL;
    }
  } else {
    if ( err_strbuf == NULL ) {
      err_strbuf = g_string_sized_new(1024);
    }

    ret = vsnprintf(tmpbuf, sizeof(tmpbuf) ,errMessage, ap);
    if (ret < 0){

    }else{
      g_string_append(err_strbuf, tmpbuf);
      g_string_append_len(err_strbuf, "<br>", 4);
    }
  }

  va_end(ap);
}


////////////////////////////////////////////////////////////////////////////////
/* Search                                   */
////////////////////////////////////////////////////////////////////////////////
  static WEBSVR_FIELD*
_websvr_table_search(WEBSVR_FIELD *field, const gchar *keyname) {
  int fidx = 0;

  if ( field == NULL ) {
    websvr_err_handler("%s field == NULL", __FUNCTION__);
    return NULL;
  }

  if ( keyname == NULL ) {
    websvr_err_handler("%s keyname == NULL", __FUNCTION__);
    return NULL;
  }

  for (fidx = 0; field[fidx].name != NULL; ++fidx) {
    if ( !strncmp( field[fidx].name, keyname, 32 ) ) {
      return &(field[fidx]);
    }
  }

  websvr_err_handler("%s keyname[%s] not found!", __FUNCTION__, keyname);
  return NULL;
}

  gint
websvr_get_int(WEBSVR_FIELD *field, const gchar *keyname) {
  WEBSVR_FIELD *field_idx = NULL;

  field_idx = _websvr_table_search(field, keyname);

  if (field_idx != NULL) {
    if( G_VALUE_HOLDS_UINT(&field_idx->gValue) || G_VALUE_HOLDS_INT(&field_idx->gValue) ) {
      return g_value_get_uint(&field_idx->gValue);
    }
  }

  websvr_err_handler("%s key[%s] not found", __FUNCTION__, keyname);
  return 0;
}

  gchar*
websvr_get_str(WEBSVR_FIELD *field, const gchar *keyname) {

  WEBSVR_FIELD *field_idx = NULL;

  field_idx = _websvr_table_search(field, keyname);

  if (field_idx != NULL) {
    if( G_VALUE_HOLDS_STRING(&field_idx->gValue) ) {
      websvr_err_handler("%s keyname[%s] gValue[%s]", __FUNCTION__, keyname, g_value_get_string(&field_idx->gValue));
      return g_value_get_string(&field_idx->gValue);
    } else {
      return "";
    }
  }

  websvr_err_handler("%s key[%s] not found", __FUNCTION__, keyname);
  return NULL;
}
////////////////////////////////////////////////////////////////////////////////
/* Process                                    */
////////////////////////////////////////////////////////////////////////////////
  static gint
_websvr_process(WEBSVR_INFO *info, WEBSVR_CMD *cmd) {
  WEBSVR_PROC *proto        = NULL;
  WEBSVR_PROC_FUNC_PTR  func_ptr  = NULL;
  WEBSVR_PACKET packet;
  gint idx;

  websvr_err_handler("%s IN ", __FUNCTION__);

  for ( idx = 0; cmd->proc[idx] != NULL; idx++ ) {
    gint cmdSpec = 0;

    _websvr_packet_init(&packet);

    proto = cmd->proc[idx];

    func_ptr = proto->func_make;
    if ( func_ptr != NULL ) {
      if (func_ptr(info, proto->field, &packet) != WEBSVR_ERR_RET_SUCCESS ) {
        websvr_err_handler("%s func_make() fail!", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
      }
    }

    if(proto->func_send)
      func_ptr = proto->func_send; 
    else
      func_ptr = _websvr_send; 

    if (func_ptr(info, proto->field, &packet) != WEBSVR_ERR_RET_SUCCESS ) {
      websvr_err_handler("%s func_send() fail!", __FUNCTION__);
      return WEBSVR_ERR_RET_SEND;
    }

    cmdSpec = packet.header.code;
    _websvr_packet_init(&packet);
    packet.header.code = cmdSpec;

    if(proto->func_receive)
      func_ptr = proto->func_receive; 
    else
      func_ptr = _websvr_recv; 

    if (func_ptr(info, proto->field, &packet) != WEBSVR_ERR_RET_SUCCESS ) {
      websvr_err_handler("%s func_receive() fail!", __FUNCTION__);
      return WEBSVR_ERR_RET_RECV;
    }

    if ( packet.header.code == WEBSVR_FIELD_AUTH_FAIL ) {
      return WEBSVR_ERR_RET_AUTH;
    }

    if ( packet.header.code == WEBSVR_FIELD_SETUP_SAVE_FAIL ) {
      return WEBSVR_ERR_RET_SETUP_SAVE;
    }

    if ( packet.header.code == WEBSVR_FIELD_ARCH_SAVE_FAIL ) {
      return WEBSVR_ERR_RET_ARCH_SAVE;
    }

    func_ptr = proto->func_output; 
    if ( func_ptr != NULL ) {
      gint ret;

      ret = func_ptr(info, proto->field, &packet);
      if( ret == WEBSVR_ERR_RET_SUCCESS_JPG )
        return ret; 

      if( ret != WEBSVR_ERR_RET_SUCCESS )
      { 
        websvr_err_handler("%s output() fail!", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
      }
    }
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

////////////////////////////////////////////////////////////////////////////////
/* HTML data receive                              */
////////////////////////////////////////////////////////////////////////////////
  static void
_websvr_web_input_method_check(WEBSVR_INFO *info, WEBSVR_FIELD *field) {

  if (field->method == WEBSVR_CHK_GET || field->method == WEBSVR_CHK_POST ) {
    if ( qEntryFirst(info->req_get) ) {
      field->qEntry = qEntryInit();
      qEntryPutStr(field->qEntry, field->name, 
          qEntryGetStr(info->req_get, field->name),  TRUE);
      return;   
    } else if ( qEntryFirst(info->req_post) ) {
      field->qEntry = qEntryInit();
      qEntryPutStr(field->qEntry, field->name, 
          qEntryGetStr(info->req_post, field->name), TRUE);
      return;
    }
  } else if (field->method == WEBSVR_CHK_COOKIE) {
    if ( qEntryFirst(info->req_cookie) ) {
      field->qEntry = qEntryInit();
      qEntryPutStr(field->qEntry, field->name, 
          qEntryGetStr(info->req_cookie, field->name), TRUE);
      return;
    }
  } 

  field->error |= WEBSVR_ERR_CHK_METHOD;
}

  static void
_websvr_web_input_optional_check(WEBSVR_INFO *info, WEBSVR_FIELD *field) {
  if ( (field->optional == WEBSVR_CHK_OPTIONAL) &&
      (field->error & WEBSVR_ERR_CHK_METHOD) ) {
    field->error |= WEBSVR_ERR_CHK_OPTIONAL;
  }
}

  static void
_websvr_web_input_data_check(WEBSVR_INFO *info, WEBSVR_FIELD *field) {
  guint int_data;
  gchar *str_data;
  gint size = 0;

  char str[4096];

  str_data = qEntryGet(field->qEntry, field->name, &size);

  websvr_err_handler("%s field name[%s] data[%s] size[%d]", 
          "_data_check", field->name, str_data ? str_data : "NULL", size);

  if ( str_data == NULL || !strncasecmp(str_data, "null", 4) ) {
    if ( field->optional == WEBSVR_CHK_OPTIONAL ) {
      field->error |= WEBSVR_ERR_CHK_NODATA;
    }
    return;
  }

  switch (field->type) {
    case WEBSVR_CHK_UINT:
    case WEBSVR_CHK_BOOL:
      snprintf(str, sizeof(str)-1, "%s", str_data);
      int_data = strtoul(str, NULL, 0);

      if ( int_data > field->param_max) {
        field->error |= WEBSVR_ERR_CHK_PARAMMAX;
        websvr_err_handler("%s name[%s] MAX[%d] input[%d]", __FUNCTION__, 
            field->name, field->param_max, int_data);
      } else if ( int_data < field->param_min ) {
        field->error |= WEBSVR_ERR_CHK_PARAMMIN;
        websvr_err_handler("%s name[%s] MIN[%d] input[%d]", __FUNCTION__, 
            field->name, field->param_min, int_data);
      } else {
        field->param_real_size = sizeof(int);
        g_value_init(&field->gValue, G_TYPE_UINT);
        g_value_set_uint(&field->gValue, int_data);
      }

      break;

    case WEBSVR_CHK_STR:

      size -= 1; // size (include null-termination)
      if ( size > field->param_max) {
        field->error |= WEBSVR_ERR_CHK_PARAMMAX;
        websvr_err_handler("%s name[%s] strlen MAX[%d] [%d]", __FUNCTION__, 
            field->name, field->param_max, size);
      } else if ( size < field->param_min) {
        field->error |= WEBSVR_ERR_CHK_PARAMMIN;
        websvr_err_handler("%s name[%s] strlen MIN[%d] [%d]", __FUNCTION__, 
            field->name, field->param_min, size);
      } else {
        field->param_real_size = size;
        g_value_init( &field->gValue,  G_TYPE_STRING);
        g_value_set_string(&field->gValue, str_data); 
      }

      break;

    default:
      field->error |= WEBSVR_ERR_CHK_TYPE;
      break;
  }
}

  static void
_websvr_web_input_format_check(WEBSVR_INFO *info, WEBSVR_FIELD *field) {
  switch(field->param_format) {
    case WEBSVR_CHK_ID:
      break;
    case WEBSVR_CHK_PASSWD:
      break;
    case WEBSVR_CHK_IPADDRESS:
      break;
    case WEBSVR_CHK_CMDCODE:
      break;
    case WEBSVR_CHK_CAMTITLE:
      break;
    case WEBSVR_CHK_CHANNEL:
      break;
    case WEBSVR_CHK_IPVER:
      break;  
    default:
      break;
  }
}

  static void
_websvr_web_data_check(WEBSVR_INFO *info, WEBSVR_FIELD *field) {
  if (info == NULL || field == NULL) {
    return;
  }

  _websvr_web_input_method_check(info, field);
  _websvr_web_input_optional_check(info, field);
  _websvr_web_input_data_check(info, field);
  _websvr_web_input_format_check(info, field); // no impl.
}

  static gint
_websvr_web_get_data(WEBSVR_INFO *info, WEBSVR_CMD *cmd) {
  WEBSVR_FIELD *field = NULL;
  gint idx;
  gint f_idx;

  gint ret = WEBSVR_ERR_RET_SUCCESS;

  for (idx = 0; cmd->proc[idx] != NULL; idx++)
  {
    field = cmd->proc[idx]->field;

    for (f_idx = 0; field[f_idx].name != NULL; f_idx++)
    {
      _websvr_web_data_check(info, &field[f_idx]);

      if ( field[f_idx].error != 0 )
      {
        websvr_err_handler("%s INVALID PARAM name[%s] error[0x%08X]", 
            __FUNCTION__, field[f_idx].name, field[f_idx].error);
        ret = WEBSVR_ERR_RET_PARAMETER;
      }
    }
  } 
  return ret;
}

static gint _websvr_get_method(WEBSVR_INFO *info)
{

  info->req_post= qCgiRequestParseQueries(NULL, "POST");  
  if ( qEntryFirst(info->req_post) == NULL)
  {
    qEntryFree(info->req_post);
    info->req_post = NULL;
  }
  else
  {
    websvr_err_handler("%s POST!", __FUNCTION__);
  }


  info->req_get= qCgiRequestParseQueries(NULL, "GET");  
  if ( qEntryFirst(info->req_get) == NULL)
  {
    qEntryFree(info->req_get);
    info->req_get = NULL;
  }
  else
  {
    websvr_err_handler("%s GET!", __FUNCTION__);
  }

  info->req_cookie = qCgiRequestParseCookies(NULL);
  if ( qEntryFirst(info->req_cookie) == NULL )
  { 
    qEntryFree(info->req_cookie);
    info->req_cookie = NULL;
  }
  else
  {
    websvr_err_handler("%s COOKIE!", __FUNCTION__);
  }

  if (info->req_post == NULL && info->req_get == NULL && info->req_cookie == NULL)
  {
    websvr_err_handler("%s request fail!", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;

}


  static gboolean
_websvr_web_cmd_search(WEBSVR_INFO *info, WEBSVR_CMD *cmd)
{
  gchar *actioncmd = NULL;
  gchar *menucmd = NULL;
  gchar *apicmd = NULL;
  gchar *outputcmd = NULL;
  gchar *debug_en = NULL;

  gchar   strcmd[256];

  Q_NLOBJ* obj = NULL;
  Q_ENTRY *req = NULL;
  gint  idx;

  websvr_err_handler("%s IN!", __FUNCTION__); 

  if (info->req_get != NULL)
  {
    req = info->req_get;
  }
  else if (info->req_post != NULL)
  {
    req = info->req_post;
  }
  else if (info->req_cookie != NULL)
  {
    req = info->req_cookie;
  }

  actioncmd = (gchar*)qEntryGet(req, "action",  NULL);
  menucmd = (gchar*)qEntryGet(req, "menu",  NULL);

  apicmd = (gchar*)qEntryGet(req, "api", NULL);
  debug_en = (gchar*)qEntryGet(req, "debug", NULL);

  outputcmd = (gchar*)qEntryGet(req, "output", NULL);

  websvr_err_handler("%s actioncmd[%s] menucmd[%s] apicmd[%s] debug_en[%s]", __FUNCTION__, actioncmd, menucmd, apicmd, debug_en); 

  if (actioncmd != NULL && menucmd != NULL)
  {
    snprintf(strcmd, sizeof(strcmd)-1, "%s.%s", actioncmd, menucmd);
    websvr_err_handler("%s command[%s]", __FUNCTION__, strcmd);     

    _output_mode = WEBSVR_OUTPUT_WEBRA;

  }else if(apicmd){   

    snprintf(strcmd, sizeof(strcmd)-1 , "%s", apicmd);    
    websvr_err_handler("%s api command[%s]", __FUNCTION__, strcmd);     
    _output_mode = WEBSVR_OUTPUT_API;     

  }else{    
    memset(strcmd, 0x00, sizeof(strcmd) );
  }

  if ( outputcmd != NULL && strncmp(outputcmd, "json", 4) == 0 ) {
    _output_mode = WEBSVR_OUTPUT_JSON;
  }

#if 0 // 2009-10-19 
  if(actioncmd) g_free(actioncmd);  
  if(menucmd)   g_free(menucmd);
  if(apicmd)    g_free(apicmd);
#endif

  if(debug_en){
#if 0 // 2009-10-19 
    g_free(debug_en);       
#endif    
    _output_debug = 1;
  }else{
#ifdef _DEBUG_FCGI_FRAMEWORK
    _output_debug = 1;
#else
    _output_debug = 0;
#endif
  }

  //if ( strnlen(strcmd, sizeof(strcmd)) == 0 ) //FIXME: YOON: FCGI redefine???
  if ( strlen(strcmd) == 0 )
  {
    websvr_err_handler("%s request command error", __FUNCTION__);
    return 0;
  }

  for (idx = 0; websvr_cmd_arr[idx].name != NULL; idx++)
  {
    //websvr_err_handler("%s strcmd[%s] websvr_cmd_arr[%d].name[%s]", __FUNCTION__, strcmd, idx ,websvr_cmd_arr[idx].name);
    if ( !strncmp(strcmd, websvr_cmd_arr[idx].name, 128) )
    {
      //*cmd = websvr_cmd_arr[idx];
      memcpy( cmd, &websvr_cmd_arr[idx], sizeof( WEBSVR_CMD ) );
      return 1;
    }
  }
  websvr_err_handler("%s request not find [%s]", __FUNCTION__, strcmd);

  return 0;

}
  static gint
_websvr_web_find_cmd(WEBSVR_INFO *info, WEBSVR_CMD *cmd)
{
  if (info == NULL || cmd == NULL)
  {
    websvr_err_handler("%s info == NULL", __FUNCTION__);
    return WEBSVR_ERR_RET_PARAMETER;
  }

  if (_websvr_get_method(info) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_PARAMETER;
  }

  if (!_websvr_web_cmd_search(info, cmd))
  {
    return WEBSVR_ERR_RET_PARAMETER;
  }

  if ( cmd->name == NULL )
  {
    websvr_err_handler("%s cmd->name == NULL error!", __FUNCTION__);
    return WEBSVR_ERR_RET_PARAMETER;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

  static gint
_websvr_web_input(WEBSVR_INFO *info, WEBSVR_CMD *cmd)
{
  websvr_err_handler("%s WEB_NUM_VIDEO_CH[%d]", __FUNCTION__, WEB_NUM_VIDEO_CH);

  if (_websvr_web_find_cmd(info, cmd) != WEBSVR_ERR_RET_SUCCESS)
  {
    websvr_err_handler("%s _websvr_web_find_cmd() error", __FUNCTION__);
    return WEBSVR_ERR_RET_PARAMETER;
  }

  if (_websvr_web_get_data(info, cmd) != WEBSVR_ERR_RET_SUCCESS)
  {
    websvr_err_handler("%s _websvr_web_get_data() error", __FUNCTION__);
    return WEBSVR_ERR_RET_PARAMETER;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}
////////////////////////////////////////////////////////////////////////////////
/* SEND                                     */
////////////////////////////////////////////////////////////////////////////////
  static gint
_websvr_send(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  int ret = 0;

  size_t header_length = 0;
  size_t data_length = 0;

  websvr_err_handler("%s IN", __FUNCTION__);

  header_length = sizeof(WEBSVR_HEADER);  
  data_length = packet->header.dlen;  

  packet->header.dlen = htonl(packet->header.dlen);

  packet->header.output_mode = _output_mode;

  websvr_err_handler("%s header[%d] data[%d]", __FUNCTION__, header_length, data_length); 
  while(1)
  {   
    ret = write( info->clnt_sock, &packet->header, header_length );   
    if ( ret == -1 )
    {
      if ( errno == EINTR )
      {
        continue;
      }

      websvr_err_handler("%s header write error fd[%d] %d(%s)", 
          __FUNCTION__, info->clnt_sock, errno, strerror(errno));

      _websvr_close_socket(info);
      return WEBSVR_ERR_RET_SEND;
    }

    header_length -= ret;
    if (header_length == 0)
    {     
      break;
    }
    continue;   
  } 

  while(1)
  {   
    ret = write( info->clnt_sock, packet->data, data_length );    
    if ( ret == -1 )
    {
      if ( errno == EINTR )
      {
        continue;
      }

      websvr_err_handler("%s data write error fd[%d] %d(%s)", 
          __FUNCTION__, info->clnt_sock, errno, strerror(errno));

      _websvr_close_socket(info);
      return WEBSVR_ERR_RET_SEND;
    }

    data_length -= ret;
    if (data_length == 0)
    {     
      break;
    }   
    continue;

  } 

  return WEBSVR_ERR_RET_SUCCESS;
}

////////////////////////////////////////////////////////////////////////////////
/* RECEIVE                                    */
////////////////////////////////////////////////////////////////////////////////

  static gint 
_websvr_recv(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SELECT *selval  = &info->select_val;
  gint select_time_delay = 1;

  struct timeval timeout;

  gint fdcnt = selval->clntsock;
  fd_set rsetTmp; 

  int select_ret, ret, read_size =0;
  int buff_size=0, target_size=0;
  guchar *buff_ptr = (guchar *)packet;

  websvr_err_handler("%s IN", __FUNCTION__);  

  if ( info == NULL || packet == NULL || field == NULL)
  {
    websvr_err_handler("%s input param error", __FUNCTION__);
    return WEBSVR_ERR_RET_RECV;
  }

  if ( packet->header.code == WEBSVR_FIELD_SET_SEARCH_SEARCHBYTIME 
      || packet->header.code == WEBSVR_FIELD_GET_SEARCH_SEARCHBYTIME )
  {
    select_time_delay = 2;
  }

  if ( packet->header.code == WEBSVR_FIELD_SET_NET_EMAIL_TEST ) {
    select_time_delay = 3;
  }

  if ( packet->header.code == WEBSVR_FIELD_SET_CAM_OPENMODE_SET_LOGIN_INFO ) {
    select_time_delay = 2;
  }

  timeout.tv_sec = selval->tv.tv_sec * select_time_delay;
  timeout.tv_usec = selval->tv.tv_usec;

  while(1)
  {
    rsetTmp = selval->rset;
    select_ret = select(fdcnt + 1 , &rsetTmp, 0, 0, &timeout );

    if ( select_ret == -1 )
    {
      websvr_err_handler("%s select error %d(%s)", __FUNCTION__, errno, strerror(errno) );
      return WEBSVR_ERR_RET_RECV;
    }
    else if ( select_ret == 0 )
    {
      websvr_err_handler("%s select timeout %d seconds", __FUNCTION__, selval->tv.tv_sec);
      return WEBSVR_ERR_RET_RECV;
    }

    if ( FD_ISSET(fdcnt, &rsetTmp) )
    {

      if( buff_size >= sizeof(WEBSVR_HEADER) )
      {       
        target_size = ntohl(packet->header.dlen) + sizeof(WEBSVR_HEADER);
        if( target_size >= WEBSVR_BUFF_SIZE)
        {
          websvr_err_handler("%s packet size error len[%d]", __FUNCTION__, 
              packet->header.dlen);
          return WEBSVR_ERR_RET_RECV;
        }                   
      }else{
        target_size = sizeof(WEBSVR_HEADER);
      }

      read_size = target_size - buff_size;
      if(read_size > 0)
      {
        ret = read( fdcnt, &buff_ptr[buff_size] , read_size);
        websvr_err_handler("%s read fd[%d] ret[%d] read[%d] buf[%d]",__FUNCTION__, fdcnt, ret, read_size, buff_size);

        if ( ret == -1 )
        {
          if ( errno == EINTR )
          {
            continue;
          }else{
            websvr_err_handler("%s read error fd[%d] %d(%s)", __FUNCTION__, fdcnt, errno, strerror(errno) );
            return WEBSVR_ERR_RET_RECV;
          }
        }else if (ret == 0) {
          websvr_err_handler("%s read close fd[%d] %d(%s)", __FUNCTION__, fdcnt, errno, strerror(errno) );
          return WEBSVR_ERR_RET_RECV;
        }else{
          buff_size += ret;
        }
      }

      if( buff_size >= sizeof(WEBSVR_HEADER) )
      {

        target_size = ntohl(packet->header.dlen) + sizeof(WEBSVR_HEADER);

        if( target_size == buff_size) // binggo!! make packet
        {
          packet->header.dlen = ntohl(packet->header.dlen);   
          websvr_err_handler("%s receive data length[%d]", __FUNCTION__, packet->header.dlen);  
          packet->packet_len = packet->header.dlen + sizeof(WEBSVR_HEADER);
          return WEBSVR_ERR_RET_SUCCESS;
        }
      }                       
    }else{
      break;  
    }
  }

  return WEBSVR_ERR_RET_RECV;
}

////////////////////////////////////////////////////////////////////////////////
/* initialization                               */
////////////////////////////////////////////////////////////////////////////////
  static void
_websvr_info_init(WEBSVR_INFO *info)
{
  if (info->clnt_sock != -1)
  {
    close(info->clnt_sock);
  }

  info->clnt_sock = -1;
  info->net_reset = 1;

  memset(&info->select_val, 0, sizeof(info->select_val) );

  if ( info->req_post )
  {
    qEntryFree(info->req_post);
    info->req_post = NULL;
  }

  if ( info->req_get )
  {
    qEntryFree(info->req_get);
    info->req_get = NULL;
  }

  if ( info->req_cookie )
  {
    qEntryFree(info->req_cookie);
    info->req_cookie = NULL;
  }

}


  static void
_websvr_cmd_init(WEBSVR_CMD *cmd)
{
  gint tidx;
  gint fidx;
  WEBSVR_FIELD *field;

  for (tidx = 0; cmd->proc[tidx] != NULL; tidx++)
  { 
    for(fidx = 0; cmd->proc[tidx]->field[fidx].name != NULL; fidx++)
    {     
      field = &cmd->proc[tidx]->field[fidx];

      if( G_VALUE_HOLDS_STRING(&field->gValue) )
        g_value_unset(&field->gValue);

      field->error = 0; 
      field->param_real_size = 0;

      memset(&field->gValue, 0, sizeof(GValue) ); // FIXME

      qEntryFree(field->qEntry);      
      field->qEntry = NULL;

    }
  }

}

  static void
_websvr_packet_init(WEBSVR_PACKET *packet)
{
  memset(packet, 0x00, sizeof(WEBSVR_PACKET) );
}

  static void
_websvr_select_init (WEBSVR_INFO *info)
{ 
  WEBSVR_SELECT *selval;

  selval = &info->select_val;

  FD_ZERO(&selval->rset);

  FD_SET(info->clnt_sock, &selval->rset);

  selval->tv.tv_sec = 5;
  selval->tv.tv_usec = 0;

  selval->clntsock= info->clnt_sock;
}

////////////////////////////////////////////////////////////////////////////////
/* Network                                    */
////////////////////////////////////////////////////////////////////////////////
  static void 
_websvr_close_socket(WEBSVR_INFO *info)
{
  _websvr_info_init(info);
}

  static int 
_websvr_sock_connect(WEBSVR_INFO *info)
{
  // uds val
  struct sockaddr_un   server_addr;

  // DVR <---> FCGI     
  info->clnt_sock = socket( PF_FILE, SOCK_STREAM, 0); 
  if( info->clnt_sock < 0 )
  {
    websvr_err_handler("%s socket() %d(%s)", __FUNCTION__, errno, strerror(errno));

    _websvr_close_socket(info);
    return WEBSVR_ERR_RET_SOCKET;
  }

  memset( &server_addr, 0, sizeof( server_addr));

  server_addr.sun_family  = AF_UNIX;
  strncpy( server_addr.sun_path, _fileserver, sizeof(server_addr.sun_path)-1 );

  if( connect( info->clnt_sock, (struct sockaddr*)&server_addr, sizeof( server_addr) ) < 0 )
  {
    websvr_err_handler("%s connect() %d(%s)", __FUNCTION__, errno, strerror(errno) );

    _websvr_close_socket(info);
    return WEBSVR_ERR_RET_SOCKET;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

  static int 
_websvr_network_connect (WEBSVR_INFO *info)
{

  if ( info->clnt_sock == -1 )
  {
    if (_websvr_sock_connect(info) != WEBSVR_ERR_RET_SUCCESS )
    {     
      return WEBSVR_ERR_RET_SOCKET;
    }
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

  static int 
_websvr_network (WEBSVR_INFO *info)
{
  if ( info == NULL  )
  {
    websvr_err_handler("%s assert(websvr_info)", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  if ( info->net_reset )
  {
    if ( _websvr_network_connect(info) == WEBSVR_ERR_RET_SUCCESS )
    {
      info->net_reset = 0;        
    }
    else
    {
      return WEBSVR_ERR_RET_SOCKET;
    }
  }
  return WEBSVR_ERR_RET_SUCCESS;
}
/*******************************************************************************
 * recovery password                                                           *
 ******************************************************************************/
WEBSVR_FIELD websvr_recovery_get_user_list[] =
{
  {NULL,}
};

  gint
_websvr_recovery_get_user_list_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_RECOVERY_GET_USER_LIST, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}


  gint
_websvr_recovery_get_user_list_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_RECOVERY_GET_USER_LIST user_list;
  gint cnt; 

  if (packet->data == NULL) {
    websvr_err_handler("%s input cam title data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&user_list, packet->data, sizeof(WEBSVR_RECOVERY_GET_USER_LIST) );

  websvr_print_field("user_cnt", -1, "%d", user_list.user_cnt);
  for (cnt = 0; cnt < user_list.user_cnt; cnt++) {
    websvr_print_field("user_%d", cnt, "%s", user_list.user[cnt]);
    websvr_print_field("email_%d", cnt, "%d", user_list.email[cnt]);
    websvr_print_field("sms_%d", cnt, "%d", user_list.sms[cnt]);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_recovery_get_user_list_proc = {
  .field = websvr_recovery_get_user_list,
  .func_make = _websvr_recovery_get_user_list_make_proc,
  .func_output =   _websvr_recovery_get_user_list_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_recovery_auth_user[] =
{
  {"user",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,  1,  32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"method",  WEBSVR_CHK_POST, WEBSVR_CHK_BOOL, WEBSVR_CHK_OPTIONAL, 0,   1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"address", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,  1, 256, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {NULL,}
};

  gint
_websvr_recovery_auth_user_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_RECOVERY_AUTH_USER user;
  if (websvr_make_header(packet, WEBSVR_FIELD_RECOVERY_AUTH_USER, sizeof(WEBSVR_RECOVERY_AUTH_USER) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  snprintf(user.user, sizeof(user.user), websvr_get_str(field, "user"));
  user.method = websvr_get_int(field, "method");
  snprintf(user.address, sizeof(user.address), websvr_get_str(field, "address"));

  memcpy(packet->data, &user, sizeof(WEBSVR_RECOVERY_AUTH_USER));

  return WEBSVR_ERR_RET_SUCCESS;
}

  gint
_websvr_recovery_auth_user_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_RECOVERY_AUTH_USER user;
  memcpy(&user, packet->data, sizeof(WEBSVR_RECOVERY_AUTH_USER));
  websvr_print_field("return", -1, "%d", user.ret);
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_recovery_auth_user_proc = {
  .field = websvr_recovery_auth_user,
  .func_make = _websvr_recovery_auth_user_make_proc,
  .func_output =   _websvr_recovery_auth_user_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_recovery_send_auth_code[] =
{
  {"user",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,  1,  32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"method",  WEBSVR_CHK_POST, WEBSVR_CHK_BOOL, WEBSVR_CHK_OPTIONAL, 0,   1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"address", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,  1, 256, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {NULL,}
};

  gint
_websvr_recovery_send_auth_code_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_RECOVERY_SEND_AUTH_CODE code;
  if (websvr_make_header(packet, WEBSVR_FIELD_RECOVERY_SEND_AUTH_CODE, sizeof(WEBSVR_RECOVERY_SEND_AUTH_CODE) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  snprintf(code.user, sizeof(code.user), websvr_get_str(field, "user"));
  code.method = websvr_get_int(field, "method");
  snprintf(code.address, sizeof(code.address), websvr_get_str(field, "address"));

  memcpy(packet->data, &code, sizeof(WEBSVR_RECOVERY_AUTH_USER));

  return WEBSVR_ERR_RET_SUCCESS;
}

  gint
_websvr_recovery_send_auth_code_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_RECOVERY_SEND_AUTH_CODE ret;

  memcpy(&ret, packet->data, sizeof(WEBSVR_RECOVERY_SEND_AUTH_CODE));
  websvr_print_field("return", -1, "%d", ret.ret);
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_recovery_send_auth_code_proc = {
  .field = websvr_recovery_send_auth_code,
  .func_make = _websvr_recovery_send_auth_code_make_proc,
  .func_output =   _websvr_recovery_send_auth_code_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_recovery_input_auth_code[] =
{
  {"user",      WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 1, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"auth_codes", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 10, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {NULL,}
};

  gint
_websvr_recovery_input_auth_code_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_RECOVERY_INPUT_AUTH_CODE code;
  if (websvr_make_header(packet, WEBSVR_FIELD_RECOVERY_INPUT_AUTH_CODE, sizeof(WEBSVR_RECOVERY_INPUT_AUTH_CODE) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  snprintf(code.user, sizeof(code.user), websvr_get_str(field, "user"));
  snprintf(code.auth_code, sizeof(code.auth_code), websvr_get_str(field, "auth_codes"));

  memcpy(packet->data, &code, sizeof(WEBSVR_RECOVERY_INPUT_AUTH_CODE));

  return WEBSVR_ERR_RET_SUCCESS;
}


  gint
_websvr_recovery_input_auth_code_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_RECOVERY_INPUT_AUTH_CODE code;
  memcpy(&code, packet->data, sizeof(WEBSVR_RECOVERY_INPUT_AUTH_CODE));
  websvr_print_field("return", -1, "%d", code.ret);
  websvr_print_field("use_complex_pw", -1, "%d", code.use_complex_pw);
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_recovery_input_auth_code_proc = {
  .field = websvr_recovery_input_auth_code,
  .func_make = _websvr_recovery_input_auth_code_make_proc,
  .func_output =   _websvr_recovery_input_auth_code_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_recovery_set_new_password[] =
{
  {"user",      WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 1, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"pw",        WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 1, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"auth_codes", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 10, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {NULL,}
};

  gint
_websvr_recovery_set_new_password_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_RECOVERY_SET_NEW_PASSWORD passwd;

  if (websvr_make_header(packet, WEBSVR_FIELD_RECOVERY_SET_NEW_PASSWORD, sizeof(WEBSVR_RECOVERY_SET_NEW_PASSWORD) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  snprintf(passwd.user, sizeof(passwd.user), websvr_get_str(field, "user"));
  snprintf(passwd.pw, sizeof(passwd.pw), websvr_get_str(field, "pw"));
  snprintf(passwd.auth_code, sizeof(passwd.auth_code), websvr_get_str(field, "auth_codes"));

  memcpy(packet->data, &passwd, sizeof(WEBSVR_RECOVERY_SET_NEW_PASSWORD));

  return WEBSVR_ERR_RET_SUCCESS;
}


  gint
_websvr_recovery_set_new_password_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_RECOVERY_SET_NEW_PASSWORD ret;
  memcpy(&ret, packet->data, sizeof(WEBSVR_RECOVERY_SET_NEW_PASSWORD));
  websvr_print_field("return", -1, "%d", ret.ret);
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_recovery_set_new_password_proc = {
  .field = websvr_recovery_set_new_password,
  .func_make = _websvr_recovery_set_new_password_make_proc,
  .func_output =   _websvr_recovery_set_new_password_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
  int
main(void)
{
  WEBSVR_INFO info;
  WEBSVR_CMD  cmd;
  int ret = 0;

  log_message("start webra_findpw main");
  g_type_init();

  log_message("start webra_findpw main1");
  memset(&info, 0x00, sizeof(WEBSVR_INFO));
  log_message("start webra_findpw main2");
  memset(&cmd, 0x00, sizeof(WEBSVR_CMD));
  log_message("start webra_findpw main3");

  info.clnt_sock = -1;
  log_message("start webra_findpw main4");
  _websvr_info_init(&info);
  log_message("start webra_findpw main5");

  while (FCGI_Accept() >= 0) 
  { 
    log_message("while (FCGI_Accept() >= 0) ");
    ///////////// Resource Clean up ////////////////////////////////////////
    if(ret_strbuf){
      g_string_free(ret_strbuf, TRUE);
      ret_strbuf = NULL;
    }
    if(err_strbuf){
      g_string_free(err_strbuf, TRUE);
      err_strbuf = NULL;
    }

    if(info.req_post){
      qEntryFree(info.req_post);
      info.req_post = NULL;
    }
    if(info.req_get){
      qEntryFree(info.req_get);
      info.req_get = NULL;
    }
    if(info.req_cookie){
      qEntryFree(info.req_cookie);
      info.req_cookie = NULL;
    }

    /////////////Network Setting////////////////////////////////////////////
    if ( (ret = _websvr_network(&info)) != WEBSVR_ERR_RET_SUCCESS )
    {
      websvr_err_handler("%s _websvr_network() error", __FUNCTION__);
      goto __error_print;
    }

    /////////////Initialization////////////////////////////////////////////
    _websvr_cmd_init(&cmd);
    _websvr_select_init(&info); 

    //////////////HTML data receive ////////////////////////////////////////    
    if ( (ret = _websvr_web_input(&info, &cmd)) != WEBSVR_ERR_RET_SUCCESS )
    {
      websvr_err_handler("%s _websvr_web_input() error", __FUNCTION__);
      goto __error_print;
    }

    //////////////process /packe make/send/receive////////////////////////
    ret = _websvr_process(&info, &cmd);
    if( ret == WEBSVR_ERR_RET_SUCCESS_JPG )
    {
      continue;
    }

__error_print:

    _output_ret = ret;

    Q_ENTRY *req = qCgiRequestParse(NULL);
    qCgiResponseSetContentType(req, "text/html");

    if( ret != WEBSVR_ERR_RET_SUCCESS )
    {
      if( _output_mode == WEBSVR_OUTPUT_WEBRA )
      {
        if( ret == WEBSVR_ERR_RET_AUTH  )
        {
          websvr_print_handler("release");
          websvr_err_handler("release");
          websvr_print_handler("No Permission Error!");
        }
        else if ( ret == WEBSVR_ERR_RET_SETUP_SAVE )
        {
          websvr_print_handler("release");
          websvr_err_handler("release");
          websvr_print_handler("DVR In Setup!");
        }
        else if ( ret == WEBSVR_ERR_RET_ARCH_SAVE )
        {
          websvr_print_handler("release");
          websvr_err_handler("release");
          websvr_print_handler("DVR In Arch!");
        } 
        else
        { 
          websvr_err_handler(NULL); 
          websvr_print_handler("Send Error! %d", ret);  // internal error
        }

        websvr_print_handler(NULL);

      }else{
        websvr_print_handler(NULL);
        websvr_err_handler(NULL);
      }     
      _websvr_info_init(&info);
    }
    else
    {
      websvr_print_handler(NULL);
      websvr_err_handler(NULL);
    }

    qEntryFree(req);  req = NULL;
    continue;
  } /* while */

  return 0;
}

////////////////////////////////////////////////////////////////////////////////
/*
   gcc ver: 2.95.4
os: linux
compile: gcc -o test.cgi test.c
require memory free: yes
test environment: ie 5.0,apache1.3
note: must permition is exeutable.

#include <stdio.h>
*/

typedef struct cgienv{
  char *AUTH_TYPE;
  char *CONTENT_LENGTH;
  char *CONTENT_TYPE;
  char *COOKIES;
  char *DOCUMENT_NAME;
  char *DOCUMENT_URI;
  char *GATEWAY_INTERFACE;
  char *HTTP_ACCEPT;
  char *HTTP_ACCEPT_CHARSET;
  char *HTTP_ACCEPT_ENCODING;
  char *HTTP_ACCEPT_LANGUAGE;
  char *HTTP_AUTHORIZATION;
  char *HTTP_HOST;
  char *HTTP_PROXY_CONNECTION;
  char *HTTP_PRAGMA;
  char *HTTP_CONNECTION;
  char *HTTP_REFERER;
  char *HTTP_USER_AGENT;
  char *INDEX;
  char *LAST_MODIFIED;
  char *PATH_INFO;
  char *PATH_TRANSLATED;
  char *QUERY_STRING;
  char *REMOTE_ADDR;
  char *REMOTE_HOST;
  char *REMOTE_PORT;
  char *REMOTE_USER;
  char *REMOTE_PASSWORD;
  char *REQUEST_METHOD;
  char *REQUEST_URI;
  char *SCRIPT_FILENAME;
  char *SCRIPT_NAME;
  char *SERVER_NAME;
  char *SERVER_PORT;
  char *SERVER_PROTOCOL;
  char *SERVER_SOFTWARE;
  char *SERVER_URL;
} cgienv_t;

cgienv_t *getcgienv(){

  cgienv_t *cgienv;

  cgienv=(cgienv_t *)malloc(sizeof(cgienv_t));
  if(!cgienv ) return NULL;

  memset(cgienv, 0x00, sizeof(cgienv_t) );

  cgienv->AUTH_TYPE                         =(char *)getenv("AUTH_TYPE");
  cgienv->CONTENT_LENGTH                =(char *)getenv("CONTENT_LENGTH");
  cgienv->CONTENT_TYPE                    =(char *)getenv("CONTENT_TYPE");
  cgienv->COOKIES                             =(char *)getenv("COOKIES");
  cgienv->DOCUMENT_NAME                 =(char *)getenv("DOCUMENT_NAME");
  cgienv->DOCUMENT_URI                    =(char *)getenv("DOCUMENT_URI");
  cgienv->GATEWAY_INTERFACE         =(char *)getenv("GATEWAY_INTERFACE");
  cgienv->HTTP_ACCEPT                     =(char *)getenv("HTTP_ACCEPT");
  cgienv->HTTP_ACCEPT_CHARSET     =(char *)getenv("HTTP_ACCEPT_CHARSET");
  cgienv->HTTP_ACCEPT_ENCODING    =(char *)getenv("HTTP_ACCEPT_ENCODING");
  cgienv->HTTP_ACCEPT_LANGUAGE    =(char *)getenv("HTTP_ACCEPT_LANGUAGE");
  cgienv->HTTP_AUTHORIZATION        =(char *)getenv("HTTP_AUTHORIZATION");
  cgienv->HTTP_HOST                         =(char *)getenv("HTTP_HOST");
  cgienv->HTTP_PROXY_CONNECTION =(char *)getenv("HTTP_PROXY_CONNECTION");
  cgienv->HTTP_PRAGMA                     =(char *)getenv("HTTP_PRAGMA");
  cgienv->HTTP_CONNECTION             =(char *)getenv("HTTP_CONNECTION");
  cgienv->HTTP_REFERER                    =(char *)getenv("HTTP_REFERER");
  cgienv->HTTP_USER_AGENT             =(char *)getenv("HTTP_USER_AGENT");
  cgienv->INDEX                                 =(char *)getenv("INDEX");
  cgienv->LAST_MODIFIED                 =(char *)getenv("LAST_MODIFIED");
  cgienv->PATH_INFO                         =(char *)getenv("PATH_INFO");
  cgienv->PATH_TRANSLATED             =(char *)getenv("PATH_TRANSLATED");
  cgienv->QUERY_STRING                    =(char *)getenv("QUERY_STRING");
  cgienv->REMOTE_ADDR                     =(char *)getenv("REMOTE_ADDR");
  cgienv->REMOTE_HOST                     =(char *)getenv("REMOTE_HOST");
  cgienv->REMOTE_PORT                     =(char *)getenv("REMOTE_PORT");
  cgienv->REMOTE_USER                     =(char *)getenv("REMOTE_USER");
  cgienv->REMOTE_PASSWORD             =(char *)getenv("REMOTE_PASSWORD");
  cgienv->REQUEST_METHOD                =(char *)getenv("REQUEST_METHOD");
  cgienv->REQUEST_URI                     =(char *)getenv("REQUEST_URI");
  cgienv->SCRIPT_FILENAME             =(char *)getenv("SCRIPT_FILENAME");
  cgienv->SCRIPT_NAME                     =(char *)getenv("SCRIPT_NAME");
  cgienv->SERVER_NAME                     =(char *)getenv("SERVER_NAME");
  cgienv->SERVER_PORT                     =(char *)getenv("SERVER_PORT");
  cgienv->SERVER_PROTOCOL             =(char *)getenv("SERVER_PROTOCOL");
  cgienv->SERVER_SOFTWARE             =(char *)getenv("SERVER_SOFTWARE");
  cgienv->SERVER_URL                        =(char *)getenv("SERVER_URL");

  return cgienv;

}


  void
printenv(void){

  cgienv_t *cgienv;

  cgienv=getcgienv();

  websvr_err_handler("AUTH_TYPE=%s",cgienv->AUTH_TYPE);
  websvr_err_handler("CONTENT_LENGTH=%s",cgienv->CONTENT_LENGTH);
  websvr_err_handler("CONTENT_TYPE=%s",cgienv->CONTENT_TYPE);
  websvr_err_handler("COOKIES=%s",cgienv->COOKIES);
  websvr_err_handler("DOCUMENT_NAME=%s",cgienv->DOCUMENT_NAME);
  websvr_err_handler("DOCUMENT_URI=%s",cgienv->DOCUMENT_URI);
  websvr_err_handler("GATEWAY_INTERFACE=%s",cgienv->GATEWAY_INTERFACE);
  websvr_err_handler("HTTP_ACCEPT=%s",cgienv->HTTP_ACCEPT);
  websvr_err_handler("HTTP_ACCEPT_CHARSET=%s",cgienv->HTTP_ACCEPT_CHARSET);
  websvr_err_handler("HTTP_ACCEPT_ENCODING=%s",cgienv->HTTP_ACCEPT_ENCODING);
  websvr_err_handler("HTTP_ACCEPT_LANGUAGE=%s",cgienv->HTTP_ACCEPT_LANGUAGE);
  websvr_err_handler("HTTP_AUTHORIZATION=%s",cgienv->HTTP_AUTHORIZATION);
  websvr_err_handler("HTTP_HOST=%s",cgienv->HTTP_HOST);
  websvr_err_handler("HTTP_PROXY_CONNECTION=%s",cgienv->HTTP_PROXY_CONNECTION);
  websvr_err_handler("HTTP_PRAGMA=%s",cgienv->HTTP_PRAGMA);
  websvr_err_handler("HTTP_CONNECTION=%s",cgienv->HTTP_CONNECTION);
  websvr_err_handler("HTTP_REFERER=%s",cgienv->HTTP_REFERER);
  websvr_err_handler("HTTP_USER_AGENT=%s",cgienv->HTTP_USER_AGENT);
  websvr_err_handler("INDEX=%s",cgienv->INDEX);
  websvr_err_handler("LAST_MODIFIED=%s",cgienv->LAST_MODIFIED);
  websvr_err_handler("PATH_INFO=%s",cgienv->PATH_INFO);
  websvr_err_handler("PATH_TRANSLATED=%s",cgienv->PATH_TRANSLATED);
  websvr_err_handler("QUERY_STRING=%s",cgienv->QUERY_STRING);
  websvr_err_handler("REMOTE_ADDR=%s",cgienv->REMOTE_ADDR);
  websvr_err_handler("REMOTE_HOST=%s",cgienv->REMOTE_HOST);
  websvr_err_handler("REMOTE_PORT=%s",cgienv->REMOTE_PORT);
  websvr_err_handler("REMOTE_USER=%s",cgienv->REMOTE_USER);
  websvr_err_handler("REMOTE_PASSWORD=%s",cgienv->REMOTE_PASSWORD);
  websvr_err_handler("REQUEST_METHOD=%s",cgienv->REQUEST_METHOD);
  websvr_err_handler("REQUEST_URI=%s",cgienv->REQUEST_URI);
  websvr_err_handler("SCRIPT_FILENAME=%s",cgienv->SCRIPT_FILENAME);
  websvr_err_handler("SCRIPT_NAME=%s",cgienv->SCRIPT_NAME);
  websvr_err_handler("SERVER_NAME=%s",cgienv->SERVER_NAME);
  websvr_err_handler("SERVER_PORT=%s",cgienv->SERVER_PORT);
  websvr_err_handler("SERVER_PROTOCOL=%s",cgienv->SERVER_PROTOCOL);
  websvr_err_handler("SERVER_SOFTWARE=%s",cgienv->SERVER_SOFTWARE);
  websvr_err_handler("SERVER_URL=%s",cgienv->SERVER_URL);


  free(cgienv);

  return ;
}
#endif
