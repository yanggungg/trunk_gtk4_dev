#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include "../nvp191x.h"

#define DECODER_DEV_NAME		"/dev/nvp191x"

void app_i2c_print_help_msg(void);
void app_i2c_rd_vloss(int fd_nvp191x);

int main(int argc, char **argv)
{
	int fd_nvp191x=0, ret=0;
	struct _nvp191x_i2c info;

	fd_nvp191x = open(DECODER_DEV_NAME, O_RDWR);
	if(fd_nvp191x<0)
	{
		printf("Decoder Device Open Error!!! fd[%d]\n", fd_nvp191x);
		return -1;
	}
	else
		printf("Decoder Device Open.. fd [%d]\n", fd_nvp191x);

	/**
		dev  : chip number 0~4
		addr : address(include page)
	**/
	if(strcmp(argv[1], "wr") == 0)
	{
		unsigned char    dev=0, data=0;
		unsigned short   addr=0;
		
		dev=(unsigned char)strtol(argv[2], NULL, 16);
		addr=(unsigned short)strtol(argv[3], NULL, 16);
		data=(unsigned char)strtoul(argv[4], NULL, 16);

		if(dev > 3)
		{
			printf("dev address error!!\n");
			goto exit_program;
		}

		info.chip=dev;
		info.addr=addr;
		info.data=data;
	
		ret=ioctl(fd_nvp191x, NVP191X_I2C_WRITE, &info);
		if(ret < 0)
			printf("NVP191X_I2C_WRITE IOCTL Error!!\n");

	}
	else if(strcmp(argv[1], "rd") == 0)
	{
		unsigned char    dev=0;
		unsigned short   addr=0;
		unsigned int     data=0;

		dev=(unsigned char)strtol(argv[2], NULL, 16);
		addr=(unsigned short)strtol(argv[3], NULL, 16);

		if(dev > 3)
		{
			printf("dev address error!!\n");
			goto exit_program;
		}
		info.chip=dev;
		info.addr=addr;
		info.data=data;

		ret=ioctl(fd_nvp191x, NVP191X_I2C_READ, &info);
		if(ret < 0)
			printf("DECODER_RD_BYTE IOCTL Error!!\n");
	}
	else if(strcmp(argv[1], "vloss") == 0)
	{
		app_i2c_rd_vloss(fd_nvp191x);
	}
	else
		printf("Wrong Command!!!\n");

	close(fd_nvp191x);

exit_program:
	return 0;
}

void app_i2c_print_help_msg(void)
{
}

void app_i2c_rd_vloss(int fd_nvp191x)
{
	struct _nvp191x_i2c info;
	unsigned char    dev=0;
	unsigned short   addr=0;
	unsigned int     data=0, vloss=0, motion=0;
	int ret=0;

	while(1)
	{
		for(dev=0; dev<4; dev++)
		{
			info.chip=dev;
			info.addr=NVP191X_NOVID;
			info.data=data;

			ret=ioctl(fd_nvp191x, NVP191X_I2C_READ, &info);
			if(ret < 0)
				printf("DECODER_RD_BYTE IOCTL Error!!\n");
			else
				vloss=info.data;

			info.addr=NVP191X_MOTION;

			ret=ioctl(fd_nvp191x, NVP191X_I2C_READ, &info);
			if(ret < 0)
				printf("DECODER_RD_BYTE IOCTL Error!!\n");
			else
				motion=info.data;

			printf("chip%d vloss 0x%08x motion 0x%08x\n\n\n", dev, vloss, motion);
		}
	}
}


