#include <unistd.h>
#include <string.h>
#include <fcntl.h>      //for open
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <arpa/inet.h>

#include <glib.h>

#include "nf_util_image_header.h"
#include "nf_param_app.h"
#include "nf_param_fwver.h"
#include "nf_util_nandinfo.h"
#include "nf_util_fw.h"
#include "nf_util_fw_backup.h"

/*
   Extern Function Definition
*/
extern gboolean fwup_ubifs_mount(void);
extern gboolean fwup_ubifs_unmount(void);

gboolean nf_u_backup_data_save(NF_SYSMAN_APP_PARAM *app_param)
{
	char cmd[256] = {0,};
	gboolean ret=0;
	FW_VER_PARAM fwver;

	if (fwup_ubifs_mount() == 0) {
		printf("[%s] Ubifs Mount Fail\n", __FUNCTION__);
		return FALSE;
	}
	else {
		printf("[%s] Ubifs Mount Pass\n", __FUNCTION__);
	}

	sprintf(cmd, "cp -a /mnt%s/log_000.log %s", NFDVR_DATA_PATH, BACKUP_DATA_PATH);
	printf("[%s] line[%d]cmd[%s]\n", __FUNCTION__, __LINE__, cmd);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy log_000.log Fail\n", __FUNCTION__);
		goto fwup_data_save_fail;
	}
	else {
		printf("[%s] Copy log_000.log Pass\n", __FUNCTION__);
	}

	memset(&fwver, 0x0, sizeof(FW_VER_PARAM));
	fwver_parse_version(&fwver, app_param->fw_file_name);

	printf("[%s] Vendor[%d]\n", __FUNCTION__, fwver.fwver_vendor);
	if((fwver.fwver_vendor == VENDOR_S1) || (fwver.fwver_vendor == VENDOR_NSOK)
		|| (fwver.fwver_vendor == VENDOR_S1_NOLOGO) || (fwver.fwver_vendor == VENDOR_S1_OILBANK)) {
		memset(cmd, 0x00, sizeof(cmd));
		sprintf(cmd, "cp -a /mnt%s/dgss_data.cfg.gz %s", NFDVR_DATA_PATH, BACKUP_DATA_PATH);
		printf("[%s] line[%d]cmd[%s]\n", __FUNCTION__, __LINE__, cmd);
		ret = system(cmd);
		if (ret != 0) {
			printf("[%s] Copy dgss_data.cfg.gz Fail\n", __FUNCTION__);
			goto fwup_data_save_fail;
		}
	}
	else {
		printf("[%s] dgss_data.cfg.gz copy skip!!\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -avrf /mnt%s/IPKI %s/", NFDVR_DATA_PATH, BACKUP_DATA_PATH);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy IPKI Fail\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -av /mnt%s/ssl_public_key.pem %s", NFDVR_DATA_PATH, BACKUP_DATA_PATH);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy ssl_public_key.pem Fail\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -av /mnt%s/ssl_private_key.key %s", NFDVR_DATA_PATH, BACKUP_DATA_PATH);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy ssl_private_key.key Fail\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -av /mnt%s/sslcertification.pem %s", NFDVR_DATA_PATH, BACKUP_DATA_PATH);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy sslcertification.pem Fail\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -a /mnt%s/nf_sysdb_*.conf %s", NFDVR_DATA_PATH, BACKUP_DATA_PATH);
	printf("[%s] line[%d]cmd[%s]\n", __FUNCTION__, __LINE__, cmd);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy Sysdb Fail\n", __FUNCTION__);
		goto fwup_data_save_fail;
	}
	else {
		printf("[%s] Copy Sysdb Pass!!\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -a /mnt%s/iam_state.json %s", NFDVR_DATA_PATH, BACKUP_DATA_PATH);
	printf("[%s] line[%d]cmd[%s]\n", __FUNCTION__, __LINE__, cmd);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy iam_state.json Fail\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -a /mnt%s/device_key.pem %s", NFDVR_DATA_PATH, BACKUP_DATA_PATH);
	printf("[%s] line[%d]cmd[%s]\n", __FUNCTION__, __LINE__, cmd);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy device_key.pem Fail\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	#if defined(CHIP_NVT)
		sprintf(cmd, "cp -a /mnt%s/*.uyvy %s", NFDVR_DATA_PATH, BACKUP_DATA_PATH);
	#else
		sprintf(cmd, "cp -a /mnt%s/*.bmp %s", NFDVR_DATA_PATH, BACKUP_DATA_PATH);
	#endif
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy Firmware Image Files Fail\n", __FUNCTION__);
		goto fwup_data_save_fail;
	}
	else {
		printf("[%s] Copy Firmware Image Files", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "tar -czf %s%s %s", HOST_PATH, BACKUP_DATA_COMP_FILE, BACKUP_DATA_PATH);
	printf("[%s] line[%d]cmd[%s]\n", __FUNCTION__, __LINE__, cmd);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Backup Data Files Compression Fail\n", __FUNCTION__);
		goto fwup_data_save_fail;
	} else {
		struct stat f_stat;

		sleep(1);

		if (stat(HOST_PATH BACKUP_DATA_COMP_FILE, &f_stat) == -1) {
			printf("[%s] Can't Find Backup Data Files\n", __FUNCTION__);
			goto fwup_data_save_fail;
		}

		printf("[%s] Backup Data Diles Compression Size = %d\n", __FUNCTION__, f_stat.st_size);

		app_param->fwup_backup_size = f_stat.st_size;
		fwup_set_app_param(app_param);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -a /mnt%s/%s %s", NFDVR_DATA_PATH, RAMDISK_FILE_NAME, HOST_PATH);
	printf("[%s] line[%d]cmd[%s]\n", __FUNCTION__, __LINE__, cmd);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy Ramdisk Image Fail\n", __FUNCTION__);
		goto fwup_data_save_fail;
	}
	else {
		printf("[%s] Copy Ramdisk Pass!!\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -avrf /mnt%s/audio %s/", NFDVR_DATA_PATH, BACKUP_DATA_PATH);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy audio Fail\n", __FUNCTION__);
	}

	if (fwup_ubifs_unmount() == 0) {
		printf("[%s] Ubifs Unmount Fail\n", __FUNCTION__);
		return FALSE;
	}
	else {
		printf("[%s] Ubifs Unmount Pass\n", __FUNCTION__);
	}

	return TRUE;

fwup_data_save_fail:

	if (fwup_ubifs_unmount() == 0) {
		printf("[%s][F] Ubifs Unmount Fail\n", __FUNCTION__);
	}
	else {
		printf("[%s][F] Ubifs Unmount Pass\n", __FUNCTION__);
	}

	return FALSE;
}

gboolean nf_u_backup_data_recovery(NF_SYSMAN_APP_PARAM *app_param)
{
	char cmd[256] = {0,};
	char buff[NAND_LARGE_BLOCK_SIZE_PAGE * 256]; // 512KB
	gboolean ret=0;
	int i;

	FILE *fp = NULL;

	for (i = 0; i < (app_param->fwup_backup_size + NAND_LARGE_BLOCK_SIZE_PAGE); i += NAND_LARGE_BLOCK_SIZE_PAGE) {
		ret = nf_flash_read(FW_UPGRADE_FILESYS_PING_MTD_NUM, FW_UPGRADE_BACKUP_PARTITION_DATA_ADDR+i, 0, &buff[i], NULL);
		if (ret == 0) {
			printf("[%s] Get SYSTEM DATA Fail\n", __FUNCTION__);
			return FALSE;
		}
	}

	fp = fopen(HOST_PATH BACKUP_DATA_COMP_FILE, "w");

	printf("[%s] Backup Data Files Compression Size = %d\n", __FUNCTION__, app_param->fwup_backup_size);
	fwrite(buff, app_param->fwup_backup_size, 1, fp);

	if (fp != NULL) {
		fclose(fp);
	}

	sprintf(cmd, "tar -xzf %s%s -C /", HOST_PATH, BACKUP_DATA_COMP_FILE);
	ret = system(cmd);
	printf("[%s] line[%d]cmd[%s]\n", __FUNCTION__, __LINE__, cmd);
	if (ret != 0) {
		printf("[%s] Backup Data Files Decompression Fail\n", __FUNCTION__);
		return FALSE;
	} else {
		printf("[%s] Backup Data Files Decompression Ok\n", __FUNCTION__);
	}

	return TRUE;
}

gboolean nf_u_backup_data_restore(char *filename)
{
	char cmd[256] = {0,};
	gboolean ret=0;

	if (fwup_ubifs_mount() == 0) {
		printf("[%s] Ubifs Mount Fail\n", __FUNCTION__);
		return FALSE;
	}

	sprintf(cmd, "cp -a %s/log_000.log /mnt%s", BACKUP_DATA_PATH, NFDVR_DATA_PATH);
	printf("[%s] line[%d]cmd[%s]\n", __FUNCTION__, __LINE__, cmd);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy log_000.log Fail\n", __FUNCTION__);
		goto fwup_data_restore_fail;
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -a %s/nf_sysdb_*.conf /mnt%s", BACKUP_DATA_PATH, NFDVR_DATA_PATH);
	printf("[%s] line[%d]cmd[%s]\n", __FUNCTION__, __LINE__, cmd);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy Sysdb Fail\n", __FUNCTION__);
		goto fwup_data_restore_fail;
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -avrf %s/IPKI /mnt%s/", BACKUP_DATA_PATH, NFDVR_DATA_PATH);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy IPKI Fail\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -a %s/ssl_public_key.pem /mnt%s", BACKUP_DATA_PATH, NFDVR_DATA_PATH);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy ssl_public_key.pem Fail\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -a %s/sslcertification.pem /mnt%s", BACKUP_DATA_PATH, NFDVR_DATA_PATH);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy sslcertification.pem Fail\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -a %s/ssl_private_key.key /mnt%s", BACKUP_DATA_PATH, NFDVR_DATA_PATH);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy ssl_private_key.key Fail\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -a %s/iam_state.json /mnt%s", BACKUP_DATA_PATH, NFDVR_DATA_PATH);
	printf("[%s] line[%d]cmd[%s]\n", __FUNCTION__, __LINE__, cmd);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy iam_state.json Fail\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -a %s/device_key.pem /mnt%s", BACKUP_DATA_PATH, NFDVR_DATA_PATH);
	printf("[%s] line[%d]cmd[%s]\n", __FUNCTION__, __LINE__, cmd);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy device_key.pem Fail\n", __FUNCTION__);
	}

	memset(cmd, 0x00, sizeof(cmd));
	sprintf(cmd, "cp -avrf %s/audio /mnt%s/", BACKUP_DATA_PATH, NFDVR_DATA_PATH);
	ret = system(cmd);
	if (ret != 0) {
		printf("[%s] Copy audio Fail\n", __FUNCTION__);
	}

	if (fwup_ubifs_unmount() == 0) {
		printf("[%s] Ubifs Unmount Fail\n", __FUNCTION__);
		return FALSE;
	}

	return TRUE;

fwup_data_restore_fail:

	if (fwup_ubifs_unmount() == 0) {
		printf("[%s] Ubifs Unmount Fail\n", __FUNCTION__);
	}

	return FALSE;
}

