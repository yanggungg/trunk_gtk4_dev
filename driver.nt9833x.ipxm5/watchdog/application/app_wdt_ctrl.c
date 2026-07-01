#include <unistd.h>
#include <string.h>
#include <fcntl.h>      //for open
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>

#include <glib.h>

#include "app_wdt_ctrl.h"

/*
   Gloval Variable Definition
*/
GMainLoop *fwup_Loop;
GMainContext *fwup_Context;

static gint _fd_watchdog=0;
static void app_wdt_open(void);

/*
	Gloval Function Definition
*/
static int app_wdt_thread(void);

int app_wdt_ctrl_init(void)
{
	GError *error=NULL;
	GThread *thread_wdt=NULL;
	gint fd=0, ret=0;

	app_wdt_open();
	fd=_fd_watchdog;

	g_thread_init(NULL);
	thread_wdt = g_thread_create((GThreadFunc)app_wdt_thread, NULL, 0, &error);
	if (thread_wdt == NULL) {
		g_warning ("Error : %s", error->message);
		g_error_free (error);

		close(fd);
		return TRUE;
	}

	fwup_Context=g_main_context_new();
	fwup_Loop=g_main_loop_new(fwup_Context, FALSE);

	g_main_loop_run(fwup_Loop);

	return TRUE;
}

static void app_wdt_open(void)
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

void app_wdt_reset(void)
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

static int app_wdt_thread(void)
{
	gint fd=0, is_enable=0;
	gint ret=0;
	gint margine=0;
	guint cnt_log=0;

	#define WATCHDOG_IOCTL_BASE     'W'
	#define WDIOC_KEEPALIVE         _IOR(WATCHDOG_IOCTL_BASE, 5, int)
	#define WDIOC_SETTIMEOUT        _IOWR(WATCHDOG_IOCTL_BASE, 6, int)
	#define WDIOC_KEEPCNTL          _IOR(WATCHDOG_IOCTL_BASE, 16, int)

	fd=_fd_watchdog;
	#if 0	// This is ITX IOCTL.. Not Kernel IOCTL
		is_enable=FALSE;
		ret = ioctl(fd, WDIOC_KEEPCNTL, &is_enable);
		if(ret <0)
			g_warning("%s Wathchdog KeepCntl Ioctl error...ret[%d]", __FUNCTION__ , ret);
		else
			g_message("Hisilicon Watchdog Thread Disable");
	#endif

	margine=80;
	ret = ioctl(fd, WDIOC_SETTIMEOUT, &margine);
	if(ret <0)
		g_warning("%s Wathchdog Reset Ioctl error...ret[%d]", __FUNCTION__ , ret);
	else
		g_message("Watchdog Margine %d", margine);

	while(1)
	{
		int dummy=0;

		ret = ioctl(fd, WDIOC_KEEPALIVE, &dummy);
		if(ret <0) {
			g_warning("%s Wathchdog Alive IOCTL...ret[%d]", __FUNCTION__ , ret);
		}
		else {

			if((cnt_log % 20) == 0) {
				g_message("Watchdog Kick");
			}
		}

		cnt_log++;
		g_usleep(1000 *1000);
	}

	return 0;
}

