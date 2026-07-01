#include <sys/errno.h>
#include "nf_common.h"
#include "nf_network.h"
#include "nf_ptz.h"
#include "nf_api_cam.h"
#include "nf_api_disk.h"
#include "nf_util_netif.h"
#include "nf_api_play.h"
#include "nf_ptz.h"
#include "nf_record.h"

#include "nf_webra_setup_rec_app.h"

//#define __DEBUG_WEB_REC

static gchar
_webbase_record_check_convert_size(gchar src)
{
	if ( src == 'B' || src == 'b' )
	{
		return WEBBASE_RES_NTSC_CIF;
	}
	else if ( src == 'C' || src == 'c' )
	{
		return WEBBASE_RES_NTSC_2CIF;
	}
	else if ( src == 'D' || src == 'd' )
	{
		return WEBBASE_RES_NTSC_4CIF;
	}
	if ( src == 'F' || src == 'f' )
	{
		return WEBBASE_RES_PAL_CIF;
	}
	else if ( src == 'G' || src == 'g' )
	{
		return WEBBASE_RES_PAL_2CIF;
	}
	else if ( src == 'H' || src == 'h' )
	{
		return WEBBASE_RES_PAL_4CIF;
	}
	else
	{
		return -1;
	}

}

static gchar
_webbase_record_check_convert_fps(gchar src)
{
	if ( src == 'A' || src == 'a' )
	{
		return WEBBASE_FPS_CR32;
	}
	else if ( src == 'B' || src == 'b' )
	{
		return WEBBASE_FPS_CR16;
	}
	else if ( src == 'C' || src == 'c' )
	{
		return WEBBASE_FPS_CR08;
	}
	else if ( src == 'D' || src == 'd' )
	{
		return WEBBASE_FPS_CR04;
	}
	else if ( src == 'E' || src == 'e' )
	{
		return WEBBASE_FPS_CR02;
	}
	else if ( src == 'F' || src == 'f' )
	{
		return WEBBASE_FPS_CR01;
	}
	else if ( src == 'G' || src == 'g' )
	{
		return WEBBASE_FPS_CR00;
	}
	else
	{
		return -1;
	}
}

gboolean isFpsCapable(char size, char fps)
{
#ifdef _HDI_MODEL
    if( fps == 'A' ) {
        if( size == 'Q' || size == 'R' ) {
            return 1;
        } else {
            return 0;
        }
    }
#else
    return 1;
#endif
}

#define VALIDATE_RECSET(size, fps) do { \
  if( !validate_recset(size, fps) ) { \
    g_message("%s %d, rec invalid [%s] [%s]", __func__, __LINE__, size, fps); \
    return WEBBASE_ERR_RET_REC_INVALID;\
  } \
} while(0)

gboolean validate_recset(gchar *size16, gchar *fps16)
{
#if defined(_HDI_0412)
  int ch;

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    if( HDI_CAMTYPE_MASK & (1<<ch) ) {
      // HD Channel
      if( size16[ch] != 'R' && size16[ch] != 'Q' ) {
        if( fps16[ch] == 'A' ) {
          return FALSE;
        }
      }
    }
  }
#elif defined(_HDY_0818) || defined(_HDY_1618)
  int ch;

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    if( HDI_CAMTYPE_MASK & (1<<ch) ) {
      // HD Channel
      if( size16[ch] != 'R' && size16[ch] != 'Q' ) {
        if( fps16[ch] != 'E' && fps16[ch] != 'F' ) {
          return FALSE;
        }
      }
    }
  }
#endif
  return TRUE;
}

gchar* getRecsetByChannel(gchar *recsetByDay, gchar *newRecSet, int ch)
{
  int i;
  gchar *ptr;
  gchar newStr[25] = {0,};

  if( strlen(recsetByDay) < 384 ) {
    return -1;
  }

  ptr = recsetByDay + (ch * 24);

  for( i=0 ; i < 24 ; i++ ) {
    newStr[i] = *ptr;
    ptr ++;
  }

  memcpy(newRecSet, newStr, sizeof(newStr));

  return 0;

}

int getRecsetByHour(gchar *recsetByDay, gchar *newRecSet, int hour)
{
  int i;
  gchar *ptr;
  gchar newStr[17] = {0,};

  if( strlen(recsetByDay) < 384 ) {
    return -1;
  }

  ptr = recsetByDay + hour;

  for( i=0 ; i < 16 ; i++ ) {
    newStr[i] = *ptr;
    ptr += 24;
  }

  memcpy(newRecSet, newStr, sizeof(newStr));

  return 0;
}

/*-----------------------------------------------------------------------------
 *  RECORDING->OPERATION MODE
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_rec_operation(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_OPERATION	oper;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_OPERATION);

	memset( &oper, 0, sizeof(WEBBASE_REC_OPERATION) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &oper, packet.data, sizeof(WEBBASE_REC_OPERATION) );

        VALIDATE_RECSET(oper.motion.size, oper.motion.fps);
        VALIDATE_RECSET(oper.alarm.size, oper.alarm.fps);
        VALIDATE_RECSET(oper.motion_alarm.size, oper.motion_alarm.fps);
        VALIDATE_RECSET(oper.intensive_m.normal.size, oper.intensive_m.normal.fps);
        VALIDATE_RECSET(oper.intensive_m.alarm.size, oper.intensive_m.alarm.fps);
        VALIDATE_RECSET(oper.intensive_a.normal.size, oper.intensive_a.normal.fps);
        VALIDATE_RECSET(oper.intensive_a.alarm.size, oper.intensive_a.alarm.fps);
        VALIDATE_RECSET(oper.intensive_ma.normal.size, oper.intensive_ma.normal.fps);
        VALIDATE_RECSET(oper.intensive_ma.alarm.size, oper.intensive_ma.alarm.fps);

	nf_sysdb_set_uint("rec.mode", oper.rec_mode);
	nf_sysdb_set_uint("rec.priority_mode", oper.hd_priority);
	nf_sysdb_set_uint("rec.auto_config", oper.auto_config);
	nf_sysdb_set_uint("rec.sched_mode", oper.sched_mode);
	nf_sysdb_set_uint("rec.pre_rec_time", oper.pre_rec_time);
	nf_sysdb_set_uint("rec.post_rec_time", oper.post_rec_time);
	nf_sysdb_set_uint("rec.panic_time", oper.panic_time);
  nf_sysdb_set_uint("rec.bitrate_control", oper.bitrate);

        /*  RECORD AUTOMATIC */
        nf_sysdb_set_str("rec.auto.motion.size", oper.motion.size);
        nf_sysdb_set_str("rec.auto.motion.fps", oper.motion.fps);
        nf_sysdb_set_str("rec.auto.motion.quality", oper.motion.quality);
        nf_sysdb_set_str("rec.auto.motion.audio", oper.motion.audio);

        nf_sysdb_set_str("rec.auto.alarm.size", oper.alarm.size);
        nf_sysdb_set_str("rec.auto.alarm.fps", oper.alarm.fps);
        nf_sysdb_set_str("rec.auto.alarm.quality", oper.alarm.quality);
        nf_sysdb_set_str("rec.auto.alarm.audio", oper.alarm.audio);

        nf_sysdb_set_str("rec.auto.motion_alarm.size", oper.motion_alarm.size);
        nf_sysdb_set_str("rec.auto.motion_alarm.fps", oper.motion_alarm.fps);
        nf_sysdb_set_str("rec.auto.motion_alarm.quality", oper.motion_alarm.quality);
        nf_sysdb_set_str("rec.auto.motion_alarm.audio", oper.motion_alarm.audio);

        /*  INTENSIVE MOTION RECORD */
        nf_sysdb_set_str("rec.auto.m_intensive.normal.size", oper.intensive_m.normal.size);
        nf_sysdb_set_str("rec.auto.m_intensive.normal.fps", oper.intensive_m.normal.fps);
        nf_sysdb_set_str("rec.auto.m_intensive.normal.quality", oper.intensive_m.normal.quality);
        nf_sysdb_set_str("rec.auto.m_intensive.motion.size", oper.intensive_m.alarm.size);
        nf_sysdb_set_str("rec.auto.m_intensive.motion.fps", oper.intensive_m.alarm.fps);
        nf_sysdb_set_str("rec.auto.m_intensive.motion.quality", oper.intensive_m.alarm.quality);
        nf_sysdb_set_str("rec.auto.m_intensive.audio", oper.intensive_m.normal.audio);

        /*  INTENSIVE ALARM RECORD */
        nf_sysdb_set_str("rec.auto.a_intensive.normal.size", oper.intensive_a.normal.size);
        nf_sysdb_set_str("rec.auto.a_intensive.normal.fps", oper.intensive_a.normal.fps);
        nf_sysdb_set_str("rec.auto.a_intensive.normal.quality", oper.intensive_a.normal.quality);
        nf_sysdb_set_str("rec.auto.a_intensive.alarm.size", oper.intensive_a.alarm.size);
        nf_sysdb_set_str("rec.auto.a_intensive.alarm.fps", oper.intensive_a.alarm.fps);
        nf_sysdb_set_str("rec.auto.a_intensive.alarm.quality", oper.intensive_a.alarm.quality);
        nf_sysdb_set_str("rec.auto.a_intensive.audio", oper.intensive_a.normal.audio);

        /*  INTENSIVE MA RECORD */
        nf_sysdb_set_str("rec.auto.ma_intensive.normal.size", oper.intensive_ma.normal.size);
        nf_sysdb_set_str("rec.auto.ma_intensive.normal.fps", oper.intensive_ma.normal.fps);
        nf_sysdb_set_str("rec.auto.ma_intensive.normal.quality", oper.intensive_ma.normal.quality);
        nf_sysdb_set_str("rec.auto.ma_intensive.motion_alarm.size", oper.intensive_ma.alarm.size);
        nf_sysdb_set_str("rec.auto.ma_intensive.motion_alarm.fps", oper.intensive_ma.alarm.fps);
        nf_sysdb_set_str("rec.auto.ma_intensive.motion_alarm.quality", oper.intensive_ma.alarm.quality);
        nf_sysdb_set_str("rec.auto.ma_intensive.audio", oper.intensive_ma.normal.audio);

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RECORD_OPERATION, sizeof(WEBBASE_REC_OPERATION)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}
int webbase_packet_get_rec_operation(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_OPERATION	oper;
	WEBBASE_PACKET	   packet;

	guint packet_len;
	guint write_len;

        guint i;
        gchar buf[30];

#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_OPERATION);
	memset(&oper, 0x00, sizeof(WEBBASE_REC_OPERATION));

	oper.rec_mode = nf_sysdb_get_uint("rec.mode");
	oper.hd_priority = nf_sysdb_get_uint("rec.priority_mode");
	oper.auto_config = nf_sysdb_get_uint("rec.auto_config");
	oper.sched_mode = nf_sysdb_get_uint("rec.sched_mode");
	oper.pre_rec_time = nf_sysdb_get_uint("rec.pre_rec_time");
	oper.post_rec_time = nf_sysdb_get_uint("rec.post_rec_time");
	oper.panic_time = nf_sysdb_get_uint("rec.panic_time");
  oper.bitrate = nf_sysdb_get_uint("rec.bitrate_control");

        snprintf( oper.motion.size, sizeof(oper.motion.size),
                nf_sysdb_get_str_nocopy("rec.auto.motion.size") );
        snprintf( oper.motion.fps, sizeof(oper.motion.fps),
                nf_sysdb_get_str_nocopy("rec.auto.motion.fps") );
        snprintf( oper.motion.quality, sizeof(oper.motion.quality),
                nf_sysdb_get_str_nocopy("rec.auto.motion.quality") );
        snprintf( oper.motion.audio, sizeof(oper.motion.audio),
                nf_sysdb_get_str_nocopy("rec.auto.motion.audio") );

        snprintf( oper.alarm.size, sizeof(oper.alarm.size),
                nf_sysdb_get_str_nocopy("rec.auto.alarm.size") );
        snprintf( oper.alarm.fps, sizeof(oper.alarm.fps),
                nf_sysdb_get_str_nocopy("rec.auto.alarm.fps") );
        snprintf( oper.alarm.quality, sizeof(oper.alarm.quality),
                nf_sysdb_get_str_nocopy("rec.auto.alarm.quality") );
        snprintf( oper.alarm.audio, sizeof(oper.alarm.audio),
                nf_sysdb_get_str_nocopy("rec.auto.alarm.audio") );

        snprintf( oper.motion_alarm.size, sizeof(oper.motion_alarm.size),
                nf_sysdb_get_str_nocopy("rec.auto.motion_alarm.size") );
        snprintf( oper.motion_alarm.fps, sizeof(oper.motion_alarm.fps),
                nf_sysdb_get_str_nocopy("rec.auto.motion_alarm.fps") );
        snprintf( oper.motion_alarm.quality, sizeof(oper.motion_alarm.quality),
                nf_sysdb_get_str_nocopy("rec.auto.motion_alarm.quality") );
        snprintf( oper.motion_alarm.audio, sizeof(oper.motion_alarm.audio),
                nf_sysdb_get_str_nocopy("rec.auto.motion_alarm.audio") );

        /*  INTENSIVE MOTION RECORD */
        snprintf( oper.intensive_m.normal.size, sizeof(oper.intensive_m.normal.size),
                nf_sysdb_get_str_nocopy("rec.auto.m_intensive.normal.size") );
        snprintf( oper.intensive_m.normal.fps, sizeof(oper.intensive_m.normal.fps),
                nf_sysdb_get_str_nocopy("rec.auto.m_intensive.normal.fps") );
        snprintf( oper.intensive_m.normal.quality, sizeof(oper.intensive_m.normal.quality),
                nf_sysdb_get_str_nocopy("rec.auto.m_intensive.normal.quality") );

        snprintf( oper.intensive_m.alarm.size, sizeof(oper.intensive_m.alarm.size),
                nf_sysdb_get_str_nocopy("rec.auto.m_intensive.motion.size") );
        snprintf( oper.intensive_m.alarm.fps, sizeof(oper.intensive_m.alarm.fps),
                nf_sysdb_get_str_nocopy("rec.auto.m_intensive.motion.fps") );
        snprintf( oper.intensive_m.alarm.quality, sizeof(oper.intensive_m.alarm.quality),
                nf_sysdb_get_str_nocopy("rec.auto.m_intensive.motion.quality") );

        snprintf( oper.intensive_m.normal.audio, sizeof(oper.intensive_m.normal.audio),
                nf_sysdb_get_str_nocopy("rec.auto.m_intensive.audio") );

        /*  INTENSIVE ALARM RECORD */
        snprintf( oper.intensive_a.normal.size, sizeof(oper.intensive_a.normal.size),
                nf_sysdb_get_str_nocopy("rec.auto.a_intensive.normal.size") );
        snprintf( oper.intensive_a.normal.fps, sizeof(oper.intensive_a.normal.fps),
                nf_sysdb_get_str_nocopy("rec.auto.a_intensive.normal.fps") );
        snprintf( oper.intensive_a.normal.quality, sizeof(oper.intensive_a.normal.quality),
                nf_sysdb_get_str_nocopy("rec.auto.a_intensive.normal.quality") );

        snprintf( oper.intensive_a.alarm.size, sizeof(oper.intensive_a.alarm.size),
                nf_sysdb_get_str_nocopy("rec.auto.a_intensive.alarm.size") );
        snprintf( oper.intensive_a.alarm.fps, sizeof(oper.intensive_a.alarm.fps),
                nf_sysdb_get_str_nocopy("rec.auto.a_intensive.alarm.fps") );
        snprintf( oper.intensive_a.alarm.quality, sizeof(oper.intensive_a.alarm.quality),
                nf_sysdb_get_str_nocopy("rec.auto.a_intensive.alarm.quality") );

        snprintf( oper.intensive_a.normal.audio, sizeof(oper.intensive_a.normal.audio),
                nf_sysdb_get_str_nocopy("rec.auto.a_intensive.audio") );

        /*  INTENSIVE MOTION/ALARM RECORD */
        snprintf( oper.intensive_ma.normal.size, sizeof(oper.intensive_ma.normal.size),
                nf_sysdb_get_str_nocopy("rec.auto.ma_intensive.normal.size") );
        snprintf( oper.intensive_ma.normal.fps, sizeof(oper.intensive_ma.normal.fps),
                nf_sysdb_get_str_nocopy("rec.auto.ma_intensive.normal.fps") );
        snprintf( oper.intensive_ma.normal.quality, sizeof(oper.intensive_ma.normal.quality),
                nf_sysdb_get_str_nocopy("rec.auto.ma_intensive.normal.quality") );

        snprintf( oper.intensive_ma.alarm.size, sizeof(oper.intensive_ma.alarm.size),
                nf_sysdb_get_str_nocopy("rec.auto.ma_intensive.motion_alarm.size") );
        snprintf( oper.intensive_ma.alarm.fps, sizeof(oper.intensive_ma.alarm.fps),
                nf_sysdb_get_str_nocopy("rec.auto.ma_intensive.motion_alarm.fps") );
        snprintf( oper.intensive_ma.alarm.quality, sizeof(oper.intensive_ma.alarm.quality),
                nf_sysdb_get_str_nocopy("rec.auto.ma_intensive.motion_alarm.quality") );

        snprintf( oper.intensive_ma.normal.audio, sizeof(oper.intensive_ma.normal.audio),
                nf_sysdb_get_str_nocopy("rec.auto.ma_intensive.audio") );

	memcpy( packet.data, &oper, sizeof(WEBBASE_REC_OPERATION) );

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_RECORD_OPERATION, sizeof(WEBBASE_REC_OPERATION)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}

/*-----------------------------------------------------------------------------
 *  RECORD->CONTINUOUS RECORDING
 *-----------------------------------------------------------------------------*/
/*  chcha */
int webbase_packet_set_rec_continuous_day(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM	alarm;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
        int   h;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_ALARM);

	memset( &alarm, 0, sizeof(WEBBASE_REC_ALARM) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &alarm, packet.data, sizeof(WEBBASE_REC_ALARM) );

        for( h=0 ; h < 24 ; h++ ) {
          gchar size16[17], fps16[17];
          getRecsetByHour( alarm.size, size16, h);
          getRecsetByHour( alarm.fps, fps16, h);

          VALIDATE_RECSET(size16, fps16);
        }

	nf_sysdb_set_str("rec.continuous.C7.size", alarm.size);
	nf_sysdb_set_str("rec.continuous.C7.fps", alarm.fps);
	nf_sysdb_set_str("rec.continuous.C7.quality", alarm.quality);
	nf_sysdb_set_str("rec.continuous.C7.audio", alarm.audio);

	nf_sysdb_set_str("rec.continuous.C7.mode", alarm.mode);

#ifdef __DEBUG_WEB_REC
        g_message("mode[%s]", alarm.mode);
#endif

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RECORD_CONTINUOUS_DAY, sizeof(WEBBASE_REC_ALARM)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_rec_continuous_weekly(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM	alarm[7];
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
	char buff[128];
	gint ch;
        int h;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(alarm);

	memset( &alarm, 0, sizeof(alarm) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &alarm, packet.data, sizeof(alarm) );

	for (ch = 0; ch < 7; ch++)
	{
            for( h=0 ; h < 24 ; h++ ) {
              gchar size16[17], fps16[17];
              getRecsetByHour( alarm[ch].size, size16, h);
              getRecsetByHour( alarm[ch].fps, fps16, h);

              VALIDATE_RECSET(size16, fps16);
            }

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.continuous.C%d.size", ch);
		nf_sysdb_set_str(buff, alarm[ch].size);
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.continuous.C%d.fps", ch);
		nf_sysdb_set_str(buff, alarm[ch].fps);
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.continuous.C%d.quality", ch);
		nf_sysdb_set_str(buff, alarm[ch].quality);
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.continuous.C%d.audio", ch);
		nf_sysdb_set_str(buff, alarm[ch].audio);

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.continuous.C%d.mode", ch);
		nf_sysdb_set_str(buff, alarm[ch].mode);
	}
	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RECORD_CONTINUOUS_WEEKLY, sizeof(alarm)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_rec_continuous(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM_GET	getalarm;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
	guint vstype;
	char buff[128];
	gint ch;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_ALARM_GET);
	memset(&getalarm, 0x00, sizeof(WEBBASE_REC_ALARM_GET));

	for (ch = 0; ch < 9; ch++)
	{
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.continuous.C%d.size", ch);
		snprintf(getalarm.alarm[ch].size,sizeof(getalarm.alarm[ch].size), nf_sysdb_get_str_nocopy(buff));

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.continuous.C%d.fps", ch);
		snprintf(getalarm.alarm[ch].fps,sizeof(getalarm.alarm[ch].fps), nf_sysdb_get_str_nocopy(buff));

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.continuous.C%d.quality", ch);
		snprintf(getalarm.alarm[ch].quality,sizeof(getalarm.alarm[ch].quality), nf_sysdb_get_str_nocopy(buff));

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.continuous.C%d.audio", ch);
		snprintf(getalarm.alarm[ch].audio,sizeof(getalarm.alarm[ch].audio), nf_sysdb_get_str_nocopy(buff));

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.continuous.C%d.mode", ch);
		snprintf(getalarm.alarm[ch].mode,sizeof(getalarm.alarm[ch].mode), nf_sysdb_get_str_nocopy(buff));
	}
	nf_sig_type_get(&vstype);
	if (vstype)
	{
		snprintf(getalarm.mode.videotype, sizeof(getalarm.mode.videotype), "PAL");
	}
	else
	{
		snprintf(getalarm.mode.videotype, sizeof(getalarm.mode.videotype), "NTSC");
	}

	getalarm.mode.rec_mode = nf_sysdb_get_uint("rec.mode");
	getalarm.mode.schedule = nf_sysdb_get_uint("rec.sched_mode");

	memcpy( packet.data, &getalarm, sizeof(WEBBASE_REC_ALARM_GET) );

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_RECORD_CONTINUOUS, sizeof(WEBBASE_REC_ALARM_GET)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;

}

/*-----------------------------------------------------------------------------
 *  RECORDING->MOTION RECORDING
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_rec_motion_day(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM	alarm;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
        int   h;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_ALARM);

	memset( &alarm, 0, sizeof(WEBBASE_REC_ALARM) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &alarm, packet.data, sizeof(WEBBASE_REC_ALARM) );

        for( h=0 ; h < 24 ; h++ ) {
          gchar size16[17], fps16[17];
          getRecsetByHour( alarm.size, size16, h);
          getRecsetByHour( alarm.fps, fps16, h);

          VALIDATE_RECSET(size16, fps16);
        }

	nf_sysdb_set_str("rec.motion.M7.size", alarm.size);
	nf_sysdb_set_str("rec.motion.M7.fps", alarm.fps);
	nf_sysdb_set_str("rec.motion.M7.quality", alarm.quality);
	nf_sysdb_set_str("rec.motion.M7.audio", alarm.audio);

	nf_sysdb_set_str("rec.motion.M7.mode", alarm.mode);

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RECORD_MOTION_DAY, sizeof(WEBBASE_REC_ALARM)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_rec_motion_weekly(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM	alarm[7];
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
	char buff[128];
	gint ch;
        int   h;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(alarm);

	memset( &alarm, 0, sizeof(alarm) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &alarm, packet.data, sizeof(alarm) );

	for (ch = 0; ch < 7; ch++)
	{
            for( h=0 ; h < 24 ; h++ ) {
              gchar size16[17], fps16[17];
              getRecsetByHour( alarm[ch].size, size16, h);
              getRecsetByHour( alarm[ch].fps, fps16, h);

              VALIDATE_RECSET(size16, fps16);
            }

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.motion.M%d.size", ch);
		nf_sysdb_set_str(buff, alarm[ch].size);
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.motion.M%d.fps", ch);
		nf_sysdb_set_str(buff, alarm[ch].fps);
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.motion.M%d.quality", ch);
		nf_sysdb_set_str(buff, alarm[ch].quality);
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.motion.M%d.audio", ch);
		nf_sysdb_set_str(buff, alarm[ch].audio);

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.motion.M%d.mode", ch);
		nf_sysdb_set_str(buff, alarm[ch].mode);
	}
	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RECORD_MOTION_WEEKLY, sizeof(alarm)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_rec_motion(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM_GET	getalarm;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
	guint vstype;
	char buff[128];
	gint ch;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_ALARM_GET);
	memset(&getalarm, 0x00, sizeof(WEBBASE_REC_ALARM_GET));

	for (ch = 0; ch < 9; ch++)
	{
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.motion.M%d.size", ch);
		snprintf(getalarm.alarm[ch].size,sizeof(getalarm.alarm[ch].size), nf_sysdb_get_str_nocopy(buff));
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.motion.M%d.fps", ch);
		snprintf(getalarm.alarm[ch].fps,sizeof(getalarm.alarm[ch].fps), nf_sysdb_get_str_nocopy(buff));
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.motion.M%d.quality", ch);
		snprintf(getalarm.alarm[ch].quality,sizeof(getalarm.alarm[ch].quality), nf_sysdb_get_str_nocopy(buff));
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.motion.M%d.audio", ch);
		snprintf(getalarm.alarm[ch].audio,sizeof(getalarm.alarm[ch].audio), nf_sysdb_get_str_nocopy(buff));

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.motion.M%d.mode", ch);
		snprintf(getalarm.alarm[ch].mode,sizeof(getalarm.alarm[ch].mode), nf_sysdb_get_str_nocopy(buff));
	}
	nf_sig_type_get(&vstype);
	if (vstype)
	{
		snprintf(getalarm.mode.videotype, sizeof(getalarm.mode.videotype), "PAL");
	}
	else
	{
		snprintf(getalarm.mode.videotype, sizeof(getalarm.mode.videotype), "NTSC");
	}

	getalarm.mode.rec_mode = nf_sysdb_get_uint("rec.mode");
	getalarm.mode.schedule = nf_sysdb_get_uint("rec.sched_mode");

	memcpy( packet.data, &getalarm, sizeof(WEBBASE_REC_ALARM_GET) );

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_RECORD_MOTION, sizeof(WEBBASE_REC_ALARM_GET)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;

}


int webbase_packet_set_rec_motion_actday(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM_ACT_MODE	alarm;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_ALARM_ACT_MODE);

	memset( &alarm, 0, sizeof(WEBBASE_REC_ALARM_ACT_MODE) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &alarm, packet.data, sizeof(WEBBASE_REC_ALARM_ACT_MODE) );

	nf_sysdb_set_str("rec.motion.M7.mode", alarm.mode);

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RECORD_MOTION_ACTDAY, sizeof(WEBBASE_REC_ALARM_ACT_MODE)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_rec_motion_actweekly(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM_ACT_MODE	alarm[7];
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
	char buff[128];
	gint ch;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(alarm);

	memset( &alarm, 0, sizeof(alarm) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &alarm, packet.data, sizeof(alarm) );

	for (ch = 0; ch < 7; ch++)
	{
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.motion.M%d.mode", ch);
		nf_sysdb_set_str(buff, alarm[ch].mode);
	}

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RECORD_MOTION_ACTWEEKLY, sizeof(alarm)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_rec_motion_act(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM_ACT_GET	getalarm;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
	guint vstype;
	char buff[128];
	gint ch;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_ALARM_ACT_GET);
	memset(&getalarm, 0x00, sizeof(WEBBASE_REC_ALARM_ACT_GET));

	for (ch = 0; ch < 9; ch++)
	{
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.motion.M%d.mode", ch);
		snprintf(getalarm.alarm[ch].mode,sizeof(getalarm.alarm[ch].mode), nf_sysdb_get_str_nocopy(buff));
	}

	getalarm.mode.schedule = nf_sysdb_get_uint("rec.sched_mode");

	memcpy( packet.data, &getalarm, sizeof(WEBBASE_REC_ALARM_ACT_GET) );

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_RECORD_MOTION_ACT, sizeof(WEBBASE_REC_ALARM_ACT_GET)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}

/*-----------------------------------------------------------------------------
 *  RECORDING->ALARM RECORDING
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_rec_alarm_day(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM	alarm;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
        int   h;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_ALARM);

	memset( &alarm, 0, sizeof(WEBBASE_REC_ALARM) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &alarm, packet.data, sizeof(WEBBASE_REC_ALARM) );

        for( h=0 ; h < 24 ; h++ ) {
          gchar size16[17], fps16[17];
          getRecsetByHour( alarm.size, size16, h);
          getRecsetByHour( alarm.fps, fps16, h);

          VALIDATE_RECSET(size16, fps16);
        }

	nf_sysdb_set_str("rec.alarm.A7.size", alarm.size);
	nf_sysdb_set_str("rec.alarm.A7.fps", alarm.fps);
	nf_sysdb_set_str("rec.alarm.A7.quality", alarm.quality);
	nf_sysdb_set_str("rec.alarm.A7.audio", alarm.audio);

	nf_sysdb_set_str("rec.alarm.A7.mode", alarm.mode);

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RECORD_ALARM_DAY, sizeof(WEBBASE_REC_ALARM)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_rec_alarm_weekly(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM	alarm[7];
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
	char buff[128];
	gint ch;
        int  h;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(alarm);

	memset( &alarm, 0, sizeof(alarm) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &alarm, packet.data, sizeof(alarm) );

	for (ch = 0; ch < 7; ch++)
	{
            for( h=0 ; h < 24 ; h++ ) {
              gchar size16[17], fps16[17];
              getRecsetByHour( alarm[ch].size, size16, h);
              getRecsetByHour( alarm[ch].fps, fps16, h);

              VALIDATE_RECSET(size16, fps16);
            }

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.alarm.A%d.size", ch);
		nf_sysdb_set_str(buff, alarm[ch].size);
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.alarm.A%d.fps", ch);
		nf_sysdb_set_str(buff, alarm[ch].fps);
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.alarm.A%d.quality", ch);
		nf_sysdb_set_str(buff, alarm[ch].quality);
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.alarm.A%d.audio", ch);
		nf_sysdb_set_str(buff, alarm[ch].audio);

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.alarm.A%d.mode", ch);
		nf_sysdb_set_str(buff, alarm[ch].mode);
	}
	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RECORD_ALARM_WEEKLY, sizeof(alarm)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_rec_alarm(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM_GET	getalarm;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
	guint vstype;
	char buff[128];
	gint ch;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_ALARM_GET);
	memset(&getalarm, 0x00, sizeof(WEBBASE_REC_ALARM_GET));

	for (ch = 0; ch < 9; ch++)
	{
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.alarm.A%d.size", ch);
		snprintf(getalarm.alarm[ch].size,sizeof(getalarm.alarm[ch].size), nf_sysdb_get_str_nocopy(buff));
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.alarm.A%d.fps", ch);
		snprintf(getalarm.alarm[ch].fps,sizeof(getalarm.alarm[ch].fps), nf_sysdb_get_str_nocopy(buff));
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.alarm.A%d.quality", ch);
		snprintf(getalarm.alarm[ch].quality,sizeof(getalarm.alarm[ch].quality), nf_sysdb_get_str_nocopy(buff));
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.alarm.A%d.audio", ch);
		snprintf(getalarm.alarm[ch].audio,sizeof(getalarm.alarm[ch].audio), nf_sysdb_get_str_nocopy(buff));

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.alarm.A%d.mode", ch);
		snprintf(getalarm.alarm[ch].mode,sizeof(getalarm.alarm[ch].mode), nf_sysdb_get_str_nocopy(buff));
	}
	nf_sig_type_get(&vstype);
	if (vstype)
	{
		snprintf(getalarm.mode.videotype, sizeof(getalarm.mode.videotype), "PAL");
	}
	else
	{
		snprintf(getalarm.mode.videotype, sizeof(getalarm.mode.videotype), "NTSC");
	}

	getalarm.mode.rec_mode = nf_sysdb_get_uint("rec.mode");
	getalarm.mode.schedule = nf_sysdb_get_uint("rec.sched_mode");

	memcpy( packet.data, &getalarm, sizeof(WEBBASE_REC_ALARM_GET) );

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_RECORD_ALARM, sizeof(WEBBASE_REC_ALARM_GET)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_rec_alarm_actday(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM_ACT_MODE	alarm;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_ALARM_ACT_MODE);

	memset( &alarm, 0, sizeof(WEBBASE_REC_ALARM_ACT_MODE) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &alarm, packet.data, sizeof(WEBBASE_REC_ALARM_ACT_MODE) );

	nf_sysdb_set_str("rec.alarm.A7.mode", alarm.mode);

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RECORD_ALARM_ACTDAY, sizeof(WEBBASE_REC_ALARM_ACT_MODE)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_rec_alarm_actweekly(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM_ACT_MODE	alarm[7];
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
	char buff[128];
	gint ch;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(alarm);

	memset( &alarm, 0, sizeof(alarm) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &alarm, packet.data, sizeof(alarm) );

	for (ch = 0; ch < 7; ch++)
	{
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.alarm.A%d.mode", ch);
		nf_sysdb_set_str(buff, alarm[ch].mode);
	}

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RECORD_ALARM_ACTWEEKLY, sizeof(alarm)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_rec_alarm_act(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_ALARM_ACT_GET	getalarm;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
	guint vstype;
	char buff[128];
	gint ch;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_ALARM_ACT_GET);
	memset(&getalarm, 0x00, sizeof(WEBBASE_REC_ALARM_ACT_GET));

	for (ch = 0; ch < 9; ch++)
	{
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "rec.alarm.A%d.mode", ch);
		snprintf(getalarm.alarm[ch].mode,sizeof(getalarm.alarm[ch].mode), nf_sysdb_get_str_nocopy(buff));
	}

	getalarm.mode.rec_mode = nf_sysdb_get_uint("rec.mode");
	getalarm.mode.schedule = nf_sysdb_get_uint("rec.sched_mode");

	memcpy( packet.data, &getalarm, sizeof(WEBBASE_REC_ALARM_ACT_GET) );

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_RECORD_ALARM_ACT, sizeof(WEBBASE_REC_ALARM_ACT_GET)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}



/*-----------------------------------------------------------------------------
 *  RECORDING->PANIC RECORDING
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_rec_panic(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_PANIC	panic;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
        int h;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_PANIC);

	memset( &panic, 0, sizeof(WEBBASE_REC_PANIC) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &panic, packet.data, sizeof(WEBBASE_REC_PANIC) );

        for( h=0 ; h < 24 ; h++ ) {
          VALIDATE_RECSET(panic.size, panic.fps);
        }

	nf_sysdb_set_str("rec.panic.size", panic.size);
	nf_sysdb_set_str("rec.panic.fps", panic.fps);
	nf_sysdb_set_str("rec.panic.quality", panic.quality);
	nf_sysdb_set_str("rec.panic.audio", panic.audio);

  g_message("\n\n\n\n\n\n\nsend");
	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RECORD_PANIC, sizeof(WEBBASE_REC_PANIC)) != WEBBASE_ERR_RET_SUCCESS)
	{
    g_message("\n\n\n\n\nfail!!!!!!!!\n\n\n\n\n");
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}
int webbase_packet_get_rec_panic(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_PANIC	panic;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
	guint vstype;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_PANIC);
	memset(&panic, 0x00, sizeof(WEBBASE_REC_PANIC));

	snprintf(panic.size,sizeof(panic.size), nf_sysdb_get_str_nocopy("rec.panic.size"));
	snprintf(panic.fps,sizeof(panic.fps), nf_sysdb_get_str_nocopy("rec.panic.fps"));
	snprintf(panic.quality,sizeof(panic.quality), nf_sysdb_get_str_nocopy("rec.panic.quality"));
	snprintf(panic.audio,sizeof(panic.audio), nf_sysdb_get_str_nocopy("rec.panic.audio"));

	nf_sig_type_get(&vstype);
	if (vstype)
	{
		snprintf(panic.sizetype, sizeof(panic.sizetype), "PAL");
	}
	else
	{
		snprintf(panic.sizetype, sizeof(panic.sizetype), "NTSC");
	}
	panic.rec_mode = nf_sysdb_get_uint("rec.mode");

	memcpy( packet.data, &panic, sizeof(WEBBASE_REC_PANIC) );

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_RECORD_PANIC, sizeof(WEBBASE_REC_PANIC)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}

/*-----------------------------------------------------------------------------
 *  RECORDING->NETWORK STREAMING
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_rec_net_streaming(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_PANIC	panic;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
        int h;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_PANIC);

	memset( &panic, 0, sizeof(WEBBASE_REC_PANIC) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &panic, packet.data, sizeof(WEBBASE_REC_PANIC) );

        for( h=0 ; h < 24 ; h++ ) {
          VALIDATE_RECSET(panic.size, panic.fps);
        }

	nf_sysdb_set_str("rec.netstream.size", panic.size);
	nf_sysdb_set_str("rec.netstream.fps", panic.fps);
	nf_sysdb_set_str("rec.netstream.quality", panic.quality);
	nf_sysdb_set_bool("rec.netstream.enable_stream_control", panic.stream_control);
	//nf_sysdb_set_str("rec.netstream.audio", panic.audio);

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RECORD_NET_STREAMING, sizeof(WEBBASE_REC_PANIC)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}
int webbase_packet_get_rec_net_streaming(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_REC_PANIC	panic;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
	guint vstype;
#ifdef __DEBUG_WEB_REC
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_PANIC);
	memset(&panic, 0x00, sizeof(WEBBASE_REC_PANIC));

	snprintf(panic.size,sizeof(panic.size), nf_sysdb_get_str_nocopy("rec.netstream.size"));
	snprintf(panic.fps,sizeof(panic.fps), nf_sysdb_get_str_nocopy("rec.netstream.fps"));
	snprintf(panic.quality,sizeof(panic.quality), nf_sysdb_get_str_nocopy("rec.netstream.quality"));
	panic.stream_control = nf_sysdb_get_bool("rec.netstream.enable_stream_control");
	//snprintf(panic.audio,sizeof(panic.audio), nf_sysdb_get_str_nocopy("rec.netstream.audio"));

	nf_sig_type_get(&vstype);
	if (vstype)
	{
		snprintf(panic.sizetype, sizeof(panic.sizetype), "PAL");
	}
	else
	{
		snprintf(panic.sizetype, sizeof(panic.sizetype), "NTSC");
	}
	panic.rec_mode = nf_sysdb_get_uint("rec.mode");

	memcpy( packet.data, &panic, sizeof(WEBBASE_REC_PANIC) );

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_RECORD_NET_STREAMING, sizeof(WEBBASE_REC_PANIC)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}

/*-----------------------------------------------------------------------------
 *  RECORDING->AUDIO_MAPPING
 *-----------------------------------------------------------------------------*/
#ifdef WEB_FEAT_USE_RECSETUP_AUDIOMAPPING
int webbase_packet_set_rec_audio_mapping(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_REC_AUDIO_MAPPING map;
  WEBBASE_PACKET     packet;
  guint packet_len;
  guint write_len;
#ifdef __DEBUG_WEB_REC
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_AUDIO_MAPPING);

  memset( &map, 0, sizeof(WEBBASE_REC_AUDIO_MAPPING) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &map, packet.data, sizeof(WEBBASE_REC_AUDIO_MAPPING) );

  nf_sysdb_set_str("rec.audio.audio_ch", map.audio_ch);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_RECORD_AUDIO_MAPPING, sizeof(WEBBASE_REC_AUDIO_MAPPING)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_rec_audio_mapping(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_REC_AUDIO_MAPPING map;
  WEBBASE_PACKET     packet;
  guint packet_len;
  guint write_len;
#ifdef __DEBUG_WEB_REC
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_REC_AUDIO_MAPPING);
  memset(&map, 0x00, sizeof(WEBBASE_REC_AUDIO_MAPPING));

  snprintf(map.audio_ch,sizeof(map.audio_ch), nf_sysdb_get_str_nocopy("rec.audio.audio_ch"));
  map.recmode = nf_sysdb_get_uint("rec.mode");

  memcpy( packet.data, &map, sizeof(WEBBASE_REC_AUDIO_MAPPING) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_RECORD_AUDIO_MAPPING, sizeof(WEBBASE_REC_AUDIO_MAPPING)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}
#endif // end of WEB_FEAT_USE_RECSETUP_AUDIOMAPPING
///////////////////////////////////////////////////////////////////////////////
// alarm Recording
int webbase_packet_get_rec_panic_status(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
	WEBBASE_PANIC_RECORD record;
	WEBBASE_PACKET packet;
	guint packet_len;
	g_message("%s In", __FUNCTION__);
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_ALARM_RECORD);
	memset( &record, 0x00, sizeof(WEBBASE_PANIC_RECORD) );

	if( nf_panic_record_is_set()){//panic start
		g_message("[%s %d] PANIC Record Stopped", __FUNCTION__, __LINE__);
		record.panic_record	= 1;
	}
	else{		// panic stop
		g_message("[%s %d] PANIC Record Started", __FUNCTION__, __LINE__);
		record.panic_record	= 0;
	}

	memcpy( packet.data, &record, sizeof(WEBBASE_PANIC_RECORD));

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_PANIC_RECORDING_STATUS, sizeof(WEBBASE_ALARM_RECORD)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_rec_panic_trigger(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
	WEBBASE_PANIC_RECORD record;
	WEBBASE_PACKET packet;
	guint packet_len;
	int panic_status=0;
	g_message("%s In", __FUNCTION__);
	char text[50] = {0,};

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_ALARM_RECORD);
	memset( &record, 0x00, sizeof(WEBBASE_PANIC_RECORD) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &record, packet.data, sizeof(WEBBASE_PANIC_RECORD));

	if( record.panic_record == 1 )
	{
		g_message("%s PANIC START",__FUNCTION__);
		nf_panic_record_start(NULL);
		strncpy(text, "Panic Recording Start By SDK", 50-1);
		nf_pos_log_put_manual(0, text);
	}
	else
	{
		g_message("%s PANIC STOP",__FUNCTION__);
		nf_panic_record_stop(NULL);
		strncpy(text, "Panic Recording Stop By SDK", 50-1);
		nf_pos_log_put_manual(0, text);
	}
	if(nf_panic_record_is_set())
	{
		record.panic_record = 1;
	}
	else
	{
		record.panic_record = 0;
	}

	memcpy( packet.data, &record, sizeof(WEBBASE_PANIC_RECORD));

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_PANIC_RECORDING_TRIGGER, sizeof(WEBBASE_ALARM_RECORD)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}

///////////////////////////////////////////////////////////////////////////////
// panic Recording
int webbase_packet_get_rec_alarm_status(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
	WEBBASE_ALARM_RECORD record;
	WEBBASE_PACKET packet;
	guint packet_len;
	int i=0;
	g_message("%s In", __FUNCTION__);
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_ALARM_RECORD);
	memset( &record, 0x00, sizeof(WEBBASE_ALARM_RECORD));

	for(i=0;i<NUM_ACTIVE_CH;i++)
	{
		if(nf_record_is_alarm_rec(i))
		{
			record.alarm_record[i] = '1';
		}
		else
		{
			record.alarm_record[i] = '0';
		}
	}
	record.alarm_record[NUM_ACTIVE_CH] = '\0';

	memcpy( packet.data, &record, sizeof(WEBBASE_ALARM_RECORD));

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_ALARM_RECORDING_STATUS, sizeof(WEBBASE_ALARM_RECORD)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_rec_alarm_trigger(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
	WEBBASE_ALARM_RECORD record;
	WEBBASE_PACKET packet;
	guint packet_len;
	int i=0;
	char buff[50]={0,};

	g_message("%s In", __FUNCTION__);

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_ALARM_RECORD);
	memset( &record, 0x00, sizeof(WEBBASE_ALARM_RECORD) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &record, packet.data, sizeof(WEBBASE_ALARM_RECORD));

	for(i=0;i<NUM_ACTIVE_CH;i++)
	{
		if(record.alarm_record[i] == '1')
		{
			if(!nf_record_is_alarm_rec(i))
			{
				snprintf(buff, 50 - 1, "CH#%d Alarm Recording Start by SDK", i+1);
				nf_pos_log_put_manual(i, buff);
			}
			nf_record_alarm_by_manual_event(i, 1);
		}
		else
		{
			if(nf_record_is_alarm_rec(i))
			{
				snprintf(buff, 50 - 1, "CH#%d Alarm Recording Stop by SDK", i+1);
				nf_pos_log_put_manual(i, buff);
			}
			nf_record_alarm_by_manual_event(i, 0);
		}
	}

	memcpy( packet.data, &record, sizeof(WEBBASE_ALARM_RECORD));

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_ALARM_RECORDING_TRIGGER, sizeof(WEBBASE_PANIC_RECORD)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}
