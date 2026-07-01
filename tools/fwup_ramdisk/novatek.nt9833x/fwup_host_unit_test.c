#include <unistd.h>
#include <malloc.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/mman.h>	//for mmap
#include <fcntl.h>		//for open
#include <stdio.h>
#include <dirent.h>		//for opendir
#include <sys/mount.h>
#include <libgen.h>

#include <glib.h>

#include "nf_util_image_header.h"
#include "nf_param_app.h"
#include "fwup_host.h"
#include "nf_util_fw.h"
#include "nf_util_flash.h"
#if defined(ITX_FWUP_DRAW)
	#include "nf_util_fb.h"
#endif

static gint _fd_u_watchdog=0;
static void fwup_u_dev_open_watchdog(void);
static void fwup_u_system_reset_watchdog(gint fd);
static int fwup_u_thread_wdt(void);

int fwup_host_unit_test(char *filename, guint fwup_status)
{
	gint ret=0, fd=0;
	GError *error=NULL;
	GThread *thread_wdt=NULL;
	#if defined(ITX_FWUP_DRAW)
		NF_UTIL_FB fb;
	#endif

	#if defined(ITX_FWUP_DRAW)
		nf_u_fb_init(&fb);
		if (nf_u_draw_init(&fb) == 0) {
			printf("[%s] Draw Init Fail!!\n", __FUNCTION__);
		}

		g_message("%s line%d", __FUNCTION__, __LINE__);
		nf_u_draw_set_prog_set_timer(400000);
		nf_u_draw_set_prog_status(25);
	#endif

	fwup_u_dev_open_watchdog();
	fd=_fd_u_watchdog;

	g_thread_init(NULL);
	thread_wdt = g_thread_create((GThreadFunc)fwup_u_thread_wdt, NULL, 0, &error);
	if (thread_wdt == NULL) {
		g_warning ("Error : %s", error->message);
		g_error_free (error);
	}

	ret = nf_fw_start_upgrade(filename, fwup_status);
	if (ret == 0) {
		g_warning("[%s] FW Upgrade Fail!!", __FUNCTION__);
	}
	else {
		g_message("[%s] FW Upgrade Success!!", __FUNCTION__);
	}

	#if defined(ITX_FWUP_DRAW)
		nf_u_draw_set_prog_set_timer(400000);
		nf_u_draw_set_prog_status(25);
	#endif

	/** System reboot **/
	printf("System Reboot!!\n");
	sleep(3);

	fwup_u_system_reset_watchdog(fd);
	close(fd);

	return TRUE;
}

static void fwup_u_dev_open_watchdog(void)
{
	gint fd=0;

	fd = open("/dev/watchdog", O_RDWR);
	if(fd < 0){
		g_warning("Watchdog Device Open Fail!!");
	}else{
		g_message("Watchdog Device Open fd[%d]", fd);
		_fd_u_watchdog = fd;
	}
}

static void fwup_u_system_reset_watchdog(gint fd)
{
	gboolean ret = TRUE;
	gint margine=0;

	g_message("Watchdog Reset!!");

	#define WATCHDOG_IOCTL_BASE     'W'
	#define WDIOC_SETTIMEOUT        _IOWR(WATCHDOG_IOCTL_BASE, 6, int)

	margine=1;
	ret = ioctl(fd, WDIOC_SETTIMEOUT, &margine);
	if(ret <0) {
		g_warning("%s Wathchdog Reset Ioctl error...ret[%d]", __FUNCTION__ , ret);
	}
}

static int fwup_u_thread_wdt(void)
{
	gint fd=0, is_enable=0;

	#define WATCHDOG_IOCTL_BASE     'W'
	#define WDIOC_KEEPALIVE			_IOR(WATCHDOG_IOCTL_BASE, 5, int)
	#define WDIOC_SETTIMEOUT        _IOWR(WATCHDOG_IOCTL_BASE, 6, int)
	#define WDIOC_KEEPCNTL 			_IOR(WATCHDOG_IOCTL_BASE, 16, int)

	gboolean ret = TRUE;
	gint margine=0;

	fd=_fd_u_watchdog;
	is_enable=FALSE;
	ret = ioctl(fd, WDIOC_KEEPCNTL, &is_enable);
	if(ret <0)
		g_warning("%s Wathchdog KeepCntl Ioctl error...ret[%d]", __FUNCTION__ , ret);
	else
		g_message("Hisilicon Watchdog Thread Disable");

	margine=300;
	ret = ioctl(fd, WDIOC_SETTIMEOUT, &margine);
	if(ret <0)
		g_warning("%s Wathchdog Reset Ioctl error...ret[%d]", __FUNCTION__ , ret);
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
	}

	return 0;
}
