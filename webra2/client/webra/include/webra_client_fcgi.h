#ifndef __WEBRA_CLIENT_FCGI_H__
#define __WEBRA_CLIENT_FCGI_H__

#define NO_FCGI_DEFINES

#include "fcgi_stdio.h"

////////////////////////////////////////////////////////////////////////////////
#define MAX_PARAM_LENGTH 65535

typedef enum HTTP_METHOD_E {
  HTTP_METHOD_ERROR = -1,
  HTTP_METHOD_GET = 0,
  HTTP_METHOD_POST,
  HTTP_METHOD_PUT,
  HTTP_METHOD_DELETE,
  HTTP_METHOD_NR
} HTTP_METHOD;

////////////////////////////////////////////////////////////////////////////////
gint        webra_client_fcgi_init(void);

gint        webra_client_fcgi_recv();
void        webra_client_fcgi_send_contentType(gchar *contentType);
void        webra_client_fcgi_send_header(gchar *header);
gint        webra_client_fcgi_send(GString*);

HTTP_METHOD webra_client_fcgi_get_method();
gchar*      webra_client_fcgi_get_query_string();
gchar*      webra_client_fcgi_get_script_name();

// must free return char* after use.
GString*    webra_client_fcgi_get_param_string();

////////////////////////////////////////////////////////////////////////////////
#endif //  __WEBRA_CLIENT_FCGI_H__
