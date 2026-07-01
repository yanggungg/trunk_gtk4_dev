#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_common.h"

  WEBRA_HOST_RETURN_CODE
webra_api_device_get_model_info_func()
{
  gint ret = TRUE;
  gint board_type=0;

  //get board type from nf-api.
  //this api is added from IPX-M4 Model.
#if defined(WEB_MODEL_M4)
  board_type=nf_sysman_get_pba_type();
#endif

  webra_return_string("name", WEBRA_FEATURE_MODEL_STRING);
  webra_return_string("activex_name", WEBRA_FEATURE_ACTIVEX_MODEL_STRING);

#if defined(WEB_MODEL_M4)
  if(board_type==NF_SYSMAN_PBA_TYPE_A) {
    webra_return_string("board_type", "A");
  } else {
    webra_return_string("board_type", "B");
  }
#elif defined(_IPX_0824P4E) || defined(_IPX_1648P4E)

  webra_return_string("board_type", "A");

#else

  webra_return_string("board_type", "B");

#endif

  //NVR, Camera, DVR 구분.
  webra_return_int("device_type", WEBRA_FEATURE_PRODUCT);

  return ret;
}
