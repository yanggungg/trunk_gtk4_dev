#ifndef __NF_WEBRA_DISP_APP_H__
#define __NF_WEBRA_DISP_APP_H__

#include "nf_webra.h"

int webbase_packet_set_osd(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_osd(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_monitor(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_monitor(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_display_sequence(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
#endif
