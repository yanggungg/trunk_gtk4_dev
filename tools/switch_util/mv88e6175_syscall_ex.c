#include <stdio.h>
#include "unistd.h"

#define MVSW_CMD_ZERO			(0)
#define MVSW_CMD_SHOW_PORTS		(1)
#define MVSW_CMD_SHOW_PHYS		(2)
#define MVSW_CMD_SHOW_ATU		(3)
#define MVSW_CMD_READ_REG		(4)
#define MVSW_CMD_WRITE_REG		(5)
#define MVSW_CMD_FIND_MAC		(6)

int main(int argc, char** argv)
{
	int cmd   = (-1);
	int data1 = (-1);
	int data2 = (-1);
	int data3 = (-1);
	int rtn = (-1);

	const unsigned char test_mac[6] = { 0x00, 0x11, 0x5f, 0xf0, 0x03, 0xd2 };
	cmd = MVSW_CMD_FIND_MAC;
	data1 = 3;
	data2 = 0x00115ff0;
	data3 = 0x03d20000;
	rtn = syscall(__NR_swdrv, cmd, data1, data2, data3);
	printf("result: %d\n", rtn);
	return 0;
	

	while (1)
	{
		printf("\n\t\t0. Quit");
		printf("\n\t\t1. Show Port Registers");
		printf("\n\t\t2. Show PHY Registers");
		printf("\n\t\t3. Show ATU Table");
		printf("\n\t\t4. Read register");
		printf("\n\t\t5. Write register");
		printf("\n\tCommand: ");
		scanf("%d", &cmd);

		switch(cmd)
		{
			case MVSW_CMD_ZERO:
				return 0;
			case MVSW_CMD_SHOW_PORTS:
			case MVSW_CMD_SHOW_PHYS:
			case MVSW_CMD_SHOW_ATU:
				syscall(__NR_swdrv, cmd);
				break;
			case MVSW_CMD_READ_REG:
				printf("\tDevice Number: ");
				scanf("%02x", &data1);
				printf("\tRegiter Number: ");
				scanf("%02x", &data2);
				rtn = syscall(__NR_swdrv, cmd, data1, data2);
				printf("Result: %04x\n", rtn & 0xffff);
				break;
			case MVSW_CMD_WRITE_REG:
				printf("\tDevice Number: ");
				scanf("%02x", &data1);
				printf("\tRegiter Number: ");
				scanf("%02x", &data2);
				printf("\tData: ");
				scanf("%04x", &rtn);
				syscall(__NR_swdrv, cmd, data1, data2, rtn);
				break;
			default:
				printf("\n\nInput Wrong t(-_-)t\n");
				return 0;
		}

		break;
	}

	return 0;
}
