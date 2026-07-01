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

#include "chipdump.h"

MODULE_DESCRIPTION("IPX GENNUM DRIVER");
MODULE_AUTHOR("pakkhman");
MODULE_LICENSE("Dual BSD/GPL");

struct versioninfo_t {
	const char *id;
	const char *vendor;
	const char *version;
	const char *time;
	const char *vermagic;
};

static struct versioninfo_t version = {
	"$model: " MODULE_NAME " $",
	"$vendor: " MODULE_VENDOR " $",
	"$version: " MODULE_MAJOR DOT MODULE_MINOR DOT MODULE_BUILD " $",
	"$buildtime: " __DATE__" "__TIME__ " $",
	"$magic: " VERMAGIC_STRING " $"
};


static int debug=0;
module_param(debug, int, 0);
MODULE_PARM_DESC(debug, "Debug level (0-1)");

static unsigned int start=0, end=0;
module_param(start, uint, 0);
module_param(end, uint, 0);
MODULE_PARM_DESC(start, "Start Address");
MODULE_PARM_DESC(end, "End Address");

/** gloval variable definition **/
struct chipdump_timer {
	struct timer_list timer;
	unsigned int addr_start;
	unsigned int addr_end;
	void __iomem * addr_remap_start;
	void __iomem * addr_remap_end;
	unsigned int dump_len;
};

struct chipdump_timer timer;

#if !(LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35))
	static dev_t _dev_number;
	static struct class *chipdump_class = NULL;
	struct cdev chipdump_cdev;
#else
	#if defined(USE_DEV_ALLOC)
		static dev_t _dev_number;
	#endif
#endif
static u_int _chipdump_polling_interval=0;


/** gloval function definition **/
static void chipdump_timer_func(unsigned long arg);
static void chipdump_register_kerneltimer(struct chipdump_timer *pdata, unsigned long interval);
static unsigned int chipdump_get_remap_size(unsigned int size);


/**
	Frunction Start
**/
static void chipdump_register_kerneltimer(struct chipdump_timer *pdata, unsigned long interval)
{
	init_timer(&pdata->timer);
	pdata->timer.expires    = get_jiffies_64() + interval;
	pdata->timer.data       = (unsigned long)pdata;
	pdata->timer.function   = chipdump_timer_func;
	add_timer(&pdata->timer);
}

static void chipdump_timer_func(unsigned long arg)
{
	struct chipdump_timer *pdata= NULL;
	u_int len=0, *addr_remap=0, addr=0;

	if (arg) {
		pdata = (struct chipdump_timer *)arg;

		dprintk(1, "Start[0x%08x] End[0x%08x] Dump Length[0x%08x]", 
						(u_int)pdata->addr_remap_start, (u_int)pdata->addr_remap_end, pdata->dump_len);

		addr_remap=(u_int *)pdata->addr_remap_start;
		addr=pdata->addr_start;
		for(len=0; len<(pdata->dump_len / sizeof(unsigned int)); len++)
		{
			if((len % 4) == 0)
				dprintk(1, "\n0x%08x --> 0x%08x    : ", addr, (u_int)(addr_remap+len));

			dprintk(1, "0x%08x ", *(addr_remap+len));
			addr+=sizeof(unsigned int);
		}
		dprintk(1, "\n\n");
	}

	chipdump_register_kerneltimer(pdata, CHIPDUMP_POLLING_INTERVAL(_chipdump_polling_interval));
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int chipdump_ioctl(struct inode *inode, struct file *flip,
			unsigned int cmd, unsigned long arg)
#else
static long chipdump_ioctl(struct file *flip,
			unsigned int cmd, unsigned long arg)
#endif
{
	int err, size;

	dprintk(1, "chipdump_ioctl called\n");

	if (_IOC_TYPE(cmd) != CHIPDUMP_IOCTL_MAGIC)   return -EINVAL;
	if (_IOC_NR(cmd) >= CHIPDUMP_IOCTL_MAXNR)     return -EINVAL;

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

	switch (_IOC_NR(cmd)) {
		case _IOC_NR(CHIPDUMP_REG_RD_BYTE):
		{
			void __iomem * addr_remap;
			u_int addr_user=0, *addr=NULL;

			if(copy_from_user((void *)&addr_user, (void *)arg, size))
					 return -EFAULT;

			#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
				addr_remap=(u_int *)ioremap(addr_user, SZ_1K);
			#else
				addr_remap=(u_int *)ioremap(addr_user, SZ_16);
			#endif
			addr=(u_int *)addr_remap;

			dprintk(0, "** DRV MSG ** CHIPDUMP_RD_BYTE Ioctl.. Addr[0x%08x -> 0x%08x] : [0x%08x]\n", 
								addr_user, (u_int)addr_remap, *addr);

			iounmap(addr_remap);
		}
		break;
		case _IOC_NR(CHIPDUMP_REG_RD_LENGTH):
		{
			struct chipdump_info_rd info;
			void __iomem * addr_io;
			u_int addr=0, *addr_remap=NULL, len=0;

			if(copy_from_user((void *)&info, (void *)arg, size))
				 return -EFAULT;

			if((info.length == 0) || ((info.length % sizeof(unsigned int)) != 0))
			{
				dprintk(0, "** DRV MSG ** CHIPDUMP_RD_LENGTH Ioctl.. Wrong Align Length\n");
				return -EFAULT;
			}

			addr_io=(u_int *)ioremap(info.addr, chipdump_get_remap_size(info.length));
			addr_remap=(u_int *)addr_io;
			addr=info.addr;

			dprintk(0, "** DRV MSG ** CHIPDUMP_RD_LENGTH Addr[0x%08x -> 0x%08x] READ_Length[0x%08x]\n", 
								info.addr, (u_int)addr_remap, info.length);
			for(len=0; len<(info.length / sizeof(unsigned int)); len++)
			{
				if((len % 4) == 0)
					dprintk(0, "\n0x%08x --> 0x%08x    : ", addr, (u_int)(addr_remap+len));

				dprintk(0, "0x%08x ", *(addr_remap+len));
				addr+=sizeof(unsigned int);
			}
			dprintk(0, "\n\n");
		
			iounmap(addr_remap);
		}
		break;
		default:
			dprintk(1, "Invalid cmd\n");
			return -EINVAL;
	}

	return 0;
}

static unsigned int chipdump_get_remap_size(unsigned int size)
{
	unsigned int size_remap=0;

	#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
		if(size < SZ_1K)
			size_remap=SZ_1K;
		else if(size < SZ_64K)
			size_remap=SZ_64K;
		else if(size < SZ_128K)
			size_remap=SZ_128K;
		else if(size < SZ_256K)
			size_remap=SZ_256K;
	#else
		if(size < SZ_512)
			size_remap=SZ_512;
	#endif
	else if(size < SZ_512K)
		size_remap=SZ_512K;
	else if(size < SZ_1M)
		size_remap=SZ_1M;
	else if(size < SZ_2M)
		size_remap=SZ_2M;
	else if(size < SZ_4M)
		size_remap=SZ_4M;
	else if(size < SZ_8M)
		size_remap=SZ_8M;
	else if(size < SZ_16M)
		size_remap=SZ_16M;
	else if(size < SZ_32M)
		size_remap=SZ_32M;
	#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
		else
			size_remap=SZ_32M;
	#else
		else if(size < SZ_48M)
			size_remap=SZ_48M;
		else
			size_remap=SZ_48M;
	#endif
	
	return size_remap;
}

static int chipdump_open(struct inode *inode, struct file *filp)
{
	return 0;
}


static int chipdump_release(struct inode *inode, struct file *filp)
{
	return 0;
}

static struct file_operations chipdump_fops = {
	.owner      = THIS_MODULE,
	.open       = chipdump_open,
	#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
		.ioctl      = chipdump_ioctl,
	#else
		.unlocked_ioctl     = chipdump_ioctl,
	#endif
	#if 0
		.read       = chipdump_read,
		.poll       = chipdump_poll,
	#endif
	.release    = chipdump_release,
};

static int __init chipdump_init(void)
{
	int is_timer_enable=0;
	unsigned int length=0;
	#if !(LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35))
		struct device *class_dev;
	#endif

	dprintk(0, "[Chipdump Driver Load]\n");
	dprintk(0, "[%s]\n", version.version );
	dprintk(0, "[%s]\n", version.time);

	dprintk(0, "[start[0x%08x] end[0x%08x]]\n", start, end);

	#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
		#if defined(USE_DEV_ALLOC)
			if(alloc_chrdev_region(&_dev_number, 0, 1, CHIPDUMP_DEV_NAME) < 0)
			{
				printk(KERN_DEBUG "Can't register device\n");
				goto drv_load_fail;
			}
			else
				dprintk(0, "MAJOR[%d] MINOR[%d]\n", MAJOR(_dev_number), MINOR(_dev_number));

			if(register_chrdev(MAJOR(_dev_number), CHIPDUMP_DEV_NAME, &chipdump_fops) < 0)
			{
				printk(KERN_DEBUG "Can't register device\n");
				goto drv_load_fail;
			}
		#else
			if(register_chrdev(CHIPDUMP_DEV_MAJOR, CHIPDUMP_DEV_NAME, &chipdump_fops) < 0)
			{
				printk(KERN_DEBUG "Can't register device\n");
				goto drv_load_fail;
			}
		#endif
	#else
		if(alloc_chrdev_region(&_dev_number, 0, 1, CHIPDUMP_DEV_NAME) < 0)
		{
			printk(KERN_DEBUG "Can't register device\n");
			goto drv_load_fail;
		}
		else
			dprintk(0, "MAJOR[%d] MINOR[%d]\n", MAJOR(_dev_number), MINOR(_dev_number));

		chipdump_class = class_create(THIS_MODULE, CHIPDUMP_DEV_NAME);

		if(chipdump_class == NULL)
		{
			dprintk(0, "[Class Create Fail!!]\n");
			unregister_chrdev_region(_dev_number, 1); 
			return -1;
		}

		cdev_init(&chipdump_cdev, &chipdump_fops);
		chipdump_cdev.owner = THIS_MODULE;

		if(cdev_add(&chipdump_cdev, _dev_number, 1))
		{
			dprintk(0, "[Chipdump cdev add fail!]\n");
			goto drv_load_fail;
		}

		class_dev = device_create(chipdump_class, NULL, _dev_number, NULL, CHIPDUMP_DEV_NAME);
		if(IS_ERR(class_dev))
		{
			cdev_del(&chipdump_cdev);
			dprintk(0, "[Chipdump class_dev fail!]\n");
			goto drv_load_fail;
		}
	#endif

	timer.addr_start=start;
	timer.addr_end=end;
	length=(end - start);

	if(length <= 0)
	{
		dprintk(0, "length fail!! length[%d]\n", length);

		is_timer_enable=CHIPDUMP_FALSE;
	}
	else
	{
		timer.dump_len=length;

		timer.addr_remap_start=(u_int *)ioremap(start, chipdump_get_remap_size(timer.dump_len));
		if(timer.addr_remap_start == NULL)
		{
			dprintk(0, "ioremap fail!!\n");
			goto drv_load_fail;
		}
		timer.addr_remap_end=(u_int *)ioremap(end, chipdump_get_remap_size(timer.dump_len));
		if(timer.addr_remap_end == NULL)
		{
			dprintk(0, "ioremap fail!!\n");
			goto drv_load_fail;
		}
		
		is_timer_enable=CHIPDUMP_TRUE;
	}

	if(debug == 0)
		is_timer_enable=CHIPDUMP_FALSE;

	_chipdump_polling_interval=100;
	if(is_timer_enable)
		chipdump_register_kerneltimer(&timer, CHIPDUMP_POLLING_INTERVAL(_chipdump_polling_interval));

	dprintk(0, "[Chipdump Driver Load OK]\n");

	return 0;

drv_load_fail:

	dprintk(0, "[Chipdump Driver Load Fail]\n");
	return -1;
}

static void __exit chipdump_exit(void)
{
	iounmap(timer.addr_remap_start);
	iounmap(timer.addr_remap_end);

	del_timer(&timer.timer);
	#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
		#if defined(USE_DEV_ALLOC)
			unregister_chrdev_region(_dev_number, 1);
		#endif
		unregister_chrdev(CHIPDUMP_DEV_MAJOR, CHIPDUMP_DEV_NAME);
	#else
		unregister_chrdev_region(_dev_number, 1);
		device_destroy(chipdump_class, _dev_number);
		class_destroy(chipdump_class);
	#endif

	dprintk(0, "Chipdump Driver Remove OK\n");
}

module_init(chipdump_init);
module_exit(chipdump_exit);

