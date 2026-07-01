#ifndef __NF_WEBRA_SYS_APP_H__
#define __NF_WEBRA_SYS_APP_H__

#include "nf_webra.h"

int webbase_packet_set_datetime_sync(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_datetime(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_datetime(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_change_time(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_datetime_tzinfo(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_datetime_tzinfo_raw(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_system_button_cmd(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_manage_save_db(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_manage_load_db(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_manage(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_manage(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_controldev(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_controldev(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_system_dbfile(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_system_dbfile(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_sysinfo(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_resolution(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_sysstatus(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_system_health(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_system_proc(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
#if WEB_FEAT_USE_SYSTEM_SECURITY == 1
int webbase_packet_get_system_security(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_system_security(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
#endif
int webbase_packet_get_system_macaddress(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
#if WEB_FEAT_USE_NETWORK_FW_UPGRADE == 1
int webbase_packet_get_system_nand_fw_upgrade_rate(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_system_verify_fw_url(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_system_network_fw_update(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
#endif
int webbase_packet_get_sysname(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_setup_license_key(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_setup_license_key_cam(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_setup_license_key(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_setup_direct_configure(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_setup_direct_configure(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);


#if DVR_TYPE == DVR_TYPE_NVR
int webbase_packet_set_nvr_restart(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
#endif

typedef struct _WEBRA_SYSTEM_PROC_LIST_T {
  char param[64];
  int param_len;
  char filename[64];
  int filename_len;
}WEBRA_SYSTEM_PROC_LIST;

#endif
