#include <sys/errno.h>
#include "nf_common.h"
#include "nf_network.h"
#include "nf_ptz.h"
#include "nf_qc.h"
#include "nf_api_param_hw.h"
#include "nf_api_cam.h"
#include "nf_api_disk.h"
#include "nf_util_netif.h"
#include "nf_util_time.h"
#include "nf_api_play.h"
#include "nf_ptz.h"
#include "scm.h"
#include "qry.h"

#include "nf_webra_setup_storage_app.h"

//#define __DEBUG_WEB_STORAGE_
#define DBG    g_message("%s %d", __func__, __LINE__)

enum {
    ST_INTERNAL = 0,
    ST_EXTERNAL = 1,
    ST_TYPE_NR
};

#define MAX_DISK    16

int webbase_packet_get_storage_diskinfo(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_DISK_INFO       web_di;
    WEBBASE_PACKET	    packet;

    NF_DISK_INFO            ndi;
    NF_DISK_REC_DISK_TIME   ndi_time[2][MAX_DISK];
    NF_DISK_REC_TIME        nrec_time;
    NF_SMART_DISK_INFO      ndi_smart[2][MAX_DISK];

    int i, gr, type = ST_INTERNAL;
    int di_idx = 0;
    guint tm_start = 0, tm_end = 0;

    gboolean ret;
    guint packet_len;
    guint write_len;

    guint dFormat, tFormat;
    FM_DATE_E fm_date;
    FM_TIME_E fm_time;

    time_t tm;


    gchar buf[256];
#ifdef __DEBUG_WEB_STORAGE_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_DISK_INFO);

    // init
    memset( &web_di, 0x00, sizeof(WEBBASE_DISK_INFO));
    memset( &ndi, 0x00, sizeof(NF_DISK_INFO));
    memset( ndi_time, 0x00, sizeof(NF_DISK_REC_DISK_TIME) * MAX_DISK * 2 );
    memset( ndi_smart, 0x00, sizeof(NF_SMART_DISK_INFO) * MAX_DISK * 2 );

    // get date, time format
    dFormat = nf_sysdb_get_uint("sys.date.dateform");
    tFormat = nf_sysdb_get_uint("sys.date.timeform");

    if( dFormat == 0 ) {
        fm_date = YYYYMMDD;
    } else if( dFormat == 1 ) {
        fm_date = MMDDYYYY;
    } else {
        fm_date = DDMMYYYY;
    }

    if( tFormat == 0 ) {
        fm_time = H24;
    } else {
        fm_time = H12;
    }

    // get disk info
    ret = nf_disk_get_info(&ndi, NULL);
    if (!ret) return -1;

    web_di.total.tsize = 0;
    web_di.disk_count = ndi.total_disks;

    if( ndi.total_disks > 16 )
        return WEBBASE_ERR_RET_INTERNAL;

    ret = nf_disk_rec_time(0, &nrec_time, NULL);
    if( !ret) return -1;

    // total rec start, rec end time
    if( nrec_time.min_time ) {
        convert_datetime( (time_t)nrec_time.min_time, fm_date, fm_time , web_di.total.trec_start );
    } else {
        strcpy(web_di.total.trec_start, "-");
    }

    if( nrec_time.max_time ) {
        convert_datetime( (time_t)nrec_time.max_time, fm_date, fm_time , web_di.total.trec_end );
    } else {
        strcpy(web_di.total.trec_end, "-");
    }

    // init web_di
    for( gr=ST_INTERNAL ; gr < ST_TYPE_NR ; gr++ ) {
      for( i=0 ; i < MAX_DISK ; i++ ) {
        web_di.status[gr][i] = 100;
      }
    }

    for( gr = ST_INTERNAL ; gr < ST_TYPE_NR ; gr++ ) {
        di_idx = 0;

        tm_start = tm_end = 0;

        for( i=0 ; i < MAX_DISK ; i++ ) {
            if( ndi.ucPortNo[gr][i] != 0xff ) {
              di_idx = ndi.ucPortNo[gr][i];
            } else {
              continue;
            }

            if( !(ndi.disk_state[gr][i] & 0x01) )  { // disk existence
                continue;
            }

            ////////////////////////
            // 1. get disk info
            // get disk time
            nf_disk_rec_disk_time(gr, i, 1, &ndi_time[gr][i], NULL);

            // get smart info
            ret = nf_smart_get_info(gr, i, &ndi_smart[gr][i], NULL);
            if (!ret)
                ndi_smart[gr][i].disk_status = 100;

            ////////////////////////////
            // 2. copy to web di

            // disk time
            if( ndi_time[gr][i].min_time != 0 ) {
                convert_datetime( (time_t) ndi_time[gr][i].min_time ,
                                  fm_date,
                                  fm_time,
                                  web_di.time[gr][di_idx].min_time );

                if( tm_start == 0 || ndi_time[gr][i].min_time < tm_start ) {
                    tm_start = ndi_time[gr][i].min_time;
                }
            } else {
                strcpy(web_di.time[gr][di_idx].min_time, "-");
            }

            if( ndi_time[gr][i].max_time != 0 ) {
                convert_datetime( (time_t) ndi_time[gr][i].max_time , fm_date, fm_time, web_di.time[gr][di_idx].max_time );

                if( tm_end == 0 || ndi_time[gr][i].max_time > tm_end ) {
                    tm_end = ndi_time[gr][i].max_time;
                }
            } else {
                strcpy(web_di.time[gr][di_idx].max_time, "-");
            }

            web_di.time[gr][di_idx].used_mbcnt = ndi_time[gr][i].used_mbcnt;

            // disk info
            web_di.unit[gr][di_idx].id = ndi.model_num[gr][i][28];

            memcpy(web_di.unit[gr][di_idx].model, ndi.model_num[gr][i], 12);    // just 12 bytes are used
            web_di.unit[gr][di_idx].model[12] = '\0';
            g_strstrip(web_di.unit[gr][di_idx].model);

            web_di.unit[gr][di_idx].exist = ndi.disk_state[gr][i] & NF_DISK_INFO_FLAG_EXIST;
            web_di.unit[gr][di_idx].sys_disk = (ndi.model_num[gr][i][30] == 'S');
            web_di.unit[gr][di_idx].state = ndi.disk_state[gr][i];
            web_di.unit[gr][di_idx].size = ndi.disk_size[gr][i];
            web_di.unit[gr][di_idx].use = 1;
            snprintf(web_di.unit[gr][di_idx].serial, sizeof(web_di.unit[gr][di_idx].serial), ndi.sSerialNo[gr][i]);

            web_di.total.tsize += web_di.unit[gr][di_idx].size;

            // disk status from S.M.A.R.T.
            web_di.status[gr][di_idx] = ndi_smart[gr][i].disk_status;

            // disk count per each group
            web_di.grp_count[gr]++;
        }
        g_message("%s group[%d] disk count[%d][%d]\n", __func__, gr, di_idx, web_di.disk_count);

        // groupo total rec start, rec end time
        if( tm_start ) {
            convert_datetime( (time_t)tm_start, fm_date, fm_time, web_di.grp_total[gr].trec_start);
        } else {
            strcpy(web_di.grp_total[gr].trec_start, "-");
        }

        if( tm_end ) {
            convert_datetime( (time_t)tm_end, fm_date, fm_time, web_di.grp_total[gr].trec_end);
        } else {
            strcpy(web_di.grp_total[gr].trec_end, "-");
        }
    }

    g_message("%s group disks[%d][%d]\n", __func__, ndi.group_disks[0], ndi.group_disks[1]);

    memcpy( packet.data, &web_di, sizeof(WEBBASE_DISK_INFO) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_STORAGE_DISKINFO, sizeof(WEBBASE_DISK_INFO)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_storage_diskop(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_DISK_OP         diskop;
    WEBBASE_PACKET	    packet;

    guint packet_len;
    guint write_len;
    gchar buf[256];

#ifdef __DEBUG_WEB_STORAGE_
    g_message("%s IN", __FUNCTION__);
#endif

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_DISK_OP);

    diskop.overWrite = nf_sysdb_get_uint("disk.write_mode");
    diskop.timeLimit = nf_sysdb_get_uint("disk.rtime_limit");
    diskop.timeLimit_type = nf_sysdb_get_uint("disk.rtime_type");

    memcpy( packet.data, &diskop, sizeof(WEBBASE_DISK_OP) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_STORAGE_DISKOP, sizeof(WEBBASE_DISK_OP)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;

}

int webbase_packet_set_storage_diskop(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_DISK_OP diskOp;
  WEBBASE_PACKET  packet;
  int write_len;
  int i;
  guint packet_len;
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_DISK_OP);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &diskOp, packet.data, sizeof(WEBBASE_DISK_OP) );

#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1 && WEB_MODEL_TYPE != UTM2G
  if (diskOp.systemRestart == 1) {
    nf_sysdb_set_uint("disk.rtime_limit", diskOp.timeLimit);
    nf_sysdb_set_uint("disk.rtime_type", diskOp.timeLimit_type);
    nf_sysdb_set_uint("disk.write_mode", diskOp.overWrite);
    scm_restart_service(IRET_RESTART_SERVICE, NF_DISCONN_SVR_DISK_MANAGEMENT);
  } else {
    ;
  }
#endif //WEB_FEAT_USE_SCM_MSG_RECIVER

#if WEB_MODEL_TYPE == UTM2G
    nf_sysdb_set_uint("disk.rtime_limit", diskOp.timeLimit);
    nf_sysdb_set_uint("disk.rtime_type", diskOp.timeLimit_type);
    nf_sysdb_set_uint("disk.write_mode", diskOp.overWrite);
#endif


  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_STORAGE_DISKOP, sizeof(WEBBASE_DISK_OP)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_storage_smart(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_DISK_SMART      websmart;
  WEBBASE_PACKET	  packet;
  NF_DISK_INFO            ndi;
  NF_SMART_DISK_INFO      smart_info;
  gboolean                ret;

  WEBBASE_SMART_STATUS    (*st);

  int i, gr, n, di_idx;
  guint packet_len;
  guint write_len;
  gchar buf[256];

#ifdef __DEBUG_WEB_STORAGE_
  g_message("%s IN %d %d byte", __FUNCTION__, sizeof(WEBBASE_DISK_SMART));
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_DISK_SMART);

  memset(&ndi, 0x00, sizeof(NF_DISK_INFO));
  memset(&websmart, 0x00, sizeof(WEBBASE_DISK_SMART));

  ret = nf_disk_get_info(&ndi, NULL);

  if( ndi.total_disks > 16 )
    return WEBBASE_ERR_RET_INTERNAL;

  websmart.diskCnt = ndi.total_disks;

  //init
  for( gr=0 ; gr < ST_TYPE_NR; gr++ ) {
    st = websmart.status[gr];
    for( i=0 ; i < MAX_DISK; i++ ) {
      st[i].disk_status = 100;
    }
  }

  for( gr=0 ; gr < ST_TYPE_NR; gr++ ) {
    st = websmart.status[gr];

    for( i=0 ; i < MAX_DISK; i++ ) {
      ret = nf_smart_get_info ( gr, i, &smart_info, NULL);

      di_idx = smart_info.ucPortNo[gr][i];

      if( ret && di_idx != 0xff ) {
        st[di_idx].disk_status = smart_info.disk_status;

        memcpy(&st[di_idx].raw_read_error_rate, &smart_info.raw_read_error_rate, sizeof(NF_SMART_ATTR));
        memcpy(&st[di_idx].spin_up_time, &smart_info.spin_up_time, sizeof(NF_SMART_ATTR));
        memcpy(&st[di_idx].reallocated_sector_ct, &smart_info.reallocated_sector_ct, sizeof(NF_SMART_ATTR));
        memcpy(&st[di_idx].seek_error_rate, &smart_info.seek_error_rate, sizeof(NF_SMART_ATTR));

        memcpy(&st[di_idx].reallocation_event_ct, &smart_info.reallocation_event_ct, sizeof(NF_SMART_ATTR));
        memcpy(&st[di_idx].current_pending_sector, &smart_info.current_pending_sector, sizeof(NF_SMART_ATTR));
        memcpy(&st[di_idx].offline_uncorrectable ,&smart_info.offline_uncorrectable, sizeof(NF_SMART_ATTR));

        st[di_idx].start_stop_cnt = smart_info.start_stop_cnt;
        st[di_idx].power_on_hours = smart_info.power_on_hours;
        st[di_idx].spin_retry_cnt = smart_info.spin_retry_cnt;
        st[di_idx].power_cycle_cnt = smart_info.power_cycle_cnt;
        st[di_idx].temperature_celsius = smart_info.temperature_celsius;

        snprintf(st[di_idx].sSerialNo, sizeof(st[di_idx].sSerialNo), ndi.sSerialNo[gr][i]);
#ifdef __DEBUG_WEB_STORAGE_
        g_message("=============================================");
        g_message("SMART [%d][%d] [%d][%d]",
            gr, i,
            st[di_idx].disk_status,
            st[di_idx].temperature_celsius
        );

        g_message("      %d/%d %d/%d %d/%d %d/%d",
            st[di_idx].raw_read_error_rate.value,
            st[di_idx].raw_read_error_rate.threshold,
            st[di_idx].spin_up_time.value,
            st[di_idx].spin_up_time.raw,
            st[di_idx].reallocated_sector_ct.value,
            st[di_idx].reallocated_sector_ct.raw,
            st[di_idx].seek_error_rate.value,
            st[di_idx].seek_error_rate.threshold
        );

        g_message("      %d/%d %d/%d %d/%d %dcnt %dhr %dcnt %dcnt\n",
            st[di_idx].reallocation_event_ct.value,
            st[di_idx].reallocation_event_ct.threshold,
            st[di_idx].current_pending_sector.value,
            st[di_idx].current_pending_sector.threshold,
            st[di_idx].offline_uncorrectable.value,
            st[di_idx].offline_uncorrectable.threshold,

            st[di_idx].start_stop_cnt,
            st[di_idx].power_on_hours,
            st[di_idx].spin_retry_cnt,
            st[di_idx].power_cycle_cnt
        );
        g_message("      Serial [%s]", st[di_idx].sSerialNo);
        g_message("=============================================");

#endif
      }
    }
  }

  memcpy( packet.data, &websmart, sizeof(WEBBASE_DISK_SMART) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_STORAGE_SMART, sizeof(WEBBASE_DISK_SMART)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

#if 0
int webbase_packet_get_storage_smart_detail(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_DISK_SMART      websmart;
    WEBBASE_PACKET	    packet;
    NF_DISK_INFO            ndi;
    NF_SMART_DISK_INFO      smart_info;
    gboolean                ret;

    WEBBASE_SMART_STATUS    *st;

    int i, gr, n;
    guint packet_len;
    guint write_len;
    gchar buf[256];

#ifdef __DEBUG_WEB_STORAGE_
    g_message("%s IN", __FUNCTION__);
#endif

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_DISK_SMART);

    memset(&ndi, 0x00, sizeof(NF_DISK_INFO));
    memset(&websmart, 0x00, sizeof(WEBBASE_DISK_SMART));

    ret = nf_disk_get_info(&ndi, NULL);

    if( ndi.total_disks > 32 )
        return WEBBASE_ERR_RET_INTERNAL;

    //websmart.chkInterval = nf_sysdb_get_int("alarm.strg.smart_chk");
    websmart.chkInterval = 1;
    websmart.diskCnt = ndi.total_disks;

    for( gr=0 ; gr < ST_TYPE_NR ; gr++ ) {
      if( ndi.group_disks[gr] == 0 ) {
        continue;
      }

      st = websmart.status[gr];

      for( i=0 ; i < 16; i++ ) {
        ret = nf_smart_get_info ( gr, i, &smart_info, NULL);

        if( ret ) {
          st[i].disk_status = smart_info.disk_status;

          memcpy(&st[i].raw_read_error_rate, &smart_info.raw_read_error_rate, sizeof(NF_SMART_ATTR));
          memcpy(&st[i].reallocated_sector_ct, &smart_info.reallocated_sector_ct, sizeof(NF_SMART_ATTR));
          memcpy(&st[i].offline_uncorrectable ,&smart_info.offline_uncorrectable, sizeof(NF_SMART_ATTR));
          st[i].start_stop_cnt = 0;
          st[i].power_on_hours = smart_info.power_on_hours;
          st[i].spin_retry_cnt = smart_info.spin_retry_cnt;
          st[i].temperature_celsius = smart_info.temperature_celsius;

          snprintf(st[i].sSerialNo, sizeof(st[i].sSerialNo), ndi.sSerialNo[gr][i]);
#ifdef __DEBUG_WEB_STORAGE_
          g_message("====================================");
          g_message("SMART[%d] %d %d %d %d %d |%s|", i,
              st[i].disk_status,
              st[i].temperature_celsius,
              st[i].raw_read_error_rate.value,
              st[i].raw_read_error_rate.threshold,
              st[i].power_on_hours,
              st[i].sSerialNo
              );
          g_message("====================================");
#endif
        }
      }
    }

    memcpy( packet.data, &websmart, sizeof(WEBBASE_DISK_SMART) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_STORAGE_SMART, sizeof(WEBBASE_DISK_SMART)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

#ifdef __DEBUG_WEB_STORAGE_
    g_message("%s OUT", __FUNCTION__);
#endif

    return WEBBASE_ERR_RET_SUCCESS;
}
#endif


int webbase_packet_get_disk_info(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_DISK_INFO_API disk_info;
  WEBBASE_PACKET packet;

  NF_DISK_INFO            original_info;
  NF_DISK_REC_DISK_TIME   rec_disk_time[2][MAX_DISK];
  NF_DISK_REC_TIME        rec_time;
  NF_SMART_DISK_INFO      smart_disk_info[2][MAX_DISK];

  int i, group, type = ST_INTERNAL;
  int disk_index = 0;
  guint start_time = 0, end_time = 0;

  gboolean ret;
  guint packet_len;
  guint write_len;

  gchar buf[256];

#ifdef __DEBUG_WEB_STORAGE_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_DISK_INFO_API);

  memset( &disk_info, 0x00, sizeof(WEBBASE_DISK_INFO_API));
  memset( &original_info, 0x00, sizeof(NF_DISK_INFO));
  memset( rec_disk_time, 0x00, sizeof(NF_DISK_REC_DISK_TIME) * MAX_DISK * 2 );
  memset( smart_disk_info, 0x00, sizeof(NF_SMART_DISK_INFO) * MAX_DISK * 2 );

  ret = nf_disk_get_info(&original_info, NULL);
  if (!ret) return -1;

  if( original_info.total_disks > 16 )
    return WEBBASE_ERR_RET_INTERNAL;

  ret = nf_disk_rec_time(0, &rec_time, NULL);
  if( !ret) return -1;

  disk_info.start_time = rec_time.min_time;
  disk_info.end_time = rec_time.max_time;
  disk_info.disk_write_mode = nf_sysdb_get_uint("disk.write_mode");
  disk_info.disk_rtl_time = nf_sysdb_get_uint("disk.rtime_limit");
  disk_info.total_capacity = 0; // == nf_notify_get_param1("disk_usage") / 1024;
  disk_info.used_capacity = nf_notify_get_param0("disk_usage") / 1024; // mb / 1024 = gb

  for( group = ST_INTERNAL ; group < ST_TYPE_NR ; group++ ) {
    disk_index = 0;
    start_time = end_time = 0;

    for( i=0 ; i < MAX_DISK ; i++ ) {
      if( original_info.ucPortNo[group][i] != 0xff ) {
        disk_index = original_info.ucPortNo[group][i];
      } else {
        continue;
      }

      if( !(original_info.disk_state[group][i] & 0x01) )  { // disk existence
        continue;
      }

      nf_disk_rec_disk_time(group, i, 1, &rec_disk_time[group][i], NULL);

      disk_info.disks[group][disk_index].start_time = rec_disk_time[group][i].min_time;
      if( start_time == 0 || rec_disk_time[group][i].min_time < start_time ) {
        start_time = rec_disk_time[group][i].min_time;
      }

      disk_info.disks[group][disk_index].end_time = rec_disk_time[group][i].max_time;
      if( end_time == 0 || rec_disk_time[group][i].max_time > end_time ) {
        end_time = rec_disk_time[group][i].max_time;
      }

      memcpy(disk_info.disks[group][disk_index].model, original_info.model_num[group][i], 12); // 12 bytes are used
      disk_info.disks[group][disk_index].model[12] = '\0';
      g_strstrip(disk_info.disks[group][disk_index].model);

      disk_info.disks[group][disk_index].is_sysdisk = (original_info.model_num[group][i][30] == 'S');
      disk_info.disks[group][disk_index].capacity = original_info.disk_size[group][i] / 1048576; // kb / (1024 * 1024) = gb

      disk_info.total_capacity += disk_info.disks[group][disk_index].capacity;

      if (group == ST_INTERNAL)
      {
        disk_info.in_disk_count++;
      }
      else if (group == ST_EXTERNAL)
      {
        disk_info.ex_disk_count++;
      }
    }
  }

  memcpy( packet.data, &disk_info, sizeof(WEBBASE_DISK_INFO_API) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_DISK_INFO, sizeof(WEBBASE_DISK_INFO_API)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}


int webbase_packet_get_disk_smart(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_DISK_SMART_API smart;
  WEBBASE_PACKET packet;
  guint packet_len;
  gboolean ret;
  NF_SMART_DISK_INFO smart_info;
  gint index;

#ifdef __DEBUG_WEB_STORAGE_
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_DISK_SMART_API);

  memset( &smart, 0, sizeof(WEBBASE_DISK_SMART_API) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &smart, packet.data, sizeof(WEBBASE_DISK_SMART_API) );

  ret = nf_smart_get_info ( smart.group, smart.index, &smart_info, NULL);
  index = smart_info.ucPortNo[smart.group][smart.index];
  if( ret && index != 0xff )
  {
    smart.status = smart_info.disk_status;
    smart.temperature = smart_info.temperature_celsius;
    smart.readerr = smart_info.raw_read_error_rate.value;
    smart.seekerr = smart_info.seek_error_rate.value;
    smart.reallocbadsector = smart_info.reallocated_sector_ct.raw;
    smart.spinup = smart_info.spin_up_time.raw;
    smart.spinretry = smart_info.spin_retry_cnt;
    smart.startstop = smart_info.start_stop_cnt;
    smart.powercyc = smart_info.power_cycle_cnt;
    smart.diskonhours = smart_info.power_on_hours;
  }
  else
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  memcpy( packet.data, &smart, sizeof(WEBBASE_DISK_SMART_API) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_DISK_SMART, sizeof(WEBBASE_DISK_SMART_API)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}


int webbase_packet_get_disk_smart_raw(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_DISK_SMART_RAW_API smart_raw;
  WEBBASE_PACKET packet;
  guint packet_len;
  gboolean ret;
  NF_SMART_DISK_INFO smart_info;
  gint index;
#ifdef __DEBUG_WEB_STORAGE_
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_DISK_SMART_RAW_API);

  memset( &smart_raw, 0, sizeof(WEBBASE_DISK_SMART_RAW_API) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &smart_raw, packet.data, sizeof(WEBBASE_DISK_SMART_RAW_API) );

  ret = nf_smart_get_info ( smart_raw.group, smart_raw.index, &smart_info, NULL);
  index = smart_info.ucPortNo[smart_raw.group][smart_raw.index];
  if( ret && index != 0xff )
  {
    strcpy(smart_raw.raw_text, smart_info.raw_text);
  }

  memcpy( packet.data, &smart_raw, sizeof(WEBBASE_DISK_SMART_RAW_API) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_DISK_SMART_RAW, sizeof(WEBBASE_DISK_SMART_RAW_API)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_storage_button_cmd(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
  WEBBASE_DISK_BTN btn;
  WEBBASE_PACKET  packet;
  guint packet_len;

#ifdef __DEBUG_WEB_NET
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_DISK_BTN);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &btn, packet.data, sizeof(WEBBASE_DISK_BTN) );

#ifdef __DEBUG_WEB_NET
  printf("\n\n\n");
  printf("================================\n");
  printf(" [WebRA] DISK BTN CMD CALLED\n");
  printf("btn : %d\n", btn.btn);
  printf("================================\n");
  printf("\n\n\n");
#endif

  btn.ret = TRUE;

#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
  switch(btn.btn) {

  case WEBBASE_DISK_BTN_FORMAT:
    scm_format_storage(IRET_SCM_FORMAT_STORAGE);
    break;

  case WEBBASE_DISK_BTN_ERASE:
    // FIXME:
    break;

  default:
    btn.ret = FALSE;
    break;

  }
#endif // WEB_FEAT_USE_SCM_MSG_RECIVER
  memcpy( packet.data, &btn, sizeof(WEBBASE_DISK_BTN) );
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_STORAGE_BUTTON_CMD, sizeof(WEBBASE_DISK_BTN)) != WEBBASE_ERR_RET_SUCCESS)
  {
      return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}
