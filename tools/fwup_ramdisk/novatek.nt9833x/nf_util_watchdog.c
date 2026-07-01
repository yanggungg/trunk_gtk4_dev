#include <unistd.h>
#include <string.h>
#include <fcntl.h>      //for open
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>

#include <glib.h>

#include "nf_util_watchdog.h"

static int _wdt_stop_thread=0;
static gint _fd_watchdog=0;
static void nf_u_dev_open_watchdog(void);

/*
	Gloval Function Definition
*/
static int nf_u_thread_wdt(void);

int nf_u_wdt_init(void)
{
	GError *error=NULL;
	GThread *thread_wdt=NULL;
	gint fd=0, ret=0;

	nf_u_dev_open_watchdog();
	fd=_fd_watchdog;

	_wdt_stop_thread=0;
	g_thread_init(NULL);
	thread_wdt = g_thread_create((GThreadFunc)nf_u_thread_wdt, NULL, 0, &error);
	if (thread_wdt == NULL) {
		g_warning ("Error : %s", error->message);
		g_error_free (error);

		close(fd);
		return TRUE;
	}

	return TRUE;
}

static void nf_u_dev_open_watchdog(void)
{
	gint fd=0;

	fd = open("/dev/watchdog", O_RDWR);
	if(fd < 0){
		g_warning("Watchdog Device Open Fail!!");
	}else{
		g_message("Watchdog Device Open fd[%d]", fd);
		_fd_watchdog = fd;
	}
}

void nf_u_system_stop_watchdog(void)
{
	_wdt_stop_thread=1;
}

void nf_u_system_reset_watchdog(void)
{
	gboolean ret = TRUE;
	gint margine=0;
	gint fd=_fd_watchdog;

	g_message("Watchdog Reset!!");

	#define WATCHDOG_IOCTL_BASE     'W'
	#define WDIOC_SETTIMEOUT        _IOWR(WATCHDOG_IOCTL_BASE, 6, int)

	margine=1;
	ret = ioctl(fd, WDIOC_SETTIMEOUT, &margine);
	if(ret <0) {
		g_warning("%s Wathchdog Reset Ioctl error...ret[%d]", __FUNCTION__ , ret);
	}
}

static int nf_u_thread_wdt(void)
{
	gint fd=0, is_enable=0;
	gint ret=0;
	gint margine=0;

	#define WATCHDOG_IOCTL_BASE     'W'
	#define WDIOC_KEEPALIVE         _IOR(WATCHDOG_IOCTL_BASE, 5, int)
	#define WDIOC_SETTIMEOUT        _IOWR(WATCHDOG_IOCTL_BASE, 6, int)
	#define WDIOC_KEEPCNTL          _IOR(WATCHDOG_IOCTL_BASE, 16, int)

	fd=_fd_watchdog;
	is_enable=FALSE;
	ret = ioctl(fd, WDIOC_KEEPCNTL, &is_enable);
	if(ret <0)
		g_warning("%s Wathchdog KeepCntl Ioctl error...ret[%d]", __FUNCTION__ , ret);
	else
		g_message("Watchdog Thread Disable");

	margine=178;		// drivers/watchdog/nvt_ivot_wdt.c
	ret = ioctl(fd, WDIOC_SETTIMEOUT, &margine);
	if(ret <0)
		g_warning("%s Wathchdog SetTimeout Ioctl error...ret[%d]", __FUNCTION__ , ret);
	else
		g_message("Watchdog Margine %d", margine);

	while(1)
	{
		int dummy=0;

		ret = ioctl(fd, WDIOC_KEEPALIVE, &dummy);
		if(ret <0)
			g_warning("%s Wathchdog Alive IOCTL...ret[%d]", __FUNCTION__ , ret);
		else
			g_message("Watchdog Kick");

		g_usleep(1000 *1000);

		if(_wdt_stop_thread) {
			g_message("[WDT] Stop Thread!!");
			break;
		}
	}

	return 0;
}

