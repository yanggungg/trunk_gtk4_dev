#include "webra_host.h"
#include "webra_host_socket.h"
#include "webra_host_server.h"
#include "webra_host_scm.h"
#include "webra_host_log.h"
#include "webra_host_db.h"
#include "nf_sysman.h"
#include "nf_session.h"
#include "nf_util_fw.h"
#include "webra_health_check.h"

#define _WEBRA_TOTAL_DATA_SIZE (1024 * 128)
//LOGO FILE PATH
#define LOGO_PATH "cp /NFDVR/webra/htdocs/img/logo/%s/logo.png /NFDVR/webra/htdocs/img/logo.png"
#define LOGIN_LOGO_PATH "cp /NFDVR/webra/htdocs/img/logo/%s/logo_login.png /NFDVR/webra/htdocs/img/logo_login.png"
#define LOGO_ITX_PATH "cp /NFDVR/webra/htdocs/img/logo/ITX/logo.png /NFDVR/webra/htdocs/img/logo.png"
#define LOGIN_LOGO_ITX_PATH "cp /NFDVR/webra/htdocs/img/logo/ITX/logo_login.png /NFDVR/webra/htdocs/img/logo_login.png"
#define LOGO_FILE_CHECK "/NFDVR/webra/htdocs/img/logo/%s/logo.png"

static WEBRA_HOST_THREAD_INFO _webra_host_thread_info;
GList* _session_store_list = NULL;
static int is_change_symbolic_link  = FALSE;
static int is_upgrade_prepare_fwup_validate = 1;
static int is_boot_event_status = -1;
static uint server_health_check_failed_count = 0;

void set_change_symbolic_link(int tof) {
  is_change_symbolic_link = tof;
}

int get_change_symbolic_link() {
  return is_change_symbolic_link;
}

void set_change_upgrade_prepare_fwup_validate(int _val) {
  is_upgrade_prepare_fwup_validate = _val;
}

int get_change_upgrade_prepare_fwup_validate() {
  return is_upgrade_prepare_fwup_validate;
}

void set_boot_event_status(int _val) {
  is_boot_event_status = _val;
}

int get_boot_event_status() {
  return is_boot_event_status;
}

void _change_fileupload_base_dir(int option){
  int state = 0;
  int hdd_mnt_state = 0;
  char tmp_path[64];

  memset(tmp_path, 0x00, sizeof(tmp_path));

  nf_fw_network_upgrade_hdd_mount_state(1, &hdd_mnt_state);

  g_message("[%s:%d] hdd_mnt_state : %d", __FUNCTION__, __LINE__, hdd_mnt_state);
  g_message("[%s:%d] option : %d", __FUNCTION__, __LINE__, option);

  if(hdd_mnt_state == 1 && option == 1) {
    nf_fw_network_upgrade_hdd_init(tmp_path, 64);

    if (g_file_test("/tmp/webra-tmp", G_FILE_TEST_IS_SYMLINK))
    {
        remove("/tmp/webra-tmp");
    }
    state = symlink(tmp_path, "/tmp/webra-tmp");

    g_message("Change web file path0[tmp->hdd] : %d", state);
  }
  else {
    if (g_file_test("/tmp/webra-tmp", G_FILE_TEST_IS_SYMLINK))
    {
        remove("/tmp/webra-tmp");
    }
    state = symlink("/tmp", "/tmp/webra-tmp");

    g_message("file web path result0[hdd->tmp] : %d", state);
  }

  if(state == 0) {
    set_change_symbolic_link(FALSE);
  }

}

static void _mkdir(const char *dir) {
  char tmp[256];
  char *p = NULL;
  size_t len;

  memset(tmp, 0x00, sizeof(tmp));

  snprintf(tmp, sizeof(tmp),"%s",dir);
  len = strlen(tmp);
  if(tmp[len - 1] == '/')
    tmp[len - 1] = 0;
  for(p = tmp + 1; *p; p++)
    if(*p == '/') {
      *p = 0;
      mkdir(tmp, S_IRWXU);
      *p = '/';
    }
  mkdir(tmp, S_IRWXU);
}

  void
webra_print_memory()
{
#ifdef __WEBRA_HOST_LOG__
#if 0
  gchar memtest[256];
  gchar result[256];
  g_sprintf(memtest, "cat /proc/%d/status | grep VmSize", (gint)getpid());

  FILE *system_result = popen(memtest, "r");
  fgets(result, 255, system_result);
  zlog_debug(webra_log_get_host_zc(),"%s\n", result);
  pclose(system_result);
#endif
#endif // __WEBRA_HOST_LOG__

  return;
}

////////////////////////////////////////////////////////////////////////////////
  GThread*
webra_host_get_thread()
{
  return _webra_host_thread_info.thread;
}

////////////////////////////////////////////////////////////////////////////////

  static gint
webra_host_init(void)
{
  zlog_info(webra_log_get_host_zc(), "webra_host_initialize");

  memset(&_webra_host_thread_info, 0x00, sizeof(_webra_host_thread_info));
  _webra_host_thread_info.thread_init = TRUE;

  webra_logo_init();

//  json_set_alloc_funcs(mwMalloc, mwFree);

  webra_host_server_start();

  return TRUE;
}

  gint
webra_logo_init(void) {
//#if 0  // TODO block
  gchar cmd_logo[128];
  gchar cmd_login_logo[128];
  gchar img_path[128];
  gchar vendor[32];

  /*NF_SYSMAN_VENDOR_CODE vcode;*/
  //gboolean status = FALSE;

  memset(vendor, 0x00, sizeof(vendor));
  //status = nf_sysman_get_vendor_code(&vcode);
  snprintf(vendor, sizeof(vendor), "%s", webra_db_get_string("sys.info.vendor"));

  if(vendor != NULL){

    if(strcmp(vendor, "VIDECON") == 0) {
#if defined(_IPX_0824P4) || defined(_IPX_1648P4) || defined(_IPX_1648M4) || defined(_IPX_0824M4) || defined(_IPX_0412M4)
      strncat(vendor, "_4K", sizeof(vendor));
#endif
    }

    //sprintf(img_path, LOGO_FILE_CHECK, vcode.vendor);
    sprintf(img_path, LOGO_FILE_CHECK, vendor);
    FILE *fp = fopen(img_path, "r");
    if( fp == NULL ) {
      sprintf(cmd_logo, LOGO_ITX_PATH);
      sprintf(cmd_login_logo, LOGIN_LOGO_ITX_PATH);
    } else {
      fclose(fp);

      //sprintf(cmd_logo, LOGO_PATH, vcode.vendor);
      //sprintf(cmd_login_logo, LOGIN_LOGO_PATH, vcode.vendor);
      sprintf(cmd_logo, LOGO_PATH, vendor);
      sprintf(cmd_login_logo, LOGIN_LOGO_PATH, vendor);
    }
  } else {
    sprintf(cmd_logo, LOGO_ITX_PATH);
    sprintf(cmd_login_logo, LOGIN_LOGO_ITX_PATH);
  }

  g_message("logo image copy : [%s]\n",cmd_logo);
  g_message("login logo image copy : [%s]\n",cmd_login_logo);
  system(cmd_logo);
  system(cmd_login_logo);
//w#endif
}

#define DEBUG_SESSION_STORE_DATA_LIST 0
gboolean webra_host_add_session_store_list(char* param_sessionid) {
  WEBRA_SESSION_STORED_DATA session_stored_data = {0,};
  WEBRA_SESSION_STORED_DATA* list_element = NULL;
  GTimeVal timestamp = {0,};

  if(param_sessionid == NULL) {return FALSE;}

  memset(&session_stored_data, 0x00, sizeof(WEBRA_SESSION_STORED_DATA));
  memset(&timestamp, 0x00, sizeof(GTimeVal));

  g_get_current_time(&timestamp);

  snprintf(session_stored_data.sessionid, sizeof(session_stored_data.sessionid), "%s", param_sessionid);
  session_stored_data.dlva_channel_data = -1;
  session_stored_data.last_kicked_time = timestamp.tv_sec;

  list_element = malloc(sizeof(WEBRA_SESSION_STORED_DATA));
  memcpy(list_element, &session_stored_data, sizeof(WEBRA_SESSION_STORED_DATA));

  _session_store_list = g_list_append(_session_store_list, list_element);

#if DEBUG_SESSION_STORE_DATA_LIST == 1
  g_message("=== %s DEBUG ===", __FUNCTION__);
  g_message("[SESSION DATA APPENDED]");
  g_message("session id: %s", session_stored_data.sessionid);
  g_message("last kicked time: %d", session_stored_data.last_kicked_time);
  g_message("=== %s DEBUG ===", __FUNCTION__);
#endif  

  return TRUE;
}

  gboolean
webra_host_session_update_stored_int_value(char* param_sessionid, gint param_cate, gint param_value) {
  GList* iterator = g_list_first(_session_store_list);
  WEBRA_SESSION_STORED_DATA tmp_stored_data = {0,};
  GTimeVal timestamp = {0, };
  gboolean is_find_session_on_list = FALSE;

  memset(&timestamp, 0x00, sizeof(GTimeVal));
  g_get_current_time(&timestamp);

  for(iterator = g_list_first(_session_store_list); iterator != NULL; iterator = (iterator -> next)) {
    memset(&tmp_stored_data, 0x00, sizeof(WEBRA_SESSION_STORED_DATA));
    memcpy(&tmp_stored_data, ((WEBRA_SESSION_STORED_DATA*)(iterator->data)), sizeof(WEBRA_SESSION_STORED_DATA));

    if (strncmp(tmp_stored_data.sessionid, param_sessionid, sizeof(tmp_stored_data.sessionid)) == 0) {
      switch(param_cate) {
        case CATE_STORED_DLVA_CH:
        default:
          (((WEBRA_SESSION_STORED_DATA*)(iterator->data))->dlva_channel_data) = param_value;
          is_find_session_on_list = TRUE;
        break;
      }
    }
  }

  if(is_find_session_on_list == FALSE) {
    // I can't kick timestamp value because can't find session id on list.
    return FALSE;
  }

  return TRUE;
}

  gint
webra_host_session_get_stored_int_value(char* param_sessionid, gint param_cate) {
  GList* iterator = g_list_first(_session_store_list);
  WEBRA_SESSION_STORED_DATA tmp_stored_data = {0,};
  GTimeVal timestamp = {0, };
  gboolean is_find_session_on_list = FALSE;
  guint result = 0;

  if (param_sessionid == NULL) {return FALSE;}

  for(iterator = g_list_first(_session_store_list); iterator != NULL; iterator = (iterator -> next)) {
    memset(&tmp_stored_data, 0x00, sizeof(WEBRA_SESSION_STORED_DATA));
    memcpy(&tmp_stored_data, ((WEBRA_SESSION_STORED_DATA*)(iterator->data)), sizeof(WEBRA_SESSION_STORED_DATA));

    if (strncmp(tmp_stored_data.sessionid, param_sessionid, sizeof(tmp_stored_data.sessionid)) == 0) {
      is_find_session_on_list = TRUE;

      switch(param_cate) {
        case CATE_STORED_DLVA_CH:
        default:
          return tmp_stored_data.dlva_channel_data;
        break;
      }
      break;
    }

  }

  if(is_find_session_on_list == FALSE) {
    // I can't find session on list.
    return -1;
  }

  return result;
}

  gboolean
webra_host_session_kick(char* param_sessionid) {
  GList* iterator = g_list_first(_session_store_list);
  WEBRA_SESSION_STORED_DATA tmp_stored_data = {0,};
  GTimeVal timestamp = {0, };
  gboolean is_find_session_on_list = FALSE;

  if (param_sessionid == NULL) {return FALSE;}

  memset(&timestamp, 0x00, sizeof(GTimeVal));
  g_get_current_time(&timestamp);

  for(iterator = g_list_first(_session_store_list); iterator != NULL; iterator = (iterator -> next)) {
    memset(&tmp_stored_data, 0x00, sizeof(WEBRA_SESSION_STORED_DATA));
    memcpy(&tmp_stored_data, ((WEBRA_SESSION_STORED_DATA*)(iterator->data)), sizeof(WEBRA_SESSION_STORED_DATA));

    if (strncmp(tmp_stored_data.sessionid, param_sessionid, sizeof(tmp_stored_data.sessionid)) == 0) {
#if DEBUG_SESSION_STORE_DATA_LIST == 1      
      g_message("[SESSION KICK]");
      g_message("[session id[%s] is kick NVR! (%d)]", tmp_stored_data.sessionid, timestamp.tv_sec);
#endif
      (((WEBRA_SESSION_STORED_DATA*)(iterator->data))->last_kicked_time) = timestamp.tv_sec;
      is_find_session_on_list = TRUE;
    }
  }

  if(is_find_session_on_list == FALSE) {
    // I can't kick timestamp value because can't find session id on list.
    return FALSE;
  }

  return TRUE;
}

gboolean 
webra_host_session_checker(void) {
  while(TRUE) {
    NfSessionManager* manager = nf_session_manager_getInstance();
    GList* iterator = g_list_first(_session_store_list); //get head node from _session_store_list
    GList* next = NULL;
    GTimeVal current_time = {0, };

    guint tmp_dlva_channel = -1;
    guint tmp_last_kicked_time = 0;
    guint dlva_activated_channel_bitmask = 0;
    guint index = 0;
    gboolean isNeedRestartDLVAEngine = FALSE;

    memset(&current_time, 0x00, sizeof(GTimeVal));
    g_get_current_time(&current_time);

    //session_store_list loop start
    iterator = g_list_first(_session_store_list);
    while (iterator != NULL) {
      next = iterator->next;
      
      tmp_dlva_channel = -1;
      tmp_last_kicked_time = 0;

      tmp_dlva_channel = (((WEBRA_SESSION_STORED_DATA*)(iterator->data))->dlva_channel_data);
      tmp_last_kicked_time = ((WEBRA_SESSION_STORED_DATA*)iterator->data)->last_kicked_time;

#if DEBUG_SESSION_STORE_DATA_LIST == 1
      g_message("[SESSION DATA PRINT]");
      g_message("session id: %s", ((WEBRA_SESSION_STORED_DATA*)iterator->data)->sessionid);
      g_message("last kicked time: %d", ((WEBRA_SESSION_STORED_DATA*)iterator->data)->last_kicked_time);
#endif
      if(current_time.tv_sec - ((WEBRA_SESSION_STORED_DATA*)iterator->data)->last_kicked_time > 60) {
#if DEBUG_SESSION_STORE_DATA_LIST == 1
        g_message("[SESSION DATA REMOVED]");
        g_message("session id: %s", ((WEBRA_SESSION_STORED_DATA*)iterator->data)->sessionid);
        g_message("last kicked time: %d", tmp_last_kicked_time);
        g_message("dlva_channel_data: %d", tmp_dlva_channel);
        g_message("[SESSION DATA REMOVED]"); //session is removed by session_kicker
#endif
        if(tmp_dlva_channel >= 0) {
          g_message("close dlvadata: %d", tmp_dlva_channel);
          scm_dlva_detector_setup_close_channel(tmp_dlva_channel);  
          isNeedRestartDLVAEngine = TRUE;
        }
        
        if( iterator->data ) free(iterator->data);
        _session_store_list = g_list_delete_link(_session_store_list, iterator);
      }
      
      iterator = next;
    } //session_store_list loop end
    
    if(isNeedRestartDLVAEngine == TRUE) { // if session is removed by expired.
      dlva_activated_channel_bitmask = 0;
      for(index=0; index<WEBRA_FEATURE_CH; index++) {
        if(webra_db_get_boolean("cam.dva.D%d.act", index) == TRUE) {
          dlva_activated_channel_bitmask |= (1<<index);
        }
      }

      scm_dlva_detector_live_start_chmask(dlva_activated_channel_bitmask);
    }

    sleep(5);
  }
  return FALSE;
}

void *server_health_checker(void* args) {
  gboolean is_https = FALSE;
  uint port = 8080;
  char* protocol = "http";
  char* response_success = NULL;
  char* password = NULL;
  gboolean is_received_response_from_server = FALSE;

  char url[1024] = {0,};
  
  sleep(60*10);

  while(1) {
    sleep(30);

#if defined(_SUPPORT_PSTI)
    password = webra_db_get_string("usr.U0.pass");
    if(strcmp(password, "1234") == 0) {
      //if admin password is not changed, skip health check.
      continue;
    }
#endif

    //initialize flag
    is_received_response_from_server = FALSE;

    is_https = nf_sysdb_get_bool("net.proto.httpson");
    protocol = is_https ? "https" : "http";
    port = nf_sysdb_get_uint("net.proto.webport");

    //make request url
    snprintf(
      url,
      sizeof(url),
      "%s://0.0.0.0:%d/cgi-bin/webra_fcgi.fcgi?api=get_live.live.status",
      protocol, port
    );

    char* userid = nf_sysdb_get_str_nocopy("usr.U0.name");
    char* password = nf_sysdb_get_str_nocopy("usr.U0.pass");

    //get response
    char* response = call_http_request(
      url,
      userid,
      password
    );

    if (response != NULL) {
      response_success = strstr(response, "WEBSVR_ERR_RET_SUCCESS");
      is_received_response_from_server = (response_success != NULL);

      free(response);
    } 
    // 'is_received_response_from_server' is FALSE 
    // when response is NULL 
    // or response is not contains 'WEBSVR_ERR_RET_SUCCESS'.
    if (is_received_response_from_server == FALSE) {
      server_health_check_failed_count++;
      g_message("%s %d server_health_check_failed_count: %d", __FUNCTION__, __LINE__, server_health_check_failed_count);
    } else {
      g_message("%s %d server_health_check_success!: %d", __FUNCTION__, __LINE__, server_health_check_failed_count);
      server_health_check_failed_count = 0;
    }

    if (server_health_check_failed_count > 2) {
      server_health_check_failed_count = 0;
      g_message("%s %d restart!", __FUNCTION__, __LINE__);

      proxy_system("/bin/sh /NFDVR/webra/sbin/httpd.sh restart", 1, 3);
      proxy_system("/bin/sh /NFDVR/onvif/lighttpd/sbin/onvif.sh restart", 1, 3);
    }
  }

  return NULL;
}

  int
webra_host_main()
{
  _mkdir("/tmp/webra/conf");

  webra_log_init();
  zlog_debug(webra_log_get_host_zc(), "webra_host start!");

  webra_host_init();
  webra_host_socket_init();

#if WEBRA_FEATURE_SCM == TRUE
  webra_host_scm_receiver_main();
#endif

  _webra_host_thread_info.thread_run = TRUE;

  // g_thread_create has been deprecated since version 2.32
  // and should not be used in newly-written code. Use g_thread_new() instead.
  // g_thread_create -> g_thread_new

  // _webra_host_thread_info.thread =
  //   g_thread_new("webra_host", (GThreadFunc)webra_host_socket_main, NULL);

  _webra_host_thread_info.thread =
    g_thread_new("webra_host_socket", (GThreadFunc)webra_host_socket_main, NULL);
  _webra_host_thread_info.session_checker_thread =
    g_thread_new("webra_host_session", (GThreadFunc)webra_host_session_checker, NULL);
  _webra_host_thread_info.health_checker_thread =
    g_thread_new("webra_server_health_checker", (GThreadFunc)server_health_checker, NULL);
  g_print("webra_host thread is created. %p\n", _webra_host_thread_info.thread);

  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
