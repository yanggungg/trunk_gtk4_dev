#include "webra_host.h"
#include "webra_host_api.h"

  WEBRA_HOST_RETURN_CODE
webra_api_record_panic_func()
{
  gint ret = TRUE;

  scm_toggle_panic_record();
  gint result = scm_get_panic_record();
  webra_return_int("result", result);

  return ret;
}