#include "webra_host.h"
#include "webra_host_api.h"

  WEBRA_HOST_RETURN_CODE
webra_api_device_sig_type_func()
{
  gint ret = TRUE;

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("analog_rec");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("ipcam_rec");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("vloss");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("net_status");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("net_rxtx");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_full");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_usage");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_overwr");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_smart");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("sensor");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("alarm");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("motion");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("pnd_event");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("net_wan_status");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("net_ddns_status");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_write_fail");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_exhaust");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_nodisk");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_smart_reqchk");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("sys_fan");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("sys_temperature");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("sys_poe_status");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("sys_poe_port");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("dvr_login_fail");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("net_login_fail");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("pnd_hub_status");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("ipcam_slist");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("net_s1_fw_up");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("analog_rec");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("ipcam_rec");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("vloss");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("net_status");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_full");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_usage");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("vloss");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("sensor");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("motion");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("alarm");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("pnd_event");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("net_wan_status");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("net_ddns_status");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_write_fail");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_exhaust");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_nodisk");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_smart");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_smart_reqchk");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("sys_fan");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("sys_temperature");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("sys_poe_status");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("sys_poe_port");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("dvr_login_fail");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("net_login_fail");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("disk_overwr");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("pnd_hub_status");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("ipcam_slist");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("net_rxtx");

  NF_NOTIFY_INFO *pnotify = NULL;
  pnotify = nf_notify_get("net_s1_fw_up");


  return ret;
}