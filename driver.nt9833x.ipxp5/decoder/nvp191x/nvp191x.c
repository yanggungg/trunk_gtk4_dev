#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/fcntl.h>
#include <linux/mm.h>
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
#include <linux/proc_fs.h>
#include <linux/poll.h>
#include <asm/bitops.h>
#include <asm/uaccess.h>
#include <asm/irq.h>
#include <linux/moduleparam.h>
#include <linux/ioport.h>
#include <linux/interrupt.h>

#include <linux/workqueue.h>
#include <linux/interrupt.h>
#include <linux/sched.h>

#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#include <linux/miscdevice.h>

#include "nvp191x.h"

#define CONFIG_I2C_GPIO_HI

/* -------------------------------------------------------------------------- */
#define NVP191X_POLLING_INTERVAL(x)     ((x) * HZ / 10)     // Delay (x * 100)m/s

#define DECODER_CHIP_MAX_NUM            2
#define DECODER_CH_PER_CHIP             8

#define DECODER_CHANNEL_NR              (DECODER_CH_PER_CHIP * DECODER_CHIP_MAX_NUM)
/* -------------------------------------------------------------------------- */

struct nvp191x_st {
	struct timer_list timer;
	struct  work_struct nvp191x_bh;
	struct  workqueue_struct *work_queue;

	u_int cur_state_vloss;
	u_int old_state_vloss;
	u_int event_vloss;
	char debounce_vloss[DECODER_CHANNEL_NR];

	u_int cur_state_motion;
	u_int old_state_motion;
	u_int event_motion;
	char debounce_motion[DECODER_CHANNEL_NR];
};

struct nvp191x_st _nvp191x_st;

static int _nvp191x_polling_interval=5;    // (10 * 10ms) = 100ms --> 5*10ms=50ms
static u_int _nvp191x_debounce_vloss=0;

static int _videoloss_onoff_bitfield=0;

/* Define Workqueue */
#define NVP191X_MAX_QUEUE_CNT           128
DECLARE_WAIT_QUEUE_HEAD(WaitQueue_Read_Minor0);

static u_int ReadQ_Minor0[NVP191X_MAX_QUEUE_CNT];
static ulong ReadQCount_Minor0=0;
static ulong ReadQHead_Minor0=0;
static ulong ReadQTail_Minor0=0;

static int _nr_chips = NVP191X_MAX_NR;
#if 0
static unsigned char _nvp191x_i2c_addr[NVP191X_MAX_NR] = {NVP1918A_I2C_ADDR, NVP1918B_I2C_ADDR, NVP1918C_I2C_ADDR, NVP1918D_I2C_ADDR};
#endif
static int _nvp191x_i2c_id=0;
static struct i2c_client *_nvp191x_client[NVP191X_MAX_NR];
static int _nvp191x_is_drv_init=0;

static struct semaphore nvp191x_i2c_sem;

static u_int _status_vloss_curr=0;

static inline int nvp191x_i2c_read(struct i2c_client *client, u_short addr_reg);
static inline int nvp191x_i2c_write(struct i2c_client *client, u_short addr_reg, u_char data);
static int nvp191x_probe(struct i2c_client *client, const struct i2c_device_id *id);
static int __exit nvp191x_i2c_remove(struct i2c_client *i2c);
static void nvp191x_timer_handler(ulong arg);

#if defined(CONFIG_I2C_GPIO_HI)
	extern void gpio_tp2802_i2c_write(unsigned char devaddress, unsigned char address, unsigned char data);
	extern unsigned char gpio_tp2802_i2c_read(unsigned char devaddress, unsigned char address);
#endif

/**
	Extern Function Definition
**/
extern void envparam_get_val(char *env, char *val);

/**
	I2C Interface
**/
static inline int nvp191x_i2c_read(struct i2c_client *client, u_short addr_reg)
{
#if 0
	u_char page = ((addr_reg >> 8) & 0xFF);
	u_char addr = ((addr_reg) & 0xFF);
	int ret=0;

	if(client == NULL)
	{
		printk("%s nvp191x i2c client null!!\n", __FUNCTION__);
		ret=-1;
		return ret;
	}

	down(&nvp191x_i2c_sem);

	// Bank Select
	ret=i2c_smbus_write_byte_data(client, BANK_SELECT, page);

	// Data Read
	ret=(int)i2c_smbus_read_byte_data(client, addr);

	up(&nvp191x_i2c_sem);
#else
	int ret=0;
	#if !defined(CONFIG_I2C_GPIO_HI)
		unsigned char inbuf, outbuf1, outbuf2, outbuf3;
		struct i2c_msg msgs[4]={{0 }, };
	#endif
	u_char page = ((addr_reg >> 8) & 0xFF);
	u_char addr = ((addr_reg) & 0xFF);

	down(&nvp191x_i2c_sem);

	#if defined(CONFIG_I2C_GPIO_HI)
		gpio_tp2802_i2c_write((client->addr << 1), BANK_SELECT, page);
		ret=(int)gpio_tp2802_i2c_read((client->addr << 1), addr);
	#else
		if(client == NULL)
		{
			printk("%s nvp191x read.. i2c client null!!\n", __FUNCTION__);
			return 0;
		}

		outbuf1 = BANK_SELECT;
		msgs[0].addr = client->addr;
		msgs[0].flags = 0;	// write
		msgs[0].len = 1;
		msgs[0].buf= &outbuf1;

		outbuf2 = page;
		msgs[1].addr = client->addr;
		msgs[1].flags = 0;
		msgs[1].len = 1;
		msgs[1].buf= &outbuf2;

		outbuf3 = addr;
		msgs[2].addr = client->addr;
		msgs[2].flags = 0;
		msgs[2].len = 1;
		msgs[2].buf= &outbuf3;

		msgs[3].addr = client->addr;
		msgs[3].flags = I2C_M_RD;
		msgs[3].len = 1;
		msgs[3].buf= &inbuf;

		/* read registers */
		if ((ret=i2c_transfer(client->adapter, msgs, 4)) != 4) {
			dev_err(&client->dev, "%s: read error ret[%d]\n", __func__, ret);
			up(&nvp191x_i2c_sem);
			return -EIO;
		}
		
		ret = inbuf;
	#endif

	up(&nvp191x_i2c_sem);

#endif

	return ret;
}

static inline int nvp191x_i2c_write(struct i2c_client *client, u_short addr_reg, u_char data)
{
	u_char page=0, addr=0;
	int ret=0;

	if(client == NULL)
	{
		printk("%s nvp191x i2c client null!!\n", __FUNCTION__);
		ret=-1;
		return ret;
	}

	down(&nvp191x_i2c_sem);

	page = ((addr_reg >> 8) & 0xFF);
	addr = ((addr_reg) & 0xFF);

	#if defined(CONFIG_I2C_GPIO_HI)
		gpio_tp2802_i2c_write((client->addr >> 1), BANK_SELECT, page);
		gpio_tp2802_i2c_write((client->addr >> 1), addr, data);
	#else
		#if 1
			// Bank Select
			ret=i2c_smbus_write_byte_data(client, BANK_SELECT, page);

			// Data Read
			ret=(int)i2c_smbus_write_byte_data(client, addr, data);
		#else
			u_char data_wr[2]={0, };

			data_wr[0]=page;
			data_wr[1]=data;

			ret = i2c_master_send(client, data_wr, 2);
			if (ret != 2) {
				dev_err(&client->dev,
					"%s: err=%d addr=%02x, data=%02x\n",
					__func__, ret, data_wr[0], data_wr[1]);
				up(&_decoder_sem);
				return -EIO;
			}

		#endif
	#endif
	up(&nvp191x_i2c_sem);

	return ret;
}

/**
	VideoLoss
	1 is novid, 0 is on
**/
u_int nvp191x_get_status_vloss(void)
{
	u_int status=0, chip=0;
	u_char val=0;
	struct i2c_client *client;

	#if 1
		for(chip=0; chip<_nr_chips; chip++)
		{
			client=_nvp191x_client[chip];

			if(client == NULL)
				continue;

			val=(u_char)nvp191x_i2c_read(client, NVP191X_NOVID);

			#if 0
				printk("vloss : %02x\n", val);
			#endif
			status |= ((val & 0x0f) << (chip *4));
		}

		#if 0
			printk("vloss : %08x\n", status);
		#endif

		_status_vloss_curr = status;
	#else
		status=0xffff;
		_status_vloss_curr = 0x0;
	#endif

	return status;
}
EXPORT_SYMBOL(nvp191x_get_status_vloss);

u_int nvp191x_get_status_vloss_indirect(void)
{
	return _status_vloss_curr;
}
EXPORT_SYMBOL(nvp191x_get_status_vloss_indirect);

/**
 * 	Motion
**/
u_int nvp191x_get_status_motion(void)
{
	u_int status=0, chip=0;
	u_char val=0;
	struct i2c_client *client;

	#if 1
		for(chip=0; chip<_nr_chips; chip++)
		{
			client=_nvp191x_client[chip];
			val=(u_char)nvp191x_i2c_read(client, NVP191X_MOTION);

			#if 0
				printk("motion : %02x\n", val);
			#endif
				status |= ((val & 0x0f) << (chip *4));
		}

		#if 0
			printk("motion : %08x\n", status);
		#endif
	#else
		status=0x0;
	#endif

	return status;
}
EXPORT_SYMBOL(nvp191x_get_status_motion);

int nvp191x_is_vloss_on(int ch)
{
	return _videoloss_onoff_bitfield & (1 << ch);
}
EXPORT_SYMBOL(nvp191x_is_vloss_on);

u_short _nvp191x_motion_reg_tbl[8] =
{
	NVP191X_MOTION_CELL_CH0, NVP191X_MOTION_CELL_CH1, NVP191X_MOTION_CELL_CH2, NVP191X_MOTION_CELL_CH3,
	NVP191X_MOTION_CELL_CH4, NVP191X_MOTION_CELL_CH5, NVP191X_MOTION_CELL_CH6, NVP191X_MOTION_CELL_CH7
};

void nvp_191x_get_md_block(int ch, u_char *data)
{
	struct i2c_client *client;
	u_char val=0, val_swap=0;
	int dev=0, cnt=0, cnt_swap=0;

	if(ch < 8)
		dev=0;
	else
	{
		dev=1;
		ch-=8;
	}

	client=_nvp191x_client[dev];
	if(client == NULL)
	{
		printk("%s i2c dev%d client null!!", __FUNCTION__, dev);
		return;
	}

	for(cnt=0; cnt<24; cnt++)
	{
		val=(u_char)nvp191x_i2c_read(client, _nvp191x_motion_reg_tbl[ch]+cnt);
		val_swap=0;
		
		for(cnt_swap=0; cnt_swap<8; cnt_swap++)
			val_swap |= (val >> cnt) << (7 - cnt);
		#if 0
			printk("%s addr 0x%04x val 0x%02x 0x%02x\n", __FUNCTION__, _nvp191x_motion_reg_tbl[ch]+cnt, val, val_swap);
		#endif
		data[cnt] = val_swap;
	}
	#if 0
		// For Debugging
		{
			int index=0, i=0;

			printk("================== CH%d ==================\n", ch);
			for(index=0; index<24; index++)
			{
				if((index % 2) == 0)
					printk("\n");

				for(i=0; i<8; i++)
				{
					if(((data[index] >> i) & 0x1) == 1) 
						printk("1 ");
					else
						printk("0 ");
				}
			}
			printk("\n");
		}
	#endif
}
EXPORT_SYMBOL(nvp_191x_get_md_block);

void nvp191x_cntl_audio(int ch)
{
	struct i2c_client *client;
	int ret=0;

	client=_nvp191x_client[NVP191X_CHIP_3];
	
	if(ch == NVP191X_MIX_OUTSEL_PLAYBACK)
		ret=nvp191x_i2c_write(client, NVP191X_MIX_OUTSEL, 0x10);
	else
		ret=nvp191x_i2c_write(client, NVP191X_MIX_OUTSEL, ch);

}
EXPORT_SYMBOL(nvp191x_cntl_audio);

int nvp191x_is_init(void)
{
	return _nvp191x_is_drv_init;
}
EXPORT_SYMBOL(nvp191x_is_init);

/* ----------------------------------------------------------------------- */
static void nvp191x_register_kerneltimer(struct nvp191x_st *nvp191x_st, ulong interval)
{
	init_timer(&nvp191x_st->timer);
	nvp191x_st->timer.expires  = get_jiffies_64() + NVP191X_POLLING_INTERVAL(interval);
	nvp191x_st->timer.data     = (ulong)nvp191x_st;
	nvp191x_st->timer.function = nvp191x_timer_handler;
	add_timer(&nvp191x_st->timer);
}

static void nvp191x_timer_handler(ulong arg)
{
	/* here registerring workqueue */
	struct nvp191x_st *nvp191x_st=(struct nvp191x_st *)arg;

	queue_work(nvp191x_st->work_queue, &nvp191x_st->nvp191x_bh);

	nvp191x_register_kerneltimer(nvp191x_st, _nvp191x_polling_interval);

}

/* ----------------------------------------------------------------------- */
static void nvp191x_workq_bh(struct work_struct * arg)
{
	struct nvp191x_st *nvp191x = container_of(arg, struct nvp191x_st, nvp191x_bh);
	u_int status=0;
	int i=0, event=0;

	if(!_nvp191x_is_drv_init)
		return;

	if (arg) {
		status = nvp191x_get_status_vloss();
		#if 0
			printk("vloss status : %08x\n", status);
		#endif

		for (i =0; i < DECODER_CHANNEL_NR; i++) {
			if ((status & (1 << i)) && nvp191x_is_vloss_on(i))
			{
				if (nvp191x->cur_state_vloss & (1 << i))
					nvp191x->debounce_vloss[i] = 0;
				else
					nvp191x->debounce_vloss[i]++;
			}
			else
			{
				if (nvp191x->cur_state_vloss & (1 << i))
					nvp191x->debounce_vloss[i]++;
				else
					nvp191x->debounce_vloss[i] = 0;
			}

			if (nvp191x->debounce_vloss[i] >= _nvp191x_debounce_vloss) {
				event++;
				nvp191x->cur_state_vloss ^= (1 << i);
				nvp191x->debounce_vloss[i] = 0;
			}
		}

		if(event)
		{
			nvp191x->event_vloss = nvp191x->cur_state_vloss ^ nvp191x->old_state_vloss;
			nvp191x->old_state_vloss = nvp191x->cur_state_vloss;

			#if 0
				printk("event %08X curr 0x%08x\n", nvp191x->event_vloss, nvp191x->cur_state_vloss);
			#endif

			if (ReadQCount_Minor0 < NVP191X_MAX_QUEUE_CNT) {
				ReadQ_Minor0[ReadQHead_Minor0] = (nvp191x->cur_state_vloss & 0x0000ffff) |
									((nvp191x->event_vloss << 16) & 0xffff0000);

				#if 0
					printk("Vloss State = %08X\n", ReadQ_Minor0[ReadQHead_Minor0]);
				#endif
				ReadQHead_Minor0 = (ReadQHead_Minor0 + 1) & (NVP191X_MAX_QUEUE_CNT - 1);
				ReadQCount_Minor0++;

				wake_up_interruptible(&WaitQueue_Read_Minor0);
			}
		}
	}
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int nvp191x_ioctl(struct inode *inode, struct file *flip,
					   unsigned int cmd, unsigned long arg)
#else
static int nvp191x_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
#endif
{
	int err=0, size=0, ret=0;

	if (_IOC_TYPE(cmd) != NVP191X_IOC_MAGIC)  return -EINVAL;
	if (_IOC_NR(cmd) >= NVP191X_IOC_MAGIC)    return -EINVAL;

	size = _IOC_SIZE(cmd);      // Data Size
	if (size)
	{
		if (_IOC_DIR(cmd) & _IOC_READ)          err = access_ok(VERIFY_WRITE, (void *)arg, size);
		else if (_IOC_DIR(cmd) & _IOC_WRITE)    err = access_ok(VERIFY_READ, (void *)arg, size);

		if(!err)
			return err;
	}

	switch (_IOC_NR(cmd))
	{
		case _IOC_NR(NVP191X_GET_VIDEOLOSS):
		{
			u_int status=0;
			
			status = _status_vloss_curr;

			if(copy_to_user((void *)arg, (const void *)&status, (ulong)size))
				return -EFAULT;

		}
		break;
		case _IOC_NR(NVP191X_SET_VL_ONOFF):
		{
			u_int val=0;

			if(copy_from_user((void *)&val, (void *)arg, size))
				return -EFAULT;

			_videoloss_onoff_bitfield = val & 0xffff;
			#if 0
				dprintk(1, KERN_INFO "%s onoff_bitfield -> 0x%x\n", "DECODER_SET_VL_ONOFF IOCTL", _videoloss_onoff_bitfield);
			#endif
		}
		break;
		case _IOC_NR(NVP191X_I2C_WRITE):
		{
			struct i2c_client *client;
			struct _nvp191x_i2c info;
			u_short addr=0;
			int chip=0;
			u_char data=0;

			if(copy_from_user((void *)&info, (void *)arg, size))
				return -EFAULT;

			chip=info.chip;
			addr=info.addr;		// include page
			data=info.data;

			printk("%s NVP191X_I2C_WRITE IOCTL DBG chip %d addr 0x%04x data 0x%02x\n", 
								__FUNCTION__, chip, addr, data);

			client=_nvp191x_client[chip];
			ret=nvp191x_i2c_write(client, addr, data);
		}
		break;
		case _IOC_NR(NVP191X_I2C_READ):
		{
			struct i2c_client *client;
			struct _nvp191x_i2c info;
			u_short addr=0;
			int chip=0;
			u_char data=0;

			if(copy_from_user((void *)&info, (void *)arg, size))
				return -EFAULT;

			chip=info.chip;     
			addr=info.addr;     // include page

			client=_nvp191x_client[chip]; 

			data=nvp191x_i2c_read(client, addr);
			info.data=data;

			printk("%s NVP191X_I2C_READ IOCTL DBG chip %d addr 0x%04x data 0x%02x\n",
								__FUNCTION__, chip, addr, data);

			if(copy_to_user((void *)arg, (const void *)&info, (ulong)size))
				return -EFAULT;
		}
		break;
		default:
		{
			printk("invalid nvp191x ioctl cmd\n");
			ret = -1;
			break;
		}
	}

	return ret;
}	


int nvp191x_open(struct inode * inode, struct file * file)
{
	return 0;
}

static u_int nvp191x_poll(struct file *file, poll_table *wait)
{
	u_int mask=0;

	poll_wait(file, &WaitQueue_Read_Minor0, wait);

	if (ReadQCount_Minor0) mask |= POLLIN | POLLRDNORM;

	return mask;
}

static ssize_t
nvp191x_read(struct file *filp, char *buf, size_t count, loff_t *f_pos)
{
	int realmax=0, loop=0, retstate=0;

	if ((!ReadQCount_Minor0) && (filp->f_flags & O_NONBLOCK))
		return -EAGAIN;

	retstate = wait_event_interruptible(WaitQueue_Read_Minor0, ReadQCount_Minor0);

	if (retstate) return retstate;

	realmax = 0;

	if (ReadQCount_Minor0) {
		if(ReadQCount_Minor0 <= count)
			realmax = ReadQCount_Minor0;
		else
			realmax = count;

		for (loop = 0; loop < realmax; loop++) {
			put_user(ReadQ_Minor0[ReadQTail_Minor0], (u_int *)buf + loop);
			ReadQTail_Minor0 = (ReadQTail_Minor0 + 1) & (NVP191X_MAX_QUEUE_CNT - 1);
			ReadQCount_Minor0--;
		}
	}

	return realmax;
}

int nvp191x_close(struct inode * inode, struct file * file)
{
	return 0;
}

static struct file_operations nvp191x_fops = {
	.owner              = THIS_MODULE,
	#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
		.ioctl			= nvp191x_ioctl,
	#else
		.unlocked_ioctl	= nvp191x_ioctl,
	#endif
	.open               = nvp191x_open,
	.read               = nvp191x_read,
	.poll               = nvp191x_poll,
	.release            = nvp191x_close,
};

static const struct i2c_device_id nvp191x_id[] = {
	{ "NVP_DEV_A", NVP1918A_I2C_ADDR },
	{ "NVP_DEV_B", NVP1918B_I2C_ADDR },
	{ "NVP_DEV_C", NVP1918C_I2C_ADDR },
	{ "NVP_DEV_D", NVP1918D_I2C_ADDR },
	{ }
};
MODULE_DEVICE_TABLE(i2c, nvp191x_id);

static struct i2c_driver _nvp191x_driver = {
	.driver = {
		.name       = "NVP191X_DRV",
	},
	.probe          = nvp191x_probe,
	.remove         = __exit_p(nvp191x_i2c_remove),
	.id_table       = nvp191x_id,
};

static struct miscdevice nvp191x_dev = {
	.minor      = MISC_DYNAMIC_MINOR,
	#if 1
		.name       = "nvp191x",
	#else
		.name       = "decoder",
	#endif
	.fops       = &nvp191x_fops,
};

static int nvp191x_probe(struct i2c_client *client, const struct i2c_device_id *id)
{
	dev_dbg(&client->dev, "%s\n", __func__);

	if (!i2c_check_functionality(client->adapter, I2C_FUNC_SMBUS_BYTE_DATA))
		return -EIO;

	if(_nvp191x_i2c_id >= _nr_chips)
		return -EIO;
	else
		printk("%s_attach: chip address 0x%0x\n", I2C_NAME(client), client->addr);

	_nvp191x_client[_nvp191x_i2c_id] = client;

	#if 0
		/* initize each nvp191x*/
		nvp191x_interface[_nvp191x_i2c_id].i2c_addr = nvp191x_i2c_addr[_nvp191x_i2c_id];
		nvp191x_interface[_nvp191x_i2c_id].p_handle = &nvp191x_interface[_nvp191x_i2c_id];
		nvp191x_interface[_nvp191x_i2c_id].write = nvp191x_write_i2c;
		nvp191x_interface[_nvp191x_i2c_id].read = nvp191x_read_i2c;
		nvp191x_interface[_nvp191x_i2c_id].sleep = nvp191x_sleep;

		initCx26828(_nvp191x_i2c_id);
	#endif

	_nvp191x_i2c_id++;

	#if 0
		if(_nr_chips == _nvp191x_i2c_id)
			_nvp191x_is_drv_init=1;
	#endif

	return 0;
}

static int __exit nvp191x_i2c_remove(struct i2c_client *i2c)
{
	kfree(i2c_get_clientdata(i2c));

	return 0;
}

static int __init nvp191x_module_init(void)
{
	int ret=0;
	char env_val[32]={0, };

	printk("[NVP191X Driver Load]\n");

	envparam_get_val("num_ch=", env_val);
	if(strncmp(env_val, "16", 2) == 0)
		_nr_chips = 4;
	else if(strncmp(env_val, "8", 1) == 0)
		_nr_chips = 2;
	else if(strncmp(env_val, "4", 1) == 0)
		_nr_chips = 1;
	else
	{
		printk("invalid num_ch=[%s] defualt to 4\n", env_val);
		_nr_chips = 1;
	}

	sema_init(&nvp191x_i2c_sem, 1);

	ret = misc_register(&nvp191x_dev);
	if (ret)
	{
		printk("ERROR: could not register nvp191x device module\n");
		goto drv_nvp191x_load_fail;
	}

	/** To Get I2C Address **/
	ret = i2c_add_driver(&_nvp191x_driver);
	if(ret != 0)
	{
		printk(KERN_ERR "Failed to register DECODER I2C driver: %d\n", ret);

		if(_nvp191x_i2c_id == 0)
			goto drv_nvp191x_load_fail;
	}

	#if 0
		_nvp191x_st.work_queue=create_workqueue("nvp191x_q");
		if(_nvp191x_st.work_queue == NULL)
		{
			printk("** NVP191X WorkQ Create Fail!! **\n");
			goto drv_nvp191x_load_fail;
		}

		INIT_WORK(&_nvp191x_st.nvp191x_bh ,(void *)nvp191x_workq_bh);

		_nvp191x_debounce_vloss=1;

		nvp191x_register_kerneltimer(&_nvp191x_st, _nvp191x_polling_interval);
	#endif

	_nvp191x_is_drv_init=1;

	printk("[NVP191X %d Driver Load Finish]\n", _nr_chips);

	return 0;

drv_nvp191x_load_fail:
	printk("[NVP191X Driver Load Fail]\n");

	return -1;

}

static void __exit nvp191x_module_exit(void)
{
	del_timer(&_nvp191x_st.timer);
	#if 0
		destroy_workqueue(_nvp191x_st.work_queue);
	#endif
	misc_deregister(&nvp191x_dev);
	i2c_del_driver(&_nvp191x_driver);
}

module_init(nvp191x_module_init);
module_exit(nvp191x_module_exit);


MODULE_LICENSE("GPL");

