#include <glib.h>
#include <stdio.h>
#include <malloc.h>
#include <string.h>

#include <sys/mman.h> 
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <byteswap.h>
#include <linux/fb.h>

#include "display_logo.h"
#include "fb.h"

//#define DEBUG_DISP_LOGO

gboolean send_buffer_to_device(u_char *buf);

int main(void)
{
	FILE *r_fp=NULL;
	gboolean ret=FALSE;
	guint filesize;
	guchar buf[LOGO_IMAGE_SIZE]={0,};

	if((r_fp = fopen(BMP_FILE_PATH, "r")) == NULL)
	{
		g_warning("file open error!!!");
		fclose(r_fp);
		return FALSE;
	}

	/** get filesize **/
	fseek(r_fp, 0, SEEK_END);
	filesize = ftell(r_fp);

	if(filesize != LOGO_IMAGE_SIZE)
	{
		g_warning("filesize is worng.. filesize [%d]\n", filesize);
		fclose(r_fp);
		return FALSE;
	}

	/** set r_fp to 0 **/
	fseek(r_fp, 0, SEEK_SET);

	if(fread(buf, LOGO_IMAGE_SIZE, 1, r_fp) != 1)
	{
		g_warning("%s fread error\n", __FUNCTION__);
		fclose(r_fp);
		return FALSE;
	}

	send_buffer_to_device(buf);
	
	fclose(r_fp);

	return TRUE;
}

int endian_bmp_header (bmp_header_t *bmp)
{
	bmp->file_size			= bswap_32 (bmp->file_size);
	bmp->data_offset		= bswap_32 (bmp->data_offset);
	bmp->size				= bswap_32 (bmp->size);
	bmp->width				= bswap_32 (bmp->width);
	bmp->height				= bswap_32 (bmp->height);
	bmp->planes				= bswap_16 (bmp->planes);
	bmp->bit_count			= bswap_16 (bmp->bit_count);
	bmp->compression		= bswap_32 (bmp->compression);
	bmp->image_size			= bswap_32 (bmp->image_size);
	bmp->colors_used		= bswap_32 (bmp->colors_used);
	bmp->colors_important	= bswap_32 (bmp->colors_important);

	return 0;
}

__u16 inline swap_pixel(__u16 pixel)
{
	register __u16 tmp;

	register __u8 pixel_r;
	register __u8 pixel_g;
	register __u8 pixel_b;	
	
	pixel = bswap_16(pixel);

	tmp = pixel;

	pixel_r = (tmp >> 10) & 0x1f;
	pixel_g = (tmp >> 5) & 0x1f;
	pixel_b = tmp & 0x1f;

	pixel_g = pixel_g << 1;

	tmp = (pixel_r << 11) | (pixel_g << 5) | pixel_b;

	return tmp;
}

int bmp_swap_data (__u16 *bmp)
{
	int i;

	for (i=0; i<704*480; i++)
		bmp[i] = swap_pixel(bmp[i]);

	return 0;
}

int print_bmp_header (bmp_header_t *bmp)
{
	printf ("------------------------------------------\n");
	printf (" signature       : %c%c\n",	bmp->signature[0], bmp->signature[1]);
	printf (" filesize        : %d\n",		bmp->file_size);
	printf (" data offset     : 0x%x\n",	bmp->data_offset);
	printf (" size            : %d\n",		bmp->size);
	printf (" width           : %d\n",		bmp->width);
	printf (" height          : %d\n",      bmp->height);
	printf (" planes          : %d\n",		bmp->planes);
	printf (" bit_count       : %d\n",		bmp->bit_count);
	printf (" compression     : %d\n",		bmp->compression);
	printf (" image_size      : %d\n",		bmp->image_size);
	printf (" colors_used     : %d\n",		bmp->colors_used);
	printf (" colors_important: %d\n",		bmp->colors_important);
	printf ("------------------------------------------\n");

	return 0;
}

#define BMP_WSZ			(704*2)

struct bitmap {
	union {
		__u8 pal [576][4096];
		__u8 ntsc[480][4096];
	}u;
};

gboolean send_buffer_to_device(u_char *buf)
{
	gint fd=0, ret=0;
	guchar tmp[LOGO_IMAGE_SIZE]={0,};
    char *fbp = 0;
	
	struct fb_var_screeninfo vinfo;
	struct fb_fix_screeninfo finfo;

	struct SOLO6x10FB_RECT srect;
	__u8 *image;
	struct bitmap *bm;

	bmp_header_t *bmp = (bmp_header_t *)buf;

    // Open the file for reading and writing
    fd = open("/dev/fb0", O_RDWR);

    if (!fd) 
    {
        printf("Error: cannot open framebuffer device.\n");
        return FALSE;
    }
    
    printf("The framebuffer device was opened successfully.\n");

    // Get fixed screen information
    if (ioctl(fd, FBIOGET_FSCREENINFO, &finfo)) 
    {
        printf("Error reading fixed information.\n");
        return FALSE;
    }

    // Get variable screen information
    if (ioctl(fd, FBIOGET_VSCREENINFO, &vinfo)) 
    {
        printf("Error reading variable information.\n");
        return FALSE;
    }

#if defined(DEBUG_DISP_LOGO)
	printf("red : offset-%08x, length-%08x\n", vinfo.red.offset, vinfo.red.length);
	printf("green : offset-%08x, length-%08x\n", vinfo.green.offset, vinfo.green.length);
	printf("blue : offset-%08x, length-%08x\n", vinfo.blue.offset, vinfo.blue.length);	

	printf("yres : %d\n", vinfo.yres);	
#endif

    // Map the device to memory
    fbp = (char *)mmap(0, 4096*vinfo.yres, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
   
    if ((int)fbp == -1) 
    {
        printf("Error: failed to map framebuffer device to memory.\n");
        return FALSE;
    }
    printf("The framebuffer device was mapped to memory successfully.\n");

	endian_bmp_header ((bmp_header_t *)bmp);

#if defined(DEBUG_DISP_LOGO)
	print_bmp_header ((bmp_header_t *)bmp);
#endif

	if (bmp->signature[0] == 'B' && bmp->signature[1] == 'M')
	{
		int i;
		image = (__u8 *)bmp + bmp->data_offset;
		bmp_swap_data ((__u16 *)image);

		bm    = (struct bitmap *)fbp;

		if (vinfo.yres == 576) {
			for (i=0; i<48; i++)
				memcpy(bm->u.pal[i], image, BMP_WSZ);
				
			for (i=48+480; i<576; i++)
				memcpy(bm->u.pal[i], image, BMP_WSZ);
			
			for (i=48+480-1; i>=48; i--, image+=BMP_WSZ)
				memcpy (bm->u.pal[i], image, BMP_WSZ);
		} 
		else {
			for (i=480-1; i>=0; i--, image+=BMP_WSZ)			
				memcpy (bm->u.ntsc[i], image, BMP_WSZ);
		}

	}
	
	srect.x = 0;
	srect.y = 0;
	srect.width = 704;
	srect.height = vinfo.yres;

	ioctl( fd, IOCTL_FB_FLUSH, &srect );

	munmap(fbp, 4096*vinfo.yres);

	close(fd);
	
	return TRUE;
}

