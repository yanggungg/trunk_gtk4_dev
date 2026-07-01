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

#define ITX_DRAW_DEV_NAME			"/dev/itx_draw"
#define ITX_DRAW_IOCTL_MAGIC    	'd'
#define ITX_DRAW_FWUP_PROG			_IOW(ITX_DRAW_IOCTL_MAGIC,  0, itx_draw_src)

typedef struct _itx_draw_src
{
	u_int *bg_src;
	u_int *txt_src;
	int prog;
} itx_draw_src;

int main(int argc, char *argv[])
{
	int fd=0;
	unsigned char bg_buf[1024*1024]={0, };
	unsigned char txt_buf[1024*1024]={0, };
	itx_draw_src src;
	int i, j, ret=0;

	FILE *fp_bg, *fp_txt;

	if(argc < 4)
	{
		printf("Error!! argc < 4\n");
		return -1;
	}

	if((fp_bg = fopen(argv[1], "r")) == NULL)
	{
		printf("File open error [%s]\n", argv[1]);
		return -1;
	}

	if((fp_txt = fopen(argv[2], "r")) == NULL)
	{
		printf("File open error [%s]\n", argv[2]);
		fclose(fp_bg);
		return -1;
	}

	i=0;
	while(fread(&bg_buf[i], 1, 1, fp_bg) == 1)
	{
		i++;
	}
	printf("File read end [%s] size[%d]\n", argv[1], i);

#if 1
	i=0;
	printf("[%s] %d\n", __FUNCTION__, __LINE__);
	while(fread(&txt_buf[i], 1, 1, fp_txt) == 1)
	{
		//printf("[%d]\n", i);
		i++;
	}
	printf("File read end [%s] size[%d]\n", argv[2], i);
#endif
	
	fclose(fp_txt);
	fclose(fp_bg);
#if 1
	src.bg_src = (u_int *)bg_buf;
	src.txt_src = (u_int *)txt_buf;
	src.prog = (int)strtol(argv[3], NULL, 10);

	fd = open(ITX_DRAW_DEV_NAME, O_RDWR);
	if(fd<0)
	{
		printf("itx_draw Device Open Error!!! fd[%d]\n", fd);
		return -1;
	}
	else
		printf("itx_draw Device Open.. fd [%d]\n", fd);

	for(; src.prog<=100; src.prog++)
	{
		ret=ioctl(fd, ITX_DRAW_FWUP_PROG, &src);
		if(ret<0)
			printf("Ioctl Error!!! ret[%d]\n", ret);
		sleep(1);
	}

	close(fd);
#endif
	return 0;
}

