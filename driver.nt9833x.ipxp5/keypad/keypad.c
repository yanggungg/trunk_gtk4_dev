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

	keypad driver

  ..........................................................................
*/ 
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
#include <asm/uaccess.h>
#include <linux/ioport.h>
#include <asm/io.h>
#include <linux/vermagic.h>
#include <linux/version.h>
#include <linux/delay.h>
#include <linux/cdev.h>
#include <linux/platform_device.h>
#include <linux/gpio.h>
#include <linux/string.h>

#include "keypad.h"
#include <itx_common.h>
#include <itx_hw.h>
#include "itx_key_table_info.c"
#if defined(CONFIG_ENABLE_MICOM)
#include "../micom/drv_micom.h"
#endif

static dev_t _dev_number;
static struct class *_class_keypad = NULL;
struct cdev _cdev_keypad;

#define	MAX_QUEUE_CNT		128

/** version infomation **/
#define MODULE_NAME  		"KEYPAD"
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

MODULE_DESCRIPTION("nf keypad driver");
MODULE_AUTHOR("pakkhman");
MODULE_LICENSE("Dual BSD/GPL");

/** structure definition **/
struct keypad_timer {
	struct timer_list timer;
	u64 cur_state;
	u64 old_state;
	u64 event;
	u64 old_keyindex_bit;
	unsigned int is_pressed;
	int keyindex;
	int debounce;
	int count;
};

struct keypad_info_st {
	struct keypad_timer	KEYPADTimer;
	struct work_struct	keypad_bh;
};

struct keypad_name 
{ 
	unsigned char name[32]; 
}; 

struct keypad_pt_list 
{ 
	char name[56][32];
	char curr_pt_name[32];
	int pt_cnt_num;
}; 

/** debug option definition **/
static int debug = 0;
#if 0
module_param(debug, int, 1);
#else
module_param(debug, int, 0660);
#endif
MODULE_PARM_DESC(debug, "Debug level (0-1)");

#define	dprintk(num, format, args...) \
	do { \
		if (debug >= num) \
			printk(format, ##args); \
	} while (0)

/** global variable definition **/
static void keypad_set_led_on(u_int val);
static void keypad_set_led_off(u_int val);
static u_char keypad_get_scancode(u64 val);
static u64 keypad_get_status(u64 buf);
static int keypad_is_key_pressed(u64 val, u_int index);
static int keypad_get_front_type(void);
static void keypad_get_front_type_list(void);
static int keypad_get_front_is_powerkey(int _panel_type);
static int keypad_get_front_is_key(int _panel_type);
static unsigned char keypad_check_front_key(int idx);
static int keypad_set_front_type(struct keypad_name type);
static void keypad_register_kerneltimer(struct keypad_timer *pdata, unsigned long interval);
static void keypad_timer_func(struct timer_list *timer);
static void keypad_workq_bh(struct work_struct *arg);
static void __exit keypad_exit(void);

static struct keypad_info_st keypad_info;
static int _keypad_enable_flag=0, _keypad_buzzer_on_off_flag=0;
static int _panel_type=0;
static u_int _old_keyindex=0;
static u_int _keypad_input_count=0;

static u_char ReadQ[MAX_QUEUE_CNT];
static u_long ReadQCount=0;
static u_long ReadQHead=0;
static u_long ReadQTail=0;

struct keypad_pt_list _pt_list_info;

static int _model=0;

DECLARE_WAIT_QUEUE_HEAD(KeypadWaitQueue_Read);

/** extern variable definition **/
extern PANNEL_KEY_TABLE _pt_table[ITX_PT_NR];
extern PANNEL_LED_TABLE _led_table[ITX_PT_NR];


/** extern function definition **/
extern void keypad_buzzer_on_off(u64 key);
extern void itx_check_front_panel(char *name);
extern int itx_check_model(void);
#if defined(CONFIG_ENABLE_MICOM)
extern unsigned long long micom_read(u_char addr, u_char length, int idx);
extern int micom_write(u_char addr, u_char length, char* data);
#endif


/**
	Frunctin Start
**/
#if defined(CONFIG_ENABLE_MICOM)
static unsigned char stored_data[8]={0,};
#endif

static void keypad_set_led_on(u_int val)
{
	#if defined(CONFIG_ENABLE_MICOM)
		unsigned long long data=0;
		unsigned int tmp1=0, tmp2=0;
		unsigned char buf[8]={0,};
		unsigned int is_read_failed = 0;
	#endif
	int led_idx = _led_table[_panel_type].led_val[val];

	if( led_idx == ITX_LED_NONE) {
		goto keypad_led_on_fail;
	}

	#if defined(CONFIG_ENABLE_MICOM)
		data=micom_read(MICOM_CMD_GET_LED, 0x8, MICOM_IDX_KEYPAD_LED);
		if (data == 0) {
			is_read_failed = 1;
			printk("[DRV][Front Panel][Led On] failed micom_read data = 0x%llx, led %d\n", data, val);
		}

		tmp1=(data & 0xffff);
		buf[7]=(tmp1 & 0xff);
		buf[6]=((tmp1 >> 8) & 0xff);
		buf[5]=((tmp1 >> 16) & 0xff);
		buf[4]=((tmp1 >> 24) & 0xff);

		tmp2=((data >> 32) & 0xffff);
		buf[3]=(tmp2 & 0xff);
		buf[2]=((tmp2 >> 8) & 0xff);
		buf[1]=((tmp2 >> 16) & 0xff);
		buf[0]=((tmp2 >> 24) & 0xff);

		if ((buf[6] != stored_data[6]) || (buf[7] != stored_data[7])) {
			is_read_failed = 1;
			printk("[DRV][Front Panel][Led On] buf[6]=0x%x != stored_data[6]=0x%x, buf[7]=0x%x != stored_data[7]=0x%x\n",
						buf[6], stored_data[6], buf[7], stored_data[7]);
		}

		#if 0
			printk("[DRV][Front Panel][Led On] RD data 0x%llx buf 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x // value : 0x%08x\n", 
						data, buf[0], buf[1], buf[2], buf[3], buf[4], buf[5], buf[6], buf[7], val);
		#endif

		if(_model == HW_MODEL_IPXP5_3296) {
			unsigned char *p=NULL;
			unsigned char *p2=NULL;

			if(led_idx < 8) {
				led_idx=led_idx;
				p=&buf[7];
				p2=&stored_data[7];
			}
			else {
				led_idx=(led_idx - 8);
				p=&buf[6];
				p2=&stored_data[6];
			}

			*p |= (1 << led_idx);
			*p2 |= (1 << led_idx);
		} else if(_model == HW_MODEL_IPXP5_1648) {
			unsigned char *p=NULL;
			unsigned char *p2=NULL;

			if(led_idx < 8) {
				led_idx=led_idx;
				p=&buf[7];
				p2=&stored_data[7];
			}
			else {
				led_idx=(led_idx - 8);
				p=&buf[6];
				p2=&stored_data[6];
			}

			*p |= (1 << led_idx);
			*p2 |= (1 << led_idx);
		}
		else {
			goto keypad_led_on_fail;
		}

		if (!is_read_failed) {
			unsigned long long read_data=0;
			unsigned char read_buf[8]={0, };
			unsigned int tmp_data=0;
			unsigned int retry_write_count = 0;

			micom_write(MICOM_CMD_SET_LED, sizeof(buf), buf);
retry_write:
			read_data=micom_read(MICOM_CMD_GET_LED, 0x8, MICOM_IDX_KEYPAD_LED);

			tmp_data=(read_data & 0xffff);
			read_buf[7]=(tmp_data & 0xff);
			read_buf[6]=((tmp_data >> 8) & 0xff);
			read_buf[5]=((tmp_data >> 16) & 0xff);
			read_buf[4]=((tmp_data >> 24) & 0xff);

			if ((read_buf[6] != buf[6]) || (read_buf[7] != buf[7])) {
				micom_write(MICOM_CMD_SET_LED, sizeof(buf), buf);
				retry_write_count++;
				pr_err("[DRV][Front Panel][Led On] micom_write : retry_write_count=%d\n", retry_write_count);
				if (retry_write_count != 3) {
					goto retry_write;
				}
			}
		} else {
			unsigned long long read_data=0;
			unsigned char read_buf[8]={0, };
			unsigned int tmp_data=0;
			unsigned int retry_write_count = 0;

			micom_write(MICOM_CMD_SET_LED, sizeof(stored_data), stored_data);

retry_write2:
			read_data=micom_read(MICOM_CMD_GET_LED, 0x8, MICOM_IDX_KEYPAD_LED);

			tmp_data=(read_data & 0xffff);
			read_buf[7]=(tmp_data & 0xff);
			read_buf[6]=((tmp_data >> 8) & 0xff);
			read_buf[5]=((tmp_data >> 16) & 0xff);
			read_buf[4]=((tmp_data >> 24) & 0xff);

			if ((read_buf[6] != stored_data[6]) || (read_buf[7] != stored_data[7])) {
				micom_write(MICOM_CMD_SET_LED, sizeof(stored_data), stored_data);
				retry_write_count++;
				pr_err("[DRV][Front Panel][Led On] micom_write : retry_write_count=%d\n", retry_write_count);
				if (retry_write_count != 3) {
					goto retry_write2;
				}
			}

			// printk("[DRV][Front Panel][Led Off] WR data 0x%llx buf 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n",
			// 			data, buf[0], buf[1], buf[2], buf[3], buf[4], buf[5], buf[6], buf[7]);
			// printk("[DRV][Front Panel][Led On] WR data ## stored_data ## 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n",
			// 			stored_data[0], stored_data[1], stored_data[2], stored_data[3], stored_data[4], stored_data[5], stored_data[6], stored_data[7]);
		}

		// #if 1
		// 	printk("[DRV][Front Panel][Led On] WR data 0x%llx buf 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n", 
		// 				data, buf[0], buf[1], buf[2], buf[3], buf[4], buf[5], buf[6], buf[7]);
		// #endif

		// micom_write(MICOM_CMD_SET_LED, sizeof(buf), buf);

	#else

		if(led_idx == ITX_LED_NUM1) {
			if(_model == HW_MODEL_IPXP5_3296) {
			} else if(_model == HW_MODEL_IPXP5_1648) {
			}
			else {
				goto keypad_led_on_fail;
			}
		}
		else if(led_idx == ITX_LED_NUM2) {
			if(_model == HW_MODEL_IPXP5_3296) {
			} else if(_model == HW_MODEL_IPXP5_1648) {
			}
			else {
				goto keypad_led_on_fail;
			}
		}
		else if(led_idx == ITX_LED_NUM3) {
			if(_model == HW_MODEL_IPXP5_3296) {
			} else if(_model == HW_MODEL_IPXP5_1648) {
			}
			else {
				goto keypad_led_on_fail;
			}
		}
		else if(led_idx == ITX_LED_NUM4) {
			if(_model == HW_MODEL_IPXP5_3296) {
			} else if(_model == HW_MODEL_IPXP5_1648) {
			}
			else {
				goto keypad_led_on_fail;
			}
		}
		else {
			goto keypad_led_on_fail;
		}
	#endif

	return ;

keypad_led_on_fail:
	return ;
}

static void keypad_set_led_off(u_int val)
{
	#if defined(CONFIG_ENABLE_MICOM)
		unsigned long long data=0;
		unsigned int tmp1=0, tmp2=0;
		unsigned char buf[8]={0, };
		unsigned int is_read_failed = 0;
	#endif
	int led_idx = _led_table[_panel_type].led_val[val];

	if(led_idx == ITX_LED_NONE) {
		goto keypad_led_off_fail;
	}

	#if defined(CONFIG_ENABLE_MICOM)
		data=micom_read(MICOM_CMD_GET_LED, 0x8, MICOM_IDX_KEYPAD_LED);
		if (data == 0) {
			is_read_failed = 1;
			// printk("[DRV][Front Panel][Led off] failed micom_read data = 0x%x, led %d\n", data, val);
		}
		tmp1=(data & 0xffff);
		buf[7]=(tmp1 & 0xff);
		buf[6]=((tmp1 >> 8) & 0xff);
		buf[5]=((tmp1 >> 16) & 0xff);
		buf[4]=((tmp1 >> 24) & 0xff);

		tmp2=((data >> 32) & 0xffff);
		buf[3]=(tmp2 & 0xff);
		buf[2]=((tmp2 >> 8) & 0xff);
		buf[1]=((tmp2 >> 16) & 0xff);
		buf[0]=((tmp2 >> 24) & 0xff);

		if ((buf[6] != stored_data[6]) || (buf[7] != stored_data[7])) {
			is_read_failed = 1;
			// printk("[DRV][Front Panel][Led Off] buf[6]=0x%x != stored_data[6]=0x%x, buf[7]=0x%x != stored_data[7]=0x%x\n",
			// 			buf[6], stored_data[6], buf[7], stored_data[7]);
		}

		#if 0
			printk("[DRV][Front Panel][Led Off] RD data 0x%llx buf 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x // value : 0x%08x\n",
						data, buf[0], buf[1], buf[2], buf[3], buf[4], buf[5], buf[6], buf[7], val);
		#endif

		if(_model == HW_MODEL_IPXP5_3296) {
			unsigned char *p=NULL;
			unsigned char *p2=NULL;

			if(led_idx < 8) {
				led_idx=led_idx;
				p=&buf[7];
				p2=&stored_data[7];
			}
			else {
				led_idx=(led_idx - 8);
				p=&buf[6];
				p2=&stored_data[6];
			}

			*p &= ~(1 << led_idx);
			*p2 &= ~(1 << led_idx);
		} else if(_model == HW_MODEL_IPXP5_1648) {
			unsigned char *p=NULL;
			unsigned char *p2=NULL;

			if(led_idx < 8) {
				led_idx=led_idx;
				p=&buf[7];
				p2=&stored_data[7];
			}
			else {
				led_idx=(led_idx - 8);
				p=&buf[6];
				p2=&stored_data[6];
			}

			*p &= ~(1 << led_idx);
			*p2 &= ~(1 << led_idx);
		}
		else {
			goto keypad_led_off_fail;
		}

		#if 0
			printk("[DRV][Front Panel][Led Off] WR data 0x%llx buf 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n",
						data, buf[0], buf[1], buf[2], buf[3], buf[4], buf[5], buf[6], buf[7]);
		#endif

		if (!is_read_failed) {
			unsigned long long read_data=0;
			unsigned char read_buf[8]={0, };
			unsigned int tmp_data=0;
			unsigned int retry_write_count = 0;

			micom_write(MICOM_CMD_SET_LED, sizeof(buf), buf);

retry_write:
			read_data=micom_read(MICOM_CMD_GET_LED, 0x8, MICOM_IDX_KEYPAD_LED);

			tmp_data=(read_data & 0xffff);
			read_buf[7]=(tmp_data & 0xff);
			read_buf[6]=((tmp_data >> 8) & 0xff);
			read_buf[5]=((tmp_data >> 16) & 0xff);
			read_buf[4]=((tmp_data >> 24) & 0xff);

			if ((read_buf[6] != buf[6]) || (read_buf[7] != buf[7])) {
				micom_write(MICOM_CMD_SET_LED, sizeof(buf), buf);
				retry_write_count++;
				pr_err("[DRV][Front Panel][Led Off] micom_write : retry_write_count=%d\n", retry_write_count);
				if (retry_write_count != 3) {
					goto retry_write;
				}
			}
		} else {
			unsigned long long read_data=0;
			unsigned char read_buf[8]={0, };
			unsigned int tmp_data=0;
			unsigned int retry_write_count = 0;

			micom_write(MICOM_CMD_SET_LED, sizeof(stored_data), stored_data);

retry_write2:
			read_data=micom_read(MICOM_CMD_GET_LED, 0x8, MICOM_IDX_KEYPAD_LED);

			tmp_data=(read_data & 0xffff);
			read_buf[7]=(tmp_data & 0xff);
			read_buf[6]=((tmp_data >> 8) & 0xff);
			read_buf[5]=((tmp_data >> 16) & 0xff);
			read_buf[4]=((tmp_data >> 24) & 0xff);

			if ((read_buf[6] != stored_data[6]) || (read_buf[7] != stored_data[7])) {
				micom_write(MICOM_CMD_SET_LED, sizeof(stored_data), stored_data);
				retry_write_count++;
				pr_err("[DRV][Front Panel][Led Off] micom_write : retry_write_count=%d\n", retry_write_count);
				if (retry_write_count != 3) {
					goto retry_write2;
				}
			}
			// printk("[DRV][Front Panel][Led Off] WR data 0x%llx buf 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n",
			// 			data, buf[0], buf[1], buf[2], buf[3], buf[4], buf[5], buf[6], buf[7]);
			// printk("[DRV][Front Panel][Led Off] WR data ## stored_data ## 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x 0x%x\n",
			// 			stored_data[0], stored_data[1], stored_data[2], stored_data[3], stored_data[4], stored_data[5], stored_data[6], stored_data[7]);
		}

	#else
		if(led_idx == ITX_LED_NUM1) {
			if(_model == HW_MODEL_IPXP5_3296) {
			}
			else if(_model == HW_MODEL_IPXP5_1648) {
			}
			else {
				goto keypad_led_off_fail;
			}
		}
		else if(led_idx == ITX_LED_NUM2) {
			if(_model == HW_MODEL_IPXP5_3296) {
			}
			else if(_model == HW_MODEL_IPXP5_1648) {
			}
			else {
				goto keypad_led_off_fail;
			}
		}
		else if(led_idx == ITX_LED_NUM3) {
			if(_model == HW_MODEL_IPXP5_3296) {
			}
			else if(_model == HW_MODEL_IPXP5_1648) {
			}
			else {
				goto keypad_led_off_fail;
			}
		}
		else if(led_idx == ITX_LED_NUM4) {
			if(_model == HW_MODEL_IPXP5_3296) {
			}
			else if(_model == HW_MODEL_IPXP5_1648) {
			}
			else {
				goto keypad_led_off_fail;
			}
		}
		else {
			goto keypad_led_off_fail;
		}

		#if 0
			printk("[DRV][Front Panel][Led Off] led_idx[%d] _panel_type[%d] val[%d]\n",  led_idx, _panel_type, val);
		#endif
	#endif

	return ;

keypad_led_off_fail:
	return ;
}

static u_char keypad_get_scancode(u64 val)
{
	int i;
	u64 mask = 0x01;
	
	for (i = 0; i < 64; i++)
	{
		if (val & (mask << i))
			break;
	}
	
	i += 1;	// increase by 1
	if (i == 65)
		return 0;
	else
		return i;
}

static u64 keypad_get_status(u64 buf)
{
	u64 mask=0;

	buf=micom_read(MICOM_CMD_GET_KEY_DATA, 0x8, MICOM_IDX_KEYPAD_KEY);

	dprintk(1, "[DRV][Front Panel] [%016llx]\n", buf);

	((u_int *) & mask)[0] = _pt_table[_panel_type].bit_mask0;
	((u_int *) & mask)[1] = _pt_table[_panel_type].bit_mask1;
	
	buf &= mask;

	return buf;
}

static int keypad_is_key_pressed(u64 val, u_int index)
{
	u64 mask = 0x01;
	return (val & (mask << (index-1))) != 0;
}

static int keypad_get_front_type(void)
{
	int idx_pt=0, i=0;
	char str_front[32]={0, };

	itx_check_front_panel(str_front);

	if(str_front == NULL) {
		idx_pt = ITX_PANEL_INDEX_FIPN501;
	}

	for (i = 0;i < ITX_PT_NR; i++) {
		#if 0
		if (strnicmp(str_front, _pt_table[i].name, sizeof(str_front)) == 0) {
		#else
		if (strncmp(str_front, _pt_table[i].name, sizeof(str_front)) == 0) {
		#endif
			idx_pt = i;
			break;
		}
	}

	if (i == ITX_PT_NR) {
		idx_pt = ITX_PANEL_INDEX_FIPN501;
		printk("[DRV][Front Panel] Front Type UNKNOWN Set to %s\n", _pt_table[idx_pt].name);
	} else {
		printk("[DRV][Front Panel] Front Type %s[%d]\n", _pt_table[idx_pt].name, idx_pt);
	}

	return idx_pt;
}

static void keypad_get_front_type_list(void)
{
	int i;

	for(i=0; i<ITX_PT_NR; ++i) {
		strncpy(_pt_list_info.name[i], _pt_table[i].name, PANNEL_TYPE_MAX_LEN); 
	}
	_pt_list_info.pt_cnt_num = ITX_PT_NR;
	strncpy(_pt_list_info.curr_pt_name, _pt_table[_panel_type].name, PANNEL_TYPE_MAX_LEN); 
	 
}

static int keypad_get_front_is_powerkey(int _panel_type)
{
	int i=0;

	for(i=0;i<KEY_INDEX_MAX_NUM;++i)
	{
		if( _pt_table[_panel_type].key_val[i] == KEY_POWER)
			return 1;
	}

	return 0;
}

static int keypad_get_front_is_key(int _panel_type)
{
	int i=0;

	for(i=0;i<KEY_INDEX_MAX_NUM;++i)
	{
		if( _pt_table[_panel_type].key_val[i] != KEY_NONE)
			return 1;
	}

	return 0;
}

static unsigned char keypad_check_front_key(int idx)
{
	return _pt_table[_panel_type].key_val[idx];
}

static int keypad_set_front_type(struct keypad_name type)
{
	int idx_pt=0, i=0, num_ch=0;
	char str_name[32]={0, };

	strcpy(str_name, type.name);

	for(i=0; i<ITX_PT_NR; ++i) {
		#if 0
		if( nls_strnicmp(str_name, _pt_table[i].name, sizeof(str_name)) ==0 )
		#else
		if( strncmp(str_name, _pt_table[i].name, sizeof(str_name)) ==0 )
		#endif
		{
			idx_pt=i;
			break;
		}
	}

	if(i == ITX_PT_NR) {
		num_ch=itx_check_active_ch();
		if(num_ch==16)
			idx_pt=ITX_PANEL_INDEX_FIPN501;
		else if(num_ch==8)
			idx_pt=ITX_PANEL_INDEX_FIPN501;
		else
			idx_pt=ITX_PANEL_INDEX_FIPN501;

		printk("[DRV][Front Panel] Undefined Front Type.. Set to %s\n", _pt_table[idx_pt].name);
	}
	else {
		printk("[DRV][Front Panel] Front Type is %s\n", _pt_table[idx_pt].name);
	}

	return idx_pt;
}


static void keypad_register_kerneltimer(struct keypad_timer *pdata, unsigned long interval)
{
	timer_setup(&pdata->timer, keypad_timer_func, 0);
	pdata->timer.expires    = get_jiffies_64() + interval;
	mod_timer(&pdata->timer, jiffies + interval);	// interval is 0.01 = 10ms delay
}

static void keypad_timer_func(struct timer_list *timer)
{
	struct keypad_timer *pdata=from_timer(pdata, timer, timer);

	schedule_work(&keypad_info.keypad_bh);

	#if 1
		mod_timer(&pdata->timer, jiffies + (KEYPAD_POLLING_INTERVAL(1)));	// 10ms delay
	#else
		mod_timer(timer, jiffies + (1 * HZ));   // 1sec .. for test
	#endif
}

static void keypad_workq_bh(struct work_struct *arg)
{
	struct keypad_info_st	*info = container_of(arg, struct keypad_info_st, keypad_bh);
	struct keypad_timer *pdata = NULL;
	u64 buf = 0, key = 0, cur_keyindex_bit = 0;
	int event = 0, is_pressed = 0;
	u32 keyindex = 0;

	if (arg) 
	{
		pdata = &info->KEYPADTimer;
		key = keypad_get_status(buf);		// read keypad key

		if(key != pdata->old_state) 
		{
			dprintk(1, "[DRV][Front Panel] keypad %016llX scan = %02X old_state = %016llX %016llX %02X %02X\n",
				key,	(unsigned char)((pdata->is_pressed << 7) + keyindex),
				pdata->old_state, pdata->old_keyindex_bit, keyindex, is_pressed);

			if (pdata->debounce == 0) 
				pdata->cur_state = key;
			
			if (pdata->cur_state == key) 
			{
				if (pdata->debounce < 3) 
					pdata->debounce++;
				else 
				{
					pdata->event = pdata->cur_state ^ pdata->old_state;
					keyindex = keypad_get_scancode(pdata->event);
				
					_old_keyindex = keyindex;

					is_pressed = keypad_is_key_pressed(pdata->cur_state, keyindex);
					
					if( keyindex > 31)
						((u32*)&cur_keyindex_bit)[1] |= (1<<(keyindex-32));
					else
						((u32*)&cur_keyindex_bit)[0] |= (1<<keyindex);

					if (~(pdata->old_keyindex_bit & cur_keyindex_bit) && is_pressed) 
					{
						if (pdata->is_pressed) 
						{
							keyindex = _old_keyindex;
							pdata->is_pressed=0;
						}
						else 
						{
							pdata->is_pressed = is_pressed;
							if( keyindex > 31)
								((u32*)&pdata->old_keyindex_bit)[1] |= (1<<(keyindex-32));
							else
								((u32*)&pdata->old_keyindex_bit)[0] |= (1<<keyindex);
							pdata->old_state = key;
						}
						
						event++;
					}
					else if ((pdata->old_keyindex_bit & cur_keyindex_bit ) && !is_pressed) 
					{
						pdata->old_state = key;
						pdata->is_pressed = is_pressed;
						
						if( keyindex > 31)
							((u32*)&pdata->old_keyindex_bit)[1] &= ~(1<<(keyindex-32));
						else
							((u32*)&pdata->old_keyindex_bit)[0] &= ~(1<<keyindex);
						event++;
					}
					else 
					{
						pdata->is_pressed = is_pressed;
						pdata->old_state = key;
					}
				}
			}
			else 
			{
				pdata->debounce = 0;
			}
		} 
		else if (pdata->is_pressed) 
		{
//			event++;
		} 
		else 
		{
			pdata->debounce = 0;
		}

		if(event)
			dprintk(1, "[DRV][Front Panel] keyindex [%08x] val [%08x]\n", keyindex, _pt_table[_panel_type].key_val[keyindex -1]);

		if (event && _keypad_enable_flag && _keypad_buzzer_on_off_flag && pdata->is_pressed)
			keypad_buzzer_on_off(key);

		if (event && (ReadQCount < MAX_QUEUE_CNT) && _keypad_enable_flag) 
		{
			++_keypad_input_count;
			
			dprintk(3, "[DRV][Front Panel] keypad(%ld) = %016llX scan = %02X old_state = %016llX %016llX %02X %02X\n",
					ReadQCount, key,	(unsigned char)((pdata->is_pressed << 7) + _pt_table[_panel_type].key_val[keyindex -1]),
					pdata->old_state, pdata->old_keyindex_bit, keyindex, is_pressed);

			ReadQ[ReadQHead] = (pdata->is_pressed << 7) + (_pt_table[_panel_type].key_val[keyindex-1]);
			
			ReadQHead = (ReadQHead + 1) & (MAX_QUEUE_CNT - 1);
			ReadQCount++;

			dprintk(1, "[DRV][Front Panel] is_pressed [%d] [%x] keyindex [%d]\n", is_pressed, ReadQ[ReadQHead], keyindex );
			wake_up_interruptible(&KeypadWaitQueue_Read);
		}
	}
}

static int keypad_open(struct inode *inode, struct file *filp)
{
	filp->private_data = &keypad_info.KEYPADTimer;
	return 0;
}

static int keypad_release(struct inode *inode, struct file *filp)
{
	return 0;
}

static ssize_t keypad_read(struct file *filp, char *buf, size_t count, loff_t *f_pos)
{
	int realmax, loop, retstate;
	if ((!ReadQCount) && (filp->f_flags & O_NONBLOCK))
		return -EAGAIN;
	
	retstate = wait_event_interruptible(KeypadWaitQueue_Read, ReadQCount);

	if (retstate) return retstate;
	
	realmax = 0;
	
	if (ReadQCount) 
	{
		if (ReadQCount <= count)
			realmax = ReadQCount;
		else
			realmax = count;
			
		for (loop = 0; loop < realmax; ++loop) 
		{
			put_user(ReadQ[ReadQTail], (unsigned char *)buf + loop);
			ReadQTail = (ReadQTail + 1) & (MAX_QUEUE_CNT - 1);
			ReadQCount--;
		}
		
	}
	return realmax;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int keypad_ioctl(struct inode *inode, struct file *flip,
					   unsigned int cmd, unsigned long arg)
#else
static long keypad_ioctl(struct file *flip,
					   unsigned int cmd, unsigned long arg)
#endif
{
	int err, size;
	
	if (_IOC_TYPE(cmd) != KEYPAD_IOCTL_MAGIC)	return -EINVAL;
	if (_IOC_NR(cmd) >= KEYPAD_IOCTL_MAXNR)		return -EINVAL;
	
	size = _IOC_SIZE(cmd);
	
	if (size) 
	{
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
		case KEYPAD_SET_LED:
		{

		}
		break;
		case KEYPAD_LED_ON:
		{
			u32 val;
			
			if(copy_from_user((void *)&val,(void *)arg, size))
				return -EFAULT;
			keypad_set_led_on(val);
		}
		break;
		case KEYPAD_LED_OFF:
		{
			u32 val;
			
			if(copy_from_user((void *)&val,(void *)arg, size))
				return -EFAULT;
			keypad_set_led_off(val);
		}
		break;
		case KEYPAD_RESET:
		{
			ReadQCount = 0;
		}
		break;
		case KEYPAD_DISABLE:
		{
			_keypad_enable_flag = 0;
		}
		break;
		case KEYPAD_ENABLE:
		{
			_keypad_enable_flag = 1;
		}
		break;
		case KEYPAD_GET_STATUS:
		{
			u64 status = 0;
			status = keypad_get_status(status);
			if (copy_to_user((void *)arg, (const void *)&status, (unsigned long)size))
				return -EFAULT;
		}
		break;		
		case KEYPAD_INPUT_COUNT:
		{			
			if (copy_to_user((void *)arg, (const void *)&_keypad_input_count, (unsigned long)size))
				return -EFAULT;
		}
		break;		
		case KEYPAD_BUZZER_ON:
		{
			_keypad_buzzer_on_off_flag = 1;
		}
		break;
		case KEYPAD_BUZZER_OFF:
		{
			_keypad_buzzer_on_off_flag = 0;
		}
		break;
		case KEYPAD_SET_PT_TYPE:
		{
			struct keypad_name val; 
			
			if(copy_from_user((void *)&val,(void *)arg, size))
				return -EFAULT;
			_panel_type = keypad_set_front_type(val);
		}
		break;
		case KEYPAD_GET_PT_LIST:
		{
			if(copy_to_user((void *)arg, (const void *)&_pt_list_info, (unsigned long)size))
				return -EFAULT;
		}
		break;
		case KEYPAD_GET_PT_IS_KEYPOWER:
		{
			unsigned int is_keypower = 0;
			
			is_keypower = keypad_get_front_is_powerkey(_panel_type);
			
			if(copy_to_user((void *)arg, (const void *)&is_keypower, (unsigned int)size))
				return -EFAULT;
		}
		break;
		case KEYPAD_GET_PT_IS_KEY:
		{
			unsigned int is_key = 0;
			
			is_key = keypad_get_front_is_key(_panel_type);
			
			if(copy_to_user((void *)arg, (const void *)&is_key, (unsigned int)size))
				return -EFAULT;
		}
		break;
		case KEYPAD_CHECK_PT_KEY:
		{
			unsigned int key_idx = 0, is_key = 0;

			if (copy_from_user((void *)&key_idx, (void *)arg, size))
				return -EFAULT;
			
			is_key = keypad_check_front_key(key_idx);

			if (copy_to_user((void *)arg, (const void *)&is_key, (unsigned int)size))
				return -EFAULT;
		}
		break;
		default:
			dprintk(0, "[DRV][Front Panel] Invalid cmd\n");
			return -EINVAL;
	}
	return 0;
}

static unsigned int keypad_poll(struct file *file, poll_table *wait)
{
	unsigned int mask = 0;
	poll_wait(file, &KeypadWaitQueue_Read, wait);
	if (ReadQCount)
		mask |= POLLIN | POLLRDNORM;
	return mask;
}

static struct file_operations fops_keypad = {
	.owner			=	THIS_MODULE,
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
	.ioctl			=	keypad_ioctl,
#else
    .unlocked_ioctl =	keypad_ioctl,
#endif
	.open			=	keypad_open,
	.read			=	keypad_read,
	.poll			= 	keypad_poll,
	.release		= 	keypad_release,
};

static int __init keypad_init(void)
{
	struct device *class_dev;

	dprintk(0, "[DRV][Front Panel] Driver Load..\n");
	dprintk(0, "[DRV][Front Panel] %s\n", version.rcsversion );
	dprintk(0, "[DRV][Front Panel] %s\n", version.rcstime);

	_model=itx_check_model();

	if (alloc_chrdev_region(&_dev_number, 0, 1, DEV_NAME_KEYPAD) < 0)
	{
		printk(KERN_DEBUG "Can't register device\n");
		goto keypad_drv_load_fail;
	}
	else
		dprintk(1, "[DRV][Front Panel] MAJOR[%d] MINOR[%d]\n", MAJOR(_dev_number), MINOR(_dev_number));

	_class_keypad = class_create(THIS_MODULE, DEV_NAME_KEYPAD);

	cdev_init(&_cdev_keypad, &fops_keypad);
	_cdev_keypad.owner = THIS_MODULE;

	if (cdev_add(&_cdev_keypad, _dev_number, 1))
	{
		dprintk(0, "[DRV][Front Panel] cdev add fail!]\n");
		goto keypad_drv_load_fail;
	}

	class_dev = device_create(_class_keypad, NULL, _dev_number, NULL, DEV_NAME_KEYPAD);

	if (IS_ERR(class_dev))
	{
		cdev_del(&_cdev_keypad);
		goto keypad_drv_load_fail;
	}

	#if 1
		INIT_WORK(&keypad_info.keypad_bh ,(void*)keypad_workq_bh); 

		/** 10ms interval **/
		keypad_register_kerneltimer(&keypad_info.KEYPADTimer, KEYPAD_POLLING_INTERVAL(1));
	#endif

	#if 1
		_panel_type=keypad_get_front_type();

		/** Power Led On **/
		keypad_set_led_on(ITX_LED_POWER);

		/** for APP QC **/
		keypad_get_front_type_list();
	#else
		#if 1
			if(_model == HW_MODEL_ANF8G_1648) {
				_panel_type = ITX_PANEL_INDEX_FIPN2100A;
			}
			else {
				_panel_type = ITX_PANEL_INDEX_FIPN501;
			}
		#else
			_panel_type = ITX_PANEL_FIPV1001;
		#endif
	#endif

	#if 0	// For Test
		keypad_set_led_on(ITX_LED_POWER);
		keypad_set_led_off(ITX_LED_POWER);
		keypad_set_led_on(ITX_LED_REC);
		keypad_set_led_off(ITX_LED_REC);
		keypad_set_led_on(ITX_LED_NET);
		keypad_set_led_off(ITX_LED_NET);
		keypad_set_led_on(ITX_LED_ALARM);
		keypad_set_led_off(ITX_LED_ALARM);
	#endif

	dprintk(0, "[DRV][Front Panel] Driver Load Finish.. 0x%08x\n", _model);

	return 0;

keypad_drv_load_fail:
	return -1;
}

static void __exit keypad_exit(void)
{
	del_timer(&keypad_info.KEYPADTimer.timer);
	unregister_chrdev_region(_dev_number, 1);
	device_destroy(_class_keypad, _dev_number);
	class_destroy(_class_keypad);
	printk("[DRV][Front Panel] driver rmmod OK\n");
}

module_init(keypad_init);
module_exit(keypad_exit);

