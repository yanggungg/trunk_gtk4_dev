#include <sys/errno.h>
#include <math.h>
#include "nf_event.h"
#include "nf_common.h"
#include "nf_network.h"
#include "nf_ptz.h"
#include "nf_api_cam.h"
#include "nf_api_disk.h"
#include "nf_util_netif.h"
#include "nf_api_play.h"
#include "nf_ptz.h"
#include "scm.h"
#include "nf_sysman.h"
#include "nf_webra_def.h"

#include "nf_webra_setup_sensor_app.h"

//#define __NOT_YET__

//#define __DEBUG_WEB_SENSOR_

static void setPresetStr(const char* patt, int evtch, const char *str)
{
  char buf[128] = {0,};
  char **presets;
  guint ptzpre;
  int ch;

  if( str == NULL )
    return;

  // str 0|1|2|3|4|5|8
  presets = g_strsplit(str, "|", 16);

  for( ch=0 ; ch < 16 ; ch ++ ) {
    ptzpre = strtoul(presets[ch], NULL, 10);
    sprintf(buf, patt, evtch, ch);
    nf_sysdb_set_uint(buf, ptzpre);
  }

  g_strfreev(presets);
}

static void getPresetStr(const char* patt, int evtch, char *target)
{
  int ch;
  char buf[128] = {0,};
  char tmp[10] = {0,};
  guint ptzpre;
  char *ptr = target;

  if( target == NULL ) {
    return;
  }

  for( ch=0 ; ch < 16 ; ch ++ ) {
    sprintf(buf, patt, evtch, ch);
    ptzpre = nf_sysdb_get_uint(buf);

#ifdef __DEBUG_WEB_SENSOR_
    g_message("%s %s %d", __func__, buf, ptzpre);
#endif

    if( ch == 15 ) {
      sprintf(tmp, "%d", ptzpre);
    } else {
      sprintf(tmp, "%d|", ptzpre);
    }
    strcat(target, tmp);
  }
}

/*-----------------------------------------------------------------------------
 *  EVENT & ACTION -> ALARM OUTPUT
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_event_alarm_output(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_EVENT_ALARM_OUTPUT	alarm_output[WEB_NUM_ALARM];
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  gint ch, i;
  char buff[128];
#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(alarm_output);

  memset( alarm_output, 0x00, sizeof(alarm_output) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &alarm_output, packet.data, sizeof(alarm_output) );

  for(i = 0; i < WEB_NUM_ALARM; i++) {
    if (g_utf8_strlen(alarm_output[i].name, 64 + 4) > 16) {
      return WEBBASE_ERR_RET_INTERNAL;
    }
  }

  for (i = 0; i < WEB_NUM_ALARM; i++)
  {
    if( i <  WEB_NUM_ALARM_HI16 ) {
      ch = i;
    } else {
      ch = ( i - WEB_NUM_ALARM_HI16 ) + 16;
    }
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.arout.R%d.name", ch);
    nf_sysdb_set_str(buff, alarm_output[i].name);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.arout.R%d.op_type", ch);
    nf_sysdb_set_bool(buff, alarm_output[i].op_type);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.arout.R%d.duration", ch);
    nf_sysdb_set_int(buff, alarm_output[i].duration);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.arout.R%d.sched", ch);
    nf_sysdb_set_str(buff, alarm_output[i].sched);

#ifdef __DEBUG_WEB_SENSOR_
    g_message("%s alarm_output[%d].name[%s]", __FUNCTION__, ch,alarm_output[i].name);
    g_message("%s alarm_output[%d].sched[%s]", __FUNCTION__, ch,alarm_output[i].sched);
    g_message("%s alarm_output[%d].duration[%d]", __FUNCTION__, ch,alarm_output[i].duration);
#endif
  }

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_EVENT_ALARM_OUTPUT, sizeof(alarm_output)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_event_alarm_output(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_EVENT_ALARM_OUTPUT	alarm_output[WEB_NUM_ALARM];
	WEBBASE_PACKET	   packet;
	guint packet_len;
	guint write_len;
	gint ch, i;
	char buff[128];
#ifdef __DEBUG_WEB_SENSOR_
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(alarm_output);
	memset(alarm_output, 0x00, sizeof(alarm_output));

	for (i = 0; i < WEB_NUM_ALARM ; i++)
	{
                if( i <  WEB_NUM_ALARM_HI16 ) {
                    ch = i;
                } else {
                    ch = ( i - WEB_NUM_ALARM_HI16 ) + 16;
                }
		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "act.arout.R%d.name", ch);
                snprintf(alarm_output[i].name, sizeof(alarm_output[i].name),
                        nf_sysdb_get_str_nocopy(buff));

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "act.arout.R%d.relay_type", ch);
		alarm_output[i].relay_type= nf_sysdb_get_bool(buff);

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "act.arout.R%d.op_type", ch);
		alarm_output[i].op_type= nf_sysdb_get_bool(buff);

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "act.arout.R%d.duration", ch);
		alarm_output[i].duration= nf_sysdb_get_int(buff);

		memset(buff, 0, sizeof(buff));
		snprintf(buff, sizeof(buff), "act.arout.R%d.sched", ch);
		snprintf(alarm_output[i].sched, sizeof(alarm_output[i].sched),
                    nf_sysdb_get_str_nocopy(buff));

	}

	memcpy( packet.data, &alarm_output, sizeof(alarm_output) );

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_EVENT_ALARM_OUTPUT, sizeof(alarm_output)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;

}


/*-----------------------------------------------------------------------------
 *  EVENT & ACTION -> Notification
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_event_notifi(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_EVENT_NOTIFI	notifi;
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  char buff[128];
  int i;
#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_EVENT_NOTIFI);

  memset( &notifi, 0x00, sizeof(WEBBASE_EVENT_NOTIFI) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &notifi, packet.data, sizeof(WEBBASE_EVENT_NOTIFI) );

  nf_sysdb_set_int("act.event.buzzer.duration", notifi.buzzer.duration);
  nf_sysdb_set_uint("act.event.display.vpopup.duration", notifi.display.vpopup_duration);
  nf_sysdb_set_uint("act.event.display.vpopup.multi", notifi.display.vpopup_multi);
  nf_sysdb_set_bool("act.event.display.vpopup.spot", notifi.display.vpopup_spot);

#if 0 // sysdb may be changed
  nf_sysdb_set_uint("act.event.display.opopup.duration", notifi.display.opopup_duration);
  nf_sysdb_set_bool("act.event.display.opopup.spot", notifi.display.opopup_spot);
#else
  nf_sysdb_set_uint("act.event.display.duration.popup", notifi.display.opopup_duration);
  nf_sysdb_set_bool("act.event.display.spot.popup", notifi.display.opopup_spot);
#endif
  nf_sysdb_set_uint("act.event.email.freq", notifi.email.freq);
  nf_sysdb_set_bool("act.event.email.jpeg", notifi.email.jpeg);

#ifdef WEB_FEAT_USE_EMAIL_SERVER
  nf_sysdb_set_uint("act.event.email.serv", notifi.email.serv);
#endif
  nf_sysdb_set_uint("act.event.ACNT", notifi.email.cnt);

  for( i=0 ; i < 8 ; i++ ) {
    snprintf(buff, sizeof(buff), "act.event.A%d.address", i);
    if( i < notifi.email.cnt ) {
      nf_sysdb_set_str(buff, notifi.email.address[i]);
    } else {
      nf_sysdb_set_str(buff, "");
    }
  }

#ifdef WEB_FEAT_USE_FTP_SETTING
  nf_sysdb_set_uint("act.event.ftp.dir_mode", notifi.ftp.dir_mode);
  nf_sysdb_set_str("act.event.ftp.dir_path", notifi.ftp.dir_path);
  nf_sysdb_set_uint("act.event.ftp.fname_mode", notifi.ftp.fname_mode);
  nf_sysdb_set_str("act.event.ftp.fname_prefix", notifi.ftp.fname_prefix);
  nf_sysdb_set_uint("act.event.ftp.weblink", notifi.ftp.weblink);
  nf_sysdb_set_uint("act.event.ftp.freq", notifi.ftp.freq);
  nf_sysdb_set_bool("act.event.ftp.jpeg", notifi.ftp.jpeg);
  nf_sysdb_set_str("act.event.ftp.host", notifi.ftp.host);
  nf_sysdb_set_uint("act.event.ftp.port", notifi.ftp.port);
  nf_sysdb_set_str("act.event.ftp.username", notifi.ftp.username);
  nf_sysdb_set_str("act.event.ftp.passwd", notifi.ftp.passwd);
#endif

#ifdef WEB_FEAT_USE_SMS_SETTING
  nf_sysdb_set_str("act.event.sms.server", notifi.sms.server);
  nf_sysdb_set_str("act.event.sms.appid", notifi.sms.appid);
  nf_sysdb_set_str("act.event.sms.user", notifi.sms.user);
  nf_sysdb_set_str("act.event.sms.password", notifi.sms.password);
  nf_sysdb_set_uint("act.event.sms.sched_from", notifi.sms.sched_from);
  nf_sysdb_set_uint("act.event.sms.sched_to", notifi.sms.sched_to);
  nf_sysdb_set_uint("act.event.sms.count", notifi.sms.count);
  nf_sysdb_set_uint("act.event.sms.security", notifi.sms.security);
#endif

#if WEB_FEAT_USE_SEQURINET == 1
  nf_sysdb_set_uint("act.event.mobilepush.freq", notifi.push.freq);
  nf_sysdb_set_uint("act.event.mobilepush.pushservice", notifi.push.pushservice);
#endif

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_EVENT_NOTIFI, sizeof(WEBBASE_EVENT_NOTIFI)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_event_notifi(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_EVENT_NOTIFI	notifi;
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  char buff[128];
  int i;
#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_EVENT_NOTIFI);
  memset(&notifi, 0x00, sizeof(WEBBASE_EVENT_NOTIFI));

  notifi.buzzer.duration = nf_sysdb_get_int("act.event.buzzer.duration");
  g_message("buzzer duration=%d\n", notifi.buzzer.duration);
  notifi.display.vpopup_duration = nf_sysdb_get_uint("act.event.display.vpopup.duration");
  notifi.display.vpopup_multi = nf_sysdb_get_uint("act.event.display.vpopup.multi");
  notifi.display.vpopup_spot = nf_sysdb_get_bool("act.event.display.vpopup.spot");

#if 0 // sysdb may be changed
  notifi.display.opopup_duration = nf_sysdb_get_uint("act.event.display.opopup.duration");
  notifi.display.opopup_spot = nf_sysdb_get_bool("act.event.display.opopup.spot");
#else
  notifi.display.opopup_duration = nf_sysdb_get_uint("act.event.display.duration.popup");
  notifi.display.opopup_spot = nf_sysdb_get_bool("act.event.display.spot.popup");
#endif
  notifi.email.freq = nf_sysdb_get_uint("act.event.email.freq");
  notifi.email.jpeg = nf_sysdb_get_bool("act.event.email.jpeg");
#ifdef WEB_FEAT_USE_EMAIL_SERVER
  notifi.email.serv = nf_sysdb_get_uint("act.event.email.serv");
#endif
  notifi.email.cnt = nf_sysdb_get_uint("act.event.ACNT");

  for( i=0 ; i < 8 ; i++ ) {
    snprintf(buff, sizeof(buff), "act.event.A%d.address", i);
    snprintf(notifi.email.address[i], sizeof(notifi.email.address[i]),
        "%s", nf_sysdb_get_str_nocopy(buff));
  }

#ifdef WEB_FEAT_USE_FTP_SETTING
  notifi.ftp.dir_mode = nf_sysdb_get_uint("act.event.ftp.dir_mode");
  snprintf(notifi.ftp.dir_path, sizeof(notifi.ftp.dir_path),
          "%s", nf_sysdb_get_str_nocopy("act.event.ftp.dir_path"));
  notifi.ftp.fname_mode = nf_sysdb_get_uint("act.event.ftp.fname_mode");
  snprintf(notifi.ftp.fname_prefix, sizeof(notifi.ftp.fname_prefix),
            "%s", nf_sysdb_get_str_nocopy("act.event.ftp.fname_prefix"));
  notifi.ftp.weblink = nf_sysdb_get_uint("act.event.ftp.weblink");
  notifi.ftp.freq = nf_sysdb_get_uint("act.event.ftp.freq");
  notifi.ftp.jpeg = nf_sysdb_get_bool("act.event.ftp.jpeg");
  snprintf(notifi.ftp.host, sizeof(notifi.ftp.host),
            "%s", nf_sysdb_get_str_nocopy("act.event.ftp.host"));
  notifi.ftp.port = nf_sysdb_get_uint("act.event.ftp.port");
  snprintf(notifi.ftp.username, sizeof(notifi.ftp.username),
            "%s", nf_sysdb_get_str_nocopy("act.event.ftp.username"));
  snprintf(notifi.ftp.passwd, sizeof(notifi.ftp.passwd),
            "%s", nf_sysdb_get_str_nocopy("act.event.ftp.passwd"));
#endif

#ifdef WEB_FEAT_USE_SMS_SETTING
  snprintf(notifi.sms.server, sizeof(notifi.sms.server),
            "%s", nf_sysdb_get_str_nocopy("act.event.sms.server"));
  snprintf(notifi.sms.appid, sizeof(notifi.sms.appid),
            "%s", nf_sysdb_get_str_nocopy("act.event.sms.appid"));
  snprintf(notifi.sms.user, sizeof(notifi.sms.user),
            "%s", nf_sysdb_get_str_nocopy("act.event.sms.user"));
  snprintf(notifi.sms.password, sizeof(notifi.sms.password),
            "%s", nf_sysdb_get_str_nocopy("act.event.sms.password"));
  notifi.sms.sched_from = nf_sysdb_get_uint("act.event.sms.sched_from");
  notifi.sms.sched_to = nf_sysdb_get_uint("act.event.sms.sched_to");
  notifi.sms.count = nf_sysdb_get_uint("act.event.sms.count");
  notifi.sms.security = nf_sysdb_get_uint("act.event.sms.security");
#endif

#if WEB_FEAT_USE_SEQURINET == 1
  notifi.push.freq = nf_sysdb_get_uint("act.event.mobilepush.freq");
  notifi.push.pushservice = nf_sysdb_get_uint("act.event.mobilepush.pushservice");
#endif

  memcpy( packet.data, &notifi, sizeof(WEBBASE_EVENT_NOTIFI) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_EVENT_NOTIFI, sizeof(WEBBASE_EVENT_NOTIFI)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;

}

int webbase_packet_test_event_ftp(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_EVENT_FTP  ftp;
  WEBBASE_PACKET     packet;
  FTP_INFO_T ftpInfo;
  FTP_CODE_E testResult;
  guint packet_len;

#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_EVENT_FTP);
  memset( &ftp, 0x00, sizeof(WEBBASE_EVENT_FTP) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &ftp, packet.data, sizeof(WEBBASE_EVENT_FTP) );
  memset(&ftpInfo, 0x00, sizeof(FTP_INFO_T));
  memset(&testResult, 0x00, sizeof(FTP_CODE_E));

  strcpy(ftpInfo.server, ftp.server);
  ftpInfo.port = ftp.port;
  strcpy(ftpInfo.user,   ftp.user);
  strcpy(ftpInfo.passwd, ftp.passwd);

  ftp.ret = scm_req_test_ftp(&ftpInfo, IRET_SCM_TST_FTP);

  memcpy( packet.data, &ftp, sizeof(WEBBASE_EVENT_FTP) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_TEST_EVENT_FTP, sizeof(WEBBASE_EVENT_FTP)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

#ifdef WEB_FEAT_USE_SMS_SETTING
  int
webbase_packet_test_event_sms(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEB_SMS_TEST sms;
  WEBBASE_PACKET packet;
  SMS_SERVER_T server;
  SMS_RECEIVER_T receiver;
  guint packet_len;

  int ret;

#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEB_SMS_TEST);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &sms, packet.data, sizeof(WEB_SMS_TEST) );
  memset(&server, 0x00, sizeof(SMS_SERVER_T));
  memset(&receiver, 0x00, sizeof(SMS_RECEIVER_T));

  strcpy(server.server, sms.server);
  strcpy(server.appid, sms.appid);
  strcpy(server.user, sms.user);
  strcpy(server.password, sms.password);
  strcpy(receiver.number, sms.number);

  g_message("------------------");
  g_message("------------------");
  g_message("sms test msg called");
  g_message("server : %s", server.server);
  g_message("appid : %s", server.appid);
  g_message("user : %s", server.user);
  g_message("password : %s", server.password);
  g_message("number : %s", receiver.number);

  sms.ret = scm_test_sms(&server, &receiver);
  g_message("ret : %d", sms.ret);

  g_message("------------------");
  g_message("------------------");

  memcpy( packet.data, &sms, sizeof(WEB_SMS_TEST) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_TEST_EVENT_SMS, sizeof(WEB_SMS_TEST)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}
#endif //WEB_FEAT_USE_SMS_SETTING

/*-----------------------------------------------------------------------------
 *  EVENT & ACTION -> ALARM SENSOR
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_event_alarm_sensor(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_EVENT_SENSOR	alarm_sensor[WEB_NUM_SENSOR];
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  gint ch, i, p;
  char buff[128];
#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(alarm_sensor);
  memset( alarm_sensor, 0, sizeof(alarm_sensor) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &alarm_sensor, packet.data, sizeof(alarm_sensor) );

  for(i = 0; i < WEB_NUM_SENSOR; i++) {
    if (g_utf8_strlen(alarm_sensor[i].name, 64 + 4) > 16) {
      return WEBBASE_ERR_RET_INTERNAL;
    }
  }

  for (i=0 ; i < WEB_NUM_SENSOR ; i++) {
    if( i < WEB_NUM_SENSOR_HI16 ) {
      ch = i;
    } else {
      ch = (i - WEB_NUM_SENSOR_HI16) + 16;
    }

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "alarm.sensor.S%d.name", ch);
    nf_sysdb_set_str(buff, alarm_sensor[i].name);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "alarm.sensor.S%d.op_type", ch);
    nf_sysdb_set_bool(buff, alarm_sensor[i].op_type);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.lcamera", ch);
    nf_sysdb_set_str(buff, alarm_sensor[i].lcamera);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.arout", ch);
    nf_sysdb_set_str(buff, alarm_sensor[i].arout);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.buzzer", ch);
    nf_sysdb_set_bool(buff, alarm_sensor[i].buzzer);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.vpopup", ch);
    nf_sysdb_set_bool(buff, alarm_sensor[i].vpopup);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.opopup", ch);
    nf_sysdb_set_bool(buff, alarm_sensor[i].opopup);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.email", ch);
    nf_sysdb_set_bool(buff, alarm_sensor[i].email);

#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.ftp", ch);
    nf_sysdb_set_bool(buff, alarm_sensor[i].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.mobile", ch);
    nf_sysdb_set_bool(buff, alarm_sensor[i].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.mobilepush", ch);
    nf_sysdb_set_bool(buff, alarm_sensor[i].mobilepush);
#endif
#if WEB_FEAT_USE_PTZPRESET
    // ptz preset
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.preset", ch);
    nf_sysdb_set_bool(buff, alarm_sensor[i].usePtz);

    for(p=0 ; p < NUM_ACTIVE_CH; p++ ) {
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "act.sensor.S%d.cam.C%d.preset_num", ch, p);
      nf_sysdb_set_uint(buff, alarm_sensor[i].ptzpre[p]);

#ifdef __DEBUG_WEB_SENSOR_
      g_message("%s alarm_sensor.ptzpre[%d][%d]=[%d]", __FUNCTION__, ch, p, alarm_sensor[i].ptzpre[p]);
#endif
    }
#ifdef __DEBUG_WEB_SENSOR_
    g_message("%s alarm_sensor[%d].usePreset[%d]", __FUNCTION__, ch, alarm_sensor[i].usePtz);
    g_message("%s alarm_sensor[%d].name[%s]", __FUNCTION__, ch,alarm_sensor[i].name);
    g_message("%s alarm_sensor[%d].op_type[%d]", __FUNCTION__, ch,alarm_sensor[i].op_type);
    g_message("%s alarm_sensor[%d].lcamera[%s]", __FUNCTION__, ch,alarm_sensor[i].lcamera);
    g_message("%s alarm_sensor[%d].arout[%s]", __FUNCTION__, ch,alarm_sensor[i].arout);
    g_message("%s alarm_sensor[%d].buzzer[%d]", __FUNCTION__, ch,alarm_sensor[i].buzzer);
    g_message("%s alarm_sensor[%d].vpopup[%d]", __FUNCTION__, ch,alarm_sensor[i].vpopup);
    g_message("%s alarm_sensor[%d].opopup[%d]", __FUNCTION__, ch,alarm_sensor[i].opopup);
    g_message("%s alarm_sensor[%d].email[%d]", __FUNCTION__, ch,alarm_sensor[i].email);
#endif
#endif // DVR_TYPE == DVR_TYPE_NVR
  }

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_EVENT_ALARM_SENSOR, sizeof(alarm_sensor)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_event_alarm_sensor(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_EVENT_SENSOR alarm_sensor[WEB_NUM_SENSOR];
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  gint sensor=0, ch=0, i=0, p=0;
  char buff[128];
#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(alarm_sensor);
  memset(alarm_sensor, 0x00, sizeof(alarm_sensor));

  for (i=0 ; i < WEB_NUM_SENSOR ; i++ ) {
    if( i < WEB_NUM_SENSOR_HI16 ) {
      sensor = i;
    } else {
      sensor = (i - WEB_NUM_SENSOR_HI16) + 32;
    }

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "alarm.sensor.S%d.name", sensor);
    snprintf(alarm_sensor[i].name, sizeof(alarm_sensor[i].name), "%s", nf_sysdb_get_str_nocopy(buff) );

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "alarm.sensor.S%d.op_type", sensor);
    alarm_sensor[i].op_type = nf_sysdb_get_bool(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.lcamera", sensor);
    snprintf(alarm_sensor[i].lcamera, sizeof(alarm_sensor[i].lcamera), "%s", nf_sysdb_get_str_nocopy(buff) );

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.arout", sensor);
    snprintf(alarm_sensor[i].arout, sizeof(alarm_sensor[i].arout), "%s", nf_sysdb_get_str_nocopy(buff) );

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.buzzer", sensor);
    alarm_sensor[i].buzzer = nf_sysdb_get_bool(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.vpopup", sensor);
    alarm_sensor[i].vpopup = nf_sysdb_get_bool(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.opopup", sensor);
    alarm_sensor[i].opopup = nf_sysdb_get_bool(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.email", sensor);
    alarm_sensor[i].email = nf_sysdb_get_bool(buff);

#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.ftp", sensor);
    alarm_sensor[i].ftp = nf_sysdb_get_bool(buff);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.mobile", sensor);
    alarm_sensor[i].mobile = nf_sysdb_get_bool(buff);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.mobilepush", sensor);
    alarm_sensor[i].mobilepush = nf_sysdb_get_bool(buff);
#endif
#if WEB_FEAT_USE_PTZPRESET
    // ptz preset
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.sensor.S%d.preset", sensor);
    alarm_sensor[i].usePtz = nf_sysdb_get_bool(buff);

    for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "act.sensor.S%d.cam.C%d.preset_num", sensor, ch);
      alarm_sensor[i].ptzpre[ch] = nf_sysdb_get_uint(buff);

#ifdef __DEBUG_WEB_SENSOR_
      g_message("%s alarm_sensor.ptzpre[%d][%d]=[%d]\n", __FUNCTION__, sensor, ch, alarm_sensor[i].ptzpre[p]);
#endif
    }
#endif //DVR_TYPE == DVR_TYPE_NVR

#ifdef __DEBUG_WEB_SENSOR_
    g_message("%s alarm_sensor[%d].usePreset[%d]\n", __FUNCTION__, sensor, alarm_sensor[i].usePtz);
    g_message("%s alarm_sensor[%d].name[%s]", __FUNCTION__, sensor,alarm_sensor[i].name);
    g_message("%s alarm_sensor[%d].op_type[%d]", __FUNCTION__, sensor,alarm_sensor[i].op_type);
    g_message("%s alarm_sensor[%d].lcamera[%s]", __FUNCTION__, sensor,alarm_sensor[i].lcamera);
    g_message("%s alarm_sensor[%d].arout[%s]", __FUNCTION__, sensor,alarm_sensor[i].arout);
    g_message("%s alarm_sensor[%d].buzzer[%d]", __FUNCTION__, sensor,alarm_sensor[i].buzzer);
    g_message("%s alarm_sensor[%d].vpopup[%d]", __FUNCTION__, sensor,alarm_sensor[i].vpopup);
    g_message("%s alarm_sensor[%d].opopup[%d]", __FUNCTION__, sensor,alarm_sensor[i].opopup);
    g_message("%s alarm_sensor[%d].email[%d]", __FUNCTION__, sensor,alarm_sensor[i].email);
#endif
  }

  memcpy( packet.data, &alarm_sensor, sizeof(alarm_sensor) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_EVENT_ALARM_SENSOR, sizeof(alarm_sensor)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;

}

/*-----------------------------------------------------------------------------
 *  EVENT & ACTION -> MOTION SENSOR
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_event_motion(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_EVENT_MOTION	motion[NUM_ACTIVE_CH];
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  char buff[128];
  gint ch, p;
#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(motion);

  memset( &motion, 0x00, sizeof(motion) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &motion, packet.data, sizeof(motion) );


  for (ch = 0; ch < NUM_ACTIVE_CH; ch++)
  {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.interval", ch);
    nf_sysdb_set_int(buff, motion[ch].interval);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.arout", ch);
    nf_sysdb_set_str(buff, motion[ch].arout);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.buzzer", ch);
    nf_sysdb_set_bool(buff, motion[ch].buzzer);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.vpopup", ch);
    nf_sysdb_set_bool(buff, motion[ch].vpopup);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.email", ch);
    nf_sysdb_set_bool(buff, motion[ch].email);

#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.ftp", ch);
    nf_sysdb_set_bool(buff, motion[ch].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.mobile", ch);
    nf_sysdb_set_bool(buff, motion[ch].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.mobilepush", ch);
    nf_sysdb_set_bool(buff, motion[ch].mobilepush);
#endif
#if WEB_FEAT_USE_PTZPRESET
    // ptz preset
    for(p=0 ; p < NUM_ACTIVE_CH; p++ ) {
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "act.motion.M%d.cam.C%d.preset_num", ch, p);
      nf_sysdb_set_uint(buff, motion[ch].ptzpre[p]);

    }

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.preset", ch);
    nf_sysdb_set_bool(buff, motion[ch].usePtz);
#endif // DVR_TYPE == DVR_TYPE_NVR
#ifdef __DEBUG_WEB_SENSOR_
    g_message("%s motion[%d].interval[%d]", __FUNCTION__, ch,motion[ch].interval);
    g_message("%s motion[%d].arout[%s]", __FUNCTION__, ch,motion[ch].arout);
    g_message("%s motion[%d].buzzer[%d]", __FUNCTION__, ch,motion[ch].buzzer);
    g_message("%s motion[%d].preset[%d]", __FUNCTION__, ch,motion[ch].usePtz);
#endif
  }

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_EVENT_MOTION, sizeof(motion)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_event_motion(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_EVENT_MOTION	motion[NUM_ACTIVE_CH];
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  char buff[128];
  int ch, p;

#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(motion);
  memset(&motion, 0x00, sizeof(motion));

  for (ch = 0; ch < NUM_ACTIVE_CH; ch++)
  {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.interval", ch);
    motion[ch].interval = nf_sysdb_get_int(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.arout", ch);
    snprintf(motion[ch].arout, sizeof(motion[ch].arout),
        nf_sysdb_get_str_nocopy(buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.buzzer", ch);
    motion[ch].buzzer = nf_sysdb_get_bool(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.vpopup", ch);
    motion[ch].vpopup = nf_sysdb_get_bool(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.email", ch);
    motion[ch].email = nf_sysdb_get_bool(buff);

#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.ftp", ch);
    motion[ch].ftp = nf_sysdb_get_bool(buff);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.mobile", ch);
    motion[ch].mobile = nf_sysdb_get_bool(buff);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.mobilepush", ch);
    motion[ch].mobilepush = nf_sysdb_get_bool(buff);
#endif
#if WEB_FEAT_USE_PTZPRESET
    // ptz preset
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.motion.M%d.preset", ch);
    motion[ch].usePtz = nf_sysdb_get_bool(buff);

    for( p=0 ; p < 16 ; p++ ) {
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "act.motion.M%d.cam.C%d.preset_num", ch, p);
      motion[ch].ptzpre[p] = nf_sysdb_get_uint(buff);

#ifdef __DEBUG_WEB_SENSOR_
      g_message("motion.ptzpre[%d][%d]=[%d]\n", ch, p, motion[ch].ptzpre[p]);
#endif
    }
#endif // DVR_TYPE == DVR_TYPE_NVR

#ifdef __DEBUG_WEB_SENSOR_
    g_message("%s motion[%d].interval[%d]", __FUNCTION__, ch, motion[ch].interval);
    g_message("%s motion[%d].arout[%s]", __FUNCTION__, ch, motion[ch].arout);
    g_message("%s motion[%d].buzzer[%d]", __FUNCTION__, ch, motion[ch].buzzer);
#endif
  }

  memcpy( packet.data, &motion, sizeof(motion) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_EVENT_MOTION, sizeof(motion)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;

}

/*-----------------------------------------------------------------------------
 *  EVENT & ACTION -> VIDEO LOSS
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_event_vloss(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_EVENT_VLOSS	vloss[NUM_ACTIVE_CH];
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  char buff[128];
  int ch, p;
#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(vloss);

  memset( &vloss, 0, sizeof(vloss) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &vloss, packet.data, sizeof(vloss) );

  for (ch = 0; ch < NUM_ACTIVE_CH; ch++)
  {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.arout", ch);
    nf_sysdb_set_str(buff, vloss[ch].arout);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.buzzer", ch);
    nf_sysdb_set_bool(buff, vloss[ch].buzzer);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.email", ch);
    nf_sysdb_set_bool(buff, vloss[ch].email);

#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.ftp", ch);
    nf_sysdb_set_bool(buff, vloss[ch].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.mobile", ch);
    nf_sysdb_set_bool(buff, vloss[ch].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.mobilepush", ch);
    nf_sysdb_set_bool(buff, vloss[ch].mobilepush);
#endif
#if WEB_FEAT_USE_PTZPRESET
    // ptz preset
    for(p=0 ; p < NUM_ACTIVE_CH; p++ ) {
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "act.vloss.V%d.cam.C%d.preset_num", ch, p);
      nf_sysdb_set_uint(buff, vloss[ch]. ptzpre[p]);

    }

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.preset", ch);
    nf_sysdb_set_bool(buff, vloss[ch].usePtz);
#endif // DVR_TYPE == DVR_TYPE_NVR

    //This Sentence is must be in ifdef-endif condition. (ANF4G)
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.interval", ch);
    nf_sysdb_set_int(buff, vloss[ch].vlossIgnoreInterval);
    //This Sentence is must be in ifdef-endif condition. (ANF4G)
  }

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_EVENT_VLOSS, sizeof(vloss)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_event_vloss(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_EVENT_VLOSS	vloss[NUM_ACTIVE_CH];
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  char buff[128];
  int ch, p;
#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(vloss);
  memset(&vloss, 0x00, sizeof(vloss));

  for (ch = 0; ch < NUM_ACTIVE_CH; ch++)
  {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.arout", ch);
    snprintf(vloss[ch].arout, sizeof(vloss[ch].arout), "%s",
        nf_sysdb_get_str_nocopy(buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.buzzer", ch);
    vloss[ch].buzzer = nf_sysdb_get_bool(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.email", ch);
    vloss[ch].email = nf_sysdb_get_bool(buff);
#ifdef WEB_FEAT_VLOSS_IGNORING_INTERVAL
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.interval", ch);
    vloss[ch].vlossIgnoreInterval = nf_sysdb_get_int(buff);
#endif
#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.ftp", ch);
    vloss[ch].ftp = nf_sysdb_get_bool(buff);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.mobile", ch);
    vloss[ch].mobile = nf_sysdb_get_bool(buff);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.mobilepush", ch);
    vloss[ch].mobilepush = nf_sysdb_get_bool(buff);
#endif
#if WEB_FEAT_USE_PTZPRESET
    // ptz preset
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vloss.V%d.preset", ch);
    vloss[ch].usePtz = nf_sysdb_get_bool(buff);

    for( p=0 ; p < 16 ; p++ ) {
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "act.vloss.V%d.cam.C%d.preset_num", ch, p);
      vloss[ch].ptzpre[p] = nf_sysdb_get_uint(buff);

#ifdef __DEBUG_WEB_SENSOR_
      g_message("vloss.ptzpre[%d][%d]=[%d]\n", ch, p, vloss[ch].ptzpre[p]);
#endif
    }
#endif // DVR_TYPE == DVR_TYPE_NVR

  }

  memcpy( packet.data, &vloss, sizeof(vloss) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_EVENT_VLOSS, sizeof(vloss)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;

}

/*-----------------------------------------------------------------------------
 *  EVENT & ACTION -> TAMPER EVENT
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_event_tamper(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_EVENT_TAMPER	tamper[NUM_ACTIVE_CH];
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  char buff[128];
  gint ch, p;
#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(tamper);

  memset( &tamper, 0x00, sizeof(tamper) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &tamper, packet.data, sizeof(tamper) );


  for (ch = 0; ch < NUM_ACTIVE_CH; ch++)
  {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.interval", ch);
    nf_sysdb_set_int(buff, tamper[ch].interval);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.lcamera", ch);
    nf_sysdb_set_str(buff, tamper[ch].lcamera);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.arout", ch);
    nf_sysdb_set_str(buff, tamper[ch].arout);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.buzzer", ch);
    nf_sysdb_set_bool(buff, tamper[ch].buzzer);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.vpopup", ch);
    nf_sysdb_set_bool(buff, tamper[ch].vpopup);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.email", ch);
    nf_sysdb_set_bool(buff, tamper[ch].email);

#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.ftp", ch);
    nf_sysdb_set_bool(buff, tamper[ch].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.mobile", ch);
    nf_sysdb_set_bool(buff, tamper[ch].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.mobilepush", ch);
    nf_sysdb_set_bool(buff, tamper[ch].mobilepush);
#endif
#if WEB_FEAT_USE_PTZPRESET
    // ptz preset
    for(p=0 ; p < NUM_ACTIVE_CH; p++ ) {
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "act.tamper.T%d.cam.C%d.preset_num", ch, p);
      nf_sysdb_set_uint(buff, tamper[ch].ptzpre[p]);

    }

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.preset", ch);
    nf_sysdb_set_bool(buff, tamper[ch].usePtz);
#endif // DVR_TYPE == DVR_TYPE_NVR
#ifdef __DEBUG_WEB_SENSOR_
    g_message("%s tamper[%d].interval[%d]", __FUNCTION__, ch,tamper[ch].interval);
    g_message("%s tamper[%d].arout[%s]", __FUNCTION__, ch,tamper[ch].arout);
    g_message("%s tamper[%d].buzzer[%d]", __FUNCTION__, ch,tamper[ch].buzzer);
    g_message("%s tamper[%d].ftp[%d]", __FUNCTION__, ch,tamper[ch].ftp);
    g_message("%s tamper[%d].mobile[%d]", __FUNCTION__, ch,tamper[ch].mobile);
#endif
  }

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_EVENT_TAMPER, sizeof(tamper)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_event_tamper(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_EVENT_TAMPER	tamper[NUM_ACTIVE_CH];
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  char buff[128];
  int ch, p;

#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(tamper);
  memset(&tamper, 0x00, sizeof(tamper));

  for (ch = 0; ch < NUM_ACTIVE_CH; ch++)
  {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.interval", ch);
    tamper[ch].interval = nf_sysdb_get_int(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.lcamera", ch);
    snprintf(tamper[ch].lcamera, sizeof(tamper[ch].lcamera),
        nf_sysdb_get_str_nocopy(buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.arout", ch);
    snprintf(tamper[ch].arout, sizeof(tamper[ch].arout),
        nf_sysdb_get_str_nocopy(buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.buzzer", ch);
    tamper[ch].buzzer = nf_sysdb_get_bool(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.vpopup", ch);
    tamper[ch].vpopup = nf_sysdb_get_bool(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.email", ch);
    tamper[ch].email = nf_sysdb_get_bool(buff);

#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.ftp", ch);
    tamper[ch].ftp = nf_sysdb_get_bool(buff);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.mobile", ch);
    tamper[ch].mobile = nf_sysdb_get_bool(buff);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.mobilepush", ch);
    tamper[ch].mobilepush = nf_sysdb_get_bool(buff);
#endif
#if WEB_FEAT_USE_PTZPRESET
    // ptz preset
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.tamper.T%d.preset", ch);
    tamper[ch].usePtz = nf_sysdb_get_bool(buff);

    for( p=0 ; p < 16 ; p++ ) {
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "act.tamper.T%d.cam.C%d.preset_num", ch, p);
      tamper[ch].ptzpre[p] = nf_sysdb_get_uint(buff);

#ifdef __DEBUG_WEB_SENSOR_
      g_message("tamper.ptzpre[%d][%d]=[%d]\n", ch, p, tamper[ch].ptzpre[p]);
#endif
    }
#endif // DVR_TYPE == DVR_TYPE_NVR

#ifdef __DEBUG_WEB_SENSOR_
    g_message("%s tamper[%d].interval[%d]", __FUNCTION__, ch,tamper[ch].interval);
    g_message("%s tamper[%d].arout[%s]", __FUNCTION__, ch,tamper[ch].arout);
    g_message("%s tamper[%d].buzzer[%d]", __FUNCTION__, ch,tamper[ch].buzzer);
    g_message("%s tamper[%d].ftp[%d]", __FUNCTION__, ch,tamper[ch].ftp);
    g_message("%s tamper[%d].mobile[%d]", __FUNCTION__, ch,tamper[ch].mobile);
#endif
  }

  memcpy( packet.data, &tamper, sizeof(tamper) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_EVENT_TAMPER, sizeof(tamper)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;

}

/*-----------------------------------------------------------------------------
 *  EVENT & ACTION -> SYSTEM EVENT
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_event_system(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_EVENT_SYSTEM	system;
    WEBBASE_PACKET	   packet;
    guint packet_len;
    guint write_len;
#ifdef __DEBUG_WEB_SENSOR_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_EVENT_SYSTEM);

    memset( &system, 0x00, sizeof(WEBBASE_EVENT_SYSTEM) );
    memcpy( &packet, buff_rcv, packet_len );
    memcpy( &system, packet.data, sizeof(WEBBASE_EVENT_SYSTEM) );

    nf_sysdb_set_str ("act.sys.disk.over.arout",    system.disk_over.arout);
    nf_sysdb_set_bool("act.sys.disk.over.buzzer",   system.disk_over.buzzer);
    nf_sysdb_set_bool("act.sys.disk.over.osdpopup", system.disk_over.opopup);
    nf_sysdb_set_bool("act.sys.disk.over.email",    system.disk_over.email);

    nf_sysdb_set_str ("act.sys.disk.full.arout",    system.disk_full.arout);
    nf_sysdb_set_bool("act.sys.disk.full.buzzer",   system.disk_full.buzzer);
    nf_sysdb_set_bool("act.sys.disk.full.osdpopup", system.disk_full.opopup);
    nf_sysdb_set_bool("act.sys.disk.full.email",    system.disk_full.email);

    nf_sysdb_set_str ("act.sys.disk.exhau.arout",     system.disk_exhau.arout);
    nf_sysdb_set_bool("act.sys.disk.exhau.buzzer",    system.disk_exhau.buzzer);
    nf_sysdb_set_bool("act.sys.disk.exhau.osdpopup",  system.disk_exhau.opopup);
    nf_sysdb_set_bool("act.sys.disk.exhau.email",     system.disk_exhau.email);
    nf_sysdb_set_uint("act.sys.disk.exhau.threshold", system.disk_exhau.threshold);

    nf_sysdb_set_str ("act.sys.disk.smart.arout",     system.disk_smart.arout);
    nf_sysdb_set_bool("act.sys.disk.smart.buzzer",    system.disk_smart.buzzer);
    nf_sysdb_set_bool("act.sys.disk.smart.osdpopup",  system.disk_smart.opopup);
    nf_sysdb_set_bool("act.sys.disk.smart.email",     system.disk_smart.email);

    nf_sysdb_set_str ("act.sys.disk.nodisk.arout",    system.disk_nodisk.arout);
    nf_sysdb_set_bool("act.sys.disk.nodisk.buzzer",   system.disk_nodisk.buzzer);
    nf_sysdb_set_bool("act.sys.disk.nodisk.osdpopup", system.disk_nodisk.opopup);
    nf_sysdb_set_bool("act.sys.disk.nodisk.email",    system.disk_nodisk.email);
    nf_sysdb_set_int ("act.sys.disk.nodisk.cnt",      system.disk_nodisk.count);

    nf_sysdb_set_str ("act.sys.rec.pstart.arout",  system.rec_pstart.arout);
    nf_sysdb_set_bool("act.sys.rec.pstart.buzzer", system.rec_pstart.buzzer);
    nf_sysdb_set_bool("act.sys.rec.pstart.email",  system.rec_pstart.email);

    nf_sysdb_set_str ("act.sys.sys.booting.arout",    system.sys_booting.arout);
    nf_sysdb_set_bool("act.sys.sys.booting.buzzer",   system.sys_booting.buzzer);
    nf_sysdb_set_bool("act.sys.sys.booting.osdpopup", system.sys_booting.opopup);
    nf_sysdb_set_bool("act.sys.sys.booting.email",    system.sys_booting.email);

    nf_sysdb_set_str ("act.sys.sys.logon_fail.arout",   system.sys_logon_fail.arout);
    nf_sysdb_set_bool("act.sys.sys.logon_fail.buzzer",  system.sys_logon_fail.buzzer);
    nf_sysdb_set_bool("act.sys.sys.logon_fail.osdpopup",system.sys_logon_fail.opopup);
    nf_sysdb_set_bool("act.sys.sys.logon_fail.email",   system.sys_logon_fail.email);
    nf_sysdb_set_int ("act.sys.sys.logon_fail.cnt",     system.sys_logon_fail.count);

    nf_sysdb_set_str ("act.sys.sys.fan_fail.arout",     system.sys_fan_fail.arout);
    nf_sysdb_set_bool("act.sys.sys.fan_fail.buzzer",    system.sys_fan_fail.buzzer);
    nf_sysdb_set_bool("act.sys.sys.fan_fail.osdpopup",  system.sys_fan_fail.opopup);
    nf_sysdb_set_bool("act.sys.sys.fan_fail.email",     system.sys_fan_fail.email);

    nf_sysdb_set_str ("act.sys.sys.temper_fail.arout",    system.sys_temper_fail.arout);
    nf_sysdb_set_bool("act.sys.sys.temper_fail.buzzer",   system.sys_temper_fail.buzzer);
    nf_sysdb_set_bool("act.sys.sys.temper_fail.osdpopup", system.sys_temper_fail.opopup);
    nf_sysdb_set_bool("act.sys.sys.temper_fail.email",    system.sys_temper_fail.email);

    nf_sysdb_set_str ("act.sys.sys.poe_fail.arout",     system.sys_POE_fail.arout);
    nf_sysdb_set_bool("act.sys.sys.poe_fail.buzzer",    system.sys_POE_fail.buzzer);
    nf_sysdb_set_bool("act.sys.sys.poe_fail.osdpopup",  system.sys_POE_fail.opopup);
    nf_sysdb_set_bool("act.sys.sys.poe_fail.email",     system.sys_POE_fail.email);
    nf_sysdb_set_int ("act.sys.sys.poe_fail.threshold", system.sys_POE_fail.threshold);

    nf_sysdb_set_str ("act.sys.net.eth_trouble.arout",  system.net_eth_trouble.arout);
    nf_sysdb_set_bool("act.sys.net.eth_trouble.buzzer", system.net_eth_trouble.buzzer);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    nf_sysdb_set_bool("act.sys.net.eth_trouble.osdpopup",  system.net_eth_trouble.opopup);
#endif
    nf_sysdb_set_bool("act.sys.net.eth_trouble.email",  system.net_eth_trouble.email);

    nf_sysdb_set_str ("act.sys.net.rfail.arout",   system.net_rfail.arout);
    nf_sysdb_set_bool("act.sys.net.rfail.buzzer",  system.net_rfail.buzzer);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    nf_sysdb_set_bool("act.sys.net.rfail.osdpopup",  system.net_rfail.opopup);
#endif
    nf_sysdb_set_bool("act.sys.net.rfail.email",   system.net_rfail.email);
    nf_sysdb_set_int ("act.sys.net.rfail.cnt",     system.net_rfail.count);

    nf_sysdb_set_str ("act.sys.net.ddns_fail.arout",  system.net_ddns_fail.arout);
    nf_sysdb_set_bool("act.sys.net.ddns_fail.buzzer", system.net_ddns_fail.buzzer);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    nf_sysdb_set_bool("act.sys.net.ddns_fail.osdpopup",  system.net_ddns_fail.opopup);
#endif
    nf_sysdb_set_bool("act.sys.net.ddns_fail.email",  system.net_ddns_fail.email);
    nf_sysdb_set_int ("act.sys.net.ddns_fail.cnt",    system.net_ddns_fail.count);

#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    nf_sysdb_set_str ("act.sys.net.dhcp_fail.arout",  system.net_dhcp_fail.arout);
    nf_sysdb_set_bool("act.sys.net.dhcp_fail.buzzer", system.net_dhcp_fail.buzzer);
    nf_sysdb_set_bool("act.sys.net.dhcp_fail.osdpopup",  system.net_dhcp_fail.opopup);
    nf_sysdb_set_bool("act.sys.net.dhcp_fail.email",  system.net_dhcp_fail.email);
#endif
#ifdef WEB_FEAT_USE_FTP_SETTING
    nf_sysdb_set_bool("act.sys.disk.over.ftp",      system.disk_over.ftp);
    nf_sysdb_set_bool("act.sys.disk.full.ftp",      system.disk_full.ftp);
    nf_sysdb_set_bool("act.sys.disk.exhau.ftp",       system.disk_exhau.ftp);
    nf_sysdb_set_bool("act.sys.disk.smart.ftp",       system.disk_smart.ftp);
    nf_sysdb_set_bool("act.sys.disk.nodisk.ftp",      system.disk_nodisk.ftp);
    nf_sysdb_set_bool("act.sys.rec.pstart.ftp",    system.rec_pstart.ftp);
    nf_sysdb_set_bool("act.sys.sys.booting.ftp",      system.sys_booting.ftp);
    nf_sysdb_set_bool("act.sys.sys.logon_fail.ftp",     system.sys_logon_fail.ftp);
    nf_sysdb_set_bool("act.sys.sys.fan_fail.ftp",       system.sys_fan_fail.ftp);
    nf_sysdb_set_bool("act.sys.sys.temper_fail.ftp",      system.sys_temper_fail.ftp);
    nf_sysdb_set_bool("act.sys.sys.poe_fail.ftp",       system.sys_POE_fail.ftp);
    nf_sysdb_set_bool("act.sys.net.eth_trouble.ftp",    system.net_eth_trouble.ftp);
    nf_sysdb_set_bool("act.sys.net.rfail.ftp",     system.net_rfail.ftp);
    nf_sysdb_set_bool("act.sys.net.ddns_fail.ftp",    system.net_ddns_fail.ftp);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    nf_sysdb_set_bool("act.sys.net.dhcp_fail.ftp",    system.net_dhcp_fail.ftp);
#endif
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    nf_sysdb_set_bool("act.sys.disk.over.mobile",      system.disk_over.mobile);
    nf_sysdb_set_bool("act.sys.disk.full.mobile",      system.disk_full.mobile);
    nf_sysdb_set_bool("act.sys.disk.exhau.mobile",       system.disk_exhau.mobile);
    nf_sysdb_set_bool("act.sys.disk.smart.mobile",       system.disk_smart.mobile);
    nf_sysdb_set_bool("act.sys.disk.nodisk.mobile",      system.disk_nodisk.mobile);
    nf_sysdb_set_bool("act.sys.rec.pstart.mobile",    system.rec_pstart.mobile);
    nf_sysdb_set_bool("act.sys.sys.booting.mobile",      system.sys_booting.mobile);
    nf_sysdb_set_bool("act.sys.sys.logon_fail.mobile",     system.sys_logon_fail.mobile);
    nf_sysdb_set_bool("act.sys.sys.fan_fail.mobile",       system.sys_fan_fail.mobile);
    nf_sysdb_set_bool("act.sys.sys.temper_fail.mobile",      system.sys_temper_fail.mobile);
    nf_sysdb_set_bool("act.sys.sys.poe_fail.mobile",       system.sys_POE_fail.mobile);
    nf_sysdb_set_bool("act.sys.net.eth_trouble.mobile",    system.net_eth_trouble.mobile);
    nf_sysdb_set_bool("act.sys.net.rfail.mobile",     system.net_rfail.mobile);
    nf_sysdb_set_bool("act.sys.net.ddns_fail.mobile",    system.net_ddns_fail.mobile);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    nf_sysdb_set_bool("act.sys.net.dhcp.mobile",    system.net_dhcp_fail.mobile);
#endif
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    nf_sysdb_set_bool("act.sys.disk.over.mobilepush",      system.disk_over.mobilepush);
    nf_sysdb_set_bool("act.sys.disk.full.mobilepush",      system.disk_full.mobilepush);
    nf_sysdb_set_bool("act.sys.disk.exhau.mobilepush",       system.disk_exhau.mobilepush);
    nf_sysdb_set_bool("act.sys.disk.smart.mobilepush",       system.disk_smart.mobilepush);
    nf_sysdb_set_bool("act.sys.disk.nodisk.mobilepush",      system.disk_nodisk.mobilepush);
    nf_sysdb_set_bool("act.sys.rec.pstart.mobilepush",    system.rec_pstart.mobilepush);
    nf_sysdb_set_bool("act.sys.sys.booting.mobilepush",      system.sys_booting.mobilepush);
    nf_sysdb_set_bool("act.sys.sys.logon_fail.mobilepush",     system.sys_logon_fail.mobilepush);
    nf_sysdb_set_bool("act.sys.sys.fan_fail.mobilepush",       system.sys_fan_fail.mobilepush);
    nf_sysdb_set_bool("act.sys.sys.temper_fail.mobilepush",      system.sys_temper_fail.mobilepush);
    nf_sysdb_set_bool("act.sys.sys.poe_fail.mobilepush",       system.sys_POE_fail.mobilepush);
    nf_sysdb_set_bool("act.sys.net.eth_trouble.mobilepush",    system.net_eth_trouble.mobilepush);
    nf_sysdb_set_bool("act.sys.net.rfail.mobilepush",     system.net_rfail.mobilepush);
    nf_sysdb_set_bool("act.sys.net.ddns_fail.mobilepush",    system.net_ddns_fail.mobilepush);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    nf_sysdb_set_bool("act.sys.net.dhcp_fail.mobilepush",    system.net_dhcp_fail.mobilepush);
#endif
#endif
    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_EVENT_SYSTEM, sizeof(WEBBASE_EVENT_SYSTEM)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }
    return WEBBASE_ERR_RET_SUCCESS;
}
int webbase_packet_get_event_system(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_EVENT_SYSTEM	system;
    WEBBASE_PACKET	   packet;
    guint packet_len;
    guint write_len;
    int ain_cam=0, ain_dvr=0,
        aout_cam=0, aout_dvr=0;
#if defined(_IPX_0412M4) || defined(_IPX_0824M4) || defined(_IPX_1648M4) || defined(_IPX_0412M4E) || defined(_IPX_0824M4E) || defined(_IPX_1648M4E)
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

#ifdef __DEBUG_WEB_SENSOR_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_EVENT_SYSTEM);
    memset(&system, 0x00, sizeof(WEBBASE_EVENT_SYSTEM));

    snprintf(system.disk_over.arout, sizeof(system.disk_over.arout), "%s",
                nf_sysdb_get_str_nocopy("act.sys.disk.over.arout"));
    system.disk_over.buzzer =         nf_sysdb_get_bool("act.sys.disk.over.buzzer");
    system.disk_over.opopup =         nf_sysdb_get_bool("act.sys.disk.over.osdpopup");
    system.disk_over.email =          nf_sysdb_get_bool("act.sys.disk.over.email");

    snprintf(system.disk_full.arout, sizeof(system.disk_full.arout), "%s",
                nf_sysdb_get_str_nocopy( "act.sys.disk.full.arout"));
    system.disk_full.buzzer =         nf_sysdb_get_bool("act.sys.disk.full.buzzer");
    system.disk_full.opopup =         nf_sysdb_get_bool("act.sys.disk.full.osdpopup");
    system.disk_full.email =          nf_sysdb_get_bool("act.sys.disk.full.email");

    snprintf(system.disk_exhau.arout, sizeof(system.disk_exhau.arout), "%s",
                nf_sysdb_get_str_nocopy("act.sys.disk.exhau.arout"));
    system.disk_exhau.buzzer =        nf_sysdb_get_bool("act.sys.disk.exhau.buzzer");
    system.disk_exhau.opopup =        nf_sysdb_get_bool("act.sys.disk.exhau.osdpopup");
    system.disk_exhau.email =         nf_sysdb_get_bool("act.sys.disk.exhau.email");
    system.disk_exhau.threshold =     nf_sysdb_get_uint("act.sys.disk.exhau.threshold");

    snprintf(system.disk_smart.arout, sizeof(system.disk_smart.arout), "%s",
                nf_sysdb_get_str_nocopy("act.sys.disk.smart.arout"));
    system.disk_smart.buzzer =        nf_sysdb_get_bool("act.sys.disk.smart.buzzer");
    system.disk_smart.opopup =        nf_sysdb_get_bool("act.sys.disk.smart.osdpopup");
    system.disk_smart.email =         nf_sysdb_get_bool("act.sys.disk.smart.email");

    snprintf(system.disk_nodisk.arout, sizeof(system.disk_nodisk.arout), "%s",
                nf_sysdb_get_str_nocopy("act.sys.disk.nodisk.arout"));
    system.disk_nodisk.buzzer =       nf_sysdb_get_bool("act.sys.disk.nodisk.buzzer");
    system.disk_nodisk.opopup =       nf_sysdb_get_bool("act.sys.disk.nodisk.osdpopup");
    system.disk_nodisk.email =        nf_sysdb_get_bool("act.sys.disk.nodisk.email");
    system.disk_nodisk.count =        nf_sysdb_get_int ("act.sys.disk.nodisk.cnt");

    snprintf(system.rec_pstart.arout, sizeof(system.rec_pstart.arout), "%s",
                nf_sysdb_get_str_nocopy("act.sys.rec.pstart.arout"));
    system.rec_pstart.buzzer =        nf_sysdb_get_bool("act.sys.rec.pstart.buzzer");
    system.rec_pstart.email =         nf_sysdb_get_bool("act.sys.rec.pstart.email");

    snprintf(system.sys_booting.arout, sizeof(system.sys_booting.arout), "%s",
                nf_sysdb_get_str_nocopy("act.sys.sys.booting.arout"));
    system.sys_booting.buzzer =       nf_sysdb_get_bool("act.sys.sys.booting.buzzer");
    system.sys_booting.opopup =       nf_sysdb_get_bool("act.sys.sys.booting.osdpopup");
    system.sys_booting.email =        nf_sysdb_get_bool("act.sys.sys.booting.email");

    snprintf(system.sys_logon_fail.arout, sizeof(system.sys_logon_fail.arout), "%s",
                nf_sysdb_get_str_nocopy("act.sys.sys.logon_fail.arout"));
    system.sys_logon_fail.buzzer =    nf_sysdb_get_bool("act.sys.sys.logon_fail.buzzer");
    system.sys_logon_fail.opopup =    nf_sysdb_get_bool("act.sys.sys.logon_fail.osdpopup");
    system.sys_logon_fail.email =     nf_sysdb_get_bool("act.sys.sys.logon_fail.email");
    system.sys_logon_fail.count =     nf_sysdb_get_int ("act.sys.sys.logon_fail.cnt");

    snprintf(system.sys_fan_fail.arout, sizeof(system.sys_fan_fail.arout), "%s",
                nf_sysdb_get_str_nocopy("act.sys.sys.fan_fail.arout"));
    system.sys_fan_fail.buzzer =      nf_sysdb_get_bool("act.sys.sys.fan_fail.buzzer");
    system.sys_fan_fail.opopup =      nf_sysdb_get_bool("act.sys.sys.fan_fail.osdpopup");
    system.sys_fan_fail.email =       nf_sysdb_get_bool("act.sys.sys.fan_fail.email");

    snprintf(system.sys_temper_fail.arout, sizeof(system.sys_temper_fail.arout), "%s",
                nf_sysdb_get_str_nocopy("act.sys.sys.temper_fail.arout"));
    system.sys_temper_fail.buzzer =   nf_sysdb_get_bool("act.sys.sys.temper_fail.buzzer");
    system.sys_temper_fail.opopup =   nf_sysdb_get_bool("act.sys.sys.temper_fail.osdpopup");
    system.sys_temper_fail.email =    nf_sysdb_get_bool("act.sys.sys.temper_fail.email");

#if DVR_TYPE == DVR_TYPE_NVR
    snprintf(system.sys_POE_fail.arout, sizeof(system.sys_POE_fail.arout), "%s",
                nf_sysdb_get_str_nocopy("act.sys.sys.poe_fail.arout"));
    system.sys_POE_fail.buzzer =    nf_sysdb_get_bool("act.sys.sys.poe_fail.buzzer");
    system.sys_POE_fail.opopup =    nf_sysdb_get_bool("act.sys.sys.poe_fail.osdpopup");
    system.sys_POE_fail.email =     nf_sysdb_get_bool("act.sys.sys.poe_fail.email");
    system.sys_POE_fail.threshold =     nf_sysdb_get_int ("act.sys.sys.poe_fail.threshold");
#endif

    snprintf(system.net_eth_trouble.arout, sizeof(system.net_eth_trouble.arout), "%s",
                nf_sysdb_get_str_nocopy("act.sys.net.eth_trouble.arout"));
    system.net_eth_trouble.buzzer =   nf_sysdb_get_bool("act.sys.net.eth_trouble.buzzer");
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    system.net_eth_trouble.opopup =    nf_sysdb_get_bool("act.sys.net.eth_trouble.osdpopup");
#endif
    system.net_eth_trouble.email =    nf_sysdb_get_bool("act.sys.net.eth_trouble.email");

    snprintf(system.net_rfail.arout, sizeof(system.net_rfail.arout), "%s",
                nf_sysdb_get_str_nocopy("act.sys.net.rfail.arout"));
    system.net_rfail.buzzer =         nf_sysdb_get_bool("act.sys.net.rfail.buzzer");
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    system.net_rfail.opopup =    nf_sysdb_get_bool("act.sys.net.rfail.osdpopup");
#endif
    system.net_rfail.email =          nf_sysdb_get_bool("act.sys.net.rfail.email");
    system.net_rfail.count =          nf_sysdb_get_int ("act.sys.net.rfail.cnt");

    snprintf(system.net_ddns_fail.arout, sizeof(system.net_ddns_fail.arout), "%s",
                nf_sysdb_get_str_nocopy("act.sys.net.ddns_fail.arout"));
    system.net_ddns_fail.buzzer =     nf_sysdb_get_bool("act.sys.net.ddns_fail.buzzer");
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    system.net_ddns_fail.opopup =    nf_sysdb_get_bool("act.sys.net.ddns_fail.osdpopup");
#endif
    system.net_ddns_fail.email =      nf_sysdb_get_bool("act.sys.net.ddns_fail.email");
    system.net_ddns_fail.count =      nf_sysdb_get_int ("act.sys.net.ddns_fail.cnt");

#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    snprintf(system.net_dhcp_fail.arout, sizeof(system.net_dhcp_fail.arout), "%s",
        nf_sysdb_get_str_nocopy("act.sys.net.dhcp_fail.arout"));
    system.net_dhcp_fail.buzzer =     nf_sysdb_get_bool("act.sys.net.dhcp_fail.buzzer");
    system.net_dhcp_fail.opopup =    nf_sysdb_get_bool("act.sys.net.dhcp_fail.osdpopup");
    system.net_dhcp_fail.email =      nf_sysdb_get_bool("act.sys.net.dhcp_fail.email");
#endif
#ifdef WEB_FEAT_USE_FTP_SETTING
    system.disk_over.ftp =            nf_sysdb_get_bool("act.sys.disk.over.ftp");
    system.disk_full.ftp =            nf_sysdb_get_bool("act.sys.disk.full.ftp");
    system.disk_exhau.ftp =           nf_sysdb_get_bool("act.sys.disk.exhau.ftp");
    system.disk_smart.ftp =           nf_sysdb_get_bool("act.sys.disk.smart.ftp");
    system.disk_nodisk.ftp =          nf_sysdb_get_bool("act.sys.disk.nodisk.ftp");
    system.rec_pstart.ftp =           nf_sysdb_get_bool("act.sys.rec.pstart.ftp");
    system.sys_booting.ftp =          nf_sysdb_get_bool("act.sys.sys.booting.ftp");
    system.sys_logon_fail.ftp =       nf_sysdb_get_bool("act.sys.sys.logon_fail.ftp");
    system.sys_fan_fail.ftp =         nf_sysdb_get_bool("act.sys.sys.fan_fail.ftp");
    system.sys_temper_fail.ftp =      nf_sysdb_get_bool("act.sys.sys.temper_fail.ftp");
#if DVR_TYPE == DVR_TYPE_NVR
    system.sys_POE_fail.ftp =       nf_sysdb_get_bool("act.sys.sys.poe_fail.ftp");
#endif
    system.net_eth_trouble.ftp =      nf_sysdb_get_bool("act.sys.net.eth_trouble.ftp");
    system.net_rfail.ftp =            nf_sysdb_get_bool("act.sys.net.rfail.ftp");
    system.net_ddns_fail.ftp =        nf_sysdb_get_bool("act.sys.net.ddns_fail.ftp");
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    system.net_dhcp_fail.ftp =        nf_sysdb_get_bool("act.sys.net.dhcp_fail.ftp");
#endif
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    system.disk_over.mobile =            nf_sysdb_get_bool("act.sys.disk.over.mobile");
    system.disk_full.mobile =            nf_sysdb_get_bool("act.sys.disk.full.mobile");
    system.disk_exhau.mobile =           nf_sysdb_get_bool("act.sys.disk.exhau.mobile");
    system.disk_smart.mobile =           nf_sysdb_get_bool("act.sys.disk.smart.mobile");
    system.disk_nodisk.mobile =          nf_sysdb_get_bool("act.sys.disk.nodisk.mobile");
    system.rec_pstart.mobile =           nf_sysdb_get_bool("act.sys.rec.pstart.mobile");
    system.sys_booting.mobile =          nf_sysdb_get_bool("act.sys.sys.booting.mobile");
    system.sys_logon_fail.mobile =       nf_sysdb_get_bool("act.sys.sys.logon_fail.mobile");
    system.sys_fan_fail.mobile =         nf_sysdb_get_bool("act.sys.sys.fan_fail.mobile");
    system.sys_temper_fail.mobile =      nf_sysdb_get_bool("act.sys.sys.temper_fail.mobile");
#if DVR_TYPE == DVR_TYPE_NVR
    system.sys_POE_fail.mobile =       nf_sysdb_get_bool("act.sys.sys.poe_fail.mobile");
#endif
    system.net_eth_trouble.mobile =      nf_sysdb_get_bool("act.sys.net.eth_trouble.mobile");
    system.net_rfail.mobile =            nf_sysdb_get_bool("act.sys.net.rfail.mobile");
    system.net_ddns_fail.mobile =        nf_sysdb_get_bool("act.sys.net.ddns_fail.mobile");
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    system.net_dhcp_fail.mobile =        nf_sysdb_get_bool("act.sys.net.dhcp_fail.mobile");
#endif
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    system.disk_over.mobilepush =            nf_sysdb_get_bool("act.sys.disk.over.mobilepush");
    system.disk_full.mobilepush =            nf_sysdb_get_bool("act.sys.disk.full.mobilepush");
    system.disk_exhau.mobilepush =           nf_sysdb_get_bool("act.sys.disk.exhau.mobilepush");
    system.disk_smart.mobilepush =           nf_sysdb_get_bool("act.sys.disk.smart.mobilepush");
    system.disk_nodisk.mobilepush =          nf_sysdb_get_bool("act.sys.disk.nodisk.mobilepush");
    system.rec_pstart.mobilepush =           nf_sysdb_get_bool("act.sys.rec.pstart.mobilepush");
    system.sys_booting.mobilepush =          nf_sysdb_get_bool("act.sys.sys.booting.mobilepush");
    system.sys_logon_fail.mobilepush =       nf_sysdb_get_bool("act.sys.sys.logon_fail.mobilepush");
    system.sys_fan_fail.mobilepush =         nf_sysdb_get_bool("act.sys.sys.fan_fail.mobilepush");
    system.sys_temper_fail.mobilepush =      nf_sysdb_get_bool("act.sys.sys.temper_fail.mobilepush");
#if DVR_TYPE == DVR_TYPE_NVR
    system.sys_POE_fail.mobilepush =       nf_sysdb_get_bool("act.sys.sys.poe_fail.mobilepush");
#endif
    system.net_eth_trouble.mobilepush =      nf_sysdb_get_bool("act.sys.net.eth_trouble.mobilepush");
    system.net_rfail.mobilepush =            nf_sysdb_get_bool("act.sys.net.rfail.mobilepush");
    system.net_ddns_fail.mobilepush =        nf_sysdb_get_bool("act.sys.net.ddns_fail.mobilepush");
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    system.net_dhcp_fail.mobilepush =        nf_sysdb_get_bool("act.sys.net.dhcp_fail.mobilepush");
#endif
#endif

    //Do nothing when cam-alarm is exist.
    if(aout_cam > 0)
    {

    }
    //All cam-alarm out data is initializing to 0 when WEB_NUMBER_ALARM_CAM is 0.
    else
    {
      int i=0+aout_dvr;
      for(; i<32; i++)
      {
        system.disk_over.arout[i] = '0';
        system.disk_full.arout[i] = '0';
        system.disk_exhau.arout[i] = '0';
        system.disk_smart.arout[i] = '0';
        system.disk_nodisk.arout[i] = '0';
        system.rec_pstart.arout[i] = '0';
        system.sys_booting.arout[i] = '0';
        system.sys_logon_fail.arout[i] = '0';
        system.sys_fan_fail.arout[i] = '0';
        system.sys_temper_fail.arout[i] = '0';

        #if DVR_TYPE == DVR_TYPE_NVR
        system.sys_POE_fail.arout[i] = '0';
        #endif

        system.net_eth_trouble.arout[i] = '0';
        system.net_rfail.arout[i] = '0';
        system.net_ddns_fail.arout[i] = '0';
        #ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
        system.net_dhcp_fail.arout[i] = '0';
        #endif
      }
    }

    memcpy( packet.data, &system, sizeof(WEBBASE_EVENT_SYSTEM) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_EVENT_SYSTEM, sizeof(WEBBASE_EVENT_SYSTEM)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;

}

/*-----------------------------------------------------------------------------
 *  EVENT & ACTION -> VCA LOSS
 *-----------------------------------------------------------------------------*/
int webbase_packet_set_event_vca(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_EVENT_VCA	vca[NUM_ACTIVE_CH];
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  char buff[128];
  int ch, p;
#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(vca);

  memset( &vca, 0, sizeof(vca) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &vca, packet.data, sizeof(vca) );

  for (ch = 0; ch < NUM_ACTIVE_CH; ch++)
  {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vca.V%d.buzzer", ch);
    nf_sysdb_set_bool(buff, vca[ch].buzzer);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vca.V%d.vpopup", ch);
    nf_sysdb_set_bool(buff, vca[ch].vpopup);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vca.V%d.email", ch);
    nf_sysdb_set_bool(buff, vca[ch].email);

#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vca.V%d.ftp", ch);
    nf_sysdb_set_bool(buff, vca[ch].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vca.V%d.mobile", ch);
    nf_sysdb_set_bool(buff, vca[ch].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vca.V%d.mobilepush", ch);
    nf_sysdb_set_bool(buff, vca[ch].mobilepush);
#endif
  }

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_EVENT_VCA, sizeof(vca)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_event_vca(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_EVENT_VCA	vca[NUM_ACTIVE_CH];
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  char buff[128];
  int ch, p;
#ifdef __DEBUG_WEB_SENSOR_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(vca);
  memset(&vca, 0x00, sizeof(vca));

  for (ch = 0; ch < NUM_ACTIVE_CH; ch++)
  {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vca.V%d.buzzer", ch);
    vca[ch].buzzer = nf_sysdb_get_bool(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vca.V%d.vpopup", ch);
    vca[ch].vpopup = nf_sysdb_get_bool(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vca.V%d.email", ch);
    vca[ch].email = nf_sysdb_get_bool(buff);

#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vca.V%d.ftp", ch);
    vca[ch].ftp = nf_sysdb_get_bool(buff);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vca.V%d.mobile", ch);
    vca[ch].mobile = nf_sysdb_get_bool(buff);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "act.vca.V%d.mobilepush", ch);
    vca[ch].mobilepush = nf_sysdb_get_bool(buff);
#endif
  }

  memcpy( packet.data, &vca, sizeof(vca) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_EVENT_VCA, sizeof(vca)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;

}

///////////////////////////////////////////////////////////////////////////////
// event log
int webbase_packet_set_event_log(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
	WEBBASE_EVENT_LOG event_log;
	WEBBASE_PACKET packet;
	guint packet_len;

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(event_log);

	memset( &event_log, 0x00, sizeof(WEBBASE_EVENT_LOG) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &event_log, packet.data, sizeof(WEBBASE_EVENT_LOG));

	g_message("%s In", __FUNCTION__);

	if((event_log.channel >= 0 && event_log.channel < 16) && event_log.text != NULL)
	{
		event_log.text[strlen(event_log.text)] = '\0';
		nf_pos_log_put_manual(event_log.channel, event_log.text);
	}
	else
	{
		return WEBBASE_ERR_RET_PARAMETER;
	}

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_EVENT_LOG, sizeof(WEBBASE_EVENT_LOG)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}

///////////////////////////////////////////////////////////////////////////////
// virtual alarm
int webbase_packet_set_alarm_input_trigger(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
	WEBBASE_ALARM_INPUT_TRIGGER trigger;
	WEBBASE_PACKET packet;
	guint packet_len;
	int i=0;

	unsigned long long v_mask=0;
	unsigned long long v_mask_curr=0;
	unsigned long long alarm_curr=0;
	unsigned long long mask=0;
  unsigned long long mask_nvr=0;
	char buff[50] = {0,};

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(trigger);

	memset( &trigger, 0x00, sizeof(WEBBASE_ALARM_INPUT_TRIGGER) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &trigger, packet.data, sizeof(WEBBASE_ALARM_INPUT_TRIGGER) );

	g_message("%s In", __FUNCTION__);

    int ain_cam=0, ain_dvr=0,
    aout_cam=0, aout_dvr=0;
#if defined(_IPX_0412M4) || defined(_IPX_0824M4) || defined(_IPX_1648M4) || defined(_IPX_0412M4E) || defined(_IPX_0824M4E) || defined(_IPX_1648M4E)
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

	alarm_curr = _event_get_physical_alarm_mask();
	v_mask_curr = _event_get_virtual_alarm_mask();
	v_mask = v_mask_curr;

	for(i=0;i<NUM_ACTIVE_CH;i++)
	{
		if(trigger.cam_alarm_in[i] == '1')
		{
			if(!(v_mask_curr & (0x01ULL << i)))
			{
				v_mask |= 0x01ULL << i;
			snprintf(buff, 50 - 1, "CAM#%d Virtual Alarm Trigger", i+1);
			nf_pos_log_put_manual(i, buff);
		}
		}
		else if(trigger.cam_alarm_in[i] == '0')
		{
			if(v_mask_curr & (0x01ULL << i))
			{
				snprintf(buff, 50 - 1, "CAM#%d Virtual Alarm OFF", i+1);
				nf_pos_log_put_manual(i, buff);
				v_mask -= pow(2, i);
			}
			}
		else
		{
			// Nothing
		}
	}
	printf("\e[31m ain_drv[%d] \e[0m\n", ain_dvr);
	for(i=0;i<ain_dvr;i++)
	{
		if ( nf_sysdb_get_uint("act.event.email.al_switch") == 1 
				&& i == nf_sysdb_get_uint("act.event.email.al_switch_port")
				&& !strcmp("VIDECON", nf_sysdb_get_str_nocopy("sys.info.vendor")))
		{
			printf("\e[31m ## [%s][%d] ARM/DISARM Ignore NVR Alarm[%d] ## \e[0m\n", __FUNCTION__, __LINE__, i);
			printf("\e[31m ## arm/disarm enable[%d] port[%d] ## \e[0m\n",
				nf_sysdb_get_uint("act.event.email.al_switch"),
				nf_sysdb_get_uint("act.event.email.al_switch_port"));
			continue;
		}
		
		if(trigger.alarm_in[i] == '1')
		{
			if(!(v_mask_curr & (0x01ULL << (i + 32))))
			{
				v_mask |= 0x01ULL << (i + 32);
        snprintf(buff, 50 - 1, "NVR#%d Virtual Alarm Trigger", i+1);
        nf_pos_log_put_manual(i, buff);
      }
		}
		else if(trigger.alarm_in[i] == '0')
		{
			if(v_mask_curr & (0x01ULL << (i + 32)))
			{
				v_mask -= pow(2, (i + 32));
				snprintf(buff, 50 - 1, "NVR#%d Virtual Alarm OFF", i+1);
				nf_pos_log_put_manual(i, buff);
			}
		}
		else
		{
			// Nothing
		}
	}
	_event_set_virtual_alarm_mask(v_mask);		// _nf_event variable update

	for ( i = 0; i < NUM_ACTIVE_CH; i++ )
	{
		if ( (v_mask & (0x01ULL << i)) || (alarm_curr & (0x01ULL << i)) )
			mask |= 0x01ULL << i;
	}
	for(i = 0; i < ain_dvr ;i++)
	{
    if (NUM_ACTIVE_CH == 32) {
      if ( (v_mask & (0x01ULL << (i + 32))) || (alarm_curr & (0x01ULL << (i + 32))) )
        mask_nvr |= 0x01ULL << i;
    } else {
      if ( (v_mask & (0x01ULL << (i + 32))) || (alarm_curr & (0x01ULL << (i + 32))) )
        mask |= 0x01ULL << (i + 32);
      }
	}

	printf("\e[31m Physical[%llu] Virtual[%llu] \e[0m\n", alarm_curr, v_mask);
  if (NUM_ACTIVE_CH == 32) { 
	  printf("\e[31m CAM ALARM SET[%llu] \e[0m\n", mask);
    printf("\e[31m NVR ALARM SET[%llu] \e[0m\n", mask_nvr);
  } else {
	  printf("\e[31m ALARM SET[%llu] \e[0m\n", mask);
  }
	
  if (WEB_NUM_VIDEO_CH == 32) {
    nf_notify_fire_params(\
      "sensor", \
      (mask_nvr & 0xffffffffffff), \
      (mask & 0xffffffffffff), \
      0, \
      1 \
    );
  } else if ( ain_dvr == 16 )
		nf_notify_fire_params("sensor", (mask & 0xffffffffffff), 1, 0, 0);
	else if ( ain_dvr == 8 )
		nf_notify_fire_params("sensor", (mask & 0xffffffffff), 1, 0, 0);
	else if ( ain_dvr == 4 )
		nf_notify_fire_params("sensor", (mask & 0xfffffffff), 1, 0, 0);
	else if ( ain_dvr == 2 )
		nf_notify_fire_params("sensor", (mask & 0x3ffffffff), 1, 0, 0);
	else
		nf_notify_fire_params("sensor", (mask & 0xffffffffffff), 1, 0, 0);		// virutal alarm phyical alarm check param1

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_ALARM_INPUT_TRIGGER, sizeof(WEBBASE_ALARM_INPUT_TRIGGER)) != WEBBASE_ERR_RET_SUCCESS)
	{
	return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}
