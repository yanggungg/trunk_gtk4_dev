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

#include "fpga_rs485_app.h"

int main()
{
	int fd_rs485=0, ret=0;
	unsigned char buf[64]={0, };

	fd_rs485 = open(FPGA_RS485_DEV_NAME, O_RDWR);
	if(fd_rs485<0)
	{
		printf("FPGA_RS485_DEV_NAME Device Open Error!!! fd[%d]\n", fd_rs485);
		return -1;
	}
	else
		printf("FPGA_RS485_DEV_NAME Device Open.. fd [%d]\n", fd_rs485);
#if 0		// write
	buf[0]=0xff;
	buf[1]=0x01;
	buf[2]=0x00;
	buf[3]=0x04;
	buf[4]=0x3f;
	buf[5]=0x00;
	buf[6]=0x43;
	buf[7]=0x33;
	buf[8]=0x23;
	buf[9]=0x13;
	ret=write(fd_rs485, buf, 10);
	if(ret < 0)
		printf("Write Error!!\n");
#else		// read
	ret = read(fd_rs485, &buf[0], 1);
	if(ret<0)
		printf("Read Error!!\n");
	else
		printf("rxData [0x%02x]\n", buf[0]);
#endif
	close(fd_rs485);

	return 0;
}

