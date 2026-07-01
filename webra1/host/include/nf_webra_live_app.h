#ifndef __NF_WEBRA_LIVE_APP_H__
#define __NF_WEBRA_LIVE_APP_H__

#include "nf_webra.h"

int webbase_packet_get_live_status(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_live_ptz(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_live_log(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_live_alarm(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_live_alarm_mask(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_auxiliary_support(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_auxiliary_cmd_search(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_auxiliary_cmd_send(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);

int webbase_packet_get_ipexpress_info(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_live_relay_run(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_live_panic_run(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_capability(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_event_log(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);

#endif//__NF_WEBBASE_SERVER_APP_H__


