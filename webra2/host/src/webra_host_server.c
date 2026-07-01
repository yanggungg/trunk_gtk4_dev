#include "webra_host_server.h"
#include "webra_host_log.h"
#include "webra_host.h"
#include "webra_host_db.h"
#include "webra_api.h"
#include "proxy_cli.h"
#include "nf_onvif_server.h"
#include "iux_msg.h"

#define PEM_ORIGINAL_FILE_NAME "/NFDVR/webra/conf/sslcertification.pem"
#define PEM_SELF_FILE_NAME "/tmp/webra/sslcertification.pem"
#define BUFF_SIZE 1024
////////////////////////////////////////////////////////////////////////////////
static void _webra_host_server_init();

static char * _NGINXauthFilePath = "/tmp/webra/.htpasswd";
static char* _WEBRA_HOST_SERVER_HTTPD_EXEC  = "/NFDVR/webra/sbin/httpd.sh";
static char * HTTPSRV_FILE = "/tmp/webra/.httppsrv";
static char * _ONVIFserviceFilePath = "/tmp/onvif_webinfo.conf";

// variable for state
guint				current_httpport;
guint				current_httpport_ssl;

guint		    current_http_use_ssl;
guint				current_httpauth_method;	// 0:basic, 1:digest
gchar				current_https_cert[8097];

guint       current_ipv6_using;
gboolean		current_is_admin_password_initialized = FALSE;

guint       current_nac_use;
guint       current_nac_eap_type;
guint       current_nac_eapol_ver;
gchar       current_nac_id[64] = {0,};
gchar       current_nac_pw[128] = {0,};
gchar       current_nac_anonymous[128] = {0,};
gchar       current_nac_inner_auth[128] = {0,};
gchar       current_nac_prikey_pw[128] = {0,};

gboolean    webra_is_login_locked;
gboolean    webra_server_is_started = FALSE;
gboolean    is_uploaded_nac_cert_file = FALSE;
gboolean    is_deleted_nac_cert_file = FALSE;
////////////////////////////////////////////////////////////////////////////////

int get_server_started(){
  return webra_server_is_started;
}

gint
webra_api_network_set_nac_upload_status(gboolean *is_changed)
{
  is_uploaded_nac_cert_file = is_changed;
  return 1;
}

gint
webra_api_network_set_nac_delete_status(gboolean *is_changed)
{
  is_deleted_nac_cert_file = is_changed;
  return 1;
}

  static void
webra_host_db_sysdb_change_webserver_restart()
{
  __FUNC_IN__
  FILE *fp;
  guint httpport;
  guint httpport_ssl;
  guint http_use_ssl = 0;
  gchar *https_cert;
  gint https_cert_changed;
  guint httpauth_method = 0;
  gboolean is_admin_password_initialized = FALSE;
  char cmd[1024] = {0,};

  //IPv6 value define.
  guint ipv6_using = 0;
  gchar ipv6_linklocal[50] = {0,};
  gchar ipv6_addr[4][50] = {{0,},{0,},{0,},{0,}};
  gchar ipv6_dns1[50] = {0,};
  gchar ipv6_dns2[50] = {0,};
  gchar ipv6_gateway[50] = {0,};
  char buff[64] = {0, };
  gint i = 0;

  // NAC value define.
  guint nac_use = 0;
  guint nac_eap_type = 0;
  guint nac_eapol_ver = 0;
  gchar nac_id[64] = {0,};
  gchar nac_pw[128] = {0,};
  gchar nac_anonymous[128] = {0,};
  gchar nac_inner_auth[128] = {0,};
  gchar nac_prikey_pw[128] = {0,};

  static char *USE_SSL[] = {
    "http_only", "http_ssl", "ssl_only", "", "", ""
  };

  httpport = nf_sysdb_get_uint("net.http.httpport");
#if 0
  httpport_ssl = nf_sysdb_get_uint("net.http.sslport");
  http_use_ssl = nf_sysdb_get_uint("net.http.sslon");
#else
  httpport_ssl = nf_sysdb_get_uint("net.proto.webport");
  http_use_ssl = nf_sysdb_get_bool("net.proto.httpson") ? 2 : 0; // refer USE_SSL
#endif
  httpauth_method = nf_sysdb_get_uint("net.proto.httpauth_method");
  https_cert = nf_sysdb_get_str_nocopy("net.http.cert");

  if(https_cert == NULL) {
    https_cert_changed = FALSE;
  } else if (strcmp(current_https_cert, https_cert) == 0) {
    https_cert_changed = FALSE;
  } else {
    https_cert_changed = TRUE;
  }

  is_admin_password_initialized = (
    strcmp( webra_db_get_string("usr.U0.pass") , "1234") != 0
    || strcmp( webra_db_get_string("sys.info.vendor") , "VIDECON" ) != 0 
	);

  //IPv6 get data from D.B.
  ipv6_using = nf_sysdb_get_uint("net.ipv6.using");
  snprintf(ipv6_linklocal, sizeof(ipv6_linklocal), nf_sysdb_get_str_nocopy("net.ipv6.linklocal"));
  snprintf(ipv6_dns1, sizeof(ipv6_dns1), nf_sysdb_get_str_nocopy("net.ipv6.dns1"));
  snprintf(ipv6_dns2, sizeof(ipv6_dns2), nf_sysdb_get_str_nocopy("net.ipv6.dns2"));
  snprintf(ipv6_gateway, sizeof(ipv6_gateway), nf_sysdb_get_str_nocopy("net.ipv6.gateway"));

  for(i=0; i<4; i++) {
    memset(buff, 0x00, sizeof(buff));
    snprintf(buff, sizeof(buff), "net.ipv6.addr%d", i);
    snprintf(ipv6_addr[i], sizeof(ipv6_addr[i]), nf_sysdb_get_str_nocopy(buff));
  }

  // NAC get data from D.B.
  nac_use = nf_sysdb_get_uint("net.8021x.use");
  nac_eap_type = nf_sysdb_get_uint("net.8021x.eap_type");
  nac_eapol_ver = nf_sysdb_get_uint("net.8021x.eapol_ver");
  snprintf(nac_id, sizeof(nac_id), nf_sysdb_get_str_nocopy("net.8021x.id"));
  snprintf(nac_pw, sizeof(nac_pw), nf_sysdb_get_str_nocopy("net.8021x.pw"));
  snprintf(nac_anonymous, sizeof(nac_anonymous), nf_sysdb_get_str_nocopy("net.8021x.anonymous"));
  snprintf(nac_inner_auth, sizeof(nac_inner_auth), nf_sysdb_get_str_nocopy("net.8021x.inner_auth"));
  snprintf(nac_prikey_pw, sizeof(nac_prikey_pw), nf_sysdb_get_str_nocopy("net.8021x.prikey_pw"));

  dzlog_notice("%s PORT [%d][%d] https[%d] auth[%d] cert_changed[%d]", __FUNCTION__, httpport,
      httpport_ssl, http_use_ssl, httpauth_method, https_cert_changed);

  if ( current_httpport != httpport
    || current_httpport_ssl != httpport_ssl
    || current_http_use_ssl != http_use_ssl
    || current_httpauth_method != httpauth_method
    || current_ipv6_using != ipv6_using
    || current_is_admin_password_initialized != is_admin_password_initialized
    || https_cert_changed  
    || current_nac_use != nac_use
    || current_nac_eap_type != nac_eap_type
    || current_nac_eapol_ver != nac_eapol_ver
    || strcmp(current_nac_id, nac_id)
    || strcmp(current_nac_pw, nac_pw)
    || strcmp(current_nac_anonymous, nac_anonymous)
    || strcmp(current_nac_inner_auth, nac_inner_auth)
    || strcmp(current_nac_prikey_pw, nac_prikey_pw)) {

    dzlog_notice("%s PORT [%d][%d]|[%d][%d] https[%d][%d] auth[%d][%d] cert_changed[%d]"
        , __FUNCTION__
        ,httpport
        ,  current_httpport
        , httpport_ssl
        ,  current_httpport_ssl
        , http_use_ssl
        , current_http_use_ssl
        , httpauth_method
        , current_httpauth_method
        , https_cert_changed);

    current_httpport = httpport;
    current_httpport_ssl = httpport_ssl;
    current_http_use_ssl = http_use_ssl;
    current_httpauth_method = httpauth_method;
    current_ipv6_using = ipv6_using;
    current_is_admin_password_initialized = is_admin_password_initialized;

    current_nac_use = nac_use;
    current_nac_eap_type = nac_eap_type;
    current_nac_eapol_ver = nac_eapol_ver;
    snprintf(current_nac_id, sizeof(current_nac_id), nac_id);
    snprintf(current_nac_pw, sizeof(current_nac_pw), nac_pw);
    snprintf(current_nac_anonymous, sizeof(current_nac_anonymous), nac_anonymous);
    snprintf(current_nac_inner_auth, sizeof(current_nac_inner_auth), nac_inner_auth);
    snprintf(current_nac_prikey_pw, sizeof(current_nac_prikey_pw), nac_prikey_pw);

    if( https_cert != NULL ) {
      strncpy(current_https_cert, https_cert, 8096);
    }

    fp = fopen(HTTPSRV_FILE, "w");

    if( fp != NULL ) {
      if( http_use_ssl < sizeof(USE_SSL) / sizeof(char*) ) {
        fprintf(fp, "HTTP_USE_SSL=%s\n", USE_SSL[http_use_ssl]);
      }

      fprintf(fp, "HTTP_LISTEN_PORT=%d\n", httpport);
      fprintf(fp, "HTTP_LISTEN_PORT_SSL=%d\n", httpport_ssl);

      fprintf(fp, "HTTP_USE_IPv6=%d\n", ipv6_using);

      fprintf(fp, "HTTP_AUTH_METHODL=%d\n", httpauth_method == 0 ? "basic" : "digest");
      fprintf(fp, "INITIALIZED=%d\n", is_admin_password_initialized ? 1 : 0);

      fclose(fp);

#if 1 // TODO
      char *db_key = "net.http.cert";
      nf_sysdb_get_str_to_file(db_key,1,PEM_SELF_FILE_NAME);
#endif
    }

    dzlog_notice("%s PORT [%d][%d] https[%d]"
        , __FUNCTION__
        , httpport
        , current_httpport
        , current_http_use_ssl);
    memset(WEBBASE_LOGIN_FAIL_COUNT_TABLE, 0x00, sizeof(WEBBASE_LOGIN_FAIL_COUNT_TABLE));    
    proxy_system("/bin/sh /NFDVR/webra/sbin/httpd.sh restart", 1, 3);
  }
}
  static gboolean
_webra_host_server_is_need_to_restart(void) {
  __FUNC_IN__
  FILE *fp;
  guint httpport;
  guint httpport_ssl;
  guint http_use_ssl = 0;
  gchar *https_cert;
  gint https_cert_changed;
  guint httpauth_method = 0;
  int websvr_start = 0;
  int websvr_close = 1;
  gboolean is_admin_password_initialized = FALSE;

  char cmd[1024] = {0,};

  //IPv6 value define.
  guint ipv6_using = 0;
  gchar ipv6_linklocal[50] = {0,};
  gchar ipv6_addr[4][50] = {{0,},{0,},{0,},{0,}};
  gchar ipv6_dns1[50] = {0,};
  gchar ipv6_dns2[50] = {0,};
  gchar ipv6_gateway[50] = {0,};

  //802.1x value define.
  guint nac_use = 0;
  guint nac_eap_type = 0;
  guint nac_eapol_ver = 0;
  gchar nac_id[64] = {0,};
  gchar nac_pw[128] = {0,};
  gchar nac_anonymous[128] = {0,};
  gchar nac_inner_auth[128] = {0,};
  gchar nac_prikey_pw[128] = {0,};

  static char *USE_SSL[] = {
    "http_only", "http_ssl", "ssl_only", "", "", ""
  };
  int is_exist_ssl_cert_file = 0;

  is_exist_ssl_cert_file = access(PEM_ORIGINAL_FILE_NAME, F_OK);
  if (is_exist_ssl_cert_file < 0) {
    g_message("sslcertification.pem is not found in \'NFDVR/webra/conf\' path. %s will make sslcertification.pem file for ssl certification. [line: %d]", __FUNCTION__, __LINE__);
    system("/bin/sh /NFDVR/webra/sbin/make_ssl_cert.sh");
  }

  httpport = nf_sysdb_get_uint("net.proto.webport");
  #if 0
  httpport_ssl = nf_sysdb_get_uint("net.http.sslport");
  http_use_ssl = nf_sysdb_get_uint("net.http.sslon");
  #else
  httpport_ssl = nf_sysdb_get_uint("net.proto.webport");
  http_use_ssl = nf_sysdb_get_bool("net.proto.httpson") ? 2 : 0; // refer USE_SSL
  #endif
  httpauth_method = nf_sysdb_get_uint("net.proto.httpauth_method");
  https_cert = nf_sysdb_get_str_nocopy("net.http.cert");

  if(https_cert == NULL) {
    https_cert_changed = FALSE;
  } else if (strcmp(current_https_cert, https_cert) == 0) {
    https_cert_changed = FALSE;
  } else {
    https_cert_changed = TRUE;
  }

  is_admin_password_initialized = (
    strcmp( webra_db_get_string("usr.U0.pass") , "1234") != 0
    || strcmp( webra_db_get_string("sys.info.vendor") , "VIDECON" ) != 0 
	);

  //IPv6 get data from D.B.
  ipv6_using = nf_sysdb_get_uint("net.ipv6.using");
  snprintf(ipv6_linklocal, sizeof(ipv6_linklocal), nf_sysdb_get_str_nocopy("net.ipv6.linklocal"));
  snprintf(ipv6_dns1, sizeof(ipv6_dns1), nf_sysdb_get_str_nocopy("net.ipv6.dns1"));
  snprintf(ipv6_dns2, sizeof(ipv6_dns2), nf_sysdb_get_str_nocopy("net.ipv6.dns2"));
  snprintf(ipv6_gateway, sizeof(ipv6_gateway), nf_sysdb_get_str_nocopy("net.ipv6.gateway"));

  // NAC get data from D.B.
  nac_use = nf_sysdb_get_uint("net.8021x.use");
  nac_eap_type = nf_sysdb_get_uint("net.8021x.eap_type");
  nac_eapol_ver = nf_sysdb_get_uint("net.8021x.eapol_ver");
  snprintf(nac_id, sizeof(nac_id), nf_sysdb_get_str_nocopy("net.8021x.id"));
  snprintf(nac_pw, sizeof(nac_pw), nf_sysdb_get_str_nocopy("net.8021x.pw"));
  snprintf(nac_anonymous, sizeof(nac_anonymous), nf_sysdb_get_str_nocopy("net.8021x.anonymous"));
  snprintf(nac_inner_auth, sizeof(nac_inner_auth), nf_sysdb_get_str_nocopy("net.8021x.inner_auth"));
  snprintf(nac_prikey_pw, sizeof(nac_prikey_pw), nf_sysdb_get_str_nocopy("net.8021x.prikey_pw"));
  // nac_id = nf_sysdb_get_str_nocopy("net.8021x.id");
  // nac_pw = nf_sysdb_get_str_nocopy("net.8021x.pw");
  // nac_anonymous = nf_sysdb_get_str_nocopy("net.8021x.anonymous");
  // nac_inner_auth = nf_sysdb_get_str_nocopy("net.8021x.inner_auth");
  // nac_prikey_pw = nf_sysdb_get_str_nocopy("net.8021x.prikey_pw");


// #if WEBRA_FEATURE_ANTI_ILLEGAL_USE == 1
#if 0
  int agr_policy;
  int dev_block;

  agr_policy = (int)nf_sysdb_get_bool("sys.info.agr_policy");
  dev_block = (int)nf_sysdb_get_bool("sys.info.guard.dev_block");

  g_message("[%s][%d] agr_policy: %d dev_block: %d", __FUNCTION__, __LINE__, agr_policy, dev_block);
  g_message("%s Web Server Close?? Open? agr[%d] block[%d]",
      __FUNCTION__, agr_policy, dev_block);

  if (dev_block == 1) {
    websvr_start = 0;
    websvr_close = 1;
    webra_server_is_started = FALSE;
  } else {
    if (agr_policy == 1) {
      websvr_start = 1;
      websvr_close = 0;
    } else {
      websvr_start = 0;
      websvr_close = 1;
      webra_server_is_started = FALSE;
    }
  }

#else
  websvr_start = 0;
  websvr_close = 0;
#endif
  if(websvr_close) {
    // #if WEBRA_FEATURE_ANTI_ILLEGAL_USE == 1
    #if 0
    g_message("%s Web Server Close! agr[%d] block[%d]",
      __FUNCTION__, agr_policy, dev_block);
    #endif
      webra_host_server_stop();
  } else if (websvr_start && webra_server_is_started == FALSE) {
    dzlog_notice("%s PORT [%d][%d]|[%d][%d] https[%d][%d] auth[%d][%d] cert_changed[%d]"
    , __FUNCTION__
    ,httpport
    ,  current_httpport
    , httpport_ssl
    ,  current_httpport_ssl
    , http_use_ssl
    , current_http_use_ssl
    , httpauth_method
    , current_httpauth_method
    , https_cert_changed);

    current_httpport = httpport;
    current_httpport_ssl = httpport_ssl;
    current_http_use_ssl = http_use_ssl;
    current_httpauth_method = httpauth_method;
    current_ipv6_using = ipv6_using;
    current_is_admin_password_initialized = is_admin_password_initialized;

    current_nac_use = nac_use;
    current_nac_eap_type = nac_eap_type;
    current_nac_eapol_ver = nac_eapol_ver;

    snprintf(current_nac_id, sizeof(current_nac_id), nac_id);
    snprintf(current_nac_pw, sizeof(current_nac_pw), nac_pw);
    snprintf(current_nac_anonymous, sizeof(current_nac_anonymous), nac_anonymous);
    snprintf(current_nac_inner_auth, sizeof(current_nac_inner_auth), nac_inner_auth);
    snprintf(current_nac_prikey_pw, sizeof(current_nac_prikey_pw), nac_prikey_pw);

    if( https_cert != NULL ) {
      strncpy(current_https_cert, https_cert, 8096);
    }

    fp = fopen(HTTPSRV_FILE, "w");

    if( fp != NULL ) {
      if( http_use_ssl < sizeof(USE_SSL) / sizeof(char*) ) {
        fprintf(fp, "HTTP_USE_SSL=%s\n", USE_SSL[http_use_ssl]);
      }

      fprintf(fp, "HTTP_LISTEN_PORT=%d\n", httpport);
      fprintf(fp, "HTTP_LISTEN_PORT_SSL=%d\n", httpport_ssl);

      fprintf(fp, "HTTP_USE_IPv6=%d\n", ipv6_using);

      fprintf(fp, "HTTP_AUTH_METHOD=%s\n", httpauth_method == 0 ? "basic" : "digest");
      fprintf(fp, "INITIALIZED=%d\n", is_admin_password_initialized ? 1 : 0);

      fclose(fp);
    }

    dzlog_notice("%s PORT [%d][%d] https[%d]"
    , __FUNCTION__
    , httpport
    , current_httpport
    , current_http_use_ssl);

    char *db_key = "net.http.cert";
    nf_sysdb_get_str_to_file(db_key,1,PEM_SELF_FILE_NAME);
    proxy_system("/bin/sh /NFDVR/webra/sbin/httpd.sh restart", 1, 3);

    webra_server_is_started = TRUE;

    return TRUE;
  } else {
    if ( current_httpport != httpport
      || current_httpport_ssl != httpport_ssl
      || current_http_use_ssl != http_use_ssl
      || current_httpauth_method != httpauth_method
      || current_ipv6_using != ipv6_using
      || current_is_admin_password_initialized != is_admin_password_initialized
      || https_cert_changed  
      || current_nac_use != nac_use
      || current_nac_eap_type != nac_eap_type
      || current_nac_eapol_ver != nac_eapol_ver
      || strcmp(current_nac_id, nac_id)
      || strcmp(current_nac_pw, nac_pw)
      || strcmp(current_nac_anonymous, nac_anonymous)
      || strcmp(current_nac_inner_auth, nac_inner_auth)
      || strcmp(current_nac_prikey_pw, nac_prikey_pw)
      || is_uploaded_nac_cert_file == TRUE
      || is_deleted_nac_cert_file == TRUE) {

        dzlog_notice("%s PORT [%d][%d]|[%d][%d] https[%d][%d] auth[%d][%d] cert_changed[%d]"
        , __FUNCTION__
        ,httpport
        ,  current_httpport
        , httpport_ssl
        ,  current_httpport_ssl
        , http_use_ssl
        , current_http_use_ssl
        , httpauth_method
        , current_httpauth_method
        , https_cert_changed);

        webra_api_network_set_nac_upload_status(FALSE);
        webra_api_network_set_nac_delete_status(FALSE);

        current_httpport = httpport;
        current_httpport_ssl = httpport_ssl;
        current_http_use_ssl = http_use_ssl;
        current_httpauth_method = httpauth_method;
        current_ipv6_using = ipv6_using;
        current_is_admin_password_initialized = is_admin_password_initialized;

        current_nac_use = nac_use;
        current_nac_eap_type = nac_eap_type;
        current_nac_eapol_ver = nac_eapol_ver;
        snprintf(current_nac_id, sizeof(current_nac_id), nac_id);
        snprintf(current_nac_pw, sizeof(current_nac_pw), nac_pw);
        snprintf(current_nac_anonymous, sizeof(current_nac_anonymous), nac_anonymous);
        snprintf(current_nac_inner_auth, sizeof(current_nac_inner_auth), nac_inner_auth);
        snprintf(current_nac_prikey_pw, sizeof(current_nac_prikey_pw), nac_prikey_pw);

        if( https_cert != NULL ) {
          strncpy(current_https_cert, https_cert, 8096);
        }

        fp = fopen(HTTPSRV_FILE, "w");

        if( fp != NULL ) {
          if( http_use_ssl < sizeof(USE_SSL) / sizeof(char*) ) {
            fprintf(fp, "HTTP_USE_SSL=%s\n", USE_SSL[http_use_ssl]);
          }

          fprintf(fp, "HTTP_USE_IPv6=%d\n", ipv6_using);

          fprintf(fp, "HTTP_LISTEN_PORT=%d\n", httpport);
          fprintf(fp, "HTTP_LISTEN_PORT_SSL=%d\n", httpport_ssl);

          fprintf(fp, "HTTP_AUTH_METHOD=%s\n", httpauth_method == 0 ? "basic" : "digest");
          fprintf(fp, "INITIALIZED=%d\n", is_admin_password_initialized ? 1 : 0);

          fclose(fp);
        }

        dzlog_notice("%s PORT [%d][%d] https[%d]"
        , __FUNCTION__
        , httpport
        , current_httpport
        , current_http_use_ssl);

        return TRUE;
      }

    return FALSE;
  }


  return FALSE;
}

  gint
webra_host_server_start(void)
{
  __FUNC_IN__
  _webra_host_server_init();
  if( _webra_host_server_is_need_to_restart()) {
#if 1 // TODO
    char *db_key = "net.http.cert";
    nf_sysdb_get_str_to_file(db_key,1,PEM_SELF_FILE_NAME);
#endif

    proxy_system("/bin/sh /NFDVR/webra/sbin/httpd.sh start", 1, 3);
  }

  return 0;
}

  gint
webra_host_server_stop(void)
{
  __FUNC_IN__
  gint ret;
  gchar system_cmd[256];

  memset(system_cmd, 0x00, sizeof(system_cmd));
  snprintf(system_cmd, sizeof(system_cmd), "%s stop", _WEBRA_HOST_SERVER_HTTPD_EXEC);
  ret = proxy_system(system_cmd, 1, 3);

  webra_server_is_started = FALSE;
  zlog_error(webra_log_get_host_zc(),"*** WEB SERVER STOP ***\n");
  return ret;
}

  gint
webra_host_server_restart(void)
{
  __FUNC_IN__
  if( _webra_host_server_is_need_to_restart()) {
    char *db_key = "net.http.cert";
    gchar *https_cert;

#if 0
    https_cert = nf_sysdb_get_str_nocopy(db_key);

    if( https_cert != NULL ) {
#if 1 // TODO
      nf_sysdb_get_str_to_file(db_key,1,PEM_SELF_FILE_NAME);
#endif
    }
#endif

    proxy_system("/bin/sh /NFDVR/webra/sbin/httpd.sh reload", 1, 3);
    webra_conf_reload();

#ifdef ENABLE_ONVIF_DEVICE
	/*********** start_onvif ***********/
	onvif_restart();
	/*********** end_onvif ***********/
#endif
  }

  return 0;
}

  gint
webra_host_server_htpasswd_generator(void) {
    FILE *fp_nginx;
    int i;
    gchar *usrid, *passwd;
    guint usrcnt, httpauth_method;
    usrcnt = webra_db_get_uint("usr.UCNT");

    if ( (fp_nginx = fopen(_NGINXauthFilePath, "w")) == NULL )
    {
      g_warning("%s file open error", __FUNCTION__);
      return -1;
    }

    for (i=0; i < usrcnt; i++) {
      gchar  buff[BUFF_SIZE];
      FILE *popen_fp;
      gchar *str = NULL;
      GString * cmd = g_string_new(NULL);
      usrid = webra_db_get_string("usr.U%d.name", i);
      passwd = webra_db_get_string("usr.U%d.pass", i);
      httpauth_method = nf_sysdb_get_uint("net.proto.httpauth_method");

      memset(buff, 0x00, sizeof(buff));

      if( httpauth_method == 0  ) { // BASIC
        g_string_append(cmd, "openssl passwd -apr1 ");
        g_string_append(cmd, passwd);
        str = g_string_free(cmd, FALSE);

        popen_fp = popen(str, "r");
        if ( NULL == popen_fp)
        {
          perror( "popen() fail");
          fclose(fp_nginx);
          return FALSE;
        }

        while( fgets( buff, BUFF_SIZE, popen_fp) ){
          dzlog_notice( "id : %s\npass : %s\n", usrid, buff);
        }

        //webra for nginx
        fprintf(fp_nginx, "%s:%s", usrid, buff);

        pclose(popen_fp);

      } else if( httpauth_method == 1 ) { // DIGEST Realm is Fixed
        const gchar *realm = "WEB Remote Viewer";
        g_string_printf(cmd, "/NFDVR/webra/sbin/htdigest.sh \'%s\' \'%s\' \'%s\'",
            usrid, realm, passwd);
        str = g_string_free(cmd, FALSE);

        popen_fp = popen(str, "r");
        if ( NULL == popen_fp)
        {
          perror( "popen() fail");
          fclose(fp_nginx);
          return FALSE;
        }

        while( fgets( buff, BUFF_SIZE, popen_fp) ){
          dzlog_notice( "id : %s\ndgt : %s\n", usrid, buff);
        }

        //webra for nginx
        fprintf(fp_nginx, "%s", buff);

        pclose(popen_fp);
      }
      if(str != NULL){
        g_free(str);
      }
    }

    fclose(fp_nginx);


  return 0;
}

static gboolean _login_unlock(void* data) {
  webra_is_login_locked = FALSE;
  g_message("[WebRA] Login lock time is expired. Login unlocked.");
  return FALSE;
}

  static void
_webra_net_login_fail_callback(NF_NOTIFY_INFO *pinfo, gpointer data) {
  g_return_if_fail(pinfo != NULL);

  if((gint)pinfo->d.params[0] == 1) {
    webra_is_login_locked = TRUE;
    g_message("[WebRA] net_login_fail notify message is arrived. Login locked.");

    // [define] LOGIN_LIMIT_TIME is 60000(1 min).
    g_timeout_add(LOGIN_LIMIT_TIME, _login_unlock, 0);
  }

  return;
}

  static void
_webra_host_server_init() {
  __FUNC_IN__
  gulong cb_handle = 0;

  current_httpport       = 0;
  current_httpport_ssl       = 0;
  current_http_use_ssl       = 0;
  current_httpauth_method = 0;

  // if login fail event is occured, login lock flag will be change to TRUE.
  // Login lock operation is in webra_api_session.
  // definition of login lock flag is in webra_host.h.
  webra_is_login_locked = FALSE;

  cb_handle = nf_notify_connect_cb( "net_login_fail", _webra_net_login_fail_callback, NULL);

  memset(current_https_cert, 0, sizeof(current_https_cert));
}

////////////////////////////////////////////////////////////////////////////////
