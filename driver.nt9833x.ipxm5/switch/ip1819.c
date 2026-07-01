#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include <linux/mii.h>
#include <sys/socket.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <arpa/inet.h>

#include "ip1819_switch.h"

#define SIOCGMIIREG 0x8948
#define SIOCSMIIREG 0x8949


struct itx_ip1819_switch_data {
	struct mii_ioctl_data mii;
	unsigned char page;
};

static struct ifreq ifr;
static int _fd = 0;

int mdio_read(int phyaddr, unsigned char page, int regaddr)
{
	struct itx_ip1819_switch_data ip1819;
	
	memset(&ip1819, 0x00, sizeof(ip1819));

	ip1819.page = page;
	ip1819.mii.phy_id = phyaddr;
	ip1819.mii.reg_num = regaddr;

	ifr.ifr_data = &ip1819;

	if (ioctl(_fd, SIOCGMIIREG, &ifr) < 0) {
		fprintf(stderr, "SIOCGMIIREG on %s failed: %s\n", ifr.ifr_name,
				strerror(errno));
		return -1;
	}

	return ip1819.mii.val_out;
}

void mdio_write(int phyaddr, unsigned char page, int regaddr, int value)
{
	struct itx_ip1819_switch_data ip1819;

	memset(&ip1819, 0x00, sizeof(ip1819));

	ip1819.page = page;
	ip1819.mii.phy_id = phyaddr;
	ip1819.mii.reg_num = regaddr;
	ip1819.mii.val_in = value;

	ifr.ifr_data = &ip1819;

	if (ioctl(_fd, SIOCSMIIREG, &ifr) < 0) {
		fprintf(stderr, "SIOCSMIIREG on %s failed: %s\n", ifr.ifr_name,
				strerror(errno));
	}
}


int main(int argc, char** argv)
{
	char name[] = "ip1819";// driver name
	unsigned int phyaddr = 0, regaddr = 0;
	unsigned short data = 0;
	unsigned char page = 0;

	_fd = socket(AF_INET, SOCK_DGRAM, 0);
	if (_fd < 0) {	
		printf("[%s] _fd = %d Open Error\n", __FUNCTION__, _fd);
	}
	strncpy(ifr.ifr_name, name, IFNAMSIZ - 1);

	if (argc < 2) {
		goto error_print;
	}

	if (strcmp(argv[1], "rd") == 0) {
		if (argc < 5) {
			goto error_print;
		}

		phyaddr = strtoul(argv[2], NULL, 16);
		page = strtoul(argv[3], NULL, 16);
		regaddr = strtoul(argv[4], NULL, 16);
		data = mdio_read(phyaddr, page, regaddr);
		printf("[%s] phyaddr = 0x%x page 0x%x regaddr = 0x%x data = 0x%x\n", __FUNCTION__, phyaddr, page, regaddr, data);
	} else if (strcmp(argv[1], "wr") == 0) {
		if (argc < 6) {
			goto error_print;
		}

		phyaddr = strtoul(argv[2], NULL, 16);
		page = strtoul(argv[3], NULL, 16);
		regaddr = strtoul(argv[4], NULL, 16);
		data = strtoul(argv[5], NULL, 16);
		mdio_write(phyaddr, page, regaddr, data);
		printf("[%s] phyaddr = 0x%x page 0x%x regaddr = 0x%x data = 0x%x\n", __FUNCTION__, phyaddr, page, regaddr, data);

	} else {
		goto error_print;
	}

	close(_fd);
	return 0;

error_print:
	printf("usage : \n");
	printf(" rd [port] [page] [regaddr]\n");
	printf(" wr [port] [page] [regaddr] [data]\n");
	close(_fd);
	return -1;
}
