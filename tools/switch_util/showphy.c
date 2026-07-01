#include "unistd.h"

int main(int argc, char** argv)
{
	syscall(__NR_swdrv, 2);
	return 0;
}
