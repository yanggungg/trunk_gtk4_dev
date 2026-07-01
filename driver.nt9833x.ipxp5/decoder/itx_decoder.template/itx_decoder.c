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
#include <asm/io.h>

#include <linux/vermagic.h>
#include <linux/version.h>

#include <linux/cdev.h>
#include <linux/platform_device.h>

#include "itx_decoder.h"

#define CONFIG_DECODER_NVP191X
#define CONFIG_VIDEO_TP2802

// by pakkhman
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

MODULE_DESCRIPTION("itx decoder driver");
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

static u_int ReadQ_Minor1[DECODER_MAX_QUEUE_CNT][5];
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
#if defined(CONFIG_DECODER_NVP191X)
	static u_int _mask_vloss_sd=0;
#endif
#if defined(CONFIG_VIDEO_TP2802)
	static u_int _mask_vloss_hd=0;
#endif
struct decoder_video_type _video_type;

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
	char debounce_sigtype[DECODER_CHANNEL_NR];


	u_int cur_state_motion;
	u_int old_state_motion;
	u_int event_motion;
	char debounce_motion[DECODER_CHANNEL_NR];
};

u_char _curr_val_std[DECODER_CHANNEL_NR];
struct decoder_st _decoder_st;

static int _decoder_polling_interval=0;
static u_int _decoder_debounce_vloss=0;
static u_int _decoder_debounce_sigtype=0;
static u_int _decoder_debounce_motion=0;
static int _decoder_vloss_onoff_bitfield=0;

static u_int decoder_get_status_vloss(void);
static u_int decoder_get_status_format(int ch);
static int decoder_is_motion_on(int ch);
static u_int decoder_get_status_motion(void);
static void decoder_motion_rd_cell(struct decoder_motion_data *mdata);
static void decoder_set_motion(struct drcoder_conf_md *conf_md);
static int decoder_is_vloss_on(int ch);

static int _motion_onoff_bitfield=0;
static int _num_ch=0;

#if defined(CONFIG_VIDEO_CX25930)
	static int decoder_cx25930_raster_cntl(int ch, int is_enable);
#endif

static void decoder_register_kerneltimer(struct decoder_st *decoder_st, ulong interval);
static void decoder_timer_handler(ulong arg);
static void decoder_workq_bh(struct work_struct * arg);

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
extern void envparam_get_val(char *env, char *val);
#if defined(CONFIG_VIDEO_CX25930)
	extern int cx25930_get_status_vloss_hd(int chip, int ch);
	extern void cx25930_get_status_format_hd(int chip, int ch, int *format);
	extern int cx25930_watchdog_cntl_raster(int chip_num, int ch_num, int is_enable);
#endif

#if defined(CONFIG_DECODER_NVP191X)
	extern u_int nvp191x_get_status_vloss(void);
	extern int nvp191x_is_vloss_on(int ch);
	extern void nvp191x_cntl_audio(int ch);
	extern int nvp191x_is_init(void);
	extern u_int nvp191x_get_status_motion(void);
	extern int nvp_191x_get_md_block(int ch, u_char *data);
#endif

#if defined(CONFIG_VIDEO_TP2802)
	extern int tp2802_is_init(void);
	extern u_int tp2802_get_status_vloss(void);
	extern u_int tp2802_get_video_format(int chip, int ch);
#endif

/**
 * Function Start
 **/
int decoder_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	int err=0, size=0;
	#if 0
		unsigned int __user *argp = (unsigned int __user *)arg;
	#endif

	dprintk(1, "%s called\n", __PRETTY_FUNCTION__);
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
			dprintk(0, KERN_INFO "%s onoff_bitfield -> 0x%x\n", "DECODER_SET_VL_ONOFF IOCTL", _decoder_vloss_onoff_bitfield);
		}
		break;
		case _IOC_NR(DECODER_GET_VIDEOLOSS):
		{
			u_int status=0;
	
			if(copy_to_user((void *)arg, (const void *)&_mask_vloss, sizeof(status)))
				return -EFAULT;

			dprintk(1, KERN_INFO "%s 0x%x\n", "DECODER_GET_VIDEOLOSS IOCTL", status);
		}
		break;
		case _IOC_NR(DECODER_GET_SIGTYPE):
		{
			struct decoder_video_type info;
			#if 0	
				int data=0, i=0;

				down(&sem_video_type);	
				for (i =0; i < _num_ch; i++)
				{
					data=decoder_get_status_format(i);
					info.type[i] = (u_char)(data & 0xff);
					#if 0
						printk("* kernel CH%d data 0x%02x\n", i, info.type[i]);
					#endif
				}
				up(&sem_video_type);
			#endif

			if(copy_to_user((void *)arg, (const void *)&info, sizeof(struct decoder_video_type)))
				return -EFAULT;
		}
		break;
		case _IOC_NR(DECODER_SET_DAC_PLAYBACK):
		{
			#if defined(CONFIG_DECODER_NVP191X)
				nvp191x_cntl_audio(0xFF);
			#endif
		}
		break;
		case _IOC_NR(DECODER_SET_DAC_CH):
		{
			int ch=0;

			if(copy_from_user((void *)&ch, (void *)arg, sizeof(ch)))
				return -EFAULT;
			
			#if defined(CONFIG_DECODER_NVP191X)
				nvp191x_cntl_audio(ch);
			#endif
		}
		break;
#if 0
		case _IOC_NR(DECODER_GET_CAMERA_SIGNAL_STATUS):
		{
			dprintk(1, "** DRV MSG ** DECODER_GET_CAMERA_SIGNAL_STATUS Ioctl Called\n");

			if(copy_to_user((void *)arg, (const void *)&_decoder_status_signal, (ulong)size))
				return -EFAULT;
		}
		break;
		case _IOC_NR(DECODER_SET_DEBOUNCE_SIGNAL):
		{
			u_int debounce=0;

			dprintk(1, "** DRV MSG ** DECODER_SET_DEBOUNCE_SIGNAL Ioctl Called\n");
			if(copy_from_user((void *)&debounce, (void *)arg, size))
				return -EFAULT;

			_decoder_debounce_sigtype=debounce;
			dprintk(1, "debounce[%d] Decoder Debounce[%d]\n", debounce, _decoder_debounce_sigtype);
		}
		break;
#endif
		case _IOC_NR(DECODER_SET_MD):
		{
			struct drcoder_conf_md conf_md;

			dprintk(1, "DECODER_SET_MD IOCTL");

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
			dprintk(1, "DECODER_SET_MOTION_ONOFF onoff_bitfield -> 0x%x\n", _motion_onoff_bitfield);
		}
		break;
		case _IOC_NR(DECODER_GET_MOTION_CELL):
		{
			struct decoder_motion_data mdata;

			memset(&mdata, 0x0, sizeof(struct decoder_motion_data));

			dprintk(1, "** DRV MSG ** DECODER_GET_MOTION_CELL Ioctl Called\n");

			if(copy_from_user((void *)&mdata, (void *)arg, size))
				return -EFAULT;

			decoder_motion_rd_cell(&mdata);

			if(copy_to_user((void *)arg, (const void *)&mdata, (ulong)size))
				return -EFAULT;
		}
		break;
		case _IOC_NR(DECODER_CNTL_RASTER):
		{
			struct drcoder_raster_cntl info;

			if(copy_from_user((void *)&info, (void *)arg, sizeof(struct drcoder_raster_cntl)))
				return -EFAULT;

			#if defined(CONFIG_VIDEO_CX25930)
				decoder_cx25930_raster_cntl(info.ch, info.is_enable);
			#endif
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

/**
	VideoLoss
**/
static u_int decoder_get_status_vloss(void)
{
	#if defined(CONFIG_DECODER_NVP191X)
		u_int status_sd=0;
	#endif
	#if defined(CONFIG_VIDEO_TP2802)
		u_int status_hd=0;
	#endif
	u_int status=0;

	// SD VideoLoss
	#if defined(CONFIG_DECODER_NVP191X)
		status_sd=nvp191x_get_status_vloss();
	#endif
	#if defined(CONFIG_VIDEO_TP2802)
		status_hd=tp2802_get_status_vloss();
	#endif

	status = (status_sd & status_hd);
	dprintk(1, "%s status 0x%08x sd 0x%08x hd 0x%08x\n", __FUNCTION__, status, status_sd, status_hd);

	#if defined(CONFIG_DECODER_NVP191X)
		_mask_vloss_sd = status_sd;		// For Video Type Masking
	#endif
	
	#if defined(CONFIG_VIDEO_TP2802)
		_mask_vloss_hd = status_hd;		// For Video Type Masking
	#endif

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
static u_char decoder_format_convert_tbl[9] =
{
	DECODER_IN_TYPE_VAL_1280x720p60_TYPE1,	DECODER_IN_TYPE_VAL_1280x720p50, 
	DECODER_IN_TYPE_VAL_1920x1080p30_TYPE1,	DECODER_IN_TYPE_VAL_1920x1080p25,
	DECODER_IN_TYPE_VAL_1280x720p30_TYPE1,	DECODER_IN_TYPE_VAL_1280x720p25,
	DECODER_IN_TYPE_VAL_UNKNOWN,			DECODER_IN_TYPE_VAL_UNKNOWN, 
	DECODER_IN_TYPE_VAL_SD
};

static u_int decoder_get_status_format(int ch)
{
	int num_chip=0, num_ch=0, format=0, format_convert=0;

	if(ch < 4)
	{
		num_chip = 0;
		num_ch = ch;
	}
	else if((ch >= 4) && (ch < 8))
	{
		num_chip = 1;
		num_ch = (ch - 4);
	}
	else if((ch >= 8) && (ch < 12))
	{
		num_chip = 2;
		num_ch = (ch - 8);
	}
	else
	{
		num_chip = 3;
		num_ch = (ch - 12);
	}

	#if defined(CONFIG_VIDEO_CX25930)
		cx25930_get_status_format_hd(num_chip, num_ch, &format);
		
		dprintk(1, "Chip%d CH%d format[%d]\n", num_chip, num_ch, format);
	#elif defined(CONFIG_VIDEO_TP2802)
		format=(tp2802_get_video_format(num_chip, num_ch) & 0x07);
		if(format < 9)
			format_convert=decoder_format_convert_tbl[format];
		else
		{
			printk("%s You have some problem. Verify Code!!! format %d\n", __FUNCTION__, format);
			format_convert=decoder_format_convert_tbl[0];
		}

		#if defined(CONFIG_DECODER_NVP191X)
			if(((_mask_vloss_sd >> ch) & 0x1) != 1)	// SD Connect
				format=decoder_format_convert_tbl[8];		// Force SD Format
			else
			{
				format=format_convert;
				if(((_mask_vloss_hd >> ch) & 0x1) == 1)	// HD VideoLoss
					format=DECODER_IN_TYPE_VDLOSS;
			}
		#else	// Not Use In ANF4G
				format=format_convert;
		#endif

		dprintk(1, "%s Chip%d CH%d format %d -> %d\n", __FUNCTION__, num_chip, num_ch, format, format_convert);
	#endif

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
	#if defined(CONFIG_DECODER_NVP191X)
		u_int status_sd=0;
	#endif
	#if defined(CONFIG_VIDEO_TP2802)
		u_int status_hd=0;
	#endif
	u_int status=0;

	// SD Motion
	#if defined(CONFIG_DECODER_NVP191X)
		status_sd=nvp191x_get_status_motion();
	#endif

	// HD Motion
	#if defined(CONFIG_VIDEO_TP2802)
		#if 0
			status_hd=tp2802_get_status_motion();
		#endif
	#endif

	#if 0
		status = (status_sd & status_hd);
	#else
		status = status_sd;
	#endif

	dprintk(1, "status 0x%08x sd 0x%08x hd 0x%08x\n", status, status_sd, status_hd);

	return status;
}

static void decoder_motion_rd_cell(struct decoder_motion_data *mdata)
{
	struct timeval val;
	int ch=0;

	ch=mdata->ch;

	do_gettimeofday(&val);
	mdata->timestamp = val.tv_sec;
	mdata->timestampl = val.tv_usec / 1000 / 5;

	#if defined(CONFIG_DECODER_NVP191X)
		nvp_191x_get_md_block(ch, mdata->mraw);
	#endif

}

static void decoder_set_motion(struct drcoder_conf_md *conf_md)
{

	return ;
}

#if defined(CONFIG_VIDEO_CX25930)
static int decoder_cx25930_raster_cntl(int ch, int is_enable)
{
	int num_chip=0, num_ch=0;

	if(ch < 4)
	{
		num_chip=0;
		num_ch=ch;
	}
	else if((ch < 4) && (ch <8))
	{
		num_chip=1;
		num_ch=(ch - 4);
	}
	else if((ch < 8) && (ch <12))
	{
		num_chip=2;
		num_ch=(ch - 8);
	}
	else
	{
		num_chip=3;
		num_ch=(ch - 12);
	}
	#if 0
		printk("%s line%d %d %d\n", __FUNCTION__, __LINE__, num_chip, num_ch);
	#endif
	cx25930_watchdog_cntl_raster(num_chip, num_ch, is_enable);
}
#endif

/* ----------------------------------------------------------------------- */
static void decoder_register_kerneltimer(struct decoder_st *decoder_st, ulong interval)
{
	init_timer(&decoder_st->timer);
	decoder_st->timer.expires  = get_jiffies_64() + DECODER_POLLING_INTERVAL(interval);
	decoder_st->timer.data     = (ulong)decoder_st;
	decoder_st->timer.function = decoder_timer_handler;
	add_timer(&decoder_st->timer);
}

static void decoder_timer_handler(ulong arg)
{
	/* here registerring workqueue */
	struct decoder_st *decoder_st=(struct decoder_st *)arg;

	queue_work(decoder_st->work_queue, &decoder_st->decoder_bh);

	decoder_register_kerneltimer(decoder_st, _decoder_polling_interval);
}

static void decoder_workq_bh(struct work_struct * arg)
{
	struct decoder_st *decoder = container_of(arg, struct decoder_st, decoder_bh);
	u_int status=0;
	int i=0, event = 0;

	#if 0
		if(!_decoder_is_init)
			return;
	#endif
	#if 0
		if(!nvp191x_is_init() && !tp2802_is_init())
			return;
	#endif

	{
		struct decoder_motion_data mdata;

		mdata.ch=0;
		decoder_motion_rd_cell(&mdata);
	}
	if (arg) {
		status = decoder_get_status_vloss();
		dprintk(1, "Video Loss Status 0x%x\n", status);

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
				dprintk(1, "Vloss State = %08X\n", ReadQ_Minor0[ReadQHead_Minor0]);

				ReadQHead_Minor0 = (ReadQHead_Minor0 + 1) & (DECODER_MAX_QUEUE_CNT - 1);
				ReadQCount_Minor0++;

				wake_up_interruptible(&Decoder_WaitQueue_Read_Minor0);
			}
		}
	}

	// Signal Type
	if(arg) {
		int data=0;
		u_int mask=0;
		
		event=0;
		down(&sem_video_type);
		for (i =0; i < _num_ch; i++)
		{
			data=decoder_get_status_format(i);

			decoder->cur_val_std[i] = (u_char)(data & 0xff);

			if(decoder->old_val_std[i] != decoder->cur_val_std[i])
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
				_curr_val_std[i] = decoder->cur_val_std[i];
				_video_type.type[i] = decoder->cur_val_std[i];
			}
			_video_type.status=(mask & 0x0000ffff);
			
			ReadQ_Minor1[ReadQHead_Minor1][0] = (mask & 0x0000ffff);
			// Init!!
			ReadQ_Minor1[ReadQHead_Minor1][1] = 0;
			ReadQ_Minor1[ReadQHead_Minor1][2] = 0;
			ReadQ_Minor1[ReadQHead_Minor1][3] = 0;
			ReadQ_Minor1[ReadQHead_Minor1][4] = 0;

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

				if(index != index_prev)
					cnt=0;

				ReadQ_Minor1[ReadQHead_Minor1][index] |= (decoder->cur_val_std[i] << (cnt++ * 8));
				index_prev=index;
			}

			dprintk(1, "** DRV MSG ** ReadQ_0 STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][0]);
			dprintk(1, "** DRV MSG ** ReadQ_1 STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][1]);
			dprintk(1, "** DRV MSG ** ReadQ_2 STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][2]);
			dprintk(1, "** DRV MSG ** ReadQ_3 STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][3]);
			dprintk(1, "** DRV MSG ** ReadQ_4 STD[0x%08x]\n",  ReadQ_Minor1[ReadQHead_Minor1][4]);

			ReadQHead_Minor1 = (ReadQHead_Minor1 + 1) & (DECODER_MAX_QUEUE_CNT - 1);
			ReadQCount_Minor1++;

			for(i=0; i<_num_ch; i++)
				decoder->old_val_std[i] = decoder->cur_val_std[i];

			wake_up_interruptible(&Decoder_WaitQueue_Read_Minor1);
		}
	}

	if(arg) {
		status = decoder_get_status_motion();
		dprintk(1, "Motion Status 0x%x\n", status);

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
				dprintk(1, "Motion State = %08X\n", ReadQ_Minor2[ReadQHead_Minor2]);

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
	.unlocked_ioctl     = decoder_ioctl,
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
			dprintk(1, "[Decoder_Open] Vloss\n");
		break;
		case 1 : filp->f_op = &decoder_fops_minor1;		// video type
			dprintk(1, "[Decoder MINOR1 Open] Video Type\n");
		break;
		case 2 : filp->f_op = &decoder_fops_minor2;		// Motion
			dprintk(0, "[Decoder Minor2 Open] Motion\n");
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

static int __init decoder_init(void)
{
	struct device *class_dev;
	struct device *class_dev1;
	struct device *class_dev2;
	char val_env[32]={0, };
	
	dprintk(0, "[Decoder Driver Load]\n");
	dprintk(0, "[%s]\n", version.rcsversion);
	dprintk(0, "[%s]\n", version.rcstime);

	envparam_get_val("num_ch=", val_env);
	printk("Machine num_ch=[%s]\n", val_env);
	if(strncmp(val_env, "16", 2) == 0)
		_num_ch = 16;
	else if(strncmp(val_env, "8", 1) == 0)
		_num_ch = 8;
	else if(strncmp(val_env, "4", 1) == 0)
		_num_ch = 4;
	else
	{
		printk("invalid num_ch=[%s] defualt to 4\n", val_env);
		_num_ch = 16;
	}

	if(alloc_chrdev_region(&_dev_number, 0, 1, DECODER_DEV_NAME) < 0)
	{
		printk(KERN_DEBUG "Can't register device\n");
		return -1;
	}
	else
		dprintk(1, "MAJOR[%d] MINOR[%d]\n", MAJOR(_dev_number), MINOR(_dev_number));

	decoder_class = class_create(THIS_MODULE, DECODER_DEV_NAME);

	cdev_init(&decoder_cdev, &decoder_fops);
	decoder_cdev.owner = THIS_MODULE;

	if(cdev_add(&decoder_cdev, _dev_number, 1))
	{
		dprintk(0, "[Decoder cdev add fail!]\n");
		return -1;
	}
	class_dev = device_create(decoder_class, NULL, _dev_number, NULL, DECODER_DEV_NAME);
	if(IS_ERR(class_dev))
	{
		cdev_del(&decoder_cdev);
		dprintk(0, "[Decoder class_dev fail!]\n");
		return -1;
	}

	/** Minor1 Video Type **/
	_dev_number_minor1=MKDEV(MAJOR(_dev_number), 1);
	if(register_chrdev_region(_dev_number_minor1, 1, DECODER_DEV_NAME_MINOR1) < 0)
	{
		printk(KERN_DEBUG "Can't register device\n");
		return -1;
	}
	else
		dprintk(1, "MAJOR[%d] MINOR[%d]\n", MAJOR(_dev_number_minor1), MINOR(_dev_number_minor1));

	decoder_class_minor1 = class_create(THIS_MODULE, DECODER_DEV_NAME_MINOR1);
	cdev_init(&decoder_cdev_minor1, &decoder_fops);
	decoder_cdev_minor1.owner = THIS_MODULE;
	if(cdev_add(&decoder_cdev_minor1, _dev_number_minor1, 1))
	{
		dprintk(0, "[Decoder Monor0 cdev add fail!]\n");
		return -1;
	}
	class_dev1 = device_create(decoder_class_minor1, NULL, _dev_number_minor1, NULL, DECODER_DEV_NAME_MINOR1);
	if(IS_ERR(class_dev1))
	{
		cdev_del(&decoder_cdev_minor1);
		dprintk(0, "[Decoder Monor1 class_dev1 fail!]\n");
		return -1;
	}

	/** Minor2 MOTION **/
	_dev_number_minor2=MKDEV(MAJOR(_dev_number), 2);
	if(register_chrdev_region(_dev_number_minor2, 1, DECODER_DEV_NAME_MINOR2) < 0)
	{
		printk(KERN_DEBUG "Can't register device\n");
		return -1;
	}
	else
		dprintk(1, "MAJOR[%d] MINOR[%d]\n", MAJOR(_dev_number_minor2), MINOR(_dev_number_minor2));

	decoder_class_minor2 = class_create(THIS_MODULE, DECODER_DEV_NAME_MINOR2);
	cdev_init(&decoder_cdev_minor2, &decoder_fops);
	decoder_cdev_minor2.owner = THIS_MODULE;
	if(cdev_add(&decoder_cdev_minor2, _dev_number_minor2, 1))
	{
		dprintk(0, "[Decoder Monor2 cdev add fail!]\n");
		return -1;
	}
	class_dev2 = device_create(decoder_class_minor2, NULL, _dev_number_minor2, NULL, DECODER_DEV_NAME_MINOR2);
	if(IS_ERR(class_dev2))
	{
		cdev_del(&decoder_cdev_minor2);
		dprintk(0, "[Decoder Monor2 class_dev2 fail!]\n");
		return -1;
	}

	dprintk(1, "Decoder Device allocation Complete.\n");

	sema_init(&sem_video_type, 1);

	_decoder_st.work_queue=create_workqueue("decoder_q");
	if(_decoder_st.work_queue == NULL)
	{
		printk("** DECODER WorkQ Create Fail!! **\n");
		goto drv_decoder_load_fail;
	}

	INIT_WORK(&_decoder_st.decoder_bh ,(void *)decoder_workq_bh);

	_decoder_debounce_vloss=2;
	_decoder_debounce_sigtype=2;
	_decoder_debounce_motion=2;

	_decoder_polling_interval=3;        // 300m/s

	decoder_register_kerneltimer(&_decoder_st, _decoder_polling_interval);

	_decoder_is_init=1;

	dprintk(0, "[Decoder Driver Load OK]\n");

	return 0;

drv_decoder_load_fail:
	dprintk(0, "[Decoder Driver Load Fail]\n");
	return -1;
}


static void __exit decoder_exit(void)
{
	unregister_chrdev_region(_dev_number, 1);
	device_destroy(decoder_class, _dev_number);
	class_destroy(decoder_class);

	unregister_chrdev_region(_dev_number_minor1, 1);
	device_destroy(decoder_class_minor1, _dev_number_minor1);
	class_destroy(decoder_class_minor1);

	unregister_chrdev_region(_dev_number_minor2, 1);
	device_destroy(decoder_class_minor2, _dev_number_minor2);
	class_destroy(decoder_class_minor2);

	printk("%s driver rmmod OK\n", __FUNCTION__);
}

module_init(decoder_init);
module_exit(decoder_exit);

