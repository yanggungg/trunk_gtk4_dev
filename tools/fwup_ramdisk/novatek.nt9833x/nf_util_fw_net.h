#ifndef __NF_UTIL_FW_NET_H__
#define __NF_UTIL_FW_NET_H__

#define NET_FWUP_MOUNT_DIR_NAME "/mnt/fwup_hdd"

gboolean nf_u_network_init(NF_SYSMAN_APP_PARAM *app_param);
gboolean fwup_network_upgrade(NF_SYSMAN_APP_PARAM *app_param, guint fwup_status);

#endif

