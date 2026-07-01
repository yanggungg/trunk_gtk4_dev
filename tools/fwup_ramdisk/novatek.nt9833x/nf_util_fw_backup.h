#ifndef __NF_UTIL_FW_BACKUP_H__
#define __NF_UTIL_FW_BACKUP_H__

#define HOST_PATH					"/HOST/"
#define BACKUP_DATA_PATH			"/HOST/backup"
#define IMAGE_DATA_PATH				"/HOST/Image"
#define BACKUP_DATA_COMP_FILE		"backup.tgz"
#define NFDVR_DATA_PATH				"/NFDVR/data/install"
#define RAMDISK_FILE_NAME			"ramdisk_fwup.gz"
#if 0		// BMP
	#define FWUP_INSTALL_FILE_PROG_BG   "progress_bg.bmp"
	#define FWUP_INSTALL_FILE_PROG_TXT  "progress_txt.bmp"
#else		// YUV
	#define FWUP_INSTALL_FILE_PROG_BG   "progress_bg.uyvy"
	#define FWUP_INSTALL_FILE_PROG_TXT  "progress_txt.uyvy"
#endif
gboolean nf_u_backup_data_save(NF_SYSMAN_APP_PARAM *app_param);
gboolean nf_u_backup_data_recovery(NF_SYSMAN_APP_PARAM *app_param);
gboolean nf_u_backup_data_restore(char *filename);

#endif
