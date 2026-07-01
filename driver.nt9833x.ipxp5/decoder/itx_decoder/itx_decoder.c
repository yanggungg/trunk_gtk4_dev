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

#include "itx_hw.h"
#include "itx_decoder.h"
#include "itx_common.h"


/* -------------------------------------------------------------------------- */
// ITX
static int debug = 0;
module_param(debug, int, 0);
MODULE_PARM_DESC(debug, "Debug level (0-2)");

#define dprintk(num, format, args...) \
	do { \
		if (debug >= num) \
			printk(format, ##args); \
	} while (0)

#define MODULE_NAME				"itx_decoder"
#define MODULE_VENDOR           "ITX security"
#define DOT                     "."

#define MODULE_MAJOR            "1"
#define MODULE_MINOR            "0"
#define MODULE_BUILD            "002"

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

/* -------------------------------------------------------------------------- */
#define DECODER_POLLING_INTERVAL(x)     ((x) * HZ / 10)     // Delay (x * 100)m/s
/* Define Workqueue */
#define DECODER_MAX_QUEUE_CNT           128
DECLARE_WAIT_QUEUE_HEAD(Decoder_WaitQueue_Read_Minor0);
DECLARE_WAIT_QUEUE_HEAD(Decoder_WaitQueue_Read_Minor1);
DECLARE_WAIT_QUEUE_HEAD(Decoder_WaitQueue_Read_Minor2);

static u_int ReadQ_Minor0[DECODER_MAX_QUEUE_CNT];
static ulong ReadQCount_Minor0=0;
static ulong ReadQHead_Minor0=0;
static ulong ReadQTail_Minor0=0;

	static u_int ReadQ_Minor1[DECODER_MAX_QUEUE_CNT][13];
static ulong ReadQCount_Minor1=0;
static ulong ReadQHead_Minor1=0;
static ulong ReadQTail_Minor1=0;

static u_int ReadQ_Minor2[DECODER_MAX_QUEUE_CNT];
static ulong ReadQCount_Minor2=0;
static ulong ReadQHead_Minor2=0;
static ulong ReadQTail_Minor2=0;

static struct semaphore sem_video_type;
static int _decoder_is_init=0;
static u_int _mask_vloss=0;
static u_int _mask_vloss_sd=0;
static u_int _mask_vloss_hd=0;

static dev_t _dev_number;
static dev_t _dev_number_minor1;
static dev_t _dev_number_minor2;
static struct class *decoder_class = NULL;
static struct class *decoder_class_minor1 = NULL;
static struct class *decoder_class_minor2 = NULL;
struct cdev decoder_cdev;
struct cdev decoder_cdev_minor1;
struct cdev decoder_cdev_minor2;


struct decoder_st {
	struct timer_list timer;
	struct  work_struct decoder_bh;
	struct  workqueue_struct *work_queue;

	u_int cur_state_vloss;
	u_int old_state_vloss;
	u_int event_vloss;
	char debounce_vloss[DECODER_CHANNEL_NR];

	u_char cur_val_std[DECODER_CHANNEL_NR];
	u_char old_val_std[DECODER_CHANNEL_NR];

		int cur_type_camera[DECODER_CHANNEL_NR];
		int old_type_camera[DECODER_CHANNEL_NR];
		int cur_fps[DECODER_CHANNEL_NR];
		int old_fps[DECODER_CHANNEL_NR];

	char debounce_sigtype[DECODER_CHANNEL_NR];


	u_int cur_state_motion;
	u_int old_state_motion;
	u_int event_motion;
	char debounce_motion[DECODER_CHANNEL_NR];
};

int _decoder_scanmode[16]={0,};

u_char _curr_val_std[DECODER_CHANNEL_NR];
struct decoder_st _decoder_st;

static int _decoder_polling_interval=0;
static u_int _decoder_debounce_vloss=0;
static u_int _decoder_debounce_sigtype=0;
static u_int _decoder_status_signal=0;
static u_int _decoder_debounce_motion=0;
static int _decoder_vloss_onoff_bitfield=0;

static void decoder_cntl_dump_register(struct decoder_cntl_dump *info);
static void decoder_cntl_config_delay(struct decoder_cntl_delay *info);
static void decoder_cntl_dump_decoder_info(void);
static void decoder_cntl_loop(int ch, int is_enable);
static void decoder_cntl_eq(struct decoder_cntl_eq *info);
static void decoder_cntl_dbg_timer(int is_stop);
static void decoder_set_ptz_cmd(PTZ_DATA *data);
static void decoder_set_scan_mode(DECODER_SCANMODE *info);
static void decoder_set_scan_mode_host(DECODER_SCANMODE *info);
static void decoder_cntl_debug(struct decoder_dbg *info);
static void decoder_video_rescan(DECODER_SCANMODE *info);
static void decoder_cntl_vloss(DECODER_CNTL_VLOSS *info);
static void decoder_cntl_audio_gain(int volume);
static void decoder_cntl_decoder_init(struct decoder_resol *info);
static void decoder_cntl_disp_offset(struct decoder_cntl_offset *info);
static u_int decoder_get_status_vloss(void);
static u_int decoder_get_status_format(int ch, int *type_camera, int *fps);
static int decoder_is_motion_on(int ch);
static u_int decoder_get_status_motion(void);
static void decoder_motion_rd_cell(struct decoder_motion_data *mdata);
static void decoder_set_motion(struct decoder_conf_md *conf_md);
static void decoder_set_color(struct decoder_video_picture *info);
static u_int decoder_get_video_format(void);
static int decoder_is_vloss_on(int ch);

static int _motion_onoff_bitfield=0;
static int _num_ch=0;
static ITX_HW_INFO _hw_info;

static void decoder_cntl_audio(int ch);
static int decoder_cntl_raster(int decoder_idx, int ch, int is_enable);
static int decoder_cntl_raster_once(unsigned int mask_xor, unsigned int mask);
static void decoder_get_info(struct decoder_std *info);
static void decoder_get_mode(struct decoder_mode *info);

static void decoder_register_kerneltimer(struct decoder_st *decoder_st, ulong interval);
static void decoder_timer_handler(struct timer_list *timer);
static void decoder_workq_bh(struct work_struct *arg);

int decoder_open(struct inode * inode, struct file * flip);
int decoder_open_minor0(struct inode * inode, struct file * flip);
int decoder_open_minor1(struct inode * inode, struct file * flip);
int decoder_open_minor2(struct inode * inode, struct file * flip);
static unsigned int decoder_poll_minor2(struct file *file, poll_table *wait);
int decoder_close_minor0(struct inode * inode, struct file * flip);
int decoder_close_minor1(struct inode * inode, struct file * flip);
int decoder_close_minor2(struct inode * inode, struct file * flip);

/**
 *	Extern Function Definition
 **/
extern int itx_check_active_ch(void);
extern void itx_get_hw_info(ITX_HW_INFO *info);

// ./code/hdal/ext_devices/video_decoder/techpoint/Module.symvers
extern int tp28xx_get_video_format(int chip, int ch, int *type_camera, int *fps);
extern u_int tp28xx_get_status_vloss(void);
extern u_int tp28xx_get_video_input_format(void);
extern void tp28xx_cntl_raster(int ch, int is_on);
extern void tp28xx_cntl_raster_once(unsigned int mask_xor, unsigned int mask);
extern int tp28xx_set_image_color(u_int ch, u_int bri, u_int hue, u_int colour, u_int contrast, u_char sharpness);
extern void tp28xx_cntl_audio(int ch);
extern void tp28xx_cntl_audio_gain(int volume);
extern void tp28xx_cntl_offset(int ch, int x, int y);
extern int tp28xx_get_std(int ch);
extern void tp28xx_get_mode(int ch, int *mode, int *std);
extern void tp28xx_dump_watchdog(void);
extern int tp28xx_i2c_write_dbg(u_char ch, u_char reg_addr, u_char reg_data);
extern int tp28xx_i2c_read_dbg(u_char ch, u_char reg_addr);
extern void tp28xx_video_rescan(int chip, int ch, int mode, unsigned int analog_type);

extern void tp28xx_coax_command(unsigned char ch, unsigned char cmd, unsigned int param, unsigned int mode);

// For I2C performance Test
#if defined(I2C_PERFORMANCE_TEST)
	extern uint64_t i2c_check_cnt(int type);
	static void decoder_register_kerneltimer_for_test(ulong interval);
	static void decoder_timer_handler_for_test(ulong arg);
#endif

#if defined(CONFIG_ITX_ENABLE_IO_EXPANDER)
void pcf8574_cntl_loopout(int ch, int is_enable);
#endif

/**
 * Function Start
 **/
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
int decoder_ioctl(struct inode *inode, struct file *flip, unsigned int cmd, unsigned long arg)
#else
long decoder_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
#endif
{
	int err=0, size=0;
	#if 0
		unsigned int __user *argp = (unsigned int __user *)arg;
	#endif
	#if 0
		printk("%s called\n", __PRETTY_FUNCTION__);
	#endif
	if (_IOC_TYPE(cmd) != DECODER_IOCTL_MAGIC)	return -EINVAL;
	if (_IOC_NR(cmd) >= DECODER_IOCTL_MAXNR)	return -EINVAL;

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
		case _IOC_NR(DECODER_SET_VL_ONOFF):
		{
			u_int val=0;

			if(copy_from_user((void *)&val, (void *)arg, sizeof(val)))
				return -EFAULT;

			_decoder_vloss_onoff_bitfield = val & 0xffff;
			#if 0
				printk("%s onoff_bitfield -> 0x%x\n", "DECODER_SET_VL_ONOFF IOCTL", _decoder_vloss_onoff_bitfield);
			#endif
		}
		break;
		case _IOC_NR(DECODER_GET_VIDEOLOSS):
		{
			if(copy_to_user((void *)arg, (const void *)&_mask_vloss, sizeof(_mask_vloss)))
				return -EFAULT;

			#if 0
				printk("%s 0x%08x\n", "DECODER_GET_VIDEOLOSS IOCTL", _mask_vloss);
			#endif
		}
		break;
		case _IOC_NR(DECODER_GET_SIGTYPE):
		{
			struct decoder_video_type info;
			int data=0, i=0;
				int type_camera=0, fps=0;

			down(&sem_video_type);	
			for (i =0; i < _num_ch; i++)
			{
				data=decoder_get_status_format(i, &type_camera, &fps);

				info.type[i] = (u_char)(data & 0xff);
				info.type_camera[i] = type_camera;
				info.fps[i] = fps;
				#if 0
					printk("* kernel CH%d data 0x%02x\n", i, info.type[i]);
				#endif
			}
			up(&sem_video_type);

			if(copy_to_user((void *)arg, (const void *)&info, sizeof(struct decoder_video_type)))
				return -EFAULT;
		}
		break;
		case _IOC_NR(DECODER_SET_DAC_PLAYBACK):
		{
			decoder_cntl_audio(ITX_AUDIO_PB);
		}
		break;
		case _IOC_NR(DECODER_SET_DAC_CH):
		{
			int ch=0;

			if(copy_from_user((void *)&ch, (void *)arg, sizeof(ch)))
				return -EFAULT;

			decoder_cntl_audio(ch);
		}
		break;
		case _IOC_NR(DECODER_GET_CAMERA_SIGNAL_STATUS):
		{
			#if 0
				printk("** DRV MSG ** DECODER_GET_CAMERA_SIGNAL_STATUS Ioctl Called\n");
			#endif
			_decoder_status_signal=decoder_get_video_format();
			if(copy_to_user((void *)arg, (const void *)&_decoder_status_signal, (ulong)size))
				return -EFAULT;
		}
		break;
		case _IOC_NR(DECODER_SET_DEBOUNCE_SIGNAL):
		{
			u_int debounce=0;

			if(copy_from_user((void *)&debounce, (void *)arg, size))
				return -EFAULT;

			_decoder_debounce_sigtype=debounce;
			#if 0
				printk("debounce[%d] Decoder Debounce[%d]\n", debounce, _decoder_debounce_sigtype);
			#endif
		}
		break;
		case _IOC_NR(DECODER_SET_PICTURE):
		{
			struct decoder_video_picture info;

			if(copy_from_user((void *)&info, (void *)arg, size))
				return -EFAULT;
			
			decoder_set_color(&info);

			#if 0
				printk("DECODER_SET_PICTURE IOCTL\n");
			#endif
		}
		break;
		case _IOC_NR(DECODER_SET_MD):
		{
			struct decoder_conf_md conf_md;

			#if 0
				printk("DECODER_SET_MD IOCTL");
			#endif
			if(copy_from_user((void *)&conf_md, (void *)arg, size))
				return -EFAULT;

			decoder_set_motion(&conf_md);
		}
		break;
		case _IOC_NR(DECODER_SET_MOTION_FLAG_ONOFF):
		{
			u_int flag=0;

			if(copy_from_user((void *)&flag, (void *)arg, size))
				return -EFAULT;

			_motion_onoff_bitfield = (flag & 0xffff);
			#if 0
				printk("DECODER_SET_MOTION_ONOFF onoff_bitfield -> 0x%x\n", _motion_onoff_bitfield);
			#endif
		}
		break;
		case _IOC_NR(DECODER_GET_MOTION_CELL):
		{
			struct decoder_motion_data mdata;

			memset(&mdata, 0x0, sizeof(struct decoder_motion_data));

			#if 0
				printk("** DRV MSG ** DECODER_GET_MOTION_CELL Ioctl Called\n");
			#endif

			if(copy_from_user((void *)&mdata, (void *)arg, size))
				return -EFAULT;

			decoder_motion_rd_cell(&mdata);

			if(copy_to_user((void *)arg, (const void *)&mdata, (ulong)size))
				return -EFAULT;
		}
		break;
		case _IOC_NR(DECODER_CNTL_RASTER):
		{
			struct decoder_raster_cntl info;

			if(copy_from_user((void *)&info, (void *)arg, sizeof(struct decoder_raster_cntl)))
				return -EFAULT;

			decoder_cntl_raster(info.idx, info.ch, info.is_enable);
		}
		break;
		case _IOC_NR(DECODER_CNTL_RASTER_ONCE):
		{
			struct decoder_raster_cntl_once info;
			#if 0
				printk("** DRV MSG ** DECODER_CNTL_RASTER_ONCE Ioctl Called\n");
			#endif
			if(copy_from_user((void *)&info, (void *)arg, sizeof(struct decoder_raster_cntl_once)))
				return -EFAULT;

			decoder_cntl_raster_once(info.mask_xor, info.mask);
		}
		break;
		case _IOC_NR(DECODER_DUMP_NEW):
		{
			struct decoder_cntl_dump info;

			if(copy_from_user((void *)&info, (void *)arg, sizeof(struct decoder_cntl_dump)))
				return -EFAULT;

			decoder_cntl_dump_register(&info);

			if(copy_to_user((void *)arg, (const void *)&info, sizeof(struct decoder_cntl_dump)))
				return -EFAULT;
		}
		break;
		case _IOC_NR(DECODER_CNTL_DELAY):
		{
			struct decoder_cntl_delay info;

			if(copy_from_user((void *)&info, (void *)arg, sizeof(struct decoder_cntl_delay)))
				return -EFAULT;

			decoder_cntl_config_delay(&info);
		}
		break;
		case _IOC_NR(DECODER_CNTL_EQ):
		{
			struct decoder_cntl_eq info;

			if(copy_from_user((void *)&info, (void *)arg, sizeof(struct decoder_cntl_eq)))
				return -EFAULT;

			decoder_cntl_eq(&info);
		}
		break;
		case _IOC_NR(DECODER_SET_PTZ_CMD):
		{
			PTZ_DATA data;

			memset(&data, 0x0, sizeof(PTZ_DATA));

			if (copy_from_user((void *)&data, (void *)arg, size))
				return -EFAULT;

			decoder_set_ptz_cmd(&data);
		}
		break;
		case _IOC_NR(DECODER_SET_SCANMODE):
		{
			DECODER_SCANMODE info;

			memset(&info, 0x0, sizeof(DECODER_SCANMODE));

			if(copy_from_user((void *)&info, (void *)arg, size))
					return -EFAULT;

			decoder_set_scan_mode(&info);
		}
		break;
		case _IOC_NR(DECODER_SET_SCANMODE_HOST):
		{
			DECODER_SCANMODE info;

			memset(&info, 0x0, sizeof(DECODER_SCANMODE));

			if(copy_from_user((void *)&info, (void *)arg, size))
					return -EFAULT;

			decoder_set_scan_mode_host(&info);
		}
		break;
		case _IOC_NR(DECODER_VIDEO_RESCAN):
		{
			DECODER_SCANMODE info;

			memset(&info, 0x0, sizeof(DECODER_SCANMODE));

			if(copy_from_user((void *)&info, (void *)arg, size))
					return -EFAULT;

			decoder_video_rescan(&info);
		}
		break;
		case _IOC_NR(DECODER_CNTL_FORCE_VLOSS):
		{
			DECODER_CNTL_VLOSS info;

			memset(&info, 0x0, sizeof(DECODER_CNTL_VLOSS));

			if(copy_from_user((void *)&info, (void *)arg, size))
					return -EFAULT;

			decoder_cntl_vloss(&info);
		}
		break;
		case _IOC_NR(DECODER_CNTL_GET_STD):
		{
			struct decoder_std info;

			memset(&info, 0x0, sizeof(struct decoder_std));

			if(copy_from_user((void *)&info, (void *)arg, sizeof(struct decoder_std)))
				return -EFAULT;

			decoder_get_info(&info);

			if(copy_to_user((void *)arg, (const void *)&info, sizeof(struct decoder_std)))
				return -EFAULT;
		}
		break;
		case _IOC_NR(DECODER_CNTL_GET_MODE):
		{
			struct decoder_mode info;

			memset(&info, 0x0, sizeof(struct decoder_mode));

			if(copy_from_user((void *)&info, (void *)arg, sizeof(struct decoder_mode)))
				return -EFAULT;

			decoder_get_mode(&info);

			if(copy_to_user((void *)arg, (const void *)&info, sizeof(struct decoder_mode)))
				return -EFAULT;
		}
		break;
		case _IOC_NR(DECODER_VIDEO_INIT):
		{
			struct decoder_resol info;

			memset(&info, 0x0, sizeof(struct decoder_resol));

			if(copy_from_user((void *)&info, (void *)arg, sizeof(struct decoder_resol)))
				return -EFAULT;

			decoder_cntl_decoder_init(&info);
		}
		break;
		#if 0
		case _IOC_NR(DECODER_CNTL_AUDIO_GAIN):
		{
			int volume=0;

			if(copy_from_user((void *)&volume, (void *)arg, sizeof(int)))
				return -EFAULT;

			decoder_cntl_audio_gain(volume);
		}
		break;
		#endif
		case _IOC_NR(DECODER_CNTL_DISP_OFFSET):
		{
			struct decoder_cntl_offset info;

			memset(&info, 0x0, sizeof(struct decoder_cntl_offset));

			if(copy_from_user((void *)&info, (void *)arg, sizeof(struct decoder_cntl_offset)))
				return -EFAULT;

			decoder_cntl_disp_offset(&info);
		}
		break;
		case _IOC_NR(DECODER_DEBUG):
		{
			struct decoder_dbg info;

			memset(&info, 0x0, sizeof(struct decoder_dbg));

			if(copy_from_user((void *)&info, (void *)arg, size))
					return -EFAULT;

			decoder_cntl_debug(&info);
		}
		break;
		default:
		{
			printk("invalid decoder ioctl cmd\n");
			err = -1;
			break;
		}
	}

	return err;
}

static void decoder_cntl_dump_register(struct decoder_cntl_dump *info)
{
	int decoder_idx=0, is_read=0, chip=0, itx_model=0;
	u_short         addr=0;
	u_char			data_write=0;
	u_int			data_write_word=0;

	itx_model=_hw_info.model;

	decoder_idx = info->idx;
	is_read = info->is_read;
	chip = info->chip;
	addr = info->addr;
	data_write = info->data_write;
	data_write_word = info->data_write_word;

	#if 1
		printk("[DRV][Decoder] is_read %d decoder_idx %d chip %d address 0x%04x 0x%02x data_write 0x%02x\n", 
					is_read, decoder_idx, chip, addr, info->data_read, data_write);
	#endif

	if(is_read)
		info->data_read=tp28xx_i2c_read_dbg(chip, (u_char)addr);
	else
		tp28xx_i2c_write_dbg(chip, (u_char)addr, data_write);
}

static void decoder_cntl_dbg_audio(int ch)
{
	tp28xx_cntl_audio(ch);
}

/**
	Decoder VDELAY / HDELAY
**/
static void decoder_cntl_config_delay(struct decoder_cntl_delay *info)
{
	int decoder_idx=0, ch=0, type_camera=0;
	int num_chip=0, num_ch=0;
	u_char data=0;
	
	decoder_idx = info->idx;
	ch = info->ch;
	data= info->data;
	type_camera=info->type_camera;

	num_chip=(ch / 4);
	num_ch=(ch % 4);
}

static void decoder_cntl_dump_decoder_info(void)
{
	tp28xx_dump_watchdog();
}

static void decoder_cntl_loop(int ch, int is_enable)
{
}

static void decoder_cntl_dbg_timer(int is_stop)
{
	static int is_arleady_stop=0;

	#if 0
		printk("%s line%d [DRV][Decoder] DBG Timer.. is_stop %d\n", __FUNCTION__, __LINE__, is_stop);
	#endif

	if(is_stop) {
		del_timer(&_decoder_st.timer);
		is_arleady_stop=1;
	}
}

/**
	Decoder Equalizer Contorl
**/
static void decoder_cntl_eq(struct decoder_cntl_eq *info)
{
	int decoder_idx=0, ch=0, is_enable=0;
	int num_chip=0, num_ch=0;

	decoder_idx = info->idx;
	ch = info->ch;
	is_enable=info->is_enable;

	num_chip=(ch / 4);
	num_ch=(ch % 4);
}

/**
	Decoder Coaxitron Command
**/
static void decoder_set_ptz_cmd(PTZ_DATA *data)
{
	unsigned int ch = 0, cmd = 0, param = 0, mode = 0;

	ch 			= data->channel;
	cmd 		= data->command;
	param 		= data->param;
	mode 		= data->mode;

	#if 0
		printk("[%s] ch = %d, cmd = %d, param = %d, mode = %d\n", __FUNCTION__, ch, cmd, param, mode);
	#endif

	if(mode != DECODER_MODE_STATE_HDSDI)
		tp28xx_coax_command(ch, cmd, param, mode);
	
	if(mode == DECODER_MODE_STATE_HDSDI) {
		#if defined(CONFIG_VIDEO_EN332S)	//temporary blocked 20.11.26 jr695
		char camid=0x0;		// force 0x0
		en332s_cntl_coax_cmd(camid, ch, cmd, param, mode);
		#endif
	}
}
			
/**
	Decoder Set Scanmode
**/
static void decoder_set_scan_mode(DECODER_SCANMODE *info)
{
	int ch=0, mode=0;

	mode=info->mode;
	ch=info->ch;
}

/**
	Set NF_HOST Scanmode
**/
static void decoder_set_scan_mode_host(DECODER_SCANMODE *info)
{
	int ch=0, mode=0;

	ch=info->ch;
	mode=info->mode;
}

static void decoder_cntl_debug(struct decoder_dbg *info)
{
	if(info->idx_dbg == DECODER_IDX_DBG_AUDIO)
		decoder_cntl_dbg_audio(info->dbg_audio.ch);
	else if(info->idx_dbg == DECODER_IDX_DBG_RASTER)
		decoder_cntl_raster(info->dbg_raster.idx, info->dbg_raster.ch, info->dbg_raster.is_enable);
	else if(info->idx_dbg == DECODER_IDX_DBG_DECODER_INFO)
		decoder_cntl_dump_decoder_info();
	else if(info->idx_dbg == DECODER_IDX_DBG_UCC) {
		;
	}
	else if(info->idx_dbg == DECODER_IDX_DBG_LOOP) {
		decoder_cntl_loop(info->dbg_loop.ch, info->dbg_loop.is_enable);
	}
	else if(info->idx_dbg == DECODER_IDX_DBG_TIMER) {
		decoder_cntl_dbg_timer(info->dbg_timer.is_stop);
	}
}

/**
	Decoder Scan Again
**/
static void decoder_video_rescan(DECODER_SCANMODE *info)
{
	int ch=0, num_chip=0, num_ch=0, mode=0;

	mode=info->mode;
	ch=info->ch;

	num_chip=(ch / 4);
	num_ch=(ch % 4);

	tp28xx_video_rescan(num_chip, ch, mode, info->rsvd0);
}

static void decoder_cntl_vloss(DECODER_CNTL_VLOSS *info)
{
	int ch=0, is_vloss=0;

	ch=info->ch;
	is_vloss=info->is_vloss;
}

/*
 * Audio Input Gain
 */
static void decoder_cntl_audio_gain(int volume)
{
	tp28xx_cntl_audio_gain(volume);
}

/*
 * Decoder Offset Change
 */
static void decoder_cntl_disp_offset(struct decoder_cntl_offset *info)
{
	int ch=0, x=0, y=0;

	ch=info->ch;
	x=info->x;
	y=info->y;

	tp28xx_cntl_offset(ch, x, y);
}


static void decoder_cntl_decoder_init(struct decoder_resol *info)
{
}

/**
	VideoLoss
**/
static u_int decoder_get_status_vloss(void)
{
	u_int status=0, status_sd=0, status_hd=0;
	static int cnt=0;

	status_hd=tp28xx_get_status_vloss();

	_mask_vloss_sd = status_sd= 0xFFFF;             // Force Vloss
	_mask_vloss_hd = status_hd;

	status = status_hd;

	// For Debug!!
	if((cnt % 20) == 0) {
		dprintk(1, "[DRV][Decoder] status 0x%08x hd 0x%08x\n", status, status_hd);
	}

	cnt++;

	_mask_vloss = status;

	return status;
}

static int decoder_is_vloss_on(int ch)
{
	return _decoder_vloss_onoff_bitfield & (1 << ch);
}

/**
	Video Format			nf_host
	0=720p/60		==> 	0x3
	1=720p/50		==> 	0x4
	2=1080p/30		==> 	0x11
	3=1080p/25		==> 	0xB
	4=720p/30		==> 	0x5
	5=720p/25		==> 	0x6
	6=NT/PAL
	7=Unknown		==> 	0x0
**/
static u_char decoder_format_convert_tbl[18] =
{
	DECODER_IN_TYPE_VAL_1280x720p60_TYPE1,	DECODER_IN_TYPE_VAL_1280x720p50, 
	DECODER_IN_TYPE_VAL_1920x1080p30_TYPE1,	DECODER_IN_TYPE_VAL_1920x1080p25,
	DECODER_IN_TYPE_VAL_1280x720p30_TYPE1,	DECODER_IN_TYPE_VAL_1280x720p25,
	DECODER_IN_TYPE_VAL_SD,					DECODER_IN_TYPE_VAL_3M, 
	DECODER_IN_TYPE_VAL_5M,					DECODER_IN_TYPE_VAL_4M,
	DECODER_IN_TYPE_VAL_8M,					DECODER_IN_TYPE_VAL_4M_QHD,
	DECODER_IN_TYPE_1024x1536p,				DECODER_IN_TYPE_1344x1520p,
	DECODER_IN_TYPE_1296x1944p,				DECODER_IN_TYPE_1280x1440p,
	DECODER_IN_TYPE_VAL_8M_HALF,			DECODER_IN_TYPE_VAL_UNKNOWN
};

static u_int decoder_get_status_format(int ch, int *type_camera, int *fps)
{
	int num_chip=0, num_ch=0, format=0, format_convert=0;
	int cnt=0;

	num_chip=(ch / 4);
	num_ch=(ch % 4);

    format=(tp28xx_get_video_format(num_chip, ch, type_camera, fps) & 0x1F);
	if(format < 17)
		format_convert=decoder_format_convert_tbl[format];
	else
		format_convert=DECODER_IN_TYPE_VDLOSS;

	// For Debug!!
	if((cnt % 20) == 0) {
		dprintk(1, "%s TP  CH%d format %d -> %d\n", __FUNCTION__, ch, format, format_convert);
	}
	cnt++;

	format=format_convert;
	if(((_mask_vloss_hd >> ch) & 0x1) == 1) // HD VideoLoss
		format=DECODER_IN_TYPE_VDLOSS;

	return format;
}

/**
	Motion
**/
static int decoder_is_motion_on(int ch)
{
	return _motion_onoff_bitfield & (1 << ch);
}

static u_int decoder_get_status_motion(void)
{
	// Motion Cntl In Hisilicon Chip!!!

	return 0;
}

static void decoder_motion_rd_cell(struct decoder_motion_data *mdata)
{
	// Motion Cntl In Hisilicon Chip!!!
}

static void decoder_set_motion(struct decoder_conf_md *conf_md)
{
	// Motion Cntl In Hisilicon Chip!!!
	return ;
}

static void decoder_set_color(struct decoder_video_picture *info)
{
	tp28xx_set_image_color(info->channel, info->brightness, info->hue, info->colour, info->contrast, info->sharpness);
}

/**
 * SD Check
 **/
static u_int decoder_get_video_format(void)
{
	u_int status=0;		// Default NTSC

	status = tp28xx_get_video_input_format();

	return status;
}

static void decoder_cntl_audio(int ch)
{
	tp28xx_cntl_audio(ch);
}

static int decoder_cntl_raster(int decoder_idx, int ch, int is_enable)
{
	tp28xx_cntl_raster(ch, is_enable);

	return 0;
}

static int decoder_cntl_raster_once(unsigned int mask_xor, unsigned int mask)
{
	tp28xx_cntl_raster_once(mask_xor, mask);

	return 0;
}

static void decoder_get_info(struct decoder_std *info)
{
	info->std=tp28xx_get_std(info->ch);
}

static void decoder_get_mode(struct decoder_mode *info)
{
	tp28xx_get_mode(info->ch, &info->mode, &info->std);
}

/* ----------------------------------------------------------------------- */
static void decoder_register_kerneltimer(struct decoder_st *decoder_st, ulong interval)
{
#if 0
	init_timer(&decoder_st->timer);
	decoder_st->timer.expires  = get_jiffies_64() + DECODER_POLLING_INTERVAL(interval);
	decoder_st->timer.data     = (ulong)decoder_st;
	decoder_st->timer.function = decoder_timer_handler;
	add_timer(&decoder_st->timer);
#else
	timer_setup(&decoder_st->timer, decoder_timer_handler, 0);
	decoder_st->timer.expires = get_jiffies_64() + interval;
	#if 1
		mod_timer(&decoder_st->timer, jiffies + DECODER_POLLING_INTERVAL(interval));     // 1ms delay
	#else
		mod_timer(&decoder_st->timer, jiffies + (1 * HZ));   // 1sec .. for test
	#endif
#endif
}

static void decoder_timer_handler(struct timer_list *timer)
{
	/* here registerring workqueue */
#if 0
	struct decoder_st *decoder_st=(struct decoder_st *)arg;

	queue_work(decoder_st->work_queue, &decoder_st->decoder_bh);

	decoder_register_kerneltimer(decoder_st, _decoder_polling_interval);
#else
	struct decoder_st *pdata=from_timer(pdata, timer, timer);
	schedule_work(&pdata->decoder_bh);
	#if 1
		mod_timer(&pdata->timer, jiffies + DECODER_POLLING_INTERVAL(10));     // 1ms delay
	#else
		mod_timer(timer, jiffies + (1 * HZ));   // 1sec .. for test
	#endif
#endif
}

static void decoder_workq_bh(struct work_struct * arg)
{
	struct decoder_st *decoder = container_of(arg, struct decoder_st, decoder_bh);
	u_int status=0;
	int i=0, event=0;

	if (arg) {
		status = decoder_get_status_vloss();
		dprintk(1, "[DRV][Decoder] Video Loss Status 0x%x\n", status);

		for (i =0; i < _num_ch; i++) {
			if ((status & (1 << i)) && decoder_is_vloss_on(i))
			{
				if (decoder->cur_state_vloss & (1 << i))
					decoder->debounce_vloss[i] = 0;
				else
					decoder->debounce_vloss[i]++;
			}
			else
			{
				if (decoder->cur_state_vloss & (1 << i))
					decoder->debounce_vloss[i]++;
				else
					decoder->debounce_vloss[i] = 0;
			}

			if (decoder->debounce_vloss[i] >= _decoder_debounce_vloss) {
				event++;
				decoder->cur_state_vloss ^= (1 << i);
				decoder->debounce_vloss[i] = 0;
			}
		}

		if(event)
		{
			decoder->event_vloss = decoder->cur_state_vloss ^ decoder->old_state_vloss;
			decoder->old_state_vloss = decoder->cur_state_vloss;

			if (ReadQCount_Minor0 < DECODER_MAX_QUEUE_CNT) {
				ReadQ_Minor0[ReadQHead_Minor0] = (decoder->cur_state_vloss & 0x0000ffff) |
								   ((decoder->event_vloss << 16) & 0xffff0000);
				dprintk(1, "[DRV][Decoder] Vloss State = %08X\n", ReadQ_Minor0[ReadQHead_Minor0]);

				ReadQHead_Minor0 = (ReadQHead_Minor0 + 1) & (DECODER_MAX_QUEUE_CNT - 1);
				ReadQCount_Minor0++;

				wake_up_interruptible(&Decoder_WaitQueue_Read_Minor0);
			}
		}
	}

	// Signal Type
	if(arg) {
		u_int data=0, mask=0;
		static u_char type_curr[DECODER_CHANNEL_NR]={0, };
		int type_camera=0, fps=0;
		static u_char curr_fps[DECODER_CHANNEL_NR]={0, };
		static u_char curr_type_camera[DECODER_CHANNEL_NR]={0, };

		event=0;
		down(&sem_video_type);

		for (i =0; i < _num_ch; i++)
		{
			data=decoder_get_status_format(i, &type_camera, &fps);
			decoder->cur_val_std[i] = (u_char)(data & 0xff);
			decoder->cur_type_camera[i] = type_camera;
			decoder->cur_fps[i] = fps;

			if((decoder->old_val_std[i] != decoder->cur_val_std[i])
					|| (decoder->old_type_camera[i] != decoder->cur_type_camera[i]))
				decoder->debounce_sigtype[i]++;
			else
				decoder->debounce_sigtype[i]=0;

			if (decoder->debounce_sigtype[i] >= _decoder_debounce_sigtype) {
				event++;
				mask |= (1 << i);
				decoder->debounce_sigtype[i] = 0;
			}
		}
		up(&sem_video_type);
		
		if(event)
		{
			int index=0, index_prev=0, cnt=0;

			for (i =0; i < _num_ch; i++)
			{
				if((mask >> i) & 0x1)
				{
					type_curr[i] = decoder->cur_val_std[i];
						curr_type_camera[i] = decoder->cur_type_camera[i];
						curr_fps[i] = decoder->cur_fps[i];
				}
			}
			
			ReadQ_Minor1[ReadQHead_Minor1][0] = (mask & 0x0000ffff);
			// Init!!
			ReadQ_Minor1[ReadQHead_Minor1][1] = 0;
			ReadQ_Minor1[ReadQHead_Minor1][2] = 0;
			ReadQ_Minor1[ReadQHead_Minor1][3] = 0;
			ReadQ_Minor1[ReadQHead_Minor1][4] = 0;
			ReadQ_Minor1[ReadQHead_Minor1][5] = 0;
			ReadQ_Minor1[ReadQHead_Minor1][6] = 0;
			ReadQ_Minor1[ReadQHead_Minor1][7] = 0;
			ReadQ_Minor1[ReadQHead_Minor1][8] = 0;

			ReadQ_Minor1[ReadQHead_Minor1][9] = 0;
			ReadQ_Minor1[ReadQHead_Minor1][10] = 0;
			ReadQ_Minor1[ReadQHead_Minor1][11] = 0;
			ReadQ_Minor1[ReadQHead_Minor1][12] = 0;

			for (i=0; i < _num_ch; i++)
			{
				if(i < 4)
					index=1;
				else if((i >= 4) && (i < 8))
					index=2;
				else if((i >= 8) && (i < 12))
					index=3;
				else
					index=4;

				if(index != index_prev) {
					cnt=0;
				}

				ReadQ_Minor1[ReadQHead_Minor1][index] |= (type_curr[i] << (cnt * 8));
				ReadQ_Minor1[ReadQHead_Minor1][(index + 4)] |= (curr_type_camera[i] << (cnt * 8));
				ReadQ_Minor1[ReadQHead_Minor1][(index + 8)] |= (curr_fps[i] << (cnt * 8));

				cnt++;

				index_prev=index;
			}

			dprintk(1, "[DRV][Decoder] ReadQ_0  STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][0]);
			dprintk(1, "[DRV][Decoder] ReadQ_1  STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][1]);
			dprintk(1, "[DRV][Decoder] ReadQ_2  STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][2]);
			dprintk(1, "[DRV][Decoder] ReadQ_3  STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][3]);
			dprintk(1, "[DRV][Decoder] ReadQ_4  STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][4]);
			dprintk(1, "[DRV][Decoder] ReadQ_5  STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][5]);
			dprintk(1, "[DRV][Decoder] ReadQ_6  STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][6]);
			dprintk(1, "[DRV][Decoder] ReadQ_7  STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][7]);
			dprintk(1, "[DRV][Decoder] ReadQ_8  STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][8]);
			dprintk(1, "[DRV][Decoder] ReadQ_9  STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][9]);
			dprintk(1, "[DRV][Decoder] ReadQ_10 STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][10]);
			dprintk(1, "[DRV][Decoder] ReadQ_11 STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][11]);
			dprintk(1, "[DRV][Decoder] ReadQ_12 STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][12]);

			ReadQHead_Minor1 = (ReadQHead_Minor1 + 1) & (DECODER_MAX_QUEUE_CNT - 1);
			ReadQCount_Minor1++;

			for(i=0; i<_num_ch; i++)
			{
				if((mask >> i) & 0x1)
				{
					decoder->old_val_std[i] = decoder->cur_val_std[i];
						decoder->old_type_camera[i] = decoder->cur_type_camera[i];
						decoder->old_fps[i] = decoder->cur_fps[i];

					type_curr[i] = decoder->cur_val_std[i];
				}
			}

			wake_up_interruptible(&Decoder_WaitQueue_Read_Minor1);
		}
	}

	if(arg) {
		status = decoder_get_status_motion();
		dprintk(1, "[DRV][Decoder] Motion Status 0x%x\n", status);

		for (i =0; i < _num_ch; i++) {
			if (status & (1 << i) && decoder_is_motion_on(i))
			{
				if (decoder->cur_state_motion & (1 << i))
					decoder->debounce_motion[i] = 0;
				else
					decoder->debounce_motion[i]++;
			}
			else
			{
				if (decoder->cur_state_motion & (1 << i))
					decoder->debounce_motion[i]++;
				else
					decoder->debounce_motion[i] = 0;
			}

			if (decoder->debounce_motion[i] >= _decoder_debounce_motion) {
				event++;
				decoder->cur_state_motion ^= (1 << i);
				decoder->debounce_motion[i] = 0;
			}
		}

		if(event)
		{
			decoder->event_motion = decoder->cur_state_motion ^ decoder->old_state_motion;
			decoder->old_state_motion = decoder->cur_state_motion;

			if (ReadQCount_Minor2 < DECODER_MAX_QUEUE_CNT) {
				ReadQ_Minor2[ReadQHead_Minor2] = (decoder->cur_state_motion & 0x0000ffff) |
								   ((decoder->event_motion << 16) & 0xffff0000);
				dprintk(1, "[DRV][Decoder] Motion State = %08X\n", ReadQ_Minor2[ReadQHead_Minor2]);

				ReadQHead_Minor2 = (ReadQHead_Minor2 + 1) & (DECODER_MAX_QUEUE_CNT - 1);
				ReadQCount_Minor2++;

				wake_up_interruptible(&Decoder_WaitQueue_Read_Minor2);
			}
		}
	}
}

static ssize_t
decoder_read_minor0(struct file *filp, char *buf, size_t count, loff_t *f_pos)
{
	int realmax=0, loop=0, retstate=0;

	if ((!ReadQCount_Minor0) && (filp->f_flags & O_NONBLOCK))
		return -EAGAIN;

	retstate = wait_event_interruptible(Decoder_WaitQueue_Read_Minor0, ReadQCount_Minor0);

	if (retstate) return retstate;

	realmax = 0;

	if (ReadQCount_Minor0) {
		if(ReadQCount_Minor0 <= count)
			realmax = ReadQCount_Minor0;
		else
			realmax = count;

		for (loop = 0; loop < realmax; loop++) {
			put_user(ReadQ_Minor0[ReadQTail_Minor0], (u_int *)buf + loop);
			ReadQTail_Minor0 = (ReadQTail_Minor0 + 1) & (DECODER_MAX_QUEUE_CNT - 1);
			ReadQCount_Minor0--;
		}
	}

	return realmax;
}

static ssize_t
decoder_read_minor1(struct file *filp, char *buf, size_t count, loff_t *f_pos)
{
	int realmax=0, loop=0, retstate=0;

	if ((!ReadQCount_Minor1) && (filp->f_flags & O_NONBLOCK))
		return -EAGAIN;

	retstate = wait_event_interruptible(Decoder_WaitQueue_Read_Minor1, ReadQCount_Minor1);

	if (retstate) return retstate;

	realmax = 0;

	if (ReadQCount_Minor1) {
		if(ReadQCount_Minor1 <= count)
			realmax = ReadQCount_Minor1;
		else
			realmax = count;

		for (loop = 0; loop < realmax; loop++) {
			put_user(ReadQ_Minor1[ReadQTail_Minor1][0], (u_int *)buf + loop);
			put_user(ReadQ_Minor1[ReadQTail_Minor1][1], (u_int *)(buf + 4) + loop);
			put_user(ReadQ_Minor1[ReadQTail_Minor1][2], (u_int *)(buf + 8) + loop);
			put_user(ReadQ_Minor1[ReadQTail_Minor1][3], (u_int *)(buf + 12) + loop);
			put_user(ReadQ_Minor1[ReadQTail_Minor1][4], (u_int *)(buf + 16) + loop);

			put_user(ReadQ_Minor1[ReadQTail_Minor1][5], (u_int *)(buf + 20) + loop);
			put_user(ReadQ_Minor1[ReadQTail_Minor1][6], (u_int *)(buf + 24) + loop);
			put_user(ReadQ_Minor1[ReadQTail_Minor1][7], (u_int *)(buf + 28) + loop);
			put_user(ReadQ_Minor1[ReadQTail_Minor1][8], (u_int *)(buf + 32) + loop);

			put_user(ReadQ_Minor1[ReadQTail_Minor1][9], (u_int *)(buf + 36) + loop);
			put_user(ReadQ_Minor1[ReadQTail_Minor1][10], (u_int *)(buf + 40) + loop);
			put_user(ReadQ_Minor1[ReadQTail_Minor1][11], (u_int *)(buf + 44) + loop);
			put_user(ReadQ_Minor1[ReadQTail_Minor1][12], (u_int *)(buf + 48) + loop);

			ReadQTail_Minor1 = (ReadQTail_Minor1 + 1) & (DECODER_MAX_QUEUE_CNT - 1);
			ReadQCount_Minor1--;
		}
	}

	return realmax;
}

static ssize_t
decoder_read_minor2(struct file *filp, char *buf, size_t count, loff_t *f_pos)
{
	int realmax=0, loop=0, retstate=0;

	if ((!ReadQCount_Minor2) && (filp->f_flags & O_NONBLOCK))
		return -EAGAIN;

	retstate = wait_event_interruptible(Decoder_WaitQueue_Read_Minor2, ReadQCount_Minor2);

	if (retstate) return retstate;

	realmax = 0;

	if (ReadQCount_Minor2) {
		if(ReadQCount_Minor2 <= count)
			realmax = ReadQCount_Minor2;
		else
			realmax = count;

		for (loop = 0; loop < realmax; loop++) {
			put_user(ReadQ_Minor2[ReadQTail_Minor2], (u_int *)buf + loop);
			ReadQTail_Minor2 = (ReadQTail_Minor2 + 1) & (DECODER_MAX_QUEUE_CNT - 1);
			ReadQCount_Minor2--;
		}
	}

	return realmax;
}

static u_int decoder_poll_minor0(struct file *file, poll_table *wait)
{
	u_int mask=0;

	poll_wait(file, &Decoder_WaitQueue_Read_Minor0, wait);

	if (ReadQCount_Minor0) mask |= POLLIN | POLLRDNORM;

	return mask;
}

static unsigned int decoder_poll_minor1(struct file *file, poll_table *wait)
{
	unsigned int mask = 0;

	poll_wait(file, &Decoder_WaitQueue_Read_Minor1, wait);

	if (ReadQCount_Minor1) mask |= POLLIN | POLLRDNORM;

	return mask;
}

static unsigned int decoder_poll_minor2(struct file *file, poll_table *wait)
{
	unsigned int mask = 0;

	poll_wait(file, &Decoder_WaitQueue_Read_Minor2, wait);

	if (ReadQCount_Minor2) mask |= POLLIN | POLLRDNORM;

	return mask;
}

static struct file_operations decoder_fops = {
	.owner              = THIS_MODULE,
	.open               = decoder_open,
};

static struct file_operations decoder_fops_minor0 = {
	.owner              = THIS_MODULE,
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
	.ioctl     = decoder_ioctl,
#else
	.unlocked_ioctl     = decoder_ioctl,
#endif
	.open               = decoder_open_minor0,
	.read               = decoder_read_minor0,
	.poll               = decoder_poll_minor0,
	.release            = decoder_close_minor0,
};

static struct file_operations decoder_fops_minor1 = {
	.owner              = THIS_MODULE,
	.unlocked_ioctl     = decoder_ioctl,
	.open               = decoder_open_minor1,
	.read               = decoder_read_minor1,
	.poll               = decoder_poll_minor1,
	.release            = decoder_close_minor1,
};

static struct file_operations decoder_fops_minor2 = {
	.owner              = THIS_MODULE,
	.unlocked_ioctl     = decoder_ioctl,
	.open               = decoder_open_minor2,
	.read               = decoder_read_minor2,
	.poll               = decoder_poll_minor2,
	.release            = decoder_close_minor2,
};

int decoder_open(struct inode * inode, struct file *filp)
{
	switch ( MINOR(inode->i_rdev) )
	{
		case 0 : filp->f_op = &decoder_fops_minor0;		// vloss
			dprintk(1, "[DRV][Decoder][Decoder_Open] Vloss\n");
		break;
		case 1 : filp->f_op = &decoder_fops_minor1;		// video type
			dprintk(1, "[DRV][Decoder][Decoder MINOR1 Open] Video Type\n");
		break;
		case 2 : filp->f_op = &decoder_fops_minor2;		// Motion
			dprintk(0, "[DRV][Decoder][Decoder Minor2 Open] Motion\n");
		#if 0
			case 2 : filp->f_op = &decoder_fops_minor3;		// Tamper
				dprintk(0, "[Decoder Minor2 Open] Motion\n");
		#endif
		break;
	}

	if ( filp->f_op && filp->f_op->open )
	{
		return filp->f_op->open(inode, filp);
	}

	return 0;
}

int decoder_open_minor0(struct inode * inode, struct file * flip)
{
	return 0;
}

int decoder_open_minor1(struct inode * inode, struct file * flip)
{
	return 0;
}

int decoder_open_minor2(struct inode * inode, struct file * flip)
{
	return 0;
}

int decoder_close(struct inode * inode, struct file * flip)
{
	return 0;
}

int decoder_close_minor0(struct inode * inode, struct file * flip)
{
	return 0;
}

int decoder_close_minor1(struct inode * inode, struct file * flip)
{
	return 0;
}

int decoder_close_minor2(struct inode * inode, struct file * flip)
{
	return 0;
}

#if 0
static struct miscdevice decoder_dev = {
	.minor      = MISC_DYNAMIC_MINOR,
	.name       = "decoder",
	.fops       = &decoder_fops,
};
#endif

#if defined(I2C_PERFORMANCE_TEST)
struct timer_list timer_test;
static void decoder_register_kerneltimer_for_test(ulong interval)
{
	unsigned long data=0;

	init_timer(&timer_test);
	timer_test.expires  = get_jiffies_64() + DECODER_POLLING_INTERVAL(interval);
	timer_test.data     = data;
	timer_test.function = decoder_timer_handler_for_test;
	add_timer(&timer_test);
}

static void decoder_timer_handler_for_test(ulong arg)
{
	struct timeval  gettv;

	do_gettimeofday(&gettv);

	printk("%ld %ld rtc_rd %lld rtc_wr %lld nvp_rd %lld nvp_wr %lld tp_rd %lld tp_wr %lld\n", 
		gettv.tv_sec, gettv.tv_usec, i2c_check_cnt(0), i2c_check_cnt(1), i2c_check_cnt(2),
		i2c_check_cnt(3), i2c_check_cnt(4), i2c_check_cnt(5));

	decoder_register_kerneltimer_for_test(5);
}
#endif

static int __init decoder_init(void)
{
	struct device *class_dev;
	struct device *class_dev1;
	struct device *class_dev2;
	int itx_ch=0;
	
	dprintk(0, "[DRV][Decoder] Driver Load]\n");
	dprintk(0, "[DRV][Decoder] %s\n", version.rcsversion);
	dprintk(0, "[DRV][Decoder] %s\n", version.rcstime);

	memset(&_hw_info, 0x0, sizeof(ITX_HW_INFO));
	itx_get_hw_info(&_hw_info);

	itx_ch=itx_check_active_ch();
	if(itx_ch == 16)
		_num_ch = 16;
	else if(itx_ch == 8)
		_num_ch = 8;
	else if(itx_ch == 4)
		_num_ch = 4;
	else
	{
		printk("[DRV][Decoder] invalid num_ch=[%dd] defualt to 16ch\n", itx_ch);
		_num_ch = 16;
	}

	if(alloc_chrdev_region(&_dev_number, 0, 1, DECODER_DEV_NAME) < 0)
	{
		printk(KERN_DEBUG "[DRV][Decoder] Can't register device\n");
		return -1;
	}
	else
		dprintk(1, "[DRV][Decoder] MAJOR[%d] MINOR[%d]\n", MAJOR(_dev_number), MINOR(_dev_number));

	decoder_class = class_create(THIS_MODULE, DECODER_DEV_NAME);

	cdev_init(&decoder_cdev, &decoder_fops);
	decoder_cdev.owner = THIS_MODULE;

	if(cdev_add(&decoder_cdev, _dev_number, 1))
	{
		dprintk(0, "[DRV][Decoder] cdev add fail!\n");
		return -1;
	}
	class_dev = device_create(decoder_class, NULL, _dev_number, NULL, DECODER_DEV_NAME);
	if(IS_ERR(class_dev))
	{
		cdev_del(&decoder_cdev);
		dprintk(0, "[DRV][Decoder] class_dev fail!\n");
		return -1;
	}

	/** Minor1 Video Type **/
	_dev_number_minor1=MKDEV(MAJOR(_dev_number), 1);
	if(register_chrdev_region(_dev_number_minor1, 1, DECODER_DEV_NAME_MINOR1) < 0)
	{
		printk(KERN_DEBUG "[DRV][Decoder] Can't register device\n");
		return -1;
	}
	else
		dprintk(1, "[DRV][Decoder] MAJOR[%d] MINOR[%d]\n", MAJOR(_dev_number_minor1), MINOR(_dev_number_minor1));

	decoder_class_minor1 = class_create(THIS_MODULE, DECODER_DEV_NAME_MINOR1);
	cdev_init(&decoder_cdev_minor1, &decoder_fops);
	decoder_cdev_minor1.owner = THIS_MODULE;
	if(cdev_add(&decoder_cdev_minor1, _dev_number_minor1, 1))
	{
		dprintk(0, "[DRV][Decoder] Monor0 cdev add fail!\n");
		return -1;
	}
	class_dev1 = device_create(decoder_class_minor1, NULL, _dev_number_minor1, NULL, DECODER_DEV_NAME_MINOR1);
	if(IS_ERR(class_dev1))
	{
		cdev_del(&decoder_cdev_minor1);
		dprintk(0, "[DRV][Decoder] Monor1 class_dev1 fail!\n");
		return -1;
	}

	/** Minor2 MOTION **/
	_dev_number_minor2=MKDEV(MAJOR(_dev_number), 2);
	if(register_chrdev_region(_dev_number_minor2, 1, DECODER_DEV_NAME_MINOR2) < 0)
	{
		printk(KERN_DEBUG "[DRV][Decoder] Can't register device\n");
		return -1;
	}
	else
		dprintk(1, "[DRV][Decoder] MAJOR[%d] MINOR[%d]\n", MAJOR(_dev_number_minor2), MINOR(_dev_number_minor2));

	decoder_class_minor2 = class_create(THIS_MODULE, DECODER_DEV_NAME_MINOR2);
	cdev_init(&decoder_cdev_minor2, &decoder_fops);
	decoder_cdev_minor2.owner = THIS_MODULE;
	if(cdev_add(&decoder_cdev_minor2, _dev_number_minor2, 1))
	{
		dprintk(0, "[DRV][Decoder] Monor2 cdev add fail!\n");
		return -1;
	}
	class_dev2 = device_create(decoder_class_minor2, NULL, _dev_number_minor2, NULL, DECODER_DEV_NAME_MINOR2);
	if(IS_ERR(class_dev2))
	{
		cdev_del(&decoder_cdev_minor2);
		dprintk(0, "[DRV][Decoder] Monor2 class_dev2 fail!\n");
		return -1;
	}

	dprintk(1, "[DRV][Decoder] Device allocation Complete.\n");

	sema_init(&sem_video_type, 1);

	_decoder_st.work_queue=create_workqueue("decoder_q");
	if(_decoder_st.work_queue == NULL)
	{
		printk("[DRV][Decoder] WorkQ Create Fail!!\n");
		goto drv_decoder_load_fail;
	}

	INIT_WORK(&_decoder_st.decoder_bh ,(void *)decoder_workq_bh);

	_decoder_debounce_vloss=2;
	_decoder_debounce_sigtype=2;
	_decoder_debounce_motion=2;

	_decoder_polling_interval=10;

	decoder_register_kerneltimer(&_decoder_st, _decoder_polling_interval);
	#if defined(I2C_PERFORMANCE_TEST)
		decoder_register_kerneltimer_for_test(5);
	#endif

	_decoder_is_init=1;

	dprintk(0, "[DRV][Decoder] Driver Load OK\n");

	return 0;

drv_decoder_load_fail:
	dprintk(0, "[DRV][Decoder] Driver Load Fai]\n");
	return -1;
}


static void __exit decoder_exit(void)
{
	del_timer(&_decoder_st.timer);

	unregister_chrdev_region(_dev_number, 1);
	device_destroy(decoder_class, _dev_number);
	class_destroy(decoder_class);

	unregister_chrdev_region(_dev_number_minor1, 1);
	device_destroy(decoder_class_minor1, _dev_number_minor1);
	class_destroy(decoder_class_minor1);

	unregister_chrdev_region(_dev_number_minor2, 1);
	device_destroy(decoder_class_minor2, _dev_number_minor2);
	class_destroy(decoder_class_minor2);

	printk("[DRV][Decoder] driver remove finish..\n");
}

module_init(decoder_init);
module_exit(decoder_exit);

