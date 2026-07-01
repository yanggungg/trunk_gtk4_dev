#include "unistd.h"
#include <stdio.h>

int main(int argc, char** argv)
{
	unsigned char mac[8] = {
		0x00, 0x11, 0x5f, 0xf0, 0x03, 0x2a, 0x00, 0x00
	};
	int data2 = (mac[0]<<24) | (mac[1]<<16) | (mac[2]<<8) | (mac[3]);
	int data3 = (mac[4]<<24) | (mac[5]<<16);
	int rtn = (-1);
	rtn = syscall(370, 9, data2, data3);
	printf("%d\n", rtn);
	return 0;
}
