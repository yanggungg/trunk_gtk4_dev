#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_common.h"
#include "nf_api_dlva.h"

// cf) https://qts.itxm2m.com:9443/pages/viewpage.action?pageId=27707541


#define DERECTION 1
static void
_make_aibox_trouble_notify_string( int idx, char input , char *result){
  if( DERECTION == 1 ){
    result[idx] = input;
  }
  else{
    result[(WEBRA_MAX_CHANNEL-1) - idx] = input;
  }
}

void
set_aibox_trouble_status_str(char *result){
  guint status = 0 ,input = 0,  i = 0;

  for(i = 0; i < WEBRA_MAX_CHANNEL; i++ ){
    status = nf_api_get_aibox_connection_status(i);

    switch( status ){
      case NF_AIBOX_CONFIG_OFF :
        input = '0';
        break;
      case NF_AIBOX_CONFIG_ON :  
        input = '1';
        break;
      case NF_AIBOX_CONNECTING : 
        input = '2';
        break;
      case NF_AIBOX_CONN_SUCCESS :
        input = '3';
        break;
      case NF_AIBOX_CONN_FAILED : 
        input = '4';
        break;
      case NF_AIBOX_STREAM_CONN_FAILED :
        input = '5';
        break;
    }

    _make_aibox_trouble_notify_string( i, input, result );
  }
}


  WEBRA_HOST_RETURN_CODE
webra_api_device_get_aibox_trouble_func()
{
  gint ret = TRUE;
  guint status = 0 ;
  char result[WEBRA_MAX_CHANNEL+1] = {0,};

  set_aibox_trouble_status_str(result);

  webra_return_string("aibox_trouble", result);

  return ret;
}