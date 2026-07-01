#include "webra_host.h"
#include "webra_host_api.h"
#include "webra_host_notify.h"

#include "webra_host_scm.h"
#include "nf_va_object_detector.h"

#include "scm.h"
#include "nf_meta_data.h"
#include "xmm.h"

#define ENGINE_CNVS_W           300
#define ENGINE_CNVS_H           300

#define MAX_OBJ_TRACK_CNT       16
#define OBJ_PT_CNT              4

#define MKB_TAB_SUBGROUP_TITLE_NAME     "mkb_tab_subgroup_title_%d"

#define TRACK_GROUP1_LIST       "person"
#define TRACK_GROUP2_LIST       "aeroplane,bicycle,boat,bus,car,motorbike,sheep,train"
#define TRACK_GROUP3_LIST       "bird,cat,cow,dog,horse"
#define TRACK_OTHERS_LIST       " "

#define TRACK_GROUP1_COLOR      (UX_COLOR_FF0000)
#define TRACK_GROUP2_COLOR      (UX_COLOR_FFFF00)
#define TRACK_GROUP3_COLOR      (UX_COLOR_00FF00)
#define TRACK_OTHERS_COLOR      (UX_COLOR_0000FF)

//temporary define



#if WEBRA_FEATURE_SCM == 1
////////////////////////////////////////////////////////////////////////////////
static void webra_api_server_notify_nf_notify(gint index, CMM_MESSAGE_T *cmm_msg);
static void webra_api_server_notify_scm_notify(gint index, CMM_MESSAGE_T *cmm_msg);

//
static void webra_api_server_notify_infy_disp_wan_ip(gint index, CMM_MESSAGE_T *cmm_msg);
static void webra_api_server_notify_infy_query(gint index, CMM_MESSAGE_T *cmm_msg);
static void webra_api_server_notify_infy_burn(gint index, CMM_MESSAGE_T *cmm_msg);
static void webra_api_server_notify_iret_tst_ftp(gint index, CMM_MESSAGE_T *cmm_msg);
static void webra_api_server_notify_infy_switch_ux_gpu_mode(gint index, CMM_MESSAGE_T *cmm_msg);

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_server_notify_func()
{
  gint    index,
          msg_count;
  GList   *curr_node;

  WEBRA_HOST_SCM_MSG_T  *scm_msg;
  CMM_MESSAGE_T   *cmm_msg;

  if (webra_host_scm_is_init() == FALSE) {
    zlog_error(webra_log_get_host_zc(),"scm initializing...");
    webra_return_int("start", index);
    webra_return_int("count", 0);
    webra_return_string("result", "initializing");
    return TRUE;
  }

  webra_host_scm_lock();
  index = webra_param_int("index");
  if(index < -1) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  curr_node = webra_host_scm_reciver_get_list(index);
  if (index < 0 || WEBRA_HOST_SCM_MAX_INDEX <= index || !curr_node) {
    index = webra_host_scm_reciver_get_first_index();
  }
  curr_node = webra_host_scm_reciver_get_list(index);
  msg_count = 0;

  while (curr_node != NULL) {
    scm_msg = (WEBRA_HOST_SCM_MSG_T *)curr_node->data;
    cmm_msg = scm_msg->msg;

    if (cmm_msg->msgid == IRPL_SCM_CONFIRM_FWUP_BY_WEB ||
        cmm_msg->msgid == IRET_SCM_PREPARE_FWUP_VALIDATE ||
        cmm_msg->msgid == IRET_SCM_PREPARE_FWUP_DATABACKUP ||
        cmm_msg->msgid == IRET_SCM_PREPARE_FWUP_CMPL ||
        cmm_msg->msgid == INFY_SCM_PREPARE_FWUP_OPEN) {
      g_message("SCM_FWUP [webra2] DELIVERED to browser: msgid=0x%x param=%d", cmm_msg->msgid, cmm_msg->param);
    }

    webra_return_int("%d/msgid", cmm_msg->msgid, scm_msg->index);
    webra_return_string("%d/msg", iux_translate_msg_desc(cmm_msg->msgid), scm_msg->index);
    webra_return_int("%d/param", cmm_msg->param, scm_msg->index);
    webra_return_boolean("%d/dynData", (gboolean)cmm_msg->dyn_data, scm_msg->index);

    if (webra_host_scm_reciver_is_nfnotify(cmm_msg->msgid)) {
      webra_api_server_notify_nf_notify(scm_msg->index, cmm_msg);
    } else {
      webra_api_server_notify_scm_notify(scm_msg->index, cmm_msg);
    }
    msg_count += 1;

    if (msg_count >= WEBRA_HOST_SCM_MAX_RETURN_SIZE) {
      break;
    }

    curr_node = webra_host_scm_reciver_get_list_next(curr_node);
  }
  webra_return_int("start", index);
  webra_return_int("count", msg_count);
  webra_return_string("result", "success");

  webra_host_scm_unlock();
  return TRUE;
}
////////////////////////////////////////////////////////////////////////////////
  static void
webra_api_server_notify_nf_notify(gint index, CMM_MESSAGE_T *cmm_msg)
{
  NF_NOTIFY_INFO *data;

  webra_return_string("%d/msgType", "NF_NOTIFY", index);

  if (cmm_msg->dyn_data) {
    data = (NF_NOTIFY_INFO *)cmm_msg->data;

	switch ( cmm_msg->msgid ){
      case INFY_AIBOX_SETUP_CHANGE_NOTIFY :
        webra_api_server_notify_info_aibox_rule_change_notify(index, cmm_msg);
        return;
    }

    switch (data->type) {
      case NF_NOTIFY_PARAM:
        webra_return_string("%d/dataType", "PARAM", index);
        webra_return_uint("%d/data/param0", data->d.params[0], index);
        webra_return_uint("%d/data/param1", data->d.params[1], index);
        webra_return_uint("%d/data/param2", data->d.params[2], index);
        webra_return_uint("%d/data/param3", data->d.params[3], index);
        break;

      case NF_NOTIFY_CHMAP:
        webra_return_string("%d/dataType", "CHMAP", index);
        webra_return_string("%d/data/chmap", data->c.chmap, index);

        break;

      case NF_NOTIFY_POINTER:
        webra_return_string("%d/dataType", "POINTER", index);
        // TODO: msg case...

        switch (cmm_msg->msgid) {
          case INFY_DEEPLEARNING_EVENT_NOTIFY:
            webra_api_server_notify_info_deeplearning_event_notify(index, cmm_msg);
            break;
          case INFY_DEEPLEARNING_OBJECT_NOTIFY:
            webra_api_server_notify_info_deeplearning_object_notify(index, cmm_msg);
            break;
          case INFY_AI_FACE_EVENT_NOTIFY:
            webra_api_server_notify_info_ai_face_event_notify(index, cmm_msg);
            break;
          case INFY_AI_FACE_TRACKINFO_NOTIFY:
            webra_api_server_notify_info_ai_face_trackinfo_notify(index, cmm_msg);
            break;
          case INFY_AI_PLATENO_TRACKINFO_NOTIFY:
            webra_api_server_notify_info_ai_plateno_trackinfo_notify(index, cmm_msg);
            break;
          break;
        }

        break;

      default:
        webra_return_string("%d/dataType", "ERROR", index);
        break;
    }
  }

  return;
}

  static void
webra_api_server_notify_scm_notify(gint index, CMM_MESSAGE_T *cmm_msg)
{
  // gpointer *data;
  // data = (void *)cmm_msg->data;
  QRY_CODE_E error_code;
  webra_return_string("%d/msgType", "SCM_NOTIFY",index);
  
  // for license
  LICENSE_KEY_T *lic_data;
  NF_SYSDB_LICENSE_INFO tmp_license_info;
  guint ch = 0, idx_key_count=0;
  gint real_ch = 0,
       result = 0;
  GTimeVal timestamp;
  // for license


  switch (cmm_msg->msgid) {
    case INFY_DISP_WAN_IP:
      webra_api_server_notify_infy_disp_wan_ip(index, cmm_msg);
      break;

    case INFY_QUERY_SUCCESS:
    case INFY_QUERY_OVER:
    case INFY_QUERY_NO_VIDEODATA:
    case INFY_QUERY_ERROR:
      webra_api_server_notify_infy_query(index, cmm_msg);
      break;

    case INFY_BURN_EXTRACTING:
    case INFY_BURN_ERASING:
    case INFY_BURN_PROG:
    case INFY_BURN_SUCCESS:
    case INFY_BURN_ERROR:
    case INFY_BURN_CANCEL:
      webra_api_server_notify_infy_burn(index, cmm_msg);
      break;
    case INFY_SWITCH_UX_GPU_MODE:
      webra_api_server_notify_infy_switch_ux_gpu_mode(index, cmm_msg);
      break;

    case IRET_SCM_TST_FTP:
      webra_api_server_notify_iret_tst_ftp(index, cmm_msg);
      break;
    case IRET_COMPLETED_GETTING_LICENSE:
      
      lic_data = cmm_msg->data;
      result = cmm_msg->param;

      if(result == 0) {
        webra_return_string("%d/dataType", "OBJECT", index);

        for(ch=0; ch<(WEBRA_FEATURE_CH+1); ch++) { //-1: NVR, 0~16: CAMERA
          (real_ch = ch-1);
          if(real_ch < 0) {
            webra_return_int("%d/data/nvr/key_count", lic_data[ch].key_count, index);
          } else {
            webra_return_int("%d/data/cam/%d/key_count", lic_data[ch].key_count, index, real_ch);
          }

          for(idx_key_count=0; idx_key_count<lic_data[ch].key_count; idx_key_count++) {
            memset(&tmp_license_info, 0x00, sizeof(NF_SYSDB_LICENSE_INFO));
            memset(&timestamp, 0x00, sizeof(GTimeVal));

            g_get_current_time(&timestamp);
            scm_license_decoding_key(real_ch, lic_data[ch].lic_info[idx_key_count].key, &tmp_license_info);

            if(real_ch < 0) { // NVR
              webra_return_string("%d/data/nvr/%d/license_key",  lic_data[ch].lic_info[idx_key_count].key, index, idx_key_count);
              webra_return_string("%d/data/nvr/%d/name", tmp_license_info.name, index, idx_key_count);
              webra_return_long("%d/data/nvr/%d/acquired_date", timestamp.tv_sec, index, idx_key_count);
            } else { // CAMERA
              webra_return_string("%d/data/cam/%d/%d/license_key",  lic_data[ch].lic_info[idx_key_count].key, index, real_ch, idx_key_count);
              webra_return_string("%d/data/cam/%d/%d/name", tmp_license_info.name, index, real_ch, idx_key_count);
              webra_return_long("%d/data/cam/%d/%d/acquired_date", timestamp.tv_sec, index, real_ch, idx_key_count);
            }
          }
        }
      }

      break;
    case IRET_SCM_CHANGE_SYSTEM_TIME:
      //error_code = (QRY_CODE_E)cmm_msg->data;
      error_code = (QRY_CODE_E)cmm_msg->param;
      webra_return_string("%d/dataType", "OBJECT", index);
      webra_return_int("%d/data/error_code", error_code, index);
      switch(error_code) {
        case 0:
          webra_return_string("%d/data/err_type", "INFORMATION");
          webra_return_string("%d/data/err_msg", "The system time is changed successfully.", index);
        break;
        case ER_VFS_STOPPING:
          webra_return_string("%d/data/err_type", "ERROR");
          webra_return_string("%d/data/err_msg", "It's unable to stop the file system.", index);
        break;
        case ER_DATA_DELETING:
          webra_return_string("%d/data/err_type", "ERROR");
          webra_return_string("%d/data/err_msg", "It's unable to delete the data due to reserved one.", index);
        break;
        default:
          webra_return_string("%d/data/err_type", "ERROR");
          webra_return_string("%d/data/err_msg", "TBD", index);
        break;
      }
    break;
    case INFY_EMAIL_VERIFICATION_RESULT:
      error_code = (gint)cmm_msg->param;
      webra_return_string("%d/dataType", "OBJECT", index);
      webra_return_int("%d/data/error_code", error_code, index);
    break;
    default:
      webra_return_string("%d/dataType", "ERROR", index);
      webra_return_string("%d/data/param0", "(need implement in webra_api_notify.c)", index);
      break;
  }

  return;
}
////////////////////////////////////////////////////////////////////////////////
//
// Implement NF NOTIFY specificant below
//
////////////////////////////////////////////////////////////////////////////////

// ...

////////////////////////////////////////////////////////////////////////////////
//
// Implement SCM NOTIFY specificant below
// dataType value must be 'NONE', 'OBJECT'
////////////////////////////////////////////////////////////////////////////////

/* INFY_DISP_WAN_IP */
  static void
webra_api_server_notify_infy_disp_wan_ip(gint index, CMM_MESSAGE_T *cmm_msg)
{
  gpointer *data;
  data = (void *)cmm_msg->data;

  webra_return_string("%d/dataType", "STRING", index);
  webra_return_string("%d/data", (char *)data, index);

  return;
}

/* INFY_QUERY_SUCCESS */
/* INFY_QUERY_OVER */
/* INFY_QUERY_NO_VIDEODATA */
/* INFY_QUERY_ERROR */
  static void
webra_api_server_notify_infy_query(gint index, CMM_MESSAGE_T *cmm_msg)
{
  unsigned long long vsize;
  unsigned long long i;
  gchar buff[32];
  NF_ARCH_AVI_INFO* param;
  QRY_CODE_E error_code;
  GTimeVal gtimeval;

  switch(cmm_msg->msgid) {
    case INFY_QUERY_SUCCESS:
    case INFY_QUERY_NO_VIDEODATA:
      vsize = 0;
      param = (NF_ARCH_AVI_INFO *)cmm_msg->data;

      webra_return_string("%d/dataType", "OBJECT", index);
      webra_return_int("%d/data/arch_id", param->arch_id, index);
      ifn_convert_storage_size(buff, param->total_size);
      webra_return_string("%d/data/total_size", buff, index);
      for (i = 0 ; i < WEBRA_FEATURE_CH ; i += 1) {
        if (param->channel_mask & (1ULL << i)) {
          vsize += param->ch_size[i];
        }
      }
      // extra case (unsigned long long);
      snprintf(buff, sizeof(buff), "%llu", vsize);
      webra_return_string("%d/data/vedio_size", buff, index);

      break;

    case INFY_QUERY_OVER:
      vsize = 0;
      param = (NF_ARCH_AVI_INFO *)cmm_msg->data;

      webra_return_string("%d/dataType", "OBJECT", index);
      webra_return_int("%d/data/arch_id", param->arch_id, index);
      ifn_convert_storage_size(buff, param->total_size);
      webra_return_string("%d/data/total_size", buff, index);
      for (i = 0 ; i < WEBRA_FEATURE_CH ; i += 1) {
        if (param->channel_mask & (1ULL << i)) {
          vsize += param->ch_size[i];
        }
      }
      // extra case (unsigned long long);
      snprintf(buff, sizeof(buff), "%llu", vsize);
      webra_return_string("%d/data/vedio_size", buff, index);
      GUINT64_TO_GTIMEVAL(param->time_end, gtimeval);
      webra_return_int("%d/data/end_time", gtimeval.tv_sec, index);

      break;

    case INFY_QUERY_ERROR:
      error_code = (QRY_CODE_E)cmm_msg->data;
      webra_return_string("%d/dataType", "OBJECT", index);
      webra_return_int("%d/data/error_code", error_code, index);
      switch (error_code) {
        case QRY_CODE_FULL_LIST:
          webra_return_string("%d/data/error_msg", "QRY_CODE_FULL_LIST", index);
          break;
        case QRY_CODE_FAIL_LOCK:
          webra_return_string("%d/data/error_msg", "QRY_CODE_FAIL_LOCK", index);
          break;
        case QRY_CODE_INV_COMMAND:
          webra_return_string("%d/data/error_msg", "QRY_CODE_INV_COMMAND", index);
          break;
        case QRY_CODE_INV_DEV:
          webra_return_string("%d/data/error_msg", "QRY_CODE_INV_DEV", index);
          break;
        case QRY_CODE_INV_PARAM:
          webra_return_string("%d/data/error_msg", "QRY_CODE_INV_PARAM", index);
          break;
        case QRY_CODE_INV_MEDIA:
          webra_return_string("%d/data/error_msg", "QRY_CODE_INV_MEDIA", index);
          break;
        case QRY_CODE_FAIL:
          webra_return_string("%d/data/error_msg", "QRY_CODE_FAIL", index);
          break;
        case QRY_CODE_FAIL_WRITING:
          webra_return_string("%d/data/error_msg", "QRY_CODE_FAIL_WRITING", index);
          break;
        default:
          webra_return_string("%d/data/error_msg", "UNKNOWN", index);
          break;
      }
      break;
  }

  return;
}

/* INFY_BURN_EXTRACTING */
/* INFY_BURN_ERASING */
/* INFY_BURN_PROG */
/* INFY_BURN_SUCCESS */
/* INFY_BURN_ERROR */
/* INFY_BURN_CANCEL */
  static void
webra_api_server_notify_infy_burn(gint index, CMM_MESSAGE_T *cmm_msg)
{
  BRN_CODE_E error_code;

  switch(cmm_msg->msgid) {
    case INFY_BURN_EXTRACTING:
    case INFY_BURN_ERASING:
    case INFY_BURN_PROG:
      webra_return_string("%d/dataType", "OBJECT", index);
      webra_return_int("%d/data/rate", (gint)(cmm_msg->data), index);
      break;

    case INFY_BURN_SUCCESS:
      break;

    case INFY_BURN_ERROR:
    __DEBUG__;
      error_code = (BRN_CODE_E)(cmm_msg->data);
      __DEBUG__;
      webra_return_string("%d/dataType", "OBJECT", index);
      __DEBUG__;
      webra_return_uint("%d/data/error_code", error_code, index);
      zlog_debug(webra_log_get_host_zc(),"error_code = %d", error_code);
      __DEBUG__;
      switch (error_code) {
        case BRN_SUCCESS:
          webra_return_string("%d/data/error_msg", "BRN_SUCCESS", index);
          break;
        case BRN_CODE_INV_COMMAND:
          webra_return_string("%d/data/error_msg", "BRN_CODE_INV_COMMAND", index);
          break;
        case BRN_CODE_INV_DEV:
          webra_return_string("%d/data/error_msg", "BRN_CODE_INV_DEV", index);
          break;
        case BRN_CODE_INV_PARAM:
          webra_return_string("%d/data/error_msg", "BRN_CODE_INV_PARAM", index);
          break;
        case BRN_CODE_FULL_MEDIA:
          webra_return_string("%d/data/error_msg", "BRN_CODE_QRY_CODE_INV_MEDIALFULL_MEDIA", index);
          break;
        case BRN_CODE_NOTERASABLE_MEDIA:
          webra_return_string("%d/data/error_msg", "BRN_CODE_NOTERASABLE_MEDIA", index);
          break;
        case BRN_CODE_FAIL_WRITING:
          webra_return_string("%d/data/error_msg", "BRN_CODE_QRY_CODE_FAILFAIL_WRITING", index);
          break;
        case BRN_CODE_NEXT_MEDIA:
          webra_return_string("%d/data/error_msg", "BRN_CODE_NEXT_MEDIA", index);
          break;
        case BRN_CODE_CANCELED:
          webra_return_string("%d/data/error_msg", "BRN_CODE_CANCELED", index);
          break;
        case BRN_CODE_FTP_CONN:
          webra_return_string("%d/data/error_msg", "BRN_CODE_FTP_CONN", index);
          break;
        case BRN_CODE_FTP_AUTH:
          webra_return_string("%d/data/error_msg", "BRN_CODE_FTP_AUTH", index);
          break;
        case BRN_CODE_FTP_FAIL:
          webra_return_string("%d/data/error_msg", "BRN_CODE_FTP_FAIL", index);
          break;
        case BRN_CODE_FAIL_MULTISESSION:
          webra_return_string("%d/data/error_msg", "BRN_CODE_FAIL_MULTISESSION", index);
          break;
        case BRN_CODE_NOTSUPP_MULTISESSION:
          webra_return_string("%d/data/error_msg", "BRN_CODE_NOTSUPP_MULTISESSION", index);
          break;
        case BRN_CODE_UNKNOWN_BUG:
          webra_return_string("%d/data/error_msg", "BRN_CODE_UNKNOWN_BUG", index);
          break;

        default:
          webra_return_string("%d/data/error_msg", "UNKNOWN", index);
          break;
      }
      break;

    case INFY_BURN_CANCEL:
      webra_return_string("%d/dataType", "NONE", index);
      scm_end_burning();
      break;

    default:
      break;
  }

  return;
}

/* INFY_SWITCH_UX_GPU_MODE */
  static void
webra_api_server_notify_infy_switch_ux_gpu_mode(gint index, CMM_MESSAGE_T *cmm_msg)
{
  webra_return_string("%d/dataType", "PARAM", index);
  switch(cmm_msg->param) {
    case GPU_NONE:
      webra_return_string("%d/data/msg", "GPU_NONE", index);
      break;
    case GPU_FISHEYE:
      webra_return_string("%d/data/msg", "GPU_FISHEYE", index);
      break;
    case GPU_DLVA:
      webra_return_string("%d/data/msg", "GPU_DLVA", index);
      break;
  }
}

/* IRET_SCM_TST_FTP */
  static void
////////////////////////////////////////////////////////////////////////////////
webra_api_server_notify_iret_tst_ftp(gint index, CMM_MESSAGE_T *cmm_msg)
{
  BRN_CODE_E* error_code;

  webra_return_string("%d/dataType", "OBJECT", index);
  switch(cmm_msg->param) {
    case FTP_CODE_CONN:
      webra_return_string("%d/data/msg", "FTP_CODE_CONN", index);
      break;
    case FTP_CODE_AUTH:
      webra_return_string("%d/data/msg", "FTP_CODE_AUTH", index);
      break;
    case BRN_CODE_FAIL_WRITING:
      webra_return_string("%d/data/msg", "BRN_CODE_FAIL_WRITING", index);
      break;
    case FTP_CODE_FAIL:
      webra_return_string("%d/data/msg", "FTP_CODE_FAIL", index);
      break;
    case FTP_SUCCESS:
      webra_return_string("%d/data/msg", "FTP_SUCCESS", index);
      break;
  }
}
////////////////////////////////////////////////////////////////////////////////

gint _delete_temp_bmp_file(gpointer param_data) {
  char filepath[128];

  memset(filepath, 0x00, sizeof(filepath));
  // memcpy(filepath, param_data, sizeof(filepath));
  snprintf(filepath, sizeof(filepath), "%s", (char*)param_data);

  // snprintf(filepath, sizeof(filepath), "/tmp/webra-image/%d_%d.bmp", timestamp->tv_sec, timestamp->tv_usec);

  g_message("remove bmp file: %s", filepath);

  remove(filepath);
  if(param_data != NULL) {
    g_free(param_data);
  }
  
  return FALSE;
}
  void
webra_api_server_notify_info_deeplearning_event_notify(gint index, CMM_MESSAGE_T *cmm_msg) {
  NF_NOTIFY_INFO *pInfo = ((NF_NOTIFY_INFO *)(cmm_msg)->data);
  DVA_MSG *dva_event = pInfo->p.ptr;
  GTimeVal timestamp;
  char *filepath = NULL;
  char webra_filepath[128];

  filepath = malloc(sizeof(char)*128);

  memset(&timestamp, 0x00, sizeof(GTimeVal));
  memset(filepath, 0x00, sizeof(filepath));
  memset(webra_filepath, 0x00, sizeof(webra_filepath));

  if (dva_event->type == DVA_INTRUSION_DETECTION) {
    webra_return_string("%d/data/object/name", dva_event->intrusion_detection.name, index);
    webra_return_uint("%d/data/object/confidence", (gint)(dva_event->intrusion_detection.confidence*100), index);

    webra_return_long("%d/data/image/coords/0", dva_event->intrusion_detection.bbox.coords[0], index);
    webra_return_long("%d/data/image/coords/1", dva_event->intrusion_detection.bbox.coords[1], index);
    webra_return_long("%d/data/image/coords/2", dva_event->intrusion_detection.bbox.coords[2], index);
    webra_return_long("%d/data/image/coords/3", dva_event->intrusion_detection.bbox.coords[3], index);
  } else if(dva_event->type == DVA_ILLEGAL_PARKING) {
    webra_return_string("%d/data/object/name", dva_event->illegal_parking.name, index);
    webra_return_uint("%d/data/object/confidence", (gint)(dva_event->illegal_parking.confidence*100), index);

    webra_return_long("%d/data/image/coords/0", dva_event->intrusion_detection.bbox.coords[0], index);
    webra_return_long("%d/data/image/coords/1", dva_event->intrusion_detection.bbox.coords[1], index);
    webra_return_long("%d/data/image/coords/2", dva_event->intrusion_detection.bbox.coords[2], index);
    webra_return_long("%d/data/image/coords/3", dva_event->intrusion_detection.bbox.coords[3], index);
  }

  webra_return_int("%d/data/object/ch", dva_event->ch, index);
  webra_return_long("%d/data/object/time/tv_sec", (glong)dva_event->timestamp, index);
  webra_return_long("%d/data/object/time/tv_usec", (glong)dva_event->timestampl*5*1000, index);

  g_get_current_time(&timestamp);

  snprintf(filepath, (sizeof(char) * 128), "/tmp/webra-image/%ld_%ld.jpeg", timestamp.tv_sec, timestamp.tv_usec);
  snprintf(webra_filepath, sizeof(webra_filepath), "/jpeg/%ld_%ld.jpeg", timestamp.tv_sec, timestamp.tv_usec);
  webra_return_string("%d/data/image/path", webra_filepath, index);

  g_timeout_add(10*1000, _delete_temp_bmp_file, filepath);

  FILE *fp = fopen(filepath, "wb");
  if(fp) {
    fwrite(dva_event->snapshot.data,1,dva_event->snapshot.size,fp); 
  } else {
    g_message("file open error");
  }

  fclose(fp);

  return;
}

  void
webra_api_server_notify_info_deeplearning_object_notify(gint index, CMM_MESSAGE_T *cmm_msg) {
  NF_NOTIFY_INFO *pInfo = ((NF_NOTIFY_INFO *)(cmm_msg)->data);
  struct objects *objs = pInfo->p.ptr;

  gint i=0;

  float top_x=0, top_y=0;
  float bottom_x=0, bottom_y=0;

  GTimeVal timestamp;
  char *filepath = NULL;
  char webra_filepath[128];

  filepath = malloc(sizeof(char)*128);

  memset(&timestamp, 0x00, sizeof(GTimeVal));
  memset(filepath, 0x00, sizeof(filepath));
  memset(webra_filepath, 0x00, sizeof(webra_filepath));

  webra_return_int("%d/data/ch", objs->ch, index);
  webra_return_int("%d/data/num", objs->obj_num, index);

  for(i=0; i<objs->obj_num; i++) {
    if (i >= MAX_OBJ_TRACK_CNT) break;

    webra_return_string("%d/data/%d/name", objs->obj[i].name, index, i);
    webra_return_int("%d/data/%d/confidence", (gint)(objs->obj[i].confidence * 100), index, i);

    webra_return_real("%d/data/%d/image/top/x", MAX(objs->obj[i].bbx.top.x, 0), index, i);
    webra_return_real("%d/data/%d/image/top/y", MAX(objs->obj[i].bbx.top.y, 0), index, i);
    webra_return_real("%d/data/%d/image/bottom/x", MIN(objs->obj[i].bbx.bottom.x, 1), index, i);
    webra_return_real("%d/data/%d/image/bottom/y", MIN(objs->obj[i].bbx.bottom.y, 1), index, i);

    // webra_return_int("%d/data/%d/pt0/x", (gint)(top_x*g_video_fixed->width), index);
    // webra_return_int("%d/data/%d/pt0/y", (gint)(top_y*g_video_fixed->height), index);
    // webra_return_int("%d/data/%d/pt1/x", (gint)(bottom_x*g_video_fixed->width), index);
    // webra_return_int("%d/data/%d/pt1/y", (gint)(top_y*g_video_fixed->height), index);
    // webra_return_int("%d/data/%d/pt2/x", (gint)(bottom_x*g_video_fixed->width), index);
    // webra_return_int("%d/data/%d/pt2/y", (gint)(bottom_y*g_video_fixed->height), index);
    // webra_return_int("%d/data/%d/pt3/x", (gint)(top_x*g_video_fixed->width), index);
    // webra_return_int("%d/data/%d/pt3/y", (gint)(bottom_y*g_video_fixed->height), index);
  }

  webra_return_int("%d/data/width", objs->img.width, index);
  webra_return_int("%d/data/height", objs->img.height, index);
  webra_return_int("%d/data/size", objs->img.size, index);

  g_get_current_time(&timestamp);

  snprintf(filepath, sizeof(char)*128, "/tmp/webra-image/%d_%d.jpeg", timestamp.tv_sec, timestamp.tv_usec);
  snprintf(webra_filepath, sizeof(webra_filepath), "/jpeg/%d_%d.jpeg", timestamp.tv_sec, timestamp.tv_usec);
  webra_return_string("%d/data/path", webra_filepath, index);

  g_timeout_add(10*1000, _delete_temp_bmp_file, filepath);

  FILE *fp = fopen(filepath, "wb");
  if(fp) {
    fwrite(objs->img.data,1,objs->img.size,fp); 
  } else {
    g_message("file open error");
  }

  fclose(fp);

  return;
}

void
webra_api_server_notify_info_ai_face_event_notify(gint index, CMM_MESSAGE_T *cmm_msg) {
  // RPL_DELAY_NOTIFY_INFO *rpl_info = ((RPL_DELAY_NOTIFY_INFO*)(cmm_msg)->data);
  // ai_fr_event_t *pevt;
  // gint *p;
  // gint ch, cnt;
  // // gint ret;

  // p = rpl_info->rdata.ptr;
  // ch = p[0];
  // cnt = p[1];
  // pevt = p + 2;

  // gint i=0;

  // // float top_x=0, top_y=0;
  // // float bottom_x=0, bottom_y=0;

  // GTimeVal timestamp;
  // // char *filepath = NULL;
  // // char webra_filepath[128];

  // // filepath = malloc(sizeof(char)*128);

  // memset(&timestamp, 0x00, sizeof(GTimeVal));
  // // memset(filepath, 0x00, sizeof(filepath));
  // // memset(webra_filepath, 0x00, sizeof(webra_filepath));

  // webra_return_int("%d/data/ch", ch, index);
  // webra_return_int("%d/data/num", cnt, index);

  // for(i = 0 ; i < cnt; i++) {
  //   webra_return_int("%d/data/%d/confidence", (gint)(pevt[i].confidence * 100), index, i);

  //   webra_return_real("%d/data/%d/image/top/x", pevt[i].bbx_position[0], index, i);
  //   webra_return_real("%d/data/%d/image/top/y", pevt[i].bbx_position[1], index, i);
  //   webra_return_real("%d/data/%d/image/bottom/x", pevt[i].bbx_position[2], index, i);
  //   webra_return_real("%d/data/%d/image/bottom/y", pevt[i].bbx_position[3], index, i);

  //   webra_return_string("%d/data/%d/face/name", pevt[i].info[0].name, index, i);
  //   webra_return_string("%d/data/%d/face/gender", pevt[i].info[0].gender, index, i);
  //   webra_return_int("%d/data/%d/face/age", pevt[i].info[0].age, index, i);
  // }

  // // webra_return_int("%d/data/width", objs->img.width, index);
  // // webra_return_int("%d/data/height", objs->img.height, index);
  // // webra_return_int("%d/data/size", objs->img.size, index);

  // g_get_current_time(&timestamp);

  // // snprintf(filepath, sizeof(char)*128, "/tmp/webra-image/%d_%d.jpeg", timestamp.tv_sec, timestamp.tv_usec);
  // // snprintf(webra_filepath, sizeof(webra_filepath), "/jpeg/%d_%d.jpeg", timestamp.tv_sec, timestamp.tv_usec);
  // // webra_return_string("%d/data/path", webra_filepath, index);

  // // g_timeout_add(10*1000, _delete_temp_bmp_file, filepath);

  // // FILE *fp = fopen(filepath, "wb");
  // // if(fp) {
  // //   fwrite(objs->img.data,1,objs->img.size,fp); 
  // // } else {
  // //   g_message("file open error");
  // // }

  // // fclose(fp);



  NF_NOTIFY_INFO *pInfo = ((NF_NOTIFY_INFO *)(cmm_msg)->data);
  ai_fr_event_t *pevt = pInfo->p.ptr;
  // gint *p;
  // gint ch, cnt;
  // gint ret;

  // p = rpl_info->rdata.ptr;
  // ch = p[0];
  // cnt = p[1];
  // pevt = p + 2;

  gint i=0;

  // float top_x=0, top_y=0;
  // float bottom_x=0, bottom_y=0;

  GTimeVal timestamp;
  // char *filepath = NULL;
  // char webra_filepath[128];

  // filepath = malloc(sizeof(char)*128);

  memset(&timestamp, 0x00, sizeof(GTimeVal));
  // memset(filepath, 0x00, sizeof(filepath));
  // memset(webra_filepath, 0x00, sizeof(webra_filepath));

  webra_return_int("%d/data/ch", pevt->ch, index);
  webra_return_int("%d/data/num", pevt->info_cnt, index);
  webra_return_int("%d/data/confidence", (gint)(pevt->confidence * 100), index);
  webra_return_real("%d/data/image/top/x", pevt->bbx_position[0], index);
  webra_return_real("%d/data/image/top/y", pevt->bbx_position[1], index);
  webra_return_real("%d/data/image/bottom/x", pevt->bbx_position[2], index);
  webra_return_real("%d/data/image/bottom/y", pevt->bbx_position[3], index);

  // for(i = 0 ; i < pevt->info_cnt; i++) {
    webra_return_string("%d/data/%d/face/name", pevt->info[0].name, index);
    webra_return_string("%d/data/%d/face/gender", pevt->info[0].gender, index);
    webra_return_int("%d/data/%d/face/age", pevt->info[0].age, index);
  // }

  // webra_return_int("%d/data/width", objs->img.width, index);
  // webra_return_int("%d/data/height", objs->img.height, index);
  // webra_return_int("%d/data/size", objs->img.size, index);

  g_get_current_time(&timestamp);

  // snprintf(filepath, sizeof(char)*128, "/tmp/webra-image/%d_%d.jpeg", timestamp.tv_sec, timestamp.tv_usec);
  // snprintf(webra_filepath, sizeof(webra_filepath), "/jpeg/%d_%d.jpeg", timestamp.tv_sec, timestamp.tv_usec);
  // webra_return_string("%d/data/path", webra_filepath, index);

  // g_timeout_add(10*1000, _delete_temp_bmp_file, filepath);

  // FILE *fp = fopen(filepath, "wb");
  // if(fp) {
  //   fwrite(objs->img.data,1,objs->img.size,fp); 
  // } else {
  //   g_message("file open error");
  // }

  // fclose(fp);


  return;
}

void
webra_api_server_notify_info_ai_face_trackinfo_notify(gint index, CMM_MESSAGE_T *cmm_msg) {
  NF_NOTIFY_INFO *pInfo = ((NF_NOTIFY_INFO *)(cmm_msg)->data);
  // ai_fr_event_t *pevt = pInfo->p.ptr;
  // gint i=0;

  // GTimeVal timestamp;

  // memset(&timestamp, 0x00, sizeof(GTimeVal));

  // webra_return_int("%d/data/ch", pevt->ch, index);
  // webra_return_int("%d/data/num", pevt->info_cnt, index);
  // webra_return_int("%d/data/confidence", (gint)(pevt->confidence * 100), index);
  // webra_return_real("%d/data/image/top/x", pevt->bbx_position[0], index);
  // webra_return_real("%d/data/image/top/y", pevt->bbx_position[1], index);
  // webra_return_real("%d/data/image/bottom/x", pevt->bbx_position[2], index);
  // webra_return_real("%d/data/image/bottom/y", pevt->bbx_position[3], index);
  // webra_return_string("%d/data/face/name", pevt->info[0].name, index);
  // webra_return_string("%d/data/face/gender", pevt->info[0].gender, index);
  // webra_return_int("%d/data/face/age", pevt->info[0].age, index);

  // ai_fr_event_t *pevt;
  ai_fr_obj_t *pevt;
  gint *p;
  gint ch, cnt, i;

  p = pInfo->p.ptr;
  ch = p[0];
  cnt = p[1];
  pevt = (ai_fr_obj_t *)(p + 2);

  webra_return_int("%d/data/ch", ch, index);
  webra_return_int("%d/data/num", cnt, index);

  for(i=0; i < cnt; i++) {
    webra_return_real("%d/data/%d/image/top/x", pevt[i].bbx_position[0], index, i);
    webra_return_real("%d/data/%d/image/top/y", pevt[i].bbx_position[1], index, i);
    webra_return_real("%d/data/%d/image/bottom/x", pevt[i].bbx_position[2], index, i);
    webra_return_real("%d/data/%d/image/bottom/y", pevt[i].bbx_position[3], index, i);
    webra_return_int("%d/data/%d/confidence", (gint)(pevt[i].confidence * 100), index, i);
    webra_return_string("%d/data/%d/face/name", pevt[i].info[0].name, index, i);
    webra_return_string("%d/data/%d/face/gender", pevt[i].info[0].gender, index, i);
    webra_return_int("%d/data/%d/face/age", pevt[i].info[0].age, index, i);
  }

  return;
}

void
webra_api_server_notify_info_ai_plateno_trackinfo_notify(gint index, CMM_MESSAGE_T *cmm_msg) {
  NF_NOTIFY_INFO *pInfo = ((NF_NOTIFY_INFO *)(cmm_msg)->data);
  ai_lpr_obj_t *pevt;
  gint *p;
  gint ch, cnt, i;

  p = pInfo->p.ptr;
  ch = p[0];
  cnt = p[1];
  pevt = (ai_lpr_obj_t *)(p + 2);

  webra_return_int("%d/data/ch", ch, index);
  webra_return_int("%d/data/num", cnt, index);

  for(i=0; i < cnt; i++) {
    webra_return_real("%d/data/%d/image/top/x", pevt[i].bbx_position[0], index, i);
    webra_return_real("%d/data/%d/image/top/y", pevt[i].bbx_position[1], index, i);
    webra_return_real("%d/data/%d/image/bottom/x", pevt[i].bbx_position[2], index, i);
    webra_return_real("%d/data/%d/image/bottom/y", pevt[i].bbx_position[3], index, i);
    webra_return_int("%d/data/%d/confidence", (gint)(pevt[i].confidence * 100), index, i);
    webra_return_int("%d/data/%d/lp_text", *(char*)(pevt[i].lp_text), index, i);
  }

  return;
}

  void
webra_api_server_notify_info_aibox_rule_change_notify(gint index, CMM_MESSAGE_T *cmm_msg) {
  NF_NOTIFY_INFO *pInfo = ((NF_NOTIFY_INFO *)(cmm_msg)->data);
  guint type = pInfo->d.params[0],
        bitmask = pInfo->d.params[2];
        
  char prefix[128] = {0,};
  unsigned long long i = 0 ;

  webra_return_string("%d/dataType", "DATA", index);

  if( bitmask == 0 ){
    webra_return_int("%d/data/status", -1, index);
  }else{ 
    webra_return_int("%d/data/status", 1, index);
    for( i = 0 ; i < WEBRA_FEATURE_CH; i++ ){
      if ( bitmask & 1ULL << i  ){
        snprintf(prefix, sizeof(prefix), "%d/data/%d", index, i);
        return_ai_rules( i, prefix );
      }
    }

  }
  
  return 0;
  }

WEBRA_HOST_RETURN_CODE
webra_api_notify_system_func() {
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  char *jsonStr = NULL;
    
  if(webra_get_param_json() == NULL) {
    webra_return_int("result", 0);
  }
  else {
    webra_return_int("result", 1);
      
    jsonStr = webra_host_json_dump_string(webra_get_param_json());
    g_message("[%s:%d] %s", __FUNCTION__, __LINE__, jsonStr);
    xmm_recv_message(jsonStr);
  }
    
    
  return ret;
}

#endif // WEBRA_FEATURE_SCM == 1

