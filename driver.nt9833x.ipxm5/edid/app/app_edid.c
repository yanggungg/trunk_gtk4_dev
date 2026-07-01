#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include "../itx_edid.h"

#define DEVICE_NAME_EDID "/dev/edid"

int main(int argc, char **argv)
{	
	int fd_edid=0, ret=0;
	int is_vga=0, mode=0;
	struct edid_data info;

	fd_edid = open(DEVICE_NAME_EDID, O_RDWR);
	if(fd_edid < 0) {
        printf("ERROR : can't open drv_edid\n");
		return 	-1;
	}
	else {
		printf("Open Seuccess FD[%d]\n", fd_edid);
	}

	if(argc < 2) {
		printf("too few argument!!\n");
		return 0;
	}

	is_vga=(int)strtoul(argv[1], NULL, 16);		// decoder idx	DECODER_IDX in itx_decoder.h

	if(is_vga) {
		mode=EDID_GET_RAW_DATA_VGA;
	}
	else {
		mode=EDID_GET_RAW_DATA_HDMI;
	}

	printf("Mode [%s]\n", (mode == EDID_GET_RAW_DATA_VGA) ? "VGA" : "HDMI");

	ret=ioctl(fd_edid, mode, &info);
	if(ret < 0) {
		printf("ITX EDID Ioctl Error!!! ret[%d]\n", ret);
	}


	close(fd_edid);

	return 0;	
}

