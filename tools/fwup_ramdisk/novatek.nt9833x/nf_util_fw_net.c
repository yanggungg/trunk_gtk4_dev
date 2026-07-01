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
#include "nf_util_fw.h"
#include "nf_util_fw_net.h"
#include "nf_util_fw_backup.h"
#if defined(ITX_FWUP_DRAW)
	#include "nf_util_fb.h"
#endif

/*
	Extern Function Definition
*/
extern gboolean fwup_chk_fwfile(NF_SYSMAN_APP_PARAM *app_param, char *filename);

gboolean nf_u_network_init(NF_SYSMAN_APP_PARAM *app_param)
{
	char cmd[256] = {0,};
	guchar temp_ip[16] = {0,};
	guchar temp_gw[16] = {0,};
	guchar temp_nmk[16] = {0,};
	guchar temp_dns1[16] = {0,};
	guchar temp_dns2[16] = {0,};
	int ret = 0;
	int is_dhcp=0;

	if (app_param->ipaddr == 0xffffffff) {
		is_dhcp=1;
	} else {
		snprintf(temp_ip, 16, "%u.%u.%u.%u",
				(app_param->ipaddr>>24)&0xff,
				(app_param->ipaddr>>16)&0xff,
				(app_param->ipaddr>>8)&0xff,
				(app_param->ipaddr)&0xff);
		snprintf(temp_gw, 16, "%u.%u.%u.%u",
				(app_param->gateway>>24)&0xff,
				(app_param->gateway>>16)&0xff,
				(app_param->gateway>>8)&0xff,
				(app_param->gateway)&0xff);
		snprintf(temp_nmk, 16, "%u.%u.%u.%u",
				(app_param->netmask>>24)&0xff,
				(app_param->netmask>>16)&0xff,
				(app_param->netmask>>8)&0xff,
				(app_param->netmask)&0xff);
		snprintf(temp_dns1, 16, "%u.%u.%u.%u",
				(app_param->dns1>>24)&0xff,
				(app_param->dns1>>16)&0xff,
				(app_param->dns1>>8)&0xff,
				(app_param->dns1)&0xff);
		snprintf(temp_dns2, 16, "%u.%u.%u.%u",
				(app_param->dns2>>24)&0xff,
				(app_param->dns2>>16)&0xff,
				(app_param->dns2>>8)&0xff,
				(app_param->dns2)&0xff);
	}

	if (is_dhcp) {
		system("killall -9 udhcpc");

		#if defined(CHIP_NVT)
			// sprintf(cmd, "udhcpc -i eth0 -s /etc/udhcpc.d/50default");
			sprintf(cmd, "udhcpc -i eth0");
		#else
			sprintf(cmd, "udhcpc -b -a");
		#endif
		ret = system(cmd);
		if (ret) {
			return FALSE;
	}
	} else {
		sprintf(cmd, "ifconfig eth0 down");
		ret = system(cmd);
		if (ret) {
			return FALSE;
		}

		memset(cmd, 0x00, sizeof(cmd));
		sprintf(cmd, "ifconfig eth0 up %s netmask %s", temp_ip, temp_nmk);
		ret = system(cmd);
		if (ret) {
			return FALSE;
		}

		memset(cmd, 0x00, sizeof(cmd));
		sprintf(cmd, "route add default gw %s", temp_gw);
		ret = system(cmd);
		if (ret) {
			return FALSE;
		}

		memset(cmd, 0x00, sizeof(cmd));
		sprintf(cmd, "hostname NFDVR");
		ret = system(cmd);
		if (ret) {
			return FALSE;
		}

		memset(cmd, 0x00, sizeof(cmd));
		sprintf(cmd, "ifconfig");
		ret = system(cmd);
		if (ret) {
			return FALSE;
		}

		/** DNS setting **/
		memset(cmd, 0x00, sizeof(cmd));
		sprintf(cmd, "echo nameserver %s > /etc/resolv.conf", temp_dns1);
		ret = system(cmd);
		if (ret) {
			return FALSE;
		}

		memset(cmd, 0x00, sizeof(cmd));
		sprintf(cmd, "echo nameserver %s >> /etc/resolv.conf", temp_dns2);
		ret = system(cmd);
		if (ret) {
			return FALSE;
		}
	}

	sleep(3);

	return TRUE;
}

gboolean fwup_network_upgrade(NF_SYSMAN_APP_PARAM *app_param, guint fwup_status)
{
	gboolean ret=0;
	char filename[MAX_APP_PARAM_LEN+MAX_APP_PARAM_LEN]={0, };
	#if defined(ITX_FWUP_DRAW)
		NF_UTIL_FB fb;
	#endif

	printf("[%s] Start\n", __FUNCTION__);

	if (nf_u_network_init(app_param) == 0) {
		printf("[%s] Network Init Fail\n", __FUNCTION__);
		goto net_fwup_fail;
	}

	if (fwup_status != NF_FWUP_STATUS_NET_FAIL) {
		if (nf_u_backup_data_save(app_param) == 0) {
			printf("[%s] Data File Backup Save Fail\n", __FUNCTION__);
			goto net_fwup_fail;
		}
	} else {
		if (nf_u_backup_data_recovery(app_param) == 0) {
			printf("[%s] Data File Load Fail!!", __FUNCTION__);
		}
	}

	#if defined(ITX_FWUP_DRAW)
		if(nf_u_fb_init(&fb) == FALSE) {
			printf("[%s] FB Init Fail\n", __FUNCTION__);
		}
		else {
			printf("[%s] FB Ini!\n", __FUNCTION__);
		}

		nf_u_draw_set_prog_status(70);
		
		if (nf_u_draw_init(&fb) == 0) {
			printf("[%s] Draw Init Fail\n", __FUNCTION__);
		}
		else {
			printf("[%s] Draw Init!!\n", __FUNCTION__);
		}
	#endif

	if (fwup_chk_fwfile(app_param, filename) == 0) {
		printf("[%s] FW File Download Fail\n", __FUNCTION__);
		goto net_fwup_fail;
	}

	if (nf_fw_file_validate_check(filename) == 0) {
		printf("[%s] FW File CRC Check Fail\n", __FUNCTION__);
		return FALSE;
	}

	while (ret == FALSE) {
		#if defined(ITX_FWUP_DRAW)
			nf_u_draw_set_prog_status(90);
		#endif
		ret = nf_fw_start_upgrade(filename, fwup_status);
		if (ret == 0) {
			guint status = fwup_get_app_param_fwup_status();
			if (status == NF_FWUP_STATUS_NET_FAIL) {
				printf("[%s] FW Upgrade Fail. Retry\n", __FUNCTION__);
			} else {
				printf("[%s] FW Upgrade Fail\n", __FUNCTION__);
				goto net_fwup_fail;
			}
		}
	}

	#if defined(ITX_FWUP_DRAW)
		nf_u_draw_set_prog_status(99);
	#endif
	if (nf_u_backup_data_restore(app_param->fw_file_name) == 0) {
		printf("[%s] Data File Backup Restore Fail\n", __FUNCTION__);
		goto net_fwup_fail;
	}

	fwup_set_app_param_fwup_status(NF_FWUP_STATUS_UPGRADE_NET_DONE);

	#if defined(ITX_FWUP_DRAW)
		nf_u_draw_set_prog_status(100);
	#endif
	printf("[%s] Success\n", __FUNCTION__);
	return TRUE;

net_fwup_fail:
	printf("[%s] Fail\n", __FUNCTION__);
	if (fwup_status != NF_FWUP_STATUS_NET_FAIL) {
		fwup_set_app_param_fwup_status(NF_FWUP_STATUS_UPGRADE_NET_FAIL);
	}

	return FALSE;
}

