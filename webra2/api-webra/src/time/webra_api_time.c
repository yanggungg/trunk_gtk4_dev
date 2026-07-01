#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_util_time.h"
#include "scm.h"
#include "nf_session.h"

// reference : https://docs.angularjs.org/api/ng/filter/date
WEBRA_HOST_VALUE_MAP WEB_MAP_DATE_FORMAT[] = {
  {"yyyy/MM/dd", 0},
  {"MM/dd/yyyy", 1},
  {"dd/MM/yyyy", 2},

  {NULL, -1}
};

WEBRA_HOST_VALUE_MAP WEB_MAP_TIME_FORMAT[] = {
  {"HH:mm:ss", 0},
  {"hh:mm:ss a", 1},

  {NULL, -1}
};

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_time_get_time_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  GTimeVal  curr_time;
  
  g_get_current_time(&curr_time);

  webra_return_uint("curr_time_sec", (guint)curr_time.tv_sec);
  webra_return_uint("curr_time_usec", (guint)curr_time.tv_usec);
  webra_return_string("date_format", webra_db_get_key(WEB_MAP_DATE_FORMAT, "sys.date.dateform"));
  webra_return_string("time_format", webra_db_get_key(WEB_MAP_TIME_FORMAT, "sys.date.timeform"));

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_time_set_time_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  NF_TIME_UDD udd;

  guint setUtcTime = webra_param_uint("time");

  //init timesync & set timezone
  scm_init_timesync();
  scm_apply_timezone(webra_db_get_uint("sys.date.tz_index"), NULL);

  if(setUtcTime > 0) {
    //apply time(call scm)
    GTimeVal tv;
    memset(&tv, 0x00, sizeof(GTimeVal));

    tv.tv_sec = setUtcTime;
    
    scm_set_system_time(&tv);
    scm_apply_time(IRET_SCM_CHANGE_SYSTEM_TIME);
  }

  return ret;
}
////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_time_get_time_data_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  // auto time sync
  webra_return_uint("auto_sync", webra_db_get_boolean("sys.date.auto_sync"));
  webra_return_uint("time_sync_off", webra_db_get_boolean("sys.date.time_sync_off"));
  webra_return_uint("sync_time", webra_db_get_uint("sys.date.sync_time"));
  webra_return_string("timesvr", webra_db_get_string("sys.date.timesvr"));
  webra_return_uint("is_support_holiday", scm_is_support_holiday());

  return ret;
}
////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_time_set_time_data_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  // auto time sync
  webra_db_set_uint("sys.date.sync_time", webra_param_uint("sync_time"));
  webra_db_set_boolean("sys.date.auto_sync", webra_param_boolean("auto_sync"));
  webra_db_set_boolean("sys.date.time_sync_off", webra_param_boolean("time_sync_off"));
  webra_db_set_string("sys.date.timesvr", webra_param_string("timesvr"));

  scm_init_timesync();
  
  return ret;
}
////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE 
webra_api_time_sync_manual_func()
{
  gboolean ret = TRUE;
  gchar *server_name;
  GTimeVal tv_temp;
  int ret1;

  memset(&tv_temp, 0x00, sizeof(GTimeVal));
  server_name = webra_db_get_string("sys.date.timesvr");

  ret1 = scm_get_ntp_time(server_name, &tv_temp);
  if (ret1 < 0) // fail
  {
    webra_return_int("result", ret1);
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  // success
  webra_return_int("result", ret1);
  zlog_debug(webra_log_get_host_zc(),"time -> %d \n",tv_temp.tv_sec);
  if (tv_temp.tv_sec != 0)
  {
    scm_set_system_time(&tv_temp);
    scm_apply_time(IRET_SCM_CHANGE_SYSTEM_TIME);
  }
  webra_return_uint("utcTime", tv_temp.tv_sec);

  return WEBRA_HOST_RETURN_SUCCESS;
}
////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_time_sync_auto_func()
{
  scm_init_timesync();

  return WEBRA_HOST_RETURN_SUCCESS;
}
