#ifndef __FWUP_HOST_H__
#define __FWUP_HOST_H__

#define MODULE_MAJOR        "1"
#define MODULE_MINOR        "01"
#define MODULE_BUILD        "001"

#define MOUNT_PATH				"/mnt"

#define FW_CHECK_TRY_DISK_CNT	16
#define FW_CHECK_TRY_USB_CNT	26

#define FW_RETRY_MOUNT_CNT		10

#define STR_64					64

// 30 / 

gboolean fwup_chk_fwfile(NF_SYSMAN_APP_PARAM *app_param, char *filename);

#endif

