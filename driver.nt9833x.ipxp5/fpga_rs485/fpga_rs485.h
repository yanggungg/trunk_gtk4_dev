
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

#ifndef	_FPGA_RS485_H_
#define	_FPGA_RS485_H_

#include <linux/poll.h>
#include "fpga_rs485_ioctl.h"

#define	FPGA_RS485_DEV_MAJOR			(238)
#define	FPGA_RS485_DEV_NAME_MINOR0		"fpga_rs485"
#define	FPGA_RS485_DEV_NAME_MINOR1		"fpga_rs485_uart1"

#define FPGA_RS485_POLLING_INTERVAL(x)  ((x)*HZ/100)

#define FPGA_RS485_READ_MAX				(1024)		//MAX_QUEUE_CNT

#define FPGA_RS485_UART0_BASE			0x610
#define FPGA_RS485_UART1_BASE			0x620

#if 0
	#define FPGA_RS485_UART0_RHR			0x600
#else
	#define FPGA_RS485_UART0_RHR			0x610
#endif

#define FPGA_RS485_UART0_THR			0x600
#define FPGA_RS485_UART0_DLL			0x600
#define FPGA_RS485_UART0_IER			0x601
#define FPGA_RS485_UART0_DLM			0x601
#define FPGA_RS485_UART0_FCR			0x602
#define FPGA_RS485_UART0_LCR			0x603
#define FPGA_RS485_UART0_MCR			0x604
#define FPGA_RS485_UART0_LSR			0x605
#define FPGA_RS485_UART0_MSR			0x606
#define FPGA_RS485_UART0_SPR			0x607

#define RHR								0
#define	THR								0
#define	DLL								0
#define	IER								1
#define	ISR								2
#define	FCR								2
#define	LCR								3
#define	MCR								4
#define	LSR								5
#define	MSR								6
#define	SPR								7
#define	DLM								1

#define	FPGA_RS485_UART_CLOCK_FREQ		24000000
#define FPGA_RS485_UART_PARITY_NONE		0
#define FPGA_RS485_UART_PARITY_ODD		1
#define FPGA_RS485_UART_PARITY_EVEN		3

#define FPGA_RS485_UART_BYTE_5			0
#define FPGA_RS485_UART_BYTE_6			1
#define FPGA_RS485_UART_BYTE_7			2
#define FPGA_RS485_UART_BYTE_8			3

#define FPGA_RS485_UART_STOP_1			0
#define FPGA_RS485_UART_STOP_2			1

#endif	//_FPGA_RS485_H_




