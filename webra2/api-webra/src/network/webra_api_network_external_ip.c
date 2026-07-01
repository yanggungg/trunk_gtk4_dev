#include "webra_host.h"
#include "webra_host_api.h"

#include "webra_host_scm.h"
#include "scm.h"

  WEBRA_HOST_RETURN_CODE
webra_api_network_external_ip_func()
{
  gint ret = TRUE;

  // respons msg -> scm msg callback (INFY_DISP_WAN_IP)
  scm_req_wan_ip(INFY_DISP_WAN_IP);
  return ret;
}