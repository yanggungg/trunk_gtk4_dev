/*
 * Copyright 2008 The qDecoder Project. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE QDECODER PROJECT ``AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE QDECODER PROJECT BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "fcgi_config.h"
#include "fastcgi.h"
#include "fcgios.h"
#include "fcgi_stdio.h"
#include "qdecoder.h"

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


static FCGI_ENV* app_client_fcgi_get_env_dump(void);
static void app_client_fcgi_print_env_dump(void);
static void app_client_fcgi_send_env_dump(void);

void print_error(char *errTxt)
{
  printf("<html><body>");
  printf("<script type='text/javascript'>");
  printf("alert('%s');", errTxt);
  printf("parent.printErrorMsg('%s');", errTxt);
  printf("</script>");
  printf("</body>");
  printf("</html>");
}

#define BASEPATH "/tmp/VCAXML/vca_ch_"

int main(void)
{
  char filepath[50];
  int filelength = 0;
  
  char *text;
  char *chno;
  
  while (FCGI_Accept() >= 0) {
    qentry_t *req = qcgireq_parse(NULL, Q_CGI_POST);

    chno = req->getstr(req, "chno", false);
    text = req->getstr(req, "text", false);

    qcgires_setcontenttype(req, "text/html");

    sprintf(filepath, "/tmp/VCAXML/ch_%s", chno);
    filelength = strlen(text);

    if (qfile_save(filepath, text, filelength, false) < 0) {
      req->free(req);
      printf("Error");
      return 0;
    }

    req->free(req);
    req = NULL;
  }

    printf("filepath=%s",filepath);
    
  return 0;
}

///////////////////////////////////////////////////////////////////////////////

  static FCGI_ENV*
app_client_fcgi_get_env_dump() {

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
app_client_fcgi_print_env_dump(void){

  FCGI_ENV *cgienv;

  cgienv = app_client_fcgi_get_env_dump();

  app_log("AUTH_PASSWORD = %s", cgienv->AUTH_PASSWORD);
  app_log("AUTH_TYPE = %s", cgienv->AUTH_TYPE);
  app_log("AUTH_USER = %s", cgienv->AUTH_USER);
  app_log("CERT_COOKIE = %s", cgienv->CERT_COOKIE);
  app_log("CERT_FLAGS = %s", cgienv->CERT_FLAGS);
  app_log("CERT_ISSUER = %s", cgienv->CERT_ISSUER);
  app_log("CERT_KEYSIZE = %s", cgienv->CERT_KEYSIZE);
  app_log("CERT_SECRETKEYSIZE = %s", cgienv->CERT_SECRETKEYSIZE);
  app_log("CERT_SERIALNUMBER = %s", cgienv->CERT_SERIALNUMBER);
  app_log("CERT_SERVER_ISSUER = %s", cgienv->CERT_SERVER_ISSUER);
  app_log("CERT_SERVER_SUBJECT = %s", cgienv->CERT_SERVER_SUBJECT);
  app_log("CERT_SUBJECT = %s", cgienv->CERT_SUBJECT);
  app_log("CF_TEMPLATE_PATH = %s", cgienv->CF_TEMPLATE_PATH);
  app_log("CONTENT_LENGTH = %s", cgienv->CONTENT_LENGTH);
  app_log("CONTENT_TYPE = %s", cgienv->CONTENT_TYPE);
  app_log("CONTEXT_PATH = %s", cgienv->CONTEXT_PATH);
  app_log("COOKIES = %s", cgienv->COOKIES);
  app_log("DOCUMENT_NAME = %s", cgienv->DOCUMENT_NAME);
  app_log("DOCUMENT_URI = %s", cgienv->DOCUMENT_URI);
  app_log("GATEWAY_INTERFACE = %s", cgienv->GATEWAY_INTERFACE);
  app_log("HTTPS = %s", cgienv->HTTPS);
  app_log("HTTPS_KEYSIZE = %s", cgienv->HTTPS_KEYSIZE);
  app_log("HTTPS_SECRETKEYSIZE = %s", cgienv->HTTPS_SECRETKEYSIZE);
  app_log("HTTPS_SERVER_ISSUER = %s", cgienv->HTTPS_SERVER_ISSUER);
  app_log("HTTPS_SERVER_SUBJECT = %s", cgienv->HTTPS_SERVER_SUBJECT);
  app_log("HTTP_ACCEPT = %s", cgienv->HTTP_ACCEPT);
  app_log("HTTP_ACCEPT_CHARSET = %s", cgienv->HTTP_ACCEPT_CHARSET);
  app_log("HTTP_ACCEPT_ENCODING = %s", cgienv->HTTP_ACCEPT_ENCODING);
  app_log("HTTP_ACCEPT_LANGUAGE = %s", cgienv->HTTP_ACCEPT_LANGUAGE);
  app_log("HTTP_AUTHORIZATION = %s", cgienv->HTTP_AUTHORIZATION);
  app_log("HTTP_HOST = %s", cgienv->HTTP_HOST);
  app_log("HTTP_PROXY_CONNECTION = %s", cgienv->HTTP_PROXY_CONNECTION);
  app_log("HTTP_PRAGMA = %s", cgienv->HTTP_PRAGMA);
  app_log("HTTP_CONNECTION = %s", cgienv->HTTP_CONNECTION);
  app_log("HTTP_COOKIE = %s", cgienv->HTTP_COOKIE);
  app_log("HTTP_HOST = %s", cgienv->HTTP_HOST);
  app_log("HTTP_REFERER = %s", cgienv->HTTP_REFERER);
  app_log("HTTP_USER_AGENT = %s", cgienv->HTTP_USER_AGENT);
  app_log("INDEX = %s", cgienv->INDEX);
  app_log("LAST_MODIFIED = %s", cgienv->LAST_MODIFIED);
  app_log("PATH_INFO = %s", cgienv->PATH_INFO);
  app_log("PATH_TRANSLATED = %s", cgienv->PATH_TRANSLATED);
  app_log("QUERY_STRING = %s", cgienv->QUERY_STRING);
  app_log("REMOTE_ADDR = %s", cgienv->REMOTE_ADDR);
  app_log("REMOTE_HOST = %s", cgienv->REMOTE_HOST);
  app_log("REMOTE_PORT = %s", cgienv->REMOTE_PORT);
  app_log("REMOTE_USER = %s", cgienv->REMOTE_USER);
  app_log("REMOTE_PASSWORD = %s", cgienv->REMOTE_PASSWORD);
  app_log("REQUEST_METHOD = %s", cgienv->REQUEST_METHOD);
  app_log("REQUEST_URI = %s", cgienv->REQUEST_URI);
  app_log("SCRIPT_FILENAME = %s", cgienv->SCRIPT_FILENAME);
  app_log("SCRIPT_NAME = %s", cgienv->SCRIPT_NAME);
  app_log("SERVER_NAME = %s", cgienv->SERVER_NAME);
  app_log("SERVER_PORT = %s", cgienv->SERVER_PORT);
  app_log("SERVER_PORT_SECURE = %s", cgienv->SERVER_PORT_SECURE);
  app_log("SERVER_PROTOCOL = %s", cgienv->SERVER_PROTOCOL);
  app_log("SERVER_SOFTWARE = %s", cgienv->SERVER_SOFTWARE);
  app_log("SERVER_URL = %s", cgienv->SERVER_URL);
  app_log("WEB_SERVER_API = %s", cgienv->WEB_SERVER_API);

  free(cgienv);

  return ;
}


