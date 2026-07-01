#ifndef ALARM_OUT_H_
#define ALARM_OUT_H_

#define	DEV_NAME_ALARM_OUT			"alarm_out"

#define	MAKE_SHORT(hi, lo)			((((hi) << 8) & 0xff00) + ((lo) & 0xff))
#define	BYTE_LO(x)					((x) & 0xff)
#define	BYTE_HI(x)					(((x) >> 8) & 0xff)

// physical base address

// alarm out type
typedef enum _ALARM_OUT_TYPE_E {
	ALARM_OUT_TYPE_NO	= 0,
	ALARM_OUT_TYPE_NC	= 1,
} ALARM_OUT_TYPE;

typedef enum _ALARM_OUT_GPIO_ACT_E {
	ALARM_OUT_GPIO_LOW	= 0,
	ALARM_OUT_GPIO_HIGH	= 1
} ALARM_OUT_GPIO_ACT;

typedef enum _ALARM_OUT_NR_E
{
	// Digital
	ALARM_OUT_D_NR_1		= 1,
	ALARM_OUT_D_NR_2		= 2,
	ALARM_OUT_D_NR_4		= 4,
	ALARM_OUT_D_NR_8		= 8,
	ALARM_OUT_D_NR_16		= 16,

	// Analog
	ALARM_OUT_A_NR_16		= 16,

	ALARM_OUT_MAX_NR		= 32,

} ALARM_OUT_NR;

#define	ALARM_OUT_UNTIL_KEYIN		-2

/* Pin configurations */
#define GPIO_INPUT					0x0
#define GPIO_OUTPUT					0x1

#define GIO(bk,io)					((32*bk)+io)

#define ALARM_OUT_GPIO_BANK			9
#define ALARM_OUT_GPIO_PIN			1

struct alarm_out_cmd {
	int ch;
	int period;		// per 100ms  if -1 forever
};

#define	ALARM_OUT_IOCTL_MAGIC		's'

#define	ALARM_OUT_ON				_IOW(ALARM_OUT_IOCTL_MAGIC,	0,	struct alarm_out_cmd)	// 1 ch
#define	ALARM_OUT_OFF				_IOW(ALARM_OUT_IOCTL_MAGIC,	1,	int)	// 1 ch
#define ALARM_OUT_ARI_FLAG_OFF      _IO(ALARM_OUT_IOCTL_MAGIC,  2)
#define ALARM_OUT_ARI_FLAG_ON       _IO(ALARM_OUT_IOCTL_MAGIC,  3)
#define ALARM_OUT_ENABLE            _IO(ALARM_OUT_IOCTL_MAGIC,  4)
#define	ALARM_OUT_SET_ALL			_IOW(ALARM_OUT_IOCTL_MAGIC,	5,	int)	// 16ch - bitfield
#define	ALARM_OUT_CHG_MODE			_IOW(ALARM_OUT_IOCTL_MAGIC,	6,	int)	// channel bitmask
#define	ALARM_OUT_GET_MODE			_IOR(ALARM_OUT_IOCTL_MAGIC,	7,	unsigned int)	// channel bitmask

#define	ALARM_OUT_IOCTL_MAXNR		8

#define	ALARM_OUT_POLLING_INTERVAL(x)	((x)*HZ/100)

#endif /*ALARM_OUT_H_*/
