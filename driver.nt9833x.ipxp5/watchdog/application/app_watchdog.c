#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include <watchdog.h>
#include "app_wdt_ctrl.h"

#define DEV_NAME_WATCHDOG			"/dev/watchdog"

void app_i2c_print_help_msg(void);

int main(int argc, char **argv)
{
	if(strcmp(argv[1], "kick") == 0) {
		app_wdt_ctrl_init();
	}
	else {
		int watchdog=0, ret=0;

		watchdog = open(DEV_NAME_WATCHDOG, O_RDWR);
		if(watchdog<0)
		{
			printf("Watchdog Device Open Error!!! fd[%d]\n", watchdog);
			return -1;
		}
		else
			printf("Watchdog Device Open.. fd [%d]\n", watchdog);

		if(strcmp(argv[1], "enable") == 0)
		{
			int margin=0;

			margin=(int)strtol(argv[2], NULL, 10);
			ret=ioctl(watchdog, WDIOC_SETTIMEOUT, &margin);
			if(ret < 0)
				printf("WDIOC_SETTIMEOUT Error!!\n");

		}
		else if(strcmp(argv[1], "alive") == 0)
		{
			int tmp=0;

			ret=ioctl(watchdog, WDIOC_KEEPALIVE, &tmp);
			if(ret < 0)
				printf("WDIOC_KEEPALIVE Error!!\n");
		}
		else
			printf("Wrong Command!!!\n");

		exit_program:

		close(watchdog);
	}

	return 0;
}

void app_i2c_print_help_msg(void)
{
}

