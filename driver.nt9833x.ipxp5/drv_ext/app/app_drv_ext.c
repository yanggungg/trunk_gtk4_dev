#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/ioctl.h>
//#include <linux/delay.h>

#include "../drv_ext.h"

static int app_drv_ext_loopout_cntl(int fd, int ch, int is_enable);

int main(int argc, char **argv)
{
	int fd_drv_ext=0;

//	fd_drv_ext = open("dev/"DECODER_DEV_NAME, O_RDWR);
	fd_drv_ext = open("/dev/"DRV_EXT_DEV_NAME, O_RDWR);
	if(fd_drv_ext<0) {
		printf("Decoder Device Open Error!!! fd[%d]\n", fd_drv_ext);
		return -1;
	}
	else
		printf("Decoder Device Open.. fd [%d]\n", fd_drv_ext);

	if(strcmp(argv[1], "w") == 0) {
		int ch=0, is_enable=0;

		if(argc < 3) {
			printf("too few argument!!\n");

			return 0;
		}

		ch=(unsigned short)strtol(argv[2], NULL, 10);
		is_enable=(unsigned short)strtol(argv[3], NULL, 10);

		printf("[drv_ext][pcf8574] ch%d is_enable %d\n", ch, is_enable);

		app_drv_ext_loopout_cntl(fd_drv_ext, ch, is_enable);
	}
	else {
		printf("[drv_ext] invalid argument\n");
	}

	close(fd_drv_ext);

	return 0;
}

/*
 *	For PCF8574
*/
static int app_drv_ext_loopout_cntl(int fd, int ch, int is_enable)
{
	struct drv_cntl_loopout info;
	int ret=0;

	info.ch=ch;
	info.is_enable=is_enable;

	ret=ioctl(fd, DRV_EXT_CNTL_LOOPOUT, &info);
	if(ret == -1)
	{
		printf("DECODER_DEBUG ioctl error!! ret %d\n", ret);
	}

	return ret;
}

