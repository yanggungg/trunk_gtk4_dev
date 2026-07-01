#include <stdio.h>
#include <string.h>
#include "unistd.h"

int main(int argc, char** argv)
{
	unsigned short data;
	int dev, reg;

	if (argc != 3)
		return 1;
	if (strlen(argv[1]) > 2 || strlen(argv[1]) < 1)
		return 1;
	if (strlen(argv[2]) > 2 || strlen(argv[2]) < 1)
		return 1;
	sscanf(argv[1], "%02x", &dev);
	sscanf(argv[2], "%02x", &reg);

	data = syscall(__NR_swdrv, 4, dev, reg);
	printf("[%04x]\n", data & 0xffff);
	return 0;
}
