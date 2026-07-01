/* set tabspace4 */
/****************************************************************************
*  (c) COPYRIGHT 2006  Intellix                                             *
*  																			*
*  ALL RIGHT RESERVED														*
*  																			*
*  Intellix 																*
*																			*
* ***************************************************************************
  ..........................................................................

	MODULE		:
	DESCRIPTION :

	key driver

  ..........................................................................
*/ 

#define DEBUG_KEY_BUZZER

/** ********************************************************************* **
 ** includes
 ** ********************************************************************* **/    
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
#include <linux/cdev.h>
#include <linux/platform_device.h>
#include <linux/gpio.h>

#include <asm/uaccess.h>
#include <linux/ioport.h>
#include <asm/io.h>

#include <linux/vermagic.h>
#include <linux/version.h>

#include "key.h"
#include <itx_hw.h>				// in kernel
#include <linux/gpio.h>
#include <dt-bindings/gpio/nvt-gpio.h>      // for na51090-A64

/** version infomation **/
#define MODULE_NAME  		"KEY"
#define MODULE_VENDOR		"ITX security"
#define DOT					"."

#define MODULE_MAJOR		"1"
#define MODULE_MINOR		"0"
#define MODULE_BUILD		"002"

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

MODULE_DESCRIPTION("nf key driver");
MODULE_AUTHOR("pakkhman");
MODULE_LICENSE("Dual BSD/GPL");

/** structure definition **/
struct key_timer {
	struct timer_list timer;
	unsigned int is_pressed;
	u_int cur_state;
	u_int old_state;
	u_int event;
	int debounce[KEY_MAX_NR];
};

struct key_info_st {
	struct key_timer	KeyTimer;
	struct work_struct	key_bh;
};


/** debug option definition **/
static int debug = 0;
module_param(debug, int, S_IRUGO);
MODULE_PARM_DESC(debug, "Debug level (0-1)");

#define	dprintk(num, format, args...) \
	do { \
		if (debug >= num) \
			printk(format, ##args); \
	} while (0)

/** extern function definition **/

/** static functoin definition **/
static dev_t _dev_number;
static struct class *_class_key=NULL;
static struct cdev _cdev_key;
static void key_workq_key_bh(struct work_struct *arg);
static void __exit Key_exit(void);
static void key_timer_func(struct timer_list *timer);
static u_char key_get_result(void);

/** global variable definition **/
static struct key_info_st _key_info;
static int	_key_enable_flag=0;

static u_int 	ReadQ[KEY_MAX_QUEUE_CNT];
static u_long 	ReadQCount=0;
static u_long 	ReadQHead=0;
static u_long	ReadQTail=0;

static int _model=0;

DECLARE_WAIT_QUEUE_HEAD(KeyWaitQueue_Read);

/** extern variable definition **/
extern int itx_check_model(void);

/**
	Frunctin Start
**/
static void key_register_kerneltimer(struct key_timer *pdata, unsigned long interval)
{
	timer_setup(&pdata->timer, key_timer_func, 0);
	pdata->timer.expires = get_jiffies_64() + interval;
	#if 1
		mod_timer(&pdata->timer, jiffies + interval);     // 10ms delay
	#else
		mod_timer(&pdata->timer, jiffies + (1 * HZ));   // 1sec .. for test
	#endif

}

static void key_timer_func(struct timer_list *timer)
{
	struct key_timer *pdata=from_timer(pdata, timer, timer);

	schedule_work(&_key_info.key_bh);

	#if 1
		mod_timer(&pdata->timer, jiffies + KEY_POLLING_INTERVAL(10));     // 10ms delay
	#else
		mod_timer(timer, jiffies + (1 * HZ));   // 1sec .. for test
	#endif
}

static u_char key_get_result(void)
{
	u_char key=0;
	int ret=-1, gpio_bank=0, gpio_pin=0;
	u_int tmp=0;

	if(_model == HW_MODEL_IPXP5_3296) {
		gpio_bank=D_GPIO(0);
	} else if(_model == HW_MODEL_IPXP5_1648) {
		gpio_bank=D_GPIO(0);
	}
	else {

		tmp=((32 * gpio_bank) + gpio_pin);
		gpio_bank=tmp;

	}

	if((ret=gpio_direction_input(gpio_bank)) != 0) {
		printk("[Factory Key] Gpio Dir Input Fail");
		goto key_fail;
	}
	
	key=gpio_get_value(gpio_bank);
		
	key = (~key & 0x1);

	dprintk(1, "Key[0x%02x]\n", key);

	return key;

key_fail:
	return key;
}

static void key_workq_key_bh(struct work_struct *arg)
{
	struct key_info_st	*info = container_of(arg, struct key_info_st, key_bh);
	struct key_timer *pdata = NULL;
	int event=0, i=0;
	u_char status=0;

	if (arg) {
		pdata = &info->KeyTimer;
		status = key_get_result();

		for(i=0; i<KEY_MAX_NR; i++)
		{
			if (status & (1 << i)) {
				if (pdata->cur_state & (1 << i))
					pdata->debounce[i] = 0;
				else
					pdata->debounce[i]++;
			}
			else { 
				if (pdata->cur_state & (1 << i))
					pdata->debounce[i]++;
				else
					pdata->debounce[i] = 0;
			}

			if (pdata->debounce[i] >= 3) {
				event++;
				pdata->cur_state ^= (1 << i);
				pdata->debounce[i] = 0;
			}
		}

		if (event) {
			dprintk(1, "Key Detected.. State[0x%08X] Old[0x%08X] Event[0x%08X]\n",
					status, pdata->old_state, pdata->event);

			pdata->event = pdata->cur_state ^ pdata->old_state;
			pdata->old_state = pdata->cur_state;

			if (ReadQCount < KEY_MAX_QUEUE_CNT && _key_enable_flag) {
				ReadQ[ReadQHead] =  (pdata->cur_state & 0x00000001);
				dprintk(1, "key detected state = 0x%08x qCnt[%ld]\n",
							ReadQ[ReadQHead], ReadQCount);
				ReadQHead = (ReadQHead + 1) & (KEY_MAX_QUEUE_CNT - 1);
				ReadQCount++;

				wake_up_interruptible(&KeyWaitQueue_Read);
			}
		}
	}
}

static int key_open(struct inode *inode, struct file *filp)
{
	filp->private_data = &_key_info.KeyTimer;
	return 0;
}

static int key_release(struct inode *inode, struct file *filp)
{
	return 0;
}

static ssize_t key_read(struct file *filp, char *buf, size_t count, loff_t *f_pos)
{
	int realmax, loop, retstate;
	if ((!ReadQCount) && (filp->f_flags & O_NONBLOCK))
		return -EAGAIN;

	retstate = wait_event_interruptible(KeyWaitQueue_Read, ReadQCount);

	if (retstate) return retstate;
	
	realmax = 0;
	
	if (ReadQCount) {
		if (ReadQCount <= count)
			realmax = ReadQCount;
		else
			realmax = count;
			
		for (loop = 0; loop < realmax; ++loop) {
			put_user(ReadQ[ReadQTail], (unsigned int *)buf + loop);
			ReadQTail = (ReadQTail + 1) & (KEY_MAX_QUEUE_CNT - 1);
			ReadQCount--;
		}
		
	}
	return realmax;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int key_ioctl(struct inode *inode, struct file *flip,
					   unsigned int cmd, unsigned long arg)
#else
static long key_ioctl(struct file *flip,
					   unsigned int cmd, unsigned long arg)
#endif
{
	int err=0, size=0;
	
	if (_IOC_TYPE(cmd) != KEY_IOCTL_MAGIC)		return -EINVAL;
	if (_IOC_NR(cmd) >= KEY_IOCTL_MAXNR)		return -EINVAL;
	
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

		case _IOC_NR(KEY_FLAG_ENABLE):
		{
			dprintk(1, "** DRV MSG ** KEY_FLAG_ENABLE\n");
			_key_enable_flag=KEY_TRUE;
		}
		break;
		case _IOC_NR(KEY_FLAG_DISABLE):
		{
			dprintk(1, "** DRV MSG ** KEY_FLAG_DISABLE\n");
			_key_enable_flag=KEY_FALSE;
		}
		break;
		default:
			dprintk(1, "Invalid cmd\n");
			return -EINVAL;
	}
	return 0;
}

static unsigned int key_poll(struct file *file, poll_table *wait)
{
	unsigned int mask = 0;
	poll_wait(file, &KeyWaitQueue_Read, wait);
	if (ReadQCount)
		mask |= POLLIN | POLLRDNORM;
	return mask;
}

static struct file_operations key_fops = {
	.owner		= THIS_MODULE,
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
	.ioctl		= key_ioctl,
#else
    .unlocked_ioctl    = key_ioctl,
#endif
	.open		= key_open,
	.read		= key_read,
	.poll		= key_poll,
	.release	= key_release,
};

static int __init Key_init(void)
{
	struct device *class_dev;

	dprintk(0, "[DRV][KEY] Driver Load..\n");
	dprintk(0, "[DRV][KEY] %s\n", version.rcsversion );
	dprintk(0, "[DRV][KEY] %s\n", version.rcstime);

	_model=itx_check_model();

	if(alloc_chrdev_region(&_dev_number, 0, 1, KEY_DEV_NAME) < 0)
	{
		dprintk(0, "[DRV][KEY] Can't register device\n");
		goto key_drv_load_fail;
	}
	else
		dprintk(1, "[DRV][KEY] MAJOR[%d] MINOR[%d]\n", MAJOR(_dev_number), MINOR(_dev_number));

	_class_key = class_create(THIS_MODULE, KEY_DEV_NAME);

	cdev_init(&_cdev_key, &key_fops);
	_cdev_key.owner = THIS_MODULE;

	if(cdev_add(&_cdev_key, _dev_number, 1))
	{
		dprintk(0, "[DRV][KEY] Key cdev add fail!\n");
		goto key_drv_load_fail;
	}
	class_dev = device_create(_class_key, NULL, _dev_number, NULL, KEY_DEV_NAME);
	if(IS_ERR(class_dev))
	{
		cdev_del(&_cdev_key);
		dprintk(0, "[DRV][KEY] class_dev fail!\n");
		goto key_drv_load_fail;
	}
	else
		dprintk(1, "[DRV][KEY] allocation Complete.\n");

	if(_model == HW_MODEL_IPXP5_3296) {
		int ret=0, gpio_pin=0;

		gpio_pin=D_GPIO(0);
		ret=gpio_request(gpio_pin, "key");
		if(ret == -EINVAL) {
			printk("[DRV][KEY] key gpio requesting pin %u failed\n", gpio_pin);

			goto key_drv_load_fail;
		}
	} else if(_model == HW_MODEL_IPXP5_1648) {
		int ret=0, gpio_pin=0;

		gpio_pin=D_GPIO(0);
		ret=gpio_request(gpio_pin, "key");
		if(ret == -EINVAL) {
			printk("[DRV][KEY] key gpio requesting pin %u failed\n", gpio_pin);

			goto key_drv_load_fail;
		}
	}

	INIT_WORK(&_key_info.key_bh ,(void*)key_workq_key_bh); 

	/** 10ms interval **/
	key_register_kerneltimer(&_key_info.KeyTimer, KEY_POLLING_INTERVAL(10));
	
	dprintk(0, "[DRV][KEY] Load OK 0x%08x\n", _model);

	return 0;

key_drv_load_fail:

	return -1;
}

static void __exit Key_exit(void)
{
	del_timer(&_key_info.KeyTimer.timer);

	device_destroy(_class_key, _dev_number);
	class_destroy(_class_key);


	dprintk(0, "[DRV][KEY] Removed OK..\n");
}

module_init(Key_init);
module_exit(Key_exit);
