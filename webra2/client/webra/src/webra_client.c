#include "webra_client.h"
#include "webra_client_log.h"
#include "webra_client_fcgi.h"
#include "webra_client_socket.h"

#include "webra_client_api.h"
#include "webra_client_return.h"
#include "webra_client_json.h"
#include "webra_client_json_wrap.h"

//#define __WEBRA_CLIENT_LOG__
//#define __WEBRA_ZLOG__
//#define __WEBRA_TIME_LOG__

gchar *replace_str(const gchar *str, const gchar *old, const gchar *new)
{
  gchar *ret, *r;
  const gchar *p, *q;
  size_t oldlen = strlen(old);
  size_t count, retlen, newlen = strlen(new);

  if (oldlen != newlen) {
    for (count = 0, p = str; (q = strstr(p, old)) != NULL; p = q + oldlen)
      count++;
    /* this is undefined if p - str > PTRDIFF_MAX */
    retlen = p - str + strlen(p) + count * (newlen - oldlen);
  } else
    retlen = strlen(str);

  if ((ret = malloc(retlen + 1)) == NULL)
    return NULL;

  for (r = ret, p = str; (q = strstr(p, old)) != NULL; p = q + oldlen) {
    /* this is undefined if q - p > PTRDIFF_MAX */
    ptrdiff_t l = q - p;
    memcpy(r, p, l);
    r += l;
    memcpy(r, new, newlen);
    r += newlen;
  }
  strcpy(r, p);

  return ret;
}

gchar *scat(gchar *s,gchar *t)
{
  gchar *p=malloc(strlen(s)+strlen(t)+1);
  int ptr =0, temp = 0;

  while(s[temp]!='\0'){
    p[ptr++] = s[temp++];
  }
  temp=0;
  while(t[temp]!='\0'){
    p[ptr++]=t[temp++];
  }

  p[ptr] ='\0';

  return p;
}

  gint
main(gint argc, gchar** argv)
{
  gint ret = 0;
  guint http_status;
  GString* buffer = g_string_new(NULL);
  GString *cookie_string = NULL;
  WEBRA_CLIENT_API_TYPE api_type = WEBRA_API_TYPE_NEW;
  WEBRA_CLIENT_ERROR_CODE error_code;

  webra_log_init();

  zlog_error(webra_log_get_client_zc(),"webra.fcgi start");

  webra_client_socket_init();
  webra_client_fcgi_init();
  webra_client_return_init();
  webra_client_api_init();

  do {
    // initialize
    buffer = g_string_erase(buffer, 0, -1);

    // blocked before receive query.

    webra_client_return_log_clear();
    zlog_debug(webra_log_get_client_zc(),"=================");
    zlog_debug(webra_log_get_client_zc(),"fcgi listening");
    ret = error_code = webra_client_fcgi_recv();
    webra_time_print("------------");

    zlog_debug(webra_log_get_client_zc(),"fcgi recv : error_code[%d]", error_code);
    if (error_code == 0) {
      error_code = webra_client_api(buffer, &api_type);
      webra_time_print("after webra_client_api   ");
      webra_client_json_substitution_free();
      webra_time_print("after webra_client_json_substitution_free   ");
    }
    zlog_debug(webra_log_get_client_zc(),"send data to webra_host ret[%d]", ret);

    webra_time_print("after api   ");

    if (error_code == WEBRA_RETURN_SUCCESS) {
      zlog_debug(webra_log_get_client_zc(),"send data to webra_host");
      zlog_debug(webra_log_get_client_zc(),"send : %s", buffer->str); // TEST

      error_code = webra_client_socket_main(buffer);
      zlog_debug(webra_log_get_client_zc(),"recv data from webra_host");
      zlog_debug(webra_log_get_client_zc(),"recv : %s", buffer->str); // TEST
    }


    //cookie_string = g_string_new(NULL);
    webra_time_print("after socket");
    http_status = webra_client_return(error_code, api_type, buffer, cookie_string);
    webra_time_print("after return");

    // move FCGI out functions into webra_client_return
#if 1
    zlog_debug(webra_log_get_client_zc(),"Status: %u\r\n", http_status); // TEST
#endif

#if 0
    webra_client_fcgi_send_header(header->str);

    if( cookie_string != NULL ) {
      g_string_printf(header, "%s", cookie_string->str);
      webra_client_fcgi_send_header(header->str);
    }

    webra_client_fcgi_send_contentType("application/json");
    webra_client_fcgi_send(buffer);
#endif

#ifdef __JANSSON_WRAP__
    global_json_list_dump();
    g_list_free(global_json_list);
    global_json_list = NULL;
    zlog_debug(webra_log_get_client_zc(),"=================");
    zlog_debug(webra_log_get_client_zc(),"=================");
    zlog_debug(webra_log_get_client_zc(),"=================");
    zlog_debug(webra_log_get_client_zc(),"=================");
#endif

    zlog_debug(webra_log_get_client_zc(),"fcgi send");
  } while(ret >= 0);

  g_string_free(buffer, FALSE);
  webra_client_socket_close();

#ifdef __JANSSON_WRAP__
  g_list_free(global_json_list);
  global_json_list = NULL;
#endif

  return FALSE;
}

