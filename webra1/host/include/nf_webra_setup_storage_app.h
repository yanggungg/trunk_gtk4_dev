#ifndef __NF_WEBRA_STORAGE_APP_H__
#define __NF_WEBRA_STORAGE_APP_H__

#include "nf_webra.h"

int webbase_packet_get_storage_diskinfo(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_storage_diskop(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_storage_diskop(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_storage_smart(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_storage_smart_detail(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_disk_info(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_disk_smart(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_disk_smart_raw(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_storage_button_cmd(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
#endif
