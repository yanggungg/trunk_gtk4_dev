#include "webra_host.h"
#include "webra_host_api.h"
#include "iux_msg.h"
#include "scm.h"
#include <unistd.h>

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_network_security_ipfilter_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  nf_netif_ipfilter_init();

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_network_install_certification_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  gint result = 0;
  gchar *type = NULL;
  gchar *pass = NULL;
  gchar path[2][512] = {0,};

  type = webra_param_string("type");
  pass = webra_param_string("pass");

  snprintf(path[0], sizeof(path[0]), "%s", "/tmp/webra-tmp/private.key");
  snprintf(path[1], sizeof(path[1]), "%s", "/tmp/webra-tmp/public.key");

  if(pass == NULL)
  {
    pass = "";
  }

  if(strcmp(type, "self") == 0)
  {
    result = scm_ssl_self_signed_install(IRET_SSL_INSTALL);
  } 
  else if(strcmp(type, "ca") == 0)
  {
    result = scm_ssl_install_certificate(path, pass ,IRET_SSL_INSTALL);
  }

  webra_return_int("result", result);

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_network_delete_certification_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  gint result = 0;

  result = scm_ssl_delete_certificate(IRET_SSL_DELETE);

  webra_return_int("result", result);

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_network_get_certification_info_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  SSL_CERT_INFO_T info;

  memset(&info, 0x00, sizeof(info));

  scm_ssl_get_cert_info(&info);

  webra_return_string("issuer", info.issuer);
  webra_return_string("subject", info.subject);
  webra_return_string("from", info.from);
  webra_return_string("to", info.to);

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_network_check_private_key_pass_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  gint result = 0;
  gchar *path = "/tmp/webra-tmp/private.key";

  result = scm_check_private_key_pass(path);

  webra_return_int("result", result);

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_network_delete_key_file_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  proxy_system("/bin/rm -f /tmp/webra-tmp/private.key");
  proxy_system("/bin/rm -f /tmp/webra-tmp/public.key");

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_network_set_nac_func()
{
  guint ret = WEBRA_HOST_RETURN_SUCCESS;
  gint result = 0, apply_result = 0;
  guint ori_use = 0, ori_eap_type = 0, ori_eapol_ver = 0;
  gchar ori_id[64] = {0,}, ori_pw[128] = {0,}, ori_anonymous[128] = {0,}, 
        ori_inner_auth[128] = {0,}, ori_prikey_pw[128] = {0,}; 
  guint use = 0, eap_type = 0, eapol_ver = 0;
  gchar id[64] = {0,}, pw[128] = {0,}, anonymous[128] = {0,}, 
        inner_auth[128] = {0,}, prikey_pw[128] = {0,};

  ori_use = webra_db_get_uint("net.8021x.use");
  ori_eap_type = webra_db_get_uint("net.8021x.eap_type");
  ori_eapol_ver = webra_db_get_uint("net.8021x.eapol_ver");
  snprintf(ori_id, sizeof(ori_id), "%s", webra_db_get_string("net.8021x.id"));
  snprintf(ori_pw, sizeof(ori_pw), "%s", webra_db_get_string("net.8021x.pw"));
  snprintf(ori_anonymous, sizeof(ori_anonymous), "%s", webra_db_get_string("net.8021x.anonymous"));
  snprintf(ori_inner_auth, sizeof(ori_inner_auth), "%s", webra_db_get_string("net.8021x.inner_auth"));
  snprintf(ori_prikey_pw, sizeof(ori_prikey_pw), "%s", webra_db_get_string("net.8021x.prikey_pw"));

  use = webra_param_uint("use");
  eap_type = webra_param_uint("eap_type");
  eapol_ver = webra_param_uint("eapol_ver");
  snprintf(id, sizeof(id), "%s", webra_param_string("id"));
  snprintf(pw, sizeof(pw), "%s", webra_param_string("pw"));
  snprintf(anonymous, sizeof(anonymous), "%s", webra_param_string("anonymous"));
  snprintf(inner_auth, sizeof(inner_auth), "%s", webra_param_string("inner_auth"));
  snprintf(prikey_pw, sizeof(prikey_pw), "%s", webra_param_string("prikey_pw"));

  // g_message("use = %d, eap_type = %d, eapol_ver = %d, id = %s, pw = %s, anonymous = %s, inner_auth = %s, prikey_pw = %s", 
  //           use, eap_type, eapol_ver, id, pw, anonymous, inner_auth, prikey_pw);

  webra_db_set_uint("net.8021x.use", use);
  webra_db_set_uint("net.8021x.eap_type", eap_type);
  webra_db_set_uint("net.8021x.eapol_ver", eapol_ver);
  webra_db_set_string("net.8021x.id", id);
  webra_db_set_string("net.8021x.pw", pw);
  webra_db_set_string("net.8021x.anonymous", anonymous);
  webra_db_set_string("net.8021x.inner_auth", inner_auth);
  webra_db_set_string("net.8021x.prikey_pw", prikey_pw);

  if(ori_use != use || ori_eap_type != eap_type || ori_eapol_ver != eapol_ver ||
     strcmp(ori_id, id) != 0 || strcmp(ori_pw, pw) != 0 || 
     strcmp(ori_anonymous, anonymous) != 0 || strcmp(ori_inner_auth, inner_auth) != 0 ||
     strcmp(ori_prikey_pw, prikey_pw) != 0)
  {
    result = 1;
  }

  if(webra_api_network_check_nac_upload_file())
  {
    webra_api_network_set_nac_upload_status(TRUE);
    result = 1;
  }

  if(webra_api_network_check_nac_delete_file())
  {
    webra_api_network_set_nac_delete_status(TRUE);
    result = 1;
  }

  apply_result = scm_8021x_apply_cert();

  if(result == 1)
  {
    scm_apply_netinfo_by_db(IRET_SCM_APPLY_NETINFO);
  }

  webra_return_int("result", result);

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_network_cancel_nac_certification_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  gint result = 0;

  result = scm_8021x_cancel_cert();

  webra_return_int("result", result);

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_network_delete_nac_certification_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  gint result = 0;
  gint type = 0;

  type = webra_param_uint("type");

  result = scm_8021x_delete_cert(type);

  webra_return_int("result", result);

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_network_get_nac_certification_list_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  gchar filename[256];
  guint i, length = 0;

  for (i = 0; i < CERT_TYPE_CNT; i++)
    {
      length = scm_8021x_get_cert_filename(i, filename, sizeof(filename));

      if (length > 0) {
        webra_return_string("%d/filename", filename, i);
      }
      else {
        webra_return_string("%d/filename", "", i);
      }
    }

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_network_get_nac_certification_info_func()
{
  SSL_CERT_INFO_T info;
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  gint result = 0;
  guint cert_type = 0;

  memset(&info, 0x00, sizeof(info));

  cert_type = webra_param_uint("type");
  result = scm_8021x_get_cert_info(cert_type, &info);

  webra_return_string("issuer", info.issuer);
  webra_return_string("subject", info.subject);
  webra_return_string("from", info.from);
  webra_return_string("to", info.to);
  webra_return_int("result", result);

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
gint
webra_api_network_check_nac_upload_file()
{
  gint result = 0;
  gchar *path = "/NFDVR/data/IPKI/tmp_nac";

  if( access( path, F_OK ) != -1 ) {
    // file exists
    result = 1;
  }

  return result;
}

////////////////////////////////////////////////////////////////////////////////
gint
webra_api_network_check_nac_delete_file()
{
  gint result = 0;
  gchar *path = "/NFDVR/data/IPKI/backup_nac";

  if( access( path, F_OK ) != -1 ) {
    // file exists
    result = 1;
  }

  return result;
}