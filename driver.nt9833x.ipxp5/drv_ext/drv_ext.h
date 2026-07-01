#ifndef __DRV_EXT_H__
#define __DRV_EXT_H__

#define DRV_EXT_DEV_NAME		"drv_ext"

#define MODULE_NAME				"DRV_EXT"
#define MODULE_VENDOR			"ITX security"
#define DOT						"."

#define MODULE_MAJOR			"1"
#define MODULE_MINOR			"0"
#define MODULE_BUILD			"002"

#define DRV_EXT_CH_MAX			16

struct drv_cntl_loopout {
	int ch;
	unsigned int is_enable;
};

// ITX Ioctl
#define DRV_EXT_IOCTL_MAGIC					'i'
#define DRV_EXT_IOCTL_MAXNR					2

#define DRV_EXT_CNTL_LOOPOUT					_IOW(DRV_EXT_IOCTL_MAGIC, 0, struct drv_cntl_loopout)
#define DRV_EXT_CNTL_LOOPOUT_CHK_CHIP			_IOR(DRV_EXT_IOCTL_MAGIC, 1, int)

#endif

