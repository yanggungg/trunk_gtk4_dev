#include "webra_host.h"
#include "webra_host_scm.h"
#include "webra_host_db.h"
#include "scm.h"

#include "nf_notify.h"

//#define __WEBRA_HOST_SCM_RECEIVER_LOG__

////////////////////////////////////////////////////////////////////////////////
static WEBRA_HOST_THREAD_INFO _webra_host_scm_thread_info;

static GMutex*  mutex_scm_msg_list = NULL;

static GList*   scm_msg_list;
static gint     index_scm_msg_list;
static gboolean is_cmm_mounted = FALSE;
static gboolean scm_is_init = FALSE;

typedef int (*cb_search_cmm_msg)(int, CMM_MESSAGE_T);

#if WEBRA_FEATURE_SCM == TRUE

/*
typedef struct _CMM_MESSAGE_T {
  CMMPORT sender;
  IMSG  msgid;
  int   param;
  bool  dyn_data;
  void  *data;
} CMM_MESSAGE_T;
*/
static gboolean webra_host_scm_init();
static gboolean webra_host_scm_reciver_thread_init();
static void     webra_host_scm_reciver_thread();

static gboolean webra_host_scm_reciver_free_nfnotify(CMM_MESSAGE_T* msg);
static gboolean webra_host_scm_reciver_spend_ttl();
static gboolean webra_host_scm_reciver_push_msg(CMM_MESSAGE_T *msg);
////////////////////////////////////////////////////////////////////////////////
  static gboolean
webra_host_scm_init()
{
  zlog_debug(webra_log_get_host_zc(),"webra_host scm initialize");

  memset(&_webra_host_scm_thread_info, 0x00, sizeof(_webra_host_scm_thread_info));
  _webra_host_scm_thread_info.thread_init = TRUE;

  return TRUE;
}

  static gboolean
webra_host_scm_reciver_thread_init()
{
  scm_msg_list = NULL;
  mutex_scm_msg_list = g_mutex_new();

  while(!is_iux_initialized()) {
    usleep(100*1000);
  }

  while(cmm_mount_on_thread(_webra_host_scm_thread_info.thread) != 0) {
    zlog_debug(webra_log_get_host_zc(),"try cmm_mount_on_thread again.");
    usleep(100*1000);
  }

  is_cmm_mounted = TRUE;

  zlog_debug(webra_log_get_host_zc(),"SCM msg reciver mounted");
  _webra_host_scm_thread_info.thread_init = TRUE;

  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_host_scm_receiver_main()
{
  zlog_debug(webra_log_get_host_zc(),"SCM notify receiver start");

  webra_host_scm_init();

#if 1
  _webra_host_scm_thread_info.thread_run = TRUE;

  // _webra_host_scm_thread_info.thread =
  //   g_thread_create((GThreadFunc)webra_host_scm_reciver_thread, NULL, FALSE, NULL);
  _webra_host_scm_thread_info.thread =
    g_thread_new("webra_host_scm", (GThreadFunc)webra_host_scm_reciver_thread, NULL);
#endif

  return TRUE;
}

  static void
webra_host_print_scm_msg_queue_state()
{
  GList *curr_node = scm_msg_list;
  WEBRA_HOST_SCM_MSG_T  *scm_msg;
  CMM_MESSAGE_T   *cmm_msg;

  gint first, last;
  if (curr_node == NULL) return;

  // zlog_debug(webra_log_get_host_zc(),"\nSCM MSG QUEUE STATUS");
  // zlog_debug(webra_log_get_host_zc(),"-----------------------------");
  // zlog_debug(webra_log_get_host_zc(),"INDEX TTL MSGID   PARAM  DNY DATASTRING");
  // zlog_debug(webra_log_get_host_zc(),"-----------------------------");
  // while(curr_node != NULL) {

  //   scm_msg = (WEBRA_HOST_SCM_MSG_T *)curr_node->data;
  //   cmm_msg = scm_msg->msg;

  //   zlog_debug(webra_log_get_host_zc(),"%5d %3d %5x %9d %2d   %s",
  //         scm_msg->index,
  //         scm_msg->ttl,
  //         cmm_msg->msgid,
  //         cmm_msg->param,
  //         cmm_msg->dyn_data,
  //         cmm_msg->data);
  //   curr_node = g_list_next(curr_node);
  // }
  // zlog_debug(webra_log_get_host_zc(),"-----------------------------");
  curr_node = scm_msg_list;
  curr_node = g_list_first(curr_node);
    scm_msg = (WEBRA_HOST_SCM_MSG_T *)curr_node->data;
  first = scm_msg->index;
  curr_node = g_list_last(curr_node);
  scm_msg = (WEBRA_HOST_SCM_MSG_T *)curr_node->data;
  last = scm_msg->index;
  zlog_error(webra_log_get_host_zc(),"scm index start : %d", first);
  zlog_error(webra_log_get_host_zc(),"scm index end   : %d", last);
  if (last < first) {
    last += 1000;
  }
  zlog_debug(webra_log_get_host_zc(),"scm index count : %d", last - first);
  return;
}

  static void
webra_host_scm_reciver_thread() {
  CMM_MESSAGE_T cmm_msg;
  gint  remain_cmm_msg,
        i;

  webra_host_scm_reciver_thread_init();

  scm_is_init = TRUE;

  while(TRUE) {
    //zlog_debug(webra_log_get_host_zc(),"webra_host scm reciver running..");
    webra_host_scm_lock();

    webra_host_scm_reciver_spend_ttl();

    remain_cmm_msg = cmm_get_message_count(CMMPT_WEB);
    //zlog_debug(webra_log_get_host_zc(),"new cmm msg count : %d\n", remain_cmm_msg);

    for ( i = 0 ; i < remain_cmm_msg ; i += 1) {
      cmm_get_message(&cmm_msg);
      webra_host_scm_reciver_push_msg(&cmm_msg);
    }
#ifdef __WEBRA_HOST_SCM_RECEIVER_LOG__
    webra_host_print_scm_msg_queue_state();
#endif
    webra_host_scm_unlock();
    sleep(1);
  }
}

////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_host_scm_reciver_is_nfnotify(IMSG msgid)
{
  return (msgid >= INFY_NFNOTIFY_MIN) && (msgid <= INFY_NFNOTIFY_MAX);
}

  static gboolean
webra_host_scm_reciver_free_nfnotify(CMM_MESSAGE_T* msg)
{
  NF_NOTIFY_INFO *notify;

  if (webra_host_scm_reciver_is_nfnotify(msg->msgid)) {
    notify = (NF_NOTIFY_INFO *)msg->data;
    if (notify != NULL && notify->type == NF_NOTIFY_POINTER) {
      // g_message("%s, %d, %s", __FUNCTION__, __LINE__, iux_translate_msg_desc(msg->msgid));
      ifree(notify->p.ptr);
      return TRUE;
    }
  }

  return FALSE;
}


//   static gboolean
// webra_host_scm_reciver_extract_nfnotify(CMM_MESSAGE_T *msg, char *dest_data) {
//   NF_NOTIFY_INFO *src = (NF_NOTIFY_INFO *)msg->data;
//   int ret = FALSE;
//   memset(dest_data, 0x00, sizeof(dest_data));

//   switch (src->type) {
//     case NF_NOTIFY_PARAM:

//       sprintf(dest_data, "&param_0=%d&param_1=%d&param_2=%d&param_3=%d",
//         src->d.params[0], src->d.params[1], src->d.params[2], src->d.params[3] );
//       ret = TRUE;
//       break;

//     case NF_NOTIFY_CHMAP:
//       sprintf(dest_data, "&chmap=%s", src->c.chmap);
//       ret = TRUE;
//       break;

//     case NF_NOTIFY_POINTER:
//       sprintf(dest_data, "&ptrlen=%d", src->p.len);
//       break;

//     default:
//       ret = FALSE;
//       break;
//   }
//   //tmp_msg

//   return ret;
// }
////////////////////////////////////////////////////////////////////////////////
  static gboolean
webra_host_scm_reciver_spend_ttl()
{
  WEBRA_HOST_SCM_MSG_T  *scm_msg;
  CMM_MESSAGE_T   *cmm_msg;
  GList *curr_node,
        *temp_node;

  curr_node = scm_msg_list;

  while(curr_node != NULL) {
    scm_msg = (WEBRA_HOST_SCM_MSG_T *)curr_node->data;
    scm_msg->ttl -= 1;

    if (scm_msg->ttl < 0) {

      temp_node = g_list_next(curr_node);
      cmm_msg = scm_msg->msg;

      if (cmm_msg->msgid == IRPL_SCM_CONFIRM_FWUP_BY_WEB ||
          cmm_msg->msgid == INFY_SCM_PREPARE_FWUP_OPEN ||
          cmm_msg->msgid == IRET_SCM_PREPARE_FWUP_VALIDATE ||
          cmm_msg->msgid == IRET_SCM_PREPARE_FWUP_DATABACKUP ||
          cmm_msg->msgid == IRET_SCM_PREPARE_FWUP_CMPL) {
        g_message("SCM_FWUP [webra2] EXPIRED msgid=0x%x param=%d Browser missed it!", cmm_msg->msgid, cmm_msg->param);
      }

      webra_host_scm_reciver_free_nfnotify(cmm_msg);
      if (cmm_msg->dyn_data && cmm_msg->data) {
        ifree(cmm_msg->data);
      }
      if(scm_msg != NULL && scm_msg->msg != NULL) {
        free(scm_msg->msg);
      }
      if(scm_msg != NULL) {
        free(scm_msg);
      }
      scm_msg_list = g_list_delete_link (scm_msg_list, curr_node);

      curr_node = temp_node;
    } else {
      curr_node = g_list_next(curr_node);
    }
  }

  return TRUE;
}

  static gboolean
webra_host_scm_reciver_push_msg(CMM_MESSAGE_T *msg)
{
  WEBRA_HOST_SCM_MSG_T  *scm_msg;
  CMM_MESSAGE_T   *cmm_msg;

  cmm_msg = g_malloc0(sizeof(CMM_MESSAGE_T));
  memcpy(cmm_msg, msg, sizeof(CMM_MESSAGE_T));

  scm_msg = g_malloc0(sizeof(WEBRA_HOST_SCM_MSG_T));

  index_scm_msg_list += 1;
  index_scm_msg_list %= WEBRA_HOST_SCM_MAX_INDEX;

  scm_msg->index  = index_scm_msg_list;
  scm_msg->ttl    = WEBRA_HOST_SCM_MSG_TTL;
  scm_msg->msg    = cmm_msg;

  scm_msg_list = g_list_append(scm_msg_list, scm_msg);

  if (msg->msgid == IRPL_SCM_CONFIRM_FWUP_BY_WEB ||
      msg->msgid == INFY_SCM_PREPARE_FWUP_OPEN ||
      msg->msgid == IRET_SCM_PREPARE_FWUP_VALIDATE ||
      msg->msgid == IRET_SCM_PREPARE_FWUP_DATABACKUP ||
      msg->msgid == IRET_SCM_PREPARE_FWUP_CMPL) {
    g_message("SCM_FWUP [webra2] push msgid=0x%x param=%d TTL=%d", msg->msgid, msg->param, WEBRA_HOST_SCM_MSG_TTL);
  }

  switch( msg->msgid ){
    case INFY_SET_WEB_FWUP_MOUNT_PATH : 
      _change_fileupload_base_dir(1);
      break;
    case IRET_SCM_PREPARE_FWUP_VALIDATE : 
      set_change_upgrade_prepare_fwup_validate(msg->param);
      break;
    case IREQ_BOOT_NODISK :
      set_boot_event_status(0);
      break;
    case IREQ_BOOT_DISK_NEED_FORMAT :
      set_boot_event_status(1);
      break;
    case IRPL_BOOT_NODISK:
    case IRPL_BOOT_DISK_CONFLICT:
      set_boot_event_status(-1);
      break;
  }

  return TRUE;
}

// search some scm noti/ret id for mobile
  int
webra_search_cmm_msg(CMM_MESSAGE_T *cmm_msg, guint index) {
  WEBRA_HOST_SCM_MSG_T  *scm_msg;
  CMM_MESSAGE_T *tmp_cmm_msg;
  GList   *curr_node;
  int ret;

  if (webra_host_scm_is_init() == FALSE) {
    return FALSE;
  }

  webra_host_scm_lock();
  
  curr_node = webra_host_scm_reciver_get_list(index);
  if (index < 0 || WEBRA_HOST_SCM_MAX_INDEX <= index || !curr_node) {
    index = webra_host_scm_reciver_get_first_index();
  }
  curr_node = webra_host_scm_reciver_get_list(index);

  
  while( curr_node != NULL ) {
    scm_msg = (WEBRA_HOST_SCM_MSG_T *)curr_node->data;
    tmp_cmm_msg = scm_msg->msg;
    if (tmp_cmm_msg->msgid == cmm_msg->msgid) {
      index = scm_msg->index;
      memcpy(cmm_msg, tmp_cmm_msg, sizeof(CMM_MESSAGE_T));
      g_message("[%s][%d] index[%d]", __FUNCTION__, __LINE__,index);
      g_message("[%s][%d] length[%ld]", __FUNCTION__, __LINE__,tmp_cmm_msg->param);
      break;
      // curr_node = curr_node->next;
    } else {
      curr_node = curr_node->next;
    }
  }
  
  if (curr_node) {
        ret = index;
  } else {
        ret = FALSE;
  }

  webra_host_scm_unlock();


  return ret;
}

  int
wait_for_target_scm(int timeout_sec, guint msg_id, guint first_index, cb_search_cmm_msg callback){
  CMM_MESSAGE_T   cmm_msg;
  int ret_idx = FALSE;
  int timeout = timeout_sec * 10;
  g_message("[%s][%d] __ in __ ", __FUNCTION__, __LINE__);

  memset(&cmm_msg, 0x00, sizeof(CMM_MESSAGE_T));
  cmm_msg.msgid = msg_id;
  
  if( first_index == 0 ){
    first_index = webra_host_scm_reciver_get_first_index();
  }
    first_index++;

  while(1){
    ret_idx = webra_search_cmm_msg( &cmm_msg, first_index );
    
    if( ret_idx == FALSE ){
      timeout--;
      if( timeout <= 0 ){
        break;
      }
      usleep(100000);
    }else{
      break;
    } 
  }

  callback( ret_idx, cmm_msg);
  g_message("[%s][%d] __ out __ ", __FUNCTION__, __LINE__);
  return ret_idx;
}


////////////////////////////////////////////////////////////////////////////////

  gint
webra_host_scm_reciver_get_first_index()
{
  WEBRA_HOST_SCM_MSG_T  *scm_msg = NULL;
  GList*  curr_node = NULL;
  gint ret = -1;


  curr_node = g_list_first(scm_msg_list);
  if (curr_node) {
    scm_msg = (WEBRA_HOST_SCM_MSG_T *)curr_node->data;
    ret = scm_msg->index;
  } else {
    ret = -1;
  }

  return ret;
}

  GList*
webra_host_scm_reciver_get_list(gint index)
{
  GList* curr_node = NULL;
  WEBRA_HOST_SCM_MSG_T  *scm_msg = NULL;

  curr_node = scm_msg_list;

  while(curr_node != NULL) {
    scm_msg = (WEBRA_HOST_SCM_MSG_T *)curr_node->data;

    if (scm_msg->index == index) {
      return curr_node;
    }

    curr_node = g_list_next(curr_node);
  }

  return NULL;
}

  GList*
webra_host_scm_reciver_get_list_next(GList* list)
{
  return g_list_next(list);
}
////////////////////////////////////////////////////////////////////////////////

  void
webra_host_scm_lock()
{
  g_mutex_lock(mutex_scm_msg_list);
}

  void
webra_host_scm_unlock()
{
  g_mutex_unlock(mutex_scm_msg_list);
}

  gboolean
webra_host_scm_is_init()
{
  return scm_is_init;
}

////////////////////////////////////////////////////////////////////////////////
#endif // WEBRA_FEATURE_SCM == 1

  CMMPORT
web_uxm_get_cmmport() {
  GThread* ret;

  if (_webra_host_scm_thread_info.thread_init == FALSE || !is_cmm_mounted) {
    ret = NULL;
  } else {
    ret = _webra_host_scm_thread_info.thread;
  }

  return ret;
}

  CALLID
web_uxm_get_callid() {
  GThread* thread;
  thread = webra_host_get_thread();
  return thread;
}
////////////////////////////////////////////////////////////////////////////////
