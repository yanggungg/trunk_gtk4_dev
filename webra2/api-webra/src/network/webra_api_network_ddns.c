#include "webra_host.h"
#include "webra_host_api.h"

#include "webra_host_scm.h"
#include "nf_network.h"
#include "scm.h"
#include "var.h"

  WEBRA_HOST_RETURN_CODE
webra_api_network_ddns_get_server_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  DDNS_CFG_T server_info;

  gint server_cnt = var_get_ddns_cnt();
  gint i = 0;

  webra_return_int("count",server_cnt);

  for ( i = 0 ; i < server_cnt ; i++ ) {
    var_get_ddns_cfg(&server_info, i);
    webra_return_string("server_%d/server",server_info.server, i);
    webra_return_int("server_%d/on_id",server_info.on_id, i);
    webra_return_int("server_%d/on_pwd",server_info.on_pwd, i);
    webra_return_int("server_%d/on_nvr",server_info.on_nvr, i);
    webra_return_int("server_%d/on_mac",server_info.on_mac, i);
    webra_return_int("server_%d/on_status",server_info.on_status, i);

    // 이거 왜이런지 모르겠음...
    // 일단 급하니 이리 처리함.
    // var_get_ddns_cfg 들어갔다 나오면 ret 이 false 로 바뀜.
    //ret = WEBRA_HOST_RETURN_SUCCESS;
  }

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_network_ddns_reg_test_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  DDNS_INFO_T ddns_info;

  memset(&ddns_info, 0x0, sizeof(DDNS_INFO_T));

  strncpy(ddns_info.server, webra_param_string("ddnssvr"), sizeof(ddns_info.server));
  strncpy(ddns_info.hostname, webra_param_string("hostname"), sizeof(ddns_info.hostname));
  strncpy(ddns_info.id, webra_param_string("username"), sizeof(ddns_info.id));
  strncpy(ddns_info.pwd, webra_param_string("passwd"), sizeof(ddns_info.pwd));

  scm_register_ddns_with_info(&ddns_info, IRET_SCM_REG_DDNS);


  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_network_ddns_connection_test_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  DDNS_INFO_T ddns_info;

  memset(&ddns_info, 0x0, sizeof(DDNS_INFO_T));

  strncpy(ddns_info.server, webra_param_string("ddnssvr"), sizeof(ddns_info.server));
  strncpy(ddns_info.hostname, webra_param_string("hostname"), sizeof(ddns_info.hostname));
  strncpy(ddns_info.id, webra_param_string("username"), sizeof(ddns_info.id));
  strncpy(ddns_info.pwd, webra_param_string("passwd"), sizeof(ddns_info.pwd));

  scm_test_ddns_with_info(&ddns_info, IRET_SCM_TST_DDNS);

  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_network_ddns_reg_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  scm_register_ddns(IRET_SCM_REG_DDNS);

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_network_unimo_manual_reg_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  gchar unimo_server[64];
  guint unimo_port;
  gboolean unimo_checker;
  gint unimo_checker_status;

  strncpy(unimo_server,  webra_param_string("unimo_server"), sizeof(unimo_server));
  unimo_port     = webra_param_uint("unimo_port");
  unimo_checker = nf_ddns_register_unimo_checker(unimo_server,unimo_port);
  unimo_checker_status = nf_ddns_get_unimo_checker_status();
  g_message("%s %d unimo_server : %s", __FUNCTION__, __LINE__, unimo_server);
  g_message("%s %d unimo_port : %d", __FUNCTION__, __LINE__, unimo_port);
  g_message("%s %d unimo_checker : %d", __FUNCTION__, __LINE__, unimo_checker);
  g_message("%s %d unimo_checker_status : %d", __FUNCTION__, __LINE__, unimo_checker_status);

  webra_return_boolean("unimo_checker", unimo_checker);
  webra_return_uint("unimo_checker_status", unimo_checker_status);


  return ret;
}
