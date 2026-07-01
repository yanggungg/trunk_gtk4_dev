#include <unistd.h>
#include <string.h>
#include <fcntl.h>      //for open
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/mount.h>

#include <glib.h>

#include "nf_util_mount.h"

gboolean fwup_tmpfs_mount(void)
{
	char cmd[256] = {0,};
	int ret = 0;

	sprintf(cmd, "mount -t tmpfs -o size=160M tmpfs /tmp");
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s|%d] Fail\n", __FUNCTION__, __LINE__);
		return FALSE;
	}

	return TRUE;
}

gboolean fwup_ubifs_mount(void)
{
	char cmd[256] = {0,};
	int ret = 0;

	sprintf(cmd, "ubiattach /dev/ubi_ctrl -m 7");
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s|%d] Fail\n", __FUNCTION__, __LINE__);
		return FALSE;
	}

	memset(cmd, 0x00, sizeof(cmd));

	//  mount -t ubifs ubi0:rootfs /mnt/mtd
	sprintf(cmd, "mount -t ubifs ubi0:rootfs /mnt");
	system(cmd);

	if (ret != 0) {
		printf("[%s|%d] Fail\n", __FUNCTION__, __LINE__);
		return FALSE;
	}

	return TRUE;
}

gboolean fwup_ubifs_unmount(void)
{
	char cmd[256] = {0,};
	int ret = 0;

	sprintf(cmd, "umount /mnt");
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s|%d] Fail\n", __FUNCTION__, __LINE__);
		return FALSE;
	}

	sprintf(cmd, "ubidetach /dev/ubi_ctrl -d 0");
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s|%d] Fail\n", __FUNCTION__, __LINE__);
		return FALSE;
	}

	return TRUE;
}

gboolean fwup_u_unmount(char *path)
{
	if(umount(path) != 0) {
		printf("Unmount error.. [%s]\n", path);

		return FALSE;
	}
	else {
		printf("Unmount finish.. [%s]\n", path);

		return TRUE;
	}
}

