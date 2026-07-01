#ifndef __NF_WEBRA_SENSOR_APP_H__
#define __NF_WEBRA_SENSOR_APP_H__

#include "nf_webra.h"

int webbase_packet_set_event_alarm_output(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_event_alarm_output(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_event_notifi(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_event_notifi(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_test_event_ftp(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_test_event_sms(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_event_alarm_sensor(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_event_alarm_sensor(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_event_motion(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_event_motion(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_event_vloss(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_event_vloss(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_event_tamper(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_event_tamper(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_event_system(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_event_system(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_event_vca(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_event_vca(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_event_log(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_alarm_input_trigger(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
#endif
