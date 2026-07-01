#include <sys/errno.h>
#include "nf_common.h"
#include "nf_network.h"
#include "nf_ptz.h"
#include "nf_api_cam.h"
#include "nf_api_disk.h"
#include "nf_util_netif.h"
#include "nf_api_play.h"
#include "nf_ptz.h"
#include "nf_util_time.h"
#include "nfdal.h"
#include "var.h"
#include "nf_util_device.h"
#include "nf_sysman.h"

#include "nf_webra_setup_sys_app.h"
#include "nf_webra_setup_net_app.h"
#include "scm.h"
#include "iux_afx.h"
#include "nf_util_fw_single.h"
#if WEB_FEAT_USE_NETWORK_FW_UPGRADE == 1
#include "nf_util_fw_httpfs.h"
#endif

int make_dvr_addr(char *addr, int len);

//#define __DEBUG_WEB_SYS_

WEBRA_SYSTEM_PROC_LIST webra_system_proc_list[] = {
    {"meminfo", 7,      "/proc/meminfo", 13},
    {"stat", 4,         "/proc/stat", 10},
    {"vmstat", 6,       "/proc/vmstat", 12},
    {"uptime", 6,       "/proc/uptime", 12},

    {"net_dev", 7,      "/proc/net/dev", 13},
    {"net_link", 8,     "/proc/net/link", 14},
    {"net_netstat", 11, "/proc/net/netstat", 17},
    {"net_tcp", 7,      "/proc/net/tcp", 13},

    {"net_udp", 7,      "/proc/net/udp", 13},
    {"net_arp", 7,      "/proc/net/arp", 13},
    {NULL,}
};
const int webra_system_proc_list_cnt = sizeof(webra_system_proc_list) / sizeof(WEBRA_SYSTEM_PROC_LIST);

int webbase_packet_set_datetime_sync(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    char nettimeservsetup[64];
    WEBBASE_PACKET	   packet;
    guint packet_len;
    guint write_len;
    gchar buf[256];
#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(nettimeservsetup);

    memset( nettimeservsetup, 0, sizeof(nettimeservsetup) );
    memcpy( &packet, buff_rcv, packet_len );
    memcpy( nettimeservsetup, packet.data, sizeof(nettimeservsetup) );

    nf_sysdb_set_str("sys.date.timesvr", nettimeservsetup);

    snprintf(nettimeservsetup, sizeof(nettimeservsetup),"%s", nf_sysdb_get_str_nocopy("sys.date.timesvr"));

    memcpy( packet.data, nettimeservsetup, sizeof(nettimeservsetup) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_SYSTEM_DATETIME_SYNC, sizeof(nettimeservsetup)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }
    return WEBBASE_ERR_RET_SUCCESS;
}
int webbase_packet_set_datetime(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_SYS_DATETIME datetime;
    WEBBASE_PACKET	   packet;
    guint packet_len;
    guint write_len;
    gchar buf[256];
    guint  tzone, tformat;
    time_t target, triggered;

#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_DATETIME);
    memset(&datetime, 0x00, sizeof(WEBBASE_SYS_DATETIME));

    memcpy( &packet, buff_rcv, packet_len );
    memcpy( &datetime, packet.data, sizeof(WEBBASE_SYS_DATETIME) );

    tformat = nf_sysdb_get_uint("sys.date.timeform");
    tzone = nf_sysdb_get_uint("sys.date.tz_index");

    nf_sysdb_set_uint("sys.date.timeform", datetime.timeformat);
    nf_sysdb_set_uint("sys.date.dateform", datetime.dateformat);

    nf_sysdb_set_str ("sys.date.timesvr", datetime.nettimeservsetup);
    nf_sysdb_set_bool("sys.date.auto_sync", datetime.autotimesync);
    nf_sysdb_set_uint("sys.date.auto_interval_min", datetime.syncinterval);
    nf_sysdb_set_uint("sys.date.sync_time", datetime.synctime);

    nf_sysdb_set_uint("sys.date.tz_index", datetime.timezone);
    nf_sysdb_set_bool("sys.date.daylight", datetime.dst);

    printf("\n\n\n\n\n\n");
    printf("trg time : %d\n", datetime.curr_gmttime);
    printf("cmd time : %d\n", datetime.cmd_gmttime);
    printf("flag : %d\n", datetime.change_flag);
    printf("\n\n\n\n\n\n");

#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
    if (datetime.change_flag == TRUE) {
      target = (time_t) datetime.curr_gmttime;
      triggered = (time_t) datetime.cmd_gmttime;
      scm_change_time(target, triggered, IRET_SCM_CHANGE_SYSTEM_TIME);
    }
#endif // WEB_FEAT_USE_SCM_MSG_RECIVER

    memset(&datetime, 0x00, sizeof(WEBBASE_SYS_DATETIME));

    datetime.dateformat = nf_sysdb_get_uint("sys.date.dateform");
    datetime.timeformat= nf_sysdb_get_uint("sys.date.timeform");
    snprintf(datetime.nettimeservsetup,sizeof(datetime.nettimeservsetup),"%s", nf_sysdb_get_str_nocopy("sys.date.timesvr"));

    datetime.timezone= nf_sysdb_get_uint("sys.date.tz_index");
    datetime.dst= nf_sysdb_get_bool("sys.date.daylight");

    memcpy( packet.data, &datetime, sizeof(WEBBASE_SYS_DATETIME) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_SYSTEM_DATETIME, sizeof(WEBBASE_SYS_DATETIME)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    nf_zoneinfo_set(datetime.timezone, NULL);

    if (tzone != datetime.timezone)
    {
        nf_notify_fire_params("sysdb_tzone", 0, 0, 0, 0);
    }

    if (tformat != datetime.timeformat)
    {
        nf_notify_fire_params("sysdb_tformat", 0, 0, 0, 0);
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_datetime(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_SYS_DATETIME	datetime;
    WEBBASE_PACKET	   packet;
    guint packet_len;
    guint write_len;
    gchar buf[256];
    GTimeVal	ntv;
#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_DATETIME);
    memset(&datetime, 0x00, sizeof(WEBBASE_SYS_DATETIME));

    datetime.dateformat = nf_sysdb_get_uint("sys.date.dateform");
    datetime.timeformat= nf_sysdb_get_uint("sys.date.timeform");

    snprintf(datetime.nettimeservsetup,sizeof(datetime.nettimeservsetup),"%s", nf_sysdb_get_str_nocopy("sys.date.timesvr"));
    datetime.autotimesync = nf_sysdb_get_bool("sys.date.auto_sync");
    datetime.syncinterval = nf_sysdb_get_uint("sys.date.auto_interval_min");
    datetime.synctime = nf_sysdb_get_uint("sys.date.sync_time");

    datetime.timezone= nf_sysdb_get_uint("sys.date.tz_index");
    datetime.dst= nf_sysdb_get_bool("sys.date.daylight");

    g_get_current_time(&ntv);
    datetime.curr_gmttime = ntv.tv_sec;

    memcpy( packet.data, &datetime, sizeof(WEBBASE_SYS_DATETIME) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SYSTEM_DATETIME, sizeof(WEBBASE_SYS_DATETIME)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_change_time(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
    WEBBASE_SYS_CHANGE_TIME time;
    WEBBASE_PACKET packet;
    guint packet_len;
    time_t target, triggered;
    time_t rawtime; //result of time_t.
    struct tm* timeinfo; //tm structure.

#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_CHANGE_TIME);
    memset(&time, 0x00, sizeof(WEBBASE_SYS_CHANGE_TIME));
    memset(&rawtime, 0x00, sizeof(time_t));

    memcpy( &packet, buff_rcv, packet_len );
    memcpy( &time, packet.data, sizeof(WEBBASE_SYS_CHANGE_TIME) );

    printf("\n\n\n\n\n\n");
    printf("trg time : %d\n", time.curr_gmttime);
    printf("cmd time : %d\n", time.cmd_gmttime);
    printf("flag : %d\n", time.change_flag);
    printf("\n\n\n\n\n\n");

    timeinfo = localtime(&rawtime);
    timeinfo->tm_year = time.year - 1900;
    timeinfo->tm_mon = time.month - 1;
    timeinfo->tm_mday = time.day;
    timeinfo->tm_hour = 0;
    timeinfo->tm_min = 0;
    timeinfo->tm_sec = 0;

    rawtime = mktime(timeinfo);

    rawtime += (time.hour * 3600);
    rawtime += (time.minute * 60);
    rawtime += (time.second);

#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
    if (time.change_flag == TRUE) {
      //target = (time_t) time.curr_gmttime;
      //triggered = (time_t) time.cmd_gmttime;
      target = rawtime;
      triggered = rawtime;

      scm_change_time(target, triggered, IRET_SCM_CHANGE_SYSTEM_TIME);
    }
#endif // WEB_FEAT_USE_SCM_MSG_RECIVER

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_SYSTEM_DATETIME, sizeof(WEBBASE_SYS_CHANGE_TIME)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_datetime_tzinfo(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_SYS_DATETIME_TZINFO tzinfo;
    WEBBASE_PACKET     packet;
    guint packet_len;
    guint write_len;
    int j, k;
    NF_TZINFO_ACTIVEX   tzout;


#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_DATETIME_TZINFO);
    memset(&tzinfo, 0x00, sizeof(WEBBASE_SYS_DATETIME_TZINFO));
    memset(&tzout, 0x00, sizeof(NF_TZINFO_ACTIVEX));

    tzinfo.tz_idx =  nf_sysdb_get_uint("sys.date.tz_index");
    if( tzinfo.tz_idx >= nf_zoneinfo_get_count() ) {
        g_warning("%s  tz_idx overflow [%d]/[%d]", __FUNCTION__, tzinfo.tz_idx, nf_zoneinfo_get_count() );
        return WEBBASE_ERR_RET_INTERNAL;
    }


    strncpy( tzinfo.tz_name, nf_zoneinfo_get_string(tzinfo.tz_idx), sizeof(tzinfo.tz_name)-1 );
    //g_print("%s ===============\n",  tzinfo.tz_name );
    nf_zoneinfo_get_activex (tzinfo.tz_name, &tzout);

    for(k=0, j=2008;j<2038; ++j)
    {
retry:
        if( j > tzout.tz_arr[k].year )
        {
            ++k;
            if( k < tzout.tz_cnt ) goto retry;
            else break;
        }
        snprintf( tzinfo.tz_arr[tzinfo.tz_cnt++], 64, "%d,%s",j ,tzout.tz_arr[k].string );
    }

    memcpy( packet.data, &tzinfo, sizeof(WEBBASE_SYS_DATETIME_TZINFO) );
    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SYSTEM_DATETIME_TZINFO,
                sizeof(WEBBASE_SYS_DATETIME_TZINFO)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }
    return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_datetime_tzinfo_raw(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv)
{
#if 0
    WEBBASE_SYS_DATETIME_TZINFO_RAW tzinfo;
    WEBBASE_PACKET     packet;
    guint packet_len;
    guint write_len;
    int j, k;
    NF_TZINFO_ACTIVEX   tzout;


#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_DATETIME_TZINFO);
    memset(&tzinfo, 0x00, sizeof(WEBBASE_SYS_DATETIME_TZINFO));
    memset(&tzout, 0x00, sizeof(NF_TZINFO_ACTIVEX));

    tzinfo.tz_idx =  nf_sysdb_get_uint("sys.date.tz_index");
    if( tzinfo.tz_idx >= nf_zoneinfo_get_count() ) {
        g_warning("%s  tz_idx overflow [%d]/[%d]", __FUNCTION__, tzinfo.tz_idx, nf_zoneinfo_get_count() );
        return WEBBASE_ERR_RET_INTERNAL;
    }


    strncpy( tzinfo.tz_name, nf_zoneinfo_get_string(tzinfo.tz_idx), sizeof(tzinfo.tz_name)-1 );
    //g_print("%s ===============\n",  tzinfo.tz_name );
    nf_zoneinfo_get_activex (tzinfo.tz_name, &tzout);

    for(k=0, j=2008;j<2038; ++j)
    {
retry:
        if( j > tzout.tz_arr[k].year )
        {
            ++k;
            if( k < tzout.tz_cnt ) goto retry;
            else break;
        }
        //snprintf( tzinfo.tz_arr[tzinfo.tz_cnt++], 64, "%d,%s",j ,tzout.tz_arr[k].string );
        g_message("%d:%d:%d:%d\n", j, tzout.tz_arr[k].year, tzout.tz_arr[k].start_offset, tzout.tz_arr[k].end_offset);
    }

    memcpy( packet.data, &tzinfo, sizeof(WEBBASE_SYS_DATETIME_TZINFO) );
    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SYSTEM_DATETIME_TZINFO,
                sizeof(WEBBASE_SYS_DATETIME_TZINFO)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }
    return WEBBASE_ERR_RET_SUCCESS;
#endif
    return WEBBASE_ERR_RET_SUCCESS;
}

/*-----------------------------------------------------------------------------
 *  SYSTEM -> MANAGEMENT
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_system_button_cmd(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_SYS_BTN btn;
  WEBBASE_PACKET  packet;
  guint packet_len;

#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_BTN);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &btn, packet.data, sizeof(WEBBASE_SYS_BTN) );

  btn.ret = TRUE;
#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
  switch (btn.btn) {
  case WEBBASE_SYS_BTN_FACTORY_DEFAULT:
    scm_run_factory_default(IRET_FACTORY_DEFAULT_NOTIFY);
    break;
  default:
    btn.ret = FALSE;
    break;
  }
#endif // WEB_FEAT_USE_SCM_MSG_RECIVER

  memcpy( packet.data, &btn, sizeof(WEBBASE_SYS_BTN) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_SYSTEM_BUTTON_CMD, sizeof(WEBBASE_SYS_BTN)) != WEBBASE_ERR_RET_SUCCESS)
  {
      return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_manage_save_db(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    return WEBBASE_ERR_RET_SUCCESS;
}
int webbase_packet_set_manage_load_db(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    return WEBBASE_ERR_RET_SUCCESS;
}


int webbase_packet_set_manage(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_SYS_MANAGE	  manage;
    WEBBASE_PACKET	   packet;
    char buff[128];
    guint packet_len;
    guint write_len;
    guint usr_cnt, i;
    GTimeVal tvTemp;
#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_MANAGE);
    memset(&manage, 0x00, sizeof(WEBBASE_SYS_MANAGE));

    memcpy( &packet, buff_rcv, packet_len );
    memcpy( &manage, packet.data, sizeof(WEBBASE_SYS_MANAGE) );

    usr_cnt = nf_sysdb_get_uint("usr.UCNT");

    if (manage.passwd_enable != nf_sysdb_get_bool("sys.info.passwd_enable")) {
      memset(&tvTemp, 0, sizeof(GTimeVal));
      g_get_current_time(&tvTemp);

      for (i = 0; i < usr_cnt; i += 1) {
        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "usr.U%d.pw_last_changed", i);
        nf_sysdb_set_uint(buff, tvTemp.tv_sec);
      }
    }
    nf_sysdb_set_bool("sys.info.passwd_enable", manage.passwd_enable);

    if (manage.passwd_expired != nf_sysdb_get_bool("sys.info.passwd_expired")) {
      memset(&tvTemp, 0, sizeof(GTimeVal));
      g_get_current_time(&tvTemp);

      for (i = 0; i < usr_cnt; i += 1) {
        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "usr.U%d.pw_last_changed", i);
        nf_sysdb_set_uint(buff, tvTemp.tv_sec);
      }
    }
    nf_sysdb_set_bool("sys.info.passwd_changed_by_force", manage.passwd_renew);
    nf_sysdb_set_uint("sys.info.passwd_expired", manage.passwd_expired);
    nf_sysdb_set_bool("usr.auto_logout", manage.auto_logout);
    nf_sysdb_set_uint("usr.auto_logout_min", manage.duration);
    //nf_sysdb_set_uint("sys.info.poe_limit", manage.poe_limit);

    nf_sysdb_set_str("sys.info.sysid", manage.system_id);
    snprintf(manage.system_id, sizeof(manage.system_id),"%s", nf_sysdb_get_str_nocopy("sys.info.sysid"));

    memcpy( packet.data, &manage, sizeof(WEBBASE_SYS_MANAGE) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_SYSTEM_MANAGE, sizeof(WEBBASE_SYS_MANAGE)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;

}
int webbase_packet_get_manage(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_SYS_MANAGE  manage;
    WEBBASE_PACKET	    packet;
    NF_DISK_INFO        disk_info;
    NF_NETIF_GET_INFO   net_info;
    guint packet_len;
    guint write_len;
    guint ip[4];
    guint j;
    guint vstype;
    guint total_used_amount= 0;
    struct sockaddr_in ipaddr;

#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_MANAGE);
    memset(&manage, 0x00, sizeof(WEBBASE_SYS_MANAGE));

    manage.passwd_enable = nf_sysdb_get_bool("sys.info.passwd_enable");
    manage.passwd_expired = nf_sysdb_get_uint("sys.info.passwd_expired");
    manage.passwd_renew = nf_sysdb_get_bool("sys.info.passwd_changed_by_force");
    manage.auto_logout = nf_sysdb_get_bool("usr.auto_logout");
    manage.duration = nf_sysdb_get_uint("usr.auto_logout_min");
#if DVR_TYPE == DVR_TYPE_NVR
    manage.poe_limit = nf_sysdb_get_uint("sys.info.poe_limit");

#if defined(_IPX_1648P) || defined(_IPX_0824P) || defined(_IPX_1648P3) || defined(_IPX_0824P3) || defined(_IPX_0824M4) || defined(_IPX_0412M4)
    manage.poe_limit_hub = nf_sysdb_get_uint("sys.info.poe_hub_limit");
#endif // IPX PRO
#endif // DVR_TYPE

    manage.sig_type = DISPLAY_IS_PAL ? 1 : 0;
    snprintf(manage.system_id, sizeof(manage.system_id), "%s", g_strstrip(nf_sysdb_get_str_nocopy("sys.info.sysid")));

    manage.external_event = WEBRA_EXTERNAL_EVENT_VERSION;

#ifdef __DEBUG_WEB_SYS_
    g_message("%s manage.passwd_enable[%d]", __FUNCTION__, manage.passwd_enable);
    g_message("%s manage.passwd_expired[%d]", __FUNCTION__, manage.passwd_expired);
#endif
    memcpy( packet.data, &manage, sizeof(WEBBASE_SYS_MANAGE) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SYSTEM_MANAGE, sizeof(WEBBASE_SYS_MANAGE)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;

}

int webbase_packet_set_controldev(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_SYS_CONTROL	control;
    WEBBASE_PACKET	   packet;
    guint packet_len;
    guint write_len, tmp;
#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_CONTROL);

    memset( &control, 0, sizeof(WEBBASE_SYS_CONTROL) );
    memcpy( &packet, buff_rcv, packet_len );
    memcpy( &control, packet.data, sizeof(WEBBASE_SYS_CONTROL) );

#if defined(__SUPPORT_POS__)
    control.posenable = nf_sysdb_get_uint("sys.pos.enable");

    if ( control.posenable == 1 )
    {
        control.systemid = nf_sysdb_get_uint("sys.ctrl.addr");
        control.procotol = nf_sysdb_get_uint("sys.ctrl.protocol");
        control.baudrate = nf_sysdb_get_uint("sys.ctrl.baud");
    }
    else
    {
        nf_sysdb_set_uint("sys.ctrl.addr", control.systemid);
        nf_sysdb_set_uint("sys.ctrl.protocol", control.procotol);
        nf_sysdb_set_uint("sys.ctrl.baud", control.baudrate);
    }

#else
    control.posenable = 100;

    nf_sysdb_set_uint("sys.ctrl.addr", control.systemid);
    nf_sysdb_set_uint("sys.ctrl.protocol", control.procotol);
    nf_sysdb_set_uint("sys.ctrl.baud", control.baudrate);
#endif

    nf_sysdb_set_uint("sys.ctrl.rmcID", control.rmcID);

    if ( strcmp ( nf_sysdb_get_str_nocopy("sys.info.vendor"), "S1") == 0 ) {
        nf_sysdb_set_bool("sys.secom_dual.act", control.secom_dual_act);
        nf_sysdb_set_uint("sys.secom_dual.ipaddr", ipStringToUint(control.secom_dual_ip));
        nf_sysdb_set_uint("sys.secom_dual.port", control.secom_dual_port);
    }

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_SYSTEM_CONTROLDEV, sizeof(WEBBASE_SYS_CONTROL)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }
    return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_controldev(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_SYS_CONTROL	control;
    WEBBASE_PACKET	   packet;
    struct sockaddr_in  addr;
    gchar buff[128] = {0,};
    guint packet_len;
    guint write_len;
    gint  proto_cnt;
    gint  i;
#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_CONTROL);
    memset(&control, 0x00, sizeof(WEBBASE_SYS_CONTROL));

    control.protocol_cnt = nf_keyctrl_protocol_get_cnt();
    for( i=0 ; i < control.protocol_cnt ; i++ ) {
      snprintf(buff, sizeof(buff), "sys.info.keyctrl.K%d.name", i);
      strncpy(control.protocol_name[i], nf_sysdb_get_str_nocopy(buff), 15);
    }

    control.systemid = nf_sysdb_get_uint("sys.ctrl.addr");
    control.procotol = nf_sysdb_get_uint("sys.ctrl.protocol");
    control.baudrate = nf_sysdb_get_uint("sys.ctrl.baud");
#if defined(__SUPPORT_POS__)
    control.posenable = nf_sysdb_get_uint("sys.pos.enable");
#else
    control.posenable = 100;
#endif

    control.rmcID = nf_sysdb_get_uint("sys.ctrl.rmcID");

    if ( strcmp ( nf_sysdb_get_str_nocopy("sys.info.vendor"), "S1") == 0 ) {
        control.secom_dual_act = nf_sysdb_get_bool("sys.secom_dual.act");
        addr.sin_addr.s_addr = (unsigned long)nf_sysdb_get_uint("sys.secom_dual.ipaddr");
        addr.sin_addr.s_addr = htonl(addr.sin_addr.s_addr);
        snprintf(control.secom_dual_ip, sizeof(control.secom_dual_ip), "%s", inet_ntoa(addr.sin_addr));
        control.secom_dual_port = nf_sysdb_get_uint("sys.secom_dual.port");
    }
    memcpy( packet.data, &control, sizeof(WEBBASE_SYS_CONTROL) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SYSTEM_CONTROLDEV, sizeof(WEBBASE_SYS_CONTROL)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}


int webbase_packet_set_system_dbfile(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_PACKET packet;
  guint packet_len;
  gint ret;

#ifdef __DEBUG_WEB_SYS_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(gint);
  printf("\n\n\n [WEBRA] Importing DB Data!!\n\n\n");

#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
  ret = scm_import_db(UPLOAD_DB_FILE_PATH, IRET_SYSTEM_DATA_LOAD_NOTIFY);
  memcpy( packet.data, &ret, sizeof(gint) );
#endif // WEB_FEAT_USE_SCM_MSG_RECIVER

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_SYSTEM_DBFILE, sizeof(gint)) != WEBBASE_ERR_RET_SUCCESS)
  {
      return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_system_dbfile(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_PACKET packet;
  guint packet_len;
  gint ret;

#ifdef __DEBUG_WEB_SYS_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(gint);
  printf("\n\n\n [WEBRA] Exporting DB Data!!\n\n\n");

#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
  ret = scm_export_db(DOWNLOAD_DB_FILE_PATH);
  memcpy( packet.data, &ret, sizeof(gint) );
#endif // WEB_FEAT_USE_SCM>MSG_RECIVER

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SYSTEM_DBFILE, sizeof(gint)) != WEBBASE_ERR_RET_SUCCESS)
 {
      return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

/*-----------------------------------------------------------------------------
 *  SYSTEM -> INFORMATION
 *-----------------------------------------------------------------------------*/
int webbase_packet_get_sysinfo(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_SYS_INFO	    sysinfo;
    WEBBASE_PACKET	    packet;
    NF_DISK_INFO disk_info;
    NF_NETIF_GET_INFO net_info;
    guint packet_len;
    guint write_len;
    guint ip[4];
    uint swverdate = 0;
    guint disknum = 0;
    guint i, j;
    guint vstype;
    guint total_used_amount= 0;
    guint64 dSize= 0;
    gchar addr[128] = {0,};
    char fake_swver[64] = {0,}, hwver[64] = {0,};
    char *temp, output[12], resol[12];

    guint dFormat;
    FM_DATE_E fm_date;

    struct sockaddr_in ipaddr;

#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_INFO);
    memset(&sysinfo, 0x00, sizeof(WEBBASE_SYS_INFO));

    snprintf(sysinfo.model, sizeof(sysinfo.model),"%s", g_strstrip(nf_sysdb_get_str_nocopy("sys.info.model")));




    if (strcmp (nf_sysdb_get_str_nocopy("sys.info.vendor"), "S1") == 0) {
#if WEB_FEAT_USE_FAKE_VERSION == 1
      var_get_fake_fwver(fake_swver, sizeof(fake_swver) - 1);
#endif
      snprintf(sysinfo.swfakever, sizeof(sysinfo.swfakever), "%s", fake_swver);
    }
    snprintf(sysinfo.swver, sizeof(sysinfo.swver), "%s", g_strstrip(nf_sysdb_get_str_nocopy("sys.info.swver")));

    // get date, time format
    dFormat = nf_sysdb_get_uint("sys.date.dateform");

    if( dFormat == 0 ) {
        fm_date = YYYYMMDD;
    } else if( dFormat == 1 ) {
        fm_date = MMDDYYYY;
    } else {
        fm_date = DDMMYYYY;
    }

    swverdate = nf_sysdb_get_uint("sys.info.fwup_time");

    if( swverdate ) {
        convert_date( swverdate, fm_date, sysinfo.swverdate );
    } else {
        snprintf(sysinfo.swverdate,sizeof(sysinfo.swverdate),"N/A");
    }

    if (strcmp (nf_sysdb_get_str_nocopy("sys.info.vendor"), "S1") == 0) {
#if WEB_FEAT_USE_FAKE_VERSION == 1
      var_get_fake_hwver(hwver, sizeof(hwver) - 1);
#endif
      snprintf(sysinfo.hwver, sizeof(sysinfo.hwver), "%s", hwver);
    } else {
      snprintf(sysinfo.hwver, sizeof(sysinfo.hwver), "%s", g_strstrip(nf_sysdb_get_str_nocopy("sys.info.hwver")));
    }

    nf_netif_get_info(&net_info);

    ipaddr.sin_addr.s_addr = (unsigned long)net_info.ipaddr;
    ipaddr.sin_addr.s_addr = htonl(ipaddr.sin_addr.s_addr);

    snprintf(sysinfo.ipaddr, sizeof(sysinfo.ipaddr), "%s", inet_ntoa(ipaddr.sin_addr));
    snprintf(sysinfo.macaddr,sizeof(sysinfo.macaddr),"%s", nf_sysdb_get_str_nocopy("sys.info.mac"));

    make_dvr_addr(addr, 128);
    snprintf(sysinfo.ddnsdomain,sizeof(sysinfo.ddnsdomain),"%s", addr);

    sysinfo.netclntport = nf_sysdb_get_uint("net.rtp.rtspport");
    sysinfo.webservport = nf_sysdb_get_uint("net.proto.webport");

    snprintf(sysinfo.sysname, sizeof(sysinfo.sysname), "%s", g_strstrip(nf_sysdb_get_str_nocopy("sys.info.sysid")));


    nf_disk_get_info(&disk_info, NULL);

    disknum = disk_info.total_disks;

#if 1
    for(i=0 ; i < 2 ; i++ ) {
      for(j=0; j<16; j++) {
        if(disk_info.disk_state[i][j] & 0x01) {
          dSize += disk_info.disk_size[i][j];
        }
      }
    }
#else
    dSize = nf_notify_get_param1("disk_usage");	// mb
#endif

    total_used_amount = nf_notify_get_param0("disk_usage");	// mb

    sysinfo.diskcap = dSize / 1024;
    sysinfo.diskuse = total_used_amount;
    sysinfo.disknum = disknum;

    sysinfo.password = nf_sysdb_get_bool("sys.info.passwd_enable");


#if 0
    temp = nf_sysman_get_output_mode();

    if( strcmp(temp, "hdmi") == 0 ) {
        strcpy(output, "HDMI");
    } else if( strcmp(temp, "vga") == 0 ) {
        strcpy(output, "VGA");
    } else if( strcmp(temp, "hdsdi") == 0 ) {
        strcpy(output, "HD-SDI");
    } else {
        strcpy(output, "Unknown");
    }

    temp = nf_sysman_get_resolution();

    if( strcmp(temp, "1080p-60") ) {
        strcpy(resol, "1080p60");
    } else if( strcmp(temp, "1080i-50") ) {
        strcpy(resol, "1080i50");
    } else {
        strcpy(resol, "Unknown");
    }

    snprintf(sysinfo.vidout, sizeof(sysinfo.vidout), "%s(%s)", output, resol);
#endif

#ifdef __DEBUG_WEB_SYS_
    g_message("%s total_used_amount[%dMB]", __FUNCTION__, total_used_amount);
    g_message("%s sysinfo.macaddr[%s]", __FUNCTION__, sysinfo.macaddr);
    g_message("%s sysinfo.ipaddr[%s]", __FUNCTION__, sysinfo.ipaddr);
    g_message("%s sysinfo.ddnsdomain[%s]", __FUNCTION__, sysinfo.ddnsdomain);
    g_message("%s sysinfo.netclntport[%d]", __FUNCTION__, sysinfo.netclntport);
    g_message("%s sysinfo.webservport[%d]", __FUNCTION__, sysinfo.webservport);
    g_message("%s sysinfo.disk[%d][%d][%d]", __FUNCTION__, dSize, sysinfo.diskuse, sysinfo.disknum);
#endif
    memcpy( packet.data, &sysinfo, sizeof(WEBBASE_SYS_INFO) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SYSTEM_INFO, sizeof(WEBBASE_SYS_INFO)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;

}

int webbase_packet_get_resolution(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_SYS_RESOLUTION	    resolution;
    WEBBASE_PACKET	    packet;
    guint packet_len;
    guint write_len;

    char *temp, output[12], resol[12];

	memset(&resolution, 0x00, sizeof(resolution));
#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif
    strcpy(output, nf_sysman_get_output_mode());
    strcpy(resol, nf_sysman_get_resolution());

    snprintf(resolution.type, sizeof(resolution.type), "%s", output);
	snprintf(resolution.resolution, sizeof(resolution.resolution), "%s", resol);

#ifdef __DEBUG_WEB_SYS_
    g_message("%s resolution.type[%s]", __FUNCTION__, resolution.type);
    g_message("%s resolution.resolution[%s]", __FUNCTION__, resolution.resolution);
#endif
    memcpy( packet.data, &resolution, sizeof(WEBBASE_SYS_RESOLUTION) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SYSTEM_RESOLUTION, sizeof(WEBBASE_SYS_RESOLUTION)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;

}

static unsigned int get_cam_conn()
{
    int ch;
    unsigned int ret = 0;
    int info = 0;

#if defined(_SNF_1648) || defined(_SNF_0824) || defined(_SNF_0424)
    NFIPCamModelInfo        model;

    for ( ch = 0; ch < WEB_NUM_VIDEO_CH; ++ch) {
        info = nf_ipcam_get_model_info(ch, &model, NULL);
        if (info == 1) {
            ret |= (1 << ch);
        }
    }
#else
    NF_NOTIFY_INFO *pnotify = NULL;
    uint novideo;

    pnotify = nf_notify_get("vloss");
    novideo = pnotify->d.params[0];

    ret = ~novideo;

#endif

    g_message("cam_conn : [%x]\n", ret);

    return ret;
}

int webbase_packet_get_sysstatus(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_SYS_STATUS	    sysstatus;
    WEBBASE_PACKET	    packet;
    guint ch_mask = 0;
    guint alarm_in, alarm_out;
    guint packet_len;
    int ain_cam=0, ain_dvr=0,
        aout_cam=0, aout_dvr=0;

#if defined(_IPX_0412M4) || defined(_IPX_0824M4) || defined(_IPX_1648M4)
    int board_type=0;
    board_type = nf_sysman_get_pba_type();

    if(board_type == NF_SYSMAN_PBA_TYPE_A) {
      ain_cam = WEB_NUM_SENSOR_CAM;
      aout_cam = WEB_NUM_ALARM_CAM;
      ain_dvr = WEB_NUM_SENSOR_DVR_A;
      aout_dvr = WEB_NUM_ALARM_DVR_A;
    } else {
      ain_cam = WEB_NUM_SENSOR_CAM;
      aout_cam = WEB_NUM_ALARM_CAM;
      ain_dvr = WEB_NUM_SENSOR_DVR_B;
      aout_dvr = WEB_NUM_ALARM_DVR_B;
    }
#else
    ain_cam = WEB_NUM_SENSOR_CAM;
    aout_cam = WEB_NUM_ALARM_CAM;
    ain_dvr = WEB_NUM_SENSOR_DVR;
    aout_dvr = WEB_NUM_ALARM_DVR;
#endif

#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_STATUS);
    memset(&sysstatus, 0x00, sizeof(WEBBASE_SYS_STATUS));

    // CAMERA STATE
    sysstatus.cam_mask = get_cam_conn();

    alarm_in = nf_notify_get_param0("sensor");
    alarm_out = nf_notify_get_param0("alarm");

#if (DVR_TYPE == DVR_TYPE_NVR)
    sysstatus.ain_cam_mask = alarm_in;
    sysstatus.ain_dvr_mask = alarm_in >> 16;
    sysstatus.aout_cam_mask = alarm_out;
    sysstatus.aout_dvr_mask = alarm_out >> 16;

    sysstatus.ain_cam_num = WEB_NUM_VIDEO_CH;
    sysstatus.aout_cam_num = WEB_NUM_VIDEO_CH;
#else
    sysstatus.ain_cam_mask = alarm_in;
    sysstatus.ain_dvr_mask = alarm_in;
    sysstatus.aout_cam_mask = alarm_out;
    sysstatus.aout_dvr_mask = alarm_out;

    sysstatus.ain_cam_num = 0;
    sysstatus.aout_cam_num = 0;
#endif

    // sysstatus.ain_dvr_num = WEB_NUM_SENSOR_DVR;
    // sysstatus.aout_dvr_num = WEB_NUM_ALARM_DVR;
    sysstatus.ain_dvr_num = ain_dvr;
    sysstatus.aout_dvr_num = aout_dvr;

#ifdef __DEBUG_WEB_SYS_
    g_message("%s sysstatus.cam_mask[%d]", __FUNCTION__, sysstatus.cam_mask);
    g_message("%s sysstatus.ain_cam_mask[%d]", __FUNCTION__, sysstatus.ain_cam_mask);
    g_message("%s sysstatus.ain_dvr_mask[%d]", __FUNCTION__, sysstatus.ain_dvr_mask);
    g_message("%s sysstatus.aout_cam_mask[%d]", __FUNCTION__, sysstatus.aout_cam_mask);
    g_message("%s sysstatus.aout_dvr_mask[%d]", __FUNCTION__, sysstatus.aout_dvr_mask);
    g_message("%s sysstatus.ain_cam_num[%d]", __FUNCTION__, sysstatus.ain_cam_num);
    g_message("%s sysstatus.ain_dvr_num[%d]", __FUNCTION__, sysstatus.ain_dvr_num);
    g_message("%s sysstatus.aout_cam_num[%d]", __FUNCTION__, sysstatus.aout_cam_num);
    g_message("%s sysstatus.aout_dvr_num[%d]", __FUNCTION__, sysstatus.aout_dvr_num);
#endif
    memcpy( packet.data, &sysstatus, sizeof(WEBBASE_SYS_STATUS) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SYSTEM_STATUS, sizeof(WEBBASE_SYS_STATUS)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;

}

int webbase_packet_get_system_health(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_SYS_HEALTH health;
  WEBBASE_PACKET packet;
  guint packet_len;
  guint bit_mask;

#ifdef __DEBUG_WEB_SYS_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_HEALTH);
  memset(&health, 0x00, sizeof(WEBBASE_SYS_HEALTH));

  // reference; nf_notify.c l.376
  bit_mask = nf_notify_get_param_idx("sys_fan", 0);
  health.fan_fail = ((bit_mask & 0x01) || (bit_mask & 0x02) || (bit_mask & 0x04));
  health.fan_rpm_cpu = nf_notify_get_param_idx("sys_fan", 1);
  health.fan_rpm_sys1 = nf_notify_get_param_idx("sys_fan", 2);
  health.fan_rpm_sys2 = nf_notify_get_param_idx("sys_fan", 3);

  bit_mask = nf_notify_get_param_idx("sys_temperature", 0);
  health.temperature_fail = ((bit_mask & 0x01) || (bit_mask & 0x02));
  health.temperature_cpu = nf_notify_get_param_idx("sys_temperature", 1);
  health.temperature_sys = nf_notify_get_param_idx("sys_temperature", 2);

  memcpy( packet.data, &health, sizeof(WEBBASE_SYS_HEALTH) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SYSTEM_HEALTH, sizeof(WEBBASE_SYS_HEALTH)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_system_proc(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_SYS_PROC proc;
  WEBBASE_PACKET packet;
  guint packet_len;
  FILE *file;
  char filepath[256], tmp;
  int type_strlen, i, ret, overflow;

#ifdef __DEBUG_WEB_SYS_
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_PROC);

  memset( &proc, 0, sizeof(WEBBASE_SYS_PROC) );
  memset( &filepath, 0x00, sizeof(filepath));
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &proc, packet.data, sizeof(WEBBASE_SYS_PROC) );

  for (i = 0; i < webra_system_proc_list_cnt - 1; i += 1 ) {
    if (strcmp(webra_system_proc_list[i].param, proc.type) == 0) {
      strcpy(filepath, webra_system_proc_list[i].filename);
      break;
    }
  }

  g_message("    type : %s", proc.type);
  g_message("filepath : %s", filepath);

  if (strlen(filepath) == 0) {
    strcpy(proc.contents, "permission deny\r\n");

  } else {
    file = fopen(filepath, "r");
    if (file == NULL)
    {
      strcpy(proc.contents, "couldn't found file\r\n");
    }
    else
    {
      i = 0;
      overflow = 1024 * 32 - 1;
      while ((tmp = fgetc(file))) {

        if (tmp == EOF)
          break;

        if (i > overflow)
        {
          // overflow
          strcpy(proc.contents, "packet overflowed.\r\n");
          break;
        }
        proc.contents[i] = tmp;
        i += 1;
      }

      fclose(file);
    }
  }

  memcpy( packet.data, &proc, sizeof(WEBBASE_SYS_PROC) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SYSTEM_PROC, sizeof(WEBBASE_SYS_PROC)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

#if WEB_FEAT_USE_SYSTEM_SECURITY == 1
int webbase_packet_get_system_security(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_SYS_SECURITY  security;
  WEBBASE_PACKET      packet;
  guint packet_len;
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_SECURITY);
  memset(&security, 0x00, sizeof(WEBBASE_SYS_SECURITY));

  security.audio_support = nf_sysdb_get_bool("sys.security.support_audio");
  security.snapshot_support = nf_sysdb_get_bool("sys.security.support_snapshot");
  security.enhanced_password = nf_sysdb_get_bool("sys.security.enhanced_pw");
  security.password_check = nf_sysdb_get_bool("sys.security.login_search_arch");
  security.raw_backup = nf_sysdb_get_bool("sys.security.pw_raw_backup");

#if 0
  security.diagnostic_data = nf_sysdb_get_bool("sys.diagnostic_data.enable");
  snprintf(security.ftp_host, sizeof(security.ftp_host), "%s", nf_sysdb_get_str_nocopy("sys.diagnostic_data.ftp.host"));
  security.ftp_port = nf_sysdb_get_uint("sys.diagnostic_data.ftp.port");
  snprintf(security.ftp_user, sizeof(security.ftp_user), "%s", nf_sysdb_get_str_nocopy("sys.diagnostic_data.ftp.username"));
  snprintf(security.ftp_pass, sizeof(security.ftp_pass), "%s", nf_sysdb_get_str_nocopy("sys.diagnostic_data.ftp.passwd"));
#endif

  memcpy( packet.data, &security, sizeof(WEBBASE_SYS_SECURITY) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SYSTEM_SECURITY, sizeof(WEBBASE_SYS_SECURITY)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_system_security(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_SYS_SECURITY    security;
  WEBBASE_PACKET     packet;
  guint packet_len, orig_snapshot_db, orig_audio_db;
  gint ret[5];
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_SECURITY);
  memset(&security, 0x00, sizeof(WEBBASE_SYS_SECURITY));

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &security, packet.data, sizeof(WEBBASE_SYS_SECURITY) );

  orig_audio_db = nf_sysdb_get_bool("sys.security.support_audio");
  orig_snapshot_db = nf_sysdb_get_bool("sys.security.support_snapshot");

  nf_sysdb_set_bool("sys.security.support_audio", security.audio_support);
  nf_sysdb_set_bool("sys.security.support_snapshot", security.snapshot_support);
  nf_sysdb_set_bool("sys.security.enhanced_pw", security.enhanced_password);
  nf_sysdb_set_bool("sys.security.login_search_arch", security.password_check);

#if 0
  nf_sysdb_set_bool("sys.diagnostic_data.enable", security.diagnostic_data);
  nf_sysdb_set_str("sys.diagnostic_data.ftp.host", security.ftp_host);
  nf_sysdb_set_uint("sys.diagnostic_data.ftp.port", security.ftp_port);
  nf_sysdb_set_str("sys.diagnostic_data.ftp.username", security.ftp_user);
  nf_sysdb_set_str("sys.diagnostic_data.ftp.passwd", security.ftp_pass);
#endif

  if (orig_audio_db == 1 && security.audio_support == 0) {
    DAL_set_audio_off();
  }

  if (orig_snapshot_db == 1 && security.snapshot_support == 0) {
    DAL_set_snapshot_off();
  }

  memcpy( packet.data, &security, sizeof(WEBBASE_SYS_SECURITY) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_SYSTEM_SECURITY, sizeof(WEBBASE_SYS_SECURITY)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}
#endif

int webbase_packet_get_system_macaddress(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_SYS_MACADDRESS address;
  WEBBASE_PACKET     packet;
  guint packet_len;
  gint ret[5];
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_MACADDRESS);
  memset(&address, 0x00, sizeof(WEBBASE_SYS_MACADDRESS));

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &address, packet.data, sizeof(WEBBASE_SYS_MACADDRESS) );

  snprintf(address.macaddress, sizeof(address.macaddress), "%s", nf_sysdb_get_str_nocopy("sys.info.mac"));

  memcpy( packet.data, &address, sizeof(WEBBASE_SYS_MACADDRESS) );
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SYSTEM_MACADDRESS, sizeof(WEBBASE_SYS_MACADDRESS)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_system_nand_fw_upgrade_rate(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
  WEBBASE_HEADER header;
  WEBBASE_PACKET packet;

  guint packet_len;
  /* int rate = 0; */
  /* int state = 0; */
  WEBBASE_FWUP_STATE state;
  

  packet_len = sizeof(WEBBASE_HEADER);

  memcpy(&packet, buff_rcv, packet_len);
  header = packet.header;

  memset(&state, 0x00, sizeof(state));

  // g_message("=========================================");
  // g_message("%s %d", __FUNCTION__, __LINE__);
  // g_message("=========================================");

  state.step = scm_get_128MB_fw_upgrate_step();
  state.nf_state = nf_fw_update_check();
  // get_change_upgrade_prepare_fwup_validate() define in webra2.0(webra_host.c)
  // because WEB_FEAT_USE_SCM_MSG_RECIVER setted 0 by define WEBRA1_FOR_WEBRA2
  state.prepare_valid_noti = get_change_upgrade_prepare_fwup_validate();
  
  /* memcpy(packet.data, &rate, sizeof(int)); */
  /* memcpy(packet.data + sizeof(int), &state, sizeof(int)); */
  memcpy(packet.data, &state, sizeof(state));
  
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_NAND_FWUP_RATE, sizeof(state)) != WEBBASE_ERR_RET_SUCCESS)
  {
    //g_message("%s %d", url, __LINE__);
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
  
}

#if WEB_FEAT_USE_NETWORK_FW_UPGRADE == 1
static NF_FW_HTTPFS_CLIENT_PRGT_E fw_verify_status = NF_FW_HTTPFS_PRGT_START;
static gboolean fw_verify_running = FALSE;
static NF_FW_HTTPFS_PRGT return_prgt;
static guchar curr_verifing_client_ip[HEADER_STRLEN];
static char fw_file_name[256];
static gint verify_timer;

static void verify_fw_url_cb(NF_FW_HTTPFS_PRGT *prgt, gpointer context) {
  gchar* result[] = {"start", "continue", "ok", "failed"};
  gchar* err[] = {"noerror", "notfound", "requestfail", "invalidfw"};

  memcpy ( &return_prgt, prgt, sizeof(NF_FW_HTTPFS_PRGT) );
  fw_verify_status = return_prgt.status;
}

gboolean verify_timeout_cb() {
  fw_verify_status = NF_FW_HTTPFS_PRGT_START;
  fw_verify_running = FALSE;
  memset( curr_verifing_client_ip, 0x00, sizeof(curr_verifing_client_ip));

  return FALSE;
}

int webbase_packet_set_system_verify_fw_url(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_SYS_VERIFY_FW_URL url;
  WEBBASE_HEADER    header;
  WEBBASE_PACKET     packet;
  NF_FW_HTTPFS_CLIENT_REQ req;
  char target_version[32 + 1];
  guint packet_len;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_VERIFY_FW_URL);
  memset(&url, 0x00, sizeof(WEBBASE_SYS_VERIFY_FW_URL));
  memset(&req, 0x00, sizeof(WEBBASE_SYS_VERIFY_FW_URL));
  memset(target_version, 0x00, sizeof(target_version));

  memcpy( &packet, buff_rcv, packet_len );
  header = packet.header;
  memcpy( &url, packet.data, sizeof(WEBBASE_SYS_VERIFY_FW_URL) );
  if (fw_verify_running == TRUE) {
    // fw verifing already running
    if ( strcmp( curr_verifing_client_ip, header.ipaddr) != 0 ) {
      url.result = FW_VERIFY_RESULT_ALREADY_RUNNING;
    } else if (fw_verify_status == NF_FW_HTTPFS_PRGT_RET_OK) {
      fw_verify_running = FALSE;
      g_message("########## firmware verify success. ");
      url.result = FW_VERIFY_RESULT_SUCCESS;
      snprintf(url.currentVersion, sizeof(url.currentVersion), "%s", g_strstrip(nf_sysdb_get_str_nocopy("sys.info.swver")));
      snprintf(url.targetVersion, sizeof(url.targetVersion), "%s", target_version);
      memset( curr_verifing_client_ip, 0x00, sizeof(curr_verifing_client_ip));
      strcpy(fw_file_name, target_version);
      if (verify_timer != 0) {
        g_source_remove(verify_timer);
        verify_timer = 0;
      }
    } else if (fw_verify_status == NF_FW_HTTPFS_PRGT_RET_FAILED) {
      fw_verify_running = FALSE;
      g_message("########## firmware verify fail. ");
      switch ( return_prgt.is_error ) {
      case NF_FW_HTTPFS_PRGT_FILE_NOT_FOUND:
        url.result = FW_VERIFY_RESULT_NOT_FOUND;
        break;
      case NF_FW_HTTPFS_PRGT_NET_REQUEST_FAIL:
        url.result = FW_VERIFY_RESULT_REQUEST_FAIL;
        break;
      case NF_FW_HTTPFS_PRGT_INVALID_FW:
        url.result = FW_VERIFY_RESULT_INVALID_FW;
        break;
      case NF_FW_HTTPFS_PRGT_NO_ERROR:
      default:
        url.result = FW_VERIFY_RESULT_FAIL;
        break;
      }
      memset( curr_verifing_client_ip, 0x00, sizeof(curr_verifing_client_ip));
      if (verify_timer != 0) {
        g_source_remove(verify_timer);
        verify_timer = 0;
      }
    } else {
      g_message("########## firmware verifing... ");
      url.result = return_prgt.current;
    }
  } else {
    // fw verifing start new.
    memset( target_version, 0x00, sizeof(target_version));
    memset( curr_verifing_client_ip, 0x00, sizeof(curr_verifing_client_ip));
    memcpy( curr_verifing_client_ip, header.ipaddr, sizeof(curr_verifing_client_ip) );

    snprintf(url.currentVersion, sizeof(url.currentVersion),"%s", g_strstrip(nf_sysdb_get_str_nocopy("sys.info.model")));
    strncpy(req.url, url.urlName, sizeof url.urlName);
    req.timeout_connect_sec = 30;
    req.cb_func = verify_fw_url_cb;
    req.cb_arg = target_version;
    req.is_debug = FALSE;

    fw_verify_running = TRUE;
    g_message("########## firmware verify Start. ");
    g_message("########## ");
    g_message("########## requested url : %s", url.urlName);
    g_message("##########     input url : %s", req.url);
    g_message("########## ");

    url.result = FW_VERIFY_RESULT_START;

    nf_fw_httpfs_request_url(&req);
    verify_timer = g_timeout_add(30000, verify_timeout_cb, NULL);
  }

  memcpy( packet.data, &url, sizeof(WEBBASE_SYS_VERIFY_FW_URL) );
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_VERIFY_FW_URL, sizeof(WEBBASE_SYS_VERIFY_FW_URL)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

static gboolean fw_update_running = FALSE;
static guchar curr_update_client_ip[HEADER_STRLEN];
static NET_UPDATE_STATE net_update_status_ret;

gboolean update_timeout_cb() {
  scm_reboot_by_network();
  return FALSE;
}

static void update_fw_url_cb(NET_UPDATE_STATE *arg) {
  static gint timer;
  net_update_status_ret.type = arg->type;
  net_update_status_ret.rate = arg->rate;

  switch(arg->type) {
  case NET_FW_FINISH:
  case NET_FW_ERROR:
    timer = 0;
    timer = g_timeout_add(10000, update_timeout_cb, NULL);
    break;
  default:
    if (timer != 0) {
      g_source_remove (timer);
      timer = 0;
    }
    break;
  }
}

int webbase_packet_set_system_network_fw_update(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_SYS_NETWORK_FW_UPDATE fw;
  WEBBASE_PACKET     packet;
  WEBBASE_HEADER    header;

  guint packet_len;
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_NETWORK_FW_UPDATE);
  memset(&fw, 0x00, sizeof(WEBBASE_SYS_NETWORK_FW_UPDATE));

  memcpy( &packet, buff_rcv, packet_len );
  header = packet.header;
  memcpy( &fw, packet.data, sizeof(WEBBASE_SYS_NETWORK_FW_UPDATE) );

  if (fw_update_running == TRUE) {
    // fw verifing already running
    if ( strcmp( curr_update_client_ip, header.ipaddr) != 0 ) {
      g_message("########## already running. ");
      fw.result = FW_UPGRADE_RESULT_ALREADY_RUNNING;
    } else {
      switch (net_update_status_ret.type) {
      case NET_FW_FINISH: //
        fw_update_running = FALSE;
        g_message("########## firmware update success. ");
        fw.result = FW_UPGRADE_RESULT_FINISH;
        memset( curr_update_client_ip, 0x00, sizeof(curr_update_client_ip));
        scm_reboot_by_network();
        break;

      case NET_FW_ERROR: //
        fw_update_running = FALSE;
        g_message("########## firmware update fail. ");
        fw.result = FW_UPGRADE_RESULT_ERROR;
        memset( curr_update_client_ip, 0x00, sizeof(curr_update_client_ip));
        scm_reboot_by_network();
        break;

      case NET_FW_REJECT: //
        fw_update_running = FALSE;
        g_message("########## firmware update reject. ");
        fw.result = FW_UPGRADE_RESULT_REJECT;
        memset( curr_update_client_ip, 0x00, sizeof(curr_update_client_ip));
        break;

      case NET_FW_APPLY: //
        g_message("########## firmware update apply. ");
        fw.result = FW_UPGRADE_RESULT_APPLY;
        break;

      case NET_FW_NOTSUPPORT: //
        fw_update_running = FALSE;
        g_message("########## firmware update not support. ");
        fw.result = FW_UPGRADE_RESULT_NOT_SUPPORT;
        memset( curr_update_client_ip, 0x00, sizeof(curr_update_client_ip));
        break;

      case NET_FW_REQ_UPDATE: //
        g_message("########## firmware request update. ");
        fw.result = FW_UPGRADE_RESULT_REQ_UPDATE;
        break;

      case NET_FW_UPDATE: //
        g_message("########## firmware updating... ");
        fw.result = net_update_status_ret.rate;
        break;

      default:
        fw_update_running = FALSE;
        g_message("########## firmware update fail. ");
        fw.result = FW_UPGRADE_RESULT_ERROR;
        memset( curr_update_client_ip, 0x00, sizeof(curr_update_client_ip));
        break;
      }
    }
  } else {
    // fw updating start new.
    memset( curr_update_client_ip, 0x00, sizeof(curr_update_client_ip));
    memcpy( curr_update_client_ip, header.ipaddr, sizeof(curr_update_client_ip) );

    fw_update_running = TRUE;
    g_message("########## firmware update Start. ");

    fw.result = FW_UPGRADE_RESULT_START;
    g_message("########## fw_file_name : %s ", fw_file_name);
    scm_upgrade_fw_network(fw.urlName, fw_file_name, update_fw_url_cb, NULL);
  }

  memcpy( packet.data, &fw, sizeof(WEBBASE_SYS_NETWORK_FW_UPDATE) );
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_NETWORK_FW_UPDATE, sizeof(WEBBASE_SYS_NETWORK_FW_UPDATE)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}
#endif

int webbase_packet_get_sysname(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_SYS_INFO	    sysinfo;
    WEBBASE_PACKET	    packet;
    guint packet_len;
    guint write_len;

#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SYS_INFO);
    memset(&sysinfo, 0x00, sizeof(WEBBASE_SYS_INFO));

    snprintf(sysinfo.sysname, sizeof(sysinfo.sysname), "%s", g_strstrip(nf_sysdb_get_str_nocopy("sys.info.sysid")));

    memcpy( packet.data, &sysinfo, sizeof(WEBBASE_SYS_INFO) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SYSTEM_INFO, sizeof(WEBBASE_SYS_INFO)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;

}



#if (DVR_TYPE == DVR_TYPE_NVR)
int webbase_packet_set_nvr_restart(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_SYS_RESTART restart;
  WEBBASE_PACKET     packet;
  WEBBASE_HEADER    header;

  guint packet_len;


  packet_len = sizeof(WEBBASE_HEADER) + sizeof(restart);


  restart.error = scm_reboot_system(RR_REBOOT_MENU, 5000);

  memcpy( packet.data, &restart, sizeof(WEBBASE_SYS_RESTART) );

  if ((nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RESTART, sizeof(restart)) != WEBBASE_ERR_RET_SUCCESS))
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}
#endif

#if WEB_SUPPORT_AI == 1
int webbase_packet_get_setup_license_key(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_VA_LICENSE_DATA_LIST license_list;
	WEBBASE_PACKET packet;
	guint packet_len;
	guint license_idx=0, i=0, license_cnt=0;
	char buff[WEBRA1_COMMON_SIZE] = {0,};
	char license_key[WEBRA1_COMMON_SIZE] = {0,};
	NF_SYSDB_LICENSE_INFO key_info;
	
	g_message("%s In", __FUNCTION__);
	
	memset( buff, 0x00, sizeof(buff));
	memset( &license_list, 0x00, sizeof(WEBBASE_VA_LICENSE_DATA_LIST));

	license_cnt = nf_sysdb_get_uint("sys.lic.key_count");

	for ( i = 0; i < license_cnt; i++)
	{
		memset(&key_info, 0x00, sizeof(NF_SYSDB_LICENSE_INFO));
		memset(buff, 0x00, sizeof(buff));
		memset(license_key, 0x00, sizeof(license_key));
		
		snprintf(buff, WEBRA1_COMMON_SIZE - 1, "sys.lic.L%d.key", i);
		strncpy(license_key, nf_sysdb_get_str_nocopy(buff), WEBRA1_COMMON_SIZE - 1);
		if ( nf_sysdb_license_decoding(NULL, license_key, &key_info) == 0)
		{
			strncpy(license_list.name[license_idx], key_info.name, 8 - 1);
			strncpy(license_list.key[license_idx], license_key, 36 - 1);
			license_list.param1[license_idx] = key_info.param1;
			license_list.param2[license_idx] = key_info.param2;
			
			snprintf(buff, WEBRA1_COMMON_SIZE - 1, "sys.lic.L%d.acquired_date", i);
			license_list.created[license_idx] = nf_sysdb_get_uint(buff);
			license_idx++;
		}
	}
	license_list.license_cnt = license_idx;

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_VA_LICENSE_DATA_LIST);
	memcpy( packet.data, &license_list, sizeof(WEBBASE_VA_LICENSE_DATA_LIST));

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SETUP_SYSTEM_LICENSE, sizeof(WEBBASE_VA_LICENSE_DATA_LIST)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}
int webbase_packet_get_setup_license_key_cam(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_VA_LICENSE_DATA_LIST license_list;
	WEBBASE_PACKET packet;
	guint packet_len;
	guint ch = -1, license_cnt = 0;
	int ret = -1, i = 0;
	char buff[WEBRA1_COMMON_SIZE] = {0,};
	char license_key[WEBRA1_COMMON_SIZE] = {0,};
	NF_SYSDB_LICENSE_INFO key_info;
	NFIPCamLicenseKeyList cam_license_list;
	
	g_message("%s In", __FUNCTION__);

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(int);
  	memcpy(&packet, buff_rcv, packet_len );
  	memcpy(&ch, packet.data, sizeof(int) );

	ret = nf_ipcam_get_camera_license_key(ch, &cam_license_list);
	if ( ret == 0)
	{
		// failed
		license_list.license_cnt = 0;
	}
	else if ( ret == 1)
	{
		license_list.license_cnt = cam_license_list.count;
		for ( i = 0; i < cam_license_list.count; i++)
		{
			strcpy(license_list.key[i], cam_license_list.key_data[i].key);
			strcpy(license_list.name[i], cam_license_list.key_data[i].name);
			license_list.param1[i] = cam_license_list.key_data[i].param1;
			license_list.param2[i] = cam_license_list.key_data[i].param2;
			license_list.created[i] = cam_license_list.key_data[i].acquired_date;
		}
	}
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_VA_LICENSE_DATA_LIST);
	memcpy(packet.data, &license_list, sizeof(WEBBASE_VA_LICENSE_DATA_LIST));

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SETUP_SYSTEM_LICENSE_CAM, sizeof(WEBBASE_VA_LICENSE_DATA_LIST)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}
int webbase_packet_set_setup_license_key(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_VA_LICENSE_SETUP_DATA license_key;
	WEBBASE_PACKET packet;
	guint packet_len;
	char buff[WEBRA1_COMMON_SIZE] = {0,};
	char db_license_key[WEBRA1_COMMON_SIZE] = {0,};
	int license_cnt = 0, i = 0;
	NF_SYSDB_LICENSE_INFO key_info;
	
	g_message("%s In", __FUNCTION__);

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_VA_LICENSE_SETUP_DATA);

	memset(&license_key, 0x00, sizeof(WEBBASE_VA_LICENSE_SETUP_DATA));
	memset(&packet, 0x00, sizeof(WEBBASE_PACKET));
	
  	memcpy(&packet, buff_rcv, packet_len );
  	memcpy(&license_key, packet.data, sizeof(WEBBASE_VA_LICENSE_SETUP_DATA) );

	license_cnt = nf_sysdb_get_uint("sys.lic.key_count");
	if ( license_cnt == 16 )
	{	
		// empty license
		license_key.ret = 4;
		goto exit;
	}
	
	for ( i = 0; i < license_cnt; i++)
	{
		memset(buff, 0x00, sizeof(buff));
		snprintf(buff, WEBRA1_COMMON_SIZE - 1, "sys.lic.L%d.key", i);
		strncpy(db_license_key, nf_sysdb_get_str_nocopy(buff), 36 - 1);

		if ( !strcmp(db_license_key, license_key.license_key) )
		{
			// Already Exist
			license_key.ret = 1;
			goto exit;
		}
	}
	
	license_key.ret = -1;
	int ret = nf_sysdb_license_decoding(NULL, license_key.license_key, &key_info);
	if ( ret == 0 )
	{
		// valid license
		license_key.ret = 0;
		nf_sysdb_set_uint("sys.lic.key_count", license_cnt+1);
		snprintf(buff, WEBRA1_COMMON_SIZE - 1, "sys.lic.L%d.key", license_cnt);
		nf_sysdb_set_str(buff, license_key.license_key);
		memset(buff, 0x00, WEBRA1_COMMON_SIZE - 1);
		snprintf(buff, WEBRA1_COMMON_SIZE - 1, "sys.lic.L%d.acquired_date", license_cnt);
		nf_sysdb_set_uint(buff, license_key.created);
	}
	else if ( ret == -1 || ret == -2 || ret == -3 || ret == -4)
		license_key.ret = 2;
	else if ( ret == -5 )
		license_key.ret = 3;
exit:
	memcpy(packet.data, &license_key, sizeof(WEBBASE_VA_LICENSE_SETUP_DATA));
	
	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_SETUP_SYSTEM_LICENSE, sizeof(license_key)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}
int webbase_packet_get_setup_direct_configure(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_GET_DIRECT_CONFIGURE direct;
	WEBBASE_PACKET packet;
	guint packet_len;
	int i = 0, devbox = 0, ret = 0;
	char buff[64];
	
	g_message("%s In", __FUNCTION__);

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_GET_DIRECT_CONFIGURE);
	memset(&direct, 0x00, sizeof(direct));

	// Get RTSP URL
	for ( i = 0; i < WEB_NUM_VIDEO_CH; i++)
	{
		memset(buff, 0x00, sizeof(buff));
		snprintf(buff, 64 - 1, "cam.dvabx.cfg.R%d.devbox", i);
		devbox = nf_sysdb_get_bool(buff);
		if ( devbox )
		{
			ret = nf_api_get_aibox_url(i, direct.direct_url[i]);
			printf("\e[31m [%d] : ret[%d] url[%s] \e[0m\n", i, ret, direct.direct_url[i]);
			if ( ret )
			{
				direct.enable[i] = 1;
			}				
		}
	}

	memcpy(packet.data, &direct, sizeof(WEBBASE_GET_DIRECT_CONFIGURE));
	
	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_DIRECT_CONFIGURE, sizeof(direct)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_setup_direct_configure(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_SET_DIRECT_CONFIGURE direct;
	WEBBASE_PACKET packet;
	guint packet_len;
	
	g_message("%s In", __FUNCTION__);

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SET_DIRECT_CONFIGURE);

	memset(&direct, 0x00, sizeof(WEBBASE_SET_DIRECT_CONFIGURE));
	memset(&packet, 0x00, sizeof(WEBBASE_PACKET));
	
  	memcpy(&packet, buff_rcv, packet_len );
  	memcpy(&direct, packet.data, sizeof(WEBBASE_SET_DIRECT_CONFIGURE) );

	unsigned int duration = direct.duration;
	if ( duration == 0)
		duration = 1800;

	if ( !strcmp(direct.mode, "on") )
		nf_ipcam_direct_config_start_all(duration);
	else if ( !strcmp(direct.mode, "off") )
		nf_ipcam_direct_config_stop_all();
	else
	{
		// None
	}

	memcpy(packet.data, &direct, sizeof(WEBBASE_SET_DIRECT_CONFIGURE));
	
	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_DIRECT_CONFIGURE, sizeof(direct)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}

#endif
