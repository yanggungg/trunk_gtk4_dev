#include "webra_host.h"
#include "webra_host_api.h"
#include "webra_host_log.h"
#include "nf_api_eventlog.h"
#include "nf_logevtdef.h"
#include "nf_api_pos_eventlog.h"
#include "nf_api_dva_eventlog.h"
#include "ivca_def.h"
#include "nf_logevtdef.h"
#include "nf_webra_def.h"
#include "itx_ai_def.h"

//////////////////////////////////////////////////

#define MAX_LOG_CNT   128
#define MAX_CAM_TITLE   (16*13)
#define MAX_LIVE_LOG   (64)
#define MAX_LOG_DATA  (sizeof(NF_LOG_DATA_OLD)*MAX_LOG_CNT)
#define SIZE_LOG_BUFF (sizeof(int)+MAX_CAM_TITLE+sizeof(NF_LOG_RESULT_HEADER)+MAX_LOG_DATA)

//#define _DEBUG_LIVE_LOG

typedef struct _WEBBASE_LIVE_LOG_T {
  gint log_cnt;
  NF_LOG_DATA *buff[MAX_LOG_CNT];
} WEBBASE_LIVE_LOG;

// typedef struct _WEBBASE_SEARCH_LOG_DST_T
// {
//   gint dston[MAX_LOG_CNT];

// } WEBBASE_SEARCH_LOG_DST;

  GAsyncQueue     *live_log_queue;
//////////////////////////////////////////////////
  static void
prvStTimeSubtractHMS(struct tm *stTime, gint hour, gint min, gint sec) {
  gint day=0;

  if(stTime == NULL)  return;

  if (sec) {
    if(stTime->tm_sec >= sec) {
      stTime->tm_sec -= sec;
    } else {
      stTime->tm_sec -= (sec-60);
      min++;
    }
  }

  if (min) {
    if(stTime->tm_min >= min) {
      stTime->tm_min -= min;
    } else {
      stTime->tm_min -= (min-60);
      hour++;
    }
  }

  if (hour) {
    if(stTime->tm_hour >= hour) {
      stTime->tm_hour -= hour;
    } else {
      stTime->tm_hour -= (hour-24);
      day++;
    }
  }

  if (day) {
    GDate *date = NULL;

    date = g_date_new();

    g_date_set_dmy(date, stTime->tm_mday, stTime->tm_mon+1, stTime->tm_year+1900);

    g_date_subtract_days(date, day);

    stTime->tm_year = g_date_get_year(date) - 1900;
    stTime->tm_mon = g_date_get_month(date) - 1;
    stTime->tm_mday = g_date_get_day(date);

    g_date_free(date);
    date = NULL;
  }
}

  void
websvr_get_localtime(const time_t *ttime, const gint dst, struct tm *stTime) {
  //  static struct tm stTime;
  gint db_isdst;

  localtime_r(ttime, stTime);
  //  stTime = *websvr_localtime_r(ttime);
  if(stTime->tm_isdst) {
    struct tm stTime_temp;
    time_t ttime_temp = 0;
    time_t real_time = 0;

    db_isdst = dst;

    if(!db_isdst) {
      time_t time_gab=0;
      gint hour=0, min=0, sec=0, temp=0;

      ttime_temp = *ttime;
      stTime_temp = *stTime;

      stTime_temp.tm_isdst = 0;

      real_time = mktime(&stTime_temp);

      time_gab = real_time - ttime_temp;

      hour = time_gab / 3600;
      temp = time_gab % 3600;

      if(temp) {
        min = temp / 60;
        temp %= 60;

        sec = temp;
      }

      prvStTimeSubtractHMS(stTime, hour, min, sec);
      stTime->tm_isdst = 0;
    }
  }
}
  ///////////////////////////////////////////////////////

  static void
_webbase_live_log_cb_func(NF_NOTIFY_INFO *pinfo, gpointer data) {
  gpointer    msg;
  NF_LOG_DATA *log_data = NULL;
  NF_POS_LOG_DATA *pos_log;

  g_return_if_fail( pinfo->type == NF_NOTIFY_POINTER) ;
  msg = pinfo->p.ptr;
  log_data = g_malloc(sizeof(NF_LOG_DATA));
  g_return_if_fail( log_data != NULL ) ;
  if ( log_data->type == LT_SYSTEM_DEBUG ) {
#ifdef _DEBUG_LIVE_LOG
    g_message("%s LT_SYSTEM_DEBUG skip", __func__);
#endif
    return;
  }
  memcpy(log_data, msg, sizeof(NF_LOG_DATA) );


  if( log_data->type == LT_SYSTEM_POS ) {
    pos_log = (NF_POS_LOG_DATA *) & (log_data->text);
    snprintf(log_data->text, sizeof(log_data->text), "%s", pos_log -> Text.text);
  }
#ifdef _DEBUG_LIVE_LOG
  g_message("%s timestamp[%lld] type[%d] param1[%d] param2[%d] text[%s]",
          __FUNCTION__,
          log_data->timestamp, log_data->type,
          log_data->param1, log_data->param2,
          log_data->text );
#endif

  if ( live_log_queue == NULL ) {
    live_log_queue = g_async_queue_new();
  }

  while ( g_async_queue_length(live_log_queue) >= MAX_LIVE_LOG - 1 ) {
    NF_LOG_DATA *log_data_tmp = NULL;
    log_data_tmp = g_async_queue_pop(live_log_queue);
    if (log_data_tmp != NULL) {
      g_free(log_data_tmp);
    }
  }

  g_async_queue_push(live_log_queue, log_data);
}

  static void
_webbase_live_log_release(void) {
  if ( live_log_queue == NULL ) {
    return;
  }

  while ( g_async_queue_length(live_log_queue) ) {
    NF_LOG_DATA *log_data_tmp = NULL;
    log_data_tmp = g_async_queue_pop(live_log_queue);
    if (log_data_tmp != NULL) {
      g_free(log_data_tmp);
    }
  }

  return;
}

  WEBBASE_LIVE_LOG*
nf_webra2_live_log_pop(void) {
  gint i, cnt;
  WEBBASE_LIVE_LOG *log = NULL;

  cnt = g_async_queue_length(live_log_queue);
  //g_return_val_if_fail(cnt < MAX_LIVE_LOG, NULL); //assert message.
  if(cnt >= MAX_LIVE_LOG) {
    return NULL;
  }

  log = g_malloc0(sizeof(WEBBASE_LIVE_LOG));
  log->log_cnt = cnt;

  for ( i = 0; i < log->log_cnt; i++ ) {
    log->buff[i] = g_async_queue_pop(live_log_queue);
  }

  return log;
}

  void
nf_webra2_live_log_push(WEBBASE_LIVE_LOG *log_data) {
  gint i;
  gint log_cnt = 0;

  g_return_if_fail(log_data != NULL);
  g_return_if_fail(log_data->log_cnt < MAX_LIVE_LOG);
  g_return_if_fail( live_log_queue != NULL) ;

  log_cnt = g_async_queue_length(live_log_queue);

  if ( log_data->log_cnt + log_cnt >= MAX_LIVE_LOG)
  {
    gint popcnt = log_data->log_cnt + log_cnt - MAX_LIVE_LOG + 1;

    for ( i = 0; i < popcnt; i++) {
      NF_LOG_DATA *log_data_tmp = NULL;

      log_data_tmp = g_async_queue_pop(live_log_queue);

      if (log_data_tmp != NULL) {
        g_free(log_data_tmp);
      }
    }
  }

  for ( i = 0; i < log_data->log_cnt; i++ ) {
    if ( log_data->buff[i]->param1 < WEBRA_MAX_CHANNEL ) {
      g_async_queue_push(live_log_queue, log_data->buff[i]);
    }
  }

  g_return_if_fail(log_data->log_cnt < MAX_LIVE_LOG);
}

static gboolean _webbase_eventlog_convert( NF_LOG_DATA *log_data, NF_LOG_DATA_OLD *old_data)
{
  GTimeVal tval;
  NF_POS_LOG_DATA *pos_log;

#ifndef DMVA_IS_DUMMY
  ivca_rule_event_t *event;
#endif

  g_return_val_if_fail ( log_data != NULL, 0);
  g_return_val_if_fail ( old_data != NULL, 0);

  GUINT64_TO_GTIMEVAL( log_data->timestamp, tval);


  old_data->timestamp   = tval.tv_sec;

  old_data->type      = log_data->type;
  old_data->param1    = log_data->param1;
  old_data->param2    = log_data->param2;
  old_data->log_id    = log_data->log_id;

  // snprintf(old_data->text, sizeof(old_data->text)-1, log_data->text);
  // old_data->text[sizeof(old_data->text)-1] = '\0';

#ifndef DMVA_IS_DUMMY
  //strncpy(old_data->text, log_data->text, sizeof(log_data->text)-1 );
  if(old_data->type == LT_VCA){
    event = (ivca_rule_event_t *)&(log_data->text);
    snprintf(old_data->text, sizeof(old_data->text), "%d",event->type);
  } else if(old_data->type == LT_SYSTEM_POS){
    pos_log = (NF_POS_LOG_DATA *) & (log_data->text);
    // snprintf(old_data->text, sizeof(old_data->text), "%s", pos_log -> Text.text);
    snprintf(old_data->text, sizeof(old_data->text), "%s", log_data -> text);
  } else {
    snprintf(old_data->text, sizeof(old_data->text)-1, log_data->text);
    old_data->text[sizeof(old_data->text)-1] = '\0';
  }
#else
  if(old_data->type == LT_SYSTEM_POS){
#if DVR_TYPE == DVR_TYPE_NVR || WEB_MODEL_TYPE == UTM2G || WEB_MODEL_TYPE == ATM || WEB_MODEL_TYPE == ANF || WEB_MODEL_TYPE == ATM4G || WEB_MODEL_TYPE == ANF4G
    pos_log = (NF_POS_LOG_DATA *) & (log_data->text);
    // snprintf(old_data->text, sizeof(old_data->text), "%s", pos_log -> Text.text);
    snprintf(old_data->text, sizeof(old_data->text), "%s", log_data -> text);
#endif
  } else {
    snprintf(old_data->text, sizeof(old_data->text)-1, log_data->text);
    old_data->text[sizeof(old_data->text)-1] = '\0';
  }
  #endif
  
  return 1;
}

  gboolean
_webbase_live_log_init() {
  gboolean ret = TRUE;
  gulong cb_handle = 0;

  cb_handle= nf_notify_connect_cb( "log", _webbase_live_log_cb_func,  NULL);
  g_message("%s connect_cb[%ld]",__FUNCTION__, cb_handle );

  return ret;
}
//////////////////////////////////////////////////

  WEBRA_HOST_RETURN_CODE
webra_api_get_log_live_func()
{
#ifdef WEB_SUPPORT_AI == 1
  WEBBASE_LIVE_LOG   *log_data = NULL;
  WEBBASE_DVA_LOG_DATA  log_data_dlva;
  ivca_rule_event_t     log_data_vca;
  ai_rule_event_t       log_data_ai;

  NF_DVA_LOG_DATA tmp_dva_data;

  gboolean ret = TRUE;
  gpointer    msg;

  char buff[ SIZE_LOG_BUFF ];
  gint i, j;

  int *result_count = (int *)&buff[0];
  WEBBASE_SEARCH_LOG_DST *logTimedst = (WEBBASE_SEARCH_LOG_DST *)&buff[sizeof(int)];
  // NF_LOG_RESULT_HEADER  *header = (NF_LOG_RESULT_HEADER *)&buff[sizeof(int)+sizeof(WEBBASE_SEARCH_LOG_DST)];
  NF_LOG_DATA_OLD *elem_old = (NF_LOG_DATA_OLD *)&buff[sizeof(int)+sizeof(WEBBASE_SEARCH_LOG_DST)+sizeof(NF_LOG_RESULT_HEADER)];
  NF_LOG_DATA tmp_elem;
  
  memset(buff, 0x00, sizeof(buff));
  memset(&tmp_elem, 0x00, sizeof(NF_LOG_DATA));
  

  log_data = nf_webra2_live_log_pop();

  if (log_data == NULL)
  {
    g_message("%s %d %d", __FUNCTION__, __LINE__, 0);
    webra_return_uint("result_count", 0);
    return ret;
  }
  else
  {
    webra_return_uint("result_count", log_data->log_cnt);
  }

  int tmpdston = nf_sysdb_get_bool("sys.date.daylight");
  for( i = 0, j = 0 ; i < log_data->log_cnt; i++)
  {
    memset(&log_data_dlva, 0x00, sizeof(WEBBASE_DVA_LOG_DATA));  
    memset(&log_data_vca, 0x00, sizeof(ivca_rule_event_t));
    memset(&log_data_ai, 0x00, sizeof(ai_rule_event_t));
    memset(&tmp_elem, 0x00, sizeof(NF_LOG_DATA));

    if(log_data->buff[i]->type == LT_SYSTEM_DEBUG)
    {
#ifdef _DEBUG_LIVE_LOG
        g_message("%s LT_SYSTEM_DEBUG skip", __func__);
#endif
        continue;
    }
    
    _webbase_eventlog_convert( log_data->buff[i], &elem_old[j]);
    logTimedst->dston[j] = tmpdston;

    time_t ltime;
    struct tm st;
    ltime = (elem_old[j].timestamp);
    gint dston = logTimedst->dston[j];
    websvr_get_localtime(&ltime,dston, &st);

    memcpy(&tmp_elem, log_data->buff[i], sizeof(NF_LOG_DATA));

    if(tmp_elem.type == LT_DVA) {
      if(tmp_elem.param2 == DVA_AI_DETECTION) {
        memcpy(&log_data_ai, tmp_elem.text, sizeof(log_data_ai));
        
        webra_return_int("log%d/year",st.tm_year+1900, j);
        webra_return_int("log%d/mon",st.tm_mon, j);
        webra_return_int("log%d/mday",st.tm_mday, j);
        webra_return_int("log%d/hour",st.tm_hour, j);
        webra_return_int("log%d/min",st.tm_min, j);
        webra_return_int("log%d/sec",st.tm_sec, j);
        webra_return_long("log%d/timestamp",elem_old[j].timestamp, j);

        webra_return_int("log%d/type", tmp_elem.type, j);
        webra_return_int("log%d/param1", (log_data_ai.confidence*100), j);
        webra_return_int("log%d/param2", log_data_ai.ch, j);
        webra_return_string("log%d/text", log_data_ai.object_class, j);

        // g_message("param2[%d] == DVA_AI_DETECTION", tmp_elem.param2);
        // g_message("log%d/param1: %d", j, (log_data_ai.confidence*100));
        // g_message("log%d/param2: %d", j, log_data_ai.ch);
        // g_message("log%d/text: %s", j, log_data_ai.object_class);
      } else if(tmp_elem.param2 == DVA_INTRUSION_DETECTION) {
        memcpy(&log_data_dlva, tmp_elem.text, sizeof(log_data_dlva));

        webra_return_int("log%d/year",st.tm_year+1900, j);
        webra_return_int("log%d/mon",st.tm_mon, j);
        webra_return_int("log%d/mday",st.tm_mday, j);
        webra_return_int("log%d/hour",st.tm_hour, j);
        webra_return_int("log%d/min",st.tm_min, j);
        webra_return_int("log%d/sec",st.tm_sec, j);
        webra_return_long("log%d/timestamp",elem_old[j].timestamp, j);
        
        webra_return_int("log%d/type", tmp_elem.type, j);
        webra_return_int("log%d/param1", (int)((log_data_dlva.intrusion_detection.confidence)*100), j);
        webra_return_int("log%d/param2", tmp_elem.param1, j);
        webra_return_string("log%d/text", log_data_dlva.intrusion_detection.name, j);

        g_message("param2[%d] == DVA_INTRUSION_DETECTION", tmp_elem.param2);
        g_message("log%d/param1: %d", j, (int)((log_data_dlva.intrusion_detection.confidence)*100));
        g_message("log%d/param2: %d ", j, tmp_elem.param1);
        g_message("log%d/text: %s", j, log_data_dlva.intrusion_detection.name);
      } else if(tmp_elem.param2 == DVA_ILLEGAL_PARKING) {
        memcpy(&log_data_dlva, tmp_elem.text, sizeof(log_data_dlva));

        webra_return_int("log%d/year",st.tm_year+1900, j);
        webra_return_int("log%d/mon",st.tm_mon, j);
        webra_return_int("log%d/mday",st.tm_mday, j);
        webra_return_int("log%d/hour",st.tm_hour, j);
        webra_return_int("log%d/min",st.tm_min, j);
        webra_return_int("log%d/sec",st.tm_sec, j);
        webra_return_long("log%d/timestamp",elem_old[j].timestamp, j);
        
        webra_return_int("log%d/type", tmp_elem.type, j);
        webra_return_int("log%d/param1", (int)((log_data_dlva.illegal_parking.confidence)*100), j);
        webra_return_int("log%d/param2", tmp_elem.param1, j);
        webra_return_string("log%d/text", log_data_dlva.illegal_parking.name, j);
        
        // g_message("param2[%d] == DVA_ILLEGAL_PARKING", tmp_elem.param2);
        // g_message("log%d/param1: %d ", j, ((log_data_dlva.illegal_parking.confidence)*100));
        // g_message("log%d/param2: %d", j, tmp_elem.param1);
        // g_message("log%d/text: %s", j, log_data_dlva.illegal_parking.name);

      } else if(tmp_elem.param2 == DVA_LPR) {
        memcpy(&log_data_dlva, tmp_elem.text, sizeof(log_data_dlva));

        webra_return_int("log%d/year",st.tm_year+1900, j);
        webra_return_int("log%d/mon",st.tm_mon, j);
        webra_return_int("log%d/mday",st.tm_mday, j);
        webra_return_int("log%d/hour",st.tm_hour, j);
        webra_return_int("log%d/min",st.tm_min, j);
        webra_return_int("log%d/sec",st.tm_sec, j);
        webra_return_long("log%d/timestamp",elem_old[j].timestamp, j);
        
        webra_return_int("log%d/type", tmp_elem.type, j);
        webra_return_int("log%d/param1", (log_data_dlva.lpr.plate_number), j);
        webra_return_int("log%d/param2", tmp_elem.param1, j);
        webra_return_string("log%d/text", log_data_dlva.lpr.name, j);
        
        // g_message("param2[%d] == LPR", tmp_elem.param2);
        // g_message("log%d/param1: %d ", j, (log_data_dlva.lpr.plate_number));
        // g_message("log%d/param2: %d", j, tmp_elem.param1);
        // g_message("log%d/text: %s", j, log_data_dlva.lpr.name);
      }
    } else {
      webra_return_int("log%d/type", elem_old[j].type, j);
      webra_return_int("log%d/year",st.tm_year+1900, j);
      webra_return_int("log%d/mon",st.tm_mon, j);
      webra_return_int("log%d/mday",st.tm_mday, j);
      webra_return_int("log%d/hour",st.tm_hour, j);
      webra_return_int("log%d/min",st.tm_min, j);
      webra_return_int("log%d/sec",st.tm_sec, j);
      webra_return_long("log%d/timestamp",elem_old[j].timestamp, j);

      webra_return_int("log%d/param1",elem_old[j].param1, j);
      webra_return_int("log%d/param2",elem_old[j].param2, j);
      webra_return_string("log%d/text",elem_old[j].text, j);
    }

    j++;
  }

  if ( log_data->log_cnt )
  {
    nf_webra2_live_log_push(log_data);
  }
  
  if(log_data != NULL) {
    g_free(log_data);
  }
  return ret;
#endif
}

