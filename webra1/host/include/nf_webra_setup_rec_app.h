#ifndef __NF_WEBRA_REC_APP_H__
#define __NF_WEBRA_REC_APP_H__

#include "nf_webra.h"

typedef enum _WEBBASE_FPS_E  
{
    WEBBASE_FPS_CR32 			= 32,		// A
    WEBBASE_FPS_CR16 			= 16,       // B
    WEBBASE_FPS_CR08 			= 8,        // C
    WEBBASE_FPS_CR04 			= 4,        // D
    WEBBASE_FPS_CR02 			= 2,        // E
    WEBBASE_FPS_CR01 			= 1,        // F
    WEBBASE_FPS_CR00 			= 0         // G
}WEBBASE_FPS_E;

typedef enum 
{
	WEBBASE_RES_NTSC_NONE		= 0x00, 	// A	
	WEBBASE_RES_NTSC_CIF		= 0x01, 	// B
	WEBBASE_RES_NTSC_2CIF		= 0x02, 	// C
	WEBBASE_RES_NTSC_4CIF		= 0x04, 	// D	
	WEBBASE_RES_NTSC_4CIFP		= 0x84, 	// E	
	WEBBASE_RES_PAL_CIF			= 0x11, 	// F
	WEBBASE_RES_PAL_2CIF		= 0x12, 	// G
	WEBBASE_RES_PAL_4CIF		= 0x14, 	// H
	WEBBASE_RES_PAL_4CIFP		= 0x94, 	// I	
	WEBBASE_RES_640x480			= 0x85, 	// J
	WEBBASE_RES_720x480			= 0x86, 	// K
	WEBBASE_RES_720x576			= 0x87, 	// L
	WEBBASE_RES_800x600			= 0x88, 	// M
	WEBBASE_RES_1024x768		= 0x89, 	// N
	WEBBASE_RES_1280x1024		= 0x8A, 	// O
	WEBBASE_RES_1600x1200		= 0x8B  	// P	
} WEBBASE_RESOLUTION_E;

int webbase_packet_set_rec_operation(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_rec_operation(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_rec_continuous_day(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_rec_continuous_weekly(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_rec_continuous(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_rec_motion_day(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_rec_motion_weekly(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_rec_motion(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_rec_motion_actday(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_rec_motion_actweekly(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_rec_motion_act(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_rec_alarm_day(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_rec_alarm_weekly(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_rec_alarm(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_rec_alarm_actday(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_rec_alarm_actweekly(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_rec_alarm_act(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_rec_panic(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_rec_panic(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_rec_net_streaming(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_rec_net_streaming(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);


#ifdef WEB_FEAT_USE_RECSETUP_AUDIOMAPPING
int webbase_packet_set_rec_audio_mapping(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_rec_audio_mapping(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
#endif //end of WEB_FEAT_USE_RECSETUP_AUDIOMAPPING

int webbase_packet_get_rec_panic_status(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_rec_panic_trigger(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_rec_alarm_status(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_rec_alarm_trigger(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);

#endif
