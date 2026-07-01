/* set tabspace4 */
/****************************************************************************
*  (c) COPYRIGHT 2006  Intellix                                             *
*  																			*
*  ALL RIGHT RESERVED														*
*  																			*
*  Intellix 																*
*																			*
* ***************************************************************************


	$Author: pakkhmannf $

  	$Date: 2013-04-03 02:24:30 $	

  ..........................................................................

	MODULE		: alarm_in.c
	DESCRIPTION:

	Alarm In Driver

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
#include <linux/slab.h>		// kmalloc

#include <asm/uaccess.h>
#include <asm/io.h>

#include <linux/vermagic.h>

#include "alarm_in.h"
#include <itx_hw.h>			// in kernel
#include <linux/gpio.h>

#include <linux/cdev.h>
#include <linux/platform_device.h>

#if defined(CONFIG_ENABLE_MICOM)
	#include "../micom/drv_micom.h"
#endif

#define MODULE_NAME			"ALARM_IN"
#define MODULE_VENDOR		"ITX security"
#define DOT					"."

#define MODULE_MAJOR		"1"
#define MODULE_MINOR		"01"
#define MODULE_BUILD		"002"

#define	dprintk(num, format, args...) \
	do { \
		if (debug >= num) \
			printk(format, ##args); \
	} while (0)

//#define ALARM_IN_DRIVER_TEST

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
MODULE_DESCRIPTION("Alarm In Driver");
MODULE_AUTHOR("pakkhman");
MODULE_LICENSE("Dual BSD/GPL");

static int debug=0;
module_param(debug, int, 0);
MODULE_PARM_DESC(debug, "Debug level (0-1)");


/** global variable definition **/
struct alarm_in_timer {
	struct timer_list timer;
	u_int state_curr;
	u_int state_old;
	u_int event;
	char debounce[ALARM_NR_16];
};

struct alarm_in_info_st{
	struct alarm_in_timer	AlarmInTimer;
	struct work_struct		alarm_in_bh;
};

static u_int ReadQ[ALARM_IN_MAX_QUEUE_CNT];
static unsigned long ReadQCount = 0;
static unsigned long ReadQHead = 0;
static unsigned long ReadQTail = 0;
static int _model=0;
static char _model_type=0;
static int _alarm_num = 0;

static dev_t _dev_number;
static struct class *_class_alarm_in = NULL;
struct cdev _cdev_alarm_in;

static struct alarm_in_info_st info_alarm_in;
static int alarm_in_enable_flag = 0;
static u_int alarm_in_type_bitfield = 0; // NO = 0, NC = 1
static u_int alarm_in_onoff_bitfield = 0; // ON = 1, OFF = 0

/** static functoin definition **/
#if 0
static void alarm_in_timer_func(unsigned long arg);
#else
static void alarm_in_timer_func(struct timer_list *timer);
#endif
static void alarm_in_set_onoff(u_int ch);
#if defined(CONFIG_ENABLE_MICOM)
static u_int alarm_in_get_result_micom(int model);
#endif
static u_int alarm_in_get_result(void);
static int alarm_in_is_on(int ch);
static void alarm_in_register_kerneltimer(struct alarm_in_timer *pdata, unsigned long interval);

DECLARE_WAIT_QUEUE_HEAD(AlarmInWaitQueue_Read);

/** extern function definition **/
extern int itx_check_model(void);
extern char itx_check_model_type(void);
#if defined(CONFIG_ENABLE_MICOM)
extern unsigned long long micom_read(u_char addr, u_char length, int idx);
extern int micom_write(u_char addr, u_char length, char* data);
#endif

/**
  Function Start!
**/
static void alarm_in_set_onoff(u_int ch)
{
	alarm_in_onoff_bitfield |= (1 << ch);
}

static void realarm_in_set_onoff(int ch)
{
	alarm_in_onoff_bitfield &= ~(1 << ch);
}

#if defined(CONFIG_ENABLE_MICOM)
static u_int alarm_in_get_result_micom(int model)
{
	unsigned long long data_alarm=0;
	unsigned int value=0;
	char ari=0, panic=0;
	int i = 0;

	data_alarm = ~(micom_read(MICOM_CMD_GET_ALARM_IN, 0x10, MICOM_IDX_SENSOR) & 0xffffffff);
	for(i = 0; i<ALARM_NR_16; i++)
	{
		value |= ( ((data_alarm) & (0x1<<(2*i))) >> i );
	}

	ari=~(micom_read(MICOM_CMD_GET_ARI, 0x1, MICOM_IDX_SENSOR)) & 0x1;
	panic=~(micom_read(MICOM_CMD_GET_PANIC, 0x1, MICOM_IDX_SENSOR)) & 0x1;

	if(ari) {
		value |= (1 << 16);
	}
	else {
		value &= ~(1 << 16);
	}

	if(panic) {
		value |= (1 << 17);
	}
	else {
		value &= ~(1 << 17);
	}
	
	#if 0
		if(value!=0x0)
			printk("[ALARM]: value[%x], data[%llu], ari[%x], panic[%x] \n", value, data_alarm, ari, panic);
	#endif

	value ^= alarm_in_type_bitfield;

	return value;
}
#endif
static u_int alarm_in_get_result(void)
{
	u_int sensor_val=0;

	if(_model == HW_MODEL_IPXP5_3296) {
		#if defined(CONFIG_ENABLE_MICOM)
		return alarm_in_get_result_micom(_model);
		#else
		return sensor_val;
		#endif
	} else if (_model == HW_MODEL_IPXP5_1648) {
		#if defined(CONFIG_ENABLE_MICOM)
		return alarm_in_get_result_micom(_model);
		#else
		return sensor_val;
		#endif		
	}
	else {
		printk("[DVR][AlarmIn][RD] unknown model.. [0x%08x]\n", _model);
		goto alarm_in_fail;
	}

	return sensor_val;

alarm_in_fail:
	return sensor_val;
}

static int alarm_in_is_on(int ch)
{
	return alarm_in_onoff_bitfield & (1 << ch);
}

static void alarm_in_register_kerneltimer(struct alarm_in_timer *pdata, unsigned long interval)
{
	timer_setup(&pdata->timer, alarm_in_timer_func, 0);
	pdata->timer.expires = get_jiffies_64() + interval;
	#if 1
		mod_timer(&pdata->timer, jiffies + interval);	// 800ms 
	#else
		mod_timer(&pdata->timer, jiffies + (1 * HZ));	// 1sec .. for test
	#endif
	
}

static void alarm_in_timer_func(struct timer_list *timer)
{
	struct alarm_in_timer *pdata=from_timer(pdata, timer, timer);

	schedule_work(&info_alarm_in.alarm_in_bh);

	#if 1
		mod_timer(&pdata->timer, jiffies + POLLING_INTERVAL_ALARM_IN(1));	// 100ms -> 10ms
	#else
		mod_timer(&pdata->timer, jiffies + (1 * HZ));	// 1sec .. for test
	#endif
}

static void alarm_in_workq_bh(struct work_struct *arg)
{
	struct alarm_in_info_st	*info = container_of(arg, struct alarm_in_info_st, alarm_in_bh);
	struct alarm_in_timer *pdata = NULL;
	u_int status=0;
	int i=0, event = 0;

	if (arg) {
		pdata = &info->AlarmInTimer;
		status = alarm_in_get_result();
 
		for (i = 0; i<_alarm_num+2; ++i) {
			if ((status & (1 << i)) && alarm_in_is_on(i)) {
				if (pdata->state_curr & (1 << i))
					pdata->debounce[i] = 0;
				else
					pdata->debounce[i]++;
			}
			else {
				if (pdata->state_curr & (1 << i))
					pdata->debounce[i]++;
				else
					pdata->debounce[i] = 0;
			}
			if (pdata->debounce[i] >= 6) {
				event++;
				pdata->state_curr ^= (1 << i);
				pdata->debounce[i] = 0;
			}
		}
	
		if (event) {
			dprintk(1, "[DVR][AlarmIn][Q] alarm detected state[0x%08X] [0x%08X][0x%08X]\n", 
					status, pdata->state_old, pdata->event);

			pdata->event = pdata->state_curr ^ pdata->state_old;
			pdata->state_old = pdata->state_curr;
		
			if (ReadQCount < ALARM_IN_MAX_QUEUE_CNT && alarm_in_enable_flag) {

				if(_alarm_num == ALARM_NR_16) {
					ReadQ[ReadQHead] =  (pdata->state_curr & 0x0003ffff);
				}
				else if(_alarm_num == ALARM_NR_8) {
					ReadQ[ReadQHead] =  (pdata->state_curr & 0x000003ff);
				}
				else if(_alarm_num == ALARM_NR_4) {
					ReadQ[ReadQHead] =  (pdata->state_curr & 0x0000000f);
				}
				else {
					ReadQ[ReadQHead] =  (pdata->state_curr & 0x00000001);
				}

				dprintk(1, "[DVR][AlarmIn][Q] alarm detected state = 0x%08x qCnt[%ld]\n",
							ReadQ[ReadQHead], ReadQCount);
				ReadQHead = (ReadQHead + 1) & (ALARM_IN_MAX_QUEUE_CNT - 1);
				ReadQCount++;
				
				wake_up_interruptible(&AlarmInWaitQueue_Read);
			}
		}
	}
}

static int alarm_in_open(struct inode *inode, struct file *filp)
{
	filp->private_data = &info_alarm_in.AlarmInTimer;
	return 0;
}

static int alarm_in_release(struct inode *inode, struct file *filp)
{
	return 0;
}

static ssize_t alarm_in_read(struct file *filp, char *buf, size_t count, loff_t *f_pos)
{
	int realmax, loop, retstate;
	
	if ((!ReadQCount) && (filp->f_flags & O_NONBLOCK))
		return -EAGAIN;
		
	retstate = wait_event_interruptible(AlarmInWaitQueue_Read, ReadQCount);
	
	if (retstate) return retstate;
	
	realmax = 0;
	
	if (ReadQCount) {
		if (ReadQCount <= count)
			realmax = ReadQCount;
		else
			realmax = count;
			
		for (loop = 0; loop < realmax; ++loop) {
			put_user(ReadQ[ReadQTail], (u_int *)buf + loop);
			ReadQTail = (ReadQTail + 1) & (ALARM_IN_MAX_QUEUE_CNT - 1);
			ReadQCount--;
		}
	}
	return realmax;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int alarm_in_ioctl(struct inode *inode, struct file *flip,
					   u_int cmd, unsigned long arg)
#else
static long alarm_in_ioctl(struct file *flip,
					   u_int cmd, unsigned long arg)
#endif
{
	int err, size;
	
	dprintk(1, "[DVR][AlarmIn][I] ioctl called\n");
	
	if (_IOC_TYPE(cmd) != ALARM_IN_IOCTL_MAGIC)	return  -EINVAL;
	
	if (_IOC_NR(cmd) >= ALARM_IN_IOCTL_MAXNR)	return -EINVAL;
	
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
		case _IOC_NR(ALARM_IN_ONOFF):
		{
			int is_on;
			if(copy_from_user((void *)&is_on, (void *)arg, size))
				return -EFAULT;
		
			alarm_in_enable_flag = is_on;
		}
		break;
		case _IOC_NR(ALARM_IN_SCAN_ON):
		{
			// 1개의 채널�??�력?�다.
			int val;
			if(copy_from_user((void *)&val, (void *)arg, size))
				return -EFAULT;
			alarm_in_set_onoff(val);
		}
		break;
		case _IOC_NR(ALARM_IN_SCAN_OFF):
		{
			// 1개의 채널�??�력?�다.
			int val;
			if(copy_from_user((void *)&val, (void *)arg, size))
				return -EFAULT;
			realarm_in_set_onoff(val);
		}
		break;
		case _IOC_NR(ALARM_IN_CHG_MODE):
		{
			/* cheage mode NC mode <-> NO mode */
			u_int val;

			if(copy_from_user((void *)&val, (void *)arg, size))
				return -EFAULT;

			alarm_in_type_bitfield = val;

			dprintk(2, "[DVR][AlarmIn][I] type_bitfield : %08x\n", alarm_in_type_bitfield);
		}
		break;
		case _IOC_NR(ALARM_IN_SCAN_ALL_ON):
		{
			alarm_in_onoff_bitfield = 0xffff;	
		}
		break;
		case _IOC_NR(ALARM_IN_SCAN_ALL_OFF):
		{
			alarm_in_onoff_bitfield = 0x0;
		}
		break;
		case _IOC_NR(ALARM_IN_SCAN_ARI_PANIC_BIT):
		{
			dprintk(0, "[DVR][AlarmIn][I] ALARM_IN_SCAN_ARI_PANIC_BIT Ioctl Not Implemented!!\n");
		}
		break;
		case _IOC_NR(ALARM_IN_REG_DUMP):
		{
			u_int val;
		
			val =alarm_in_onoff_bitfield; 
			if(copy_to_user((void*)arg, (void *)&val, size))
				return -EFAULT;
		}
		break;
		case _IOC_NR(ALARM_IN_READ):
		{
			u_int val;
			val = alarm_in_get_result();
			if (copy_to_user((void*)arg, (void *)&val, size))
			{
				return -EFAULT;
			}
		}
		break;
		case _IOC_NR(ALARM_IN_GET_CURR_VAL):
		{
			u_int val;
			val = alarm_in_get_result();
			if (copy_to_user((void*)arg, (void *)&val, size))
			{
				return -EFAULT;
			}
		}
		break;
		default:
			dprintk(1, "[DVR][AlarmIn] Invalid cmd\n");
			return -EINVAL;
	}

	return 0;
}

static u_int alarm_in_poll(struct file *file, poll_table *wait)
{
	u_int mask = 0;
	
	poll_wait(file, &AlarmInWaitQueue_Read, wait);
	
	if (ReadQCount)
		mask |= POLLIN | POLLRDNORM;

	return mask;
}

static struct file_operations fops_alarm_in = {
	.owner		= THIS_MODULE,
	#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
		.ioctl		= alarm_in_ioctl,
	#else
		.unlocked_ioctl    = alarm_in_ioctl,
	#endif
	.open		= alarm_in_open,
	.read		= alarm_in_read,
	.poll		= alarm_in_poll,
	.release	= alarm_in_release,
};

static int __init alarm_in_init(void)
{
	struct device *class_dev;

	dprintk(0, "[DVR][AlarmIn] Driver Load\n");
	dprintk(0, "[DVR][AlarmIn] %s\n", version.rcsversion );
	dprintk(0, "[DVR][AlarmIn] %s\n", version.rcstime);

	_model=itx_check_model();
	_model_type=itx_check_model_type();

	if(_model == HW_MODEL_IPXP5_3296) {
		_alarm_num=ALARM_NR_16;
	} else if (_model == HW_MODEL_IPXP5_1648) {
		_alarm_num=ALARM_NR_16;
	}
	else {
		_alarm_num=ALARM_NR_2;
	}

	if(alloc_chrdev_region(&_dev_number, 0, 1, DEV_NAME_ALARM_IN) < 0) {
		dprintk(0, "[DVR][AlarmIn] Can't register device\n");
		goto alarm_in_drv_load_fail;
	}
	else {
		dprintk(1, "[DVR][AlarmIn] MAJOR[%d] MINOR[%d]\n", MAJOR(_dev_number), MINOR(_dev_number));
	}

	_class_alarm_in = class_create(THIS_MODULE, DEV_NAME_ALARM_IN);

	cdev_init(&_cdev_alarm_in, &fops_alarm_in);
	_cdev_alarm_in.owner = THIS_MODULE;

	if(cdev_add(&_cdev_alarm_in, _dev_number, 1)) {
		dprintk(0, "[DVR][AlarmIn]cdev add fail!\n");
		goto alarm_in_drv_load_fail;
	}
	class_dev = device_create(_class_alarm_in, NULL, _dev_number, NULL, DEV_NAME_ALARM_IN);
	if(IS_ERR(class_dev)) {
		cdev_del(&_cdev_alarm_in);
		dprintk(0, "[DVR][AlarmIn] class_dev fail!\n");
		goto alarm_in_drv_load_fail;
	}
	else {
		dprintk(1, "[DVR][AlarmIn] Device allocation Complete.\n");
	}


	INIT_WORK(&info_alarm_in.alarm_in_bh, (void *)alarm_in_workq_bh);

	// 100ms interval
	alarm_in_register_kerneltimer(&info_alarm_in.AlarmInTimer, POLLING_INTERVAL_ALARM_IN(1));

	#ifdef ALARM_IN_DRIVER_TEST
		{
			int i=0;
			for(i =0; i<_alarm_num; i++)
				alarm_in_set_onoff(i);
			alarm_in_enable_flag=1;
			alarm_in_onoff_bitfield=0xffff;
		}
	#endif

	printk("[DVR][AlarmIn] Load OK [0x%08x][0x%02x]\n", _model, _model_type);

	return 0;

alarm_in_drv_load_fail:
	return -1;
}

static void __exit alarm_in_exit(void)
{
	del_timer(&info_alarm_in.AlarmInTimer.timer);

	unregister_chrdev_region(_dev_number, 1);
	device_destroy(_class_alarm_in, _dev_number);
	class_destroy(_class_alarm_in);

	printk("[DRV][AlarmIn] Driver Remove OK\n");

}

module_init(alarm_in_init);
module_exit(alarm_in_exit);

/****************************************************************************

	 Created 1.5  2013/04/03 16:48:25  pakkhmannf
	 Revision 1.5

****************************************************************************/
