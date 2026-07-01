#include "timeutil.h"

#define ISYUN(y4)   (((!(y4%4) && (y4%100)) || !(y4%400)) ? 1 : 0)
#define ISYMD(y,m,d) (((y>0) && (m>0 && m <13) && (d>0 && d<32)) ? 1: 0)


int monthdays[2][12] = {
	{31,28,31,30,31,30,31,31,30,31,30,31},
	{31,29,31,30,31,30,31,31,30,31,30,31}
};


/* Unix date 내부표현 기준일 1970/01/01 00:00부터 날짜수 구함 */
int calc_days_unix(char *ymdstr) /* int yymmdd or yyyymmdd */
{
	int cdays,unix_sdays;

	unix_sdays =
	1969 * 365 + 1969 / 4 - 1969 / 100 + 1969 / 400;

	cdays = calc_days(ymdstr);
	if (cdays < 0)  return -1;
	/* 1년 1월 1일 00:00 기준 */
	cdays -= 1;
	return  cdays - unix_sdays;
}


/* 기준일 0000/00/00 00:00부터 날짜수 구함 */
int calc_days(char *ymdstr)
{
	int yymmdd,yy,mm,dd,cdays;
	int i,yun;

	yymmdd = atoi(ymdstr);
	yy = yymmdd/10000;
	mm = (yymmdd%10000)/100;
	dd = yymmdd%100;
	if (!ISYMD(yy,mm,dd))	return -1;
	if (yy < 100) yy += 1900;

	i = yy - 1;					/* 당해년도 윤년은 월별계산으로 */
	cdays = i * 365 + i / 4 - i / 100 + i / 400;	/* 전년까지 */
	yun = ISYUN(yy);

	for(i = 0;i < mm - 1;i++)	/* 전월까지 */
		cdays += monthdays[yun][i];

	cdays += dd;				/* 금월 일  */

	return  cdays;
}


/*
 *@param 	char*	yyyymmddhhmmss
 */
int htime2unixtime(char *str)
{
	int days, hours, minutes, seconds;
	char ymdstr[8+1];
	char *p;
	char tmp[3];

	/* 한국시각을 보정한다 (9 시간) */
	int CORRECTION = 9 * 60 * 60;

	p = str;
	memset  ( ymdstr, 0x00, sizeof(ymdstr));
	strncpy( ymdstr, str, 8);
	p = p + 8;

	memset ( tmp, 0x00, sizeof(tmp));
	strncpy(tmp, p, 2);
	hours = atoi(tmp);
	p = p + 2;

	memset ( tmp, 0x00, sizeof(tmp));
	strncpy(tmp, p, 2);
	minutes = atoi(tmp);
	p = p + 2;

	memset ( tmp, 0x00, sizeof(tmp));
	strncpy(tmp, p, 2);
	seconds = atoi(tmp);

	days = 	calc_days_unix(ymdstr);

	seconds = (days * 24 * 60 * 60) + (hours * 60 * 60 ) + (minutes * 60) + seconds - CORRECTION;


	return (seconds);
}


int unixtime_to_yyyymmddhhmmss(int unixtime, char *yyyymmddhhmmss)
{
	struct tm *convtime;

	if( !unixtime ) time((time_t *) &unixtime );
	convtime = localtime((time_t *)&unixtime);
	sprintf(yyyymmddhhmmss,"%04d%02d%02d%02d%02d%02d",
		convtime->tm_year + 1900, convtime->tm_mon+1, convtime->tm_mday,
		convtime->tm_hour, convtime->tm_min, convtime->tm_sec );
	return 0;
}


int unixtime_to_yyyymmdd(int unixtime, char *yyyymmdd)
{
	struct tm *convtime;

	if( !unixtime ) time((time_t *) &unixtime );
	convtime = localtime((time_t *)&unixtime);
	sprintf(yyyymmdd,"%04d%02d%02d",
		convtime->tm_year + 1900,convtime->tm_mon+1,convtime->tm_mday);
	return 0;
}


int unixtime_to_yymmddhh(int unixtime, char *yymmddhh)
{
	struct tm *convtime;

	if( !unixtime ) time((time_t *) &unixtime );
	convtime = localtime((time_t *)&unixtime);
	sprintf(yymmddhh,"%02d%02d%02d%02d",
		convtime->tm_year - 100, convtime->tm_mon+1, convtime->tm_mday, convtime->tm_hour);
	return 0;
}


int unixtime_to_yymmdd(int unixtime, char *yymmdd)
{
	struct tm *convtime;

	if( !unixtime ) time((time_t *) &unixtime );
	convtime = localtime((time_t *)&unixtime);
	sprintf(yymmdd,"%02d%02d%02d",
		convtime->tm_year - 100, convtime->tm_mon+1, convtime->tm_mday);
	return 0;
}


int unixtime_to_hh(int unixtime, char *hh)
{
	struct tm *convtime;

	if( !unixtime ) time((time_t *) &unixtime );
	convtime = localtime((time_t *)&unixtime);
	sprintf(hh,"%02d",
		convtime->tm_hour);
	return 0;
}
