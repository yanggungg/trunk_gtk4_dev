#include "webra_host.h"
#include "webra_host_api.h"
#include "scm.h"

#define MAX_PW_STRING_SIZE 16

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_set_alarm_func()
{
  NfSessionManager *sessMan = nf_session_manager_getInstance();
  NfSession *sess;
  GTimeVal curr_time;

  gchar *sessid;
  gchar remote_host[128] = {0, };
  gchar remote_user[128] = {0, };
  gchar log_param[128] = {0, };

  int i = 0,
        alarm_cnt = 0;
  gchar buff[769] = {0, };
  gboolean alarm_log = FALSE,
           sched_log = FALSE;
  
  memset(remote_host, 0x00, sizeof(remote_host));
  memset(remote_user, 0x00, sizeof(remote_user));
  memset(log_param, 0x00, sizeof(log_param));

//   alarm_cnt = webra_param_uint("MCNT");

  for(i = 0; i < 9; i++) {

    alarm_log = strcmp(webra_db_get_string("rec.alarm.A%d.size", i), webra_param_string("A%d/size", i)) != 0 ? TRUE 
    : strcmp(webra_db_get_string("rec.alarm.A%d.fps", i), webra_param_string("A%d/fps", i)) != 0 ? TRUE
    : strcmp(webra_db_get_string("rec.alarm.A%d.quality", i), webra_param_string("A%d/quality", i)) != 0 ? TRUE
    : strcmp(webra_db_get_string("rec.alarm.A%d.audio", i), webra_param_string("A%d/audio", i)) != 0 ? TRUE
    : alarm_log;
    
    sched_log = strcmp(webra_db_get_string("rec.alarm.A%d.mode", i), webra_param_string("A%d/mode", i)) != 0 ? TRUE
    : sched_log;

    webra_db_set_string("rec.alarm.A%d.size", webra_param_string("A%d/size", i), i);
    webra_db_set_string("rec.alarm.A%d.fps", webra_param_string("A%d/fps", i), i);
    webra_db_set_string("rec.alarm.A%d.quality", webra_param_string("A%d/quality", i), i);
    webra_db_set_string("rec.alarm.A%d.audio", webra_param_string("A%d/audio", i), i);
    webra_db_set_string("rec.alarm.A%d.mode", webra_param_string("A%d/mode", i), i);

  }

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

  if(alarm_log) nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_ALARM_PARAM, log_param);
  if(sched_log) nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_ALARM_SCHED, log_param);

  return WEBRA_HOST_RETURN_SUCCESS;
}
