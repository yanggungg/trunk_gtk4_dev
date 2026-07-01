/* set tabspace4 */
/****************************************************************************
*  (c) COPYRIGHT 2006  Intellix                                             *
*  																			*
*  ALL RIGHT RESERVED														*
*  																			*
*  Intellix 																*
*																			*
* ***************************************************************************


	$Author: pakkhman

  	$Date: 2013/04/03 16:48:25

  ..........................................................................

	MODULE		: alarm_in.h
	DESCRIPTION:

	alarm in driver header file

  ..........................................................................
*/ 
#ifndef ALARM_IN_H_
#define ALARM_IN_H_

#define	DEV_NAME_ALARM_IN				"alarm_in"

#define	ALARM_IN_CHANNEL_NR				1
#define ALARM_IN_ARI_PANIC_NR			0
#define	ALARM_IN_NR						(ALARM_IN_CHANNEL_NR + ALARM_IN_ARI_PANIC_NR)

#define	ALARM_IN_MAX_QUEUE_CNT			128

#define	MAKE_SHORT(hi, lo)				((((hi) << 8) & 0xff00) + ((lo) & 0xff))

#define GIO(bk,io) ((32*bk)+io)

/**
	physical base address
**/

// alarm in type
typedef enum _ALARM_IN_TYPE_E {
	ALARM_IN_TYPE_NO	= 0,
	ALARM_IN_TYPE_NC	= 1,
} ALARM_IN_TYPE;

typedef enum _ALARM_NR_E
{
	ALARM_NR_1		= 1,
	ALARM_NR_2		= 2,
	ALARM_NR_4		= 4,
	ALARM_NR_8		= 8,
	ALARM_NR_16		= 16,

	ALARM_NR_MAX	= 18,		// ARI + PANIC

} ALARM_NR;


#define	ALARM_IN_IOCTL_MAGIC			's'

#define ALARM_IN_ONOFF					_IOW(ALARM_IN_IOCTL_MAGIC,   	0, int)
#define	ALARM_IN_SCAN_ON				_IOW(ALARM_IN_IOCTL_MAGIC,		1, int)
#define	ALARM_IN_SCAN_OFF				_IOW(ALARM_IN_IOCTL_MAGIC,		2, int)
#define	ALARM_IN_CHG_MODE				_IOW(ALARM_IN_IOCTL_MAGIC,		3, int)
#define	ALARM_IN_SCAN_ALL_ON			_IO(ALARM_IN_IOCTL_MAGIC,		4)
#define	ALARM_IN_SCAN_ALL_OFF			_IO(ALARM_IN_IOCTL_MAGIC,		5)
#define ALARM_IN_SCAN_ARI_PANIC_BIT		_IOR(ALARM_IN_IOCTL_MAGIC,		6, unsigned char)
#define ALARM_IN_REG_DUMP				_IOR(ALARM_IN_IOCTL_MAGIC,		7, unsigned int)
#define ALARM_IN_READ					_IOR(ALARM_IN_IOCTL_MAGIC,      8,  unsigned int)
#define ALARM_IN_GET_CURR_VAL			_IOR(ALARM_IN_IOCTL_MAGIC,      9,  unsigned int)

#define	ALARM_IN_IOCTL_MAXNR			10

#define	POLLING_INTERVAL_ALARM_IN(x)	((x)*HZ/100)

#endif /*ALARM_IN_H_*/

