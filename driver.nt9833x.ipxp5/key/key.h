/* set tabspace4 */
/****************************************************************************
*  (c) COPYRIGHT 2006  Intellix                                             *
*  																			*
*  ALL RIGHT RESERVED														*
*  																			*
*  Intellix 																*
*																			*
* ***************************************************************************


	$Author: choissinf $

  	$Date: 2009-04-29 17:58:40 $	

  ..........................................................................

	MODULE		: keypad.h
	DESCRIPTION:

	keypad driver header file

  ..........................................................................
*/ 
#ifndef KEY_H_
#define KEY_H_

#define KEY_TRUE						1
#define KEY_FALSE						0

#define	KEY_DEV_NAME					"key"
#define	KEY_POLLING_INTERVAL(x)			((x)*HZ/100)

#define	KEY_MAX_QUEUE_CNT				128

#define KEY_MAX_NR						1

#define KEY_GPIO_BANK					1
#define KEY_GPIO_PIN					19

#define KEY_IOCTL_MAGIC					'a'

#define KEY_FLAG_ENABLE					_IO(KEY_IOCTL_MAGIC,      0)
#define KEY_FLAG_DISABLE				_IO(KEY_IOCTL_MAGIC,      1)
#define KEY_IOCTL_MAXNR					2

#define GIO(bk,io)						((32*bk)+io)



#endif /*KEY_H_*/

