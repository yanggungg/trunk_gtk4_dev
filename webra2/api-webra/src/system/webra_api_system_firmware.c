#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_util_fw_httpfs.h"

#include "evt.h"
#include "scm.h"
#include "iux_afx.h"
#include "nf_util_fw_single.h"

static NF_FW_HTTPFS_CLIENT_PRGT_E fw_verify_status = NF_FW_HTTPFS_PRGT_START;
  static gboolean fw_verify_running = FALSE;
static gboolean fw_update_running = FALSE;
static NF_FW_HTTPFS_PRGT return_prgt;
static guchar curr_verifing_client_ip[32];
static guchar curr_update_client_ip[32];
static char fw_file_name[256];
static gint verify_timer;

static NET_UPDATE_STATE net_update_status_ret;

typedef struct _FWUP_STATE_T {
  int step;
  int nf_state;
  int prepare_valid_noti;
} FWUP_STATE;

typedef enum _WEBBASE_FW_VERIFY_RESULT_E_ {
  FW_VERIFY_RESULT_NOT_RUNNING = -1,
  FW_VERIFY_RESULT_START = 0,
  // 1 ~ 100 : percentage
  FW_VERIFY_RESULT_SUCCESS = 200,
  FW_VERIFY_RESULT_FAIL = 300,
  FW_VERIFY_RESULT_NOT_FOUND = 301,
  FW_VERIFY_RESULT_REQUEST_FAIL = 302,
  FW_VERIFY_RESULT_INVALID_FW = 303,
  FW_VERIFY_RESULT_ALREADY_RUNNING = 400
}WEBBASE_FW_VERIFY_RESULT_E;

typedef enum _WEBBASE_FW_UPGRADE_RESULT_E_ {
  FW_UPGRADE_RESULT_NOT_RUNNING = -1,
  FW_UPGRADE_RESULT_START = 0,
  // 1 ~ 100 : percentage
  FW_UPGRADE_RESULT_FINISH = 200,
  FW_UPGRADE_RESULT_REQ_UPDATE = 300,
  FW_UPGRADE_RESULT_UPDATE = 301,
  FW_UPGRADE_RESULT_APPLY = 302,
  FW_UPGRADE_RESULT_NOT_SUPPORT = 400,
  FW_UPGRADE_RESULT_REJECT = 401,
  FW_UPGRADE_RESULT_ERROR = 402,
  FW_UPGRADE_RESULT_ALREADY_RUNNING = 404
}WEBBASE_FW_UPGRADE_RESULT_E;

static void verify_fw_url_cb(NF_FW_HTTPFS_PRGT *prgt, gpointer context) {
  gchar* result[] = {"start", "continue", "ok", "failed"};
  gchar* err[] = {"noerror", "notfound", "requestfail", "invalidfw"};

  memcpy ( &return_prgt, prgt, sizeof(NF_FW_HTTPFS_PRGT) );
  fw_verify_status = return_prgt.status;
}

static gboolean verify_timeout_cb() {
  fw_verify_status = NF_FW_HTTPFS_PRGT_START;
  fw_verify_running = FALSE;
  memset( curr_verifing_client_ip, 0x00, sizeof(curr_verifing_client_ip));

  return FALSE;
}

static gboolean update_timeout_cb() {
  scm_reboot_by_network();
  return FALSE;
}

static void update_nand_fw_cb(NET_UPDATE_STATE *arg){
  g_message("########################## Firmware update by Nand flash is ready now ##########################");
}

static void update_fw_url_cb(NET_UPDATE_STATE *arg) {
  static gint timer;
  net_update_status_ret.type = arg->type;
  net_update_status_ret.rate = arg->rate;

  switch(arg->type) {
    case NET_FW_FINISH:
    case NET_FW_ERROR:
      timer = 0;
      timer = g_timeout_add(10000, update_timeout_cb, NULL);
      break;
    default:
      if (timer != 0) {
        g_source_remove (timer);
        timer = 0;
      }
      break;
    }
}



////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_server_system_firmware_scm_func()
{
  gchar * filepath = webra_param_string("filepath");

  g_message("***************************\n");
  g_message("FW PATH : %s\n",filepath);
  g_message("***************************\n");

  scm_upgrade_fw(filepath, IRET_FWUP_CMPL);

  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_server_system_verify_fw_url_func()
{
  static NF_FW_HTTPFS_CLIENT_REQ req;
  static char target_version[32 + 1];
  char fileurl[1024];

  memset(&req, 0x00, sizeof(NF_FW_HTTPFS_CLIENT_REQ));

  if(fw_verify_running == TRUE)
  {
  	if( strcmp(curr_verifing_client_ip, webra_host_socket_get_header_remote_host()) != 0 )
  	{
  		//이전 IP와 동일할 경우
      webra_return_uint("result", FW_VERIFY_RESULT_ALREADY_RUNNING);
          	}
  	else if(fw_verify_status == NF_FW_HTTPFS_PRGT_RET_OK)
  	{
  		//verify success
      fw_verify_running = FALSE;
      webra_return_uint("result", FW_VERIFY_RESULT_SUCCESS);
      //webra_return_string("currentVersion", g_strstrip(nf_sysdb_get_str_nocopy("sys.info.swver")));
      webra_return_string("currentVersion", g_strstrip(webra_db_get_string("sys.info.swver")));

      webra_return_string("targetVersion", target_version);
      memset(curr_verifing_client_ip, 0x00, sizeof(curr_verifing_client_ip));
      strncpy(fw_file_name, target_version, sizeof(fw_file_name));

      if(verify_timer != 0)
      {
        g_source_remove(verify_timer);
        verify_timer = 0;
      }
  	}
  	else if(fw_verify_status == NF_FW_HTTPFS_PRGT_RET_FAILED)
  	{
  		//verify fail
      fw_verify_running = FALSE;

      switch( return_prgt.is_error )
      {
        case NF_FW_HTTPFS_PRGT_FILE_NOT_FOUND:
          webra_return_uint("result", FW_VERIFY_RESULT_NOT_FOUND);
          break;
        case NF_FW_HTTPFS_PRGT_NET_REQUEST_FAIL:
          webra_return_uint("result", FW_VERIFY_RESULT_REQUEST_FAIL);
          break;
        case NF_FW_HTTPFS_PRGT_INVALID_FW:
          webra_return_uint("result", FW_VERIFY_RESULT_INVALID_FW);
          break;
        case NF_FW_HTTPFS_PRGT_NO_ERROR:
        default:
          webra_return_uint("result", FW_VERIFY_RESULT_FAIL);
          break;
        }

      memset( curr_verifing_client_ip, 0x00, sizeof(curr_verifing_client_ip));
      if(verify_timer != 0)
      {
        g_source_remove(verify_timer);
        verify_timer = 0;
      }
  	}
    else
    {
      //verifying...
      webra_return_uint("result", return_prgt.current);
    }
  }
  else
  {
    memset(&req, 0x00, sizeof(NF_FW_HTTPFS_CLIENT_REQ));

    //fw verifing start
    memset( target_version, 0x00, sizeof(target_version));
    memset( curr_verifing_client_ip, 0x00, sizeof(curr_verifing_client_ip));
    memcpy( curr_verifing_client_ip, webra_host_socket_get_header_remote_host(), sizeof(curr_verifing_client_ip));

    webra_return_string("currentVersion", g_strstrip(webra_db_get_string("sys.info.swver")));
    memcpy(fileurl, webra_param_string("fileurl"), sizeof(fileurl));
    strncpy(req.url, fileurl, sizeof(fileurl));

    webra_return_uint("result", FW_VERIFY_RESULT_START);

    req.timeout_connect_sec = 30;
    req.cb_func = verify_fw_url_cb;
    req.cb_arg = target_version;
    req.is_debug = FALSE;

    fw_verify_running = TRUE;

    nf_fw_httpfs_request_url(&req);
    verify_timer = g_timeout_add(30000, verify_timeout_cb, NULL);
  }


  return WEBRA_HOST_RETURN_SUCCESS;
}

////////////////////////////////////////////////////////////////////////////////

  WEBRA_HOST_RETURN_CODE
webra_api_server_system_network_fw_update_func()
{
  if(fw_update_running == TRUE)
  {
    //fw verifing already running.
    if ( strcmp(curr_update_client_ip, webra_host_socket_get_header_remote_host()) != 0 )
    {
      g_message("########## already running. ");
      webra_return_uint("result", FW_UPGRADE_RESULT_ALREADY_RUNNING);
    }
    else
    {
      switch(net_update_status_ret.type)
      {
        case NET_FW_FINISH:
          fw_update_running = FALSE;
          g_message("########## firmware update success. ");
          webra_return_uint("result", FW_UPGRADE_RESULT_FINISH);
          memset(curr_update_client_ip, 0x00, sizeof(curr_update_client_ip));
          scm_reboot_by_network();
          break;
        case NET_FW_ERROR:
          fw_update_running = FALSE;
          g_message("########## firmware update fail. ");
          webra_return_uint("result", FW_UPGRADE_RESULT_ERROR);
          memset(curr_update_client_ip, 0x00, sizeof(curr_update_client_ip));
          scm_reboot_by_network();
          break;
        case NET_FW_REJECT:
          fw_update_running = FALSE;
          g_message("########## firmware update reject. ");
          webra_return_uint("result", FW_UPGRADE_RESULT_REJECT);
          break;
        case NET_FW_APPLY:
          g_message("########## firmware update apply. ");
          webra_return_uint("result", FW_UPGRADE_RESULT_APPLY);
          break;
        case NET_FW_NOTSUPPORT:
          fw_update_running = FALSE;
          g_message("########## firmware request update. ");
          webra_return_uint("result", FW_UPGRADE_RESULT_NOT_SUPPORT);
          break;
        case NET_FW_REQ_UPDATE:
          g_message("########## firmware request update.");
          webra_return_uint("result", FW_UPGRADE_RESULT_REQ_UPDATE);
          break;
        case NET_FW_UPDATE:
          g_message("########## firmware updating... ");
          webra_return_uint("result", net_update_status_ret.rate);
          break;
        default:
          fw_update_running = FALSE;
          g_message("########## firmware update fail. ");
          webra_return_uint("result", FW_UPGRADE_RESULT_ERROR);
          memset(curr_update_client_ip, 0x00, sizeof(curr_update_client_ip));
          break;
      }
    }
  }
  else
  {
    //fw updating start new.
    memset(curr_update_client_ip, 0x00, sizeof(curr_update_client_ip));
          memcpy(curr_update_client_ip, webra_host_socket_get_header_remote_host(), sizeof(curr_update_client_ip));

    fw_update_running = TRUE;
          webra_return_uint("result", FW_UPGRADE_RESULT_START);
          scm_upgrade_fw_network(webra_param_string("fileurl"), fw_file_name, update_fw_url_cb, NULL);
        }

  return WEBRA_HOST_RETURN_SUCCESS;
}
////////////////////////////////////////////////////////////////////////////////
////////// nand fw update...
  WEBRA_HOST_RETURN_CODE
webra_api_server_system_nand_fw_update_clear_func() {
  nf_fw_update_check_clear();
  nf_fw_update_clear();

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_server_system_nand_fw_update_check_func(){
  guint result = 0;

  result = nf_fw_update_check();

  // switch(result) {
  //   case NF_FWUP_STATUS_DONE :
  //   webra_return_uint("result", NF_FWUP_STATUS_DONE);
  //   break;
  // case NF_FWUP_STATUS_FAIL :
  //   webra_return_uint("result", NF_FWUP_STATUS_FAIL);
  //   break;
  // case NF_FWUP_STATUS_UPGRADE :
  //   webra_return_uint("result", NF_FWUP_STATUS_UPGRADE);
  //   break;
  // case NF_FWUP_STATUS_UPGRADE_DONE :
  //   webra_return_uint("result", NF_FWUP_STATUS_UPGRADE_DONE);
  //   break;
  // case NF_FWUP_STATUS_UPGRADE_FAIL :
  //   webra_return_uint("result", NF_FWUP_STATUS_UPGRADE_FAIL);
  //   break;
  // case NF_FWUP_STATUS_DB_FAIL :
  //   webra_return_uint("result", NF_FWUP_STATUS_DB_FAIL);
  //   break;
  // case NF_FWUP_STATUS_UPGRADE_NET :
  //   webra_return_uint("result", NF_FWUP_STATUS_UPGRADE_NET);
  //   break;
  // case NF_FWUP_STATUS_UPGRADE_NET_DONE :
  //   webra_return_uint("result", NF_FWUP_STATUS_UPGRADE_NET_DONE);
  //   break;
  // case NF_FWUP_STATUS_UPGRADE_NET_FAIL :
  //   webra_return_uint("result", NF_FWUP_STATUS_UPGRADE_NET_FAIL);
  //   break;
  // case NF_FWUP_STATUS_NET_DB_FAIL :
  //   webra_return_uint("result", NF_FWUP_STATUS_NET_DB_FAIL);
  //   break;
  // default:
  //   webra_return_uint("result", NF_FWUP_STATUS_DONE);
  //   break;
  // }
  webra_return_uint("result", result);

  return WEBRA_HOST_RETURN_SUCCESS;
}


  WEBRA_HOST_RETURN_CODE
webra_api_server_system_nand_fw_update_upgrade_func(){
  char urlName[256] = {0, };
  guint result = 0;

  memset(urlName, 0x00, sizeof(urlName));

  snprintf(urlName, sizeof(urlName), "%s", webra_param_string("urlName"));

  g_message("SCM_FWUP [STAGE5] browser called upgrade. url=[%s]", urlName);
  result = scm_upgrade_fw_network(urlName, urlName, update_nand_fw_cb, NULL);

  if(result == -1) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_server_system_nand_fw_update_backup_func(){
  char urlName[256] = {0, };
  guint result = 0;

  memset(urlName, 0x00, sizeof(urlName));

  snprintf(urlName, sizeof(urlName), "%s", webra_param_string("urlName"));

  g_message("SCM_FWUP [STAGE4] browser called backup. url=[%s]", urlName);
  result = scm_prepare_upgrade_data_backup(urlName, IRET_SCM_PREPARE_FWUP_DATABACKUP);

  if(result == -1) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_server_system_nand_fw_update_validate_func(){
  char urlName[256] = {0, };
  guint result = 0;

  memset(urlName, 0x00, sizeof(urlName));

  snprintf(urlName, sizeof(urlName), "%s", webra_param_string("urlName"));

  g_message("SCM_FWUP [STAGE3] browser called validate. url=[%s]", urlName);
  result = scm_prepare_upgrade_validate_check_url(urlName, IRET_SCM_PREPARE_FWUP_VALIDATE);

  if(result == -1) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_server_system_nand_fw_update_open_func(){

  g_message("SCM_FWUP [STAGE2] browser called open, sending INFY_SCM_PREPARE_FWUP_OPEN");
  cmm_send_message(CMMPT_EVT, INFY_SCM_PREPARE_FWUP_OPEN, 1, 0, 0);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_server_system_nand_fw_update_prepare_func(){
  g_message("SCM_FWUP [STAGE1] browser called prepare, sending IREQ_SCM_CONFIRM_FWUP_BY_WEB");
  cmm_send_message(CMMPT_EVT, IREQ_SCM_CONFIRM_FWUP_BY_WEB, 0, 0, 0);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_server_system_nand_fw_update_reboot_func()
{
  scm_reboot_system(RR_FWUP, 5000);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_server_system_nand_fw_update_all_in_one_func()
{
   char filepath[256] = {0, }, mntpath[256] = {0,}, real_location[256] = {0,};
   guint result = 0, status =0 , i = 0, j = 0, mntpath_len=0;
   gchar ** splited;

   g_message("%s [ %d ] start", __FUNCTION__, __LINE__);

   memset(filepath, 0x00, sizeof(filepath));
   memset(mntpath, 0x00, sizeof(mntpath));
   memset(real_location, 0x00, sizeof(real_location));

   snprintf(mntpath, sizeof(mntpath), "%s", NET_FWUP_MOUNT_DIR_NAME);
   snprintf(filepath, sizeof(filepath), "%s", webra_param_string("filepath"));

     splited = g_strsplit(filepath, "/", -1);
     while( splited[i] != 0 ){
       i++;
     }
     i--;

     while( mntpath[j] != 0 ){
       real_location[j] = mntpath[j];
       j++;
     }

     real_location[j] = '/';
     mntpath_len = ++j;
     j=0;
     while( splited[i][j] != 0 ){
       real_location[mntpath_len+j] = splited[i][j];
       j++;
     }
     
    // webra_return_string("filepath", filepath);
    // webra_return_uint("index ", i);
    // webra_return_string("last_token", splited[i]);
    // webra_return_string("real_location", real_location);
   
   cmm_send_message(CMMPT_EVT, IREQ_SCM_128MB_REMOTE_UPDATE_ALLINONE, 0, 0, 0);
   status = scm_prepare_web_128MB_upgrade_allinone(real_location);

   webra_return_uint("status", status);
   

  return WEBRA_HOST_RETURN_SUCCESS;
}



 WEBRA_HOST_RETURN_CODE
webra_api_server_system_nand_fw_mntinfo_func()
{
  char mntpath[256] = {0,};
  gint status = 0;

  memset(mntpath, 0x00, sizeof(mntpath));

  status = nf_fw_network_upgrade_hdd_init(mntpath, sizeof(mntpath));

  webra_return_string("mntpath", mntpath);
  webra_return_uint("status", status);

  return WEBRA_HOST_RETURN_SUCCESS;
}


