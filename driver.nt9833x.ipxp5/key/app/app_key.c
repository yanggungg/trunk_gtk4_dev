#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <linux/input.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <termios.h>
#include <sys/signal.h> 
#include <sys/poll.h>  

#include "../key.h"

#define DEVICE_NAME_KEY "/dev/key"

int main(void)
{	
	int fd_key=0, ret=0, readcnt=0;
	unsigned char buf[64]={0, };
	struct pollfd events;
	
	fd_key = open(DEVICE_NAME_KEY, O_RDWR);
	if(fd_key < 0)
	{
        printf("ERROR : can't open drv_key\n");
		return 	-1;
	}
	else
		printf("Open Seuccess FD[%d]\n", fd_key);

	#if 0
		ret=write(fd_key, buf, 7);
		if(ret < 0)
			printf("Write Error!!\n");
	#endif

	ret=ioctl(fd_key, KEY_FLAG_ENABLE);
	if(ret<0)
		printf("KEY_FLAG_ENABLE Ioctl Error!!! ret[%d]\n", ret);

	memset(&events, 0x0, sizeof(events));

	events.fd = fd_key;
	events.events = POLLIN | POLLERR;

	while(1)
	{
		ret = poll((struct pollfd *)&events, 1, 1000);

		if(ret == 0)
			continue;

		if(events.revents & POLLERR)
		{
			printf("Error Occur!!!\n");
			exit(0);
		}

		if(events.revents & POLLIN)
		{
			readcnt = read(fd_key, buf, 1);
			printf("Application Read Value => [0x%02x]\n", buf[0]&0xff);
		}

	}

	close(fd_key);

	return 0;	
}

