#include "webra_host.h"
#include "webra_host_api.h"

#include "scm.h"
#define MAX_CHANNEL 8

#define AUDIO_OFF "000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000"
  WEBRA_HOST_RETURN_CODE
webra_api_server_system_get_security_func()
{
  webra_return_boolean("support_audio", webra_db_get_boolean("sys.security.support_audio"));
  webra_return_boolean("support_snapshot", webra_db_get_boolean("sys.security.support_snapshot"));
  // webra_return_boolean("enhanced_pw", webra_db_get_boolean("sys.security.enhanced_pw"));
  // webra_return_boolean("login_search_arch", webra_db_get_boolean("sys.security.login_search_arch"));
  
  webra_return_boolean("double_login", webra_db_get_boolean("sys.security.double_login"));
  webra_return_boolean("id_input_mode", webra_db_get_boolean("sys.security.id_input_mode"));
  webra_return_boolean("enhanced_id", webra_db_get_boolean("sys.security.enhanced_id"));
  // webra_return_boolean("pw_raw_backup", webra_db_get_boolean("sys.security.pw_raw_backup"));
  // webra_return_boolean("enhanced_id", webra_db_get_boolean("sys.security.enhanced_id"));
  // webra_return_uint("id_input_method", webra_db_get_uint("sys.security.id_input_mode"));

  return WEBRA_HOST_RETURN_SUCCESS;
}


  WEBRA_HOST_RETURN_CODE
webra_api_server_system_set_security_func()
{
  gint channel;
  // gboolean audio_support = webra_db_get_boolean("sys.security.support_audio");
  // gboolean snapshot_support = webra_db_get_boolean("sys.security.support_snapshot");
  gboolean audio_support = webra_param_boolean("support_audio");
  gboolean snapshot_support = webra_param_boolean("support_snapshot");
  // gboolean enhanced_pw = webra_param_boolean("enhanced_pw");
  // gboolean enhanced_id = webra_param_boolean("enhanced_id");
  // gboolean login_search_arch = webra_param_boolean("login_search_arch");

  webra_db_set_boolean("sys.security.support_audio", audio_support);
  webra_db_set_boolean("sys.security.support_snapshot", snapshot_support);
  // webra_db_set_boolean("sys.security.enhanced_pw", enhanced_pw);
  // webra_db_set_boolean("sys.security.login_search_arch", login_search_arch);
  // webra_db_set_boolean("sys.security.enhanced_id", enhanced_id);

  webra_db_set_boolean("sys.security.double_login", webra_param_boolean("double_login"));
  webra_db_set_boolean("sys.security.id_input_mode", webra_param_boolean("id_input_mode"));
  webra_db_set_boolean("sys.security.enhanced_id", webra_param_boolean("enhanced_id"));
  // webra_db_set_boolean("sys.security.pw_raw_backup", webra_param_boolean("pw_raw_backup"));

  // webra_db_set_uint("sys.security.id_input_mode", webra_param_int("id_input_method"));

  if(!audio_support){
    for( channel = 0 ; channel < MAX_CHANNEL ; channel++ ) {
      webra_db_set_string("rec.continuous.C%d.audio", AUDIO_OFF, channel);
      webra_db_set_string("rec.motion.M%d.audio", AUDIO_OFF, channel);
      webra_db_set_string("rec.alarm.A%d.audio", AUDIO_OFF, channel);
    }
  
    webra_db_set_boolean("usr/grp.G1.audio", FALSE);
    webra_db_set_boolean("usr/grp.G2.audio", FALSE);

    webra_db_set_uint("audio.live", 255);
    webra_db_set_boolean("audio.tx", FALSE);
    webra_db_set_boolean("audio.rx", FALSE);

    webra_db_set_string("rec.panic.audio", "00000000000000000000000000000000");
    webra_db_set_string("rec.auto.motion.audio", "00000000000000000000000000000000");
    webra_db_set_string("rec.auto.alarm.audio", "00000000000000000000000000000000");
    webra_db_set_string("rec.auto.motion_alarm.audio", "00000000000000000000000000000000");
    webra_db_set_string("rec.auto.m_intensive.audio", "00000000000000000000000000000000");
    webra_db_set_string("rec.auto.a_intensive.audio", "00000000000000000000000000000000");
    webra_db_set_string("rec.auto.ma_intensive.audio", "00000000000000000000000000000000");
  }
  if(!snapshot_support){
    webra_db_set_boolean("act.event.email.jpeg", FALSE);
    webra_db_set_boolean("act.event.ftp.jpeg", FALSE);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}