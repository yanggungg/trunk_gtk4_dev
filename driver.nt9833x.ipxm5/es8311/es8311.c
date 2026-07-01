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

#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#include <linux/miscdevice.h>

#include "es8311.h"

#define MODULE_NAME						"ES8311"
#define MODULE_VENDOR					"ITX security"
#define DOT								"."

#define MODULE_MAJOR					"1"
#define MODULE_MINOR					"0"
#define MODULE_BUILD					"001"

MODULE_DESCRIPTION("ES8311 Driver");
MODULE_AUTHOR("pakkhman");
MODULE_LICENSE("Dual BSD/GPL");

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

/** 
 * Gloval Variable Definition 
**/
static struct i2c_client *_es8311_client;

/**
 * Gloval Function Definition
 **/
static char es8311_i2c_read_byte(u_char addr, int *data);
static char es8311_i2c_write_byte(u_char addr, u_char data);
static void es8311_init_register(void);
static void es8311_init_system_set(void);
static void es8311_init_adc_gain(void);
static void es8311_init_dac_gain(void);
#if 0
static int es8311_init_i2s_sclk(void);
#endif
static int es8311_open(struct inode *inode, struct file *filp);
static int es8311_release(struct inode *inode, struct file *filp);
static int es8311_probe(struct i2c_client *client, const struct i2c_device_id *id);
#if 0
	static int __exit itx_edid_i2c_remove(struct i2c_client *i2c);
#endif

/**
 * Extern Function Definition
 **/

/**
 * Function Definition
 **/
char itx_edid_i2c_read_block(u_char SlaveAddr, u_char RegAddr, u_char NBytes, u_char *Data);
int itx_edid_hdmi_read_core(u_char *edid_data);
u_char itx_edid_i2c_read(struct i2c_client *client, u_char address);
void itx_edid_i2c_write(u_char devaddress, u_char address, u_char data);

/**
 * Function Start
 **/
static char es8311_i2c_read_byte(u_char addr, int *data)
{
	struct i2c_client *client = NULL;

	client = _es8311_client;
	if (client == NULL) {
		printk("[ES8311][RB] client is null..\n");
		return ES8311_DRV_FALSE;
	}

	*data=i2c_smbus_read_byte_data(client, addr);
	
	return ES8311_DRV_TRUE;
}

static char es8311_i2c_write_byte(u_char addr, u_char data)
{
	struct i2c_client *client = NULL;

	client = _es8311_client;
	if (client == NULL) {
		printk("[ES8311][WB] client is null..\n");
		return ES8311_DRV_FALSE;
	}

	i2c_smbus_write_byte_data(client, addr, data);

	return ES8311_DRV_TRUE;
}

static void es8311_init_register(void)
{
	es8311_i2c_write_byte(0x45, 0x00);
	es8311_i2c_write_byte(0x01, 0x30);
	es8311_i2c_write_byte(0x02, 0x00);
	es8311_i2c_write_byte(0x03, 0x10);
	es8311_i2c_write_byte(0x16, 0x24);
	es8311_i2c_write_byte(0x04, 0x10);
	es8311_i2c_write_byte(0x05, 0x00);
	es8311_i2c_write_byte(0x0b, 0x00);
	es8311_i2c_write_byte(0x0c, 0x00);
	es8311_i2c_write_byte(0x10, 0x1f);
	es8311_i2c_write_byte(0x11, 0x7f);
	es8311_i2c_write_byte(0x00, 0x80);	// Slave mode
}

static void es8311_init_system_set(void)
{
	es8311_i2c_write_byte(0x0d, 0x01);
	// clk on
	es8311_i2c_write_byte(0x01, 0x3f);
	es8311_i2c_write_byte(0x14, 0x10);	// pgagain modify


	es8311_i2c_write_byte(0x09, 0x0c);
	es8311_i2c_write_byte(0x0a, 0x0c);
	// sample rate 8kHz
	es8311_i2c_write_byte(0x02, 0xa0);
}

static void es8311_init_adc_gain(void)
{
	es8311_i2c_write_byte(0x13, 0x10);
	es8311_i2c_write_byte(0x0e, 0x02);
	es8311_i2c_write_byte(0x15, 0x40);
	es8311_i2c_write_byte(0x17, 0xca);	// adc volume gain +5.5db
	es8311_i2c_write_byte(0x1b, 0x0a);
	es8311_i2c_write_byte(0x1c, 0x6a);
}

static void es8311_init_dac_gain(void)
{
	es8311_i2c_write_byte(0x12, 0x01);
	es8311_i2c_write_byte(0x37, 0x48);
	es8311_i2c_write_byte(0x32, 0xbf);	// dac volume gain 0db
}

#if 0
static int es8311_init_i2s_sclk(void)
{
	void __iomem *addr_i2s=NULL;
	unsigned int *ptr=NULL;

	addr_i2s = (unsigned int *)ioremap(0xfa300004, SZ_4);
	if(addr_i2s == NULL) {
		printk("[ES8311] I2S remap fail..\n");
		return ES8311_DRV_FALSE;
	}
	ptr=(unsigned int *)addr_i2s;
	*ptr=0x7f000b; // SCLK_DIV 0x0 -> 0xb

	iounmap(addr_i2s);

	return ES8311_DRV_TRUE;
}
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
int es8311_ioctl(struct inode *inode, struct file *flip, unsigned int cmd, unsigned long arg)
#else
static long es8311_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
#endif
{
	int err=0, size=0;
	#if 0
		unsigned int __user *argp = (unsigned int __user *)arg;
	#endif

	dprintk(1, "%s called\n", __PRETTY_FUNCTION__);
	if (_IOC_TYPE(cmd) != ES8311_IOCTL_MAGIC)   {
		return -EINVAL;
	}
	if (_IOC_NR(cmd) >= ES8311_IOCTL_MAXNR)     {
		return -EINVAL;
	}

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
		case _IOC_NR(ES8311_I2C_READ):
		{
			struct es8311_data info;

			printk("[DRV_ES8311] I2C_READ\n");

			if(copy_from_user((void *)&info, (void *)arg, sizeof(info)))
				return -EFAULT;

			es8311_i2c_read_byte(info.addr, &info.data_rd);

			if(copy_to_user((void *)arg, (const void *)&info, sizeof(info)))
				return -EFAULT;
		}
		break;
		case _IOC_NR(ES8311_I2C_WRITE):
		{
			struct es8311_data info;

			printk("[DRV_ES8311] I2C_WRITE\n");

			if(copy_from_user((void *)&info, (void *)arg, sizeof(info)))
				return -EFAULT;
			
			es8311_i2c_write_byte(info.addr, info.data_wr);
		}
		break;
		default:
		{
			printk("invalid es8311 ioctl cmd\n");
			err = -1;
			break;
		}
	}

	return err;
}

static int es8311_probe(struct i2c_client *client, const struct i2c_device_id *id)
{
	dev_dbg(&client->dev, "%s\n", __func__);

	if (!i2c_check_functionality(client->adapter, I2C_FUNC_SMBUS_BYTE_DATA)) {
		return -EIO;
	}

	printk("%s_attach: chip address 0x%0x\n", I2C_NAME(client), client->addr);

	_es8311_client = client;

	return 0;
}

#if 0
static int __exit itx_edid_i2c_remove(struct i2c_client *i2c)
{
    kfree(i2c_get_clientdata(i2c));

    return 0;
}
#endif

static const struct i2c_device_id es8311_id[] = {
	{ "es8311", (ES8311_DEV_ADDR >> 1) },
	{ }
};
MODULE_DEVICE_TABLE(i2c, es8311_id);

static struct i2c_driver _es8311_driver = {
	.driver = {
		.name       = "drv_es8311",
	},
	.probe          = es8311_probe,
	#if 0
		.remove         = __exit_p(itx_edid_i2c_remove),
	#endif
	.id_table       = es8311_id,
};

static struct file_operations es8311_fops = {
   .owner              = THIS_MODULE,
	#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
   .ioctl     = es8311_ioctl,
	#else
   .unlocked_ioctl     = es8311_ioctl,
	#endif
   .open               = es8311_open,
   .release            = es8311_release,
};


static int es8311_open(struct inode *inode, struct file *filp)
{
	printk("[ES8311 Driver Open]\n");

	return 0;
}

static int es8311_release(struct inode *inode, struct file *filp)
{
	printk("[ES8311 Driver Release]\n");

	return 0;
}

static struct miscdevice es8311 = {
	.minor      = MISC_DYNAMIC_MINOR,
	.name       = "es8311",
	.fops       = &es8311_fops,
};

static int __init es8311_init(void)
{
	int ret=0;

	dprintk(0, "[ES8311 Driver Load]\n");
	dprintk(0, "[%s]\n", version.rcsversion);
	dprintk(0, "[%s]\n", version.rcstime);

	ret = misc_register(&es8311);
	if (ret) {
		printk("ERROR: could not register edid device module\n");
		goto drv_es8311_load_fail;
	}

	ret = i2c_add_driver(&_es8311_driver);
	if (ret != 0) {
		printk("Failed to register ES8311 I2C driver: %d\n", ret);
		goto drv_es8311_load_fail;
	}

	#if 0	// move to vg_boot.sh
		es8311_init_i2s_sclk();
	#endif
	es8311_init_register();
	es8311_init_system_set();
	es8311_init_adc_gain();
	es8311_init_dac_gain();

	printk("[ES8311 Driver Load OK]\n");

	return 0;

drv_es8311_load_fail:
	printk("[ES8311 Driver Load Fail]\n");
	return -1;
}

static void __exit es8311_exit(void)
{
	misc_deregister(&es8311);
	i2c_del_driver(&_es8311_driver);

	printk("%s driver rmmod OK\n", __FUNCTION__);
}

module_init(es8311_init);
module_exit(es8311_exit);


