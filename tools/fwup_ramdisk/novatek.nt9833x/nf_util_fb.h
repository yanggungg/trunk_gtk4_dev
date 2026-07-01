#ifndef __NF_UTIL_FB_H__
#define __NF_UTIL_FB_H__

#include "nf_util_fb_def.h"

#define DRV_FB_NAME				"/dev/drv_itx_draw"

typedef struct _NF_UTIL_FB_T
{
	int fd;
	int init_draw;

	unsigned char fb_data_bg[FB_FWUP_BG_SIZE];
	unsigned char fb_data_txt[FB_FWUP_TXT_SIZE];

} NF_UTIL_FB;


int nf_u_fb_init(NF_UTIL_FB *fb);
gboolean nf_u_draw_init(NF_UTIL_FB *fb);
gboolean nf_u_draw_prog(NF_UTIL_FB *fb, int prog);
void nf_u_draw_set_prog_set_timer(int usec);
void nf_u_draw_set_prog_status(int prog);

#endif

