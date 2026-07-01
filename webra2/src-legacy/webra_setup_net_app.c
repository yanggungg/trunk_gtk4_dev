#include "webra_fcgi.h"


/*-----------------------------------------------------------------------------
 *  NET -> IPSETUP
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_net_ipsetup[] = {
#ifndef WEB_FEAT_DISABLE_IPSETUP
//ipv4
  {"dhcp",            WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,     0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

  {"ipaddress",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  7, 15,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"subnetmask",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  7, 15,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"gateway",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  7, 15,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"ddns1server",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  7, 15,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"ddns2server",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  7, 15,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"rtspport",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"netserviceport",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"btn",             WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, WEBSVR_NET_BTN_NR, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

	//ipv6
	{"ipv6",            WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 2,     0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

	{"linklocal",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 40,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
	{"ipv6_address0",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 40,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
	{"ipv6_address1",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 40,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
	{"ipv6_address2",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 40,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
	{"ipv6_address3",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 40,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
	{"ipv6_prefix0",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 128,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
	{"ipv6_prefix1",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 128,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
	{"ipv6_prefix2",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 128,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
	{"ipv6_prefix3",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 128,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
	{"ipv6_gateway",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 40,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
	{"ipv6_dns1",     		WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 40,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
	{"ipv6_dns2",     		WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 40,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

#endif
  {"maxtx",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 8192,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"ddns",            WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,0, 1,     0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

  {NULL,}
};

gint _websvr_set_net_ipsetup_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet) {
  WEBSVR_NET_IPSETUP ipsetup;
	//NF_NETIF_GET_INFO ret_net_info;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_NET_IPSETUP, sizeof(WEBSVR_NET_IPSETUP) ) != WEBSVR_ERR_RET_SUCCESS ) {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&ipsetup, 0, sizeof(WEBSVR_NET_IPSETUP));
	//memset(&ret_net_info, 0x00, sizeof(ret_net_info));
	nf_netif_get_info(&ret_net_info);

#ifndef WEB_FEAT_DISABLE_IPSETUP
//ipv4
  ipsetup.dhcp = websvr_get_int(field, "dhcp");
  snprintf(ipsetup.ipaddress,    sizeof(ipsetup.ipaddress),   websvr_get_str(field, "ipaddress"));
  snprintf(ipsetup.subnetmask,   sizeof(ipsetup.subnetmask),  websvr_get_str(field, "subnetmask"));
  snprintf(ipsetup.gateway,      sizeof(ipsetup.gateway),     websvr_get_str(field, "gateway"));
  snprintf(ipsetup.ddns1server,  sizeof(ipsetup.ddns1server), websvr_get_str(field, "ddns1server"));
  snprintf(ipsetup.ddns2server,  sizeof(ipsetup.ddns2server), websvr_get_str(field, "ddns2server"));
  ipsetup.rtspport = websvr_get_int(field, "rtspport");
  ipsetup.netserviceport = websvr_get_int(field, "netserviceport");
  ipsetup.btn = websvr_get_int(field, "btn");

	//ipv6
	ipsetup.ipv6 = websvr_get_int(field, "ipv6");
	snprintf(ipsetup.linklocal,    sizeof(ipsetup.linklocal),   websvr_get_str(field, "linklocal"));
	snprintf(ipsetup.ipv6_address[0],  sizeof(ipsetup.ipv6_address[0]), websvr_get_str(field, "ipv6_address0"));
	snprintf(ipsetup.ipv6_address[1],  sizeof(ipsetup.ipv6_address[1]), websvr_get_str(field, "ipv6_address1"));
	snprintf(ipsetup.ipv6_address[2],  sizeof(ipsetup.ipv6_address[2]), websvr_get_str(field, "ipv6_address2"));
	snprintf(ipsetup.ipv6_address[3],  sizeof(ipsetup.ipv6_address[3]), websvr_get_str(field, "ipv6_address3"));
	ipsetup.ipv6_prefix[0] = websvr_get_int(field, "ipv6_prefix0"));
	ipsetup.ipv6_prefix[1] = websvr_get_int(field, "ipv6_prefix1"));
	ipsetup.ipv6_prefix[2] = websvr_get_int(field, "ipv6_prefix2"));
	ipsetup.ipv6_prefix[3] = websvr_get_int(field, "ipv6_prefix3"));
	snprintf(ipsetup.ipv6_gateway,      sizeof(ipsetup.ipv6_gateway),     websvr_get_str(field, "ipv6_gateway"));
	snprintf(ipsetup.ipv6_dns[0],  			 sizeof(ipsetup.ipv6_dns[0]), 				websvr_get_str(field, "ipv6_dns1"));
	snprintf(ipsetup.ipv6_dns[1],  			 sizeof(ipsetup.ipv6_dns[1]), 				websvr_get_str(field, "ipv6_dns2"));
#endif
  ipsetup.maxtx = websvr_get_int(field, "maxtx");
  ipsetup.ddns = websvr_get_int(field, "ddns");

  memcpy(packet->data, &ipsetup, sizeof(WEBSVR_NET_IPSETUP));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_net_ipsetup_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet) {
  WEBSVR_NET_IPSETUP ipsetup;

  if (packet->data == NULL)
  {
      websvr_err_handler("%s input data error", __FUNCTION__);
      return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&ipsetup, 0, sizeof(WEBSVR_NET_IPSETUP) );
  memcpy(&ipsetup, packet->data, sizeof(WEBSVR_NET_IPSETUP) );

	//ipv4
  websvr_print_field("dhcp", -1, "%d", ipsetup.dhcp);
  websvr_print_field("ipaddress", -1, "%s", ipsetup.ipaddress);
  websvr_print_field("subnetmask", -1, "%s", ipsetup.subnetmask);
  websvr_print_field("gateway", -1, "%s", ipsetup.gateway);
  websvr_print_field("ddns1server", -1, "%s", ipsetup.ddns1server);
  websvr_print_field("ddns2server", -1, "%s", ipsetup.ddns2server);
  websvr_print_field("rtspport", -1, "%d", ipsetup.rtspport);
  websvr_print_field("netserviceport", -1, "%d", ipsetup.netserviceport);
  websvr_print_field("maxtx", -1, "%d", ipsetup.maxtx);
  websvr_print_field("ddns", -1, "%d", ipsetup.ddns);

	//ipv6
	websvr_print_field("ipv6", -1, "%d", ipsetup.ipv6);
	websvr_print_field("linklocal", -1, "%s", ipsetup.linklocal);
	websvr_print_field("ipv6_address0", -1, "%s", ipsetup.ipv6_address[0]);
	websvr_print_field("ipv6_address1", -1, "%s", ipsetup.ipv6_address[1]);
	websvr_print_field("ipv6_address2", -1, "%s", ipsetup.ipv6_address[2]);
	websvr_print_field("ipv6_address3", -1, "%s", ipsetup.ipv6_address[3]);
	websvr_print_field("ipv6_prefix0", -1, "%d", ipsetup.ipv6_prefix[0]);
	websvr_print_field("ipv6_prefix1", -1, "%d", ipsetup.ipv6_prefix[1]);
	websvr_print_field("ipv6_prefix2", -1, "%d", ipsetup.ipv6_prefix[2]);
	websvr_print_field("ipv6_prefix3", -1, "%d", ipsetup.ipv6_prefix[3]);
	websvr_print_field("ipv6_gateway", -1, "%s", ipsetup.ipv6_gateway);
	websvr_print_field("ipv6_dns1", -1, "%s", ipsetup.ipv6_dns[0]);
	websvr_print_field("ipv6_dns2", -1, "%s", ipsetup.ipv6_dns[1]);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_net_ipsetup_proc = {
  .field = websvr_set_net_ipsetup,
  .func_make = _websvr_set_net_ipsetup_make_proc,
  .func_output = _websvr_set_net_ipsetup_output_proc,
  .func_send = NULL,
  .func_receive = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_net_ipsetup[] =
{
    {NULL,}
};

gint _websvr_get_net_ipsetup_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_NET_IPSETUP, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_net_ipsetup_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_NET_IPSETUP ipsetup;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&ipsetup, 0, sizeof(WEBSVR_NET_IPSETUP) );
    memcpy(&ipsetup, packet->data, sizeof(WEBSVR_NET_IPSETUP) );

    websvr_print_field("dhcp", -1, "%d", ipsetup.dhcp);
    websvr_print_field("ipaddress", -1, "%s", ipsetup.ipaddress);
    websvr_print_field("subnetmask", -1, "%s", ipsetup.subnetmask);
    websvr_print_field("gateway", -1, "%s", ipsetup.gateway);
    websvr_print_field("ddns1server", -1, "%s", ipsetup.ddns1server);
    websvr_print_field("ddns2server", -1, "%s", ipsetup.ddns2server);
    websvr_print_field("rtspport", -1, "%d", ipsetup.rtspport);
    websvr_print_field("netserviceport", -1, "%d", ipsetup.netserviceport);
    websvr_print_field("maxtx", -1, "%d", ipsetup.maxtx);
    websvr_print_field("ddns", -1, "%d", ipsetup.ddns);

		//ipv6
		websvr_print_field("ipv6", -1, "%d", ipsetup.ipv6);
		websvr_print_field("linklocal", -1, "%s", ipsetup.linklocal);
		websvr_print_field("ipv6_address0", -1, "%s", ipsetup.ipv6_address[0]);
		websvr_print_field("ipv6_address1", -1, "%s", ipsetup.ipv6_address[1]);
		websvr_print_field("ipv6_address2", -1, "%s", ipsetup.ipv6_address[2]);
		websvr_print_field("ipv6_address3", -1, "%s", ipsetup.ipv6_address[3]);
		websvr_print_field("ipv6_prefix0", -1, "%d", ipsetup.ipv6_prefix[0]);
		websvr_print_field("ipv6_prefix1", -1, "%d", ipsetup.ipv6_prefix[1]);
		websvr_print_field("ipv6_prefix2", -1, "%d", ipsetup.ipv6_prefix[2]);
		websvr_print_field("ipv6_prefix3", -1, "%d", ipsetup.ipv6_prefix[3]);
		websvr_print_field("ipv6_gateway", -1, "%s", ipsetup.ipv6_gateway);
		websvr_print_field("ipv6_dns1", -1, "%s", ipsetup.ipv6_dns[0]);
		websvr_print_field("ipv6_dns2", -1, "%s", ipsetup.ipv6_dns[1]);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_net_ipsetup_proc = {
    .field = websvr_get_net_ipsetup,
    .func_make = _websvr_get_net_ipsetup_make_proc,
    .func_output =   _websvr_get_net_ipsetup_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

WEBSVR_FIELD websvr_set_net_button[] = {
  {"btn", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 5, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {NULL,}
};

gint _websvr_set_net_button_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet) {
  WEBSVR_NET_BTN btn;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_NET_BUTTON_CMD, sizeof(WEBSVR_NET_BTN) ) != WEBSVR_ERR_RET_SUCCESS ) {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&btn, 0, sizeof(WEBSVR_NET_BTN));

  btn.btn = websvr_get_int(field, "btn");
  memcpy(packet->data, &btn, sizeof(WEBSVR_NET_BTN));
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_net_button_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet) {
  WEBSVR_NET_BTN btn;

  if (packet->data == NULL)
  {
      websvr_err_handler("%s input data error", __FUNCTION__);
      return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&btn, 0, sizeof(WEBSVR_NET_BTN) );
  memcpy(&btn, packet->data, sizeof(WEBSVR_NET_BTN) );

  websvr_print_field("btn", -1, "%d", btn.btn);
  websvr_print_field("ret", -1, "%d", btn.ret);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_net_button_proc = {
  .field = websvr_set_net_button,
  .func_make = _websvr_set_net_button_make_proc,
  .func_output = _websvr_set_net_button_output_proc,
  .func_send = NULL,
  .func_receive = NULL,
};
/*-----------------------------------------------------------------------------
 *  NET -> EMAIL TEST
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_net_email_test[] =
{
    {"server1",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"port1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 1, 65535, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"security1",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"user1",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"password1",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"testmailto1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,   0, 256, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#ifdef WEB_FEAT_USE_EMAIL_SERVER
    {"server2",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"port2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 1, 65535, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"security2",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"user2",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"password2",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"testmailto2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,   0, 256, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#endif
    {"num",         WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_net_email_test_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_NET_EMAIL email;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_NET_EMAIL_TEST, sizeof(WEBSVR_NET_EMAIL) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&email, 0, sizeof(WEBSVR_NET_EMAIL));

    int num;
    num = websvr_get_int(field, "num");
    if(num == 0){
      snprintf(email.server1, sizeof(email.server1), websvr_get_str(field, "server1"));
      email.port1 = websvr_get_int(field, "port1");
      email.security1 = websvr_get_int(field, "security1");
      email.num = websvr_get_int(field, "num");
      snprintf(email.user1, sizeof(email.user1), websvr_get_str(field, "user1"));
      snprintf(email.password1, sizeof(email.password1), websvr_get_str(field, "password1"));
      snprintf(email.testmailto1,sizeof(email.testmailto1), websvr_get_str(field, "testmailto1"));
    } else {
      snprintf(email.server2, sizeof(email.server2), websvr_get_str(field, "server2"));
      email.port2 = websvr_get_int(field, "port2");
      email.security2 = websvr_get_int(field, "security2");
      email.num = websvr_get_int(field, "num");
      snprintf(email.user2, sizeof(email.user2), websvr_get_str(field, "user2"));
      snprintf(email.password2, sizeof(email.password2), websvr_get_str(field, "password2"));
      snprintf(email.testmailto2,sizeof(email.testmailto2), websvr_get_str(field, "testmailto2"));
    }

    memcpy(packet->data, &email, sizeof(WEBSVR_NET_EMAIL));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_net_email_test_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    gboolean test_message;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    test_message = 0;
    memcpy(&test_message, packet->data, sizeof(test_message) );

    websvr_print_field("test_message", -1, "%d", test_message);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_net_email_test_proc = {
    .field          = websvr_set_net_email_test,
    .func_make      = _websvr_set_net_email_test_make_proc,
    .func_output    = _websvr_set_net_email_test_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

/*-----------------------------------------------------------------------------
 *  NET -> EMAIL
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////
#ifdef WEB_FEAT_USE_EMAIL_SERVER
WEBSVR_FIELD websvr_set_net_email[] =
{
    {"server1",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"port1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"security1",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"user1",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"password1",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"testmailto1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 256, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"server2",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"port2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"security2",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"user2",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"password2",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"testmailto2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 256, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"individual1",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"individual2",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {NULL,}
};
#else
WEBSVR_FIELD websvr_set_net_email[] =
{
    {"server1",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"port1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"security1",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"user1",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"password1",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"testmailto1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 256, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};
#endif

gint _websvr_set_net_email_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_NET_EMAIL email;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_NET_EMAIL, sizeof(WEBSVR_NET_EMAIL) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&email, 0, sizeof(WEBSVR_NET_EMAIL));

    snprintf(email.server1, sizeof(email.server1), websvr_get_str(field, "server1"));
    email.port1 = websvr_get_int(field, "port1");
    email.security1 = websvr_get_int(field, "security1");
    snprintf(email.user1, sizeof(email.user1), websvr_get_str(field, "user1"));
    snprintf(email.password1, sizeof(email.password1), websvr_get_str(field, "password1"));
    //snprintf(email.from,sizeof(email.from), websvr_get_str(field, "from1"));
    snprintf(email.testmailto1,sizeof(email.testmailto1), websvr_get_str(field, "testmailto1"));


#ifdef WEB_FEAT_USE_EMAIL_SERVER
    snprintf(email.server2, sizeof(email.server2), websvr_get_str(field, "server2"));
    email.port2 = websvr_get_int(field, "port2");
    email.security2 = websvr_get_int(field, "security2");
    snprintf(email.user2, sizeof(email.user2), websvr_get_str(field, "user2"));
    snprintf(email.password2, sizeof(email.password2), websvr_get_str(field, "password2"));
    //snprintf(email.fro2,sizeof(email.fro2), websvr_get_str(field, "from2"));
    snprintf(email.testmailto2,sizeof(email.testmailto2), websvr_get_str(field, "testmailto2"));
    email.individual_email1 = websvr_get_int(field, "individual1");
    email.individual_email2 = websvr_get_int(field, "individual2");

#endif

    memcpy(packet->data, &email, sizeof(WEBSVR_NET_EMAIL));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_net_email_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_NET_EMAIL email;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&email, 0, sizeof(WEBSVR_NET_EMAIL) );
    memcpy(&email, packet->data, sizeof(WEBSVR_NET_EMAIL) );

    websvr_print_field("server1", -1, "%s", email.server1);
    websvr_print_field("port1", -1, "%d", email.port1);

    websvr_print_field("security1", -1, "%d", email.security1);
    websvr_print_field("user1", -1, "%s", email.user1);
    websvr_print_field("password1", -1, "%s", email.password1);
    //websvr_print_field("from", -1, "%s", email.from);
    websvr_print_field("testmailto1", -1, "%s", email.testmailto1);
    //websvr_print_field("defaultsever", -1, "%d", email.defaultsever);

#ifdef WEB_FEAT_USE_EMAIL_SERVER
    websvr_print_field("server2", -1, "%s", email.server2);
    websvr_print_field("port2", -1, "%d", email.port2);

    websvr_print_field("security2", -1, "%d", email.security2);
    websvr_print_field("user2", -1, "%s", email.user2);
    websvr_print_field("password2", -1, "%s", email.password2);
    //websvr_print_field("from", -1, "%s", email.from);
    websvr_print_field("testmailto2", -1, "%s", email.testmailto2);

    websvr_print_field("individual1", -1, "%d", email.individual_email1);
    websvr_print_field("individual2", -1, "%d", email.individual_email2);

    //websvr_print_field("defaultsever", -1, "%d", email.defaultsever);
#endif

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_net_email_proc = {
    .field          = websvr_set_net_email,
    .func_make      = _websvr_set_net_email_make_proc,
    .func_output    = _websvr_set_net_email_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_net_email[] =
{
    {NULL,}
};

gint _websvr_get_net_email_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_NET_EMAIL, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_net_email_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_NET_EMAIL email;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&email, 0, sizeof(WEBSVR_NET_EMAIL) );
    memcpy(&email, packet->data, sizeof(WEBSVR_NET_EMAIL) );

    websvr_print_field("server1", -1, "%s", email.server1);
    websvr_print_field("port1", -1, "%d", email.port1);
    websvr_print_field("security1", -1, "%d", email.security1);
    websvr_print_field("user1", -1, "%s", email.user1);
    websvr_print_field("password1", -1, "%s", email.password1);
    //websvr_print_field("from", -1, "%s", email.from);
    websvr_print_field("testmailto1", -1, "%s", email.testmailto1);
    //websvr_print_field("defaultsever", -1, "%d", email.defaultsever);

#ifdef WEB_FEAT_USE_EMAIL_SERVER
    websvr_print_field("server2", -1, "%s", email.server2);
    websvr_print_field("port2", -1, "%d", email.port2);
    websvr_print_field("security2", -1, "%d", email.security2);
    websvr_print_field("user2", -1, "%s", email.user2);
    websvr_print_field("password2", -1, "%s", email.password2);
    //websvr_print_field("from", -1, "%s", email.from);
    websvr_print_field("testmailto2", -1, "%s", email.testmailto2);
    websvr_print_field("individual1", -1, "%d", email.individual_email1);
    websvr_print_field("individual2", -1, "%d", email.individual_email2);
#endif

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_net_email_proc = {
    .field          = websvr_get_net_email,
    .func_make      = _websvr_get_net_email_make_proc,
    .func_output    = _websvr_get_net_email_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

/*-----------------------------------------------------------------------------
 *  NET -> DDNS
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_net_ddns[] =
{
    {"ddnson",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ddnsserver",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"hostname",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"username",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"passwd",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"key",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"update",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 9999, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"s1_p2pEnable", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {NULL,}
};

gint _websvr_set_net_ddns_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_NET_DDNS ddns;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_NET_DDNS, sizeof(WEBSVR_NET_DDNS) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&ddns, 0, sizeof(WEBSVR_NET_DDNS));

    ddns.ddnson = websvr_get_int(field, "ddnson");
    snprintf(ddns.ddnsserver, sizeof(ddns.ddnsserver), websvr_get_str(field, "ddnsserver"));
    snprintf(ddns.hostname, sizeof(ddns.hostname), websvr_get_str(field, "hostname"));
    snprintf(ddns.username, sizeof(ddns.username), websvr_get_str(field, "username"));
    snprintf(ddns.passwd, sizeof(ddns.passwd), websvr_get_str(field, "passwd"));
    snprintf(ddns.email, sizeof(ddns.email), websvr_get_str(field, "email"));
    snprintf(ddns.key, sizeof(ddns.key), websvr_get_str(field, "key"));
    ddns.update = websvr_get_int(field, "update");

    ddns.s1_p2pEnable = websvr_get_int(field, "s1_p2pEnable");

    memcpy(packet->data, &ddns, sizeof(WEBSVR_NET_DDNS));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_net_ddns_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_NET_DDNS ddns;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&ddns, 0, sizeof(WEBSVR_NET_DDNS) );
    memcpy(&ddns, packet->data, sizeof(WEBSVR_NET_DDNS) );

    websvr_print_field("ddnson", -1, "%d", ddns.ddnson);
    websvr_print_field("ddnsserver", -1, "%s", ddns.ddnsserver);
    websvr_print_field("hostname", -1, "%s", ddns.hostname);
    websvr_print_field("username", -1, "%s", ddns.username);
    websvr_print_field("passwd", -1, "%s", ddns.passwd);
    websvr_print_field("email", -1, "%s", ddns.email);
    websvr_print_field("key", -1, "%d", ddns.key);
    websvr_print_field("s1_p2pEnable", -1, "%d", ddns.s1_p2pEnable);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_net_ddns_proc = {
    .field          = websvr_set_net_ddns,
    .func_make      = _websvr_set_net_ddns_make_proc,
    .func_output    = _websvr_set_net_ddns_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_net_ddns[] =
{
    {NULL,}
};

gint _websvr_get_net_ddns_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_NET_DDNS, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_net_ddns_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_NET_DDNS ddns;
    int i;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&ddns, 0, sizeof(WEBSVR_NET_DDNS) );
    memcpy(&ddns, packet->data, sizeof(WEBSVR_NET_DDNS) );

    websvr_print_field("ddnson", -1, "%d", ddns.ddnson);
    websvr_print_field("ddnsserver", -1, "%s", ddns.ddnsserver);
    websvr_print_field("hostname", -1, "%s", ddns.hostname);
    websvr_print_field("username", -1, "%s", ddns.username);
    websvr_print_field("passwd", -1, "%s", ddns.passwd);
    websvr_print_field("email", -1, "%s", ddns.email);
    websvr_print_field("key", -1, "%d", ddns.key);

    websvr_print_field("cfg_count", -1, "%d", ddns.ddns_cfg_cnt);
    for (i = 0; i < ddns.ddns_cfg_cnt; i += 1) {
      websvr_print_field("cfg_%d_server", i, "%s", ddns.ddns_cfg[i].server);
      websvr_print_field("cfg_%d_on_id", i, "%d", ddns.ddns_cfg[i].on_id);
      websvr_print_field("cfg_%d_on_pwd", i, "%d",ddns.ddns_cfg[i].on_pwd);
      websvr_print_field("cfg_%d_on_nvrname", i, "%d", ddns.ddns_cfg[i].on_nvr);
      websvr_print_field("cfg_%d_on_mac", i, "%d", ddns.ddns_cfg[i].on_mac);
    }
    websvr_print_field("s1_p2pEnable", -1, "%d", ddns.s1_p2pEnable);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_net_ddns_proc = {
    .field          = websvr_get_net_ddns,
    .func_make      = _websvr_get_net_ddns_make_proc,
    .func_output    = _websvr_get_net_ddns_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_net_ddns_status[] =
{
    {NULL,}
};

gint _websvr_set_net_ddns_status_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_SET_NET_DDNS_STATUS, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_net_ddns_status_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    gboolean ddns_status;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&ddns_status, 0, sizeof(ddns_status) );
    memcpy(&ddns_status, packet->data, sizeof(ddns_status) );

    websvr_print_field("status_message", -1, "%d", ddns_status);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_net_ddns_status_proc = {
    .field          = websvr_set_net_ddns_status,
    .func_make      = _websvr_set_net_ddns_status_make_proc,
    .func_output    = _websvr_set_net_ddns_status_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_net_security[] =
{
    {"srtspon",         WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"srtsp_method",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"srtsp_level",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"httpson",         WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"webport_2nd",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"httpauth_method", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {"filter_enable",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_opmode",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_rcnt",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 8, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {"filter_type0",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_addr0",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_type1",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_addr1",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_type2",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_addr2",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_type3",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_addr3",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_type4",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_addr4",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_type5",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_addr5",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_type6",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_addr6",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_type7",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"filter_addr7",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {NULL,}
};

gint _websvr_set_net_security_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_NET_SECURITY security;
  int i;
  char buff[16];

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_NET_SECURITY, sizeof(WEBSVR_NET_SECURITY) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&security, 0, sizeof(WEBSVR_NET_SECURITY));

  security.srtspon = websvr_get_int(field, "srtspon");
  //snprintf(security.srtsp_method, sizeof(security.srtsp_method), websvr_get_str(field, "srtsp_method"));
  security.srtsp_level = websvr_get_int(field, "srtsp_level");
  security.httpson = websvr_get_int(field, "httpson");
  security.webport_2nd = websvr_get_int(field, "webport_2nd");
  security.httpauth_method = websvr_get_int(field, "httpauth_method");

  security.filter_enable = websvr_get_int(field, "filter_enable");
  security.filter_opmode = websvr_get_int(field, "filter_opmode");
  security.filter_rcnt = websvr_get_int(field, "filter_rcnt");

  for (i = 0 ; i < security.filter_rcnt; i += 1) {
    memset(buff, 0x00, sizeof(buff));
    snprintf(buff, sizeof(buff), "filter_type%d", i);
    security.filter_list[i].type = websvr_get_int(field, buff);

    memset(buff, 0x00, sizeof(buff));
    snprintf(buff, sizeof(buff), "filter_addr%d", i);
    snprintf(security.filter_list[i].addr, sizeof(security.filter_list[i].addr), websvr_get_str(field, buff));
  }

  memcpy(packet->data, &security, sizeof(WEBSVR_NET_SECURITY));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_net_security_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_NET_SECURITY security;
  int i;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&security, packet->data, sizeof(WEBSVR_NET_SECURITY) );

  websvr_print_field("srtspon", -1, "%d", security.srtspon);
  //websvr_print_field("srtsp_method", -1, "%s", security.srtsp_method);
  websvr_print_field("srtsp_level", -1, "%d", security.srtsp_level);
  websvr_print_field("httpson", -1, "%d", security.httpson);
  websvr_print_field("webport_2nd", -1, "%d", security.webport_2nd);
  websvr_print_field("httpauth_method", -1, "%d", security.httpauth_method);

  websvr_print_field("filter_enable", -1, "%d", security.filter_enable);
  websvr_print_field("filter_opmode", -1, "%d", security.filter_opmode);
  websvr_print_field("filter_rcnt", -1, "%d", security.filter_rcnt);

  for (i = 0 ; i < security.filter_rcnt; i += 1) {
    websvr_print_field("filter_type%d", i, "%d", security.filter_list[i].type);
    websvr_print_field("filter_addr%d", i, "%s", security.filter_list[i].addr);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_net_security_proc = {
    .field          = websvr_set_net_security,
    .func_make      = _websvr_set_net_security_make_proc,
    .func_output    = _websvr_set_net_security_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_net_security[] =
{
    {NULL,}
};

gint _websvr_get_net_security_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_NET_SECURITY, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_net_security_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_NET_SECURITY security;
  int i;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&security, packet->data, sizeof(WEBSVR_NET_SECURITY) );

  websvr_print_field("srtspon", -1, "%d", security.srtspon);
  websvr_print_field("srtsp_method", -1, "%s", security.srtsp_method);
  websvr_print_field("srtsp_level", -1, "%d", security.srtsp_level);
  websvr_print_field("httpson", -1, "%d", security.httpson);
  websvr_print_field("webport_2nd", -1, "%d", security.webport_2nd);
  websvr_print_field("httpauth_method", -1, "%d", security.httpauth_method);

  websvr_print_field("filter_enable", -1, "%d", security.filter_enable);
  websvr_print_field("filter_opmode", -1, "%d", security.filter_opmode);
  websvr_print_field("filter_rcnt", -1, "%d", security.filter_rcnt);

  for (i = 0 ; i < security.filter_rcnt; i += 1) {
    websvr_print_field("filter_type%d", i, "%d", security.filter_list[i].type);
    websvr_print_field("filter_addr%d", i, "%s", security.filter_list[i].addr);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_net_security_proc = {
    .field          = websvr_get_net_security,
    .func_make      = _websvr_get_net_security_make_proc,
    .func_output    = _websvr_get_net_security_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};
