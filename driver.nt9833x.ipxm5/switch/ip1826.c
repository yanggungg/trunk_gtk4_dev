#include <sys/types.h>
#include <linux/mii.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "ip1826.h"

#define SIOCGMIIREG 0x8948
#define SIOCSMIIREG 0x8949

static struct ifreq ifr;
static int _fd = 0;

int mdio_read(int phyaddr, int regaddr)
{
	struct mii_ioctl_data mii;
	
	memset(&mii, 0x00, sizeof(mii));

	mii.phy_id = phyaddr;
	mii.reg_num = regaddr;

	ifr.ifr_data = &mii;

	if (ioctl(_fd, SIOCGMIIREG, &ifr) < 0) {
		fprintf(stderr, "SIOCGMIIREG on %s failed: %s\n", ifr.ifr_name,
				strerror(errno));
		return -1;
	}

	return mii.val_out;
}

void mdio_write(int phyaddr, int regaddr, int value)
{
	struct mii_ioctl_data mii;

	memset(&mii, 0x00, sizeof(mii));

	mii.phy_id = phyaddr;
	mii.reg_num = regaddr;
	mii.val_in = value;

	ifr.ifr_data = &mii;

	if (ioctl(_fd, SIOCSMIIREG, &ifr) < 0) {
		fprintf(stderr, "SIOCSMIIREG on %s failed: %s\n", ifr.ifr_name,
				strerror(errno));
	}
}

void ip1826_write_phy_data(unsigned char port, unsigned char mii_addr, unsigned short data)
{
	unsigned char phy_addr = 0;
	unsigned short phy_cmd = 0;

	mdio_write(port, IP1826_PHY_DATA, data);

	if (port == 17) {
		phy_addr = 0x2;
	} else {
		phy_addr = port + 0x8;
	}

	phy_cmd = phy_addr;
	phy_cmd |= ((unsigned short)(mii_addr & 0x1f) << 5);

	/* Start Command, Write Operation */ 
	phy_cmd |= (unsigned short)(0x1 << 14);
	phy_cmd |= (unsigned short)(0x1 << 15);

	mdio_write(port, IP1826_PHY_CMD, phy_cmd);
}

unsigned short ip1826_read_phy_data(unsigned char port, unsigned char mii_addr)
{
	unsigned char phy_addr = 0;
	unsigned short phy_cmd = 0, data = 0;

	if (port == 17) {
		phy_addr = 0x2;
	} else {
		phy_addr = port + 0x8;
	}

	phy_cmd = phy_addr;
	phy_cmd |= ((unsigned short)(mii_addr & 0x1f) << 5);

	/* Start Command, Read Operation */ 
	phy_cmd |= (unsigned short)(0x1 << 15);

	mdio_write(port, IP1826_PHY_CMD, phy_cmd);

	do {
		data = mdio_read(port, IP1826_PHY_CMD);
	} while ((data & ((unsigned short) 0x1 << 13)) == 0);

	return mdio_read(port, IP1826_PHY_DATA);
}

void ip1826_dump_phy_register(void)
{
	int port = 0, addr = 0, data = 0;
	
	printf("         ");
	for (port = 0; port < 0x12; port++) {
		printf("|0x%04x| ", port);
	}

	for (addr = 0; addr < 0x20; addr++) {
		printf("\n|0x%04x| ", addr);
		for (port = 0; port < 0x12; port++) {
			data = ip1826_read_phy_data(port, addr);
			printf("[0x%04x] ", data);
		}
	}

	printf("\n");
}

void ip1826_dump_register(void)
{
	int addr = 0, data = 0;
	
	printf("         ");
	for (addr = 0; addr < 0x10; addr++) {
		printf("|0x%04x| ", addr);
	}

	for (addr = 0; addr < 0x100; addr++) {

		if (addr % 16 == 0){
			printf("\n|0x%04x| ", addr);
		}

		data = mdio_read(0, addr);
		printf("[0x%04x] ", data);
	}

	printf("\n");
}

int main(int argc, char** argv)
{
	char name[] = "ip1826";// driver name
	unsigned int phyaddr = 0, regaddr = 0;
	unsigned short data = 0;

	_fd = socket(AF_INET, SOCK_DGRAM, 0);
	if (_fd < 0) {	
		printf("[%s] _fd = %d Open Error\n", __FUNCTION__, _fd);
	}
	strncpy(ifr.ifr_name, name, IFNAMSIZ - 1);

	if (argc < 2) {
		goto error_print;
	}

	if (strcmp(argv[1], "rd") == 0) {
		if (argc < 4) {
			goto error_print;
		}

		phyaddr = strtoul(argv[2], NULL, 10);
		regaddr = strtoul(argv[3], NULL, 10);
		data = mdio_read(phyaddr, regaddr);
		printf("[%s] phyaddr = 0x%x regaddr = 0x%x data = 0x%x\n", 
				__FUNCTION__, phyaddr, regaddr, data);
	} else if (strcmp(argv[1], "wr") == 0) {
		if (argc < 5) {
			goto error_print;
		}
		phyaddr = strtoul(argv[2], NULL, 10);
		regaddr = strtoul(argv[3], NULL, 10);
		data = strtoul(argv[4], NULL, 10);
		mdio_write(phyaddr, regaddr, data);
		printf("[%s] phyaddr = 0x%x regaddr = 0x%x data = 0x%x\n", 
				__FUNCTION__, phyaddr, regaddr, data);

	} else if (strcmp(argv[1], "rdp") == 0) {
		unsigned short port = 0, mii_addr = 0;

		if (argc < 4)
			goto error_print;

		port = strtoul(argv[2], NULL, 10);
		mii_addr = strtoul(argv[3], NULL, 10);

		data = ip1826_read_phy_data(port, mii_addr);

		printf("[%s] port = 0x%x mii_addr = 0x%x data = 0x%x\n", 
				__FUNCTION__, port, mii_addr, data);
	} else if(strcmp(argv[1], "wrp") == 0) {
		unsigned short port = 0, mii_addr = 0;

		if (argc < 5)
			goto error_print;

		port = strtoul(argv[2], NULL, 10);
		mii_addr = strtoul(argv[3], NULL, 10);
		data = strtoul(argv[4], NULL, 10);

		ip1826_write_phy_data(port, mii_addr, data);

		printf("[%s] port = 0x%x mii_addr = 0x%x data = 0x%x\n", 
				__FUNCTION__, port, mii_addr, data);
	} else if (strcmp(argv[1], "dump") == 0) {
		ip1826_dump_register();
	} else if(strcmp(argv[1] , "phydump") == 0) {
		ip1826_dump_phy_register();
	} else {
		goto error_print;
	}

	close(_fd);
	return 0;

error_print:
	printf("usage : \n");
	printf(" rd [port] [regaddr]\n");
	printf(" wr [port] [regaddr] [data]\n");
	printf(" rdp [port] [regaddr]\n");
	printf(" wrp [port] [regaddr] [data]\n");
	printf(" dump\n");
	printf(" phydump\n");
	close(_fd);
	return -1;
}
