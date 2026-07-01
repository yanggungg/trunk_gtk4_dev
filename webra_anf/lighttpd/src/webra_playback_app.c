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
#if DVR_TYPE == NVR
  {"ipcamevent",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},    
#endif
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
       ipcamevent = 0 , tamperevent = 0;
  struct tm stTime, edTime;
  char buff[256];
  gint chmask[WEB_NUM_VIDEO_CH];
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
#if DVR_TYPE == NVR
  ipcamevent = websvr_get_int(field, "ipcamevent");
#endif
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
  struct tm stTime; 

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
  gint alarmvent, motionevent, recordevent, setupevent, smartevent, systemevent, vlossevent;

  char buff[256];
  gint chmask[WEB_NUM_VIDEO_CH];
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

  time_t ltime;                                                            
  struct tm st_buff;                                                       
  struct tm *st = &st_buff;    
  gint dst;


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

