#include "webra_host.h"
#include "webra_host_api.h"

#include "nf_logevtdef.h"
#include "scm.h"

  WEBRA_HOST_RETURN_CODE
webra_api_server_system_reboot_func()
{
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

  nf_eventlog_put_param( &curr_time, LT_SYSTEM_SYSLOG, 1, LP2_SYS_SYSTEM_RESTART, log_param);

  scm_reboot_system(RR_NA, 8000);

  return WEBRA_HOST_RETURN_SUCCESS;
}