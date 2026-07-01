#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_common.h"

  WEBRA_HOST_RETURN_CODE
webra_api_device_get_sensor_notify_func()
{
  gint ret = TRUE;

  guint nvr_sensor = nf_notify_get_param0("sensor");
  guint cam_sensor = nf_notify_get_param1("sensor");

  webra_return_uint("nvr_sensor", nvr_sensor);
  webra_return_uint("cam_sensor", cam_sensor);

  return ret;
}