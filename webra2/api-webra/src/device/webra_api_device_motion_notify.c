#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_common.h"

  WEBRA_HOST_RETURN_CODE
webra_api_device_get_motion_notify_func()
{
  gint ret = TRUE;

  guint motion = nf_notify_get_param0("motion");
  webra_return_uint("motion", motion);

  return ret;
}