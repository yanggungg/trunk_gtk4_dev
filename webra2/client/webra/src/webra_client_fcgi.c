#include "webra_client.h"
#include "webra_client_log.h"
#include "webra_client_fcgi.h"

typedef struct FCGI_ENV_T{
  char *AUTH_PASSWORD;
  char *AUTH_TYPE;
  char *AUTH_USER;
  char *CERT_COOKIE;
  char *CERT_FLAGS;
  char *CERT_ISSUER;
  char *CERT_KEYSIZE;
  char *CERT_SECRETKEYSIZE;
  char *CERT_SERIALNUMBER;
  char *CERT_SERVER_ISSUER;
  char *CERT_SERVER_SUBJECT;
  char *CERT_SUBJECT;
  char *CF_TEMPLATE_PATH;
  char *CONTENT_LENGTH;
  char *CONTENT_TYPE;
  char *CONTEXT_PATH;
  char *COOKIES;
  char *DOCUMENT_NAME;
  char *DOCUMENT_URI;
  char *GATEWAY_INTERFACE;
  char *HTTPS;
  char *HTTPS_KEYSIZE;
  char *HTTPS_SECRETKEYSIZE;
  char *HTTPS_SERVER_ISSUER;
  char *HTTPS_SERVER_SUBJECT;
  char *HTTP_ACCEPT;
  char *HTTP_ACCEPT_CHARSET;
  char *HTTP_ACCEPT_ENCODING;
  char *HTTP_ACCEPT_LANGUAGE;
  char *HTTP_AUTHORIZATION;
  char *HTTP_HOST;
  char *HTTP_PROXY_CONNECTION;
  char *HTTP_PRAGMA;
  char *HTTP_CONNECTION;
  char *HTTP_COOKIE;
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
  char *SERVER_PORT_SECURE;
  char *SERVER_PROTOCOL;
  char *SERVER_SOFTWARE;
  char *SERVER_URL;
  char *WEB_SERVER_API;
} FCGI_ENV;

// test
static FCGI_ENV* webra_client_fcgi_get_env_dump(void);
static void webra_client_fcgi_print_env_dump(void);
//static void webra_client_fcgi_send_env_dump(void);

////////////////////////////////////////////////////////////////////////////////
  gint
webra_client_fcgi_init()
{
  return TRUE;
}

  gint
webra_client_fcgi_recv()
{
  gint ret;
  // FCGI_Accept return
  // 0 : success
  // -1 : error
  zlog_info(webra_log_get_client_zc(),"FCGI query waiting...");
  webra_time_print("============");
  ret = FCGI_Accept();
  webra_time_start();

  if (FALSE) {
    webra_client_fcgi_print_env_dump();
  }
  // gchar sys_buff[512] = {0, };

  // snprintf(sys_buff, sizeof(sys_buff)-1, "echo \"\n\033[1;49;33m[WebRA Client]\033[0m api  [query string]: %s\" > /dev/pts/0", (char *)getenv("QUERY_STRING"));
  // system(sys_buff);
  return ret;
}

  void
webra_client_fcgi_send_header(gchar *header)
{
  FCGI_printf("%s", header);
}

  void
webra_client_fcgi_send_contentType(gchar *contentType)
{
  FCGI_printf("Content-type: %s\r\n\r\n", contentType);
}

  gint
webra_client_fcgi_send(GString* send)
{
  // TODO: socket recv header에서 type 별로 send.
  // 고려할것
  // file
  // json
  // plain string
  // error code에 따라,

  if(send == NULL) {
    FCGI_printf("");
  } else {
    FCGI_printf("%s", send->str);
  }
  return 0;
}

////////////////////////////////////////////////////////////////////////////////

  HTTP_METHOD
webra_client_fcgi_get_method()
{
  if (strcmp(getenv("REQUEST_METHOD"), "GET") == 0) {
    return HTTP_METHOD_GET;
  }else if (strcmp(getenv("REQUEST_METHOD"), "POST") == 0) {
    return HTTP_METHOD_POST;
  }else if (strcmp(getenv("REQUEST_METHOD"), "PUT") == 0) {
    return HTTP_METHOD_PUT;
  }else if (strcmp(getenv("REQUEST_METHOD"), "DELETE") == 0) {
    return HTTP_METHOD_DELETE;
  }

  return HTTP_METHOD_ERROR;
}

  gchar*
webra_client_fcgi_get_query_string()
{
  return (gchar*)getenv("QUERY_STRING");
}

  gchar*
webra_client_fcgi_get_script_name()
{
  return (gchar*)getenv("SCRIPT_NAME");
}

// must free return GString* after use.
  GString*
webra_client_fcgi_get_param_string()
{
  GString* param_string;
  gchar param_temp[MAX_PARAM_LENGTH];
  guint content_length,
        count_length = 0;

  if (getenv("CONTENT_LENGTH") == NULL) {
    return NULL;
  }

  content_length = strtol(getenv("CONTENT_LENGTH"), NULL, 10);
  param_string = g_string_new(NULL);
  param_string = g_string_erase(param_string, 0, -1);

  while(content_length > count_length) {

    FCGI_fgets(param_temp, MAX_PARAM_LENGTH, FCGI_stdin);
    count_length += strlen(param_temp);
    g_string_append_printf(param_string, "%s", param_temp);
  }

  return param_string;
}

////////////////////////////////////////////////////////////////////////////////

  static FCGI_ENV*
webra_client_fcgi_get_env_dump() {

  FCGI_ENV *cgienv;
  cgienv=(FCGI_ENV *)malloc(sizeof(FCGI_ENV));
  if(!cgienv ) return NULL;

  memset(cgienv, 0x00, sizeof(FCGI_ENV) );

  cgienv->AUTH_PASSWORD = (char *)getenv("AUTH_PASSWORD");
  cgienv->AUTH_TYPE = (char *)getenv("AUTH_TYPE");
  cgienv->AUTH_USER = (char *)getenv("AUTH_USER");
  cgienv->CERT_COOKIE = (char *)getenv("CERT_COOKIE");
  cgienv->CERT_FLAGS  = (char *)getenv("CERT_FLAGS");
  cgienv->CERT_ISSUER = (char *)getenv("CERT_ISSUER");
  cgienv->CERT_KEYSIZE  = (char *)getenv("CERT_KEYSIZE");
  cgienv->CERT_SECRETKEYSIZE  = (char *)getenv("CERT_SECRETKEYSIZE");
  cgienv->CERT_SERIALNUMBER = (char *)getenv("CERT_SERIALNUMBER");
  cgienv->CERT_SERVER_ISSUER  = (char *)getenv("CERT_SERVER_ISSUER");
  cgienv->CERT_SERVER_SUBJECT = (char *)getenv("CERT_SERVER_SUBJECT");
  cgienv->CERT_SUBJECT  = (char *)getenv("CERT_SUBJECT");
  cgienv->CF_TEMPLATE_PATH  = (char *)getenv("CF_TEMPLATE_PATH");
  cgienv->CONTENT_LENGTH  = (char *)getenv("CONTENT_LENGTH");
  cgienv->CONTENT_TYPE  = (char *)getenv("CONTENT_TYPE");
  cgienv->CONTEXT_PATH  = (char *)getenv("CONTEXT_PATH");
  cgienv->COOKIES = (char *)getenv("COOKIES");
  cgienv->DOCUMENT_NAME = (char *)getenv("DOCUMENT_NAME");
  cgienv->DOCUMENT_URI  = (char *)getenv("DOCUMENT_URI");
  cgienv->GATEWAY_INTERFACE = (char *)getenv("GATEWAY_INTERFACE");
  cgienv->HTTPS = (char *)getenv("HTTPS");
  cgienv->HTTPS_KEYSIZE = (char *)getenv("HTTPS_KEYSIZE");
  cgienv->HTTPS_SECRETKEYSIZE = (char *)getenv("HTTPS_SECRETKEYSIZE");
  cgienv->HTTPS_SERVER_ISSUER = (char *)getenv("HTTPS_SERVER_ISSUER");
  cgienv->HTTPS_SERVER_SUBJECT  = (char *)getenv("HTTPS_SERVER_SUBJECT");
  cgienv->HTTP_ACCEPT = (char *)getenv("HTTP_ACCEPT");
  cgienv->HTTP_ACCEPT_CHARSET = (char *)getenv("HTTP_ACCEPT_CHARSET");
  cgienv->HTTP_ACCEPT_ENCODING  = (char *)getenv("HTTP_ACCEPT_ENCODING");
  cgienv->HTTP_ACCEPT_LANGUAGE  = (char *)getenv("HTTP_ACCEPT_LANGUAGE");
  cgienv->HTTP_AUTHORIZATION  = (char *)getenv("HTTP_AUTHORIZATION");
  cgienv->HTTP_HOST = (char *)getenv("HTTP_HOST");
  cgienv->HTTP_PROXY_CONNECTION = (char *)getenv("HTTP_PROXY_CONNECTION");
  cgienv->HTTP_PRAGMA = (char *)getenv("HTTP_PRAGMA");
  cgienv->HTTP_CONNECTION = (char *)getenv("HTTP_CONNECTION");
  cgienv->HTTP_COOKIE = (char *)getenv("HTTP_COOKIE");
  cgienv->HTTP_HOST = (char *)getenv("HTTP_HOST");
  cgienv->HTTP_REFERER  = (char *)getenv("HTTP_REFERER");
  cgienv->HTTP_USER_AGENT = (char *)getenv("HTTP_USER_AGENT");
  cgienv->INDEX = (char *)getenv("INDEX");
  cgienv->LAST_MODIFIED = (char *)getenv("LAST_MODIFIED");
  cgienv->PATH_INFO = (char *)getenv("PATH_INFO");
  cgienv->PATH_TRANSLATED = (char *)getenv("PATH_TRANSLATED");
  cgienv->QUERY_STRING  = (char *)getenv("QUERY_STRING");
  cgienv->REMOTE_ADDR = (char *)getenv("REMOTE_ADDR");
  cgienv->REMOTE_HOST = (char *)getenv("REMOTE_HOST");
  cgienv->REMOTE_PORT = (char *)getenv("REMOTE_PORT");
  cgienv->REMOTE_USER = (char *)getenv("REMOTE_USER");
  cgienv->REMOTE_PASSWORD = (char *)getenv("REMOTE_PASSWORD");
  cgienv->REQUEST_METHOD  = (char *)getenv("REQUEST_METHOD");
  cgienv->REQUEST_URI = (char *)getenv("REQUEST_URI");
  cgienv->SCRIPT_FILENAME = (char *)getenv("SCRIPT_FILENAME");
  cgienv->SCRIPT_NAME = (char *)getenv("SCRIPT_NAME");
  cgienv->SERVER_NAME = (char *)getenv("SERVER_NAME");
  cgienv->SERVER_PORT = (char *)getenv("SERVER_PORT");
  cgienv->SERVER_PORT_SECURE  = (char *)getenv("SERVER_PORT_SECURE");
  cgienv->SERVER_PROTOCOL = (char *)getenv("SERVER_PROTOCOL");
  cgienv->SERVER_SOFTWARE = (char *)getenv("SERVER_SOFTWARE");
  cgienv->SERVER_URL  = (char *)getenv("SERVER_URL");
  cgienv->WEB_SERVER_API  = (char *)getenv("WEB_SERVER_API");

  return cgienv;
}

  static void
webra_client_fcgi_print_env_dump(void){

  FCGI_ENV *cgienv;

  cgienv = webra_client_fcgi_get_env_dump();
  zlog_debug(webra_log_get_client_zc(),"AUTH_PASSWORD = %s", cgienv->AUTH_PASSWORD);
  zlog_debug(webra_log_get_client_zc(),"AUTH_TYPE = %s", cgienv->AUTH_TYPE);
  zlog_debug(webra_log_get_client_zc(),"AUTH_USER = %s", cgienv->AUTH_USER);
  zlog_debug(webra_log_get_client_zc(),"CERT_COOKIE = %s", cgienv->CERT_COOKIE);
  zlog_debug(webra_log_get_client_zc(),"CERT_FLAGS = %s", cgienv->CERT_FLAGS);
  zlog_debug(webra_log_get_client_zc(),"CERT_ISSUER = %s", cgienv->CERT_ISSUER);
  zlog_debug(webra_log_get_client_zc(),"CERT_KEYSIZE = %s", cgienv->CERT_KEYSIZE);
  zlog_debug(webra_log_get_client_zc(),"CERT_SECRETKEYSIZE = %s", cgienv->CERT_SECRETKEYSIZE);
  zlog_debug(webra_log_get_client_zc(),"CERT_SERIALNUMBER = %s", cgienv->CERT_SERIALNUMBER);
  zlog_debug(webra_log_get_client_zc(),"CERT_SERVER_ISSUER = %s", cgienv->CERT_SERVER_ISSUER);
  zlog_debug(webra_log_get_client_zc(),"CERT_SERVER_SUBJECT = %s", cgienv->CERT_SERVER_SUBJECT);
  zlog_debug(webra_log_get_client_zc(),"CERT_SUBJECT = %s", cgienv->CERT_SUBJECT);
  zlog_debug(webra_log_get_client_zc(),"CF_TEMPLATE_PATH = %s", cgienv->CF_TEMPLATE_PATH);
  zlog_debug(webra_log_get_client_zc(),"CONTEXT_PATH = %s", cgienv->CONTEXT_PATH);
  zlog_debug(webra_log_get_client_zc(),"COOKIES = %s", cgienv->COOKIES);
  zlog_debug(webra_log_get_client_zc(),"DOCUMENT_NAME = %s", cgienv->DOCUMENT_NAME);
  zlog_debug(webra_log_get_client_zc(),"DOCUMENT_URI = %s", cgienv->DOCUMENT_URI);
  zlog_debug(webra_log_get_client_zc(),"GATEWAY_INTERFACE = %s", cgienv->GATEWAY_INTERFACE);
  zlog_debug(webra_log_get_client_zc(),"HTTPS = %s", cgienv->HTTPS);
  zlog_debug(webra_log_get_client_zc(),"HTTPS_KEYSIZE = %s", cgienv->HTTPS_KEYSIZE);
  zlog_debug(webra_log_get_client_zc(),"HTTPS_SECRETKEYSIZE = %s", cgienv->HTTPS_SECRETKEYSIZE);
  zlog_debug(webra_log_get_client_zc(),"HTTPS_SERVER_ISSUER = %s", cgienv->HTTPS_SERVER_ISSUER);
  zlog_debug(webra_log_get_client_zc(),"HTTPS_SERVER_SUBJECT = %s", cgienv->HTTPS_SERVER_SUBJECT);
  zlog_debug(webra_log_get_client_zc(),"HTTP_ACCEPT = %s", cgienv->HTTP_ACCEPT);
  zlog_debug(webra_log_get_client_zc(),"HTTP_ACCEPT_CHARSET = %s", cgienv->HTTP_ACCEPT_CHARSET);
  zlog_debug(webra_log_get_client_zc(),"HTTP_ACCEPT_ENCODING = %s", cgienv->HTTP_ACCEPT_ENCODING);
  zlog_debug(webra_log_get_client_zc(),"HTTP_ACCEPT_LANGUAGE = %s", cgienv->HTTP_ACCEPT_LANGUAGE);
  zlog_debug(webra_log_get_client_zc(),"HTTP_AUTHORIZATION = %s", cgienv->HTTP_AUTHORIZATION);
  zlog_debug(webra_log_get_client_zc(),"HTTP_HOST = %s", cgienv->HTTP_HOST);
  zlog_debug(webra_log_get_client_zc(),"HTTP_PROXY_CONNECTION = %s", cgienv->HTTP_PROXY_CONNECTION);
  zlog_debug(webra_log_get_client_zc(),"HTTP_PRAGMA = %s", cgienv->HTTP_PRAGMA);
  zlog_debug(webra_log_get_client_zc(),"HTTP_CONNECTION = %s", cgienv->HTTP_CONNECTION);
  zlog_debug(webra_log_get_client_zc(),"HTTP_COOKIE = %s", cgienv->HTTP_COOKIE);
  zlog_debug(webra_log_get_client_zc(),"HTTP_HOST = %s", cgienv->HTTP_HOST);
  zlog_debug(webra_log_get_client_zc(),"HTTP_REFERER = %s", cgienv->HTTP_REFERER);
  zlog_debug(webra_log_get_client_zc(),"HTTP_USER_AGENT = %s", cgienv->HTTP_USER_AGENT);
  zlog_debug(webra_log_get_client_zc(),"INDEX = %s", cgienv->INDEX);
  zlog_debug(webra_log_get_client_zc(),"LAST_MODIFIED = %s", cgienv->LAST_MODIFIED);
  zlog_debug(webra_log_get_client_zc(),"PATH_INFO = %s", cgienv->PATH_INFO);
  zlog_debug(webra_log_get_client_zc(),"PATH_TRANSLATED = %s", cgienv->PATH_TRANSLATED);
  zlog_debug(webra_log_get_client_zc(),"REMOTE_ADDR = %s", cgienv->REMOTE_ADDR);
  zlog_debug(webra_log_get_client_zc(),"REMOTE_HOST = %s", cgienv->REMOTE_HOST);
  zlog_debug(webra_log_get_client_zc(),"REMOTE_PORT = %s", cgienv->REMOTE_PORT);
  zlog_debug(webra_log_get_client_zc(),"REMOTE_USER = %s", cgienv->REMOTE_USER);
  zlog_debug(webra_log_get_client_zc(),"REMOTE_PASSWORD = %s", cgienv->REMOTE_PASSWORD);
  zlog_debug(webra_log_get_client_zc(),"REQUEST_METHOD = %s", cgienv->REQUEST_METHOD);
  zlog_debug(webra_log_get_client_zc(),"REQUEST_URI = %s", cgienv->REQUEST_URI);
  zlog_debug(webra_log_get_client_zc(),"SCRIPT_FILENAME = %s", cgienv->SCRIPT_FILENAME);
  zlog_debug(webra_log_get_client_zc(),"SCRIPT_NAME = %s", cgienv->SCRIPT_NAME);
  zlog_debug(webra_log_get_client_zc(),"SERVER_NAME = %s", cgienv->SERVER_NAME);
  zlog_debug(webra_log_get_client_zc(),"SERVER_PORT = %s", cgienv->SERVER_PORT);
  zlog_debug(webra_log_get_client_zc(),"SERVER_PORT_SECURE = %s", cgienv->SERVER_PORT_SECURE);
  zlog_debug(webra_log_get_client_zc(),"SERVER_PROTOCOL = %s", cgienv->SERVER_PROTOCOL);
  zlog_debug(webra_log_get_client_zc(),"SERVER_SOFTWARE = %s", cgienv->SERVER_SOFTWARE);
  zlog_debug(webra_log_get_client_zc(),"SERVER_URL = %s", cgienv->SERVER_URL);
  zlog_debug(webra_log_get_client_zc(),"WEB_SERVER_API = %s", cgienv->WEB_SERVER_API);
  zlog_debug(webra_log_get_client_zc(),"CONTENT_LENGTH = %s", cgienv->CONTENT_LENGTH);
  zlog_debug(webra_log_get_client_zc(),"CONTENT_TYPE = %s", cgienv->CONTENT_TYPE);
  zlog_debug(webra_log_get_client_zc(),"REQUEST_METHOD = %s", cgienv->REQUEST_METHOD);
  zlog_debug(webra_log_get_client_zc(),"QUERY_STRING = %s", cgienv->QUERY_STRING);
  free(cgienv);

  return ;
}
////////////////////////////////////////////////////////////////////////////////
