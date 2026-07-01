#ifndef __NF_WEBRA_NET_APP_H__
#define __NF_WEBRA_NET_APP_H__

#include "nf_webra.h"

int webbase_packet_set_net_ipsetup(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_net_ipsetup(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_net_button_cmd(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_net_email_test(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_net_email(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_net_email(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_net_ddns(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_net_ddns(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_net_ddns_status(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
#if WEB_FEAT_USE_NETWORK_SECURITY == 1
int webbase_packet_set_net_security(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_net_security(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
#endif

int webbase_packet_set_net_nac_cert_upload(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_net_nac_cert_delete(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_net_nac_cert_cancel(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_net_nac_cert_info(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_net_nac(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_net_nac(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_net_snmp(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_net_snmp(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
gboolean webbase_get_ipsetup(WEBBASE_NET_IPSETUP *ipsetup);
#endif
