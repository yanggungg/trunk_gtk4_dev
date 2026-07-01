#include "webra_host.h"
#include "webra_host_api.h"

#include "webra_host_scm.h"
#include "scm.h"

  WEBRA_HOST_RETURN_CODE
webra_api_network_ddns_status_func()
{
  gint ret = TRUE;

  // respons msg -> scm msg callback (INFY_DDNS_NOTIFY)
  // scm_req_ddns_status(INFY_DDNS_NOTIFY);
  scm_req_ddns_status_data();
  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_network_unimo_checker_status_func()
{
  gint ret = TRUE;
  gint unimo_checker_status;
  unimo_checker_status = nf_ddns_get_unimo_checker_status();
  webra_return_uint("unimo_checker_status", unimo_checker_status);
  g_message("%s %d unimo_checker_status : %d", __FUNCTION__, __LINE__, unimo_checker_status);
  return ret;
}
