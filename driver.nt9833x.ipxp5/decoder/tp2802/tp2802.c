/*
 * tp2802.c
 */
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/fcntl.h>
#include <linux/mm.h>
#include <linux/miscdevice.h>
#include <linux/proc_fs.h>

#include <linux/fs.h>
#include <linux/slab.h>
#include <linux/init.h>
#include <asm/uaccess.h>
#include <asm/io.h>
#include <asm/system.h>
#include <linux/interrupt.h>
#include <linux/ioport.h>
#include <linux/string.h>
#include <linux/list.h>
#include <asm/delay.h>
#include <linux/timer.h>
#include <linux/delay.h>
#include <linux/poll.h>
#include <linux/kthread.h>
#include <linux/sched.h>

//#define TP2802_ENABLE_WATCHDOG_DEBUG
#define ENABLE_BSP_WORK

// Added by dhkwak
//#define USE_I2C_MODULE              // Otherwise miscdevice
#if defined(USE_I2C_MODULE)
	#include <linux/i2c.h>
	#include <linux/i2c-dev.h>
#else
	#include "../gpio_i2c_multi/gpio_i2c_multi.h"
#endif

#include "tp2802_def.h"
#include "tp2802.h"

static int _tp2802_is_drv_init=0;

#define MUXCTRL_BASE        0x200F0000
#define HW_REG(reg)         *((volatile unsigned int *)(reg))
#define MUXCTRL_REG(offset) IO_ADDRESS(MUXCTRL_BASE + (offset))


MODULE_AUTHOR("Jay Guillory <jayg@techpointinc.com>");
MODULE_DESCRIPTION("TechPoint TP2802 Linux Module");
MODULE_LICENSE("GPL");

#define TP2802C     0
#define TP2802D     1
#define TP2804      4

#if defined(ENABLE_BSP_WORK)
	static int mode = TP2802_1080P30;
	static int chips = 4;
#else
	static int chips = 1;
	static int mode = TP2802_720P30;
#endif
static int revision[MAX_CHIPS];
static int _chip_id[MAX_CHIPS];

#if defined(USE_I2C_MODULE)
    #define TP2802A_I2C_ADDR 	0x44
    #define TP2802B_I2C_ADDR 	0x45
    #define TP2802C_I2C_ADDR 	0x46
    #define TP2802D_I2C_ADDR 	0x47
#else
#define TP2802A_I2C_ADDR 	0x88
#define TP2802B_I2C_ADDR 	0x8A
#define TP2802C_I2C_ADDR 	0x8C
#define TP2802D_I2C_ADDR 	0x8E
#endif

unsigned char tp2802_i2c_addr[] = { TP2802A_I2C_ADDR,
									TP2802B_I2C_ADDR,
									TP2802C_I2C_ADDR,
									TP2802D_I2C_ADDR};


#define TP2802_I2C_ADDR(chip_id)    (tp2802_i2c_addr[chip_id])

typedef struct
{
    int				  count[CHANNELS_PER_CHIP];
    int				  locked[CHANNELS_PER_CHIP];
    int				  loss[CHANNELS_PER_CHIP];
    int				  mode[CHANNELS_PER_CHIP];
    int				  gain[CHANNELS_PER_CHIP];
     unsigned char addr;
} tp2802wd_info;

static tp2802wd_info watchdog_info[MAX_CHIPS];
volatile static unsigned int watchdog_state = 0;
struct task_struct *task_watchdog_deamon = NULL;

static DEFINE_SPINLOCK(watchdog_lock);
#define WATCHDOG_EXIT    0
#define WATCHDOG_RUNNING 1
#define WDT              1
int  TP2802_watchdog_init(void);
void TP2802_watchdog_exit(void);

/**
	Extern Function Definition
**/
extern void envparam_get_val(char *env, char *val);

#if defined(CONFIG_DECODER_NVP191X)
	extern u_int nvp191x_get_status_vloss_indirect(void);
#endif

#if defined(USE_I2C_MODULE)

#define I2C_NAME(x) (x)->name
static struct semaphore _decoder_sem;
static int _tp2802_i2c_id=0;
static struct i2c_client *_tp2802_client[MAX_CHIPS];

static inline int tp2802_read(struct i2c_client *client, u_char reg_addr, u_char *reg_data);
static inline int tp2802_write(struct i2c_client *client, u_char reg_addr, u_char reg_data);
#endif

/**
	Function
**/
int tp2802_is_init(void)
{
	return _tp2802_is_drv_init;
}
EXPORT_SYMBOL(tp2802_is_init);

/**
	VideoLoss
	1 is novid, 0 is on
**/
u_int tp2802_get_status_vloss(void)
{
	u_int status=0;
	char chip=0, ch=0;
	#if 0
		#if (WDT)
			for(chip=0; chip<4; chip++)
			{
				for(ch=0; ch<4; ch++)
					status = (!( watchdog_info[chip].loss[ch] << (ch + (chip * 4))));
			}
		#else
			for(chip=0; chip<4; chip++)
			{
				tp2802_set_reg_page(_tp2802_client[chip], i);
				status = gpio_tp2802_i2c_read(_tp2802_client[chip], 0x01);		// video loss
			}
		#endif
	#endif
	
	#if (WDT)
		for(chip=0; chip<4; chip++)
		{
			for(ch=0; ch<4; ch++)
			{
				#if 0
					if(watchdog_info[chip].loss[ch] == 0)	// locking
						status &= ~(1 << (ch + (chip * 4)));
					else	// video loss
						status |= (1 << (ch + (chip * 4)));
				#else
					if(watchdog_info[chip].locked[ch] == 1)	// locking
						status &= ~(1 << (ch + (chip * 4)));
					else	// video loss
						status |= (1 << (ch + (chip * 4)));
				#endif
			}
		}
	#else
		status=0xffff;
	#endif

	return status;
}
EXPORT_SYMBOL(tp2802_get_status_vloss);

int tp2802_get_video_format(int chip, int ch)
{
	#if (WDT)
		#if 0
			printk("%s line%d dev%d ch%d mode %d\n", __FUNCTION__, __LINE__, chip, ch, watchdog_info[chip].mode[ch]);
		#endif
		return watchdog_info[chip].mode[ch];
	#else
		#if 0
			// Not Working
			char chip=0, ch=0;

			cvstd = gpio_tp2802_i2c_read(wdi->addr, 0x03);
			cvstd &= 0x07;

			return cvstd;
		#endif
		return 7;
	#endif
}
EXPORT_SYMBOL(tp2802_get_video_format);

#if defined(USE_I2C_MODULE)
u_char gpio_tp2802_i2c_read(u_char chip_id, u_char reg_addr)
{
    struct i2c_client *client=NULL;
    int ret;
    u_char data=0;

	if(chip_id == TP2802A_I2C_ADDR)
		client = _tp2802_client[0];
	else if(chip_id == TP2802B_I2C_ADDR)
		client = _tp2802_client[1];
	else if(chip_id == TP2802C_I2C_ADDR)
		client = _tp2802_client[2];
	else
		client = _tp2802_client[3];

    if(client == NULL)
    {
        printk("tp2802 read error!! client is null\n");
        return 0;
    }

    ret = tp2802_read(client, reg_addr,&data);
    if(ret)
    {
        printk("tp2802 read error!!\n");
        return 0;
    }

    return data;
}


int gpio_tp2802_i2c_write(u_char chip_id, u_char reg_addr, u_char reg_data)
{
    struct i2c_client *client=NULL;

    #if 1
        if(chip_id == TP2802A_I2C_ADDR)
            client = _tp2802_client[0];
        else if(chip_id == TP2802B_I2C_ADDR)
            client = _tp2802_client[1];
        else if(chip_id == TP2802C_I2C_ADDR)
            client = _tp2802_client[2];
        else
            client = _tp2802_client[3];
    #else
        int i=0;

        for (i=0;i<chips;i++)
        {
            if(chip_id == (u_char)(_tp2802_client[i]->addr))
                client = _tp2802_client[i];
        }
    #endif

    if(client == NULL)
    {
        printk("tp2802 write error!! client is null\n");
        return -1;
    }

    tp2802_write(client, reg_addr, reg_data);

    return 0;
}
#endif

static void tp2802_write_table(unsigned char chip_addr,
		unsigned char addr, unsigned char *tbl_ptr, unsigned char tbl_cnt)
{
	unsigned char i = 0;

	for(i = 0; i < tbl_cnt; i ++)
	{
		gpio_tp2802_i2c_write(chip_addr, (addr + i), *(tbl_ptr + i));
	}
}


static void tp2802_read_table(unsigned char chip_addr,
						unsigned char addr, unsigned char reg_num)
{
	unsigned char i = 0, temp = 0;

	for(i = 0; i < reg_num; i++ )
	{
		temp = gpio_tp2802_i2c_read(chip_addr, addr + i);
		printk("reg 0x%02x=0x%02x,", addr + i, temp);
		if(((i + 1) % 4) == 0)
		{
			printk("\n");
		}
	}
}


int tp2802_open(struct inode * inode, struct file * file)
{
	return SUCCESS;
}

int tp2802_close(struct inode * inode, struct file * file)
{
	return SUCCESS;
}

static void tp2802_set_work_mode_1080p25(unsigned chip_addr)
{
	// Start address 0x15, Size = 9B
	tp2802_write_table(chip_addr, 0x15, tbl_tp2802_1080p25_raster, 9);
}

static void tp2802_set_work_mode_1080p30(unsigned chip_addr)
{
	// Start address 0x15, Size = 9B
	tp2802_write_table(chip_addr, 0x15, tbl_tp2802_1080p30_raster, 9);
}

static void tp2802_set_work_mode_720p25(unsigned chip_addr)
{
	// Start address 0x15, Size = 9B
	tp2802_write_table(chip_addr, 0x15, tbl_tp2802_720p25_raster, 9);
}

static void tp2802_set_work_mode_720p30(unsigned chip_addr)
{
	// Start address 0x15, Size = 9B
	tp2802_write_table(chip_addr, 0x15, tbl_tp2802_720p30_raster, 9);
}

static void tp2802_set_work_mode_720p50(unsigned chip_addr)
{
	// Start address 0x15, Size = 9B
	tp2802_write_table(chip_addr, 0x15, tbl_tp2802_720p50_raster, 9);
}

static void tp2802_set_work_mode_720p60(unsigned chip_addr)
{
	// Start address 0x15, Size = 9B
	tp2802_write_table(chip_addr, 0x15, tbl_tp2802_720p60_raster, 9);
}

long tp2802_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    unsigned int __user *argp = (unsigned int __user *)arg;
    unsigned int i2c_addr, tmp, ret = 0;
    unsigned long flags;

    tp2802_register		   dev_register;
    tp2802_image_adjust    image_adjust;
    tp2802_work_mode       work_mode;
    tp2802_video_mode	   video_mode;
    tp2802_video_loss      video_loss;
    tp2802_PTZ_data         PTZ_data;


	switch (_IOC_NR(cmd))
	{

    case _IOC_NR(TP2802_READ_REG):
    {
        if (copy_from_user(&dev_register, argp, sizeof(tp2802_register)))
			return FAILURE;

        spin_lock_irqsave(&watchdog_lock, flags);

        i2c_addr = TP2802_I2C_ADDR(dev_register.chip);

        if (dev_register.reg_addr < 0x40)
        	tp2802_set_reg_page(i2c_addr, dev_register.ch);

        dev_register.value = gpio_tp2802_i2c_read(i2c_addr, dev_register.reg_addr);

        spin_unlock_irqrestore(&watchdog_lock, flags);

        if (copy_to_user(argp, &dev_register, sizeof(tp2802_register)))
            return FAILURE;

        break;
    }

    case _IOC_NR(TP2802_WRITE_REG):
    {
        if (copy_from_user(&dev_register, argp, sizeof(tp2802_register)))
			return FAILURE;

        spin_lock_irqsave(&watchdog_lock, flags);

        i2c_addr = TP2802_I2C_ADDR(dev_register.chip);

        if (dev_register.reg_addr < 0x40)
        	tp2802_set_reg_page(i2c_addr, dev_register.ch);

        gpio_tp2802_i2c_write(i2c_addr, dev_register.reg_addr, dev_register.value);

        spin_unlock_irqrestore(&watchdog_lock, flags);
        break;
    }

	case _IOC_NR(TP2802_SET_VIDEO_MODE):
        {
            if (copy_from_user(&work_mode, argp, sizeof(tp2802_work_mode)))
    			return FAILURE;

            spin_lock_irqsave(&watchdog_lock, flags);

            i2c_addr = TP2802_I2C_ADDR(work_mode.chip);
            ret = tp2802_set_video_mode(i2c_addr, work_mode.mode, work_mode.ch);

            spin_unlock_irqrestore(&watchdog_lock, flags);

            if (!(ret))
            {
            	return SUCCESS;
            }
            else
            {
                printk("Invalid mode:%d\n", work_mode.mode);
                return FAILURE;
            }

            break;
        }

	case _IOC_NR(TP2802_GET_VIDEO_MODE):
        {
            if (copy_from_user(&video_mode, argp, sizeof(tp2802_video_mode)))
    			return FAILURE;
#if (WDT)
            video_mode.mode = watchdog_info[video_mode.chip].mode[video_mode.ch];

#else
            spin_lock_irqsave(&watchdog_lock, flags);

            i2c_addr = TP2802_I2C_ADDR(video_mode.chip);

            tp2802_set_reg_page(i2c_addr, video_mode.ch);

            tmp = gpio_tp2802_i2c_read(i2c_addr, 0x03);
            tmp &= 0x7; /* [2:0] - CVSTD */
            video_mode.mode = tmp;

            tmp = gpio_tp2802_i2c_read(i2c_addr, 0x01);
            tmp = (tmp & 0x2) >> 1; /* [2] - NINTL */
            video_mode.prog = tmp;

            spin_unlock_irqrestore(&watchdog_lock, flags);
#endif
            if (copy_to_user(argp, &video_mode, sizeof(tp2802_video_mode)))
                return FAILURE;
    	    break;
        }

	case _IOC_NR(TP2802_GET_VIDEO_LOSS):/* get video loss state */
        {
            if (copy_from_user(&video_loss, argp, sizeof(tp2802_video_loss)))
    			return FAILURE;
#if (WDT)
             //video_loss.is_lost = watchdog_info[video_loss.chip].loss[video_loss.ch];
             video_loss.is_lost = !( watchdog_info[video_loss.chip].locked[video_loss.ch]);

#else
            spin_lock_irqsave(&watchdog_lock, flags);

            i2c_addr = TP2802_I2C_ADDR(video_loss.chip);

            tp2802_set_reg_page(i2c_addr, video_loss.ch);

            tmp = gpio_tp2802_i2c_read(i2c_addr, 0x01);
            tmp = (tmp & 0x80) >> 7;
            if(!tmp)
            {
                if(0x08 == gpio_tp2802_i2c_read(i2c_addr, 0x2f))
                {
                    tmp = gpio_tp2802_i2c_read(i2c_addr, 0x04);
                    if(tmp < 0x30) tmp = 0;
                    else tmp = 1;
                }

            }
            video_loss.is_lost = tmp;   /* [7] - VDLOSS */

            spin_unlock_irqrestore(&watchdog_lock, flags);
#endif
			if (copy_to_user(argp, &video_loss, sizeof(video_loss)))
                return FAILURE;

			break;
		}

	case _IOC_NR(TP2802_SET_IMAGE_ADJUST):
        {
			if (copy_from_user(&image_adjust, argp, sizeof(tp2802_image_adjust)))
			{
				return FAILURE;
			}

			spin_lock_irqsave(&watchdog_lock, flags);

			i2c_addr = TP2802_I2C_ADDR(image_adjust.chip);

            tp2802_set_reg_page(i2c_addr, image_adjust.ch);

            // Set Brightness
            gpio_tp2802_i2c_write(i2c_addr, BRIGHTNESS, image_adjust.brightness);

            // Set Contrast
            gpio_tp2802_i2c_write(i2c_addr, CONTRAST, image_adjust.contrast);

            // Set Saturation
            gpio_tp2802_i2c_write(i2c_addr, SATURATION, image_adjust.saturation);

            // Set Hue
            gpio_tp2802_i2c_write(i2c_addr, HUE, image_adjust.hue);

            // Set Sharpness
            gpio_tp2802_i2c_write(i2c_addr, SHARPNESS, (image_adjust.sharpness & 0x1F));

			spin_unlock_irqrestore(&watchdog_lock, flags);
			break;
		}

	case _IOC_NR(TP2802_GET_IMAGE_ADJUST):
        {
			if (copy_from_user(&image_adjust, argp, sizeof(tp2802_image_adjust)))
				return FAILURE;

            spin_lock_irqsave(&watchdog_lock, flags);

            i2c_addr = TP2802_I2C_ADDR(image_adjust.chip);

            tp2802_set_reg_page(i2c_addr, image_adjust.ch);

            // Get Brightness
            image_adjust.brightness = gpio_tp2802_i2c_read(i2c_addr, BRIGHTNESS);

            // Get Contrast
            image_adjust.brightness = gpio_tp2802_i2c_read(i2c_addr, CONTRAST);

            // Get Saturation
            image_adjust.brightness = gpio_tp2802_i2c_read(i2c_addr, SATURATION);

            // Get Hue
            image_adjust.brightness = gpio_tp2802_i2c_read(i2c_addr, HUE);

            // Get Sharpness
            image_adjust.brightness = gpio_tp2802_i2c_read(i2c_addr, SHARPNESS);

			spin_unlock_irqrestore(&watchdog_lock, flags);

			if (copy_to_user(argp, &image_adjust, sizeof(tp2802_image_adjust)))
                return FAILURE;

			break;
		}
	case _IOC_NR(TP2802_SET_PTZ_DATA):
        {
			if (copy_from_user(&PTZ_data, argp, sizeof(tp2802_PTZ_data)))
			{
				return FAILURE;
			}

			spin_lock_irqsave(&watchdog_lock, flags);

			i2c_addr = TP2802_I2C_ADDR(PTZ_data.chip);

            if(TP2802D == revision[PTZ_data.chip] )
            {
                gpio_tp2802_i2c_write(i2c_addr, 0x40, 0x00); //bank switch for D
                //line1
                gpio_tp2802_i2c_write(i2c_addr, 0x56 + PTZ_data.ch*10 , 0x02);
                gpio_tp2802_i2c_write(i2c_addr, 0x57 + PTZ_data.ch*10 , PTZ_data.data[0]);
                gpio_tp2802_i2c_write(i2c_addr, 0x58 + PTZ_data.ch*10 , PTZ_data.data[1]);
                gpio_tp2802_i2c_write(i2c_addr, 0x59 + PTZ_data.ch*10 , PTZ_data.data[2]);
                gpio_tp2802_i2c_write(i2c_addr, 0x5A + PTZ_data.ch*10 , PTZ_data.data[3]);
                //line2
                gpio_tp2802_i2c_write(i2c_addr, 0x5B + PTZ_data.ch*10 , 0x02);
                gpio_tp2802_i2c_write(i2c_addr, 0x5C + PTZ_data.ch*10 , PTZ_data.data[4]);
                gpio_tp2802_i2c_write(i2c_addr, 0x5D + PTZ_data.ch*10 , PTZ_data.data[5]);
                gpio_tp2802_i2c_write(i2c_addr, 0x5E + PTZ_data.ch*10 , PTZ_data.data[6]);
                gpio_tp2802_i2c_write(i2c_addr, 0x5F + PTZ_data.ch*10 , PTZ_data.data[7]);

                // TX enable
                gpio_tp2802_i2c_write(i2c_addr, 0xBB, (0x01<<(PTZ_data.ch)));

            }
            else if(TP2802C == revision[PTZ_data.chip] )
            {
                // line1
            gpio_tp2802_i2c_write(i2c_addr, 0x56 + PTZ_data.ch*10 , 0x02);
            gpio_tp2802_i2c_write(i2c_addr, 0x57 + PTZ_data.ch*10 , PTZ_data.data[0]);
            gpio_tp2802_i2c_write(i2c_addr, 0x58 + PTZ_data.ch*10 , PTZ_data.data[1]);
            gpio_tp2802_i2c_write(i2c_addr, 0x59 + PTZ_data.ch*10 , PTZ_data.data[2]);
            gpio_tp2802_i2c_write(i2c_addr, 0x5A + PTZ_data.ch*10 , PTZ_data.data[3]);
                //line2
            gpio_tp2802_i2c_write(i2c_addr, 0x5B + PTZ_data.ch*10 , 0x02);
            gpio_tp2802_i2c_write(i2c_addr, 0x5C + PTZ_data.ch*10 , PTZ_data.data[4]);
            gpio_tp2802_i2c_write(i2c_addr, 0x5D + PTZ_data.ch*10 , PTZ_data.data[5]);
            gpio_tp2802_i2c_write(i2c_addr, 0x5E + PTZ_data.ch*10 , PTZ_data.data[6]);
            gpio_tp2802_i2c_write(i2c_addr, 0x5F + PTZ_data.ch*10 , PTZ_data.data[7]);

                // TX enable
                gpio_tp2802_i2c_write(i2c_addr, 0x7e, 0x20|(0x01<<(PTZ_data.ch)));
            }


			spin_unlock_irqrestore(&watchdog_lock, flags);
			break;
		}
	case _IOC_NR(TP2802_GET_PTZ_DATA):
        {
			if (copy_from_user(&PTZ_data, argp, sizeof(tp2802_PTZ_data)))
			{
				return FAILURE;
			}

			spin_lock_irqsave(&watchdog_lock, flags);

			i2c_addr = TP2802_I2C_ADDR(PTZ_data.chip);

            if(TP2802D == revision[PTZ_data.chip] ) gpio_tp2802_i2c_write(i2c_addr, 0x40, 0x00); //bank switch for D
            // line1

            PTZ_data.data[0]=gpio_tp2802_i2c_read(i2c_addr, 0x8C + PTZ_data.ch*10 );
            PTZ_data.data[1]=gpio_tp2802_i2c_read(i2c_addr, 0x8D + PTZ_data.ch*10 );
            PTZ_data.data[2]=gpio_tp2802_i2c_read(i2c_addr, 0x8E + PTZ_data.ch*10 );
            PTZ_data.data[3]=gpio_tp2802_i2c_read(i2c_addr, 0x8F + PTZ_data.ch*10 );

            //line2
            PTZ_data.data[4]=gpio_tp2802_i2c_read(i2c_addr, 0x91 + PTZ_data.ch*10 );
            PTZ_data.data[5]=gpio_tp2802_i2c_read(i2c_addr, 0x92 + PTZ_data.ch*10 );
            PTZ_data.data[6]=gpio_tp2802_i2c_read(i2c_addr, 0x93 + PTZ_data.ch*10 );
            PTZ_data.data[7]=gpio_tp2802_i2c_read(i2c_addr, 0x94 + PTZ_data.ch*10 );


			spin_unlock_irqrestore(&watchdog_lock, flags);
			break;
		}
        default:
        {
            printk("Invalid tp2802 ioctl cmd!\n");
            ret = -1;
			break;
		}
	}

	return ret;
}


static int tp2802_set_video_mode(unsigned char addr, unsigned char mode, unsigned char ch)
{
	int err=0;

	// Set Page Register to the appropriate Channel
	tp2802_set_reg_page(addr, ch);

	switch(mode)
	{
	case TP2802_1080P25:
		tp2802_set_work_mode_1080p25(addr);
		gpio_tp2802_i2c_write(addr, 0x02, 0xc0);
		break;

	case TP2802_1080P30:
		tp2802_set_work_mode_1080p30(addr);
		gpio_tp2802_i2c_write(addr, 0x02, 0xc0);
		break;

	case TP2802_720P25:
		tp2802_set_work_mode_720p25(addr);
		gpio_tp2802_i2c_write(addr, 0x02, 0xc2);
		break;

	case TP2802_720P30:
		tp2802_set_work_mode_720p30(addr);
		gpio_tp2802_i2c_write(addr, 0x02, 0xc2);
		break;

	case TP2802_720P50:
		tp2802_set_work_mode_720p50(addr);
		gpio_tp2802_i2c_write(addr, 0x02, 0xc2);
		break;

	case TP2802_720P60:
		tp2802_set_work_mode_720p60(addr);
		gpio_tp2802_i2c_write(addr, 0x02, 0xc2);
		break;

	default:
		tp2802_set_work_mode_1080p25(addr);
		gpio_tp2802_i2c_write(addr, 0x02, 0xc0);
		err = -1;
		break;
	}

	/*
	if (mode == TP2802_720P60)
	{
		gpio_tp2802_i2c_write(addr, 0x07, 0x0F);
		gpio_tp2802_i2c_write(addr, 0x08, 0xE0);
		gpio_tp2802_i2c_write(addr, 0x30, 0x48);
		gpio_tp2802_i2c_write(addr, 0x31, 0xBA);
		gpio_tp2802_i2c_write(addr, 0x32, 0x2E);
		gpio_tp2802_i2c_write(addr, 0x33, 0x90);
		gpio_tp2802_i2c_write(addr, 0x38, 0xC0);
		gpio_tp2802_i2c_write(addr, 0x39, 0xCA);
		gpio_tp2802_i2c_write(addr, 0x3A, 0x0A);
		gpio_tp2802_i2c_write(addr, 0x3D, 0x20);
		gpio_tp2802_i2c_write(addr, 0x3E, 0x02);
	}
	else
	{
		gpio_tp2802_i2c_write(addr, 0x07, 0x05);
		gpio_tp2802_i2c_write(addr, 0x08, 0x00);
		gpio_tp2802_i2c_write(addr, 0x30, 0x5E);
		gpio_tp2802_i2c_write(addr, 0x31, 0x4B);
		gpio_tp2802_i2c_write(addr, 0x32, 0x17);
		gpio_tp2802_i2c_write(addr, 0x33, 0xE0);
		gpio_tp2802_i2c_write(addr, 0x38, 0x40);
		gpio_tp2802_i2c_write(addr, 0x39, 0x4A);
		gpio_tp2802_i2c_write(addr, 0x3A, 0x06);
		gpio_tp2802_i2c_write(addr, 0x3D, 0x40);
		gpio_tp2802_i2c_write(addr, 0x3E, 0x00);
	}
	*/

	return err;
}

static void tp2802_set_reg_page(unsigned char addr, unsigned char ch)
{
	switch(ch)
	{
		case 0:  gpio_tp2802_i2c_write(addr, 0x40, 0x00); break;  // VIN1 registers
		case 1:  gpio_tp2802_i2c_write(addr, 0x40, 0x01); break;  // VIN2 registers
		case 2:  gpio_tp2802_i2c_write(addr, 0x40, 0x02); break;  // VIN3 registers
		case 3:  gpio_tp2802_i2c_write(addr, 0x40, 0x03); break;  // VIN4 registers
		case 4:  gpio_tp2802_i2c_write(addr, 0x40, 0x04); break;  // Write All VIN1-4 regsiters
		default: gpio_tp2802_i2c_write(addr, 0x40, 0x04); break;
	}
}

static void tp2802_comm_init( int i)
{
	unsigned char addr;
	addr = tp2802_i2c_addr[i];
	tp2802_set_reg_page(addr, 4);
    if(TP2802D == revision[i])
	{
	    gpio_tp2802_i2c_write(addr, 0x07, 0xC0);
	    gpio_tp2802_i2c_write(addr, 0x0B, 0xC0);
	    gpio_tp2802_i2c_write(addr, 0x22, 0x39);
	    gpio_tp2802_i2c_write(addr, 0x2b, 0x47);
	    gpio_tp2802_i2c_write(addr, 0x2E, 0x60);
	    gpio_tp2802_i2c_write(addr, 0x39, 0x42);
	    gpio_tp2802_i2c_write(addr, 0x3A, 0x00);
	    gpio_tp2802_i2c_write(addr, 0x4d, 0x0f);
        gpio_tp2802_i2c_write(addr, 0x4e, 0xff);

        //0x50~0xb2 need bank switch
        gpio_tp2802_i2c_write(addr, 0x40, 0x00);
        // RX total 40bit, valid load 39bit
        gpio_tp2802_i2c_write(addr, 0x7F, 0x00);
        gpio_tp2802_i2c_write(addr, 0x80, 0x07);
        gpio_tp2802_i2c_write(addr, 0x81, 0x08);
        gpio_tp2802_i2c_write(addr, 0x82, 0x04);
        gpio_tp2802_i2c_write(addr, 0x83, 0x00);
        gpio_tp2802_i2c_write(addr, 0x84, 0x00);
        gpio_tp2802_i2c_write(addr, 0x85, 0x60);
        gpio_tp2802_i2c_write(addr, 0x86, 0x10);
        gpio_tp2802_i2c_write(addr, 0x87, 0x06);
        gpio_tp2802_i2c_write(addr, 0x88, 0xBE);
        gpio_tp2802_i2c_write(addr, 0x89, 0x39);
        gpio_tp2802_i2c_write(addr, 0x8A, 0xA7);   //RXEN
        gpio_tp2802_i2c_write(addr, 0xB9, 0x0F);   //RX channel enable

        //TX total 34bit, valid load 32bit
        gpio_tp2802_i2c_write(addr, 0x50, 0x00);
        gpio_tp2802_i2c_write(addr, 0x51, 0x0b);
        gpio_tp2802_i2c_write(addr, 0x52, 0x0c);
        gpio_tp2802_i2c_write(addr, 0x53, 0x19);
        gpio_tp2802_i2c_write(addr, 0x54, 0x78);
        gpio_tp2802_i2c_write(addr, 0x55, 0x21);
        gpio_tp2802_i2c_write(addr, 0x56, 0x02);
        gpio_tp2802_i2c_write(addr, 0x7e, 0x2f);


	}
	else if(TP2802C == revision[i])
    {
        //Init
        //gpio_tp2802_i2c_write(addr, 0x06, 0x20);
        gpio_tp2802_i2c_write(addr, 0x07, 0x0D);
        gpio_tp2802_i2c_write(addr, 0x08, 0xE0);
        gpio_tp2802_i2c_write(addr, 0x26, 0x12);
        gpio_tp2802_i2c_write(addr, 0x2A, 0x44);
        gpio_tp2802_i2c_write(addr, 0x2C, 0x0A);
        gpio_tp2802_i2c_write(addr, 0x2E, 0x60);
        gpio_tp2802_i2c_write(addr, 0x2F, 0x08);

        gpio_tp2802_i2c_write(addr, 0x30, 0x48);
        gpio_tp2802_i2c_write(addr, 0x31, 0xBB);
        gpio_tp2802_i2c_write(addr, 0x32, 0x2E);
        gpio_tp2802_i2c_write(addr, 0x33, 0x90);

        gpio_tp2802_i2c_write(addr, 0x38, 0xC0);
        gpio_tp2802_i2c_write(addr, 0x39, 0xCA);

        gpio_tp2802_i2c_write(addr, 0x3A, 0x02);
        gpio_tp2802_i2c_write(addr, 0x3D, 0x20);
        gpio_tp2802_i2c_write(addr, 0x3E, 0x02);

        // PLLs, Start address 0x42, Size = 4B
        tp2802_write_table(addr, 0x42, tbl_tp2802_common_pll, 4);

        // Rx Common, Start address 0x7E, Size = 13B
        tp2802_write_table(addr, 0x7E, tbl_tp2802_common_rx, 13);

        // IRQ Common, Start address 0xB3, Size = 6B
        //tp2802_write_table(addr, 0xB3, tbl_tp2802_common_irq, 6);

        // Output Enables, Start address 0x4B, Size = 11B
        //tp2802_write_table(addr, 0x4B, tbl_tp2802_common_oe, 11);
        tp2802_write_table(addr, 0x4B, tbl_tp2802_common_oe, 4);

        //TX total 34bit, valid load 32bit
        gpio_tp2802_i2c_write(addr, 0x50, 0x00);
        gpio_tp2802_i2c_write(addr, 0x51, 0x0b);
        gpio_tp2802_i2c_write(addr, 0x52, 0x0c);
        gpio_tp2802_i2c_write(addr, 0x53, 0x19);
        gpio_tp2802_i2c_write(addr, 0x54, 0x78);
        gpio_tp2802_i2c_write(addr, 0x55, 0x21);
        gpio_tp2802_i2c_write(addr, 0x56, 0x02);
        //gpio_tp2802_i2c_write(addr, 0x7e, 0x2f);

    }

	#if defined(ENABLE_BSP_WORK)
		gpio_tp2802_i2c_write(addr, 0x4e, 0xf0);	// dhkwak drive 8mA
	#endif
}

#if defined(USE_I2C_MODULE)
static inline int tp2802_read(struct i2c_client *client, u_char reg_addr, u_char *reg_data)
{
	int ret=0;
	unsigned char inbuf, outbuf;
	struct i2c_msg msgs[2]={{0 }, };

	down(&_decoder_sem);

	outbuf = reg_addr;
	msgs[0].addr = client->addr;
	msgs[0].flags = 0;
	msgs[0].len = 1;
	msgs[0].buf= &outbuf;

	msgs[1].addr = client->addr;
	msgs[1].flags = I2C_M_RD;
	msgs[1].len = 1;
	msgs[1].buf= &inbuf;

	/* read registers */
	if ((ret=i2c_transfer(client->adapter, msgs, 2)) != 2) {
		dev_err(&client->dev, "%s: read error ret[%d]\n", __func__, ret);
		up(&_decoder_sem);
		return -EIO;
	}

	*reg_data = inbuf;
	#if 0
		{
			printk("%s Line[%d] reg_addr [0x%02x] ", __FUNCTION__, __LINE__, reg_addr);
			printk("0x%02x ", (u_int)reg_data);
			printk("\n");
		}
	#endif

	up(&_decoder_sem);

	return 0;
}

static inline int tp2802_write(struct i2c_client *client, u_char reg_addr, u_char reg_data)
{
	int ret=0;
	u_char data_wr[2]={0, };

	down(&_decoder_sem);

	data_wr[0]=reg_addr;
	data_wr[1]=reg_data;

	ret = i2c_master_send(client, data_wr, 2);
	if (ret != 2) {
		dev_err(&client->dev,
			"%s: err=%d addr=%02x, data=%02x\n",
			__func__, ret, data_wr[0], data_wr[1]);
		up(&_decoder_sem);
		return -EIO;
	}

	up(&_decoder_sem);

	return ret;
}

static int tp2802_probe(struct i2c_client *client, const struct i2c_device_id *id)
{
    u_char i2c_addr;
    u_char val;
	int chip=0;

	dev_dbg(&client->dev, "%s\n", __func__);
	
	if (!i2c_check_functionality(client->adapter, I2C_FUNC_SMBUS_BYTE_DATA))
		return -EIO;

	printk("%s_attach: chip address 0x%x\n", I2C_NAME(client), client->addr);

	_tp2802_client[_tp2802_i2c_id] = client;

	i2c_addr =(u_char)(_tp2802_client[_tp2802_i2c_id]->addr);

    _tp2802_i2c_id++;

    // chip init
	if( chips == _tp2802_i2c_id)
    {
		for(chip=0; chip<chips; chip++)
		{
			i2c_addr = tp2802_i2c_addr[chip];
			val = gpio_tp2802_i2c_read(i2c_addr, 0xfe);
			if(0x28 == val)
				printk("Detected TP28xx \n");
			else
				printk("Invalid chip %2x\n", val);

			_chip_id[chip] = gpio_tp2802_i2c_read(i2c_addr, 0xff);
			printk("Detected chip ID %2x\n", _chip_id[chip]);
			val = gpio_tp2802_i2c_read(i2c_addr, 0xfd);
			revision[chip] = val&0x07;
			printk("Detected chip revision %d\n", revision[chip]);

			tp2802_comm_init(chip);

			tp2802_set_video_mode(i2c_addr, mode, 4);
			//PLL reset
			val = gpio_tp2802_i2c_read(i2c_addr, 0x44);
			gpio_tp2802_i2c_write(i2c_addr, 0x44, val|0x40);
			msleep(10);
			gpio_tp2802_i2c_write(i2c_addr, 0x44, val);
			//soft reset
			val = gpio_tp2802_i2c_read(i2c_addr, 0x06);
			gpio_tp2802_i2c_write(i2c_addr, 0x06, 0x80|val);
			// dhkwak force blue screen
			#if defined(ENABLE_BSP_WORK)
				val = gpio_tp2802_i2c_read(i2c_addr, 0x2a);
				val &= 0xf3;
				val |= 0xc;
				gpio_tp2802_i2c_write(i2c_addr, 0x2a, val);
			#endif
		}
		#if 0
			_tp2802_is_drv_init=1;
		#endif
    }

	return 0;
}

static const struct i2c_device_id tp2802_id[] = {
	{ "TP2802_DEV_A", TP2802A_I2C_ADDR },
	{ "TP2802_DEV_B", TP2802B_I2C_ADDR },
	{ "TP2802_DEV_C", TP2802C_I2C_ADDR },
	{ "TP2802_DEV_D", TP2802D_I2C_ADDR },
	{ }
};
MODULE_DEVICE_TABLE(i2c, tp2802_id);

static struct i2c_driver _tp2802_driver = {
	.driver = {
		.name       = "TP2802_DRV",
	},
	.probe          = tp2802_probe,
	#if 0
		.remove         = __exit_p(tp2802_i2c_remove),
	#endif
	.id_table       = tp2802_id,
};

#endif      // defined(USE_I2C_MODULE)

static struct file_operations tp2802_fops = {
	.owner      = THIS_MODULE,
    .unlocked_ioctl  = tp2802_ioctl,
	.open       = tp2802_open,
	.release    = tp2802_close
};

static struct miscdevice tp2802_dev = {
	.minor		= MISC_DYNAMIC_MINOR,
	.name		= "tp2802dev",
	.fops  		= &tp2802_fops,
};


module_param(mode, uint, S_IRUGO);
module_param(chips, uint, S_IRUGO);


static int __init tp2802_module_init(void)
{
    #if defined(USE_I2C_MODULE)
        int ret = 0;
    #else
	int ret = 0, i = 0, val = 0;
    unsigned char i2c_addr;
    #endif
    char val_env[32]={0, };

/*
	// 1st check the module parameters
	if ((mode < TP2802_1080P25) || (mode > TP2802_720P60))
	{
		printk("TP2802 module param 'mode' Invalid!\n");
		return FAILURE;
	}
*/
    printk("TP2802 driver version %d.%d.%d loaded\n",
           (TP2802_VERSION_CODE >> 16) & 0xff,
           (TP2802_VERSION_CODE >>  8) & 0xff,
           TP2802_VERSION_CODE & 0xff);

	#if defined(USE_I2C_MODULE)
		sema_init(&_decoder_sem, 1);
	#endif

    #if 0
    if (chips <= 0 || chips > 4)
    {
        printk("TP2802 module param 'chips' invalid value:%d\n", chips);
		return FAILURE;
    }
    #else
        envparam_get_val("num_ch=", val_env);
        printk("Machine num_ch=[%s]\n", val_env);
        if(strncmp(val_env, "16", 2) == 0)
            chips = 4;
        else if(strncmp(val_env, "8", 1) == 0)
            chips = 2;
        else if(strncmp(val_env, "4", 1) == 0)
            chips = 1;
        else
        {
            printk("invalid num_ch=[%s] defualt to 4\n", val_env);
            chips = 1;
        }
        printk("tp2802 chip num : %d\n",chips);
    #endif

    #if defined(USE_I2C_MODULE)
        ret = misc_register(&tp2802_dev);
		if (ret)
		{
			printk("ERROR: could not register tp2802 device module\n");
			goto drv_tp2802_load_fail;
		}

		ret = i2c_add_driver(&_tp2802_driver);
		if(ret != 0)
		{
			printk(KERN_ERR "Failed to register DECODER I2C driver: %d\n", ret);

			if(_tp2802_i2c_id == 0)
				goto drv_tp2802_load_fail;
		}

    #else
		/* register misc device*/
		ret = misc_register(&tp2802_dev);
		if (ret)
		{
			printk("ERROR: could not register tp2802 device module\n");
			return ret;
		}

		/* initize each tp2802*/
		for (i = 0; i < chips; i ++)
		{

			i2c_addr = tp2802_i2c_addr[i];
			val = gpio_tp2802_i2c_read(i2c_addr, 0xfe);
			if(0x28 == val)
				printk("Detected TP28xx \n");
			else
				printk("Invalid chip %2x\n", val);

			_chip_id[i] = gpio_tp2802_i2c_read(i2c_addr, 0xff);
			printk("Detected chip ID %2x\n", _chip_id[i]);
			val = gpio_tp2802_i2c_read(i2c_addr, 0xfd);
			revision[i] = val&0x07;
			printk("Detected chip revision %d\n", revision[i]);

			tp2802_comm_init(i);

			tp2802_set_video_mode(i2c_addr, mode, 4);
			//PLL reset
			val = gpio_tp2802_i2c_read(i2c_addr, 0x44);
			gpio_tp2802_i2c_write(i2c_addr, 0x44, val|0x40);
			msleep(10);
			gpio_tp2802_i2c_write(i2c_addr, 0x44, val);
			//soft reset
			val = gpio_tp2802_i2c_read(i2c_addr, 0x06);
			gpio_tp2802_i2c_write(i2c_addr, 0x06, 0x80|val);
			// dhkwak force blue screen
			#if defined(ENABLE_BSP_WORK)
			{
				val = gpio_tp2802_i2c_read(i2c_addr, 0x2a);
				val &= 0xf3;
				val |= 0xc;
				gpio_tp2802_i2c_write(i2c_addr, 0x2a, val);
			}
			#endif
		}
    #endif

    /* Redirect the VOU1120 port to Bt1120 input port */
/*
    for (i = 0; i < 19; i++)
    {
        val = HW_REG( MUXCTRL_REG(0x0EC + (i * 4)) );
        HW_REG( MUXCTRL_REG(0x0EC + (i * 4)) ) = val & 0xFFFFFFF8;
        ret = HW_REG( MUXCTRL_REG(0x0EC + (i * 4)) );
    }
*/

#if (WDT)
    ret = TP2802_watchdog_init();
    if (ret)
    {
        misc_deregister(&tp2802_dev);
        printk("ERROR: could not create watchdog\n");
        return ret;
    }
#endif

	_tp2802_is_drv_init=1;

	printk("TP2802 Driver Init Successful!\n");

	return SUCCESS;

#if defined(USE_I2C_MODULE)
drv_tp2802_load_fail:
	printk("[DECODER Driver(TP2802) Load Fail]\n");
    misc_deregister(&tp2802_dev);
	return -1;
#endif
}

static void __exit tp2802_module_exit(void)
{
#if (WDT)
	TP2802_watchdog_exit();
#endif
	misc_deregister(&tp2802_dev);
}

/******************************************************************************
 *
 * TP2802_watchdog_deamon()

 *
 ******************************************************************************/
static int TP2802_watchdog_deamon(void *data)
{
    unsigned long flags;
    int iChip, i = 0;
    struct sched_param param = { .sched_priority = 99 };

    tp2802wd_info* wdi;

    struct timeval start, end;
    int interval;
    unsigned int status,cvstd,gain,agc, tmp;
    const unsigned char UV_offset[16]={0x00,0x00,0x04,0x04,0x08,0x08,0x0c,0x0c,0x10,0x10,0x10,0x10,0x10,0x10,0x10,0x10};
    //const unsigned char UV_offset[16]={0x00,0x00,0x0b,0x0b,0x16,0x16,0x21,0x21,0x21,0x21,0x21,0x21,0x21,0x21,0x21,0x21};
    //const unsigned char AGC_table[16]={0x50,0x50,0x60,0x60,0x70,0x80,0x90,0xa0,0xb0,0xc0,0xd0,0xd0,0xd0,0xd0,0xd0,0xd0};
    const unsigned char SYS_MODE[4]={0x01,0x02,0x04,0x08};
    const unsigned char SYS_AND[4] ={0xfe,0xfd,0xfb,0xf7};
    const unsigned char CLK_MODE[4]={0x01,0x10,0x01,0x10};
    const unsigned char CLK_ADDR[4]={0xfa,0xfa,0xfb,0xfb};
    const unsigned char CLK_AND[4] ={0xf8,0x8f,0xf8,0x8f};
	#if defined(CONFIG_DECODER_NVP191X)
		u_int vloss_sd=0;
		int curr_ch=0;
	#endif

    printk("TP2802_watchdog_deamon: start!\n");

    sched_setscheduler(current, SCHED_FIFO, &param);
    current->flags |= PF_NOFREEZE;

    set_current_state(TASK_INTERRUPTIBLE);

    while (watchdog_state != WATCHDOG_EXIT)
    {
        spin_lock_irqsave(&watchdog_lock, flags);

		do_gettimeofday(&start);

        for(iChip = 0; iChip < chips; iChip++)
        {
            wdi = &watchdog_info[iChip];

            for(i=0; i<CHANNELS_PER_CHIP; i++)//scan four inputs:
            {
				#if 0
					#if defined(CONFIG_DECODER_NVP191X)
						vloss_sd = nvp191x_get_status_vloss_indirect();

						curr_ch = ((iChip * 4) + i);

						if(((vloss_sd >> curr_ch) & 0x1) == 0)		// SD Connecting State
							continue;
					#endif
				#endif

				tp2802_set_reg_page(wdi->addr,i);
				status = gpio_tp2802_i2c_read(wdi->addr, 0x01);

				if(0x08 == gpio_tp2802_i2c_read(wdi->addr, 0x2f))
				{
					tmp = gpio_tp2802_i2c_read(wdi->addr, 0x04);
					if(tmp >= 0x30) status |= 0x80;
				}

				#if 0
					printk("%s line%d chip %d ch %d status 0x%08x\n", 
								__FUNCTION__, __LINE__, iChip, i, status);
				#endif

				if( !(status&0x80))
				{
					//if(wdi->loss[i] == 1)
					{
						cvstd = gpio_tp2802_i2c_read(wdi->addr, 0x03);
						cvstd &= 0x07;
#if 0
						#if defined(CONFIG_DECODER_NVP191X)
							// Force SD!!
							vloss_sd = nvp191x_get_status_vloss_indirect();

							curr_ch = ((iChip * 4) + i);

							if(((vloss_sd >> curr_ch) & 0x1) == 0)		// SD Connecting State
								cvstd=TP2802_SD;
						#endif
#endif
						if(cvstd < 6 )
						{
							#if defined(TP2802_ENABLE_WATCHDOG_DEBUG)
								printk("video format %2x detected ch%02x addr%2x\r\n", cvstd, i, wdi->addr );
							#endif
							if(wdi-> mode[i] != cvstd)
							{
								if(TP2804 == _chip_id[iChip] && ( TP2802_1080P25 == cvstd || TP2802_1080P30 == cvstd ))
								{
									#if defined(TP2802_ENABLE_WATCHDOG_DEBUG)
										printk("un-supported video format %2x detected ch%02x addr%2x\r\n", cvstd, i, wdi->addr );
									#endif
									wdi-> mode[i] = INVALID_FORMAT;
								}
								else
								{
									#if defined(TP2802_ENABLE_WATCHDOG_DEBUG)
										printk("video format %2x detected ch%02x addr%2x\r\n", cvstd, i, wdi->addr );
									#endif
									wdi-> mode[i] = cvstd;
									tp2802_set_video_mode(wdi->addr, cvstd, i);
									// dhkwak blue screen control
									#if defined(ENABLE_BSP_WORK)
										tmp = gpio_tp2802_i2c_read(wdi->addr, 0x2a);
										tmp &= 0xf3;
										gpio_tp2802_i2c_write(wdi->addr, 0x2a, tmp);
									#endif
									status = gpio_tp2802_i2c_read(wdi->addr, 0x01);
								}
							}
						}
					}

					#if defined(TP2802_ENABLE_WATCHDOG_DEBUG)
						printk("%s line%d locked %d cvstd %d status 0x%08x\n", __FUNCTION__, __LINE__, wdi->locked[i], cvstd, status);
					#endif
					if( (status & 0x28) == 0x28) //check signal lock
					{
						wdi->loss[i] = 0;

						if( wdi->locked[i] == 0 )
						{
							wdi->locked[i] = 1;
							wdi->count[i] = 0;
							wdi->gain[i] = 0;
							#if defined(TP2802_ENABLE_WATCHDOG_DEBUG)
								printk("video locked ch%02x addr%2x\r\n",i,wdi->addr);
							#endif

							if(TP2802C == revision[iChip] )
							{
								gpio_tp2802_i2c_write(wdi->addr, 0x2F, 0x02);
								gpio_tp2802_i2c_write(wdi->addr, 0x07, 0x0d);
								//gpio_tp2802_i2c_write(wdi->addr, 0x08, 0xE0);
								udelay(2000);
								agc = gpio_tp2802_i2c_read(wdi->addr, 0x04);
								#if defined(TP2802_ENABLE_WATCHDOG_DEBUG)
									printk("AGC=0x%04x ch%02x\r\n", agc, i);
								#endif
								agc += gpio_tp2802_i2c_read(wdi->addr, 0x04);
								agc += gpio_tp2802_i2c_read(wdi->addr, 0x04);
								agc += gpio_tp2802_i2c_read(wdi->addr, 0x04);
								agc &= 0x3f0;
								agc >>=1;
								agc += 0x80;
								if(agc > 0x1c0) agc = 0x1c0;

								gpio_tp2802_i2c_write(wdi->addr, 0x08, agc&0xff);

								#if defined(TP2802_ENABLE_WATCHDOG_DEBUG)
									printk("AGC=0x%04x ch%02x\r\n", agc, i);
								#endif
								gpio_tp2802_i2c_write(wdi->addr, 0x07, 0x0f);
								//gpio_tp2802_i2c_write(wdi->addr, 0x2a, 0x44);
							}
							else if(TP2802D == revision[iChip] )
							{
								#if 0	//manual AGC mode
									gpio_tp2802_i2c_write(wdi->addr, 0x06, 0x00);
									gpio_tp2802_i2c_write(wdi->addr, 0x2F, 0x02);
									msleep(500);
									agc = gpio_tp2802_i2c_read(wdi->addr, 0x04);
									printk("1st AGC=0x%04x ch%02x\r\n", agc, i);
									agc += gpio_tp2802_i2c_read(wdi->addr, 0x04);
									printk("2nd AGC=0x%04x ch%02x\r\n", agc, i);
									agc += gpio_tp2802_i2c_read(wdi->addr, 0x04);
									printk("3rd AGC=0x%04x ch%02x\r\n", agc, i);
									agc += gpio_tp2802_i2c_read(wdi->addr, 0x04);
									printk("4th AGC=0x%04x ch%02x\r\n", agc, i);
									agc &= 0x3f0;
									agc >>=1;
									if(agc > 0x1ff) agc = 0x1ff;

									printk("AGC=0x%04x ch%02x\r\n", agc, i);
									gpio_tp2802_i2c_write(wdi->addr, 0x08, agc&0xff);
									tmp = gpio_tp2802_i2c_read(wdi->addr, 0x06);
									tmp &=0xf9;
									tmp |=(agc>>7)&0x02;
									tmp |=0x04;
									gpio_tp2802_i2c_write(wdi->addr, 0x06,tmp);
								#endif

								if( (TP2802_720P30==wdi-> mode[i]) || (TP2802_720P25==wdi-> mode[i]) )
								{
									if( 0x08 & gpio_tp2802_i2c_read(wdi->addr, 0x03))
									{
										tmp = gpio_tp2802_i2c_read(wdi->addr, 0xf5);
										tmp |= SYS_MODE[i];
										gpio_tp2802_i2c_write(wdi->addr, 0xf5, tmp);

										tmp = gpio_tp2802_i2c_read(wdi->addr,CLK_ADDR[i]);
										tmp &= CLK_AND[i];
										tmp |= CLK_MODE[i];
										gpio_tp2802_i2c_write(wdi->addr, CLK_ADDR[i], tmp);
										#if defined(TP2802_ENABLE_WATCHDOG_DEBUG)
											printk("Half 720P Detected ch%02x addr%2x\r\n",i,wdi->addr);
										#endif
									}
								}
							}
						}
						else
						{
							#define COUNT 30
							if(wdi->count[i] < (COUNT-3))
							{
								wdi->count[i]++;
								gain = gpio_tp2802_i2c_read(wdi->addr, 0x03);
								//printk("Egain=0x%02x  ch%02x\r\n", gain, i);

							}
							else if(wdi->count[i] < COUNT)
							{
								wdi->count[i]++;
								gain = gpio_tp2802_i2c_read(wdi->addr, 0x03);
								wdi->gain[i] += gain&0xf0;
								//printk("Egain=0x%02x ch%02x\r\n", gain, i);
							}
							else if(wdi->count[i] == COUNT)
							{
								 wdi->count[i]++;

								if(TP2802C == revision[iChip] )
								{
									gain = gpio_tp2802_i2c_read(wdi->addr, 0x03);
									wdi->gain[i] += gain&0xf0;
									//printk("wdi Egain=0x%04x ch%02x\r\n",wdi->gain[i], i);
									wdi->gain[i] >>=2;
									wdi->gain[i] &=0xf0;
									//printk("wdi Egain=0x%04x ch%02x\r\n",wdi->gain[i], i);
									gain = wdi->gain[i];
								   // printk("result Egain=0x%02x ch%02x\r\n",gain, i);
									if(gain > 0x70) gain = 0x70;
									#if defined(TP2802_ENABLE_WATCHDOG_DEBUG)
										printk("result Egain=0x%02x ch%02x\r\n",gain, i);
									#endif

									if(gain < 0x20) gpio_tp2802_i2c_write(wdi->addr, 0x3a, 0x0a);

									gpio_tp2802_i2c_write(wdi->addr, 0x07, gain|0x0b);

									gpio_tp2802_i2c_write(wdi->addr, 0x13, UV_offset[gain>>4]); //color offset adjust
								}
								else if(TP2802D == revision[iChip] )
								{
									tmp = gpio_tp2802_i2c_read(wdi->addr, 0x03);
									#if defined(TP2802_ENABLE_WATCHDOG_DEBUG)
										printk("result Egain=0x%02x ch%02x\r\n",tmp, i);
									#endif

									tp2802_set_reg_page(wdi->addr,i);
									if( tmp > 0xe0)      tmp = 0x20;
									else if(tmp > 0xd0)  tmp = 0x28;
									else if(tmp > 0xc0)  tmp = 0x30;
									else if(tmp > 0xb0)  tmp = 0x40;
									else if(tmp > 0xa0)  tmp = 0x50;
									else                 tmp = 0x60;

									gpio_tp2802_i2c_write(wdi->addr, 0x2e, tmp);

								  //  gpio_tp2802_i2c_write(wdi->addr, 0x2F, 0x00);
								  //  tmp = gpio_tp2802_i2c_read(wdi->addr, 0x04);
								  //  printk("result gain=0x%02x ch%02x\r\n",tmp, i);
								
								  //	if(tmp < 0x40) // Digital EQ turn on
									if(tmp < 0x3) // Digital EQ turn on
									{
									//	gpio_tp2802_i2c_write(wdi->addr, 0x3A, 0x0C);
										gpio_tp2802_i2c_write(wdi->addr, 0x0B, 0x40);
										gpio_tp2802_i2c_write(wdi->addr, 0x07, 0x40);
									//  gpio_tp2802_i2c_write(wdi->addr, 0x06, 0x80 | gpio_tp2802_i2c_read(wdi->addr, 0x06));
									  gpio_tp2802_i2c_write(wdi->addr, 0x3A, 0x00);
									  msleep(50);
									  gpio_tp2802_i2c_write(wdi->addr, 0x3A, 0x0C);
									}
								}
							}
						}
					}
					else
					{
						wdi->locked[i]=0;
						#if defined(TP2802_ENABLE_WATCHDOG_DEBUG)
							printk("video unlocked ch%02x addr%2x\r\n", i, wdi->addr);
						#endif
						if(TP2802C == revision[iChip] )
						{
							gpio_tp2802_i2c_write(wdi->addr, 0x2F, 0x08);
							gpio_tp2802_i2c_write(wdi->addr, 0x3a, 0x02);
						}
						else if(TP2802D == revision[iChip] )
						{
							gpio_tp2802_i2c_write(wdi->addr, 0x3A, 0x00);	// EQ Control Register
							gpio_tp2802_i2c_write(wdi->addr, 0x0B, 0xC0);
							gpio_tp2802_i2c_write(wdi->addr, 0x07, 0xC0);	// ADC & EQ Control Register
							gpio_tp2802_i2c_write(wdi->addr, 0x2e, 0x60);	// Color Gain Reference Register
							tmp = gpio_tp2802_i2c_read(wdi->addr, 0x06);
							tmp &= 0xfb;
							gpio_tp2802_i2c_write(wdi->addr, 0x06, tmp);
						}
						#if defined(ENABLE_BSP_WORK)
							// dhkwak unlock control
							wdi->mode[i] = 8; // unlock mode add

							#if 0	
								if(cvstd == 6)
								{
									wdi->loss[i] = 1;
									if(wdi->mode[i]!=9)
									{
										tp2802_set_video_mode(wdi->addr, TP2802_1080P30, i);
										tmp = gpio_tp2802_i2c_read(wdi->addr, 0x2a);
										tmp &= 0xf3;
										tmp |= 0xc;
										gpio_tp2802_i2c_write(wdi->addr, 0x2a, tmp);
										wdi->mode[i]=9;
									}
								}
								else
								{
									#if defined(TP2802_ENABLE_WATCHDOG_DEBUG)
										printk("video unlocked ch%02x addr%2x\r\n", i, wdi->addr);
									#endif
								}
							#endif
						#endif
					}
				}
				else
				{
					wdi->loss[i] = 1;
					#if defined(ENABLE_BSP_WORK)
					// dhkwak unlock mode to loss mode
					if((wdi->locked[i]) || (wdi->mode[i] == 8))
					#else
					wdi->mode[i] = INVALID_FORMAT;
					if(wdi->locked[i])
					#endif
					{
						wdi->locked[i]=0;
						wdi->count[i]=0;
						#if defined(TP2802_ENABLE_WATCHDOG_DEBUG)
							printk("video loss ch%02x addr%02x\r\n", i, wdi->addr);
						#endif
						if(TP2802C == revision[iChip] )
						{
                            gpio_tp2802_i2c_write(wdi->addr, 0x2F, 0x08);
                            gpio_tp2802_i2c_write(wdi->addr, 0x07, 0x0d);
                            gpio_tp2802_i2c_write(wdi->addr, 0x3a, 0x02);
						}
                        else if(TP2802D == revision[iChip] )
                        {
                            gpio_tp2802_i2c_write(wdi->addr, 0x3A, 0x00);
                            gpio_tp2802_i2c_write(wdi->addr, 0x0B, 0xC0);
                            gpio_tp2802_i2c_write(wdi->addr, 0x07, 0xC0);
                            gpio_tp2802_i2c_write(wdi->addr, 0x2e, 0x60);
                            tmp = gpio_tp2802_i2c_read(wdi->addr, 0x06);
                            tmp &= 0xfb;
                            gpio_tp2802_i2c_write(wdi->addr, 0x06, tmp);
                        }

						// dhkwak force 1080p30 blue screen
						#if defined(ENABLE_BSP_WORK)
							tp2802_set_video_mode(wdi->addr, TP2802_1080P30, i);
							tmp = gpio_tp2802_i2c_read(wdi->addr, 0x2a);
							tmp &= 0xf3;
							tmp |= 0xc;
							gpio_tp2802_i2c_write(wdi->addr, 0x2a, tmp);
						#endif
					}
					if(TP2802D == revision[iChip] )
                    {
						tmp = gpio_tp2802_i2c_read(wdi->addr, 0xf5);
						if( tmp & SYS_MODE[i])
						{
								tmp &= SYS_AND[i];
								gpio_tp2802_i2c_write(wdi->addr, 0xf5, tmp);

								tmp = gpio_tp2802_i2c_read(wdi->addr,CLK_ADDR[i]);
								tmp &= CLK_AND[i];
								gpio_tp2802_i2c_write(wdi->addr, CLK_ADDR[i], tmp);
						}
                    }
					#if defined(ENABLE_BSP_WORK)
						wdi->mode[i] = INVALID_FORMAT;
					#endif
                }
            }
		}

		do_gettimeofday(&end);

		interval = 1000000*(end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec);

		//printk("WDT elapsed time %d.%dms\n", interval/1000, interval%1000);
		//printk("cx25930_watchdog_deamon: running!\n");
		spin_unlock_irqrestore(&watchdog_lock, flags);

		/* sleep 1 seconds */
		schedule_timeout_interruptible(msecs_to_jiffies(200)+1);
	}	// end while

    set_current_state(TASK_RUNNING);

    printk("TP2802_watchdog_deamon: exit!\n");

    return 0;

}


/******************************************************************************
 *
 * cx25930_watchdog_init()

 *
 ******************************************************************************/
int __init TP2802_watchdog_init(void)
{
    struct task_struct *p_dog;
    int i, j;

    watchdog_state = WATCHDOG_RUNNING;
    memset(&watchdog_info, 0, sizeof(watchdog_info));

    for(i=0; i<MAX_CHIPS; i++)
    {
        watchdog_info[i].addr = tp2802_i2c_addr[i];
        for(j=0; j<CHANNELS_PER_CHIP; j++)
        {
            watchdog_info[i].count[j] = 0;
            watchdog_info[i].locked[j] = 0;
            watchdog_info[i].loss[j] = 1;
            // dhkwak force blue screen
            #if defined(ENABLE_BSP_WORK)
                watchdog_info[i].mode[j] = 7;   // unvalid number to setup
            #else
            watchdog_info[i].mode[j] = mode;
            #endif
             watchdog_info[i].gain[j] = 0;
         }
    }

    p_dog = kthread_create(TP2802_watchdog_deamon, NULL, "WatchDog");

    if ( IS_ERR(p_dog) < 0)
    {
        printk("TP2802_watchdog_init: create watchdog_deamon failed!\n");
        return -1;
    }

    wake_up_process(p_dog);

    task_watchdog_deamon = p_dog;

    printk("TP2802_watchdog_init: done!\n");

    return 0;
}

/******************************************************************************
 *
 * cx25930_watchdog_exit()

 *
 ******************************************************************************/
void __exit TP2802_watchdog_exit(void)
{
    struct task_struct *p_dog = task_watchdog_deamon;
    watchdog_state = WATCHDOG_EXIT;

    if ( p_dog == NULL )
        return;

    wake_up_process(p_dog);

    kthread_stop(p_dog);

    yield();

    task_watchdog_deamon = NULL;

    printk("TP2802_watchdog_exit: done!\n");
}
module_init(tp2802_module_init);
module_exit(tp2802_module_exit);

