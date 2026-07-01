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

#include "sensor_app.h"

int main()
{
	int fd_sensor=0, ret=0, readcnt=0, sensor_onoff_flag=0;
	struct pollfd events;
	unsigned int buf[64]={0, };

	fd_sensor = open(ALARM_IN_APP_DEV_NAME, O_RDWR);
	if(fd_sensor<0)
	{
		printf("ALARM In Device Open Error!!! fd[%d]\n", fd_sensor);
		return -1;
	}
	else
		printf("Alarm In Device Open.. fd [%d]\n", fd_sensor);

	memset(&events, 0x0, sizeof(events));
	
	events.fd = fd_sensor;
	events.events = POLLIN | POLLERR;
	
	/** sensor flag enable **/
//	mknod /dev/sensor c 248 1
	sensor_onoff_flag=1;
	ret=ioctl(fd_sensor, ALARM_IN_ONOFF, &sensor_onoff_flag);
	if(ret<0)
		printf("ALARM_IN ONOFF Ioctl Error!!! ret[%d]\n", ret);

	ret=ioctl(fd_sensor, ALARM_IN_SCAN_ALL_ON);
	if(ret<0)
		printf("ALARM_IN_SCAN_ALL_ON Ioctl Error!!! ret[%d]\n", ret);

	while(1)
	{
		ret = poll((struct pollfd *)&events, 1, 5000);

		if(ret == 0)
			continue;

		if(events.revents & POLLERR)
		{
			printf("Error Occur!!!\n");
			exit(0);
		}

		if(events.revents & POLLIN)
		{
			readcnt = read(fd_sensor, buf, 1);
			printf("Application ALARM_IN Read Value => [0x%08x]\n", buf[0]&0xffffffff);
		}

	}
	
	close(fd_sensor);

	return 0;
}

