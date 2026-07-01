#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/poll.h>
#include <sys/ioctl.h>

#include "../alarm_out.h"

#define DEV_NAME_ALARM_OUT_APP	"/dev/alarm_out"

int main()
{
	int fd_alarm_out=0, ret=0, readcnt=0, i=0;
	unsigned int buf[64]={0, };
	struct alarm_out_cmd alarm_out;

	fd_alarm_out = open(DEV_NAME_ALARM_OUT_APP, O_RDWR);
	if(fd_alarm_out<0)
	{
		printf("Alarom Out Device Open Error!!! fd[%d]\n", fd_alarm_out);
		return -1;
	}
	else
		printf("ALARM_OUT Device Open.. fd [%d]\n", fd_alarm_out);

	/** Alarm Out flag enable **/
	ret=ioctl(fd_alarm_out, ALARM_OUT_ENABLE);
	if(ret<0)
		printf("ALARM_OUT_ENABLE Ioctl Error!!! ret[%d]\n", ret);

	while(1)
	{
		for(i=0; i<ALARM_OUT_CHANNEL_NR; i++)
		{
			alarm_out.ch=i;
			alarm_out.period=0xffffffff;
			ret=ioctl(fd_alarm_out, ALARM_OUT_ON, &alarm_out);
			if(ret<0)
				printf("ALARM_OUT_ON Ioctl Error!!! ret[%d]\n", ret);
			else {
				#if 0
					printf("Alarm Out[%d] On!!!\n", alarm_out.ch);
				#else
					;
				#endif
			}
			sleep(1);

			ret=ioctl(fd_alarm_out, ALARM_OUT_OFF, &i);
			if(ret<0)
				printf("ALARM_OUT_OFF Ioctl Error!!! ret[%d]\n", ret);
			else {
				#if 0
					printf("Alarm Out[%d] Off!!!\n", i);
				#else
					;
				#endif
			}
			sleep(1);
		}
	}
	
	close(fd_alarm_out);

	return 0;
}

