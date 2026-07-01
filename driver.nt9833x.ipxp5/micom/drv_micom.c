#include <linux/version.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/errno.h>
#include <linux/types.h>
#include <linux/fcntl.h>
#include <linux/termios.h>
#include <linux/workqueue.h>
#include <linux/sched.h>
#include <linux/syscalls.h>

#include <linux/timer.h>
#include <linux/poll.h>
#include <linux/delay.h>
#include <asm/uaccess.h>
#include <asm/io.h>

#include <linux/vermagic.h>
#include <linux/ioport.h>

#include <linux/cdev.h>
#include <linux/platform_device.h>

#include <linux/delay.h>
#include <linux/kthread.h>

#include "itx_common.h"
#include "drv_micom.h"
#include <itx_hw.h>         // in kernel

#define MICOM_RESET_PATCH
#if defined(MICOM_RESET_PATCH)
#include <linux/gpio.h>
#else
#include <linux/gpio.h>
#endif

#include <dt-bindings/gpio/nvt-gpio.h>

#define MODULE_NAME				"MICOM"
#define MODULE_VENDOR			"ITX security"
#define DOT						"."

#define MODULE_MAJOR			"1"
#define MODULE_MINOR			"0"
#define MODULE_BUILD			"002"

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

MODULE_DESCRIPTION("MICOM Driver");
MODULE_AUTHOR("pakkhman");
MODULE_LICENSE("Dual BSD/GPL");

int is_upgrade=0;

module_param(is_upgrade, int, 0);
MODULE_PARM_DESC(is_upgrade,"is_upgrade");

/** Gloval Function Definition **/
unsigned long long micom_check_version(void);
int micom_check_aprom(void);
void micom_upgrade_flag_set(int is_on);
int micom_upgrade_flag_get(void);
char micom_getc(void);
void micom_puts(const char *s);

#if defined(MICOM_RESET_PATCH)
void micom_reset(int is_read);
static int micom_thread_func(void *data);
#endif

/** Extern Function Definition **/
extern int itx_check_model(void);
extern int itx_check_active_ch(void);

/** global variable definition **/
static struct semaphore sem_micom_io;
static int micom_upgrade_flag=0;
mm_segment_t old_fs;
struct file *filp_micom_uart;

static dev_t dev_number;
struct cdev micom_cdev;
static struct class *micom_class = NULL;

static char MICOM_HEX[] = "0123456789ABCDEF";

#if defined(MICOM_RESET_PATCH)
struct task_struct *task_micom;
static int _flag_micom_read=0;
static int _flag_micom_write=0;
static int _micom_idx_read=0;

static int cnt_read=0, cnt_write=0;
#endif
static int _model_type = 0;
static int _num_ch = 0;

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int micom_ioctl(struct inode *inode, struct file *flip,
					   unsigned int cmd, unsigned long arg);
#else
static long micom_ioctl(struct file *flip,
					   unsigned int cmd, unsigned long arg);
#endif

unsigned long long micom_read(u_char addr, u_char length, int idx)
{
	char buf[16] = {0,};
	char micom_data[64] = {0,};
	unsigned long long data = 0;

	if(micom_upgrade_flag_get()) {
		return 0;
	}

	down(&sem_micom_io);

	old_fs = get_fs();
	set_fs(KERNEL_DS);
#if 0
	if(addr == 0x30 || addr == 0x31 || addr == 0x32) {
		printk("[DRV][Micom][RD] read first addr : [0x%x] read data, buf[6] : 0x%x, buf [7] : 0x%x\n", 
					addr, buf[6], buf[7]); //check_check
	}
#endif
		
	buf[0] = 'r';
	buf[1] = 'd';
	buf[2] = ' ';
	buf[3] = MICOM_HEX[(addr >> 4) & 0xf];
	buf[4] = MICOM_HEX[addr & 0xf];
	buf[5] = ' ';
	buf[6] = MICOM_HEX[(length >> 4) & 0xf];
	buf[7] = MICOM_HEX[length & 0xf];
	buf[8] = '\n';

	#if defined(MICOM_RESET_PATCH)
		_flag_micom_read=1;
		_micom_idx_read=idx;
	#endif
	#if 0
		if(addr == 0x30 || addr == 0x31 || addr == 0x32) {
			printk("[DRV][Micom][RD] read After addr : [0x%x] read data, buf[6] : 0x%x, buf [7] : 0x%x \n", 
						addr, buf[6], buf[7]); //check_check
		}
	#endif

	//printk("micom read %s\n",buf);
	
	vfs_write(filp_micom_uart, buf, strlen(buf), &filp_micom_uart->f_pos);	
	#if 0	// 20220620 block by pakkhman .. alarm / keypad so late..
		msleep(1);
	#else
		mdelay(3);
	#endif
	vfs_read(filp_micom_uart, micom_data, 64, &filp_micom_uart->f_pos);

	//printk("micom read complete %s \n",micom_data);
	
	data = (unsigned long long)simple_strtoull(micom_data, NULL, 16);  //String => longlong integer
	
	set_fs(old_fs);

	up(&sem_micom_io);

	#if defined(MICOM_RESET_PATCH)
		_flag_micom_read=0;
		cnt_read=0;
	#endif

	return data;
}
EXPORT_SYMBOL(micom_read);

void micom_read_char(u_char addr, u_char length, char *data, int idx)
{
	int index_m=0, index_d=0;
	char buf[16] = {0,};
	char micom_data[64] = {0,};
	
	if(micom_upgrade_flag_get()) {
		return ;
	}

	down(&sem_micom_io);
	
	old_fs = get_fs();
	set_fs(KERNEL_DS);

	buf[0] = 'r';
	buf[1] = 'd';
	buf[2] = ' ';
	buf[3] = MICOM_HEX[(addr >> 4) & 0xf];
	buf[4] = MICOM_HEX[addr & 0xf];
	buf[5] = ' ';
	buf[6] = MICOM_HEX[(length >> 4) & 0xf];
	buf[7] = MICOM_HEX[length & 0xf];
	buf[8] = '\n';

	#if defined(MICOM_RESET_PATCH)
		_flag_micom_read=1;
		_micom_idx_read=idx;
	#endif
	
	//printk("micom read %s\n",buf);
	
	vfs_write(filp_micom_uart, buf, strlen(buf), &filp_micom_uart->f_pos);
	// ANF8G : 20220620 block by pakkhman .. alarm / keypad too late..
	// ANF7.5G : 20220629 Enable.. why??
	#if 1
		msleep(10);
	#endif
	vfs_read(filp_micom_uart, micom_data, 64, &filp_micom_uart->f_pos);

	#if 0
		printk("micom read complete %s\n", micom_data);
	#endif

	for(index_m=0, index_d=0; index_d<length; index_m+=3) {
		data[index_d]=(char)simple_strtoul(&micom_data[index_m], NULL, 16);
		index_d++;
	}
	#if 1
		printk("data : ");
		for(index_d=0; index_d<length; index_d++) {
			printk("0x%02x \n", data[index_d]);
		}
		printk("\n");
	#endif

	set_fs(old_fs);
	
	up(&sem_micom_io);

	#if defined(MICOM_RESET_PATCH)
		_flag_micom_read=0;
		cnt_read=0;
	#endif
}
EXPORT_SYMBOL(micom_read_char);

//#define MICOM_DEBUG_MSG
int micom_write(u_char addr, u_char length, char* data)
{
	char buf[64] = {0,};
	int i = 0;
	
	if(micom_upgrade_flag_get()) {
		return 0;
	}

	down(&sem_micom_io);
	
	#if defined(MICOM_RESET_PATCH)
		_flag_micom_write=1;
	#endif

	old_fs = get_fs();
	set_fs(KERNEL_DS);
	
	buf[0] = 'w';
	buf[1] = 'r';
	buf[2] = ' ';
	buf[3] = MICOM_HEX[(addr >> 4) & 0xf];
	buf[4] = MICOM_HEX[addr & 0xf];
	buf[5] = ' ';
	buf[6] = MICOM_HEX[(length >> 4) & 0xf];
	buf[7] = MICOM_HEX[length & 0xf];

	for (i = 0; i < 8; i++)
	{
		buf[8 + (i * 3)] = ' ';
		buf[9 + (i * 3)] = MICOM_HEX[(data[i] >> 4) & 0xf];
		buf[10 + (i * 3)] = MICOM_HEX[data[i] & 0xf];
	}

	buf[32] = '\n';

	#if defined(MICOM_DEBUG_MSG)
		printk("[DRV][Micom][WR] buf = %s\n", buf);
	#endif
	//msleep(10);
	//printk("micom write %s\n",buf);
	vfs_write(filp_micom_uart, buf, strlen(buf), &filp_micom_uart->f_pos);	

	//printk("micom write complete %s\n",buf);
	set_fs(old_fs);

	up(&sem_micom_io);

	#if defined(MICOM_RESET_PATCH)
		_flag_micom_write=0;
		cnt_write=0;
	#endif

	return 0;
}
EXPORT_SYMBOL(micom_write);

char micom_getc(void)
{
	char data[8] = {0,};
	ssize_t ret = -1;

	down(&sem_micom_io);

	old_fs = get_fs();
	set_fs(KERNEL_DS);

	#if defined(MICOM_RESET_PATCH)
		_flag_micom_read=1;
		_micom_idx_read=MICOM_IDX_MICOM_IO;
	#endif

	ret = vfs_read(filp_micom_uart, data, 1, &filp_micom_uart->f_pos);

	set_fs(old_fs);

	up(&sem_micom_io);

	#if defined(MICOM_RESET_PATCH)
		_flag_micom_read=0;
		cnt_read=0;
	#endif

	if(data==NULL) {
		printk("[DRV][MICOM][Getc] read fail ret = %ld\n", ret);
		return 0;
	}

	return data[0];
}

void micom_puts(const char *s)
{
	char buf[32] = {0,};
	sprintf(buf, "%s", s);

	#if 0
		printk("%s -> %s\n", __FUNCTION__, buf);
	#endif
		

	down(&sem_micom_io);

	#if defined(MICOM_RESET_PATCH)
		_flag_micom_write=1;
	#endif

	old_fs = get_fs();
	set_fs(KERNEL_DS);

	if (buf != NULL) {
		vfs_write(filp_micom_uart, buf, strlen(buf), &filp_micom_uart->f_pos);
	}

	set_fs(old_fs);

	up(&sem_micom_io);

	#if defined(MICOM_RESET_PATCH)
		_flag_micom_write=0;
		cnt_write=0;
	#endif
}

unsigned long long micom_check_version(void)
{
	unsigned long long data=0;

	data=micom_read(MICOM_CMD_GET_MICOM_VER, 0x10, MICOM_IDX_MICOM_IO);
	printk("%s Micom Version [%llu]\n",__FUNCTION__, data);

	return data;
}

int micom_check_aprom(void)
{
	char data[32] = {0,};
	int i=0, cnt_retry=0;

micom_check_aprom_retry:
	micom_puts("rd f0\n");

	msleep(10);

	for(i = 0; i<32; i++)
	{
		data[i] = micom_getc();
		if(data[i] == 10)
		{
			if(micom_getc() == 13) {
				break;
			}
		}
	}

	if (strstr((const char *)data, MICOM_APROM_MAGIC)) {
		printk("Micom APROM Check OK\n");
		return 1;
	}
	else {
		cnt_retry++;

		printk("Micom APROM Check fail.. str -> %s / retry %d\n", data, cnt_retry);
		if(cnt_retry < 3) {
			goto micom_check_aprom_retry;
		}
	}

	return 0;
}

#if defined(MICOM_RESET_PATCH)
void micom_reset(int is_read)//ksi_test
{
	static u_int cnt_reset=0;
	int gpio_pin=0;
	
	printk("Micom Reset!! cnt %d is_read %d\n", cnt_reset, is_read);

	gpio_pin = P_GPIO(32);

	gpio_set_value(gpio_pin, 1);
	gpio_direction_output(gpio_pin, GPIO_PIN_HIGH);
	gpio_set_value(gpio_pin, 0);
	mdelay(10);
	gpio_set_value(gpio_pin, 1);

	cnt_reset++;
}
EXPORT_SYMBOL(micom_reset); 
#endif

void micom_upgrade_flag_set(int is_on)
{
	micom_upgrade_flag = is_on;

	#if 1
		printk("micom upgrade flag set --> [%d]\n", micom_upgrade_flag);
	#endif
}
EXPORT_SYMBOL(micom_upgrade_flag_set); 

int micom_upgrade_flag_get(void)
{
	return micom_upgrade_flag;
}

#if 0
void micom_upgrade_test(void)
{
	char buf[8]={0, };
	unsigned char data=0;

	micom_reset(0);
	msleep(100);

	memset(buf, 0x0, sizeof(buf));
	buf[0] = 'b';
	buf[1] = 'l';
	buf[2] = 'z';
	micom_puts(buf);

	mdelay(1000);
	mdelay(1000);
	mdelay(1000);
	mdelay(1000);

	memset(buf, 0x0, sizeof(buf));
	buf[0] = 'e';
	buf[1] = 's';
	buf[2] = 'z';

	printk("%s line%d\n", __FUNCTION__, __LINE__);
	micom_puts(buf);
	printk("%s line%d\n", __FUNCTION__, __LINE__);
	msleep(1000);
	printk("%s line%d\n", __FUNCTION__, __LINE__);
	data=micom_getc();
	printk("%s line%d data -> %c\n", __FUNCTION__, __LINE__, data);
}
EXPORT_SYMBOL(micom_upgrade_test); 
#endif

static int micom_open(struct inode *inode, struct file *filp)
{
	printk("[DRV][Micom] Opened..\n");

	return 0;
}

static int micom_release(struct inode *inode, struct file *filp)
{
	printk("[DRV][Micom] Released..\n");

	return 0;
}

static struct file_operations micom_fops = {
	.owner      		= THIS_MODULE,
	#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
		.ioctl      = micom_ioctl,
	#else
		.unlocked_ioctl    = micom_ioctl,
	#endif
	.open       		= micom_open,
	.release    		= micom_release,
};

static int __init micom_init(void)
{
	struct device *class_dev;

	printk("[DRV][MICOM] Driver Load..\n");
	printk("[DRV][MICOM] %s\n", version.rcsversion);
	printk("[DRV][MICOM] 111 %s\n", version.rcstime);

	_model_type=itx_check_model();
	_num_ch=itx_check_active_ch();

	if (alloc_chrdev_region(&dev_number, 0, 1, MICOM_DEV_NAME) < 0)
	{
		printk(KERN_DEBUG "Can't register device\n");
		return -1;
	}
	else {
		printk("[DRV][MICOM] MAJOR[%d] MINOR[%d]\n", MAJOR(dev_number), MINOR(dev_number));
	}

	micom_class = class_create(THIS_MODULE, MICOM_DEV_NAME);
	if (IS_ERR(micom_class))
	{
		cdev_del(&micom_cdev);
		unregister_chrdev_region(dev_number, 1);
		printk("[DRV][MICOM] class_create fail..\n");
		return -1;
	}

	cdev_init(&micom_cdev, &micom_fops);
	micom_cdev.owner = THIS_MODULE;

	if (cdev_add(&micom_cdev, dev_number, 1)) {
		unregister_chrdev_region(dev_number, 1);
		printk("[DRV][MICOM] cdev_add fail..\n");
		return -1;
	}

	class_dev = device_create(micom_class, NULL, dev_number, NULL, MICOM_DEV_NAME);
	if (IS_ERR(class_dev))
	{
		class_destroy(micom_class);
		cdev_del(&micom_cdev);
		unregister_chrdev_region(dev_number, 1);
		printk("[DRV][MICOM] device_create fail..\n");
		return -1;
	}

	printk("[DRV][MICOM] Device allocation Complete.\n");

	old_fs = get_fs();
	set_fs(KERNEL_DS);

	sema_init(&sem_micom_io, 1);	
	
	filp_micom_uart = filp_open(MICOM_UART_DEV, O_RDWR, 0777);
	
	if (IS_ERR(filp_micom_uart))
	{
		printk("[DRV][MICOM] UART3 OPEN ERROR\n");
		set_fs(old_fs);
		filp_close(filp_micom_uart, NULL);
		return -1;
	}

	set_fs(old_fs);

	#if defined(MICOM_RESET_PATCH)
		task_micom=kthread_run(micom_thread_func, NULL, "micom_thread");
		if(IS_ERR(task_micom))
		{
			printk("[DRV][MICOM] Thread Create Fail..\n");
			task_micom=NULL;
		}
		else {
			printk("[DRV][MICOM] Thread Init..\n");
		}
	#endif

	printk("[DRV][MICOM] Driver Load OK..\n");
	
	set_fs(old_fs);

	#if defined(MICOM_RESET_PATCH)
		micom_reset(0);
	#endif

	msleep(100);
	
	micom_read(0,1,0);

	return 0;
}

static void __exit micom_exit(void)
{
	device_destroy(micom_class, dev_number);
	class_destroy(micom_class);
	cdev_del(&micom_cdev);
	unregister_chrdev_region(dev_number, 1);

	filp_close(filp_micom_uart, NULL);

	printk("[DRV][MICOM] Driver exit..\n");
}

#if defined(MICOM_RESET_PATCH)
static int micom_thread_func(void *data)
{
	while(1)
	{
		if(_flag_micom_read)
			cnt_read++;
		else
			cnt_read=0;

		if(_flag_micom_write)
			cnt_write++;
		else
			cnt_write=0;

		if(cnt_read > 10) {
			printk("[DRV][MICOM][RD] Reset read %d write %d cnt_read %d cnt_write %d idx_read %d\n",
					_flag_micom_read, _flag_micom_write, cnt_read, cnt_write, _micom_idx_read);
			micom_reset(1);
		}

		if(cnt_write > 10) {
			printk("[DRV][MICOM][WR] Reset read %d write %d cnt_read %d cnt_write %d idx_read %d\n",
					_flag_micom_read, _flag_micom_write, cnt_read, cnt_write, _micom_idx_read);
			micom_reset(0);
		}

		#if 0
			printk("[DRV][MICOM] read %d write %d cnt_read %d cnt_write %d idx_read %d\n",
						_flag_micom_read, _flag_micom_write, cnt_read, cnt_write, _micom_idx_read);
		#endif

		msleep(1000);
	}

	return 0;
}
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int micom_ioctl(struct inode *inode, struct file *flip,
					   unsigned int cmd, unsigned long arg)
#else
static long micom_ioctl(struct file *flip,
					   unsigned int cmd, unsigned long arg)
#endif
{
	int err=0, size=0;

	#if 0	
		printk("%s called\n", __PRETTY_FUNCTION__);
	#endif
	if (_IOC_TYPE(cmd) != MICOM_IOCTL_MAGIC)    return -EINVAL;
	if (_IOC_NR(cmd) >= MICOM_IOCTL_MAXNR)      return -EINVAL;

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
		case MICOM_READ:
		{
			struct micom_info info;

			if (copy_from_user((void *)&info, (void *)arg, size)) {
				return -EFAULT;
			}

			#if 0
				printk("[DRV][MICOM][I][RD] addr 0x%02x length %d idx %d\n", info.addr, info.length, info.idx);
			#endif

			info.data=micom_read(info.addr, info.length, info.idx);

			if (copy_to_user((void *)arg, (const void *)&info, size)) {
				return -EFAULT;
			}
		}
		break;
		case MICOM_READ_CHAR:
		{
			struct micom_info info;

			if(copy_from_user((void *)&info, (void *)arg, size)) {
				return -EFAULT;
			}

			#if 0
				printk("[DRV][MICOM][I][RD_C] addr 0x%02x length %d idx %d\n", info.addr, info.length, info.idx);
			#endif

			micom_read_char(info.addr, info.length, info.data_rd, info.idx);
			if(copy_to_user((void *)arg, (const void *)&info, size)) {
				return -EFAULT;
			}
		}
		break;
		case MICOM_WRITE:
		{
			struct micom_info info;

			if (copy_from_user((void *)&info, (void *)arg, size)) {
				return -EFAULT;
			}

			printk("[DRV][MICOM][I][WR] addr 0x%02x length %d\n", info.addr, info.length);

			micom_write(info.addr, info.length, info.data_wr);
		}
		break;
		case MICOM_UP_FLAG_SET :
		{   
			int set_flag;
			if (copy_from_user((void *)&set_flag, (void *)arg, size)) {
				return -EFAULT;
			}
			micom_upgrade_flag_set(set_flag);
		}
		break;
		case MICOM_UP_FLAG_GET :
		{   
			int get_flag;
			get_flag = micom_upgrade_flag_get();
			if(copy_to_user((void *)arg, (const void *)&get_flag, (unsigned long)size)) {
				return -EFAULT;
			}
		}
		break;
		case MICOM_GETC :
		{   
			char get_val=0;
			get_val = micom_getc();
			if(copy_to_user((void *)arg, (const void *)&get_val, size)) {
				return -EFAULT;
			}
		}
		break;
		case MICOM_PUTS :
		{
			char put_val[64];
			if (copy_from_user((void *)&put_val, (void *)arg, size)) {
				return -EFAULT;
			}
			micom_puts(put_val);
		}
		break;
		case MICOM_APROM_CHECK :
		{
			int ret = 0;
			ret = micom_check_aprom();
			if(copy_to_user((void *)arg, (const void *)&ret, (unsigned long)size)) {
				return -EFAULT;
			}
		}
		break;
		case MICOM_RESET_GPIO :
		{
			micom_reset(0);
		}
		break;
		default:
		{
			printk("[DRV][MICOM][I] Invalid cmd\n");
			return -EINVAL;
		}
	}

	return 0;
}

module_init(micom_init);
module_exit(micom_exit);
