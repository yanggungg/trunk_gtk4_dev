#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_common.h"

  WEBRA_HOST_RETURN_CODE
webra_api_device_get_sensor_info_func()
{
  gint ret = TRUE;

#if defined(_IPX_0412M4) || defined(_IPX_0824M4) || defined(_IPX_1648M4) \
|| defined(_IPX_0412M4E) || defined(_IPX_0824M4E) || defined(_IPX_1648M4E)
  gint board_type = 0;
  board_type = nf_sysman_get_pba_type();

  // g_message("%s %d FOR DEBUG... BOARD TYPE IS %d(0: A 1: B)", __FUNCTION__, __LINE__);

  if(board_type == NF_SYSMAN_PBA_TYPE_A) {
    webra_return_int("SENSOR_LO16", WEBRA_FEATURE_SENSOR_LO16_A);
    webra_return_int("SENSOR", WEBRA_FEATURE_SENSOR_A);
    webra_return_int("ALARM_LO16", WEBRA_FEATURE_ALARM_LO16_A);
    webra_return_int("ALARM", WEBRA_FEATURE_ALARM_A);
    webra_return_int("SENSOR_DVR", WEBRA_FEATURE_SENSOR_DVR_A);
    webra_return_int("ALARM_DVR", WEBRA_FEATURE_ALARM_DVR_A);
  } else {
    webra_return_int("SENSOR_LO16", WEBRA_FEATURE_SENSOR_LO16_B);
    webra_return_int("SENSOR", WEBRA_FEATURE_SENSOR_B);
    webra_return_int("ALARM_LO16", WEBRA_FEATURE_ALARM_LO16_B);
    webra_return_int("ALARM", WEBRA_FEATURE_ALARM_B);
    webra_return_int("SENSOR_DVR", WEBRA_FEATURE_SENSOR_DVR_B);
    webra_return_int("ALARM_DVR", WEBRA_FEATURE_ALARM_DVR_B);
  }

  webra_return_int("SENSOR_HI16", WEBRA_FEATURE_SENSOR_HI16);
  webra_return_int("ALARM_LO16_D", WEBRA_FEATURE_ALARM_LO16_DIGITAL);
  webra_return_int("ALARM_HI16", WEBRA_FEATURE_ALARM_HI16);
  webra_return_int("SENSOR_CAM", WEBRA_FEATURE_SENSOR_CAM);
  webra_return_int("ALARM_CAM", WEBRA_FEATURE_ALARM_CAM);
#else
  
  webra_return_int("SENSOR_LO16", WEBRA_FEATURE_SENSOR_LO16);
  webra_return_int("SENSOR_HI16", WEBRA_FEATURE_SENSOR_HI16);
  webra_return_int("SENSOR", WEBRA_FEATURE_SENSOR);
  webra_return_int("ALARM_LO16_D", WEBRA_FEATURE_ALARM_LO16_DIGITAL);
  webra_return_int("ALARM_LO16", WEBRA_FEATURE_ALARM_LO16);
  webra_return_int("ALARM_HI16", WEBRA_FEATURE_ALARM_HI16);
  webra_return_int("ALARM", WEBRA_FEATURE_ALARM);
  webra_return_int("SENSOR_DVR", WEBRA_FEATURE_SENSOR_DVR);
  webra_return_int("SENSOR_CAM", WEBRA_FEATURE_SENSOR_CAM);
  webra_return_int("ALARM_DVR", WEBRA_FEATURE_ALARM_DVR);
  webra_return_int("ALARM_CAM", WEBRA_FEATURE_ALARM_CAM);
#endif
  return ret;
}
