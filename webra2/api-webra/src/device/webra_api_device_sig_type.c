#include "webra_host.h"
#include "webra_host_api.h"

  WEBRA_HOST_RETURN_CODE
webra_api_device_sig_type_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  guint vstype;
  nf_sig_type_get(&vstype);
  if (vstype)
  {
    webra_return_string("videotype", "PAL");
  }
  else
  {
    webra_return_string("videotype", "NTSC");
  }
  return ret;
}