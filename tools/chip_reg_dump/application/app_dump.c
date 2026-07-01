#include <stdio.h>
#include <linux/version.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>

#include "app_dump.h"
#include "../chipdump.h"

int main(int argc, char **argv)
{
	int num_mtd=0;

	if(strcmp(argv[1], "rd_byte") == 0)
	{
		unsigned int addr=0;

		if(argc < 3)
		{
			printf("Too Few Argunent!!\n");
			return -1;
		}

		addr=(unsigned int)strtoul(argv[2], NULL, 16);
		app_dump_rd_byte(addr);
	}
	else if(strcmp(argv[1], "rd_length") == 0)
	{
		unsigned int addr=0, length=0;

		if(argc < 4)
		{
			printf("Too Few Argunent!!\n");
			return -1;
		}

		addr=(unsigned int)strtoul(argv[2], NULL, 16);
		length=(unsigned int)strtoul(argv[3], NULL, 16);

		app_dump_rd_length(addr, length);
	}
	else
		printf("Invalid Command!!");
	
	return 0;
}

void app_dump_rd_byte(unsigned int addr)
{
	int fd_dump=0;

	fd_dump=open(APP_DUMP_DEVNAME, O_RDONLY);
	if(fd_dump < 0)
	{
		printf("Device Open Error!! fd_dump[%d]\n", fd_dump);
		return ;
	}
	else
		printf("Device Open Success!! fd[%d]\n", fd_dump);

	if (ioctl(fd_dump, CHIPDUMP_REG_RD_BYTE, &addr) != 0) {
		printf("CHIPDUMP_RD_BYTE Ioctl Error..\n");
		return ;
	}
}

void app_dump_rd_length(unsigned int addr, unsigned int length)
{
	struct chipdump_info_rd info;
	int fd_dump=0;

	info.addr=addr;
	info.length=length;

	fd_dump=open(APP_DUMP_DEVNAME, O_RDONLY);
	if(fd_dump < 0)
	{
		printf("Device Open Error!! fd_dump[%d]\n", fd_dump);
		return ;
	}
	else
		printf("Device Open Success!! fd[%d]\n", fd_dump);

	if (ioctl(fd_dump, CHIPDUMP_REG_RD_LENGTH, &info) != 0) {
		printf("CHIPDUMP_RD_LENGTH Ioctl Error..\n");
		return ;
	}
}

