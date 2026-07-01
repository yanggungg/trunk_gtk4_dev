#include <linux/version.h>
#include <linux/module.h>
#include <linux/init.h>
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
#include <linux/slab.h>

#include <linux/mm.h>
#include <linux/signal.h>
#include <asm/pgtable.h>
#include <asm/page.h>
#include <asm/segment.h>

#include <linux/time.h>
#include <linux/preempt.h>

#include <linux/i2c.h>
#include <linux/i2c-dev.h>

#include <linux/vermagic.h>
#include <linux/ioport.h>

#include <linux/cdev.h>
#include <linux/platform_device.h>

#include <asm/unistd.h>

#include "ip804.h"
#include "itx_common.h"
#include "itx_hw.h"

#include <linux/i2c.h>
#include <linux/i2c-dev.h>

static struct semaphore i2c_sem;

#define MODULE_NAME 		"ip804"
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

MODULE_DESCRIPTION("IPX ip804 Driver");
MODULE_AUTHOR("pakkhman");
MODULE_LICENSE("Dual BSD/GPL");

/** static function definition **/
static int ip804_i2c_write(struct i2c_client *client, u_char cmd, u_char data);
static void ip804_i2c_read(struct i2c_client *client, u_char cmd, u_char *data);
static void ip804_set_page(struct i2c_client *client, int page);
static void ip804_init_device(void);
static int ip804_port_write(struct i2c_client *client, IP804_DATA_INFO *winfo);
static void ip804_port_status_read(struct i2c_client *client, IP804_INFO *info);
static void ip804_get_port_info(IP804_PORT_INFO *port_info);
static int ip804_port_onoff(struct i2c_client *client, int prot, int is_on);
static void ip804_chip_identification(IP804_CHIP_INFO *info);

/** extern function definition **/

/** function definition **/
/** extern variable definition **/

/** global variable definition **/
struct ip804 {
	struct timer_list timer;
};

static struct i2c_driver _ip804_driver;
static struct i2c_client *_ip804_client[2] = {NULL,NULL};
static dev_t dev_number;
static struct class *ip804_class = NULL;
struct cdev ip804_cdev;
static int _model_type=0;
static int _num_ch=0;
static int _total_dev=0;
static int _version=0;

/**
	Function Start
**/
static struct i2c_client *ip804_select_chip_by_port(int port_num)
{
		int chip = port_num / _num_ch;

		if(chip >= _total_dev)
		{
			printk("[%s] Out of range Port %d!!\n", __FUNCTION__, port_num);
			return _ip804_client[_total_dev -1];
		}
		else
			return _ip804_client[chip];
}
static int ip804_i2c_write(struct i2c_client *client, u_char cmd, u_char data)
{
	int ret = 0;
	
	if (client) {
		down(&i2c_sem);
		if((ret = i2c_smbus_write_byte_data(client, cmd, data)) < 0)
			printk("[%s] IP80X I2C Write Error!! ret[%d]\n", __FUNCTION__, ret);
		up(&i2c_sem);
	} else {
		printk("[%s] NULL Client!!\n", __FUNCTION__);
		ret = 0;
	}
	msleep(100);
	return ret;
}

static void ip804_i2c_read(struct i2c_client *client, u_char cmd, u_char *data)
{
	if (client) {
		down(&i2c_sem);
		*data = i2c_smbus_read_byte_data(client, cmd);
		up(&i2c_sem);
	} else {
		printk("[%s] NULL Client!!\n", __FUNCTION__);
	}
	msleep(100);
}

static void ip804_set_page(struct i2c_client *client, int page)
{
	ip804_i2c_write(client, 0x00, page << 6);
}

static void ip804_reset(struct i2c_client *client)
{
	IP804_DATA_INFO dinfo;

	ip804_set_page(client, 1);
	
	dinfo.port = 0;
	dinfo.command = 0x02;
	dinfo.data = 0x1;
	ip804_port_write(client, &dinfo);
}

static void ip804_set_mode(struct i2c_client *client, u_char mode)
{
	IP804_DATA_INFO dinfo;

	ip804_set_page(client, 0);

	dinfo.port = 0;
	dinfo.command = 0x25;
	dinfo.data = mode;
	ip804_port_write(client, &dinfo);
}

static void ip804_set_auto_ivt_poll(struct i2c_client *client)
{
	IP804_DATA_INFO dinfo;

	ip804_set_page(client, 0);

	dinfo.port = 0;
	dinfo.command = 0xe3;
	dinfo.data = 0x6a;
	ip804_port_write(client, &dinfo);
}

static void ip804_set_dc_threshold(struct i2c_client *client)
{
	IP804_DATA_INFO dinfo;
	u_char port = 0;

	ip804_set_page(client, 0);

	for (port = 0; port < _num_ch; port++) {
		dinfo.port = 0;
		dinfo.data = 0x5;
		if (_num_ch == 4) {
			dinfo.command = 0x18 + port;
		} else {
			dinfo.command = 0x14 + port;
		}
		ip804_port_write(client, &dinfo);
	}
}

static void ip804_init_device()
{
	u_int port = 0;
	u_char chip = 0;
	struct i2c_client *client = NULL;
	printk("[%s] Called\n", __FUNCTION__);
	
	for(chip = 0; chip < _total_dev; chip++)
	{
		client = _ip804_client[chip];

		for (port = 0; port < _num_ch; port++) {
			ip804_port_onoff(client, port, 1);
		}
	}
	
}

static int ip804_port_write(struct i2c_client *client, IP804_DATA_INFO *info)
{
	u_int ret = 0;

	ret = ip804_i2c_write(client, info->command, info->data);

	if (ret >= 0) {
		return 1;
	} else {
		printk("[%s] ret = 0x%x\n", __FUNCTION__, ret);
		return 0;
	}
}

static void ip804_port_read(struct i2c_client *client, IP804_DATA_INFO *info)
{
	ip804_i2c_read(client, info->command, &info->data);
}

static u_int ip804_get_current_nA(u_int data)
{
	u_int temp = 0, current_nA = 0;
	int i = 0;
	
	for (i = 11, temp = 500000000; i >= 0; i--) {
		if (((data >> i) & 0x1) == 1) {
			current_nA += temp;
		}

		temp /= 2;
	}

	return current_nA;
}

static u_int ip804_get_voltage_uV(u_int data)
{
	u_int temp = 0, temp1 = 0, voltage_uV = 0;
	int i = 0;
	
	voltage_uV = ((data >> 4) & 0xff) * 1000000;
	temp1 = (data & 0xf);

	for (i = 3, temp = 500000; i >= 0; i--) {
		if (((temp1 >> i) & 0x1) == 1) {
			voltage_uV += temp;
		}

		temp /= 2;
	}

	return voltage_uV;
}

static void ip804_port_status_read(struct i2c_client *client, IP804_INFO *info)
{
	IP804_DATA_INFO dinfo, dinfo1;
	u_int temp = 0, current_nA = 0, power_status = 0;
	u_char port = 0;
	
	port = info->reserved;
		
	ip804_set_page(client, 1);

	dinfo.port = port;
	dinfo1.port = port;

	dinfo.command = 0x82;

	ip804_port_read(client, &dinfo);
	power_status = dinfo.data;

	// captainnn get power status
	if(info->is_discovery == 0x4427){
		info->is_discovery = power_status;	
	}
	else{
		if (((power_status >> port) & 0x1) == 1) {
			info->is_discovery = 1;
		} else {
			info->is_discovery = 0;
			info->current_mA = 0;
			info->voltage = 0;
			info->consumption = 0;
		}

		if (info->is_discovery == 1) {
			ip804_set_page(client, 0);

			dinfo.command = 0xa0 + (port * 2);
			ip804_port_read(client, &dinfo);

			dinfo1.command = 0xa0 + (port * 2) + 1;
			ip804_port_read(client, &dinfo1);
			temp = (dinfo.data << 8) | dinfo1.data;

			current_nA = ip804_get_current_nA(temp);
			info->current_mA = current_nA / 1000000;

			info->voltage = 48; 

			info->consumption = (info->current_mA * info->voltage);
		}

		printk("[%s] %s port = %d info->is_discovery = %d\n", __FUNCTION__, client->name, port, info->is_discovery);
		printk("[%s] %s port = %d info->current_mA = %d\n", __FUNCTION__, client->name, port, info->current_mA);
		printk("[%s] %s port = %d info->voltage = %d\n", __FUNCTION__, client->name, port, info->voltage);
		printk("[%s] %s port = %d info->consumption = %d\n", __FUNCTION__, client->name, port, info->consumption);

		/* FOR CHECK POWER EVENT REGISTER */
		ip804_set_page(client, 1);

		dinfo.command = 0x70 + port;
		dinfo.port = port;
		ip804_port_read(client, &dinfo);

		printk("[%s] %s port = %d Power Event Reg = 0x%x\n", __FUNCTION__, client->name, port, dinfo.data);
	}
}

static void ip804_get_port_info(IP804_PORT_INFO *port_info)
{
	int port = 0;
	int chip = 0;
	
	for (chip = 0; chip < _total_dev; chip++)
	{
		for (port = 0; port < _num_ch; port++) {
			port_info->info[port+(chip * _num_ch)].reserved = port;
			ip804_port_status_read(_ip804_client[chip], &port_info->info[port + (chip * _num_ch)]);
		}
	}
}

static int ip804_port_onoff(struct i2c_client *client, int port, int is_on)
{
	IP804_DATA_INFO dinfo;
	u_char ret = 0;
	
	ip804_set_page(client, 1);

	if (is_on == 0) {
		dinfo.data = 0x0;
	} else {
		dinfo.data = 0x1;
	}

	dinfo.port = port;
	dinfo.command = 0x98 + port;

	if (ip804_port_write(client, &dinfo) == 1) {
		printk("[%s] %s port = %d is_on = %d OK\n", __FUNCTION__, client->name, port, is_on);
		ret = 1;
	} else {
		printk("[%s] %s port = %d is_on = %d Fail\n", __FUNCTION__, client->name, port, is_on);
		ret = 0;
	}

	if ((is_on == 1) && (_version ==1)) {
		dinfo.data = 0x80;
		dinfo.command = 0x90 + port;
		ip804_port_write(client, &dinfo);
	} 

	return ret;
}

static void ip804_chip_identification(IP804_CHIP_INFO *info)
{
	IP804_DATA_INFO dinfo;
	u_char chip = 0;

	dinfo.port = 0;
	dinfo.command = 0x00;
	for(chip = 0; chip < _total_dev; chip++)
	{
		ip804_port_read(_ip804_client[chip], &dinfo);
		// total_dev 2
		if (chip == 0) {
			if ((dinfo.data & 0x7) != 0x4) {
				info->id[chip] = dinfo.data;
				info->is_connected[chip] = 0;
			} else {
				info->id[chip] = dinfo.data;
				info->is_connected[chip] = 1;
			}
		} else if (chip == 1) {
			if ((dinfo.data & 0x7) != 0x5) {
				info->id[chip] = dinfo.data;
				info->is_connected[chip] = 0;
			} else {
				info->id[chip] = dinfo.data;
				info->is_connected[chip] = 1;
			}
		}
	}
}

static int ip804_open(struct inode *inode, struct file *filp)
{
	return 0;
}

static int ip804_release(struct inode *inode, struct file *filp)
{
	return 0;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int ip804_ioctl(struct inode *inode, struct file *flip,
					   unsigned int cmd, unsigned long arg)
#else
static long ip804_ioctl(struct file *flip,
					   unsigned int cmd, unsigned long arg)
#endif
{
	int err=0, size=0;

	if (_IOC_TYPE(cmd) != IP804_IOCTL_MAGIC)    return -EINVAL;
	if (_IOC_NR(cmd) >= IP804_IOCTL_MAXNR)      return -EINVAL;
	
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
		case _IOC_NR(IP804_GET_INFO):
		{
			IP804_PORT_INFO port_info;

			memset(&port_info, 0x0, sizeof(IP804_PORT_INFO));
			ip804_get_port_info(&port_info);

			if(copy_to_user((void *)arg, (const void *)&port_info, (unsigned long)size))
				return -EFAULT;
		}
		break;
		case _IOC_NR(IP804_GET_INFO_PORT):
		{
			IP804_INFO port;
			int tmpPort = 0;
			memset(&port, 0x0, sizeof(IP804_INFO));
			if (copy_from_user((void *)&port, (void *)arg, size))
				return -EFAULT;
			tmpPort = port.reserved;
			port.reserved %= _num_ch;
			ip804_port_status_read(ip804_select_chip_by_port(tmpPort), &port);
			port.reserved = tmpPort;
			
			if (copy_to_user((void *)arg, (const void *)&port, size))
				return -EFAULT;
		}
		break;		
		case _IOC_NR(IP804_WRITE):
		{
			IP804_DATA_INFO dinfo;
		
			memset(&dinfo, 0x0, sizeof(IP804_DATA_INFO));
			if (copy_from_user((void *)&dinfo, (void *)arg, size)) {
				return -EFAULT;
			}
			ip804_port_write(ip804_select_chip_by_port(dinfo.port),&dinfo);
		}
		break;
		case _IOC_NR(IP804_PORT_ON):
		{
			IP804_PORT_ONOFF port_onoff;

			if (copy_from_user((void *)&port_onoff, (void *)arg, size)) {
				return -EFAULT;
			}
			
			if (ip804_port_onoff(ip804_select_chip_by_port(port_onoff.port), (port_onoff.port % _num_ch), 1) == 1) {
				port_onoff.is_fail = 0;
			} else {
				port_onoff.is_fail = 1;
			}
			
			if (copy_to_user((void *)arg, (const void *)&port_onoff, (unsigned long)size)) {
				return -EFAULT;
			}
		}
		break;
		case _IOC_NR(IP804_PORT_OFF):
		{
			IP804_PORT_ONOFF port_onoff;

			if (copy_from_user((void *)&port_onoff, (void *)arg, size)) {
				return -EFAULT;
			}

			if (ip804_port_onoff(ip804_select_chip_by_port(port_onoff.port), (port_onoff.port % _num_ch), 0) == 1) {
				port_onoff.is_fail = 0;
			} else {
				port_onoff.is_fail = 1;
			}

			if (copy_to_user((void *)arg, (const void *)&port_onoff, (unsigned long)size)) {
				return -EFAULT;
			}
		}
		break;
		case _IOC_NR(IP804_REG_READ):
		{
			IP804_DATA_INFO dinfo;

			memset(&dinfo, 0x0, sizeof(IP804_DATA_INFO));

			if(copy_from_user((void *)&dinfo, (void *)arg, size))
				return -EFAULT;

			ip804_port_read(ip804_select_chip_by_port(dinfo.port), &dinfo);
	
			if (copy_to_user((void *)arg, (const void *)&dinfo, (unsigned long)size))
				return -EFAULT;

		}
		break;
		case _IOC_NR(IP804_GET_CHIP_INFORMATION):
		{
			IP804_CHIP_INFO info;
			
			memset(&info, 0x0, sizeof(IP804_CHIP_INFO));
			
			ip804_chip_identification(&info);

			if (copy_to_user((void *)arg, (const void *)&info, (unsigned long)size))
				return -EFAULT;
		}
		break;
		case _IOC_NR(IP804_SET_AUTO_MODE):
		{
		}
		break;
		case _IOC_NR(IP804_RESET):
		{
			ip804_init_device();
		}
		break;
		default:
			return -EINVAL;
	}

	return 0;
}

static struct file_operations ip804_fops = {
		.owner      = THIS_MODULE,
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
		.ioctl		= ip804_ioctl,
#else
		.unlocked_ioctl    = ip804_ioctl,
#endif
		.open       = ip804_open,
		.release    = ip804_release,
};

static int ip804_probe(struct i2c_client *client, const struct i2c_device_id *id)
{
	struct ip804 *ip804;
	u_char ip804_id = 0;
	int retry_cnt = 0;

	_model_type = itx_check_model();

	if (!i2c_check_functionality(client->adapter, I2C_FUNC_SMBUS_BYTE_DATA)) {
		return -EIO;
	}
	
	ip804 = kzalloc(sizeof(struct ip804), GFP_KERNEL);
	if (!ip804) {
		return -ENOMEM;
	}

	i2c_set_clientdata(client, ip804);

	//_model_type == HW_MODEL_IPXP4CE_1648 || _model_type == HW_MODEL_IPXM4CE_1648
	while(1)
	{
		ip804_i2c_read(client, 0x00, &ip804_id);
		if ((ip804_id & 0x7) == 0x5)
		{
			_ip804_client[1] = client;
					break;
		}
		else if ((ip804_id & 0x7) == 0x4)
		{
			_ip804_client[0] = client;
					break;
		}
		else
		{
			if( retry_cnt > 5 )
				goto drv_ip804_fail;
			retry_cnt++;
			printk("[%s] Probe retry %d\n",__FUNCTION__, retry_cnt);
			msleep(100);
		}
	}		

	printk("[%s] ip804_id = 0x%x Probe Ok!!\n", __FUNCTION__, ip804_id);
	
	return 0;

drv_ip804_fail:
	printk("[%s] ip804_id = 0x%x Probe Fail!!\n", __FUNCTION__, ip804_id);
	kfree(ip804);

	return -ENODEV;
}

static int __exit ip804_i2c_remove(struct i2c_client *i2c)
{
	kfree(i2c_get_clientdata(i2c));

	return 0;
}

static const struct i2c_device_id ip804_id[] = {
#if 0
	{ "ip804", 0},
#else
	{ "ip804", (0xA8 >> 1)},
#endif
	{ "ip804_second", (0xAA >> 1)},
	{ }
};
MODULE_DEVICE_TABLE(i2c, ip804_id);

static const struct i2c_device_id ip808A_id[] = {
#if 0
	{ "ip804", 0},
#else
	{ "ip808", (0xE8 >> 1)},
#endif
	{ "ip808_second", (0xEA >> 1)},
	{ }
};
MODULE_DEVICE_TABLE(i2c, ip808A_id);

static struct i2c_driver _ip804_driver = {
	.driver = {
		.name       = "pse-ip804",
	},
	.probe          = ip804_probe,
	.remove         = __exit_p(ip804_i2c_remove),
	.id_table       = ip804_id,
};

static struct i2c_driver _ip808A_driver = {
	.driver = {
		.name       = "pse-ip808",
	},
	.probe          = ip804_probe,
	.remove         = __exit_p(ip804_i2c_remove),
	.id_table       = ip808A_id,
};

static int __init ip804_init(void)
{
	int ret=0;
	struct device *class_dev;

	printk("[%s] Driver Load Start\n", __FUNCTION__);
	printk("[%s] %s\n", __FUNCTION__, version.rcsversion);
	printk("[%s] %s\n", __FUNCTION__, version.rcstime);

	_model_type = itx_check_model();
	_version = itx_get_ip808_ver();
	
	printk("[%s] Sema init\n", __FUNCTION__);
	sema_init(&i2c_sem, 1);
	
	if (alloc_chrdev_region(&dev_number, 0, 1, IP804_DEV_NAME) < 0) {
		printk("[%s] Can't register device\n", __FUNCTION__);
		goto drv_ip804_load_fail;
	}

	ip804_class = class_create(THIS_MODULE, IP804_DEV_NAME);

	cdev_init(&ip804_cdev, &ip804_fops);
	ip804_cdev.owner = THIS_MODULE;
	
	if (cdev_add(&ip804_cdev, dev_number, 1)) {
		printk("[%s] Bad cdev add\n", __FUNCTION__);
		goto drv_ip804_load_fail;
	}

	class_dev = device_create(ip804_class, NULL, dev_number, NULL, IP804_DEV_NAME);

	if (IS_ERR(class_dev)) {
		cdev_del(&ip804_cdev);
		goto drv_ip804_load_fail;
	}

	if(_version == 1){
		ret = i2c_add_driver(&_ip804_driver);
		if (ret != 0) {
			printk("[%s] Failed to register ret = %d\n", __FUNCTION__, ret);

			goto drv_ip804_load_fail;
		}
	}
	else{
		ret = i2c_add_driver(&_ip808A_driver);
		if (ret != 0) {
			printk("[%s] Failed to register ret = %d\n", __FUNCTION__, ret);

			goto drv_ip804_load_fail;
		}
	}
	
	//printk("_ip804_client %x %x \n",_ip804_client[0],_ip804_client[1]);
	
	_num_ch = itx_check_active_ch();

	// 16ch, 32ch
	_total_dev = 2;
	_num_ch = 8;//_num_ch/2;
	
	ip804_reset(_ip804_client[0]);
	ip804_set_mode(_ip804_client[0], 0xff);
	ip804_set_auto_ivt_poll(_ip804_client[0]);
	if(_version ==1)
		ip804_set_dc_threshold(_ip804_client[0]);
	
	 if(_total_dev == 2){
		ip804_reset(_ip804_client[1]);
		ip804_set_mode(_ip804_client[1], 0xff);
		ip804_set_auto_ivt_poll(_ip804_client[1]);
		if(_version ==1)
			ip804_set_dc_threshold(_ip804_client[1]);
	 }
	
	printk("[%s] _model_type = %d _ch = %d ver = %d \n", __FUNCTION__, _model_type, _num_ch, _version);

	ip804_init_device();

	printk("[%s] Driver Load OK\n", __FUNCTION__);

	return 0;

drv_ip804_load_fail:
	unregister_chrdev_region(dev_number, 1);
	device_destroy(ip804_class, dev_number);
	class_destroy(ip804_class);

	ret = -1;

	printk("[%s] Driver Load FAIL\n", __FUNCTION__);

	return ret;
}

static void __exit ip804_exit(void)
{
	unregister_chrdev_region(dev_number, 1);
	device_destroy(ip804_class, dev_number);
	class_destroy(ip804_class);
	i2c_del_driver(&_ip804_driver);

	printk("[%s] Driver Remove OK\n", __FUNCTION__);
}

module_init(ip804_init);
module_exit(ip804_exit);
