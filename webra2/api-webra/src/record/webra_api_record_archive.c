#include "webra_host.h"
#include "webra_host_api.h"
#include "scm.h"

#define MAX_PW_STRING_SIZE 16

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_query_start_func()
{
__FUNC_IN__;
  NF_ARCH_AVI_PARAM param;
  QRY_CODE_E        ret;

  gchar *sessid = webra_host_cookie_get("ISESSIONID");
  gchar str_ch_mask[65];
  gchar str_audio_mask[65];

  unsigned long long ch=0, int_ch_mask=0, int_audio_mask=0;
  
  if(webra_host_api_setup_save_check() == NF_DVR_STATUS_LIVE){
    scm_end_query();

    memset(&param, 0x00, sizeof(NF_ARCH_AVI_PARAM));
    memset(str_ch_mask, 0x00, sizeof(str_ch_mask));
    memset(str_audio_mask, 0x00, sizeof(str_audio_mask));

    snprintf(str_ch_mask, sizeof(str_ch_mask), "%s", webra_param_string("ch_mask"));
    snprintf(str_audio_mask, sizeof(str_audio_mask), "%s", webra_param_string("audio_mask"));

    for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
      if (str_ch_mask[ch] == '1') {
        int_ch_mask |= (1ULL<<ch);
      }

      if (str_audio_mask[ch] == '1') {
        int_audio_mask |= (1ULL<<ch);
      }
    }

    param.start_time.tv_sec = webra_param_uint("start_time");
    param.end_time.tv_sec = webra_param_uint("end_time");

    param.ch_mask = int_ch_mask;
    param.audio_mask = int_audio_mask;

    param.inc_log = (guchar)webra_param_boolean("inc_log");
    //param.inc_text = (guchar)webra_param_boolean("inc_text");
    //param.inc_ri = (guchar)webra_param_boolean("inc_ri");
    param.inc_codec = (guchar)webra_param_boolean("inc_codec");
    param.inc_player = (guchar)webra_param_boolean("inc_player");
    //param.no_audio_text = (guchar)webra_param_boolean("no_audio_text");
    param.inc_pos_log = (guchar)webra_param_boolean("inc_pos_log");

    strncpy(param.user, webra_param_string("user"), sizeof(param.user));

    ret = scm_start_avi_query(&param);

    if (ret == QRY_SUCCESS) {
      webra_return_boolean("result", TRUE);
    }
    else {
      webra_return_boolean("result", FALSE);
      scm_end_query();
    }

    webra_return_string("session_id", sessid);
  } else {
    if(webra_host_api_setup_save_check() == NF_DVR_STATUS_SETUP){
      return WEBRA_HOST_RETURN_DVR_IN_SETUP;
    } else {
      return WEBRA_HOST_RETURN_DVR_IN_ARCH;
    }
  }

__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_query_end_func()
{
__FUNC_IN__;
  scm_end_query();
  webra_return_boolean("result", TRUE);
__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_set_avi_burn_info_func()
{
  // NF_ARCH_AVI_INFO tmp_info;
  // scm_get_avi_reserved_data(webra_param_int("arch_id"), 1, &tmp_info);
  // burn_info->type = NF_ARCH_TYPE_AVI;
  // burn_info->arch_id = arch_id;
  // burn_info->dev_id = 0;
  // strcpy(burn_info->tag, tmp_info.tag);
  // if (strlen(tmp_info.memo)) strcpy(burn_info->memo, tmp_info.memo);
  // else strcpy(burn_info->memo, " ");

  // webra_return_int("arch_id", webra_param_int("arch_id"));
  // return 0;
  // // LIVE에서 Export용으로 API 생성해야함.
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_set_snapshot_burn_info_func()
{
  //   NF_ARCH_SNAP_INFO snap_info;

  //   scm_get_snap_reserved_data(arch_id, 1, &snap_info);

  //   info->ch = (gint)snap_info.channel;
  //   info->time = snap_info.time_image / 1000000000;;
  //   info->size = (gint)snap_info.total_size;

  // /*
  //   info->width = ntohs(*((short *)((char *)snap_info.pimage + 567)));
  //   info->height = ntohs(*((short *)((char *)snap_info.pimage + 565)));
  // */
  //   if(!nf_jpeg_get_snapshot_size(snap_info.pimage, snap_info.total_size, &info->width, &info->height))
  //   {
  //     info->width = ntohs(*((short *)((char *)snap_info.pimage + 567)));
  //     info->height = ntohs(*((short *)((char *)snap_info.pimage + 565)));
  //   }

  //   info->buffer = (void *)snap_info.pimage;

  //   g_message("%s, %d, ch:%d", __FUNCTION__, __LINE__, info->ch);

  //   return 0;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_burning_start_func()
{
__FUNC_IN__;
  BRN_CODE_E ret;

  NfSessionManager *sessMan = nf_session_manager_getInstance();
  NfSession *sess;
  GTimeVal curr_time;

  gchar *sessid;
  gchar remote_host[128] = {0,};
  gchar remote_id[128] = {0,};
  gchar remote_user[128*3] = {0,};

  memset(remote_host, 0x00, sizeof(remote_host));
  memset(remote_id, 0x00, sizeof(remote_id));
  memset(remote_user, 0x00, sizeof(remote_user));

  g_get_current_time(&curr_time);

  sessid = webra_host_socket_get_header_sessid();
  if(sessid == NULL) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  sess = nf_session_manager_findSession(sessMan, sessid);
  if( sess != NULL ) {
    g_message("%s %d sess is not null!", __FUNCTION__, __LINE__);
    // *usrid = nf_session_get_usrid(sess);
    snprintf(remote_id, sizeof(remote_id), nf_session_get_usrid(sess));
    if (remote_id != NULL) {
      g_message("%s %d remote_id is not null! [%s]", __FUNCTION__, __LINE__, remote_id);
    } else {
      g_message("%s %d remote_id is not null!", __FUNCTION__, __LINE__);
    }
  } else {
    g_message("%s %d sess is not null!", __FUNCTION__, __LINE__);
  }
  
  g_snprintf(remote_host, sizeof(remote_host), "%s", webra_host_socket_get_header_remote_host());
  g_snprintf(remote_user, sizeof(remote_user), "%s@%s", remote_id, remote_host);

  scm_set_arch_info(webra_param_string("tag"),
                    webra_param_string("user"),
                    webra_param_string("memo"));

  scm_set_arch_data_format(webra_param_int("data_format"));

  scm_set_arch_data_cipher(webra_param_int("data_format"), webra_param_string("password"), MAX_PW_STRING_SIZE);

  ret = scm_start_burning(webra_param_int("arch_type"),
                          webra_param_int("arch_id"),
                          webra_param_int("media_idx"),
                          webra_param_boolean("erase"));

  webra_return_int("result", ret);

  switch (ret) {
    case BRN_SUCCESS:
      webra_return_string("result_msg", "BRN_SUCCESS");
      break;
    case BRN_CODE_INV_COMMAND:
      webra_return_string("result_msg", "BRN_CODE_INV_COMMAND");
      break;
    case BRN_CODE_INV_DEV:
      webra_return_string("result_msg", "BRN_CODE_INV_DEV");
      break;
    case BRN_CODE_INV_PARAM:
      webra_return_string("result_msg", "BRN_CODE_INV_PARAM");
      break;
    case BRN_CODE_FULL_MEDIA:
      webra_return_string("result_msg", "BRN_CODE_QRY_CODE_INV_MEDIALFULL_MEDIA");
      break;
    case BRN_CODE_NOTERASABLE_MEDIA:
      webra_return_string("result_msg", "BRN_CODE_NOTERASABLE_MEDIA");
      break;
    case BRN_CODE_FAIL_WRITING:
      webra_return_string("result_msg", "BRN_CODE_QRY_CODE_FAILFAIL_WRITING");
      break;
    case BRN_CODE_NEXT_MEDIA:
      webra_return_string("result_msg", "BRN_CODE_NEXT_MEDIA");
      break;
    case BRN_CODE_CANCELED:
      webra_return_string("result_msg", "BRN_CODE_CANCELED");
      break;
    case BRN_CODE_FTP_CONN:
      webra_return_string("result_msg", "BRN_CODE_FTP_CONN");
      break;
    case BRN_CODE_FTP_AUTH:
      webra_return_string("result_msg", "BRN_CODE_FTP_AUTH");
      break;
    case BRN_CODE_FTP_FAIL:
      webra_return_string("result_msg", "BRN_CODE_FTP_FAIL");
      break;
    case BRN_CODE_FAIL_MULTISESSION:
      webra_return_string("result_msg", "BRN_CODE_FAIL_MULTISESSION");
      break;
    case BRN_CODE_NOTSUPP_MULTISESSION:
      webra_return_string("result_msg", "BRN_CODE_NOTSUPP_MULTISESSION");
      break;
    case BRN_CODE_UNKNOWN_BUG:
      webra_return_string("result_msg", "BRN_CODE_UNKNOWN_BUG");
      break;

    default:
      webra_return_string("result_msg", "UNKNOWN");
      break;
  }
__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_burning_cancel_func()
{
__FUNC_IN__;
  gint ret;
  ret = scm_cancel_burning();

  webra_return_int("result", ret);

__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_burning_end_func()
{
__FUNC_IN__;
  scm_end_burning();
  webra_return_boolean("result", TRUE);
__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_reserve_data_func()
{
__FUNC_IN__;
  RSV_CODE_E ret_val = RSV_SUCCESS;

  nf_arch_info_modify(webra_param_string("tag"),
                      webra_param_string("user"),
                      "");

  ret_val = scm_reserve_avi();

  switch (ret_val) {
  case RSV_SUCCESS:
    webra_return_string("result", "RSV_SUCCESS");
    break;

  case RSV_CODE_FULL_LIST:
    webra_return_string("result", "RSV_CODE_FULL_LIST");
    break;

  case RSV_CODE_FAIL_LOCK:
    webra_return_string("result", "RSV_CODE_FAIL_LOCK");
    break;

  case RSV_CODE_INV_COMMAND:
    webra_return_string("result", "RSV_CODE_INV_COMMAND");
    break;

  case RSV_CODE_INV_DEV:
    webra_return_string("result", "RSV_CODE_INV_DEV");
    break;

  case RSV_CODE_INV_PARAM:
    webra_return_string("result", "RSV_CODE_INV_PARAM");
    break;

  case RSV_CODE_INV_MEDIA:
    webra_return_string("result", "RSV_CODE_INV_MEDIA");
    break;

  case RSV_CODE_FAIL:
    webra_return_string("result", "RSV_CODE_FAIL");
    break;

  default:
    webra_return_string("result", "UNKNOWN_ERROR");
    break;
  }

__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////  WEBRA_HOST_RETURN_CODE
webra_api_record_get_reserved_avi_info_func()
{
__FUNC_IN__;
  NF_ARCH_AVI_INFO  *arch_avi_info ;
  gint              arch_avi_info_count = 0,
                    i;
  GTimeVal          gtimeval;
  gchar             buff[32];

  arch_avi_info = scm_new_avi_list(&arch_avi_info_count);
  for (i = 0 ; i < arch_avi_info_count ; i += 1) {
    webra_return_uint("%d/arch_id",     arch_avi_info[i].arch_id, i);

    webra_return_string("%d/tag",         arch_avi_info[i].tag, i);

    GUINT64_TO_GTIMEVAL(arch_avi_info[i].time_beg, gtimeval);
    webra_return_uint("%d/startTime",  gtimeval.tv_sec, i);

    GUINT64_TO_GTIMEVAL(arch_avi_info[i].time_end, gtimeval);
    webra_return_uint("%d/endTime",    gtimeval.tv_sec, i);

    ifn_convert_storage_size(buff, arch_avi_info[i].total_size);
    webra_return_string("%d/total_size",  buff, i);

    webra_return_string("%d/user",        arch_avi_info[i].user, i);

    webra_return_string("%d/memo",        arch_avi_info[i].memo, i);
  }

  webra_return_int("count", arch_avi_info_count);

  if (arch_avi_info) {
    scm_free_avi_list(arch_avi_info);
  }
__FUNC_OUT__;
  return TRUE;
}
////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_get_reserved_snap_info_func()
{
__FUNC_IN__;
  NF_ARCH_SNAP_INFO *arch_snap_info;
  gint              arch_snap_info_count = 0,
                    i;
  GTimeVal          gtimeval;
  gchar             buff[32];

  arch_snap_info = scm_new_snap_list(&arch_snap_info_count);

  for (i = 0 ; i < arch_snap_info_count ; i += 1) {
    webra_return_uint("%d/arch_id",     arch_snap_info[i].arch_id, i);

    webra_return_string("%d/tag",         arch_snap_info[i].tag, i);

    GUINT64_TO_GTIMEVAL(arch_snap_info[i].time_image, gtimeval);
    webra_return_uint("%d/time",  gtimeval.tv_sec, i);

    ifn_convert_storage_size(buff, arch_snap_info[i].total_size);
    webra_return_string("%d/total_size",  buff, i);

    webra_return_string("%d/user",        arch_snap_info[i].user, i);
  }

  webra_return_int("count", arch_snap_info_count);

  if (arch_snap_info) {
    scm_free_snap_list(arch_snap_info, arch_snap_info_count);
  }
__FUNC_OUT__;
  return TRUE;
}
////////////////////////////////////////////////////////////////////////////////
enum {
  STATUS_NORMAL,
  STATUS_OVERWRITING,
  STATUS_NR
};

  WEBRA_HOST_RETURN_CODE
webra_api_record_get_reserved_preserve_info_func()
{
__FUNC_IN__;
  NF_DISK_PRESERVE_INFO *arch_preserve_info;
  gint                  arch_preserve_info_count = 0,
                        i;
  GTimeVal              gtimeval;
  gchar                 buff[32];

  arch_preserve_info = scm_new_preserve_list(&arch_preserve_info_count);

  for (i = 0 ; i < arch_preserve_info_count ; i += 1) {
    webra_return_uint("%d/no",     arch_preserve_info[i].no, i);

    webra_return_uint("%d/start_time", arch_preserve_info[i].start_timestamp, i);

    webra_return_uint("%d/end_time", arch_preserve_info[i].end_timestamp, i);

    ifn_convert_storage_size(buff, arch_preserve_info[i].mb_cnt * 128);
    webra_return_string("%d/total_size",  buff, i);

    switch (arch_preserve_info[i].status) {
      case STATUS_NORMAL:
        webra_return_string("%d/status", "NORMAL", i);
        break;

      case STATUS_OVERWRITING:
        webra_return_string("%d/status", "OVERWRITING", i);
        break;

      default:
        webra_return_string("%d/status", "UNKNOWN", i);
        break;
    }
  }

  webra_return_int("count", arch_preserve_info_count);

  if (arch_preserve_info) {
    scm_free_preserve_list(arch_preserve_info);
  }
__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_release_avi_data_by_id()
{
__FUNC_IN__;
  gint result;

  result = scm_delete_avi(webra_param_int("arch_id"));
  webra_return_int("result", result);

__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_release_snapshot_data_by_id()
{
__FUNC_IN__;
  gint result;

  result = scm_delete_snap(webra_param_int("arch_id"));
  webra_return_int("result", result);

__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_release_preserve_data_by_no()
{
__FUNC_IN__;
  webra_return_string("result", "not impl.");
__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_release_avi_data_all()
{
__FUNC_IN__;
  NF_ARCH_AVI_INFO  *arch_avi_info ;
  gint              arch_avi_info_count = 0,
                    i;

  arch_avi_info = scm_new_avi_list(&arch_avi_info_count);
  for (i = 0 ; i < arch_avi_info_count ; i += 1) {
    scm_delete_avi(arch_avi_info[i].arch_id);
  }

  if (arch_avi_info) {
    scm_free_avi_list(arch_avi_info);
  }

  webra_return_string("result", "success");
__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_release_snapshot_data_all()
{
__FUNC_IN__;
  NF_ARCH_SNAP_INFO  *arch_avi_info ;
  gint              arch_avi_info_count = 0,
                    i;

  arch_avi_info = scm_new_snap_list(&arch_avi_info_count);
  for (i = 0 ; i < arch_avi_info_count ; i += 1) {
    scm_delete_snap(arch_avi_info[i].arch_id);
  }

  if (arch_avi_info) {
    scm_free_snap_list(arch_avi_info, arch_avi_info_count);
  }

  webra_return_string("result", "success");
__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_release_preserve_data_all()
{
__FUNC_IN__;
  webra_return_string("result", "not impl.");
__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_ftp_connection_test()
{
__FUNC_IN__;
  FTP_INFO_T req_info;

  memset(&req_info, 0x00, sizeof(FTP_INFO_T));

  g_snprintf(req_info.server, sizeof(req_info.server), "%s", webra_db_get_string("net.ftp.host"));
  req_info.port = webra_db_get_uint("net.ftp.port");
  g_snprintf(req_info.user, sizeof(req_info.user), "%s", webra_db_get_string("net.ftp.username"));
  g_snprintf(req_info.passwd, sizeof(req_info.passwd), "%s", webra_db_get_string("net.ftp.passwd"));

  scm_req_test_ftp(&req_info, IRET_SCM_TST_FTP);

  webra_return_string("result", "success");
  webra_return_string("scmmsg", "IRET_SCM_TST_FTP");
__FUNC_OUT__;
  return TRUE;
}
////////////////////////////////////////////////////////////////////////////////
