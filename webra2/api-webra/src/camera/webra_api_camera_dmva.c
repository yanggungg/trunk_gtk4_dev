#include "webra_host.h"
#include "webra_host_api.h"
#include "ivca_def.h"
#include "nf_api_dlva.h"

#define MAX_QUEUE_SIZE ((1024*64) * 2) * 4


  WEBRA_HOST_RETURN_CODE
webra_api_dmva_get_all_channel_xml_func(){
  gint ch = 0;
  gint ret = TRUE;
  gchar data[MAX_QUEUE_SIZE];

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    memset(data, 0x00, sizeof(MAX_QUEUE_SIZE));
    nf_ipcam_va_config_xml_export(data, ch);
    webra_return_string("%d/xml", data, ch);
  }

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_dmva_get_xml_func()
{
  gint ret = TRUE;
  gchar data[MAX_QUEUE_SIZE];
  
  int ch = webra_param_int("ch");

  nf_ipcam_va_config_xml_export(data, ch);

  webra_return_string("xml", data);
  webra_return_int("ch", ch);

  return ret;
}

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

  WEBRA_HOST_RETURN_CODE
webra_api_dmva_reset_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  int ch = webra_param_int("ch");

  nf_ipcam_set_va_reset(ch,NULL,NULL,NULL);
  
  return ret;
}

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

  WEBRA_HOST_RETURN_CODE
webra_api_aibox_connect_func() 
{
    int ch = 0;
    unsigned int ip_aibox = 0;

    ch = webra_param_int("ch");
    ip_aibox = nf_api_aibox_search(0/*timeout*/);

    if(ip_aibox) { // Success
        webra_return_boolean("result", TRUE);
    } else { // Failed
        webra_return_boolean("result", FALSE);
    }

    return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_aibox_ip_setup_func()
{
    return WEBRA_HOST_RETURN_SUCCESS;
}