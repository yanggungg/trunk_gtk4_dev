#include "webra_host.h"
#include "webra_host_api.h"
#include "webra_api_list.h"
#include "nf_sysman.h"

////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_api_init()
{
  zlog_info(webra_log_get_host_zc(),"app_server_api initialize");
  zlog_info(webra_log_get_host_zc(),"webra api length : %d", WEBRA_API_LIST_LENGTH);

  // TODO
  // Live log 시작위해 임시로 넣어둠 이동 필요.
  _webbase_live_log_init();
  return TRUE;
}

  WEBRA_HOST_RETURN_CODE
webra_api_main(json_t* api_json)
{
  json_t  *query_json,
          *param_json;

  const gchar *query_string;

  guint         count;
  gboolean      is_api = FALSE;

  WEBRA_HOST_RETURN_CODE ret = WEBRA_HOST_RETURN_SUCCESS;

  WEBRA_API_PROC *proc;

  query_json = json_object_get(api_json, "query");
  param_json = json_object_get(api_json, "param");

  query_string = json_string_value(query_json);

  if (query_string != NULL) {
    for (count = 0 ; count < WEBRA_API_LIST_LENGTH ; count += 1) {
      if (strcmp(_webra_api_list[count].name , query_string) == 0) {


        zlog_debug(webra_log_get_host_zc(),"API found [%s]", query_string);
        is_api = TRUE;

        proc = _webra_api_list[count].proc;

        // TODO
        // 차후 SCM 에서 처리하기로 함.
        // 그때 삭제
        // if (webra_host_api_device_status() != 2) {
        //   ret = WEBRA_HOST_RETURN_INTERNEL_ERROR;
        //   webra_host_return_log("System Not Ready! - [%s] API", query_string);
        //   break;
        // }
        if(webra_host_api_scm_completed_check()) {
          ret = WEBRA_HOST_RETURN_INTERNEL_ERROR;
          webra_host_return_log("SCM Not Ready! - [%s] API", query_string);
          break;
        }
        ///////////////////
        if (!webra_host_set_param(proc->param, param_json)) {
          zlog_debug(webra_log_get_host_zc(),"app_server_free_param(proc[proc_index].param);");
          ret = WEBRA_HOST_RETURN_INVALID_PARAM;
          webra_host_return_log("invalid pamam in [%s] API", query_string);
          break;
        }
        if (ret == WEBRA_HOST_RETURN_SUCCESS) {
          ret = proc->func();
        }
        webra_host_free_param(proc->param);
      }
    }
  }

  if (!is_api) {
    zlog_error(webra_log_get_host_zc(),"there is no api[%s]", query_string);
    webra_host_return_log("[API] [%s] No API", query_string);
    ret = WEBRA_HOST_RETURN_NO_API;
  }

  return ret;
}
////////////////////////////////////////////////////////////////////////////////
// TODO
// 차후 SCM 에서 처리하기로 함.
// 그때 삭제
  gint
webra_host_api_setup_save_check()
{
  gint dvr_status = nf_notify_get_param0("dvr_status");

  if(dvr_status != NF_DVR_STATUS_SETUP && dvr_status != NF_DVR_STATUS_ARCHIVE) {
    return NF_DVR_STATUS_LIVE;
  }

  if(dvr_status == NF_DVR_STATUS_SETUP){
    return NF_DVR_STATUS_SETUP;
  } else {
    return NF_DVR_STATUS_ARCHIVE;
  }
}

  gint
webra_host_api_device_status()
{
  gint dvr_online = -1;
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

  return dvr_online;
}

////////////////////////////////////////////////////////////////////////////////
  gint
webra_host_api_scm_completed_check()
{
  gboolean ret = FALSE;

  if(is_iux_initialized() != 1){
    ret = TRUE;
  }

  return ret;
}
////////////////////////////////////////////////////////////////////////////////
  gint
webra_host_api_get_index(gchar* api_name)
{
  gint  ret = -1;
  guint count;

  for (count = 0 ; count < WEBRA_API_LIST_LENGTH ; count += 1) {
    if (strcmp(_webra_api_list[count]. name, api_name) == 0) {
      ret = (gint)count;
      break;
    }
  }

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  gboolean
webra_host_api_get_authority(gchar* api_name, AUTH_IDX auth_idx)
{
  gboolean  ret = FALSE;
  gint      index;

  index = webra_host_api_get_index(api_name);

  if (index > 0) {
    zlog_debug(webra_log_get_host_zc(),"allowed_group : %x", _webra_api_list[index].proc->allowed_group);
    zlog_debug(webra_log_get_host_zc(),"auth_idx : %x", (1 << auth_idx));
    zlog_debug(webra_log_get_host_zc(),"result : %x", _webra_api_list[index].proc->allowed_group & (1 << auth_idx));
    if (_webra_api_list[index].proc->allowed_group & (1 << auth_idx)) {
      ret = TRUE;
    }
  }

  return ret;
}

  gboolean
webra_host_api_get_authority_mask(gchar* api_name, gint *mask)
{
  gboolean  ret = FALSE;
  gint      index;

  memset(mask, 0x00, sizeof(gint));
  index = webra_host_api_get_index(api_name);

  if (index > 0) {
    *mask = _webra_api_list[index].proc->allowed_group;
    ret = TRUE;
  }

  return ret;
}

  gboolean
webra_host_api_set_authority(gchar* api_name, AUTH_IDX auth_idx, gboolean flag)
{
  gboolean  ret = FALSE;
  gint      index;

  index = webra_host_api_get_index(api_name);

  if (index > 0) {
    if (flag) {
      _webra_api_list[index].proc->allowed_group |= (1 << auth_idx);
    } else {
      _webra_api_list[index].proc->allowed_group &= ~((1 << auth_idx));
    }
    ret = TRUE;
  }

  return ret;
}

  gboolean
webra_host_api_set_authority_mask(gchar* api_name, gint mask)
{
  gboolean  ret = FALSE;
  gint      index;

  index = webra_host_api_get_index(api_name);

  if (index > 0) {
    _webra_api_list[index].proc->allowed_group = mask;
    ret = TRUE;
  } else {
    ret = FALSE;
  }

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
