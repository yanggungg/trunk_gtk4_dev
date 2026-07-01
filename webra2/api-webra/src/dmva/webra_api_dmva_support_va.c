#include "webra_host.h"
#include "webra_host_api.h"

  WEBRA_HOST_RETURN_CODE
webra_api_dmva_support_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  int ch = 0;
  uint status;
  
  for( ch = 0 ;ch < WEBRA_FEATURE_CH ; ch++ ) {
    status = nf_ipcam_is_support_va(ch);
    webra_return_uint("%d/sup_va", status, ch);
  }
  
  return ret;
}