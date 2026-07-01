#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_auth.h"
#include "nf_session.h"
#include "nf_event.h"
#include "nf_logevtdef.h"

#define SESSIONID "ISESSIONID"
extern webra_is_login_locked;
////////////////////////////////////////////////////////////////////////////////
  static gboolean
_login_unlock(void* data) {
  WEBBASE_LOGIN_FAIL_COUNT_TABLE[*(uint*)data] = 0;
  g_free(data);
  
  // g_main_loop_quit((GMainLoop*)data);

  return FALSE;
}

/**
 * @brief
 * @param
 * @return
 */
 int
getUsrIndex (const char *login_user, char *login_group)
{
  int login_idx = -1, usrcnt;
  int i;
  char buff[128];

  usrcnt = nf_sysdb_get_uint("usr.UCNT");

  for( i=0 ; i < usrcnt ; i++ ) {
      char user[33];

      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "usr.U%d.name", i);

      if( strcmp( login_user, nf_sysdb_get_str_nocopy(buff) ) == 0 ) {
        if(login_group != NULL) {
          memset(buff, 0, sizeof(buff));
          snprintf(buff, sizeof(buff), "usr.U%d.grpname", i);
          sprintf( login_group, "%s", nf_sysdb_get_str_nocopy(buff) );
        }

        login_idx = i;

        break;
      }
  }

  if( login_group != NULL && strlen( login_group ) == 0 ) {
    g_warning("login group cannot be null login_user[%s] login_group[%s]\n", login_user, login_group);
    return -1;
  }

  return login_idx;
}

  WEBRA_HOST_RETURN_CODE
webra_api_server_session_login_func()
{
  __FUNC_IN__;
  WEBRA_HOST_RETURN_CODE ret;
  int permission;
  gint index_usr=0;
  NfSessionManager* manager = nf_session_manager_getInstance();
  NfSession* sess ;
  const gchar *sessid = webra_host_cookie_get(SESSIONID);
  gchar *maxage_str = NULL;
  glong maxage = 0;

  // gchar curr_username[128] = {0,};
  char log_param[128*3] = {0, };
  char _pass_db[128*3] = {0, };
  char _pass_param[128*3] = {0, };
  char curr_username[128] = {0, };
  char curr_remotehost[128] = {0, };
  GTimeVal current_time;

  memset(curr_username, 0x00, sizeof(curr_username));
  memset(curr_remotehost, 0x00, sizeof(curr_remotehost));
  memset(_pass_db, 0x00, sizeof(_pass_db));
  memset(_pass_param, 0x00, sizeof(_pass_param));
  memset(log_param, 0x00, sizeof(log_param));

  // memset(curr_username, 0x00, sizeof(curr_username));

  g_snprintf(curr_remotehost, sizeof(curr_remotehost), "%s", webra_host_socket_get_header_remote_host());

  sess = nf_session_manager_findSession(manager, sessid);

  if( sess != NULL ) {
    nf_session_manager_removeSession(manager, sess);
  }

  maxage_str = webra_param_string("maxage");
  if (maxage_str)
    maxage = g_ascii_strtoll(maxage_str, NULL, 10);
  else
    maxage = 86400;

#if 0
  zlog_debug(webra_log_get_host_zc(),"user id : %s\n", webra_param_string("userid"));
  zlog_debug(webra_log_get_host_zc(),"pass wd : %s\n", webra_param_string("passwd"));
  zlog_debug(webra_log_get_host_zc(),"maxage  : %s %ld\n", webra_param_string("maxage"), maxage);
  zlog_debug(webra_log_get_host_zc(),"sessid  : %s\n", webra_host_cookie_get("sessid"));
  zlog_debug(webra_log_get_host_zc(),"remoteport  : %s\n", webra_host_env_get("REMOTE_PORT"));
#endif

  g_snprintf(curr_username, sizeof(curr_username), "%s", webra_param_string("userid"));
  index_usr = getUsrIndex(curr_username, NULL);
  const gchar* val = webra_param_string("passwd");
  if (val)
    g_strlcpy(_pass_param, val, sizeof(_pass_param));
  else
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;

  if(index_usr >= 0) {
    val = webra_db_get_string("usr.U%d.pass", index_usr);
    if (val)
      g_strlcpy(_pass_db, val, sizeof(_pass_db));
    else
      return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  g_snprintf(log_param, sizeof(log_param), "%s@%s", curr_username, curr_remotehost);
  g_get_current_time(&current_time);

  if(index_usr < 0) {
    //user is not exist in database. (1)
    if( strcmp( webra_db_get_string("sys.info.vendor"), "S1_OB" ) == 0 ) {
      nf_eventlog_put_param( &current_time, LT_SYSTEM_EVENT, 1, LP2_SYSTEM_EVENT_LOCAL_LOGIN_FAIL, log_param);
    }

    ret = 401;
  } else {
    // user is exist in database. (2)

    if (WEBBASE_LOGIN_FAIL_COUNT_TABLE[index_usr] > 2) {
      // login is already locked. (2-1)
      g_message("[WebRA] Login is Locked. Try after 30 seconds.");
      ret = 423;
    } else if(strcmp(_pass_param, _pass_db) == 0) {
      // login is unlocked, and password is correct. (2-3)
      permission = nf_auth_getUserAuthorized( // get permission from nf_auth.
          get_NfAuth(),
          webra_param_string("userid"),
          webra_param_string("passwd"),
          0x7fffffff);

      if( permission > 0 ) { //if permission is not 0, then user information is exist.
        NfGroup *grp = nf_auth_getUserGroup(
            get_NfAuth(),
            webra_param_string("userid"),
            webra_param_string("passwd")
            );

        // make session
        unsigned int port = 0;
        const char *remote_port = webra_host_env_get("REMOTE_PORT");
        if (remote_port != NULL) {
          port = atoi(remote_port);
        }

        sess = nf_session_new(
            webra_param_string("userid"),
            (guint) port,
            maxage);

        nf_session_manager_addSession(
            manager,
            sess);

        webra_host_add_session_store_list(nf_session_get_uniqid(sess));

        //g_print(nf_session_manager_dump(manager));
        if( strcmp( webra_db_get_string("sys.info.vendor"), "S1_OB" ) == 0 ) {
          nf_eventlog_put_param( &current_time, LT_LOCAL_LOG_ON, 1, LP2_LOCAL_LOG_ON_LIVE_DISPLAY, log_param);
        }
        webra_return_string("userid", nf_session_get_usrid(sess));
        webra_return_string("grpid", grp->name);
        webra_return_string(SESSIONID, nf_session_get_uniqid(sess));
        webra_return_long("expire", nf_session_get_expire(sess));
        webra_return_long("maxage", nf_session_get_maxage(sess));
        webra_return_int("permission", permission);
        ret = TRUE;
      } else {
        // if permission is not stored in nf_auth.
        if( strcmp( webra_db_get_string("sys.info.vendor"), "S1_OB" ) == 0 ) {
          nf_eventlog_put_param( &current_time, LT_SYSTEM_EVENT, 1, LP2_SYSTEM_EVENT_LOCAL_LOGIN_FAIL, log_param);
        }

        WEBBASE_LOGIN_FAIL_COUNT_TABLE[index_usr]++; // increase login failed count

        if(WEBBASE_LOGIN_FAIL_COUNT_TABLE[index_usr] > 2) {
          guint* ptr_index_usr = malloc(sizeof(guint));
          *ptr_index_usr = index_usr;
          // nf_eventlog_put_param(&current_time, LT_SYSTEM_EVENT, 0, LP2_SYSTEM_EVENT_LOGIN_LOCK, log_param);

          nf_timer_add(LOGIN_LIMIT_TIME, _login_unlock, ptr_index_usr); // this callback function is working after some seconds.(LOGIN_LIMIT_TIME)
        }

        ret = 401;
        // nf_event_net_login_fail_check_cnt_func();
        // ret = 401;
      }
    } else {
      // login is unlocked, and password is incorrect. (2-2)
      if( strcmp( webra_db_get_string("sys.info.vendor"), "S1_OB" ) == 0 ) {
        nf_eventlog_put_param( &current_time, LT_SYSTEM_EVENT, 1, LP2_SYSTEM_EVENT_LOCAL_LOGIN_FAIL, log_param);
      }

      WEBBASE_LOGIN_FAIL_COUNT_TABLE[index_usr]++;

      if(WEBBASE_LOGIN_FAIL_COUNT_TABLE[index_usr] > 2) {
        // increased login failed count is now bigger than 2.
        // this means wrong password is input more than three times.
        guint* ptr_index_usr = malloc(sizeof(guint));
        *ptr_index_usr = index_usr;
        // nf_eventlog_put_param(&current_time, LT_SYSTEM_EVENT, 0, LP2_SYSTEM_EVENT_LOGIN_LOCK, log_param);
        
        nf_timer_add(LOGIN_LIMIT_TIME, _login_unlock, ptr_index_usr);
      }

      ret = 401;
    }
  }

  // remote login fail event (param1 : user name, param2 : 0->fail, 1->success, param3 : reason)
  if(ret == TRUE) {
    nf_event_net_login_fail_check_cb(curr_username, 1, 0);
  } else {
    nf_event_net_login_fail_check_cb(curr_username, 0, 0);
  }

  __FUNC_OUT__;
  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_server_session_logoff_func()
{
  __FUNC_IN__;
  WEBRA_HOST_RETURN_CODE ret = TRUE;

  gchar curr_username[128] = {0,};
  gchar curr_remotehost[128] = {0,};
  gchar log_param[128*3] = {0,};
  GTimeVal current_time;

  memset(curr_username, 0x00, sizeof(curr_username));
  memset(curr_remotehost, 0x00, sizeof(curr_remotehost));
  memset(log_param, 0x00, sizeof(log_param));

  NfSession* sess ;
  NfSessionManager* manager = nf_session_manager_getInstance();

  const gchar *sessid = webra_host_cookie_get(SESSIONID);

  if( sessid == NULL ) {
    return TRUE;
  }

  sess = nf_session_manager_findSession(manager, sessid);

  if( sess != NULL ) {
    g_snprintf(curr_username, sizeof(curr_username), "%s", nf_session_get_usrid(sess));
    g_snprintf(curr_remotehost, sizeof(curr_remotehost), "%s", webra_host_socket_get_header_remote_host());
    g_snprintf(log_param, sizeof(log_param), "%s@%s", curr_username, curr_remotehost);
    g_get_current_time(&current_time);
    if( strcmp( webra_db_get_string("sys.info.vendor"), "S1_OB" ) == 0 ) {
      nf_eventlog_put_param( &current_time, LT_LOCAL_LOG_OFF, 1, LP2_LOCAL_LOG_OFF_LIVE_DISPLAY, log_param);
    }

    nf_session_manager_removeSession(manager, sess);
  }

  //g_print(nf_session_manager_dump(manager));

  webra_return_string("userid", "");
  webra_return_string("grpid", "");
  webra_return_string(SESSIONID, "");
  webra_return_long("expire", -1);
  webra_return_long("maxage", 0);
  webra_return_int("permission", 0);

  ret = TRUE;

  __FUNC_OUT__;
  return ret;
}

  gboolean
webra_api_server_session_check_sessid_func()
{
  __FUNC_IN__;
#if 0
  zlog_debug(webra_log_get_host_zc(),"sessid(cookie)  : %s", webra_host_cookie_get(SESSIONID));
  zlog_debug(webra_log_get_host_zc(),"sessid          : %s", webra_param_string("sessid"));
#endif

  NfSession *sess;
  NfSessionManager* manager = nf_session_manager_getInstance();
  gchar *sessid_param = webra_param_string("sessid");
  const gchar *sessid_cookie = webra_host_cookie_get(SESSIONID);
  gchar *sessid;

  if( sessid_param != NULL ) {
    sessid = sessid_param;
  } else if( sessid_cookie != NULL ) {
    sessid = sessid_cookie;
  } else {
    return FALSE;
  }

  //g_print(nf_session_manager_dump(manager));

  sess = nf_session_manager_findSession(
      manager,
      sessid);

  if( sess != NULL ) {
    nf_session_refreshExpire(sess);

    webra_return_string("userid", nf_session_get_usrid(sess));
    webra_return_string(SESSIONID, nf_session_get_uniqid(sess));
    webra_return_long("expire", nf_session_get_expire(sess));

    return 200;
  } else {
    zlog_error(webra_log_get_host_zc(),"sess is null");
  }

  __FUNC_OUT__;
  return 401;
}



  WEBRA_HOST_RETURN_CODE
webra_api_server_session_check_session_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;

  NfSession* sess ;
  NfSessionManager* manager = nf_session_manager_getInstance();

  const gchar *sessid = webra_host_cookie_get(SESSIONID);
  const gchar *userid = webra_host_cookie_get("userid");
  glong update_time;


  if(webra_param_string("update_time") != NULL){
    update_time = g_ascii_strtoll(webra_param_string("update_time"), NULL, 10);
  }


  if( sessid == NULL ) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  if( userid == NULL ) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  sess = nf_session_manager_findSession(manager, sessid);

  //
  int usrcnt = webra_db_get_uint("usr.UCNT");
  int i = 0;
  int found = FALSE;

  int permission = -1;

  NfGroup *grp;

  for( i = 0 ; i < usrcnt ; i ++ ) {
    gchar *username = webra_db_get_string("usr.U%d.name", i);

    if( strcmp(username, userid) == 0 ){
      found = TRUE;

      gchar *userpass = webra_db_get_string("usr.U%d.pass", i);


      permission = nf_auth_getUserAuthorized(
          get_NfAuth(),
          userid,
          userpass,
          0x7fffffff);

      grp = nf_auth_getUserGroup(
              get_NfAuth(),
              userid,
              userpass
              );

    }
  }

  if( sess != NULL && found == FALSE ){
    nf_session_manager_removeSession(manager, sess);
    return WEBRA_HOST_NOT_FOUND_USER_SESSION;
  }

  if( sess == NULL || found == FALSE ) {
    return WEBRA_HOST_NOT_FOUND_USER_SESSION;
  }
  if( sess != NULL && found ){
    if(webra_param_string("update_time") != NULL){
      nf_session_refreshExpireSetUserTime(sess, update_time);
    } else {
      nf_session_refreshExpire(sess);
    }

    webra_host_session_kick(nf_session_get_uniqid(sess));

    webra_return_string("userid", nf_session_get_usrid(sess));
    webra_return_string(SESSIONID, nf_session_get_uniqid(sess));
    webra_return_long("expire", nf_session_get_expire(sess));
    webra_return_long("maxage", nf_session_get_maxage(sess));
    webra_return_int("permission", permission);
    webra_return_string("grpid", grp->name);
  }

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_server_session_get_password_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;

  NfSession* sess ;
  NfSessionManager* manager = nf_session_manager_getInstance();

  const gchar *sessid = webra_host_cookie_get(SESSIONID);
  const gchar *userid = webra_host_cookie_get("userid");

  if( sessid == NULL ) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  if( userid == NULL ) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  sess = nf_session_manager_findSession(manager, sessid);

  //
  int usrcnt = webra_db_get_uint("usr.UCNT");
  int i = 0;
  int found = FALSE;
  gchar *userpass;

  for( i = 0 ; i < usrcnt ; i ++ ) {
    gchar *username = webra_db_get_string("usr.U%d.name", i);

    if( strcmp(username, userid) == 0 ){
      found = TRUE;
      userpass = webra_db_get_string("usr.U%d.pass", i);

    }
  }

  if(!found || sess == NULL) {
    webra_return_string("passwd", "");
    ret = WEBRA_HOST_NOT_FOUND_USER_SESSION;
  } else {
    webra_return_string("passwd", userpass);
  }

  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_server_session_check_password_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;

  NfSession* sess;
  NfSessionManager* manager = nf_session_manager_getInstance();

  const gchar *sessid = webra_host_cookie_get(SESSIONID);
  const gchar *userid = webra_host_cookie_get("userid");

  if( sessid == NULL ) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  if( userid == NULL ) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  sess = nf_session_manager_findSession(manager, sessid);

  //
  int usrcnt = webra_db_get_uint("usr.UCNT");
  int i = 0;
  int found = FALSE;
  gchar *userpass;
  gchar *inputpass = webra_param_string("passwd");

  for( i = 0 ; i < usrcnt ; i ++ ) {
    gchar *username = webra_db_get_string("usr.U%d.name", i);

    if( strcmp(username, userid) == 0 ) {
      found = TRUE;
      userpass = webra_db_get_string("usr.U%d.pass", i);
    }
  }

  if(!found || sess == NULL) {
    //webra_return_string("passwd", "");
    webra_return_boolean("correct", FALSE);
    ret = WEBRA_HOST_NOT_FOUND_USER_SESSION;
  } else if(strcmp(userpass, inputpass) == 0) {
    //webra_return_string("passwd", userpass);
    webra_return_boolean("correct", TRUE);
  } else {
    webra_return_boolean("correct", FALSE);
  }

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_server_session_get_user_auth_info_func() {
  guint user_count = 0;
  guint i = 0, j = 0;
  guint flag = 0;
  guint auth_man=0, auth_usr=0;
  char tmp_grpname[128];

  flag = webra_param_uint("flag");
  user_count = nf_sysdb_get_uint("usr.UCNT");

  memset(tmp_grpname, 0x00, sizeof(tmp_grpname));

  //g_message("flag: %d", flag);

  switch(flag) {
    case 0://setup
    default:
      auth_man = nf_sysdb_get_bool("usr.grp.G1.sys_setup");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.sys_setup");
    break;
    case 1://search
      auth_man = nf_sysdb_get_bool("usr.grp.G1.search");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.search");
    break;
    case 2://archive
      auth_man = nf_sysdb_get_bool("usr.grp.G1.archive");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.archive");
    break;
    case 3://record
      auth_man = nf_sysdb_get_bool("usr.grp.G1.rec_setup");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.rec_setup");
    break;
    case 4://event
      auth_man = nf_sysdb_get_bool("usr.grp.G1.event");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.event");
    break;
    case 5://audio
      auth_man = nf_sysdb_get_bool("usr.grp.G1.audio");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.audio");
    break;
    case 6://microphone
      auth_man = nf_sysdb_get_bool("usr.grp.G1.microphone");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.microphone");
    break;
    case 7://remote
      auth_man = nf_sysdb_get_bool("usr.grp.G1.remote");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.remote");
    break;
    case 8://shutdown
      auth_man = nf_sysdb_get_bool("usr.grp.G1.shutdown");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.shutdown");
    break;
  }

  for (i = 0, j = 0; i < user_count; i++) {
    memset(tmp_grpname, 0x00, sizeof(tmp_grpname));
    snprintf(tmp_grpname, sizeof(tmp_grpname), "%s", webra_db_get_string("usr.U%d.grpname", i));
    //g_message("i: %d / tmp_grpname: %s", i, tmp_grpname);
    if(strcmp(tmp_grpname, "ADMIN") == 0) {
      webra_return_string("username/%d", webra_db_get_string("usr.U%d.name", i), i);
      j++;
    } else if(strcmp(tmp_grpname, "MANAGER") == 0 && auth_man == 1) {
      webra_return_string("username/%d", webra_db_get_string("usr.U%d.name", i), i);
      j++;
    } else if(strcmp(tmp_grpname, "USER") == 0 && auth_usr == 1) {
      webra_return_string("username/%d", webra_db_get_string("usr.U%d.name", i), i);
      j++;
    }
  }

  user_count = j;
  webra_return_uint("user_count", user_count);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_server_session_check_user_password_with_auth_func() {
  guint group_auth=0;
  guint auth_man=0, auth_usr=0;
  guint user_count=0;
  guint i=0;
  guint result=0;
  char username[33]={0,};
  char password[33]={0,};

  memset(username, 0x00, sizeof(username));
  memset(password, 0x00, sizeof(password));

  //get data from D.B.
  user_count = webra_db_get_uint("usr.UCNT");

  //get data from param
  group_auth = webra_param_uint("groupauth");
  snprintf(username, sizeof(username), "%s", webra_param_string("username"));
  const gchar *val;
  val = webra_param_string("password");
  if (val)
    g_strlcpy(password, val, sizeof(password));
  else
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;

  switch(group_auth) {
    case 0://not check auth
    default:
      auth_man = 0;
      auth_usr = 0;
    case 1://setup
      auth_man = nf_sysdb_get_bool("usr.grp.G1.sys_setup");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.sys_setup");
    break;
    case 2://search
      auth_man = nf_sysdb_get_bool("usr.grp.G1.search");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.search");
    break;
    case 3://archive
      auth_man = nf_sysdb_get_bool("usr.grp.G1.archive");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.archive");
    break;
    case 4://record
      auth_man = nf_sysdb_get_bool("usr.grp.G1.rec_setup");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.rec_setup");
    break;
    case 5://event
      auth_man = nf_sysdb_get_bool("usr.grp.G1.event");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.event");
    break;
    case 6://audio
      auth_man = nf_sysdb_get_bool("usr.grp.G1.audio");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.audio");
    break;
    case 7://microphone
      auth_man = nf_sysdb_get_bool("usr.grp.G1.microphone");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.microphone");
    break;
    case 8://remote
      auth_man = nf_sysdb_get_bool("usr.grp.G1.remote");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.remote");
    break;
    case 9://shutdown
      auth_man = nf_sysdb_get_bool("usr.grp.G1.shutdown");
      auth_usr = nf_sysdb_get_bool("usr.grp.G2.shutdown");
    break;
  }

  result = 0;
  for(i=0; i<user_count; i++) {

    if(group_auth > 0) {
      if( strcmp(username, webra_db_get_string("usr.U%d.name", i)) == 0
        && strcmp(password, webra_db_get_string("usr.U%d.pass", i)) == 0
        && strcmp("ADMIN", webra_db_get_string("usr.U%d.grpname", i)) == 0) {
          result = 1;
          break;
      } else if( strcmp(username, webra_db_get_string("usr.U%d.name", i)) == 0
        && strcmp(password, webra_db_get_string("usr.U%d.pass", i)) == 0
        && strcmp("MANAGER", webra_db_get_string("usr.U%d.grpname", i)) == 0
        && auth_man == 1) {
          result = 1;
          break;
      } else if( strcmp(username, webra_db_get_string("usr.U%d.name", i)) == 0
        && strcmp(password, webra_db_get_string("usr.U%d.pass", i)) == 0
        && strcmp("USER", webra_db_get_string("usr.U%d.grpname", i)) == 0
        && auth_usr == 1) {
          result = 1;
          break;
      }
    } else {
      if( strcmp(username, webra_db_get_string("usr.U%d.name", i)) == 0
        && strcmp(password, webra_db_get_string("usr.U%d.pass", i)) == 0) {
          result = 1;
          break;
      }
    }
  }

  if(group_auth > 0
      && strcmp(username, webra_host_cookie_get("userid")) == 0) {
      result = 2;
  }

  webra_return_uint("result", result);

  return WEBRA_HOST_RETURN_SUCCESS;
}
////////////////////////////////////////////////////////////////////////////////
