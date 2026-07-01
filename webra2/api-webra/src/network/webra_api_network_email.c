#include "webra_host.h"
#include "webra_host_api.h"
#include "webra_host_api_param.h"
#include "scm.h"
#include "nf_timer.h"
#include "nf_util_mail.h"
#include "iux_afx.h"

#define TEST_EMAIL_SUBJECT_STRING     "DVR TEST MAIL"
#define TEST_EMAIL_CONTENTS_STRING    "This Mail is test mail by DVR machine"

static NF_MAIL_SEND_STATUS res_mail_send_status = NF_MAIL_SEND_STATUS_START;
static gboolean email_test_result = -1;
static gchar error_message[255];

gboolean mail_send_test_result_update(void* data)
{
  gboolean res = FALSE;
  res = *(gboolean*)(data);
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

static void
webra_mail_send_test_cb(gpointer user_data, NF_MAIL_SEND_STATUS status, const char *svr_msg)
{
  gchar* result[] = {"success", "fail", "start"};

  zlog_debug(webra_log_get_host_zc(),"################################################################################");
  zlog_debug(webra_log_get_host_zc(),"##########%s : status[%d]-->%s", __FUNCTION__, status, result[status]);
  zlog_debug(webra_log_get_host_zc(),"################################################################################");

  res_mail_send_status = status;

  g_message("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ svrmsg");
  g_message(svr_msg);
  g_message("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ die in here");
}


  WEBRA_HOST_RETURN_CODE
webra_api_server_network_email_func()
{
// #if defined( _SCM_MAIL_SERVER_T_) && defined( _SCM_MAIL_CONTENT_T_)
  MAIL_SERVER_T server;
  MAIL_CONTENT_T content;

  if (scm_check_mailaddr(webra_param_string("testmail")) == -1)
  {
    webra_return_int("success", 0);
    zlog_debug(webra_log_get_host_zc(),"CHECK MAIL ADDR FAIL..\n");
    return TRUE;
  }

  memset(&server, 0x00, sizeof(server));
  memset(&content, 0x00, sizeof(content));

  strncpy(server.server_name,   webra_param_string("smtpsvr"), sizeof(server.server_name));
  strncpy(server.user,          webra_param_string("emailid"),      sizeof(server.user));
  strncpy(server.passwd,        webra_param_string("emailpwd"), sizeof(server.passwd));
  server.port     = webra_param_uint("smtpport");
  server.security = webra_param_uint("ssl");

  strncpy(content.from, webra_param_string("from"), sizeof(content.from));
  strncpy(content.to, webra_param_string("testmail"), sizeof(content.to));

// INFY_MAIL_TEST_RESULT
// NF_MAIL_SEND_STATUS_SUCCESS          = 0,
// NF_MAIL_SEND_STATUS_FAILED = 1,

  if (scm_test_email(&server, &content) == -1)
  {
    webra_return_int("success", 0);
    zlog_debug(webra_log_get_host_zc(),"TEST MAIL SEND FAIL..\n");
    return TRUE;
  }

  webra_return_int("success", 1);

  return TRUE;
// #else
//   zlog_debug(webra_log_get_host_zc(),"EMAIL FUNC not implemented\n");
//   return TRUE;
// #endif
}

//   WEBRA_HOST_RETURN_CODE
// webra_api_server_network_email_func()
// {
//   gboolean ret;
//   guint packet_len;
//   GError *test_err = NULL;
//   NF_MAIL_SEND_SERVER server;
//   NF_MAIL_SEND_CONTENT cont;

//   memset(&server, 0x00, sizeof(server));
//   memset(&cont, 0x00, sizeof(cont));

//   strncpy(server.smtp_server,      webra_param_string("smtpsvr"),    sizeof(server.smtp_server));
//   strncpy(server.smtp_user,        webra_param_string("emailid"),    sizeof(server.smtp_user));
//   strncpy(server.smtp_passwd,      webra_param_string("emailpwd"),   sizeof(server.smtp_passwd));
//   server.smtp_port     = webra_param_uint("smtpport");
//   server.smtp_security = webra_param_uint("ssl");
//   strncpy(cont.from, webra_param_string("from"), sizeof(cont.from));
//   strncpy(cont.to, webra_param_string("testmail"), sizeof(cont.to));

//   g_sprintf(cont.subject, TEST_EMAIL_SUBJECT_STRING);
//   g_sprintf(cont.contents, TEST_EMAIL_CONTENTS_STRING);

//   cont.to_cnt = 1;

//   g_message("$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$cont");
//   cont.cb_func = webra_mail_send_test_cb;
//   cont.cb_arg = &cont;
//   g_message("$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$cont");

//   g_printf("[GUI]TO %s\n", cont.to);
//   g_printf("[GUI]FROM %s\n", cont.from);
//   g_printf("[GUI]SERVER %s\n", server.smtp_server);
//   g_printf("[GUI]PORT %d\n", server.smtp_port);
//   g_printf("[GUI]SECURITY %d\n", server.smtp_security);
//   g_printf("[GUI]USER %s\n", server.smtp_user);
//   g_printf("[GUI]PASSWD %s\n", server.smtp_passwd);

//   ret = nf_mail_send_test(&server, &cont, &test_err);

//   if(ret == 0)
//   {
//       if(test_err)
//       {
//           g_message("%s error code[%d]", __FUNCTION__, test_err->code);
//           g_error_free (test_err);
//           test_err = NULL;
//       }
//   }
//   zlog_debug(webra_log_get_host_zc(),"%s complete %d", __func__, email_test_result);

//   int timeout = 0;

//   g_message("%s complete %d", __func__, email_test_result);

//     if( email_test_result == -1 ) {
//       email_test_result = FALSE;
//     }

//     // memcpy( packet.data, &email_test_result, sizeof(email_test_result) );

//     // packet_len = sizeof(WEBBASE_HEADER) + sizeof(email_test_result);

//     // if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_NET_EMAIL_TEST, sizeof(email_test_result)) != WEBBASE_ERR_RET_SUCCESS)
//     // {
//     //     return WEBBASE_ERR_RET_INTERNAL;
//     // }
//     // return WEBBASE_ERR_RET_SUCCESS;
//   return TRUE;
// }
////////////////////////////////////////////////////////////////////////////////
