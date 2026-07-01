#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_api_disk.h"

  WEBRA_HOST_RETURN_CODE
webra_api_storage_disk_usage_func()
{
  gint ret = TRUE;

  gint usage = nf_notify_get_param0("disk_usage");
  webra_return_int("disk_usage", usage);
  return ret;
}