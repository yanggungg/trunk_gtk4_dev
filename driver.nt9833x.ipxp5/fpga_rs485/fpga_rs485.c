/****************************************************************************
*  (c) COPYRIGHT 2008  ITXSecurity                                          *
*                                                                           *
*  ALL RIGHT RESERVED                                                       *
*                                                                           *
*  ITXSecurity Systemsoftware2 team                                         *
*                                                                           *
* ***************************************************************************

  REVISION HISTORY:

  Date        Version  Name            Description
  ___________ _______  _______________ _____________________________________
  09/01/2008  0.1      Hosik Yoon      Created

  ..........................................................................

  DESCRIPTION:
  SD 통신을 통하여 FPGA로 uart 통신 설정 및 데이터를 읽기,쓰기 작업을 하면
  FPGA 에서 uart 통신을 하고 디바이스 드라이버에서 데이터 값을 읽어 옴
  인터럽트핀은 연결되어 있지 않음
  쓰기 작업은 쓰기작업이 요청되는 즉시 수행하며
  읽기 작업은 일정 시간마다 work queue 가 실행 되어 값이 왔는지를 체크하여 실행

  디폴트 baud rate 는 9600이고 FPGA_RS485_IOCRL_REG_INIT ioctl을 호출 할 때에도
  9600 으로 설정 됨

  ..........................................................................
*/
#include <linux/version.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>

#include <linux/fs.h>
#include <linux/errno.h>
#include <linux/types.h>
#include <linux/fcntl.h>

#include <linux/wait.h>
#include <linux/workqueue.h>
#include <linux/timer.h>
#include <linux/poll.h>

#include <linux/i2c.h>
#include <linux/i2c-dev.h>

#include <asm/uaccess.h>
#include <asm/io.h>
#include <linux/vermagic.h>

#include <linux/cdev.h>
#include <linux/platform_device.h>

#include "fpga_rs485.h"
#include "../pannel/spi_atmh.h"

#define USE_DEV_ALLOC

#define MODULE_NAME					"FPGA_RS485"
#define MODULE_VENDOR				"ITX security"
#define DOT							"."

#define MODULE_MAJOR				"1"
#define MODULE_MINOR				"01"
#define MODULE_BUILD				"002"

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

static int debug = 0;
module_param(debug, int, 0);
MODULE_PARM_DESC(debug, "Debug level (0-1)");

#define dprintk(num, format, args...) \
	do { \
		if (debug >= num) \
			printk(format, ##args); \
	} while (0)

DECLARE_WAIT_QUEUE_HEAD(fpga_rs485_WaitQueue_Read_Minor0);
DECLARE_WAIT_QUEUE_HEAD(fpga_rs485_WaitQueue_Read_Minor1);

/** Global Variable Definition **/
#if defined(USE_DEV_ALLOC)
	static dev_t dev_number;
	static dev_t dev_number_minor1;
	static struct class *_fpga_rs485_class = NULL;
	static struct class *_fpga_rs485_class_minor1 = NULL;
	struct cdev _fpga_rs485_cdev;
	struct cdev _fpga_rs485_cdev_minor1;
#endif

struct fpga_rs485_info_st{
	struct timer_list timer;
	struct work_struct  fpga_rs485_bh;
	struct workqueue_struct *work_queue;
};
static struct fpga_rs485_info_st _fpga_rs485_info;

static char fpga_rs485_reg[8];
static int fpga_rs485_module_use_count = 0;
static int _fpga_rs485_baudrate_minor0 = 9600;
static int _fpga_rs485_baudrate_minor1 = 9600;

static u_char fpga_rs485_ReadQ[FPGA_RS485_READ_MAX];
static ulong fpga_rs485_ReadQCount=0;
static ulong fpga_rs485_ReadQHead=0;
static ulong fpga_rs485_ReadQTail=0;

static u_char fpga_rs485_ReadQ_Minor1[FPGA_RS485_READ_MAX];
static ulong fpga_rs485_ReadQCount_Minor1=0;
static ulong fpga_rs485_ReadQHead_Minor1=0;
static ulong fpga_rs485_ReadQTail_Minor1=0;

/** Extern Function Definition **/
extern void SPI_write(u_short addr, u_char *data, u_int length, int spi_cs, int spi_type);
extern void SPI_read(u_short addr, u_char *data, u_int length, int spi_cs, int spi_type);

/** Static Function Definition **/
static void fpga_rs485_register_kerneltimer(struct fpga_rs485_info_st *info, unsigned long interval);
static void fpga_rs485_workq_bh(struct work_struct *arg);
static int fpga_rs485_init(void);
static void fpga_rs485_exit(void);
static int fpga_rs485_open(struct inode *inode, struct file *filp);
static int fpga_rs485_open_minor0(struct inode *inode, struct file *filp);
static int fpga_rs485_open_minor1(struct inode *inode, struct file *filp);
static ssize_t fpga_rs485_read_minor0(struct file *file, char *buffer, size_t count, loff_t * ppos);
static ssize_t fpga_rs485_read_minor1(struct file *file, char *buffer, size_t count, loff_t * ppos);
static ssize_t fpga_rs485_write_minor0(struct file *file, const char *buffer, size_t count, loff_t *ppos);
static ssize_t fpga_rs485_write_minor1(struct file *file, const char *buffer, size_t count, loff_t *ppos);
static int fpga_rs485_release_minor0(struct inode *inode, struct file *filp);
static int fpga_rs485_release_minor1(struct inode *inode, struct file *filp);
static u_int fpga_rs485_poll_minor0(struct file *file, poll_table *wait);
static u_int fpga_rs485_poll_minor1(struct file *file, poll_table *wait);
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
	static int fpga_rs485_ioctl_minor0(struct inode *inode, struct file *filp, u_int cmd, ulong arg);
	static int fpga_rs485_ioctl_minor1(struct inode *inode, struct file *filp, u_int cmd, ulong arg);
#else
	static long fpga_rs485_ioctl_minor0(struct file *filp, u_int cmd, ulong arg);
	static long fpga_rs485_ioctl_minor1(struct file *filp, u_int cmd, ulong arg);
#endif
static void fpga_rs485_timer_func(ulong arg);
static void fpga_rs485_uart_init(void);
static void fpga_rs485_uart_minor1_init(void);

/**
	Function Start
**/
static struct file_operations fpga_rs485_fops = {
	.owner		= THIS_MODULE,
	.open		= fpga_rs485_open,
};

static struct file_operations fpga_rs485_fops_minor0 = {
	.owner		= THIS_MODULE,
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
	.ioctl		= fpga_rs485_ioctl_minor0,
#else
	.unlocked_ioctl     = fpga_rs485_ioctl_minor0,
#endif
	.open		= fpga_rs485_open_minor0,
	.write		= fpga_rs485_write_minor0,
	.read		= fpga_rs485_read_minor0,
	.poll		= fpga_rs485_poll_minor0,
	.release	= fpga_rs485_release_minor0,
};

static struct file_operations fpga_rs485_fops_minor1 = {
	.owner		= THIS_MODULE,
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
	.ioctl		= fpga_rs485_ioctl_minor1,
#else
	.unlocked_ioctl     = fpga_rs485_ioctl_minor1,
#endif
	.open		= fpga_rs485_open_minor1,
	.write		= fpga_rs485_write_minor1,
	.read		= fpga_rs485_read_minor1,
	.poll		= fpga_rs485_poll_minor1,
	.release	= fpga_rs485_release_minor1,
};

static int fpga_rs485_init(void)
{
#if defined(USE_DEV_ALLOC)
	struct device *class_dev_minor0;
	struct device *class_dev_minor1;
#endif

	dprintk(0, "[FPGA_RS485 Driver Load]\n");
	dprintk(0, "[%s]\n", version.rcsversion );
	dprintk(0, "[%s]\n", version.rcstime);

	fpga_rs485_module_use_count += 1;
#if defined(USE_DEV_ALLOC)
	if(alloc_chrdev_region(&dev_number, 0, 1, FPGA_RS485_DEV_NAME_MINOR0) < 0)
	{
		printk(KERN_DEBUG "Can't register device\n");
		goto fpga_rs485_fail;
	}
	else
		dprintk(1, "MAJOR[%d] MINOR[%d]\n", MAJOR(dev_number), MINOR(dev_number));


	_fpga_rs485_class = class_create(THIS_MODULE, FPGA_RS485_DEV_NAME_MINOR0);

	cdev_init(&_fpga_rs485_cdev, &fpga_rs485_fops);
	_fpga_rs485_cdev.owner = THIS_MODULE;

	if(cdev_add(&_fpga_rs485_cdev, dev_number, 1))
	{
		dprintk(0, "[FPGA_RS485 Minor0 add fail!]\n");
		goto fpga_rs485_fail;
	}
	class_dev_minor0 = device_create(_fpga_rs485_class, NULL, dev_number, NULL, FPGA_RS485_DEV_NAME_MINOR0);
	if(IS_ERR(class_dev_minor0))
	{
		cdev_del(&_fpga_rs485_cdev);
		dprintk(0, "[FPGA_RS485 class_dev_minor0 fail!]\n");
		goto fpga_rs485_fail;
	}

	dev_number_minor1=MKDEV(MAJOR(dev_number), 1);
	if(register_chrdev_region(dev_number_minor1, 1, FPGA_RS485_DEV_NAME_MINOR1) < 0)
	{
		printk(KERN_DEBUG "Can't register device\n");
		goto fpga_rs485_dealloc_minor0;
	}
	else
		dprintk(1, "MAJOR[%d] MINOR[%d]\n", MAJOR(dev_number_minor1), MINOR(dev_number_minor1));

	_fpga_rs485_class_minor1 = class_create(THIS_MODULE, FPGA_RS485_DEV_NAME_MINOR1);

	cdev_init(&_fpga_rs485_cdev_minor1, &fpga_rs485_fops_minor1);
	_fpga_rs485_cdev.owner = THIS_MODULE;

	if(cdev_add(&_fpga_rs485_cdev_minor1, dev_number_minor1, 1))
	{
		dprintk(0, "[FPGA_RS485 Minor1 add fail!]\n");
		goto fpga_rs485_dealloc_minor0;
	}
	class_dev_minor1 = device_create(_fpga_rs485_class_minor1, NULL, dev_number_minor1, NULL, FPGA_RS485_DEV_NAME_MINOR1);
	if(IS_ERR(class_dev_minor1))
	{
		cdev_del(&_fpga_rs485_cdev_minor1);
		dprintk(0, "[Fpga_rs485 class_dev_minor1 fail!]\n");
		goto fpga_rs485_dealloc_minor0;
	}
#else
	if(register_chrdev(FPGA_RS485_DEV_MAJOR, FPGA_RS485_DEV_NAME_MINOR1, &fpga_rs485_fops) < 0)
		goto fpga_rs485_fail;
#endif

	_fpga_rs485_info.work_queue=create_workqueue("rs485q");
	if(_fpga_rs485_info.work_queue==NULL)
	{
		dprintk(0, "** FPGA RS485 WorkQ Create Fail!! **\n");
		#if defined(USE_DEV_ALLOC)
			goto fpga_rs485_dealloc_minor1;
		#else
			goto fpga_rs485_fail;
		#endif
	}
	INIT_WORK(&_fpga_rs485_info.fpga_rs485_bh, (void*)fpga_rs485_workq_bh);

	fpga_rs485_uart_init();
	fpga_rs485_uart_minor1_init();

	fpga_rs485_register_kerneltimer(&_fpga_rs485_info, FPGA_RS485_POLLING_INTERVAL(1));

	dprintk(0, "[FPGA_RS485 Driver Load OK]\n");

	return 0;

#if defined(USE_DEV_ALLOC)
fpga_rs485_dealloc_minor1:
	unregister_chrdev_region(dev_number_minor1, 1);
	device_destroy(_fpga_rs485_class_minor1, dev_number_minor1);
	class_destroy(_fpga_rs485_class_minor1); 
fpga_rs485_dealloc_minor0:
	unregister_chrdev_region(dev_number, 1);
	device_destroy(_fpga_rs485_class, dev_number);
	class_destroy(_fpga_rs485_class); 
#endif

fpga_rs485_fail:
	dprintk(0, "[Device Register Fail!!!]\n");
	dprintk(0, "[FPGA_RS485 Driver Load FAIL]\n");
	return -EINVAL;
}

static void fpga_rs485_exit(void)
{
	fpga_rs485_module_use_count = fpga_rs485_module_use_count - 1;

	del_timer(&_fpga_rs485_info.timer);

	flush_workqueue(_fpga_rs485_info.work_queue);
	destroy_workqueue(_fpga_rs485_info.work_queue);

	#if defined(USE_DEV_ALLOC)
		unregister_chrdev_region(dev_number, 1);
		device_destroy(_fpga_rs485_class, dev_number);
		class_destroy(_fpga_rs485_class); 
	#else
		unregister_chrdev( FPGA_RS485_DEV_MAJOR, FPGA_RS485_DEV_NAME );
	#endif

	dprintk(0, "FPGA RS485 Driver Removed\n");
}

static int fpga_rs485_open(struct inode *inode, struct file *filp)
{
	switch ( MINOR(inode->i_rdev) )
	{
		case 0 : filp->f_op = &fpga_rs485_fops_minor0;      // uart1
			dprintk(1, "[FPGA_RS485_OPEN] Uart1\n");
		break;
		case 1 : filp->f_op = &fpga_rs485_fops_minor0;      // uart2
			dprintk(1, "[FPGA_RS485_OPEN] Uart2\n");
		break;
	}

	if ( filp->f_op && filp->f_op->open )
	{
		return filp->f_op->open(inode, filp);
	}

	return 0;
}

static int fpga_rs485_open_minor0(struct inode *inode, struct file *filp)
{
	dprintk(1, "[FPGA RS485 Open]\n");
	return 0;
}

static int fpga_rs485_open_minor1(struct inode *inode, struct file *filp)
{
	dprintk(1, "[FPGA RS485 Open]\n");
	return 0;
}

static ssize_t fpga_rs485_read_minor0(struct file *file, char *buffer, size_t count, loff_t * ppos)
{
	int ret_val=0, realmax=0, loop=0;
	u_char user_write_buf[100];
	
	if ((!fpga_rs485_ReadQCount) && (file->f_flags & O_NONBLOCK))
		return -EAGAIN;

	if(!access_ok(VERIFY_WRITE, (void *)buffer, count))
	{
		dprintk(0, "** DRV MSG ** FPGA RS485 Read Verify Check Error\n");
		return -EFAULT;
	}

	ret_val=wait_event_interruptible(fpga_rs485_WaitQueue_Read_Minor0, fpga_rs485_ReadQCount);
	if(ret_val)
		return ret_val;

	realmax = 0;

	if (fpga_rs485_ReadQCount) {
		if(fpga_rs485_ReadQCount <= count)
			realmax = fpga_rs485_ReadQCount;
		else
			realmax = count;

		for (loop = 0; loop < realmax; loop++) {
			user_write_buf[loop] = fpga_rs485_ReadQ[fpga_rs485_ReadQTail];

			dprintk(1, "[%s]read val=0x%x\n",__FUNCTION__,user_write_buf[loop]);

			fpga_rs485_ReadQTail = (fpga_rs485_ReadQTail + 1) & (FPGA_RS485_READ_MAX-1);
			fpga_rs485_ReadQCount--;
		}

		if(copy_to_user( (void *)buffer, (const void *)user_write_buf, (ulong)realmax))
			return -EFAULT;
	}

	return realmax;
}

static ssize_t fpga_rs485_read_minor1(struct file *file, char *buffer, size_t count, loff_t * ppos)
{
	int ret_val=0, realmax=0, loop=0;
	u_char user_write_buf[100];
	
	if ((!fpga_rs485_ReadQCount_Minor1) && (file->f_flags & O_NONBLOCK))
		return -EAGAIN;

	if(!access_ok(VERIFY_WRITE, (void *)buffer, count))
	{
		dprintk(0, "** DRV MSG ** FPGA RS485 Read Verify Check Error\n");
		return -EFAULT;
	}

	ret_val=wait_event_interruptible(fpga_rs485_WaitQueue_Read_Minor1, fpga_rs485_ReadQCount_Minor1);
	if(ret_val)
		return ret_val;

	realmax = 0;

	if (fpga_rs485_ReadQCount_Minor1) {
		if(fpga_rs485_ReadQCount_Minor1 <= count)
			realmax = fpga_rs485_ReadQCount_Minor1;
		else
			realmax = count;

		for (loop = 0; loop < realmax; loop++) {
			user_write_buf[loop] = fpga_rs485_ReadQ_Minor1[fpga_rs485_ReadQTail_Minor1];

			dprintk(1, "[%s]read val=0x%x\n",__FUNCTION__,user_write_buf[loop]);

			fpga_rs485_ReadQTail_Minor1 = (fpga_rs485_ReadQTail_Minor1 + 1) & (FPGA_RS485_READ_MAX-1);
			fpga_rs485_ReadQCount_Minor1--;
		}

		if(copy_to_user( (void *)buffer, (const void *)user_write_buf, (ulong)realmax))
			return -EFAULT;
	}

	return realmax;
}

static ssize_t fpga_rs485_write_minor0(struct file *file, const char *buffer, size_t count, loff_t *ppos)
{
	u_int write_value = 0;
	int i=0, write_count=0;
	u_char write_buf[100];
	u_char buf;

	if(!access_ok(VERIFY_READ, (void *)buffer, count))
	{
		dprintk(0, "[%s] VERIFY_READ Error!!!\n", __FUNCTION__);
		return -EFAULT;
	}
	
	while(1)
	{
		if((write_count % 100) ==  0)
		{
			if((count-write_count) > 100)
			{
				if(copy_from_user((void *)write_buf, (void *)buffer+write_count, 100))
					return -EFAULT;
			}
			else
			{
				if(copy_from_user((void *)write_buf, (void *)buffer+write_count, count-write_count))
					return -EFAULT;
			}
		}

		for(i=0; i<100; i++)
		{
			write_value = write_buf[i];

			if(i == 0)
			{
				SPI_read(FPGA_RS485_UART0_BASE + LSR, (u_char *)&buf, 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

				while(!(buf & 0x40))
					SPI_read(FPGA_RS485_UART0_BASE + LSR, (u_char *)&buf, 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);
			}

			SPI_write(FPGA_RS485_UART0_BASE + THR, (u_char *)&write_value, 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

			dprintk(1, "[%s] write value=0x%02x\n", __FUNCTION__, write_value);
			write_count++;

			if ( write_count == count )
				return count;
		}
	}
}

static ssize_t fpga_rs485_write_minor1(struct file *file, const char *buffer, size_t count, loff_t *ppos)
{
	u_int write_value = 0;
	int i=0, write_count=0;
	u_char write_buf[100];
	u_char buf;

	if(!access_ok(VERIFY_READ, (void *)buffer, count))
	{
		dprintk(0, "[%s] VERIFY_READ Error!!!\n", __FUNCTION__);
		return -EFAULT;
	}
	
	while(1)
	{
		if((write_count % 100) ==  0)
		{
			if((count-write_count) > 100)
			{
				if(copy_from_user((void *)write_buf, (void *)buffer+write_count, 100))
					return -EFAULT;
			}
			else
			{
				if(copy_from_user((void *)write_buf, (void *)buffer+write_count, count-write_count))
					return -EFAULT;
			}
		}

		for(i=0; i<100; i++)
		{
			write_value = write_buf[i];

			if(i == 0)
			{
				SPI_read(FPGA_RS485_UART1_BASE + LSR, (u_char *)&buf, 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

				while(!(buf & 0x40))
					SPI_read(FPGA_RS485_UART1_BASE + LSR, (u_char *)&buf, 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);
			}

			SPI_write(FPGA_RS485_UART1_BASE + THR, (u_char *)&write_value, 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

			dprintk(1, "[%s] write value=0x%02x\n", __FUNCTION__, write_value);
			write_count++;

			if ( write_count == count )
				return count;
		}
	}
}

static int fpga_rs485_release_minor0(struct inode *inode, struct file *filp)
{
	dprintk(1, "[FPGA RS485 Driver Minor0 Released]\n");

	return 0;
}

static int fpga_rs485_release_minor1(struct inode *inode, struct file *filp)
{
	dprintk(1, "[FPGA RS485 Driver Minor1 Released]\n");

	return 0;
}

static u_int fpga_rs485_poll_minor0(struct file *file, poll_table *wait)
{
	u_int mask = 0;

	dprintk(1,"[%s] entered\n",__FUNCTION__);
	poll_wait(file, &fpga_rs485_WaitQueue_Read_Minor0, wait);

	if (fpga_rs485_ReadQCount) mask |= POLLIN | POLLRDNORM;

	return mask;
}

static u_int fpga_rs485_poll_minor1(struct file *file, poll_table *wait)
{
	u_int mask = 0;

	dprintk(1,"[%s] entered\n",__FUNCTION__);
	poll_wait(file, &fpga_rs485_WaitQueue_Read_Minor1, wait);

	if (fpga_rs485_ReadQCount_Minor1) mask |= POLLIN | POLLRDNORM;

	return mask;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int fpga_rs485_ioctl_minor0(struct inode *inode, struct file *filp, u_int cmd, ulong arg)
#else
static long fpga_rs485_ioctl_minor0( struct file *filp, u_int cmd, ulong arg )
#endif
{
	int size=0, err=0;

	dprintk(1, "[%s] cmd = %d\n",__FUNCTION__, cmd);

	if ( _IOC_TYPE(cmd) != FPGA_RS485_IOCTL_MAGIC )	return -EINVAL;
	if ( _IOC_NR(cmd)	>= FPGA_RS485_IOCTL_MAXNR )	return -EINVAL;

	size = _IOC_SIZE(cmd);

	if (size) {
		err = 0;
		if (_IOC_DIR(cmd) & _IOC_READ)
			err = access_ok(VERIFY_WRITE, (void *)arg, size);
		else if (_IOC_DIR(cmd) & _IOC_WRITE)
			err = access_ok(VERIFY_READ, (void *)arg, size);

		if(!err) return err;
	}

	switch ( cmd )
	{
		case FPGA_RS485_IOCRL_SET_BAUDRATE: {
			u_int val = 0;
			if(copy_from_user((void *)&val, (void *)arg, size))
				return -EFAULT;
			dprintk(1, "[FPGA_RS485_IOCRL_SET_BAUDRATE Ioctl Baudrate -> %d]\n", val);

			switch ( val ) {
				case FPGA_RS485_BAUDRATE_2400:
					_fpga_rs485_baudrate_minor0 = 2400;
				break;
				case FPGA_RS485_BAUDRATE_4800:
					_fpga_rs485_baudrate_minor0 = 4800;
				break;
				case FPGA_RS485_BAUDRATE_9600:
					_fpga_rs485_baudrate_minor0 = 9600;
				break;
				case FPGA_RS485_BAUDRATE_14400:
					_fpga_rs485_baudrate_minor0 = 14400;
				break;
				case FPGA_RS485_BAUDRATE_19200:
					_fpga_rs485_baudrate_minor0 = 19200;
				break;
				case FPGA_RS485_BAUDRATE_38400:
					_fpga_rs485_baudrate_minor0 = 38400;
				break;
				case FPGA_RS485_BAUDRATE_57600:
					_fpga_rs485_baudrate_minor0 = 57600;
				break;
				case FPGA_RS485_BAUDRATE_115200:
					_fpga_rs485_baudrate_minor0 = 115200;
				break;

				default:
					dprintk(1, "[Unknown Baudrate]\n");
					return -EINVAL;
			}

			fpga_rs485_uart_init();
			fpga_rs485_ReadQCount = 0;
			fpga_rs485_ReadQHead = 0;
			fpga_rs485_ReadQTail = 0;
		}
		break;

		case FPGA_RS485_IOCRL_GET_BAUDRATE:
		{
			u_int val=0;
			val = _fpga_rs485_baudrate_minor0;

			dprintk(1, "** DRV MSG ** FPGA_RS485_IOCRL_GET_BAUDRATE Ioctl.. Cur Baudrate[%d]\n", _fpga_rs485_baudrate_minor0);
			if(copy_to_user((void *)arg, (const void *)&val, (ulong)size))
				return -EFAULT;
		}
		break;

		case FPGA_RS485_IOCRL_REG_INIT:
		{
			_fpga_rs485_baudrate_minor0 = 9600;
			fpga_rs485_uart_init();
			fpga_rs485_ReadQCount = 0;
			fpga_rs485_ReadQHead = 0;
			fpga_rs485_ReadQTail = 0;
		}
		break;

		case FPGA_RS485_IOCRL_READQ_FREE:
		{
			fpga_rs485_ReadQCount = 0;
			fpga_rs485_ReadQHead = 0;
			fpga_rs485_ReadQTail = 0;
		}
		break;
		default :
		{
			printk("Unknown Command!!\n");
		}
	}
	
	return 0;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int fpga_rs485_ioctl_minor1(struct inode *inode, struct file *filp, u_int cmd, ulong arg)
#else
static long fpga_rs485_ioctl_minor1( struct file *filp, u_int cmd, ulong arg )
#endif 
{
	int size=0, err=0;
	
	dprintk(1, "[%s] cmd = %d\n",__FUNCTION__, cmd);
	
	if ( _IOC_TYPE(cmd) != FPGA_RS485_IOCTL_MAGIC ) return -EINVAL;
	if ( _IOC_NR(cmd)   >= FPGA_RS485_IOCTL_MAXNR ) return -EINVAL;
	
	size = _IOC_SIZE(cmd);
	
	if (size) {
		err = 0;
		if (_IOC_DIR(cmd) & _IOC_READ)
			err = access_ok(VERIFY_WRITE, (void *)arg, size);
		else if (_IOC_DIR(cmd) & _IOC_WRITE)
			err = access_ok(VERIFY_READ, (void *)arg, size);

		if(!err) return err;
	}
	
	switch ( cmd )
	{
		case FPGA_RS485_IOCRL_SET_BAUDRATE: {
			u_int val = 0;
			if(copy_from_user((void *)&val, (void *)arg, size))
				return -EFAULT;
			dprintk(1, "[FPGA_RS485_MINOR1_IOCRL_SET_BAUDRATE Ioctl Baudrate -> %d]\n", val);

			switch ( val ) {
				case FPGA_RS485_BAUDRATE_2400:
					_fpga_rs485_baudrate_minor1 = 2400;
				break;
				case FPGA_RS485_BAUDRATE_4800:
					_fpga_rs485_baudrate_minor1 = 4800;
				break;
				case FPGA_RS485_BAUDRATE_9600:
					_fpga_rs485_baudrate_minor1 = 9600;
				break;
				case FPGA_RS485_BAUDRATE_14400:
					_fpga_rs485_baudrate_minor1 = 14400;
				break;
				case FPGA_RS485_BAUDRATE_19200:
					_fpga_rs485_baudrate_minor1 = 19200;
				break;
				case FPGA_RS485_BAUDRATE_38400:
					_fpga_rs485_baudrate_minor1 = 38400;
				break;
				case FPGA_RS485_BAUDRATE_57600:
					_fpga_rs485_baudrate_minor1 = 57600;
				break;
				case FPGA_RS485_BAUDRATE_115200:
					_fpga_rs485_baudrate_minor1 = 115200;
				break;

				default:
					dprintk(1, "[Unknown Baudrate]\n");
					return -EINVAL;
			}

			fpga_rs485_uart_minor1_init();
			fpga_rs485_ReadQCount_Minor1 = 0;
			fpga_rs485_ReadQHead_Minor1 = 0;
			fpga_rs485_ReadQTail_Minor1 = 0;
		}
		break;

		case FPGA_RS485_IOCRL_GET_BAUDRATE:
		{
			u_int val=0;
			val = _fpga_rs485_baudrate_minor1;

			dprintk(1, "** DRV MSG ** FPGA_RS485_IOCRL_GET_BAUDRATE Ioctl.. Cur Baudrate[%d]\n", _fpga_rs485_baudrate_minor1);
			if(copy_to_user((void *)arg, (const void *)&val, (ulong)size))
				return -EFAULT;
		}
		break;

		case FPGA_RS485_IOCRL_REG_INIT:
		{
			_fpga_rs485_baudrate_minor1 = 9600;
			fpga_rs485_uart_minor1_init();
			fpga_rs485_ReadQCount_Minor1 = 0;
			fpga_rs485_ReadQHead_Minor1 = 0;
			fpga_rs485_ReadQTail_Minor1 = 0;
		}
		break;

		case FPGA_RS485_IOCRL_READQ_FREE:
		{
			fpga_rs485_ReadQCount_Minor1 = 0;
			fpga_rs485_ReadQHead_Minor1 = 0;
			fpga_rs485_ReadQTail_Minor1 = 0;
		}
		break;
		default :
		{
			printk("Unknown Command!!\n");
		}
	}

	return 0;
}   

static void fpga_rs485_register_kerneltimer(struct fpga_rs485_info_st *info, unsigned long interval)
{
	init_timer(&info->timer);
	info->timer.expires	= get_jiffies_64() + interval;
	info->timer.function	= fpga_rs485_timer_func;
	info->timer.data       = (unsigned long)info;
	add_timer(&info->timer);
}

static void fpga_rs485_timer_func(ulong arg)
{
	struct fpga_rs485_info_st *info;
	info = (struct fpga_rs485_info_st *)arg;

	#if 0
		if(!queue_work(info->work_queue, &info->fpga_rs485_bh))
			printk("** Failed To Register Jog WorkQ Management **\n");
	#else
		queue_work(info->work_queue, &info->fpga_rs485_bh);
	#endif

	fpga_rs485_register_kerneltimer(info, FPGA_RS485_POLLING_INTERVAL(1));
//	fpga_rs485_register_kerneltimer(info, FPGA_RS485_POLLING_INTERVAL(100));
}

static void fpga_rs485_workq_bh(struct work_struct *arg)
{
	u_char buf=0;
#if 0	
	struct fpga_rs485_info_st *info = container_of(arg, struct fpga_rs485_info_st, fpga_rs485_bh);
#endif

	if ( fpga_rs485_module_use_count == 0 ) {
		return;
	}

	SPI_read(FPGA_RS485_UART0_BASE + LSR, (u_char *)&buf, 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

	while ( (buf & 0x1) && (fpga_rs485_ReadQCount < FPGA_RS485_READ_MAX) )
	{
		SPI_read(FPGA_RS485_UART0_BASE + RHR, (u_char *)&buf, 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

		fpga_rs485_ReadQ[fpga_rs485_ReadQHead] = (u_char)buf & 0xff;
		fpga_rs485_ReadQHead = (fpga_rs485_ReadQHead + 1) & (FPGA_RS485_READ_MAX - 1);
		fpga_rs485_ReadQCount++;

		dprintk(1, "%s data -> 0x%02x\n", __FUNCTION__, buf);
		dprintk(1, "[%s] ======================== read value 0x%02x H=%ld,C=%ld\n",
							__FUNCTION__, 
							(fpga_rs485_ReadQ[(FPGA_RS485_READ_MAX+fpga_rs485_ReadQHead-1) % FPGA_RS485_READ_MAX]),
							fpga_rs485_ReadQHead, fpga_rs485_ReadQCount);

		wake_up_interruptible(&fpga_rs485_WaitQueue_Read_Minor0);

		SPI_read(FPGA_RS485_UART0_BASE + LSR, (u_char *)&buf, 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);
	}

	SPI_read(FPGA_RS485_UART1_BASE + LSR, (u_char *)&buf, 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

	while ( (buf & 0x1) && (fpga_rs485_ReadQCount_Minor1 < FPGA_RS485_READ_MAX) )
	{
		SPI_read(FPGA_RS485_UART1_BASE + RHR, (u_char *)&buf, 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

		fpga_rs485_ReadQ_Minor1[fpga_rs485_ReadQHead_Minor1] = (u_char)buf & 0xff;
		fpga_rs485_ReadQHead_Minor1 = (fpga_rs485_ReadQHead_Minor1 + 1) & (FPGA_RS485_READ_MAX - 1);
		fpga_rs485_ReadQCount_Minor1++;

		dprintk(1, "%s data -> 0x%02x\n", __FUNCTION__, buf);
		dprintk(1, "[%s] ======================== read value 0x%02x H=%ld,C=%ld\n",
							__FUNCTION__, 
							(fpga_rs485_ReadQ_Minor1[(FPGA_RS485_READ_MAX+fpga_rs485_ReadQHead-1) % FPGA_RS485_READ_MAX]),
							fpga_rs485_ReadQHead_Minor1, fpga_rs485_ReadQCount_Minor1);

		wake_up_interruptible(&fpga_rs485_WaitQueue_Read_Minor1);

		SPI_read(FPGA_RS485_UART1_BASE + LSR, (u_char *)&buf, 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);
	}
}

static void fpga_rs485_uart_init(void)
{
	dprintk(1, "FPGA RS485 Uart1 Initialize!!\n");

	// set divisor for UART according to the baud rate
	fpga_rs485_reg[IER] = 0x00;				// disable all interrupts
	SPI_write(FPGA_RS485_UART0_BASE + IER, &fpga_rs485_reg[IER], 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

	fpga_rs485_reg[LCR] = 0x80;				// select DLL and DLM
	SPI_write(FPGA_RS485_UART0_BASE + LCR, &fpga_rs485_reg[LCR], 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

	fpga_rs485_reg[DLM] = (FPGA_RS485_UART_CLOCK_FREQ / 16 / _fpga_rs485_baudrate_minor0) >> 8;
	SPI_write(FPGA_RS485_UART0_BASE + DLM, &fpga_rs485_reg[DLM], 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

	fpga_rs485_reg[DLL] = (FPGA_RS485_UART_CLOCK_FREQ / 16 / _fpga_rs485_baudrate_minor0) & 0xff;
	SPI_write(FPGA_RS485_UART0_BASE + DLL, &fpga_rs485_reg[DLL], 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

	fpga_rs485_reg[LCR] = 0 << 7 |						// deselect divisor registers
				FPGA_RS485_UART_PARITY_NONE << 3 |		// even_parity, parity_en
				FPGA_RS485_UART_STOP_1 << 2 |			// 0=stop_bit1, 1=stop_bit2
				FPGA_RS485_UART_BYTE_8 << 0;			// 0,1,2,3 -> 5,6,7,8 bits/byte
	SPI_write(FPGA_RS485_UART0_BASE + LCR, &fpga_rs485_reg[LCR], 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

	fpga_rs485_reg[FCR] = 0x01;				// enable FIFOs
	SPI_write(FPGA_RS485_UART0_BASE + FCR, &fpga_rs485_reg[FCR], 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

	fpga_rs485_reg[FCR] = 0x07;				// clear FIFOs
	SPI_write(FPGA_RS485_UART0_BASE + FCR, &fpga_rs485_reg[FCR], 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);
}

static void fpga_rs485_uart_minor1_init(void)
{
	dprintk(1, "FPGA RS485 Uart2 Initialize!!\n");

	// set divisor for UART according to the baud rate
	fpga_rs485_reg[IER] = 0x00;				// disable all interrupts
	SPI_write(FPGA_RS485_UART1_BASE + IER, &fpga_rs485_reg[IER], 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

	fpga_rs485_reg[LCR] = 0x80;				// select DLL and DLM
	SPI_write(FPGA_RS485_UART1_BASE + LCR, &fpga_rs485_reg[LCR], 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

	fpga_rs485_reg[DLM] = (FPGA_RS485_UART_CLOCK_FREQ / 16 / _fpga_rs485_baudrate_minor1) >> 8;
	SPI_write(FPGA_RS485_UART1_BASE + DLM, &fpga_rs485_reg[DLM], 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

	fpga_rs485_reg[DLL] = (FPGA_RS485_UART_CLOCK_FREQ / 16 / _fpga_rs485_baudrate_minor1) & 0xff;
	SPI_write(FPGA_RS485_UART1_BASE + DLL, &fpga_rs485_reg[DLL], 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

	fpga_rs485_reg[LCR] = 0 << 7 |						// deselect divisor registers
				FPGA_RS485_UART_PARITY_NONE << 3 |		// even_parity, parity_en
				FPGA_RS485_UART_STOP_1 << 2 |			// 0=stop_bit1, 1=stop_bit2
				FPGA_RS485_UART_BYTE_8 << 0;			// 0,1,2,3 -> 5,6,7,8 bits/byte
	SPI_write(FPGA_RS485_UART1_BASE + LCR, &fpga_rs485_reg[LCR], 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

	fpga_rs485_reg[FCR] = 0x01;				// enable FIFOs
	SPI_write(FPGA_RS485_UART1_BASE + FCR, &fpga_rs485_reg[FCR], 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);

	fpga_rs485_reg[FCR] = 0x07;				// clear FIFOs
	SPI_write(FPGA_RS485_UART1_BASE + FCR, &fpga_rs485_reg[FCR], 1, FPGASPI_CHIP_SEL0, FPGASPI_TYPE_FPGA);
}

module_init(fpga_rs485_init);
module_exit(fpga_rs485_exit);

MODULE_AUTHOR("Hosik Yoon hosik@itxsecurity.com");
MODULE_DESCRIPTION("ITX FPGA_RS485 Device Driver");
MODULE_LICENSE("GPL");
