
#include <linux/module.h>
#include <linux/errno.h>
#include <linux/miscdevice.h>
#include <linux/fcntl.h>

#include <linux/init.h>
#include <linux/delay.h>
#include <linux/proc_fs.h>
#include <linux/workqueue.h>

#include <asm/uaccess.h>
#include <asm/system.h>
#include <asm/io.h>

#include "gpio_i2c_multi.h"

// Added By pakkhman
#define CONFIG_MULTI_I2C

/*

change log :
1. change the base address
2. change time_delay_us dly

hi3532 skt :
I2C_SCL  -- GPIO7_7
I2C_SDA  -- GPIO7_6
GPIO7 base addr : 0x201c0000

ANF4G TP2802 :
I2C_SCL  -- GPIO17_6
I2C_SDA  -- GPIO17_5
GPIO7 base addr : 0x20260000
*/
#define GPIO_0_BASE 0x20260000

#define GPIO_0_DIR      IO_ADDRESS(GPIO_0_BASE + 0x400)

// TP2802
#define SCL                 (1 << 6)
#define SDA                 (1 << 5)

#define GPIO_I2C_SCL_REG    IO_ADDRESS(GPIO_0_BASE + 0x100)
#define GPIO_I2C_SDA_REG    IO_ADDRESS(GPIO_0_BASE + 0x80)
#define GPIO_I2C_SCLSDA_REG IO_ADDRESS(GPIO_0_BASE + 0x180)

#if defined(CONFIG_MULTI_I2C)
	static struct semaphore _gpio_i2c_multi_sem;
	// NVP
	#define SCL_I2C_1			 (1 << 4)
	#define SDA_I2C_1			 (1 << 3)

	#define GPIO_I2C_1_SCL_REG    IO_ADDRESS(GPIO_0_BASE + 0x40)
	#define GPIO_I2C_1_SDA_REG    IO_ADDRESS(GPIO_0_BASE + 0x20)
	#define GPIO_I2C_1_SCLSDA_REG IO_ADDRESS(GPIO_0_BASE + 0x60)
#endif

#define HW_REG(reg)         *((volatile unsigned int *)(reg))
#define DELAY(us)           time_delay_us(us)

#if defined(CONFIG_MULTI_I2C)
	unsigned char _i2c_sda=0;
	unsigned char _i2c_scl=0;
	unsigned int _i2c_sda_reg=0;
	unsigned int _i2c_scl_reg=0;
	unsigned int _i2c_sdascl_reg=0;
#endif

/*
 * I2C by GPIO simulated  clear 0 routine.
 *
 * @param whichline: GPIO control line
 *
 */
static void i2c_clr(unsigned char whichline)
{
	unsigned char regvalue;

	#if defined(CONFIG_MULTI_I2C)
		if(whichline == _i2c_scl)
		{
			regvalue = HW_REG(GPIO_0_DIR);
			regvalue |= _i2c_scl;
			HW_REG(GPIO_0_DIR) = regvalue;

			HW_REG(_i2c_scl_reg) = 0;
			return;
		}
		else if(whichline == _i2c_sda)
		{
			regvalue = HW_REG(GPIO_0_DIR);
			regvalue |= _i2c_sda;
			HW_REG(GPIO_0_DIR) = regvalue;

			HW_REG(_i2c_sda_reg) = 0;
			return;
		}
		else if(whichline == (_i2c_sda|_i2c_scl))
		{
			regvalue = HW_REG(GPIO_0_DIR);
			regvalue |= (_i2c_sda|_i2c_scl);
			HW_REG(GPIO_0_DIR) = regvalue;

			HW_REG(_i2c_sdascl_reg) = 0;
			return;
		}
		else
		{
			printk("Error input.\n");
			return;
		}
	#else
		if(whichline == SCL)
		{
			regvalue = HW_REG(GPIO_0_DIR);
			regvalue |= SCL;
			HW_REG(GPIO_0_DIR) = regvalue;

			HW_REG(GPIO_I2C_SCL_REG) = 0;
			return;
		}
		else if(whichline == SDA)
		{
			regvalue = HW_REG(GPIO_0_DIR);
			regvalue |= SDA;
			HW_REG(GPIO_0_DIR) = regvalue;

			HW_REG(GPIO_I2C_SDA_REG) = 0;
			return;
		}
		else if(whichline == (SDA|SCL))
		{
			regvalue = HW_REG(GPIO_0_DIR);
			regvalue |= (SDA|SCL);
			HW_REG(GPIO_0_DIR) = regvalue;

			HW_REG(GPIO_I2C_SCLSDA_REG) = 0;
			return;
		}
		else
		{
			printk("Error input.\n");
			return;
		}
	#endif
}

/*
 * I2C by GPIO simulated  set 1 routine.
 *
 * @param whichline: GPIO control line
 *
 */
static void  i2c_set(unsigned char whichline)
{
	unsigned char regvalue;

	#if defined(CONFIG_MULTI_I2C)
		if(whichline == _i2c_scl)
		{
			regvalue = HW_REG(GPIO_0_DIR);
			regvalue |= _i2c_scl;
			HW_REG(GPIO_0_DIR) = regvalue;

			HW_REG(_i2c_scl_reg) = _i2c_scl;
			return;
		}
		else if(whichline == _i2c_sda)
		{
			regvalue = HW_REG(GPIO_0_DIR);
			regvalue |= _i2c_sda;
			HW_REG(GPIO_0_DIR) = regvalue;

			HW_REG(_i2c_sda_reg) = _i2c_sda;
			return;
		}
		else if(whichline == (_i2c_sda|_i2c_scl))
		{
			regvalue = HW_REG(GPIO_0_DIR);
			regvalue |= (_i2c_sda|_i2c_scl);
			HW_REG(GPIO_0_DIR) = regvalue;

			HW_REG(_i2c_sdascl_reg) = (_i2c_sda|_i2c_scl);
			return;
		}
		else
		{
			printk("Error input.\n");
			return;
		}
	#else
		if(whichline == SCL)
		{
			regvalue = HW_REG(GPIO_0_DIR);
			regvalue |= SCL;
			HW_REG(GPIO_0_DIR) = regvalue;

			HW_REG(GPIO_I2C_SCL_REG) = SCL;
			return;
		}
		else if(whichline == SDA)
		{
			regvalue = HW_REG(GPIO_0_DIR);
			regvalue |= SDA;
			HW_REG(GPIO_0_DIR) = regvalue;

			HW_REG(GPIO_I2C_SDA_REG) = SDA;
			return;
		}
		else if(whichline == (SDA|SCL))
		{
			regvalue = HW_REG(GPIO_0_DIR);
			regvalue |= (SDA|SCL);
			HW_REG(GPIO_0_DIR) = regvalue;

			HW_REG(GPIO_I2C_SCLSDA_REG) = (SDA|SCL);
			return;
		}
		else
		{
			printk("Error input.\n");
			return;
		}
	#endif
}

/*
 *  delays for a specified number of micro seconds rountine.
 *
 *  @param usec: number of micro seconds to pause for
 *
 */
 // FPGA  APB :  25M
 // ASIC  APB : 155M
 //  ·­6±¶
 void time_delay_us(unsigned int usec)
{
	volatile int i,j;
	/*
	// for FPGA function!
	for(i=0;i<usec * 5;i++)
	{
		for(j=0;j<47;j++)
		{;}
	}

    */
    //for ASIC function!
    //pay attention!
  for(i = 0 ; i< usec * 5 ;i++)
	{
        for(j = 0 ; j < 50 * 6 ; j++)
		{;}
	}
}

static unsigned char i2c_data_read(void)
{
	unsigned char regvalue;

	#if defined(CONFIG_MULTI_I2C)
		regvalue = HW_REG(GPIO_0_DIR);
		regvalue &= (~_i2c_sda);
		HW_REG(GPIO_0_DIR) = regvalue;
		DELAY(1);

		regvalue = HW_REG(_i2c_sda_reg);
		if((regvalue&_i2c_sda) != 0)
			return 1;
		else
			return 0;
	#else
		regvalue = HW_REG(GPIO_0_DIR);
		regvalue &= (~SDA);
		HW_REG(GPIO_0_DIR) = regvalue;
		DELAY(1);

		regvalue = HW_REG(GPIO_I2C_SDA_REG);
		if((regvalue&SDA) != 0)
			return 1;
		else
			return 0;
	#endif
}



/*
 * sends a start bit via I2C rountine.
 *
 */
static void i2c_start_bit(void)
{
#if defined(CONFIG_MULTI_I2C)
	DELAY(1);
	i2c_set(_i2c_sda | _i2c_scl);
	DELAY(1);
	i2c_clr(_i2c_sda);
	DELAY(1);
#else
	DELAY(1);
	i2c_set(SDA | SCL);
	DELAY(1);
	i2c_clr(SDA);
	DELAY(1);
#endif
}

/*
 * sends a stop bit via I2C rountine.
 *
 */
static void i2c_stop_bit(void)
{
	#if defined(CONFIG_MULTI_I2C)
        /* clock the ack */
        DELAY(1);
        i2c_set(_i2c_scl);
        DELAY(1);
        i2c_clr(_i2c_scl);

        /* actual stop bit */
        DELAY(1);
        i2c_clr(_i2c_sda);
        DELAY(1);
        i2c_set(_i2c_scl);
        DELAY(1);
        i2c_set(_i2c_sda);
        DELAY(1);
	#else
        /* clock the ack */
        DELAY(1);
        i2c_set(SCL);
        DELAY(1);
        i2c_clr(SCL);

        /* actual stop bit */
        DELAY(1);
        i2c_clr(SDA);
        DELAY(1);
        i2c_set(SCL);
        DELAY(1);
        i2c_set(SDA);
        DELAY(1);
	#endif
}

/*
 * sends a character over I2C rountine.
 *
 * @param  c: character to send
 *
 */
static void i2c_send_byte(unsigned char c)
{
    int i;
    local_irq_disable();
    for (i=0; i<8; i++)
    {
        DELAY(1);
		#if defined(CONFIG_MULTI_I2C)
        	i2c_clr(_i2c_scl);
			DELAY(1);

			if (c & (1<<(7-i)))
				i2c_set(_i2c_sda);
			else
				i2c_clr(_i2c_sda);

			DELAY(1);
			i2c_set(_i2c_scl);
			DELAY(1);
			i2c_clr(_i2c_scl);
		#else
        	i2c_clr(SCL);
			DELAY(1);

			if (c & (1<<(7-i)))
				i2c_set(SDA);
			else
				i2c_clr(SDA);

			DELAY(1);
			i2c_set(SCL);
			DELAY(1);
			i2c_clr(SCL);
		#endif
    }
    DELAY(1);
   // i2c_set(SDA);
    local_irq_enable();
}

/*  receives a character from I2C rountine.
 *
 *  @return value: character received
 *
 */
static unsigned char i2c_receive_byte(void)
{
    int j=0;
    int i;
    unsigned char regvalue;

	#if defined(CONFIG_MULTI_I2C)
		local_irq_disable();
		for (i=0; i<8; i++)
		{
			DELAY(1);
			i2c_clr(_i2c_scl);
			DELAY(1);
			i2c_set(_i2c_scl);

			regvalue = HW_REG(GPIO_0_DIR);
			regvalue &= (~_i2c_sda);
			HW_REG(GPIO_0_DIR) = regvalue;
			DELAY(1);

			if (i2c_data_read())
				j+=(1<<(7-i));

			DELAY(1);
			i2c_clr(_i2c_scl);
		}
		local_irq_enable();
		DELAY(1);
	#else
		local_irq_disable();
		for (i=0; i<8; i++)
		{
			DELAY(1);
			i2c_clr(SCL);
			DELAY(1);
			i2c_set(SCL);

			regvalue = HW_REG(GPIO_0_DIR);
			regvalue &= (~SDA);
			HW_REG(GPIO_0_DIR) = regvalue;
			DELAY(1);

			if (i2c_data_read())
				j+=(1<<(7-i));

			DELAY(1);
			i2c_clr(SCL);
		}
		local_irq_enable();
		DELAY(1);
	   // i2c_clr(SDA);
	   // DELAY(1);
	#endif

    return j;
}

/*  receives an acknowledge from I2C rountine.
 *
 *  @return value: 0--Ack received; 1--Nack received
 *
 */
static int i2c_receive_ack(void)
{
    int nack;
    unsigned char regvalue;

	#if defined(CONFIG_MULTI_I2C)
		DELAY(1);

		regvalue = HW_REG(GPIO_0_DIR);
		regvalue &= (~_i2c_sda);
		HW_REG(GPIO_0_DIR) = regvalue;

		DELAY(1);
		i2c_clr(_i2c_scl);
		DELAY(1);
		i2c_set(_i2c_scl);
		DELAY(1);

		nack = i2c_data_read();

		DELAY(1);
		i2c_clr(_i2c_scl);
		DELAY(1);
	#else
		DELAY(1);

		regvalue = HW_REG(GPIO_0_DIR);
		regvalue &= (~SDA);
		HW_REG(GPIO_0_DIR) = regvalue;

		DELAY(1);
		i2c_clr(SCL);
		DELAY(1);
		i2c_set(SCL);
		DELAY(1);

		nack = i2c_data_read();

		DELAY(1);
		i2c_clr(SCL);
		DELAY(1);
	  //  i2c_set(SDA);
	  //  DELAY(1);
	#endif

    if (nack == 0)
        return 1;

    return 0;
}

#if 0
static void i2c_send_ack(void)
{
    DELAY(1);
    i2c_clr(SCL);
    DELAY(1);
    i2c_set(SDA);
    DELAY(1);
    i2c_set(SCL);
    DELAY(1);
    i2c_clr(SCL);
    DELAY(1);
    i2c_clr(SDA);
    DELAY(1);
}
#endif

EXPORT_SYMBOL(gpio_tp2802_i2c_read);
unsigned char gpio_tp2802_i2c_read(unsigned char devaddress, unsigned char address)
{
    int rxdata;

	down(&_gpio_i2c_multi_sem);

	#if defined(CONFIG_MULTI_I2C)
		if((devaddress == 0x88) || (devaddress == 0x8A) ||
				(devaddress == 0x8C) || (devaddress == 0x8E))
		{
			_i2c_sda=SDA;
			_i2c_scl=SCL;
			_i2c_sda_reg=GPIO_I2C_SDA_REG;
			_i2c_scl_reg=GPIO_I2C_SCL_REG;
			_i2c_sdascl_reg=GPIO_I2C_SCLSDA_REG;
		}
		else
		{
			_i2c_sda=SDA_I2C_1;
			_i2c_scl=SCL_I2C_1;
			_i2c_sda_reg=GPIO_I2C_1_SDA_REG;
			_i2c_scl_reg=GPIO_I2C_1_SCL_REG;
			_i2c_sdascl_reg=GPIO_I2C_1_SCLSDA_REG;
		}
	#endif

   	i2c_start_bit();
    i2c_send_byte((unsigned char)(devaddress));
    i2c_receive_ack();
    i2c_send_byte(address);
    i2c_receive_ack();
   	i2c_start_bit();
    i2c_send_byte((unsigned char)(devaddress) | 1);
    i2c_receive_ack();
    rxdata = i2c_receive_byte();
    //i2c_send_ack();
    i2c_stop_bit();

	up(&_gpio_i2c_multi_sem);

    return rxdata;
}


EXPORT_SYMBOL(gpio_tp2802_i2c_write);
void gpio_tp2802_i2c_write(unsigned char devaddress, unsigned char address, unsigned char data)
{
	down(&_gpio_i2c_multi_sem);

	#if defined(CONFIG_MULTI_I2C)
		if((devaddress == 0x88) || (devaddress == 0x8A) ||
				(devaddress == 0x8C) || (devaddress == 0x8E))
		{
			_i2c_sda=SDA;
			_i2c_scl=SCL;
			_i2c_sda_reg=GPIO_I2C_SDA_REG;
			_i2c_scl_reg=GPIO_I2C_SCL_REG;
			_i2c_sdascl_reg=GPIO_I2C_SCLSDA_REG;
		}
		else
		{
			_i2c_sda=SDA_I2C_1;
			_i2c_scl=SCL_I2C_1;
			_i2c_sda_reg=GPIO_I2C_1_SDA_REG;
			_i2c_scl_reg=GPIO_I2C_1_SCL_REG;
			_i2c_sdascl_reg=GPIO_I2C_1_SCLSDA_REG;
		}
	#endif

    i2c_start_bit();
    i2c_send_byte((unsigned char)(devaddress));
    i2c_receive_ack();
    i2c_send_byte(address);
    i2c_receive_ack();
    i2c_send_byte(data);
   // i2c_receive_ack();//add by hyping for tw2815
    i2c_stop_bit();

	up(&_gpio_i2c_multi_sem);
}

//int gpioi2c_multi_ioctl(struct inode *inode, struct file *file, unsigned int cmd, unsigned long arg)
int gpioi2c_multi_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    unsigned int val;

	char device_addr, reg_addr;
	short reg_val;


	switch(cmd)
	{
		case GPIO_I2C_READ_MULTI:
			val = *(unsigned int *)arg;
			device_addr = (val&0xff000000)>>24;
			reg_addr = (val&0xff0000)>>16;

			reg_val = gpio_tp2802_i2c_read(device_addr, reg_addr);
			*(unsigned int *)arg = (val&0xffff0000)|reg_val;
			break;

		case GPIO_I2C_WRITE_MULTI:
			val = *(unsigned int *)arg;
			device_addr = (val&0xff000000)>>24;
			reg_addr = (val&0xff0000)>>16;

			reg_val = val&0xffff;
			gpio_tp2802_i2c_write(device_addr, reg_addr, reg_val);
			break;

		default:
			return -1;
	}
    return 0;
}

int gpioi2c_multi_open(struct inode * inode, struct file * file)
{
    return 0;
}
int gpioi2c_multi_close(struct inode * inode, struct file * file)
{
    return 0;
}


static struct file_operations gpioi2c_multi_fops = {
    .owner      = THIS_MODULE,
    //.ioctl      = gpioi2c_multi_ioctl,
    .unlocked_ioctl = gpioi2c_multi_ioctl,
    .open       = gpioi2c_multi_open,
    .release    = gpioi2c_multi_close
};


static struct miscdevice gpioi2c_multi_dev = {
   .minor	= MISC_DYNAMIC_MINOR,
   .name	= "gpioi2c_multi",
   .fops	= &gpioi2c_multi_fops,
};

static int __init gpio_multi_i2c_init(void)
{
    int ret;
    //unsigned int reg;

    ret = misc_register(&gpioi2c_multi_dev);
    if(0 != ret)
    	return -1;

#if 1
    //printk(KERN_INFO OSDRV_MODULE_VERSION_STRING "\n");
    //reg = HW_REG(SC_PERCTRL1);
    //reg |= 0x00004000;
    //HW_REG(SC_PERCTRL1) = reg;
	#if defined(CONFIG_MULTI_I2C)
		sema_init(&_gpio_i2c_multi_sem, 1);

		_i2c_sda=SDA;
		_i2c_scl=SCL;
		_i2c_sda_reg=GPIO_I2C_SDA_REG;
		_i2c_scl_reg=GPIO_I2C_SCL_REG;
		_i2c_sdascl_reg=GPIO_I2C_SCLSDA_REG;

		i2c_set(_i2c_scl | _i2c_sda);
	#else
    	i2c_set(SCL | SDA);
	#endif
#endif
    return 0;
}

static void __exit gpio_multi_i2c_exit(void)
{
    misc_deregister(&gpioi2c_multi_dev);
}


module_init(gpio_multi_i2c_init);
module_exit(gpio_multi_i2c_exit);

#ifdef MODULE
//#include <linux/compile.h>
#endif
//MODULE_INFO(build, UTS_VERSION);
MODULE_LICENSE("GPL");




