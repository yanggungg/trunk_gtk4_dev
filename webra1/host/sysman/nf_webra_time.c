#include "nf_webra_time.h"
/*************************************************************************************
 * DST Time
 * ***********************************************************************************/
gboolean nf_datetime_is_dst( time_t tick)
{
	struct tm cur_cal_time;
	
	localtime_r(&tick, &cur_cal_time);	
			
	if( cur_cal_time.tm_isdst  )
		return 1;		
	else
		return 0;
}

gint nf_get_dst()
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

static void prvStTimeSubtractHMS(struct tm *stTime, gint hour, gint min, gint sec)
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


time_t GET_DST_INTERVAL()
{
	GTimeVal tvCur;

	struct tm stCur;

	time_t tReal;
	time_t tDST;

	time_t interval = 0;

	gint i;


	g_get_current_time(&tvCur);
	stCur = *LOCALTIME_R(&(tvCur.tv_sec));

	if(stCur.tm_isdst)
	{
		tDST = tvCur.tv_sec;
		
		stCur.tm_isdst = 0;
		tReal = mktime(&stCur);

		interval = tReal - tDST;

		return interval;
	}


	for(i=0; i<12; i++)
	{
		stCur.tm_mon = i;

		tDST = mktime(&stCur);
		stCur = *LOCALTIME_R(&tDST);

		if(stCur.tm_isdst)
			break;
	}

	if(i>=12)
	{
		g_warning("It is not used Daylight Saving Time Rule at current locale..");
		return 0;
	}

	stCur.tm_isdst = 0;
	tReal = mktime(&stCur);

	interval = tReal - tDST;

	return interval;
}

struct tm* NFLOCALTIME(time_t *ttime)
{
	static struct tm stTime;
	gint db_isdst;

	memset(&stTime, 0, sizeof(struct tm));

	stTime = *LOCALTIME_R(ttime);

	if(stTime.tm_isdst)
	{
		struct tm stTime_temp;
		time_t ttime_temp = 0;
		time_t real_time = 0;

		db_isdst = nf_get_dst();

		if(!db_isdst)
		{
			time_t time_gab=0;
			gint hour=0, min=0, sec=0, temp=0;

			ttime_temp = *ttime;
			stTime_temp = stTime;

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

			prvStTimeSubtractHMS(&stTime, hour, min, sec);
			stTime.tm_isdst = 0;
		}
	}

	return &stTime;
}


struct tm *LOCALTIME_R(time_t *ttime)
{
    struct tm stTime;

    memset(&stTime, 0x00, sizeof(stTime));
    localtime_r(ttime, &stTime);
    return &stTime;
}

struct tm* NFLOCALTIME_TV(GTimeVal tv)
{
	static struct tm *ret;

	ret = NFLOCALTIME(&(tv.tv_sec));

	return ret;
}

time_t NFMKTIME(struct tm *stime, gint isdst)
{
	time_t ret;
	struct tm temp;

	temp = *stime;

	temp.tm_isdst = isdst;
	ret = mktime(&temp);

	return ret;
}


//static gint prvGetStartTime(GTimeVal *tv)
gint nfutil_get_start_time(GTimeVal *tv)
{
	GTimeVal tv_temp;
	struct tm stTime1;
	gint dst_day;

	tv->tv_usec = 0;

	memset(&tv_temp, 0, sizeof(GTimeVal));
	memset(&stTime1, 0, sizeof(struct tm));

	tv_temp = *tv;
	stTime1 = *NFLOCALTIME(&(tv_temp.tv_sec));

	dst_day = nfutil_check_DST_day(tv_temp); 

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

//static void prvGetStartDateTime(GTimeVal *tv)
void nfutil_get_start_datetime(GTimeVal *tv)
{
	GTimeVal tv_temp;
	time_t ttime;
	struct tm stTime1;
	struct tm stTime2;
	gint prev_mon;
	gint i;

	tv->tv_usec = 0;

	memset(&tv_temp, 0, sizeof(GTimeVal));
	memset(&stTime1, 0, sizeof(struct tm));
	memset(&stTime2, 0, sizeof(struct tm));

	ttime = tv->tv_sec;
	stTime1 = *NFLOCALTIME(&ttime);

	ttime -= (86400*stTime1.tm_mday);
	stTime2 = *NFLOCALTIME(&ttime);

	if(stTime1.tm_mon != stTime2.tm_mon)
		ttime += 86400;

	tv_temp.tv_sec = ttime;
	stTime2 = *NFLOCALTIME(&ttime);

	switch(nfutil_check_DST_day(tv_temp))
	{
		case DST_NORMAL_DAY:
		case DST_DST_DAY:
			if(stTime2.tm_mday > 1)
				ttime -=  86400;
			break;

		case DST_START_DAY:
			if(stTime2.tm_isdst)
			{
				if(stTime2.tm_mday > 1)
					ttime -= 86400;
				ttime += 3600;
			}
			else
			{
				if(stTime2.tm_mday > 1)
					ttime -=  86400;
			}
			break;

		case DST_END_DAY:
			if(!(stTime2.tm_isdst))
				ttime -= 3600;
			break;

		default:
			break;
	}

	ttime -= (stTime2.tm_hour*3600);
	ttime -= (stTime2.tm_min)*60;
	ttime -= stTime2.tm_sec;

	tv->tv_sec = ttime;
}

//static gint prvCheckDSTDay(GTimeVal tv)
gint nfutil_check_DST_day(GTimeVal tv)
{
	gint ret = DST_NORMAL_DAY;

	time_t ttime;
	struct tm stTime;
	struct tm stPrev;

	gint cnt = 0;
	gint i;

	ttime = tv.tv_sec;
	stTime = *NFLOCALTIME(&ttime);

	i = stTime.tm_hour;

	cnt = 0;
	stPrev = stTime;
	ttime -= ((i+1)*3600);

	while(1)
	{
		stTime = *NFLOCALTIME(&ttime);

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
			tmp_stTime = *NFLOCALTIME(&tmp_ttime);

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
		stTime = *NFLOCALTIME(&ttime);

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
				stTime = *NFLOCALTIME(&ttime);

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

