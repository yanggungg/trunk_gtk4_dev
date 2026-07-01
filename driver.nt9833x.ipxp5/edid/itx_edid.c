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

#include "itx_edid.h"

#define MODULE_NAME						"ITX_EDID"
#define MODULE_VENDOR					"ITX security"
#define DOT								"."

#define MODULE_MAJOR					"1"
#define MODULE_MINOR					"0"
#define MODULE_BUILD					"001"

MODULE_DESCRIPTION("IPX EDID Driver");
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
#if 0
static dev_t _dev_number;
static struct class *edid_class = NULL;
struct cdev edid_cdev;
#endif
static u_char header[8] = {0x0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x0};
spinlock_t  edid_i2c_lock;
static int _edid_i2c_id=0;
static struct i2c_client *_edid_client[EDID_I2C_MAX];


/**
 * Gloval Function Definition
 **/
static char itx_edid_i2c_read_block(u_char SlaveAddr, u_char RegAddr, u_char NBytes, u_char *Data);
static void edid_read_vga(u_char *data_edid, int ext_edid_num);
static int itx_edid_read_vga(u_char *data_edid, int ext_edid_num, int *is_fail);
static int itx_edid_checksum(u_char *edid);
static int edid_open(struct inode *inode, struct file *filp);
static int edid_release(struct inode *inode, struct file *filp);
static int itx_edid_read_hdmi(u_char *data_edid, int ext_edid_num, int *is_fail);
static int itx_edid_probe(struct i2c_client *client, const struct i2c_device_id *id);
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

/*
 *  Get HDMI EDID RAW DATA
 *  For Hisilicon!!
*/
static int itx_edid_read_hdmi(u_char *data_edid, int ext_edid_num, int *is_fail)
{
#if 0
	void __iomem *hi_mux_base=0;
	u_char *addr_base=NULL;
	u_char *addr_mux147=NULL, *addr_mux148=NULL;

	hi_mux_base=ioremap(HI_MUX_CTRL_BASE, SZ_256);
	addr_base=(u_char *)hi_mux_base;
	
	addr_mux147=addr_base+HI_MUX_CTRL_REG147;
	addr_mux148=addr_base+HI_MUX_CTRL_REG148;

	addr_mux147=0x0;
	addr_mux148=0x0;

	itx_edid_hdmi_read_core(data_edid);

	addr_mux147=0x1;
	addr_mux148=0x1;

	iounmap(hi_mux_base);
#else
	printk("[DRV][EDID][HDMI] EDID Block!!\n");
	itx_edid_hdmi_read_core(data_edid);
#endif
	return EDID_TRUE;
}

int itx_edid_hdmi_read_core(u_char *edid_data)
{
	int edid_blk=0, ext_edid_num=0;

	for (edid_blk = 0; edid_blk < 2; edid_blk++) {
		itx_edid_i2c_read_block(EDID_ROM_ADDR, EDID_BLOCK_0_OFFSET + (EDID_BLOCK_SIZE * edid_blk),
							EDID_BLOCK_SIZE, edid_data + (EDID_BLOCK_SIZE * edid_blk));

		if (edid_blk == 0) {
			ext_edid_num = (edid_data[0x7e] > 4) ? 4 : edid_data[0x7e];

			if(!ext_edid_num)
				break;
		}
	}

	if (memcmp(edid_data, header, sizeof(header))) {
		printk("[DRV][EDID][HDMI] EDID Header Mismatch\n");
		return EDID_FALSE;
	}

	return EDID_TRUE;
}

u_char itx_edid_i2c_read(struct i2c_client *client, u_char address)
{
	int rxdata=0;

	spin_lock(&edid_i2c_lock);



	spin_unlock(&edid_i2c_lock);

	return rxdata;
}

static char itx_edid_i2c_read_block(u_char SlaveAddr, u_char RegAddr, u_char NBytes, u_char *Data)
{
	int i = 0;
	struct i2c_client *client = NULL;

	client = _edid_client[0];

	if (client == NULL) {
		printk("[DRV][EDID][I2C_RD] client is null!!\n");
		return 0;
	}

	for (i = 0; i < NBytes; i++) {
		Data[i] = i2c_smbus_read_byte_data(client, (RegAddr + i));
	}
	
	return 1;
}

static void edid_read_vga(u_char *data_edid, int ext_edid_num)
{
	itx_edid_i2c_read_block(EDID_ROM_ADDR, EDID_BLOCK_0_OFFSET, 
			EDID_BLOCK_SIZE * (ext_edid_num + 1), data_edid);
}

static int itx_edid_read_vga(u_char *data_edid, int ext_edid_num, int *is_fail)
{
	ext_edid_num = 0;
	edid_read_vga(data_edid, ext_edid_num);

	if (itx_edid_checksum(data_edid)) {
		printk("[DRV][EDID][VGA] EDID Checksum Ok!!!\n");

		// Read Extended edid
		ext_edid_num = (data_edid[EDID_EXT_FLAG] > EDID_EXT_MAX) ? EDID_EXT_MAX : data_edid[EDID_EXT_FLAG];
		if (ext_edid_num) {
			printk("[DRV][EDID][VGA] Have Extention Data [%d]\n", ext_edid_num);
			edid_read_vga(data_edid, ext_edid_num);
		}

		*is_fail=0;

		return EDID_RETURN_PASS;
	} else {
		printk("[DRV][EDID][VGA] EDID Checksum Fail!!!\n");
		*is_fail=1;

		return EDID_RETURN_FAIL;
	}
}

static int itx_edid_checksum(u_char *edid)
{
	u_char i=0, csum=0, all_null=0;

	for(i=0; i<EDID_LENGTH; i++) {
		csum += edid[i];
		all_null |= edid[i];
	}

	if (csum == 0x00 && all_null) {
		/* checksum passed, everything's good */
		return EDID_RETURN_PASS;
	} else
		return EDID_RETURN_FAIL;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
int edid_ioctl(struct inode *inode, struct file *flip, unsigned int cmd, unsigned long arg)
#else
static long edid_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
#endif
{
	int err=0, size=0;
	#if 0
		unsigned int __user *argp = (unsigned int __user *)arg;
	#endif

	dprintk(1, "%s called\n", __PRETTY_FUNCTION__);
	if (_IOC_TYPE(cmd) != EDID_IOCTL_MAGIC)   {
		return -EINVAL;
	}
	if (_IOC_NR(cmd) >= EDID_IOCTL_MAXNR)     {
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
		case _IOC_NR(EDID_GET_RAW_DATA_VGA):
		{
			struct edid_data info;

			printk("[DRV][EDID][I] EDID_GET_RAW_DATA_VGA Call\n");

			if(copy_from_user((void *)&info, (void *)arg, sizeof(info)))
				return -EFAULT;

			itx_edid_read_vga(info.raw_data, info.ext_edid, &info.is_fail);

			if(copy_to_user((void *)arg, (const void *)&info, sizeof(info)))
				return -EFAULT;
		}
		break;
		case _IOC_NR(EDID_GET_RAW_DATA_HDMI): // Not Supported...
		{
			struct edid_data info;

			printk("[DRV][EDID][I] EDID_GET_RAW_DATA_HDMI Call\n");

			if(copy_from_user((void *)&info, (void *)arg, sizeof(info)))
				return -EFAULT;

			itx_edid_read_hdmi(info.raw_data, info.ext_edid, &info.is_fail);

			if(copy_to_user((void *)arg, (const void *)&info, sizeof(info)))
				return -EFAULT;
		}
		break;
		default:
		{
			printk("[DRV][EDID] invalid edid ioctl cmd\n");
			err = -1;
			break;
		}
	}

	return err;
}

static int itx_edid_probe(struct i2c_client *client, const struct i2c_device_id *id)
{
	dev_dbg(&client->dev, "%s\n", __func__);

	if (!i2c_check_functionality(client->adapter, I2C_FUNC_SMBUS_BYTE_DATA))
		return -EIO;

	if(_edid_i2c_id >= EDID_I2C_MAX)
		return -EIO;
	else
		printk("[DRV][EDID] %s_attach: chip address 0x%0x\n", I2C_NAME(client), client->addr);

	_edid_client[_edid_i2c_id] = client;

	_edid_i2c_id++;

	return 0;
}

#if 0
static int __exit itx_edid_i2c_remove(struct i2c_client *i2c)
{
    kfree(i2c_get_clientdata(i2c));

    return 0;
}
#endif

static const struct i2c_device_id itx_edid_id[] = {
	{ "VGA_EDID", (EDID_ROM_ADDR >> 1) },
	{ }
};
MODULE_DEVICE_TABLE(i2c, itx_edid_id);

static struct i2c_driver _itx_edid_driver = {
	.driver = {
		.name       = "drv_edid",
	},
	.probe          = itx_edid_probe,
	#if 0
		.remove         = __exit_p(itx_edid_i2c_remove),
	#endif
	.id_table       = itx_edid_id,
};

static struct file_operations edid_fops = {
   .owner              = THIS_MODULE,
	#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
   .ioctl     = edid_ioctl,
	#else
   .unlocked_ioctl     = edid_ioctl,
	#endif
   .open               = edid_open,
   .release            = edid_release,
};


static int edid_open(struct inode *inode, struct file *filp)
{
	printk("[DRV][EDID] Driver Open..\n");

	return 0;
}

static int edid_release(struct inode *inode, struct file *filp)
{
	printk("[DRV][EDID] Driver Release..\n");

	return 0;
}

static struct miscdevice edid_dev = {
	.minor      = MISC_DYNAMIC_MINOR,
	.name       = "edid",
	.fops       = &edid_fops,
};

static int __init edid_init(void)
{
	int ret=0;

	dprintk(0, "[DRV][EDID] Driver Load..\n");
	dprintk(0, "[DRV][EDID] %s\n", version.rcsversion);
	dprintk(0, "[DRV][EDID] %s\n", version.rcstime);

	ret = misc_register(&edid_dev);
	if (ret) {
		printk("[DRV][EDID] ERROR: could not register edid device module\n");
		goto drv_edid_load_fail;
	}

	spin_lock_init(&edid_i2c_lock);

	ret = i2c_add_driver(&_itx_edid_driver);
	if (ret != 0) {
		printk("[DRV][EDID] Failed to register EDID I2C driver: %d\n", ret);

		if(_edid_i2c_id == 0)
			goto drv_edid_load_fail;
	}

	printk("[DRV][EDID] Driver Load OK..\n");

	#if 0
		{
			struct edid_data info;
			info.ext_edid=0;

			itx_edid_read_vga(info.raw_data, info.ext_edid, &info.is_fail);
//			itx_edid_read_hdmi(info.raw_data, info.ext_edid, &info.is_fail);
		}
	#endif

	return 0;

drv_edid_load_fail:
	printk("[DRV][EDID] Driver Load Fail..\n");
	return -1;
}

static void __exit edid_exit(void)
{
	i2c_del_driver(&_itx_edid_driver);
	#if 0
		unregister_chrdev_region(_dev_number, 1);
		device_destroy(edid_class, _dev_number);
		class_destroy(edid_class);
	#endif
	misc_deregister(&edid_dev);

	printk("[DRV][EDID] driver rmmod OK\n");
}

module_init(edid_init);
module_exit(edid_exit);


