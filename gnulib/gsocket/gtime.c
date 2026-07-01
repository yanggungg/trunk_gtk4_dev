/*
***************************************************************************
* This File is a part of GCL. GCL is a Public Domain Software.
* You may use this code for whatever purposes you desire. This software
* is provided AS IS with NO WARRANY whatsoever.
*
* Should this software be used in another application, an acknowledgement
* that GCL code is used would be appreciated, but is not mandatory.
*
* Any changes which you make to this software which may improve or enhance
* it, should be forwarded to the current maintainer for the benefit of
* other users.
*
* The only restriction placed on this code is that no distribution of
* modified GCL code be made under the GCL name, by anyone other than
* the current mantainer.
*
* See below for the details of the current maintainer.
***************************************************************************
*/

/*
	* gtime.c

	GCL Module : Generic Time-related Services

	Written by Soo-hyuk Nam.
		2003. 7. 1. Tue.

	Current Maintainer:
		Soo-Hyuk Nam, shnam7@hanmir.com, www.narsus.net

	History:
		2003/07/01: First written.

	Notes:
		- gtime_t uses milli sec unit and its value wraps around to zero after 49.7 days.
		- gtime64_t uses nano sec unit and its value wraps around to zero after 884.9 yesrs(infinit?)
		  --> not supported yat.
*/

#include "gtime.h"


#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "gthread.h"
#else
#include <sys/time.h>
#include <time.h>
#endif


gtime_t gtime_get_ticks()
{
#ifdef _WIN32
	LARGE_INTEGER pf, pc;
	if ( !QueryPerformanceFrequency(&pf) ) return GetTickCount();
	QueryPerformanceCounter( &pc );
	return (gtime_t)( pc.QuadPart*1000 / pf.QuadPart );
#else
	struct timeval tv;
	gettimeofday( &tv, 0 );
	return tv.tv_sec*1000 + (tv.tv_usec+500)/1000;
#endif
}

gtime_t gtime_get_diff(gtime_t tm1, gtime_t tm2)
{
	return tm2>=tm1 ? tm2-tm1 : 0xFFFFFFFFUL-(tm1-tm2);
}

void gtime_msleep(gtime_t msec)
{
#ifdef _WIN32
	GThread *__w32_gthread_get_object();
	GThread *pT = __w32_gthread_get_object();
	if ( !pT ) { Sleep(msec); return; }
	__w32_gthread_sleep(pT, msec);
#else
	struct timespec ts = { msec/1000, (msec%1000)*1000000 };
	nanosleep( &ts, 0 );
#endif
}
