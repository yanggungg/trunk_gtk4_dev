#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>

#include <sys/poll.h>

#define READ_CNT			0xC0
int main(int argc, char **argv)
{
	u_char tmp[READ_CNT]={0, };
	int i=0, cnt=0, fd=0;

	#if 0
		fd=open("/proc/bus/pci/00/00.0", O_RDONLY);
		fd=open("/proc/bus/pci/02/03.0", O_RDONLY);
		fd=open("/proc/bus/pci/03/00.0", O_RDONLY);
		fd=open("/proc/bus/pci/03/00.1", O_RDONLY);
		fd=open("/proc/bus/pci/03/00.2", O_RDONLY);
	#endif

	fd=open("/proc/bus/pci/01/00.0", O_RDONLY);
	if(fd < 0)
	{
		printf("Open Error!! fd[%d]\n", fd);
		return -1;
	}
  
	cnt=READ_CNT;
	read(fd, tmp, cnt);

	if((tmp[0xbe] != 0x10) && (tmp[0xbf] != 0x19))
		printf("fail!!\n");
	else
		printf("ok!!\n");

	#if 0		// For Deubg!!
		for(i=0; i<cnt; i++)
		{
			if(((i % 0x10) == 0) && (i != 0))
				printf("\n");

			printf("0x%02x ", tmp[i]);
		}
		printf("\n");
	#endif

	close(fd);

	return 0;
}

