#include <sys/errno.h>
#include "nf_common.h"
#include "nf_network.h"
#include "nf_ptz.h"
#include "nf_api_cam.h"
#include "nf_api_disk.h"
#include "nf_util_netif.h"
#include "nf_api_play.h"
#include "nf_ptz.h"
#include "nf_util_mail.h"

#include "nf_webra_setup_net_app.h"
#include "var.h"
#include "scm.h"

//#define __DEBUG_WEB_NET

gboolean webbase_get_ipsetup(WEBBASE_NET_IPSETUP *ipsetup) {

  struct sockaddr_in  addr;
  NF_NETIF_GET_INFO ret_net_info;
  int tmp;

  memset(ipsetup, 0x00, sizeof(WEBBASE_NET_IPSETUP));
  memset(&ret_net_info, 0x00, sizeof(ret_net_info));
  nf_netif_get_info(&ret_net_info);

  ipsetup->dhcp = nf_sysdb_get_bool("net.proto.dhcpon");

  addr.sin_addr.s_addr = (unsigned long)ret_net_info.ipaddr;
  addr.sin_addr.s_addr = htonl(addr.sin_addr.s_addr);
  snprintf(ipsetup->ipaddress, sizeof(ipsetup->ipaddress), "%s", inet_ntoa(addr.sin_addr));

  addr.sin_addr.s_addr = (unsigned long)ret_net_info.netmask;
  addr.sin_addr.s_addr = htonl(addr.sin_addr.s_addr);
  snprintf(ipsetup->subnetmask, sizeof(ipsetup->subnetmask), "%s", inet_ntoa(addr.sin_addr));

  addr.sin_addr.s_addr = (unsigned long)ret_net_info.gateway;
  addr.sin_addr.s_addr = htonl(addr.sin_addr.s_addr);
  snprintf(ipsetup->gateway, sizeof(ipsetup->gateway), "%s", inet_ntoa(addr.sin_addr));

  addr.sin_addr.s_addr = (unsigned long)ret_net_info.dnsserver1;
  addr.sin_addr.s_addr = htonl(addr.sin_addr.s_addr);
  snprintf(ipsetup->ddns1server, sizeof(ipsetup->ddns1server), "%s", inet_ntoa(addr.sin_addr));

  addr.sin_addr.s_addr = (unsigned long)ret_net_info.dnsserver2;
  addr.sin_addr.s_addr = htonl(addr.sin_addr.s_addr);
  snprintf(ipsetup->ddns2server, sizeof(ipsetup->ddns2server), "%s", inet_ntoa(addr.sin_addr));

  ipsetup->rtspport = nf_sysdb_get_uint("net.rtp.rtspport");
  ipsetup->netserviceport = nf_sysdb_get_uint("net.proto.webport");
  ipsetup->maxtx = nf_sysdb_get_uint("net.proto.maxtxspeed");
  ipsetup->ddns = nf_sysdb_get_bool("net.proto.ddnson");

  return TRUE;
}

guint ipStringToUint(char* ipstring) {
  struct sockaddr_in  addr;
  guint ret;

  memset(&addr, 0x00, sizeof(struct sockaddr_in) );
  inet_aton(ipstring, &(addr.sin_addr));
  ret = (guint)addr.sin_addr.s_addr;
  ret = ntohl(ret);

  return ret;
}

gboolean webbase_set_ipsetup(WEBBASE_NET_IPSETUP *ipsetup) {
  gboolean ret = FALSE;
  guint tmp;

  nf_sysdb_lock(NF_SYSDB_CATE_NET);
  nf_sysdb_set_bool("net.proto.dhcpon", ipsetup->dhcp);

  tmp = ipStringToUint(ipsetup->ipaddress);
  printf("ipaddr %d\n", tmp);
  nf_sysdb_set_uint("net.proto.ipaddr", tmp);

  tmp = ipStringToUint(ipsetup->gateway);
  printf("ipaddr %d\n", tmp);
  nf_sysdb_set_uint("net.proto.gateway", tmp);

  tmp = ipStringToUint(ipsetup->subnetmask);
  printf("ipaddr %d\n", tmp);
  nf_sysdb_set_uint("net.proto.subnet", tmp);

  tmp = ipStringToUint(ipsetup->ddns1server);
  printf("ipaddr %d\n", tmp);
  nf_sysdb_set_uint("net.proto.dns1", tmp);

  tmp = ipStringToUint(ipsetup->ddns2server);
  printf("ipaddr %d\n", tmp);
  nf_sysdb_set_uint("net.proto.dns2", tmp);

  nf_sysdb_set_uint("net.rtp.rtspport", ipsetup->rtspport);
  nf_sysdb_set_uint("net.proto.webport", ipsetup->netserviceport);


  nf_notify_fire_params("sysdb_change", NF_SYSDB_CATE_NET, 0, 0, 0);
  nf_sysdb_unlock(NF_SYSDB_CATE_NET);
  return ret;
}

gboolean webbase_is_changed_ipsetup(WEBBASE_NET_IPSETUP new, WEBBASE_NET_IPSETUP old) {

  gboolean return_value = FALSE;

  if(new.dhcp != old.dhcp
    || strcmp(new.ipaddress, old.ipaddress) != 0
    || strcmp(new.subnetmask, old.subnetmask) != 0
    || strcmp(new.gateway, old.gateway) != 0
    || strcmp(new.ddns1server, old.ddns1server) != 0
    || strcmp(new.ddns2server, old.ddns2server) != 0
    || new.rtspport != old.rtspport
    || new.netserviceport != old.netserviceport) {

    return_value = TRUE;
  }

  return return_value;
}

int webbase_packet_set_net_ipsetup(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_NET_IPSETUP ipsetup,
                      org_ipsetup;
  WEBBASE_PACKET packet;
  guint packet_len;

#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_IPSETUP);

  memset( &ipsetup, 0, sizeof(WEBBASE_NET_IPSETUP) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &ipsetup, packet.data, sizeof(WEBBASE_NET_IPSETUP) );

  webbase_get_ipsetup(&org_ipsetup);

#ifdef __DEBUG_WEB_NET
  g_message("\n\n\n\n\n");
  g_message("dhcp[%d]", ipsetup.dhcp);
  g_message("ipaddress[%s]", ipsetup.ipaddress);
  g_message("subnetmask[%s]", ipsetup.subnetmask);
  g_message("gateway[%s]", ipsetup.gateway);
  g_message("ddns1server[%s]", ipsetup.ddns1server);
  g_message("ddns2server[%s]", ipsetup.ddns2server);
  g_message("rtspport[%d]", ipsetup.rtspport);
  g_message("netserviceport[%d]", ipsetup.netserviceport);
  g_message("btn [%d]", ipsetup.btn);
  g_message("\n\n\n\n\n");
  g_message("%s maxtx[%d]", __FUNCTION__, ipsetup.maxtx);
  g_message("%s ddns[%d]", __FUNCTION__, ipsetup.ddns);
#endif

  nf_sysdb_set_uint("net.proto.maxtxspeed", ipsetup.maxtx);
  //nf_sysdb_set_bool("net.proto.ddnson", ipsetup.ddns);

#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
  switch(ipsetup.btn) {
    case WEBBASE_NET_BTN_RTSP_AUTO_PORT:
#ifdef __DEBUG_WEB_NET
      printf("\n\n\n");
      printf("================================\n");
      printf(" [WebRA] WEBBASE_NET_BTN_RTSP_AUTO_PORT\n");
      printf("================================\n");
      printf("\n\n\n");
#endif
      scm_register_rtsp_port(ipsetup.rtspport, IRET_SCM_REG_RTSP);
      break;
    case WEBBASE_NET_BTN_RTSP_REMOVE_PORT:
#ifdef __DEBUG_WEB_NET
      printf("\n\n\n");
      printf("================================\n");
      printf(" [WebRA] WEBBASE_NET_BTN_RTSP_REMOVE_PORT\n");
      printf("================================\n");
      printf("\n\n\n");
#endif
      scm_remove_rtsp_port(ipsetup.rtspport, IRET_SCM_RMV_RTSP);
      break;
    case WEBBASE_NET_BTN_WEB_AUTO_PORT:
#ifdef __DEBUG_WEB_NET
      printf("\n\n\n");
      printf("================================\n");
      printf(" [WebRA] WEBBASE_NET_BTN_WEB_AUTO_PORT\n");
      printf("================================\n");
      printf("\n\n\n");
#endif
      scm_register_web_port(ipsetup.netserviceport, IRET_SCM_REG_WEB);
      break;
    case WEBBASE_NET_BTN_WEB_REMOVE_PORT:
#ifdef __DEBUG_WEB_NET
      printf("\n\n\n");
      printf("================================\n");
      printf(" [WebRA] WEBBASE_NET_BTN_WEB_REMOVE_PORT\n");
      printf("================================\n");
      printf("\n\n\n");
#endif
      scm_remove_web_port(ipsetup.netserviceport, IRET_SCM_RMV_WEB);
      break;
    case WEBBASE_NET_BTN_RENEW:
#ifdef __DEBUG_WEB_NET
      printf("\n\n\n");
      printf("================================\n");
      printf(" [WebRA] WEBBASE_NET_BTN_RENEW\n");
      printf("================================\n");
      printf("\n\n\n");
#endif
      if (webbase_is_changed_ipsetup(ipsetup, org_ipsetup) ) {
        webbase_set_ipsetup(&ipsetup);
      }
      nf_sysdb_set_uint("net.proto.maxtxspeed", ipsetup.maxtx);
  //nf_sysdb_set_bool("net.proto.ddnson", ipsetup.ddns);
    scm_apply_netinfo_by_db(IRET_SCM_DHCP_RENEW);
    break;
  default:
    ipsetup.btn = WEBBASE_NET_BTN_NONE;

    if (webbase_is_changed_ipsetup(ipsetup, org_ipsetup) ) {
#ifdef __DEBUG_WEB_NET
      printf("\n\n\n");
      printf("================================\n");
      printf(" [WebRA] WEBBASE_NET_IPSETUP\n");
      printf("================================\n");
      printf("\n\n\n");
#endif
      webbase_set_ipsetup(&ipsetup);
      scm_apply_netinfo_by_db(IRET_SCM_APPLY_NETINFO);
    } else {
#ifdef __DEBUG_WEB_NET
      printf("\n\n\n");
      printf("================================\n");
      printf(" [WebRA] WEBBASE_NET_IPSETUP not changed\n");
      printf("================================\n");
      printf("\n\n\n");
#endif
    }

    break;
  }
#else //WEB_FEAT_USE_SCM_MSG_RECIVER
  printf("\n\n\n");
  printf("================================\n");
  printf("SCM_MSG_RECIVER is not defined!!");
  printf("Can't setup IP related setting, only TX SPEED can be set!!");
  printf("================================\n");
  printf("\n\n\n");

#endif //WEB_FEAT_USE_SCM_MSG_RECIVER

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_NET_IPSETUP, sizeof(WEBBASE_NET_IPSETUP)) != WEBBASE_ERR_RET_SUCCESS)
  {
      return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_net_ipsetup(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_NET_IPSETUP ipsetup;
  WEBBASE_PACKET  packet;
  guint packet_len;

#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_IPSETUP);

  if (!webbase_get_ipsetup(&ipsetup)) {
    return WEBBASE_ERR_RET_INTERNAL;
  }

//#ifdef __DEBUG_WEB_NET
  g_message("%s ipsetup.ipaddress[%s]", __FUNCTION__, ipsetup.ipaddress);
  g_message("%s ipsetup.subnetmask[%s]", __FUNCTION__, ipsetup.subnetmask);
  g_message("%s ipsetup.gateway[%s]", __FUNCTION__, ipsetup.gateway);
  g_message("%s ipsetup.ddns1server[%s]", __FUNCTION__, ipsetup.ddns1server);
  g_message("%s ipsetup.ddns2server[%s]", __FUNCTION__, ipsetup.ddns2server);
  g_message("%s ipsetup.rtspport[%d]", __FUNCTION__, ipsetup.rtspport);
  g_message("%s ipsetup.netserviceport[%d]", __FUNCTION__, ipsetup.netserviceport);
  g_message("%s ipsetup.maxtx[%d]", __FUNCTION__, ipsetup.maxtx);
  g_message("%s ipsetup.ddns[%d]", __FUNCTION__, ipsetup.ddns);
//#endif

  memcpy( packet.data, &ipsetup, sizeof(WEBBASE_NET_IPSETUP) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_NET_IPSETUP, sizeof(WEBBASE_NET_IPSETUP)) != WEBBASE_ERR_RET_SUCCESS)
  {
      return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_net_button_cmd(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
  WEBBASE_NET_BTN btn;
  WEBBASE_PACKET  packet;
  guint packet_len;

#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_BTN);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &btn, packet.data, sizeof(WEBBASE_NET_BTN) );

#ifdef __DEBUG_WEB_NET
  printf("\n\n\n");
  printf("================================\n");
  printf(" [WebRA] IPSETUP BTN CMD CALLED\n");
  printf("btn : %d\n", btn.btn);
  printf("================================\n");
  printf("\n\n\n");
#endif

  btn.ret = TRUE;
  switch(btn.btn) {
  case WEBBASE_NET_BTN_RENEW:
    break;
  case WEBBASE_NET_BTN_RTSP_AUTO_PORT:
    break;
  case WEBBASE_NET_BTN_RTSP_REMOVE_PORT:
    break;
  case WEBBASE_NET_BTN_WEB_AUTO_PORT:
    break;
  case WEBBASE_NET_BTN_WEB_REMOVE_PORT:
    break;
  default:
    btn.ret = FALSE;
    break;
  }

  memcpy( packet.data, &btn, sizeof(WEBBASE_NET_BTN) );
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_NET_BUTTON_CMD, sizeof(WEBBASE_NET_BTN)) != WEBBASE_ERR_RET_SUCCESS)
  {
      return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

#if 0 // defined(DIGIMERGE)
#define DIGIMERGE_SMTP_PORT		587
#define DIGIMERGE_SMTP_SERVER	"SMTP.DVRLINK.NET"
#define DIGIMERGE_SMTP_USER		"test"
#define DIGIMERGE_SMTP_PASSWD	"test4smtp"
#define DIGIMERGE_TEST_EMAIL_SUBJECT_STRING       "DVR TEST MAIL"
#define DIGIMERGE_TEST_EMAIL_CONTENTS_STRING      "This Mail is test mail by DVR machine"
#endif

#define TEST_EMAIL_SUBJECT_STRING       "DVR TEST MAIL"
#define TEST_EMAIL_CONTENTS_STRING    "This Mail is test mail by DVR machine"

static NF_MAIL_SEND_STATUS res_mail_send_status = NF_MAIL_SEND_STATUS_START;
static gboolean email_test_result = -1;
static gchar error_message[255];

static void
webbase_mail_send_test_cb(
    gpointer user_data,
    NF_MAIL_SEND_STATUS status,
    const char *svr_msg)
{
  gchar* result[] = {"success", "fail", "start"};

  g_message("################################################################################");
  g_message("##########%s : status[%d]-->%s", __FUNCTION__, status, result[status]);
  g_message("################################################################################");

  res_mail_send_status = status;

  if(svr_msg)
    g_sprintf(error_message, "%s", svr_msg);
}


static gboolean mail_send_test_result_update(void* data)
{
  gboolean res = FALSE;

  res = *(gboolean*)data;

  if(res_mail_send_status == NF_MAIL_SEND_STATUS_SUCCESS)
  {
    res_mail_send_status = NF_MAIL_SEND_STATUS_START;
    email_test_result = TRUE;
    return FALSE;
  }
  else if(res == 0 || res_mail_send_status == NF_MAIL_SEND_STATUS_FAILED)
  {
    res_mail_send_status = NF_MAIL_SEND_STATUS_START;
    email_test_result = FALSE;

    return FALSE;
  }

  return TRUE;
}

/*-----------------------------------------------------------------------------
 *  NET -> EMAIL TEST
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_net_email_test(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_NET_EMAIL	email;
    WEBBASE_PACKET	packet;
    gboolean ret;
    guint packet_len;
    guint write_len;
    GError *test_err = NULL;
    NF_MAIL_SEND_SERVER server;
    NF_MAIL_SEND_CONTENT cont;

    memset(&server, 0x00, sizeof(server));
    memset(&cont, 0x00, sizeof(cont));

#ifdef __DEBUG_WEB_NET
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_EMAIL);

    memset( &email, 0, sizeof(WEBBASE_NET_EMAIL) );
    memcpy( &packet, buff_rcv, packet_len );
    memcpy( &email, packet.data, sizeof(WEBBASE_NET_EMAIL) );

#if 0 // defined(DIGIMERGE)
    {

        if ( email.server[0] == '\0'
                && email.user[0] == '\0'
                && email.password[0] == '\0'
                && email.port == DIGIMERGE_SMTP_PORT ) {

            g_sprintf(server.smtp_server, "%s", DIGIMERGE_SMTP_SERVER);
            g_sprintf(server.smtp_user, "%s", DIGIMERGE_SMTP_USER);
            g_sprintf(server.smtp_passwd,"%s", DIGIMERGE_SMTP_PASSWD);
            server.smtp_port = DIGIMERGE_SMTP_PORT;
        }
        else
        {
            g_sprintf(server.smtp_server, "%s", email.server);
            g_sprintf(server.smtp_user, "%s", email.user);
            g_sprintf(server.smtp_passwd,"%s", email.password);
            server.smtp_port = email.port;
        }
    }
#endif
    if(email.num == 0){
      g_sprintf(server.smtp_server, "%s", email.server1);
      g_sprintf(server.smtp_user, "%s", email.user1);
      g_sprintf(server.smtp_passwd,"%s", email.password1);
      server.smtp_security = email.security1;
      server.smtp_port = email.port1;
    } else {
#ifdef WEB_FEAT_USE_EMAIL_SERVER
      g_sprintf(server.smtp_server, "%s", email.server2);
      g_sprintf(server.smtp_user, "%s", email.user2);
      g_sprintf(server.smtp_passwd,"%s", email.password2);
      server.smtp_security = email.security2;
      server.smtp_port = email.port2;
#endif
    }



    g_sprintf(cont.from, "%s", "");
    if(email.num == 0){
      g_sprintf(cont.to[0], "%s", email.testmailto1);
    } else {
#ifdef WEB_FEAT_USE_EMAIL_SERVER
      g_sprintf(cont.to[0], "%s", email.testmailto2);
#endif
    }
    cont.to_cnt = 1;

    g_sprintf(cont.subject, TEST_EMAIL_SUBJECT_STRING);
    g_sprintf(cont.contents, TEST_EMAIL_CONTENTS_STRING);

    cont.cb_func = webbase_mail_send_test_cb;
    cont.cb_arg = &cont;
    if(email.num == 0){
      g_printf("[GUI]TO %s\n", email.testmailto1);
    } else {
#ifdef WEB_FEAT_USE_EMAIL_SERVER
      g_printf("[GUI]TO %s\n", email.testmailto2);
#endif
    }
    g_printf("[GUI]SERVER %s\n", server.smtp_server);
    g_printf("[GUI]PORT %d\n", server.smtp_port);
    g_printf("[GUI]SECURITY %d\n", server.smtp_security);
    g_printf("[GUI]USER %s\n", server.smtp_user);
    g_printf("[GUI]PASSWD %s\n", server.smtp_passwd);

    ret = nf_mail_send_test(&server, &cont, &test_err);

    if(ret == 0)
    {
        if(test_err)
        {
            g_message("%s error code[%d]", __FUNCTION__, test_err->code);
            g_error_free (test_err);
            test_err = NULL;
        }
    }

    int timeout = 0;

    //g_timeout_add(333, mail_send_test_result_update, GUINT_TO_POINTER(ret));
    while( mail_send_test_result_update(GUINT_TO_POINTER(ret)) ) {
      g_message("%s %d %d", __func__, __LINE__, email_test_result);
      if( timeout++ > 30 ) {
        break;
      }
      usleep(333000);
    }

    g_message("%s complete %d", __func__, email_test_result);

    if( email_test_result == -1 ) {
      email_test_result = FALSE;
    }

    memcpy( packet.data, &email_test_result, sizeof(email_test_result) );

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(email_test_result);

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_NET_EMAIL_TEST, sizeof(email_test_result)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }
    return WEBBASE_ERR_RET_SUCCESS;
}

/*-----------------------------------------------------------------------------
 *  NET -> EMAIL
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_net_email(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_NET_EMAIL	email;
    WEBBASE_PACKET	   packet;
    guint packet_len;
    guint write_len;
#ifdef __DEBUG_WEB_NET
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_EMAIL);

    memset( &email, 0, sizeof(WEBBASE_NET_EMAIL) );
    memcpy( &packet, buff_rcv, packet_len );
    memcpy( &email, packet.data, sizeof(WEBBASE_NET_EMAIL) );

#if 0 // defined(DIGIMERGE)
    {

        if ( email.server[0] == '\0'
                && email.user[0] == '\0'
                && email.password[0] == '\0'
                && email.port == DIGIMERGE_SMTP_PORT ) {
            nf_sysdb_set_str("net.email.smtpsvr", DIGIMERGE_SMTP_SERVER);
            nf_sysdb_set_str("net.email.id", 	 DIGIMERGE_SMTP_USER);
            nf_sysdb_set_str("net.email.passwd", DIGIMERGE_SMTP_PASSWD);

            email.defaultsever  = 1;
        }
        else
        {
            nf_sysdb_set_str("net.email.smtpsvr", email.server);
            nf_sysdb_set_str("net.email.id", email.user);
            nf_sysdb_set_str("net.email.passwd", email.password);

            email.defaultsever = 0;
        }

        nf_sysdb_set_str("net.email.testmail", email.testmailto);
    }
#else
        {
            nf_sysdb_set_str("net.email.smtpsvr", email.server1);
            nf_sysdb_set_str("net.email.id", email.user1);
            nf_sysdb_set_str("net.email.passwd", email.password1);

            email.defaultsever = 0;
        }

        nf_sysdb_set_str("net.email.testmail", email.testmailto1);
#endif

    nf_sysdb_set_uint("net.email.smtpport", email.port1);
    nf_sysdb_set_bool("net.email.ssl", email.security1);
    //nf_sysdb_set_str("net.email.from", email.from);

#ifdef WEB_FEAT_USE_EMAIL_SERVER
    nf_sysdb_set_uint("net.email.individual", email.individual_email1);
    nf_sysdb_set_uint("net.email_2nd.individual", email.individual_email2);

        nf_sysdb_set_str("net.email_2nd.smtpsvr", email.server2);
        nf_sysdb_set_str("net.email_2nd.id", email.user2);
        nf_sysdb_set_str("net.email_2nd.passwd", email.password2);
        nf_sysdb_set_str("net.email_2nd.testmail", email.testmailto2);
        nf_sysdb_set_uint("net.email_2nd.smtpport", email.port2);
        nf_sysdb_set_bool("net.email_2nd.ssl", email.security2);
#endif


    memcpy( packet.data, &email, sizeof(WEBBASE_NET_EMAIL) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_NET_EMAIL, sizeof(WEBBASE_NET_EMAIL)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }
    return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_net_email(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_NET_EMAIL	email;
    WEBBASE_PACKET	   packet;
    guint packet_len;
    guint write_len;
#ifdef __DEBUG_WEB_NET
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_EMAIL);
    memset(&email, 0x00, sizeof(WEBBASE_NET_EMAIL));

    snprintf(email.server1,sizeof(email.server1), nf_sysdb_get_str_nocopy("net.email.smtpsvr"));
    email.port1 = nf_sysdb_get_uint("net.email.smtpport");
    email.security1 = nf_sysdb_get_bool("net.email.ssl");
    snprintf(email.user1,sizeof(email.user1), nf_sysdb_get_str_nocopy("net.email.id"));
    snprintf(email.password1, sizeof(email.password1), nf_sysdb_get_str_nocopy("net.email.passwd"));
    snprintf(email.from, sizeof(email.from), nf_sysdb_get_str_nocopy("net.email.from"));

#ifdef WEB_FEAT_USE_EMAIL_SERVER

    email.individual_email1 = nf_sysdb_get_uint("net.email.individual");
    email.individual_email2 = nf_sysdb_get_uint("net.email_2nd.individual");

    snprintf(email.server2,sizeof(email.server2), nf_sysdb_get_str_nocopy("net.email_2nd.smtpsvr"));
    email.port2 = nf_sysdb_get_uint("net.email_2nd.smtpport");
    email.security2 = nf_sysdb_get_bool("net.email_2nd.ssl");
    snprintf(email.user2,sizeof(email.user2), nf_sysdb_get_str_nocopy("net.email_2nd.id"));
    snprintf(email.password2, sizeof(email.password2), nf_sysdb_get_str_nocopy("net.email_2nd.passwd"));
#endif

    {

#ifdef __DEBUG_WEB_NET
        g_message("%s email.server1[%s]", __FUNCTION__, email.server1);
        g_message("%s email.user1[%s]", __FUNCTION__, email.user1);
        g_message("%s email.password1[%s]", __FUNCTION__, email.password1);
#endif

#if 0 // defined(DIGIMERGE)
        if ( ( !strncmp(email.server, DIGIMERGE_SMTP_SERVER, sizeof(email.server)) )
                && ( !strncmp(email.user, DIGIMERGE_SMTP_USER, sizeof(email.user)) )
                && ( !strncmp(email.password, DIGIMERGE_SMTP_PASSWD, sizeof(email.password)) )
                && email.port == DIGIMERGE_SMTP_PORT )
        {
            email.defaultsever = 1;

            email.server[0] = '\0';
            email.user[0] = '\0';
            email.password[0] = '\0';

        }
        else
#endif
        {
            email.defaultsever = 0;
        }

        snprintf(email.testmailto1, sizeof(email.testmailto1), nf_sysdb_get_str_nocopy("net.email.testmail"));
#ifdef WEB_FEAT_USE_EMAIL_SERVER
        snprintf(email.testmailto2, sizeof(email.testmailto2), nf_sysdb_get_str_nocopy("net.email_2nd.testmail"));
#endif


    }

    memcpy( packet.data, &email, sizeof(WEBBASE_NET_EMAIL) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_NET_EMAIL, sizeof(WEBBASE_NET_EMAIL)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

static int _get_mac(char *buf, int buf_len)
{
    NF_NETIF_GET_INFO ret_net_info;
    if (buf_len < 32) return -1;

    memset(buf, 0x00, 32);
    nf_netif_get_info(&ret_net_info);
    sprintf(buf,"%02x%02x%02x%02x%02x%02x",
            (guchar)ret_net_info.mac_addr[0],
            (guchar)ret_net_info.mac_addr[1],
            (guchar)ret_net_info.mac_addr[2],
            (guchar)ret_net_info.mac_addr[3],
            (guchar)ret_net_info.mac_addr[4],
            (guchar)ret_net_info.mac_addr[5]);

    return 0;
}

int webbase_packet_set_net_ddns(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_NET_DDNS   ddns;
  WEBBASE_PACKET   packet;
  guint packet_len;
  guint write_len;
#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_DDNS);

  memset( &ddns, 0, sizeof(WEBBASE_NET_DDNS) );
  memcpy( &packet, buff_rcv, packet_len );
    memcpy( &ddns, packet.data, sizeof(WEBBASE_NET_DDNS) );

#ifdef __DEBUG_WEB_NET
  g_message("%s ddns[%d]", __FUNCTION__, ddns.ddnson);
  g_message("%s ddnshostname[%s]", __FUNCTION__, ddns.hostname);
  g_message("%s ddnsusername[%s]", __FUNCTION__, ddns.username);
  g_message("%s passwd[%s]", __FUNCTION__, ddns.passwd);
  g_message("%s ddnsservername[%s]", __FUNCTION__, ddns.ddnsserver);
#endif

  nf_sysdb_set_bool("net.proto.ddnson", ddns.ddnson);
  if ( strcmp ( nf_sysdb_get_str_nocopy("sys.info.vendor"), "S1") != 0 ) {
    nf_sysdb_set_str("net.proto.ddnssvr", ddns.ddnsserver);
    nf_sysdb_set_str("net.ddns.hostname", ddns.hostname);
    nf_sysdb_set_str("net.ddns.username", ddns.username);
    nf_sysdb_set_str("net.ddns.passwd", ddns.passwd);

    nf_sysdb_set_str("net.ddns.email", ddns.email);
    nf_sysdb_set_str("net.ddns.key", ddns.key);
    nf_sysdb_set_uint("net.ddns.update", ddns.update);
  } else {
    nf_sysdb_set_bool("net.ddns.p2p_enable", ddns.s1_p2pEnable);
  }

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_NET_DDNS, sizeof(WEBBASE_NET_DDNS)) != WEBBASE_ERR_RET_SUCCESS)
  {
      return WEBBASE_ERR_RET_INTERNAL;
  }
    return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_net_ddns(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    int ddns_cfg_cnt, i;
    WEBBASE_NET_DDNS    ddns;
    WEBBASE_PACKET	    packet;
    gchar buf[128] = {0,};

    guint packet_len;
    guint write_len;

#ifdef __DEBUG_WEB_NET
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_DDNS);
    memset(&ddns, 0x00, sizeof(WEBBASE_NET_DDNS));

    ddns.ddnson = nf_sysdb_get_bool("net.proto.ddnson");
    if ( strcmp ( nf_sysdb_get_str_nocopy("sys.info.vendor"), "S1") != 0 ) {
      snprintf(ddns.ddnsserver, sizeof(ddns.ddnsserver), "%s", nf_sysdb_get_str_nocopy("net.proto.ddnssvr"));
    } else {
      snprintf(ddns.ddnsserver, sizeof(ddns.ddnsserver), "%s", nf_sysdb_get_str_nocopy("net.proto.ddnssvr_ip"));
    }

    snprintf(ddns.hostname, sizeof(ddns.hostname), nf_sysdb_get_str_nocopy("net.ddns.hostname"));

    if( strlen(g_strstrip(ddns.hostname)) <= 0 ) {
      _get_mac( ddns.hostname, 64 );
    }

    snprintf(ddns.username,sizeof(ddns.username), nf_sysdb_get_str_nocopy("net.ddns.username"));
    snprintf(ddns.passwd,sizeof(ddns.passwd), nf_sysdb_get_str_nocopy("net.ddns.passwd"));

    snprintf(ddns.email,sizeof(ddns.email), nf_sysdb_get_str_nocopy("net.ddns.email"));
    snprintf(ddns.key,sizeof(ddns.key), nf_sysdb_get_str_nocopy("net.ddns.key"));
    ddns.update = nf_sysdb_get_uint("net.ddns.update");

    if ( strcmp ( nf_sysdb_get_str_nocopy("sys.info.vendor"), "S1") == 0 ) {
      ddns.s1_p2pEnable = nf_sysdb_get_bool("net.ddns.p2p_enable");
    } else {
      ddns.s1_p2pEnable = 0;
    }

#ifdef __DEBUG_WEB_NET
    g_message("%s ddns[%d]", __FUNCTION__, ddns.ddnson);
    g_message("%s type[%s]", __FUNCTION__, ddns.ddnsserver);
    g_message("%s hostname[%s]", __FUNCTION__, ddns.hostname);
    g_message("%s username[%s]", __FUNCTION__, ddns.username);
    g_message("%s passwd[%s]", __FUNCTION__, ddns.passwd);
#endif

    ddns.ddns_cfg_cnt = var_get_ddns_cnt();

    memset (ddns.ddns_cfg, 0x00, sizeof(ddns.ddns_cfg));

    for ( i = 0 ; i < ddns.ddns_cfg_cnt ; i += 1) {
      var_get_ddns_cfg((DDNS_CFG_T*)(&ddns.ddns_cfg[i]), i);
    }

    memcpy( packet.data, &ddns, sizeof(WEBBASE_NET_DDNS) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_NET_DDNS, sizeof(WEBBASE_NET_DDNS)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_net_ddns_status(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET	   packet;
    guint packet_len;
    NF_DDNS_STATUS  ddns_status;

#ifdef __DEBUG_WEB_NET
    g_message("%s IN", __FUNCTION__);
#endif

    memset(&ddns_status, 0x00, sizeof(ddns_status));

    ddns_get_status(&ddns_status);

#ifdef __DEBUG_WEB_NET
    g_message("%s ddns_status[%d]", __FUNCTION__, ddns_status.status);
#endif

    memcpy( packet.data, &ddns_status.status, sizeof(ddns_status.status) );

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(ddns_status.status);

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_NET_DDNS_STATUS, sizeof(ddns_status.status)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }
    return WEBBASE_ERR_RET_SUCCESS;
}

#if WEB_FEAT_USE_NETWORK_SECURITY == 1
int webbase_packet_set_net_security(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_NET_SECURITY   security;
  WEBBASE_PACKET     packet;
  guint packet_len,
        write_len,
        i;
  gchar buf[128] = {0,};
  struct sockaddr_in ipaddr;
#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_SECURITY);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &security, packet.data, sizeof(WEBBASE_NET_SECURITY) );

  nf_sysdb_set_bool("net.proto.srtspon", security.srtspon);
  nf_sysdb_set_str("net.proto.srtsp_method", security.srtsp_method);
  nf_sysdb_set_uint("net.proto.srtsp_level", security.srtsp_level);
  nf_sysdb_set_bool("net.proto.httpson", security.httpson);
  nf_sysdb_set_uint("net.proto.webport_2nd", security.webport_2nd);
  nf_sysdb_set_uint("net.proto.httpauth_method", security.httpauth_method);

  nf_sysdb_set_bool("net.filter.enable", security.filter_enable);
  nf_sysdb_set_bool("net.filter.opmode", security.filter_opmode);
  nf_sysdb_set_uint("net.filter.rule.RCNT", security.filter_rcnt);

  for (i = 0 ; i < security.filter_rcnt ; i += 1) {
    memset(buf, 0x00, sizeof(buf));
    snprintf(buf, sizeof(buf), "net.filter.rule.R%d.type", i);
    nf_sysdb_set_uint(buf, security.filter_list[i].type);

    memset(buf, 0x00, sizeof(buf));
    snprintf(buf, sizeof(buf), "net.filter.rule.R%d.addr", i);
    memset(&ipaddr, 0x00, sizeof(ipaddr));
    inet_aton(security.filter_list[i].addr, &(ipaddr.sin_addr));
    ipaddr.sin_addr.s_addr = ntohl(ipaddr.sin_addr.s_addr);
    nf_sysdb_set_uint(buf, (unsigned int)ipaddr.sin_addr.s_addr);
  }

  nf_netif_ipfilter_init();

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_NET_SECURITY, sizeof(WEBBASE_NET_SECURITY)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_net_security(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_NET_SECURITY    security;
  WEBBASE_PACKET      packet;
  gchar buf[128] = {0,};

  guint packet_len,
        write_len,
        i;

  struct sockaddr_in ipaddr;

#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_SECURITY);
  memset(&security, 0x00, sizeof(WEBBASE_NET_SECURITY));

  security.srtspon = nf_sysdb_get_bool("net.proto.srtspon");
  snprintf(security.srtsp_method, sizeof(security.srtsp_method), "%s", nf_sysdb_get_str_nocopy("net.proto.srtsp_method"));
  security.srtsp_level = nf_sysdb_get_uint("net.proto.srtsp_level");
  security.httpson = nf_sysdb_get_bool("net.proto.httpson");
  security.webport_2nd = nf_sysdb_get_uint("net.proto.webport_2nd");
  security.httpauth_method = nf_sysdb_get_uint("net.proto.httpauth_method");

  security.filter_enable = nf_sysdb_get_bool("net.filter.enable");
  security.filter_opmode = nf_sysdb_get_bool("net.filter.opmode");
  security.filter_rcnt = nf_sysdb_get_uint("net.filter.rule.RCNT");

  for (i = 0 ; i < security.filter_rcnt ; i += 1) {
    memset(buf, 0x00, sizeof(buf));
    snprintf(buf, sizeof(buf), "net.filter.rule.R%d.type", i);
    security.filter_list[i].type = nf_sysdb_get_uint(buf);
    memset(buf, 0x00, sizeof(buf));
    snprintf(buf, sizeof(buf), "net.filter.rule.R%d.addr", i);
    ipaddr.sin_addr.s_addr = (unsigned long)nf_sysdb_get_uint(buf);
    ipaddr.sin_addr.s_addr = htonl(ipaddr.sin_addr.s_addr);
    snprintf(security.filter_list[i].addr, sizeof(security.filter_list[i].addr),
        "%s", inet_ntoa(ipaddr.sin_addr));
  }

  memcpy( packet.data, &security, sizeof(WEBBASE_NET_SECURITY) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_NET_SECURITY, sizeof(WEBBASE_NET_SECURITY)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

#endif // WEB_FEAT_USE_NETWORK_SECURITY == 1

int webbase_packet_set_net_nac_cert_upload(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_PACKET     packet;
  guint packet_len,
        write_len,
        result = 0;

#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(result);

  memcpy( &packet, buff_rcv, packet_len );

  if(webra_api_network_check_nac_upload_file())
  {
    webra_api_network_set_nac_upload_status(TRUE);
    result = 1;
  }

  scm_8021x_apply_cert();

  if(result == 1)
  {
    scm_apply_netinfo_by_db(IRET_SCM_APPLY_NETINFO);
  }

  memcpy( packet.data, &result, sizeof(result) );

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(result);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_NET_NAC_CERT_UPLOAD, sizeof(result)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_net_nac_cert_delete(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_PACKET     packet;
  guint packet_len,
        write_len,
        type = 0;
  gint  result = 0;

#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(guint);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &type, packet.data, sizeof(guint) );

  result = scm_8021x_delete_cert(type);

  if(result > 0) {
    webra_api_network_set_nac_delete_status(TRUE);
    scm_apply_netinfo_by_db(IRET_SCM_APPLY_NETINFO);
  }

  memcpy( packet.data, &result, sizeof(result) );

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(result);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_NET_NAC_CERT_DELETE, sizeof(result)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_net_nac_cert_cancel(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_PACKET     packet;
  guint packet_len,
        write_len,
        result = 0;

#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(result);

  memcpy( &packet, buff_rcv, packet_len );

  result = scm_8021x_cancel_cert();

  memcpy( packet.data, &result, sizeof(result) );

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(result);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_NET_NAC_CERT_DELETE, sizeof(result)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_net_nac_cert_info(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_NET_NAC_CERT_INFO    info;
  WEBBASE_PACKET     packet;

  guint packet_len,
        write_len,
        type = 0,
        result = 0;

#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(guint);
  memcpy( &packet, buff_rcv, packet_len);
  memcpy( &type, packet.data, sizeof(guint) );

  memset(&info, 0x00, sizeof(WEBBASE_NET_NAC_CERT_INFO));

  result = scm_8021x_get_cert_info(type, &info);
  
  memcpy( packet.data, &info, sizeof(WEBBASE_NET_NAC_CERT_INFO) );

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_NAC_CERT_INFO);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_NET_NAC_CERT_INFO, sizeof(WEBBASE_NET_NAC_CERT_INFO)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_net_nac(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_NET_NAC   cur_nac;
  WEBBASE_NET_NAC   ori_nac;
  WEBBASE_PACKET    packet;
  gint result = 0;
  guint packet_len,
        write_len,
        i;
  guint ori_use = 0, ori_eap_type = 0, ori_eapol_ver = 0;
  gchar ori_id[64] = {0,}, ori_pw[128] = {0,}, ori_anonymous[128] = {0,}, 
        ori_inner_auth[128] = {0,}, ori_prikey_pw[128] = {0,}; 
  
#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_NAC);

  memset( &cur_nac, 0x00, sizeof(WEBBASE_NET_NAC));
  memset( &ori_nac, 0x00, sizeof(WEBBASE_NET_NAC));

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &cur_nac, packet.data, sizeof(WEBBASE_NET_NAC) );

  ori_nac.use = nf_sysdb_get_uint("net.8021x.use");
  ori_nac.eap_type = nf_sysdb_get_uint("net.8021x.eap_type");
  ori_nac.eapol_ver = nf_sysdb_get_uint("net.8021x.eapol_ver");
  snprintf(ori_nac.id, sizeof(ori_nac.id), "%s", nf_sysdb_get_str_nocopy("net.8021x.id"));
  snprintf(ori_nac.pw, sizeof(ori_nac.pw), "%s", nf_sysdb_get_str_nocopy("net.8021x.pw"));
  snprintf(ori_nac.anonymous, sizeof(ori_nac.anonymous), "%s", nf_sysdb_get_str_nocopy("net.8021x.anonymous"));
  snprintf(ori_nac.inner_auth, sizeof(ori_nac.inner_auth), "%s", nf_sysdb_get_str_nocopy("net.8021x.inner_auth"));
  snprintf(ori_nac.prikey_pw, sizeof(ori_nac.prikey_pw), "%s", nf_sysdb_get_str_nocopy("net.8021x.prikey_pw"));

  nf_sysdb_set_uint("net.8021x.use", cur_nac.use);
  nf_sysdb_set_uint("net.8021x.eap_type", cur_nac.eap_type);
  nf_sysdb_set_uint("net.8021x.eapol_ver", cur_nac.eapol_ver);
  nf_sysdb_set_str("net.8021x.id", cur_nac.id);
  nf_sysdb_set_str("net.8021x.pw", cur_nac.pw);
  nf_sysdb_set_str("net.8021x.anonymous", cur_nac.anonymous);
  nf_sysdb_set_str("net.8021x.inner_auth", cur_nac.inner_auth);
  nf_sysdb_set_str("net.8021x.prikey_pw", cur_nac.prikey_pw);
  
  if(ori_nac.use != cur_nac.use || ori_nac.eap_type != cur_nac.eap_type || ori_nac.eapol_ver != cur_nac.eapol_ver ||
     strcmp(ori_nac.id, cur_nac.id) != 0 || strcmp(ori_nac.pw, cur_nac.pw) != 0 || 
     strcmp(ori_nac.anonymous, cur_nac.anonymous) != 0 || strcmp(ori_nac.inner_auth, cur_nac.inner_auth) != 0 ||
     strcmp(ori_nac.prikey_pw, cur_nac.prikey_pw) != 0)
  {
    result = 1;
  }

  if(webra_api_network_check_nac_upload_file())
  {
    webra_api_network_set_nac_upload_status(TRUE);
    result = 1;
  }

  if(webra_api_network_check_nac_delete_file())
  {
    webra_api_network_set_nac_delete_status(TRUE);
    result = 1;
  }

  scm_8021x_apply_cert();

  if(result == 1)
  {
    scm_apply_netinfo_by_db(IRET_SCM_APPLY_NETINFO);
  }
  
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_NET_NAC, sizeof(WEBBASE_NET_SNMP)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_net_nac(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_NET_NAC    nac;
  WEBBASE_PACKET     packet;

  guint packet_len,
        write_len,
        i;

#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_NAC);
  memset(&nac, 0x00, sizeof(WEBBASE_NET_NAC));

  nac.use = nf_sysdb_get_uint("net.8021x.use");
  nac.eap_type = nf_sysdb_get_uint("net.8021x.eap_type");
  nac.eapol_ver = nf_sysdb_get_uint("net.8021x.eapol_ver");
  snprintf(nac.id, sizeof(nac.id), "%s", nf_sysdb_get_str_nocopy("net.8021x.id"));
  snprintf(nac.pw, sizeof(nac.pw), "%s", nf_sysdb_get_str_nocopy("net.8021x.pw"));
  snprintf(nac.anonymous, sizeof(nac.anonymous), "%s", nf_sysdb_get_str_nocopy("net.8021x.anonymous"));
  snprintf(nac.inner_auth, sizeof(nac.inner_auth), "%s", nf_sysdb_get_str_nocopy("net.8021x.inner_auth"));
  snprintf(nac.prikey_pw, sizeof(nac.prikey_pw), "%s", nf_sysdb_get_str_nocopy("net.8021x.prikey_pw"));

  memcpy( packet.data, &nac, sizeof(WEBBASE_NET_NAC) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_NET_NAC, sizeof(WEBBASE_NET_NAC)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_net_snmp(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_NET_SNMP   snmp;
  WEBBASE_PACKET     packet;
  guint packet_len,
        write_len,
        i;
  gchar buf[128] = {0,};
  
#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_SNMP);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &snmp, packet.data, sizeof(WEBBASE_NET_SNMP) );

  nf_sysdb_set_uint("net.snmp.version", snmp.version);
  nf_sysdb_set_str("net.snmp.v2.communitystring", snmp.v2_communitystring);
  nf_sysdb_set_str("net.snmp.v2.trap_conf.address", snmp.v2_trap_conf_address);
  nf_sysdb_set_str("net.snmp.v2.trap_conf.communitystring", snmp.v2_trap_conf_communitystring);
  nf_sysdb_set_str("net.snmp.v3.engineid", snmp.v3_engineid);
  nf_sysdb_set_str("net.snmp.v3.userid", snmp.v3_userid);
  nf_sysdb_set_str("net.snmp.v3.user_auth", snmp.v3_user_auth);
  nf_sysdb_set_str("net.snmp.v3.user_auth_key", snmp.v3_user_auth_key);
  nf_sysdb_set_str("net.snmp.v3.user_priv", snmp.v3_user_priv);
  nf_sysdb_set_str("net.snmp.v3.user_priv_key", snmp.v3_user_priv_key);
  nf_sysdb_set_str("net.snmp.v3.receiver_address", snmp.v3_receiver_address);
  
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_NET_SNMP, sizeof(WEBBASE_NET_SNMP)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_net_snmp(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_NET_SNMP    snmp;
  WEBBASE_PACKET      packet;
  gchar buf[128] = {0,};

  guint packet_len,
        write_len,
        i;

  struct sockaddr_in ipaddr;

#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_NET_SNMP);
  memset(&snmp, 0x00, sizeof(WEBBASE_NET_SNMP));

  snmp.version = nf_sysdb_get_uint("net.snmp.version");
  snprintf(snmp.v2_communitystring, sizeof(snmp.v2_communitystring), "%s", nf_sysdb_get_str_nocopy("net.snmp.v2.communitystring"));
  snprintf(snmp.v2_trap_conf_address, sizeof(snmp.v2_trap_conf_address), "%s", nf_sysdb_get_str_nocopy("net.snmp.v2.trap_conf.address"));
  snprintf(snmp.v2_trap_conf_communitystring, sizeof(snmp.v2_trap_conf_communitystring), "%s", nf_sysdb_get_str_nocopy("net.snmp.v2.trap_conf.communitystring"));
  snprintf(snmp.v3_engineid, sizeof(snmp.v3_engineid), "%s", nf_sysdb_get_str_nocopy("net.snmp.v3.engineid"));
  snprintf(snmp.v3_userid, sizeof(snmp.v3_userid), "%s", nf_sysdb_get_str_nocopy("net.snmp.v3.userid"));
  snprintf(snmp.v3_user_auth, sizeof(snmp.v3_user_auth), "%s", nf_sysdb_get_str_nocopy("net.snmp.v3.user_auth"));
  snprintf(snmp.v3_user_auth_key, sizeof(snmp.v3_user_auth_key), "%s", nf_sysdb_get_str_nocopy("net.snmp.v3.user_auth_key"));
  snprintf(snmp.v3_user_priv, sizeof(snmp.v3_user_priv), "%s", nf_sysdb_get_str_nocopy("net.snmp.v3.user_priv"));
  snprintf(snmp.v3_user_priv_key, sizeof(snmp.v3_user_priv_key), "%s", nf_sysdb_get_str_nocopy("net.snmp.v3.user_priv_key"));
  snprintf(snmp.v3_receiver_address, sizeof(snmp.v3_receiver_address), "%s", nf_sysdb_get_str_nocopy("net.snmp.v3.receiver_address"));

  memcpy( packet.data, &snmp, sizeof(WEBBASE_NET_SNMP) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_NET_SNMP, sizeof(WEBBASE_NET_SNMP)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}