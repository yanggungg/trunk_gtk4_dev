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

	MODULE		: alarm_out.c
	DESCRIPTION:

	Alarm Out Device Driver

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

#include <asm/uaccess.h>
#include <asm/io.h>

#include <linux/vermagic.h>

#include <linux/cdev.h>
#include <linux/platform_device.h>
#include <linux/gpio.h>

#include "alarm_out.h"
#include <itx_hw.h>			// in kernel
#if defined(CONFIG_ENABLE_MICOM)
#include "../micom/drv_micom.h"
#else
#include <linux/gpio.h>	// in kernel
#endif

#define MODULE_NAME  		"ALARM OUT"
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
	"$Buildtime: " __DATE__" "__TIME__ " $",
	"$Magic: " VERMAGIC_STRING " $"
};

MODULE_DESCRIPTION("Alarm Out Driver");
MODULE_AUTHOR("pakkhman");
MODULE_LICENSE("Dual BSD/GPL");

/**
 * Define and Variables 
 **/
static int debug=0;
module_param(debug, int, 0);
MODULE_PARM_DESC(debug, "Debug level (0-1)");

#define	dprintk(num, format, args...) \
	do { \
		if (debug >= num) \
			printk(format, ##args); \
	} while (0)

/** static variable definition **/
struct alarm_out_timer {
	struct timer_list timer;
	unsigned int cur_state;
	int on_period[ALARM_OUT_MAX_NR];
};

struct alarm_out_info_st {
	struct alarm_out_timer		AlarmOutTimer;
	struct work_struct			alarm_out_bh;
};

static int _model=0;
static int _alarm_num=0;
static dev_t _dev_number;
static struct class *_class_alarm_out = NULL;
struct cdev _cdev_alarm_out;

static struct alarm_out_info_st alarm_out_info;
static u_int alarm_out_type_bitfield = 0;	// NO = 0, NC = 1

static u32 _alarm_out_state = 0;			// on/off register
static u32 _alarm_out_enable_flag = 0;		// ==> change
static u16 _alarm_out_cnt = 0;				// on/off register
static u32 _alarm_out_ari_flag=0;			/* flag */
static u32 _is_alarm_out_ari=0;				/* ari event occur? */
static u32 _alarm_out_ari_state=0;			/* ari state */

static u32 _alarm_out_bitmask[ALARM_OUT_MAX_NR] = {
	// Relay
	0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
	0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,

	// Alarm Out
	0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
	0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};

/** 
	Gloval Function Definition 
 **/
static void alarm_out_timer_func(struct timer_list *timer);
static void alarm_out_off(int ch);
static void alarm_out_set_all(int bit_field);

/* define ari */
static void alarm_out_ari_off(void);
static void alarm_out_ari_force_on(void);
static void alarm_out_ari_force_off(int ch);
static void workq_alarm_out_bh(struct work_struct *arg);

/** 
  Extern Function Definition
 **/
extern int itx_check_model(void);
#if defined(CONFIG_ENABLE_MICOM)
extern unsigned long long micom_read(u_char addr, u_char length, int idx);
extern int micom_write(u_char addr, u_char length, char* data);
#endif

/**
	Function Start
 **/
static void alarm_out_register_kerneltimer(struct alarm_out_timer *pdata, unsigned long interval)
{
	timer_setup(&pdata->timer, alarm_out_timer_func, 0);
	pdata->timer.expires = get_jiffies_64() + interval;
	#if 1
		mod_timer(&pdata->timer, jiffies + interval);	// 10ms delay
	#else
		mod_timer(&pdata->timer, jiffies + (1 * HZ));   // 1sec .. for test
	#endif
}

static void alarm_out_timer_func(struct timer_list *timer)
{
	struct alarm_out_timer *pdata=from_timer(pdata, timer, timer);

	schedule_work(&alarm_out_info.alarm_out_bh);

	#if 1
		mod_timer(&pdata->timer, jiffies + ALARM_OUT_POLLING_INTERVAL(1));		// 10ms delay
	#else
		mod_timer(timer, jiffies + (1 * HZ));   // 1sec .. for test
	#endif
}

static void workq_alarm_out_bh(struct work_struct *arg)
{
	struct alarm_out_info_st	*info = container_of(arg, struct alarm_out_info_st, alarm_out_bh);
	struct alarm_out_timer *pdata= NULL;
	unsigned int i=0;

	if (arg) {
		pdata = &info->AlarmOutTimer;
		for (i = 0; i < ALARM_OUT_MAX_NR; ++i) {
			if (_alarm_out_state & _alarm_out_bitmask[i] & _alarm_out_enable_flag) {
				--pdata->on_period[i];
				if (pdata->on_period[i] < 0) alarm_out_off(i);
			}
		}

		if(_is_alarm_out_ari)
		{
			if(_alarm_out_ari_flag)
			{
				_alarm_out_ari_state = _alarm_out_state;
				_alarm_out_ari_flag=0; 
			}
			alarm_out_ari_off();
		}

		dprintk(1, "%s [%d]\n", __PRETTY_FUNCTION__, _alarm_out_cnt);
	}
}

static void alarm_out_ari_off(void)
{
	int ch=0, is_high=0;
	
	for(ch=0; ch<ALARM_OUT_MAX_NR; ch++)
	{
		if(alarm_out_type_bitfield & (1<<ch))
			is_high=1;
		else
			is_high=0;

		if(is_high)     /** N/O **/
		{
			if(!(_alarm_out_ari_state & (1<<ch)))
				alarm_out_ari_force_off(ch);
		}
		else  			/** N/C **/
		{
			if(_alarm_out_ari_state & (1<<ch))
				alarm_out_ari_force_off(ch);
		}
	}
}

static void alarm_out_write(u_int value)
{
	#if defined(CONFIG_ENABLE_MICOM)
		unsigned long long data=0;
		unsigned int tmp1=0, tmp2=0;
		unsigned char buf[8]={0, };
		int cnt=0;

		data=micom_read(MICOM_CMD_SET_ALARM_OUT, 0x8, MICOM_IDX_ALARM_OUT);

		// Relay
		tmp1=(data & 0xffff);
		buf[7]=(tmp1 & 0xff);
		buf[6]=((tmp1 >> 8) & 0xff);
		buf[5]=((tmp1 >> 16) & 0xff);
		buf[4]=((tmp1 >> 24) & 0xff);

		// Alarm Out
		tmp2=((data >> 32) & 0xffff);
		buf[3]=(tmp2 & 0xff);
		buf[2]=((tmp2 >> 8) & 0xff);
		buf[1]=((tmp2 >> 16) & 0xff);
		buf[0]=((tmp2 >> 24) & 0xff);

		#if 0
			printk("[DRV][Alarm Out] RD data 0x%llx buf 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x // value : 0x%08x\n", 
						data, buf[0], buf[1], buf[2], buf[3], buf[4], buf[5], buf[6], buf[7], value);
		#endif

		if(_model == HW_MODEL_IPXP5_3296) {
			unsigned char *p=NULL;

			for(cnt=0; cnt<32; cnt++) {
				if(cnt < 8) {
					p=&buf[7];
				}
				else if((cnt >= 8) && (cnt < 16)) {
					p=&buf[6];
				}
				else if((cnt >= 16) && (cnt < 24)) {
					p=&buf[3];
				}
				else if((cnt >= 24) && (cnt < 32)) {
					p=&buf[2];
				}

				if((value >> cnt) & 0x1) {
					*p |= (1 << (cnt - ((cnt / 8) * 8)));
				}
				else {
					*p &= ~(1 << (cnt - ((cnt / 8) * 8)));
				}
			}
		} else if(_model == HW_MODEL_IPXP5_1648) {
			unsigned char *p=NULL;

			for(cnt=0; cnt<32; cnt++) {
				if(cnt < 8) {
					p=&buf[7];
				}
				else if((cnt >= 8) && (cnt < 16)) {
					p=&buf[6];
				}
				else if((cnt >= 16) && (cnt < 24)) {
					p=&buf[3];
				}
				else if((cnt >= 24) && (cnt < 32)) {
					p=&buf[2];
				}

				if((value >> cnt) & 0x1) {
					*p |= (1 << (cnt - ((cnt / 8) * 8)));
				}
				else {
					*p &= ~(1 << (cnt - ((cnt / 8) * 8)));
				}
			}
		}

		#if 0
			printk("[DRV][Alarm Out] WR data 0x%llx buf 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n", 
						data, buf[0], buf[1], buf[2], buf[3], buf[4], buf[5], buf[6], buf[7]);
		#endif

		micom_write(MICOM_CMD_SET_ALARM_OUT, sizeof(buf), buf);
	#else
		int ret=-1, gpio_bank=0, gpio_pin=0;
		u_int tmp=0;


		if(_model == HW_MODEL_UTM7G_16) {
			gpio_bank=7; gpio_pin=GPIO_PIN_4;
		}
		else if(_model == HW_MODEL_UTM7G_08) {
			gpio_bank=7; gpio_pin=GPIO_PIN_4;
		}
		else if(_model == HW_MODEL_UTM7G_04) {
			gpio_bank=2; gpio_pin=GPIO_PIN_12;
		}

		tmp=((32 * gpio_bank) + gpio_pin);
		gpio_bank=tmp;

		if((ret=gpio_request(gpio_bank, "Alarm_out")) != 0) {
			printk("[DRV][Alarm Out] Gpio Request Fail");
			goto alarm_out_fail;
		}

		if((ret=gpio_direction_output(gpio_bank, GPIO_PIN_HIGH)) != 0) {
			printk("[DRV][Alarm Out] Gpio Direction Fail");
			goto alarm_out_fail;
		}

		if(value & 0x1)
			gpio_set_value(gpio_bank, 1);
		else
			gpio_set_value(gpio_bank, 0);

		gpio_free(gpio_bank);

		return ;

	alarm_out_fail:
		return ;
	#endif
}

static void alarm_out_ari_force_on(void)
{
	_alarm_out_ari_flag = 1;
	alarm_out_write(_alarm_out_state);
}

static void alarm_out_ari_force_off(int ch)
{
	if (alarm_out_type_bitfield & _alarm_out_bitmask[ch])
		_alarm_out_ari_state |= _alarm_out_bitmask[ch];
	else
		_alarm_out_ari_state &= ~_alarm_out_bitmask[ch];
	
	alarm_out_write(_alarm_out_ari_state);
}   

static void alarm_out_on(int ch, unsigned int period)
{
	if (alarm_out_type_bitfield & _alarm_out_bitmask[ch])
		_alarm_out_state &= ~_alarm_out_bitmask[ch];
	else
		_alarm_out_state |= _alarm_out_bitmask[ch];

	alarm_out_write(_alarm_out_state);

	alarm_out_info.AlarmOutTimer.on_period[ch] = period;
}

static void alarm_out_off(int ch)
{
	if (alarm_out_type_bitfield & _alarm_out_bitmask[ch])
		_alarm_out_state |= _alarm_out_bitmask[ch];
	else
		_alarm_out_state &= ~_alarm_out_bitmask[ch];

	alarm_out_write(_alarm_out_state);
}

static void alarm_out_chg_mode(int mode_bit_field)
{
	alarm_out_type_bitfield = mode_bit_field;

	dprintk(1, "[DRV][Alarm Out] alarm_out_type_bitfield : %08x\n", alarm_out_type_bitfield);
}

static void alarm_out_set_all(int bit_field)
{
	_alarm_out_state = bit_field;

	alarm_out_write(_alarm_out_state);
}

static int alarm_out_open(struct inode *inode, struct file *filp)
{
	return 0;
}

static int alarm_out_release(struct inode *inode, struct file *filp)
{
	return 0;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int alarm_out_ioctl(struct inode *inode, struct file *flip,
					   unsigned int cmd, unsigned long arg)
#else
static long alarm_out_ioctl(struct file *flip,
					   unsigned int cmd, unsigned long arg)
#endif
{
	int err, size;
	
	dprintk(1, "[DRV][Alarm Out][I] ioctl called\n");
	
	if (_IOC_TYPE(cmd) != ALARM_OUT_IOCTL_MAGIC)	return -EINVAL;
	if (_IOC_NR(cmd) >= ALARM_OUT_IOCTL_MAXNR)		return -EINVAL;
	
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
	
	switch (cmd) {
		case ALARM_OUT_ON:
		{
			struct alarm_out_cmd val;

			if (copy_from_user((void *)&val, (void *)arg, size))
				return -EFAULT;
			alarm_out_on(val.ch, val.period);
		}
		break;
		case ALARM_OUT_OFF:
		{
			int val;

			if(copy_from_user((void *)&val, (void *)arg, size))
				return -EFAULT;
			alarm_out_off(val);
		}
		break;
		case ALARM_OUT_ARI_FLAG_OFF:        /* alarm_out force off */
		{
			_is_alarm_out_ari=0;
			alarm_out_ari_force_on();
		}
		break;
		case ALARM_OUT_ARI_FLAG_ON:         /* alarm_out force on */
		{
			_is_alarm_out_ari=1;
		}
		break;
		case ALARM_OUT_ENABLE:              /* alarm_out flag enable */
		{
			if(_model == HW_MODEL_IPXP5_3296) {
				_alarm_out_enable_flag=0xffffffff; 
			} else if (_model == HW_MODEL_IPXP5_1648) {
				_alarm_out_enable_flag=0xffffffff;
			}
			else {
				_alarm_out_enable_flag=1; 
			}
		}
		break;
		case ALARM_OUT_CHG_MODE:
		{
			int val=0;

			if(copy_from_user((void *)&val, (void *)arg, size))
				return -EFAULT;

			val ^= 0x00aa;
			alarm_out_chg_mode(val);
		}
		break;
		case ALARM_OUT_GET_MODE:
		{
			u_int val=0;

			val=alarm_out_type_bitfield;

			val ^= 0x00aa;
			if(copy_to_user((void *)arg, (const void *)&val, (unsigned long)size))
				return -EFAULT;
		}
		break;
		case ALARM_OUT_SET_ALL:
		{
			int val=0;

			if(copy_from_user((void *)&val, (void *)arg, size))
				return -EFAULT;

			val ^= 0x00aa;
			alarm_out_set_all(val);
		}
		break;
		default:
			dprintk(1, "[DRV][Alarm Out][I] invalid cmd\n");
			return -EINVAL;
	}
	return 0;
}

static struct file_operations fops_alarm_out = {
	.owner		= THIS_MODULE,
	#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
		.ioctl		= alarm_out_ioctl,
	#else
		.unlocked_ioctl    = alarm_out_ioctl,
	#endif
	.open		= alarm_out_open,
	.release	= alarm_out_release,
};

static int __init alarm_out_init(void)
{
	struct device *class_dev;

	dprintk(0, "[DRV][Alarm Out] Driver Load..\n");
	dprintk(0, "[DRV][Alarm Out] %s\n", version.rcsversion );
	dprintk(0, "[DRV][Alarm Out] %s\n", version.rcstime);

	_model=itx_check_model();
	if(_model == HW_MODEL_IPXP5_3296) {
		_alarm_num=ALARM_OUT_D_NR_16 + ALARM_OUT_A_NR_16;
	} else if (_model == HW_MODEL_IPXP5_1648) {
		_alarm_num=ALARM_OUT_D_NR_16 + ALARM_OUT_A_NR_16;
	}
	else {
		_alarm_num=ALARM_OUT_D_NR_1;
	}

	if(alloc_chrdev_region(&_dev_number, 0, 1, DEV_NAME_ALARM_OUT) < 0)
	{
		dprintk(0, "[DRV][Alarm Out] Can't register device\n");
		goto alarm_out_drv_load_fail;
	}
	else
		dprintk(1, "[DRV][Alarm Out] MAJOR[%d] MINOR[%d]\n", MAJOR(_dev_number), MINOR(_dev_number));

	_class_alarm_out = class_create(THIS_MODULE, DEV_NAME_ALARM_OUT);

	cdev_init(&_cdev_alarm_out, &fops_alarm_out);
	_cdev_alarm_out.owner = THIS_MODULE;

	if(cdev_add(&_cdev_alarm_out, _dev_number, 1))
	{
		dprintk(0, "[DRV][Alarm Out] cdev add fail!\n");
		goto alarm_out_drv_load_fail;
	}
	class_dev = device_create(_class_alarm_out, NULL, _dev_number, NULL, DEV_NAME_ALARM_OUT);
	if(IS_ERR(class_dev))
	{
		cdev_del(&_cdev_alarm_out);
		dprintk(0, "[DRV][Alarm Out] class_dev fail!\n");
		goto alarm_out_drv_load_fail;
	}
	else
		dprintk(1, "[DRV][Alarm Out] Device allocation Complete.\n");


	INIT_WORK(&alarm_out_info.alarm_out_bh, (void *)workq_alarm_out_bh);
	
	// 10ms interval
	alarm_out_register_kerneltimer(&alarm_out_info.AlarmOutTimer, ALARM_OUT_POLLING_INTERVAL(1));

	printk("[DRV][Alarm Out] Driver Load OK.. 0x%08x\n", _model);
	
	#if defined(ALARM_OUT_DEBUG)
		{
			int ch=0;

			_alarm_out_enable_flag=0xffffffff;

			ch=0;
			if(ch >= ALARM_OUT_MAX_NR)
			{
				printk("[DRV][Alarm Out] CH Num is wrong!!\n");
				return 0;
			}

			#if 0
				alarm_out_off(ch);
			#else
				for(ch=0; ch<(ALARM_OUT_D_NR_16 + ALARM_OUT_A_NR_16); ch++) {
					alarm_out_on(ch, 0xffff);
				}
			#endif
		}
	#endif

	return 0;

alarm_out_drv_load_fail:
	return -1;
}

static void __exit alarm_out_exit(void)
{
	del_timer(&alarm_out_info.AlarmOutTimer.timer);

	unregister_chrdev_region(_dev_number, 1);
	device_destroy(_class_alarm_out, _dev_number);
	class_destroy(_class_alarm_out);

	printk("[DRV][Alarm Out] Driver Remove OK\n");
}

module_init(alarm_out_init);
module_exit(alarm_out_exit);

/****************************************************************************

	$Log: not supported by cvs2svn $
	Revision 1.5  2008/10/31 05:29:31  pakkhmannf
	add enable_flag about each device
	add ioctl (sensor.c)
	
	Revision 1.4  2008/10/15 05:14:46  choissinf
	modify version info
	
	Revision 1.3  2008/10/01 06:35:25  pakkhmannf
	add keypad.c remocon.c <--- buzzer on function in buzzer.c
	add ioctl d1? 4d1? in buzzer.c
	
	Revision 1.2  2008/09/29 13:31:19  choissinf
	add version info
	
	Revision 1.1.1.1  2008/09/26 07:55:14  choissinf
	nf_host
	
	Revision 1.4  2006/08/23 12:23:34  josco
	*** empty log message ***
	
	Revision 1.3  2006/03/19 07:36:14  josco
	Alarm Out Driver Added
	

****************************************************************************/
