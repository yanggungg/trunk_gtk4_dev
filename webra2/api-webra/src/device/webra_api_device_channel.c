#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_common.h"

  WEBRA_HOST_RETURN_CODE
webra_api_device_max_channel_func()
{
  gint ret = TRUE;

  webra_return_int("max_channel", WEBRA_MAX_CHANNEL);

  return ret;
}