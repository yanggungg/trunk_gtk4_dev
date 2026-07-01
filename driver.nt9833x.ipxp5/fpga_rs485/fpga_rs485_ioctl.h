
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

  ..........................................................................
*/

#ifndef	_FPGA_RS485_IOCTL_H
#define	_FPGA_RS485_IOCTL_H

#define FPGA_RS485_DEV_FILE_NAME		"/dev/fpga_rs485"

#define FPGA_RS485_IOCTL_MAGIC			'u'
#define FPGA_RS485_IOCTL_MAXNR			(4)	//총 ioctl 명령어의 수를 써주면 됨

#define FPGA_RS485_IOCRL_READQ_FREE		_IO( FPGA_RS485_IOCTL_MAGIC, 0 )
#define FPGA_RS485_IOCRL_REG_INIT		_IO( FPGA_RS485_IOCTL_MAGIC, 1 )
#define FPGA_RS485_IOCRL_SET_BAUDRATE	_IOR(FPGA_RS485_IOCTL_MAGIC, 2, unsigned int)
#define FPGA_RS485_IOCRL_GET_BAUDRATE	_IOW(FPGA_RS485_IOCTL_MAGIC, 3, unsigned int)

#define FPGA_RS485_BAUDRATE_2400		1
#define FPGA_RS485_BAUDRATE_4800		2
#define FPGA_RS485_BAUDRATE_9600		3
#define FPGA_RS485_BAUDRATE_14400		4
#define FPGA_RS485_BAUDRATE_19200		5
#define FPGA_RS485_BAUDRATE_38400		6
#define FPGA_RS485_BAUDRATE_57600		7
#define FPGA_RS485_BAUDRATE_115200		8

#endif	//_FPGA_RS485_IOCTL_H

