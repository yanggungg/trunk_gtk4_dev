#if defined(ENABLE_DRV_RESET)

#include <unistd.h>
#include <string.h>
#include <fcntl.h>      //for open
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>

#include <glib.h>

#include "nf_util_drv.h"

#include "driver/drv_ext/drv_ext.h"

static gint _fd_drv_ext=0;
static void nf_u_drv_open_drv_ext(void);

/*
	Gloval Function Definition
*/

int nf_u_drv_init(void)
{
	gint fd=0, ret=0;

	nf_u_drv_open_drv_ext();
	fd=_fd_drv_ext;

	return TRUE;
}

static void nf_u_drv_open_drv_ext(void)
{
	gint fd=0;

	fd = open(DEVNAME_DRV_EXT, O_RDWR);
	if(fd < 0){
		g_warning("Drv_ext Device Open Fail!!");
	}else{
		g_message("Drv_ext Device Open fd[%d]", fd);
		_fd_drv_ext = fd;
	}
}

void nf_u_drv_system_reset(void)
{
	gboolean ret = TRUE;
	guint data=0;
	gint fd=_fd_drv_ext;

	g_message("[RESET][%s][%d] Gpio(drv_ext) Reset GPIO!!", __FUNCTION__, __LINE__);

	data=1;
	ret = ioctl(fd, DRV_EXT_SYSTEM_RESET, &data);
	if(ret <0) {
		g_warning("[RESET][%s][%d] Gpio(drv_ext) Reset Ioctl error... fd[%d] ret[%d]", __FUNCTION__, fd, ret);
	}
}

void nf_u_drv_cntl_buzzer(void)
{
	gboolean ret = TRUE;
	guint data=0;
	gint fd=_fd_drv_ext;

	g_message("[NF_UTIL_DRV][IOCTL][BUZZER] Gpio(drv_ext) buzzer cntl..");

	data=1;
	ret = ioctl(fd, DRV_EXT_CNTL_BUZZER);
	if(ret <0) {
		g_warning("[NF_UTIL_DRV][IOCTL][BUZZER] Gpio(drv_ext) Buzzer Ioctl error... fd[%d] ret[%d]", fd, ret);
	}
}

#endif

