#include "webra_host.h"
#include "webra_host_api.h"
#include "ivca_def.h"

#define MAX_QUEUE_SIZE ((1024*64) * 2) * 4

  WEBRA_HOST_RETURN_CODE
webra_api_dmva_get_channel_xml_func()
{
  gint ret = TRUE;
  gchar data[MAX_QUEUE_SIZE];
  
  int ch = webra_param_int("ch");

  nf_ipcam_va_config_xml_export(data, ch);

  webra_return_string("xml", data);
  webra_return_int("ch", ch);

  return ret;
}