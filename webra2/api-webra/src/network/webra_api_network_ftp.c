#include "webra_host.h"
#include "webra_host_api.h"
#include "scm.h"

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_network_ftp_connection_test()
{
__FUNC_IN__;
  FTP_INFO_T req_info;

  memset(&req_info, 0x00, sizeof(FTP_INFO_T));

  g_snprintf(req_info.server, sizeof(req_info.server), "%s", webra_param_string("host"));
  req_info.port = webra_param_int("port");
  g_snprintf(req_info.user, sizeof(req_info.user), "%s", webra_param_string("username"));
  
  const gchar *val;
  val = webra_param_string("passwd");
  if (val)
      g_strlcpy(req_info.passwd, val, sizeof(req_info.passwd));
  else
      return FALSE;

  scm_req_test_ftp(&req_info, IRET_SCM_TST_FTP);

  webra_return_string("result", "success");
  webra_return_string("scmmsg", "IRET_SCM_TST_FTP");

__FUNC_OUT__;
  return TRUE;
}
