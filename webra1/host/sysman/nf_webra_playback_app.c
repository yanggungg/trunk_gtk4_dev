#define _GNU_SOURCE

#include <sys/errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "nf_common.h"
#include "nf_network.h"
#include "nf_ptz.h"
#include "nf_api_cam.h"
#include "nf_api_disk.h"
#include "nf_util_netif.h"
#include "nf_api_eventlog.h"
#include "nf_api_play.h"
#include "nf_ptz.h"
#include "nf_webra_playback_app.h"
#include "ivca_def.h"
#include "nf_api_pos_eventlog.h"
#include "nf_logevtdef.h"
#include "nf_api_dva_eventlog.h"
#include "nf_ipcam_sql_utils.h"
#include <itx_ai_def.h>
#if WEB_SUPPORT_AI == 1
#include "dvatext.h"
#endif

/*************************************************************************************
 * DST Time
 * ***********************************************************************************/
#define	DST_NORMAL_DAY	(0)
#define	DST_DST_DAY		(1)
#define	DST_START_DAY	(2)
#define	DST_END_DAY		(3)

#define DST_START_DAY_PLUS_TIME	(2)
#define DST_END_DAY_PLUS_TIME	(0)
/*
   struct tm
   {
   int tm_sec; //ÃÊ 0ÃÊ(0)~59ÃÊ(59)
   int tm_min; //ºÐ 0ºÐ(0)~59ºÐ(59)
   int tm_hour; //½Ã 0½Ã(0)~23½Ã(23)
   int tm_mday; //ÀÏ 1ÀÏ(1)~31ÀÏ(31)
   int tm_mon; //¿ù 1¿ù(0)~12¿ù(11)
   int tm_year; //³â 1970³â(0)~2038³â(138)
   int tm_wday; //¿äÀÏ ÀÏ(0) ¿ù(1) È­(2) ¼ö(3) ¸ñ(4) ±Ý(5) Åä(6)
   int tm_yday; //1³âÀÇ °æ°ú ÀÏ ¼ö 1¿ù 1ÀÏÀº 0, 2ÀÏÀº 1,...
   int tm_isdst; //½á¸ÓÅ¸ÀÓÀÌ Àû¿ëµÇ¸é 0ÀÌ ¾Æ´Ñ °ª, ±× ¹Û¿¡´Â 0
   }

*/

// #define __DEBUG_SEARCH

static void webraprvStTimeSubtractHMS(struct tm *stTime, gint hour, gint min, gint sec)
{
  gint day=0;

  if(stTime == NULL)	return;

  if(sec)
  {
    if(stTime->tm_sec >= sec)
      stTime->tm_sec -= sec;
    else
    {
      stTime->tm_sec -= (sec-60);
      min++;
    }
  }

  if(min)
  {
    if(stTime->tm_min >= min)
      stTime->tm_min -= min;
    else
    {
      stTime->tm_min -= (min-60);
      hour++;
    }
  }

  if(hour)
  {
    if(stTime->tm_hour >= hour)
      stTime->tm_hour -= hour;
    else
    {
      stTime->tm_hour -= (hour-24);
      day++;
    }
  }

  if(day)
  {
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

gint webra_isdst()
{
  guint ret = 0;
  GValue ret_value = {0,};


  if(nf_sysdb_get_key0("sys.date.daylight", &ret_value, NULL))
  {
    ret = g_value_get_boolean(&ret_value);
    g_value_unset(&ret_value);
  }
  else
  {
    ret = -1;
  }

  return ret;
}
/*
   struct tm *WEBLOCALTIME_R(time_t *ttime)
   {
   struct tm stTime;

   memset(&stTime, 0x00, sizeof(stTime));
   localtime_r(ttime, &stTime);
   return &stTime;
   }
   */

static void WEBLOCALTIME(const time_t *ttime, struct tm *stTime)
{
  gint db_isdst;

  if(ttime == NULL || stTime == NULL) 
  {
    g_warning("%s argument is NULL", __FUNCTION__);
    return;
  }

  localtime_r(ttime, stTime);
  //	stTime = *WEBLOCALTIME_R(ttime);

  if(stTime->tm_isdst)
  {
    struct tm stTime_temp;
    time_t ttime_temp = 0;
    time_t real_time = 0;

    db_isdst = webra_isdst();

    if(!db_isdst)
    {
      time_t time_gab=0;
      gint hour=0, min=0, sec=0, temp=0;

      ttime_temp = *ttime;
      stTime_temp = *stTime;

      stTime_temp.tm_isdst = 0;

      real_time = mktime(&stTime_temp);

      time_gab = real_time - ttime_temp;

      hour = time_gab / 3600;
      temp = time_gab % 3600;

      if(temp)
      {
        min = temp / 60;
        temp %= 60;

        sec = temp;
      }

      webraprvStTimeSubtractHMS(stTime, hour, min, sec);
      stTime->tm_isdst = 0;
    }
  }
}

gint _webra_check_DST_day(GTimeVal tv)
{
  gint ret = DST_NORMAL_DAY;

  time_t ttime;
  struct tm stTime;
  struct tm stPrev;

  gint cnt = 0;
  gint i;

  ttime = tv.tv_sec;
  WEBLOCALTIME(&ttime, &stTime);
  //	stTime = *WEBLOCALTIME(&ttime);

  i = stTime.tm_hour;

  cnt = 0;
  stPrev = stTime;
  ttime -= ((i+1)*3600);

  while(1)
  {
    WEBLOCALTIME(&ttime, &stTime);
    //		stTime = *WEBLOCALTIME(&ttime);

    if(stPrev.tm_mday == stTime.tm_mday)
    {
      break;
    }

    ttime += 3600;
  }

  {
    gint tmp_cnt = 0;
    time_t tmp_ttime;
    struct tm tmp_stTime;
    tmp_ttime = ttime;

    while ( tmp_cnt < 3600 )
    {
      tmp_ttime += 60;
      tmp_cnt += 60;
      WEBLOCALTIME(&tmp_ttime, &tmp_stTime);
      //			tmp_stTime = *WEBLOCALTIME(&tmp_ttime);

      if(stPrev.tm_mday != tmp_stTime.tm_mday)
      {
        break;
      }
    }

    if ( tmp_cnt < 3600)
    {
      ttime += 3600;
    }
  }			

  while(1)
  {
    WEBLOCALTIME(&ttime, &stTime);
    //		stTime = *WEBLOCALTIME(&ttime);

    if(stPrev.tm_mday == stTime.tm_mday)
    {
      cnt++;
    }
    else
    {
      break;
    }

    ttime += 3600;
  }

  if(cnt == 24)
  {
    if(stPrev.tm_isdst == 0)		
    {
      ret = DST_NORMAL_DAY;
    }
    else if(stPrev.tm_isdst == 1)	
    {
      gint tmp_cnt = 0;

      while ( tmp_cnt < 3600 )
      {
        ttime += 60;
        tmp_cnt += 60;
        WEBLOCALTIME(&ttime, &stTime);
        //				stTime = *WEBLOCALTIME(&ttime);

        if(stPrev.tm_mday == stTime.tm_mday)
        {
          break;
        }
      }

      if ( tmp_cnt < 3600)
      {
        ret = DST_END_DAY;	
      }
      else
      {
        ret = DST_DST_DAY;
      }
    }
    else
    {
      ret = -1;
    }
  }
  else if(cnt < 24)	
  {
    ret = DST_START_DAY;
  }
  else if(cnt > 24)	
  {
    ret = DST_END_DAY;
  }
  else	
  {
    ret = -1;
  }

  return ret;
}

gint _webra_get_start_time(GTimeVal *tv)
{
  GTimeVal tv_temp;
  struct tm stTime1;
  gint dst_day;

  tv->tv_usec = 0;

  memset(&tv_temp, 0, sizeof(GTimeVal));
  memset(&stTime1, 0, sizeof(struct tm));

  tv_temp = *tv;
  WEBLOCALTIME(&tv_temp.tv_sec, &stTime1);
  //	stTime1 = *WEBLOCALTIME(&(tv_temp.tv_sec));

  dst_day = _webra_check_DST_day(tv_temp); 

  switch(dst_day)
  {
    case DST_START_DAY:
    case DST_END_DAY:
      if(!(stTime1.tm_isdst))
        tv_temp.tv_sec -=  3600;
      break;
    default:
      break;
  }

  tv_temp.tv_sec -= (stTime1.tm_hour*3600);
  tv_temp.tv_sec -= (stTime1.tm_min)*60;
  tv_temp.tv_sec -= stTime1.tm_sec;

  *tv = tv_temp;

  return dst_day;
}

gint check_DST_time(GTimeVal tv, gint dst_status)
{
  time_t ttime;
  struct tm stTime;
  struct tm stPrev;
  gint i;
  gint prvtime = 0;
  static gint cnt = 0;
  static time_t prv_tv = 0;
  gint plushour = 0;

  if ( (dst_status == DST_NORMAL_DAY) || (dst_status == DST_DST_DAY) )
  {
    cnt = -1;
    return cnt;
  }

  memset(&stTime, 0x00, sizeof(struct tm));
  memset(&stPrev, 0x00, sizeof(struct tm));
  /*        
            if ( (prv_tv == tv.tv_sec) )
            {
            return cnt;
            }
            */
  ttime = prv_tv = tv.tv_sec;
  // ÇöÀç ½Ã°£Àº ÇÏ·çÀÇ ½ÃÀÛ ½Ã°£. ½ÃÀÛ³¯ÀÏ °æ¿ì 0½Ã , ¸¶Áö¸· ³¯ÀÏ °æ¿ì 23½Ã 
  //stPrev = stTime = *localtime(&ttime);
  stPrev = stTime = *localtime_r(&ttime, &stTime);

  cnt = 0;

  if ( dst_status == DST_END_DAY )
  {
    plushour = DST_END_DAY_PLUS_TIME;	// ¸¶Áö¸· ³¯Àº ÇÑ½Ã°£ Àü°ú ÈÄ°¡ °°´Ù. 
    // ½ÃÀÛ ½Ã°£ ÀÌ¶ó¸é + 2   ¸¶Áö¸· ½Ã°£ ÀÌ¶ó¸é + 0 23½ÃºÎÅÍ ½ÃÀÛ 
    time_t tmptime;
    tmptime = ttime - 3600;
    //stPrev = *localtime(&tmptime);
    stPrev = *localtime_r(&tmptime, &stPrev);
    prvtime = stPrev.tm_hour + plushour;		

    while(1)
    {
      if ( cnt > 25*60 )
      {
        return -1;
      }

      if( prvtime == stTime.tm_hour)
      {
        // g_message("%s success! prvtime[%d] stPrev.tm_hour[%d] stTime.tm_hour[%d] cnt[%d]", __FUNCTION__, prvtime, stPrev.tm_hour, stTime.tm_hour, cnt);
        return cnt;
      }
      else
      {
        //g_message("%s fail! prvtime[%d] stPrev.tm_hour[%d] stTime.tm_hour[%d]", __FUNCTION__, prvtime, stPrev.tm_hour, stTime.tm_hour);

        ++cnt;
        //ÇöÀç ½Ã°£¿¡ 1ºÐÀ» ´õÇØº»´Ù. 
        ttime += 60;
        //stTime = *localtime(&ttime);
        stTime = *localtime_r(&ttime, &stTime);

        if ( !(cnt % 60) )
        {
          time_t tmptime;
          tmptime = ttime - 3600;
          //stPrev = *localtime(&tmptime);
          stPrev = *localtime_r(&tmptime, &stPrev);
          prvtime = stPrev.tm_hour + plushour;
        }
      }
    }	    
  }
  else if ( dst_status == DST_START_DAY )
  {
    plushour = DST_START_DAY_PLUS_TIME;  // ½ÃÀÛ ³¯Àº ÇÑ½Ã°£ Àü°ú ÇÑ½Ã°£ ÈÄ°¡ 2½Ã°£ Â÷ÀÌ°¡ ³­´Ù. 
    ttime += 3600;
    // ½ÃÀÛ ½Ã°£ ÀÌ¶ó¸é + 2   ¸¶Áö¸· ½Ã°£ ÀÌ¶ó¸é + 0 23½ÃºÎÅÍ ½ÃÀÛ 
    prvtime = stPrev.tm_hour + plushour - 24;		

    //stTime = *localtime(&ttime);
    stTime = *localtime_r(&ttime, &stTime);

    while(1)
    {
      if ( cnt > 25*60 )
      {
        return -1;
      }

      if( prvtime == stTime.tm_hour)
      {
        //g_message("%s success! prvtime[%d] stPrev.tm_hour[%d] stTime.tm_hour[%d] cnt[%d]", __FUNCTION__, prvtime, stPrev.tm_hour, stTime.tm_hour, cnt);
        return cnt;
      }
      else
      {
        //g_message("%s fail! prvtime[%d] stPrev.tm_hour[%d] stTime.tm_hour[%d]", __FUNCTION__, prvtime, stPrev.tm_hour, stTime.tm_hour);

        ++cnt;
        //ÇöÀç ½Ã°£¿¡ 1ºÐÀ» ´õÇØº»´Ù. 
        ttime += 60;
        //stTime = *localtime(&ttime);
        stTime = *localtime_r(&ttime, &stTime);

        if ( !(cnt % 60) )
        {
          time_t tmptime;
          tmptime = ttime - 3600;
          //stPrev = *localtime(&tmptime);
          stPrev = *localtime_r(&tmptime, &stPrev);
          prvtime = stPrev.tm_hour + plushour;
        }
      }
    }
  }
  else 
  {
    return -1;
  }

  return cnt;
}

static gboolean _web_datetime_is_dst( time_t tick)
{
  struct tm cur_cal_time;
  memset(&cur_cal_time, 0x00, sizeof(struct tm) );

  localtime_r(&tick, &cur_cal_time);

  if( cur_cal_time.tm_isdst  )
    return TRUE;
  else
    return FALSE;
}

static int _compare_str_in_list(char *keyword, char* keyword_list) {
  gchar **split_arr = NULL;
  gint split_count = 0;

  int i = 0;

  int compare_result = -1;

  if(keyword == NULL || keyword_list == NULL) {
    return 1;
  }

  if(strlen(keyword) == 0 || strlen(keyword_list) == 0) {
    return 1;
  }

  split_arr = g_strsplit(keyword_list, ",", -1);
  split_count = g_strv_length(split_arr);

  if(split_count == 0) {
    if(split_arr != NULL) {
      g_strfreev(split_arr);
    }
    return 1;
  }

  for(i = 0; i < split_count; i++) {
    int tmp_result = strncmp(split_arr[i], keyword, sizeof(split_arr[i]));
    //    g_message("[hw]left[%d]:%d / right[%d]:%s", i, tmp_result, i, split_arr[i]);
    if(tmp_result == 0) {
      if(split_arr != NULL) {
        g_strfreev(split_arr);
      }
      return 1;
    }
    else if(tmp_result > 0) {
      compare_result = 2;
    }
  }

  if(compare_result == 2) {
    if(split_arr != NULL) {
      g_strfreev(split_arr);
    }
    return 2;
  }

  if(split_arr != NULL) {
    g_strfreev(split_arr);
  }
  return 0;
}

static int _compare_strong_str(char *keyword, char* keyword_list) {
  gchar **split_arr = NULL;
  gint split_count = 0;

  gchar **split_list_arr = NULL;
  gint split_list_count = 0;

  int i = 0, j = 0;

  if(keyword == NULL || keyword_list == NULL) {
    return 0;
  }

  if(strlen(keyword) == 0 || strlen(keyword_list) == 0) {
    return 0;
  }

  split_arr = g_strsplit(keyword, ",", -1);
  split_count = g_strv_length(split_arr);

  split_list_arr = g_strsplit(keyword_list, ",", -1);
  split_list_count = g_strv_length(split_list_arr);

  for(i = 0; i < split_count; i++) {
    for(j = 0; j < split_list_count; j++) {

      int tmp = strcmp(split_arr[i], split_list_arr[j]);
      if(tmp == 0) {
        return 1;
      }
    }
  }

  return 0;
}

static int _compare_contains_str(char *keyword, char* str_list) {
  gchar **split_arr = NULL;
  gint split_count = 0;

  int i = 0;


  if(keyword == NULL || str_list == NULL) {
    return -1;
  }
  
  
  if(strlen(keyword) == 0 || strlen(str_list) == 0) {
    return -1;
  }

  split_arr = g_strsplit(keyword, ",", -1);
  split_count = g_strv_length(split_arr);

  for(i = 0; i < split_count; i++) {
    if(strcasestr(str_list, split_arr[i]) != NULL) {
      if(split_arr != NULL) {
        g_free(split_arr);
      }
      return 1;
    }
  }


  if(split_arr != NULL) {
    g_free(split_arr);
  }
  return 0;
}

static void _convert_eventlog_param(WEBBASE_SEARCH_EVENT_VA *web_event_param, NF_LOG_PARAM *nf_event_param, int type_mask) {
  guint64 log_id=0;
  unsigned long long i = 0;
  log_id = g_ascii_strtoull(web_event_param->search_logid, NULL, 10);

  if(log_id > 0) {
    nf_event_param->mode = NF_LOG_PARAM_MODE_LOGID;
    nf_event_param->log_id = log_id;
  } else {
    nf_event_param->mode = NF_LOG_PARAM_MODE_TIME;
    nf_event_param->log_id = -1;
  }

  nf_event_param->time_begin.tv_sec = web_event_param->start_time;
  nf_event_param->time_begin.tv_usec = web_event_param->start_time_sub*5000;

  nf_event_param->time_end.tv_sec = web_event_param->end_time;
  nf_event_param->time_end.tv_usec = web_event_param->end_time_sub*5000;

  
  if(web_event_param->direction == 1) {
    nf_event_param->direction = NF_LOG_PARAM_DIR_BACKWARD;
    nf_event_param->time_search = nf_event_param->time_end;
  }
  else {
    nf_event_param->direction = NF_LOG_PARAM_DIR_FORWARD;
    nf_event_param->time_search = nf_event_param->time_begin;
  }

  nf_event_param->type_mask = type_mask;
  nf_event_param->channelMask = web_event_param->channel_mask;

  /* g_message("[%s:%d] param1_mask_sizeo[%d]", __FUNCTION__, __LINE__, sizeof(nf_event_param->param1_mask)); */
  /* g_message("[%s:%d] chanel mask : %d", __FUNCTION__, __LINE__, nf_event_param->channelMask); */

  if(web_event_param->max_count > 30) {
    nf_event_param->request_count = 30;
  }
  else {
    nf_event_param->request_count = web_event_param->max_count;
  }

  // param1_mask 가 뭐하는건지 확인 필요 
  //memset(nf_event_param->param1_mask, 0xff, sizeof(nf_event_param->param1_mask));
  // for(i = 0; i < WEB_NUM_VIDEO_CH; i++) {
  //   if(i == 0) {
  //     if(nf_event_param->channelMask & 1 > 0) {
  //       nf_event_param->param1_mask[LOG_P1_MASKOFS_DVA + i/8] |= (1<<(i%8));
  //     }
  //     else {
  //       nf_event_param->param1_mask[LOG_P1_MASKOFS_DVA + i/8] &= ~(1<<(i%8));
  //     }
  //   }
  //   else {
  //     if((nf_event_param->channelMask & (2<<(i-1))) > 0) {
  //       nf_event_param->param1_mask[LOG_P1_MASKOFS_DVA + i/8] |= (1<<(i%8));
  //     }
  //     else {
  //       nf_event_param->param1_mask[LOG_P1_MASKOFS_DVA + i/8] &= ~(1<<(i%8));
  //     }
  //   }
  // }

  // for(i = WEB_NUM_VIDEO_CH; i < (16-WEB_NUM_VIDEO_CH); i++) {
  //   nf_event_param->param1_mask[i] &= (0<<(16-(i%16)));
  // }

  memset(nf_event_param->param1_mask, 0xff, sizeof(nf_event_param->param1_mask));
  for(i=0; i<WEB_NUM_VIDEO_CH; i++) {
    if (nf_event_param->channelMask & (1ULL<<i)) {
      nf_event_param->param1_mask[LOG_P1_MASKOFS_DVA + i/8] |= (1<<(i%8));
    } else {
      nf_event_param->param1_mask[LOG_P1_MASKOFS_DVA + i/8] &= ~(1<<(i%8));
    }
  }

}

static int _compare_generic_str_in_list(char *keyword, char* keyword_list, int match_case, int match_whole) {
  gchar **split_arr = NULL;
  gint split_count = 0;
  // gchar *mcstr = NULL;
  gchar mcstr[256] = "";

  gboolean whole_check = TRUE;

  int i = 0;
  int ret = 0;

  if(keyword == NULL || keyword_list == NULL) {
    return 1;
  }

  if(strlen(keyword) == 0 || strlen(keyword_list) == 0) {
    return 1;
  }

  split_arr = g_strsplit(keyword_list, ",", -1);
  split_count = g_strv_length(split_arr);

  if(split_count == 0) {
    g_strfreev(split_arr);
    return 1;
  }

  for(i = 0; i < split_count; i++) {
    if (match_case) {
      // mcstr = strstr(keyword, split_arr[i]);
      snprintf(mcstr, sizeof(mcstr), "%s", strstr(keyword, split_arr[i]));
    } 
    else {
      // mcstr = strcasestr(keyword, split_arr[i]);
      snprintf(mcstr, sizeof(mcstr), "%s", strcasestr(keyword, split_arr[i]));
    }
    
    if(strlen(mcstr) > 0) {
      if(match_whole) {
        gboolean not_match = FALSE;
        if (mcstr-keyword > 0) {
          if (g_ascii_isalpha(*(mcstr-1)) || g_ascii_isdigit(*(mcstr-1))) {
            not_match = TRUE;
          }
        }

        if( not_match == FALSE ){
          if ( mcstr + (strlen(split_arr[i])) != NULL ){
            if (g_ascii_isalpha(*(mcstr+strlen(split_arr[i]))) || g_ascii_isdigit(*(mcstr+strlen(split_arr[i])))) {
              not_match = TRUE;
            }
          }						
        }

        if( not_match == TRUE ) {
          snprintf(mcstr, sizeof(mcstr), "");
        }
      } 

      ret = 1;
    }
  }

  if(strlen(mcstr) == 0) ret = 0;

  g_strfreev(split_arr);

  return ret;
}


static void _convert_ai_generic_log(ai_rule_event_t *log_text, ai_generic_log_t *log_data)
{
	char tmp[256];

	log_data->type = IVCA_ET_GENERIC;
	log_data->ch = log_text->ch;
	log_data->event_area[0].x = log_text->bbx_position[0];
	log_data->event_area[0].y = log_text->bbx_position[1];
	log_data->event_area[1].x = log_text->bbx_position[2];
	log_data->event_area[1].y = log_text->bbx_position[3];
	log_data->timestamp = log_text->timestamp;
	log_data->timestampl = log_text->timestampl;

	switch(log_text->type){
		case IVCA_ET_DIR_POS:
		case IVCA_ET_DIR_NEG:
			strcpy(log_data->caption ,  "Line Crossing");
			break;
		case IVCA_ET_ENTER:
		case IVCA_ET_EXIT:
			strcpy(log_data->caption ,  "Enter/Exit");
			break;
		case IVCA_ET_STOPPED:
			strcpy(log_data->caption ,  "Stopping");
			break;
		case IVCA_ET_REMOVED:
			strcpy(log_data->caption ,  "Removed");
			break;
		case IVCA_ET_LOITERED:
			strcpy(log_data->caption ,  "Loitering");
			break;
		case IVCA_ET_INTRUSION:
			strcpy(log_data->caption ,  "Intrusion");
			break;
	}
	
	snprintf(tmp, sizeof(tmp), "class:%s", log_text->object_class);
	strcpy(log_data->title , tmp);
}


static guint64 _get_ai_event_log(WEBBASE_SEARCH_EVENT_VA search_param,
                                 WEBBASE_SEARCH_EVENT_VA_RESULT *result,
                                 int type_mask) {
  guint64 last_log_id = 0;
    
  NF_LOG_RESULT_HEADER evt_header;
  NF_LOG_PARAM 			evt_param;
  NF_LOG_DATA	elem[30];
  ai_generic_log_t *generic_data;

  int i = 0, idx_struct = 0, idx_lpr_grp = 0;
  int ret = 0;

  char *search_keyword = NULL;
  char *search_topic = NULL;
  int search_topic_mask = 0;
  char gender_keyword[32];
  int search_type = 0;

  char db_fr_group_list[MAX_WEB_NUM_VIDEO_CH][1024];
  char buff[128];

  char db_lpr_group_list[9][128];

  if(strnlen(search_param.search_keyword, sizeof(search_param.search_keyword)) == 0) {
    search_keyword = NULL;
  } else {
    search_keyword = search_param.search_keyword;
  }

  if(strnlen(search_param.search_topic, sizeof(search_param.search_topic)) == 0) {
    search_topic = NULL;
  } else {
    search_topic = search_param.search_topic;
  }

  for(i = 0; i < WEB_NUM_VIDEO_CH; i++) {
    memset(buff, 0x00, sizeof(buff));
    snprintf(buff, sizeof(buff), "cam.dvabx.face.rule.R%d.Z0.group_filter", i);
    
    memset(db_fr_group_list[i], 0x00, sizeof(db_fr_group_list[i]));
    snprintf(db_fr_group_list[i], sizeof(db_fr_group_list[i]),
             "%s", nf_sysdb_get_str_nocopy(buff));
  }

  memset(gender_keyword, 0x00, sizeof(gender_keyword));
  if(search_param.gender == 1) {
    snprintf(gender_keyword, sizeof(gender_keyword), "male");
  }
  else if(search_param.gender == 2) {
    snprintf(gender_keyword, sizeof(gender_keyword), "female");
  }

  for( i = 0; i < 8; i++) {
    memset(db_lpr_group_list, 0x00, sizeof(db_lpr_group_list));
    nf_sql_search_lpr_group_from_id((i+1), db_lpr_group_list[i], sizeof(db_lpr_group_list[i]));
    g_message("lpr name : %s", db_lpr_group_list[i]);
  }

  search_topic_mask = search_param.search_topic_mask;
  search_type = search_param.search_type;

 repeat:
  memset(&evt_header, 0x00, sizeof(NF_LOG_RESULT_HEADER));
  memset(&evt_param, 0x00, sizeof(NF_LOG_PARAM));

  _convert_eventlog_param(&search_param, &evt_param, type_mask);
  ret = nf_eventlog_get(&evt_param, &evt_header, elem, NULL);

  /* g_message("[%s %d] start_Time : %d", __FUNCTION__, __LINE__, evt_param.time_begin.tv_sec); */
  /* g_message("[%s %d] end time : %d", __FUNCTION__, __LINE__, evt_param.time_end.tv_sec); */
  /* g_message("[%s %d] mode : %d", __FUNCTION__, __LINE__, evt_param.mode); */
  /* g_message("[%s %d] hide : %d", __FUNCTION__, __LINE__, evt_param.hide); */
  /* g_message("[%s %d] log_id : %llu", __FUNCTION__, __LINE__, evt_param.log_id); */
  /* g_message("[%s %d] count : %d", __FUNCTION__, __LINE__, evt_param.request_count); */
  /* g_message("[%s %d] type_mask : %u", __FUNCTION__, __LINE__, evt_param.type_mask); */
  /* g_message("[%s %d] chanel : %x%08x", __FUNCTION__, __LINE__, evt_param.channelMask); */
  /* g_message("[%s %d] param1_amsk : %s", __FUNCTION__, __LINE__, evt_param.param1_mask); */
  /* g_message("[%s %d] search_keyword : %s", __FUNCTION__, __LINE__, search_param.search_keyword); */
  /* g_message("[%s %d] search_topic : %s", __FUNCTION__, __LINE__, search_param.search_topic); */

  for(i = 0; i < evt_header.result_count; i++) {
    int log_type = 0;
    NF_LOG_INFO log_info;

    char encode_result[4096];
    int ret_len=0;
    gboolean is_exist_data = FALSE;

    memset(encode_result, 0x00, sizeof(encode_result));
    memset(&log_info, 0x00, sizeof(NF_LOG_INFO));

    if(ret == 0) {
      g_message("%s Get event log fail!!! [%d] ", __FUNCTION__,ret);
      last_log_id = -1;
      break;
    }

    if(search_type == 1 && elem[i].type == LT_VCA) {
      // Classic VA
      ivca_rule_event_t log_data;

      /* g_message("[DEBUG] %s %d VCA log find.", __FUNCTION__, __LINE__); */

      memset(&log_data, 0x00, sizeof(ivca_rule_event_t));
      
      //fetch ivca rule data from NF_LOG_DATA.text
      memcpy(&log_data, elem[i].text, sizeof(log_data));

      log_type = -1;
      log_info.ch = log_data.ch;
      log_info.timestamp = log_data.timestamp;
      log_info.timestampl = log_data.timestamp;
      
    }
#if WEB_SUPPORT_AI == 1     
    else if(search_type == 2 && elem[i].param2 == DVA_INTRUSION_DETECTION) {
      // BUILT-IN
      WEBBASE_DVA_LOG_DATA  log_data;
      char name[256];
      GTimeVal tval;

      /* g_message("[DEBUG] %s %d DVA_ILLEGAL_PARKING log find.", __FUNCTION__, __LINE__); */

      /* //fetch ivca rule data from NF_LOG_DATA.text */
      memcpy(&log_data, elem[i].text, sizeof(log_data));

      GUINT64_TO_GTIMEVAL(elem[i].timestamp, tval);

      log_type = elem[i].param2;
      log_info.ch = elem[i].param1;
      log_info.timestamp = tval.tv_sec;
      log_info.timestampl = tval.tv_usec/5000;

      if(_compare_str_in_list(log_data.intrusion_detection.name, search_keyword) == 0) {
        last_log_id = elem[i].log_id;
        continue;
      }
    }
    else if(search_type == 3 && elem[i].param2 == DVA_ILLEGAL_PARKING) {
      // BUILT-IN
      WEBBASE_DVA_LOG_DATA  log_data;
      char name[256];
      GTimeVal tval;

      /* g_message("[DEBUG] %s %d DVA_ILLEGAL_PARKING log find.", __FUNCTION__, __LINE__); */

      /* //fetch ivca rule data from NF_LOG_DATA.text */
      memcpy(&log_data, elem[i].text, sizeof(log_data));

      GUINT64_TO_GTIMEVAL(elem[i].timestamp, tval);

      log_type = elem[i].param2;
      log_info.ch = elem[i].param1;
      log_info.timestamp = tval.tv_sec;
      log_info.timestampl = tval.tv_usec/5000;

      if(_compare_str_in_list(log_data.illegal_parking.name, search_keyword) == 0) {
        last_log_id = elem[i].log_id;
        continue;
      }
    }
#endif
    else if(search_type == 4 && elem[i].param2 == DVA_AI_DETECTION) {
      // AI
      ai_rule_event_t log_data;

      /* g_message("[DEBUG] %s %d DVA_AI_DETECTION log find.", __FUNCTION__, __LINE__); */

      memset(&log_data, 0x00, sizeof(ai_rule_event_t));
      
      //fetch ivca rule data from NF_LOG_DATA.text
      memcpy(&log_data, elem[i].text, sizeof(log_data)); 

      log_type = DVA_AI_DETECTION;//log_data.type;
      log_info.ch = log_data.ch;
      log_info.timestamp = log_data.timestamp;
      log_info.timestampl = log_data.timestampl;

      /* g_message("type[%d] ch[%d] timestamp[%u] timestampl[%u]", */
      /*           log_type, */
      /*           log_info.ch, */
      /*           log_info.timestamp, */
      /*           log_info.timestampl); */

      if(_compare_str_in_list(log_data.object_class, search_keyword) == 0) {
        last_log_id = elem[i].log_id;
        continue;
      }

      if((search_topic_mask & log_data.type) == 0) {
        last_log_id = elem[i].log_id;
        continue;
      }
    }

    else if(search_type == 5 && elem[i].param2 == DVA_AI_FR_DETECTION) {
      ai_fr_log_t log_data;
      int name_compare_result = 0;

      /* g_message("[DEBUG] %s %d DVA_AI_FR_DETECTION log find.", __FUNCTION__, __LINE__); */

      memset(&log_data, 0x00, sizeof(log_data));

      //fetch ivca rule data from NF_LOG_DATA.text
      memcpy(&log_data, elem[i].text, sizeof(log_data));

      log_type = DVA_AI_FR_DETECTION;
      log_info.ch = log_data.ch;
      log_info.timestamp = log_data.timestamp;
      log_info.timestampl = log_data.timestampl;

      /* g_message("ch[%d] obj_id[%d] timestamp[%u] type[%d] conf[%lf] grp[%s] name[%s] age[%d] gender[%s] fase[%u]", */
      /*           log_data.ch, */
      /*           log_data.object_id, */
      /*           log_data.timestamp, */
      /*           log_data.type, */
      /*           log_data.confidence, */
      /*           log_data.group_name, */
      /*           log_data.name, */
      /*           log_data.age, */
      /*           log_data.gender, */
      /*           log_data.face_id); */

      if(strlen(log_data.group_name) == 0) {
        if(search_param.unassigned_group == 0 &&
           strlen(log_data.name) > 0) {
          last_log_id = elem[i].log_id;
          continue;
        }
        else if(search_param.unregist_group == 0 &&
                strlen(log_data.name) == 0) {
          last_log_id = elem[i].log_id;
          continue;
        }
      }
      else {
        if(search_keyword == NULL) {
        }
        else if(_compare_contains_str(search_keyword, log_data.name) != 1){
          last_log_id = elem[i].log_id;
          continue;
        }

        if(search_param.group == NULL) {
        }
        else if(strlen(search_param.group) == 0) {
        }
        else if(_compare_contains_str(search_param.group, log_data.group_name) != 1){
          last_log_id = elem[i].log_id;
          continue;
        }

        if(strlen(log_data.gender) != 0 && search_param.gender != 0
           && g_strcasecmp(log_data.gender, gender_keyword) != 0) {
          last_log_id = elem[i].log_id;
          continue;
        }
      }
    }
    else if(search_type == 6 && elem[i].param2 == DVA_AI_LPR_DETECTION) {
      ai_lpr_log_t log_data;
      int check_group = 0;

      /* g_message("[DEBUG] %s %d DVA_AI_LPR_DETECTION log find.", __FUNCTION__, __LINE__); */

      memset(&log_data, 0x00, sizeof(ai_fr_log_t));

      //fetch ivca rule data from NF_LOG_DATA.text
      memcpy(&log_data, elem[i].text, sizeof(log_data));

      log_type = DVA_AI_LPR_DETECTION;
      log_info.ch = log_data.ch;
      log_info.timestamp = log_data.timestamp;
      log_info.timestampl = log_data.timestampl;


      /* g_message("ch[%d] timestamp[%u] confidence[%lf] text[%s] mask[%u]", */
      /*           log_data.ch, */
      /*           log_data.timestamp, */
      /*           log_data.confidence, */
      /*           log_data.lp_text, */
      /*           log_data.group_mask); */
      
      /* g_message("search_keyword[%s] lp_text[%s]", search_keyword, log_data.lp_text); */

      if(search_keyword == NULL) {

      }
      else if(strlen(search_keyword) == 0) {

      }
      else if(_compare_contains_str(search_keyword, log_data.lp_text) != 1) {
        /* g_message("=========== %s %d =========", __FUNCTION__, __LINE__); */
        last_log_id = elem[i].log_id;
        continue;
      }

      if(search_param.group == NULL) {

      }
      else if(strlen(search_param.group) == 0) {

      }
      else {
        int log_idx = 0;
        int search_flag = 0;
        //for(idx_lpr_grp = 0; idx_lpr_grp < 9; idx_lpr_grp++) {
        char buf[1024];

        memset(buf, 0x00, sizeof(buf));

        if(log_data.group_mask != 256) {
          if((log_data.group_mask & 1) > 0) {
            nf_sql_search_lpr_group_from_id(1, buf, sizeof(buf));
          }

          for(log_idx = 0; log_idx < 7; log_idx++) {
            if((log_data.group_mask & (2 << log_idx)) > 0) {
              nf_sql_search_lpr_group_from_id((log_idx+2), buf + strlen(buf), sizeof(buf) - strlen(buf));
            }
          }
        }

        /* g_message("mask[%d] buf[%s] unregist_group[%s]", log_data.group_mask, buf, search_param.group); */
        
        if(log_data.group_mask == 256 && search_param.unregist_group == 0) {
          last_log_id = elem[i].log_id;
          continue;
        }

        if(log_data.group_mask != 256 && _compare_contains_str(search_param.group, buf) != 1) {
          last_log_id = elem[i].log_id;
          continue;
        }
      }
    }
    else {
      last_log_id = elem[i].log_id;
      continue;
    }
    
    is_exist_data = nf_meta_make_base64json(log_type,                  //type
                                            log_info,                  //log info
                                            elem[i].text,  //source data(ivca_rule_event_t)
                                            encode_result,             //encoded_result
                                            &ret_len,                  //length of encode result
                                            search_keyword,            //search keyword or NULL(keyword is not exist if this param is NULL)
                                            search_topic);             //search topic or NULL(topic is not exist if this param is NULL.)

    if(is_exist_data == TRUE) {
      snprintf(result->encode_data[idx_struct],
               sizeof(result->encode_data[idx_struct]), "%s", encode_result);
      result->log_ch[idx_struct] = log_info.ch;
      // result->logid[idx_struct] = elem[i].log_id;
      snprintf(result->logid[idx_struct], sizeof(result->logid[idx_struct]), "%ld", elem[i].log_id);
      idx_struct++;
    }

    last_log_id = elem[i].log_id;

    if(idx_struct == search_param.max_count) {
      break;
    }
  }

  /* g_message("req count : %d / result count : %d", evt_header.request_count, evt_header.result_count); */
  /* g_message("idx_struct[%d]", idx_struct); */

  if(evt_header.request_count > evt_header.result_count) {
    last_log_id = 0;
  }
  else if(ret == 1 && idx_struct < search_param.max_count) {
    snprintf(search_param.search_logid, sizeof(search_param.search_logid), "%ld", last_log_id);
    last_log_id = 0;
    /* g_message("goto repeat : %s", search_param.search_logid); */
    goto repeat;
  }

  result->log_count = idx_struct;

  return last_log_id;
}

static void _get_ai_event_log3(WEBBASE_SEARCH_GENERIC_AI search_param,
                                 WEBBASE_SEARCH_GENERIC_AI_RESULT *result) {
  NF_DVA_LOG_RESULT_HEADER header;
  NF_DVA_LOG_PARAM         param;
  ai_generic_log_t log_data_generic;

  NF_LOG_DATA elem[30];

  FILE *fp;
  int box_count = 0;
  int index_log=0, index_result=0, index_rect=0, index_ch=0;
  int ret=0, dva_type_mask=0, type=0, engine=0;

  int i = 0, idx_struct = 0;

  char confidence[10];
  char caption_list[1024] = {0,};
  char log_id_str_buff[32] = {0,};
  char *ch_mask_str = NULL, 
       *log_id_str = NULL;

  gchar **split_arr = NULL;
  gint split_count = 0;
  
  struct tm start_time, end_time;
  GTimeVal cur_tv;

  gboolean dst_on=FALSE;
  guint64 log_id=0, log_id_overflow=0, last_log_id=0;

  //initializing
	memset(&cur_tv, 0x00, sizeof(GTimeVal));
  memset(&header, 0x00, sizeof(NF_DVA_LOG_RESULT_HEADER));
  memset(&param, 0x00, sizeof(NF_DVA_LOG_PARAM));

  memset(&start_time, 0x00, sizeof(struct tm));
  memset(&end_time, 0x00, sizeof(struct tm));

  memset(elem, 0x00, sizeof(NF_LOG_DATA)*30);

  g_get_current_time(&cur_tv);
  dst_on = nf_sysdb_get_bool("sys.date.daylight");

  // set channel mask
  ch_mask_str = search_param.ch_mask;
  if (ch_mask_str != NULL && ch_mask_str[0] != '\0') {
    for(i = 0; i < WEB_NUM_VIDEO_CH; i++) {
      if(ch_mask_str[i] == '1') {
        param.log_param.param1_mask[LOG_P1_MASKOFS_DVA + i/8] |= (1<<(i%8));
      } else {
        param.log_param.param1_mask[LOG_P1_MASKOFS_DVA + i/8] &= ~(1<<(i%8));
      }
    }
  } else {
    for(i = 0; i < WEB_NUM_VIDEO_CH; i++) {
      param.log_param.param1_mask[LOG_P1_MASKOFS_DVA + i/8] |= (1<<(i%8));
    }
  }

  // set type mask
  param.log_param.type_mask |= LT_MASK_DVA;

  // set request count
  param.log_param.request_count = search_param.request_count;
  if(param.log_param.request_count > 30) {
    param.log_param.request_count = 30;
  }
  if(param.log_param.request_count <= 0) {
    param.log_param.request_count = 30;
  }

  // set time
  param.log_param.time_begin.tv_sec = search_param.start_time;
  param.log_param.time_begin.tv_usec = 0;
  param.log_param.time_end.tv_sec = search_param.end_time;
  param.log_param.time_end.tv_usec = 0;

  if(param.log_param.time_begin.tv_sec == 0) {
    param.log_param.time_begin.tv_sec = cur_tv.tv_sec - (10*60); // default : 10 minutes ago
  }
  if(param.log_param.time_end.tv_sec == 0) {
    param.log_param.time_end.tv_sec = cur_tv.tv_sec;
  }

  /* Input param and current time do not include DST. */

  // if(dst_on == TRUE) {
  //   if(_web_datetime_is_dst(param.log_param.time_begin.tv_sec) == TRUE) {
  //     param.log_param.time_begin.tv_sec -= 3600;
  //   }
  //   if(_web_datetime_is_dst(param.log_param.time_end.tv_sec) == TRUE) {
  //     param.log_param.time_end.tv_sec -= 3600;
  //   }
  // }

  // set direction
  if(search_param.direction == 1) {
    param.log_param.direction = NF_LOG_PARAM_DIR_BACKWARD;
    param.log_param.time_search = param.log_param.time_end;
  } else {
    param.log_param.direction = NF_LOG_PARAM_DIR_FORWARD;
    param.log_param.time_search = param.log_param.time_begin;
  }

  // set log id & mode
  log_id_str = search_param.log_id;
  if(log_id_str != NULL && log_id_str[0] != '\0') {
    log_id = g_ascii_strtoull(search_param.log_id, NULL, 10);
  } else {
    log_id = 0;
  }

  if(log_id > 0) {
    param.log_param.mode = NF_LOG_PARAM_MODE_LOGID;
    param.log_param.log_id = log_id;
  } else {
    param.log_param.mode = NF_LOG_PARAM_MODE_TIME;
    param.log_param.log_id = -1;
  }

  // set type mask
  param.dva_type_mask |= (1<<DVA_AI_GENERIC);
  param.dva_type_mask |= (1<<DVA_AI_DETECTION);

  // set event mask
  param.event_mask |= IVCA_ET_GENERIC;

  // set match option
  param.match_case = search_param.match_case;
  param.match_whole = search_param.match_whole;

  // set caption list {ex) "Line Crossing,Enter/Exit,Stopping,Removed,Loitering,Intrusion"}
  snprintf(caption_list, sizeof(caption_list), "%s", search_param.caption_list);
  if(caption_list == NULL || caption_list[0] == '\0') {
    memset(caption_list, 0x00, sizeof(caption_list));
    if ( g_file_test(GENERIC_FILE, G_FILE_TEST_EXISTS) ) {
      fp = fopen(GENERIC_FILE, "r");

      if( fp != NULL ) {
          fgets(caption_list, sizeof(caption_list), fp);
      }   
      i = strlen(caption_list);
      if( i > 0){
          caption_list[i-1] = 0;
      }

      fclose(fp);
    }
#ifdef __DEBUG_SEARCH    
    g_message("[%s : %d] --------- caption_list : %s ", __FUNCTION__, __LINE__, caption_list);
#endif
  }
  param.caption_list = caption_list;
  param.caption_list_len = strlen(caption_list);
  
  // set keyword
  if (search_param.keyword != NULL && search_param.keyword[0] != '\0') {
    split_arr = g_strsplit(search_param.keyword, ",", -1);

    if (split_arr != NULL) {
      split_count = g_strv_length(split_arr);

      if(split_count > 0) {
        for(i = 0; i < split_count && i < 3; i++) {
          snprintf(param.search_str[i], sizeof(param.search_str[i]), "%s", split_arr[i]);
          param.search_str_len[i] = strlen(param.search_str[i]);
        }
      }

      g_strfreev(split_arr);
    }
  }

  // set operation
  param.operation[0] = search_param.operation0;
  param.operation[1] = search_param.operation1;

  // log
#ifdef __DEBUG_SEARCH
  g_message("__ param __ : request_count [%d] ", __FUNCTION__, __LINE__, param.log_param.request_count);
  g_message("__ param __ : log_id [%d] ", __FUNCTION__, __LINE__, param.log_param.log_id);
  g_message("__ param __ : log_param.mode [%d] ", __FUNCTION__, __LINE__, param.log_param.mode);
  g_message("__ param __ : log_param.direction [%d] ", __FUNCTION__, __LINE__, param.log_param.direction);
  g_message("__ param __ : log_param.time_search [%d] ", __FUNCTION__, __LINE__, param.log_param.time_search);
  g_message("__ param __ : param.log_param.time_end.tv_sec [%d] ", __FUNCTION__, __LINE__, param.log_param.time_end.tv_sec);
  g_message("__ param __ : dva_type_mask [%d] ", __FUNCTION__, __LINE__, param.dva_type_mask);
  g_message("__ param __ : event_mask [%d] ", __FUNCTION__, __LINE__, param.event_mask);
  g_message("__ param __ : match_case [%d] ", __FUNCTION__, __LINE__, param.match_case);
  g_message("__ param __ : match_whole [%d] ", __FUNCTION__, __LINE__, param.match_whole);
  g_message("__ param __ : caption list [%s] ", __FUNCTION__, __LINE__, param.caption_list);
  g_message("__ param __ : caption_list_len [%d] ", __FUNCTION__, __LINE__, param.caption_list_len);
  g_message("__ param __ : keyword0 [%s] ", __FUNCTION__, __LINE__, param.search_str[0]);
  g_message("__ param __ : keyword1 [%s] ", __FUNCTION__, __LINE__, param.search_str[1]);
  g_message("__ param __ : keyword2 [%s] ", __FUNCTION__, __LINE__, param.search_str[2]);
  g_message("__ param __ : keyword0 len [%d] ", __FUNCTION__, __LINE__, param.search_str_len[0]);
  g_message("__ param __ : keyword1 len [%d] ", __FUNCTION__, __LINE__, param.search_str_len[1]);
  g_message("__ param __ : keyword2 len [%d] ", __FUNCTION__, __LINE__, param.search_str_len[2]);
  g_message("__ param __ : operation0 [%d] ", __FUNCTION__, __LINE__, param.operation[0]);
  g_message("__ param __ : operation1 [%d] ", __FUNCTION__, __LINE__, param.operation[1]);
#endif

  ret = nf_dva_eventlog_get(&param, &header, elem);

#ifdef __DEBUG_SEARCH
  if(ret==0) {
    g_message("[%s : %d] LOG RESULT IS 0", __FUNCTION__, __LINE__);
  }
#endif

  for(index_log = 0; index_log < header.log_result_header.result_count; index_log++) {
#ifdef __DEBUG_SEARCH
    g_message("__ LOG TYPE[%d] LOG ID[%ld] PARAM2[%d] __", elem[index_log].type, elem[index_log].log_id, elem[index_log].param2);
#endif
    
    box_count = 0;

    memset(&log_data_generic, 0x00, sizeof(ai_generic_log_t));
    memcpy(&log_data_generic, elem[index_log].text, sizeof(ai_generic_log_t));

#ifdef __DEBUG_SEARCH
    g_message("__  result __ : type: %d", log_data_generic.type);
    g_message("__  result __ : ch: %d", log_data_generic.ch);
    g_message("__  result __ : timestamp: %d", log_data_generic.timestamp);
    g_message("__  result __ : timestampl: %d", log_data_generic.timestampl);
    g_message("__  result __ : event_area[0].x: %f", log_data_generic.event_area[0].x);
    g_message("__  result __ : event_area[0].y: %f", log_data_generic.event_area[0].y);
    g_message("__  result __ : event_area[1].x: %f", log_data_generic.event_area[1].x);
    g_message("__  result __ : event_area[1].y: %f", log_data_generic.event_area[1].y);
    g_message("__  result __ : caption: %s", log_data_generic.caption);
    g_message("__  result __ : title: %s", log_data_generic.title);
    g_message("__  result __ : discription: %s", log_data_generic.description);
#endif

    snprintf(result->log_id[index_log], sizeof(result->log_id[index_log]), "%lld", elem[index_log].log_id);
    result->ch[index_log] = log_data_generic.ch;
    result->type[index_log] = log_data_generic.type;
    snprintf(result->timestamp[index_log], sizeof(result->timestamp[index_log]), "%u", log_data_generic.timestamp);
    snprintf(result->caption[index_log], sizeof(result->caption[index_log]), "%s", log_data_generic.caption);
    snprintf(result->title[index_log], sizeof(result->title[index_log]), "%s", log_data_generic.title);
    snprintf(result->description[index_log], sizeof(result->description[index_log]), "%s", log_data_generic.description);
    for(index_rect = 0; index_rect < 2; index_rect++) {
      result->event_area[index_log][index_rect].x = log_data_generic.event_area[index_rect].x;
      result->event_area[index_log][index_rect].y = log_data_generic.event_area[index_rect].y;
    }

    // for encoding log data to base64 json format
    // NF_LOG_INFO log_info;
    // char encode_result[4096];
    // memset(encode_result, 0x00, sizeof(encode_result));
    // memset(&log_info, 0x00, sizeof(NF_LOG_INFO));
    // log_info.ch = log_data_generic.ch;
    // log_info.timestamp = log_data_generic.timestamp;
    // log_info.timestampl = log_data_generic.timestampl;
    // int ret_len=0;
    // nf_meta_make_base64json(DVA_AI_GENERIC, log_info, &log_data_generic, encode_result, &ret_len, param.search_str, param.caption_list);
    // snprintf(result->encode_data[index_log], sizeof(result->encode_data[index_log]), "%s", encode_result);
  }

  snprintf(result->last_log_id, sizeof(result->last_log_id), "%lld", elem[index_log-1].log_id);
  result->count = header.log_result_header.result_count;
}

static guint64 _get_ai_event_log2(WEBBASE_SEARCH_EVENT_VA search_param,
                                 WEBBASE_SEARCH_EVENT_VA_RESULT *result,
                                 int type_mask) {
  guint64 last_log_id = 0;
    
  NF_LOG_RESULT_HEADER evt_header;
  NF_LOG_PARAM 			evt_param;
  NF_LOG_DATA	elem[30];
  ai_generic_log_t *generic_data;

  int i = 0, idx_struct = 0, idx_lpr_grp = 0;
  int ret = 0;

  char *search_keyword = NULL;
  char *search_topic = NULL;
  int search_topic_mask = 0;
  char gender_keyword[32];
  int search_type = 0;
  int match_case = 0;
  int match_whole = 0;

  char db_fr_group_list[MAX_WEB_NUM_VIDEO_CH][1024];
  char buff[128];

  char db_lpr_group_list[9][128];

  if(strnlen(search_param.search_keyword, sizeof(search_param.search_keyword)) == 0) {
    search_keyword = NULL;
  } else {
    search_keyword = search_param.search_keyword;
  }

  if(strnlen(search_param.search_topic, sizeof(search_param.search_topic)) == 0) {
    search_topic = NULL;
  } else {
    search_topic = search_param.search_topic;
  }

  memset(gender_keyword, 0x00, sizeof(gender_keyword));
  if(search_param.gender == 1) {
    snprintf(gender_keyword, sizeof(gender_keyword), "male");
  }
  else if(search_param.gender == 2) {
    snprintf(gender_keyword, sizeof(gender_keyword), "female");
  }

  match_case = search_param.match_case;
  match_whole = search_param.match_whole;

  search_topic_mask = search_param.search_topic_mask;
  search_type = search_param.search_type;

  if(search_topic != NULL) {
    if(strcasestr(search_topic, "DVA_INTRUSION_DETECTION") != NULL) {
      search_type |= 2 << DVA_INTRUSION_DETECTION;
    }
    if(strcasestr(search_topic, "DVA_ILLEGAL_PARKING") != NULL) {
      search_type |= 2 << DVA_ILLEGAL_PARKING;
    }
    if(strcasestr(search_topic, "DVA_AI_DETECTION") != NULL) {
      search_type |= 2 << DVA_AI_DETECTION;
    }
  }
  else {
    search_type |= 2 << DVA_INTRUSION_DETECTION;
    search_type |= 2 << DVA_ILLEGAL_PARKING;
    search_type |= 2 << DVA_AI_DETECTION;
  }

 repeat:
  memset(&evt_header, 0x00, sizeof(NF_LOG_RESULT_HEADER));
  memset(&evt_param, 0x00, sizeof(NF_LOG_PARAM));
  memset(&generic_data, 0x00, sizeof(ai_generic_log_t));

  _convert_eventlog_param(&search_param, &evt_param, type_mask);
  ret = nf_eventlog_get(&evt_param, &evt_header, elem, NULL);

  // g_message("[%s %d] start_Time : %d", __FUNCTION__, __LINE__, evt_param.time_begin.tv_sec);
  // g_message("[%s %d] end time : %d", __FUNCTION__, __LINE__, evt_param.time_end.tv_sec);
  // g_message("[%s %d] mode : %d", __FUNCTION__, __LINE__, evt_param.mode);
  // g_message("[%s %d] hide : %d", __FUNCTION__, __LINE__, evt_param.hide);
  // g_message("[%s %d] log_id : %llu", __FUNCTION__, __LINE__, evt_param.log_id);
  // g_message("[%s %d] count : %d", __FUNCTION__, __LINE__, evt_param.request_count);
  // g_message("[%s %d] type_mask : %u", __FUNCTION__, __LINE__, evt_param.type_mask);
  // g_message("[%s %d] chanel : %x%08x", __FUNCTION__, __LINE__, evt_param.channelMask);
  // g_message("[%s %d] param1_amsk : %s", __FUNCTION__, __LINE__, evt_param.param1_mask);
  // g_message("[%s %d] search_keyword : %s", __FUNCTION__, __LINE__, search_param.search_keyword);
  // g_message("[%s %d] search_topic : %s", __FUNCTION__, __LINE__, search_param.search_topic);

  for(i = 0; i < evt_header.result_count; i++) {
    int log_type = 0;
    NF_LOG_INFO log_info;

    char encode_result[4096];
    int ret_len=0;
    gboolean is_exist_data = FALSE;

    memset(encode_result, 0x00, sizeof(encode_result));
    memset(&log_info, 0x00, sizeof(NF_LOG_INFO));

    /* g_message("[%d] param2[%d]", i, elem[i].param2); */

    if(ret == 0) {
      g_message("%s Get event log fail!!! [%d] ", __FUNCTION__,ret);
      last_log_id = -1;
      break;
    }
    // g_message("[%s %d] search_type : %d", __FUNCTION__, __LINE__, search_type);
    // g_message("[%s %d] elem[%d].param2 : %d", __FUNCTION__, __LINE__, i, elem[i].param2);

    if((elem[i].param2 == DVA_AI_GENERIC) ||
       ((search_type & (2<<DVA_AI_DETECTION)) > 0) && (elem[i].param2 == DVA_AI_DETECTION)) {
      ai_generic_log_t log_data;
      gchar generic_str[128];

      // g_message("[DEBUG] %s %d DVA_AI_GENERIC log find.", __FUNCTION__, __LINE__);

      memset(&log_data, 0x00, sizeof(ai_generic_log_t));

      if(elem[i].param2 == DVA_AI_DETECTION) {
        _convert_ai_generic_log((ai_rule_event_t*)(&elem[i].text), &log_data);
      } else {
        memcpy(&log_data, elem[i].text, sizeof(log_data));
      }

      generic_data = (ai_generic_log_t *)&(log_data);

      log_type = DVA_AI_GENERIC;
      log_info.ch = log_data.ch;
      log_info.timestamp = log_data.timestamp;
      log_info.timestampl = log_data.timestampl;
      
      /* g_message("=============================type : %d", log_data.type); */
      /* g_message("=============================ch : %d", log_data.ch); */
      /* g_message("=============================timestamp : %u", log_data.timestamp); */
      /* g_message("=============================title : %s", log_data.title); */
      /* g_message("=============================description : %s", log_data.description); */
      /* g_message("=============================search_topic : %s", search_topic); */
      /* //g_message("=============================strlen(search_topic) : %d", strlen(search_topic)); */
      /* g_message("=============================caption : %s", log_data.caption); */
      /* g_message("=============================elem[%d].log_id : %d", i, elem[i].log_id); */
      /* g_message("=============================event_area[0].x : %lf", log_data.event_area[0].x); */
      /* g_message("=============================event_area[0].y : %lf", log_data.event_area[0].y); */
      /* g_message("=============================event_area[1].x : %lf", log_data.event_area[1].x); */
      /* g_message("=============================event_area[1].y : %lf", log_data.event_area[1].y); */

      

      //search_topic == caption list
      if(search_topic != NULL) {
        //if(strcasestr(search_topic, log_data.caption) == NULL) {
        if(_compare_str_in_list(log_data.caption, search_topic) != 1) {
          last_log_id = elem[i].log_id;
          continue;
        }
      }
      
      snprintf(generic_str, sizeof(generic_str), "%s %s", log_data.title, log_data.description);
      if(_compare_generic_str_in_list(generic_str, search_keyword, match_case, match_whole) == 0) {
        last_log_id = elem[i].log_id;
        continue;
      }
    }
    /* else if(elem[i].type == LT_VCA) { */
    /*   // Classic VA */
    /*   ivca_rule_event_t log_data; */

    /*   /\* g_message("[DEBUG] %s %d VCA log find.", __FUNCTION__, __LINE__); *\/ */

    /*   memset(&log_data, 0x00, sizeof(ivca_rule_event_t)); */
      
    /*   //fetch ivca rule data from NF_LOG_DATA.text */
    /*   memcpy(&log_data, elem[i].text, sizeof(log_data)); */

    /*   log_type = -1; */
    /*   log_info.ch = log_data.ch; */
    /*   log_info.timestamp = log_data.timestamp; */
    /*   log_info.timestampl = log_data.timestamp; */
      
    /* } */
#if WEB_SUPPORT_AI == 1
    else if(((search_type & (2<<DVA_INTRUSION_DETECTION)) > 0) && (elem[i].param2 == DVA_INTRUSION_DETECTION)) {
      // BUILT-IN
      WEBBASE_DVA_LOG_DATA  log_data;
      char name[256];
      GTimeVal tval;

      /* g_message("[DEBUG] %s %d DVA_ILLEGAL_PARKING log find.", __FUNCTION__, __LINE__); */

      /* //fetch ivca rule data from NF_LOG_DATA.text */
      memcpy(&log_data, elem[i].text, sizeof(log_data));

      GUINT64_TO_GTIMEVAL(elem[i].timestamp, tval);

      log_type = elem[i].param2;
      log_info.ch = elem[i].param1;
      log_info.timestamp = tval.tv_sec;
      log_info.timestampl = tval.tv_usec/5000;

      if(search_keyword != NULL) {
        if(log_data.intrusion_detection.name != NULL) {
          //          if(strcasestr(log_data.intrusion_detection.name, search_keyword) == NULL) {
          //if(strcasestr(search_keyword, log_data.intrusion_detection.name) == NULL) {
            //      if(_compare_str_in_list(log_data.intrusion_detection.name, search_keyword) == 0) {
          if(_compare_generic_str_in_list(log_data.intrusion_detection.name, search_keyword, 0, 0) == 0) {
            last_log_id = elem[i].log_id;
            continue;
          }
        }
        else {
          continue;
        }
      }
    }
    else if(((search_type & (2<<DVA_ILLEGAL_PARKING)) > 0) && (elem[i].param2 == DVA_ILLEGAL_PARKING)) {
      // BUILT-IN
      WEBBASE_DVA_LOG_DATA  log_data;
      char name[256];
      GTimeVal tval;

      /* g_message("[DEBUG] %s %d DVA_ILLEGAL_PARKING log find.", __FUNCTION__, __LINE__); */

      /* //fetch ivca rule data from NF_LOG_DATA.text */
      memcpy(&log_data, elem[i].text, sizeof(log_data));

      GUINT64_TO_GTIMEVAL(elem[i].timestamp, tval);

      log_type = elem[i].param2;
      log_info.ch = elem[i].param1;
      log_info.timestamp = tval.tv_sec;
      log_info.timestampl = tval.tv_usec/5000;

      /* if(_compare_str_in_list(log_data.illegal_parking.name, search_keyword) == 0) { */
      /*   last_log_id = elem[i].log_id; */
      /*   continue; */
      /* } */

      if(search_keyword != NULL) {
        if(log_data.illegal_parking.name != NULL) {
          if(_compare_generic_str_in_list(log_data.illegal_parking.name, search_keyword, 0, 0) == 0) {
            last_log_id = elem[i].log_id;
            continue;
          }
        }
        else {
          continue;
        }
      }
    }
#endif
    else if(((search_type & (2<<DVA_AI_DETECTION)) > 0) && (elem[i].param2 == DVA_AI_DETECTION)) {
      // AI
      ai_rule_event_t log_data;

      /* g_message("[DEBUG] %s %d DVA_AI_DETECTION log find.", __FUNCTION__, __LINE__); */

      memset(&log_data, 0x00, sizeof(ai_rule_event_t));
      
      //fetch ivca rule data from NF_LOG_DATA.text
      memcpy(&log_data, elem[i].text, sizeof(log_data)); 

      log_type = DVA_AI_DETECTION;//log_data.type;
      log_info.ch = log_data.ch;
      log_info.timestamp = log_data.timestamp;
      log_info.timestampl = log_data.timestampl;

      /* g_message("type[%d] ch[%d] timestamp[%u] timestampl[%u]", */
      /*           log_type, */
      /*           log_info.ch, */
      /*           log_info.timestamp, */
      /*           log_info.timestampl); */

      /* if(_compare_str_in_list(log_data.object_class, search_keyword) == 0) { */
      /*   last_log_id = elem[i].log_id; */
      /*   continue; */
      /* } */

      /* if((search_topic_mask & log_data.type) == 0) { */
      /*   last_log_id = elem[i].log_id; */
      /*   continue; */
      /* } */
      if(search_keyword != NULL) {
        if(log_data.object_class != NULL) {
          if(_compare_generic_str_in_list(log_data.object_class, search_keyword, 0, 0) == 0) {
            last_log_id = elem[i].log_id;
            continue;
          }
        }
        else {
          continue;
        }
      }
      
    } 
    else {
      last_log_id = elem[i].log_id;
      continue;
    }

    if(log_type == DVA_AI_GENERIC) {
      is_exist_data = nf_meta_make_base64json(log_type, log_info, generic_data, encode_result, &ret_len, search_keyword, search_topic);
    } else {
      is_exist_data = nf_meta_make_base64json(log_type,                  //type
                                              log_info,                  //log info
                                              elem[i].text,  //source data(ivca_rule_event_t)
                                              encode_result,             //encoded_result
                                              &ret_len,                  //length of encode result
                                              search_keyword,            //search keyword or NULL(keyword is not exist if this param is NULL)
                                              search_topic);             //search topic or NULL(topic is not exist if this param is NULL.)
    }

    if(is_exist_data == TRUE) {
      snprintf(result->encode_data[idx_struct],
               sizeof(result->encode_data[idx_struct]), "%s", encode_result);
      result->log_ch[idx_struct] = log_info.ch;
      snprintf(result->logid[idx_struct], sizeof(result->logid[idx_struct]), "%ld", elem[i].log_id);
      idx_struct++;
    }

    last_log_id = elem[i].log_id;

    if(idx_struct == search_param.max_count) {
      break;
    }
  }

  /* g_message("req count : %d / result count : %d", evt_header.request_count, evt_header.result_count); */
  /* g_message("idx_struct[%d]", idx_struct); */

  if(evt_header.request_count > evt_header.result_count) {
    last_log_id = 0;
  }
  else if(ret == 1 && idx_struct < search_param.max_count) {
    snprintf(search_param.search_logid, sizeof(search_param.search_logid), "%ld", last_log_id);
    last_log_id = 0;
    /* g_message("goto repeat : %s", search_param.search_logid); */
    goto repeat;
  }

  result->log_count = idx_struct;

  return last_log_id;
}

int webbase_packet_set_search_searchbytime(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_SEARCH_SEARCHBYTIME_SET	search;
  WEBBASE_SEARCH_SEARCHBYTIME_ELEM *ret_tl;
  WEBBASE_PACKET	   packet;	
  guint packet_len;
  guint write_len;
  guint vstype;

  guint tl_size = 0;	                                                         
  guint tl_count = 0;	

  gint dst_status = 0;
  gint sTimeCnt = -1;

#ifdef __DEBUG_SEARCH	
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) +  sizeof(WEBBASE_SEARCH_SEARCHBYTIME_SET);

  memset(&search, 0x00, sizeof(WEBBASE_SEARCH_SEARCHBYTIME_SET));
  memcpy(&packet, buff_rcv, packet_len );
  memcpy(&search, packet.data, sizeof(WEBBASE_SEARCH_SEARCHBYTIME_SET) );

#ifdef __DEBUG_SEARCH
  {
    time_t ltime;                                                            
    struct tm st_buff;                                                       
    struct tm *st = &st_buff;                                                

    ltime = (search.time_beg);                                             
    localtime_r(&ltime, st);                                        

    g_message("%s starttime: %ld",__FUNCTION__, search.time_beg); 					                                                     
    g_message("%s time_beg [%04d/%02d/%02d-%02d:%02d:%02d]", __FUNCTION__,   
        st->tm_year+1900, st->tm_mon+1, st->tm_mday,                     
        st->tm_hour, st->tm_min, st->tm_sec);			                 
    g_message("%s resolution: %d",__FUNCTION__, search.resolution);        
    g_message("%s count: %d",__FUNCTION__, search.count);                  
    g_message("%s max_channel: %d",__FUNCTION__, search.max_channel);      
    g_message("%s split_channel: 0x%x",__FUNCTION__, search.split_channel);
    g_message("%s channel_mask: 0x%x",__FUNCTION__, search.channel_mask);  
  } 
#endif
  if( search.count >= 1024 )                                                 
  {                                                                            
    g_warning("%s count overflow[%d]",__FUNCTION__, search.count);           
    return WEBBASE_ERR_RET_PARAMETER;                                             
  }

  {                                                                            
    NF_TIMELINE_PARAM param;                                                 
    gchar *elem;	                                                         
    gboolean ret = 0;                                                        
    guint i = 0;    
    GTimeVal SearchTime;
    GTimeVal dstTime;

    memset( &param, 0x00, sizeof(param));

    if( packet.header.code == WEBBASE_FIELD_SET_SEARCH_SEARCHBYTIME)
    {                        
      SearchTime.tv_sec = search.time_beg;		
      dst_status = _webra_get_start_time(&SearchTime);
      search.time_beg = SearchTime.tv_sec;            
    }

    if ( nf_sysdb_get_bool("sys.date.daylight") )
    {   
      //g_message("%s SearchTime.tv_sec[%ld]", __FUNCTION__, SearchTime.tv_sec);

      if ( dst_status == DST_END_DAY )
      {
        param.count = 150;                                            
      }
      else 
      {
        param.count = search.count;                                            
      }                                            

      sTimeCnt = check_DST_time(SearchTime, dst_status);
    }
    else
    {
      param.count = search.count;
    }


    param.time_begin.tv_sec = search.time_beg;		                     
    param.resolution = search.resolution;                                  
    param.max_channel = search.max_channel;                                
    param.split_channel = search.split_channel;		                     
    param.channel_mask = (guint64)search.channel_mask;	   
    param.hide = 1;              

    ret = nf_timeline_get( &param, &elem, NULL);                             
    if(ret == 0)
    {
      g_warning("%s nf_timeline_get() error ret[%d]",__FUNCTION__, ret);  
      return WEBBASE_ERR_RET_INTERNAL;                                      
    }                                                                        

    if( search.split_channel)                                              
      tl_count = 	param.count * search.max_channel;	                     
    else                                                                     
      tl_count = param.count;                                              

    tl_size = tl_count * sizeof(WEBBASE_SEARCH_SEARCHBYTIME_ELEM);		                 

#ifdef _DEBUG_WEB                                                                                 
    nf_debug_hexdump( elem,	tl_count);                                         
#endif  								                                         
    ret_tl = g_malloc0( tl_size );     

    if(!ret_tl)                                                              
    {
      g_warning("%s ret_tl error",__FUNCTION__);  
      g_free(elem);                                                        
      return WEBBASE_ERR_RET_INTERNAL;                                      
    }                                                                        

    for(i=0;i<tl_count;i++)
    {
      ret_tl[i].RTRes = elem[i] & 0x0f;                                    
    }		
    g_free(elem);
  }

  memcpy( packet.data, &dst_status, sizeof(dst_status) );
  memcpy( packet.data+sizeof(dst_status), &sTimeCnt, sizeof(sTimeCnt) );
  memcpy( packet.data+sizeof(dst_status)+sizeof(sTimeCnt), ret_tl, tl_size );
  packet_len = sizeof(WEBBASE_HEADER) + tl_size + sizeof(dst_status)+ sizeof(sTimeCnt);

  g_free(ret_tl);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_SEARCH_SEARCHBYTIME, tl_size + sizeof(dst_status)+ sizeof(sTimeCnt) ) != WEBBASE_ERR_RET_SUCCESS)
  {
    g_warning( "%s nf_webbase_send error[%d]!", __FUNCTION__, __LINE__);
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;

}

int webbase_packet_get_search_searchbytime(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_SEARCH_SEARCHBYTIME_SET	search;
  WEBBASE_SEARCH_SEARCHBYTIME_ELEM *ret_tl;
  WEBBASE_PACKET	   packet;	
  guint packet_len;
  guint write_len;
  guint vstype;
  gint  dst_status = 0;

  guint tl_size = 0;	                                                         
  guint tl_count = 0;	
  gint sTimeCnt = -1;
#ifdef __DEBUG_SEARCH	
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) +  sizeof(WEBBASE_SEARCH_SEARCHBYTIME_SET);

  memset(&search, 0x00, sizeof(WEBBASE_SEARCH_SEARCHBYTIME_SET));
  memcpy(&packet, buff_rcv, packet_len );
  memcpy(&search, packet.data, sizeof(WEBBASE_SEARCH_SEARCHBYTIME_SET) );

  if( search.count >= 1024 )                                                 
  {                                                                            
    g_warning("%s count overflow[%d]",__FUNCTION__, search.count);           
    return WEBBASE_ERR_RET_PARAMETER;                                             
  }                                                                            

  {                                                                            
    NF_TIMELINE_PARAM param;                                                 
    gchar *elem;	                                                         
    gboolean ret = 0;                                                        
    guint i = 0;                                                             
    GTimeVal SearchTime;

    memset( &param, 0x00, sizeof(param));                                    

    g_get_current_time(&(SearchTime));                                       
#ifdef _DEBUG_WEB 
    {
      time_t ltime;                                                            
      struct tm st_buff;                                                       
      struct tm *st = &st_buff;                                                

      ltime = (SearchTime.tv_sec);                                             
      localtime_r(&ltime, st);    

      g_message("%s starttime: %ld",__FUNCTION__, SearchTime.tv_sec); 					                                                     

      g_message("%s time_beg [%04d/%02d/%02d-%02d:%02d:%02d]", __FUNCTION__,   
          st->tm_year+1900, st->tm_mon+1, st->tm_mday,                     
          st->tm_hour, st->tm_min, st->tm_sec);
    }	
#endif
    dst_status = _webra_get_start_time(&SearchTime);

    if ( nf_sysdb_get_bool("sys.date.daylight") )
    {
      //g_message("%s SearchTime.tv_sec[%ld]", __FUNCTION__, SearchTime.tv_sec);

      if ( dst_status == DST_END_DAY )
      {
        param.count = 150;                                            
      }
      else 
      {
        param.count = search.count;                                     
      }                                            

      sTimeCnt = check_DST_time(SearchTime, dst_status);
    }
    else
    {
      param.count = search.count;
    }

    search.time_beg = SearchTime.tv_sec;

    param.time_begin.tv_sec = search.time_beg;		                     
    param.resolution = search.resolution;                                  
    param.max_channel = search.max_channel;                                
    param.split_channel = search.split_channel;		                     
    param.channel_mask = search.channel_mask;	      
    param.hide = 1;               

#ifdef __DEBUG_SEARCH
    g_message("%s time_begin[%d] resolution[%d] count[%d] max_channel[%d] split_channel[%d] channel_mask[0x%x] search.channel_mask[0x%x]", 
        __FUNCTION__, param.time_begin.tv_sec, param.resolution,  param.count, param.max_channel, param.split_channel, param.channel_mask, search.channel_mask);
#endif				                                                                 
    ret = nf_timeline_get( &param, &elem, NULL);                             
    if(ret == 0)
    {
      g_warning("%s nf_timeline_get() error ret[%d]",__FUNCTION__, ret);  
      return WEBBASE_ERR_RET_INTERNAL;                                      
    }                                                                        

    if( search.split_channel)                                              
      tl_count = 	param.count * search.max_channel;	                     
    else                                                                     
      tl_count = param.count;                                              

    tl_size = tl_count * sizeof(WEBBASE_SEARCH_SEARCHBYTIME_ELEM);		                 

#ifdef __DEBUG_SEARCH                                                                                 
    nf_debug_hexdump( elem,	tl_count);                                         
#endif		

    ret_tl = g_malloc0( tl_size );     
    if(!ret_tl)                                                              
    {
      g_warning("%s ret_tl error",__FUNCTION__);  
      g_free(elem);                                                        
      return WEBBASE_ERR_RET_INTERNAL;                                      
    }                                                                        

    for(i=0;i<tl_count;i++)
    {
      ret_tl[i].RTRes = elem[i] & 0x0f;   
    }
    g_free(elem);
  }

  memcpy( packet.data, &dst_status, sizeof(dst_status) );
  memcpy( packet.data+sizeof(dst_status), &sTimeCnt, sizeof(sTimeCnt) );
  memcpy( packet.data+sizeof(dst_status)+sizeof(sTimeCnt), ret_tl, tl_size );
  packet_len = sizeof(WEBBASE_HEADER) + tl_size + sizeof(dst_status)+ sizeof(sTimeCnt);

  g_free(ret_tl);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SEARCH_SEARCHBYTIME, tl_size + sizeof(dst_status)+ sizeof(sTimeCnt)) != WEBBASE_ERR_RET_SUCCESS)
  {
    g_warning( "%s nf_webbase_send error!", __FUNCTION__);
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;

}

static gboolean _webbase_eventlog_convert( NF_LOG_DATA *log_data, NF_LOG_DATA_OLD *old_data)
{

  GTimeVal tval;
  NF_POS_LOG_DATA *pos_log;
  
  int i = 0;

#if WEB_SUPPORT_AI == 1
  NF_DVA_LOG_DATA *dva_log;
#endif

#ifndef DMVA_IS_DUMMY
  ivca_rule_event_t *event;
#endif
  g_return_val_if_fail ( log_data != NULL, 0);
  g_return_val_if_fail ( old_data != NULL, 0);

  GUINT64_TO_GTIMEVAL( log_data->timestamp, tval);

  old_data->timestamp		= tval.tv_sec;
  old_data->timestampl    = tval.tv_usec/5000;

  old_data->type			= log_data->type;
  old_data->param1		= log_data->param1;
  old_data->param2		= log_data->param2;
  old_data->log_id		= log_data->log_id;

#ifndef DMVA_IS_DUMMY
  //strncpy(old_data->text, log_data->text, sizeof(log_data->text)-1 );
  if(old_data->type == LT_VCA){
    event = (ivca_rule_event_t *)&(log_data->text);
    g_message("%s %d [log_data->text] %d", __FUNCTION__, __LINE__, event->type);
    g_message("%s %d [log_data->text] %d", __FUNCTION__, __LINE__, event->type);
    g_message("%s %d [log_data->text] %d", __FUNCTION__, __LINE__, event->type);
    g_message("%s %d [log_data->text] %d", __FUNCTION__, __LINE__, event->type);
    g_message("%s %d [log_data->text] %d", __FUNCTION__, __LINE__, event->type);
    sprintf(old_data->text, "%d",event->type);
  } else if(old_data->type == LT_SYSTEM_POS){
    pos_log = (NF_POS_LOG_DATA *) & (log_data->text);
    sprintf(old_data->text, "%s", pos_log -> Text.text);
  }
#if WEB_SUPPORT_AI == 1
  else if(old_data->type == LT_DVA) {
    dva_log = (NF_DVA_LOG_DATA *) & (log_data->text);
    /* dvatext_translate_to_uxitem(log_data->text, old_data->text, sizeof(old_data->text)); */
    memcpy(old_data->text, log_data->text, sizeof(log_data->text));

    /* g_message("----- %s -----", __FUNCTION__); */
    /* g_message("name : %s", dva_log -> intrusion_detection.name); */
    /* g_message("confidence : %f", dva_log -> intrusion_detection.confidence); */
    /* g_message("bbox width : %f", dva_log -> intrusion_detection.bbox.width); */
    /* g_message("bbox height : %f", dva_log -> intrusion_detection.bbox.height); */
    /* g_message("bbox coords : %s", dva_log -> intrusion_detection.bbox.coords); */
  }
#endif
  else {
    snprintf(old_data->text, sizeof(old_data->text)-1, log_data->text);
    old_data->text[sizeof(old_data->text)-1] = '\0';
  }
  #else
  if(old_data->type == LT_SYSTEM_POS){
#if DVR_TYPE == DVR_TYPE_NVR || WEB_MODEL_TYPE == UTM2G || WEB_MODEL_TYPE == ATM || WEB_MODEL_TYPE == ANF || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ATM4G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ANF4G 
    pos_log = (NF_POS_LOG_DATA *) & (log_data->text);
    sprintf(old_data->text, "%s", pos_log -> Text.text);
#endif
  }
  else {
    snprintf(old_data->text, sizeof(old_data->text)-1, log_data->text);
    old_data->text[sizeof(old_data->text)-1] = '\0';
  }
#endif
  return 1;	
}


int webbase_packet_set_search_searchbyevent(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_PACKET	   packet;	
  guint packet_len;
  guint write_len;
  gint	send_size=0, data_size=0;	
  gint ret;

  char buff[ SIZE_LOG_BUFF ];
  DRREQ_GET_LOG			get_log;
  NF_LOG_PARAM 			param;
  NF_LOG_DATA				elem[MAX_LOG_CNT];

  // index of 'result_count' is 0 (start of buff)
  int	*result_count = (int *)&buff[0]; 
  // index of 'logTimedst' is 'result_count'
  WEBBASE_SEARCH_LOG_DST *logTimedst = (WEBBASE_SEARCH_LOG_DST *)&buff[sizeof(int)];
  // index of 'header' is ('result_count' + 'logTimedst')
  NF_LOG_RESULT_HEADER	*header = (NF_LOG_RESULT_HEADER	*)&buff[sizeof(int)+sizeof(WEBBASE_SEARCH_LOG_DST)];
  // index of 'elem_old[LOG_COUNT]' is ('result_count' + 'logTimedst' + 'header')
  NF_LOG_DATA_OLD	*elem_old = (NF_LOG_DATA_OLD *)&buff[sizeof(int)+sizeof(WEBBASE_SEARCH_LOG_DST)+sizeof(NF_LOG_RESULT_HEADER)];

  int i;
#ifdef __DEBUG_SEARCH
  g_message("%s IN", __FUNCTION__);
#endif	
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(DRREQ_GET_LOG);

  memset( &get_log, 0, sizeof(DRREQ_GET_LOG) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &get_log, packet.data, sizeof(DRREQ_GET_LOG) );

  memset(buff, 0x00, sizeof(buff));
  memset(elem, 0x00, sizeof(elem));
  memset(elem_old, 0x00, sizeof(elem_old));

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

    return WEBBASE_ERR_RET_PARAMETER;
  }

  memset(&param, 0x00, sizeof(NF_LOG_PARAM));

  param.mode = get_log.mode;
  if(param.mode == NF_LOG_PARAM_MODE_TIME) 
  { 
    param.time_begin.tv_sec = get_log.start_time;
    param.time_begin.tv_usec = get_log.start_time_sub*5000;
    param.time_end.tv_sec = get_log.end_time;
    param.time_end.tv_usec = get_log.end_time_sub*5000;
  }else{
    param.log_id = ( (guint64)get_log.log_id << 32ULL ) | get_log.log_id_sub; 
  }

  param.type_mask = 0;

  if (get_log.type_mask & WEBSVR_LOG_SETUP)
  {
    param.type_mask |= LC_SETUP;
  }

  if (get_log.type_mask & WEBSVR_LOG_MOTION)
  {
    param.type_mask |= LC_MOTION;
  }

  if (get_log.type_mask & WEBSVR_LOG_SMART)
  {
    param.type_mask |= LC_SMART;
  }

  if (get_log.type_mask & WEBSVR_LOG_SYSTEM)
  {
    param.type_mask |= LC_SYSTEM;
  }

  if (get_log.type_mask & WEBSVR_LOG_ALARM)
  {
    param.type_mask |= LC_ALARM;
  }

  if (get_log.type_mask & WEBSVR_LOG_VLOSS)
  {
    param.type_mask |= LC_VIDEO;
  }

  if (get_log.type_mask & WEBSVR_LOG_RECORD)
  {
    param.type_mask |= LC_RECORD;
  }

  if (get_log.type_mask & WEBSVR_LOG_NETWORK)
  {
    param.type_mask |= LC_NETWORK;
  }

  if (get_log.type_mask & WEBSVR_LOG_IPCAM)
  {
    param.type_mask |= LC_IPCAM;
  }

#if WEB_FEAT_USE_TAMPER
  if (get_log.type_mask & WEBSVR_LOG_TAMPER)
  {
    param.type_mask |= LC_TAMPER;
  }
#endif

  if (get_log.type_mask & WEBSVR_LOG_VA)
  {
    param.type_mask |= LC_VA;
  }

  if (get_log.type_mask & WEBSVR_LOG_POS)
  {
    param.type_mask |= LC_POS;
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
  //	param.channelMask = get_log.channel_mask;

#ifdef __DEBUG_SEARCH
  g_message("%s param.channelMask[0x%08x]",__FUNCTION__, get_log.channel_mask);
#endif

  memset( param.param1_mask, 0xff, sizeof(param.param1_mask) );	

  ret = nf_eventlog_get( &param, header, elem, NULL);

  if(ret == 0)
  {
    g_message("%s Result Count[%d] ", __FUNCTION__,ret);
    //return WEBBASE_ERR_RET_INTERNAL;
  }

  data_size = header->result_count * sizeof(NF_LOG_DATA_OLD);
  //'result_count(int)' + 'logTimedst(WEBBASE_SEARCH_LOG_DST)' + 'header(NF_LOG_RESULT_HEADER)' + data_size
  send_size = sizeof(int) + sizeof(WEBBASE_SEARCH_LOG_DST) + sizeof(NF_LOG_RESULT_HEADER) + data_size;

#ifdef __DEBUG_SEARCH
  g_message("%s header request[%d] result[%d] data[%d] send[%d]", __FUNCTION__,
      header->request_count, header->result_count,
      data_size, send_size);
#endif				

  for(i=0;i<header->result_count;i++)
  {
    _webbase_eventlog_convert( &elem[i], &elem_old[i]);

    if( (packet.header.code == WEBBASE_FIELD_SET_SEARCH_SEARCHBYEVENT) && nf_sysdb_get_bool("sys.date.daylight") )		
      logTimedst->dston[i] = nf_datetime_is_dst(elem_old[i].timestamp);

#ifdef __DEBUG_SEARCH
    g_message( "%s [%d] timestamp[%d] type[%d] p1[%d]p2[%d] log_id[%lld] text[%s]", 
        __FUNCTION__, i,
        elem_old[i].timestamp, elem_old[i].type, 
        elem_old[i].param1, elem_old[i].param2, elem_old[i].log_id, elem_old[i].text);
#endif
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

  *result_count = header->result_count;

  memcpy( packet.data, buff, send_size );

  packet_len = sizeof(WEBBASE_HEADER) + send_size;

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, 
        WEBBASE_FIELD_SET_SEARCH_SEARCHBYEVENT, send_size) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;	
}

int webbase_packet_get_search_searchbyevent(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_PACKET	   packet;	
  guint packet_len;
  WEBBASE_CAMTITLE		 cameratitle;	
  int i;
#ifdef __DEBUG_SEARCH
  g_message("%s IN", __FUNCTION__);
#endif	
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAMTITLE);

  memset( &cameratitle, 0x00, sizeof(WEBBASE_CAMTITLE) );

  for(i=0;i<NUM_ACTIVE_CH;i++)
  {
    char buf[128];
    char *cam_title;
    snprintf(buf, sizeof(buf), "cam.C%d.title", i);

    cam_title = nf_sysdb_get_str_nocopy(buf);
    if(cam_title == NULL)
    {
      g_warning("%s cam_title[%d] == NULL", __FUNCTION__, i);
      return WEBBASE_ERR_RET_INTERNAL;
    }

    snprintf( cameratitle.title[i], sizeof(cameratitle.title[i]), cam_title);

  }

  memcpy( packet.data, &cameratitle, sizeof(WEBBASE_CAMTITLE) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SEARCH_SEARCHBYEVENT, sizeof(WEBBASE_CAMTITLE)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;	
}

int webbase_packet_get_search_searchbyevent_dst(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_PACKET	   packet;	
  guint packet_len;
  guint write_len;
  guint ctime;
  guint isdst;

#ifdef __DEBUG_SEARCH	
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) +  sizeof(guint);

  memcpy(&packet, buff_rcv, packet_len );
  memcpy(&ctime, packet.data, sizeof(guint) );

  isdst = nf_datetime_is_dst(ctime);

  memcpy( packet.data, &isdst, sizeof(guint) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SEARCH_SEARCHBYEVENT_DST, sizeof(guint)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;	
}

#if DVR_TYPE == DVR_TYPE_NVR || WEB_MODEL_TYPE == UTM2G || WEB_MODEL_TYPE == ATM || WEB_MODEL_TYPE == ANF || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ANF4G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ATM4G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_UTM4G
int webbase_packet_set_search_searchbytextsearch(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  NF_POS_LOG_DATA *pos_log;
  NF_POS_LOG_PARAM pos_param;
  NF_POS_LOG_RESULT_HEADER log_header;

  WEBBASE_PACKET packet;
  WEBBASE_SEARCHBYTEXT search;
  WEBBASE_SEARCHBYTEXT_LOG *log;

  guint packet_len;
  int i, ret, send_size = 0;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SEARCHBYTEXT);

  memset(&search, 0, sizeof(WEBBASE_SEARCHBYTEXT));
  memcpy(&packet, buff_rcv, packet_len);
  memcpy(&search, packet.data, sizeof(WEBBASE_SEARCHBYTEXT));

  memset(&pos_param, 0, sizeof(NF_LOG_PARAM));
  pos_param.log_param.type_mask = LT_MASK_SYSTEM_POS;

  pos_param.log_param.time_begin.tv_sec = search.start_time;
  search.start_time = pos_param.log_param.time_begin.tv_sec;

  pos_param.log_param.time_end.tv_sec= search.end_time;
  search.end_time = pos_param.log_param.time_end.tv_sec;

  if(search.log_id_overflow > 0) {
    search.log_id += (search.log_id_overflow * 100000000);
  }

  if(search.direction == 1) {
    pos_param.log_param.direction = NF_LOG_PARAM_DIR_BACKWARD;
    pos_param.log_param.time_search = pos_param.log_param.time_end;
  }
  else {
    pos_param.log_param.direction = NF_LOG_PARAM_DIR_FORWARD;
    pos_param.log_param.time_search = pos_param.log_param.time_begin;
  }

  if(search.log_id == 0) {
    pos_param.log_param.mode = NF_LOG_PARAM_MODE_TIME;
    pos_param.log_param.log_id = -1;
  }
  else if(search.direction == 1) {
    pos_param.log_param.mode = NF_LOG_PARAM_MODE_LOGID;
    pos_param.log_param.log_id = search.log_id;
  }
  else {
    pos_param.log_param.mode = NF_LOG_PARAM_MODE_LOGID;
    pos_param.log_param.log_id = search.log_id;
  }

  pos_param.log_param.request_count = search.count;

  pos_param.search_cond = NF_POS_LOG_SEARCH_COND_NA;
  pos_param.match_case = search.match_case;
  pos_param.match_whole = search.match_whole;

  for(i = 0; i < WEB_NUM_VIDEO_CH; i++) {
    if(search.check_ch[i] == 1) {
      pos_param.log_param.param1_mask[LOG_P1_MASKOFS_SYSTEM_POS + i/8] |= (1<<((i%8)));
    }
    else {
      pos_param.log_param.param1_mask[LOG_P1_MASKOFS_SYSTEM_POS + i/8] &= ~(1<<((i%8)));
    }
  }
  
  memcpy(pos_param.search_str, search.search_str, sizeof(search.search_str));

  pos_log = g_malloc0(sizeof(NF_POS_LOG_DATA) * pos_param.log_param.request_count);
  log = g_malloc0(sizeof(WEBBASE_SEARCHBYTEXT_LOG) * pos_param.log_param.request_count);

  ret = nf_pos_eventlog_get(&pos_param, &log_header, pos_log);

  if(ret == 0) {
    g_message("%s Result Count[%d]", __FUNCTION__, ret);
  }



  for(i = 0; i < log_header.log_result_header.result_count; i++) {
    snprintf(log[i].text, sizeof(log[i].text)-1, "%s", pos_log[i].Text.text);
    log[i].text[sizeof(log[i].text)-1] = '\0';

    log[i].timestamp = pos_log[i].timestamp / 1000000000;
    log[i].ch = pos_log[i].chan;

    if(nf_datetime_is_dst(log[i].timestamp) && nf_sysdb_get_bool("sys.date.daylight")) {
      log[i].timestamp += 3600;
    }
    
    if(pos_log[i].log_id > 100000000) {
      log[i].log_id_overflow = pos_log[i].log_id / 100000000;
      log[i].log_id -= pos_log[i].log_id % 100000000;
    }
    else {
      log[i].log_id_overflow = 0;
      log[i].log_id = pos_log[i].log_id;
    }
  }

  send_size = sizeof(WEBBASE_SEARCHBYTEXT_LOG) * log_header.log_result_header.result_count;

  memcpy(packet.data, log, send_size);

  packet_len = sizeof(WEBBASE_HEADER) + send_size;

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_SEARCH_TEXT, send_size) != WEBBASE_ERR_RET_SUCCESS)
  {
    g_free(pos_log);
    g_free(log);
    return WEBBASE_ERR_RET_INTERNAL;
  }
  g_free(log);
  g_free(pos_log);
  return WEBBASE_ERR_RET_SUCCESS;
}
#endif
#if WEB_SUPPORT_AI == 1
int webbase_packet_set_search_dva(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_PACKET	   packet;
  guint packet_len;

  NF_LOG_DATA				*elem;

  DRREQ_GET_LOG			get_log;

	NF_DVA_LOG_PARAM param;
  NF_DVA_LOG_PARAM param_temp;
	NF_DVA_LOG_RESULT_HEADER header;

  unsigned long long ch = 0;
  int i = 0;

  int request_count;
  int result_count;
  int send_size;
  guint64 logid;
  int type = 0;

  int result;
  guint64 temp_start_time;
  guint64 temp_end_time;

  char convert_search_str[512];
  WEBBASE_DVA_LOG_DATA_LIST dva_log_list;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(DRREQ_GET_LOG) + sizeof(guint64);

  memset( &get_log, 0, sizeof(DRREQ_GET_LOG) );
  memcpy( &packet, buff_rcv, packet_len );
  
  memcpy( &get_log, packet.data, sizeof(DRREQ_GET_LOG) );
  memcpy( &logid, packet.data + sizeof(DRREQ_GET_LOG), sizeof(guint64));
  

  request_count = get_log.max_count;

  if(request_count <= 0) {
    request_count = 30;
  }
  g_message("[%s]request count : %d", __FUNCTION__, param.log_param.request_count);
  
  elem = g_malloc0(sizeof(NF_LOG_DATA) * request_count);
  
	memset(&param, 0, sizeof(NF_DVA_LOG_PARAM));
  memset(&param.log_param, 0, sizeof(NF_LOG_PARAM));

	param.log_param.type_mask = LT_MASK_DVA;

  for(ch = 0; ch < WEB_NUM_VIDEO_CH; ch++) {
    if((get_log.channel_mask & (1ULL << ch)) > 0) {
      param.log_param.param1_mask[LOG_P1_MASKOFS_DVA + ch/8] |= (1<<((ch%8)));
    }
    else {
      param.log_param.param1_mask[LOG_P1_MASKOFS_DVA + ch/8] &= ~(1<<((ch%8)));
    }

  }
  
  if(get_log.mode == DVA_INTRUSION_DETECTION) {
    param.dva_type_mask = (1 << DVA_INTRUSION_DETECTION);
    type = DVA_INTRUSION_DETECTION;
  }
  else if(get_log.mode == DVA_ILLEGAL_PARKING) {
    param.dva_type_mask = (1 << DVA_ILLEGAL_PARKING);
    type = DVA_ILLEGAL_PARKING;
  }



  else if(get_log.mode == DVA_LPR) {
    param.dva_type_mask = (1 << DVA_LPR);
    type = DVA_LPR;
  }
  else {
    param.dva_type_mask = (1 << DVA_INTRUSION_DETECTION);
    type = DVA_INTRUSION_DETECTION;
  }
	
	param.log_param.request_count = request_count;

  temp_start_time = get_log.start_time;
  temp_end_time = get_log.end_time;

  param.log_param.time_begin.tv_sec = get_log.start_time;
  //param.log_param.time_begin.tv_usec = get_log.start_time_sub * 1000;
  get_log.start_time = param.log_param.time_begin.tv_sec;
  //get_log.start_time_sub = param.log_param.time_begin.tv_usec;
  
  param.log_param.time_end.tv_sec = get_log.end_time;
  //param.log_param.time_end.tv_usec = get_log.end_time_sub * 1000;
  get_log.end_time = param.log_param.time_end.tv_sec;
  //get_log.end_time_sub = param.log_param.time_end.tv_usec;
  
  if(get_log.direction == 0) {
    g_message("Search DVA Direction : NF_LOG_PARAM_DIR_FORWARD");
    param.log_param.direction = NF_LOG_PARAM_DIR_FORWARD;
    param.log_param.time_search.tv_sec = get_log.start_time;
    //param.log_param.time_search.tv_usec = get_log.start_time_sub * 1000;
    
  }
  else {
    g_message("Search DVA Direction : NF_LOG_PARAM_DIR_BACKWARD");
    param.log_param.direction = NF_LOG_PARAM_DIR_BACKWARD;
    param.log_param.time_search.tv_sec = get_log.end_time;
    //param.log_param.time_search.tv_usec = get_log.end_time_sub * 1000;
  }

  g_message("[WebRA] Search DVA log begin : %ld", get_log.start_time);
  g_message("[WebRA] Search DVA log end : %ld", get_log.end_time);
  
  if(logid == 0) {
    param.log_param.mode = NF_LOG_PARAM_MODE_TIME;
    param.log_param.log_id = -1;

    /* g_message("Search DVA mode : NF_LOG_PARAM_MODE_TIME"); */
    /* g_message("Search DVA logid : %lld", param.log_param.log_id); */
    /* g_message("Search DVA search : %ld", get_log.start_time); */
  }
  else {
    param.log_param.mode = NF_LOG_PARAM_MODE_LOGID;
    param.log_param.log_id = logid;

    /* g_message("Search DVA mode : NF_LOG_PARAM_MODE_LOGID"); */
    /* g_message("Search DVA logid : %lld", param.log_param.log_id); */
    /* g_message("Search DVA search : %ld", get_log.end_time); */
  }


  g_message("[WebRA] search keyword input str : %s", get_log.param1mask);
  dvatext_translate_to_engitem(get_log.param1mask, convert_search_str, sizeof(convert_search_str));
  snprintf(param.search_str, sizeof(param.search_str), convert_search_str);
  
  g_message("[WebRA] search keyword convert str : %s", param.search_str);
  
  memcpy(&param_temp, &param, sizeof(NF_DVA_LOG_PARAM));
  result = nf_dva_eventlog_get(&param, &header, elem);

  result_count = header.log_result_header.result_count;
  
  for(i = 0; i < result_count; i++) {
    WEBBASE_DVA_LOG_DATA *temp = (WEBBASE_DVA_LOG_DATA *) & (elem[i].text);
    char name[64];
    GTimeVal tval;
    
    GUINT64_TO_GTIMEVAL(elem[i].timestamp, tval);

    dva_log_list.log_data[i].timestamp = tval.tv_sec;
    dva_log_list.log_data[i].timestampl = tval.tv_usec/5000;
    dva_log_list.log_data[i].type = elem[i].type;
    dva_log_list.log_data[i].param1 = elem[i].param1;
    dva_log_list.log_data[i].param2 = elem[i].param2;
    dva_log_list.log_data[i].log_id = elem[i].log_id;

    memcpy(&dva_log_list.log_data[i].dva_log, temp, sizeof(WEBBASE_DVA_LOG_DATA));

    if(type == 0) {
      memcpy(name, dva_log_list.log_data[i].dva_log.intrusion_detection.name, sizeof(dva_log_list.log_data[i].dva_log.intrusion_detection.name));
      dvatext_translate_to_uxitem(name, dva_log_list.log_data[i].dva_log.intrusion_detection.name, sizeof(dva_log_list.log_data[i].dva_log.intrusion_detection.name));
    }
    else if(type == 1) {
      memcpy(name, dva_log_list.log_data[i].dva_log.illegal_parking.name, sizeof(dva_log_list.log_data[i].dva_log.illegal_parking.name));
      dvatext_translate_to_uxitem(name, dva_log_list.log_data[i].dva_log.illegal_parking.name, sizeof(dva_log_list.log_data[i].dva_log.illegal_parking.name));
    }
    else if(type == 2) {
      memcpy(name, dva_log_list.log_data[i].dva_log.lpr.name, sizeof(dva_log_list.log_data[i].dva_log.illegal_parking.name));
      dvatext_translate_to_uxitem(name, dva_log_list.log_data[i].dva_log.lpr.name, sizeof(dva_log_list.log_data[i].dva_log.illegal_parking.name));
    }
    
    
    /* g_message("================================"); */
    /* g_message("%d name : %s", i, dva_log_list.log_data[i].dva_log.intrusion_detection.name); */
    /* g_message("%d confidence : %f", i, dva_log_list.log_data[i].dva_log.intrusion_detection.confidence); */
    /* g_message("%d timestamp : %lld", i, dva_log_list.log_data[i].timestamp); */
    /* g_message("%d bbox width : %f", (float)dva_log_list.log_data[i].dva_log.intrusion_detection.bbox.width); */
    /* g_message("%d bbox height : %f", (float)dva_log_list.log_data[i].dva_log.intrusion_detection.bbox.height); */

    /* g_message("%d bbox coords0 : %f", dva_log_list.log_data[i].dva_log.intrusion_detection.bbox.coords[0]); */
    /* g_message("%d bbox coords1 : %f", dva_log_list.log_data[i].dva_log.intrusion_detection.bbox.coords[1]); */
    /* g_message("%d bbox coords2 : %f", dva_log_list.log_data[i].dva_log.intrusion_detection.bbox.coords[2]); */
    /* g_message("%d bbox coords3 : %f", dva_log_list.log_data[i].dva_log.intrusion_detection.bbox.coords[3]); */
  }

  dva_log_list.count = result_count;
  dva_log_list.type = type;

  /* g_message("[%d]result_count : %d", __LINE__, result_count); */

  if(header.log_result_header.result_count < request_count) {
    header.log_id_last = 0;
  }
  else {
    NF_LOG_DATA *elem_temp;
    NF_DVA_LOG_RESULT_HEADER header_temp;

    elem_temp = g_malloc0(sizeof(NF_LOG_DATA) * param.log_param.request_count);

    param.log_param.mode = NF_LOG_PARAM_MODE_LOGID;
    param.log_param.log_id = header.log_id_last;

    result = nf_dva_eventlog_get(&param, &header_temp, elem_temp);

    /* g_message("log count : %d", header_temp.log_result_header.result_count); */
    /* g_message("next result : %d", result); */
    /* g_message("Request count : %d", param.log_param.request_count); */
  
    if(header_temp.log_result_header.result_count <= 0) {
      /* g_message("======= %d ========tt", __LINE__); */
      header.log_id_last = 0;
    }

    free(elem_temp);
  }

  send_size = sizeof(WEBBASE_DVA_LOG_DATA_LIST) + sizeof(NF_DVA_LOG_RESULT_HEADER);
  memcpy(packet.data, &dva_log_list, sizeof(WEBBASE_DVA_LOG_DATA_LIST));
  memcpy(packet.data + sizeof(WEBBASE_DVA_LOG_DATA_LIST), &header, sizeof(NF_DVA_LOG_RESULT_HEADER));

  packet_len = sizeof(WEBBASE_HEADER) + send_size;

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_SEARCH_DVA, send_size) != WEBBASE_ERR_RET_SUCCESS)
  {
    free(elem);
    return WEBBASE_ERR_RET_INTERNAL;
  }
  
  free(elem);

  return WEBBASE_ERR_RET_SUCCESS;
}
#endif



int webbase_packet_get_search_event_va(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_HEADER packet_header;
  WEBBASE_PACKET packet;
  guint packet_len=0;

  WEBBASE_SEARCH_EVENT_VA search_input_param;
  WEBBASE_SEARCH_EVENT_VA_RESULT search_result;
  guint64 last_log_id=0;

  /* NF_LOG_RESULT_HEADER evt_header; */
  /* NF_LOG_PARAM 			evt_param; */
  /* NF_LOG_DATA	elem[30]; */

  int type_mask = 0;
  int ret = 0;

  int i = 0, j = 0;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SEARCH_EVENT_VA);

  memset(&packet, 0x00, sizeof(WEBBASE_PACKET));
  memset(&packet_header, 0x00, sizeof(WEBBASE_HEADER));

  memset(&search_input_param, 0x00, sizeof(WEBBASE_SEARCH_EVENT_VA));
  memset(&search_result, 0x00, sizeof(WEBBASE_SEARCH_EVENT_VA_RESULT));

  /* memset(&evt_header, 0x00, sizeof(NF_LOG_RESULT_HEADER)); */
  /* memset(&evt_param, 0x00, sizeof(NF_LOG_PARAM)); */

  memcpy(&packet, buff_rcv, packet_len);
  memcpy(&packet_header, buff_rcv, sizeof(WEBBASE_HEADER));
  memcpy(&search_input_param, packet.data, sizeof(WEBBASE_SEARCH_EVENT_VA));


  // TODO: Rewrite tpye mask...
  if (packet_header.code == WEBBASE_FIELD_GET_SEARCH_EVENT_VA) {
    type_mask |= LT_MASK_VCA;
  }
  type_mask |= LT_MASK_DVA;

  last_log_id = _get_ai_event_log(search_input_param, &search_result, type_mask);

  snprintf(search_result.next_logid, sizeof(search_result.next_logid), "%lu", last_log_id);

  g_message("result count[%d], next_logid[%s]", search_result.log_count, search_result.next_logid);

  memcpy(packet.data, &search_result, sizeof(WEBBASE_SEARCH_EVENT_VA_RESULT));
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SEARCH_EVENT_VA_RESULT);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, 
                      WEBBASE_FIELD_GET_SEARCH_EVENT_VA, sizeof(WEBBASE_SEARCH_EVENT_VA_RESULT)) != WEBBASE_ERR_RET_SUCCESS)
    {
      return WEBBASE_ERR_RET_INTERNAL;
    }
  return WEBBASE_ERR_RET_SUCCESS;	

  /* _convert_eventlog_param(&search_input_param, &evt_param, type_mask); */

  /* ret = nf_eventlog_get(&evt_param, &evt_header, elem, NULL); */

  /* if(ret == 0) { */
  /*   g_message("%s Result Count[%d] ", __FUNCTION__,ret); */
  /* } */

  /* for(i = 0; i < evt_header.result_count; i++) { */
    
  /* } */
      
}

#if WEB_SUPPORT_AI == 1
int webbase_packet_get_search_event_ai2(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_HEADER packet_header;
  WEBBASE_PACKET packet;
  guint packet_len=0;

  WEBBASE_SEARCH_EVENT_VA search_input_param;
  WEBBASE_SEARCH_EVENT_VA_RESULT search_result;
  guint64 last_log_id=0;

  int type_mask = 0;
  int ret = 0;

  int i = 0, j = 0;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SEARCH_EVENT_VA);

  memset(&packet, 0x00, sizeof(WEBBASE_PACKET));
  memset(&packet_header, 0x00, sizeof(WEBBASE_HEADER));

  memset(&search_input_param, 0x00, sizeof(WEBBASE_SEARCH_EVENT_VA));
  memset(&search_result, 0x00, sizeof(WEBBASE_SEARCH_EVENT_VA_RESULT));

  memcpy(&packet, buff_rcv, packet_len);
  memcpy(&packet_header, buff_rcv, sizeof(WEBBASE_HEADER));
  memcpy(&search_input_param, packet.data, sizeof(WEBBASE_SEARCH_EVENT_VA));

  if (packet_header.code == WEBBASE_FIELD_GET_SEARCH_EVENT_AI2) {
    type_mask |= LT_MASK_VCA;
  }
  type_mask |= LT_MASK_DVA;

  last_log_id = _get_ai_event_log2(search_input_param, &search_result, type_mask);

  snprintf(search_result.next_logid, sizeof(search_result.next_logid), "%llu", last_log_id);

  g_message("result count[%d], next_logid[%s]", search_result.log_count, search_result.next_logid);

  memcpy(packet.data, &search_result, sizeof(WEBBASE_SEARCH_EVENT_VA_RESULT));
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SEARCH_EVENT_VA_RESULT);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, 
                      WEBBASE_FIELD_GET_SEARCH_EVENT_AI2, sizeof(WEBBASE_SEARCH_EVENT_VA_RESULT)) != WEBBASE_ERR_RET_SUCCESS)
    {
      return WEBBASE_ERR_RET_INTERNAL;
    }
  return WEBBASE_ERR_RET_SUCCESS;	
}

int webbase_packet_get_search_ai(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_HEADER packet_header;
  WEBBASE_PACKET packet;
  guint packet_len=0;

  WEBBASE_SEARCH_GENERIC_AI search_input_param;
  WEBBASE_SEARCH_GENERIC_AI_RESULT search_result;
  guint64 last_log_id=0;

  int ret = 0;
  int i = 0, j = 0;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SEARCH_GENERIC_AI);

  memset(&packet, 0x00, sizeof(WEBBASE_PACKET));
  memset(&packet_header, 0x00, sizeof(WEBBASE_HEADER));

  memset(&search_input_param, 0x00, sizeof(WEBBASE_SEARCH_GENERIC_AI));
  memset(&search_result, 0x00, sizeof(WEBBASE_SEARCH_GENERIC_AI_RESULT));

  memcpy(&packet, buff_rcv, packet_len);
  memcpy(&packet_header, buff_rcv, sizeof(WEBBASE_HEADER));
  memcpy(&search_input_param, packet.data, sizeof(WEBBASE_SEARCH_GENERIC_AI));

  _get_ai_event_log3(search_input_param, &search_result);

  memcpy(packet.data, &search_result, sizeof(WEBBASE_SEARCH_GENERIC_AI_RESULT));
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SEARCH_GENERIC_AI_RESULT);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, 
                      WEBBASE_FIELD_GET_SEARCH_AI, sizeof(WEBBASE_SEARCH_GENERIC_AI_RESULT)) != WEBBASE_ERR_RET_SUCCESS)
    {
      return WEBBASE_ERR_RET_INTERNAL;
    }
  return WEBBASE_ERR_RET_SUCCESS;	
}


int webbase_packet_get_search_event_va2(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  // this api is copied from webbase_packet_set_search_searchbyevent.
  // if you want to debugging this api, reference original api.
  WEBBASE_HEADER     packet_header;
  WEBBASE_PACKET	   packet;	
  WEBBASE_SEARCH_EVENT_VA			search_condition;
  WEBBASE_SEARCH_EVENT_VA_RESULT     search_result;
  NF_LOG_RESULT_HEADER header;
  NF_LOG_PARAM 			param;
  
  WEBBASE_DVA_LOG_DATA  log_data_dlva;
  ivca_rule_event_t     log_data_vca;
  ai_rule_event_t       log_data_ai;

  NF_LOG_DATA	elem[30];
  NF_LOG_INFO log_info;
  GTimeVal tval;

  guint packet_len=0, write_len=0;
  gint	send_size=0, data_size=0, ret=0;
  int index_for_log=0, index_for_struct=0;
  
  guint64 log_id=0;
  guint64 last_log_id=0;

  //***  json encode information
  char *search_keyword = NULL;
  char *search_topic = NULL;
  char encode_result[4096];
  int ret_len=0;
  int log_type=-1;
  gboolean is_exist_data=FALSE;
  //***  json encode information

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SEARCH_EVENT_VA);

  // initializing
  memset(&packet, 0x00, sizeof(WEBBASE_PACKET));
  memset(&packet_header, 0x00, sizeof(WEBBASE_HEADER));

  memset(&search_result, 0x00, sizeof(WEBBASE_SEARCH_EVENT_VA_RESULT));
  memset(&search_condition, 0x00, sizeof(WEBBASE_SEARCH_EVENT_VA));
  memset(&header, 0x00, sizeof(NF_LOG_RESULT_HEADER));
  memset(&param, 0x00, sizeof(NF_LOG_PARAM));
  
  memset(&log_data_dlva, 0x00, sizeof(WEBBASE_DVA_LOG_DATA));
  memset(&log_data_vca, 0x00, sizeof(ivca_rule_event_t));
  memset(&log_data_ai, 0x00, sizeof(ai_rule_event_t));

  memset(&log_info, 0x00, sizeof(NF_LOG_INFO));

  // fetch actual data from received buffer
  memcpy(&packet, buff_rcv, packet_len);
  memcpy(&packet_header, buff_rcv, sizeof(WEBBASE_HEADER));
  memcpy(&search_condition, packet.data, sizeof(WEBBASE_SEARCH_EVENT_VA));

  if( search_condition.max_count > 30 )
  {
    return WEBBASE_ERR_RET_PARAMETER;
  }

  //convert log_id(string) to log_id(unsigned int 64)
  log_id = g_ascii_strtoull(search_condition.search_logid, NULL, 10);

  // set seraching parameter
  if(log_id > 0) {
    param.mode = NF_LOG_PARAM_MODE_LOGID;
    param.log_id = log_id;
  } else {
    param.mode = NF_LOG_PARAM_MODE_TIME;
    param.log_id = -1;
  }

  param.time_begin.tv_sec = search_condition.start_time;
  param.time_begin.tv_usec = search_condition.start_time_sub*5000;

  if (search_condition.end_time == 0) {
    param.time_end.tv_sec = search_condition.start_time + (1*60*10);
    param.time_end.tv_usec = search_condition.end_time_sub*5000;
  } else {
    param.time_end.tv_sec = search_condition.end_time;
    param.time_end.tv_usec = search_condition.end_time_sub*5000;
  }

  param.type_mask = 0;
  if (packet_header.code == WEBBASE_FIELD_GET_SEARCH_EVENT_VA) {
    param.type_mask |= LT_MASK_VCA;
  }
  param.type_mask |= LT_MASK_DVA;

  param.direction = search_condition.direction;
  param.channelMask = search_condition.channel_mask;
  param.request_count = 30; // EVENT VA MAX COUNT IS 30
  memset(param.param1_mask, 0xff, sizeof(param.param1_mask));

  g_message("%s %d start_time: %d", __FUNCTION__, __LINE__, param.time_begin.tv_sec);
  g_message("%s %d start_time(u): %d", __FUNCTION__, __LINE__, param.time_begin.tv_usec);
  g_message("%s %d end_time: %d", __FUNCTION__, __LINE__, param.time_end.tv_sec);
  g_message("%s %d end_time(u): %d", __FUNCTION__, __LINE__, param.time_end.tv_usec);

  g_message("%s %d mode: %d", __FUNCTION__, __LINE__, param.mode);
  g_message("%s %d hide: %d", __FUNCTION__, __LINE__, param.hide);
  g_message("%s %d log_id: %llu", __FUNCTION__, __LINE__, param.log_id);
  g_message("%s %d request_count: %d", __FUNCTION__, __LINE__, param.request_count);
  g_message("%s %d type_mask: %u", __FUNCTION__, __LINE__, param.type_mask);
  g_message("%s %d channelMask: 0x%08x", __FUNCTION__, __LINE__, param.channelMask);
  g_message("%s %d param1_mask: %s", __FUNCTION__, __LINE__, param.param1_mask);

  ret = nf_eventlog_get( &param, &header, elem, NULL); // get log data

  if(ret == 0)
  {
    g_message("%s Result Count[%d] ", __FUNCTION__,ret);
    //return WEBBASE_ERR_RET_INTERNAL;
  }

  //search keyword/search topic setting
  if(strnlen(search_condition.search_keyword, sizeof(search_condition.search_keyword)) == 0) {
    search_keyword = NULL;
  } else {
    search_keyword = search_condition.search_keyword;
  }

  if(strnlen(search_condition.search_topic, sizeof(search_condition.search_topic)) == 0) {
    search_topic = NULL;
  } else {
    search_topic = search_condition.search_topic;
  }

  g_message("%s %d header.result_count: %d", __FUNCTION__, __LINE__, header.result_count);
  g_message("%s %d search_keyword: %s", __FUNCTION__, __LINE__, search_keyword);
  g_message("%s %d search_topic: %s", __FUNCTION__, __LINE__, search_topic);
  g_message("%s %d ret %d", __FUNCTION__, __LINE__, ret);

  for(index_for_log=0, index_for_struct=0; index_for_log<(header.result_count); index_for_log++) // parsing... log data is exist in array 'elem'
  {
    ret_len = 0;
    log_type = -1;
    is_exist_data = FALSE; //TRUE: data is exist, FALSE: data is NOT exist.
    memset(&log_data_dlva, 0x00, sizeof(WEBBASE_DVA_LOG_DATA));
    memset(&log_data_vca, 0x00, sizeof(ivca_rule_event_t));
    memset(&log_data_ai, 0x00, sizeof(ai_rule_event_t));
    memset(encode_result, 0x00, sizeof(encode_result));

    memset(&log_info, 0x00, sizeof(NF_LOG_INFO));
    memset(&tval, 0x00, sizeof(GTimeVal));

    if (elem[index_for_log].type == LT_VCA) { //CLASSIC VA DETECTION
      g_message("[DEBUG] %s %d VCA log find.", __FUNCTION__, __LINE__);
      memcpy(&log_data_vca, elem[index_for_log].text, sizeof(log_data_vca)); //fetch ivca rule data from NF_LOG_DATA.text

      //info setting
      log_type=-1;
      log_info.ch = log_data_vca.ch;
      log_info.timestamp = log_data_vca.timestamp;
      log_info.timestampl = 0;
    } else { //elem[index_for_log].type == LT_DVA
      if (elem[index_for_log].param2 == DVA_AI_DETECTION) { //AI DETECTION
        g_message("[DEBUG] %s %d DVA_AI_DETECTION log find.", __FUNCTION__, __LINE__);
        memcpy(&log_data_ai, elem[index_for_log].text, sizeof(log_data_ai)); //fetch ivca rule data from NF_LOG_DATA.text
        
        log_type=log_data_ai.type;
        log_info.ch = log_data_ai.ch;
        log_info.timestamp = log_data_ai.timestamp;
        log_info.timestampl = log_data_ai.timestampl;
      } else if (elem[index_for_log].param2 == DVA_INTRUSION_DETECTION || elem[index_for_log].param2 == DVA_ILLEGAL_PARKING) { //BUILT-IN/ILLEGAL PARKING
        g_message("[DEBUG] %s %d DVA_ILLEGAL_PARKING log find.", __FUNCTION__, __LINE__);
        memcpy(&log_data_dlva, elem[index_for_log].text, sizeof(log_data_dlva)); //fetch ivca rule data from NF_LOG_DATA.text

        GUINT64_TO_GTIMEVAL(elem[index_for_log].timestamp, tval);

        log_type=elem[index_for_log].type;
        log_info.ch = elem[index_for_log].param1;
        log_info.timestamp = tval.tv_sec;
        log_info.timestampl = tval.tv_usec/5000;
      }
    } 
    is_exist_data=nf_meta_make_base64json(log_type,                  //type
                                          log_info,                  //log info
                                          elem[index_for_log].text,  //source data(ivca_rule_event_t)
                                          encode_result,             //encoded_result
                                          &ret_len,                  //length of encode result
                                          search_keyword,            //search keyword or NULL(keyword is not exist if this param is NULL)
                                          search_topic);             //search topic or NULL(topic is not exist if this param is NULL.)

    g_message("%s %d is exist data? :%d", __FUNCTION__, __LINE__, is_exist_data);

    if(is_exist_data == TRUE) {
      snprintf(search_result.encode_data[index_for_struct], sizeof(search_result.encode_data[index_for_struct]), "%s", encode_result);
      search_result.log_ch[index_for_struct] = log_info.ch;

      index_for_struct++;
      last_log_id = elem[index_for_log].log_id;
    }

  }

  search_result.log_count = index_for_struct;
  snprintf(search_result.next_logid, sizeof(search_result.next_logid), "%llu", last_log_id);

  memcpy(packet.data, &search_result, sizeof(WEBBASE_SEARCH_EVENT_VA_RESULT));
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SEARCH_EVENT_VA_RESULT);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, 
        WEBBASE_FIELD_GET_SEARCH_EVENT_VA, sizeof(WEBBASE_SEARCH_EVENT_VA_RESULT)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;	
}

int webbase_packet_get_search_ai_group(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_PACKET	   packet;

  WEBBASE_SEARCH_AI_GROUP_LIST list;
  guint packet_len;

  int req_type = 0;
  char buf[128];

  int ch;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(int);

  memset(&list, 0x00, sizeof(WEBBASE_SEARCH_AI_GROUP_LIST));


  memcpy(&packet, buff_rcv, packet_len);
  memcpy(&req_type, packet.data, sizeof(int));

  list.request_option = req_type;

  
  
  if(req_type == 0 || req_type == 1) {
    for(ch = 0; ch < WEB_NUM_VIDEO_CH; ch++) {
      memset(buf, 0x00, sizeof(buf));
      snprintf(buf, sizeof(buf), "cam.dvabx.face.rule.R%d.Z0.group_filter", ch);

      snprintf(list.fr_grp_list[ch], sizeof(list.fr_grp_list[ch]), "%s", nf_sysdb_get_str_nocopy(buf));
    }
  }

  if(req_type == 0 || req_type == 2) {
    int i = 0;

    for(i = 0; i < 9; i++) {
      memset(buf, 0x00, sizeof(buf));
      nf_sql_search_lpr_group_from_id(i, buf, sizeof(buf));
      snprintf(list.lpr_grp_list[i], sizeof(list.fr_grp_list[i]), "%s", buf);
    }
  }

  memcpy(packet.data, &list, sizeof(WEBBASE_SEARCH_AI_GROUP_LIST));

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY,
                      WEBBASE_FIELD_GET_SEARCH_AI_GROUP, sizeof(WEBBASE_SEARCH_AI_GROUP_LIST)) != WEBBASE_ERR_RET_SUCCESS) {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  
  return WEBBASE_ERR_RET_SUCCESS;	
}

#endif
