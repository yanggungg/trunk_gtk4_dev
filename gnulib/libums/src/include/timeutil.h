#ifndef __TIMEUTIL_H__
#define __TIMEUTIL_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int calc_days_unix(char *);
int calc_days(char *);
int htime2unixtime(char *);
int unixtime_to_yyyymmddhhmmss(int, char *);
int unixtime_to_yyyymmdd(int, char *);
int unixtime_to_yymmddhh(int, char *);
int unixtime_to_yymmdd(int, char *);
int unixtime_to_hh(int, char *);

#endif
