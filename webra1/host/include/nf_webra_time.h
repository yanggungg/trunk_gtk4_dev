#ifndef __NF_WEBRA_TIME_H__
#define __NF_WEBRA_TIME_H__

#include "nf_webra.h"

#include "nf_webra_time.h"

/*************************************************************************************
 * DST Time
 * ***********************************************************************************/
#define	DST_NORMAL_DAY	(0)
#define	DST_DST_DAY		(1)
#define	DST_START_DAY	(2)
#define	DST_END_DAY		(3)

gboolean nf_datetime_is_dst( time_t tick);
gint nf_get_dst();
//time_t GET_DST_INTERVAL();
struct tm* NFLOCALTIME(time_t *ttime);
struct tm *LOCALTIME_R(time_t *ttime);
struct tm* NFLOCALTIME_TV(GTimeVal tv);
time_t NFMKTIME(struct tm *stime, gint isdst);
gint nfutil_get_start_time(GTimeVal *tv);
void nfutil_get_start_datetime(GTimeVal *tv);
gint nfutil_check_DST_day(GTimeVal tv);
#endif
