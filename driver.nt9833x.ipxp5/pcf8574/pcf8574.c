#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/errno.h>
#include <linux/types.h>
#include <linux/fcntl.h>
//#include <linux/workqueue.h>
#include <linux/sched.h>

#include <linux/timer.h>
//#include <linux/poll.h>
#include <linux/delay.h>
#include <asm/uaccess.h>
#include <asm/io.h>

#include <linux/vermagic.h>
//#include <linux/ioport.h>

#include <linux/cdev.h>
//#include <linux/platform_device.h>

#include <linux/miscdevice.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>

#include "pcf8574.h"
#include <itx_common.h>
#include <itx_hw.h>

MODULE_DESCRIPTION("PCF8574 Driver");
MODULE_AUTHOR("pakkhman");
MODULE_LICENSE("Dual BSD/GPL");

#if 0	
// Do not use in novatek..
// Please don't disable interrupt during I2C transfers (in I2C interrupt mode)!
#define PCF8574_ENABLE_SPINLOCK
#endif

/** extern function definition **/
extern int itx_check_model(void);

/** Gloval Function Definition **/
static int pcf8574_read(int chip, u_char *data);
static int pcf8574_write(int chip, u_char data);

/** global variable definition **/
static int _pcf8574_i2c_id=0;
static struct i2c_client *_pcf8574_client[2];
#if defined(PCF8574_ENABLE_SPINLOCK)
	static DEFINE_SPINLOCK(pcf8574_lock);
#endif
static int _model=0;
static int init_chips=0;

/**
	Functoin
**/
static inline int pcf8574_i2c_read(struct i2c_client *client, u_char *reg_data)
{
	int ret=0;

	if(client == NULL) {
		printk("%s PCF8574 i2c client null!!\n", __FUNCTION__);
		ret=-1;
		return ret;
	}

	// Data Read
	#if 0
		ret=(int)i2c_smbus_read_byte_data(client, reg_addr);
	#else
		ret=(int)i2c_smbus_read_byte(client);
		if(ret < 0) 	{
			printk("%s PCF8574 I2C Read  Error!! ret %d\n", __FUNCTION__, ret);
			return ret;
		}
	#endif

	*reg_data=ret;

	return 0;
}

static inline int pcf8574_i2c_write(struct i2c_client *client, u_char data)
{
	int ret=0;

	#if 0
		ret=i2c_smbus_write_byte_data(client, reg_addr, reg_data);
	#else
		ret=i2c_smbus_write_byte(client, data);
	#endif
	if(ret < 0) {
		printk("[PCF8574] I2C Write Error!!\n");
		return ret;
	}

	return ret;
}

static int pcf8574_read(int chip, u_char *data)
{
	int ret=0;
	#if defined(PCF8574_ENABLE_SPINLOCK)
		unsigned long flags;
	#endif
	struct i2c_client *client=NULL;

	#if defined(PCF8574_ENABLE_SPINLOCK)
		spin_lock_irqsave(&pcf8574_lock, flags);
	#endif

	if(chip == 0) {
		client=_pcf8574_client[0];
	}
	else {
		client=_pcf8574_client[1];
	}

	#if 0
		printk("%s line%d chip%d client_addr 0x%02x\n", __FUNCTION__, __LINE__, chip, client->addr);
	#endif
	ret=pcf8574_i2c_read(client, data);

	#if defined(PCF8574_ENABLE_SPINLOCK)
		spin_unlock_irqrestore(&pcf8574_lock, flags);
	#endif

	return ret;
}

static int pcf8574_write(int chip, u_char data)
{
	int ret=0;
	#if defined(PCF8574_ENABLE_SPINLOCK)
		unsigned long flags;
	#endif
	struct i2c_client *client=NULL;

	#if defined(PCF8574_ENABLE_SPINLOCK)
		spin_lock_irqsave(&pcf8574_lock, flags);
	#endif

	if(chip == 0)
		client=_pcf8574_client[0];
	else
		client=_pcf8574_client[1];

	#if 0
		printk("[PCF8574_W][DBG] %s line%d chip%d client_addr 0x%02x\n", __FUNCTION__, __LINE__, chip, client->addr);
	#endif
	ret=pcf8574_i2c_write(client, data);

	#if defined(PCF8574_ENABLE_SPINLOCK)
		spin_unlock_irqrestore(&pcf8574_lock, flags);
	#endif

	return ret;
}

int pcf8574_check_chip(void)
{
	struct i2c_client *client=NULL;

	client=_pcf8574_client[0];
	if(client == NULL) {
		return 0;
	}
	else {
		if((client->addr == 0x20) || (client->addr == 0x21)) {
			return 1;
		}
		else {
			return 0;
		}
	}
}
EXPORT_SYMBOL(pcf8574_check_chip);

static int pcf8574_open(struct inode *inode, struct file *filp)
{
	 return 0;
}

static int pcf8574_release(struct inode *inode, struct file *filp)
{
	printk("[PCF8574] release..\n");
	 return 0;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int pcf8574_ioctl(struct inode *inode, struct file *flip,
					   unsigned int cmd, unsigned long arg)
#else
static long pcf8574_ioctl(struct file *flip,
					   unsigned int cmd, unsigned long arg)
#endif
{
	int err=0, size=0;

	#if 0
		printk("%s called\n", __PRETTY_FUNCTION__);
	#endif
	if (_IOC_TYPE(cmd) != PCF8574_IOCTL_MAGIC)    return -EINVAL;
	if (_IOC_NR(cmd) >= PCF8574_IOCTL_MAXNR)      return -EINVAL;
	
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
		default:
			printk("%s Invalid cmd\n", __PRETTY_FUNCTION__);
			return -EINVAL;
	}

	return 0;
}

static int pcf8574_probe(struct i2c_client *client, const struct i2c_device_id *id)
{
	if(_pcf8574_i2c_id >= init_chips) {
		return 0;
	}

	dev_dbg(&client->dev, "%s\n", __func__);

	if (!i2c_check_functionality(client->adapter, I2C_FUNC_SMBUS_BYTE_DATA)) {
		return -EIO;
	}

	printk("[PCF8574] %s_attach: chip address 0x%x\n", I2C_NAME(client), client->addr);

	_pcf8574_client[_pcf8574_i2c_id] = client;

	_pcf8574_i2c_id++;

	return 0;
}

static struct i2c_device_id pcf8574_id[] = {
	{ "PCF8574_A", 0 },
	{ "PCF8574_B", 0 },
	{ }
};
MODULE_DEVICE_TABLE(i2c, pcf8574_id);

static struct i2c_driver _pcf8574_driver = {
	.driver = {
		.name       = "PCF8574_DRV",
	},
	.probe          = pcf8574_probe,
	#if 0
		.remove         = __exit_p(pcf8574_i2c_remove),
	#endif
	.id_table       = pcf8574_id,
};

static struct file_operations pcf8574_fops = {
	.owner      = THIS_MODULE,
	#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
		.ioctl		= pcf8574_ioctl,
	#else
		.unlocked_ioctl    = pcf8574_ioctl,
	#endif
	.open       = pcf8574_open,
	.release    = pcf8574_release,
};

static struct miscdevice pcf8574_dev = {
	.minor      = MISC_DYNAMIC_MINOR,
	.name       = "pcf8574dev",
	.fops       = &pcf8574_fops,
};

static int __init pcf8574_init(void)
{
	int ret=0;

	_model=itx_check_model();

	printk("[PCF8574] Driver Load..\n");
	printk("[PCF8574] %s\n", version.rcsversion);
	printk("[PCF8574] %s\n", version.rcstime);

	init_chips=2;

	ret = misc_register(&pcf8574_dev);
	if (ret)
	{
		printk("ERROR: could not register PCF8574 device module\n");
		goto drv_pcf8574_load_fail;
	}

	ret = i2c_add_driver(&_pcf8574_driver);
	if(ret != 0) {
		printk(KERN_ERR "Failed to register PCF8574 driver: %d\n", ret);

		if(_pcf8574_i2c_id == 0)
			goto drv_pcf8574_load_fail;
	}

	#if 0
		{
			int ret=0;

			ret=pcf8574_check_chip();
			printk("[PCF8574] is_chip[%d]\n", ret);
		}
	#endif

	printk("[PCF8574] Driver Load OK..\n");

	return 0;

drv_pcf8574_load_fail:
	printk("[PCF8574] Driver Load Fail..\n");
	misc_deregister(&pcf8574_dev);
	return -1;
}

static void __exit pcf8574_exit(void)
{
	misc_deregister(&pcf8574_dev);
	i2c_del_driver(&_pcf8574_driver);

	printk("[PCF8574] Driver Unload..\n");
}

void pcf8574_cntl_loopout(int ch, int is_enable)
{
	int chip=0, ch_convert=0, ch_real=0;
	static u_char data1=0, data2=0;
	u_char data=0;
	static int pcf8574_tbl_port[8] = {
		0, 1, 2, 3, 4, 5, 6, 7
	};
	static char dbg_chip_check=1;

	if(!pcf8574_check_chip()) {

		if(dbg_chip_check) {
			printk("[PCF8574_CNTL_LOOP][DBG] pcf8574 chip check error..\n");
			dbg_chip_check=0;
		}

		return ;
	}

	ch_real=ch;

	if((_model == HW_MODEL_UTM7G_16) || (_model == HW_MODEL_ANF8G_1648)) {
		if(ch < 8) {
			chip=1;
			ch=ch;
			ch_convert=pcf8574_tbl_port[ch];
			if(is_enable) {
				data1=(data1 | (1 << ch_convert));
			}
			else {
				data1=(data1 & ~(1 << ch_convert));
			}
			data=data1;
		}
		else {
			chip=0;
			ch=(ch % 8);
			ch_convert=pcf8574_tbl_port[ch];
			if(is_enable) {
				data2=(data2 | (1 << ch_convert));
			}
			else {
				data2=(data2 & ~(1 << ch_convert));
			}
			data=data2;
		}
	}
	else if(_model == HW_MODEL_UTM7G_08) {
		chip=0;
		ch=(ch % 8);
		ch_convert=pcf8574_tbl_port[ch];
		if(is_enable) {
			data2=(data2 | (1 << ch_convert));
		}
		else {
			data2=(data2 & ~(1 << ch_convert));
		}
		data=data2;
	}
	else if(_model == HW_MODEL_UTM7G_04) {
		chip=0;
		ch=(ch % 8);
		ch_convert=pcf8574_tbl_port[ch];
		if(is_enable) {
			data2=(data2 | (1 << ch_convert));
		}
		else {
			data2=(data2 & ~(1 << ch_convert));
		}
		data=data2;
	}
	else {
		return ;
	}

#if 0
	printk("[PCF8574_CNTL_LOOP][DBG] %s line%d chip%d ch%d data 0x%02x\n", __FUNCTION__, __LINE__, chip, ch, data);
#endif
#if 0
	pcf8574_read(chip, &data);		// -> Something Wrong!!
	printk("%s line%d Read  chip%d ch %d -> %d is_enable %d chip%d data 0x%02x\n", 
				__FUNCTION__, __LINE__, chip, ch_real, ch, is_enable, chip, data);
#endif
	pcf8574_write(chip, data);
#if 0
	printk("%s line%d Write ch%d chip%d ch %d -> %d is_enable %d chip%d data 0x%02x\n", 
				__FUNCTION__, __LINE__, ch_real, chip, ch, ch_convert, is_enable, chip, data);
#endif
}
EXPORT_SYMBOL(pcf8574_cntl_loopout);


module_init(pcf8574_init);
module_exit(pcf8574_exit);
