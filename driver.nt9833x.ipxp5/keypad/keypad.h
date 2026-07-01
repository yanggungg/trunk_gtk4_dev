/* set tabspace4 */
/****************************************************************************
*  (c) COPYRIGHT 2006  Intellix                                             *
*                                                                              *
*  ALL RIGHT RESERVED                                                        *
*                                                                              *
*  Intellix                                                                 *
*                                                                            *
* ***************************************************************************


    $Author: choissinf $

      $Date: 2009-04-29 17:58:40 $    

  ..........................................................................

    MODULE        : keypad.h
    DESCRIPTION:

    keypad driver header file

  ..........................................................................
*/ 

// #include <asm/io.h>

#ifndef KEYPAD_H_
#define KEYPAD_H_

#define DEV_NAME_KEYPAD			"keypad"
#define KEYPAD_DEV_MAJOR        244
#define KEYPAD_DEV_MINOR        0

#define SHUTTLE_DEV_NAME        "shuttle"
#define SHUTTLE_DEV_MAJOR       246
#define SHUTTLE_DEV_MINOR       0

#define KEYPAD_MAX_NR           64

#define MAKE_SHORT(hi, lo)      ((((hi) << 8) & 0xff00) + ((lo) & 0xff))

// physical base address
//#define CS4                   0x06000000

#define KEYPAD_OFFSET1          (0x80000000)
#define KEYPAD_OFFSET2          (0x81000000)
#define KEYPAD_LED_OFFSET       (0x80000000)

//#define KEYPAD_ADDR           (CS4 + KEYPAD_OFFSET)
//#define KEYPAD_LED_ADDR       (CS4 + KEYPAD_LED_OFFSET)

struct keypad_data {
    unsigned int lo;
    unsigned int hi;
};

#define KEYPAD_LED_MASK         0x000000ff
#define KEYPAD_LED_PWR          0x01
#define KEYPAD_LED_NET          0x02
#define KEYPAD_LED_HDD          0x04

#define KEYPAD_IOCTL_MAGIC      'k'

//?�체 ?�으�?LED�??�고 ?�때...
#define KEYPAD_SET_LED          	_IOW(KEYPAD_IOCTL_MAGIC,    0,		struct keypad_data)
#define KEYPAD_RESET            	_IOW(KEYPAD_IOCTL_MAGIC,    1,    	int)
#define KEYPAD_DISABLE          	_IOW(KEYPAD_IOCTL_MAGIC,    2,    	int)
#define KEYPAD_ENABLE           	_IOW(KEYPAD_IOCTL_MAGIC,    3,    	int)
#define KEYPAD_LED_ON           	_IOW(KEYPAD_IOCTL_MAGIC,    4,   	unsigned int)
#define KEYPAD_LED_OFF          	_IOW(KEYPAD_IOCTL_MAGIC,    5,    	unsigned int)
#define KEYPAD_GET_STATUS       	_IOR(KEYPAD_IOCTL_MAGIC,    6,    	unsigned long long)    
#define KEYPAD_BUZZER_ON        	_IO(KEYPAD_IOCTL_MAGIC,     7)
#define KEYPAD_BUZZER_OFF       	_IO(KEYPAD_IOCTL_MAGIC,     8)
#define KEYPAD_INPUT_COUNT      	_IOR(KEYPAD_IOCTL_MAGIC,    9,    	unsigned int)    
#define KEYPAD_SET_PT_TYPE			_IOW(KEYPAD_IOCTL_MAGIC,	10,		struct keypad_name)
#define KEYPAD_GET_PT_LIST			_IOR(KEYPAD_IOCTL_MAGIC,	11,		struct keypad_pt_list)
#define KEYPAD_GET_PT_IS_KEYPOWER	_IOR(KEYPAD_IOCTL_MAGIC,	12,		unsigned int)
#define KEYPAD_GET_PT_IS_KEY		_IOR(KEYPAD_IOCTL_MAGIC,	13,		unsigned int)
#define KEYPAD_CHECK_PT_KEY  				_IOWR(KEYPAD_IOCTL_MAGIC,   14,    	unsigned int)
#define KEYPAD_IOCTL_MAXNR      15

#define KEYPAD_POLLING_INTERVAL(x)    ((x)*HZ/100)

#endif /*KEYPAD_H_*/

