/* set tabspace4 */
/****************************************************************************
*  (c) COPYRIGHT 2006  Intellix                                             *
*  																			*
*  ALL RIGHT RESERVED														*
*  																			*
*  Intellix 																*
*																			*
* ***************************************************************************


	$Author: hosiknf $

  	$Date: 2009-03-09 07:35:17 $	

  ..........................................................................

	MODULE		: drv_ext.c
	DESCRIPTION:

	DRV_EXT Device Driver

  ..........................................................................
*/ 
/** ********************************************************************* **
 ** includes
 ** ********************************************************************* **/    

#include <linux/version.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/errno.h>
#include <linux/types.h>
#include <linux/fcntl.h>
#include <linux/time.h>
#include <linux/timer.h>
#include <linux/poll.h>
#include <linux/workqueue.h>
#include <linux/sched.h>
#include <linux/delay.h>
#include <linux/interrupt.h>

#include <asm/uaccess.h>
#include <asm/io.h>

#include <linux/vermagic.h>

#include <linux/cdev.h>
#include <linux/platform_device.h>
#include <linux/gpio.h>

#if defined(CHIP_NT9833x)
	#include <dt-bindings/gpio/nvt-gpio.h>      // for na51090-164
#endif
#include "drv_ext.h"
#include <itx_common.h>
#include <itx_hw.h>

#define MODULE_NAME  		"DRV_EXT"
#define MODULE_VENDOR		"ITX security"
#define DOT					"."

#define MODULE_MAJOR		"1"
#define MODULE_MINOR		"01"
#define MODULE_BUILD		"002"

/** Define Version Infomation **/
struct versioninfo_t {
	const char *rcsid;
	const char *rcsvendor;
	const char *rcsversion;
	const char *rcstime;
	const char *rcvermagic;
};

static struct versioninfo_t version = {
	"$Model: " MODULE_NAME " $",
	"$Vendor: " MODULE_VENDOR " $",
	"$Version: " MODULE_MAJOR DOT MODULE_MINOR DOT MODULE_BUILD " $",
	#if 0
		"$Buildtime: " __DATE__" "__TIME__ " $",
	#endif
	"$Magic: " VERMAGIC_STRING " $"
};

MODULE_DESCRIPTION("DRV_EXT Driver");
MODULE_AUTHOR("pakkhman");
MODULE_LICENSE("Dual BSD/GPL");

/**
 * Define and Variables 
 **/
static int debug=0;
module_param(debug, int, S_IRUGO);
MODULE_PARM_DESC(debug, "Debug level (0-1)");

#define	dprintk(num, format, args...) \
	do { \
		if (debug >= num) \
			printk(format, ##args); \
	} while (0)

int _hw_model=0;

/**
	Define Model!!
**/
/** static variable definition **/
static dev_t _dev_number;
static struct class *_class_drv_ext = NULL;
struct cdev _cdev_drv_ext;

/** static function definition **/
static void drv_ext_system_reset(unsigned int data);
static void drv_ext_cntl_buzzer(void);
static void drv_ext_delay_func(int ms);

/** extern function definition **/

/**
	Function Start
**/
static void drv_ext_system_reset(unsigned int data)
{
	int ret=-1, gpio_pin=0;

	#if defined(CHIP_NT9833x)
		if(_hw_model == HW_MODEL_IPXP5_3296) {
			if(_hw_model == HW_MODEL_IPXP5_3296) {
				gpio_pin=C_GPIO(9);
			}
			else {
				goto drv_ext_system_reset_fail;
			}

			if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
				printk("[EXT_DRV][Reset] Gpio Direction Fail");
				goto drv_ext_system_reset_fail;
			}

			gpio_set_value(gpio_pin, 0);
		} else if(_hw_model == HW_MODEL_IPXP5_1648) {
			if(_hw_model == HW_MODEL_IPXP5_1648) {
				gpio_pin=C_GPIO(9);
			}
			else {
				goto drv_ext_system_reset_fail;
			}

			if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
				printk("[EXT_DRV][Reset] Gpio Direction Fail");
				goto drv_ext_system_reset_fail;
			}

			gpio_set_value(gpio_pin, 0);
		}
	#else
		int i=0, gpio_bank=0;
		u_int tmp=0;

		if((_hw_model == HW_MODEL_UTM7G_16) || (_hw_model == HW_MODEL_IPXP4CE_1648)
				|| (_hw_model == HW_MODEL_IPXM4CE_1648)) {
			printk("[EXT_DRV][%s][%d] 16CH\n", __FUNCTION__, __LINE__);
			gpio_bank=GPIO_BANK0; gpio_pin=GPIO_PIN_0;
		}
		else if((_hw_model == HW_MODEL_UTM7G_08) || (_hw_model == HW_MODEL_IPXM4CE_0824)) {
			printk("[EXT_DRV][%s][%d] 8CH\n", __FUNCTION__, __LINE__);
			gpio_bank=GPIO_BANK0; gpio_pin=GPIO_PIN_0;
		}
		else if((_hw_model == HW_MODEL_UTM7G_04) || (_hw_model == HW_MODEL_IPXM4CE_0412)) {
			printk("[EXT_DRV][%s][%d] 4CH\n", __FUNCTION__, __LINE__);
			gpio_bank=GPIO_BANK2; gpio_pin=GPIO_PIN_21;
		}
		else {
			return ;
		}

		printk("[EXT_DRV] Wating Reset..\n", __FUNCTION__, __LINE__);
		#if 0
			for(i=0; i<(1000 * 1000); i++) {
				udelay(1000);
			}
		#endif

		tmp=((32 * gpio_bank) + gpio_pin);
		gpio_bank=tmp;

		if((ret=gpio_direction_output(gpio_bank, GPIO_PIN_HIGH)) != 0) {
			printk("[Board_Reset] Gpio Direction Fail");
			goto drv_ext_system_reset_fail;
		}

		gpio_set_value(gpio_bank, 0);   // Active Low
	#endif

	return ;

drv_ext_system_reset_fail:
	return ;
}

static void drv_ext_cntl_buzzer(void)
{
	#if defined(CHIP_NT9833x)
		int ret=-1, gpio_pin=0;
		unsigned int cnt=0;

		if(_hw_model == HW_MODEL_IPXP5_3296) {
			gpio_pin=C_GPIO(8);
		} else if(_hw_model == HW_MODEL_IPXP5_3296) {
			gpio_pin=C_GPIO(8);
		}
		else {
			goto drv_ext_buzzer_fail;
		}

		if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
			printk("[Buzzer] Gpio Direction Fail");
			goto drv_ext_buzzer_fail;
		}

		while(1) {
			if((cnt % 2) == 0) {
				gpio_set_value(gpio_pin, 0);
			}
			else {
				gpio_set_value(gpio_pin, 1);
			}

			drv_ext_delay_func(10);
			cnt++;
		}
	#endif

drv_ext_buzzer_fail:

	return ;
}

static void drv_ext_delay_func(int ms)
{
	int cnt=0;

	for(cnt=0; cnt<ms; cnt++) {
		mdelay(ms);
	}
}

static int drv_ext_open(struct inode *inode, struct file *filp)
{
	return 0;
}

static int drv_ext_release(struct inode *inode, struct file *filp)
{
	return 0;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int drv_ext_ioctl(struct inode *inode, struct file *flip,
					   unsigned int cmd, unsigned long arg)
#else
static long drv_ext_ioctl(struct file *flip,
					   unsigned int cmd, unsigned long arg)
#endif
{
	int err, size;
	
	dprintk(1, "%s called\n", __PRETTY_FUNCTION__);
	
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

	switch (_IOC_NR(cmd)) {
		case _IOC_NR(DRV_EXT_SYSTEM_RESET):
		{
			unsigned int data=0;

			if(copy_from_user((void *)&data, (void *)arg, sizeof(unsigned int)))
				return -EFAULT;
			drv_ext_system_reset(data);
		}
		break;
		case _IOC_NR(DRV_EXT_CNTL_BUZZER):
		{
			drv_ext_cntl_buzzer();
		}
		break;
		default:
			dprintk(1, "%s Invalid cmd\n", __PRETTY_FUNCTION__);
			return -EINVAL;
	}

	return 0;
}

static struct file_operations fops_drv_ext = {
	.owner		= THIS_MODULE,
	#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
		.ioctl		= drv_ext_ioctl,
	#else
		.unlocked_ioctl    = drv_ext_ioctl,
	#endif
	.open		= drv_ext_open,
	.release	= drv_ext_release,
};

static int __init drv_ext_init(void)
{
	struct device *class_dev;

	dprintk(0, "[DRV_EXT Driver Load]\n");
	dprintk(0, "%s\n", version.rcsversion );
	dprintk(0, "%s\n", version.rcstime);

	if(alloc_chrdev_region(&_dev_number, 0, 1, DEV_NAME_DRV_EXT) < 0)
	{
		dprintk(0, "Can't register device\n");
		goto drv_ext_drv_load_fail;
	}
	else
		dprintk(1, "MAJOR[%d] MINOR[%d]\n", MAJOR(_dev_number), MINOR(_dev_number));

	_class_drv_ext = class_create(THIS_MODULE, DEV_NAME_DRV_EXT);

	cdev_init(&_cdev_drv_ext, &fops_drv_ext);
	_cdev_drv_ext.owner = THIS_MODULE;

	if(cdev_add(&_cdev_drv_ext, _dev_number, 1))
	{
		dprintk(0, "[DRV_EXT cdev add fail!]\n");
		goto drv_ext_drv_load_fail;
	}
	class_dev = device_create(_class_drv_ext, NULL, _dev_number, NULL, DEV_NAME_DRV_EXT);
	if(IS_ERR(class_dev))
	{
		cdev_del(&_cdev_drv_ext);
		dprintk(0, "[DRV_EXT class_dev fail!]\n");
		goto drv_ext_drv_load_fail;
	}
	else
		dprintk(1, "DRV_EXT Device allocation Complete.\n");

	_hw_model= itx_check_model();

//	drv_ext_system_reset(1);
//	drv_ext_cntl_buzzer();

	dprintk(0, "[DRV_EXT Model -> 0x%08x Driver Load OK]\n", _hw_model);

	return 0;

drv_ext_drv_load_fail:
	return -1;
}

static void __exit drv_ext_exit(void)
{
	unregister_chrdev_region(_dev_number, 1);
	device_destroy(_class_drv_ext, _dev_number);
	class_destroy(_class_drv_ext);

	dprintk(0, "DRV_EXT Driver Remove OK\n");
}

module_init(drv_ext_init);
module_exit(drv_ext_exit);

/****************************************************************************

	$Log: not supported by svn $
	Revision 1.5  2013/07/15 05:29:31  pakkhmannf

****************************************************************************/
