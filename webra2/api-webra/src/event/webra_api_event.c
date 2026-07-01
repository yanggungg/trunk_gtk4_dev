#include "webra_host.h"
#include "webra_host_api.h"

#include "scm.h"

////////////////////////////////////////////////////////////////////////////////

//   WEBRA_HOST_RETURN_CODE
// webra_api_event_get_analysis_func()
// {
//   for(index_ch=0; index_ch<WEBRA_FEATURE_CH; index_ch++) {
//     webra_return_uint("%d/interval", webra_db_get_uint("act.vca.V%d.interval", index_ch), index_ch);
//     webra_return_string("%d/arout", webra_db_get_string("act.vca.V%d.arout", index_ch), index_ch);
//     webra_return_boolean("%d/buzzer", webra_db_get_boolean("act.vca.V%d.buzzer", index_ch), index_ch);
//     webra_return_boolean("%d/vpopup", webra_db_get_boolean("act.vca.V%d.vpopup", index_ch), index_ch);
//     webra_return_boolean("%d/email", webra_db_get_boolean("act.vca.V%d.email", index_ch), index_ch);
//     webra_return_boolean("%d/ftp", webra_db_get_boolean("act.vca.V%d.ftp", index_ch), index_ch);
//     webra_return_boolean("%d/mobile", webra_db_get_boolean("act.vca.V%d.mobile", index_ch), index_ch);
//     webra_return_boolean("%d/mobilepush", webra_db_get_boolean("act.vca.V%d.mobilepush", index_ch), index_ch);
//     webra_return_boolean("%d/preset", webra_db_get_boolean("act.vca.V%d.preset", index_ch), index_ch);

//     webra_return_uint(webra_db_get_uint("cam.ptz.P%d.preset.PCNT", index_ch), index_ch);

//     for(index_cam=0; index_cam<16; index_cam++) {
//       webra_return_uint("%d/C%d/preset_num", webra_db_get_uint("act.vca.V%d.cam.C%d.preset_num", index_ch, index_cam), index_ch, index_cam);
//       webra_return_uint("%d/C%d/number", webra_db_get_uint("cam.ptz.P%d.preset.P%d.number", index_ch, index_cam), index_ch, index_cam);
//       webra_return_string("%d/C%d/name", webra_db_get_string("cam.ptz.P%d.preset.P%d.name", index_ch, index_cam), index_ch, index_cam);
//     }

//   }

//   return WEBRA_HOST_RETURN_SUCCESS;
// }

//   WEBRA_HOST_RETURN_CODE
// webra_api_event_set_analysis_func()
// {
//   return WEBRA_HOST_RETURN_SUCCESS;
// }

  WEBRA_HOST_RETURN_CODE
webra_api_event_get_sensor_func()
{
  guint sensor_count = 0;
  guint ptz_count = 0;
  guint preset_count = 0;
  guint i = 0;
  guint j = 0;

  sensor_count = webra_db_get_uint("act.sensor.SCNT");
  ptz_count = webra_db_get_uint("cam.ptz.PCNT");

  webra_return_uint("SCNT", sensor_count);

  for(i=0; i<sensor_count; i++){
    webra_return_string("S%d/lcamera", webra_db_get_string("act.sensor.S%d.lcamera", i), i);
    webra_return_string("S%d/arout", webra_db_get_string("act.sensor.S%d.arout", i), i);
    webra_return_boolean("S%d/buzzer", webra_db_get_boolean("act.sensor.S%d.buzzer", i), i);
    webra_return_boolean("S%d/vpopup", webra_db_get_boolean("act.sensor.S%d.vpopup", i), i);
    webra_return_boolean("S%d/opopup", webra_db_get_boolean("act.sensor.S%d.opopup", i), i);
    webra_return_boolean("S%d/email", webra_db_get_boolean("act.sensor.S%d.email", i), i);
    webra_return_boolean("S%d/ftp", webra_db_get_boolean("act.sensor.S%d.ftp", i), i);
    webra_return_boolean("S%d/mobile", webra_db_get_boolean("act.sensor.S%d.mobile", i), i);
    webra_return_boolean("S%d/mobilepush", webra_db_get_boolean("act.sensor.S%d.mobilepush", i), i);
    webra_return_string("S%d/name", webra_db_get_string("alarm.sensor.S%d.name", i), i);
    webra_return_boolean("S%d/op_type", webra_db_get_boolean("alarm.sensor.S%d.op_type", i), i);
    webra_return_boolean("S%d/preset", webra_db_get_boolean("act.sensor.S%d.preset", i), i);

    for(j = 0; j < ptz_count; j++){      
      webra_return_uint("S%d/preset_PCNT", webra_db_get_uint("cam.ptz.P%d.preset.PCNT", j), j);
      webra_return_uint("S%d/p_num/%d", webra_db_get_uint("act.sensor.S%d.cam.C%d.preset_num", i, j), i, j);
      if(i<WEBRA_FEATURE_CH && j<WEBRA_FEATURE_SENSOR_LO16) {
        webra_return_string("P%d/preset_%d_name", webra_db_get_string("cam.ptz.P%d.preset.P%d.name", i, j), i, j);
        webra_return_uint("P%d/preset_%d_num", webra_db_get_uint("cam.ptz.P%d.preset.P%d.number", i, j), i, j);
      }
    }
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_event_set_sensor_func()
{
  guint sensor_count = 0;
  guint ptz_count = 0;
  guint i = 0;
  guint j = 0;

  sensor_count = webra_db_get_uint("act.sensor.SCNT");
  ptz_count = webra_db_get_uint("cam.ptz.PCNT");

  for(i=0; i < sensor_count; i++)
  {
    if(webra_param_string("S%d/lcamera", i) != NULL) {
      webra_db_set_string("act.sensor.S%d.lcamera", webra_param_string("S%d/lcamera", i), i);
    }
    if(webra_param_string("S%d/arout", i) != NULL)
    {
      webra_db_set_string("act.sensor.S%d.arout", webra_param_string("S%d/arout", i), i);
    }
    webra_db_set_boolean("act.sensor.S%d.buzzer", webra_param_boolean("S%d/buzzer", i), i);
    webra_db_set_boolean("act.sensor.S%d.vpopup", webra_param_boolean("S%d/vpopup", i), i);
    webra_db_set_boolean("act.sensor.S%d.opopup", webra_param_boolean("S%d/opopup", i), i);
    webra_db_set_boolean("act.sensor.S%d.email", webra_param_boolean("S%d/email", i), i);
    webra_db_set_boolean("act.sensor.S%d.ftp", webra_param_boolean("S%d/ftp", i), i);
    webra_db_set_boolean("act.sensor.S%d.mobile", webra_param_boolean("S%d/mobile", i), i);
    webra_db_set_boolean("act.sensor.S%d.mobilepush", webra_param_boolean("S%d/mobilepush", i), i);
    if(webra_param_string("S%d/name", i) != NULL)
    {
      webra_db_set_string("alarm.sensor.S%d.name", webra_param_string("S%d/name", i), i);
    }
    webra_db_set_boolean("alarm.sensor.S%d.op_type", webra_param_boolean("S%d/op_type", i), i);
    webra_db_set_boolean("act.sensor.S%d.preset", webra_param_boolean("S%d/preset", i), i);

    for(j = 0; j < ptz_count; j++){
      webra_db_set_uint("act.sensor.S%d.cam.C%d.preset_num", webra_param_uint("S%d/p_num/%d", i, j), i, j);
    }
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

#define MAX_LIMIT_CHANNEL 32
WEBRA_HOST_RETURN_CODE
webra_api_event_get_arout_func()
{

  guint arout_count = WEBRA_FEATURE_ALARM_DVR + WEBRA_FEATURE_ALARM_CAM;
  guint i = 0;

  webra_return_uint("alarm_count_nvr", WEBRA_FEATURE_ALARM_DVR);
  webra_return_uint("alarm_count_cam", WEBRA_FEATURE_ALARM_CAM);

  webra_return_int("day", webra_db_get_int("act.arout.day"));
  webra_return_string("sched", webra_db_get_string("act.arout.sched"));

  for(i=0; i<WEBRA_FEATURE_ALARM_CAM; i++){
    webra_return_string("R%d/sched", webra_db_get_string("act.arout.R%d.sched", i), i);
    webra_return_string("R%d/name", webra_db_get_string("act.arout.R%d.name", i), i);
    webra_return_boolean("R%d/relay_type", webra_db_get_boolean("act.arout.R%d.relay_type", i), i);
    webra_return_boolean("R%d/op_type", webra_db_get_boolean("act.arout.R%d.op_type", i), i);
    webra_return_int("R%d/duration", webra_db_get_int("act.arout.R%d.duration", i), i);
  }

  for(i=MAX_LIMIT_CHANNEL; i< MAX_LIMIT_CHANNEL + WEBRA_FEATURE_ALARM_DVR; i++ ){
    webra_return_string("R%d/sched", webra_db_get_string("act.arout.R%d.sched", i), i);
    webra_return_string("R%d/name", webra_db_get_string("act.arout.R%d.name", i), i);
    webra_return_boolean("R%d/relay_type", webra_db_get_boolean("act.arout.R%d.relay_type", i), i);
    webra_return_boolean("R%d/op_type", webra_db_get_boolean("act.arout.R%d.op_type", i), i);
    webra_return_int("R%d/duration", webra_db_get_int("act.arout.R%d.duration", i), i);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_event_set_arout_func()
{
  guint i = 0;
  guint arout_count = WEBRA_FEATURE_ALARM_DVR+WEBRA_FEATURE_ALARM_CAM;
  gchar* tmp_sched=NULL;
  webra_db_set_int("act.arout.day", webra_param_int("day"));
  webra_db_set_string("act.arout.sched", webra_param_string("sched"));

  for(i = 0; i < arout_count; i++)
  {
    tmp_sched = NULL;
    tmp_sched = webra_param_string("R%d/sched", i);
    if(tmp_sched != NULL) {
      webra_db_set_string("act.arout.R%d.sched", tmp_sched, i);
    }

    if(webra_param_string("R%d/name", i) != NULL)
    {
      webra_db_set_string("act.arout.R%d.name", webra_param_string("R%d/name", i), i);
    }
    webra_db_set_boolean("act.arout.R%d.relay_type", webra_param_boolean("R%d/relay_type", i), i);
    webra_db_set_boolean("act.arout.R%d.op_type", webra_param_boolean("R%d/op_type", i), i);
    webra_db_set_int("act.arout.R%d.duration", webra_param_int("R%d/duration", i), i);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_event_relay_toggle_func() {
  guint channel = 0;
  channel = webra_param_uint("ch");

  nf_action_relay_webra_onoff(channel);

  return WEBRA_HOST_RETURN_SUCCESS;
} 

  WEBRA_HOST_RETURN_CODE
webra_api_event_analytics_get_func() {
  guint ch=0;
  guint index_preset=0;
  guint preset_num=0;

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    webra_return_int("%d/interval", webra_db_get_int("act.vca.V%d.interval", ch), ch);
    webra_return_string("%d/arout", webra_db_get_string("act.vca.V%d.arout", ch), ch);
    webra_return_boolean("%d/buzzer", webra_db_get_boolean("act.vca.V%d.buzzer", ch), ch);
    webra_return_boolean("%d/vpopup", webra_db_get_boolean("act.vca.V%d.vpopup", ch), ch);
    webra_return_boolean("%d/email", webra_db_get_boolean("act.vca.V%d.email", ch), ch);
    webra_return_boolean("%d/ftp", webra_db_get_boolean("act.vca.V%d.ftp", ch), ch);
    webra_return_boolean("%d/mobile", webra_db_get_boolean("act.vca.V%d.mobile", ch), ch);
    webra_return_boolean("%d/mobilepush", webra_db_get_boolean("act.vca.V%d.mobilepush", ch), ch);
    webra_return_boolean("%d/preset", webra_db_get_boolean("act.vca.V%d.preset", ch), ch);
    webra_return_boolean("%d/double_knock", webra_db_get_boolean("act.vca.V%d.doubleknock", ch), ch);
    webra_return_uint("%d/preset_count", webra_db_get_uint("cam.ptz.P%d.preset.PCNT", ch), ch);
    
    for(index_preset=0; index_preset<32; index_preset++) {
      preset_num = webra_db_get_uint("act.vca.V%d.cam.C%d.preset_num", ch, index_preset);
      webra_return_uint("%d/camera/%d/preset_num", preset_num, ch, index_preset);
      if(index_preset < 16) {
        webra_return_uint("%d/camera/%d/preset_%d_num", webra_db_get_uint("cam.ptz.P%d.preset.P%d.number", ch, index_preset), ch, index_preset, index_preset);
        webra_return_string("%d/camera/%d/preset_%d_name", webra_db_get_string("cam.ptz.P%d.preset.P%d.name", ch, index_preset), ch, index_preset, index_preset);
      }
    }

  }

  if(var_get_supported_double_knock()) {
    webra_return_boolean("support_double_knock", TRUE);
  } else {
    webra_return_boolean("support_double_knock", FALSE);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_event_analytics_set_func(){
  guint ch=0;
  guint index_preset=0;
  guint preset_num=0;

  guint param_interval=0;
  gchar param_arout[33];
  gboolean param_buzzer=FALSE;
  gboolean param_vpopup=FALSE;
  gboolean param_email=FALSE;
  gboolean param_ftp=FALSE;
  gboolean param_mobile=FALSE;
  gboolean param_mobilepush=FALSE;
  gboolean param_preset=FALSE;
  guint param_doubleknock=0;

  NfSessionManager *sessMan = nf_session_manager_getInstance();
  NfSession *sess;
  GTimeVal curr_time;

  gchar *sessid;
  gchar remote_host[128] = {0, };
  gchar remote_user[128] = {0, };
  gchar log_param[128] = {0, };

  memset(remote_host, 0x00, sizeof(remote_host));
  memset(remote_user, 0x00, sizeof(remote_user));
  memset(log_param, 0x00, sizeof(log_param));

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    memset(param_arout, 0x00, sizeof(param_arout));

    param_interval = webra_param_int("%d/interval", ch);
    snprintf(param_arout, sizeof(param_arout), "%s", webra_param_string("%d/arout", ch));
    param_buzzer = webra_param_boolean("%d/buzzer", ch);
    param_vpopup = webra_param_boolean("%d/vpopup", ch);
    param_email = webra_param_boolean("%d/email", ch);
    param_ftp = webra_param_boolean("%d/ftp", ch);
    param_mobile = webra_param_boolean("%d/mobile", ch);
    param_mobilepush = webra_param_boolean("%d/mobilepush", ch);
    param_preset = webra_param_boolean("%d/preset", ch);
    param_doubleknock = webra_param_uint("%d/double_knock", ch);

    webra_db_set_int("act.vca.V%d.interval", param_interval, ch);
    webra_db_set_int("act.dva.D%d.interval", param_interval, ch);
    webra_db_set_int("act.dvabx.D%d.interval", param_interval, ch);
    webra_db_set_string("act.vca.V%d.arout", param_arout, ch);
    webra_db_set_string("act.dva.D%d.arout", param_arout, ch);
    webra_db_set_string("act.dvabx.D%d.arout", param_arout, ch);
    webra_db_set_boolean("act.vca.V%d.buzzer", param_buzzer, ch);
    webra_db_set_boolean("act.dva.D%d.buzzer", param_buzzer, ch);
    webra_db_set_boolean("act.dvabx.D%d.buzzer", param_buzzer, ch);
    webra_db_set_boolean("act.vca.V%d.vpopup", param_vpopup, ch);
    webra_db_set_boolean("act.dva.D%d.vpopup", param_vpopup, ch);
    webra_db_set_boolean("act.dvabx.D%d.vpopup", param_vpopup, ch);
    webra_db_set_boolean("act.vca.V%d.email", param_email, ch);
    webra_db_set_boolean("act.dva.D%d.email", param_email, ch);
    webra_db_set_boolean("act.dvabx.D%d.email", param_email, ch);
    webra_db_set_boolean("act.vca.V%d.ftp", param_ftp, ch);
    webra_db_set_boolean("act.dva.D%d.ftp", param_ftp, ch);
    webra_db_set_boolean("act.dvabx.D%d.ftp", param_ftp, ch);
    webra_db_set_boolean("act.vca.V%d.mobile", param_mobile, ch);
    webra_db_set_boolean("act.dva.D%d.mobile", param_mobile, ch);
    webra_db_set_boolean("act.dvabx.D%d.mobile", param_mobile, ch);
    webra_db_set_boolean("act.vca.V%d.mobilepush", param_mobilepush, ch);
    webra_db_set_boolean("act.dva.D%d.mobilepush", param_mobilepush, ch);
    webra_db_set_boolean("act.dvabx.D%d.mobilepush", param_mobilepush, ch);
    webra_db_set_boolean("act.vca.V%d.preset", param_preset, ch);
    webra_db_set_boolean("act.dva.D%d.preset", param_preset, ch);
    webra_db_set_boolean("act.dvabx.D%d.preset", param_preset, ch);
    webra_db_set_boolean("act.vca.V%d.doubleknock", param_doubleknock, ch);
    // webra_db_set_boolean("act.dva.D%d.doubleknock", param_doubleknock, ch);
    // webra_db_set_boolean("act.dvabx.D%d.doubleknock", param_doubleknock, ch);
  
    for(index_preset=0; index_preset<32; index_preset++) {
      preset_num = webra_param_uint("%d/camera/%d/preset_num", ch, index_preset);
      webra_db_set_uint("act.vca.V%d.cam.C%d.preset_num", preset_num, ch, index_preset);
      webra_db_set_uint("act.dva.D%d.cam.C%d.preset_num", preset_num, ch, index_preset);
      webra_db_set_uint("act.dvabx.D%d.cam.C%d.preset_num", preset_num, ch, index_preset);
    }
  }

  // webra_db_set_uint("act.event.double_knock", webra_param_boolean("double_knock"));

  sessid = webra_host_socket_get_header_sessid();
  if(sessid == NULL) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  sess = nf_session_manager_findSession(sessMan, sessid);
  if( sess != NULL) {
    snprintf(remote_user, sizeof(remote_user), nf_session_get_usrid(sess));
  }

  g_snprintf(remote_host, sizeof(remote_host), "%s", webra_host_socket_get_header_remote_host());
  g_snprintf(log_param, sizeof(log_param), "%s@%s", remote_user, remote_host);
  g_get_current_time(&curr_time);
  nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_EVENT_VCA, log_param);

  return WEBRA_HOST_RETURN_SUCCESS;
}