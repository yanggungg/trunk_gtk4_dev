#include "nf_common.h"
#include "nf_api_disk.h"
#include "nf_webra.h"
#include "nf_sysman.h"
#include "nf_network.h"
#include "scm.h"
#include "webra_feature.h"
#include "qry.h"
#include "nf_util_fw_hdd.h"
#include "nf_util_fw.h"

#include <arpa/inet.h>
#include <sys/un.h>
#include <sys/errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <time.h>
#include <nf_hw.h>
#include <math.h>

/* Object signals and args */
enum
{
  LAST_SIGNAL
};

enum
{
  PROP_0,
  LAST_PROP
  /* FILL ME */
};

#define RTSPPORT

//#define _DEBUG_LIVE_LOG

GTimeVal gtime;

static GMutex *cstack_mutex = NULL;
static gint _dvr_disconnect = 0;

static void nf_webbase_class_init     (NfWebbaseClass * klass);
static void nf_webbase_instance_init  (GTypeInstance * instance, gpointer g_class);
static void nf_webbase_set_property   (GObject * object, guint prop_id, const GValue * value, GParamSpec * pspec);
static void nf_webbase_get_property   (GObject * object, guint prop_id, GValue * value, GParamSpec * pspec);
static void nf_webbase_dispose        (GObject * object);
static void nf_webbase_finalize       (GObject * object);
static GObjectClass         *parent_class = NULL;
static NfWebbase            *_nf_webbase = NULL;
////////////////////////////////////////////////////////////////////////////////
static char * _fileserver = "/NFDVR/webra/htdocs/uds/.udsfile";
static char * _DVRLangListFilePath = "/NFDVR/webra/htdocs/info/langlist.js";
static char * _DVRinfoFilePath = "/NFDVR/webra/htdocs/info/info.js";
static char * _WEBinfoFilePath = "/NFDVR/webra/conf/webinfo.conf";
static char * _WEBmairInfoFilePath = "/NFDVR/webra/conf/make_webinfo.sh";
static char * _WEBauthFilePath = "/NFDVR/webra/conf/auth_require_list.conf";
static char * _DVRauthFilePath = "/NFDVR/webra/passwd/.passwd";
static char * _dvrStaticInfoPath = "/NFDVR/webra/htdocs/content/staticInfo.json";
static char * _dvrDynamicInfoPath = "/NFDVR/webra/htdocs/content/dynamicInfo.json";


////////////////////////////////////////////////////////////////////////////////
static void     _webbase_socket_release(NfWebbase *self, gint socket);
static void     _webbase_pop_func (NfWebbase *self, gint fd);
static gint     _webbase_accept(NfWebbase *self);
static void     _webbase_receive (NfWebbase *self);
static gint     _webbase_net_init(NfWebbase *self);
static void     _webbase_select_init (NfWebbase *self);
static void     _webbase_thread_func (NfWebbase *self);
static gint     _webbase_queue_init(WEBBASE_QUEUE *q);

static void     _webbase_live_log_release(void);
static void     _webbase_webserver_restart(void);
static gboolean _webbase_tmpdir_create(void);
static gint     _webbase_get_disk_info(void);

static void     _webbase_sysdbchange_make_infofile(NF_NOTIFY_INFO *pinfo, gpointer data);
static gint     _webbase_dvrReady_info(void);
static gboolean _webbase_dvrDisconnect_change(void);
static void     _webbase_live_status_cstack_init(void);
static gint     _webbase_live_status_isEmpty(void);
static gint     _webbase_live_status_isFull(void);
static guint    _webbase_live_status_cstack_length(void);
static void     _webbase_live_status_cstack_push(WEBBASE_LIVE_STATUS status);
static void     _webbase_live_status_live_status_cb_func(NF_NOTIFY_INFO *pinfo, gpointer data);
static void     _webbase_time_change_cb_func(NF_NOTIFY_INFO *pinfo, gpointer data);
static void     _webbase_live_status_cstack_update(WEBBASE_LIVE_STATUS status);
static WEBBASE_LIVE_STATUS _webbase_live_status_cstack_pop(void);
static WEBBASE_LIVE_STATUS _webbase_live_status_cstack_get_position_read(gint idx);
////////////////////////////////////////////////////////////////////////////////

#define WEBBASE_SCM_MSG_DEBUG
void WEB_DEBUG(char *msg) {
  printf("\n\033[1;49;34m");
  printf("[WebRA] ");
  printf("\033[0m");
  printf("%s\n", msg);
}

#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
////////////////////////////////////////////////////////////////////////////////
// Connect to SCM
typedef struct _WEBBASE_SCM_MSG_RECIVER_T {
  int thread_init;
  int thread_run;
  GThread* thread;
} WEBBASE_SCM_MSG_RECIVER;
static WEBBASE_SCM_MSG_RECIVER web_scm_msg_reciver;

typedef struct _WEBBASE_SCM_MSG_NODE_T {
  int index;
  WEB_SCM_MSG msg;
  struct _WEBBASE_SCM_MSG_NODE_T* prev;
  struct _WEBBASE_SCM_MSG_NODE_T* next;
  int ttl;
} WEB_SCM_MSG_NODE;

typedef struct _WEBBASE_SCM_MSG_LIST_T {
  WEB_SCM_MSG_NODE *head;
  WEB_SCM_MSG_NODE *tail;
  int list_size;
  int tail_index;
} WEBBASE_SCM_MSG_LIST;

// this variable protected by MUTEX (mutex_scm_msg_list)
WEBBASE_SCM_MSG_LIST scm_msg_list;

static GMutex *mutex_scm_msg_list = NULL;

int malloc_cnt = 0,
    free_cnt = 0;

static int g_agr_policy = 0;
static int g_dev_block = 0;

  static void
_scm_msg_list_mutex_init() {
  g_assert (mutex_scm_msg_list == NULL);
  mutex_scm_msg_list = g_mutex_new();

  return;
}

  static void
_webbase_scm_msg_reciver_init(GThread* self) {
  WEB_DEBUG("SCM MSG RECIVER INIT");

  scm_msg_list.head = NULL;
  scm_msg_list.tail = NULL;
  scm_msg_list.list_size = 0;
  scm_msg_list.tail_index = 0;

  _scm_msg_list_mutex_init();

  while ( is_iux_initialized() != 1 ) {
    sleep(1);
  }

  while ( cmm_mount_on_thread(self) != 0) {
    WEB_DEBUG("try cmm_mount_on_thread again.");
    sleep(1);
  }

#if WEB_MODEL_TYPE == IPX_L || WEB_MODEL_TYPE == IPX_P || WEB_MODEL_TYPE == IPX_VE || WEB_MODEL_TYPE == IPX_ECO

#else
  //regist cmm port & call id.
  scm_regi_cmmport(WHOS_WEB, web_scm_msg_reciver.thread);
  scm_regi_callid(WHOS_WEB, _nf_webbase->thread);
#endif

  WEB_DEBUG("SCM MSG RECIVER MOUNTED.");
  web_scm_msg_reciver.thread_init = TRUE;
}

  static WEB_SCM_MSG_NODE*
_webbase_get_last_scm_msg_ptr() {
  return scm_msg_list.tail;
}

  static int
_is_nf_notify(CMM_MESSAGE_T *pmsg) {
  return (pmsg->msgid >= INFY_NFNOTIFY_MIN) && (pmsg->msgid <= INFY_NFNOTIFY_MAX);
}

  static int
_extract_nfnotify_from_msg(CMM_MESSAGE_T *msg, char *dest_data) {
  NF_NOTIFY_INFO *src = (NF_NOTIFY_INFO *)msg->data;
  int ret = FALSE;
  memset(dest_data, 0x00, sizeof(dest_data));

  switch (src->type) {
    case NF_NOTIFY_PARAM:

      sprintf(dest_data, "&param_0=%d&param_1=%d&param_2=%d&param_3=%d",
        src->d.params[0], src->d.params[1], src->d.params[2], src->d.params[3] );
      ret = TRUE;
      break;

    case NF_NOTIFY_CHMAP:
      sprintf(dest_data, "&chmap=%s", src->c.chmap);
      ret = TRUE;
      break;

    case NF_NOTIFY_POINTER:
      sprintf(dest_data, "&ptrlen=%d", src->p.len);
      break;

    default:
      ret = FALSE;
      break;
  }
  //tmp_msg

  return ret;
}

// in nfgui/services/uxm.c
// memory free : malloced data from nf notify
  static int
_free_nfnotify_data(CMM_MESSAGE_T *pmsg)
{
  NF_NOTIFY_INFO *src;

  if (_is_nf_notify(pmsg)) {
    src = (NF_NOTIFY_INFO *)pmsg->data;
    if (src->type == NF_NOTIFY_POINTER) {
        ifree(src->p.ptr);
    }
  }

  return 0;
}

// _uxm_event_handler in nfgui/services/uxm.c
  static int
_webbase_translate_scm_msg_to_string(CMM_MESSAGE_T *msg, char *dest_data) {

  int ret = FALSE,
      id = msg->msgid;
  char tmp_msg[MAX_SCM_MSG_DATA_SIZE];
  memset(tmp_msg, 0x00, sizeof(tmp_msg));
  
  switch(msg->msgid) {
    case IRET_SCM_PREPARE_FWUP_VALIDATE:
      g_message("[%s] [%d] VALIDATE SCM IN", __FUNCTION__,__LINE__);
      set_change_upgrade_prepare_fwup_validate(msg->param);
      break;
  }

#if 0
  if (0x1000 <= id && id < INFY_NFNOTIFY_MIN) {
    ///////////////////////////////////////////////////////////
    // NOTIFY (NFY) message         (bitmask : 0x00001000)
    // 1st group : UI NOTIFY.

  } else if (INFY_NFNOTIFY_MIN <= id && id < INFY_MAX_GROUP) {
    ///////////////////////////////////////////////////////////
    // NOTIFY (NFY) message         (bitmask : 0x00001000)
    // 2nd group : NF NOTIFY.

    _extract_nfnotify_from_msg(msg, tmp_msg);

  } else if (IREQ_CFRM_DATA_DELETE_FAIL <= id && id < IREQ_MAX_GROUP) {
    ///////////////////////////////////////////////////////////
    // REQUEST (REQ) message          (bitmask : 0x00002000)

  } else if (IRPL_CFRM_DATA_DELETE_FAIL <= id && id < IRPL_MAX_GROUP) {
    ///////////////////////////////////////////////////////////
    // REPLY (RPL) message        (bitmask : 0x00004000)

  } else if (IRET_SCM_UPGRADE_FW <= id && id < 0x8FFF) {
    ///////////////////////////////////////////////////////////
    // RETURN (RET) msessages

  }
#endif

  // switch(msg->msgid) {

  // //////////////////////////////////////////////////////////
  // // NF_NOTIFY MSGs
  // {
  //   NF_NOTIFY_INFO *src;

  // if (_is_nf_notify(pmsg)) {
  //   src = (NF_NOTIFY_INFO *)pmsg->data;
  //   if (src->type == NF_NOTIFY_POINTER) {
  //       ifree(src->p.ptr);
  //   }
  // }

  //   // ignore
  //   case INFY_IPCAM_REC_NOTIFY:
  //   case INFY_ENC_NOTIFY:
  //   case INFY_DISPLAY_NOTIFY:
  //     break;

  //   // without data
  //   case INFY_SYSDB_CHANGE_NOTIFY:
  //   case INFY_NETDB_CHANGE_NOTIFY:
  //   case INFY_AUDDB_CHANGE_NOTIFY:
  //   case INFY_DSKDB_CHANGE_NOTIFY:
  //   case INFY_CAMDB_CHANGE_NOTIFY:
  //   case INFY_RECDB_CHANGE_NOTIFY:
  //   case INFY_ALARM_NOTIFY:
  //   case INFY_PND_HUB_NOTIFY:
  //   case INFY_WAN_NOTIFY:
  //   case INFY_DDNS_NOTIFY:
  //   case INFY_WRITEFAIL_NOTIFY:
  //   case INFY_POE_PORT_NOTIFY:
  //   case INFY_DVRLOGINFAIL_NOTIFY:
  //   case INFY_NETLOGINFAIL_NOTIFY:
  //   case INFY_NET_RXTX:
  //   case INFY_BUZZER_NOTIFY:
  //   case INFY_IP_CHANGED_NOTIFY:
  //   case INFY_SYSTEM_DATA_LOAD_NOTIFY:
  //     break;

  //   // with data
  //   case INFY_CAM_TITLE_NOTIFY:
  //     break;
  //   case INFY_NOVIDEO_NOTIFY:
  //     break;
  //   case INFY_NET_NOTIFY:
  //     break;
  //   case INFY_DISK_USAGE_NOTIFY:
  //     break;
  //   case INFY_DISK_FULL_NOTIFY:
  //     break;
  //   case INFY_DISK_OW_NOTIFY:
  //     break;
  //   case INFY_USRDB_CHANGE_NOTIFY:
  //     break;
  //   case INFY_ALMDB_CHANGE_NOTIFY:
  //     break;
  //   case INFY_ACTDB_CHANGE_NOTIFY:
  //     break;
  //   case INFY_DSPDB_CHANGE_NOTIFY:
  //     break;
  //   case INFY_COVERT_NOTIFY:
  //     break;
  //   case INFY_SMART_ERROR_NOTIFY:
  //     break;
  //   case INFY_ANALOG_REC_NOTIFY:
  //     break;
  //   case INFY_VLOSS_NOTIFY:
  //     break;
  //   case INFY_SENSOR_NOTIFY:
  //     break;
  //   case INFY_MOTION_NOTIFY:
  //     break;
  //   case INFY_PND_NOTIFY:
  //     break;
  //   case INFY_PND_RATE_NOTIFY:
  //     break;
  //   case INFY_EXHAUST_NOTIFY:
  //     break;
  //   case INFY_NODISK_NOTIFY:
  //     break;
  //   case INFY_SMART_WARN_NOTIFY:
  //     break;
  //   case INFY_SYSFAN_NOTIFY:
  //     break;
  //   case INFY_TEMPERATURE_NOTIFY:
  //     break;
  //   case INFY_POE_NOTIFY:
  //     break;
  //   case INFY_POE_HUB_NOTIFY:
  //     break;
  //   case INFY_AUDIOCH_NOTIFY:
  //     break;
  //   case INFY_MICOUT_NOTIFY:
  //     break;
  // }

  // //////////////////////////////////////////////////////////
  // // INFY MSGs
  // {
  //   // ignore message

  //   // without data
  //   case INFY_PLAYBACK_STARTED:
  //   case INFY_DISP_IP_CAMERA_INFO:
  //   case INFY_DISP_INT_DISK_INFO:
  //   case INFY_DISP_ODD_INFO:
  //   case INFY_DISP_EXT_STORAGE_INFO:
  //   case INFY_VERIFY_RATE:
  //   case INFY_CFRM_UNC_ERROR_DETECTED:
  //   case INFY_FORMAT_CMPL:
  //   case INFY_RECOVERY_CMPL:
  //   case INFY_RTL_SET_CMPL:
  //   case INFY_PASSWD_INIT_BY_WEB:
  //   case INFY_CALENDAR_CLOSED:
  //   case INFY_QUERY_NO_VIDEODATA:
  //   case INFY_QUERY_SUCCESS:
  //   case INFY_QUERY_OVER:
  //   case INFY_QUERY_ERROR:
  //   case INFY_BURN_ERASING:
  //   case INFY_BURN_EXTRACTING:
  //   case INFY_BURN_PROG:
  //   case INFY_BURN_ERROR:
  //   case INFY_BURN_SUCCESS:
  //   case INFY_BURN_CANCEL:
  //   case INFY_FWUP_RATE:
  //   case INFY_MEDIA_STATUS_CHANGED:
  //   case INFY_DATA_DELETE_RATE:
  //   case INFY_ERASE_CH_RATE:
  //   case INFY_RECOVERY_RATE:
  //   case INFY_RTL_SET_RATE:
  //   case INFY_FORMAT_RATE:
  //   case INFY_TML_UNSET_SECTION:
  //   case INFY_TML_DATE_CHANGED:
  //   case INFY_TML_PLAY_CHANGED:
  //   case INFY_TML_START_CHANGED:
  //   case INFY_TML_END_CHANGED:
  //   case INFY_TML_DOUBLE_CLICKED:
  //   case INFY_TML_SCROLL_UP:
  //   case INFY_TML_SCROLL_DOWN:
  //   case INFY_DISP_WAN_IP:
  //   case INFY_IPCAM_RESET_BEGIN:
  //   case INFY_IPCAM_RESET_END:
  //   case INFY_IPCAM_RESET_PENDING:
  //   case INFY_IPCAM_RESET_REQ_FAIL:
  //   case INFY_IPCAM_RESET_TIMEOUT:
  //   case INFY_IPCAM_CALIBRATION_BEGIN:
  //   case INFY_IPCAM_CALIBRATION_END:
  //   case INFY_IPCAM_CALIBRATION_PENDING:
  //   case INFY_IPCAM_CALIBRATION_REQ_FAIL:
  //   case INFY_IPCAM_CALIBRATION_TIMEOUT:
  //   case INFY_IPCAM_ONEPUSH_BEGIN:
  //   case INFY_IPCAM_ONEPUSH_END:
  //   case INFY_IPCAM_ONEPUSH_PENDING:
  //   case INFY_IPCAM_ONEPUSH_REQ_FAIL:
  //   case INFY_IPCAM_ONEPUSH_TIMEOUT:
  //   case INFY_THUMBNAIL_CMPL_OBJ:
  //   case INFY_THUMBNAIL_TOTALLY_CMPL:
  //   case INFY_ALT_EXPIRED:
  //   case INFY_RECOVERY_EXPIRED:
  //   case INFY_DIV_CHANGE:
  //   case INFY_PB_IMAGE_STATUS:
  //   case INFY_PB_PLAY_STATUS:
  //   case INFY_USER_LOGON:
  //   case INFY_LANG_CHANGED:
  //   case INFY_VWND_RUN_ALL_EVENT:
  //   case INFY_VWND_STOP_ALL_EVENT:
  //   case INFY_VWND_RUN_RIGHT_PRESS:
  //   case INFY_VWND_STOP_RIGHT_PRESS:
  //   case INFY_VWND_CHANGE_BORDER:
  //   case INFY_VWND_DRAW_FOCUS:
  //   case INFY_CAPTURE_IMAGE:
  //   case INFY_CAM_TITLE_CHANGED:
  //   case INFY_PANIC_REC_STATUS:
  //   case INFY_GET_DDNS_STATUS:
  //   case INFY_QC_TEST_SET_BUTTON:
  //   case INFY_QC_TEST_INFO_ADD:
  //   case INFY_QC_TEST_INFO_CLEAR:
  //   case INFY_VWND_ERASE_FOCUS:
  //     break;

  //   // with data
  //   case INFY_INIT_LIVEVIEW:

  //     break;
  // }

  // //////////////////////////////////////////////////////////
  // // IREQ MSGs
  // {
  //   // ignore message
  //   case IREQ_CFRM_NODISK_DETECTED:
  //     break;

  //   // without data
  //   case IREQ_FACTORY_DEFAULT:
  //   case IREQ_BOOT_ERROR:
  //   case IREQ_BOOT_SMART_ERROR:
  //   case IREQ_BOOT_NODISK:
  //   case IREQ_BOOT_DISK_CONFLICT:
  //   case IREQ_BOOT_DISK_ADDED:
  //   case IREQ_BOOT_DISK_REMOVED:
  //   case IREQ_BOOT_DISK_CHANGED:
  //   case IREQ_BOOT_DISK_NEED_FORMAT:
  //   case IREQ_BOOT_FORMAT_RCVR:
  //   case IREQ_BOOT_ENFORCE_FORMAT:
  //   case IREQ_PASSWD_INIT:
  //   case IREQ_NET_FWUP:
  //   case IREQ_DETECTED_NEWFW:
  //     break;

  //   // with data
  //   case IREQ_CHANGE_LANG:
  //     break;
  //   case IREQ_UI_LOCK:
  //     break;
  //   case IREQ_BOARD_CONFIRM:
  //     break;
  //   case IREQ_UI_UNLOCK:
  //     break;
  // }

  // //////////////////////////////////////////////////////////
  // // IRPL MSGs
  // {
  //   // ignore message

  //   // without data
  //   case IRPL_TML_GET_DATA:
  //     break;

  //   // with data
  // }

  // //////////////////////////////////////////////////////////
  // // IRET MSGs
  // {
  //   // without data
  //   case IRET_SCM_SHUTDOWN:
  //   case IRET_SCM_SHUTDOWN_CAM_CHANGE:
  //   case IRET_SCM_SHUTDOWN_SIGNAL_CHANGE:
  //   case IRET_SCM_SHUTDOWN_HD_SPOT_CHANGE:
  //   case IRET_OPEN_ARCH_MANAGER:
  //   case IRET_SCM_FORMAT_STORAGE:
  //   case IRET_SCM_ERASE_CH:
  //   case IRET_SCM_APPLY_NETINFO:
  //   case IRET_SCM_APPLY_NETINFO2:
  //   case IRET_SCM_DHCP_RENEW:
  //   case IRET_ARCH_VERIFY:
  //   case IRET_SCM_ENTER_CAMUP_MODE:
  //   case IRET_SCM_REG_RTSP:
  //   case IRET_SCM_RMV_RTSP:
  //   case IRET_SCM_REG_WEB:
  //   case IRET_SCM_RMV_WEB:
  //   case IRET_SCM_REG_DDNS:
  //   case IRET_SCM_TST_DDNS:
  //   case IRET_RESTART_SERVICE:
  //   case IRET_FACTORY_DEFAULT_NOTIFY:
  //   case IRET_SYSTEM_DATA_LOAD_NOTIFY:
  //   case IRET_SCM_UPGRADE_FW:
  //   case IRET_SCM_CHANGE_SYSTEM_TIME:
  //   case IRET_SCM_DCONFIG_MODE:
  //     break;

  //   // with data
  //   case IRET_BOOTWND_OPENED:
  //     break;
  //   case IRET_SCM_BOOTUP_SYSTEM:
  //     break;
  //   case IRET_BOOTWND_CLOSED:
  //     break;
  // }

  // //////////////////////////////////////////////////////////
  // default:
  //   break;
  // }
  

  _free_nfnotify_data(msg);

  if (msg->dyn_data && msg->data) {
    ifree(msg->data);
  }

  snprintf(dest_data , sizeof(char)*MAX_SCM_MSG_DATA_SIZE,  "%s", tmp_msg);

  return ret;
}

  static int
_webbase_put_scm_msg(CMM_MESSAGE_T *msg) {

  WEB_SCM_MSG_NODE  *new_node,
                    *last_node;

  new_node = malloc(sizeof(WEB_SCM_MSG_NODE));
  if (new_node == NULL) {
    WEB_DEBUG("_webbase_put_scm_msg fail!! OUT OF MEMORY.");
    return FALSE;
  }
  malloc_cnt += 1;
  g_message("[%s] [%d] ",__FUNCTION__, __LINE__);

  memset(new_node, 0x00, sizeof(WEB_SCM_MSG_NODE));

  last_node = _webbase_get_last_scm_msg_ptr();

  if (last_node == NULL) {
    // header
    scm_msg_list.head = new_node;
    scm_msg_list.tail = new_node;
  } else {
    last_node->next = new_node;
    new_node->prev = last_node;
    scm_msg_list.tail = new_node;
  }

  // msg cpy
  new_node->msg.msgid = msg->msgid;
  new_node->msg.param = msg->param;
  new_node->msg.dyn_data = msg->dyn_data;
  new_node->msg.index = scm_msg_list.tail_index;
  _webbase_translate_scm_msg_to_string(msg, &(new_node->msg.data));
  new_node->ttl = SCM_MSG_TTL;
  new_node->index = scm_msg_list.tail_index;

  scm_msg_list.list_size += 1;
  scm_msg_list.tail_index += 1;
  scm_msg_list.tail_index %= MAX_SCM_MSG_INDEX;

  return TRUE;
}

// return
// 0 ~ MAX_SCM_MSG_INDEX : msg's index
// if no msg in queqe, return first queue index
// -1 : msg queue initializing.
  int
webbase_get_scm_msg(int index, WEB_SCM_MSG *msg) {
  int ret;
  WEB_SCM_MSG_NODE *curr_node;

  if ( web_scm_msg_reciver.thread_init == FALSE) {
    return -1;
  }

  if (msg == NULL) {
    return FALSE;
  }

  memset(msg, 0x00, sizeof(WEB_SCM_MSG));

  g_mutex_lock(mutex_scm_msg_list);

  curr_node = scm_msg_list.head;

  while( curr_node != NULL ) {
    if (curr_node->index == index) {
      memcpy(msg, &(curr_node->msg), sizeof(WEB_SCM_MSG));
      break;
    } else {
      curr_node = curr_node->next;
    }
  }

  if (curr_node) {
    ret = index;
  } else {
    memcpy(msg, &(scm_msg_list.head->msg), sizeof(WEB_SCM_MSG));
    ret = scm_msg_list.head->index;
  }

  g_mutex_unlock(mutex_scm_msg_list);

  return ret;
}

  int
webbase_get_scm_msg_first_index() {
  int ret;

  g_mutex_lock(mutex_scm_msg_list);
  if (scm_msg_list.head == NULL) {
    ret = -1;
  } else {
    ret = scm_msg_list.head->index;
  }
  g_mutex_unlock(mutex_scm_msg_list);

  return ret;
}

  int
webbase_get_scm_msg_last_index() {
  int ret;

  g_mutex_lock(mutex_scm_msg_list);
  if (scm_msg_list.tail == NULL) {
    ret = -1;
  } else {
    ret = scm_msg_list.tail_index;
  }
  g_mutex_unlock(mutex_scm_msg_list);

  return ret;
}

  static void
_webbase_set_scm_msg_ttl() {

  WEB_SCM_MSG_NODE* curr_node;

  curr_node = scm_msg_list.head;

  while (curr_node != NULL) {
    curr_node->ttl -= 1;
    curr_node = curr_node->next;
  }
}

  static void
_webbase_delete_scm_msg() {

  WEB_SCM_MSG_NODE  *curr_node,
                    *tmp_node;

  curr_node = scm_msg_list.head;

  while (curr_node != NULL) {
    if (curr_node->ttl < 0) {
      // delete this node
      tmp_node = curr_node;
      if (tmp_node->prev == NULL && tmp_node->next == NULL) {
        scm_msg_list.head = NULL;
        scm_msg_list.tail = NULL;
      }
      if (tmp_node->prev) {
        if (tmp_node->next) {
          tmp_node->prev->next = tmp_node->next;
        } else {
          tmp_node->prev->next = NULL;
          scm_msg_list.tail = tmp_node->prev;
        }
      }
      if (tmp_node->next) {
        if (tmp_node->prev) {
          tmp_node->next->prev = tmp_node->prev;
        } else {
          tmp_node->next->prev = NULL;
          scm_msg_list.head = tmp_node->next;
        }
      }

      curr_node = curr_node->next;
      scm_msg_list.list_size -= 1;
      free_cnt += 1;
      free(tmp_node);
    } else {
      curr_node = curr_node->next;
    }
  }
}
/*
typedef struct _CMM_MESSAGE_T {
  CMMPORT sender;
  IMSG  msgid;
  int   param;
  bool  dyn_data;
  void  *data;
} CMM_MESSAGE_T;
*/
  static void
_webbase_print_scm_msg_queue_state() {
  WEB_SCM_MSG_NODE *curr_node;

  curr_node = scm_msg_list.head;

  WEB_DEBUG("\n\n\nSCM MSG QUEUE STATUS");
  printf("-----------------------------\n");
  printf("INDEX TTL MSGID   PARAM  DNY DATASTRING\n");
  printf("-----------------------------\n");
  while(curr_node != NULL) {
    printf("%5d %3d %5x %9d %2d   %s\n",
          curr_node->index,
          curr_node->ttl,
          curr_node->msg.msgid,
          curr_node->msg.param,
          curr_node->msg.dyn_data,
          curr_node->msg.data);
    curr_node = curr_node->next;
  }
  printf("-----------------------------\n");

  return;
}

  static void
_webbase_scm_msg_reciver_thread() {
  CMM_MESSAGE_T msg;
  WEB_SCM_MSG web_msg;
  int remain_msg,
      i;

  WEB_DEBUG("SCM MSG RECIVER THREAD START");

  _webbase_scm_msg_reciver_init(web_scm_msg_reciver.thread);

  while (1) {
    g_mutex_lock(mutex_scm_msg_list);
    _webbase_set_scm_msg_ttl();
    _webbase_delete_scm_msg();

#ifdef WEBBASE_SCM_MSG_DEBUG
    WEB_DEBUG(" _webbase_scm_msg_reciver_thread");
    printf("list size : %d\n", scm_msg_list.list_size);
    printf("tail idx  : %d\n", scm_msg_list.tail_index);
    printf("malloc : %d, free : %d\n", malloc_cnt, free_cnt);
#endif
    // message pump
    remain_msg = cmm_get_message_count(CMMPT_WEB);

    for ( i = 0 ; i < remain_msg ; i += 1 ) {
      cmm_get_message(&msg);
      _webbase_put_scm_msg(&msg);
    }

#ifdef WEBBASE_SCM_MSG_DEBUG
    //_webbase_print_scm_msg_queue_state();
#endif

    g_mutex_unlock(mutex_scm_msg_list);
    sleep(1);
  }
}

  static int
_webbase_scm_msg_reciver_start() {

  WEB_DEBUG("SCM MSG RECIVER START");

  memset( &web_scm_msg_reciver , 0x00, sizeof(web_scm_msg_reciver));
  if (web_scm_msg_reciver.thread_init == TRUE) {
    return FALSE;
  }
  web_scm_msg_reciver.thread_run = 1;
  web_scm_msg_reciver.thread = g_thread_create((GThreadFunc)_webbase_scm_msg_reciver_thread, NULL, FALSE, NULL);

  return TRUE;
}

  CMMPORT
web_uxm_get_cmmport() {
  GThread* ret;

  if (web_scm_msg_reciver.thread_init == FALSE) {
    ret = NULL;
  } else {
    ret = web_scm_msg_reciver.thread;
  }

  return ret;
}

CALLID web_uxm_get_callid() {
  if (_nf_webbase) {
    return _nf_webbase->thread;
  }

  return 0;
}
#endif // WEB_FEAT_USE_SCM_MSG_RECIVER



////////////////////////////////////////////////////////////////////////////////
  GType
nf_webbase_get_type (void) {
  static GType nf_webbase_type = 0;

  if (G_UNLIKELY (nf_webbase_type == 0)) {
    static const GTypeInfo object_info = {
      sizeof (NfWebbaseClass),
      NULL,
      NULL,
      (GClassInitFunc) nf_webbase_class_init,
      NULL,
      NULL,
      sizeof (NfWebbase),
      0,
      (GInstanceInitFunc) nf_webbase_instance_init,
      NULL
    };

    nf_webbase_type = g_type_register_static (NF_TYPE_OBJECT, "NfWebbase", &object_info, 0);
  }

  return nf_webbase_type;
}

  static void
nf_webbase_class_init (NfWebbaseClass * klass) {
  GObjectClass *gobject_class;
  int i;

  gobject_class = G_OBJECT_CLASS (klass);

  parent_class = g_type_class_peek_parent (klass);

  gobject_class->set_property = nf_webbase_set_property;
  gobject_class->get_property = nf_webbase_get_property;

  gobject_class->dispose = nf_webbase_dispose;
  gobject_class->finalize = nf_webbase_finalize;
}

  static void
nf_webbase_instance_init (GTypeInstance* instance, gpointer g_class) {
  NfWebbase *self = NF_WEBBASE (instance);

  self->init_done = 0;

  memset(self->wqueue, 0x00, sizeof(self->wqueue));

  self->thread_run = 1;
  // self->thread = g_thread_create( (GThreadFunc)_webbase_thread_func, self, FALSE, NULL);
  self->thread = g_thread_new("webbase", (GThreadFunc)_webbase_thread_func, self);
}

/* dispose is called when the object has to release all links
 * to other objects */
  static void
nf_webbase_dispose (GObject * object) {
  // thread end
  parent_class->dispose (object);
}

/* finalize is called when the object has to free its resources */
  static void
nf_webbase_finalize (GObject * object) {
  parent_class->finalize (object);
}

  static void
nf_webbase_set_property (GObject * object, guint prop_id, const GValue * value, GParamSpec * pspec) {
  NfObject *nfobject;

  nfobject = NF_OBJECT (object);

  switch (prop_id) {
    default:
      G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
      break;
  }
}
int check_dvrReady_info()
{
	return _webbase_dvrReady_info();
}
  static void
nf_webbase_get_property (GObject * object, guint prop_id, GValue * value, GParamSpec * pspec) {
  NfObject *self;

  self = NF_OBJECT (object);

  switch (prop_id) {
    default:
      G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
      break;
  }
}

////////////////////////////////////////////////////////////////////////////////
  static void
_webbase_socket_release(NfWebbase *self, gint socket) {
  if ( self->wqueue[socket] != NULL )
  {
    g_free(self->wqueue[socket]);
    self->wqueue[socket] = NULL;
  }

  FD_CLR(socket, &self->select_val.rset);
  close(socket);
}

  static gint
_webbase_accept(NfWebbase *self) {
  gint    serv_sock = self->serv_sock;
  struct  sockaddr_un   client_addr;
  guint   clnt_addr_size;
  gint    clnt_socket;
  WEBBASE_SELECT *selval  = &self->select_val;

  while( 1 ) {
    clnt_addr_size  = sizeof( client_addr );

    clnt_socket     = accept( serv_sock, (struct sockaddr*)&client_addr, &clnt_addr_size);

    if ( clnt_socket < 0 ) {
      if ( errno == EINTR ) {
        continue;
      }
      g_warning( "%s unable to accept control socket: %s ", __FUNCTION__, strerror( errno ) );
      return WEBBASE_ERR_RET_SOCKET;
    } else if (clnt_socket >= MAX_CLNT_CNT) {
      close(clnt_socket);
      g_warning( "%s client Max Count Over Error!", __FUNCTION__);
      return WEBBASE_ERR_RET_SOCKET;
    }
    break;
  }

  FD_SET(clnt_socket, &selval->rset);

  if ( clnt_socket > selval->clntCnt ) {
    selval->clntCnt = clnt_socket;
  }

  if (self->wqueue[clnt_socket] != NULL ) {
    g_free(self->wqueue[clnt_socket]);
  }

  self->wqueue[clnt_socket] = g_malloc0( sizeof(WEBBASE_QUEUE) );

  if ( self->wqueue[clnt_socket] == NULL ) {
    g_warning( "%s self->wqueue[%d] memory alloc error!", __FUNCTION__,clnt_socket );
    _webbase_socket_release(self, clnt_socket);
    return WEBBASE_ERR_RET_INTERNAL;
  }

  //  _webbase_queue_init(self->wqueue[clnt_socket]);
  /*
    if ( (_webbase_queue_init(self->wqueue[clnt_socket])) != WEBBASE_ERR_RET_SUCCESS) {
      g_warning( "%s client socket[%d]_webbase_queue_init() error!", __FUNCTION__,clnt_socket );
      _webbase_socket_release(self, clnt_socket);
      return WEBBASE_ERR_RET_INTERNAL;
    }
  */
  return WEBBASE_ERR_RET_SUCCESS;
}

  static int
send_notify_net_status() {
  static struct timeval prev = { .tv_sec = 0, .tv_usec = 0 };
  struct timeval         tv, tmp;
  guint http, rtp;

  gettimeofday(&tv, NULL);

  timersub(&tv, &prev, &tmp);

#if 0
  g_message("%s [%d:%d][%d:%d][%d:%d]"
            , __func__
            , tv.tv_sec, tv.tv_usec
            , prev.tv_sec, prev.tv_usec
            , tmp.tv_sec, tmp.tv_usec);
#endif

  if( !timerisset(&prev) || (tmp.tv_sec > 9 ) ) { // every 10 sec

    nf_network_notify_net_status(1, 0, 0);

    http = nf_notify_get_param0("net_status");
    rtp  = nf_notify_get_param1("net_status");

    prev.tv_sec = tv.tv_sec;
    prev.tv_usec = tv.tv_usec;
  }

  return 1;
}


  static void
_webbase_receive (NfWebbase *self) {
  g_return_if_fail( self != NULL );
  //  g_return_if_fail( self->serv_sock > 0 );

  WEBBASE_SELECT *selval  = &self->select_val;;
  struct  timeval timeout;
  gint  *clntCnt = &selval->clntCnt;
  gint  serv_sock = self->serv_sock;
  gint  select_ret;
  fd_set  rsetTmp, wsetTmp;

  gint fd;

  // Select Multiplexing
  while( 1 ) {
    rsetTmp = selval->rset;
    timeout.tv_sec = selval->tv.tv_sec;
    timeout.tv_usec = selval->tv.tv_usec;

    if (_nf_webbase->sysdb_change)
    {
      _webbase_webserver_restart();
      _nf_webbase->sysdb_change = 0;
    }

    if ( _webbase_dvrDisconnect_change() )
    {
      _webbase_sysdbchange_make_infofile(NULL, NULL);
    }

     select_ret = select(*clntCnt + 1 , &rsetTmp, 0, 0, &timeout );

     if ( select_ret == -1 ) {
       if ( errno == EINTR ) {
         continue;
       }
       g_warning("%s select() error! : %s ", __FUNCTION__, strerror( errno ) );
       return;
     } else if ( select_ret == 0 ) {
      g_message("%s Network Disconect!", __FUNCTION__);
    //   nf_notify_fire_params("net_status", 0, 0, 0, 0);
       return;
     }

    break;
  }
  //g_get_current_time(&gtime);
  //g_message("%s %ld ", __FUNCTION__, gtime.tv_sec );
  //nf_notify_fire_params("net_status", 1, 0, 0, 0);
  //send_notify_net_status();

  for ( fd = 0; fd < *clntCnt + 1; ++fd) {
    if ( FD_ISSET(fd, &rsetTmp) ) {
      if ( fd == serv_sock ) {
        if (_webbase_accept(self) != WEBBASE_ERR_RET_SUCCESS) {
          return;
        }
        g_message("%s Client connection [%d]", __FUNCTION__, fd);
      } else {

        WEBBASE_HEADER *pHeader = NULL;
        WEBBASE_QUEUE  *pQue = NULL;

        gint ret = 0;
        gint read_size = 0;
        gint target_size = 0;

        pQue = self->wqueue[fd];
        g_assert(pQue);

        pHeader = (WEBBASE_HEADER*)(pQue->queue);

        if ( pQue->wpos >= sizeof(WEBBASE_HEADER) ) {
          target_size = (pHeader->dlen) + sizeof(WEBBASE_HEADER);
        } else {
          target_size = sizeof(WEBBASE_HEADER);
        }

        read_size = target_size - pQue->wpos;
//        g_message("%s buffer_size: %d", __FUNCTION__, pQue->queue + pQue->wpos);
//        g_message("%s read_size: %d", __FUNCTION__, read_size);

        if ( read_size > 0) {
          ret = read ( fd, pQue->queue + pQue->wpos , read_size);

//          g_message("%s ret: %d", __FUNCTION__, ret);

          if ( ret == -1 ) {
            if ( errno == EINTR ) {
              continue;
            }else{
              g_warning("%s read Error! fd[%d] : %d(%s)", __FUNCTION__, fd, errno, strerror(errno) );
              goto error_continue;
            }
          } else if (ret == 0) {
            g_warning("%s read close size[%d] fd[%d] : %d(%s)", __FUNCTION__, target_size, fd, errno, strerror(errno) );
            goto error_continue;
          } else {
            pQue->wpos += ret;
          }
        }

        if ( pQue->wpos >= sizeof(WEBBASE_HEADER) ) {
          target_size = (pHeader->dlen) + sizeof(WEBBASE_HEADER);

          if( target_size == pQue->wpos) {// make packet
            ret = nf_webbase_packet_code(self, fd, pHeader);
            if ( ret != WEBBASE_ERR_RET_SUCCESS ) {
              g_warning("%s _webbase_packet_code() error!", __FUNCTION__);
              goto error_continue;
            }else{
              pQue->wpos = 0;
            }
          }
        }
ok_continue:
        continue;

error_continue:
        _webbase_socket_release(self, fd);
        continue;

      }
    }
  }
}

  gint
nf_webbase_send(gint fd, WEBBASE_PACKET *packet, gint packet_len, gint type, guint code, guint dlen) {
  gint write_len = 0;
  gint write_len_tmp = 0;

  g_return_val_if_fail ( packet != NULL, 0);
  g_return_val_if_fail ( packet_len >= 0, 0);
  g_return_val_if_fail ( dlen >= 0, 0);
  g_return_val_if_fail ( code >= WEBBASE_FIELD_CAM_SAVE && code < WEBBASE_FIELD_NR, 0);

  packet->header.type = WEBBASE_PROTOCOL_REPLY;
  packet->header.code = code;
  packet->header.dlen = htonl(dlen);

  packet_len = sizeof(WEBBASE_HEADER) + ntohl(packet->header.dlen);

  while( 1 ) {
    write_len = write( fd, packet, packet_len );

    if ( errno == EINTR ) {
      continue;
    }
    if ( write_len == -1 ) {
      g_warning("%s write error", __FUNCTION__);
      return WEBBASE_ERR_RET_INTERNAL;
    }

    write_len_tmp += write_len;

    if (write_len_tmp == packet_len) {
      break;
    }
  }

  return WEBBASE_ERR_RET_SUCCESS;

}
//////////////////////////////////////////////////////////////////////////////////////////////
/* Init Function*/
//////////////////////////////////////////////////////////////////////////////////////////////
/*
 * UDS(Unix Domain Socket) Protocol.
 * TCP/IP
 */
  static gint
_webbase_net_init(NfWebbase *self) {

  g_return_val_if_fail(_fileserver != NULL, -1);

  char *path = _fileserver;
  struct sockaddr_un server_addr;
  int option;
  socklen_t optlen;

  if ( access( path, F_OK) == 0 ) {
    unlink( path);
  }

  while(1) {

    self->serv_sock = socket( PF_FILE, SOCK_STREAM, 0);

    if ( self->serv_sock < 0 ) {
      g_warning(" %s server socket error!", __FUNCTION__);
      sleep(1);
      continue;
    }

    optlen = sizeof(option);
    option = TRUE;

    setsockopt(self->serv_sock, SOL_SOCKET, SO_REUSEADDR, &option, optlen );

    memset( &server_addr, 0, sizeof( server_addr));
    server_addr.sun_family  = AF_UNIX;
    strcpy( server_addr.sun_path, path);

    if ( bind( self->serv_sock, (struct sockaddr*)&server_addr, sizeof( server_addr) ) < 0 ) {
      g_warning( "%s unable to bind control socket: %s ", __FUNCTION__, strerror( errno ) );
      close(self->serv_sock);
      sleep(1);
      _webbase_tmpdir_create();
      continue;
    }

    if ( listen(self->serv_sock, MAX_CLNT_CNT) < 0 ) {
      g_warning( "%s unable to listen control socket: %s", __FUNCTION__, strerror( errno ) );
      close(self->serv_sock);
      sleep(1);
      continue;
    }
    break;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

  static void
_webbase_select_init (NfWebbase *self) {
  g_return_if_fail(self != NULL);

  WEBBASE_SELECT *selval  = &self->select_val;

  FD_ZERO(&selval->rset);
  FD_SET(self->serv_sock, &selval->rset);

  selval->tv.tv_sec = 15;
  selval->tv.tv_usec = 0;

  selval->clntCnt = self->serv_sock;
}

  static gint
_webbase_dvrReady_info(void) {
  gint dvr_online = 0;
  gboolean dvr_ready = 0;
  gboolean fs_is_online = 0;

  fs_is_online = nf_notify_get_param0("fs_status");

  if (nf_notify_get_param0("dvr_status") == NF_DVR_STATUS_INIT) {
    dvr_ready = FALSE;
  } else {
    dvr_ready = TRUE;
  }

  // dvr_online
  // 0 : fs is not online
  // 1 : disk not exist
  // 2 : online
  if ( !fs_is_online && !dvr_ready ) {
    dvr_online = 0;
  } else if ( !fs_is_online && dvr_ready ) {
    dvr_online = 1;
  } else {
    dvr_online = 2;
  }

#if defined(__ARCHIVING_DISCONNETC__)
  if ( NF_DISCONN_SVR_ARCHIVE == nf_network_get_stop_reason() ) {
    dvr_online = 1;
  }
#endif
  return dvr_online;
}

  static gboolean
_webbase_dvrDisconnect_change(void) {
  if ( _dvr_disconnect != nf_network_get_stop_reason() ) {
    return TRUE;
  } else {
    return FALSE;
  }
}

  static void
_webbase_make_langlist_file(void) {
  FILE *fp;
  char e = '=';
  gint i;
  guint covert_flag;
  gint lang_cnt = -1;
  GValue ret_value = {0,};
  gchar strLang[32] = {0,};
  gchar strLangA[32] = {0,};

  char vbuff[128];
  if ( (fp = fopen(_DVRLangListFilePath, "w")) == NULL ) {
    g_warning("%s file oepn error", __FUNCTION__);
    return;
  }

  if(nf_sysdb_get_key0("disp.osd.cnt_lang", &ret_value, NULL))  {
    lang_cnt = g_value_get_int(&ret_value);
    g_value_unset(&ret_value);
  }

  fprintf(fp, "var LANGLIST = {\n");

  for( i=0 ; i < lang_cnt ; i++ ) {
    if(nf_sysdb_get_key1("disp.osd.L%d", i, &ret_value, NULL)) {
      g_stpcpy((gchar*)(&strLang), g_value_get_string(&ret_value));
      g_value_unset(&ret_value);
    }

    if(nf_sysdb_get_key1("disp.osd.A%d", i, &ret_value, NULL)) {
      g_stpcpy((gchar*)(&strLangA), g_value_get_string(&ret_value));
      g_value_unset(&ret_value);

      fprintf(fp, "%s: '%s'", strLang, strLangA);
    } else {
      fprintf(fp, "%s: '%s'", strLang, strLang);
    }

    if( (i+1) == lang_cnt ) {
      fprintf(fp, "\n");
    } else {
      fprintf(fp, ",\n");
    }
  }

  fprintf(fp, "};\n");
  fclose(fp);
}

  static void
_webbaseGetModelString( char * model_name , int size ) {
char buff[128];
#ifdef _ANF_1648
  snprintf(buff, sizeof(buff), "_ANF_1648");
#elif defined(_ANF_0824)
  snprintf(buff, sizeof(buff), "_ANF_0824");
#elif defined(_ANF0824C)
  snprintf(buff, sizeof(buff), "_ANF0824C");
#elif defined(_ATM_1648)
  snprintf(buff, sizeof(buff), "_ATM_1648");
#elif defined(_ATM_1624)
  snprintf(buff, sizeof(buff), "_ATM_1624");
#elif defined(_ANF_0824CS)||defined(_ANF_0824CL)||defined(_ATM_0824)
  snprintf(buff, sizeof(buff), "_ATM_0824");
#elif defined(_ATM_0424)
  snprintf(buff, sizeof(buff), "_ATM_0424");
#elif defined(_ATM_0412)
  snprintf(buff, sizeof(buff), "_ATM_0424");
#elif defined(_OTM_1648)
  snprintf(buff, sizeof(buff), "_OTM_1648");
#elif defined(_OTM_0824)
  snprintf(buff, sizeof(buff), "_OTM_0824");
#elif defined(_IPX_1648P)
  snprintf(buff, sizeof(buff), "_IPXP_1648");
#elif defined(_IPXP_0824)
  snprintf(buff, sizeof(buff), "_IPXP_0824");
#elif defined(_SNF_1648)
  snprintf(buff, sizeof(buff), "_SNF_1648_BASIC");
#elif defined(_SNF_0824)
  snprintf(buff, sizeof(buff), "_IPX_0824");
#elif defined(_SNF_0424)
  snprintf(buff, sizeof(buff), "_IPX_0412");
#elif defined(_HDI_0412)
  snprintf(buff, sizeof(buff), "_HDI_0412");
#elif defined(_HDY_0818)
  snprintf(buff, sizeof(buff), "_HDY_0818");
#elif defined(_HDY_1618)
  snprintf(buff, sizeof(buff), "_HDY_1618");
#elif defined(_HDS_0806)
  snprintf(buff, sizeof(buff), "_HDS_0806");
#elif defined(_HDS_1609)
  snprintf(buff, sizeof(buff), "_HDS_1609");
#elif defined(_ANF_0824D)
  snprintf(buff, sizeof(buff), "_ANF_0824D");
#elif defined(_ANF_1648D)
  snprintf(buff, sizeof(buff), "_ANF_1648D");
#elif defined(_ATM_0824D)
  snprintf(buff, sizeof(buff), "_ATM_0824D");
#elif defined(_ATM_1648D)
  snprintf(buff, sizeof(buff), "_ATM_1648D");
#elif defined(_UTM_1648D)
    snprintf(buff, sizeof(buff), "_UTM_1648D");
#elif defined(_UTM_0824D)
    snprintf(buff, sizeof(buff), "_UTM_0824D");
#elif defined(_UTM_0412D)
    snprintf(buff, sizeof(buff), "_UTM_0412D");
#elif defined(_ATM_1648H)
    snprintf(buff, sizeof(buff), "_ATM_1648H");
#elif defined(_ATM_0824H)
    snprintf(buff, sizeof(buff), "_ATM_0824H");
#elif defined(_ANF_1648H)
    snprintf(buff, sizeof(buff), "_ANF_1648H");
#elif defined(_ANF_0824H)
    snprintf(buff, sizeof(buff), "_ANF_0824H");
#elif defined(_ANF_0412H) // same as ATM_0412H, chcha
    snprintf(buff, sizeof(buff), "_ANF_0412H");
#elif defined(_ANF4G_1648D)
    snprintf(buff, sizeof(buff), "_ANF4G_1648D");
#elif defined(_ANF4G_0824D)
    snprintf(buff, sizeof(buff), "_ANF4G_0824D");
#elif defined(_ANF4G_0412D)
    snprintf(buff, sizeof(buff), "_ANF4G_0412D");
#elif defined(_ATM4G_1648D)
    snprintf(buff, sizeof(buff), "_ATM4G_1648D");
#elif defined(_ATM4G_0824D)
    snprintf(buff, sizeof(buff), "_ATM4G_0824D");
#elif defined(_ATM4G_0412D)
    snprintf(buff, sizeof(buff), "_ATM4G_0412D");
#elif defined(_UTM4G_1624D)
    snprintf(buff, sizeof(buff), "_UTM4G_1624D");
#elif defined(_UTM4G_0812D)
    snprintf(buff, sizeof(buff), "_UTM4G_0812D");
#elif defined(_UTM4G_0406D)
    snprintf(buff, sizeof(buff), "_UTM4G_0406D");
#elif defined(_IPX_0824VE)
    snprintf(buff, sizeof(buff), "_IPX_0824VE");
#elif defined(_IPX_0412VE)
    snprintf(buff, sizeof(buff), "_IPX_0412VE");
#elif defined(_IPX_0824ECO)
    snprintf(buff, sizeof(buff), "_IPX_0824ECO");
#elif defined(_IPX_0412ECO)
    snprintf(buff, sizeof(buff), "_IPX_0412ECO");
#elif defined(_HDM_0824D)
  snprintf(buff, sizeof(buff), "_HDM_0824D");
#elif defined(_HDM_1648D)
  snprintf(buff, sizeof(buff), "_HDM_1648D");
#elif defined(_IPX_0824VE)
    snprintf(buff, sizeof(buff), "_IPX_0824VE");
#elif defined(_IPX_0412VE)
    snprintf(buff, sizeof(buff), "_IPX_0412VE");
#elif defined(_IPX_1648VE3)
    snprintf(buff, sizeof(buff), "_IPX_1648VE3");
#elif defined(_IPX_0824VE3)
    snprintf(buff, sizeof(buff), "_IPX_0824VE3");
#elif defined(_IPX_0412VE3)
    snprintf(buff, sizeof(buff), "_IPX_0412VE3");
#elif defined(_IPXM_0412)
    snprintf(buff, sizeof(buff), "_IPXM_0412");
#elif defined(_IPX_0824P3)
    snprintf(buff, sizeof(buff), "_IPXP3_0824");
#elif defined(_IPX_1648P3)
    snprintf(buff, sizeof(buff), "_IPXP3_1648");
#elif defined(_IPX_0824P4)
    snprintf(buff, sizeof(buff), "_IPXP4_0824");
#elif defined(_IPX_1648P4)
    snprintf(buff, sizeof(buff), "_IPXP4_1648");
#elif defined(_IPX_1648L4)
    snprintf(buff, sizeof(buff), "_IPXL4_1648");
#elif defined(_IPX_0824L4)
    snprintf(buff, sizeof(buff), "_IPXL4_0824");
#elif defined(_IPX_0412L4)
    snprintf(buff, sizeof(buff), "_IPXL4_0412");
#elif defined(_IPX_1648M4)
    snprintf(buff, sizeof(buff), "_IPXM4_1648");
#elif defined(_IPX_0824M4)
    snprintf(buff, sizeof(buff), "_IPXM4_0824");
#elif defined(_IPX_0412M4)
    snprintf(buff, sizeof(buff), "_IPXM4_0412");
#elif defined(_IPX_0824P4E)
    snprintf(buff, sizeof(buff), "_IPXP4E_0824");
#elif defined(_IPX_32P4E)
    snprintf(buff, sizeof(buff), "_IPXP4E_32");
#elif defined(_IPX_1648P4E)
    snprintf(buff, sizeof(buff), "_IPXP4E_1648");
#elif defined(_IPX_0412M4E)
    snprintf(buff, sizeof(buff), "_IPXM4E_0412");
#elif defined(_IPX_0824M4E)
    snprintf(buff, sizeof(buff), "_IPXM4E_0824");
#elif defined(_IPX_1648M4E)
    snprintf(buff, sizeof(buff), "_IPXM4E_1648");
#elif defined(_IPX_0824P3ECO)
    snprintf(buff, sizeof(buff), "_IPXP3_0824ECO");
#elif defined(_IPX_1648P3ECO)
    snprintf(buff, sizeof(buff), "_IPXP3_1648ECO");
#elif defined(_IPX_32M4E)
    snprintf(buff, sizeof(buff), "_IPXM4E_32");
#elif defined(_IPX_32P5)
    snprintf(buff, sizeof(buff), "_IPXP5_32");
#elif defined(_IPX_32M5)
    snprintf(buff, sizeof(buff), "_IPXM5_32");
#else

  #error "!!!!!!!!!!ERROR UNKNOWN MODEL CODE1!!!!!!!!!!!"
#endif

  snprintf( model_name, size, "%s", buff );
}

  static void
_webbaseGetSimpleModelString( char* simple_model_name, int size ) {
  char buff[128];

#if WEB_MODEL_TYPE == IPX_P
  snprintf(buff, sizeof(buff), "IPX_P");
#elif WEB_MODEL_TYPE == IPX_L
  snprintf(buff, sizeof(buff), "IPX_L");
#elif WEB_MODEL_TYPE == IPX_VE
  snprintf(buff, sizeof(buff), "IPX_VE");
#elif WEB_MODEL_TYPE == IPX_ECO
  snprintf(buff, sizeof(buff), "IPX_ECO");
#elif WEB_MODEL_TYPE == HDI
  snprintf(buff, sizeof(buff), "HDI");
#elif WEB_MODEL_TYPE == HDY
  snprintf(buff, sizeof(buff), "HDY");
#elif WEB_MODEL_TYPE == HDS
  snprintf(buff, sizeof(buff), "HDS");
#elif WEB_MODEL_TYPE == ANF
  snprintf(buff, sizeof(buff), "ANF");
#elif WEB_MODEL_TYPE == ATM
  snprintf(buff, sizeof(buff), "ATM");
#elif WEB_MODEL_TYPE == UTM2G
  snprintf(buff, sizeof(buff), "UTM2G");
#elif WEB_MODEL_TYPE == HDM
  snprintf(buff, sizeof(buff), "HDM");
#elif WEB_MODEL_TYPE == WEB_MODEL_TYPE_ANF4G
  snprintf(buff, sizeof(buff), "ANF4G");
#elif WEB_MODEL_TYPE == WEB_MODEL_TYPE_ATM4G
  snprintf(buff, sizeof(buff), "ATM4G");
#elif WEB_MODEL_TYPE == WEB_MODEL_TYPE_UTM4G
  snprintf(buff, sizeof(buff), "UTM4G");
#elif WEB_MODEL_TYPE == IPX_P4
  snprintf(buff, sizeof(buff), "IPXP4");
#elif WEB_MODEL_TYPE == IPX_L4
  snprintf(buff, sizeof(buff), "IPXL4");
#elif WEB_MODEL_TYPE == IPX_M4
  snprintf(buff, sizeof(buff), "IPXM4");
#elif WEB_MODEL_TYPE == IPX_P4E
  snprintf(buff, sizeof(buff), "IPXP4E");
#elif WEB_MODEL_TYPE == IPX_M4E
  snprintf(buff, sizeof(buff), "IPXM4E");
#elif WEB_MODEL_TYPE == IPX_32P5
  snprintf(buff, sizeof(buff), "IPXP5");
#elif WEB_MODEL_TYPE == IPX_32M5
  snprintf(buff, sizeof(buff), "IPXM5");
#else
  #error "!!!!!!!!!!ERROR UNKNOWN WEB_MODEL_TYPE!!!!!!!!!!!"
#endif

  snprintf( simple_model_name, size, "%s", buff );
}

  static int
nf_get_vendor_code() {
  int vendor;
  char swver[64];
  gchar **verToken;

  snprintf(swver,sizeof(swver),"%s", g_strstrip(nf_sysdb_get_str_nocopy("sys.info.swver")));
  g_strsplit(swver, ".", 4);

  g_message("SWVER [%s|%s|%s|%s]\n", verToken[0], verToken[1], verToken[2], verToken[3]);

  vendor = (int)strtol(verToken[4], NULL, 10);

  g_strfreev(verToken);

  return vendor;
}

  static void
_webbasePrintKeyValueToFile(FILE* json, char* key, char* value) {
  fprintf(json, "\t\"%s\": \"%s\",\n", key, value);
  return;
}

  static void
_webbaseMaksStaticInfo(void) {
  FILE *json;
  int cnt, i;
  char key[256], value[256];
  char buff[128] = {0,};

  if ( (json = fopen(_dvrStaticInfoPath, "w")) == NULL) {
    g_warning("%s file open error", __FUNCTION__);
    return;
  }

  fprintf(json, "{\n");

  // Add static Information here.
  // _webbasePrintKeyValueToFile(json, "Model", _webbaseGetModelString());
  // _webbasePrintKeyValueToFile(json, "Vendor", nf_sysdb_get_str_nocopy("sys.info.vendor"));
  _webbaseGetSimpleModelString( buff, sizeof( buff ) );
  fprintf(json, "\t\"Vendor\": \"%s\",\n", nf_sysdb_get_str_nocopy("sys.info.vendor"));
  fprintf(json, "\t\"Channel\": \"%d\",\n", WEB_NUM_VIDEO_CH);
  fprintf(json, "\t\"Language\": \"%s\",\n", nf_sysdb_get_str_nocopy("disp.osd.lang"));
  fprintf(json, "\t\"SignalType\": \"%s\",\n", DISPLAY_IS_PAL ? "PAL" : "NTSC");

  cnt = nf_sysdb_get_int("disp.osd.cnt_lang");
  fprintf(json, "\t\"LanguageCount\": \"%d\",\n", cnt);
  fprintf(json, "\t\"LanguageList\": {\n");
  for ( i = 0 ; i < cnt ; i += 1) {
    memset(key, 0x00, sizeof(key));
    memset(value, 0x00, sizeof(value));
    sprintf(key, "disp.osd.L%d", i);
    sprintf(value, "disp.osd.A%d", i);
    fprintf(json, "\t\t\"%s\": \"%s\",\n", nf_sysdb_get_str_nocopy(key), nf_sysdb_get_str_nocopy(value));
  }
  fprintf(json, "\t\t\"\": \"\"\n");
  fprintf(json, "\t},\n");

  fprintf(json, "\t\"CameraInstallMode\": \"%d\",\n", nf_sysdb_get_bool("cam.install.mode"));

  // end static Information.

  fprintf(json, "\t\"\": \"\"\n");
  fprintf(json, "}\n");

  fclose(json);
}

  static void
_webbase_sysdbchange_make_infofile(NF_NOTIFY_INFO *pinfo, gpointer data) {
  FILE *fp;
  gint i;
  guint covert_flag;
  gchar info_model_buff[128] = {0,}; 
  char vbuff[128];
  if ( (fp = fopen(_DVRinfoFilePath, "w")) == NULL ) {
    g_warning("%s file oepn error", __FUNCTION__);
    return;
  }

  _webbaseGetModelString( info_model_buff, sizeof( info_model_buff ) );
  fprintf(fp, "INFO_MODEL=\'%s\';\n", info_model_buff);
  if (nf_sysdb_get_str_nocopy("sys.info.vendor") == NULL) {
    snprintf(vbuff, sizeof(vbuff), "ITX");
  } else {
    snprintf(vbuff, sizeof(vbuff), "%s", nf_sysdb_get_str_nocopy("sys.info.vendor"));
  }
  fprintf(fp, "INFO_VENDOR=\'%s\';\n", vbuff);
  fprintf(fp, "INFO_DVRREADY=\'%d\';\n", _webbase_dvrReady_info());
  fprintf(fp, "INFO_DVRSTATUS=\'%d\';\n", nf_notify_get_param0("dvr_status"));
  fprintf(fp, "INFO_DVRCHANNEL=\'%d\';\n", WEB_NUM_VIDEO_CH);
  fprintf(fp, "INFO_DISCONNECTRESON=\'%d\';\n", nf_network_get_stop_reason());
  _dvr_disconnect = nf_network_get_stop_reason();

  fprintf(fp, "INFO_LANGUAGE=\'%s\';\n", nf_sysdb_get_str_nocopy("disp.osd.lang"));
  fprintf(fp, "INFO_TIMEZONE=\'%d\';\n", nf_sysdb_get_uint("sys.date.tz_index"));
  fprintf(fp, "INFO_DATEFORMAT=\'%d\';\n", nf_sysdb_get_uint("sys.date.dateform"));
  fprintf(fp, "INFO_TIMEFORMAT=\'%d\';\n", nf_sysdb_get_uint("sys.date.timeform"));
  fprintf(fp, "INFO_DST=\'%d\';\n", nf_sysdb_get_bool("sys.date.daylight"));
  // NTSC : 0, PAL : 1
  fprintf(fp, "INFO_CAMTYPE=\'%s\';\n",
    DISPLAY_IS_PAL ? "PAL": "NTSC");
#ifdef RTSPPORT
  fprintf(fp, "INFO_RTSPPORT=\'%d\';\n", nf_sysdb_get_uint("net.rtp.rtspport"));
#endif
  for(i = 0; i < WEB_NUM_VIDEO_CH; i++) {
    gint covert = 0;
    char buf[128];

    snprintf(buf, sizeof(buf), "cam.C%d.cv_admin", i);
    covert |= nf_sysdb_get_bool(buf) << 2;
    snprintf(buf, sizeof(buf), "cam.C%d.cv_manager", i);
    covert |= nf_sysdb_get_bool(buf) << 1;
    snprintf(buf, sizeof(buf), "cam.C%d.cv_user", i);
    covert |= nf_sysdb_get_bool(buf) << 0;
    fprintf(fp, "INFO_COVERTCH[%d]=\'%d\';\n", i, covert);
  }
  for ( i = 0; i < WEB_NUM_VIDEO_CH; i++) {
    char buf[128];
    char *cam_title;
    snprintf(buf, sizeof(buf), "cam.C%d.title", i);
    cam_title = nf_sysdb_get_str_nocopy(buf);
    if(cam_title == NULL) {
        break;
    }
    fprintf(fp, "INFO_CAMTITLE[%d]=\'%s\';\n", i, cam_title);
  }
  fprintf(fp, "INFO_CAMTITLE_ON=\'%d\';\n", nf_sysdb_get_bool("disp.osd.cam_title"));
  fprintf(fp, "INFO_EVENTICON_ON=\'%d\';\n", nf_sysdb_get_bool("disp.osd.event_icon"));
  fprintf(fp, "INFO_BORDER_COLOR=\'%d\';\n", nf_sysdb_get_uint("disp.osd.border_color"));
  {
    NF_DISK_INFO disk_info;
    guint64 dSize = 0;
    gint j;
    nf_disk_get_info(&disk_info, NULL);
    for(j=0; j<16; j++) {
      if(disk_info.disk_state[0][j] & 0x01)
        dSize+=disk_info.disk_size[0][j];
    }
    for(j=0; j<16; j++) {
      if(disk_info.disk_state[1][j] & 0x01)
        dSize+=disk_info.disk_size[1][j];
    }
    fprintf(fp, "INFO_EXISTDISK=\'%lld\';\n", dSize/1000000);
  }
  {
    char str[128] = {0,};
    int ain_cam=0, ain_dvr=0,
        aout_cam=0, aout_dvr=0;
#if defined(_IPX_0412M4) || defined(_IPX_0824M4) || defined(_IPX_1648M4) || defined(_IPX_0412M4E) || defined(_IPX_0824M4E) || defined(_IPX_1648M4E)
    int board_type=0;
    board_type = nf_sysman_get_pba_type();

    if(board_type == NF_SYSMAN_PBA_TYPE_A) {
      ain_cam = WEB_NUM_SENSOR_CAM;
      aout_cam = WEB_NUM_ALARM_CAM;
      ain_dvr = WEB_NUM_SENSOR_DVR_A;
      aout_dvr = WEB_NUM_ALARM_DVR_A;
    } else {
      ain_cam = WEB_NUM_SENSOR_CAM;
      aout_cam = WEB_NUM_ALARM_CAM;
      ain_dvr = WEB_NUM_SENSOR_DVR_B;
      aout_dvr = WEB_NUM_ALARM_DVR_B;
    }
#else
    ain_cam = WEB_NUM_SENSOR_CAM;
    aout_cam = WEB_NUM_ALARM_CAM;
    ain_dvr = WEB_NUM_SENSOR_DVR;
    aout_dvr = WEB_NUM_ALARM_DVR;
#endif
    sprintf(str, "{ain_cam:%02d,ain_dvr:%02d,aout_cam:%02d,aout_dvr:%02d}",
            ain_cam, ain_dvr, aout_cam, aout_dvr);
    fprintf(fp, "INFO_ALARM_SENSOR=%s;\n", str);
  }
  {
    fprintf(fp, "INFO_AUDIO_SUPPORT=");
#if WEB_MODEL_TYPE == IPX_L || WEB_MODEL_TYPE == IPX_P || WEB_MODEL_TYPE == IPX_VE || WEB_MODEL_TYPE == IPX_M4 || WEB_MODEL_TYPE == IPX_M4E
    fprintf(fp, "\'%d\';\n", nf_sysdb_get_bool("sys.security.support_audio"));
#else
    fprintf(fp, "\'1\';\n");
#endif
    fprintf(fp, "INFO_SNAPSHOT_SUPPORT=");
#if WEB_MODEL_TYPE == IPX_L || WEB_MODEL_TYPE == IPX_P || WEB_MODEL_TYPE == IPX_VE || WEB_MODEL_TYPE == IPX_M4 || WEB_MODEL_TYPE == IPX_M4E
    fprintf(fp, "\'%d\';\n", nf_sysdb_get_bool("sys.security.support_snapshot"));
#else
    fprintf(fp, "\'1\';\n");
#endif
    fprintf(fp, "INFO_ENHANCED_PASSWORD=\'%d\';\n", nf_sysdb_get_bool("sys.security.enhanced_pw"));
    fprintf(fp, "INFO_PASSWORD_CHECK=\'%d\';\n", nf_sysdb_get_bool("sys.security.login_search_arch"));
  }
  {
    if ((strcmp( nf_sysdb_get_str_nocopy("usr.U0.pass"), "1234") == 0) && (nf_sysdb_get_bool("sys.security.enhanced_pw") == 1)) {
      i = 1;
    } else {
      i = 0;
    }
    if (strcmp ( nf_sysdb_get_str_nocopy("sys.info.vendor"), "S1") == 0 ) {
      fprintf(fp, "INFO_PASSWORD_RENEW=\'%d\';\n", i);
    }
  }
  {
    gint lang_cnt = -1;
    GValue ret_value = {0,};
    gchar strLang[32] = {0,};
    gchar strLangA[32] = {0,};
    if(nf_sysdb_get_key0("disp.osd.cnt_lang", &ret_value, NULL))
    {
      lang_cnt = g_value_get_int(&ret_value);
      g_value_unset(&ret_value);
    }
    if (lang_cnt > 1 ) {
      fprintf(fp, "var LANGLIST = {");
      for( i=0 ; i < lang_cnt ; i++ ) {
        if(nf_sysdb_get_key1("disp.osd.L%d", i, &ret_value, NULL)) {
          g_stpcpy((gchar*)(&strLang), g_value_get_string(&ret_value));
          g_value_unset(&ret_value);
        }
        if(nf_sysdb_get_key1("disp.osd.A%d", i, &ret_value, NULL)) {
          g_stpcpy((gchar*)(&strLangA), g_value_get_string(&ret_value));
          g_value_unset(&ret_value);
          if(i > 0 && strlen(strLangA) > 0) {
            fprintf(fp, ",");
          }
          if(strlen(strLangA) > 0) {
            fprintf(fp, "'%s': '%s'", strLang, strLangA);
          }
        } else {
          fprintf(fp, "'%s': '%s'", strLang, strLang);
        }
      }
      fprintf(fp, "};");
    }
  }

  fprintf(fp, "\nINFO_PASSWD_CHANGED=\'%d\';\n", nf_sysdb_get_bool("sys.info.passwd_changed_by_force"));

#ifdef NUM_AUDIO_INPUT
  fprintf(fp, "INFO_AUDIO_IN_COUNT=\'%d\';\n", NUM_AUDIO_INPUT);
#endif

#if WEB_FEAT_OPENMODE == 1
  fprintf(fp, "INFO_CAMERA_INSTALL_MODE=\'%d\';\n", nf_sysdb_get_bool("cam.install.mode"));
  fprintf(fp, "SUPPORT_OPENMODE=\'%d\';\n", var_get_supported_openmode());
#endif

#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
  fprintf(fp, "INFO_IPSETSUPPORT=\'%d\';\n", 1);
#endif

  fprintf(fp, "INFO_ZOOM_PIP_DURATION=\'%d\';\n", nf_sysdb_get_uint("disp.osd.zoom_pip"));

#if WEB_FEAT_USE_TAMPER == 1
  fprintf(fp, "INFO_TAMPER_SUPPORT=%s;\n", "true");
#else
  fprintf(fp, "INFO_TAMPER_SUPPORT=%s;\n", "false");
#endif


#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
  fprintf(fp, "INFO_USE_MOBILE_PUSH=%s;\n", var_get_supported_mobilepush() ? "true" : "false");
#else
  fprintf(fp, "INFO_USE_MOBILE_PUSH=%s;\n", "false");
#endif

/*
// CONTINUOUS PTZ
#ifdef WEB_FEAT_USE_CONTINUOUS_PTZ
  fprintf(fp, "\nINFO_USE_CONTINUOUS_PTZ=%s;\n", "true");
#else
  fprintf(fp, "\nINFO_USE_CONTINUOUS_PTZ=%s;\n", "false");
#endif
*/
#if WEB_FEAT_USE_SEQURINET == 1
  fprintf(fp, "INFO_USE_SEQURINET=%s;\n", /*nf_sydb_get_bool("sys.sequrinet.factory_enabled") ?  */"true"/* : "false"*/);
#endif

#ifdef SUPPORT_WEBRA2
  fprintf(fp, "INFO_USE_WEBRA2=%s;\n", /*nf_sydb_get_bool("sys.sequrinet.factory_enabled") ?  */"true"/* : "false"*/);
#else
  fprintf(fp, "INFO_USE_WEBRA2=%s;\n", /*nf_sydb_get_bool("sys.sequrinet.factory_enabled") ?  */"false"/* : "false"*/);
#endif

// INFO_AI_VERSION define page
// https://qts.itxm2m.com:9443/pages/viewpage.action?pageId=27705873
#if defined(WEB_SUPPORT_AI)
  fprintf(fp, "INFO_DMVA_SUPPORT=%s;\n", var_get_supported_dmva() ? "true" : "false");
  fprintf(fp, "INFO_DVA_SUPPORT=%s;\n", scm_is_supported_dlva()? "true" : "false");
  fprintf(fp, "INFO_AICAM_SUPPORT=%s;\n", scm_is_supported_aicam()? "true" : "false");
  fprintf(fp, "INFO_AIBOX_SUPPORT=%s;\n", scm_is_supported_aibox()? "true" : "false");
  // fprintf(fp, "INFO_AI_VERSION=\'%.2f\';\n", WEBRA_AI_SYNC_VERSION);
  fprintf(fp, "INFO_AI_VERSION=\'%s\';\n", WEBRA_AI_SYNC_VERSION_STR);
#else 
  fprintf(fp, "INFO_DMVA_SUPPORT=%s;\n", "false");
  fprintf(fp, "INFO_DVA_SUPPORT=%s;\n", "false");
  fprintf(fp, "INFO_AICAM_SUPPORT=%s;\n", "false");
  fprintf(fp, "INFO_AIBOX_SUPPORT=%s;\n", "false");
  // fprintf(fp, "INFO_AI_VERSION=\'%.2f\';\n", 0.00);
  fprintf(fp, "INFO_AI_VERSION=\'%s\';\n", "0.00");
#endif

#if WEB_FEAT_USE_ZERO_CHANNEL == 1
  fprintf(fp, "INFO_ZERO_CHANNEL_SUPPORT=%s;\n", "true");
#else
  fprintf(fp, "INFO_ZERO_CHANNEL_SUPPORT=%s;\n", "false");
#endif
  
  fclose(fp);
}

  static gint
_webbase_get_disk_info(void) {
  NF_DISK_INFO disk_info;
  static gint ex_disk = 1;
  static gint f_disk = 0;

  if ( f_disk )
  {
    return ex_disk;
  }

  memset( &disk_info, 0x00, sizeof( NF_DISK_INFO ));

  if (!nf_disk_get_info(&disk_info, NULL)) {
    f_disk = 1;
    ex_disk = 0;
  } else {
    f_disk = 1;
    ex_disk = 1;
  }

  return ex_disk;
}

//#define ENABLE_FWUP_ACCOUNT

  void
nf_sysdbchange_make_authfile(WEBBASE_USR_MAN *man) {
  FILE *fp;
  int i, n;
  WEBBASE_USR_MAN     getman[120];
  WEBBASE_USR_MAN     authman;
  WEBBASE_USR_AUTH    grp_auth;
  int usrcnt;

  if ( man == NULL) {
    char buff[128];

    memset(&grp_auth, 0x00, sizeof(WEBBASE_USR_AUTH));

    grp_auth.setupman   = nf_sysdb_get_bool("usr.grp.G1.sys_setup");
    grp_auth.searchman  = nf_sysdb_get_bool("usr.grp.G1.search");
    grp_auth.archman    = nf_sysdb_get_bool("usr.grp.G1.archive");
    grp_auth.recsetman  = nf_sysdb_get_bool("usr.grp.G1.rec_setup");
    grp_auth.eventman   = nf_sysdb_get_bool("usr.grp.G1.event");
    grp_auth.audioman   = nf_sysdb_get_bool("usr.grp.G1.audio");
    grp_auth.micman     = nf_sysdb_get_bool("usr.grp.G1.microphone");
    grp_auth.remoteman  = nf_sysdb_get_bool("usr.grp.G1.remote");
    grp_auth.shutman    = nf_sysdb_get_bool("usr.grp.G1.shutdown");

    grp_auth.setupusr   = nf_sysdb_get_bool("usr.grp.G2.sys_setup");
    grp_auth.searchusr  = nf_sysdb_get_bool("usr.grp.G2.search");
    grp_auth.archusr    = nf_sysdb_get_bool("usr.grp.G2.archive");
    grp_auth.recsetusr  = nf_sysdb_get_bool("usr.grp.G2.rec_setup");
    grp_auth.eventusr   = nf_sysdb_get_bool("usr.grp.G2.event");
    grp_auth.audiousr   = nf_sysdb_get_bool("usr.grp.G2.audio");
    grp_auth.micusr     = nf_sysdb_get_bool("usr.grp.G2.microphone");
    grp_auth.remoteusr  = nf_sysdb_get_bool("usr.grp.G2.remote");
    grp_auth.shutusr    = nf_sysdb_get_bool("usr.grp.G2.shutdown");

    memset(&getman, 0x00, sizeof(getman));
    memset(&authman, 0x00, sizeof(authman));

    usrcnt = nf_sysdb_get_uint("usr.UCNT");

    for (i=0, n=0; i < usrcnt; i++) {
      gboolean remote_login;

      snprintf(buff, sizeof(buff), "usr.U%d.grpname", i);
      snprintf(authman.grpname, sizeof(man[i].grpname),"%s", nf_sysdb_get_str_nocopy(buff));

      if( strcmp(authman.grpname, "MANAGER") == 0 )  {
        remote_login = grp_auth.remoteman;
      } else if( strcmp(authman.grpname, "USER" ) == 0 ) {
        remote_login = grp_auth.remoteusr;
      } else if( strcmp(authman.grpname, "ADMIN" ) == 0 ) {
        remote_login = 1;
      } else {
        remote_login = 0;
      }

      if( remote_login ) {
        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "usr.U%d.name", i);
        snprintf(getman[n].usrid, sizeof(man[i].usrid),"%s", nf_sysdb_get_str_nocopy(buff));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "usr.U%d.pass", i);
        snprintf(getman[n].passwd , sizeof(man[i].passwd),"%s", nf_sysdb_get_str_nocopy(buff));
        authman.usrcnt = ++n;
      }
    }

    getman[0].usrcnt = authman.usrcnt;
  } else {
    memcpy(getman, man, sizeof(getman));
  }

  if ( getman[0].usrcnt == 0 ) {
    g_warning("%s user nothing error", __FUNCTION__);
    return;
  }

  if ( (fp = fopen(_DVRauthFilePath, "w")) == NULL ) {
    g_warning("%s file oepn error", __FUNCTION__);
    return;
  }

  for (i = 0; i < getman[0].usrcnt; i++) {
    fprintf(fp, "%s:", getman[i].usrid);
    fprintf(fp, "%s\n", getman[i].passwd);
  }

#ifdef ENABLE_FWUP_ACCOUNT
  {
    unsigned char tmp[64];
    unsigned char cal_mac[16];
    unsigned char macaddr[64];

    memset(macaddr, 0x00, sizeof(macaddr));
    strncpy( macaddr, nf_sysdb_get_str_nocopy("sys.info.mac"), sizeof(macaddr)-1 );

    cal_mac[0] = (unsigned char)(((macaddr[0] + macaddr[5]) & 0xff) / 2);
    cal_mac[1] = (unsigned char)((macaddr[1] + macaddr[3]) & 0xff);
    cal_mac[2] = (unsigned char)((macaddr[2] + macaddr[4]) & 0xff) / 2;
    
    snprintf(tmp, 64, "%02X%02X%02X@3246", cal_mac[0], cal_mac[1], cal_mac[2]);
    fprintf(fp, "%s%s%s:%s\n", "Fw","Up","3398", tmp);
  }
#endif

  fchmod(fileno(fp), S_IEXEC);

  fclose(fp);
}

  static void
_webbase_sysdbchange_make_infofile_cb_func(NF_NOTIFY_INFO *pinfo, gpointer data) {
  g_return_if_fail(pinfo != NULL);

  _webbase_sysdbchange_make_infofile(NULL, NULL);
  _webbase_sysdbchange_make_infofile(NULL, NULL);
  _webbase_sysdbchange_make_infofile(NULL, NULL);

  nf_sysdbchange_make_authfile(NULL);
  _nf_webbase->sysdb_change = 1;
}

//{PROP_LOG, "log", 0, NF_NOTIFY_POINTER, NULL , NULL},
  static void
_webbase_live_log_cb_func(NF_NOTIFY_INFO *pinfo, gpointer data) {
  gpointer    msg;
  NF_LOG_DATA *log_data = NULL;

  g_return_if_fail( pinfo->type == NF_NOTIFY_POINTER) ;
  msg = pinfo->p.ptr;
  log_data = g_malloc(sizeof(NF_LOG_DATA));
  g_return_if_fail( log_data != NULL ) ;

  if ( log_data->type == LT_SYSTEM_DEBUG ) {
    g_message("%s LT_SYSTEM_DEBUG skip", __func__);
    return;
  }
  memcpy(log_data, msg, sizeof(NF_LOG_DATA) );

#ifdef _DEBUG_LIVE_LOG
  g_message("%s timestamp[%lld] type[%d] param1[%d] param2[%d] text[%s]",
          __FUNCTION__,
          log_data->timestamp, log_data->type,
          log_data->param1, log_data->param2,
          log_data->text );
#endif

  if ( _nf_webbase->live_log_queue == NULL ) {
    _nf_webbase->live_log_queue = g_async_queue_new();
  }

  while ( g_async_queue_length(_nf_webbase->live_log_queue) >= MAX_LIVE_LOG - 1 ) {
    NF_LOG_DATA *log_data_tmp = NULL;
    log_data_tmp = g_async_queue_pop(_nf_webbase->live_log_queue);
    if (log_data_tmp != NULL) {
      g_free(log_data_tmp);
    }
  }

  g_async_queue_push(_nf_webbase->live_log_queue, log_data);
}

  static void
_webbase_live_log_release(void) {
  if ( _nf_webbase->live_log_queue == NULL ) {
    return;
  }

  while ( g_async_queue_length(_nf_webbase->live_log_queue) ) {
    NF_LOG_DATA *log_data_tmp = NULL;
    log_data_tmp = g_async_queue_pop(_nf_webbase->live_log_queue);
    if (log_data_tmp != NULL) {
      g_free(log_data_tmp);
    }
  }

  return;
}

  WEBBASE_LIVE_LOG*
nf_webbase_live_log_pop(void) {
  gint i;
  WEBBASE_LIVE_LOG *log = NULL;

  log = g_malloc0(sizeof(WEBBASE_LIVE_LOG));
  log->log_cnt = g_async_queue_length(_nf_webbase->live_log_queue);
  g_return_val_if_fail(log->log_cnt < MAX_LIVE_LOG, NULL);

  for ( i = 0; i < log->log_cnt; i++ ) {
    log->buff[i] = g_async_queue_pop(_nf_webbase->live_log_queue);
  }

  return log;
}

  void
nf_webbase_live_log_push(WEBBASE_LIVE_LOG *log_data) {
  gint i;
  gint log_cnt = 0;

  g_return_if_fail(log_data != NULL);
  g_return_if_fail(log_data->log_cnt < MAX_LIVE_LOG);
  g_return_if_fail( _nf_webbase->live_log_queue != NULL) ;

  log_cnt = g_async_queue_length(_nf_webbase->live_log_queue);

  if ( log_data->log_cnt + log_cnt >= MAX_LIVE_LOG)
  {
    gint popcnt = log_data->log_cnt + log_cnt - MAX_LIVE_LOG + 1;

    for ( i = 0; i < popcnt; i++) {
      NF_LOG_DATA *log_data_tmp = NULL;

      log_data_tmp = g_async_queue_pop(_nf_webbase->live_log_queue);

      if (log_data_tmp != NULL) {
        g_free(log_data_tmp);
      }
    }
  }

  for ( i = 0; i < log_data->log_cnt; i++ ) {
    if ( log_data->buff[i]->param1 < WEB_NUM_VIDEO_CH ) {
      g_async_queue_push(_nf_webbase->live_log_queue, log_data->buff[i]);
    }
  }

  g_return_if_fail(log_data->log_cnt < MAX_LIVE_LOG);
}

////////////////////////////////////////////////////////////////////////////////////
  static void
_webbase_time_change_cb_func(NF_NOTIFY_INFO *pinfo, gpointer data) {
  _webbase_live_status_cstack_init();
}
////////////////////////////////////////////////////////////////////////////////////
#define MAX_STATUS_CNT (10+1)

typedef struct _WEBBASE_LIVE_STATUS_CSTACK_T
{
    gint front;
    gint rear;
    WEBBASE_LIVE_STATUS _live_status[MAX_STATUS_CNT];
} WEBBASE_LIVE_STATUS_CSTACK;

static WEBBASE_LIVE_STATUS_CSTACK _live_status_cstack;

  void
_webbase_live_status_cstack_init(void){
  g_mutex_lock (cstack_mutex);
  memset(&_live_status_cstack, 0, sizeof(WEBBASE_LIVE_STATUS_CSTACK));
  g_mutex_unlock (cstack_mutex);
}

  static gint
_webbase_live_status_isEmpty(void) {
  return ( _live_status_cstack.rear == _live_status_cstack.front );
}

  static gint
_webbase_live_status_isFull(void) {
  return ( (_live_status_cstack.rear+1)%MAX_STATUS_CNT == _live_status_cstack.front );
}

  static guint
_webbase_live_status_cstack_length() {
  return (_live_status_cstack.rear % MAX_STATUS_CNT);
}

  static void
_webbase_live_status_cstack_push(WEBBASE_LIVE_STATUS status) {
  WEBBASE_LIVE_STATUS tmp_status;

  g_mutex_lock (cstack_mutex);
  gint *rear = &(_live_status_cstack.rear);

  tmp_status = _webbase_live_status_cstack_get_position_read(*rear);

  if ( tmp_status.curr_gmttime == status.curr_gmttime ) {
    _webbase_live_status_cstack_update(status);
  } else {
    if ( _webbase_live_status_isFull() ) {
      _webbase_live_status_cstack_pop();
    }

    *rear = (*rear + 1) % MAX_STATUS_CNT;
    memcpy(&_live_status_cstack._live_status[*rear], &status, sizeof(WEBBASE_LIVE_STATUS) );
  }
  g_mutex_unlock (cstack_mutex);
}

  static WEBBASE_LIVE_STATUS
_webbase_live_status_cstack_pop(void) {
  gint *front = &(_live_status_cstack.front);

  if ( _webbase_live_status_isEmpty() ) {
    WEBBASE_LIVE_STATUS retstatus;
    memset( &retstatus, 0x00, sizeof(WEBBASE_LIVE_STATUS) );
    return retstatus;
  }

  *front = ( *front + 1 ) % MAX_STATUS_CNT;

  return (_live_status_cstack._live_status[(*front)]);
}

  static void
_webbase_live_status_cstack_update(WEBBASE_LIVE_STATUS status) {
  WEBBASE_LIVE_STATUS *rear_status = &(_live_status_cstack._live_status[_live_status_cstack.rear]);
  gint ch;

  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    rear_status->act_alarm[ch] |= status.act_alarm[ch];
    rear_status->act_alarm_out[ch] |= status.act_alarm_out[ch];
    rear_status->act_motion[ch] |= status.act_motion[ch];
    rear_status->act_vloss[ch] |= status.act_vloss[ch];

    if ( rear_status->act_recording[ch] != status.act_recording[ch] ) {
      rear_status->act_recording[ch] = status.act_recording[ch];
    }
  }

  rear_status->act_alarm[ch] = '\0';
  rear_status->act_motion[ch] = '\0';
  rear_status->act_alarm_out[ch] = '\0';
  rear_status->act_vloss[ch] = '\0';
}

  static WEBBASE_LIVE_STATUS
_webbase_live_status_cstack_get_position_read(gint idx) {
  WEBBASE_LIVE_STATUS retstatus;

  if( (idx < 0) || (idx > MAX_STATUS_CNT) ) {
    memset( &retstatus, 0x00, sizeof(WEBBASE_LIVE_STATUS) );
    return retstatus;
  }

  if ( _webbase_live_status_isEmpty() ) {
    memset( &retstatus, 0x00, sizeof(WEBBASE_LIVE_STATUS) );
    return retstatus;
  }

  memcpy( &retstatus, &(_live_status_cstack._live_status[idx]), sizeof(WEBBASE_LIVE_STATUS) );

  return retstatus;
}

  WEBBASE_LIVE_STATUS
nf_webbase_live_status_cstack_get_interval_read(gint interval, gulong currtime) {
  WEBBASE_LIVE_STATUS retstatus;
  gint rear = _live_status_cstack.rear;
  gint front = _live_status_cstack.front;
  gint idx, ch, i;
  GTimeVal ntv;
  unsigned long long nvr_alarm_in = 0;
  unsigned long long cam_alarm_in = 0;
  unsigned long long nvr_alarm_out = 0;
  unsigned long long cam_alarm_out = 0;
  unsigned long long vloss = 0;
  unsigned long long novideo = 0;
  unsigned long long vid_valid = 0;
  unsigned long long motion = 0;
  gchar   recording[33];
  NF_NOTIFY_INFO *pnotify = NULL;
  int ain_cam=0, ain_dvr=0,
      aout_cam=0, aout_dvr=0;
#if defined(_IPX_0412M4) || defined(_IPX_0824M4) || defined(_IPX_1648M4) || defined(_IPX_0412M4E) || defined(_IPX_0824M4E) || defined(_IPX_1648M4E)
  int board_type=0;
  board_type = nf_sysman_get_pba_type();

  if(board_type == NF_SYSMAN_PBA_TYPE_A) {
    ain_cam = WEB_NUM_SENSOR_CAM;
    aout_cam = WEB_NUM_ALARM_CAM;
    ain_dvr = WEB_NUM_SENSOR_DVR_A;
    aout_dvr = WEB_NUM_ALARM_DVR_A;
  } else {
    ain_cam = WEB_NUM_SENSOR_CAM;
    aout_cam = WEB_NUM_ALARM_CAM;
    ain_dvr = WEB_NUM_SENSOR_DVR_B;
    aout_dvr = WEB_NUM_ALARM_DVR_B;
  }
#else
  ain_cam = WEB_NUM_SENSOR_CAM;
  aout_cam = WEB_NUM_ALARM_CAM;
  ain_dvr = WEB_NUM_SENSOR_DVR;
  aout_dvr = WEB_NUM_ALARM_DVR;
#endif

  char buff[127]; //buffer for reading relay status.

  memset( &retstatus, 0x00, sizeof(WEBBASE_LIVE_STATUS) );
  memset( recording, 0x00, sizeof(recording) );

  pnotify = nf_notify_get("analog_rec");
  if(!pnotify) {
    g_warning("can't get analog_rec notify");
  } else {
    memcpy(recording, pnotify->c.chmap, sizeof(pnotify->c.chmap));
    nf_notify_free(pnotify);
  }

  nvr_alarm_in = nf_notify_get_param0("sensor");
  cam_alarm_in = nf_notify_get_param1("sensor");
  nvr_alarm_out = nf_notify_get_param0("alarm");
  cam_alarm_out = nf_notify_get_param1("alarm");
  vloss = nf_notify_get_param0("vloss");
  vid_valid = nf_notify_get_param_idx("vloss", 2);
  // novideo = nf_notify_get_param1("vloss");
  novideo = var_get_novideo_mask();
  motion = nf_notify_get_param0("motion");

  // IP Camera Sensor
  ch = 0;

  for( i=0 ; i < ain_cam ; i++ ) {
    if (1 & (cam_alarm_in >> ch)) {
      retstatus.act_alarm[i] = '1';
    } else {
      retstatus.act_alarm[i] = '0';
    }
    ch++;
  }

  // DVR Sensor
  ch = 0;

  for( i=0 ; i < ain_dvr ; i++ ) {
    if (1 & (nvr_alarm_in >> ch)) {
      retstatus.act_alarm_dvr[i] = '1';
    } else {
      retstatus.act_alarm_dvr[i] = '0';
    }
    ch++;
  }

  // IP Camera Alarm Out
  ch = 0;

  for( i=0 ; i < aout_cam ; i++ ) {
    if (1 & (cam_alarm_out >> ch)) {
      retstatus.act_alarm_out[i] = '1';
    } else {
      retstatus.act_alarm_out[i] = '0';
    }
    ch++;
  }

  // DVR Alarm Out
  ch = 0;

  for( i=0 ; i < aout_dvr ; i++ ) {
    if (1 & (nvr_alarm_out >> ch)) {
      retstatus.act_alarm_out_dvr[i] = '1';
    } else {
      retstatus.act_alarm_out_dvr[i] = '0';
    }

    ch++;
  }

  // Other Camera Related
  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++) {
    if (1 & (motion >> ch)) {
      retstatus.act_motion[ch] = '1';
    } else {
      retstatus.act_motion[ch] = '0';
    }

    if (1 & (vloss >> ch)) {
      retstatus.act_vloss[ch] = '1';
    } else {
      retstatus.act_vloss[ch] = '0';
    }

    if (1 & (novideo >> ch)) {
      retstatus.act_novideo[ch] = '1';
    } else {
      retstatus.act_novideo[ch] = '0';
    }

    if (1 & (vid_valid >> ch)) {
      retstatus.act_vid_valid[ch] = '1';
    } else {
      retstatus.act_vid_valid[ch] = '0';
    }
  }

  retstatus.act_alarm[ch] = '\0';
  retstatus.act_alarm_dvr[ch] = '\0';
  retstatus.act_motion[ch] = '\0';
  retstatus.act_alarm_out[ch] = '\0';
  retstatus.act_alarm_out_dvr[ch] = '\0';
  retstatus.act_vloss[ch] = '\0';
  retstatus.act_novideo[ch] = '\0';
  retstatus.act_vid_valid[ch] = '\0';

  retstatus.op_type[ch] = '\0';

  snprintf(retstatus.act_recording, sizeof(retstatus.act_recording), "%s", recording);

  g_get_current_time( &ntv);
  retstatus.curr_gmttime =  ntv.tv_sec;

  idx = 0;

  while ( 1 ) {
    WEBBASE_LIVE_STATUS tmpstatus;
    gint cnt;

    memset( &tmpstatus, 0, sizeof(WEBBASE_LIVE_STATUS) );

    cnt = ((MAX_STATUS_CNT + rear ) - (idx++) ) % MAX_STATUS_CNT;

    if (cnt == front) {
      break;
    }

    tmpstatus = _webbase_live_status_cstack_get_position_read(cnt);

    if ( !currtime ) {
      break;
    } else {
      if (tmpstatus.curr_gmttime < (currtime - interval)) {
        break;
      }
    }

    for( ch=0 ; ch < ain_cam ; ch++ ) {
      retstatus.rise_alarm[ch] |= tmpstatus.act_alarm[ch];
    }
    retstatus.rise_alarm[ch] = '\0';

    for( ch=0 ; ch < ain_dvr ; ch++ ) {
      retstatus.rise_alarm_dvr[ch] |= tmpstatus.act_alarm_dvr[ch];
    }
    retstatus.rise_alarm_dvr[ch] = '\0';

    for( ch=0 ; ch < aout_cam ; ch++ ) {
      retstatus.rise_alarm_out[ch] |= tmpstatus.act_alarm_out[ch];
    }
    retstatus.rise_alarm_out[ch] = '\0';

    for( ch=0 ; ch < aout_dvr ; ch++ ) {
      retstatus.rise_alarm_out_dvr[ch] |= tmpstatus.act_alarm_out_dvr[ch];
    }
    retstatus.rise_alarm_out_dvr[ch] = '\0';

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++) {
      retstatus.rise_motion[ch] |= tmpstatus.act_motion[ch];
      retstatus.rise_vloss[ch] |= tmpstatus.act_vloss[ch];
      retstatus.rise_novideo[ch] |= tmpstatus.act_novideo[ch];
      retstatus.rise_vid_valid[ch] |= tmpstatus.act_vid_valid[ch];
      if ( retstatus.rise_recording[ch] != tmpstatus.act_recording[ch] ) {
        retstatus.rise_recording[ch] = tmpstatus.act_recording[ch];
      }
    }

    retstatus.rise_motion[ch] = '\0';
    retstatus.rise_vloss[ch] = '\0';
  }

  retstatus.record_fps      = nf_notify_get_param0("enc_status");

  retstatus.net_client      = nf_notify_get_param0("net_status");

  retstatus.disk_used       = nf_notify_get_param0("disk_usage"); // mb
  retstatus.disk_total      = nf_notify_get_param1("disk_usage");

  retstatus.disk_full       = nf_notify_get_param0("disk_full");
  retstatus.disk_smart      = nf_notify_get_param0("disk_smart");

  retstatus.fs_online       = nf_notify_get_param0("fs_status");
  retstatus.dvr_status      = nf_notify_get_param0("dvr_status");

  retstatus.sysdb_cam_title = nf_notify_get_update_time("sysdb_cam_title");
  retstatus.sysdb_covert    = nf_notify_get_update_time("sysdb_covert");
  retstatus.sysdb_ptz       = nf_notify_get_update_time("sysdb_ptz");
  retstatus.sysdb_tformat   = nf_notify_get_update_time("sysdb_tformat");
  retstatus.sysdb_tzone     = nf_notify_get_update_time("sysdb_tzone");

  return retstatus;
}

  static void
_webbase_live_status_live_status_cb_func(NF_NOTIFY_INFO *pinfo, gpointer data) {
  WEBBASE_LIVE_STATUS status;
  guint packet_len;
  unsigned long long alarm_in = 0;
  unsigned long long alarm_out = 0;
  guint alarm_in_cam = 0;
  guint alarm_out_cam = 0;
  unsigned long long vloss = 0;
  unsigned long long motion = 0;
  gchar   recording[33];
  NF_NOTIFY_INFO *pnotify = NULL;
  gint ch;
  GTimeVal ntv;

  memset(&status, 0x00, sizeof(WEBBASE_LIVE_STATUS));
  memset(recording, 0x00, sizeof(recording));

  pnotify = nf_notify_get("analog_rec");
  if(!pnotify) {
    g_warning("can't get analog_rec notify");
  } else {
    memcpy(recording, pnotify->c.chmap, sizeof(pnotify->c.chmap));
    nf_notify_free(pnotify);
  }

  alarm_in = nf_notify_get_param0("sensor");
  alarm_out = nf_notify_get_param0("alarm");
  vloss = nf_notify_get_param0("vloss");
  motion = nf_notify_get_param0("motion");

  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++) {
    if (1 & (alarm_in >> ch)) {
      status.act_alarm[ch] = '1';
    } else {
      status.act_alarm[ch] = '0';
    }

    if (1 & (motion >> ch)) {
      status.act_motion[ch] = '1';
    } else {
      status.act_motion[ch] = '0';
    }

    if (1 & (alarm_out >> ch)) {
      status.act_alarm_out[ch] = '1';
    } else {
      status.act_alarm_out[ch] = '0';
    }

    if (1 & (vloss >> ch)) {
      status.act_vloss[ch] = '1';
    } else {
      status.act_vloss[ch] = '0';
    }
  }

  status.act_alarm[ch] = '\0';
  status.act_motion[ch] = '\0';
  status.act_alarm_out[ch] = '\0';
  status.act_vloss[ch] = '\0';

  snprintf(status.act_recording, sizeof(status.act_recording), "%s", recording);

  g_get_current_time( &ntv);
  status.curr_gmttime    =  ntv.tv_sec;

  _webbase_live_status_cstack_push(status);
}

/////////////////////////////////////////////////////////////////////////////////////
#if defined(WEBBASE_NOT_USE_WEBSERVER)
  static void
_webbase_webserver_restart(void) {
}

#else
  static void
_webbase_webserver_restart(void) {
  int timeout = 5;
  guint port;
  gchar *ddnssvr;
  guint https_on = 0;
  guint httpauth_method = 0;
  char cmd_make_info[256];
  int websvr_start = 0;
  int websvr_close = 0;

  port = nf_sysdb_get_uint("net.proto.webport");
#if  WEB_FEAT_USE_NETWORK_SECURITY == 1
  https_on = nf_sysdb_get_bool("net.proto.httpson");
  httpauth_method = nf_sysdb_get_uint("net.proto.httpauth_method");
#else
  https_on = _nf_webbase->https_on;
  httpauth_method = _nf_webbase->httpauth_method;
#endif

#if WEB_FEAT_USE_ANTI_ILLEGAL_USE == 1
  // logics from service/nf_issm_ctl.c
  int agr_policy;
  int dev_block;

  agr_policy = (int)nf_sysdb_get_bool("sys.info.agr_policy");
  dev_block = (int)nf_sysdb_get_bool("sys.info.guard.dev_block");

  g_message("%s Web Server Close?? Open? agr[%d][%d] block[%d][%d]",
      __FUNCTION__, g_agr_policy, agr_policy, g_dev_block, dev_block);

  if (g_agr_policy != agr_policy)
  {
    if (g_agr_policy == 0 && agr_policy == 1)
    {
      websvr_start = 1;
      websvr_close = 0;
    }
    else
    {
      websvr_start = 0;
      websvr_close = 1;
    }
    g_agr_policy = agr_policy;
  }
  if (g_dev_block != dev_block)
  {
    if (g_dev_block == 0 && dev_block == 1)
    {
      websvr_start = 0;
      websvr_close = 1;
    }
    else
    {
      websvr_start = 1;
      websvr_close = 0;
    }
    g_dev_block = dev_block;
  }

#else
  _nf_webbase->is_running = TRUE;
  websvr_start = 0;
  websvr_close = 0;
#endif

  if( websvr_close ) {
#if WEB_FEAT_USE_ANTI_ILLEGAL_USE == 1
    g_message("%s Web Server Close! agr[%d][%d] block[%d][%d]",
        __FUNCTION__, g_agr_policy, agr_policy, g_dev_block, dev_block);
#endif

    _nf_webbase->is_running = FALSE;

    proxy_system("/bin/sh /NFDVR/webra/sbin/httpd.sh stop", 1, 3);
  } else if ( websvr_start ) {
#if WEB_FEAT_USE_ANTI_ILLEGAL_USE == 1
      g_message("%s PORT [%d][%d] https[%d] auth[%d] agr,block[%d][%d]",
          __FUNCTION__, port,  _nf_webbase->web_port,
          _nf_webbase->https_on, _nf_webbase->httpauth_method,
          agr_policy, dev_block);
#endif

      _nf_webbase->web_port = port;
      _nf_webbase->https_on = https_on;
      _nf_webbase->httpauth_method = httpauth_method;
      _nf_webbase->is_running = TRUE;

      memset(cmd_make_info, 0x00, sizeof(cmd_make_info));
      sprintf(cmd_make_info, "/bin/sh %s %d %s %s",
          _WEBmairInfoFilePath, port,
          https_on == 1 ? "enable": "disable",
          httpauth_method == 1 ? "digest": "basic");
      g_message("%s PORT [%d][%d] https[%d]",
          __FUNCTION__, port, _nf_webbase->web_port, _nf_webbase->https_on);
      fprintf(stderr, "port[%d]\n", _nf_webbase->web_port);
      proxy_system(cmd_make_info, 1, 3);
      proxy_system("/bin/sh /NFDVR/webra/sbin/httpd.sh restart", 1, 3);

#ifdef ENABLE_ONVIF_DEVICE
      /*********** start_onvif ***********/
      onvif_restart();
      /*********** end_onvif ***********/
#endif

      _nf_webbase->web_port_change = 0;
  } else {
    if( _nf_webbase->is_running ) {
      if ( _nf_webbase->web_port != port
          || _nf_webbase->https_on != https_on
          || _nf_webbase->httpauth_method != httpauth_method ) {

#if WEB_FEAT_USE_ANTI_ILLEGAL_USE == 1
        g_message("%s PORT [%d][%d] https[%d] auth[%d] agr,block[%d][%d]",
            __FUNCTION__, port,  _nf_webbase->web_port,
            _nf_webbase->https_on, _nf_webbase->httpauth_method,
            agr_policy, dev_block);
#endif

        _nf_webbase->web_port = port;
        _nf_webbase->https_on = https_on;
        _nf_webbase->httpauth_method = httpauth_method;

        memset(cmd_make_info, 0x00, sizeof(cmd_make_info));
        sprintf(cmd_make_info, "/bin/sh %s %d %s %s",
            _WEBmairInfoFilePath, port,
            https_on == 1 ? "enable": "disable",
            httpauth_method == 1 ? "digest": "basic");
        g_message("%s PORT [%d][%d] https[%d]", __FUNCTION__, port, _nf_webbase->web_port, _nf_webbase->https_on);
        fprintf(stderr, "port[%d]\n", _nf_webbase->web_port);
        proxy_system(cmd_make_info, 1, 3);
        proxy_system("/bin/sh /NFDVR/webra/sbin/httpd.sh restart", 1, 3);

#ifdef ENABLE_ONVIF_DEVICE
        /*********** start_onvif ***********/
        onvif_restart();
        /*********** end_onvif ***********/
#endif

        _nf_webbase->web_port_change = 0;
      }
    }

  }
}
#endif // defined(WEBBASE_NOT_USE_WEBSERVER)

  static gboolean
_webbase_tmpdir_create(void) {
  //g_message("%s In", __FUNCTION__);

  if ( mkdir("/tmp/webra-image", 0100) == -1) {
    g_warning("%s directory create error", __FUNCTION__);
  }

  if ( mkdir("/tmp/VCAXML", 0100) == -1) {
    g_warning("%s directory create error", __FUNCTION__);
  }

  if ( mkdir("/tmp/webra-passwd", 0100) == -1) {
    g_warning("%s directory create error", __FUNCTION__);
  }

  if ( mkdir("/tmp/webra-uds", 0100) == -1) {
    g_warning("%s directory create error", __FUNCTION__);
  }

  if ( mkdir("/tmp/webra-info", 0100) == -1) {
    g_warning("%s directory create error", __FUNCTION__);
  }

  if ( mkdir("/tmp/webra-log", 0100) == -1) {
    g_warning("%s directory create error", __FUNCTION__);
  }

    if (g_file_test("/NFDVR/webra/htdocs/jpeg", G_FILE_TEST_IS_SYMLINK))
    {
        remove("/NFDVR/webra/htdocs/jpeg");
    }

    if (g_file_test("/NFDVR/webra/passwd", G_FILE_TEST_IS_SYMLINK))
    {
        remove("/NFDVR/webra/passwd");
    }

    if (g_file_test("/NFDVR/webra/htdocs/uds", G_FILE_TEST_IS_SYMLINK))
    {
        remove("/NFDVR/webra/htdocs/uds");
    }

    if (g_file_test("/NFDVR/webra/htdocs/info", G_FILE_TEST_IS_SYMLINK))
    {
        remove("/NFDVR/webra/htdocs/info");
    }

    if (g_file_test("/tmp/webra-tmp", G_FILE_TEST_IS_SYMLINK))
    {
      remove("/tmp/webra-tmp");
    }

    if(symlink("/tmp/webra-image", "/NFDVR/webra/htdocs/jpeg") < 0)
      return FALSE;
    if(symlink("/tmp/webra-passwd", "/NFDVR/webra/passwd") < 0)
      return FALSE;
    if(symlink("/tmp/webra-uds", "/NFDVR/webra/htdocs/uds") < 0)
      return FALSE;
    if(symlink("/tmp/webra-info", "/NFDVR/webra/htdocs/info") < 0)
      return FALSE;
    if(symlink("/tmp", "/tmp/webra-tmp") < 0)
      return FALSE;

    return TRUE;
}

  gboolean
nf_webbase_init(int wait) {
  gboolean ret = TRUE;
  gulong cb_handle = 0;
  gint i;

  g_message("%s Web Viewer Start!", __FUNCTION__);

  if ( _nf_webbase != NULL ) {
    g_free(_nf_webbase);
    _nf_webbase = NULL;
  }

  i = 5;
  while ( _webbase_tmpdir_create() == FALSE) {
    g_warning("%s _webbase_tmpdir_create() FAILED!!", __FUNCTION__);
    sleep(1);

    if( !i-- ) break;
  }

  _nf_webbase = g_object_new ( NF_TYPE_WEBBASE , NULL);

  if( wait ) {
    while( _nf_webbase->init_done != 1) {
      g_usleep(1000);
    }
  }

#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
  // cmm initialize
  _webbase_scm_msg_reciver_start();
#endif
  _webbaseMaksStaticInfo();

  _nf_webbase->live_log_queue = NULL;

  _webbase_get_disk_info();

  cstack_mutex = g_mutex_new();

  _webbase_live_status_cstack_init();

  cb_handle= nf_notify_connect_cb( "log", _webbase_live_log_cb_func,  NULL);
  g_message("%s connect_cb[%ld]",__FUNCTION__, cb_handle );

  cb_handle= nf_notify_connect_cb( "sysdb_change", _webbase_sysdbchange_make_infofile_cb_func,  NULL);
  g_message("%s connect_cb[%ld]",__FUNCTION__, cb_handle );

  cb_handle= nf_notify_connect_cb( "fs_status", _webbase_sysdbchange_make_infofile, NULL);
  g_message("%s connect_cb[%ld]",__FUNCTION__, cb_handle );

  cb_handle= nf_notify_connect_cb( "dvr_status", _webbase_sysdbchange_make_infofile,  NULL);
  g_message("%s connect_cb[%ld]",__FUNCTION__, cb_handle );

  cb_handle= nf_notify_connect_cb( "analog_rec", _webbase_live_status_live_status_cb_func,  NULL);
  g_message("%s connect_cb[%ld]",__FUNCTION__, cb_handle );

  cb_handle= nf_notify_connect_cb( "sensor", _webbase_live_status_live_status_cb_func,  NULL);
  g_message("%s connect_cb[%ld]",__FUNCTION__, cb_handle );

  cb_handle= nf_notify_connect_cb( "alarm", _webbase_live_status_live_status_cb_func, NULL);
  g_message("%s connect_cb[%ld]",__FUNCTION__, cb_handle );

  cb_handle= nf_notify_connect_cb( "vloss", _webbase_live_status_live_status_cb_func, NULL);
  g_message("%s connect_cb[%ld]",__FUNCTION__, cb_handle );

  cb_handle= nf_notify_connect_cb( "motion", _webbase_live_status_live_status_cb_func,  NULL);
  g_message("%s connect_cb[%ld]",__FUNCTION__, cb_handle );

  cb_handle= nf_notify_connect_cb( "time_change", _webbase_time_change_cb_func, NULL);
  g_message("%s connect_cb[%ld]",__FUNCTION__, cb_handle );

  return ret;
}

  static void
_webbase_thread_func (NfWebbase *self) {
  g_return_if_fail(self != NULL);

  g_message("%s start", __FUNCTION__);
  while( _nf_webbase == NULL ) {
    g_usleep(1000);
  }

  self->sysdb_change   = 0;
  self->web_port       = 0;
  self->web_port_change= 0;
  self->is_running = FALSE;

  _webbase_net_init(self);
  _webbase_select_init(self);
  _webbase_sysdbchange_make_infofile(NULL, NULL);
  nf_sysdbchange_make_authfile(NULL);
  _webbase_webserver_restart();

  self->init_done = 1;

  while(self->thread_run)
  {
    _webbase_receive(self);
  }
}

