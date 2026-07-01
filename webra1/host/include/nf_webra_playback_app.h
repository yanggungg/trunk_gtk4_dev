#ifndef __NF_WEBRA_PALYBACK_APP_H__
#define __NF_WEBRA_PALYBACK_APP_H__

#include "nf_webra.h"

int webbase_packet_set_search_searchbytime(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_search_searchbytime(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_search_searchbyevent(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_search_searchbyevent(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_search_searchbyevent_dst(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_search_searchbytextsearch(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_search_dva(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_search_event_va(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_search_event_ai2(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_search_event_va2(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_search_ai_group(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);

#endif//__NF_WEBBASE_SERVER_APP_H__