#include <linux/types.h>
#include <linux/string.h>
#include <linux/kernel.h>
#include <linux/fcntl.h>
#include <linux/ioport.h>	// request_mem_region
#include <asm/io.h>			// ioreamp

#include "itx_draw.h"
#include "itx_draw_api.h"

#include "itx_font.h"

/** Global Variable Definition **/
static void __iomem *_logo_mem_base=0;
static unsigned int g_res_x=0;

/** Extern Function Definition **/
extern void itx_draw_get_res(int *output_mode, unsigned int *res_x, unsigned int *res_y);

void DrawPixel(int x,int y,unsigned long color)
{
	#if 0
		((volatile unsigned int *)_logo_mem_base)[x + (y * g_res_x)] = (color&0xffffff)|0xff000000;
	#else
		((volatile unsigned int *)_logo_mem_base)[x + (y * g_res_x)] = (color&0xffffff);
	#endif
}
EXPORT_SYMBOL(DrawPixel);

//-----------------------------------------------------------------------------

//=============================================================================
// DrawBox
// Draw box on frame buffer.
// type : 2 (filled box)
// type : 0 (empty box)
// type : 3 (empty thick box)
// type : 4 (empty thick box no upper line)
// type : 5 (empty thick box no left line)
// 2010_01_26 - Created
//=============================================================================
void DrawBox(int x1,int y1,int x2,int y2,unsigned int type,unsigned long color)
{
	int i,j;
	if(type == FILL_BOX)
	{
		for(j=y1;j<=y2;j++)
			for(i=x1;i<=x2;i++) DrawPixel(i,j,color);
	}   
	else if(type == LINE3_BOX)
	{
		for(i=x1;i<=x2;i++)
		{
			DrawPixel(i,y1,color);
			DrawPixel(i,y1+1,color);
			DrawPixel(i,y1+2,color);
			DrawPixel(i,y2,color);
			DrawPixel(i,y2-1,color);
			DrawPixel(i,y2-2,color);
		}

		for(i=y1;i<=y2;i++)
		{   
			DrawPixel(x1,i,color);
			DrawPixel(x1+1,i,color);
			DrawPixel(x1+2,i,color);
			DrawPixel(x2,i,color);
			DrawPixel(x2-1,i,color);
			DrawPixel(x2-2,i,color);
		}
	}
	else if(type == L_EMP_BOX)
	{   
		for(i=x1;i<=x2;i++)
		{   
			DrawPixel(i,y1,color);
			DrawPixel(i,y1+1,color);
			DrawPixel(i,y1+2,color);
			DrawPixel(i,y2,color);
			DrawPixel(i,y2-1,color);
			DrawPixel(i,y2-2,color);
		}   

		for(i=y1;i<=y2;i++)
		{
			DrawPixel(x2,i,color);
			DrawPixel(x2-1,i,color);
			DrawPixel(x2-2,i,color);
		}
	}
	else if(type == U_EMP_BOX)
	{
		for(i=x1;i<=x2;i++)
		{
			DrawPixel(i,y2,color);
			DrawPixel(i,y2-1,color);
			DrawPixel(i,y2-2,color);
		}

		for(i=y1;i<=y2;i++)
		{
			DrawPixel(x1,i,color);
			DrawPixel(x1+1,i,color);
			DrawPixel(x1+2,i,color);
			DrawPixel(x2,i,color);
			DrawPixel(x2-1,i,color);
			DrawPixel(x2-2,i,color);
		}
	}
	else if(type == LU_EMP_BOX)
	{
		for(i=x1;i<=x2;i++)
		{
			DrawPixel(i,y2,color);
			DrawPixel(i,y2-1,color);
			DrawPixel(i,y2-2,color);
		}

		for(i=y1;i<=y2;i++)
		{
			DrawPixel(x2,i,color);
			DrawPixel(x2-1,i,color);
			DrawPixel(x2-2,i,color);
		}
	}
	else
	{
		for(i=x1;i<=x2;i++)
		{
			DrawPixel(i,y1,color);
			DrawPixel(i,y2,color);
		}

		for(i=y1;i<=y2;i++)
		{
			DrawPixel(x1,i,color);
			DrawPixel(x2,i,color);
		}
	}
}


//=============================================================================
// DrawStringColor
// Draw string on frame buffer with bg color
// int size (1 ~ 10)
//=============================================================================
void DrawStringColor(int x, int y, unsigned char *str, unsigned long ft_color, int size)
{
	int i,j,k;
	int xx;

	for(k=0;k<strlen((const char *)str);k++)
	{
	printk("%s line%d\n", __FUNCTION__, __LINE__);
		xx = x + (k*(VIDEO_FONT_WIDTH*size));

		for(j=0;j<VIDEO_FONT_HEIGHT;j++)
		{
			for(i=0;i<VIDEO_FONT_WIDTH;i++)
			{
				if( (video_fontdata[((str[k])*16) + j] << i) & 0x80)
				{
					if(size == 1) {
						printk("%s line%d\n", __FUNCTION__, __LINE__);
						DrawPixel(xx+i,y+j,ft_color);
					}
					else
						DrawBox(xx + ((i-1)*size) , y + ((j-1)*size) , xx+(i*size),y+(j*size), FILL_BOX , ft_color);
				}
			}
		}

	}
}

//-----------------------------------------------------------------------------
void DrawStringAlignColor(int x, int y, int width, int hight, char *str, int len, unsigned long ft_color, int align, int f_size)
{
	int xx, yy;

	yy = y + (hight/2) - (VIDEO_FONT_HEIGHT/2) - (f_size*2);

	if(align == 1)  // center
	{
		xx = x + (width/2) - ((VIDEO_FONT_WIDTH*len*f_size)/2) + (f_size*2);
	}
	else if(align == 2) // right
	{
		xx = x + (width) - (VIDEO_FONT_WIDTH*len*f_size) - f_size;
	}
	else // left
	{
		xx = x + (f_size*3);
	}

	DrawStringColor(xx, yy, (unsigned char *)str, ft_color, f_size);
}
EXPORT_SYMBOL(DrawStringAlignColor);
	
void itx_draw_api_res_init(void)
{
	int output_mode=0, res_x=0, res_y=0;

	itx_draw_get_res(&output_mode, &res_x, &res_y);

	g_res_x=res_x;
}
EXPORT_SYMBOL(itx_draw_api_res_init);

int itx_draw_api_fb_init(void)
{
	unsigned long logo_mem_base=0x0;
	logo_mem_base = LOGO_MEM_BASE;
	if (request_mem_region(logo_mem_base, LOGO_MEM_SIZE, ITX_DRAW_DEV_NAME) == 0) {
		printk("[%s] request_mem_region ERROR LOGO_MEM_BASE = 0x%lx\n",
				__FUNCTION__, logo_mem_base);
		return DRV_DRAW_FALSE;
	}

	_logo_mem_base = (u_int *)ioremap(logo_mem_base, LOGO_MEM_SIZE);
	#if defined(ARCH_A64)
		printk("[%s] _logo_mem_base = 0x%lx -> 0x%lx\n", __FUNCTION__, (unsigned long)logo_mem_base, (unsigned long)_logo_mem_base);
	#else
		printk("[%s] _logo_mem_base = 0x%x\n", __FUNCTION__, (u_int)_logo_mem_base);
	#endif

	return DRV_DRAW_TRUE;
}
EXPORT_SYMBOL(itx_draw_api_fb_init);

#if defined(ARCH_A64)
void __iomem *itx_draw_api_get_fb_addr(void)
#else
unsigned int *itx_draw_api_get_fb_addr(void)
#endif
{
	return _logo_mem_base;
}
EXPORT_SYMBOL(itx_draw_api_get_fb_addr);

void itx_draw_api_fb_release(void)
{
	iounmap(_logo_mem_base);
}
EXPORT_SYMBOL(itx_draw_api_fb_release);

