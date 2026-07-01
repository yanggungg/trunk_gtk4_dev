#include "webra_host.h"
#include "webra_host_api.h"
#include "webra_host_log.h"

#include "nf_api_eventlog.h"
#include "nf_api_pos_eventlog.h"

#include "nf_logevtdef.h"
#include "ivca_def.h"
#include "nf_network.h"
#include "nf_ptz.h"
#include "nf_api_cam.h"
#include "nf_api_disk.h"
#include "nf_util_netif.h"
#include "nf_api_play.h"
#include "nf_ptz.h"
#include "nf_util_time.h"

//////////////////////////////////////////////////
#define MAX_LOG_CNT 128
#define MAX_CAM_TITLE   (16*13)
#define SIZE_LOG_BUFF        (sizeof(int)+MAX_CAM_TITLE+sizeof(NF_LOG_RESULT_HEADER)+MAX_LOG_DATA)
#define      MAX_LOG_DATA    (sizeof(NF_LOG_DATA_OLD)*MAX_LOG_CNT)
#define LC_SYS    ((LT_MASK_SYSTEM_STARTED) | (LT_MASK_SYSTEM_SHUTDOWN) | (LT_MASK_ABNORMAL_SHUTDOWN_DETECTED) | (LT_MASK_SYSTEM_RECOVERED)| (LT_MASK_SYSTEM_TIME_CHANGED) | (LT_MASK_SYSTEM_FW_UPGRADE) | (LT_MASK_SYSTEM_FORMAT) | (LT_MASK_SYSTEM_CHECKDISK) | (LT_MASK_SYSTEM_EVENT))
#define LC_LOGIN  ((LT_MASK_LOCAL_LOG_ON) | (LT_MASK_LOCAL_LOG_OFF) | (LT_MASK_REMOTE_LOG_ON) | (LT_MASK_REMOTE_LOG_OFF))

#define LC_SYSTEM (LC_SYS | LC_LOGIN)
#define LC_SETUP  ((LT_MASK_RECORD_SETUP_CHANGED) | (LT_MASK_SYSTEM_SETUP_CHANGED))
#define LC_ALARM  ((LT_MASK_SENSOR_INPUT))
#define LC_MOTION ((LT_MASK_MOTION_DETECTION))
#define LC_VIDEO  ((LT_MASK_VIDEO_IN) | (LT_MASK_VIDEO_LOSS))

#define LC_TAMPER   ((LT_MASK_TAMPER))

#define LC_SMART  ((LT_MASK_SMART_WARNING) | (LT_MASK_HDD_OVER_TEMP) | (LT_MASK_HDD_FULL) | (LT_MASK_HDD_OW))
#define LC_RECORD ((LT_MASK_RECORD_STARTED) | (LT_MASK_RECORD_STOPPED))
#define LC_NETWORK  (LT_MASK_NETWORK_EVENT)
#define LC_IPCAM  (LT_MASK_IPCAM)

#define LC_VA   (LT_MASK_VCA)
#define LC_POS  (LT_MASK_SYSTEM_POS)
#define LC_DEBUG (LT_MASK_SYSTEM_DEBUG)

#define LC_ALLTYPE  (LC_SYSTEM | LC_SETUP | LC_ALARM | LC_MOTION | LC_VIDEO | LC_TAMPER | LC_SMART | LC_RECORD | LC_NETWORK | LC_IPCAM | LC_VA | LC_POS | LC_DEBUG)

// #define __DEBUG_SEARCH

typedef enum _WEBBASE_LOG_E {
  WEBSVR_LOG_SETUP    = 1 << 0,
  WEBSVR_LOG_MOTION   = 1 << 1,
  WEBSVR_LOG_SMART    = 1 << 2,
  WEBSVR_LOG_SYSTEM   = 1 << 3,
  WEBSVR_LOG_ALARM    = 1 << 4,
  WEBSVR_LOG_VLOSS    = 1 << 5,
  WEBSVR_LOG_RECORD   = 1 << 6,
  WEBSVR_LOG_NETWORK  = 1 << 7,
  WEBSVR_LOG_IPCAM    = 1 << 8,
  WEBSVR_LOG_TAMPER   = 1 << 9,
  WEBSVR_LOG_VA       = 1 << 10,
  WEBSVR_LOG_POS      = 1 << 11,
}WEBBASE_LOG_E;


//////////////////////////////////////////////////

static gboolean _webbase_eventlog_convert( NF_LOG_DATA *log_data, NF_LOG_DATA_OLD *old_data, guint* param_channel)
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
  old_data->timestampl    = tval.tv_usec/5000;

  old_data->type      = log_data->type;
  old_data->param1    = log_data->param1;
  old_data->param2    = log_data->param2;
  old_data->log_id    = log_data->log_id;

#ifndef DMVA_IS_DUMMY
  //strncpy(old_data->text, log_data->text, sizeof(log_data->text)-1 );
  if(old_data->type == LT_VCA){
    event = (ivca_rule_event_t *)&(log_data->text);
    snprintf(old_data->text, sizeof(old_data->text), "%d",event->type);
  } else if(old_data->type == LT_SYSTEM_POS){
    pos_log = (NF_POS_LOG_DATA *) & (log_data->text);
    snprintf(old_data->text, sizeof(old_data->text), "%s", pos_log -> Text.text);
    (*param_channel) = ((pos_log -> chan) + 1);
  } else {
    snprintf(old_data->text, sizeof(old_data->text)-1, log_data->text);
    old_data->text[sizeof(old_data->text)-1] = '\0';
  }
#else
  if(old_data->type == LT_SYSTEM_POS){
#if DVR_TYPE == DVR_TYPE_NVR || WEB_MODEL_TYPE == UTM2G || WEB_MODEL_TYPE == ATM || WEB_MODEL_TYPE == ANF || WEB_MODEL_TYPE == ATM4G || WEB_MODEL_TYPE == ANF4G
    pos_log = (NF_POS_LOG_DATA *) & (log_data->text);
    snprintf(old_data->text, sizeof(old_data->text), "%s", pos_log -> Text.text);
    (*param_channel) = ((pos_log -> chan) + 1);
#endif
  } else {
    snprintf(old_data->text, sizeof(old_data->text)-1, log_data->text);
    old_data->text[sizeof(old_data->text)-1] = '\0';
  }
  #endif
  return 1;
}


typedef struct _WEBBASE_SEARCH_LOG_DST_T
{
  gint dston[MAX_LOG_CNT];

} WEBBASE_SEARCH_LOG_DST;


gboolean _web_datetime_is_dst( time_t tick)
{
  struct tm cur_cal_time;
  memset(&cur_cal_time, 0x00, sizeof(struct tm) );

  localtime_r(&tick, &cur_cal_time);

  if( cur_cal_time.tm_isdst  )
    return 1;
  else
    return 0;
}



  void
prvStTimeSubtractHMS(struct tm *stTime, gint hour, gint min, gint sec) {
  gint day=0;

  if(stTime == NULL) return;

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



  WEBRA_HOST_RETURN_CODE
webra_api_log_set_search_searchbyevent_func()
{
  gint alarmevent, motionevent, recordevent,
       setupevent, smartevent, systemevent,
       vlossevent, netevent,
       ipcamevent = 0 , tamperevent = 0, vaevent = 0,  posevent = 0,
       debugevent = 0;

  guint write_len;
  gint  send_size=0, data_size=0;
  gint ret;

  char buff[ SIZE_LOG_BUFF ];
  DRREQ_GET_LOG     get_log;
  NF_LOG_PARAM      param;
  NF_LOG_DATA       elem[MAX_LOG_CNT];

  int *result_count = (int *)&buff[0];
  WEBBASE_SEARCH_LOG_DST *logTimedst = (WEBBASE_SEARCH_LOG_DST *)&buff[sizeof(int)];
  NF_LOG_RESULT_HEADER  *header = (NF_LOG_RESULT_HEADER *)&buff[sizeof(int)+sizeof(WEBBASE_SEARCH_LOG_DST)];
  NF_LOG_DATA_OLD *elem_old = (NF_LOG_DATA_OLD *)&buff[sizeof(int)+sizeof(WEBBASE_SEARCH_LOG_DST)+sizeof(NF_LOG_RESULT_HEADER)];

  int ch;

  guint64 log_id_overflow = 0;

  gint dston;
  struct tm stTime, edTime;
  memset(&stTime, 0x00, sizeof(struct tm) );
  memset(&edTime, 0x00, sizeof(struct tm) );
  gint chmask[WEBRA_FEATURE_CH];

  memset( &get_log, 0, sizeof(DRREQ_GET_LOG) );
  memset(elem, 0x00, sizeof(NF_LOG_DATA));
  memset(elem_old, 0x00, sizeof(NF_LOG_DATA_OLD));


  for (ch = 0; ch < WEBRA_FEATURE_CH; ch++)
  {
    chmask[ch] = 1;
  }

  alarmevent = webra_param_uint("alarmevent");
  motionevent = webra_param_uint("motionevent");
  recordevent = webra_param_uint("recordevent");
  setupevent = webra_param_uint("setupevent");
  smartevent = webra_param_uint("smartevent");
  systemevent = webra_param_uint("systemevent");
  vlossevent = webra_param_uint("vlossevent");
  netevent = webra_param_uint("netevent");
#if DVR_TYPE == DVR_TYPE_NVR
  ipcamevent = webra_param_uint("ipcamevent");
  vaevent = webra_param_uint("vaevent");
#endif
  posevent = webra_param_uint("posevent");
#if WEB_FEAT_USE_TAMPER
  tamperevent = webra_param_uint("tamperevent");
#endif
  debugevent = webra_param_uint("debugevent");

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
    get_log.start_time = mktime(&stTime);
    get_log.end_time = mktime(&edTime);

    if (dston == 1)
    {
      if (_web_datetime_is_dst(get_log.start_time))
      {
        get_log.start_time -= 3600;
      }
      if (_web_datetime_is_dst(get_log.end_time))
      {
        get_log.end_time -= 3600;
      }
    }

  }

  get_log.direction = webra_param_uint("logsort");

  // for (ch = 0; ch < WEBRA_FEATURE_CH; ch++)
  // {
  //   get_log.channel_mask |= chmask[ch] << ch;
  // }
  get_log.channel_mask = webra_param_int("chmask");
  get_log.mode = webra_param_int("mode");

  get_log.max_count = 100;



  if (alarmevent)
  {
    get_log.type_mask |= LC_ALARM;
  }

  if (motionevent)
  {
    get_log.type_mask |= LC_MOTION;
  }

  if (recordevent)
  {
    get_log.type_mask |= LC_RECORD;
  }

  if (setupevent)
  {
    get_log.type_mask |= LC_SETUP;
  }

  if (smartevent)
  {
    get_log.type_mask |= LC_SMART;
  }

  if (systemevent)
  {
    get_log.type_mask |= LC_SYSTEM;
  }

  if (vlossevent)
  {
    get_log.type_mask |= LC_VIDEO;
  }

  if (netevent)
  {
    get_log.type_mask |= LC_NETWORK;
  }

  if (ipcamevent)
  {
    get_log.type_mask |= LC_IPCAM;
  }

  if (tamperevent)
  {
    get_log.type_mask |= LC_TAMPER;
  }

  if (vaevent)
  {
    get_log.type_mask |= LC_VA;
  }
  if (posevent)
  {
    get_log.type_mask |= LC_POS;
  }
  if (debugevent)
  {
    get_log.type_mask |= LC_DEBUG;
  }



  int i;
#ifdef __DEBUG_SEARCH
  g_message("%s IN", __FUNCTION__);
#endif




#ifdef __DEBUG_SEARCH
  {
    time_t ltime;
    struct tm st_buff;
    struct tm *st = &st_buff;

    g_message("%s **************** start_time[%ld]", __FUNCTION__,get_log.start_time);
    g_message("%s **************** end_time[%ld]", __FUNCTION__,get_log.end_time);

    ltime = (get_log.start_time);
    localtime_r(&ltime, st);

    g_message("%s mode[%d] direction[%d] max_count[%d]", __FUNCTION__,
        get_log.mode, get_log.direction, get_log.max_count);

    g_message("%s log_id[%u][%u] type_mask[0x%08x] ch_mask[0x%08x]", __FUNCTION__,
        get_log.log_id, get_log.log_id_sub, get_log.type_mask,
        get_log.channel_mask );

    g_message("%s start_time [%04d/%02d/%02d-%02d:%02d:%02d.%03d]", __FUNCTION__,
        st->tm_year+1900, st->tm_mon+1, st->tm_mday,
        st->tm_hour, st->tm_min, st->tm_sec, get_log.start_time_sub*5);

    ltime = (get_log.end_time);
    localtime_r(&ltime, st);

    g_message("%s end_time [%04d/%02d/%02d-%02d:%02d:%02d.%03d]", __FUNCTION__,
        st->tm_year+1900, st->tm_mon+1, st->tm_mday,
        st->tm_hour, st->tm_min, st->tm_sec, get_log.end_time_sub*5);

  }
#endif
  if( get_log.max_count >= MAX_LOG_CNT )
  {
    g_warning("%s  max_count over[%d]/[%d]",
        __FUNCTION__, get_log.max_count, MAX_LOG_CNT );

    return FALSE;
  }

  memset(&param, 0x00, sizeof(NF_LOG_PARAM));

  param.type_mask = 0;
  param.type_mask = get_log.type_mask;

  param.mode = get_log.mode;
  if(param.mode == NF_LOG_PARAM_MODE_TIME)
  {
    //param.time_search.tv_sec = get_log.start_time;
    //param.time_search.tv_usec = get_log.start_time_sub*5000;

#if 0
    if( packet.header.code == WEBBASE_FIELD_SET_SEARCH_SEARCHBYEVENT )
    {
      GTimeVal start_time, end_time;
#ifdef __DEBUG_SEARCH
      g_message("%s start_time [%d]", __FUNCTION__, get_log.start_time);
      g_message("%s end_time [%d]", __FUNCTION__, get_log.end_time);
#endif
      start_time.tv_sec = get_log.start_time;
      nfutil_get_start_time(&start_time);
      get_log.start_time = start_time.tv_sec;

      end_time.tv_sec = get_log.end_time;
      nfutil_get_start_time(&end_time);
      get_log.end_time = end_time.tv_sec;

#ifdef __DEBUG_SEARCH
      g_message("%s dst start_time [%d]", __FUNCTION__, get_log.start_time);
      g_message("%s dst end_time [%d]", __FUNCTION__, get_log.end_time);
#endif
    }
#endif
    param.time_begin.tv_sec = get_log.start_time;
    param.time_begin.tv_usec = get_log.start_time_sub*5000;
    param.time_end.tv_sec = get_log.end_time;
    param.time_end.tv_usec = get_log.end_time_sub*5000;
  }else{
    // guint64 test = (guint64)webra_param_int("log_id");
    
    guint64 log_id = (guint64)webra_param_int("log_id");
    //g_message("[%s] [%d] [%d][%d]\n",__FUNCTION__, __LINE__,webra_param_int("log_id"),webra_param_int("log_id_overflow"));
    guint64 log_id_overflow = 0;
    if(webra_param_int("log_id_overflow") > 0) {
      log_id_overflow = (guint64)webra_param_int("log_id_overflow");
      log_id += (log_id_overflow * 100000000);
    }
    //g_message("[%s] [%d] - log_id_overflow[%lld]",__FUNCTION__, __LINE__,log_id_overflow);
    //g_message("[%s] [%d] - log_id[%lld]",__FUNCTION__, __LINE__,log_id);

    param.log_id = log_id;
    //// g_message("[%s] [%d] - get.log_id[%lld]",__FUNCTION__, __LINE__,get_log.log_id);
    

    // param.log_id = get_log.log_id;

    // param.log_id = ( (guint64)get_log.log_id << 32ULL ) | get_log.log_id_sub;
    //g_message("[%s] [%d] - param.log_id[%lld]",__FUNCTION__, __LINE__,param.log_id);
  }




  if (!param.type_mask)
  {
    g_warning("%s param.type_mask[0x%08x]",__FUNCTION__,  param.type_mask);
  }
  else
  {
#ifdef __DEBUG_SEARCH
    g_message("%s param.type_mask[0x%08x]",__FUNCTION__,  param.type_mask);
#endif
  }

  param.request_count = get_log.max_count;
  param.direction = get_log.direction;
  param.channelMask = get_log.channel_mask;

#ifdef __DEBUG_SEARCH
  g_message("%s param.channelMask[0x%08x]",__FUNCTION__, param.channelMask);
#endif

  memset( param.param1_mask, 0xff, sizeof(param.param1_mask) );
  ret = nf_eventlog_get( &param, header, elem, NULL);
  g_message("header->result_count : %d\n", header->result_count);
  g_message("ret: %d", ret);
  if(ret == 0)
  {
    g_message("%s Result Count[%d] ", __FUNCTION__,ret);
    //return WEBBASE_ERR_RET_INTERNAL;
  }


// #ifdef __DEBUG_SEARCH
//   g_message("%s header request[%d] result[%d] data[%d] send[%d]", __FUNCTION__,
//       header->request_count, header->result_count,
//       data_size, send_size);
// #endif


  webra_return_uint("log_count", header->result_count);
  for(i=0;i<header->result_count;i++)
  {
    guint tmp_channel = 0;

    _webbase_eventlog_convert( &elem[i], &elem_old[i], &tmp_channel);

    // if( packet.header.code == WEBBASE_FIELD_SET_SEARCH_SEARCHBYEVENT )
      logTimedst->dston[i] = nf_datetime_is_dst(elem_old[i].timestamp);

// #ifdef __DEBUG_SEARCH
//     g_message( "%s [%d] timestamp[%d] type[%d] p1[%d]p2[%d] log_id[%lld] text[%s]",
//         __FUNCTION__, i,
//         elem_old[i].timestamp, elem_old[i].type,
//         elem_old[i].param1, elem_old[i].param2, elem_old[i].log_id, elem_old[i].text);
// #endif
//     g_message("***************\n\n%lu\n\n***************\n\n", (guint64)elem_old[i].log_id);

    webra_return_uint("log%d/type", elem_old[i].type, i);
    webra_return_uint("log%d/param1", elem_old[i].param1, i);
    webra_return_uint("log%d/param2", elem_old[i].param2, i);
    webra_return_uint("log%d/channel", tmp_channel, i);
    if(elem_old[i].log_id > 100000000) {
      // guint64 tmp_log_id_overflow = elem_old[i].log_id / 100000000;
      guint64 tmp_overflow = elem_old[i].log_id / 100000000;
      guint64 tmp_log_id = elem_old[i].log_id - ( tmp_overflow * 100000000 );

      // guint64 tmp_log_id = elem_old[i].log_id - ( tmp_log_id_overflow * 100000000 );
      // g_message("ori log_id [%lld]\n", elem_old[i].log_id);
      // g_message("-> log_id [%lu]\n", tmp_log_id);
      // g_message("-> log_id_overflow [%lu]\n\n", tmp_log_id_overflow);
      
      // webra_return_long("log%d/ori_log_id", elem_old[i].log_id, i);
      webra_return_long("log%d/log_id", tmp_log_id, i);
      webra_return_long("log%d/log_id_overflow", tmp_overflow, i);

    } else {
      webra_return_long("log%d/log_id", elem_old[i].log_id, i);
      webra_return_long("log%d/log_id_overflow", 0, i);
    }
    
    webra_return_string("log%d/text", elem_old[i].text, i);
    webra_return_uint("log%ld/timestamp", elem_old[i].timestamp, i);
    webra_return_uint("log%d/dston", logTimedst->dston[i], i);


    time_t ltime;
    struct tm st;

    ltime = (elem_old[i].timestamp);
    websvr_get_localtime(&ltime, logTimedst->dston[i], &st);
    webra_return_uint("log%d/year", st.tm_year+1900, i);
    webra_return_uint("log%d/mon", st.tm_mon, i);
    webra_return_uint("log%d/mday", st.tm_mday, i);
    webra_return_uint("log%d/hour", st.tm_hour, i);
    webra_return_uint("log%d/min", st.tm_min, i);
    webra_return_uint("log%d/sec", st.tm_sec, i);

  }

#if 0
  if(packet.header.code == WEBBASE_FIELD_SET_SEARCH_SEARCHBYEVENT
      && nf_sysdb_get_bool("sys.date.daylight") )
  {
    for(i=0;i<header->result_count;i++)
    {
      if (nf_datetime_is_dst(elem_old[i].timestamp))
      {
        elem_old[i].timestamp += 3600;
      }
    }
  }
#endif

  // *result_count = header->result_count;

  // memcpy( packet.data, buff, send_size );

  return TRUE;
}



//   WEBRA_HOST_RETURN_CODE
// webra_api_log_get_search_searchbyevent()
// {
//   WEBBASE_CAMTITLE     cameratitle;
//   int i;
// #ifdef __DEBUG_SEARCH
//   g_message("%s IN", __FUNCTION__);
// #endif

//   memset( &cameratitle, 0x00, sizeof(WEBBASE_CAMTITLE) );

//   for(i=0;i<NUM_ACTIVE_CH;i++)
//   {
//     char buf[128];
//     char *cam_title;
//     snprintf(buf, sizeof(buf), "cam.C%d.title", i);

//     cam_title = nf_sysdb_get_str_nocopy(buf);
//     if(cam_title == NULL)
//     {
//       g_warning("%s cam_title[%d] == NULL", __FUNCTION__, i);
//       return WEBBASE_ERR_RET_INTERNAL;
//     }

//     snprintf( cameratitle.title[i], sizeof(cameratitle.title[i]), cam_title);

//   }

//   return TRUE;
// }


//   WEBRA_HOST_RETURN_CODE
// webra_api_log_get_search_searchbyevent_dst()
// // int webbase_packet_get_search_searchbyevent_dst(NfWebbase *self, int fd ,char *buff_rcv)
// {
//   WEBBASE_PACKET     packet;
//   guint packet_len;
//   guint write_len;
//   guint ctime;
//   guint isdst;

// #ifdef __DEBUG_SEARCH
//   g_message("%s IN", __FUNCTION__);
// #endif
//   packet_len = sizeof(WEBBASE_HEADER) +  sizeof(guint);

//   memcpy(&packet, buff_rcv, packet_len );
//   memcpy(&ctime, packet.data, sizeof(guint) );

//   isdst = nf_datetime_is_dst(ctime);

//   memcpy( packet.data, &isdst, sizeof(guint) );

//   if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SEARCH_SEARCHBYEVENT_DST, sizeof(guint)) != WEBBASE_ERR_RET_SUCCESS)
//   {
//     return WEBBASE_ERR_RET_INTERNAL;
//   }
//   return WEBBASE_ERR_RET_SUCCESS;
// }
