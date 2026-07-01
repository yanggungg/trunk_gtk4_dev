#include <glib.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include <linux/watchdog.h>

#include "watchdog.h"

int main(int argc, char **argv)
{
	int fd=0;

	fd=open(DEVNAME_WATCHDOG, O_RDWR);
	if(fd<0)
	{
		printf("WatchDog Device Open Error!!! fd[%d]\n", fd);
		return -1;
	}
	#if 0
		else
			printf("WatchDog Device Open!!! fd[%d]\n", fd);
	#endif

	if(argc<2)
	{
		printf("\nwatchdog  chg_margin\n"
				  "         keepalive\n");
		close(fd);
		return -1;
	}

	if(strncmp(argv[1], APP_WTD_CHG_MARGIN, strlen(APP_WTD_CHG_MARGIN)) == 0)
	{
		unsigned int margin=0;

		margin=strtoul(argv[2], NULL, 10);
		printf("Set Watchdog Margin [%d Sec]\n", margin);
		if(ioctl(fd, WDIOC_SETTIMEOUT, &margin) <0 )
			printf("WDIOC_SETTIMEOUT Ioctl Error!!\n");

	}
	else if(strncmp(argv[1], APP_WTD_KEEP_ALIVE, strlen(APP_WTD_KEEP_ALIVE)) == 0)
	{
		if(ioctl(fd, WDIOC_KEEPALIVE) < 0)
			printf("WDIOC_KEEPALIVE Ioctl Error!!\n");
	}
	else
	{
		printf("\nwatchdog chg_margin\n"
				  "         alive\n");
		close(fd);
		return -1;
	}

	close(fd);

	return 0;
}

