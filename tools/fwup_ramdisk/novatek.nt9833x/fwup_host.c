#include <unistd.h>
#include <malloc.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/mman.h>	//for mmap
#include <fcntl.h>		//for open
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>		//for opendir
#include <sys/mount.h>
#include <libgen.h>

#include <glib.h>

#include "nf_util_image_header.h"
#include "nf_param_app.h"
#include "nf_param_fwver.h"
#include "fwup_host.h"
#include "nf_util_fw.h"
#include "nf_util_fw_prgt.h"
#include "nf_util_fw_net.h"
#include "nf_util_fw_usb.h"
#include "nf_util_fw_utils.h"
#include "nf_util_fw_backup.h"
#include "nf_util_nandinfo.h"
#include "nf_util_flash.h"
#include "nf_util_watchdog.h"
#include "nf_util_mount.h"
#include "nf_util_fw_validate.h"

#if defined(ENABLE_DRV_RESET)
	#include "nf_util_drv.h"
#endif

#if defined(ITX_FWUP_DRAW)
	#include "nf_util_fb.h"
#endif
#if defined(ENABLE_FWUP_UNIT_TEST)
	#include "fwup_host_unit_test.h"
#endif
#if defined(ENABLE_FWUP_FACTORY)
	#include "nf_util_fw_usb.factory.h"
#endif

/*
   Gloval Variable Definition
*/
GMainLoop *fwup_Loop;
GMainContext *fwup_Context;

/*
	Extern Function Definition
*/
extern gboolean nf_flash_erase(gint mtd_block_num, cb_flash_fxn_t cb_func, gpointer context);

int main(void)
{
	gboolean ret=0;
	guint fwup_status=0;
	GError *error = NULL;
	NF_SYSMAN_APP_PARAM app_param;

	#if 0
		#include <sys/time.h>
		#include <sys/resource.h>
		struct rlimit rlim;

		getrlimit( RLIMIT_STACK, &rlim );
		printf( "Current Stack Size : [%d] Max Current Stack Size : [%d]\n", rlim.rlim_cur, rlim.rlim_max );
		rlim.rlim_cur = (1024 * 1024 * 50);
		rlim.rlim_max = (1024 * 1024 * 50);
		setrlimit( RLIMIT_STACK, &rlim );
		printf( "Current Stack Size : [%d] Max Current Stack Size : [%d]\n", rlim.rlim_cur, rlim.rlim_max );
	#endif

	#if defined(ENABLE_FWUP_UNIT_TEST)		// For Test!!
		char filename[32]={0, };

		strcpy(filename, "/test.nbn");
		fwup_host_unit_test(filename, NF_FWUP_STATUS_UPGRADE_RAM);
		return 0;
	#endif

	#if defined(ENABLE_FWUP_FACTORY)
		fwup_usb_upgrade_factory(NF_FWUP_STATUS_UPGRADE_FACTORY);
		return 0;
	#endif

	if(sizeof(NF_SYSMAN_APP_PARAM) != NAND_LARGE_BLOCK_SIZE_PAGE) {
		printf("APP Param Size Error!! Size %d\n", sizeof(NF_SYSMAN_APP_PARAM));
		return 0;
	}
	
	fwup_Context=g_main_context_new();
	fwup_Loop=g_main_loop_new(fwup_Context, FALSE);

	printf("[ITX FWUP] Start.. %d.%d.%d\n", MODULE_MAJOR, MODULE_MINOR, MODULE_BUILD);
	memset(&app_param, 0x00, sizeof(app_param));

	#if defined(ENABLE_DRV_RESET)
		nf_u_drv_init();
	#endif
	#if defined(ENABLE_RESET_FIX)
		nf_u_wdt_init();
	#endif
	if (fwup_get_app_param(&app_param) == 0) {
		printf("[%s] Get App Param Fail\n", __FUNCTION__);
		/** System reboot **/
		fwup_set_app_param_fwup_status(NF_FWUP_STATUS_UPGRADE_RAM_FAIL);
		sleep(1);

		#if defined(ENABLE_RESET_FIX)
			nf_u_system_reset_watchdog();
		#else
			system("reboot");
		#endif
	}
	else {
		nf_u_param_app_dump(&app_param);
	}

	#if 0
		#if defined(ITX_FWUP_DRAW)
			NF_UTIL_FB fb;
			nf_u_fb_init(&fb);
				if (nf_u_draw_init(&fb) == 0) {
					printf("[%s] Draw Init Fail!!\n", __FUNCTION__);
				}
			#if 1		// For Test
				nf_u_draw_set_prog_set_timer(400000);
				nf_u_draw_set_prog_status(100);
				
				g_main_loop_run(fwup_Loop);
			#endif
		#endif
	#endif

	#if 0		// For Test!!
		g_main_loop_run(fwup_Loop);
	#endif
	#if 0		// For Test!!
		app_param.fwup_status=NF_FWUP_STATUS_UPGRADE_RAM;
		strcpy(app_param.fw_file_name, "91310.1.90001.100A.nbn");
	#endif
	fwup_status=app_param.fwup_status;
	printf("[%s] fwup_status = 0x%x\n", __FUNCTION__, fwup_status);
	if ((fwup_status == NF_FWUP_STATUS_UPGRADE_NET) || (fwup_status == NF_FWUP_STATUS_NET_FAIL)) {
		ret = fwup_network_upgrade(&app_param, fwup_status);
	} else {
		ret = fwup_usb_upgrade(&app_param, fwup_status);
	}

	#if defined(ENABLE_MICOM_UP_HOST)
		fwup_set_app_param_micom(TRUE);
	#endif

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

gboolean fwup_chk_fwfile(NF_SYSMAN_APP_PARAM *app_param, char *filename)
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

	printf("%s fw_path[%s] NET_FWUP_MOUNT_DIR_NAME[%s]\n", __FUNCTION__, app_param->fw_file_name, NET_FWUP_MOUNT_DIR_NAME);
	if(strstr(app_param->fw_file_name, NET_FWUP_MOUNT_DIR_NAME) != NULL)
	{
		printf("[Check HDD]\n");
		for (i = 0; i < FW_CHECK_TRY_DISK_CNT; i++) {
			snprintf( buff, sizeof(buff), "/sys/block/sd%c", 'a'+i);
			memset( tmp, 0x00, sizeof(tmp));
			ret = readlink( buff, tmp, sizeof(tmp));

			if(ret>0) {
				hdd_str = strstr(tmp ,"ata");
				
				if (hdd_str != NULL) {
					snprintf( buff, sizeof(buff), "/dev/sd%c2", 'a'+i);
					if(access(buff, 0) == 0)
					{
						printf("\033[0;31m %s 1.File exist!! str -> %s \033[0;39m\n", __FUNCTION__, buff);
						if (mount(buff, MOUNT_PATH, "ext4" , 0, 0) != 0) {
							printf("[%s] %s Mount Fail\n", __FUNCTION__, buff);
							continue;
						}
						else
						{
							sprintf(fw_file_path,"%s/%s", MOUNT_PATH, basename(app_param->fw_file_name));
							printf("\033[0;31m %s FW FILE PATH -> %s \033[0;39m\n", __FUNCTION__, fw_file_path);
							if(access(fw_file_path, 0) == 0)
							{
								printf("\033[0;31m %s 2.File exist!! str -> %s \033[0;39m\n", __FUNCTION__, fw_file_path);
							}
							else
							{
								if(umount(MOUNT_PATH) != 0)
									printf("finish umount error\n");
								else
									printf("finish umount\n");
								continue;
							}
						}
					}
					else
						continue;
					break;
				}
			}
		}
	}else if (strstr(app_param->fw_file_name, "http") != NULL) {
		printf("[Check http]\n");
		// copy firmware file (to tmp)
		printf("\033[0;31m %s HTTP \033[0;39m\n", __FUNCTION__);
		#if 0
			sprintf(cmd, "%shttpfs2 -x %s %s /mnt", HOST_PATH, app_param->reserved, app_param->fw_file_name);
		#else
			sprintf(cmd, "%shttpfs2 %s /mnt -o nonempty", HOST_PATH, app_param->fw_file_name);
		#endif
		printf("[Check http -> cmd [%s]]\n", cmd);
		ret = system(cmd);
		if (ret != 0) {
			printf("[%s] httpfs Fail\n", __FUNCTION__);
			return FALSE;
		}
	} else {
		int cnt_retry=0;

		printf("[Check USB]\n");
		printf("\033[0;31m %s ELSE \033[0;39m\n", __FUNCTION__);
		mount_retry_usb:
		for (i = 0; i < FW_CHECK_TRY_USB_CNT; i++) {
			snprintf( buff, sizeof(buff), "/sys/block/sd%c", 'a'+i);
			memset( tmp, 0x00, sizeof(tmp));
			ret = readlink( buff, tmp, sizeof(tmp));
			
			if(ret>0) {
				usb_str = strstr(tmp ,"usb");
				
				if (usb_str != NULL) {
					snprintf( buff, sizeof(buff), "/dev/sd%c1", 'a'+i);
					
					#if 1		// pakkhman
						if(access(buff, 0) == 0)
							printf("File exist!! str -> %s\n", buff);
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
				printf("[mount usb] retry[%d]\n", cnt_retry);
				sleep(1);

				cnt_retry++;

				goto mount_retry_usb;
			}
			return FALSE;
		}
		else {
			printf("[%s] Mount Pass --> %s\n", __FUNCTION__, MOUNT_PATH);
		}
	}
	
	printf("[%s] FW Name = %s\n", __FUNCTION__, app_param->fw_file_name);

	fw_filename = basename(app_param->fw_file_name);
	#if 0
		// firmware file crc check
		sprintf(g_fw_file_name, "/mnt/%s", fw_file_name);
	#else
		sprintf(filename, "/mnt/%s", fw_filename);
	#endif

	return TRUE;
}

