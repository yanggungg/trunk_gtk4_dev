#ifndef CHIPDUMP_H_
#define CHIPDUMP_H_

#define CHIPDUMP_DEV_NAME			"chipdump"

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
	#define CHIPDUMP_DEV_MAJOR			255
#endif

#define MODULE_NAME					"CHIPDUMP"
#define MODULE_VENDOR				"ITX security"
#define DOT							"."

#define MODULE_MAJOR				"1"
#define MODULE_MINOR				"0"
#define MODULE_BUILD				"002"

#define CHIPDUMP_TRUE				1
#define CHIPDUMP_FALSE				0

#define dprintk(num, format, args...) \
	do { \
		if (debug >= num) \
			printk(format, ##args); \
	} while (0)

struct chipdump_info_rd
{
    unsigned int    addr;
    unsigned int    length;
};


#define CHIPDUMP_POLLING_INTERVAL(x)			((x)*HZ/100)

#define CHIPDUMP_IOCTL_MAGIC								'r'
#define CHIPDUMP_IOCTL_MAXNR								2

#define CHIPDUMP_REG_RD_BYTE						_IOR(CHIPDUMP_IOCTL_MAGIC,    0, unsigned int)
#define CHIPDUMP_REG_RD_LENGTH						_IOR(CHIPDUMP_IOCTL_MAGIC,    1, struct chipdump_info_rd)

#endif

