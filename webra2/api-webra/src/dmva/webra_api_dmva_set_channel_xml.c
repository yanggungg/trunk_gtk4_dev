#include "webra_host.h"
#include "webra_host_api.h"
#include "ivca_def.h"

#define MAX_QUEUE_SIZE ((1024*64) * 2) * 4

  WEBRA_HOST_RETURN_CODE
webra_api_dmva_set_channel_xml_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  gchar data[MAX_QUEUE_SIZE];
  char filepath[50];
  int filelength = 0;
  

  int ch = webra_param_int("ch");
  char *text = webra_param_string("xml");

  snprintf(filepath, sizeof(filepath), "/tmp/vca_%d", ch);
  filelength = strlen(text);

  FILE *fp;
  fp = fopen(filepath,"w");

  fprintf(fp,"%s",text);
  fclose(fp);

  if (filelength < 100) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }
  
  nf_ipcam_va_config_xml_import(filepath, ch);

  return ret;
}