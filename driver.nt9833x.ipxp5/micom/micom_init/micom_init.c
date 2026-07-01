#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/poll.h>
#include <sys/ioctl.h>

#define BAUDRATE_01	B110
#define BAUDRATE_02	B300
#define BAUDRATE_03	B600
#define BAUDRATE_04	B1200
#define BAUDRATE_05 B2400
#define BAUDRATE_06 B4800
#define BAUDRATE_07 B9600
#define BAUDRATE_08 B9600
#define BAUDRATE_09 B19200
#define BAUDRATE_10 B38400
#define BAUDRATE_11 B38400
#define BAUDRATE_12 B57600
#define BAUDRATE_13 B115200

#define _POSIX_SOURCE 1 /* POSIX compliant source */
#define FALSE 0
#define TRUE 1

volatile int STOP=FALSE;

int uart_handle = -1;
struct termios oldtio,newtio;

/*
int open_qc_uart(unsigned char *dev , int baudrate);
int close_qc_uart(void);
int qc_uart_read(unsigned char *buf , int leng);
int qc_uart_write(unsigned char *buf , int leng);
*/


//=============================================================================
// open_qc_uart : open uart device.
// param1		: device name. like that "/dev/ttyS0"
// param2		: baudrate (0 ~ 12)
//				: 00 - 110 bps
//				: 01 - 300 bps
//				: 02 - 600 bps
//				: 03 - 1200 bps
//				: 04 - 2400 bps
//				: 05 - 4800 bps
//				: 06 - 9600 bps
//				: 07 - 14400 bps
//				: 08 - 19200 bps
//				: 09 - 38400 bps
//				: 10 - 56000 bps
//				: 11 - 57600 bps
//				: 12 - 115200 bps
// return		: -1 (error) , other open success.
//=============================================================================
int open_qc_uart(unsigned char *dev , int baudrate)
{
		if(uart_handle != -1)
		{
			return -1;
		}

	    uart_handle = open(dev, O_RDWR | O_NONBLOCK );

		if(uart_handle < 0)
		{
			perror(dev);
			return -1;
		}
        tcgetattr(uart_handle,&oldtio);
        bzero(&newtio, sizeof(newtio));

		switch(baudrate)
		{
			case 0:
				newtio.c_cflag = BAUDRATE_01 | CS8 | CLOCAL | CREAD | PARENB;
			break;
			case 1:
				newtio.c_cflag = BAUDRATE_02 | CS8 | CLOCAL | CREAD | PARENB;
			break;
			case 2:
				newtio.c_cflag = BAUDRATE_03 | CS8 | CLOCAL | CREAD | PARENB;
			break;
			case 3:
				newtio.c_cflag = BAUDRATE_04 | CS8 | CLOCAL | CREAD | PARENB;
			break;
			case 4:
				newtio.c_cflag = BAUDRATE_05 | CS8 | CLOCAL | CREAD | PARENB;
			break;
			case 5:
				newtio.c_cflag = BAUDRATE_06 | CS8 | CLOCAL | CREAD | PARENB;
			break;
			case 6:
				newtio.c_cflag = BAUDRATE_07 | CS8 | CLOCAL | CREAD | PARENB;
			break;
			case 7:
				newtio.c_cflag = BAUDRATE_08 | CS8 | CLOCAL | CREAD | PARENB;
			break;
			case 8:
				newtio.c_cflag = BAUDRATE_09 | CS8 | CLOCAL | CREAD | PARENB;
			break;
			case 9:
				newtio.c_cflag = BAUDRATE_10 | CS8 | CLOCAL | CREAD | PARENB;
			break;
			case 10:
				newtio.c_cflag = BAUDRATE_11 | CS8 | CLOCAL | CREAD | PARENB;
			break;
			case 11:
				newtio.c_cflag = BAUDRATE_12 | CS8 | CLOCAL | CREAD | PARENB;
			break;
			case 12:
				newtio.c_cflag = BAUDRATE_13 | CS8 | CLOCAL | CREAD | PARENB;
			break;
			default:
				newtio.c_cflag = BAUDRATE_13 | CS8 | CLOCAL | CREAD;
		}
        
        newtio.c_iflag &= ~(ICANON | ECHO | ECHOE | ISIG);
        newtio.c_oflag = 0;
        newtio.c_lflag = 0;
        newtio.c_cc[VTIME]    = 10;
        newtio.c_cc[VMIN]     = 2;


        memset(&newtio,0,sizeof(newtio));
        newtio.c_iflag=0;
        newtio.c_oflag=0;
        newtio.c_cflag=CS8|CREAD|CLOCAL;           // 8n1, see termios.h for more information
        newtio.c_lflag=0;
        newtio.c_cc[VMIN]=1;
        newtio.c_cc[VTIME]=5;

        cfsetospeed(&newtio,B115200);            // 115200 baud
        cfsetispeed(&newtio,B115200);            // 115200 baud

        tcflush(uart_handle, TCIFLUSH);
        tcsetattr(uart_handle,TCSANOW,&newtio);
		return 0;
}

//=============================================================================
//	close_qc_uart	: close uart
//	return			: -1 (error) , other close success
//=============================================================================
int close_qc_uart(void)
{
	if(uart_handle == -1) return -1;
	tcsetattr(uart_handle,TCSANOW,&oldtio);
	close(uart_handle);
	uart_handle = -1;
	return 0;
}

int main(int argc, char **argv)
{
	int fd; /* File descriptor for the port */
	struct termios options;
	char c;
	
	fd = open_qc_uart("/dev/ttyS3", 12);	
	if (fd < 0) {
        printf("ERROR : can't open uart deivce fd = %d \n", fd);
		return -1;
    } else {
		printf("[%s] Micom UART3 OPEN\n", __FUNCTION__);
	}

	return 0;
}
