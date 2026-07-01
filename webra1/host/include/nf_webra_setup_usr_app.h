#ifndef __NF_WEBRA_USR_APP_H__
#define __NF_WEBRA_USR_APP_H__

#include "nf_webra.h"

int webbase_packet_set_usr_manage(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_usr_manage(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_usr_auth(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_usr_auth(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_usr_logout(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_usr_logout(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);

int webbase_packet_get_usr_login_info(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_usr_auth_info(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_usr_check_password(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_change_password(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_get_admin_password(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);

int getUsrGroup (const char *login_user, char *login_group);

int webbase_packet_set_change_password_live(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
int webbase_packet_set_usr_auth_popup(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);

#if !defined(WEBRA1_FOR_WEBRA2)
int is_change_usr_info(WEBBASE_USR_MAN changed_data, int usr_index);
#endif

#endif
