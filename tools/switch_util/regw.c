#include <stdio.h>
#include <string.h>
#include "unistd.h"

int main(int argc, char** argv)
{
	int temp;
	int dev;
	int reg;
	unsigned short data;

	if (argc != 4)
		return 1;
	if (strlen(argv[1]) > 2 || strlen(argv[1]) < 1)
		return 1;
	if (strlen(argv[2]) > 2 || strlen(argv[2]) < 1)
		return 1;
	if (strlen(argv[3]) > 4 || strlen(argv[3]) < 1)
		return 1;

	sscanf(argv[1], "%x", &temp);
	dev = temp;

	sscanf(argv[2], "%x", &temp);
	reg = temp;

	sscanf(argv[3], "%x", &temp);
	data = temp;

	syscall(__NR_swdrv, 5, dev, reg, data);
	return 0;
}

