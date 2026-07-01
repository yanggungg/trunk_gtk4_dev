#include <stdio.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <memory.h>
#include <stdlib.h>

#include "logo_ipx.h"
#include <linux/ti81xxfb.h>

int fb_initialize(struct fb_var_screeninfo *var, struct fb_fix_screeninfo *fix, int fd);
void fb_write(u_char *fb_addr);
void fb_write_progress(char *filename, u_char *fb_addr);
void fb_test(int fd, char *filename, int is_logo);
int fb_main_logo_write(struct ti81xxfb_itx_logo *itx_logo, char *filename);

int main(int argc, char **argv)
{
	int fd=0;
	u_char *fb_addr=0;
	u_int fb_size=0;
	struct fb_var_screeninfo var;
	struct fb_fix_screeninfo fix;

	fd=open(TI81XX_FB_NAME, O_RDWR);
	if(fd < 0)
	{
		printf("Device Open Fail!!\n");
		return -1;
	}
	else
		printf("Device Open Success!! fd[%d]\n", fd);

	if(!fb_initialize(&var, &fix, fd))
		goto logo_ipx_fail1;

	fb_size = fix.line_length * var.yres; 
	fb_addr = (u_char *)mmap(NULL, fb_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);


	printf("%s FB_SIZE[%d]\n", __FUNCTION__, fb_size);
//	printf("%s Bmp Header Size[%d]\n", __FUNCTION__, sizeof(bmp_header_t));

	if(strncmp(argv[1], "logo", 4) == 0)
		fb_write(fb_addr);
	else if(strcmp(argv[1], "s") == 0)
	{
		int i=0, cnt=0;
		char filename[32]={0, };

		if(argc < 4)
		{
			printf("Wong Argument!!\n");
			return -1;
		}

		// ./logo_ipx s [path] [count]
		// ex) ./logo_ipx s progress/itx 10
		cnt=strtoul(argv[3], NULL, 10);

		for(i=1; i<=cnt; i++)
		{
			memset(filename, 0x0, sizeof(filename));
			if(i<10)
				sprintf(filename, "%s_logo_bar_0%d.bmp", argv[2], i);
			else
				sprintf(filename, "%s_logo_bar_%d.bmp", argv[2], i);

			fb_write_progress(filename, fb_addr);
			sleep(1);
		}

	}
	else if(strcmp(argv[1], "c") == 0)	// clear
	{
		memset(fb_addr, 0xff, fb_size);	
	}
	else if(strcmp(argv[1], "d") == 0)
	{
		int is_logo=0;

		if(argv[2] == NULL)
		{
			printf("Filename is NUL!!\n");
			return -1;
		}

		is_logo=strtoul(argv[3], NULL, 10);
		if(is_logo)	
			fb_test(fd, argv[2], is_logo);
		else
		{
			int i=0;
			char filename[32]={0, };

			for(i=1; i<=10; i++)
			{
				memset(filename, 0x0, sizeof(filename));
				if(i<10)
					sprintf(filename, "%s_logo_bar_0%d.bmp", argv[2], i);
				else
					sprintf(filename, "%s_logo_bar_%d.bmp", argv[2], i);

				fb_test(fd, filename, is_logo);
				sleep(1);
			}
		}
	}

	while(1)
		;
	close(fd);
	return 0;

logo_ipx_fail1:
	close(fd);
	return -1;

logo_ipx_fail2:
	munmap((void *)fb_addr, fb_size);
	close(fd);
	return -1;
}

void fb_test(int fd, char *filename, int is_logo)
{
	struct ti81xxfb_itx_logo itx_logo;
	int ret=0;
	struct fb_var_screeninfo var;
	struct fb_fix_screeninfo fix;
	
	if(!fb_initialize(&var, &fix, fd))
		return ;

	if(!fb_main_logo_write(&itx_logo, filename))
		return ;

	itx_logo.dx=0;
	itx_logo.dy=0;
	if(is_logo)
	{
		itx_logo.width=1920;
		itx_logo.height=1080;
		itx_logo.sx=0;
		itx_logo.sy=0;
		
		ret=ioctl(fd, TIFB_LOGO_UPDATE, &itx_logo);
	}
	else
	{
		itx_logo.width=1920;
		itx_logo.height=1080;
		itx_logo.sx=100;
		itx_logo.sy=100;
		
		ret=ioctl(fd, TIFB_PROGRESS_UPDATE, &itx_logo);
	}

	if(ret<0)
	{
		free(itx_logo.data);
		printf("Ioctl Error!!\n");
		return ;
	}

	free(itx_logo.data);
}

int fb_main_logo_write(struct ti81xxfb_itx_logo *itx_logo, char *filename)
{
	FILE *fp=NULL;
	struct stat f_stat;
	u_int filesize=0;

	fp=fopen(filename, "r");
	if(fp == NULL)
	{
		printf("File Open Fail!!\n");
		return FALSE;
	}

	if(stat(filename, &f_stat) == -1)
	{
		printf("Get File Infomation Error!!\n");
		fclose(fp);
		return FALSE;
	}

	filesize=f_stat.st_size;
	printf("Filename[%s] Size[%d]\n", filename, filesize);
	
	itx_logo->size=filesize - sizeof(bmp_header_t);
	itx_logo->data=(u_char *)malloc(filesize -sizeof(bmp_header_t));
	if(itx_logo->data == NULL)
	{
		fclose(fp);
		printf("Mem Alloc Fail!!\n");
		return FALSE;
	}

	rewind(fp);
	fseek(fp, sizeof(bmp_header_t), SEEK_CUR);
	if(fread(itx_logo->data, filesize-sizeof(bmp_header_t), 1, fp) != 1)
	{
		printf("File Read Error!! Filename -> %s\n", filename);
		fclose(fp);
		return FALSE;	
	}

	fclose(fp);

	return TRUE;
}

/**
	400 * 15
**/
void fb_write_progress(char *filename, u_char *fb_addr)
{
	FILE *fp=NULL;
	struct stat f_stat;
	u_int filesize=0;
	u_char *tmp=NULL;
	int height=0, j=0;

	fp=fopen(filename, "r");
	if(fp == NULL)
	{
		printf("File Open Fail!! Filename[%s]\n", filename);
		return;
	}

	if(stat(filename, &f_stat) == -1)
	{
		printf("Get File Infomation Error!!\n");
		goto close;
	}

	filesize=f_stat.st_size;
//	printf("Filename[%s] Size[%d]\n", filename, filesize);

	tmp=(u_char *)malloc(filesize);
	if(tmp == NULL)
	{
		printf("Alloc Fail!!\n");
		goto close;
	}

	if(fread(tmp, filesize, 1, fp) != 1)
	{
		printf("File Read Error!! Filename -> %s\n", filename);
		goto memfree;
	}
	
	fb_addr+=((((1920*3)/2)-300) + ((1920*3)*((1080/2)+140)));
	tmp+=sizeof(bmp_header_t);

	for(height=0; height<15; height++)
	{
		u_int index=0;
		for(j=0; j<400*3; j++)
		{
			index=(height*(1920*3)) +j;
			fb_addr[index]=*tmp;
			tmp++;
		}
	}

memfree:
//	free(tmp);
close:
	fclose(fp);
exit:
	return ;
}

void fb_write(u_char *fb_addr)
{
	FILE *fp=NULL;
	struct stat f_stat;
	u_int filesize=0;
	u_char *tmp=NULL;

	fp=fopen("/1.bmp", "r");
	if(fp == NULL)
	{
		printf("File Open Fail!!\n");
		return;
	}

	if(stat("/1.bmp", &f_stat) == -1)
	{
		printf("Get File Infomation Error!!\n");
		goto close;
	}

	filesize=f_stat.st_size;
	printf("Filename[%s] Size[%d]\n", "/1.bmp", filesize);

	tmp=(u_char *)malloc(filesize);
	if(tmp == NULL)
		goto exit;

	if(fread(tmp, filesize, 1, fp) != 1)
	{
		printf("File Read Error!! Filename -> %s\n", "/1.bmp");
		goto memfree;
	}

//	memcpy(fb_addr, tmp+56, filesize-56);
	memcpy(fb_addr, tmp+sizeof(bmp_header_t), filesize-sizeof(bmp_header_t));
	
memfree:
	free(tmp);
close:
	fclose(fp);
exit:
	return ;
}

int fb_initialize(struct fb_var_screeninfo *var, struct fb_fix_screeninfo *fix, int fd)
{
	if(ioctl(fd, FBIOGET_FSCREENINFO, fix)<0)
		return FALSE;
#if 0
	printf("Line length      : %d\n", fix->line_length);
	printf("Physical Address : %08x\n", fix->smem_start);
	printf("Buffer Length    : %d\n", fix->smem_len);
#endif		
	if(ioctl(fd, FBIOGET_VSCREENINFO, var) < 0)
		return FALSE;
#if 0
	printf("X Resolution     : %d\n", var->xres);
	printf("Y Resolution     : %d\n", var->yres);
#endif
#if 1		// 24bit
	var->bits_per_pixel = 24;
	var->red.length = var->green.length = var->blue.length = var->transp.length = 8;
	var->transp.length = 0;
	var->transp.offset = 0;
	var->red.offset = 16;
	var->green.offset = 8;
	var->blue.offset = 0;
#else		// 16bit 565 format
	var->bits_per_pixel = 16;
	var->red.offset = 11;
	var->red.length =5;
	var->green.offset = 5;
	var->green.length =6;
	var->blue.offset = 0;
	var->blue.length =5;
	var->transp.length = 0;
	var->transp.offset = 0;
#endif
	if(ioctl(fd, FBIOPUT_VSCREENINFO, var) < 0)
		return FALSE;


	return TRUE;
}
