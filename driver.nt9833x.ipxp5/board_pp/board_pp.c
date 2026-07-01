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

#include <linux/i2c.h>
#include <linux/i2c-dev.h>

#include <linux/vermagic.h>
#include <linux/ioport.h>

#include <linux/cdev.h>
#include <linux/platform_device.h>

#include "itx_common.h"
#include <itx_hw.h>         // in kernel
#include "board_pp.h"
#include <linux/gpio.h>
#include <dt-bindings/gpio/nvt-gpio.h>		// for na51090-164

#include <linux/thermal.h>

#include "itx_seed_algo.c"
#if defined(CONFIG_ENABLE_MICOM)
	#include "../micom/drv_micom.h"
#endif

#if defined(CONFIG_ENABLE_EXTHDMI)
#include "../lt8618sxb/lt8618sxb.h"
#endif

#define ENABLE_BUZZER_BUG_FIX
//#define BOARD_PP_DEBUG
//#define DEBUG_BUZZER_TEST

#define MODULE_NAME				"BOARD_PP"
#define MODULE_VENDOR			"ITX security"
#define DOT						"."

#define MODULE_MAJOR			"1"
#define MODULE_MINOR			"0"
#define MODULE_BUILD			"002"

#define TRUE					1
#define FALSE					0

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

MODULE_DESCRIPTION("Board_PP Driver");
MODULE_AUTHOR("pakkhman");
MODULE_LICENSE("Dual BSD/GPL");

static int debug = 0;
#if 0
module_param(debug, int, 1);
#else
module_param(debug, int, 0660);
#endif
MODULE_PARM_DESC(debug, "Debug level (0-1)");

#define dprintk(num, format, args...) \
	do { \
		if (debug >= num) \
			printk(format, ##args); \
	} while (0)

/** 
  Global Variable Definition
 **/
struct board_pp_timer {
	struct timer_list timer;
	int on_period;
	unsigned int on_off[BUFFER_MAX];
	unsigned long long  next_jiffies;
	unsigned int val_cnt;
	unsigned int timer_cnt;
};

struct board_pp_info_st{
	struct board_pp_timer   BoardPPTimer;
	struct work_struct      board_pp_bh;
};

static unsigned int _alarm_event_flag = 0;
static int  _model = 0;
static int  _num_ch = 0;
static struct board_pp_timer _BOARDPPTimer;
static dev_t dev_number;
static struct class *board_pp_class = NULL;
struct cdev board_pp_cdev;

#ifdef ENABLE_BUZZER_BUG_FIX 
	static volatile int _buzzer_on = 0;
	static volatile int _buzzer_cnt = 0;
	static volatile int _buzzer_force_on = 0;
#endif


/** 
  Gloval Function Definition
 **/
static u_short board_pp_get_cpu_fan_rpm(void);
static u_short board_pp_get_sys_fan1_rpm(void);
static u_short board_pp_get_sys_fan2_rpm(void);
static char board_pp_get_cpu_fan_temp(void);
static char board_pp_get_sys_fan_temp(void);
static char board_pp_get_cpu_fan_threshold(void);
static char board_pp_get_sys_fan_threshold(void);
static void board_pp_set_cpu_fan_threshold(char data);
static void  board_pp_set_sys_fan_threshold(char data);
static u_char board_pp_get_fan_duty(int is_sysfan);
static void board_pp_set_fan_duty(int is_sysfan, u_char duty);
static u_char board_pp_get_fan_mode(int is_sysfan);
static void board_pp_set_fan_mode(int is_sysfan, u_char mode);
static void board_pp_get_fan_info(BOARD_PP_FAN_INFO *info);

static unsigned int board_pp_is_pal(void);
static void board_pp_set_buzzer_on(unsigned int, unsigned int);
static void board_pp_buzzer_on(void);
static void board_pp_buzzer_off(void);
static void board_pp_timer_func(struct timer_list *timer);

/** 
  Extern Function Definition
 **/
extern int itx_check_model(void);
#if defined(CONFIG_ENABLE_MICOM)
	extern unsigned long long micom_read(u_char addr, u_char length, int idx);
	extern int micom_write(u_char addr, u_char length, char* data);
#endif

extern int itx_get_link_state(int is_wan);
/**
		@brief                      remocon buzzer on/off
		@param[in]	key				remocon key value
		@return     void
*/
void remocon_buzzer_on_off(void)
{
	if(!_alarm_event_flag) {
		board_pp_set_buzzer_on(0, 1);
	}
}
EXPORT_SYMBOL(remocon_buzzer_on_off);

/**
		@brief                      pannel buzzer on/off
		@param[in]	key				pannel key value
		@return     void
*/
void keypad_buzzer_on_off(u64 key)
{
	if(!_alarm_event_flag) {
		if(key != 0x0) {
			board_pp_set_buzzer_on(0, 1);
		}
	}
}
EXPORT_SYMBOL(keypad_buzzer_on_off);

static void board_pp_register_kerneltimer(struct board_pp_timer *pdata, unsigned long interval)
{
	timer_setup(&pdata->timer, board_pp_timer_func, 0);
	pdata->timer.expires    = get_jiffies_64() + interval;
	#if 1
		mod_timer(&pdata->timer, jiffies + interval);	// interval is 0.01 = 10ms
	#else
		mod_timer(&pdata->timer, jiffies + BOARD_PP_POLLING_INTERVAL(10));	// 100ms
		mod_timer(&pdata->timer, jiffies + BOARD_PP_POLLING_INTERVAL(1));	// 10ms
		mod_timer(&pdata->timer, jiffies + BOARD_PP_POLLING_INTERVAL(100));	// 1sec
		mod_timer(&pdata->timer, jiffies + BOARD_PP_POLLING_INTERVAL(1) / 100);	// 100us
	#endif
}

static void board_pp_timer_func(struct timer_list *timer)
{
	struct board_pp_timer *pdata=NULL;
	int ret=-1, gpio_pin=0;
	static int cnt_flag = 0;

	pdata=from_timer(pdata, timer, timer);
	if (pdata) {

		if (_buzzer_force_on == FALSE) {
			if (_alarm_event_flag == FALSE) {
				if(pdata->val_cnt >= 1){
					if(cnt_flag == 1)
					{
						board_pp_buzzer_off();
						pdata->val_cnt = BUFFER_MAX;
						memset(pdata->on_off, 0 , sizeof(pdata->on_off));
						cnt_flag = 0;
					}
				} else {
			 		if (pdata->on_off[pdata->val_cnt] == TRUE) {
						#ifdef DEBUG_BUZZER_TEST
							printk("[DRV][BOARD_PP][Buzzer_T] Buzzer On!!!\n");
						#endif
						board_pp_buzzer_on();
					} else {
						#ifdef DEBUG_BUZZER_TEST
							printk("[DRV][BOARD_PP][Buzzer_T] Buzzer Off!!!\n");
						#endif
						board_pp_buzzer_off();
					}
				
					if (pdata->next_jiffies < get_jiffies_64()) {
						cnt_flag = 1;
						pdata->val_cnt++;
						// (pdata->on_period * 30)ms
						pdata->next_jiffies = get_jiffies_64() + (pdata->on_period * BOARD_PP_POLLING_INTERVAL(3));	
					}
				}
			} else {
				#ifdef DEBUG_BUZZER_TEST
					printk("[DRV][BOARD_PP][Buzzer_T] _alarm_event_flag[%d]\n",  _alarm_event_flag);
				#endif
				board_pp_buzzer_on();
			}
		}
	}

	#ifdef ENABLE_BUZZER_BUG_FIX
		if(_model == HW_MODEL_IPXP5_3296) {
			gpio_pin=C_GPIO(8);
		} else if (_model == HW_MODEL_IPXP5_1648) {
			gpio_pin=C_GPIO(8);
		}
		else {
			goto board_pp_buzzer_fail;
		}

		if (_buzzer_force_on == FALSE) {
			if (_buzzer_on == TRUE) {
				++_buzzer_cnt;

				#if 1
				if (_buzzer_cnt < 5) {
				#else
				if (_buzzer_cnt < 15) {
				#endif
					if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
						printk("[DRV][BOARD_PP][Buzzer_T] Gpio Direction Fail");
						goto board_pp_buzzer_fail;
					}
					gpio_set_value(gpio_pin, 1);
				} else {
					if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
						printk("[DRV][BOARD_PP][Buzzer_T] Gpio Direction Fail");
						goto board_pp_buzzer_fail;
					}
					gpio_set_value(gpio_pin, 0);
				}

				#if 1
				if (_buzzer_cnt > 15) {
				#else
				if (_buzzer_cnt > 35) {
				#endif
					_buzzer_cnt = 0;
				}
			}
		}
	#endif

	#if 1
		mod_timer(&pdata->timer, jiffies + BOARD_PP_POLLING_INTERVAL(1));	// 10ms
	#else
		mod_timer(&pdata->timer, jiffies + BOARD_PP_POLLING_INTERVAL(1) / 100);	// 100us
	#endif

	return ;

board_pp_buzzer_fail:

	printk("[DRV][BOARD_PP][Buzzer_T] Buzzer Timer Stop!!\n");

	return ;
}

/**
	@brief                      board reset
	@param[in]	data			this is low active.. and then 0 is ON. 1 is OFF
	@return     void
 **/
void board_reset_on_off(unsigned int data)
{
	int ret=-1, gpio_bank=0, gpio_pin=0;
	u_int tmp=0;

	if(_model == HW_MODEL_IPXP5_3296) {
		if(_model == HW_MODEL_IPXP5_3296) {
			gpio_pin=C_GPIO(9);
		}
		else {
			goto board_pp_reset_fail;
		}

		if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
			printk("[DRV][BOARD_PP][Reset] Gpio Direction Fail");
			goto board_pp_reset_fail;
		}

		gpio_set_value(gpio_pin, 0);
	} else if (_model == HW_MODEL_IPXP5_1648) {
		if(_model == HW_MODEL_IPXP5_1648) {
			gpio_pin=C_GPIO(9);
		}
		else {
			goto board_pp_reset_fail;
		}

		if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
			printk("[DRV][BOARD_PP][Reset] Gpio Direction Fail");
			goto board_pp_reset_fail;
		}

		gpio_set_value(gpio_pin, 0);		
	}
	else
	{
		tmp=((32 * gpio_bank) + gpio_pin);
		gpio_bank=tmp;

		if((ret=gpio_direction_output(gpio_bank, GPIO_PIN_HIGH)) != 0) {
			printk("[DRV][BOARD_PP][Reset] Gpio Direction Fail");
			goto board_pp_reset_fail;
		}

		gpio_set_value(gpio_bank, 0);	// Active Low
	}

	return ;

board_pp_reset_fail:
	return ;
}

int board_pp_get_model_type(void)
{
	return _model;
}

int board_pp_get_ch_num(void)
{
	return _num_ch;
}

/**
		@brief                      get cpu fan speed
		@param[in]	data	
		@return     void
 **/
static u_short board_pp_get_cpu_fan_rpm(void)
{
	#if 0
		Not Support
	#endif

	return 0;
}

/**
	@brief                      get system fan speed
	@param[in]
	@return     void
 **/
static u_short board_pp_get_sys_fan1_rpm(void)
{
	#if defined(CONFIG_ENABLE_MICOM)
		return (u_short)micom_read(MICOM_CMD_GET_FAN1_RPM, 0x1, MICOM_IDX_FAN);
	#else
		return 0;
	#endif
}

/**
	@brief                      get system fan speed
	@param[in]
	@return     void
 **/
static u_short board_pp_get_sys_fan2_rpm(void)
{
	#if defined(CONFIG_ENABLE_MICOM)
		return (u_short)micom_read(MICOM_CMD_GET_FAN2_RPM, 0x1, MICOM_IDX_FAN);
	#else
		return 0;
	#endif
}

/**
	@brief                      get cpu fan temperature
	@param[in]
	@return     void
 **/
static char board_pp_get_cpu_fan_temp(void)
{
	char data=0;

	#if 0
		Not Support
	#endif

	return data;
}

/**
	@brief                      get system fan temperature
	@param[in]
	@return     void
 **/
static char board_pp_get_sys_fan_temp(void)
{
	char data=0;

	#if 0
		Not Support
	#endif

	return data;
}

/**
	@brief                      get system fan threshold
	@param[in]
	@return     void
 **/
static char board_pp_get_cpu_fan_threshold(void)
{
	char data=0;

	#if 0
		Not Support
	#endif

	return data;
}

/**
	@brief                      get system fan threshold
	@param[in]
	@return     void
 **/
static char board_pp_get_sys_fan_threshold(void)
{
	char data=0;

	#if 0
		Not Support
	#endif

	return data;
}

/**
	@brief                      set cpu fan threshold
	@param[in]					threshold data
	@return						void
 **/
static void board_pp_set_cpu_fan_threshold(char data)
{
	#if 0
		Not Support
	#endif
}

/**
	@brief                      set system fan threshold
	@param[in]					threshold data
	@return						void
 **/
static void board_pp_set_sys_fan_threshold(char data)
{
	#if 0
		Not Support
	#endif
}

/**
	@brief                      Set fan duty
	@param[in]					is_sysfan
	@param[in]					duty
	@return						void
 **/
static void board_pp_set_fan_duty(int is_sysfan, u_char duty)
{
	if(is_sysfan) {
		u_char data[8]={0, };

		data[0]=duty;
		micom_write(MICOM_CMD_SET_FAN_DUTY, 0x1, data);
	}
}

/**
	@brief                      Get fan duty
	@param[in]					is_sysfan
	@return						void
 **/
static u_char board_pp_get_fan_duty(int is_sysfan)
{
	u_char data = 0;

	if(is_sysfan) {
		data = (u_char)micom_read(MICOM_CMD_GET_FAN_DUTY, 0x1, MICOM_IDX_FAN);
	}

	return (data & 0x3f);
}

/**
	@brief                      Get fan mode
	@param[in]					is_sysfan
	@return						void
 **/
static u_char board_pp_get_fan_mode(int is_sysfan)
{
	u_char data=0;

	#if 0
		Not Support
	#endif

	return ((data & 0xc0) >> 6);
}

/**
	@brief                      Set fan mode
	@param[in]					is_sysfan
	@return						void
 **/
static void board_pp_set_fan_mode(int is_sysfan, u_char mode)
{
	#if 0
		Not Support
	#endif
}

/**
	@brief                      get fan info
	@param[in]					BOARD_PP_FAN_INFO
	@return						void
 **/
// static u_short prev_speed_sys_fan2 = 0;
static void board_pp_get_fan_info(BOARD_PP_FAN_INFO *info)
{
	struct thermal_zone_device *nvt_thermal, *nvt_thermal_ep;
	int value_rc=0, value_ep=0;
	int read_retry_count = 0;

	nvt_thermal = thermal_zone_get_zone_by_name("nvt_thermal");
	if (IS_ERR(nvt_thermal))
		pr_err("fail to get thermal zone\n");
	else
		thermal_zone_get_temp(nvt_thermal, &value_rc);

	nvt_thermal_ep = thermal_zone_get_zone_by_name("nvt_thermal_ep");
	if (IS_ERR(nvt_thermal))
		pr_err("fail to get thermal zone\n");
	else
		thermal_zone_get_temp(nvt_thermal_ep, &value_ep);

	info->temper_cpu=value_rc;
	info->temper_sys=value_ep;

	// info->speed_cpu_fan=board_pp_get_cpu_fan_rpm();
	info->speed_sys_fan1=board_pp_get_sys_fan1_rpm();
// read_retry:
	info->speed_sys_fan2=board_pp_get_sys_fan2_rpm();
	// if (prev_speed_sys_fan2 != 0 && info->speed_sys_fan2 == 0) {
	// 		if (read_retry_count != 5) {
	// 			read_retry_count++;
	// 			// msleep(10);
	// 			goto read_retry;
	// 		}
	// }
	// prev_speed_sys_fan2 = info->speed_sys_fan2;
	// info->sysfan_duty=board_pp_get_fan_duty(1);
	// info->cpufan_duty=board_pp_get_fan_duty(0);
	// info->sysfan_mode=board_pp_get_fan_mode(1);
	// info->cpufan_mode=board_pp_get_fan_mode(0);
	// info->thresh_cpu=board_pp_get_cpu_fan_threshold();
	// info->thresh_sys=board_pp_get_sys_fan_threshold();

	#if 0
		printk("[DRV][BOARD_PP] Thermal RC -> [%d] / EP -> [%d]\n", value_rc, value_ep);
	#endif
}

/**
	@brief                      fan on/off
	@param[in]					data	1 is on.  0 is off
	@return   					void
 **/
static void board_pp_sys_fan_ctl(u_char is_on)
{
}

/**
	@brief                      board_pp_timer struct value set
	@param[in]	type			0 is a single beep. 1 is a double beep
	@param[in]	dwell_time		lasting time
	@return     void
 **/
static void board_pp_set_buzzer_on(unsigned int type, unsigned int dwell_time)
{
	int i=0;

	if(type != 1 && type != 0){
		printk("type is invalid\n");
		return;
	}

	for(i=0;i<BUFFER_MAX;i++)
	{
		if(type){
			if(i%2)
				_BOARDPPTimer.on_off[i] = BOARD_PP_BUZZER_OFF_VALUE;
			else
				_BOARDPPTimer.on_off[i] = BOARD_PP_BUZZER_ON_VALUE;
		}
		else{
			if(i ==0)
				_BOARDPPTimer.on_off[i] = BOARD_PP_BUZZER_ON_VALUE;
			else
				_BOARDPPTimer.on_off[i] = BOARD_PP_BUZZER_OFF_VALUE;
		}
	}

	#if 0
		_BOARDPPTimer.on_period = dwell_time;
		_BOARDPPTimer.val_cnt = 0;
		_BOARDPPTimer.timer_cnt = 0;
	#else
		_BOARDPPTimer.on_period = dwell_time;
		_BOARDPPTimer.next_jiffies = get_jiffies_64() + (_BOARDPPTimer.on_period * BOARD_PP_POLLING_INTERVAL(3));
		_BOARDPPTimer.val_cnt = 0;
		_BOARDPPTimer.timer_cnt = 0;
	#endif

	#ifdef ENABLE_BUZZER_BUG_FIX 
		_buzzer_cnt = 0;
	#endif
}

/**
	@brief                      Buzzer On
	@return     				void
 **/
static void board_pp_buzzer_on(void)
{
	#ifdef ENABLE_BUZZER_BUG_FIX 
		_buzzer_on = 1;
	#else
		int ret=-1, gpio_pin=0;

		#ifdef ENABLE_BUZZER_BUG_FIX 
			_buzzer_cnt = _buzzer_on = 0;
		#endif

		if(_model == HW_MODEL_IPXP5_3296) {
			gpio_pin=C_GPIO(8);
		} else if (_model == HW_MODEL_IPXP5_1648) {
			gpio_pin=C_GPIO(8);
		}
		else {
			goto board_pp_buzzer_on_fail;
		}

		if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
			printk("[Buzzer] Gpio Direction Fail");
			goto board_pp_buzzer_on_fail;
		}

		gpio_set_value(gpio_pin, 1);
		board_pp_buzzer_on_fail:
		return ;
	#endif
}

/**
	@brief                      Buzzer Off
	@return 				    void
 **/
static void board_pp_buzzer_off(void)
{
	int ret=-1, gpio_pin=0;

	#ifdef ENABLE_BUZZER_BUG_FIX 
		_buzzer_cnt = _buzzer_on = 0;
	#endif

	if(_model == HW_MODEL_IPXP5_3296) {
		gpio_pin=C_GPIO(8);
	} else if (_model == HW_MODEL_IPXP5_1648) {
		gpio_pin=C_GPIO(8);
	}
	else {
		goto board_pp_buzzer_off_fail;
	}

	if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
		printk("[Buzzer] Gpio Direction Fail");
		goto board_pp_buzzer_off_fail;
	}

	gpio_set_value(gpio_pin, 0);

	return ;
board_pp_buzzer_off_fail:
	return ;
}

static void board_pp_set_rs485_rtsn(int is_tx)
{
	int ret=-1, gpio_bank=0, gpio_pin=0;
	u_int tmp=0;

	if(_model == HW_MODEL_IPXP5_3296) {
		gpio_pin=P_GPIO(6);

		if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
			printk("[DRV][BOARD_PP][I] BOARD_PP_BUZZER_FORCE_ON Fail..");
		}
		else {
			gpio_set_value(gpio_pin, 1);
		}
	} else if(_model == HW_MODEL_IPXP5_1648) {
		gpio_pin=P_GPIO(6);

		if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
			printk("[DRV][BOARD_PP][I] BOARD_PP_BUZZER_FORCE_ON Fail..");
		}
		else {
			gpio_set_value(gpio_pin, 1);
		}
	}
	else {

		tmp=((32 * gpio_bank) + gpio_pin);
		gpio_bank=tmp;

		if(is_tx) {
			if((ret=gpio_direction_output(gpio_bank, GPIO_PIN_HIGH)) != 0) {
				printk("[DRV][BOARD_PP][RS485] Gpio Direction Fail");
				goto board_pp_rs485_fail;
			}
			gpio_set_value(gpio_bank, is_tx);
		} else {
			if((ret=gpio_direction_input(gpio_bank)) != 0) {
				printk("[DRV][BOARD_PP][RS485] Gpio Direction Fail");
				goto board_pp_rs485_fail;
			}
			gpio_get_value(gpio_bank);
		}
	}

	return ;
board_pp_rs485_fail:
	return ;
}

/**
	@brief                      is_pal ?	is_ntsc?
	@return     data			ntsc:0		pal:1
*/
static unsigned int board_pp_is_pal(void)
{
	u_int val=0;

	val=itx_check_signal_type();

	dprintk(1, "[Load SigType From Bootargument!! Signal Type[%s]]\n", (val==1)?"PAL":"NTSC");

	return val;
}

static u_char board_pp_get_dip_switch(void)
{
	u_char data=0;

	#if 0
		Not Support
	#endif

	return data;
}

static void board_pp_set_loop_out(u_int enable_flag)
{
	#if 0
		Not Support
	#endif
}

static int board_pp_open(struct inode *inode, struct file *filp)
{
	 return 0;
}

static int board_pp_release(struct inode *inode, struct file *filp)
{
	printk("%s called\n", __FUNCTION__);
	
	return 0;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int board_pp_ioctl(struct inode *inode, struct file *flip,
					   unsigned int cmd, unsigned long arg)
#else
static long board_pp_ioctl(struct file *flip,
					   unsigned int cmd, unsigned long arg)
#endif
{
	int err = 0, size = 0;
	
	dprintk(1, "[DRV][BOARD_PP][I] ioctl called\n");
	if (_IOC_TYPE(cmd) != BOARD_PP_IOCTL_MAGIC)    return -EINVAL;
	if (_IOC_NR(cmd) >= BOARD_PP_IOCTL_MAXNR)      return -EINVAL;
	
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

	switch (cmd)
	{
		case BOARD_PP_BOARD_RESET:
		{
			u32 data = 0;

			if (copy_from_user((void *)&data, (void *)arg, size))
				return -EFAULT;
			board_reset_on_off(data);
		}
		break;
		case BOARD_PP_FAN_CTL_ON_OFF:
		{
			u32 data = 0;

			if (copy_from_user((void *)&data, (void *)arg, size))
				return -EFAULT;
			board_pp_sys_fan_ctl((u_char)data);
		}
		break;
		case BOARD_PP_BUZZER_ON:
		{
			_alarm_event_flag = 1;
			board_pp_buzzer_on();
		}
		break;
		case BOARD_PP_BUZZER_ON_TYPE:
		{
			struct _BOARD_PP_BUZZER_T board_pp_buzzer;

			if (copy_from_user((void *)&board_pp_buzzer, (void *)arg, size))
				return -EFAULT;
			board_pp_set_buzzer_on(board_pp_buzzer.type, board_pp_buzzer.dwell_time);
		}
		break;
		case BOARD_PP_BUZZER_OFF:
		{
			_alarm_event_flag = 0;
			board_pp_buzzer_off();
		}
		break;
		case BOARD_PP_BUZZER_FORCE_ON:
		{
			int ret=-1, gpio_bank=0, gpio_pin=0;
			u_int tmp=0;

			_buzzer_force_on=TRUE;

			if(_model == HW_MODEL_IPXP5_3296) {
				gpio_pin=C_GPIO(8);

				if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
					printk("[DRV][BOARD_PP][I] BOARD_PP_BUZZER_FORCE_ON Fail..");
				}
				else {
					gpio_set_value(gpio_pin, 1);
				}
			} else if(_model == HW_MODEL_IPXP5_1648) {
				gpio_pin=C_GPIO(8);

				if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
					printk("[DRV][BOARD_PP][I] BOARD_PP_BUZZER_FORCE_ON Fail..");
				}
				else {
					gpio_set_value(gpio_pin, 1);
				}
			}
			else {
				tmp=((32 * gpio_bank) + gpio_pin);
				gpio_bank=tmp;

				#if 0
					if((ret=gpio_request(GPIO_BANK0, "gpio0")) != 0) {
						printk("[Board_Buzzer] Gpio Request Fail");
					}
				#endif

				if((ret=gpio_direction_output(gpio_bank, GPIO_PIN_HIGH)) != 0) {
					printk("[Buzzer IOCTL] Gpio Direction Fail");
				}

				gpio_set_value(gpio_bank, 1);

				#if 0
					gpio_free(GPIO_BANK0);
				#endif
			}
		}
		break;
		case BOARD_PP_BUZZER_FORCE_OFF:
		{
			int ret=-1, gpio_bank=0, gpio_pin=0;
			u_int tmp=0;

			_buzzer_force_on=FALSE;

			if(_model == HW_MODEL_IPXP5_3296) {
				gpio_pin=C_GPIO(8);

				if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
					printk("[DRV][BOARD_PP][I] BOARD_PP_BUZZER_FORCE_OFF Fail..");
				}
				else {
					gpio_set_value(gpio_pin, 0);
				}
			} else if(_model == HW_MODEL_IPXP5_1648) {
				gpio_pin=C_GPIO(8);

				if((ret=gpio_direction_output(gpio_pin, GPIO_PIN_HIGH)) != 0) {
					printk("[DRV][BOARD_PP][I] BOARD_PP_BUZZER_FORCE_OFF Fail..");
				}
				else {
					gpio_set_value(gpio_pin, 0);
				}
			}
			else {
				break;
			}
			tmp=((32 * gpio_bank) + gpio_pin);
			gpio_bank=tmp;

			#if 0
				if((ret=gpio_request(GPIO_BANK0, "gpio0")) != 0) {
					printk("[Board_Buzzer] Gpio Request Fail");
				}
			#endif

			if((ret=gpio_direction_output(gpio_bank, GPIO_PIN_HIGH)) != 0) {
				printk("[Buzzer] Gpio Direction Fail");
			}

			gpio_set_value(gpio_bank, 0);

			#if 0
				gpio_free(GPIO_BANK0);
			#endif
		}
		break;
		case BOARD_PP_IS_GPIO_PAL:
		{
			u32 data = 0;

			data = board_pp_is_pal();
			if (copy_to_user((void *)arg, (const void *)&data, (unsigned long)size))
				return -EFAULT;
		}
		break;
		case BOARD_PP_GET_FAN_INFO:					// fan temperature infomation
		{
			BOARD_PP_FAN_INFO fan_info;
			
			memset(&fan_info, 0x0, sizeof(BOARD_PP_FAN_INFO));

			board_pp_get_fan_info(&fan_info);

			if (copy_to_user((void *)arg, (const void *)&fan_info, (unsigned long)size))
				return -EFAULT;
		}
		break;
		case BOARD_PP_SET_SYSFAN_THRESH:
		{
			char thresh = 0;

			if (copy_from_user((void *)&thresh, (void *)arg, size))
				return -EFAULT;

			board_pp_set_sys_fan_threshold(thresh);
		}
		break;
		case BOARD_PP_SET_CPUFAN_THRESH:
		{
			u_char thresh = 0;

			if (copy_from_user((void *)&thresh, (void *)arg, size))
				return -EFAULT;

			board_pp_set_cpu_fan_threshold(thresh);
		}
		break;
		case BOARD_PP_GET_SYSFAN_DUTY:
		{
			u_char duty = 0;

			duty = board_pp_get_fan_duty(1);
			if (copy_to_user((void *)arg, (const void *)&duty, (unsigned long)size))
				return -EFAULT;
		}
		break;
		case BOARD_PP_GET_CPUFAN_DUTY:
		{
			u_char duty = 0;

			duty = board_pp_get_fan_duty(0);
			if (copy_to_user((void *)arg, (const void *)&duty, (unsigned long)size))
				return -EFAULT;
		}
		break;
		case BOARD_PP_SET_SYSFAN_DUTY:
		{
			u_char duty = 0;

			if (copy_from_user((void *)&duty, (void *)arg, size))
				return -EFAULT;
			board_pp_set_fan_duty(1, duty);
		}
		break;
		case BOARD_PP_SET_CPUFAN_DUTY:
		{
			u_char duty = 0;

			if (copy_from_user((void *)&duty, (void *)arg, size))
				return -EFAULT;
			board_pp_set_fan_duty(0, duty);
		}
		break;
		case BOARD_PP_GET_SYSFAN_MODE:
		{
			u_char mode = 0;

			mode=board_pp_get_fan_mode(1);

			if (copy_to_user((void *)arg, (const void *)&mode, (unsigned long)size))
				return -EFAULT;
		}
		break;
		case BOARD_PP_GET_CPUFAN_MODE:
		{
			u_char mode = 0;

			mode = board_pp_get_fan_mode(0);
			if (copy_to_user((void *)arg, (const void *)&mode, (unsigned long)size))
				return -EFAULT;
		}
		break;
		case BOARD_PP_SET_SYSFAN_MODE:
		{
			u_char mode = 0;

			if (copy_from_user((void *)&mode, (void *)arg, size))
				return -EFAULT;
			board_pp_set_fan_mode(1, mode);
		}
		break;
		case BOARD_PP_SET_CPUFAN_MODE:
		{
			u_char mode = 0;

			if (copy_from_user((void *)&mode, (void *)arg, size))
				return -EFAULT;
			board_pp_set_fan_mode(0, mode);
		}
		break;
		case BOARD_PP_SET_HOSTCOMM_ADDR:		// For HDI A8 <-> M3 Tyme Sync
		{
		}
		break;
		case BOARD_PP_GET_DIP_SWITCH:
		{
			u_char data = 0;

			data = board_pp_get_dip_switch();
			if (copy_to_user((void *)arg, (const void *)&data, (unsigned long)size))
				return -EFAULT;
		}
		break;
		case BOARD_PP_SET_LOOP_OUT:
		{
			u_int enable_flag = 0;

			if (copy_from_user((void *)&enable_flag, (void *)arg, size))
				return -EFAULT;
			board_pp_set_loop_out(enable_flag);
		}
		break;
		case BOARD_PP_SET_RS485_RTSN:
		{
			u_int is_tx = 0;

			if (copy_from_user((void *)&is_tx, (void *)arg, size))
				return -EFAULT;

			board_pp_set_rs485_rtsn(is_tx);
		}
		break;
		case BOARD_PP_GET_EEPROM_DATA:
		{
		}
		break;
		case BOARD_PP_SET_EEPROM_DATA:
		{
		}
		break;
		case BOARD_PP_GET_GPIO:
		{
			BOARD_PP_GPIO_INFO gpio_info;
			int ret=-1, gpio_bank=0, gpio_pin=0;
			u_int tmp=0;

			memset(&gpio_info, 0x00, sizeof(gpio_info));
			if (copy_from_user((void *) &gpio_info, (void *)arg, size)) {
				return -EFAULT;
			}

			if (_model == HW_MODEL_IPXP5_3296) {
				gpio_bank=D_GPIO(0);
				if((ret=gpio_direction_input(gpio_bank)) != 0) {
					printk("[board_pp] Gpio Direction Fail");
				}
				gpio_info.data=gpio_get_value(gpio_bank);
				printk("DGPIO[0] gpio_info.data %d\n", gpio_info.data);
			} else if (_model == HW_MODEL_IPXP5_1648) {
				gpio_bank=D_GPIO(0);
				if((ret=gpio_direction_input(gpio_bank)) != 0) {
					printk("[board_pp] Gpio Direction Fail");
				}
				gpio_info.data=gpio_get_value(gpio_bank);
				printk("DGPIO[0] gpio_info.data %d\n", gpio_info.data);
			}
			else {
				gpio_bank=gpio_info.gpio; gpio_pin=gpio_info.pin;
				tmp=((32 * gpio_bank) + gpio_pin);
				gpio_bank=tmp;

				#if 0
					if((ret=gpio_request(gpio_info.gpio, "Board_GPIO_GET")) != 0) {
						printk("[Board_Buzzer] Gpio Request Fail");
					}
				#endif

				if((ret=gpio_direction_output(gpio_bank, GPIO_PIN_LOW)) != 0) {
					printk("[Buzzer IOCTL] Gpio Direction Fail");
				}
				if((ret=gpio_direction_input(gpio_bank)) != 0) {
					printk("[Buzzer IOCTL] Gpio Direction Fail");
				}

				gpio_info.data=gpio_get_value(gpio_bank);

				#if 0
					gpio_free(gpio_info.gpio);
				#endif
			}

			if (copy_to_user((void *)arg, (const void *) &gpio_info, size)) {
				return -EFAULT;
			}
		}
		break;
		case BOARD_PP_SET_GPIO:
		{
			BOARD_PP_GPIO_INFO gpio_info;
			int ret=-1, gpio_bank=0, gpio_pin=0;
			u_int tmp=0;

			if(_model == HW_MODEL_IPXP5_3296) {
				;
			} else if(_model == HW_MODEL_IPXP5_1648) {
				;
			}
			else {
				memset(&gpio_info, 0x00, sizeof(gpio_info));
				if (copy_from_user((void *) &gpio_info, (void *) arg, size)) {
					return -EFAULT;
				}

				gpio_bank=gpio_info.gpio; gpio_pin=gpio_info.pin;
				tmp=((32 * gpio_bank) + gpio_pin);
				gpio_bank=tmp;

				#if 0
					if((ret=gpio_request(gpio_info.gpio, "Board_GPIO_SET")) != 0) {
						printk("[Board_Buzzer] Gpio Request Fail");
					}
				#endif

				if((ret=gpio_direction_output(gpio_bank, GPIO_PIN_HIGH)) != 0) {
					printk("[Buzzer IOCTL] Gpio Direction Fail");
				}
				if((ret=gpio_direction_input(gpio_bank)) != 0) {
					printk("[Buzzer IOCTL] Gpio Direction Fail");
				}

				gpio_set_value(gpio_bank, 1);

				#if 0
					gpio_free(gpio_info.gpio);
				#endif
			}
		}
		break;
		case BOARD_PP_DEC_DATA:
		{
			BOARD_PP_PROTECT_DATA data;

			memset(&data, 0x00, sizeof(data));

			if (copy_from_user((void *)&data, (void *)arg, size)) {
				return -EFAULT;
			}

			data.enc_len = CMD_SEED_DATA_LEN + 16;
			data.dec_len = CMD_SEED_DATA_LEN;

			DecodeData(data.dec_data, &data.dec_len, data.enc_data, &data.enc_len);
			
			if (copy_to_user((void *)arg, (const void *)&data, size)) {
				return -EFAULT;
			}
		}
		break;

		case BOARD_PP_GET_NET_LINK_STATUS:
		{
			int is_wan=0, link_state=0;

			if (copy_from_user((void *) &is_wan, (void *)arg, size))
				return -EFAULT;
			
			link_state=itx_get_link_state(is_wan);

			if(copy_to_user((void *)arg, (void *)&link_state, (unsigned long)size))
				return -EFAULT;
		}
		break;

		case BOARD_PP_CNTL_BUZZER_IRDA:
		{
			remocon_buzzer_on_off();
		}
		break;
		case BOARD_PP_SET_LT8618_RESOLUTION_CHANGE:
		{
#if defined(CONFIG_ENABLE_EXTHDMI)
			u_char resolution = 0;
			
			if (copy_from_user((void *)&resolution, (void *)arg, size))
				return -EFAULT;

			lt8618sxb_resolution_change(resolution);
#endif
		}
		break;
		default:
			dprintk(1, "%s Invalid cmd\n", __PRETTY_FUNCTION__);
			return -EINVAL;
	}
	
	return 0;
}

static struct file_operations board_pp_fops = {
	.owner      		= THIS_MODULE,
	.unlocked_ioctl		= board_pp_ioctl,
	.open       		= board_pp_open,
	.release    		= board_pp_release,
};

static int __init board_pp_init(void)
{
	struct device *class_dev;

	dprintk(0, "[DRV][BOARD_PP] Driver Load..\n");
	dprintk(0, "[DRV][BOARD_PP] %s\n", version.rcsversion);
	dprintk(0, "[DRV][BOARD_PP] %s\n", version.rcstime);

	_model = itx_check_model();
	_num_ch = itx_check_active_ch();

	if (alloc_chrdev_region(&dev_number, 0, 1, BOARD_PP_DEV_NAME) < 0)
	{
		printk(KERN_DEBUG "[DRV][BOARD_PP] Can't register device\n");
		goto board_pp_drv_load_fail;
	}
	else
		dprintk(1, "[DRV][BOARD_PP] MAJOR[%d] MINOR[%d]\n", MAJOR(dev_number), MINOR(dev_number));

	board_pp_class = class_create(THIS_MODULE, BOARD_PP_DEV_NAME);

	cdev_init(&board_pp_cdev, &board_pp_fops);
	board_pp_cdev.owner = THIS_MODULE;

	if (cdev_add(&board_pp_cdev, dev_number, 1))
	{
		dprintk(0, "[DRV][BOARD_PP] cdev add fail!\n");
		goto board_pp_drv_load_fail;
	}

	class_dev = device_create(board_pp_class, NULL, dev_number, NULL, BOARD_PP_DEV_NAME);
	if (IS_ERR(class_dev))
	{
		cdev_del(&board_pp_cdev);
		dprintk(0, "[DRV][BOARD_PP] class_dev fail!\n");
		goto board_pp_drv_load_fail;
	}

	if(_model == HW_MODEL_IPXP5_3296) {
		int ret=0, gpio_pin=0;

		gpio_pin=C_GPIO(8);
		ret=gpio_request(gpio_pin, "buzzer");
		if(ret == -EINVAL) {
			printk("[DRV][BOARD_PP] buzzer gpio requesting pin %u failed\n", gpio_pin);

			goto board_pp_drv_load_fail;
		}

		gpio_pin=C_GPIO(9);
		ret=gpio_request(gpio_pin, "reset");
		if(ret == -EINVAL) {
			printk("[DRV][BOARD_PP] reset gpio requesting pin %u failed\n", gpio_pin);

			goto board_pp_drv_load_fail;
		}
		//RS485_1
		gpio_pin=P_GPIO(6);
		ret=gpio_request(gpio_pin, "rs485");
		if(ret == -EINVAL) {
			printk("[DRV][BOARD_PP] rs485 gpio requesting pin %u failed\n", gpio_pin);

			goto board_pp_drv_load_fail;
		}
		//RS485_2
		gpio_pin=P_GPIO(7);
		ret=gpio_request(gpio_pin, "control_device");
		if(ret == -EINVAL) {
			printk("[DRV][BOARD_PP] control_device gpio requesting pin %u failed\n", gpio_pin);

			goto board_pp_drv_load_fail;
		}

		gpio_set_value(gpio_pin, 0);

		//LX8618
		gpio_pin=J_GPIO(0);
		ret=gpio_request(gpio_pin, "lx8618");
		gpio_direction_output(gpio_pin, GPIO_PIN_HIGH);
		gpio_set_value(gpio_pin, 1);
		printk("ksi_test lx8618 gpio\n");

	} else if(_model == HW_MODEL_IPXP5_1648) {
		int ret=0, gpio_pin=0;

		gpio_pin=C_GPIO(8);
		ret=gpio_request(gpio_pin, "buzzer");
		if(ret == -EINVAL) {
			printk("[DRV][BOARD_PP] buzzer gpio requesting pin %u failed\n", gpio_pin);

			goto board_pp_drv_load_fail;
		}

		gpio_pin=C_GPIO(9);
		ret=gpio_request(gpio_pin, "reset");
		if(ret == -EINVAL) {
			printk("[DRV][BOARD_PP] reset gpio requesting pin %u failed\n", gpio_pin);

			goto board_pp_drv_load_fail;
		}
		//RS485_1
		gpio_pin=P_GPIO(6);
		ret=gpio_request(gpio_pin, "rs485");
		if(ret == -EINVAL) {
			printk("[DRV][BOARD_PP] rs485 gpio requesting pin %u failed\n", gpio_pin);

			goto board_pp_drv_load_fail;
		}
		//RS485_2
		gpio_pin=P_GPIO(7);
		ret=gpio_request(gpio_pin, "control_device");
		if(ret == -EINVAL) {
			printk("[DRV][BOARD_PP] control_device gpio requesting pin %u failed\n", gpio_pin);

			goto board_pp_drv_load_fail;
		}

		gpio_set_value(gpio_pin, 0);

	}

	memset(_BOARDPPTimer.on_off, 0, sizeof(_BOARDPPTimer.on_off));
	board_pp_register_kerneltimer(&_BOARDPPTimer, BOARD_PP_POLLING_INTERVAL(1));	// 10ms

	board_pp_set_rs485_rtsn(BOARD_PP_SET_RS485_RX);

	#if 0	// For Test
		board_pp_set_buzzer_on(0, 1000);
	#endif
	#if 0	// For Test
		board_reset_on_off(1);
	#endif

	#if 0
		// thermal test for novatek.
		{
			BOARD_PP_FAN_INFO info;
			board_pp_get_fan_info(&info);
		}
	#endif

	printk("[DRV][BOARD_PP] Driver Load OK 0x%08x\n", _model);

	return 0;

board_pp_drv_load_fail:
	return -1;
}

static void __exit board_pp_exit(void)
{
	del_timer(&_BOARDPPTimer.timer);

	if(_model == HW_MODEL_IPXP5_3296) {
		gpio_free(C_GPIO(8));		// buzzer
		gpio_free(C_GPIO(9));		// reset
		gpio_free(P_GPIO(6));		// rs485
	} else if(_model == HW_MODEL_IPXP5_1648) {
		gpio_free(C_GPIO(8));		// buzzer
		gpio_free(C_GPIO(9));		// reset
		gpio_free(P_GPIO(6));		// rs485
	}

	unregister_chrdev_region(dev_number, 1);
	device_destroy(board_pp_class, dev_number);
	class_destroy(board_pp_class);
	
	printk("[DRV][BOARD_PP] driver rmmod OK\n");
}

module_init(board_pp_init);
module_exit(board_pp_exit);
