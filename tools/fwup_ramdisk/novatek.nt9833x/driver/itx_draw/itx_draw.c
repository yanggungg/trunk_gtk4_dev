#include <linux/version.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/errno.h>
#include <linux/types.h>
#include <linux/fcntl.h>
#include <linux/workqueue.h>
#include <linux/sched.h>
#include <linux/slab.h>

#include <linux/timer.h>
#include <linux/poll.h>
#include <linux/delay.h>
#include <asm/uaccess.h>
#include <asm/io.h>

#include <linux/vermagic.h>
#include <linux/ioport.h>

#include <linux/cdev.h>
#include <linux/platform_device.h>

#include "itx_common.h"
#include "itx_draw_yuv.h"
#include "itx_draw.h"

#define MODULE_NAME				"ITX_DRAW"
#define MODULE_VENDOR			"ITX security"
#define DOT						"."

#define MODULE_MAJOR			"1"
#define MODULE_MINOR			"0"
#define MODULE_BUILD			"002"

struct versioninfo_t {
	const char *rcsid;
	const char *rcsvendor;
	const char *rcsversion;
	const char *rcstime;
	const char *rcvermagic;
};

static struct versioninfo_t version = {
	"$model: " MODULE_NAME " $",
	"$vendor: " MODULE_VENDOR " $",
	"$version: " MODULE_MAJOR DOT MODULE_MINOR DOT MODULE_BUILD " $",
	"$buildtime: " __DATE__" "__TIME__ " $",
	"$magic: " VERMAGIC_STRING " $"
};

MODULE_DESCRIPTION("ITX_DRAW Driver");
MODULE_AUTHOR("pakkhman");
MODULE_LICENSE("Dual BSD/GPL");

/** Global Variable Definition **/
static dev_t _dev_number;
static struct class *_itx_draw_class=NULL;
struct cdev _itx_draw_cdev;

static int _model_type=0;
static int _num_ch=0;

/** Gloval Function Definition **/

/** Extern Function Definition **/
extern u_int itx_draw_yuv_prog_char(itx_draw_src *src, unsigned int res_x, unsigned int res_y);
extern u_int itx_draw_bmp_prog_char(itx_draw_src src, unsigned int res_x, unsigned int res_y);
extern void itx_get_kernel_param(char *env, char *val);
extern void itx_draw_api_res_init(void);
extern int itx_draw_api_fb_init(void);
extern void itx_draw_api_fb_release(void);

void itx_draw_get_res(int *output_mode, unsigned int *res_x, unsigned int *res_y)
{
	char str[32]={0,};
	char logores[32]={0,};

	itx_get_kernel_param("res=", str);

	if(str != NULL) {
		#if defined(ARCH_A64)
			strncpy(logores, str, (size_t)sizeof(str));
		#else
			strncpy(logores, str, sizeof(str));
		#endif
		if(!strncmp("3840x2160@30", logores, 12)) {
			*output_mode=RES_3840x2160_30;
			*res_x = 1920;
			*res_y = 1080;
		}
		else if(!strncmp("3840x2160@25", logores, 12)) {
			*output_mode=RES_3840x2160_25;
			*res_x = 1920;
			*res_y = 1080;
		}
		else if(!strncmp("3840x2160@60", logores, 12)) {
			*output_mode=RES_3840x2160_60;
			*res_x = 1920;
			*res_y = 1080;
		}
		else if(!strncmp("3840x2160@50", logores, 12)) {
			*output_mode=RES_3840x2160_50;
			*res_x = 1920;
			*res_y = 1080;
		}
		else if(!strncmp("2560x1600@60", logores, 9)) {
			*output_mode=RES_2560x1600_60;
			*res_x = 1920;
			*res_y = 1080;
		}
		else if(!strncmp("2560x1440@30", logores, 12)) {
			*output_mode=RES_2560x1440_30;
			*res_x = 1920;
			*res_y = 1080;
		}
		else if(!strncmp("1080p-60", logores, 8)) {
			*output_mode=RES_1080P60;
			*res_x = 1920;
			*res_y = 1080;
		}
		else if(!strncmp("1080p-50", logores, 8)) {
			*output_mode=RES_1080P50;
			*res_x = 1920;
			*res_y = 1080;
		}
		else if(!strncmp("1080p-25", logores, 8)) {
			*output_mode=RES_1080P25;
			*res_x = 1920;
			*res_y = 1080;
		}
		else if(!strncmp("1080p-30", logores, 8)) {
			*output_mode=RES_1080P30;
			*res_x = 1920;
			*res_y = 1080;
		}
		else if(!strncmp("720p-60", logores, 7)) {
			*output_mode=RES_720P60;
			*res_x = 1280;
			*res_y = 720;
		}
		else if(!strncmp("720p-50", logores, 7)) {
			*output_mode=RES_720P50;
			*res_x = 1280;
			*res_y = 720;
		}
		else if(!strncmp("1280x1024", logores, 9)) {
			*output_mode=RES_1280x1024;
			*res_x = 1280;
			*res_y = 1024;
		}
		else {
			*output_mode=RES_1280x1024;
			*res_x = 1280;
			*res_y = 1024;
		}
	}
	else {
		*output_mode=RES_1080P30;
		*res_x = 1920;
		*res_y = 1080;
	}
}
EXPORT_SYMBOL(itx_draw_get_res);

static int itx_draw_open(struct inode *inode, struct file *filp)
{
	printk("[%s] called\n", __FUNCTION__);
	return 0;
}

static int itx_draw_release(struct inode *inode, struct file *filp)
{
	printk("[%s] called\n", __FUNCTION__);
	return 0;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int itx_draw_ioctl(struct inode *inode, struct file *flip,
					   unsigned int cmd, unsigned long arg)
#else
static long itx_draw_ioctl(struct file *flip,
					   unsigned int cmd, unsigned long arg)
#endif
{
	int err = 0, size = 0;
	
	if (_IOC_TYPE(cmd) != ITX_DRAW_IOCTL_MAGIC)    
		return -EINVAL;
	if (_IOC_NR(cmd) >= ITX_DRAW_IOCTL_MAXNR)
		return -EINVAL;
	
	size = _IOC_SIZE(cmd);
	
	if (size) {
		if (_IOC_DIR(cmd) & _IOC_READ) {
			err = access_ok(VERIFY_WRITE, (void *)arg, size);
		} else if (_IOC_DIR(cmd) & _IOC_WRITE) {
			err = access_ok(VERIFY_READ, (void *)arg, size);
		}

		if (!err)
			return err;
	}

	#if 0
		printk("[%s] CMD = %d %d\n", __FUNCTION__, cmd, ITX_DRAW_FWUP_PROG_YUV);
	#endif

	switch (cmd)
	{
		case ITX_DRAW_FWUP_PROG:
		{
			itx_draw_src src;
			int output_mode=0;
			unsigned int res_x=0, res_y=0;

			memset(&src, 0x00, sizeof(src));
			if (copy_from_user((void *)&src, (void *)arg, size)) { 
				return -EFAULT;
			}

			itx_draw_get_res(&output_mode, &res_x, &res_y);
			itx_draw_bmp_prog_char(src, res_x, res_y);
		}
		break;
		#if defined(CHIP_NVT)
		case ITX_DRAW_FWUP_PROG_YUV:
		{
			itx_draw_src src;
			int output_mode=0;
			unsigned int res_x=0, res_y=0;

			memset(&src, 0x00, sizeof(src));
			if (copy_from_user((void *)&src, (void *)arg, sizeof(src))) {
				return -EFAULT;
			}

			itx_draw_get_res(&output_mode, &res_x, &res_y);
			itx_draw_yuv_prog_char(&src, res_x, res_y);
		}
		break;
		#endif
		default:
			printk("[%s] Unknown CMD = %d\n", __FUNCTION__, cmd);
			return -EINVAL;
	}
	
	return 0;
}

static struct file_operations itx_draw_fops = {
	.owner      		= THIS_MODULE,
	.unlocked_ioctl		= itx_draw_ioctl,
	.open       		= itx_draw_open,
	.release    		= itx_draw_release,
};

static int __init itx_draw_init(void)
{
	struct device *class_dev;

	printk("[%s] %s\n", __FUNCTION__, version.rcsversion);
	printk("[%s] %s\n", __FUNCTION__, version.rcstime);

	_model_type = itx_check_model();
	_num_ch = itx_check_active_ch();

	if (alloc_chrdev_region(&_dev_number, 0, 1, ITX_DRAW_DEV_NAME) < 0) {
		printk("[%s] Can't Register DEV\n", __FUNCTION__);
		return -1;
	} else {
		printk("[%s] MAJOR[%d] MINOR[%d]\n", 
				__FUNCTION__, MAJOR(_dev_number), MINOR(_dev_number));
	}

	_itx_draw_class = class_create(THIS_MODULE, ITX_DRAW_DEV_NAME);

	cdev_init(&_itx_draw_cdev, &itx_draw_fops);
	_itx_draw_cdev.owner = THIS_MODULE;

	if (cdev_add(&_itx_draw_cdev, _dev_number, 1)) {
		printk("[%s] CDEV Add Fail!\n", __FUNCTION__);
		return -1;
	}

	class_dev = device_create(_itx_draw_class, NULL, _dev_number, NULL, ITX_DRAW_DEV_NAME);
	if (IS_ERR(class_dev)) {
		cdev_del(&_itx_draw_cdev);
		printk("[%s] Create CLASS DEV Fail!]\n", __FUNCTION__);
		return -1;
	}

	itx_draw_api_res_init();
	if(!itx_draw_api_fb_init()) {
		return -1;
	}

	#if 0
		int i;

		for (i = 0; i < (1920*1080); i++) {
			if(i >= 0 && i < (1920*200))
				((volatile unsigned int *)_logo_mem_base)[i] = 0xff000000;
			else if(i >= (1920*200) && i < (1920*400))
				((volatile unsigned int *)_logo_mem_base)[i] = 0xffff0000;
			else if(i >= (1920*400) && i < (1920*600))
				((volatile unsigned int *)_logo_mem_base)[i] = 0xff00ff00;
			else if(i >= (1920*600) && i < (1920*800))
				((volatile unsigned int *)_logo_mem_base)[i] = 0xff0000ff;
			else
				((volatile unsigned int *)_logo_mem_base)[i] = 0xffffffff;
			//printk("[%s] _logo_mem_base = [0x%08x]\n", __FUNCTION__, ((volatile unsigned int *)_logo_mem_base)[i]);
		}

		printk("[%s] Device Allocation Complete.\n", __FUNCTION__);

		printk("[%s] Driver Load OK\n", __FUNCTION__);
	#endif

	return 0;
}

static void __exit itx_draw_exit(void)
{
	itx_draw_api_fb_release();
	unregister_chrdev_region(_dev_number, 1);
	device_destroy(_itx_draw_class, _dev_number);
	class_destroy(_itx_draw_class);
	
	printk("[%s] Driver Remove OK\n", __FUNCTION__);
}

module_init(itx_draw_init);
module_exit(itx_draw_exit);
