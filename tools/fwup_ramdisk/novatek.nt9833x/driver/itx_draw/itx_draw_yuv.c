#if defined(CHIP_NVT)
#include <linux/types.h>
#include <linux/string.h>
#include <linux/kernel.h>

#include "itx_draw.h"
#include "itx_draw_yuv.h"

/* 
   Gloval Function Definition 
 */
#if 0
static int itx_draw_yuv_bg(itx_draw_src *src);
static int itx_draw_yuv_txt(itx_draw_src *src, u_int res_x, u_int res_y, u_int bg_x, u_int bg_y, u_int prog);
#endif
static int itx_draw_yuv_digit(itx_draw_src *src);

/*
   Extern Function Definition
 */
#if defined(ARCH_A64)
extern void __iomem *itx_draw_api_get_fb_addr(void);
#else
extern unsigned int *itx_draw_api_get_fb_addr(void);
#endif

extern void DrawStringAlignColor(int x, int y, int width, int hight, char *str, int len, unsigned long ft_color, int align, int f_size);
extern void DrawStringColor(int x, int y, unsigned char *str, unsigned long ft_color, int size);

#if 0
static int itx_draw_yuv_bg(itx_draw_src *src)
{
	int height=0, bg_w_l=0, bg_h_l=0;
	char *ptr_fb=NULL, *ptr_load=NULL;
	unsigned int *fb_addr=0;

	if(src->bg_src == NULL) {
		printk("[YUV] BG is NULL\n");
		return DRV_DRAW_FALSE;
	}

	fb_addr=itx_draw_api_get_fb_addr();
	ptr_fb=(char *)fb_addr;
	ptr_load=(unsigned char *)src->bg_src;

	// bg width location
	bg_w_l=1000;
	// bg height location
	bg_h_l=300;

	for(height=0; height<FB_FWUP_BG_HEIGHT; height++) {
		memcpy(ptr_fb + (height * (FB_WIDTH * 2)) + bg_w_l + (bg_h_l * (FB_WIDTH * 2)),
				ptr_load + (FB_FWUP_BG_WIDTH * 2 * height), (FB_FWUP_BG_WIDTH * 2));
	}

	return DRV_DRAW_TRUE;
}

static int itx_draw_yuv_txt(itx_draw_src *src, u_int res_x, u_int res_y, u_int bg_x, u_int bg_y, u_int prog)
{
	u_int x=0, y=0;
	#if 0
		u_int ret=0;
	#endif
	u_int num_color = 0xffffff;
	char str[16]={0, };

	if(src->txt_src == NULL) {
		printk("[YUV] TXT is NULL\n");
		return DRV_DRAW_FALSE;
	}

#if 0
	memcpy(&bmp, (char *)src, sizeof(bmp_header_t));

	x = (res_x - bg_x)/2;
	y = (res_y - (bg_y+bmp.height))/2;
	y += bg_y;
	
	ret = itx_draw_bmp(src, x, y);
	if(!ret) {
		return ret;
	}

	/** draw percent number **/ 
	if(prog > 0 && prog <= 100) {
		sprintf(str, "%d%%", prog);
		x += bmp.width;
		y += bmp.height;

		DrawStringAlignColor(x, y, -40, -100, str, strlen(str), num_color, 2, 2);
	}

	return bmp.height;
#else
	num_color=0xe47be481;
	if(prog > 0 && prog <= 100) {
		sprintf(str, "%d%%", prog);
		x += 0;
		y += 0;

		printk("%s line%d prg[%d]\n", __FUNCTION__, __LINE__, prog);
		DrawStringAlignColor(x, y, 0, 0, str, strlen(str), num_color, 2, 2);
	}

	return DRV_DRAW_TRUE;
#endif
}
#endif

static int itx_draw_yuv_digit(itx_draw_src *src)
{
	int height=0, locate_w=0, locate_l=0;
	#if defined(ARCH_A64)
		void __iomem *fb_addr=0;
	#else
		unsigned int *fb_addr=0;
	#endif
	char *ptr_fb=NULL, *ptr_load=NULL;
	int prog=0;

	fb_addr=itx_draw_api_get_fb_addr();
	ptr_fb=(char *)fb_addr;
	ptr_load=(unsigned char *)src->digit;

	prog=src->prog;

	// bg width location
	locate_w=src->locate_digit_w;
	// bg height location
	locate_l=src->locate_digit_l;

	for(height=0; height<FB_FWUP_DIGIT_HEIGHT; height++) {
		#if defined(ARCH_A64)
			int locate=0;
			for(locate=0; locate<(FB_FWUP_DIGIT_WIDTH * 2); locate++) {
				*((ptr_fb + (height * (FB_WIDTH * 2)) + locate_w + (locate_l * (FB_WIDTH * 2))) + locate)=
					*((ptr_load + (FB_FWUP_DIGIT_WIDTH * 2 * height)) + locate);
			}
		#else
			memcpy(ptr_fb + (height * (FB_WIDTH * 2)) + locate_w + (locate_l * (FB_WIDTH * 2)),
							ptr_load + (FB_FWUP_DIGIT_WIDTH * 2 * height), (FB_FWUP_DIGIT_WIDTH * 2));
		#endif
	}

	return 0;
}

u_int itx_draw_yuv_prog_char(itx_draw_src *src, unsigned int res_x, unsigned int res_y)
{
	printk("%s line%d prog[%d]\n", __FUNCTION__, __LINE__, src->prog);
	if(src != NULL) {

		itx_draw_yuv_digit(src);
	}
	else {
		printk("[YUV] Src is NULL\n");
		return DRV_DRAW_FALSE;
	}

	return DRV_DRAW_TRUE;
}
EXPORT_SYMBOL(itx_draw_yuv_prog_char);

#endif


