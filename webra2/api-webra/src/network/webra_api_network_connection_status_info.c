#include "webra_host.h"
#include "webra_host_api.h"

#include "webra_host_scm.h"
#include "../../../../src/service/nf_rtsp_over_ws.h"

#define NETWORK_CONNECTION_IMAGE_SIZE 1024*512*2 // base64 encoded

static guint last_finded_index = 0;


static time_t latest_request_time = 0;

WEBRA_HOST_RETURN_CODE
webra_api_network_rtsp_over_ws_check_and_reset_func(){
  time_t call_time = time(NULL);
  if( latest_request_time == 0 || call_time - latest_request_time > 10 ){
    nf_row_state_check_and_reset();
    latest_request_time = call_time;
  }
  return TRUE;
}

 void
_connection_screenshot_callback( int result, CMM_MESSAGE_T cmm_msg){
  
  gchar* connection_image = NULL;
  guint length = cmm_msg.param;
  
  webra_return_int("param", cmm_msg.param);
  g_message("[%s][%d] __ length __ [%d]", __FUNCTION__, __LINE__, length);
  if( result != FALSE ){
    last_finded_index = result;

    if( length == 0 ){
      webra_return_string("type", "ERROR");
      webra_return_string("data/error_code", "1");  

    }else if( ( length * 4 / 3 ) > NETWORK_CONNECTION_IMAGE_SIZE ){
      webra_return_string("type", "ERROR");
      webra_return_string("data/error_code", "2");

    }else if( length > 0 ){
      connection_image = malloc(NETWORK_CONNECTION_IMAGE_SIZE);
      memset(connection_image, 0x00, NETWORK_CONNECTION_IMAGE_SIZE);

      base64_encode(cmm_msg.data, length, connection_image);
      
      webra_return_string("type", "IMAGE");
      webra_return_string("data", connection_image);

      free(connection_image);
    }
  }else{
    webra_return_string("type", "ERROR");
    webra_return_string("data/error_code", "1");
  }

  g_message("[%s][%d] __ out __ ", __FUNCTION__, __LINE__);

}

  WEBRA_HOST_RETURN_CODE
webra_api_network_connection_status_info_func()
{
  gint ret = TRUE;
  g_message("[%s][%d] __ in __ ", __FUNCTION__, __LINE__);
  scm_req_netkwork_map_capture_auto(IRET_CAPTURE_NETWORK_MAP_SCREEN);
  // testOutput();

  wait_for_target_scm(5, IRET_CAPTURE_NETWORK_MAP_SCREEN, last_finded_index,_connection_screenshot_callback);

  g_message("[%s][%d] __ out __ ", __FUNCTION__, __LINE__);

  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_network_connection_status_info_refresh_func()
{
  gint ret = TRUE;
  int idx = 0;

  g_message("[%s][%d] __ in __ ", __FUNCTION__, __LINE__);
  scm_req_netkwork_map_capture_manual(IRET_CAPTURE_NETWORK_MAP_SCREEN);
  // testOutput();
  idx = wait_for_target_scm(5, IRET_CAPTURE_NETWORK_MAP_SCREEN, last_finded_index,_connection_screenshot_callback);

  g_message("[%s][%d] __ out __ ", __FUNCTION__, __LINE__);

  return ret;
}






///////////////////////

void testOutput() {
  gchar base64_img_data[MAX_DATA_SIZE] = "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";

  webra_return_string("status_image", base64_img_data);
}
