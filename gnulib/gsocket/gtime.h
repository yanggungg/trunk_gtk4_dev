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
	* gtime.h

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
		  --> not supported yat. Is it necessary?
*/

#ifndef _GTIME_H
#define _GTIME_H

#if defined( _WIN32 ) && defined(_DLL)
#ifdef GCL_EXPORTS
#define gcl_api		__declspec(dllexport)
#else
#define gcl_api		__declspec(dllimport)
#endif
#else
#define gcl_api
#define _cdecl
#endif

#define GTIME_INFINITE	((unsigned long)-1)


#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned long int		gtime_t;

gcl_api gtime_t _cdecl gtime_get_ticks();				/* returns current time in msec */
gcl_api gtime_t _cdecl gtime_get_diff(gtime_t tm1, gtime_t tm2);	/* returns elapsed time since tm */

static inline gtime_t _cdecl gtime_get_elapsed(gtime_t tm)			/* returns elapsed time since tm */
	{ return gtime_get_diff(tm, gtime_get_ticks()); }
	
gcl_api void _cdecl gtime_msleep(gtime_t msec);


#ifdef __cplusplus
};
#endif

#endif
