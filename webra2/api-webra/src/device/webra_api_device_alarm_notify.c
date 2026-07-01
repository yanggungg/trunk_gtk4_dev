#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_common.h"

  WEBRA_HOST_RETURN_CODE
webra_api_device_get_alarm_notify_func()
{
  gint ret = TRUE;

  guint nvr_alarm = nf_notify_get_param0("alarm");
  guint cam_alarm = nf_notify_get_param1("alarm");

  webra_return_uint("nvr_alarm", nvr_alarm);
  webra_return_uint("cam_alarm", cam_alarm);

  guint sys_fan0 = nf_notify_get_param0("sys_fan");
  webra_return_int("sys_fan0", sys_fan0);

  return ret;
}