#include <unistd.h>
#include <string.h>
#include <fcntl.h>      //for open
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/ioctl.h>

#include <glib.h>

#include "nf_util_image_header.h"
#include "nf_util_nandinfo.h"
#include "nf_param_app.h"
#include "nf_util_fw.h"
#include "nf_util_flash.h"
#include "nf_util_fw_prgt.h"

extern gboolean nf_flash_erase(gint mtd_block_num, cb_flash_fxn_t cb_func, gpointer context);

gboolean fwup_set_app_param(NF_SYSMAN_APP_PARAM *app_param)
{
	guchar dataBuf[NAND_LARGE_BLOCK_SIZE_PAGE]={0,};
	gboolean ret=FALSE;
	guint offs =0;

	g_return_val_if_fail(dataBuf != NULL, 0);

	offs = 0;

	memset(dataBuf, 0xff, sizeof(dataBuf));
	memcpy(dataBuf, app_param, sizeof(NF_SYSMAN_APP_PARAM));

	ret = nf_flash_erase(NF_FLASH_PING_APP_PARAM_MTD_NUM, NULL, NULL);
	if (ret == 0) {
		printf("[%s] Nand Erase Fail\n", __FUNCTION__);
		return FALSE;
	}

	ret = nf_flash_page_write(NF_FLASH_PING_APP_PARAM_MTD_NUM, offs, dataBuf, NULL, 0, 0);
	if (ret == 0) {
		printf("[%s] Nand Write Fail\n", __FUNCTION__);
		return FALSE;
	}

	return TRUE;
}

gboolean fwup_get_app_param(NF_SYSMAN_APP_PARAM *app_param)
{
	guchar dataBuf[NAND_LARGE_BLOCK_SIZE_PAGE]={0,};
	gboolean ret=FALSE;
	guint offs = 0;

	g_return_val_if_fail(dataBuf != NULL, 0);
	g_return_val_if_fail(app_param != NULL, 0);

	offs = 0;

	ret = nf_flash_read(NF_FLASH_PING_APP_PARAM_MTD_NUM, offs, 0, dataBuf, NULL);
	if (ret == 0) {
		printf("[%s] Fail\n", __FUNCTION__);
		return FALSE;
	}

	memcpy(app_param, dataBuf, sizeof(NF_SYSMAN_APP_PARAM));

	if (strncmp(app_param->magic, NF_APP_PARAM_MAGIC, 4) != 0) {
		printf("[%s] Wrong APP PARAM Magic = %s\n", __FUNCTION__, app_param->magic);
		/* setting default value */

		memset(app_param, 0x00, sizeof(NF_SYSMAN_APP_PARAM));
		strncpy(app_param->magic , NF_APP_PARAM_MAGIC, sizeof(NF_APP_PARAM_MAGIC));

		fwup_set_app_param(app_param);

		return FALSE;
	}

	return TRUE;
}

gboolean fwup_set_app_param_fwup_status(guint fwup_status)
{
	gboolean ret=0;
	NF_SYSMAN_APP_PARAM app_param;

	memset(&app_param, 0x00, sizeof(app_param));

	fwup_get_app_param(&app_param);

	app_param.fwup_status = fwup_status;
	ret = fwup_set_app_param(&app_param);

	return ret;
}

gboolean fwup_set_app_param_micom(guint is_up)
{
	gboolean ret=0;
	NF_SYSMAN_APP_PARAM app_param;

	memset(&app_param, 0x00, sizeof(app_param));

	fwup_get_app_param(&app_param);

	app_param.is_micom_up = is_up;
	ret = fwup_set_app_param(&app_param);
	if(!ret) {
		g_warning("[RAMDISK][APP][MICOM] set fail..");
	}

	nf_u_param_app_dump(&app_param);
	return ret;
}

guint fwup_get_app_param_fwup_status(void)
{
	NF_SYSMAN_APP_PARAM app_param;

	memset(&app_param, 0x00, sizeof(app_param));

	fwup_get_app_param(&app_param);

	return app_param.fwup_status;
}

void nf_u_param_app_dump(NF_SYSMAN_APP_PARAM *app_param)
{
	printf("magic           [%4.4s]\n", app_param->magic);
	printf("is_normal       [%d]\n", app_param->is_normal);
	printf("app_is_upgrade  [%d]\n", app_param->is_upgrade);
	printf("is_pal          [%d]\n", app_param->is_pal);
	printf("fwup_magic      [0x%08x]\n", app_param->fwup_magic_key);
	printf("fwup_status     [0x%08x]\n", app_param->fwup_status);
	printf("fwup_backup_size[%d]\n", app_param->fwup_backup_size);
	printf("fwup_name       [%s]\n", app_param->fw_file_name);
	printf("fwup_name_db    [%s]\n", app_param->db_file_name);
	printf("fwup_ipaddr     [%d]\n", app_param->ipaddr);
	printf("fwup_gateway    [%d]\n", app_param->gateway);
	printf("fwup_netmask    [%d]\n", app_param->netmask);
	printf("fwup_dns1       [%d]\n", app_param->dns1);
	printf("fwup_dns2       [%d]\n", app_param->dns2);
	printf("is_micom_up     [%d]\n", app_param->is_micom_up);
}

