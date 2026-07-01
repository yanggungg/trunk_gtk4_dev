#ifndef __NF_WEBRA_SOUND_APP_H__
#define __NF_WEBRA_SOUND_APP_H__

#include "nf_webra.h"

int webbase_packet_get_sound_audio(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_sound_audio(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);

#endif
