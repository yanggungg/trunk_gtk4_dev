#include "webra_host.h"
#include "webra_host_api.h"
#include "webra_host_log.h"
#include "webra_host_api_param.h"
#include "nf_api_pos_eventlog.h"

  WEBRA_HOST_RETURN_CODE
webra_api_search_pos_event_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  NF_POS_LOG_DATA *pos_log;
  NF_POS_LOG_PARAM pos_param;
  NF_POS_LOG_RESULT_HEADER log_header;
  int i, result = 0;
  struct tm stTime, edTime;
  memset(&stTime, 0x00, sizeof(struct tm) );
  memset(&edTime, 0x00, sizeof(struct tm) );
  memset(&pos_param, 0, sizeof(NF_LOG_PARAM));
  gboolean dston;
  stTime.tm_year = webra_param_uint("fromyear") - 1900;
  stTime.tm_mon = webra_param_uint("frommonth");
  stTime.tm_mday = webra_param_uint("fromday");
  stTime.tm_hour = webra_param_uint("fromhour");
  stTime.tm_min = webra_param_uint("fromminute");
  stTime.tm_sec = webra_param_uint("fromsecond");
  edTime.tm_year = webra_param_uint("toyear") - 1900;
  edTime.tm_mon = webra_param_uint("tomonth");
  edTime.tm_mday = webra_param_uint("today");
  edTime.tm_hour = webra_param_uint("tohour");
  edTime.tm_min = webra_param_uint("tominute");
  edTime.tm_sec = webra_param_uint("tosecond");
  dston = webra_db_get_boolean("sys.date.daylight");
  {
    pos_param.log_param.time_begin.tv_sec = mktime(&stTime);
    pos_param.log_param.time_end.tv_sec = mktime(&edTime);

    if (dston == TRUE)
    {
      if (_web_datetime_is_dst(pos_param.log_param.time_begin.tv_sec))
      {
        pos_param.log_param.time_begin.tv_sec -= 3600;

      }
      if (_web_datetime_is_dst(pos_param.log_param.time_end.tv_sec))
      {

        pos_param.log_param.time_end.tv_sec -= 3600;


      }
    }

  }



  pos_param.log_param.type_mask = LT_MASK_SYSTEM_POS;
  // pos_param.log_param.time_begin.tv_sec = webra_param_uint("start_time");
  // pos_param.log_param.time_end.tv_sec= webra_param_uint("end_time");
  guint64 log_id = (guint64)webra_param_int("log_id");
  guint64 log_id_overflow = 0;
  if(webra_param_int("log_id_overflow") != 0 || webra_param_int("log_id_overflow") > 0) {
    log_id_overflow = (guint64)webra_param_int("log_id_overflow");
    log_id += (log_id_overflow * 100000000);
  }

  if(webra_param_int("direction") == 1) {
    pos_param.log_param.direction = NF_LOG_PARAM_DIR_BACKWARD;
    pos_param.log_param.time_search = pos_param.log_param.time_end;
  }
  else {
    pos_param.log_param.direction = NF_LOG_PARAM_DIR_FORWARD;
    pos_param.log_param.time_search = pos_param.log_param.time_begin;
  }

  if(webra_param_int("log_id") == 0) {
    pos_param.log_param.mode = NF_LOG_PARAM_MODE_TIME;
    pos_param.log_param.log_id = -1;
  } else if(webra_param_int("direction") == 1) {
    pos_param.log_param.mode = NF_LOG_PARAM_MODE_LOGID;
    pos_param.log_param.log_id = log_id;
  } else {
    pos_param.log_param.mode = NF_LOG_PARAM_MODE_LOGID;
    pos_param.log_param.log_id = log_id;
  }

  pos_param.log_param.request_count = webra_param_int("count");
  pos_param.search_cond = NF_POS_LOG_SEARCH_COND_NA;
  gint match_case  = webra_param_int("match_case");
  pos_param.match_case = match_case;

  // if(match_case){
  //   pos_param.match_case = match_case;
    // g_message("%s [%d]\n", __FUNCTION__, __LINE__);
    // g_message("match_case : [%s]\n", pos_param.match_case);
    // g_message("%s [%d]\n", __FUNCTION__, __LINE__);
  // } else {
  //   pos_param.match_case = "0";
    // g_message("%s [%d]\n", __FUNCTION__, __LINE__);
    // g_message("match_case : [%s]\n", pos_param.match_case);
    // g_message("%s [%d]\n", __FUNCTION__, __LINE__);
  // }

  gint match_whole = webra_param_int("match_whole");
  pos_param.match_whole = match_whole;
  // if(match_whole){
  //   pos_param.match_whole = "1";
    // g_message("%s [%d]\n", __FUNCTION__, __LINE__);
    // g_message("match_whole : [%s]\n", pos_param.match_whole);
    // g_message("%s [%d]\n", __FUNCTION__, __LINE__);
  // } else {
  //   pos_param.match_whole = "0";
    // g_message("%s [%d]\n", __FUNCTION__, __LINE__);
    // g_message("match_whole : [%s]\n", pos_param.match_whole);
    // g_message("%s [%d]\n", __FUNCTION__, __LINE__);
  // }

  for(i = 0; i < MAX_STR_NUM_CNT; i++) {
    snprintf(pos_param.search_str[i], sizeof(pos_param.search_str[i]), "%s", webra_param_string("search_str%d",i));
  }

  for(i = 0; i < MAX_STR_OPER_CNT; i++) {
    pos_param.operation[i] = webra_param_int("operation%d",i);
  }

  for(i = 0; i < WEBRA_FEATURE_CH; i++) {

    if(webra_param_int("check_ch%d",i) == 1) {
      pos_param.log_param.param1_mask[LOG_P1_MASKOFS_SYSTEM_POS + i/8] |= (1<<((i%8)));
    }
    else {
      pos_param.log_param.param1_mask[LOG_P1_MASKOFS_SYSTEM_POS + i/8] &= ~(1<<((i%8)));

    }
  }

  pos_log = g_malloc0(sizeof(NF_POS_LOG_DATA) * pos_param.log_param.request_count);
  result = nf_pos_eventlog_get(&pos_param, &log_header, pos_log);

  if(result == 0) {
    g_message("%s Result Count[%d]", __FUNCTION__, result);
  }

  webra_return_int("pos/count", log_header.log_result_header.result_count);

  gboolean isdst = nf_sysdb_get_bool("sys.date.daylight");

  for(i = 0; i < log_header.log_result_header.result_count; i++) {

    webra_return_string("pos/%d/text",pos_log[i].Text.text,i);
    guint timestamp = pos_log[i].timestamp / 1000000000;

    time_t ltime;
    struct tm st;

    ltime = (timestamp);
    websvr_get_localtime(&ltime, isdst, &st);
    webra_return_uint("pos/%d/year", st.tm_year+1900, i);
    webra_return_uint("pos/%d/mon", st.tm_mon, i);
    webra_return_uint("pos/%d/mday", st.tm_mday, i);
    webra_return_uint("pos/%d/hour", st.tm_hour, i);
    webra_return_uint("pos/%d/min", st.tm_min, i);
    webra_return_uint("pos/%d/sec", st.tm_sec, i);


    webra_return_int("pos/%d/channel", pos_log[i].chan, i);

    // if(nf_datetime_is_dst(timestamp) && nf_sysdb_get_bool("sys.date.daylight")) {
    //   timestamp += 3600;
    // }

    webra_return_uint("pos/%d/timestamp", timestamp, i);




    if(pos_log[i].log_id > 100000000) {
      guint64 tmp_overflow = pos_log[i].log_id / 100000000;
      guint64 tmp_log_id = pos_log[i].log_id - ( tmp_overflow * 100000000 );
      webra_return_long("pos/%d/log_id_overflow", tmp_overflow, i);
      webra_return_long("pos/%d/log_id", tmp_log_id, i);
    }
    else {
      webra_return_long("pos/%d/log_id_overflow", 0, i);
      webra_return_long("pos/%d/log_id", pos_log[i].log_id, i);
    }
  }
  g_free(pos_log);

  return ret;
}
