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

#include <linux/timer.h>
#include <linux/poll.h>
#include <linux/delay.h>
#include <asm/uaccess.h>
#include <asm/io.h>

#include <linux/vermagic.h>
#include <linux/ioport.h>

#include <linux/cdev.h>
#include <linux/platform_device.h>

#include <linux/miscdevice.h>

#include "drv_ext.h"
#include "itx_common.h"

MODULE_DESCRIPTION("drv_ext driver");
MODULE_AUTHOR("pakkhman");
MODULE_LICENSE("Dual BSD/GPL");

// by pakkhman
/* -------------------------------------------------------------------------- */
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

/* -------------------------------------------------------------------------- */
static dev_t _dev_number;
static struct class *drv_ext_class = NULL;
struct cdev drv_ext_cdev;

static int _num_ch=0;

/**
 *	Gloval Function Definition
 **/
static void drv_ext_cntl_loopout(struct drv_cntl_loopout *info);

static int drv_ext_open(struct inode * inode, struct file * flip);
static int drv_ext_close(struct inode * inode, struct file * flip);

/**
 *	Extern Function Definition
 **/
#if defined(CONFIG_ITX_ENABLE_IO_EXPANDER)
	extern void pcf8574_cntl_loopout(int ch, int is_enable);
	extern int pcf8574_check_chip(void);
#endif

/**
 * Function Start
 **/

static void drv_ext_cntl_loopout(struct drv_cntl_loopout *info)
{
	#if defined(CONFIG_ITX_ENABLE_IO_EXPANDER)
		pcf8574_cntl_loopout(info->ch, info->is_enable);
	#endif
}

static int drv_ext_cntl_loopout_check_chip(void)
{
	#if defined(CONFIG_ITX_ENABLE_IO_EXPANDER)
		return pcf8574_check_chip();
	#else
		return 0;
	#endif
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
int drv_ext_ioctl(struct inode *inode, struct file *flip, unsigned int cmd, unsigned long arg)
#else
long drv_ext_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
#endif
{
	int err=0, size=0;
	#if 0
		unsigned int __user *argp = (unsigned int __user *)arg;
	#endif
	#if 0
		printk("%s called\n", __PRETTY_FUNCTION__);
	#endif
	if (_IOC_TYPE(cmd) != DRV_EXT_IOCTL_MAGIC)	return -EINVAL;
	if (_IOC_NR(cmd) >= DRV_EXT_IOCTL_MAXNR)	return -EINVAL;

	size = _IOC_SIZE(cmd);

	if (size) {
		err = 0;
		if (_IOC_DIR(cmd) & _IOC_READ)
			err = access_ok(VERIFY_WRITE, (void *)arg, size);
		else if (_IOC_DIR(cmd) & _IOC_WRITE)
			err = access_ok(VERIFY_READ, (void *)arg, size);
		if (!err)
			return err;
	}

	switch (_IOC_NR(cmd))
	{
		case _IOC_NR(DRV_EXT_CNTL_LOOPOUT):
		{
			struct drv_cntl_loopout info;

			memset(&info, 0x0, sizeof(struct drv_cntl_loopout));

			if(copy_from_user((void *)&info, (void *)arg, sizeof(struct drv_cntl_loopout)))
				return -EFAULT;

			drv_ext_cntl_loopout(&info);
		}
		break;
		case _IOC_NR(DRV_EXT_CNTL_LOOPOUT_CHK_CHIP):
		{
			int ret=0;

			ret=drv_ext_cntl_loopout_check_chip();
			if (copy_to_user((void *)arg, (const void *)&ret, (unsigned long)size))
				return -EFAULT;
		}
		break;
		default:
		{
			printk("invalid drv_ext ioctl cmd\n");
			err = -1;
			break;
		}
	}

	return err;
}

static struct file_operations drv_ext_fops = {
	.owner              = THIS_MODULE,
	#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
		.ioctl     = drv_ext_ioctl,
	#else
		.unlocked_ioctl     = drv_ext_ioctl,
	#endif
	.open               = drv_ext_open,
	.release			= drv_ext_close,
};

static int drv_ext_open(struct inode * inode, struct file * flip)
{
	return 0;
}

static int drv_ext_close(struct inode * inode, struct file * flip)
{
	return 0;
}

#if 0
static struct miscdevice drv_ext_dev = {
	.minor      = MISC_DYNAMIC_MINOR,
	.name       = "drv_ext_ioctl",
	.fops       = &drv_ext_fops,
};
#endif

static int __init drv_ext_init(void)
{
	struct device *class_dev;
	int itx_ch=0;
	
	printk("[DRV_EXT] Driver Load..\n");
	printk("[DRV_EXT] %s\n", version.rcsversion);
	printk("[DRV_EXT] %s\n", version.rcstime);

	itx_ch=itx_check_active_ch();
	if(itx_ch == 16) {
		_num_ch = 16;
	}
	else if(itx_ch == 8) {
		_num_ch = 8;
	}
	else if(itx_ch == 4) {
		_num_ch = 4;
	}
	else {
		printk("[DRV_EXT] invalid num_ch=[%d] defualt to 16ch\n", itx_ch);
		_num_ch = 16;
	}


	if(alloc_chrdev_region(&_dev_number, 0, 1, DRV_EXT_DEV_NAME) < 0) {
		printk(KERN_DEBUG "Can't register device\n");
		goto drv_ext_load_fail;
	}
	#if 0
		else {
			printk("MAJOR[%d] MINOR[%d]\n", MAJOR(_dev_number), MINOR(_dev_number));
		}
	#endif

	drv_ext_class = class_create(THIS_MODULE, DRV_EXT_DEV_NAME);

	cdev_init(&drv_ext_cdev, &drv_ext_fops);
	drv_ext_cdev.owner = THIS_MODULE;

	if(cdev_add(&drv_ext_cdev, _dev_number, 1)) {
		printk("[DRV_EXT] cdev add fail..\n");
		goto drv_ext_load_fail;
	}
	class_dev = device_create(drv_ext_class, NULL, _dev_number, NULL, DRV_EXT_DEV_NAME);
	if(IS_ERR(class_dev)) {
		cdev_del(&drv_ext_cdev);
		printk("[DRV_EXT] class_dev fail..\n");
		goto drv_ext_load_fail;
	}

	printk("[DRV_EXT] Driver Load OK..\n");

	return 0;

drv_ext_load_fail:
	printk("[DRV_EXT] Driver Load Fail..\n");
	return -1;
}


static void __exit drv_ext_exit(void)
{
	unregister_chrdev_region(_dev_number, 1);
	device_destroy(drv_ext_class, _dev_number);
	class_destroy(drv_ext_class);

	printk("[DRV_EXT] driver unload..\n");
}

module_init(drv_ext_init);
module_exit(drv_ext_exit);

