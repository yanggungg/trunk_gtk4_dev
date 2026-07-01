#include "webra_host.h"
#include "webra_host_api.h"

  WEBRA_HOST_RETURN_CODE
webra_api_dmva_reset_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  int ch = webra_param_int("ch");

  nf_ipcam_set_va_reset(ch,NULL,NULL,NULL);
  
  return ret;
}