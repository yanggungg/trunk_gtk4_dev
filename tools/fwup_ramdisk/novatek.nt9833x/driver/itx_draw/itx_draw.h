#ifndef ITX_DRAW_H_
#define ITX_DRAW_H_

#if defined(CHIP_NVT)
	#include "itx_draw_yuv.h"
#endif

#define ITX_DRAW_DEV_NAME			"drv_itx_draw"

#define DRV_DRAW_TRUE				1
#define DRV_DRAW_FALSE				0

#define LOGO_MEM_BASE				0x50000000
#define LOGO_MEM_SIZE				0x3F4800	// 1080p image size.. 4147200

typedef struct _itx_draw_src
{
	unsigned int *bg_src;
	unsigned int *txt_src;
	#if defined(CHIP_NVT)
		unsigned char digit[1428];		// nf_util_fb.h
		int locate_digit_w;
		int locate_digit_l;
	#endif
	int prog;
} itx_draw_src;

typedef enum _ITX_RES_E
{
	RES_PAL         =   0,
	RES_NTSC        =   1,
	RES_960H_PAL    =   2,
	RES_960H_NTSC   =   3,
	RES_1080P24     =   4,
	RES_1080P25     =   5,
	RES_1080P30     =   6,
	RES_720P50      =   7,
	RES_720P60      =   8,
	RES_1080I50     =   9,
	RES_1080I60     =   10,
	RES_1080P50     =   11,
	RES_1080P60     =   12,
	RES_576P50      =   13,
	RES_480P50      =   14,
	RES_640x480     =   15,
	RES_800x600     =   16,
	RES_1024x768    =   17,
	RES_1280x1024   =   18,
	RES_1366x768    =   19,
	RES_1440x900    =   20,
	RES_1280x800    =   21,
	RES_1680x1050   =   22,
	RES_1920x2160   =   23,
	RES_1600x1200   =   24,
	RES_1920x1200   =   25,
	RES_2560x1440_30=   26,
	RES_2560x1600_60=   27,
	RES_3840x2160_25=   28,
	RES_3840x2160_30=   29,
	RES_3840x2160_50=   30,
	RES_3840x2160_60=   31,

} ITX_RES;

#define ITX_DRAW_IOCTL_MAGIC    	'd'

#define ITX_DRAW_FWUP_PROG			_IOW(ITX_DRAW_IOCTL_MAGIC,  0, itx_draw_src)
#if defined(CHIP_NVT)
	#define ITX_DRAW_FWUP_PROG_YUV		_IOW(ITX_DRAW_IOCTL_MAGIC,  1, itx_draw_src)
#endif
#if defined(CHIP_NVT)
	#define ITX_DRAW_IOCTL_MAXNR		2
#else
	#define ITX_DRAW_IOCTL_MAXNR		1
#endif

void itx_draw_get_res(int *output_mode, unsigned int *res_x, unsigned int *res_y);

#endif

