#if defined(ENABLE_FWUP_FACTORY)

#include <unistd.h>
#include <string.h>
#include <fcntl.h>      //for open
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <sys/mount.h>
#include <libgen.h>

#include <glib.h>

#include "nf_util_image_header.h"
#include "nf_param_app.h"
#include "nf_util_fw.h"
#include "nf_util_fw_usb.h"
#include "nf_util_fw_prgt.h"
#include "nf_util_mount.h"

#include "fwup_host.h"

#include "nf_util_fw_usb.factory.h"

/*
	Gloval Function Definition
*/
static gboolean fwup_usb_f_mount(char *fwfilename, char *filename);
static gboolean fwup_usb_f_mtd_erase(int mtd);
static void fwup_usb_f_system_reset(void);

/*
	Extern Function Definition
*/
#if defined(ENABLE_DRV_RESET)
	extern void nf_u_drv_system_reset(void);
#endif
#if defined(ENABLE_RESET_FIX)
	extern void nf_u_system_reset_watchdog(void);
#endif
extern int nf_u_drv_init(void);
extern gboolean nf_flash_erase(gint mtd_block_num, cb_flash_fxn_t cb_func, gpointer context);
extern int nf_u_wdt_init(void);
extern void nf_u_drv_cntl_buzzer(void);

gboolean fwup_usb_upgrade_factory(guint fwup_status)
{
	gboolean ret=0;
	char filename[NF_UTIL_FW_USB_F_STR_128]={0, };

	printf("[Ramdisk][FW][USB][FACTORY] Upgrade Start..\n");

	nf_u_drv_init();
	#if defined(ENABLE_RESET_FIX)
		nf_u_wdt_init();
	#endif

	#if 1
		if(fwup_usb_f_mount(NF_UTIL_FW_USB_F_FILENAME, filename) == 0) {
			printf("[%s] FW File Copy Fai\n", __FUNCTION__);
			goto fwup_fail;
		}
	#else
		strcpy(filename, "/fwfile.nbn");
	#endif

	ret = nf_fw_start_upgrade(filename, fwup_status);
	if (ret == 0) {
		goto fwup_fail;
	}

	fwup_u_unmount(MOUNT_PATH);

	fwup_usb_f_mtd_erase(MTD_BLOCK5);
	fwup_usb_f_mtd_erase(MTD_BLOCK11);

	printf("[Ramdisk][FW][USB][FACTORY] Upgrade Finish..\n");

	#if 0
		fwup_usb_f_system_reset();
	#else
		nf_u_drv_cntl_buzzer();
	#endif

	return TRUE;

fwup_fail:

	fwup_u_unmount(MOUNT_PATH);

	printf("[Ramdisk][FW][USB][FACTORY] Upgrade Fail\n");

	return FALSE;
}

static gboolean fwup_usb_f_mount(char *fwfilename, char *filename)
{
	char cmd[256] = {0,};
	char buff[1024] = {0,};
	char tmp[1024];
	char *usb_str = NULL;
	char *hdd_str = NULL;
	gboolean ret=0;
	char *fw_filename = NULL;
	char fw_file_path[64] = {0,};
	int i=0;
	int cnt_retry=0;

	printf("[Check USB]\n");
	mount_retry_usb:
	for (i = 0; i < FW_CHECK_TRY_USB_CNT; i++) {
		snprintf( buff, sizeof(buff), "/sys/block/sd%c", 'a'+i);
		memset( tmp, 0x00, sizeof(tmp));
		ret = readlink( buff, tmp, sizeof(tmp));

		if(ret>0) {
			usb_str = strstr(tmp ,"usb");

			if (usb_str != NULL) {
				snprintf( buff, sizeof(buff), "/dev/sd%c1", 'a'+i);

				#if 1       // pakkhman
					if(access(buff, 0) == 0)
						printf("[Ramdisk][FW][USB][Mount] File    : %s\n", buff);
					else
						continue;
				#endif
				break;
			}
		}
	}

	// usb mount
	if (mount(buff, MOUNT_PATH, "vfat" , 0, 0) != 0) {
		if(cnt_retry == FW_RETRY_MOUNT_CNT) {
			printf("[%s] %s Mount Fail\n", __FUNCTION__, buff);
		}
		else {
			printf("[Ramdisk][FW][USB][Mount] retry %d..\n", cnt_retry);
			sleep(1);

			cnt_retry++;

			goto mount_retry_usb;
		}
		return FALSE;
	}
	else {
		printf("[Ramdisk][FW][USB][Mount] Path    : %s\n", MOUNT_PATH);
	}

	printf("[Ramdisk][FW][USB][Mount] FW Name : %s\n", fwfilename);

	fw_filename = basename(fwfilename);
	#if 0
		// firmware file crc check
		sprintf(g_fw_file_name, "/mnt/%s", fw_file_name);
	#else
		sprintf(filename, "/mnt/%s", fw_filename);
	#endif

	printf("[Ramdisk][FW][USB][Mount] FW Name : %s\n", filename);

	return TRUE;
}


static gboolean fwup_usb_f_mtd_erase(int mtd)
{
	if ((nf_flash_erase(mtd, NULL, NULL)) != TRUE) {
		printf("[Ramdisk][FW][USB][Erase] mtd%d fail..\n", mtd);
		return FALSE;
	}
	else {
		printf("[Ramdisk][FW][USB][Erase] mtd%d pass..\n", mtd);
		return TRUE;
	}
}

static void fwup_usb_f_system_reset(void)
{
	/** System reboot **/
	printf("System Reboot!!\n");
	#if defined(ENABLE_DRV_RESET)
		printf("[RESET] Wating.. GPIO Reset..\n");
		sleep(2);
		nf_u_drv_system_reset();
	#endif

	#if defined(ENABLE_RESET_FIX)
		printf("[RESET] Watchdog Reset..\n");
		sleep(3);
		nf_u_system_reset_watchdog();
	#endif

	sleep(3);
	printf("[RESET] Command Rset..\n");
	system("reboot");
}

#endif

