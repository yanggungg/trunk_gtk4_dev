#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_util_time.h"

////////////////////////////////////////////////////////////////////////////////

  WEBRA_HOST_RETURN_CODE
webra_api_time_timezone_list_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  gint tz_cnt = nf_zoneinfo_get_count();
  gint i = 0;

  webra_return_int("tz_cnt", tz_cnt);

  for( i = 0 ; i < tz_cnt ; i ++ ) {
    gchar *tz_name = nf_zoneinfo_get_string(i);

    webra_return_string("%d/name", tz_name, i);
    webra_return_int("%d/index", i, i);
  }

  return ret;
}

////////////////////////////////////////////////////////////////////////////////

  WEBRA_HOST_RETURN_CODE
webra_api_time_timezone_info_func()
{
  gint                ret = WEBRA_HOST_RETURN_SUCCESS,
                      index, year, yearcount;
  guint               tz_index;
  NF_TZINFO_ACTIVEX   tzout;
  TZINFO_ACTIVEX      *tzinfo;

  memset(&tzout, 0x00, sizeof(NF_TZINFO_ACTIVEX));
  tz_index = webra_db_get_uint("sys.date.tz_index");
  webra_return_uint("tz_index", tz_index);
  webra_return_string("tz_name", nf_zoneinfo_get_string(tz_index));

  nf_zoneinfo_get_activex(nf_zoneinfo_get_string(tz_index), &tzout);
  webra_return_uint("tz_count", tzout.tz_cnt);

  for (index = 0, yearcount = 0; index < tzout.tz_cnt ; index += 1) {
    tzinfo = &tzout.tz_arr[index];
    year = tzinfo->year;

    if (index > 1 && year == tzout.tz_arr[index - 1].year) {
      yearcount += 1;
    } else {
      yearcount = 0;
    }

    webra_return_int("%d/%d/flag", tzinfo->flag, year, yearcount);

    webra_return_string("%d/%d/std/abbr", tzinfo->end_abbr, year, yearcount);
    webra_return_int("%d/%d/std/offset", tzinfo->end_offset, year, yearcount);

    webra_return_string("%d/%d/dst/abbr", tzinfo->start_abbr, year, yearcount);
    webra_return_int("%d/%d/dst/offset", tzinfo->start_offset, year, yearcount);
    webra_return_int("%d/%d/dst/startutctime", tzinfo->start_utc_time, year, yearcount);
    webra_return_int("%d/%d/dst/endutctime", tzinfo->end_utc_time, year, yearcount);

    webra_return_string("%d/%d/string", tzinfo->string, year, yearcount);
  }

  return ret;
}

////////////////////////////////////////////////////////////////////////////////

  WEBRA_HOST_RETURN_CODE
webra_api_time_timezone_ax_info_func()
{
  gint                ret = WEBRA_HOST_RETURN_SUCCESS,
                      year, index;
  guint               tz_index,
                      tz_count = 0;
  gchar               tz_string[2080 + 200]; // 32x65 + idx,name,count etc.
  gchar               tmp_string[100];
  NF_TZINFO_ACTIVEX   tzout;

  memset(&tzout, 0x00, sizeof(NF_TZINFO_ACTIVEX));
  memset(tz_string, 0x00, sizeof(tz_string));

  tz_index = webra_db_get_uint("sys.date.tz_index");

  webra_return_uint("tz_index", tz_index);
  webra_return_string("tz_name", nf_zoneinfo_get_string(tz_index));

  nf_zoneinfo_get_activex(nf_zoneinfo_get_string(tz_index), &tzout);
  webra_return_uint("tz_count", tzout.tz_cnt);

  snprintf(tz_string, sizeof(tz_string), "&tz_idx=%d", tz_index);
  
  memset(tmp_string, 0x00, sizeof(tmp_string));
  snprintf(tmp_string, sizeof(tmp_string), "&tz_name=%s", nf_zoneinfo_get_string(tz_index));
  strncat(tz_string, tmp_string, sizeof(tmp_string));
  
  memset(tmp_string, 0x00, sizeof(tmp_string));
  snprintf(tmp_string, sizeof(tmp_string), "&count=%d", tzout.tz_cnt);
  strncat(tz_string, tmp_string, sizeof(tmp_string));

  for (index = 0 ; index < tzout.tz_cnt ; index += 1) {
    memset(tmp_string, 0x00, sizeof(tmp_string));
    snprintf(tmp_string, sizeof(tmp_string), "&data%d=%d,%s", index, tzout.tz_arr[index].year, tzout.tz_arr[index].string);
    strncat(tz_string, tmp_string, sizeof(tmp_string));
  }

  webra_return_string("data", tz_string);

  return ret;
}


/////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_server_system_timezone_changed_func() 
{
  guint tz_index_ori = 0, tz_index = 0;
  guint tformat_ori = 0, tformat = 0;

  NF_TIME_UDD udd;

  memset(&udd, 0x00, sizeof(NF_TIME_UDD));

  tz_index = webra_param_uint("tz_index");
  tz_index_ori = webra_db_get_uint("sys.date.tz_index");

  udd.udd_use = webra_param_uint("udd_use");
  udd.dst_offset = webra_param_uint("dst_offset"); 
  udd.dst_start = webra_param_uint("dst_start");
  udd.dst_end = webra_param_uint("dst_end");

  snprintf(udd.start_name, sizeof(udd.start_name), webra_param_string("std_name"));
  snprintf(udd.end_name, sizeof(udd.end_name), webra_param_string("dst_name"));

  nf_zoneinfo_set(tz_index, &udd);

  if (tz_index != tz_index_ori)
  {
    nf_notify_fire_params("sysdb_tzone", 0, 0, 0, 0);
  }

  //if (tformat != tformat_ori)
  //{
  //  nf_notify_fire_params("sysdb_tformat", 0, 0, 0, 0);
  //}

  return WEBRA_HOST_RETURN_SUCCESS;
}
