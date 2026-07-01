#include "webra_fcgi.h"

////////////////////////////////////////////////////////////////////////////////
struct tm _web_get_current_time(gint dston)
{
  GTimeVal SearchTime;                                                                            
  struct tm stTime;

  g_get_current_time(&(SearchTime));                                       

  time_t ltime;                                                                                                        
  struct tm st;                                                
  memset(&st, 0x00, sizeof(struct tm) );

  ltime = (SearchTime.tv_sec);                                             
  localtime_r(&ltime, &st);    

  ltime = mktime(&st);

  websvr_get_localtime(&ltime, dston, &stTime);
  return stTime;
  //  return *websvr_get_localtime(&ltime, dston);    
}

struct tm _web_get_time(guint settime, gint dston)
{
  GTimeVal SearchTime;                                                                            
  struct tm stTime;

  SearchTime.tv_sec = settime;

  time_t ltime;                                                                                                        
  struct tm st;                                                
  memset(&st, 0x00, sizeof(struct tm) );

  ltime = (SearchTime.tv_sec);                                             
  localtime_r(&ltime, &st);    

  ltime = mktime(&st);

  websvr_get_localtime(&ltime, dston, &stTime);
  return stTime;
  //  return *websvr_get_localtime(&ltime, dston);    
}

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

/* 
   struct tm
   {
   int tm_sec; //0~59
   int tm_min; //0~59
   int tm_hour; //0~23
   int tm_mday; //1~31
   int tm_mon; //0=Jan~11=Dec
   int tm_year; //1970=0~2038=138
   int tm_wday; //0 Sun ~ 6 Sat
   int tm_yday; // 1st day:0 , 2nd day: 1...
   int tm_isdst; 
   }
   */
WEBSVR_FIELD websvr_set_search_searchbytime[] =
{
  {"year",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   1980, 2036, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"month",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 12, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"day",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 31, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"hour",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 24, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"minute",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 60, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"second",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 60, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"resolution",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 86400, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"count",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1000, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"split_channel",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0}, 
  {NULL,}
};

gint _websvr_set_search_searchbytime_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_SEARCHBYTIME_SET search;
  struct tm stTime; 
  if (websvr_make_header(packet, WEBSVR_FIELD_SET_SEARCH_SEARCHBYTIME, sizeof(WEBSVR_SEARCH_SEARCHBYTIME_SET) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset( &search, 0, sizeof(WEBSVR_SEARCH_SEARCHBYTIME_SET) );

  search.resolution = websvr_get_int(field, "resolution");
  search.count = websvr_get_int(field, "count");
  search.max_channel = WEB_NUM_VIDEO_CH;
  search.split_channel = websvr_get_int(field, "split_channel");

  search.channel_mask = T_CH_MASK;

  memset(&stTime, 0x00, sizeof(struct tm) );
  stTime.tm_year = websvr_get_int(field, "year") - 1900;
  stTime.tm_mon = websvr_get_int(field, "month");
  stTime.tm_mday = websvr_get_int(field, "day");
  stTime.tm_hour = websvr_get_int(field, "hour");
  stTime.tm_min = websvr_get_int(field, "minute");
  stTime.tm_sec = websvr_get_int(field, "second");

  search.time_beg = mktime(&stTime);

  memcpy(packet->data, &search, sizeof(WEBSVR_SEARCH_SEARCHBYTIME_SET));
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_search_searchbytime_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_SEARCHBYTIME_ELEM *timeline;
  guint tl_count, tl_size;
  guint dlen;
  gint i;
  unsigned char *buff;
  gint dst_status = 0;
  gint sTimeCnt = -1;

  gint year, month, day, hour, min, sec;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&dlen, &packet->packet_len, sizeof(gint) );

  tl_size = dlen - ( sizeof(WEBSVR_HEADER) + sizeof(gint) + sizeof(gint));

  tl_count = tl_size / sizeof(WEBSVR_SEARCH_SEARCHBYTIME_ELEM);

  timeline = g_malloc0( tl_size );
  g_return_val_if_fail( timeline !=NULL, WEBSVR_ERR_RET_INTERNAL);

  memcpy(&dst_status, packet->data, sizeof(dst_status) );
  memcpy(&sTimeCnt, packet->data + sizeof(dst_status) , sizeof(sTimeCnt) );
  memcpy(timeline, packet->data + sizeof(dst_status) + sizeof(sTimeCnt), tl_size );

  buff = g_malloc0( tl_size );
  if( buff == NULL)
  {
    g_free(timeline);
    g_return_val_if_fail( buff !=NULL, WEBSVR_ERR_RET_INTERNAL);
  }

  for( i = 0; i < tl_count; i++ )
  {
    timeline[i].RTRes += 0x30;
    buff[i] = timeline[i].RTRes;
  }

  year = websvr_get_int(field, "year"); 
  month = websvr_get_int(field, "month");
  day = websvr_get_int(field, "day");
  hour = websvr_get_int(field, "hour");
  min = websvr_get_int(field, "minute");
  sec = websvr_get_int(field, "second");

  websvr_print_field("dst_status", -1, "%d", dst_status);
  websvr_print_field("sTimeCnt", -1, "%d", sTimeCnt);
  websvr_print_field("RTRes", -1, "%s", buff);
  websvr_print_field("tl_count", -1, "%d", tl_count);
  websvr_print_field("year", -1, "%d", year);
  websvr_print_field("month", -1, "%d", month);
  websvr_print_field("day", -1, "%d", day);
  websvr_print_field("hour", -1, "%d", hour);
  websvr_print_field("min", -1, "%d", min);
  websvr_print_field("sec", -1, "%d", sec);

  g_free(timeline);
  g_free(buff);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_search_searchbytime_proc = {
  .field                =  websvr_set_search_searchbytime,
  .func_make              =  _websvr_set_search_searchbytime_make_proc,
  .func_output            =    _websvr_set_search_searchbytime_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
};

//////////////////////////////////////////////////////////////////////////////// 
WEBSVR_FIELD websvr_get_search_searchbytime[] =
{
  {"resolution",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 86400, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"count",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1000, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"split_channel",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"dst",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {NULL,}
};

gint _websvr_get_search_searchbytime_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_SEARCHBYTIME_SET search;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SEARCH_SEARCHBYTIME, sizeof(WEBSVR_SEARCH_SEARCHBYTIME_SET) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset( &search, 0, sizeof(WEBSVR_SEARCH_SEARCHBYTIME_SET) );

  search.resolution = websvr_get_int(field, "resolution");
  search.count = websvr_get_int(field, "count");
  search.max_channel = WEB_NUM_VIDEO_CH;
  search.split_channel = websvr_get_int(field, "split_channel");

  search.channel_mask = T_CH_MASK;

  memcpy(packet->data, &search, sizeof(WEBSVR_SEARCH_SEARCHBYTIME_SET));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_search_searchbytime_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_SEARCHBYTIME_ELEM *timeline;
  guint tl_count, tl_size;
  guint dlen;
  gint i;
  unsigned char *buff;
  gint dston;
  gint dst_status = 0;
  gint sTimeCnt = -1;
  struct tm curTime;
  gint year, month, day, hour, min, sec;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&dlen, &packet->packet_len, sizeof(gint) );

  tl_size = dlen - ( sizeof(WEBSVR_HEADER) + sizeof(gint) + sizeof(gint));

  tl_count = tl_size / sizeof(WEBSVR_SEARCH_SEARCHBYTIME_ELEM);

  timeline = g_malloc0( tl_size );
  g_return_val_if_fail( timeline !=NULL, WEBSVR_ERR_RET_INTERNAL);

  memcpy(&dst_status, packet->data, sizeof(dst_status) );
  memcpy(&sTimeCnt, packet->data + sizeof(dst_status) , sizeof(sTimeCnt) );
  memcpy(timeline, packet->data + sizeof(dst_status) + sizeof(sTimeCnt), tl_size );

  buff = g_malloc0( tl_size );
  if( buff == NULL)
  {
    g_free(timeline);
    g_return_val_if_fail( buff !=NULL, WEBSVR_ERR_RET_INTERNAL);
  }

  for( i = 0; i < tl_count; i++ )
  {
    timeline[i].RTRes += 0x30;
    buff[i] = timeline[i].RTRes;
  }

  dston = websvr_get_int(field, "dst");

  memset(&curTime, 0x00, sizeof(struct tm) );
  curTime = _web_get_current_time(dston);    
  curTime = _web_get_current_time(dston);    

  year = curTime.tm_year + 1900; 
  month = curTime.tm_mon;
  day = curTime.tm_mday;
  hour = curTime.tm_hour;
  min = curTime.tm_min;
  sec = curTime.tm_sec;

  websvr_print_field("dst_status", -1, "%d", dst_status);
  websvr_print_field("sTimeCnt", -1, "%d", sTimeCnt);
  websvr_print_field("RTRes", -1, "%s", buff);
  websvr_print_field("tl_count", -1, "%d", tl_count);
  websvr_print_field("year", -1, "%d", year);
  websvr_print_field("month", -1, "%d", month);
  websvr_print_field("day", -1, "%d", day);
  websvr_print_field("hour", -1, "%d", hour);
  websvr_print_field("min", -1, "%d", min);
  websvr_print_field("sec", -1, "%d", sec);

  g_free(timeline);
  g_free(buff);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_search_searchbytime_proc = {
  .field                =  websvr_get_search_searchbytime,
  .func_make              =  _websvr_get_search_searchbytime_make_proc,
  .func_output            =    _websvr_get_search_searchbytime_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_search_searchbyevent[] =
{
  {"dst",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {NULL,}
};

gint _websvr_get_search_searchbyevent_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{ 

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SEARCH_SEARCHBYEVENT, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_search_searchbyevent_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  struct tm curTime;
  time_t ttime;
  gint year, month, day, hour, min, sec;
  gint dst;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  dst = websvr_get_int(field, "dst");

  ttime = time(NULL);

  websvr_get_localtime(&ttime, dst, &curTime);
  //  curTime = *websvr_get_localtime(&ttime, dst);

  year = curTime.tm_year + 1900; 
  month = curTime.tm_mon;
  day = curTime.tm_mday;
  hour = curTime.tm_hour;
  min = curTime.tm_min;
  sec = curTime.tm_sec;

  websvr_print_field("year", -1, "%d", year);
  websvr_print_field("month", -1, "%d", month);
  websvr_print_field("day", -1, "%d", day);
  websvr_print_field("hour", -1, "%d", hour);
  websvr_print_field("min", -1, "%d", min);
  websvr_print_field("sec", -1, "%d", sec);

  return WEBSVR_ERR_RET_SUCCESS;
}


WEBSVR_PROC websvr_get_search_searchbyevent_proc = {
  .field                =  websvr_get_search_searchbyevent,
  .func_make              =  _websvr_get_search_searchbyevent_make_proc,
  .func_output            =    _websvr_get_search_searchbyevent_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_search_searchbyevent[] =
{
  {"alarmvent",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"motionevent",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"recordevent",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"setupevent",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"smartevent",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"systemevent",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"vlossevent",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"netevent",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
#if DVR_TYPE == DVR_TYPE_NVR
  {"ipcamevent",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"vaevent",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
#endif
  {"posevent",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
#if WEB_FEAT_USE_TAMPER
  {"tamperevent",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
#endif
  {"toyear",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   1980, 2036, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"tomonth",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 12, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"today",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 31, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"tohour",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 24, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"tominute",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 60, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"tosecond",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 60, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"fromyear",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   1980, 2036, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"frommonth",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 12, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"fromday",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 31, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"fromhour",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 24, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"fromminute",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 60, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"fromsecond",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 60, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"logsort",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"dst",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {NULL,}
};

gint _websvr_set_search_searchbyevent_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_SEARCHBYEVENT get_log;
  gint alarmvent, motionevent, recordevent, 
       setupevent, smartevent, systemevent, 
       vlossevent, netevent, 
       ipcamevent = 0 , tamperevent = 0, vaevent = 0,  posevent = 0;;
  struct tm stTime, edTime;
  unsigned long long chmask[WEB_NUM_VIDEO_CH];
  int ch; 
  gint dston;
  if (websvr_make_header(packet, WEBSVR_FIELD_SET_SEARCH_SEARCHBYEVENT, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset( &get_log, 0, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT) );
  memset( chmask, 0, sizeof(chmask) );
#if 0
  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "ch%d", ch);
    chmask[ch] = websvr_get_int(field, buff);
  }
#else
  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    chmask[ch] = 1;
  }
#endif
  alarmvent = websvr_get_int(field, "alarmvent");
  motionevent = websvr_get_int(field, "motionevent");
  recordevent = websvr_get_int(field, "recordevent");
  setupevent = websvr_get_int(field, "setupevent");
  smartevent = websvr_get_int(field, "smartevent");
  systemevent = websvr_get_int(field, "systemevent");
  vlossevent = websvr_get_int(field, "vlossevent");
  netevent = websvr_get_int(field, "netevent");
#if DVR_TYPE == DVR_TYPE_NVR
  ipcamevent = websvr_get_int(field, "ipcamevent");
  vaevent = websvr_get_int(field, "vaevent");
#endif
  posevent = websvr_get_int(field, "posevent");
#if WEB_FEAT_USE_TAMPER
  tamperevent = websvr_get_int(field, "tamperevent");
#endif


  memset(&stTime, 0x00, sizeof(struct tm) );
  memset(&edTime, 0x00, sizeof(struct tm) );

  stTime.tm_year = websvr_get_int(field, "fromyear") - 1900;
  stTime.tm_mon = websvr_get_int(field, "frommonth");
  stTime.tm_mday = websvr_get_int(field, "fromday");
  stTime.tm_hour = websvr_get_int(field, "fromhour");
  stTime.tm_min = websvr_get_int(field, "fromminute");
  stTime.tm_sec = websvr_get_int(field, "fromsecond");

  edTime.tm_year = websvr_get_int(field, "toyear") - 1900;
  edTime.tm_mon = websvr_get_int(field, "tomonth");
  edTime.tm_mday = websvr_get_int(field, "today");
  edTime.tm_hour = websvr_get_int(field, "tohour");
  edTime.tm_min = websvr_get_int(field, "tominute");
  edTime.tm_sec = websvr_get_int(field, "tosecond");

  dston = websvr_get_int(field, "dst");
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
  get_log.direction = websvr_get_int(field, "logsort");

  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    get_log.channel_mask |= chmask[ch] << ch;
  }

  get_log.mode = 0; 

  get_log.max_count = 100;

  if (alarmvent)
  {
    get_log.type_mask |= WEBSVR_LOG_ALARM;
  }

  if (motionevent)
  {
    get_log.type_mask |= WEBSVR_LOG_MOTION;
  }

  if (recordevent)
  {
    get_log.type_mask |= WEBSVR_LOG_RECORD;
  }

  if (setupevent)
  {
    get_log.type_mask |= WEBSVR_LOG_SETUP;
  }

  if (smartevent)
  {
    get_log.type_mask |= WEBSVR_LOG_SMART;
  }

  if (systemevent)
  {
    get_log.type_mask |= WEBSVR_LOG_SYSTEM;
  }

  if (vlossevent)
  {
    get_log.type_mask |= WEBSVR_LOG_VLOSS;
  }

  if (netevent)
  {
    get_log.type_mask |= WEBSVR_LOG_NETWORK;
  }

  if (ipcamevent)
  {
    get_log.type_mask |= WEBSVR_LOG_IPCAM;
  }

  if (tamperevent)
  {
    get_log.type_mask |= WEBSVR_LOG_TAMPER;
  }

  if (vaevent)
  {
    get_log.type_mask |= WEBSVR_LOG_VA;
  }
  if (posevent)
  {
    get_log.type_mask |= WEBSVR_LOG_POS;
  }

  memcpy(packet->data, &get_log, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_search_searchbyevent_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_SEARCHBYEVENT_LOG log;
  WEBSVR_LOG_DATA_OLD *log_data;
  gint dlen;
  gint data_size;
  int i;

  time_t ltime;                                                            
  //  struct tm st_buff;                                                       
  //  struct tm *st = &st_buff;    
  struct tm st;
  gint dston;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&log, 0, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT_LOG) );
  memcpy(&log, packet->data, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT_LOG) );

  dlen = packet->header.dlen;

  data_size = dlen - sizeof(WEBSVR_SEARCH_SEARCHBYEVENT_LOG);

  if (data_size < 0)
  {
    websvr_err_handler("%s data size error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  if (data_size == 0)
  {
    websvr_print_field("result_count", -1, "%d", log.header.result_count);
    return WEBSVR_ERR_RET_SUCCESS;
  }

  log_data = g_malloc0(data_size);

  if (log_data == NULL)
  {
    websvr_err_handler("%s log_data alloc error!", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(log_data, packet->data + sizeof(WEBSVR_SEARCH_SEARCHBYEVENT_LOG), data_size );

  websvr_print_field("result_count", -1, "%d", log.header.result_count);

  for (i = 0; i < log.header.result_count; i++)
  {
    log_data[i].text[sizeof(log_data[i].text)-1] = '\0';

    websvr_print_field("log%d", i, "%d!%d!%d!%lld!%10s", 
        log_data[i].type, 
        log_data[i].param1,
        log_data[i].param2,
        log_data[i].log_id, // FIXME log_id is uint64 
        log_data[i].text);

    ltime = (log_data[i].timestamp);                                             

    dston = log.dstTime.dston[i];
    websvr_get_localtime(&ltime, dston, &st);

    //    st = websvr_get_localtime(&ltime, dst);                                       

    websvr_print_field("date%d", i, "%d!%d!%d!%d!%d!%d", 
        st.tm_year+1900, 
        st.tm_mon, 
        st.tm_mday, 
        st.tm_hour, 
        st.tm_min, 
        st.tm_sec);

    websvr_print_field("isdst%d", i, "%d", log.dstTime.dston[i]);                 
  }

  g_free(log_data);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_search_searchbyevent_proc = {
  .field                =  websvr_set_search_searchbyevent,
  .func_make              =  _websvr_set_search_searchbyevent_make_proc,
  .func_output            =    _websvr_set_search_searchbyevent_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
}; 

//////////////////////////////////////////////////////////////////////////////// 


WEBSVR_FIELD websvr_search_timeline[] =
{
  {"start_time",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 0xffffffff, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"resolution",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 86400, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"count",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1000, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"split_channel",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0}, 
  {NULL,}
};

gint _websvr_search_timeline_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_SEARCHBYTIME_SET search;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_SEARCH_SEARCHBYTIME2, sizeof(WEBSVR_SEARCH_SEARCHBYTIME_SET) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset( &search, 0, sizeof(WEBSVR_SEARCH_SEARCHBYTIME_SET) );

  search.resolution = websvr_get_int(field, "resolution");
  search.count = websvr_get_int(field, "count");
  search.max_channel = WEB_NUM_VIDEO_CH;
  search.split_channel = websvr_get_int(field, "split_channel");
  search.channel_mask = T_CH_MASK;
  search.time_beg = websvr_get_int(field, "start_time");

  memcpy(packet->data, &search, sizeof(WEBSVR_SEARCH_SEARCHBYTIME_SET));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_search_timeline_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_SEARCHBYTIME_ELEM *timeline;
  guint tl_count, tl_size;
  guint dlen;
  gint i;
  unsigned char *buff;
  gint dst_status = 0;
  gint sTimeCnt = -1;

  gint year, month, day, hour, min, sec;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&dlen, &packet->packet_len, sizeof(gint) );

  tl_size = dlen - ( sizeof(WEBSVR_HEADER) + sizeof(gint) + sizeof(gint));

  tl_count = tl_size / sizeof(WEBSVR_SEARCH_SEARCHBYTIME_ELEM);

  timeline = g_malloc0( tl_size );
  g_return_val_if_fail( timeline !=NULL, WEBSVR_ERR_RET_INTERNAL);

  memcpy(&dst_status, packet->data, sizeof(dst_status) );
  memcpy(&sTimeCnt, packet->data + sizeof(dst_status) , sizeof(sTimeCnt) );
  memcpy(timeline, packet->data + sizeof(dst_status) + sizeof(sTimeCnt), tl_size );

  buff = g_malloc0( tl_size );
  if( buff == NULL)
  {
    g_free(timeline);
    g_return_val_if_fail( buff !=NULL, WEBSVR_ERR_RET_INTERNAL);
  }

  for( i = 0; i < tl_count; i++ )
  {
    timeline[i].RTRes += 0x30;
    buff[i] = timeline[i].RTRes;
  }

  websvr_print_field("RTRes", -1, "%s", buff);
  websvr_print_field("tl_count", -1, "%d", tl_count);


  g_free(timeline);
  g_free(buff);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_search_timeline_proc = {
  .field                =  websvr_search_timeline,
  .func_make              =  _websvr_search_timeline_make_proc,
  .func_output            =    _websvr_search_timeline_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
};


////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_search_eventlog[] =
{
  {"alarmvent",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"motionevent",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"recordevent",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"setupevent",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"smartevent",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"systemevent",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"vlossevent",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"vaevent",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"posevent",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  
  {"start_time",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 0xffffffff, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"start_time_msec",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1000, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"end_time",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 0xffffffff, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"end_time_msec",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1000, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  

  {"logsort",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {NULL,}
};

gint _websvr_search_eventlog_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_SEARCHBYEVENT get_log;
  gint alarmvent=0, motionevent=0, recordevent=0, setupevent=0, smartevent=0, systemevent=0, vlossevent=0, vaevent=0, posevent=0;

  unsigned long long chmask[WEB_NUM_VIDEO_CH];
  int ch; 

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_SEARCH_SEARCHBYEVENT2, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset( &get_log, 0, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT) );
  memset( chmask, 0, sizeof(chmask) );
#if 0
  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "ch%d", ch);
    chmask[ch] = websvr_get_int(field, buff);
  }
#else
  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    chmask[ch] = 1;
  }
#endif

  alarmvent = websvr_get_int(field, "alarmvent");
  motionevent = websvr_get_int(field, "motionevent");
  recordevent = websvr_get_int(field, "recordevent");
  setupevent = websvr_get_int(field, "setupevent");
  smartevent = websvr_get_int(field, "smartevent");
  systemevent = websvr_get_int(field, "systemevent");
  vlossevent = websvr_get_int(field, "vlossevent");
  //#if DVR_TYPE == DVR_TYPE_NVR
  vaevent = websvr_get_int(field, "vaevent");
  //#endif
  posevent = websvr_get_int(field, "posevent");
  get_log.start_time = websvr_get_int(field, "start_time");
  get_log.start_time_sub = websvr_get_int(field, "start_time_msec")/5;
  get_log.end_time = websvr_get_int(field, "end_time");
  get_log.end_time_sub = websvr_get_int(field, "end_time_msec")/5;

  get_log.direction = websvr_get_int(field, "logsort");

  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    get_log.channel_mask |= chmask[ch] << ch;
  }

  get_log.mode = 0; 
  get_log.max_count = 100;

  if (alarmvent)
  {
    get_log.type_mask |= WEBSVR_LOG_ALARM;
  }

  if (motionevent)
  {
    get_log.type_mask |= WEBSVR_LOG_MOTION;
  }

  if (recordevent)
  {
    get_log.type_mask |= WEBSVR_LOG_RECORD;
  }

  if (setupevent)
  {
    get_log.type_mask |= WEBSVR_LOG_SETUP;
  }

  if (smartevent)
  {
    get_log.type_mask |= WEBSVR_LOG_SMART;
  }

  if (systemevent)
  {
    get_log.type_mask |= WEBSVR_LOG_SYSTEM;
  }

  if (vlossevent)
  {
    get_log.type_mask |= WEBSVR_LOG_VLOSS;
  }

  if (vaevent)
  {
    get_log.type_mask |= WEBSVR_LOG_VA;
  }
  if (posevent)
  {
    get_log.type_mask |= WEBSVR_LOG_POS;
  }

  memcpy(packet->data, &get_log, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_search_eventlog_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_SEARCHBYEVENT_LOG log;
  WEBSVR_LOG_DATA_OLD *log_data = NULL;
  gint dlen;
  gint data_size;
  int i;

  
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&log, 0, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT_LOG) );
  memcpy(&log, packet->data, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT_LOG) );

  dlen = packet->header.dlen;

  data_size = dlen - sizeof(WEBSVR_SEARCH_SEARCHBYEVENT_LOG);

  if (data_size < 0)
  {
    websvr_err_handler("%s data size error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  if (data_size > 0)
  {
    log_data = g_malloc0(data_size);
    g_return_val_if_fail( log_data != NULL, WEBSVR_ERR_RET_INTERNAL);

    memset(log_data, 0x00, data_size);
    memcpy(log_data, packet->data + sizeof(WEBSVR_SEARCH_SEARCHBYEVENT_LOG), data_size );
  }

  websvr_print_field("result_count", -1, "%d", log.header.result_count);

  for (i = 0; i < log.header.result_count; i++)
  {
    log_data[i].text[sizeof(log_data[i].text)-1] = '\0';

    websvr_print_field("log%d", i, "%d.%d.%d.%s", 
        log_data[i].type, 
        log_data[i].param1,
        log_data[i].param2,                
        log_data[i].text);

    websvr_print_field("date%d", i, "%u.%03d",
        log_data[i].timestamp, 
        log_data[i].timestampl*5 );
  }

  if (log_data != NULL)
  {
    g_free(log_data);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_search_eventlog_proc = {
  .field                =  websvr_search_eventlog,
  .func_make              =  _websvr_search_eventlog_make_proc,
  .func_output            =    _websvr_search_eventlog_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
}; 

WEBSVR_FIELD websvr_get_search_searchbyevent_dst[] =
{
  {"ctime",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 0xffffffff, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {NULL,}
};

gint _websvr_get_search_searchbyevent_dst_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{ 
  guint gtime;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SEARCH_SEARCHBYEVENT_DST, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  gtime = websvr_get_int(field, "ctime");

  memcpy(packet->data, &gtime, sizeof(guint));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_search_searchbyevent_dst_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  guint dston;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&dston, packet->data, sizeof(guint) );

  websvr_print_field("ctime", -1, "%d", dston);

  return WEBSVR_ERR_RET_SUCCESS;
}


WEBSVR_PROC websvr_get_search_searchbyevent_dst_proc = {
  .field                =  websvr_get_search_searchbyevent_dst,
  .func_make              =  _websvr_get_search_searchbyevent_dst_make_proc,
  .func_output            =    _websvr_get_search_searchbyevent_dst_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
};

///////////////////////////////////////////////////////////////////////////////
#if DVR_TYPE == DVR_TYPE_NVR || WEB_MODEL_TYPE == UTM2G || WEB_MODEL_TYPE == ATM || WEB_MODEL_TYPE == ANF || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ATM4G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ANF4G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_UTM4G
WEBSVR_FIELD websvr_set_search_searchbytextsearch[] =
{
  {"toyear",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   1980, 2036, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"tomonth",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 12, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"today",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 31, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"tohour",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 24, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"tominute",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 60, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"tosecond",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 60, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"fromyear",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   1980, 2036, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"frommonth",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 12, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"fromday",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 31, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"fromhour",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 24, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"fromminute",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 60, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"fromsecond",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 60, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"match_case",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},   
  {"match_whole",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},   
  {"search",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"logsort",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"count",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1000, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"log_id",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 100000000, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"log_id_overflow",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 100000000, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  
  {"search_ch0",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch3",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
#if WEB_NUM_VIDEO_CH == 8
  {"search_ch4",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch5",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch6",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch7",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
#endif
#if WEB_NUM_VIDEO_CH == 16
  {"search_ch8",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch9",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch10",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch11",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch12",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch13",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch14",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch15",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
#endif
#if WEB_NUM_VIDEO_CH == 32
  {"search_ch16",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch17",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch18",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch19",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch20",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch21",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch22",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch23",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch24",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch25",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch26",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch27",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch28",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch29",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch30",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_ch31",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
#endif
  {"dst",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {NULL,}
};


gint _websvr_set_search_searchbytextsearch_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{ 
  WEBSVR_SEARCHBYTEXT search_text;

  gint ch;
  char buf[256];

  struct tm stTime, edTime;
  gint dston;

  if(websvr_make_header(packet, WEBSVR_FIELD_SET_SEARCH_TEXT, sizeof(search_text) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&search_text, 0, sizeof(search_text));

  memset(&stTime, 0x00, sizeof(struct tm) );
  memset(&edTime, 0x00, sizeof(struct tm) );

  stTime.tm_year = websvr_get_int(field, "fromyear") - 1900;
  stTime.tm_mon = websvr_get_int(field, "frommonth");
  stTime.tm_mday = websvr_get_int(field, "fromday");
  stTime.tm_hour = websvr_get_int(field, "fromhour");
  stTime.tm_min = websvr_get_int(field, "fromminute");
  stTime.tm_sec = websvr_get_int(field, "fromsecond");

  edTime.tm_year = websvr_get_int(field, "toyear") - 1900;
  edTime.tm_mon = websvr_get_int(field, "tomonth");
  edTime.tm_mday = websvr_get_int(field, "today");
  edTime.tm_hour = websvr_get_int(field, "tohour");
  edTime.tm_min = websvr_get_int(field, "tominute");
  edTime.tm_sec = websvr_get_int(field, "tosecond");

  dston = websvr_get_int(field, "dst");
  {
    search_text.start_time = mktime(&stTime);
    search_text.end_time = mktime(&edTime);

    if (dston == 1)
      {
        if (_web_datetime_is_dst(search_text.start_time))
          {
            search_text.start_time -= 3600;
          }
        if (_web_datetime_is_dst(search_text.end_time))
          {
            search_text.end_time -= 3600;
          }
      }

  }

  search_text.direction = websvr_get_int(field, "logsort");
  search_text.match_case = websvr_get_int(field, "match_case");
  search_text.match_whole = websvr_get_int(field, "match_whole");
  search_text.count = websvr_get_int(field, "count");
  search_text.log_id = websvr_get_int(field, "log_id");
  search_text.log_id_overflow = websvr_get_int(field, "log_id_overflow");

  for(ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "search_ch%d", ch);
    search_text.check_ch[ch] = websvr_get_int(field, buf);
  }

  memcpy(search_text.search_str, websvr_get_str(field, "search"), sizeof(search_text.search_str));

  memcpy(packet->data, &search_text, sizeof(search_text));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_search_searchbytextsearch_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

  WEBSVR_SEARCHBYTEXT_LOG log[24];

  guint data_size = 0;
  int log_count = 0;
  int i = 0;
  struct tm st;
  time_t ltime;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  data_size = sizeof(log);
  memset(&log, 0, data_size);
  memcpy(&log, packet->data, data_size);

  for(i = 0; i < 24; i++) {
    log[i].text[sizeof(log[i].text)-1] = '\0';

    //    log[i].timestamp /= 1000000000;

    ltime = log[i].timestamp;
    websvr_get_localtime(&ltime, 0, &st);

    websvr_print_field("date%d", i, "%d!%d!%d!%d!%d!%d", 
        st.tm_year+1900, 
        st.tm_mon, 
        st.tm_mday, 
        st.tm_hour, 
        st.tm_min, 
        st.tm_sec);

    websvr_print_field("timestamp", -1, "%ld", log[i].timestamp);
    websvr_print_field("ch%d", i, "%d", log[i].ch);
    websvr_print_field("log%d", i, "%s", log[i].text);

    if(st.tm_year > 75)
      log_count++;
  }

  websvr_print_field("log_id", -1, "%lld", log[log_count-1].log_id);
  websvr_print_field("log_id_overflow", -1, "%lld", log[log_count-1].log_id_overflow);
  websvr_print_field("log_count", -1, "%d", log_count);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_search_searchbytextsearch_proc = {
  .field                =  websvr_set_search_searchbytextsearch,
  .func_make              =  _websvr_set_search_searchbytextsearch_make_proc,
  .func_output            =    _websvr_set_search_searchbytextsearch_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
};
#endif
#if WEB_SUPPORT_AI == 1
WEBSVR_FIELD websvr_set_search_dva[] =
{
  {"count",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   1, 30, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
  {"search_keyword",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,   0, 256, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"ch_mask",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,   1, 64, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"end_time",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 0xffffffff, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"end_msec",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 999, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"start_time",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 0xffffffff, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"start_msec",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 999, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"logsort",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_logid",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_N_OPTIONAL,   0, 19, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_mode",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"type",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 2, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {NULL,}
};

gint _websvr_set_search_dva_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_SEARCHBYEVENT get_log;
  char buff[256];
  char chmask[WEB_NUM_VIDEO_CH + 1];
  int chSelect[WEB_NUM_VIDEO_CH + 1];
  gint dston;

  int ch;

  guint64 logid = 0;

   if (websvr_make_header(packet, WEBSVR_FIELD_SET_SEARCH_DVA, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT) + sizeof(guint64) ) != WEBSVR_ERR_RET_SUCCESS ) {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset( &get_log, 0, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT) );
  memset( chmask, 0, sizeof(chmask) );

  memcpy(chmask, websvr_get_str(field, "ch_mask"), sizeof(char) * WEB_NUM_VIDEO_CH);

  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++) {
    if(chmask[ch] == '1') {
      chSelect[ch] = 1;
    }
    else {
      chSelect[ch] = 0;
    }
  }

  get_log.start_time = websvr_get_int(field, "start_time");
  get_log.end_time = websvr_get_int(field, "end_time");

  get_log.start_time_sub = (char)(websvr_get_int(field, "start_msec")/5);
  get_log.end_time_sub = (char)(websvr_get_int(field, "end_msec")/5);

  if(websvr_get_int(field, "search_mode") == 0 && get_log.start_time <= 0) {
    return WEBSVR_ERR_RET_PARAMETER;
  }
  
  get_log.direction = websvr_get_int(field, "logsort");

  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    get_log.channel_mask |= chSelect[ch] << ch;
  }

  logid = g_ascii_strtoull(websvr_get_str(field, "search_logid"), NULL, 10);

  memcpy(get_log.param1mask, websvr_get_str(field, "search_keyword"), sizeof(get_log.param1mask));
  get_log.mode = websvr_get_int(field, "type");
  get_log.max_count = websvr_get_int(field, "count");;
  
  memcpy(packet->data, &get_log, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT));
  memcpy(packet->data + sizeof(WEBSVR_SEARCH_SEARCHBYEVENT), &logid, sizeof(guint64));
  
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_search_dva_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DVA_LOG_DATA_LIST log_list;
  WEBSVR_LOG_RESULT_VDA_HEADER result_header;

  guint data_size = 0;
  int i = 0, j = 0;
  struct tm st;
  time_t ltime;
  int type = 0 ;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&log_list, packet->data, sizeof(WEBSVR_DVA_LOG_DATA_LIST));
  memcpy(&result_header, packet->data + sizeof(WEBSVR_DVA_LOG_DATA_LIST), sizeof(WEBSVR_LOG_RESULT_VDA_HEADER));

  websvr_print_field("log_count", -1, "%d", log_list.count);
  websvr_print_field("next_logid", -1, "%lld", result_header.log_id_last);

  if(log_list.count <= 0) {
    return WEBSVR_ERR_RET_SUCCESS;
  }

  type = log_list.type;
  
  for(i = 0; i < log_list.count; i++) {
    ltime = log_list.log_data[i].timestamp;
    websvr_get_localtime(&ltime, 0, &st);

    websvr_print_field("date%d", i, "%d!%d!%d!%d!%d!%d", 
        st.tm_year+1900, 
        st.tm_mon, 
        st.tm_mday, 
        st.tm_hour, 
        st.tm_min, 
        st.tm_sec);

    websvr_print_field("log%d_ch", i, "%d", log_list.log_data[i].param1);
    websvr_print_field("log%d_time", i, "%ld", log_list.log_data[i].timestamp);
    websvr_print_field("log%d_msec", i, "%d", log_list.log_data[i].timestampl * 5);

    websvr_print_field("log%d_logid", i, "%lld", log_list.log_data[i].log_id);
    if(type == 0) {
      websvr_print_field("log%d_keyword", i, "%s", log_list.log_data[i].dva_log.intrusion_detection.name);
      websvr_print_field("log%d_confidence", i, "%f", log_list.log_data[i].dva_log.intrusion_detection.confidence);
      websvr_print_field("log%d_width", i, "%d", log_list.log_data[i].dva_log.intrusion_detection.bbox.width);
      websvr_print_field("log%d_height", i, "%d", log_list.log_data[i].dva_log.intrusion_detection.bbox.height);
      websvr_print_field("log%d_x1", i, "%f", log_list.log_data[i].dva_log.intrusion_detection.bbox.coords[0]);
      websvr_print_field("log%d_y1", i, "%f", log_list.log_data[i].dva_log.intrusion_detection.bbox.coords[1]);
      websvr_print_field("log%d_x2", i, "%f", log_list.log_data[i].dva_log.intrusion_detection.bbox.coords[2]);
      websvr_print_field("log%d_y2", i, "%f", log_list.log_data[i].dva_log.intrusion_detection.bbox.coords[3]);
    }
    else if(type == 1) {
      websvr_print_field("log%d_keyword", i, "%s", log_list.log_data[i].dva_log.illegal_parking.name);
      websvr_print_field("log%d_confidence", i, "%f", log_list.log_data[i].dva_log.illegal_parking.confidence);
      websvr_print_field("log%d_width", i, "%d", log_list.log_data[i].dva_log.illegal_parking.bbox.width);
      websvr_print_field("log%d_height", i, "%d", log_list.log_data[i].dva_log.illegal_parking.bbox.height);
      websvr_print_field("log%d_x1", i, "%f", log_list.log_data[i].dva_log.illegal_parking.bbox.coords[0]);
      websvr_print_field("log%d_y1", i, "%f", log_list.log_data[i].dva_log.illegal_parking.bbox.coords[1]);
      websvr_print_field("log%d_x2", i, "%f", log_list.log_data[i].dva_log.illegal_parking.bbox.coords[2]);
      websvr_print_field("log%d_y2", i, "%f", log_list.log_data[i].dva_log.illegal_parking.bbox.coords[3]);
    }
    else if(type == 2) {
      websvr_print_field("log%d_keyword", i, "%s", log_list.log_data[i].dva_log.lpr.name);
      websvr_print_field("log%d_confidence", i, "%f", log_list.log_data[i].dva_log.lpr.plate_number);
      websvr_print_field("log%d_width", i, "%d", log_list.log_data[i].dva_log.lpr.bbox.width);
      websvr_print_field("log%d_height", i, "%d", log_list.log_data[i].dva_log.lpr.bbox.height);
      websvr_print_field("log%d_x1", i, "%f", log_list.log_data[i].dva_log.lpr.bbox.coords[0]);
      websvr_print_field("log%d_y1", i, "%f", log_list.log_data[i].dva_log.lpr.bbox.coords[1]);
      websvr_print_field("log%d_x2", i, "%f", log_list.log_data[i].dva_log.lpr.bbox.coords[2]);
      websvr_print_field("log%d_y2", i, "%f", log_list.log_data[i].dva_log.lpr.bbox.coords[3]);
    }
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_search_dva_proc = {
  .field = websvr_set_search_dva,
  .func_make = _websvr_set_search_dva_make_proc,
  .func_output =   _websvr_set_search_dva_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};
#endif

WEBSVR_FIELD _websvr_get_search_event_va[] =
{
  {"ch_mask",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,   1, 64, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},

  {"search_type",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 7, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  
  {"search_keyword",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_N_OPTIONAL,   0, 256, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_topic",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_N_OPTIONAL,   0, 1024, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_topic_mask",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 0xffffffff, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_logid",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_N_OPTIONAL,   0, 256, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},

  {"start_time",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 0xffffffff, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"start_msec",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1000, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"end_time",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 0xffffffff, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"end_msec",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 1000, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  

  {"logsort",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},

  {"gender",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 2, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"group",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_N_OPTIONAL,   0, 1024, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},

  {"unassigned_grp",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"unregist_grp",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},

  {"match_case",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"match_whole",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {NULL,}
};

gint _websvr_get_search_event_va_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_EVENT_VA search_condition;

  char buff[256];
  char chmask[65];
  unsigned long long ch;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SEARCH_EVENT_VA, sizeof(WEBSVR_SEARCH_EVENT_VA) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset( &search_condition, 0x00, sizeof(WEBSVR_SEARCH_EVENT_VA) );
  memset( chmask, 0x00, sizeof(chmask) );

  snprintf(chmask, sizeof(chmask), "%s", websvr_get_str(field, "ch_mask"));
  snprintf(search_condition.search_keyword, sizeof(search_condition.search_keyword), "%s", websvr_get_str(field, "search_keyword"));
  snprintf(search_condition.search_topic, sizeof(search_condition.search_topic), "%s", websvr_get_str(field, "search_topic"));
  snprintf(search_condition.search_logid, sizeof(search_condition.search_logid), "%s", websvr_get_str(field, "search_logid"));
  // search_condition.search_logid = g_ascii_strtoull(websvr_get_str(field, "search_logid"), NULL, 10);

  search_condition.start_time = websvr_get_int(field, "start_time");
  search_condition.start_time_sub = websvr_get_int(field, "start_msec")/5;
  search_condition.end_time = websvr_get_int(field, "end_time");
  search_condition.end_time_sub = websvr_get_int(field, "end_msec")/5;

  search_condition.direction = websvr_get_int(field, "logsort");

  search_condition.search_type = websvr_get_int(field, "search_type");
  search_condition.search_topic_mask = websvr_get_int(field, "search_topic_mask");
  search_condition.gender = websvr_get_int(field, "gender");
  snprintf(search_condition.group, sizeof(search_condition.group), "%s", websvr_get_str(field, "group"));

  search_condition.unassigned_group = websvr_get_int(field, "unassigned_grp");
  search_condition.unregist_group = websvr_get_int(field, "unregist_grp");

  search_condition.match_case = websvr_get_int(field, "match_case");
  search_condition.match_whole = websvr_get_int(field, "match_whole");

  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    if(chmask[ch] == '1') {
      search_condition.channel_mask |= (1ULL << ch);
    }
  }

  websvr_err_handler("channel_mask:%s -> %llu", chmask, search_condition.channel_mask);

  search_condition.mode = 0; 
  search_condition.max_count = 30;

  memcpy(packet->data, &search_condition, sizeof(WEBSVR_SEARCH_EVENT_VA));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_search_event_va_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_EVENT_VA_RESULT event_va_result;

  gint data_size;
  gchar buffer_for_print[256];
  int index_for_loop;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&event_va_result, 0x00, sizeof(WEBSVR_SEARCH_EVENT_VA_RESULT));
  memcpy(&event_va_result, packet->data, sizeof(WEBSVR_SEARCH_EVENT_VA_RESULT));
  
  data_size = sizeof(WEBSVR_SEARCH_EVENT_VA_RESULT);
  
  if (data_size < 0) {
    websvr_err_handler("%s data size error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  websvr_print_field("log_count", -1, "%d", event_va_result.log_count);
  websvr_print_field("next_logid", -1, "%s", event_va_result.next_logid);

  for(index_for_loop=0; index_for_loop<event_va_result.log_count; index_for_loop++) {
    websvr_print_field("log%d_ch", index_for_loop, "%d", event_va_result.log_ch[index_for_loop]);
    websvr_print_field("log%d_id", index_for_loop, "%s", event_va_result.logid[index_for_loop]);

    memset(buffer_for_print, 0x00, sizeof(buffer_for_print));
    snprintf(buffer_for_print, sizeof(buffer_for_print), "encode_data%d", index_for_loop);
    websvr_print_field(buffer_for_print, -1, "%s", event_va_result.encode_data[index_for_loop]);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_search_event_ai_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_EVENT_VA search_condition;

  char buff[256];
  char chmask[65];
  unsigned long long ch;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SEARCH_EVENT_AI, sizeof(WEBSVR_SEARCH_EVENT_VA) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset( &search_condition, 0x00, sizeof(WEBSVR_SEARCH_EVENT_VA) );
  memset( chmask, 0x00, sizeof(chmask) );

  snprintf(chmask, sizeof(chmask), "%s", websvr_get_str(field, "ch_mask"));
  snprintf(search_condition.search_keyword, sizeof(search_condition.search_keyword), "%s", websvr_get_str(field, "search_keyword"));
  snprintf(search_condition.search_topic, sizeof(search_condition.search_topic), "%s", websvr_get_str(field, "search_topic"));
  snprintf(search_condition.search_logid, sizeof(search_condition.search_logid), "%s", websvr_get_str(field, "search_logid"));
  // search_condition.search_logid = g_ascii_strtoull(websvr_get_str(field, "search_logid"), NULL, 10);

  search_condition.start_time = websvr_get_int(field, "start_time");
  search_condition.start_time_sub = websvr_get_int(field, "start_msec")/5;
  search_condition.end_time = websvr_get_int(field, "end_time");
  search_condition.end_time_sub = websvr_get_int(field, "end_msec")/5;

  search_condition.direction = websvr_get_int(field, "logsort");

  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    if(chmask[ch] == '1') {
      search_condition.channel_mask |= (1ULL << ch);
    }
  }

  websvr_err_handler("channel_mask:%s -> %llu", chmask, search_condition.channel_mask);

  search_condition.mode = 0; 
  search_condition.max_count = 30;

  memcpy(packet->data, &search_condition, sizeof(WEBSVR_SEARCH_EVENT_VA));

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_search_event_va_proc = {
  .field                =  _websvr_get_search_event_va,
  .func_make              =  _websvr_get_search_event_va_make_proc,
  .func_output            =    _websvr_get_search_event_va_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
}; 

WEBSVR_PROC websvr_get_search_event_ai_proc = {
  .field                =  _websvr_get_search_event_va,
  .func_make              =  _websvr_get_search_event_ai_make_proc,
  .func_output            =    _websvr_get_search_event_va_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
}; 

//--------------------------------------------------------------------------------------

WEBSVR_FIELD _websvr_get_search_ai_group[] = {
  {"req_type",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 2, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {NULL,}
};


gint _websvr_get_search_ai_group_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet) {

  int req_type = 0;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SEARCH_AI_GROUP, sizeof(int) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  req_type = websvr_get_int(field, "req_type");

  memcpy(packet->data, &req_type, sizeof(int));
  
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_search_ai_group_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet) {

  WEBSVR_SEARCH_AI_GROUP_LIST list;

  int i = 0;

  if(packet->data == NULL) {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&list, 0x00, sizeof(WEBSVR_SEARCH_AI_GROUP_LIST));
  memcpy(&list, packet->data, sizeof(WEBSVR_SEARCH_AI_GROUP_LIST));
  /* char fr_grp_list[1024]; */
  /* char lpr_grp_list[9][128]; */

  if(list.request_option == 0 || list.request_option == 1) {
    for(i = 0; i < WEB_NUM_VIDEO_CH; i++) {
      websvr_print_field("fr_group_list%d", i, "%s", list.fr_grp_list[i]);
    }
  }

  if(list.request_option == 0 || list.request_option == 2) {
    for(i = 0; i < 9; i++) {
      websvr_print_field("lpr_group_list%d", i, "%s", list.lpr_grp_list[i]);
    }
  }
  
  return WEBSVR_ERR_RET_SUCCESS;
}


WEBSVR_PROC websvr_get_search_ai_group_proc = {
  .field                =  _websvr_get_search_ai_group,
  .func_make              =  _websvr_get_search_ai_group_make_proc,
  .func_output            =    _websvr_get_search_ai_group_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
}; 


#if WEB_SUPPORT_AI == 1
WEBSVR_FIELD _websvr_get_search_searchbyai[] =
{
  {"ch_mask",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,   1, 64, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_logid",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_N_OPTIONAL,   0, 256, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"start_time",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 0xffffffff, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"end_time",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 0xffffffff, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},  
  {"logsort",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},

  {"search_keyword",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_N_OPTIONAL,   0, 256, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"search_type",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_N_OPTIONAL,   0, 1024, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"filter_type",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_N_OPTIONAL,   0, 1024, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},

  {NULL,}
};

gint _websvr_get_search_searchbyai_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_EVENT_VA search_condition;

  char buff[256];
  char chmask[65];
  unsigned long long ch;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SEARCH_EVENT_AI2, sizeof(WEBSVR_SEARCH_EVENT_VA) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset( &search_condition, 0x00, sizeof(WEBSVR_SEARCH_EVENT_VA) );
  memset( chmask, 0x00, sizeof(chmask) );

  snprintf(chmask, sizeof(chmask), "%s", websvr_get_str(field, "ch_mask"));
  snprintf(search_condition.search_logid, sizeof(search_condition.search_logid), "%s", websvr_get_str(field, "search_logid"));
  search_condition.start_time = websvr_get_int(field, "start_time");
  search_condition.start_time_sub = 0;
  search_condition.end_time = websvr_get_int(field, "end_time");
  search_condition.end_time_sub = 0;
  search_condition.direction = websvr_get_int(field, "logsort");
  
  snprintf(search_condition.search_keyword, sizeof(search_condition.search_keyword), "%s", websvr_get_str(field, "search_keyword"));
  snprintf(search_condition.search_topic, sizeof(search_condition.search_topic), "%s", websvr_get_str(field, "search_type"));
  snprintf(search_condition.filter_type, sizeof(search_condition.search_topic), "%s", websvr_get_str(field, "filter_type"));  
  
  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    if(chmask[ch] == '1') {
      search_condition.channel_mask |= (1ULL << ch);
    }
  }

  websvr_err_handler("channel_mask:%s -> %d", chmask, search_condition.channel_mask);

  search_condition.mode = 0; 
  search_condition.max_count = 30;

  memcpy(packet->data, &search_condition, sizeof(WEBSVR_SEARCH_EVENT_VA));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_search_searchbyai_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_EVENT_VA_RESULT ai_result;

  gint data_size;
  gchar buffer_for_print[256];
  int index_for_loop;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&ai_result, 0x00, sizeof(WEBSVR_SEARCH_EVENT_VA_RESULT));
  memcpy(&ai_result, packet->data, sizeof(WEBSVR_SEARCH_EVENT_VA_RESULT));
  
  data_size = sizeof(WEBSVR_SEARCH_EVENT_VA_RESULT);
  if (data_size < 0) {
    websvr_err_handler("%s data size error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  websvr_print_field("log_count", -1, "%d", ai_result.log_count);
  websvr_print_field("next_logid", -1, "%s", ai_result.next_logid);

  for(index_for_loop=0; index_for_loop<ai_result.log_count; index_for_loop++) {
    websvr_print_field("log%d_ch", index_for_loop, "%d", ai_result.log_ch[index_for_loop]);
    websvr_print_field("log%d_id", index_for_loop, "%s", ai_result.logid[index_for_loop]);
    websvr_print_field("encode_data%d", index_for_loop, "%s", ai_result.encode_data[index_for_loop]);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_search_searchbyai_proc = {
  .field                =  _websvr_get_search_searchbyai,
  .func_make              =  _websvr_get_search_searchbyai_make_proc,
  .func_output            =    _websvr_get_search_searchbyai_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
}; 

WEBSVR_FIELD _websvr_get_search_ai[] =
{
  {"ch_mask", WEBSVR_CHK_POST, WEBSVR_CHK_STR,        WEBSVR_CHK_N_OPTIONAL,   1, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"start_time", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,    WEBSVR_CHK_N_OPTIONAL,   0, 0xffffffff, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"end_time", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,      WEBSVR_CHK_N_OPTIONAL,   0, 0xffffffff, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"caption_list", WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_N_OPTIONAL,   0, 512, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,}, 0},
  {"direction" , WEBSVR_CHK_POST, WEBSVR_CHK_UINT,    WEBSVR_CHK_N_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"log_id", WEBSVR_CHK_POST, WEBSVR_CHK_STR,         WEBSVR_CHK_N_OPTIONAL,   0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,}, 0},
  {"request_count", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,   0, 30, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,}, 0},
  {"keyword", WEBSVR_CHK_POST, WEBSVR_CHK_STR,        WEBSVR_CHK_N_OPTIONAL,   0, 512, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,}, 0},
  {"operation0", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,    WEBSVR_CHK_N_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,}, 0},
  {"operation1", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,    WEBSVR_CHK_N_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,}, 0},
  {"match_case", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,    WEBSVR_CHK_N_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,}, 0},
  {"match_whole", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,}, 0},
  {NULL,}
};

gint _websvr_get_search_ai_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_GENERIC_AI search_condition;

  char buff[256];
  char chmask[65];
  unsigned long long ch;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SEARCH_AI, sizeof(WEBSVR_SEARCH_GENERIC_AI) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset( &search_condition, 0x00, sizeof(WEBSVR_SEARCH_GENERIC_AI) );
  memset( chmask, 0x00, sizeof(chmask) );

  snprintf(search_condition.ch_mask, sizeof(search_condition.ch_mask), "%s", websvr_get_str(field, "ch_mask"));
  search_condition.start_time = websvr_get_int(field, "start_time");
  search_condition.end_time = websvr_get_int(field, "end_time");
  snprintf(search_condition.caption_list, sizeof(search_condition.caption_list), "%s", websvr_get_str(field, "caption_list"));
  search_condition.direction = websvr_get_int(field, "direction");
  snprintf(search_condition.log_id, sizeof(search_condition.log_id), "%s", websvr_get_str(field, "log_id"));
  search_condition.request_count = websvr_get_int(field, "request_count");
  
  snprintf(search_condition.keyword, sizeof(search_condition.keyword), "%s", websvr_get_str(field, "keyword"));
  search_condition.operation0 = websvr_get_int(field, "operation0");
  search_condition.operation1 = websvr_get_int(field, "operation1");
  search_condition.match_case = websvr_get_int(field, "match_case");
  search_condition.match_whole = websvr_get_int(field, "match_whole");

  memcpy(packet->data, &search_condition, sizeof(WEBSVR_SEARCH_GENERIC_AI));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_search_ai_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_GENERIC_AI_RESULT ai_result;

  gint data_size;
  gchar buffer_for_print[256];
  int index_for_loop, i;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&ai_result, 0x00, sizeof(WEBSVR_SEARCH_GENERIC_AI_RESULT));
  memcpy(&ai_result, packet->data, sizeof(WEBSVR_SEARCH_GENERIC_AI_RESULT));
  
  data_size = sizeof(WEBSVR_SEARCH_GENERIC_AI_RESULT);
  if (data_size < 0) {
    websvr_err_handler("%s data size error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  websvr_print_field("count", -1, "%d", ai_result.count);
  websvr_print_field("last_log_id", -1, "%s", ai_result.last_log_id);

  for(index_for_loop=0; index_for_loop<ai_result.count; index_for_loop++) {
    websvr_print_field("ch%d", index_for_loop, "%d", ai_result.ch[index_for_loop]);
    websvr_print_field("log_id%d", index_for_loop, "%s", ai_result.log_id[index_for_loop]);
    websvr_print_field("timestamp%d", index_for_loop, "%s", ai_result.timestamp[index_for_loop]);
    websvr_print_field("caption%d", index_for_loop, "%s", ai_result.caption[index_for_loop]);
    websvr_print_field("title%d", index_for_loop, "%s", ai_result.title[index_for_loop]);
    websvr_print_field("description%d", index_for_loop, "%s", ai_result.description[index_for_loop]);
    for(i = 0; i < 2; i++) {
      snprintf(buffer_for_print, sizeof(buffer_for_print), "event_area%d_x%d", index_for_loop, i);
      websvr_print_field(buffer_for_print, -1, "%f", ai_result.event_area[index_for_loop][i].x);
      snprintf(buffer_for_print, sizeof(buffer_for_print), "event_area%d_y%d", index_for_loop, i);
      websvr_print_field(buffer_for_print, -1, "%f", ai_result.event_area[index_for_loop][i].y);
    }
    // websvr_print_field("encode_data%d", index_for_loop, "%s", ai_result.encode_data[index_for_loop]);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_search_ai_proc = {
  .field                =  _websvr_get_search_ai,
  .func_make              =  _websvr_get_search_ai_make_proc,
  .func_output            =    _websvr_get_search_ai_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
}; 
#endif