#include <linux/types.h>
#include <linux/string.h>
#include <linux/kernel.h>

#include "itx_draw.h"
#include "itx_draw_bmp.h"

/** Gloval Function Definition **/
static u_int itx_draw_bmp(u_int *src, u_int x, u_int y);
static u_int itx_draw_fwup_txt(u_int *src, u_int res_x, u_int res_y, u_int bg_x, u_int bg_y, u_int prog);
static bmp_header_t* itx_draw_fwup_bg(itx_draw_src src, u_int res_x, u_int res_y);

/** Extern Function Definition **/
extern void DrawPixel(int x,int y,unsigned long color);
extern void DrawStringAlignColor(int x, int y, int width, int hight, char *str, int len, unsigned long ft_color, int align, int f_size);

static u_int itx_draw_bmp(u_int *src, u_int x, u_int y)
{
	bmp_header_t bmp;
	u_int i=0, j=0;
	#if defined(ARCH_A64)
		unsigned long img_data_src=0;
	#else
		u_int img_data_src=0;
	#endif
	u_int pixel_per_bit=0;
	u_int align=0 ,tmp=0, tmp_y=0;
	unsigned long color=0;

	memcpy(&bmp, (char *)src, sizeof(bmp_header_t));

	if((bmp.signature[0] != 'B') && (bmp.signature[1] != 'M')) {
		printk("%s Fail. Invalid BMP format\n", __FUNCTION__);
		return DRV_DRAW_FALSE;
	}

	if(bmp.bit_count == 32) {
		pixel_per_bit = 4;
	}
	else if(bmp.bit_count == 24) {
		pixel_per_bit=3;
	}
	else {
		pixel_per_bit=3;
	}

	align = bmp.width % sizeof(u_int);
	#if defined(ARCH_A64)
		img_data_src = (unsigned long)src;
	#else
		img_data_src = (u_int)src;
	#endif
	img_data_src += sizeof(bmp_header_t);

	#if 0
		printk("[%s] src[0x%x] img_data_src[0x%x]\n", __FUNCTION__, src, img_data_src);
		printk("[%s] img_size[%d x %d] align[%d] %dbit bmp_header[%d]\n", 
					__FUNCTION__, bmp.width, bmp.height, align, bmp.bit_count, sizeof(bmp_header_t));
	#endif

	tmp_y = bmp.height;
	for(j=0; j<bmp.height; j++) {
		for(i=0; i<bmp.width; i++) {
			memcpy(&color, (char *)(img_data_src+tmp+(pixel_per_bit*(i+(j*bmp.width)))), pixel_per_bit);

			DrawPixel(i+x, tmp_y+y, color);
		}
		tmp_y--;
		tmp += align;
	}

	return DRV_DRAW_TRUE;
}

static bmp_header_t* itx_draw_fwup_bg(itx_draw_src src, u_int res_x, u_int res_y)
{
	static bmp_header_t bmp_bg;
	bmp_header_t bmp_txt;
	u_int x, y;
	u_int ret=0;

	if((src.bg_src == NULL) || (src.txt_src == NULL))
	{
		printk("%s Fail. src is null\n", __FUNCTION__);
		return DRV_DRAW_FALSE;
	}

	memset(&bmp_bg, 0x00, sizeof(bmp_header_t));
	memcpy(&bmp_bg, (char *)src.bg_src, sizeof(bmp_header_t));

	if((bmp_bg.signature[0] != 'B') && (bmp_bg.signature[1] != 'M'))
	{
		printk("%s Fail. Invalid BMP format\n", __FUNCTION__);
		return NULL;
	}

	memcpy(&bmp_txt, (char *)src.txt_src, sizeof(bmp_header_t));

	if((bmp_txt.signature[0] != 'B') && (bmp_txt.signature[1] != 'M'))
	{
		printk("%s Fail. Invalid BMP format\n", __FUNCTION__);
		return NULL;
	}

	x = (res_x - bmp_bg.width)/2;
	y = (res_y - (bmp_bg.height+bmp_txt.height))/2;
	ret = itx_draw_bmp(src.bg_src, x, y);
	if(!ret)
		return NULL;
	
	return &bmp_bg;
}

static u_int itx_draw_fwup_txt(u_int *src, u_int res_x, u_int res_y, u_int bg_x, u_int bg_y, u_int prog)
{
	bmp_header_t bmp;
	u_int x=0, y=0;
	u_int ret=0;
	u_int num_color = 0xffffff;
	char str[16]={0, };

	if(src == NULL) {
		printk("%s Fail. src is null\n", __FUNCTION__);
		return DRV_DRAW_FALSE;
	}

	memcpy(&bmp, (char *)src, sizeof(bmp_header_t));

	if((bmp.signature[0] != 'B') && (bmp.signature[1] != 'M')) {
		printk("%s Fail. Invalid BMP format\n", __FUNCTION__);
		return DRV_DRAW_FALSE;
	}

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
}

u_int itx_draw_bmp_prog_char(itx_draw_src src, unsigned int res_x, unsigned int res_y)
{
	static u_int bg_x, bg_y;
	bmp_header_t *bmp=NULL;

	if(src.prog == 0) {
		bmp = itx_draw_fwup_bg(src, res_x, res_y);

		bg_x = bmp->width;
		bg_y = bmp->height;
	}
	
	//printk("%s  X rex[%d], Y res[%d] bg_x[%d] bg_y[%d]\n", __FUNCTION__, res_x, res_y, bg_x, bg_y);
	if((bg_x == 0) || (bg_y == 0)) {
		printk("%s Fail. X pos[%d], Y pos[%d]\n", __FUNCTION__, bg_x, bg_y);
		return DRV_DRAW_FALSE;
	}

	itx_draw_fwup_txt(src.txt_src, res_x, res_y, bg_x, bg_y, src.prog);
	
	return DRV_DRAW_TRUE;
}
EXPORT_SYMBOL(itx_draw_bmp_prog_char);


