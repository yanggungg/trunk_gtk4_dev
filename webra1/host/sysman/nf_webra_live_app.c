#include <sys/errno.h>
#include "nf_common.h"
#include "nf_network.h"
#include "nf_ptz.h"
#include "nf_api_cam.h"
#include "nf_api_disk.h"
#include "nf_util_netif.h"
#include "nf_api_play.h"
#include "nf_ptz.h"
#include "nf_api_ipcam.h"
#include "nf_util_device.h"

#include "nf_action.h"
#include "scm.h"

#include "nf_webra_live_app.h"
#include "nf_webra_setup_usr_app.h"
#ifndef DMVA_IS_DUMMY
#include "ivca_def.h"
#endif

#include "iva_cntr.h"

#include "nf_api_pos_eventlog.h"
#include "nf_webra_setup_net_app.h"


int get_capability_info(WEBBASE_GET_CAPABILITY* capability) 
{
	int ch;
	NFIPCamConfInfo conf_info;
	GError **error;
	gboolean supportzoom,supportpantilt;
	char cv;
	char buff[WEBRA1_COMMON_SIZE];
	char value[WEBRA1_COMMON_SIZE];
	int ptz_addr;
	#if DVR_TYPE == DVR_TYPE_NVR

	for(ch=0; ch<WEB_NUM_VIDEO_CH; ch++) {
			
		if(nf_ipcam_get_config_info(ch,&conf_info,NULL))
		{

			cv=(char)(((int)'0')+conf_info.audio_out);
			capability->act_cam_mic[ch] = cv;
		    nf_ipcam_get_ptz_support(ch, NF_IPCAM_IMAGE_ZOOM, &supportzoom);
 		    nf_ipcam_get_ptz_support(ch, NF_IPCAM_IMAGE_PAN, &supportpantilt);	
			if((supportzoom > 0) && (supportpantilt>0)) {
				cv=(char)(((int)'0')+WEBBASE_CAP_PTZ_TYPE_DOME);

				capability->camera_type[ch] = cv;
				continue;
			}


			if(supportpantilt>0) {
				cv=(char)(((int)'0')+WEBBASE_CAP_PTZ_TYPE_PANTILT);
				capability->camera_type[ch] = cv;
				continue;
			}			
			cv=(char)(((int)'0')+WEBBASE_CAP_PTZ_TYPE_FIXED);

			capability->camera_type[ch] = cv;		
		}
		else {

			cv=(char)(((int)'0'));
			capability->camera_type[ch] = cv;		
			capability->act_cam_mic[ch] = cv;
		}
	}

	#else

	for(ch=0; ch<WEB_NUM_VIDEO_CH; ch++) {
		sprintf(buff, "cam.ptz.P%d.addr",ch);
		ptz_addr = nf_sysdb_get_uint(buff);
		if(ptz_addr != 255) {
			cv=(char)(((int)'0')+WEBBASE_CAP_PTZ_TYPE_DVR_PTZ);
		}else {
		cv=(char)(((int)'0'));
	}
		capability->camera_type[ch] = cv;


	}
		cv=(char)(((int)'0'));
		capability->act_cam_mic[0] = cv;
	#endif

  
	  
}
int webbase_packet_get_capability(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{

	WEBBASE_PACKET	   packet;

	WEBBASE_GET_CAPABILITY capability;	
    WEBBASE_NET_IPSETUP ipsetup;



	if (!webbase_get_ipsetup(&ipsetup)) {
	    return WEBBASE_ERR_RET_INTERNAL;	
	  }
	guint packet_len;

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(capability);
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &capability, packet.data, sizeof(capability) );


	int result = get_capability_info(&capability);
	sprintf(capability.stream_uri_rule0, "rtsp://%s:%d/%s#",ipsetup.ipaddress,ipsetup.rtspport,RTSP_POSTFIX_MAIN);
	sprintf(capability.stream_uri_rule1, "rtsp://%s:%d/%s#",ipsetup.ipaddress,ipsetup.rtspport,RTSP_POSTFIX_SECOND);
	memcpy( packet.data, &capability, sizeof(WEBBASE_GET_CAPABILITY) );



		
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_GET_CAPABILITY);

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAPABILITY, sizeof(WEBBASE_GET_CAPABILITY)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	

	return WEBBASE_ERR_RET_SUCCESS;
}


//#define _WEBDEBUG_LIVE

int webbase_packet_get_live_status(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_LIVE_STATUS	status;
	WEBBASE_LIVE_STATUS_TIME status_time;
	WEBBASE_PACKET	   packet;
	guint packet_len;

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_LIVE_STATUS_TIME);

	memcpy( &packet, buff_rcv, packet_len );
	memset(&status_time, 0x00, sizeof(WEBBASE_LIVE_STATUS_TIME));
	memcpy( &status_time, packet.data, sizeof(WEBBASE_LIVE_STATUS_TIME) );

	memset(&status, 0x00, sizeof(WEBBASE_LIVE_STATUS));

	status = nf_webbase_live_status_cstack_get_interval_read(status_time.interval, status_time.stime);

	memcpy( packet.data, &status, sizeof(WEBBASE_LIVE_STATUS) );

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_LIVE_STATUS);

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_LIVE_STATUS, sizeof(WEBBASE_LIVE_STATUS)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_live_ptz(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_LIVE_PTZ reqptz;
	NF_PTZ_CMD ptz_cmd;
	WEBBASE_PACKET	   packet;
	guint packet_len;
	gint ch, cmd, param0 = 0, param1 = 0;
	gboolean posstepflag = FALSE;
	gint i, tmpParam = 1;
	char buf[256];
	double speed=0;
#define _WEBDEBUG_LIVE
#ifdef _WEBDEBUG_LIVE
	g_message("%s IN", __FUNCTION__);
#endif
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_LIVE_PTZ);

	memset( &reqptz, 0x00, sizeof(WEBBASE_LIVE_PTZ) );
	memcpy( &packet, buff_rcv, packet_len );
	memcpy( &reqptz, packet.data, sizeof(WEBBASE_LIVE_PTZ) );

	g_return_val_if_fail ( reqptz.action <= WEBBASE_PTZ_CMD_NR , WEBBASE_ERR_RET_PARAMETER);

	ch = reqptz.channel;
	cmd = reqptz.action;
	param0 = reqptz.param1;
	param1 = reqptz.param2;

	g_warning("%s ch[%d] cmd[%d] param0[%d] param1[%d]", __FUNCTION__, ch, cmd, param0, param1);

	memset( &ptz_cmd, 0x00, sizeof(NF_PTZ_CMD));

	switch(cmd)
	{
		case WEBBASE_PTZ_CMD_STOP:
			cmd = NF_PTZ_CMD_STOP;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [NF_PTZ_CMD_STOP]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_PAN_LEFT:
			cmd = NF_PTZ_CMD_PAN_LEFT;
			posstepflag = TRUE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_PAN_LEFT]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_PAN_RIGHT:
			cmd = NF_PTZ_CMD_PAN_RIGHT;
			posstepflag = TRUE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_PAN_RIGHT]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_TILT_UP:
			cmd = NF_PTZ_CMD_TILT_UP;
			posstepflag = TRUE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_TILT_UP]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_TILT_DOWN:
			cmd = NF_PTZ_CMD_TILT_DOWN;
			posstepflag = TRUE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_TILT_DOWN]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_PT_LEFT_UP:
			cmd = NF_PTZ_CMD_PT_LEFTUP;
			posstepflag = TRUE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_PT_LEFT_UP]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_PT_LEFT_DOWN:
			cmd = NF_PTZ_CMD_PT_LEFTDOWN;
			posstepflag = TRUE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_PT_LEFT_DOWN]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_PT_RIGHT_UP:
			cmd = NF_PTZ_CMD_PT_RIGHTUP;
			posstepflag = TRUE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_PT_RIGHT_UP]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_PT_RIGHT_DOWN:
			cmd = NF_PTZ_CMD_PT_RIGHTDOWN;
			posstepflag = TRUE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_PT_RIGHT_DOWN]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_ZOOM_WIDE:
			cmd = NF_PTZ_CMD_ZOOM_WIDE;
			posstepflag = TRUE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_ZOOM_WIDE]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_ZOOM_TELE:
			cmd = NF_PTZ_CMD_ZOOM_TELE;
			posstepflag = TRUE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_ZOOM_TELE]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_IRIS_CLOSE:
			cmd = NF_PTZ_CMD_IRIS_CLOSE;
			posstepflag = TRUE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_IRIS_CLOSE]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_IRIS_OPEN:
			cmd = NF_PTZ_CMD_IRIS_OPEN;
			posstepflag = TRUE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_IRIS_OPEN]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_FOCUS_FAR:
			cmd = NF_PTZ_CMD_FOCUS_FAR;
			posstepflag = TRUE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_FOCUS_FAR]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_FOCUS_NEAR:
			cmd = NF_PTZ_CMD_FOCUS_NEAR;
			posstepflag = TRUE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_FOCUS_NEAR]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_SET_PRESET:
			cmd = NF_PTZ_CMD_SET_PRESET;
			posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_SET_PRESET]", __FUNCTION__);
#endif
			break;
		case WEBBASE_PTZ_CMD_GOTO_PRESET:
			cmd = NF_PTZ_CMD_GOTO_PRESET;
			posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
			g_message("%s [WEBBASE_PTZ_CMD_GOTO_PRESET]", __FUNCTION__);
#endif
			break;


/***********************************************************************
	Continuous PTZ
***********************************************************************/
#ifdef WEB_FEAT_USE_CONTINUOUS_PTZ
	case WEBBASE_PTZ_CMD_PAN_LEFT_CON:
		cmd = NF_PTZ_CMD_PAN_LEFT_CON;
		posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
		g_message("%s [WEBBASE_PTZ_CMD_PAN_LEFT_CON]", __FUNCTION__);
#endif
		break;
	case WEBBASE_PTZ_CMD_PAN_RIGHT_CON:
		cmd = NF_PTZ_CMD_PAN_RIGHT_CON;
		posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
		g_message("%s [WEBBASE_PTZ_CMD_PAN_RIGHT_CON]", __FUNCTION__);
#endif
		break;
	case WEBBASE_PTZ_CMD_TILT_UP_CON:
		cmd = NF_PTZ_CMD_TILT_UP_CON;
		posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
		g_message("%s [WEBBASE_PTZ_CMD_TILT_UP_CON]", __FUNCTION__);
#endif
		break;
	case WEBBASE_PTZ_CMD_TILT_DOWN_CON:
		cmd = NF_PTZ_CMD_TILT_DOWN_CON;
		posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
		g_message("%s [WEBBASE_PTZ_CMD_TILT_DOWN_CON]", __FUNCTION__);
#endif
		break;
	case WEBBASE_PTZ_CMD_PT_LEFT_UP_CON:
		cmd = NF_PTZ_CMD_PT_LEFTUP_CON;
		posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
		g_message("%s [WEBBASE_PTZ_CMD_PT_LEFT_UP_CON]", __FUNCTION__);
#endif
		break;
	case WEBBASE_PTZ_CMD_PT_LEFT_DOWN_CON:
		cmd = NF_PTZ_CMD_PT_LEFTDOWN_CON;
		posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
		g_message("%s [WEBBASE_PTZ_CMD_PT_LEFT_DOWN_CON]", __FUNCTION__);
#endif
		break;
	case WEBBASE_PTZ_CMD_PT_RIGHT_UP_CON:
		cmd = NF_PTZ_CMD_PT_RIGHTUP_CON;
		posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
		g_message("%s [WEBBASE_PTZ_CMD_PT_RIGHT_UP_CON]", __FUNCTION__);
#endif
		break;
	case WEBBASE_PTZ_CMD_PT_RIGHT_DOWN_CON:
		cmd = NF_PTZ_CMD_PT_RIGHTDOWN_CON;
		posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
		g_message("%s [WEBBASE_PTZ_CMD_PT_RIGHT_DOWN_CON]", __FUNCTION__);
#endif
		break;
	case WEBBASE_PTZ_CMD_ZOOM_WIDE_CON:
		cmd = NF_PTZ_CMD_ZOOM_WIDE_CON;
		posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
		g_message("%s [WEBBASE_PTZ_CMD_ZOOM_WIDE_CON]", __FUNCTION__);
#endif
		break;
	case WEBBASE_PTZ_CMD_ZOOM_TELE_CON:
		cmd = NF_PTZ_CMD_ZOOM_TELE_CON;
		posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
		g_message("%s [WEBBASE_PTZ_CMD_ZOOM_TELE_CON]", __FUNCTION__);
#endif
		break;
	case WEBBASE_PTZ_CMD_IRIS_CLOSE_CON:
		cmd = NF_PTZ_CMD_IRIS_CLOSE_CON;
		posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
		g_message("%s [WEBBASE_PTZ_CMD_IRIS_CLOSE_CON]", __FUNCTION__);
#endif
		break;
	case WEBBASE_PTZ_CMD_IRIS_OPEN_CON:
		cmd = NF_PTZ_CMD_IRIS_OPEN_CON;
		posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
		g_message("%s [WEBBASE_PTZ_CMD_IRIS_OPEN_CON]", __FUNCTION__);
#endif
		break;
	case WEBBASE_PTZ_CMD_FOCUS_FAR_CON:
		cmd = NF_PTZ_CMD_FOCUS_FAR_CON;
		posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
		g_message("%s [WEBBASE_PTZ_CMD_FOCUS_FAR_CON]", __FUNCTION__);
#endif
		break;
	case WEBBASE_PTZ_CMD_FOCUS_NEAR_CON:
		cmd = NF_PTZ_CMD_FOCUS_NEAR_CON;
		posstepflag = FALSE;
#ifdef _WEBDEBUG_LIVE
		g_message("%s [WEBBASE_PTZ_CMD_FOCUS_NEAR_CON]", __FUNCTION__);
#endif
		break;
#endif


		default : break;
	}
	ptz_cmd.ch = ch;
	ptz_cmd.cmd = cmd;
#ifdef WEB_FEAT_USE_CONTINUOUS_PTZ
	if ( (cmd == NF_PTZ_CMD_SET_PRESET) || (cmd == NF_PTZ_CMD_GOTO_PRESET) || (cmd >= WEBBASE_PTZ_CMD_PAN_LEFT_CON && cmd <= NF_PTZ_CMD_FOCUS_FAR_CON))
	{
	  ptz_cmd.params[0] = param0;
	}
	else
	{
	  ptz_cmd.params[0] = 0;
	}
#else
	if ( (cmd == NF_PTZ_CMD_SET_PRESET) || (cmd == NF_PTZ_CMD_GOTO_PRESET) )
	{
	  ptz_cmd.params[0] = param0;
	}
	else
	{
	  ptz_cmd.params[0] = 0;
	}
#endif

	ptz_cmd.params[1] = param1;
#ifdef _WEBDEBUG_LIVE
	g_message("%s ch[%d] cmd[%d] param0[%d] param1[%d]", __FUNCTION__, ch, cmd, param0, param1);
#endif

	if((cmd >= NF_PTZ_CMD_PAN_LEFT_CON && cmd <= NF_PTZ_CMD_ZOOM_TELE_CON) 
	|| (cmd >= NF_PTZ_CMD_PT_LEFTUP_CON && cmd <= NF_PTZ_CMD_PT_RIGHTDOWN_CON)
	|| (cmd >= NF_PTZ_CMD_PAN_LEFT && cmd <= NF_PTZ_CMD_ZOOM_TELE)
	|| (cmd >= NF_PTZ_CMD_PT_LEFTUP && cmd <= NF_PTZ_CMD_PT_RIGHTDOWN))
	{
		if(ptz_cmd.params[0] >= 51){
			speed = ((double)ptz_cmd.params[0] / 25.5) * 10;
			ptz_cmd.params[0] = (int)speed;
		}
		else if(ptz_cmd.params[0] >= 0 && ptz_cmd.params[0] < 51){
			ptz_cmd.params[0] = 10;
		}
	}

	if ( posstepflag == TRUE )
	{
	  tmpParam = 1;
	  memset(buf, 0, sizeof(buf));
	  snprintf(buf, sizeof(buf), "cam.ptz.P%d.pt_spd", ch);
	  ptz_cmd.params[0] = nf_sysdb_get_uint(buf);
	  tmpParam *= param0;
	  ptz_cmd.cmd = cmd;

	  for ( i = 0; i < tmpParam; i++)
	  {
	    if(nf_ptz_cmd( &ptz_cmd) == FALSE)
	    {
	      break;
	    }
	  }
	  for(i=0;i<5;i++)
	  {
	    ptz_cmd.cmd = NF_PTZ_CMD_STOP;
	    nf_ptz_cmd( &ptz_cmd);
	  }
	}
	else
	{
	  nf_ptz_cmd( &ptz_cmd);
	}

	packet_len = sizeof(WEBBASE_HEADER);

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_LIVE_PTZ, 0) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}

static gboolean _webbase_eventlog_convert( NF_LOG_DATA *log_data, NF_LOG_DATA_OLD *old_data)
{
	GTimeVal tval;
        NF_POS_LOG_DATA *pos_log;

  #ifndef DMVA_IS_DUMMY
	ivca_rule_event_t *event;
  #endif
	g_return_val_if_fail ( log_data != NULL, 0);
	g_return_val_if_fail ( old_data != NULL, 0);

	GUINT64_TO_GTIMEVAL( log_data->timestamp, tval);

	old_data->timestamp		= tval.tv_sec;

	old_data->type			= log_data->type;
	old_data->param1		= log_data->param1;
	old_data->param2		= log_data->param2;
	old_data->log_id		= log_data->log_id;

  #ifndef DMVA_IS_DUMMY
  	if(old_data->type == LT_VCA){
      event = (ivca_rule_event_t *)&(log_data->text);
      sprintf(old_data->text, "%d",event->type);
  	} else if(old_data->type == LT_SYSTEM_POS){
          pos_log = (NF_POS_LOG_DATA *) & (log_data->text);
          sprintf(old_data->text, "%s", pos_log -> Text.text);
        } else {
	//strncpy(old_data->text, log_data->text, sizeof(log_data->text)-1 );
          snprintf(old_data->text, sizeof(old_data->text)-1, log_data->text);
          old_data->text[sizeof(old_data->text)-1] = '\0';
	}
  #else
        if(old_data->type == LT_SYSTEM_POS){
          pos_log = (NF_POS_LOG_DATA *) & (log_data->text);
          sprintf(old_data->text, "%s", pos_log -> Text.text);
        } else {
	  snprintf(old_data->text, sizeof(old_data->text)-1, log_data->text);
          old_data->text[sizeof(old_data->text)-1] = '\0';
        }
  #endif
	return 1;
}


int webbase_packet_get_live_log(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_PACKET	   packet;
	WEBBASE_LIVE_LOG   *log_data = NULL;
	gint	send_size=0, data_size=0;
	gint i, j;
	guint packet_len;

	char buff[ SIZE_LOG_BUFF ];

	memset(buff, 0x00, sizeof(buff));

	int	*result_count = (int *)&buff[0];
	WEBBASE_SEARCH_LOG_DST *logTimedst = (WEBBASE_SEARCH_LOG_DST *)&buff[sizeof(int)];
	NF_LOG_RESULT_HEADER	*header = (NF_LOG_RESULT_HEADER	*)&buff[sizeof(int)+sizeof(WEBBASE_SEARCH_LOG_DST)];
	NF_LOG_DATA_OLD	*elem_old = (NF_LOG_DATA_OLD *)&buff[sizeof(int)+sizeof(WEBBASE_SEARCH_LOG_DST)+sizeof(NF_LOG_RESULT_HEADER)];

	//g_message("%s IN", __FUNCTION__);

	memset(&packet, 0x00, sizeof(packet));

	log_data = nf_webbase_live_log_pop();

	if (log_data == NULL)
	{
		header->result_count = 0;
	}
	else
	{
		header->result_count = log_data->log_cnt;
	}

	int tmpdston = nf_sysdb_get_bool("sys.date.daylight");
	for( i = 0, j = 0 ; i < header->result_count; i++)
	{
		if(log_data->buff[i]->type == LT_SYSTEM_DEBUG)
		{
                  g_message("%s LT_SYSTEM_DEBUG skip", __func__);
                  continue;
                }

		_webbase_eventlog_convert( log_data->buff[i], &elem_old[j]);
		logTimedst->dston[j] = tmpdston;

	        j++;
#ifdef __SUPPORT_POS__
		if(elem_old[i].type == LT_SYSTEM_POS)
		{
			NF_POS_LOG_DATA *pos_log = (NF_POS_LOG_DATA *)log_data->buff[i]->text;
			memset(elem_old[i].text, 0, sizeof(elem_old[i].text));

			if(pos_log->pos_log_type == NF_POS_LOG_TYPE_ITEM) {
				g_snprintf(elem_old[i].text, sizeof(elem_old[i].text), "%s %.02f x %d = %.02f",
						pos_log->Item.name, pos_log->Item.price/100.0f, pos_log->Item.qty, pos_log->Item.sum/100.0f);
			}
			else if(pos_log->pos_log_type == NF_POS_LOG_TYPE_TOTAL) {
				g_snprintf(elem_old[i].text, sizeof(elem_old[i].text), "TOTAL %.02f", pos_log->Total.total/100.0f);
			}
			else {
				g_snprintf(elem_old[i].text, sizeof(elem_old[i].text), "invalid pos log");
			}
		}
#endif
        }

        header->result_count = j;

	data_size = header->result_count * sizeof(NF_LOG_DATA_OLD);
	send_size = sizeof(int) + sizeof(WEBBASE_SEARCH_LOG_DST) + sizeof(NF_LOG_RESULT_HEADER) + data_size;

	*result_count = header->result_count;

        g_message("%s result_count[%d]([%d])", __FUNCTION__, *result_count, i);

	memcpy( packet.data, buff, send_size );

	packet_len = sizeof(WEBBASE_HEADER) + send_size;

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_LIVE_LOG, send_size) != WEBBASE_ERR_RET_SUCCESS)
	{
		g_warning("%s nf_webbase_send() error!", __FUNCTION__);
		return WEBBASE_ERR_RET_INTERNAL;
	}

	if ( header->result_count )
	{
		nf_webbase_live_log_push(log_data);
	}

	if (log_data != NULL)
	{
		g_free(log_data);
	}

//	g_message("%s OUT", __FUNCTION__);

	return WEBBASE_ERR_RET_SUCCESS;
}



int webbase_packet_set_live_alarm(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_LIVE_ALARM	alarm;
	WEBBASE_PACKET		packet;
	guint				packet_len;

	//g_message("%s", __FUNCTION__);

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_LIVE_ALARM);

	memset(&alarm, 0x00, sizeof(WEBBASE_LIVE_ALARM));
	memcpy(&packet, buff_rcv, packet_len);
	memcpy(&alarm, packet.data, sizeof(WEBBASE_LIVE_ALARM));

	g_message("\n\n\n\nchannel : %d", alarm.channel);
	g_message("     on : %d", alarm.on);
	g_message("  relay : %d\n\n\n\n", alarm.relay);

	if (alarm.channel < 0 || alarm.channel >= NUM_ALARM)
	{
    return WEBBASE_ERR_RET_PARAMETER;
	}
	if (alarm.on != 0 && alarm.on != 1)
  {
    return WEBBASE_ERR_RET_PARAMETER;
  }

	if (alarm.on == 0) {
		//g_print("ALARM OFF !!! (channel: %d)\n", alarm.channel);
#if defined(ENABLE_SENSOR_IPCAM)
	  if (alarm.relay == 0){
	    nf_dev_relay_ch_off_ipcam(alarm.channel);
	  } else if (alarm.relay == 1) {
	    nf_dev_relay_off(alarm.channel);
	  }
#else
	  nf_dev_relay_off(alarm.channel);
#endif
	}
	else if (alarm.on == 1) {
		//g_print("ALARM ON !!! (channel: %d)\n", alarm.channel);
#if defined(ENABLE_SENSOR_IPCAM)
	  if (alarm.relay == 0) {
	    nf_dev_relay_ch_on_ipcam(alarm.channel);
	  } else if (alarm.relay == 1) {
	    nf_dev_relay_ch_on(alarm.channel);
	  }
#else
	  nf_dev_relay_ch_on(alarm.channel);
#endif
	}

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_LIVE_ALARM, 0) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_live_alarm_mask(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_LIVE_ALARM_MASK	alarm_mask;
	WEBBASE_PACKET				packet;
	guint						packet_len;
	int i;

	//g_message("%s", __FUNCTION__);

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_LIVE_ALARM_MASK);

	memset(&alarm_mask, 0x00, sizeof(WEBBASE_LIVE_ALARM_MASK));
	memcpy(&packet, buff_rcv, packet_len);
	memcpy(&alarm_mask, packet.data, sizeof(WEBBASE_LIVE_ALARM_MASK));

	if (alarm_mask.on != 0 && alarm_mask.on != 1) return WEBBASE_ERR_RET_PARAMETER;

	for (i=0; i < NUM_ALARM; i++) {
		if (alarm_mask.channel_mask[i] == '1') {
			if (alarm_mask.on == 0) {
				//g_print("ALARM OFF !!! (channel: %d)\n", i);
#if defined(ENABLE_SENSOR_IPCAM)
					nf_dev_relay_ch_off_ipcam(i);
#else
					nf_dev_relay_off(i);
#endif
			}
			else {
				//g_print("ALARM ON !!! (channel: %d)\n", i);
#if defined(ENABLE_SENSOR_IPCAM)
					nf_dev_relay_ch_on_ipcam(i);
#else
					nf_dev_relay_on(i, 1);
#endif

			}
		}
	}

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_LIVE_ALARM_MASK, 0) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_live_relay_run(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_LIVE_RELAY  relay;
  WEBBASE_PACKET    packet;
  guint       packet_len;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_LIVE_RELAY);

  //get data from relay packet.
  memset(&relay, 0x00, sizeof(WEBBASE_LIVE_RELAY));
  memcpy(&packet, buff_rcv, packet_len);
  memcpy(&relay, packet.data, sizeof(WEBBASE_LIVE_RELAY));

#if defined(RELAY_ONOFF)
  nf_action_relay_webra_onoff(relay.channel);
#endif

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_LIVE_RELAY, 0) != WEBBASE_ERR_RET_SUCCESS)
  {
    //if failed to send packet, then return Internal error message.
    return WEBBASE_ERR_RET_INTERNAL;
  }

  //after send packet, then return success message.
  return WEBBASE_ERR_RET_SUCCESS;
}

//toggle -> panic recording.
int webbase_packet_set_live_panic_run(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_PACKET    packet;
  guint       packet_len;
  
  packet_len = sizeof(WEBBASE_HEADER);

  scm_toggle_panic_record();

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_LIVE_PANIC, 0) != WEBBASE_ERR_RET_SUCCESS)
  {
    //if failed to send packet, then return Internal error message.
    return WEBBASE_ERR_RET_INTERNAL;
  }

  //after send packet, then return success message.
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_change_password_live (NfWebbase *self, int fd , WEBBASE_HEADER *buff_rcv) {
  WEBBASE_CHANGE_PASSWORD password;
  WEBBASE_PACKET packet;
  WEBBASE_HEADER header;
  char buff[128];

  GTimeVal tvTemp;
  guint packet_len, login_idx, i;
  gchar login_user[33] = {0,};
  gchar login_group[33] = {0,};
  gchar pre_password[33] = {0,};

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CHANGE_PASSWORD);

  #ifdef __DEBUG_WEB_USR_
    g_message("%s IN", __FUNCTION__);
  #endif

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &header, &packet.header, sizeof(WEBBASE_HEADER));
  memcpy( &password, packet.data, sizeof(password) );
  snprintf( login_user, sizeof(login_user), "%s", header.id );

  #ifdef __DEBUG_WEB_USR_
    g_message("%s user[%s]grp[%s]idx[%d]", __func__, login_user, login_group, login_idx);
  #endif

  login_idx = getUsrGroup(login_user, login_group);

  //get password from db.
  memset(buff, 0x00, sizeof(buff));
  snprintf(buff, sizeof(buff), "usr.U%d.pass", login_idx);
  snprintf(pre_password, sizeof(pre_password), "%s", nf_sysdb_get_str_nocopy(buff));

  //compare pre-password with new-password.
  if(strcmp(pre_password, password.password) != 0)
  {
    //change password.
    memset(buff, 0x00, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.pass", login_idx);
    nf_sysdb_set_str(buff, password.password);

    //change last password changed time.
    memset(buff, 0x00, sizeof(buff));
    g_get_current_time(&tvTemp);
    sprintf(buff, "usr.U%d.pw_last_changed", login_idx);
    nf_sysdb_set_uint(buff, tvTemp.tv_sec);

    //change init password changed to time.
    memset(buff, 0x00, sizeof(buff));
    sprintf(buff, "usr.U%d.init_pw_changed", login_idx);
    nf_sysdb_set_uint(buff, tvTemp.tv_sec); 
  }
  

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CHANGE_PASSWORD, 0) != WEBBASE_ERR_RET_SUCCESS)
  {
    //if failed to send packet, then return Internal error message.
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

#if DVR_TYPE == DVR_TYPE_NVR
#ifdef MAX_AUXILIARY_COMMANDS // AUXILIARY COMMAND related MACRO

#if MAX_AUXILIARY_COMMANDS != WEBRA_MAX_AUXILIARY_COMMANDS
  #error "MAX_AUXILLIARY_COMMANDS value is not matched"
#endif

int webbase_packet_get_auxiliary_support(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_AUXILIARY_SUPPORT aux_support;
  WEBBASE_PACKET	   packet;
  guint packet_len;
  gchar buf[128];
  int support = 0;
  int result_support = 0;

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(aux_support);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &aux_support, packet.data, sizeof(aux_support) );

  result_support = nf_ipcam_get_ptz_support(aux_support.ch, NF_IPCAM_IMAGE_AUXILIARY, &support);
  memcpy( packet.data, &support, sizeof(int) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_AUXILIARY_SUPPORT, sizeof(int)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int copy_ipcam_auxiliary_value(WEBBASE_IPCAM_AUXILIARY *aux, NFIPCamAuxiliary nf_aux) {
  int i, j;

  aux->size = nf_aux.size;

  for(i = 0; i < nf_aux.size; i++) {
    for(j = 0; j < 32; j++) {
      aux->commands[i][j] = nf_aux.commands[i][j];
    }
  }
}

int webbase_packet_get_auxiliary_cmd_search(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_AUXILIARY_SEARCH_CMD aux;
  NFIPCamAuxiliary nf_aux;
  WEBBASE_PACKET	   packet;
  guint packet_len;
  gchar buf[128];
  gint ch = 0;
  int i = 0;
  int cmd_result = 0;

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(aux);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &ch, packet.data, sizeof(gint) );
  memset(&nf_aux, 0x00, sizeof(NFIPCamAuxiliary));
  memset(&aux, 0x00, sizeof(aux));

  aux.info.size = 0;
  cmd_result = nf_ipcam_get_auxiliary_commands(ch, 1, &nf_aux, 0);

  if(cmd_result != -1)
    copy_ipcam_auxiliary_value(&aux.info, nf_aux);

  memcpy( packet.data, &aux, sizeof(aux) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_AUXILIARY_CMD_SEARCH, sizeof(WEBBASE_AUXILIARY_SEARCH_CMD)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_auxiliary_cmd_send(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_AUXILIARY_SEND_CMD aux;
  WEBBASE_PACKET	   packet;

  guint packet_len;
  gchar buf[128];
  int ret;

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(aux);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &aux, packet.data, sizeof(aux) );

  ret = nf_ipcam_send_auxiliary_command(aux.ch, 1, aux.cmd_index, 0);

  g_message("Auxiliary command return value : %d", ret);

  memcpy(packet.data, &ret, sizeof(ret));

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_AUXILIARY_CMD_SEND, sizeof(ret)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

#endif // MAX_AUXILIARY_COMMANDS // AUXILIARY COMMAND related MACRO
#endif //DVR_TYPE == DVR_TYPE_NVR

#ifdef WEB_FEAT_USE_SEQURINET
int webbase_packet_get_ipexpress_info(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_IPEXPRESS_INFO info;
  WEBBASE_PACKET	   packet;

  guint packet_len;
  gchar ddns_hostname[128];
  gchar ddns_server[128];
  gchar dot[32] = ".";

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(info);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &info, packet.data, sizeof(info) );

  snprintf(info.ddns_address, sizeof(info.ddns_address), nf_sysdb_get_str_nocopy("net.ddns.hostname"));
  g_strlcat(info.ddns_address, dot, sizeof(info.ddns_address));

  if ( strcmp ( nf_sysdb_get_str_nocopy("sys.info.vendor"), "S1") != 0 ) {
    snprintf(ddns_server, sizeof(ddns_server), "%s", nf_sysdb_get_str_nocopy("net.proto.ddnssvr"));
  } else {
    snprintf(ddns_server, sizeof(ddns_server), "%s", nf_sysdb_get_str_nocopy("net.proto.ddnssvr_ip"));
  }

  g_strlcat(info.ddns_address, ddns_server, sizeof(info.ddns_address));
  snprintf(info.proxy, sizeof(info.proxy), nf_sysdb_get_str_nocopy("net.ipexpress.sequrinet.mobileproxy"));

  memcpy(packet.data, &info, sizeof(info));

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_IPEXPRESS_INFO, sizeof(info)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}
#endif
