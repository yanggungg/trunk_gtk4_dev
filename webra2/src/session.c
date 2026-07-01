#include "fcgi_config.h"
#include "fastcgi.h"
#include "fcgios.h"
#include "fcgi_stdio.h"

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <openssl/md5.h>

#include "qdecoder.h"
#include "webra_client_socket.h"
#include "jansson.h"

/*
TODO : move auth management module to nf api layer (with other [web]ui api routines)
*/
  static int
_get_authorization_user(const char *userid, const char *passwd, char *grpid, int *permission) {
  char* string = " \
    { \
      \"query_count\": 1, \
      \"0\": {\"type\": \"API\", \"query\": \"login\", \"key\": \"login\", \"param\": \"login\"} \
    }\
  ";

  int       ret = 0;
  json_t*   _query = NULL;
  json_t*   _param = NULL;
  json_t*   _obj0 = NULL;
  json_error_t param_error;
  GString* buffer = g_string_new(NULL);

  buffer = g_string_erase(buffer, 0, -1);

  _query = json_object();
  _param = json_object();

  _query = json_loads(string, 0, &param_error);

  _obj0 = json_object_get(_query, "0");

  json_object_set_new(_param, "userid", json_string(userid) );
  json_object_set_new(_param, "passwd", json_string(passwd) );

  json_object_set_new(_obj0, "param", _param);

  g_string_printf(buffer, "%s",  json_dumps(_query, JSON_COMPACT));

  //log_message("send data to sapi %s", buffer->str);
  webra_client_socket_main(buffer);

  //log_message("recv data from sapi %s", buffer->str);

  json_decref(_obj0);
  json_decref(_param);
  json_decref(_query);

  _query = json_loads(buffer->str, 0, &param_error);

  _obj0 = json_object_get(_query, "login");
  char *ret_userid = json_string_value(json_object_get(_obj0, "userid" ));
  char *ret_grpid  = json_string_value(json_object_get(_obj0, "grpid" ));
  int ret_perm  = json_integer_value(json_object_get(_obj0, "permission" ));

  if( ret_grpid != NULL ) {
    strncpy(grpid, ret_grpid, strlen(ret_grpid) + 1);
  }

  *permission = ret_perm;
#if 0 // TEST
  if( strcmp(userid, "admin") == 0 && strcmp(passwd, "admin") == 0 ) {
    strcpy(grpid, "ADMIN");
    *permission = 0x7FFFFFFF;
    ret = 0;
  } else {
    ret = -1;
  }
#endif

  //log_message("%s %d %s/%s/%d", __func__, __LINE__, ret_userid, grpid, *permission);

  json_decref(_obj0);
  json_decref(_query);

  return ret_perm;
}

  static char *
_genusrkey(const char *usrid, const char *passwd)
{
  const char *server_addr = getenv("SERVER_ADDR");
  const char *server_port = getenv("SERVER_PORT");
  const char *remote_port = getenv("REMOTE_PORT");

  unsigned char md51[16];
  unsigned char md52[16];
  unsigned char md5[16];
  static char md5msg[40];
  int i;

  MD5_CTX lctx;
  MD5_Init(&lctx);

  MD5_Update(&lctx, usrid, strlen(usrid));
  MD5_Update(&lctx, server_addr, strlen(server_addr));
  MD5_Update(&lctx, passwd, strlen(passwd));
  MD5_Final(md51, &lctx);

  MD5_Init(&lctx);
  MD5_Update(&lctx, server_addr, strlen(server_addr));
  MD5_Update(&lctx, server_port, strlen(server_port));
  MD5_Update(&lctx, remote_port, strlen(remote_port));
  MD5_Final(md52, &lctx);

  MD5_Init(&lctx);
  MD5_Update(&lctx, md51, 16);
  MD5_Update(&lctx, md52, 16);
  MD5_Final(md5, &lctx);

  for( i=0 ; i < sizeof(md5) ; i++ ) {
    sprintf(md5msg+(i*2), "%02x", md5[i]);
  }

  return md5msg;
}

/*
  static int
_sock_connect()
{
  struct sockaddr_un   server_addr;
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
*/

  int
main(int argc, char *argv[])
{
  webra_client_socket_init();

  while (FCGI_Accept() >= 0) {
    ///////////// Resource Clean up ////////////////////////////////////////
    qentry_t *req = qcgireq_parse(NULL, 0);

    // fetch queries
    time_t expire = (time_t)req->getint(req, "expire");

    // fetch queries
    const char *mode = req->getstr(req, "mode", false);
    const char *redir   = req->getstr(req, "redir", false);

    // start session.
    qentry_t *sess = qcgisess_init(req, "/tmp/webra");

    // re-set expire value
    // use 0xFFFFFFFF for persist (136 years)
    if (expire > 0) {
      qcgisess_settimeout(sess, expire);
    }

    if ( mode != NULL ) {
      switch (mode[0]) {
        case 'l': { // login
                    const char *userid  = req->getstr(req, "userid", false);
                    const char *passwd  = req->getstr(req, "passwd", false);
                    char grpid[64];
                    int permission;

                    if ( userid != NULL && passwd != NULL ) {
                      int auth = _get_authorization_user(userid, passwd, grpid, &permission);

                      if( auth >= 0 ) {
                        // Make usrkey
                        char *usrkey = _genusrkey(userid, passwd);

                        sess->putstr(sess, "userid", userid, true);
                        sess->putstr(sess, "grpid",  grpid, true);
                        sess->putint(sess, "perm",  permission, true);
                        sess->putstr(sess, "usrkey", usrkey, true);

                      } else {
                        printf("Status: 401 Not Authorized\r\n");
                      }

                    } else {
                      printf("Status: 401 Not Authorized\r\n");
                      //qcgires_setcontenttype(req, "text/plain");
                      //req->print(sess, stdout, true);
                    }

                    break;
                  }
        case 'o': { // logout
                    const char *usrkey  = req->getstr(req, "usrkey", false);

                    if ( usrkey != NULL ) {
                      req->remove(sess, "userid");
                      req->remove(sess, "grpid");
                      req->remove(sess, "perm");
                      req->remove(sess, "usrkey");

                      qcgires_removecookie(req, "userid", "/", NULL, NULL);
                      qcgires_removecookie(req, "usrkey", "/", NULL, NULL);
                      qcgires_removecookie(req, "grpid",  "/", NULL, NULL);
                      qcgires_removecookie(req, "perm",   "/", NULL, NULL);
                    }

                    printf("Status: 200 OK\r\n");
                    goto finish;

                    break;
                  }
        default: {
                 }
      }
    }

    // check userid and usrkey exist in session
    const char *userid  = sess->getstr(sess, "userid", false);
    const char *grpid   = sess->getstr(sess, "grpid", false);
    const char *usrkey  = sess->getstr(sess, "usrkey", false);
    const char *permission  = sess->getstr(sess, "perm", false);

    //log_message("%s/%s/%s", userid, grpid, permission);

    if ( userid != NULL && usrkey != NULL ) {
      qcgires_setcookie(req, "userid", userid, 0, "/", NULL, NULL);
      qcgires_setcookie(req, "usrkey", usrkey, 0, "/", NULL, NULL);
      qcgires_setcookie(req, "grpid",  grpid, 0, "/", NULL, NULL);
      qcgires_setcookie(req, "perm",   permission, 0, "/", NULL, NULL);

      if( redir != NULL ) {
        qcgires_redirect (req, redir);
      }

      //printf("Status: 302 Found\r\n");
      printf("Status: 200 OK\r\n");
    } else {
      printf("Status: 401 Not Authorized\r\n");
    }

finish:
    // save session & free allocated memories
    qcgisess_save(sess);

    // screen out
    qcgires_setcontenttype(req, "application/json");
    //req->print(sess, stdout, true);


    sess->free(sess);
    req->free(req);
  }

  webra_client_socket_close();

  return 0;
}

