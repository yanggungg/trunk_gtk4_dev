#include "webra_host_api_auth.h"
#include "webra_host_socket.h"

#include "nf_auth.h"

gchar *authority_string[] = {
  "live",
  "search",
  "archive",
  "record_setup",
  "event_control",
  "audio",
  "mic",
  "remote_login",
  "shutdown",
  "ptz",
  "usermod",
  "factory",
  "system_setup",
  "db_read",
  "db_write",
  "open",
  NULL
};

  static gint
getAuthStringIndex(const gchar *str) {
  int len = sizeof(authority_string);
  int i = 0;
  gchar *auth;

  for( auth = authority_string[i] ; auth != NULL ; auth = authority_string[++i] ) {
    if( g_strcmp0( str, auth ) == 0 ) {
      break;
    }
  }

  if( auth == NULL ) {
    return -1;
  }

  return i;
}

  gboolean
webra_host_api_isallowed(json_t *permissions)
{
  NfSessionManager *sessMan = nf_session_manager_getInstance();;
  NfSession *sess;
  NfUser *user;

  gchar *sessid;
  int usr_permission;
  json_t *permission;

  int i;
  int bit_permission = 0;
  
  if (!permissions)
    return FALSE;

  int n = json_array_size(permissions);

  for( i=0 ; i < n ; i++) {
    permission = json_array_get(permissions, i);
    zlog_debug(webra_log_get_host_zc(),"permission [%s][%x] needed"
        , json_string_value(permission)
        , AUTH_BITS(getAuthStringIndex(json_string_value(permission))));

    bit_permission |= AUTH_BITS(getAuthStringIndex(json_string_value(permission)));
  }

  zlog_debug(webra_log_get_host_zc(),"permission [%x] needed", bit_permission);

  if( bit_permission & AUTH_BITS(WEBRA_AUTH_MASK_OPEN) ) {
    // API is open, no permission is required
    return TRUE;
  }

  sessid = webra_host_socket_get_header_sessid();
  sess = nf_session_manager_findSession(sessMan, sessid);

  zlog_debug(webra_log_get_host_zc(),"session id[%s][%p]", sessid, sess);

  if( sess != NULL ) {
    const gchar *usrid = nf_session_get_usrid(sess);

    if( usrid != NULL ) {
      usr_permission = nf_auth_getUserPermission(get_NfAuth(), usrid);
      zlog_debug(webra_log_get_host_zc(),"usr id[%s] per[%x]", usrid, usr_permission);

      if( usr_permission & bit_permission ) {
        nf_session_refreshExpire(sess);
        return TRUE;
      }

      if( bit_permission == 0 ) {
        // NO API auth is defined, allow if user had remote auth
        if( usr_permission & AUTH_BITS(7)) {
          return TRUE;
        }
      }

// deprecated.
//      user = nf_auth_getUser(get_NfAuth(), usrid);
//      g_message("%s user: %d", __FUNCTION__, user);
//      if( user != NULL ) {
//        ix_check(user);
//        usr_permission = user->priv->permission;
//        ix_check(user);
//        zlog_debug(webra_log_get_host_zc(),"usr id[%s] per[%x]", usrid, usr_permission);
//
//        if( usr_permission & bit_permission ) {
//          nf_session_refreshExpire(sess);
//          return TRUE;
//        }
//
//        if( bit_permission == 0 ) {
//          // NO API auth is defined, allow if user had remote auth
//          if( usr_permission & AUTH_BITS(7)) {
//            return TRUE;
//          }
//        }
//        
//      }
    }
  }

  return FALSE;
}

