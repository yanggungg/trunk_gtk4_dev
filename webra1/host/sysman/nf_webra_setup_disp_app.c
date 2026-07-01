#include <sys/errno.h>
#include "nf_common.h"
#include "nf_network.h"
#include "nf_ptz.h"
#include "nf_api_cam.h"
#include "nf_api_disk.h"
#include "nf_util_netif.h"
#include "nf_api_play.h"
#include "nf_ptz.h"

#include "nf_webra_setup_disp_app.h"

//#define _WEBDEBUG_DISP

int webbase_packet_get_osd(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_OSD	osd;
    WEBBASE_PACKET	   packet;	
    guint packet_len;
    guint write_len;
    gchar buf[256];

#ifdef _WEBDEBUG_DISP
    g_message("%s IN", __FUNCTION__);
#endif	
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_OSD);
    memset(&osd, 0x00, sizeof(WEBBASE_OSD));

    osd.camera_title = nf_sysdb_get_bool("disp.osd.cam_title");
    osd.record_mode_icon = nf_sysdb_get_bool("disp.osd.event_icon");	
#if WEB_MODEL_TYPE != UTM2G
    osd.audio_mode_icon = nf_sysdb_get_bool("disp.osd.audio");	
#endif
    osd.status_bar_timeout = nf_sysdb_get_uint("disp.osd.status_bar");
    osd.timeline_fs = nf_sysdb_get_uint("disp.osd.timeline");
    osd.border = nf_sysdb_get_uint("disp.osd.border");
    osd.border_color = nf_sysdb_get_uint("disp.osd.border_color");

    osd.zoom_pip = nf_sysdb_get_uint("disp.osd.zoom_pip");
    osd.user_name = nf_sysdb_get_bool("disp.osd.user_name");

    snprintf(osd.language, sizeof(osd.language), "%s", nf_sysdb_get_str_nocopy("disp.osd.lang"));

    memcpy( packet.data, &osd, sizeof(WEBBASE_OSD) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_OSD, sizeof(WEBBASE_OSD)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;	
}

int webbase_packet_set_osd(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_OSD				osd;
    WEBBASE_PACKET	   		 packet;	
    int write_len;
    guint packet_len;

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_OSD);

    memcpy( &packet, buff_rcv, packet_len );
    memcpy( &osd, packet.data, sizeof(WEBBASE_OSD) );

    nf_sysdb_set_bool("disp.osd.cam_title", osd.camera_title);
    nf_sysdb_set_bool("disp.osd.event_icon", osd.record_mode_icon);
    nf_sysdb_set_bool("disp.osd.audio", osd.audio_mode_icon);

    nf_sysdb_set_uint("disp.osd.status_bar", osd.status_bar_timeout);
    nf_sysdb_set_uint("disp.osd.timeline", osd.timeline_fs);
    nf_sysdb_set_uint("disp.osd.border", osd.border);
    nf_sysdb_set_uint("disp.osd.border_color", osd.border_color);

    nf_sysdb_set_uint("disp.osd.zoom_pip", osd.zoom_pip);
    nf_sysdb_set_bool("disp.osd.user_name", osd.user_name);

    osd.camera_title = nf_sysdb_get_bool("disp.osd.cam_title");
    osd.record_mode_icon = nf_sysdb_get_bool("disp.osd.event_icon");	
    osd.audio_mode_icon = nf_sysdb_get_bool("disp.osd.audio");	

    osd.status_bar_timeout = nf_sysdb_get_uint("disp.osd.status_bar");
    osd.timeline_fs = nf_sysdb_get_uint("disp.osd.timeline");
    osd.border = nf_sysdb_get_uint("disp.osd.border");
    osd.border_color = nf_sysdb_get_uint("disp.osd.border_color");

    osd.zoom_pip = nf_sysdb_get_uint("disp.osd.zoom_pip");
    osd.user_name = nf_sysdb_get_bool("disp.osd.user_name");

    memcpy( packet.data, &osd, sizeof(WEBBASE_OSD) );


    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_OSD, sizeof(WEBBASE_OSD)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;	

}

int webbase_packet_get_monitor(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_MONITOR	monitor;
    WEBBASE_PACKET	   packet;	
    guint packet_len;
    guint write_len;
    gchar buf[256];
#ifdef _WEBDEBUG_DISP
    g_message("%s IN", __FUNCTION__);
#endif	
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_MONITOR);
    memset(&monitor, 0x00, sizeof(WEBBASE_MONITOR));

    monitor.seq_dwell = nf_sysdb_get_uint("disp.monitor.seq_dwell");
    monitor.spot_dwell = nf_sysdb_get_uint("disp.monitor.spot_dwell");
    monitor.aspect_ratio = nf_sysdb_get_bool("disp.monitor.aspect");
    monitor.type = nf_sysdb_get_bool("disp.monitor.monitor_type");

    memcpy( packet.data, &monitor, sizeof(WEBBASE_MONITOR) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_MONITOR, sizeof(WEBBASE_MONITOR)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;	
}

int webbase_packet_set_monitor(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_MONITOR				monitor;
    WEBBASE_PACKET	   		 packet;	
    int write_len;
    guint packet_len;
#ifdef _WEBDEBUG_DISP
    g_message("%s IN",__FUNCTION__);
#endif	
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_MONITOR);

    memcpy( &packet, buff_rcv, packet_len );
    memcpy( &monitor, packet.data, sizeof(WEBBASE_MONITOR) );

    nf_sysdb_set_uint("disp.monitor.seq_dwell", monitor.seq_dwell);
    nf_sysdb_set_uint("disp.monitor.spot_dwell", monitor.spot_dwell);
    nf_sysdb_set_bool("disp.monitor.aspect", monitor.aspect_ratio);
    nf_sysdb_set_uint("disp.monitor.monitor_type", monitor.type);

    memcpy( packet.data, &monitor, sizeof(WEBBASE_MONITOR) );


    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_MONITOR, sizeof(WEBBASE_MONITOR)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;	

}

int webbase_packet_get_display_sequence(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_DISP_SEQUENCE sequence;
  WEBBASE_PACKET     packet;
  guint packet_len;
  guint write_len, i, j;
  gchar buf[256];
  gchar *pbuf;
#ifdef _WEBDEBUG_DISP
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_DISP_SEQUENCE);
  memset(&sequence, 0x00, sizeof(WEBBASE_DISP_SEQUENCE));

  sequence.mcnt = nf_sysdb_get_uint("disp.main.MCNT");
  sequence.dwell = nf_sysdb_get_uint("disp.monitor.seq_dwell");

  for (i = 0; i < sequence.mcnt ; i += 1) {
    snprintf(buf, sizeof(buf), "disp.main.M%d.name", i);
    pbuf = nf_sysdb_get_str_nocopy(buf);
    strncpy(sequence.sequence[i].name, pbuf, sizeof(sequence.sequence[i].name) - 1);

    snprintf(buf, sizeof(buf), "disp.main.M%d.creator", i);
    pbuf = nf_sysdb_get_str_nocopy(buf);
    strncpy(sequence.sequence[i].creator, pbuf, sizeof(sequence.sequence[i].creator) - 1);

    snprintf(buf, sizeof(buf), "disp.main.M%d.valid_mode", i);
    sequence.sequence[i].valid_mode = nf_sysdb_get_uint(buf);

    snprintf(buf, sizeof(buf), "disp.main.M%d.type.TCNT", i);
    sequence.sequence[i].tcnt = nf_sysdb_get_uint(buf);

    for (j = 0; j < sequence.sequence[i].tcnt ; j += 1) {
      snprintf(buf, sizeof(buf), "disp.main.M%d.type.T%d.type", i, j);
      sequence.sequence[i].type[j] = nf_sysdb_get_uint(buf);

      snprintf(buf, sizeof(buf), "disp.main.M%d.type.T%d.ch", i, j);
      pbuf = nf_sysdb_get_str_nocopy(buf);
      sequence.sequence[i].ch[j] = pbuf[0];
    }
  }

  memcpy( packet.data, &sequence, sizeof(WEBBASE_DISP_SEQUENCE) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_DISPLAY_SEQUENCE, sizeof(WEBBASE_DISP_SEQUENCE)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}
