#include "webra_host.h"
#include "webra_host_api.h"

#include "webra_host_scm.h"
#include "nf_network.h"
#include "nf_util_netif.h"
#include <netinet/in.h>
#include "scm.h"

#define MAX_IPV6_ADDRESS 4
#define MAX_PREFIX 4
#define MAX_IPV6_DNS_CNT 2

typedef enum _WEBRA_IPSETUP_BTN_TYPE_E {
  WEBRA_WEB_AUTO_PORT = 0,
  WEBRA_RTSP_AUTO_PORT,
  WEBRA_WEB_REMOVE_PORT,
  WEBRA_RTSP_REMOVE_PORT,
  WEBRA_CHECK_PORT,
  WEBRA_RTSP_RENEW_IP
} WEBRA_IPSETUP_BTN_TYPE;

  WEBRA_HOST_RETURN_CODE
webra_api_network_ipsetup_auto_port_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  gint type = webra_param_int("type");
  guint rtspport = webra_param_uint("rtsp_port");
  guint webport = webra_param_uint("web_port");
  gboolean is_conflict = upnp_is_conflict();

  if(type == WEBRA_RTSP_AUTO_PORT){
    scm_register_rtsp_port(rtspport, IRET_SCM_REG_RTSP);
  } else if(type == WEBRA_WEB_AUTO_PORT){
    scm_register_web_port(webport, IRET_SCM_REG_WEB);
  } else {
    ret = WEBRA_HOST_RETURN_INVALID_PARAM;
  }

  webra_return_boolean("is_conflict", is_conflict);

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_network_ipsetup_confirm_conflict_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  NF_UPNP_INFO upnp_ret;
  nf_upnp_reset_conflict();
  //webra_api_network_ipsetup_crash_port_check_func();

  gboolean is_conflict = upnp_is_conflict();
  upnp_ret = nf_upnp_get_status();

  webra_return_int("upnp_status",upnp_ret);
  webra_return_boolean("is_conflict", is_conflict);
}

  WEBRA_HOST_RETURN_CODE
webra_api_network_ipsetup_remove_port_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  gint type = webra_param_int("type");
  guint rtspport = webra_param_uint("rtsp_port");
  guint webport = webra_param_uint("web_port");

  if(type == WEBRA_RTSP_REMOVE_PORT){
    scm_remove_rtsp_port(rtspport, IRET_SCM_RMV_RTSP);
  } else if(type == WEBRA_WEB_REMOVE_PORT){
    scm_remove_web_port(webport, IRET_SCM_RMV_WEB);
  } else {
    ret = WEBRA_HOST_RETURN_INVALID_PARAM;
  }

  return ret;
}


// typedef enum _NF_UPNP_INFO{
//  UPNP_INIT = 0,
//  UPNP_GOOD,
//  UPNP_FORCE,
//  UPNP_ERR_NET,
//  UPNP_ERR_IGD,
//  UPNP_ERR_UPDATE,
//  UPNP_STOP,
//  UPNP_MAX
// } NF_UPNP_INFO;

  WEBRA_HOST_RETURN_CODE
webra_api_network_ipsetup_crash_port_check_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  NF_UPNP_INFO upnp_ret;
  gboolean is_conflict = upnp_is_conflict();
  upnp_ret = nf_upnp_get_status();

  webra_return_int("upnp_status",upnp_ret);
  webra_return_boolean("is_conflict", is_conflict);

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_network_ipsetup_renew_ip_func()
{

  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  scm_apply_netinfo_by_db(IRET_SCM_DHCP_RENEW);

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_network_ipsetup_update_ip_func()
{

  gint ret = WEBRA_HOST_RETURN_SUCCESS;


  if(webra_host_api_setup_save_check() == NF_DVR_STATUS_LIVE){
    scm_apply_netinfo_by_db(IRET_SCM_APPLY_NETINFO);
  } else {
    if(webra_host_api_setup_save_check() == NF_DVR_STATUS_SETUP){
      ret = WEBRA_HOST_RETURN_DVR_IN_SETUP;
    } else {
      ret = WEBRA_HOST_RETURN_DVR_IN_ARCH;
    }
  }

  return ret;
}


WEBRA_HOST_RETURN_CODE webra_api_server_network_get_ipsetup_func() {
	struct sockaddr_in  addr;
	NF_NETIF_GET_INFO net_info;

  gint i=0;

	memset(&net_info, 0x00, sizeof(NF_NETIF_GET_INFO));
	nf_netif_get_info(&net_info);

	addr.sin_addr.s_addr = (unsigned long)net_info.ipaddr;
  addr.sin_addr.s_addr = htonl(addr.sin_addr.s_addr);
  webra_return_string("ipv4/ipaddr", inet_ntoa(addr.sin_addr));

  addr.sin_addr.s_addr = (unsigned long)net_info.netmask;
  addr.sin_addr.s_addr = htonl(addr.sin_addr.s_addr);
  webra_return_string("ipv4/subnet", inet_ntoa(addr.sin_addr));

  addr.sin_addr.s_addr = (unsigned long)net_info.gateway;
  addr.sin_addr.s_addr = htonl(addr.sin_addr.s_addr);
  webra_return_string("ipv4/gateway", inet_ntoa(addr.sin_addr));

  addr.sin_addr.s_addr = (unsigned long)net_info.dnsserver1;
  addr.sin_addr.s_addr = htonl(addr.sin_addr.s_addr);
  webra_return_string("ipv4/dns1", inet_ntoa(addr.sin_addr));

  addr.sin_addr.s_addr = (unsigned long)net_info.dnsserver2;
  addr.sin_addr.s_addr = htonl(addr.sin_addr.s_addr);
  webra_return_string("ipv4/dns2", inet_ntoa(addr.sin_addr));

  webra_return_string("ipv6/linklocal", net_info.ipv6_linklocal);
  webra_return_string("ipv6/gateway", net_info.ipv6_gateway);

  for(i=0; i<IPV6_DNS_MAX; i++) {
    webra_return_string("ipv6/dns%d", net_info.ipv6_dns[i], i);
  }
  for(i=0; i<IPV6_ADDR_MAX; i++) {
    webra_return_string("ipv6/addr%d", net_info.ipv6_addr[i], i);
  }

  for(i=0; i<IPV6_PREFIX_MAX; i++) {
    webra_return_uint("ipv6/prefix_length%d", net_info.ipv6_prefix[i], i);
  }

#if WEBRA_FEATURE_DUAL_LAN == TRUE
  webra_return_boolean("lan2/dhcpsvr", webra_db_get_boolean("net.eth2.dhcpsvr"));

  addr.sin_addr.s_addr = (unsigned long)webra_db_get_uint("net.eth2.ipaddr");
  addr.sin_addr.s_addr = htonl(addr.sin_addr.s_addr);
  webra_return_string("lan2/ipaddr", inet_ntoa(addr.sin_addr));

  addr.sin_addr.s_addr = (unsigned long)webra_db_get_uint("net.eth2.dhcp.pool_start");
  addr.sin_addr.s_addr = htonl(addr.sin_addr.s_addr);
  webra_return_string("lan2/pool_start", inet_ntoa(addr.sin_addr));

  addr.sin_addr.s_addr = (unsigned long)webra_db_get_uint("net.eth2.dhcp.pool_end");
  addr.sin_addr.s_addr = htonl(addr.sin_addr.s_addr);
  webra_return_string("lan2/pool_end", inet_ntoa(addr.sin_addr));
#endif

  return TRUE;
}

WEBRA_HOST_RETURN_CODE webra_api_server_network_set_ipv4_func() {
  gint tmp=0;

  nf_sysdb_lock(NF_SYSDB_CATE_NET);

  tmp = ipStringToUint(webra_param_string("ipaddr"));
  printf("ipaddr %d\n", tmp);
  nf_sysdb_set_uint("net.proto.ipaddr", tmp);

  tmp = ipStringToUint(webra_param_string("gateway"));
  printf("ipaddr %d\n", tmp);
  nf_sysdb_set_uint("net.proto.gateway", tmp);

  tmp = ipStringToUint(webra_param_string("subnet"));
  printf("ipaddr %d\n", tmp);
  nf_sysdb_set_uint("net.proto.subnet", tmp);

  tmp = ipStringToUint(webra_param_string("dns1"));
  printf("ipaddr %d\n", tmp);
  nf_sysdb_set_uint("net.proto.dns1", tmp);

  tmp = ipStringToUint(webra_param_string("dns2"));
  printf("ipaddr %d\n", tmp);
  nf_sysdb_set_uint("net.proto.dns2", tmp);

  nf_sysdb_unlock(NF_SYSDB_CATE_NET);

  return TRUE;
}

WEBRA_HOST_RETURN_CODE webra_api_server_network_set_ipv6_func() {

  g_message("%s %d", __FUNCTION__, __LINE__);

  gint i=0, tmp_prefix=0;
  gboolean ret = FALSE;

  char tmp_compressed_ipv6_address[128];
  char* orig_ipv6_address = NULL;

	nf_sysdb_lock(NF_SYSDB_CATE_NET);

  for(i=0; i<MAX_PREFIX; i++) {
    tmp_prefix = 0;
    tmp_prefix = webra_param_uint("prefix_length%d", i);

    if(tmp_prefix>128) {tmp_prefix=64;};
    if(tmp_prefix<=0) {tmp_prefix=64;};

    webra_db_set_uint("net.ipv6.prefix_length%d", tmp_prefix, i);
  }

  for(i=0; i<MAX_IPV6_ADDRESS; i++) {
    memset(tmp_compressed_ipv6_address, 0x00, sizeof(tmp_compressed_ipv6_address));
    orig_ipv6_address = webra_param_string("addr%d", i);
    g_message("addr%d: %s", i, orig_ipv6_address);

    if(orig_ipv6_address != NULL) {
      ret = nf_netif_compress_ipv6_addr(orig_ipv6_address, tmp_compressed_ipv6_address);

      if(ret == TRUE) {
        webra_db_set_string("net.ipv6.addr%d", tmp_compressed_ipv6_address, i);
        g_message("net.ipv6.addr%d => %s", i, tmp_compressed_ipv6_address);
      }

      orig_ipv6_address = NULL;
    }

  }
	memset(tmp_compressed_ipv6_address, 0x00, sizeof(tmp_compressed_ipv6_address));
  orig_ipv6_address = webra_param_string("dns1");

  if(orig_ipv6_address != NULL) {
    ret = nf_netif_compress_ipv6_addr(orig_ipv6_address, tmp_compressed_ipv6_address);

    if(ret == TRUE) {
      webra_db_set_string("net.ipv6.dns1", tmp_compressed_ipv6_address, i);
      g_message("net.ipv6.dns1 => %s", tmp_compressed_ipv6_address);
    }

    orig_ipv6_address = NULL;
  }

  memset(tmp_compressed_ipv6_address, 0x00, sizeof(tmp_compressed_ipv6_address));
  orig_ipv6_address = webra_param_string("dns2");

  if(orig_ipv6_address != NULL) {
    ret = nf_netif_compress_ipv6_addr(orig_ipv6_address, tmp_compressed_ipv6_address);

    if(ret == TRUE) {
      webra_db_set_string("net.ipv6.dns2", tmp_compressed_ipv6_address, i);
      g_message("net.ipv6.dns2 => %s", tmp_compressed_ipv6_address);
    }

    orig_ipv6_address = NULL;
  }


  memset(tmp_compressed_ipv6_address, 0x00, sizeof(tmp_compressed_ipv6_address));
  orig_ipv6_address = webra_param_string("gateway");

  if(orig_ipv6_address != NULL) {
    ret = nf_netif_compress_ipv6_addr(orig_ipv6_address, tmp_compressed_ipv6_address);

    if(ret == TRUE) {
      webra_db_set_string("net.ipv6.gateway", tmp_compressed_ipv6_address,i);
      g_message("net.ipv6.gateway => %s", tmp_compressed_ipv6_address);
    }

    orig_ipv6_address = NULL;
  }

  nf_sysdb_unlock(NF_SYSDB_CATE_NET);

  return TRUE;
}

WEBRA_HOST_RETURN_CODE webra_api_server_network_set_lan2_func() {
  gint tmp=0;

  nf_sysdb_lock(NF_SYSDB_CATE_NET);

  nf_sysdb_set_bool("net.eth2.dhcpsvr", webra_param_boolean("dhcpsvr"));

  tmp = ipStringToUint(webra_param_string("ipaddr"));
  nf_sysdb_set_uint("net.eth2.ipaddr", tmp);

  tmp = ipStringToUint(webra_param_string("pool_start"));
  nf_sysdb_set_uint("net.eth2.dhcp.pool_start", tmp);

  tmp = ipStringToUint(webra_param_string("pool_end"));
  nf_sysdb_set_uint("net.eth2.dhcp.pool_end", tmp);

  nf_sysdb_unlock(NF_SYSDB_CATE_NET);

  return TRUE;
}

WEBRA_HOST_RETURN_CODE webra_api_network_set_agr_policy_func() {
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  gboolean agr_policy = FALSE;

  agr_policy = webra_param_boolean("agr_policy");

  if(agr_policy) {
    webra_db_set_boolean("sys.info.agr_policy", agr_policy);
  } else {
    ret = WEBRA_HOST_RETURN_INVALID_PARAM;
  }

  return ret;
}