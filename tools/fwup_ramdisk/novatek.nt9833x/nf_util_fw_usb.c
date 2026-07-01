#include <unistd.h>
#include <string.h>
#include <fcntl.h>      //for open
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/ioctl.h>

#include <glib.h>

#include "nf_util_image_header.h"
#include "nf_param_app.h"
#include "nf_util_fw.h"
#include "nf_util_fw_usb.h"
#include "nf_util_fw_backup.h"
#include "nf_util_mount.h"

#include "fwup_host.h"
#if defined(ITX_FWUP_DRAW)
	#include "nf_util_fb.h"
#endif

/*
	Extern Function Definition
*/
extern gboolean fwup_chk_fwfile(NF_SYSMAN_APP_PARAM *app_param, char *filename);

gboolean fwup_usb_upgrade(NF_SYSMAN_APP_PARAM *app_param, guint fwup_status)
{
	gboolean ret=0;
	char filename[MAX_APP_PARAM_LEN+MAX_APP_PARAM_LEN]={0, };
	#if defined(ITX_FWUP_DRAW)
		NF_UTIL_FB fb;
	#endif

	printf("[%s] Start!!\n", __FUNCTION__);

	if (fwup_status != NF_FWUP_STATUS_RAM_FAIL) {
		if (nf_u_backup_data_save(app_param) == 0) {
			printf("[%s] Backup Data Save Fail\n", __FUNCTION__);
			goto fwup_fail;
		}
		else {
			printf("[%s] Backup Data Save..\n", __FUNCTION__);
		}
	} else {
		if (nf_u_backup_data_recovery(app_param) == 0) {
			printf("[%s] Data File Load Fail!!", __FUNCTION__);
			goto fwup_fail;
		}
		else {
			printf("[%s] Data File Load..", __FUNCTION__);
		}
	}

	#if defined(ITX_FWUP_DRAW)
		if(nf_u_fb_init(&fb) == FALSE) {
			printf("[%s] FB Init Fail\n", __FUNCTION__);
		}
		else {
			printf("[%s] FB Ini!\n", __FUNCTION__);
		}

		if(nf_u_draw_init(&fb) == FALSE) {
			printf("[%s] Draw Init Fail\n", __FUNCTION__);
		}
		else {
			printf("[%s] Draw Init\n", __FUNCTION__);
		}

		nf_u_draw_set_prog_set_timer(400000);

		nf_u_draw_set_prog_status(25);
	#endif

	if (fwup_chk_fwfile(app_param, filename) == 0) {
		printf("[%s] FW File Copy Fai\n", __FUNCTION__);
		goto fwup_fail;
	}

	#if 0
		if (nf_fw_file_validate_check(filename) == 0) {
			printf("[%s] FW File CRC Check Fail\n", __FUNCTION__);
			return FALSE;
		}
	#endif

	while (ret == FALSE) {
		#if defined(ITX_FWUP_DRAW)
			nf_u_draw_set_prog_status(80);
		#endif
		ret = nf_fw_start_upgrade(filename, fwup_status);
		if (ret == 0) {
			guint status = fwup_get_app_param_fwup_status();
			if (status == NF_FWUP_STATUS_RAM_FAIL) {
				printf("[%s] FW Upgrade Fail Retry Upgrade\n", __FUNCTION__);
			} else {
				printf("[%s] FW Upgrade Fail\n", __FUNCTION__);
				goto fwup_fail;
			}
		}
	}

	#if defined(ITX_FWUP_DRAW)
		nf_u_draw_set_prog_status(99);
	#endif

	if (nf_u_backup_data_restore(app_param->fw_file_name) == 0) {
		printf("[%s] Restore Bacup Data Fail\n", __FUNCTION__);
		goto fwup_fail;
	}
	else {
		printf("[%s] Restore Bacup Data", __FUNCTION__);
	}

	fwup_set_app_param_fwup_status(NF_FWUP_STATUS_UPGRADE_RAM_DONE);

	#if defined(ITX_FWUP_DRAW)
		nf_u_draw_set_prog_status(100);
	#endif

	fwup_u_unmount(MOUNT_PATH);

	printf("[%s] USB FW Upgrade Ok\n", __FUNCTION__);

	return TRUE;

fwup_fail:

	fwup_u_unmount(MOUNT_PATH);

	printf("[%s] USB FW Upgrade Fail\n", __FUNCTION__);
	if (fwup_status != NF_FWUP_STATUS_RAM_FAIL) {
		fwup_set_app_param_fwup_status(NF_FWUP_STATUS_UPGRADE_RAM_FAIL);
	}

	return FALSE;
}

