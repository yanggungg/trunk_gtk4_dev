
#include <sys/errno.h>
#include <glib.h>

#include "nf_common.h"
#include "nf_network.h"
#include "nf_ptz.h"
#include "nf_api_cam.h"
#include "nf_api_disk.h"
#include "nf_util_netif.h"
#include "nf_util_mail.h"
#include "nf_api_play.h"
#include "nf_ptz.h"
#include "nf_webra.h"
#include "nf_logevtdef.h"
#include "nf_sysdb_convert.h"

#include "nf_util_jpeg.h"

#include "nf_webra_app.h"
#include "nf_webra_playback_app.h"
#include "nf_webra_live_app.h"
#include "nf_webra_setup_cam_app.h"
#include "nf_webra_setup_disp_app.h"
#include "nf_webra_setup_net_app.h"
#include "nf_webra_setup_rec_app.h"
#include "nf_webra_setup_sensor_app.h"
#include "nf_webra_setup_sound_app.h"
#include "nf_webra_setup_storage_app.h"
#include "nf_webra_setup_sys_app.h"
#include "nf_webra_setup_usr_app.h"

#include "nf_sysman.h"

#if defined(WEB_FEAT_USE_SMS_SETTING)
# include "nf_util_sms.h"
#endif
#include "ivca_def.h"
#include "scm.h"

static const char   *_sysdb_cate_list[] = {
  "sys","net","audio","disk","cam","usr",
  "alarm","act","disp","rec",
  "ipcam","iprec",
// onvif_porting
	#ifdef ENABLE_HNF_IPCAM
								"ipcam","iprec","ipact",
	#endif
						        "onvif",
								 NULL };
// onvif_porting

static int _webbase_setup_changed_log_put(char *id, int idx );
static gint _check_auth( char *id, guchar code, guint output_mode );
//static gint _check_auth( char *id, guchar code);
static int _webbase_auth_check(WEBBASE_HEADER *revheader);
static int _webbase_packet_auth_fail(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_login(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
static int _webbase_setup_save_check(gint idx);
static int _webbase_setup_live_check(gint idx);
static int _webbase_packet_setup_save_fail(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_arch_save_fail(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_setup_not_live_fail(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);

static int _webbase_packet_save(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_dvr_ledon(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_get_jpeg(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_get_jpeg_raw(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_get_jpeg_from_stream(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_get_va_xml_raw(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_get_jpeg_raw_from_playback(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_get_jpeg_from_playback_stream(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_get_thumbnail(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_get_login_passwd(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_get_user_covert(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_get_log(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_get_scm_msg(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
static int _webbase_packet_restart(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);

#if WEB_FEAT_USE_FIND_PASSWORD == 1
static int webbase_packet_recovery_get_user_list(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
static int webbase_packet_recovery_auth_user(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
static int webbase_packet_recovery_send_auth_code(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
static int webbase_packet_recovery_input_auth_code(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
static int webbase_packet_recovery_set_new_password(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);
#endif

static int _webbase_packet_set_sequrinet_fact_enabled(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv);


extern int _webbase_packet_get_api2(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
extern int _webbase_packet_set_api2(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);

//#define _WEBDEBUG_APP

#ifdef _WEBDEBUG_APP
#define DBG()   g_message("%s %d", __func__, __LINE__);
#define WEB_DBG(s...) g_message(s)
#else
#define DBG()
#define WEB_DBG(s...)
#endif

#if WEB_SUPPORT_AI == 1
static int get_ai_rule_setup(int ch, WEBBASE_SETUP_AI_DATA *ai_setup);
static gchar* _strip_square_brackets(gchar* param_in);
static int get_description_list(int ch, int type, char *desc_list);
#endif


///////////////////////////////////////////////////////
//
// dates functions
//

  int
convert_date(time_t time, FM_DATE_E dfmt, char *buf)
{
  struct tm ttm;
  localtime_r(&time, &ttm);

  switch( dfmt ) {
    case YYYYMMDD: // YYYYMMDD
      sprintf(buf, "%04d-%02d-%02d",
              ttm.tm_year + 1900,
              ttm.tm_mon + 1,
              ttm.tm_mday);
      break;
    case MMDDYYYY: // MMDDYYYY
      sprintf(buf, "%02d-%02d-%04d",
              ttm.tm_mon + 1,
              ttm.tm_mday,
              ttm.tm_year + 1900);
      break;
    case DDMMYYYY: // DDMMYYYY
      sprintf(buf, "%02d-%02d-%04d",
              ttm.tm_mday,
              ttm.tm_mon + 1,
              ttm.tm_year + 1900);
      break;
    default:
      strcpy(buf, "-");
      break;
  }

  return strlen(buf);
}

  int
convert_time(time_t time, FM_TIME_E tfmt, char *buf)
{
    guint temp;
    struct tm ttm;

    localtime_r(&time, &ttm);

    temp = ttm.tm_hour;

    if( tfmt == H12 ) {
        if( temp > 12 )
            temp -= 12;
        else if( temp == 0 )
            temp = 12;
    }

    switch( tfmt ) {
        case H24:
            sprintf(buf, "%02d:%02d:%02d",
                    temp, ttm.tm_min, ttm.tm_sec);
            break;
        case H12:
            sprintf(buf, "%02d:%02d:%02d %s",
                    temp, ttm.tm_min, ttm.tm_sec,
                    (ttm.tm_hour >= 12 ? "PM" : "AM"));
            break;

        default:
            strcpy(buf, "-");

    }

    return strlen(buf);
}

#define SPACE " "

  int
convert_datetime(time_t tm, FM_DATE_E dfmt, FM_TIME_E tfmt, gchar *str)
{
    gchar strDate[16] = {0,};
    gchar strTime[16] = {0,};
    gint len = 0;

    len += convert_date(tm, dfmt, strDate);
    len += strlen(SPACE);
    len += convert_time(tm, tfmt, strTime);

    strcpy(str, strDate);
    strcat(str, SPACE);
    strcat(str, strTime);

    return len;
}

  int
nf_webbase_packet_code(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_HEADER header;
  int ret = 0;

  g_return_val_if_fail(self != NULL, WEBBASE_ERR_RET_PARAMETER);
  g_return_val_if_fail(fd != -1 , WEBBASE_ERR_RET_PARAMETER);
  g_return_val_if_fail(buff_rcv != NULL, WEBBASE_ERR_RET_PARAMETER);

  memset(&header, 0, sizeof(header));
  memcpy(&header, buff_rcv, sizeof(header));

  if ( header.type == WEBBASE_PROTOCOL_REQUEST )
  {
    ret = _webbase_auth_check(&header);

    if (ret == WEBBASE_ERR_RET_AUTH)
    {
      ret = _webbase_packet_auth_fail(self, fd ,buff_rcv);

      if ( ret != WEBBASE_ERR_RET_SUCCESS )
      {
        fprintf(stderr, "@@@@@@@@@@@@@@ 111111 @@@@@@@@@@@@\n");
        g_warning("%s error ret[%d] header.code[%d]", __FUNCTION__, ret, header.code);
      }

      return WEBBASE_ERR_RET_SUCCESS;
    }

    ret = _webbase_setup_save_check(header.code);

    if (ret == WEBBASE_ERR_RET_DVRINSETUP )
    {
      ret = _webbase_packet_setup_save_fail(self, fd ,buff_rcv);

      if ( ret != WEBBASE_ERR_RET_SUCCESS )
      {
        fprintf(stderr, "@@@@@@@@@@@@@@ 22222 @@@@@@@@@@@@\n");
        g_warning("%s DVR In Setup![%d]", __FUNCTION__, header.code);
      }

      return WEBBASE_ERR_RET_SUCCESS;
    }
    else if (ret == WEBBASE_ERR_RET_DVRINARCH )
    {
      ret = _webbase_packet_arch_save_fail(self, fd ,buff_rcv);

      if ( ret != WEBBASE_ERR_RET_SUCCESS )
      {
        g_warning("%s DVR In Arch![%d]", __FUNCTION__, header.code);
      }

      return WEBBASE_ERR_RET_SUCCESS;
    }

    ret = _webbase_setup_live_check(header.code);

    if (ret == WEBBASE_ERR_RET_NOT_LIVE )
    {
      ret = _webbase_packet_setup_not_live_fail(self, fd ,buff_rcv);

      if ( ret != WEBBASE_ERR_RET_SUCCESS )
      {
        fprintf(stderr, "@@@@@@@@@@@@@@ 33333 @@@@@@@@@@@@\n");
        g_warning("%s DVR In Not Live![%d]", __FUNCTION__, header.code);
      }

      return WEBBASE_ERR_RET_SUCCESS;
    }

    if (ret == WEBBASE_ERR_RET_NOT_DIPLAY_LIVE )
    {
      if ( ret != WEBBASE_ERR_RET_SUCCESS )
      {
        fprintf(stderr, "@@@@@@@@@@@@@@ 44444 @@@@@@@@@@@@\n");
        g_warning("%s DVR Is Not Live Display![%d]", __FUNCTION__, header.code);
      }

      return WEBBASE_ERR_RET_SUCCESS;
    }

#ifdef _WEBDEBUG_APP
    g_message("%s header.code[%d] header.type[%d]", __FUNCTION__, header.code, header.type);
    g_message("%s header.code[%d]", __FUNCTION__, header.code);
#endif


    switch(header.code)
    {
      case WEBBASE_FIELD_CAM_SAVE:
      case WEBBASE_FIELD_DISP_SAVE:
      case WEBBASE_FIELD_AUDIO_SAVE:
      case WEBBASE_FIELD_SYS_SAVE:
      case WEBBASE_FIELD_ALARM_SAVE:
      case WEBBASE_FIELD_ACT_SAVE:
      case WEBBASE_FIELD_USR_SAVE:
      case WEBBASE_FIELD_NET_SAVE:
      case WEBBASE_FIELD_STORAGE_SAVE:
      case WEBBASE_FIELD_REC_SAVE:
        ret = _webbase_packet_save(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_LOGIN:
        ret = _webbase_packet_login(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_DVR_LEDON:
        ret = _webbase_packet_dvr_ledon(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_PTZ_SUPPORT:
        ret = webbase_packet_get_ptz_support(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAMTITLE:
        ret = webbase_packet_get_cameratitle(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAMTITLE:
        ret = webbase_packet_set_cameratitle(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAMTITLE_EACH:
        ret = webbase_packet_set_cameratitle_each(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAMPROFILE:
        ret = webbase_packet_get_camprofile(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAM_MOTION_PROFILE:
        ret = webbase_packet_get_cam_motion_profile(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_ANALOGTYPE:
        ret = webbase_packet_get_analogtype(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_COVERT:
        ret = webbase_packet_get_covert(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_COVERT:
        ret = webbase_packet_set_covert(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAMTYPE:
        ret = webbase_packet_get_cameratype(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAMADVANCED:
        ret = webbase_packet_get_advanced(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAMADVANCED:
        ret = webbase_packet_set_advanced(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAMCOMPATIBILITY_IMAGE:
        ret = webbase_packet_get_compatibility_image(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAMCOMPATIBILITY_EXPOSURE:
        ret = webbase_packet_get_compatibility_exposure(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAMCOMPATIBILITY_FOCUS:
        ret = webbase_packet_get_compatibility_focus(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAMCOMPATIBILITY_COPY_SETTING_INFO:
        ret = webbase_packet_get_compatibility_copy_setting_info(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAMCOMPATIBILITY:
        ret = webbase_packet_set_compatibility(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAMCOMPATIBILITY_BUTTON_CMD:
        ret = webbase_packet_set_compatibility_button_cmd(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAM_PTZPRESET:
      case WEBBASE_FIELD_SET_CAM_PTZPRESET:
        ret = webbase_packet_get_cam_ptzpreset(self, fd, buff_rcv);
        break;
#if DVR_TYPE == DVR_TYPE_NVR
#ifdef MAX_AUXILIARY_COMMANDS // AUXILIARY COMMAND related MACRO
      case WEBBASE_FIELD_GET_AUXILIARY_SUPPORT:
        ret = webbase_packet_get_auxiliary_support(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_AUXILIARY_CMD_SEARCH:
        ret = webbase_packet_get_auxiliary_cmd_search(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_AUXILIARY_CMD_SEND:
        ret = webbase_packet_set_auxiliary_cmd_send(self, fd, buff_rcv);
        break;
#endif // MAX_AUXILIARY_COMMANDS // AUXILIARY COMMAND related MACRO
#endif
      case WEBBASE_FIELD_GET_IPCAMINFORMATION:
        ret = webbase_packet_get_ipcaminfo(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAMTYPE:
        ret = webbase_packet_set_cameratype(self, fd ,buff_rcv);
        break;
#if WEB_FEAT_USE_PRIVACY_MASK == 1
      case WEBBASE_FIELD_GET_CAM_PRIVMASK_PROFILE:
        ret = webbase_packet_get_cam_privmask_profile(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAM_PRIVMASK_ACT:
        ret = webbase_packet_get_cam_privmask_act(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_PRIVMASK_ACT:
        ret = webbase_packet_set_cam_privmask_act(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAM_PRIVMASK:
        ret = webbase_packet_get_cam_privmask(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_PRIVMASK:
        ret = webbase_packet_set_cam_privmask(self, fd, buff_rcv);
        break;
#endif
      case WEBBASE_FIELD_GET_CAM_TAMPER_DETECTION:
        ret = webbase_packet_get_cam_tamper_detection(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_TAMPER_DETECTION:
        ret = webbase_packet_set_cam_tamper_detection(self, fd, buff_rcv);
        break;

#if WEB_FEAT_OPENMODE == 1
      case WEBBASE_FIELD_SET_CAM_INSTALLMODE:
        ret = webbase_packet_set_cam_instmode(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAM_INSTALLMODE:
        ret = webbase_packet_get_cam_instmode(self, fd, buff_rcv);
        break;

      case WEBBASE_FIELD_SET_CAM_OPENMODE:
        ret = webbase_packet_set_cam_openmode(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAM_OPENMODE:
        ret = webbase_packet_get_cam_openmode(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAM_OPENMODE_CH_LIST:
        ret = webbase_packet_get_cam_openmode_chlist(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAM_OPENMODE_LIST:
        ret = webbase_packet_get_cam_openmode_list(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_OPENMODE_STOP_STREAMING:
        ret = webbase_packet_set_cam_openmode_stop_streaming(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_OPENMODE_CANCEL:
        ret = webbase_packet_set_cam_openmode_cancel(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_OPENMODE_APPLY:
        ret = webbase_packet_set_cam_openmode_apply(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_OPENMODE_FINALIZE_INSTALLATION:
        ret = webbase_packet_set_cam_openmode_finalize_installation(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_OPENMODE_SCAN_CAMERA:
        ret = webbase_packet_set_cam_openmode_scan_camera(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_OPENMODE_ADD_DEVICE_MANUAL:
        ret = webbase_packet_set_cam_add_device_manual(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_OPENMODE_CHANGE_PASSWORD:
        ret = webbase_packet_set_cam_openmode_change_password(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_OPENMODE_SET_LOGIN_INFO:
        ret = webbase_packet_set_cam_openmode_set_login_info(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_OPENMODE_REQUEST_IP_ASSIGN:
        ret = webbase_packet_set_cam_openmode_request_ip_assign(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_OPENMODE_REQUEST_PORT_ASSIGN:
        ret = webbase_packet_set_cam_openmode_request_port_assign(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_OPENMODE_SET_PREVIEW:
        ret = webbase_packet_set_cam_openmode_set_preview(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAM_OPENMODE_SET_CHANNEL:
        ret = webbase_packet_set_cam_openmode_set_channel(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAM_OPENMODE_PING_TEST:
        ret = webbase_packet_get_cam_openmode_ping_test(self, fd, buff_rcv);
        break;
#endif // WEB_FEAT_OPENMODE == 1
      case WEBBASE_FIELD_GET_CAMDMVA:
        ret = webbase_packet_get_cameradmva(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_VA_CAM_LIST:
        ret = webbase_packet_get_va_cam_list(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_ANALYTICS_CONFIG:
        ret = webbase_packet_get_analytics_config(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAMDMVA:
        ret = webbase_packet_set_cameradmva(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_VCARESET:
        ret = webbase_packet_set_vcaReset(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_AUDIO:
        ret = webbase_packet_get_audio(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_AUDIO:
        ret = webbase_packet_set_audio(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_CAMIMAGE:
        ret = webbase_packet_get_camimage(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_CAMIMAGE:
        ret = webbase_packet_set_camimage(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_PTZ:
        ret = webbase_packet_get_ptz(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_PTZ:
        ret = webbase_packet_set_ptz(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_MOTION:
        ret = webbase_packet_get_motion(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_MOTION:
        ret = webbase_packet_set_motion(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_MOTION_ACT:
        ret = webbase_packet_get_motion_act(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_MOTION_ACT:
        ret = webbase_packet_set_motion_act(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_MOTION_DVR:
        ret = webbase_packet_get_motion_dvr(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_MOTION_DVR:
        ret = webbase_packet_set_motion_dvr(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_MOTION_DVR_ACT:
        ret = webbase_packet_get_motion_dvr_act(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_MOTION_DVR_ACT:
        ret = webbase_packet_set_motion_dvr_act(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_OSD:
        ret = webbase_packet_get_osd(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_OSD:
        ret = webbase_packet_set_osd(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_MONITOR:
        ret = webbase_packet_get_monitor(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_MONITOR:
        ret = webbase_packet_set_monitor(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SOUND_AUDIO:
        ret = webbase_packet_get_sound_audio(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_SOUND_AUDIO:
        ret = webbase_packet_set_sound_audio(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_SYSTEM_DATETIME_SYNC:
        ret = webbase_packet_set_datetime_sync(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_SYSTEM_DATETIME:
        ret = webbase_packet_set_datetime(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SYSTEM_DATETIME:
        ret = webbase_packet_get_datetime(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_SYSTEM_CHANGE_TIME:
        ret = webbase_packet_set_change_time(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_SYSTEM_BUTTON_CMD:
        ret = webbase_packet_set_system_button_cmd(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_SYSTEM_DBFILE:
        ret = webbase_packet_set_system_dbfile(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SYSTEM_DBFILE:
        ret = webbase_packet_get_system_dbfile(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_SYSTEM_MANAGE:
        ret = webbase_packet_set_manage(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SYSTEM_MANAGE:
        ret = webbase_packet_get_manage(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_RESTART:
        ret = _webbase_packet_restart(self, fd ,buff_rcv);
        break;
#if WEB_FEAT_USE_NETWORK_FW_UPGRADE == 1
      case WEBBASE_FIELD_SET_VERIFY_FW_URL:
        ret = webbase_packet_set_system_verify_fw_url(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_NETWORK_FW_UPDATE:
        ret = webbase_packet_set_system_network_fw_update(self, fd ,buff_rcv);
        break;
#endif
      case WEBBASE_FIELD_GET_NAND_FWUP_RATE:
        ret = webbase_packet_get_system_nand_fw_upgrade_rate(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_SYSTEM_INFO_SAVE:
        break;
      case WEBBASE_FIELD_SET_SYSTEM_INFO_LOAD:
        break;
      case WEBBASE_FIELD_SET_SYSTEM_INFO:
        //ret = webbase_packet_set_sysinfo(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SYSTEM_INFO:
        ret = webbase_packet_get_sysinfo(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SYSTEM_STATUS:
        ret = webbase_packet_get_sysstatus(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_SYSTEM_CONTROLDEV:
        ret = webbase_packet_set_controldev(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SYSTEM_CONTROLDEV:
        ret = webbase_packet_get_controldev(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SYSTEM_HEALTH:
        ret = webbase_packet_get_system_health(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SYSTEM_PROC:
        ret = webbase_packet_get_system_proc(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_DMVA_INFO:
        ret = webbase_packet_get_supported_dmva(self, fd, buff_rcv);
        break;
#if WEB_FEAT_USE_SYSTEM_SECURITY == 1
      case WEBBASE_FIELD_GET_SYSTEM_SECURITY:
        ret = webbase_packet_get_system_security(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_SYSTEM_SECURITY:
        ret = webbase_packet_set_system_security(self, fd ,buff_rcv);
        break;
#endif
      case WEBBASE_FIELD_GET_SYSTEM_MACADDRESS:
        ret = webbase_packet_get_system_macaddress(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_DISK_INFO:
        ret = webbase_packet_get_disk_info(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_DISK_SMART:
        ret = webbase_packet_get_disk_smart(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_DISK_SMART_RAW:
        ret = webbase_packet_get_disk_smart_raw(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_STORAGE_DISKINFO:
        ret = webbase_packet_get_storage_diskinfo(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_STORAGE_BUTTON_CMD:
        ret = webbase_packet_set_storage_button_cmd(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_STORAGE_DISKOP:
        ret = webbase_packet_get_storage_diskop(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_STORAGE_DISKOP:
        ret = webbase_packet_set_storage_diskop(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_STORAGE_SMART:
        ret = webbase_packet_get_storage_smart(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_EVENT_ALARM_OUTPUT:
        ret = webbase_packet_set_event_alarm_output(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_EVENT_ALARM_OUTPUT:
        ret = webbase_packet_get_event_alarm_output(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_EVENT_NOTIFI:
        ret = webbase_packet_set_event_notifi(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_EVENT_NOTIFI:
        ret = webbase_packet_get_event_notifi(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_TEST_EVENT_FTP:
        ret = webbase_packet_test_event_ftp(self, fd, buff_rcv);
        break;
#if defined(WEB_FEAT_USE_SMS_SETTING)
      case WEBBASE_FIELD_TEST_EVENT_SMS:
        ret = webbase_packet_test_event_sms(self, fd, buff_rcv);
        break;
#endif
      case WEBBASE_FIELD_SET_EVENT_ALARM_SENSOR:
        ret = webbase_packet_set_event_alarm_sensor(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_EVENT_ALARM_SENSOR:
        ret = webbase_packet_get_event_alarm_sensor(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_EVENT_MOTION:
        ret = webbase_packet_set_event_motion(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_EVENT_MOTION:
        ret = webbase_packet_get_event_motion(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_EVENT_VLOSS:
        ret = webbase_packet_set_event_vloss(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_EVENT_VLOSS:
        ret = webbase_packet_get_event_vloss(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_EVENT_VCA:
        ret = webbase_packet_set_event_vca(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_EVENT_VCA:
        ret = webbase_packet_get_event_vca(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_EVENT_TAMPER:
        ret = webbase_packet_set_event_tamper(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_EVENT_TAMPER:
        ret = webbase_packet_get_event_tamper(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_EVENT_SYSTEM:
        ret = webbase_packet_set_event_system(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_EVENT_SYSTEM:
        ret = webbase_packet_get_event_system(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_USR_LOGIN_INFO:
        ret = webbase_packet_get_usr_login_info(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_USR_MANAGE:
        ret = webbase_packet_set_usr_manage(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_USR_MANAGE:
        ret = webbase_packet_get_usr_manage(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_USR_AUTH:
        ret = webbase_packet_set_usr_auth(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_USR_AUTH:
        ret = webbase_packet_get_usr_auth(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_USR_NEW_PASSWORD:
        ret = webbase_packet_set_change_password(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_USR_ADMIN_PASSWORD:
        ret = webbase_packet_get_admin_password(self, fd ,buff_rcv);
        break;

      case WEBBASE_FIELD_SET_USR_LOGOUT:
        ret = webbase_packet_set_usr_logout(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_USR_LOGOUT:
        ret = webbase_packet_get_usr_logout(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_NET_IPSETUP:
        ret = webbase_packet_set_net_ipsetup(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_NET_IPSETUP:
        ret = webbase_packet_get_net_ipsetup(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_NET_BUTTON_CMD:
        ret = webbase_packet_set_net_button_cmd(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_NET_EMAIL:
        ret = webbase_packet_set_net_email(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_NET_EMAIL:
        ret = webbase_packet_get_net_email(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_NET_EMAIL_TEST:
        ret = webbase_packet_set_net_email_test(self, fd ,buff_rcv);
        break;
#ifdef WEB_FEAT_USE_NETWORK_SECURITY == 1
      case WEBBASE_FIELD_GET_NET_SECURITY:
        ret = webbase_packet_get_net_security(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_NET_SECURITY:
        ret = webbase_packet_set_net_security(self, fd ,buff_rcv);
        break;
#endif
      case WEBBASE_FIELD_SET_NET_NAC_CERT_UPLOAD:
        ret = webbase_packet_set_net_nac_cert_upload(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_NET_NAC_CERT_DELETE:
        ret = webbase_packet_set_net_nac_cert_delete(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_NET_NAC_CERT_CANCEL:
        ret = webbase_packet_set_net_nac_cert_cancel(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_NET_NAC_CERT_INFO:
        ret = webbase_packet_get_net_nac_cert_info(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_NET_NAC:
        ret = webbase_packet_set_net_nac(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_NET_NAC:
        ret = webbase_packet_get_net_nac(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_NET_SNMP:
        ret = webbase_packet_set_net_snmp(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_NET_SNMP:
        ret = webbase_packet_get_net_snmp(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_NET_DDNS:
        ret = webbase_packet_set_net_ddns(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_NET_DDNS:
        ret = webbase_packet_get_net_ddns(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_NET_DDNS_STATUS:
        ret = webbase_packet_set_net_ddns_status(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_RECORD_OPERATION:
        ret = webbase_packet_set_rec_operation(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_RECORD_OPERATION:
        ret = webbase_packet_get_rec_operation(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_RECORD_PANIC:
        ret = webbase_packet_set_rec_panic(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_RECORD_PANIC:
        ret = webbase_packet_get_rec_panic(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_RECORD_ALARM_DAY:
        ret = webbase_packet_set_rec_alarm_day(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_RECORD_ALARM_WEEKLY:
        ret = webbase_packet_set_rec_alarm_weekly(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_RECORD_ALARM:
        ret = webbase_packet_get_rec_alarm(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_RECORD_ALARM_ACTDAY:
        ret = webbase_packet_set_rec_alarm_actday(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_RECORD_ALARM_ACTWEEKLY:
        ret = webbase_packet_set_rec_alarm_actweekly(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_RECORD_ALARM_ACT:
        ret = webbase_packet_get_rec_alarm_act(self, fd ,buff_rcv);
        break;
        /*  chcha */
      case WEBBASE_FIELD_SET_RECORD_CONTINUOUS_DAY:
        ret = webbase_packet_set_rec_continuous_day(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_RECORD_CONTINUOUS_WEEKLY:
        ret = webbase_packet_set_rec_continuous_weekly(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_RECORD_CONTINUOUS:
        ret = webbase_packet_get_rec_continuous(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_RECORD_MOTION_DAY:
        ret = webbase_packet_set_rec_motion_day(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_RECORD_MOTION_WEEKLY:
        ret = webbase_packet_set_rec_motion_weekly(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_RECORD_MOTION:
        ret = webbase_packet_get_rec_motion(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_RECORD_MOTION_ACTDAY:
        ret = webbase_packet_set_rec_motion_actday(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_RECORD_MOTION_ACTWEEKLY:
        ret = webbase_packet_set_rec_motion_actweekly(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_RECORD_MOTION_ACT:
        ret = webbase_packet_get_rec_motion_act(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_RECORD_NET_STREAMING:
        ret = webbase_packet_set_rec_net_streaming(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_RECORD_NET_STREAMING:
        ret = webbase_packet_get_rec_net_streaming(self, fd ,buff_rcv);
        break;
#ifdef WEB_FEAT_USE_RECSETUP_AUDIOMAPPING
      case WEBBASE_FIELD_SET_RECORD_AUDIO_MAPPING:
        ret = webbase_packet_set_rec_audio_mapping(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_RECORD_AUDIO_MAPPING:
        ret = webbase_packet_get_rec_audio_mapping(self, fd ,buff_rcv);
        break;
#endif
      case WEBBASE_FIELD_SET_SEARCH_SEARCHBYTIME:
      case WEBBASE_FIELD_SET_SEARCH_SEARCHBYTIME2:
        ret = webbase_packet_set_search_searchbytime(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SEARCH_SEARCHBYTIME:
        ret = webbase_packet_get_search_searchbytime(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_SEARCH_SEARCHBYEVENT:
      case WEBBASE_FIELD_SET_SEARCH_SEARCHBYEVENT2:
        ret = webbase_packet_set_search_searchbyevent(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SEARCH_SEARCHBYEVENT:
        ret = webbase_packet_get_search_searchbyevent(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SEARCH_SEARCHBYEVENT_DST:
        ret = webbase_packet_get_search_searchbyevent_dst(self, fd ,buff_rcv);
        break;
#if DVR_TYPE == DVR_TYPE_NVR || WEB_MODEL_TYPE == UTM2G || WEB_MODEL_TYPE == ATM || WEB_MODEL_TYPE == ANF || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ATM4G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ANF4G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_UTM4G
      case WEBBASE_FIELD_SET_SEARCH_TEXT :
        ret = webbase_packet_set_search_searchbytextsearch(self, fd, buff_rcv);
        break;
#endif
      case WEBBASE_FIELD_GET_LIVE_STATUS:
        ret = webbase_packet_get_live_status(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_SET_LIVE_PTZ:
        ret = webbase_packet_set_live_ptz(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_LIVE_LOG:
        ret = webbase_packet_get_live_log(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_JPEG:
        ret = _webbase_packet_get_jpeg(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_JPEG_RAW:
        ret = _webbase_packet_get_jpeg_raw(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_JPEG_FROM_STREAM:
        ret = _webbase_packet_get_jpeg_from_stream(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_VAXML_RAW:
        ret = _webbase_packet_get_va_xml_raw(self, fd ,buff_rcv);
        break;
      case WEBBASE_FIELD_GET_JPEG_RAW_FROM_PLAYBACK:
        ret = _webbase_packet_get_jpeg_raw_from_playback(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_JPEG_FROM_PLAYBACK_STREAM:
        ret = _webbase_packet_get_jpeg_from_playback_stream(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_THUMBNAIL:
        ret = _webbase_packet_get_thumbnail(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_LIVE_ALARM:
        ret = webbase_packet_set_live_alarm(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_LIVE_ALARM_MASK:
        ret = webbase_packet_set_live_alarm_mask(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_LOGIN_PASSWORD:
        ret = _webbase_packet_get_login_passwd(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_USER_COVERT:
        ret = _webbase_packet_get_user_covert(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SYSTEM_DATETIME_TZINFO:
        ret = webbase_packet_get_datetime_tzinfo(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SYSTEM_DATETIME_TZINFO_RAW:
        ret = webbase_packet_get_datetime_tzinfo_raw(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_DISPLAY_SEQUENCE:
        ret  = webbase_packet_get_display_sequence(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_LOG:
        ret = _webbase_packet_get_log(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SYSNAME:
        ret = webbase_packet_get_sysname(self, fd, buff_rcv);
        break;
#if DVR_TYPE == DVR_TYPE_NVR
      case WEBBASE_FIELD_SET_RESTART:
        ret = webbase_packet_set_nvr_restart(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_POE_CONTROL:
        ret = webbase_packet_set_poe_control(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_POE_CONTROL:
        ret = webbase_packet_get_poe_control(self, fd, buff_rcv);
        break;
#endif

#ifdef WEB_FEAT_USE_SEQURINET
      case WEBBASE_FIELD_GET_IPEXPRESS_INFO:
        ret = webbase_packet_get_ipexpress_info(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_SEQURINET_ENABLED:
        ret = _webbase_packet_set_sequrinet_fact_enabled(self, fd, buff_rcv);
        break;
#endif



#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
      case WEBBASE_FIELD_GET_SCM_MSG:
        ret = _webbase_packet_get_scm_msg(self, fd, buff_rcv);
        break;
#endif
      case WEBBASE_FIELD_GET_SYSTEM_RESOLUTION:
        ret = webbase_packet_get_resolution(self, fd, buff_rcv);
        break;

      case WEBBASE_FIELD_SET_LIVE_RELAY:
        ret = webbase_packet_set_live_relay_run(self, fd, buff_rcv);
        break;

      case WEBBASE_FIELD_SET_LIVE_PANIC:
        ret = webbase_packet_set_live_panic_run(self, fd, buff_rcv);
        break;

      case WEBBASE_FIELD_GET_RENEWCHECK:
        ret = _webbase_init_password_changed_check(self, fd, buff_rcv);
        if(ret == WEBBASE_ERR_RET_NOT_INITIALIZED_PASSWORD)
        {
          ret = _webbase_packet_init_password_changed_failed(self, fd, buff_rcv);
        }
        break;
      case WEBBASE_FIELD_SET_CHANGE_PASSWORD:
        ret = webbase_packet_set_change_password_live(self, fd, buff_rcv);
        if(ret == WEBBASE_ERR_RET_INCORRECT_PASSWORD)
        {
          ret = _webbase_packet_check_password_fail(self, fd, buff_rcv);
        }
        break;
      case WEBBASE_FIELD_CHECK_CHANGE_PASSWORD:
          _webbase_set_live_check_change_password(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_PASSWORD:
          _webbase_get_live_get_password(self, fd, buff_rcv);
        break;

#if WEB_FEAT_USE_FIND_PASSWORD == 1
      case WEBBASE_FIELD_RECOVERY_GET_USER_LIST:
        ret = webbase_packet_recovery_get_user_list(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_RECOVERY_AUTH_USER:
        ret = webbase_packet_recovery_auth_user(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_RECOVERY_SEND_AUTH_CODE:
        ret = webbase_packet_recovery_send_auth_code(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_RECOVERY_INPUT_AUTH_CODE:
        ret = webbase_packet_recovery_input_auth_code(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_RECOVERY_SET_NEW_PASSWORD:
        ret = webbase_packet_recovery_set_new_password(self, fd, buff_rcv);
        break;
#endif

	case WEBBASE_FIELD_GET_CAPABILITY:
		ret = webbase_packet_get_capability(self, fd, buff_rcv);
		break;
  case WEBBASE_FIELD_SET_EVENT_LOG:
    ret = webbase_packet_set_event_log(self, fd, buff_rcv);
    break;
  case WEBBASE_FIELD_SET_ALARM_INPUT_TRIGGER:
    ret = webbase_packet_set_alarm_input_trigger(self, fd, buff_rcv);
    break;
  case WEBBASE_FIELD_GET_ALARM_RECORDING_STATUS:
  	ret = webbase_packet_get_rec_alarm_status(self, fd, buff_rcv);
    break;
  case WEBBASE_FIELD_SET_ALARM_RECORDING_TRIGGER:
    ret = webbase_packet_set_rec_alarm_trigger(self, fd, buff_rcv);
    break;
  case WEBBASE_FIELD_GET_PANIC_RECORDING_STATUS:
  	ret = webbase_packet_get_rec_panic_status(self, fd, buff_rcv);
    break;
  case WEBBASE_FIELD_SET_PANIC_RECORDING_TRIGGER:
  	ret = webbase_packet_set_rec_panic_trigger(self, fd, buff_rcv);
    break;
#if 0
      case WEBBASE_FIELD_GET_API2:
        ret = _webbase_packet_get_api2(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_API2:
        ret = _webbase_packet_set_api2(self, fd, buff_rcv);
        break;
#endif
      case WEBBASE_FIELD_GET_VIDEO_STATUS:
        ret = webbase_packet_get_video_status(self, fd, buff_rcv);
        break;
#if WEB_MODEL_TYPE == IPX_P4 || WEB_MODEL_TYPE == IPX_L4 || WEB_MODEL_TYPE == IPX_M4
      case WEBBASE_FIELD_SET_DISPLAY:
        ret = webbase_packet_set_display(self, fd, buff_rcv);
        break;
#endif
#if WEB_SUPPORT_AI == 1
      case WEBBASE_FIELD_SET_SEARCH_DVA:
        ret = webbase_packet_set_search_dva(self, fd, buff_rcv);
        break;
	  case WEBBASE_FIELD_GET_SETUP_SYSTEM_LICENSE:
      	ret = webbase_packet_get_setup_license_key(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SETUP_SYSTEM_LICENSE_CAM:
      	ret = webbase_packet_get_setup_license_key_cam(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_SET_SETUP_SYSTEM_LICENSE:
      	ret = webbase_packet_set_setup_license_key(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SEARCH_EVENT_VA:
      case WEBBASE_FIELD_GET_SEARCH_EVENT_AI:
        ret = webbase_packet_get_search_event_va(self, fd, buff_rcv);
        break;
      case WEBBASE_FIELD_GET_SEARCH_AI_GROUP:
        ret = webbase_packet_get_search_ai_group(self, fd, buff_rcv);
        break;
	  case WEBBASE_FIELD_GET_SETUP_AI:
        ret = webbase_packet_get_setup_ai(self, fd, buff_rcv);
        break;
    case WEBBASE_FIELD_GET_SEARCH_AI_EVENT_LIST:
        ret = webbase_packet_get_search_ai_event_list(self, fd, buff_rcv);
        break;
    case WEBBASE_FIELD_GET_SEARCH_EVENT_AI2:
      ret = webbase_packet_get_search_event_ai2(self, fd, buff_rcv);
      break;
    case WEBBASE_FIELD_GET_SEARCH_AI:
        ret = webbase_packet_get_search_ai(self, fd, buff_rcv);
        break;
#endif
    case WEBBASE_FIELD_SET_AI_DETECT_IMAGE:
        ret = webbase_packet_set_ai_detect_image(self, fd, buff_rcv);
        break;
	case WEBBASE_FIELD_GET_SETUP_AI_EXT_RULE:
		ret = webbase_packet_get_setup_ai_rule_ext(self, fd, buff_rcv);
		break;
	case WEBBASE_FIELD_GET_DIRECT_CONFIGURE:
		ret = webbase_packet_get_setup_direct_configure(self, fd, buff_rcv);
		break;
	case WEBBASE_FIELD_SET_DIRECT_CONFIGURE:
		ret = webbase_packet_set_setup_direct_configure(self, fd, buff_rcv);
		break;
		
      default:
        g_warning( "%s command code error[%d]!", __FUNCTION__,header.code );
        return WEBBASE_ERR_RET_INTERNAL;
    }
  }

  if ( ret != WEBBASE_ERR_RET_SUCCESS )
  {
    g_warning("%s error ret[%d] header.code[%d]", __FUNCTION__, ret, header.code);
	if(ret == WEBBASE_ERR_RET_PARAMETER) {
	  g_return_val_if_fail(ret == WEBBASE_ERR_RET_SUCCESS, WEBBASE_ERR_RET_PARAMETER);
	}  else {
	  g_return_val_if_fail(ret == WEBBASE_ERR_RET_SUCCESS, WEBBASE_ERR_RET_INTERNAL);
	}
  }

  if ( header.code >= WEBBASE_FIELD_GET_CAMTITLE && header.code < WEBBASE_FIELD_NR )
  {
    gchar remote_user[128];

    snprintf(remote_user, sizeof(remote_user), "%s : %s", header.id, header.ipaddr);

    _webbase_setup_changed_log_put( remote_user , header.code);
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////////////////////////////////
/* Response Function */
//////////////////////////////////////////////////////////////////////////////////////////////
static int _webbase_setup_save_check(gint idx)
{
  if( idx < WEBBASE_FIELD_GET_CAMTITLE || idx >= WEBBASE_FIELD_NR)
  {
    return WEBBASE_ERR_RET_SUCCESS;
  }

  gint dvr_status = nf_notify_get_param0("dvr_status");

  if ( dvr_status != 7 && dvr_status != 6)
  {
    return WEBBASE_ERR_RET_SUCCESS;
  }

  switch(idx)
  {
    case WEBBASE_FIELD_SET_CAMTITLE:
    case WEBBASE_FIELD_SET_COVERT:
    case WEBBASE_FIELD_SET_AUDIO:
    case WEBBASE_FIELD_SET_CAMIMAGE:
    case WEBBASE_FIELD_SET_CAMADVANCED:
    case WEBBASE_FIELD_SET_CAMCOMPATIBILITY:
    case WEBBASE_FIELD_SET_CAMCOMPATIBILITY_BUTTON_CMD:
    case WEBBASE_FIELD_SET_CAM_PRIVMASK_ACT:
    case WEBBASE_FIELD_SET_CAM_PRIVMASK:
    case WEBBASE_FIELD_SET_CAM_TAMPER_DETECTION:

#if WEB_FEAT_OPENMODE == 1
    case WEBBASE_FIELD_SET_CAM_INSTALLMODE:
    case WEBBASE_FIELD_SET_CAM_OPENMODE:
    case WEBBASE_FIELD_SET_CAM_OPENMODE_STOP_STREAMING:
    case WEBBASE_FIELD_SET_CAM_OPENMODE_CANCEL:
    case WEBBASE_FIELD_SET_CAM_OPENMODE_APPLY:
    case WEBBASE_FIELD_SET_CAM_OPENMODE_SCAN_CAMERA:
    case WEBBASE_FIELD_SET_CAM_OPENMODE_ADD_DEVICE_MANUAL:
    case WEBBASE_FIELD_SET_CAM_OPENMODE_CHANGE_PASSWORD:
    case WEBBASE_FIELD_SET_CAM_OPENMODE_SET_LOGIN_INFO:
    case WEBBASE_FIELD_SET_CAM_OPENMODE_REQUEST_IP_ASSIGN:
    case WEBBASE_FIELD_SET_CAM_OPENMODE_REQUEST_PORT_ASSIGN:
    case WEBBASE_FIELD_SET_CAM_OPENMODE_SET_PREVIEW:
    case WEBBASE_FIELD_SET_CAM_OPENMODE_SET_CHANNEL:
#endif
    case WEBBASE_FIELD_SET_CAMDMVA:
    case WEBBASE_FIELD_SET_EVENT_VCA:
    case WEBBASE_FIELD_SET_PTZ:
    case WEBBASE_FIELD_SET_MOTION_ACT:
    case WEBBASE_FIELD_SET_MOTION_DVR:
    case WEBBASE_FIELD_SET_MOTION:
    case WEBBASE_FIELD_SET_OSD:
    case WEBBASE_FIELD_SET_MONITOR:
    case WEBBASE_FIELD_SET_SOUND_AUDIO:
    case WEBBASE_FIELD_SET_SYSTEM_DATETIME_SYNC:
    case WEBBASE_FIELD_SET_SYSTEM_DATETIME:
    case WEBBASE_FIELD_SET_SYSTEM_CHANGE_TIME:
    case WEBBASE_FIELD_SET_STORAGE_DISKOP:
    case WEBBASE_FIELD_SET_SYSTEM_BUTTON_CMD:
    case WEBBASE_FIELD_SET_STORAGE_BUTTON_CMD:
    case WEBBASE_FIELD_SET_NET_BUTTON_CMD:
    case WEBBASE_FIELD_SET_SYSTEM_MANAGE_SAVE:
    case WEBBASE_FIELD_SET_SYSTEM_MANAGE_LOAD:
    case WEBBASE_FIELD_SET_SYSTEM_DBFILE:
    case WEBBASE_FIELD_SET_VERIFY_FW_URL:
    case WEBBASE_FIELD_SET_NETWORK_FW_UPDATE:
    case WEBBASE_FIELD_SET_SYSTEM_MANAGE:
    case WEBBASE_FIELD_RESTART:
#if DVR_TYPE == DVR_TYPE_NVR
    case WEBBASE_FIELD_SET_POE_CONTROL:
    case WEBBASE_FIELD_SET_RESTART:
#endif

    case WEBBASE_FIELD_SET_SYSTEM_CONTROLDEV:
    case WEBBASE_FIELD_SET_SYSTEM_SECURITY:
    case WEBBASE_FIELD_SET_EVENT_ALARM_OUTPUT:
    case WEBBASE_FIELD_SET_EVENT_NOTIFI:
    case WEBBASE_FIELD_SET_EVENT_ALARM_SENSOR:
    case WEBBASE_FIELD_SET_EVENT_MOTION:
    case WEBBASE_FIELD_SET_EVENT_VLOSS:
    case WEBBASE_FIELD_SET_EVENT_SYSTEM:
    case WEBBASE_FIELD_SET_EVENT_TAMPER:
    case WEBBASE_FIELD_SET_USR_MANAGE:
    case WEBBASE_FIELD_SET_USR_AUTH:
    case WEBBASE_FIELD_SET_USR_LOGOUT:
    case WEBBASE_FIELD_SET_NET_IPSETUP:
    case WEBBASE_FIELD_SET_NET_EMAIL:
    case WEBBASE_FIELD_SET_NET_SECURITY:
    case WEBBASE_FIELD_SET_NET_DDNS:
    case WEBBASE_FIELD_SET_NET_DDNS_STATUS:
    case WEBBASE_FIELD_SET_RECORD_OPERATION:
    case WEBBASE_FIELD_SET_RECORD_PANIC:
    case WEBBASE_FIELD_SET_RECORD_ALARM_DAY:
    case WEBBASE_FIELD_SET_RECORD_ALARM_WEEKLY:
    case WEBBASE_FIELD_SET_RECORD_ALARM_ACTDAY:
    case WEBBASE_FIELD_SET_RECORD_ALARM_ACTWEEKLY:
    case WEBBASE_FIELD_SET_RECORD_CONTINUOUS_DAY:
    case WEBBASE_FIELD_SET_RECORD_CONTINUOUS_WEEKLY:
    case WEBBASE_FIELD_SET_RECORD_MOTION_DAY:
    case WEBBASE_FIELD_SET_RECORD_MOTION_WEEKLY:
    case WEBBASE_FIELD_SET_RECORD_MOTION_ACTDAY:
    case WEBBASE_FIELD_SET_RECORD_MOTION_ACTWEEKLY:
    case WEBBASE_FIELD_SET_RECORD_AUDIO_MAPPING:
    case WEBBASE_FIELD_SET_RECORD_NET_STREAMING:
      {
        if ( dvr_status == 6 )
        {
          return WEBBASE_ERR_RET_DVRINARCH;
        }
        else
        {
          return WEBBASE_ERR_RET_DVRINSETUP;
        }

      }
    default:
      return WEBBASE_ERR_RET_SUCCESS;
  }
}

//////////////////////////////////////////////////////////////////////////////////////////////
static int _webbase_setup_live_check(gint idx)
{
  if( idx < WEBBASE_FIELD_GET_CAMTITLE || idx >= WEBBASE_FIELD_NR)
  {
    return WEBBASE_ERR_RET_SUCCESS;
  }

  gint dvr_status = nf_notify_get_param0("dvr_status");

  if ( dvr_status == 1)
  {
    return WEBBASE_ERR_RET_SUCCESS;
  }

  switch(idx)
  {
    case WEBBASE_FIELD_SET_SYSTEM_BUTTON_CMD: // factory default
    case WEBBASE_FIELD_SET_STORAGE_BUTTON_CMD: // format
    case WEBBASE_FIELD_SET_STORAGE_DISKOP:
    case WEBBASE_FIELD_SET_SYSTEM_DATETIME_SYNC:
    case WEBBASE_FIELD_SET_SYSTEM_DATETIME:
    case WEBBASE_FIELD_SET_SYSTEM_CHANGE_TIME:
    case WEBBASE_FIELD_SET_SYSTEM_DBFILE:
      {
        return WEBBASE_ERR_RET_NOT_LIVE;
      }
    default:
      return WEBBASE_ERR_RET_SUCCESS;
  }
}

//////////////////////////////////////////////////////////////////////////////////////////////
///

static int _webbase_setup_changed_log_put(char *id, int idx )
{
  GTimeVal    curr_time;

  if ( id != NULL ) { return -1; };
  if ( idx >= WEBBASE_FIELD_GET_CAMTITLE && idx < WEBBASE_FIELD_NR) { return -1; };

#ifdef _WEBDEBUG_APP
  g_message("%s id[%s] idx[%d]", __FUNCTION__, id, idx);
#endif

  g_get_current_time( &curr_time);

  switch(idx)
  {
    case WEBBASE_FIELD_SET_CAMTITLE:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CAMERA_TITLE, id);
      break;
    case WEBBASE_FIELD_SET_CAMADVANCED:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CAM_IMAGE, id);
      break;
    case WEBBASE_FIELD_SET_CAMCOMPATIBILITY:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CAM_IMAGE, id);
      break;
    case WEBBASE_FIELD_SET_CAM_TAMPER_DETECTION:
       // nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CAMERA_COVERT, id); //fixme
      break;
    case WEBBASE_FIELD_SET_COVERT:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CAMERA_COVERT, id);
      break;
    case WEBBASE_FIELD_SET_AUDIO:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CAMERA_AUDIO_MAPPING, id);
      break;
    case WEBBASE_FIELD_SET_CAMIMAGE:
      //nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CAMERA_COLOR, id);
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CAM_IMAGE, id);
      break;
    case WEBBASE_FIELD_SET_PTZ:
      {
#if !defined(_ANF_0824CS)
        nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CAMERA_PTZ, id);
#endif
      }
      break;
    case WEBBASE_FIELD_SET_MOTION:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CAMERA_MOTION_SENSOR, id);
      break;
    case WEBBASE_FIELD_SET_OSD:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_DISPLAY_OSD, id);
      break;
    case WEBBASE_FIELD_SET_MONITOR:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_DISPLAY_MONITOR, id);
      break;
    case WEBBASE_FIELD_SET_SOUND_AUDIO:
      {
        nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_AUDIO, id);
        nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_AUDIO_BUZZER, id);
      }
      break;
    case WEBBASE_FIELD_SET_SYSTEM_DATETIME:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_SYSTEM_DATE, id);
      break;
    case WEBBASE_FIELD_SET_SYSTEM_MANAGE:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_SYSTEM_MANAGEMENT, id);
      break;
    case WEBBASE_FIELD_SET_SYSTEM_CONTROLDEV:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CONTROL_DEVICE, id);
      break;
    case WEBBASE_FIELD_SET_EVENT_ALARM_OUTPUT:
      //nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_ACT_RELAY, id);
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_ALARM_OUT, id);
      break;
    case WEBBASE_FIELD_SET_EVENT_NOTIFI:
      //nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_ACT_EMAIL, id);
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_ACT_NOTIFICATION, id);
      break;
    case WEBBASE_FIELD_SET_EVENT_ALARM_SENSOR:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_EVENT_SENSOR, id);
      break;
    case WEBBASE_FIELD_SET_EVENT_MOTION:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_EVENT_MOTION, id);
      break;
    case WEBBASE_FIELD_SET_EVENT_VLOSS:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_EVENT_VLOSS, id);
      break;
    case WEBBASE_FIELD_SET_EVENT_SYSTEM:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_ACT_SYSTEM, id);
      break;
    case WEBBASE_FIELD_SET_USR_MANAGE:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_USER_ID, id);
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_USER_GRP, id);
      break;
    case WEBBASE_FIELD_SET_USR_AUTH:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_USER_GRP, id);
      break;
    case WEBBASE_FIELD_SET_USR_LOGOUT:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_AUTO_LOGOUT, id);
      break;
    case WEBBASE_FIELD_SET_NET_IPSETUP:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_NETWORK_IP, id);
      break;
    case WEBBASE_FIELD_SET_NET_DDNS:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_NETWORK_DDNS, id);
      break;
    case WEBBASE_FIELD_SET_NET_EMAIL:
      nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_NET_EMAIL, id);
      break;
    case WEBBASE_FIELD_SET_RECORD_OPERATION:
      nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_MODE, id);
      break;
    case WEBBASE_FIELD_SET_RECORD_PANIC:
      nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_PANIC_PARAM, id);
      break;
    case WEBBASE_FIELD_SET_RECORD_CONTINUOUS_DAY:
    case WEBBASE_FIELD_SET_RECORD_CONTINUOUS_WEEKLY:
      nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_CONT_PARAM, id);
       break;
    case WEBBASE_FIELD_SET_RECORD_ALARM_DAY:
    case WEBBASE_FIELD_SET_RECORD_ALARM_WEEKLY:
       nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_ALARM_PARAM, id);
      break;
    case WEBBASE_FIELD_SET_RECORD_ALARM_ACTDAY:
    case WEBBASE_FIELD_SET_RECORD_ALARM_ACTWEEKLY:
      nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_ALARM_SCHED, id);
      break;
    case WEBBASE_FIELD_SET_RECORD_MOTION_DAY:
    case WEBBASE_FIELD_SET_RECORD_MOTION_WEEKLY:
      nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_MOTION_PARAM, id);
      break;
    case WEBBASE_FIELD_SET_RECORD_MOTION_ACTDAY:
    case WEBBASE_FIELD_SET_RECORD_MOTION_ACTWEEKLY:
      nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_CONTMOT_SCHED, id);
      break;
    case WEBBASE_FIELD_SET_RECORD_NET_STREAMING:
      nf_eventlog_put_param( &curr_time, LT_RECORD_SETUP_CHANGED, 1, LP2_RECORD_SETUP_CHANGED_DUAL_PARAM, id);
      break;
    default:
      return FALSE;
  }
  return TRUE;
}

static int _webbase_packet_save(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
  {
    WEBBASE_PACKET     packet;
    WEBBASE_HEADER     header;
    guint packet_len;
    gint cate;

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(gint);

    memcpy( &packet, buff_rcv, packet_len );
    memcpy( &cate, packet.data, sizeof(gint) );
    memcpy( &header, &packet.header, sizeof(WEBBASE_HEADER) );

    if ( cate < NF_SYSDB_CATE_SYS || cate >= NF_SYSDB_CATE_NR )
    {
        g_warning("%s sysdb cate error", __FUNCTION__);
        return WEBBASE_ERR_RET_INTERNAL;
    }
    nf_sysdb_lock(cate);
    nf_sysdb_save(_sysdb_cate_list[cate]);
    nf_notify_fire_params("sysdb_change", cate, 0, 0, 0);
    nf_sysdb_unlock(cate);

    //_webbase_setup_changed_log_put( header.id , cate);

    return WEBBASE_ERR_RET_SUCCESS;
}

    static int
_webbase_packet_setup_save_fail(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET     packet;
    guint packet_len;

#ifdef _WEBDEBUG_APP
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER);

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SETUP_SAVE_FAIL, 0) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

    static int
_webbase_packet_arch_save_fail(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET     packet;
    guint packet_len;

#ifdef _WEBDEBUG_APP
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER);

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_ARCH_SAVE_FAIL, 0) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

  int
_webbase_packet_check_password_fail(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET     packet;
    guint packet_len;

#ifdef _WEBDEBUG_APP
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER);

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_CHECK_PASSWORD_FAIL, 0) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

  static int
_webbase_packet_setup_not_live_fail(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET     packet;
    guint packet_len;

#ifdef _WEBDEBUG_APP
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER);

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_NOT_LIVE_SAVE_FAIL, 0) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

/*-----------------------------------------------------------------------------
 * caching start
 *-----------------------------------------------------------------------------*/
static guint _auth_init = 0;
static WEBBASE_USR_AUTH _auth_grp_auth;
static WEBBASE_USR_MAN  _auth_usr_list[120];
static guint _auth_usr_cnt = 0;

static volatile guint _auth_sysdb_change = 0;

    static void
_auth_sysdb_change_cb_func(NF_NOTIFY_INFO *pinfo, gpointer data)
{
    g_return_if_fail(pinfo != NULL);

    if(pinfo->d.params[0] == NF_SYSDB_CATE_USR){
        ++_auth_sysdb_change;
    }
}

static void _auth_grp_usr_reload()
{
    int i;
    char buff[256];

    memset(&_auth_grp_auth, 0x00, sizeof(WEBBASE_USR_AUTH));

    _auth_grp_auth.setupman   = nf_sysdb_get_bool("usr.grp.G1.sys_setup");
    _auth_grp_auth.searchman  = nf_sysdb_get_bool("usr.grp.G1.search");
    _auth_grp_auth.archman    = nf_sysdb_get_bool("usr.grp.G1.archive");
    _auth_grp_auth.recsetman  = nf_sysdb_get_bool("usr.grp.G1.rec_setup");
    _auth_grp_auth.eventman   = nf_sysdb_get_bool("usr.grp.G1.event");
    _auth_grp_auth.audioman   = nf_sysdb_get_bool("usr.grp.G1.audio");
    _auth_grp_auth.micman     = nf_sysdb_get_bool("usr.grp.G1.microphone");
    _auth_grp_auth.remoteman  = nf_sysdb_get_bool("usr.grp.G1.remote");
    _auth_grp_auth.shutman    = nf_sysdb_get_bool("usr.grp.G1.shutdown");

    _auth_grp_auth.setupusr   = nf_sysdb_get_bool("usr.grp.G2.sys_setup");
    _auth_grp_auth.searchusr  = nf_sysdb_get_bool("usr.grp.G2.search");
    _auth_grp_auth.archusr    = nf_sysdb_get_bool("usr.grp.G2.archive");
    _auth_grp_auth.recsetusr  = nf_sysdb_get_bool("usr.grp.G2.rec_setup");
    _auth_grp_auth.eventusr   = nf_sysdb_get_bool("usr.grp.G2.event");
    _auth_grp_auth.audiousr   = nf_sysdb_get_bool("usr.grp.G2.audio");
    _auth_grp_auth.micusr     = nf_sysdb_get_bool("usr.grp.G2.microphone");
    _auth_grp_auth.remoteusr  = nf_sysdb_get_bool("usr.grp.G2.remote");
    _auth_grp_auth.shutusr    = nf_sysdb_get_bool("usr.grp.G2.shutdown");

#ifdef _WEBDEBUG_APP
    g_message("%s _auth_grp_auth.archman[%d]", __FUNCTION__, _auth_grp_auth.archman);
    g_message("%s _auth_grp_auth.remoteman[%d]", __FUNCTION__, _auth_grp_auth.remoteman);
    g_message("%s _auth_grp_auth.searchman[%d]", __FUNCTION__, _auth_grp_auth.searchman);
    g_message("%s _auth_grp_auth.setupman[%d]", __FUNCTION__, _auth_grp_auth.setupman);
#endif

    memset( _auth_usr_list, 0x00, sizeof( _auth_usr_list ));
    _auth_usr_cnt = nf_sysdb_get_uint("usr.UCNT");
    for (i = 0; i < _auth_usr_cnt; i++)
    {
        snprintf(buff, sizeof(buff), "usr.U%d.name", i);
        snprintf(_auth_usr_list[i].usrid, sizeof(_auth_usr_list[i].usrid),
                "%s", nf_sysdb_get_str_nocopy(buff));

        snprintf(buff, sizeof(buff), "usr.U%d.grpname", i);
        snprintf(_auth_usr_list[i].grpname , sizeof(_auth_usr_list[i].grpname),
                "%s", nf_sysdb_get_str_nocopy(buff));
    }
}

static char _api_auth_tbl[256];
static int  _api_auth_init = 0;

static void _api_auth_tbl_init()
{
    memset( _api_auth_tbl, 0x00, sizeof( _api_auth_tbl ) );

    _api_auth_tbl[WEBBASE_FIELD_GET_CAMTITLE] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_CAMIMAGE] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_COVERT] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_MOTION] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_OSD] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_MONITOR] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_SOUND_AUDIO] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_USR_MANAGE] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_USR_AUTH] = 1;
    //_api_auth_tbl[WEBBASE_FIELD_GET_USR_LOGOUT] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_CAMADVANCED] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_IPCAMINFORMATION] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_NET_IPSETUP] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_NET_DDNS] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_NET_EMAIL] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_SYSTEM_DATETIME] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_SYSTEM_MANAGE] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_SYSTEM_INFO] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_SYSTEM_CONTROLDEV] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_SYSTEM_HEALTH] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_SYSTEM_PROC] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_DISK_INFO] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_DISK_SMART] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_DISK_SMART_RAW] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_STORAGE_DISKINFO] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_STORAGE_SMART] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_EVENT_ALARM_OUTPUT] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_EVENT_NOTIFI] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_EVENT_ALARM_SENSOR] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_EVENT_MOTION] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_EVENT_VLOSS] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_EVENT_SYSTEM] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_RECORD_OPERATION] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_RECORD_CONTINUOUS] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_RECORD_MOTION] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_RECORD_ALARM] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_RECORD_PANIC] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_RECORD_NET_STREAMING] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_LIVE_STATUS] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_LIVE_LOG] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_JPEG] = 1;
    _api_auth_tbl[WEBBASE_FIELD_GET_JPEG_RAW] = 1;
#if DVR_TYPE == DVR_TYPE_NVR
    _api_auth_tbl[WEBBASE_FIELD_SET_RESTART] = 1;
#endif
    //

}
/*-----------------------------------------------------------------------------
 * caching end
 *-----------------------------------------------------------------------------*/

static gint _check_auth( char *id, guchar code, guint output_mode )
{
  char *sysdb_id = NULL;
  char *group = NULL;
  guint length;
  guint id_length;

  guint usr_count;
  WEBBASE_USR_AUTH    *grp_auth = &_auth_grp_auth;

  struct {
    gboolean    setup;
    gboolean    search;
    gboolean    arch;
    gboolean    recset;
    gboolean    event;
    gboolean    audio;
    gboolean    mic;
    gboolean    remote;
    gboolean    shut;
    gboolean    fw;
  } _tmp_auth;

  if( _api_auth_init == 0)
  {
    _api_auth_tbl_init();
    _api_auth_init = 1;
  }

  if( _auth_init == 0 )
  {
    gulong cb_handle = 0;
    cb_handle = nf_notify_connect_cb( "sysdb_change", _auth_sysdb_change_cb_func,    NULL);
    g_message("%s connect_cb[%ld]", __FUNCTION__, cb_handle );

    _auth_init = 1;
    _auth_sysdb_change = 1;
  }

  if( _auth_sysdb_change )
  {
    _auth_sysdb_change = 0;
    _auth_grp_usr_reload();
  }

  DBG();

  switch (code) {

#if WEB_FEAT_USE_FIND_PASSWORD == 1
    case WEBBASE_FIELD_RECOVERY_GET_USER_LIST:
    case WEBBASE_FIELD_RECOVERY_AUTH_USER:
    case WEBBASE_FIELD_RECOVERY_SEND_AUTH_CODE:
    case WEBBASE_FIELD_RECOVERY_INPUT_AUTH_CODE:
    case WEBBASE_FIELD_RECOVERY_SET_NEW_PASSWORD:

      return WEBBASE_ERR_RET_SUCCESS;
      break;
#endif
    default:
      break;
  }

  if ( id == NULL)
  {
    g_warning("%s id error", __FUNCTION__);
    return WEBBASE_ERR_RET_PARAMETER;
  }

  /*if (strcmp(id, "ADMIN") != 0
      || strcmp( nf_sysdb_get_str_nocopy("usr.U0.pass"), "1234") != 0 ) {
    if (code == WEBBASE_FIELD_SET_USR_NEW_PASSWORD)
      return WEBBASE_ERR_RET_AUTH;
  }*/

  // backdoor id for fw up & log
  if (strcmp(id, "FwUp3398") == 0) {
    switch(code) {
    case WEBBASE_FIELD_GET_SYSTEM_MANAGE:
    case WEBBASE_FIELD_GET_USR_LOGIN_INFO:
    case WEBBASE_FIELD_GET_USR_AUTH:

    case WEBBASE_FIELD_SET_VERIFY_FW_URL:
    case WEBBASE_FIELD_SET_NETWORK_FW_UPDATE:
    case WEBBASE_FIELD_GET_SYSTEM_HEALTH:
    case WEBBASE_FIELD_GET_SYSTEM_PROC:
    case WEBBASE_FIELD_GET_DISK_INFO:
    case WEBBASE_FIELD_GET_DISK_SMART:
    case WEBBASE_FIELD_GET_DISK_SMART_RAW:
    case WEBBASE_FIELD_GET_SMARTLOG:
    case WEBBASE_FIELD_GET_NANDLOG:
      return WEBBASE_ERR_RET_SUCCESS;
    }
    return WEBBASE_ERR_RET_AUTH;
  }

  if ( code < WEBBASE_FIELD_CAM_SAVE || code >=  WEBBASE_FIELD_NR)
  {
    g_warning("%s code range error", __FUNCTION__);
    return WEBBASE_ERR_RET_PARAMETER;
  }

  if ( code == WEBBASE_FIELD_GET_USR_MANAGE || code == WEBBASE_FIELD_GET_USR_AUTH )
  {
    return WEBBASE_ERR_RET_SUCCESS;
  }

  if( output_mode == WEBBASE_OUTPUT_API )
  {

    if( _api_auth_tbl[code] )
      return WEBBASE_ERR_RET_SUCCESS;
  }

  id_length = strlen(id);

  for ( usr_count = 0; usr_count < _auth_usr_cnt; ++usr_count)
  {

    sysdb_id = _auth_usr_list[usr_count].usrid;
    length = strlen(sysdb_id);

#ifdef _WEBDEBUG_APP
    g_message("%s id[%s] sysdb_id[%s] sydb usr count[%d] length[%d]", __FUNCTION__, id, sysdb_id, usr_count, length);
#endif
    if ( id_length == length && strcmp(sysdb_id, id) == 0 )
    {
      group = _auth_usr_list[usr_count].grpname;
#ifdef _WEBDEBUG_APP
      g_message("%s group[%s]", __FUNCTION__, group);
#endif
      if ( strncmp(group, "ADMIN", 5) == 0 ) {
        return WEBBASE_ERR_RET_SUCCESS;

      } else if ( strncmp(group, "MANAGER", 7) == 0 ) {
        _tmp_auth.setup = grp_auth->setupman;
        _tmp_auth.search = grp_auth->searchman;
        _tmp_auth.arch = grp_auth->archman;
        _tmp_auth.recset = grp_auth->recsetman;
        _tmp_auth.event = grp_auth->eventman;
        _tmp_auth.audio = grp_auth->audioman;
        _tmp_auth.mic = grp_auth->micman;
        _tmp_auth.remote = grp_auth->remoteman;
        _tmp_auth.shut = grp_auth->shutman;
      } else if ( strncmp(group, "USER", 4) == 0) {
        _tmp_auth.setup = grp_auth->setupusr;
        _tmp_auth.search = grp_auth->searchusr;
        _tmp_auth.arch = grp_auth->archusr;
        _tmp_auth.recset = grp_auth->recsetusr;
        _tmp_auth.event = grp_auth->eventusr;
        _tmp_auth.audio = grp_auth->audiousr;
        _tmp_auth.mic = grp_auth->micusr;
        _tmp_auth.remote = grp_auth->remoteusr;
        _tmp_auth.shut = grp_auth->shutusr;
      }

      if ( !_tmp_auth.remote )
      {
        //g_warning("%s remote agent auth error!", __FUNCTION__);
        return WEBBASE_ERR_RET_AUTH;
      }

//Auth check is not working when RELAY_ONOFF was not defined in nf_webra_def.h.
#if defined(RELAY_ONOFF)
      else if ( code == WEBBASE_FIELD_SET_LIVE_RELAY)
      {
        if( !_tmp_auth.event )
        {
          return WEBBASE_ERR_RET_AUTH;
        }
      }
#endif
      else if ( code == WEBBASE_FIELD_REC_SAVE ||
          ( code >= WEBBASE_FIELD_SET_RECORD_OPERATION && code <= WEBBASE_FIELD_GET_RECORD_NET_STREAMING ) )
      {
        if ( !_tmp_auth.recset )
        {
          //g_warning("%s setup record auth error!", __FUNCTION__);
          return WEBBASE_ERR_RET_AUTH;
        }
      }
      else if ( code != WEBBASE_FIELD_USR_SAVE //this conditions is for password changing.
          && code != WEBBASE_FIELD_GET_NET_DDNS
          && code >= WEBBASE_FIELD_CAM_SAVE && code <= WEBBASE_FIELD_SET_NET_DDNS_STATUS
          && code != WEBBASE_FIELD_REC_SAVE && code != WEBBASE_FIELD_GET_CAMPROFILE
          && code != WEBBASE_FIELD_LOGIN || code == WEBBASE_FIELD_SET_DISPLAY)
      {
        if ( !_tmp_auth.setup )
        {
          g_warning("%s setup auth error! %d", __FUNCTION__, __LINE__);
          return WEBBASE_ERR_RET_AUTH;
        }
      }
      else if ( code == WEBBASE_FIELD_GET_CAMPROFILE) {
        if ( !_tmp_auth.recset && !_tmp_auth.setup ) {
          return WEBBASE_ERR_RET_AUTH;
        }
      }
#if 0
      else if ( code == WEBBASE_FIELD_SET_LIVE_PTZ )
      {
        if ( !_tmp_auth.ptz )
        {
          //g_warning("%s ptz auth error!", __FUNCTION__);
          return WEBBASE_ERR_RET_AUTH;
        }
      }
#endif
      else if ( code == WEBBASE_FIELD_SET_SEARCH_SEARCHBYTIME || code == WEBBASE_FIELD_GET_SEARCH_SEARCHBYTIME
          || code == WEBBASE_FIELD_SET_SEARCH_SEARCHBYEVENT || code == WEBBASE_FIELD_GET_SEARCH_SEARCHBYEVENT )
      {
        if ( !_tmp_auth.search )
        {
          //g_warning("%s search auth error!", __FUNCTION__);
          return WEBBASE_ERR_RET_AUTH;
        }
      }
#if DVR_TYPE == DVR_TYPE_NVR
      else if( code == WEBBASE_FIELD_SET_RESTART) {
        if( !_tmp_auth.shut ) {
          return WEBBASE_ERR_RET_AUTH;
        }
      }
#endif

      return WEBBASE_ERR_RET_SUCCESS;

    } // !strncmp(sysdb_id, id, length)
  } // for

  return WEBBASE_ERR_RET_AUTH;

}

static int _webbase_auth_check(WEBBASE_HEADER *revheader)
{
  WEBBASE_HEADER header;

  memset( &header, 0, sizeof(header) );
  memcpy( &header, revheader, sizeof(header) );

  if (_check_auth(header.id, header.code, header.output_mode) != WEBBASE_ERR_RET_SUCCESS)
  {
    g_warning("%s auth Fail id[%s] code[%d]", __FUNCTION__, header.id, header.code);
    return WEBBASE_ERR_RET_AUTH;
  }

  return WEBBASE_ERR_RET_SUCCESS;

}

    static int
_webbase_packet_auth_fail(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET     packet;
    guint packet_len;

#ifdef _WEBDEBUG_APP
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER);

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_AUTH_FAIL, 0) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

    static int
_webbase_packet_login(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET     packet;
    WEBBASE_LOGIN login;
    guint packet_len;
    gchar *passwd;

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_LOGIN);

    memcpy(&packet, buff_rcv, packet_len);
    memcpy(&login, packet.data, sizeof(WEBBASE_LOGIN));

    gchar* _get_login_password(gchar *id);
    passwd = _get_login_password(login.id);

    if( passwd != NULL && login.passwd != NULL &&
        strlen(login.passwd) == strlen(passwd) &&
        strcmp(login.passwd, passwd) == 0 ) {
      memcpy(packet.data, &login, sizeof(login));
    } else {
      memset(login.id, 0, sizeof(login.id));;
      memset(login.passwd, 0, sizeof(login.passwd));;

      return WEBBASE_ERR_RET_AUTH;
    }

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_LOGIN, sizeof(WEBBASE_LOGIN)) != WEBBASE_ERR_RET_SUCCESS)
      {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

    static int
_webbase_packet_dvr_ledon(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET     packet;
    guint packet_len;

    packet_len = sizeof(WEBBASE_HEADER) + 0;

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_DVR_LEDON, 0) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

#include "nf_util_jpeg.h"


static char *         _jpegvlossname = "vloss.jpg";
static char *         _jpegfailname = "imgfail.jpg";
#define     VLOSS_FILENAME "/NFDVR/webra/lighttpd/htdocs/images/vloss.jpg"
#define     WEBRA2_VLOSS_FILENAME "/NFDVR/webra/htdocs/images/vloss.jpg"
#define     IMGFAIL_FILENAME "/NFDVR/webra/lighttpd/htdocs/images/imgfail.jpg"

static void _get_jpeg_vloss_path(gchar* path)
{
    snprintf(path, 256, "../images/%s", _jpegvlossname );
#ifdef __DEBUG__WEB_JPEG
    g_message("%s path[%s]", __FUNCTION__, path);
#endif
}

static void _get_jpeg_fail_path(gchar* path)
{
    snprintf(path, 256, "../images/%s", _jpegfailname );
#ifdef __DEBUG__WEB_JPEG
    g_message("%s path[%s]", __FUNCTION__, path);
#endif
}

    static int
_webbase_packet_get_jpeg(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_USR_COVERT_INFO covert;
    WEBBASE_PACKET     packet;
    WEBBASE_HEADER     header;
    guint packet_len;
    JPEG_REQUEST jpg_req;
    gchar login_user[33] = {0,};
    gchar buff[128] = {0,};

    gint ch, retry_cnt = 30;
    char filepath[256];

    gboolean is_request = 0;
    NF_JPEG_MAN_SNAPSHOT *snapshot = NULL;

    //g_message("%s IN", __FUNCTION__);

    packet_len = sizeof(WEBBASE_HEADER) +  sizeof(filepath);

    memcpy(&packet, buff_rcv, packet_len );
    memcpy(&jpg_req, packet.data, sizeof(JPEG_REQUEST));

    ch = jpg_req.ch;

    g_return_val_if_fail( ch >=0 && ch < WEB_NUM_VIDEO_CH, WEBBASE_ERR_RET_INTERNAL );

#if defined(_HDS_0806) || defined(_HDS_1609)
#define JPEG_REQUEST_TIMING 550
#define JPEG_CHECK_TIMING 1200
#elif DVR_TYPE == DVR_TYPE_HDY
#define JPEG_REQUEST_TIMING 550
#define JPEG_CHECK_TIMING 550
#elif DVR_TYPE == DVR_TYPE_DVR
#define JPEG_REQUEST_TIMING 200
#define JPEG_CHECK_TIMING 3000
#elif defined(_IPX_0824VE) || defined(_IPX_0412VE) || defined(_IPX_0824ECO)|| defined(_IPX_0412ECO)
#define JPEG_REQUEST_TIMING 2500
#define JPEG_CHECK_TIMING 6000
#else
#define JPEG_REQUEST_TIMING 1500
#define JPEG_CHECK_TIMING 3000
#endif
    memcpy(&header, buff_rcv, sizeof(WEBBASE_HEADER) );
    snprintf( login_user, sizeof(login_user), "%s", header.id );
    covert.covert = getUsrCovert( login_user );

    if( nf_notify_get_param0( "vloss" ) & (0x1<<ch) ) {
        _get_jpeg_vloss_path(filepath); // FIXME req VLOSS IMAGE
    }else{

        do {

            if( !is_request ) // jpeg �청
                is_request = nf_jpeg_man_request_snapshot( ch, NF_SECOND_SIZE, JPEG_REQUEST_TIMING );

            if( nf_jpeg_man_check_snapshot( ch, NF_SECOND_SIZE, JPEG_CHECK_TIMING ) )
            {
                if( nf_jpeg_man_get_snapshot( ch, NF_SECOND_SIZE, &snapshot ) )
                {
                    snprintf(filepath, sizeof(filepath)-1,"../jpeg/ch%02d_%ld_%06ld.jpg",
                            ch, snapshot->ctime.tv_sec, snapshot->ctime.tv_usec);

                    nf_jpeg_man_free_snapshot(snapshot);

                    if(covert.covert & (1 << ch)){
                      snprintf(filepath, sizeof(filepath)-1,"../images/vloss.jpg");
                    }

                    break;
                }
            }
            g_usleep(33000);
        }while( --retry_cnt >0  );

        if(retry_cnt == 0)
        {
            _get_jpeg_fail_path(filepath);
        }
    }

    memcpy( packet.data,filepath, sizeof(filepath) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_JPEG, sizeof(filepath)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}


#if defined(_HDS_0806) || defined(_HDS_1609)
#define JPEG_REQUEST_TIMING 550
#define JPEG_CHECK_TIMING 1200
#elif DVR_TYPE == DVR_TYPE_HDY
#define JPEG_REQUEST_TIMING 550
#define JPEG_CHECK_TIMING 550
#elif DVR_TYPE == DVR_TYPE_DVR
#define JPEG_REQUEST_TIMING 200
#define JPEG_CHECK_TIMING 3000
#elif defined(_IPX_0824VE) || defined(_IPX_0412VE) || defined(_IPX_0824ECO)|| defined(_IPX_0412ECO)
#define JPEG_REQUEST_TIMING 2500
#define JPEG_CHECK_TIMING 6000
#else
#define JPEG_REQUEST_TIMING 1500
#define JPEG_CHECK_TIMING 3000
#endif

    static int
_webbase_packet_get_jpeg_raw(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET     packet;
    guint packet_len, data_len=0;
    JPEG_REQUEST jpg_req;
    gint ch = 0, retry_cnt = 30;
    gboolean is_failed = 0;

    gboolean is_request = 0;
    NF_JPEG_MAN_SNAPSHOT *snapshot = NULL;

    //g_message("%s IN", __FUNCTION__);

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(JPEG_REQUEST);

    memcpy(&packet, buff_rcv, packet_len );
    memcpy(&jpg_req, packet.data, sizeof(JPEG_REQUEST));

    ch = jpg_req.ch;

    g_return_val_if_fail( ch >=0 && ch < WEB_NUM_VIDEO_CH, WEBBASE_ERR_RET_INTERNAL );

    if( nf_notify_get_param0( "vloss" ) & (0x1<<ch) ) {
        is_failed = 1;
    }else{

        do {

            if( !is_request ) // jpeg �청
                is_request = nf_jpeg_man_request_snapshot( ch, NF_SECOND_SIZE, JPEG_REQUEST_TIMING );

            if( nf_jpeg_man_check_snapshot( ch, NF_SECOND_SIZE, JPEG_CHECK_TIMING ) )
            {
                if( nf_jpeg_man_get_snapshot( ch, NF_SECOND_SIZE, &snapshot ) )
                {
                    if(snapshot->data_size < (MAX_QUEUE_SIZE-sizeof(WEBBASE_HEADER)) )
                    {
                        data_len = snapshot->data_size;
                        memcpy(packet.data, snapshot->data, data_len);
                    }else{
                        g_warning("%s jpeg size error[%d]", __FUNCTION__,
                                snapshot->data_size);
                        is_failed = 1;
                    }
                    nf_jpeg_man_free_snapshot(snapshot);
                    break;
                }
            }
            g_usleep(33000);

        }while( --retry_cnt >0  );

        if(retry_cnt == 0)
        {
            is_failed = 1;
        }
    }

    if(is_failed)
    {

        FILE *fp = NULL;
        struct stat fstat;
#if 1
        if(stat(WEBRA2_VLOSS_FILENAME, &fstat) < 0)
        {
            g_warning("%s stat error [%s]",__FUNCTION__, WEBRA2_VLOSS_FILENAME);
            return WEBBASE_ERR_RET_INTERNAL;
        }

        if((fp = fopen(WEBRA2_VLOSS_FILENAME, "rb")) == NULL)
        {
            g_warning("%s qfopen error [%s]",__FUNCTION__, WEBRA2_VLOSS_FILENAME);
            return WEBBASE_ERR_RET_INTERNAL;
        }

#else
        if(stat(VLOSS_FILENAME, &fstat) < 0)
        {
            g_warning("%s stat error [%s]",__FUNCTION__, VLOSS_FILENAME);
            return WEBBASE_ERR_RET_INTERNAL;
        }

        if((fp = fopen(VLOSS_FILENAME, "rb")) == NULL)
        {
            g_warning("%s qfopen error [%s]",__FUNCTION__, VLOSS_FILENAME);
            return WEBBASE_ERR_RET_INTERNAL;
        }

#endif

        fread(packet.data, fstat.st_size, 1 , fp);
        fclose(fp);
        data_len = fstat.st_size;
    }

    packet_len = sizeof(WEBBASE_HEADER) + data_len;
    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY,
                WEBBASE_FIELD_GET_JPEG, data_len) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

    static int
_webbase_packet_get_jpeg_from_stream(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET     packet;
    guint packet_len, data_len=0;
    JPEG_REQUEST jpg_req;
    gint ch = 0, retry_cnt = 30;
    gboolean is_failed = 0;

    gboolean is_request = 0;
    NF_JPEG_MAN_SNAPSHOT *snapshot = NULL;
    NF_JPEG_SIZE_E jpegSize = NF_SECOND_SIZE;

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(JPEG_REQUEST);

    memcpy(&packet, buff_rcv, packet_len );
    memcpy(&jpg_req, packet.data, sizeof(JPEG_REQUEST));

    ch = jpg_req.ch;
    jpegSize = jpg_req.stream == 1 ? NF_SECOND_SIZE : NF_MAIN_SIZE;

    g_return_val_if_fail( ch >=0 && ch < WEB_NUM_VIDEO_CH, WEBBASE_ERR_RET_INTERNAL );

    if( nf_notify_get_param0( "vloss" ) & (0x1<<ch) ) {
        is_failed = 1;
    }else{
        do {
            if( !is_request ) // jpeg �청
                is_request = nf_jpeg_man_request_snapshot( ch, jpegSize, JPEG_REQUEST_TIMING );

            if( nf_jpeg_man_check_snapshot( ch, jpegSize, JPEG_CHECK_TIMING ) )
            {
                if( nf_jpeg_man_get_snapshot( ch, jpegSize, &snapshot ) )
                {
                    if(snapshot->data_size < (MAX_QUEUE_SIZE-sizeof(WEBBASE_HEADER)) )
                    {
                        data_len = snapshot->data_size;
                        memcpy(packet.data, snapshot->data, data_len);
                    }else{
                        g_warning("%s jpeg size error[%d]", __FUNCTION__,
                                snapshot->data_size);
                        is_failed = 1;
                    }
                    nf_jpeg_man_free_snapshot(snapshot);
                    break;
                }
            }
            g_usleep(33000);

        }while( --retry_cnt >0  );

        if(retry_cnt == 0)
        {
            is_failed = 1;
        }
    }

    if(is_failed)
    {

        FILE *fp = NULL;
        struct stat fstat;
#if 1
        if(stat(WEBRA2_VLOSS_FILENAME, &fstat) < 0)
        {
            g_warning("%s stat error [%s]",__FUNCTION__, WEBRA2_VLOSS_FILENAME);
            return WEBBASE_ERR_RET_INTERNAL;
        }

        if((fp = fopen(WEBRA2_VLOSS_FILENAME, "rb")) == NULL)
        {
            g_warning("%s qfopen error [%s]",__FUNCTION__, WEBRA2_VLOSS_FILENAME);
            return WEBBASE_ERR_RET_INTERNAL;
        }

#else
        if(stat(VLOSS_FILENAME, &fstat) < 0)
        {
            g_warning("%s stat error [%s]",__FUNCTION__, VLOSS_FILENAME);
            return WEBBASE_ERR_RET_INTERNAL;
        }

        if((fp = fopen(VLOSS_FILENAME, "rb")) == NULL)
        {
            g_warning("%s qfopen error [%s]",__FUNCTION__, VLOSS_FILENAME);
            return WEBBASE_ERR_RET_INTERNAL;
        }

#endif

        fread(packet.data, fstat.st_size, 1 , fp);
        fclose(fp);
        data_len = fstat.st_size;
    }

    packet_len = sizeof(WEBBASE_HEADER) + data_len;
    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_JPEG, data_len) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

    static int
_webbase_packet_get_jpeg_from_playback_stream(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET     packet;
    guint packet_len, data_len=0;
    JPEG_REQUEST_FROM_PLAYBACK jpg_req;
    gint ch = 0, retry_cnt = 30;
    gint s_time=0, s_usec;
    gint width=0, height=0;
    gint size=0;
    void* out_buffer = NULL;
    NF_JPEG_SIZE_E jpegSize = NF_SECOND_SIZE;

    GTimeVal min_value_for_correction, max_value_for_correction, out_time;

    gboolean is_success = 0;
    gboolean is_request = 0;
    //g_message("%s IN", __FUNCTION__);

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(JPEG_REQUEST_FROM_PLAYBACK);

    memcpy(&packet, buff_rcv, packet_len );
    memcpy(&jpg_req, packet.data, sizeof(JPEG_REQUEST_FROM_PLAYBACK));

    ch = jpg_req.ch;
    s_time = jpg_req.s_time;
    s_usec = jpg_req.s_msec*1000; // calculating milisec to microsec
    jpegSize = jpg_req.stream == 1 ? NF_SECOND_SIZE : NF_MAIN_SIZE;

    // //calculating searching range (-10ms~+10ms)
    // if(s_usec < 10000) {
    //   min_value_for_correction.tv_sec = s_time-1;
    //   min_value_for_correction.tv_usec = G_USEC_PER_SEC+s_usec-10000;
    //   max_value_for_correction.tv_sec = s_time;
    //   max_value_for_correction.tv_usec = s_usec+10000;
    // } else {
    //   min_value_for_correction.tv_sec = s_time;
    //   min_value_for_correction.tv_usec = s_usec-10000;
    //   max_value_for_correction.tv_sec = s_time;
    //   max_value_for_correction.tv_usec = s_usec+10000;
    // }

    min_value_for_correction.tv_sec = s_time;
    min_value_for_correction.tv_usec = s_usec;
    max_value_for_correction.tv_sec = s_time+1;
    max_value_for_correction.tv_usec = s_usec;

    g_message("%s %d min.tv_sec[%ld] min.tv_usec[%ld]", __FUNCTION__, __LINE__, min_value_for_correction.tv_sec, min_value_for_correction.tv_usec);
    g_message("%s %d max.tv_sec[%ld] max.tv_usec[%ld]", __FUNCTION__, __LINE__, max_value_for_correction.tv_sec, max_value_for_correction.tv_usec);

    g_return_val_if_fail( ch >=0 && ch < WEB_NUM_VIDEO_CH, WEBBASE_ERR_RET_INTERNAL );

    is_success = nf_play_get_thumbnail_jpeg(ch, 
                               min_value_for_correction, max_value_for_correction,
                               &width, &height,
                               &size,
                               &out_buffer,
                               &out_time,
                               jpegSize);

    g_message("%s %d is_success[%d]", __FUNCTION__, __LINE__, is_success);

    if(is_success == TRUE) {
      memcpy(packet.data, out_buffer, size);
    } else {
      FILE *fp = NULL;
      struct stat fstat;

      if(stat(WEBRA2_VLOSS_FILENAME, &fstat) < 0) {
          g_warning("%s stat error [%s]",__FUNCTION__, WEBRA2_VLOSS_FILENAME);
          return WEBBASE_ERR_RET_INTERNAL;
      }

      if((fp = fopen(WEBRA2_VLOSS_FILENAME, "rb")) == NULL) {
          g_warning("%s qfopen error [%s]",__FUNCTION__, WEBRA2_VLOSS_FILENAME);
          return WEBBASE_ERR_RET_INTERNAL;
      }
    }

    if(out_buffer != NULL) {
      g_free(out_buffer);
    }

    packet_len = sizeof(WEBBASE_HEADER) + size;
    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY,
                WEBBASE_FIELD_GET_JPEG, packet_len) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

static int
_webbase_packet_get_jpeg_raw_from_playback(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET     packet;
    guint packet_len, data_len=0;
    JPEG_REQUEST_FROM_PLAYBACK jpg_req;
    gint ch = 0, retry_cnt = 30;
    gint s_time=0, s_usec;
    gint width=0, height=0;
    gint size=0;
    void* out_buffer = NULL;

    GTimeVal min_value_for_correction, max_value_for_correction, out_time;

    gboolean is_success = 0;
    gboolean is_request = 0;
    //g_message("%s IN", __FUNCTION__);

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(JPEG_REQUEST_FROM_PLAYBACK);

    memcpy(&packet, buff_rcv, packet_len );
    memcpy(&jpg_req, packet.data, sizeof(JPEG_REQUEST_FROM_PLAYBACK));

    ch = jpg_req.ch;
    s_time = jpg_req.s_time;
    s_usec = jpg_req.s_msec*1000; // calculating milisec to microsec

    // //calculating searching range (-10ms~+10ms)
    // if(s_usec < 10000) {
    //   min_value_for_correction.tv_sec = s_time-1;
    //   min_value_for_correction.tv_usec = G_USEC_PER_SEC+s_usec-10000;
    //   max_value_for_correction.tv_sec = s_time;
    //   max_value_for_correction.tv_usec = s_usec+10000;
    // } else {
    //   min_value_for_correction.tv_sec = s_time;
    //   min_value_for_correction.tv_usec = s_usec-10000;
    //   max_value_for_correction.tv_sec = s_time;
    //   max_value_for_correction.tv_usec = s_usec+10000;
    // }

    min_value_for_correction.tv_sec = s_time;
    min_value_for_correction.tv_usec = s_usec;
    max_value_for_correction.tv_sec = s_time+1;
    max_value_for_correction.tv_usec = s_usec;

    g_message("%s %d min.tv_sec[%ld] min.tv_usec[%ld]", __FUNCTION__, __LINE__, min_value_for_correction.tv_sec, min_value_for_correction.tv_usec);
    g_message("%s %d max.tv_sec[%ld] max.tv_usec[%ld]", __FUNCTION__, __LINE__, max_value_for_correction.tv_sec, max_value_for_correction.tv_usec);

    g_return_val_if_fail( ch >=0 && ch < WEB_NUM_VIDEO_CH, WEBBASE_ERR_RET_INTERNAL );

    is_success = nf_play_get_thumbnail_jpeg(ch, 
                               min_value_for_correction, max_value_for_correction,
                               &width, &height,
                               &size,
                               &out_buffer,
                               &out_time,
                               NF_SECOND_SIZE);

    g_message("%s %d is_success[%d]", __FUNCTION__, __LINE__, is_success);

    if(is_success == TRUE) {
      memcpy(packet.data, out_buffer, size);
    } else {
      FILE *fp = NULL;
      struct stat fstat;

      if(stat(WEBRA2_VLOSS_FILENAME, &fstat) < 0) {
          g_warning("%s stat error [%s]",__FUNCTION__, WEBRA2_VLOSS_FILENAME);
          return WEBBASE_ERR_RET_INTERNAL;
      }

      if((fp = fopen(WEBRA2_VLOSS_FILENAME, "rb")) == NULL) {
          g_warning("%s qfopen error [%s]",__FUNCTION__, WEBRA2_VLOSS_FILENAME);
          return WEBBASE_ERR_RET_INTERNAL;
      }
    }

    if(out_buffer != NULL) {
      g_free(out_buffer);
    }

    packet_len = sizeof(WEBBASE_HEADER) + size;
    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY,
                WEBBASE_FIELD_GET_JPEG, packet_len) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

static int 
_webbase_packet_get_thumbnail(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
  WEBBASE_PACKET_THUMBNAIL packet;
  guint packet_len, data_len=0, target_channel=0, width=0, height=0, size=0;
  THUMBNAIL_REQUEST thumbnail_req;
  GTimeVal min_target_time, max_target_time, out_time;
  gchar* out_buffer = NULL;
  // gchar base64_buffer[MAX_DATA_SIZE];

  gboolean result = FALSE;

  packet_len = sizeof(WEBBASE_HEADER) +  sizeof(THUMBNAIL_REQUEST);

  memcpy(&packet, buff_rcv, packet_len );
  memcpy(&thumbnail_req, packet.data, sizeof(THUMBNAIL_REQUEST));

  target_channel = thumbnail_req.ch;
  min_target_time.tv_sec = thumbnail_req.timestamp;
  max_target_time.tv_sec = thumbnail_req.timestamp+1;

  result = nf_play_get_thumbnail_jpeg(target_channel,
                                      min_target_time, max_target_time,
                                      &width, &height,
                                      &size,
                                      &out_buffer,
                                      &out_time,
                                      NF_SECOND_SIZE);

  if (result == TRUE) {
    memset(packet.data, 0x00, sizeof(packet.data));
    webra_base64_encode(out_buffer, strlen(out_buffer), packet.data);
  } else {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  data_len = strlen(packet.data);
  g_message("%s", packet.data);

  packet_len = sizeof(WEBBASE_HEADER) + data_len;
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_THUMBNAIL, data_len) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }


  return WEBBASE_ERR_RET_SUCCESS;
}

static int
_webbase_packet_get_va_xml_raw(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
#ifdef _SUPPORT_DMVA
  WEBBASE_PACKET_VAXML     packet;
  guint packet_len, data_len=0;
  XML_REQUEST xml_req;
  gint ch = 0, retry_cnt = 30;
  gboolean ext = FALSE;
  gboolean is_failed = 0;
  
  guint analysis_type = 0;
  gboolean ai_act = FALSE;
  gboolean classicva_act = FALSE;
  gchar buff[128];
  int is_modified = 0;			// Optional Parameter(AcitveX Or External Client)
  
  //g_message("%s IN", __FUNCTION__);

  memset(buff, 0x00, sizeof(buff));

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(XML_REQUEST);

  memcpy(&packet, buff_rcv, packet_len );
  memcpy(&xml_req, packet.data, sizeof(XML_REQUEST));

  ch = xml_req.ch;
  is_modified = xml_req.ext;
  g_return_val_if_fail( ch >=0 && ch < WEB_NUM_VIDEO_CH, WEBBASE_ERR_RET_INTERNAL );

  memset(buff, 0x00, sizeof(buff));
  snprintf(buff, sizeof(buff), "cam.dvabx.cfg.R%d.act", ch);
  ai_act = nf_sysdb_get_bool(buff);

  memset(buff, 0x00, sizeof(buff));
  snprintf(buff, sizeof(buff), "cam.vca.cfg.R%d.act", ch);
  classicva_act = nf_sysdb_get_bool(buff);

  if(ai_act == TRUE) {
    nf_ipcam_ai_config_xml_export(packet.data, ch, is_modified);
    g_usleep(33000);
  } else if(classicva_act == TRUE) {
    nf_ipcam_va_config_xml_export(packet.data, ch, is_modified);
    g_usleep(33000);
  } else {
    snprintf(packet.data, sizeof(packet.data), "<none></none>");
  }
  data_len = strlen(packet.data);
  g_message("%s", packet.data);

  packet_len = sizeof(WEBBASE_HEADER) + data_len;
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_VAXML_RAW, data_len) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
#else
  return WEBBASE_ERR_RET_SUCCESS;
#endif
}

    static int
_webbase_packet_get_log(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET     packet;
    guint packet_len, data_len=0;
    gint ch = 0, retry_cnt = 30;
    gboolean is_failed = 0;

    gboolean ret = 0;
    WEBBASE_LOG_REQ         logreq;
    char url[256];
    char afilepath[256];
    char menu[33] = {0,};

    struct stat st;

    int lfd;

    packet_len = sizeof(WEBBASE_HEADER) + sizeof(logreq);

    memcpy(&packet, buff_rcv, packet_len );
    memcpy(&logreq, packet.data, sizeof(logreq) );

    //g_message("%s : logreq[%s] p1[%s] p2[%s] p3[%s]\n", __func__, logreq.menu, logreq.p1, logreq.p2, logreq.p3);

    if( strcmp(logreq.menu, "smart") == 0 ) {
        ret = nf_get_smartctl();
        strcpy( url, "../info/smart.log" );
        sprintf( afilepath, "/tmp/webra-info/smart.log");
    } else if( strcmp(logreq.menu, "nand") == 0 ) {
        ret = nf_get_nand_log();
        strcpy( url, "../info/nand.log" );
        sprintf( afilepath, "/tmp/webra-info/nand.log");
    } else if( strcmp(logreq.menu, "proc") == 0 ) {
        ret = nf_get_proc(logreq.p1, logreq.p2, logreq.p3);
        strcpy( url, "../info/proc.log" );
        sprintf( afilepath, "/tmp/webra-info/proc.log");
    } else if( strcmp(logreq.menu, "sysdb") == 0 ) {
        ret = nf_get_sysdb();
        strcpy( url, "../info/nf_sysdb.conf" );
        sprintf( afilepath, "/tmp/webra-info/nf_sysdb.conf");
    } else {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    if( !ret ) {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    do {
        lfd = open(afilepath, O_RDWR);

        if( lfd > 0 ) {
            fstat(lfd, &st);
            data_len = st.st_size;
            close(lfd);

            //g_message("%s filepath[%s] size[%d]", __func__, afilepath, data_len);
            break;
        } else {
            g_warning("%s file(%s) open error", __func__, afilepath);
        }

        g_usleep(33000);
    } while( --retry_cnt > 0 );

    is_failed = (retry_cnt == 0 ) ? 1 : 0;

    if( is_failed ) {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    memcpy( packet.data, url, sizeof(url) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY,
                WEBBASE_FIELD_GET_LOG, sizeof(url) ) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

gchar* _get_login_password(gchar *id)
{
    gint i;
    gint usrcnt = nf_sysdb_get_uint("usr.UCNT");

    g_return_val_if_fail( id != NULL, NULL );

    for (i = 0; i < usrcnt; i++)
    {
        gchar *db_user_name;
        gchar buff[256];

        snprintf(buff, sizeof(buff), "usr.U%d.name", i);
        db_user_name = nf_sysdb_get_str_nocopy(buff);

        if ( !strncmp(db_user_name, id, strlen(db_user_name) ) )
        {
            snprintf(buff, sizeof(buff), "usr.U%d.pass", i);
            return nf_sysdb_get_str(buff);
        }
    }

    return NULL;
}

    static int
_webbase_packet_get_login_passwd(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET     packet;
    WEBBASE_HEADER     header;
    guint packet_len;
    gchar *passwd;

    memcpy(&header, buff_rcv, sizeof(WEBBASE_HEADER) );

    passwd = _get_login_password(header.id);

    if ( passwd == NULL )
    {
        g_warning("%s id[%s] passwd == NULL", __FUNCTION__, header.id);
        return WEBBASE_ERR_RET_INTERNAL;
    }

    packet_len = sizeof(WEBBASE_HEADER) + 256;

    memset( &packet, 0x00, sizeof(WEBBASE_PACKET) );
#if 0 // memory issue
    memcpy( packet.data, passwd, 256 );
#else
    strncpy( packet.data, passwd, sizeof(packet.data));
#endif

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY,
                WEBBASE_FIELD_GET_LOGIN_PASSWORD, 256) != WEBBASE_ERR_RET_SUCCESS)
    {
        g_free(passwd);
        return WEBBASE_ERR_RET_INTERNAL;
    }

    g_free(passwd);

    return WEBBASE_ERR_RET_SUCCESS;
}

uint getUsrCovert(const char *login_user)
{
  int usrcnt;
  int i;
  int ch;
  char buff[128];
  char group_cv[16], buf2[32];
  char ucovert[17] = {0,};
  char gcovert[17] = {0,};
  char login_group[33] = {0,};

  uint usrcovert = 0, camcovert = 0;
  uint covert = 0;

  int login_idx;

  usrcnt = nf_sysdb_get_uint("usr.UCNT");

  WEB_DBG("u[%s]", login_user);

  for( i=0 ; i < usrcnt ; i++ ) {
    char user[33];

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.name", i);

    if( strcmp( login_user, nf_sysdb_get_str_nocopy(buff) ) == 0 ) {
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "usr.U%d.grpname", i);
      snprintf( login_group, sizeof(login_group), "%s", nf_sysdb_get_str_nocopy(buff) );
      login_idx = i;

      WEB_DBG("g [%s]", login_group);

      if( strcmp( login_group, "ADMIN" ) == 0 ) {
        strcpy(group_cv, "cv_admin");
      } else if( strcmp( login_group, "MANAGER" ) == 0 ) {
        strcpy(group_cv, "cv_manager");
      } else if( strcmp( login_group, "USER" ) == 0 ) {
        strcpy(group_cv, "cv_user");
      } else {
        g_warning("login group cannot be [%s]", login_group);
        strcpy(group_cv, "cv_logoff");
      }

      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "usr.U%d.covert", i);
      snprintf(ucovert, sizeof(ucovert),"%s", nf_sysdb_get_str_nocopy(buff));

      for( ch = 0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
        // user covert
        if( ucovert[ch] == '1' ) {
          usrcovert |= (1 << ch);
        }

        // group covert
        snprintf(buf2, sizeof(buf2), "cam.C%d.%s", ch, group_cv);
        if( nf_sysdb_get_bool(buf2) ) {
          camcovert |= (1 << ch);
        }
      }

      covert = (usrcovert | camcovert);

      break;
    }
  }

  return covert;
}

static int _webbase_packet_get_user_covert(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_USR_COVERT_INFO covert;
  WEBBASE_PACKET     packet;
  WEBBASE_HEADER     header;
  gchar login_user[33] = {0,};
  gchar login_group[33] = {0,};
  gchar buff[128] = {0,};
  guint packet_len, login_idx, grpidx;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_USR_COVERT_INFO);
  memcpy(&header, buff_rcv, sizeof(WEBBASE_HEADER) );
  snprintf( login_user, sizeof(login_user), "%s", header.id );
  memcpy( &packet, buff_rcv, packet_len );
  login_idx = getUsrGroup(login_user, login_group);
  covert.covert = getUsrCovert( login_user );

  if( strcmp(login_group, "ADMIN") == 0 ) {
    grpidx = 0;
  } else if( strcmp(login_group, "MANAGER") == 0 ) {
    grpidx= 1;
  } else if( strcmp(login_group, "USER") == 0 ) {
    grpidx = 2;
  } else {
    grpidx = 3;
  }

#if DVR_TYPE == DVR_TYPE_NVR || DVR_TYPE == DVR_TYPE_DVR || DVR_TYPE == DVR_TYPE_DVR4G// TODO will be supported by all
  sprintf(buff, "usr.grp.G%d.cvt_disp", grpidx);
  covert.covert_disp = nf_sysdb_get_bool(buff);
#endif
  g_message("==========================================================" );
  g_message(" covert : %d", covert.covert );
  g_message("  disp  : %d", covert.covert_disp );
  g_message("==========================================================" );

  memcpy( packet.data, &covert, sizeof(WEBBASE_USR_COVERT_INFO) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY,
      WEBBASE_FIELD_GET_USER_COVERT, sizeof(WEBBASE_USR_COVERT_INFO)) != WEBBASE_ERR_RET_SUCCESS) {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  g_message("==========================================================" );
  return WEBBASE_ERR_RET_SUCCESS;
}

#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
int _webbase_packet_get_scm_msg(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {

  WEB_SCM_MSG_LIST msg_list;
  WEBBASE_PACKET packet;
  guint packet_len,
        i, count;
  gint  curr_index,
        first_index,
        last_index,
        get_msg_num = 0;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEB_SCM_MSG_LIST);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &msg_list, packet.data, sizeof(WEB_SCM_MSG_LIST) );
  memset( msg_list.msg, 0x00, sizeof(msg_list.msg) );

  curr_index = msg_list.count;
  first_index = webbase_get_scm_msg_first_index();
  last_index = webbase_get_scm_msg_last_index();

  if (curr_index < 0 || MAX_SCM_MSG_INDEX <= curr_index) {
    curr_index = 0;
  }

//  printf("count : %d\n", curr_index);
//  printf("first_index : %d\n", first_index);
//  printf("last_index : %d\n", last_index);

  if (first_index == -1 || last_index == -1) {
    get_msg_num = 0;

  } else if (first_index < last_index) {

    if (first_index <= curr_index && curr_index < last_index) {
      curr_index = curr_index;
    } else {
      curr_index = first_index;
    }
    get_msg_num = last_index - curr_index;

  } else {

    if (last_index <= curr_index && curr_index < first_index) {
      curr_index = curr_index;
    } else {
      if ( curr_index < last_index ) {
        get_msg_num = last_index - curr_index;
      } else {
        get_msg_num = (MAX_SCM_MSG_INDEX + last_index) - curr_index;
      }
    }
  }

//  printf("count : %d\n", curr_index);
//  printf("get_msg_num : %d\n", get_msg_num);
//  printf("==============================\n");

  if (get_msg_num >  MAX_SCM_MSG_LIST_SIZE) {
//    printf("get_msg_num is bigger then MAXIMUM VALUE.\nSet to Max\n");
    get_msg_num = MAX_SCM_MSG_LIST_SIZE;
  }

//  WEB_DEBUG("webbase_packet_get_scm_msg");
  for (i = 0; i < get_msg_num; i += 1) {
//    printf("curr_index : %d\n", curr_index);
    curr_index = webbase_get_scm_msg(curr_index, &msg_list.msg[i]);
//    printf("return_index : %d\n", curr_index);

    if (curr_index == -1) {
      break;
    }

    curr_index += 1;
    curr_index %= MAX_SCM_MSG_INDEX;
  }

  msg_list.count = get_msg_num;

  memcpy( packet.data, &msg_list, sizeof(WEB_SCM_MSG_LIST) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SCM_MSG, sizeof(WEB_SCM_MSG_LIST)) != WEBBASE_ERR_RET_SUCCESS)
  {
//  WEB_DEBUG("WEBBASE_ERR_RET_INTERNAL");
    return WEBBASE_ERR_RET_INTERNAL;
  }

//WEB_DEBUG("WEBBASE_ERR_RET_SUCCESS");
  return WEBBASE_ERR_RET_SUCCESS;

}
#endif

static int _get_mac(char *buf, int buf_len)
{
  NF_NETIF_GET_INFO ret_net_info;
  if (buf_len < 32) return -1;

  memset(buf, 0x00, 32);
  nf_netif_get_info(&ret_net_info);
  sprintf(buf,"%02x%02x%02x%02x%02x%02x",
      (guchar)ret_net_info.mac_addr[0],
      (guchar)ret_net_info.mac_addr[1],
      (guchar)ret_net_info.mac_addr[2],
      (guchar)ret_net_info.mac_addr[3],
      (guchar)ret_net_info.mac_addr[4],
      (guchar)ret_net_info.mac_addr[5]);

  return 0;
}

static int _get_ipaddr_str(char *buf, int buf_len)
{
  NF_NETIF_GET_INFO info;

  memset(buf, 0x00, buf_len);
  memset(&info, 0x00, sizeof(NF_NETIF_GET_INFO));
  nf_netif_get_info(&info);
  if (info.ipaddr == 0) return  -1;
  else {
    sprintf(buf, "%d.%d.%d.%d",
        (info.ipaddr >> 24) & 255,
        (info.ipaddr >> 16) & 255,
        (info.ipaddr >> 8) & 255,
        info.ipaddr & 255);
  }
  return 0;
}

int make_dvr_addr(char *addr, int len)
{
  gchar buf[128] = {0,};
  gchar mac[32] = {0,};
  gchar *ddnssvr;
  gchar *hostname;
  gchar *ddnssvr_ip;

  memset(addr, 0x00, len);

  snprintf(buf, sizeof(buf), "net.proto.ddnssvr");
  ddnssvr = nf_sysdb_get_str_nocopy(buf);
  snprintf(buf, sizeof(buf), "net.ddns.hostname");
  hostname = nf_sysdb_get_str_nocopy(buf);
  snprintf(buf, sizeof(buf), "net.proto.ddnssvr_ip");
  ddnssvr_ip = nf_sysdb_get_str_nocopy(buf);

  if( strlen(ddnssvr) > 0 ) {
    if( strlen(hostname) > 0 ) {
      if (!strcmp(ddnssvr, "s1.co.kr"))
        sprintf(addr, "%s", ddnssvr_ip);
      else
        sprintf(addr, "%s.%s", hostname, ddnssvr);
    } else {
      _get_mac(mac, 32);
      sprintf(addr, "%s.%s", mac, ddnssvr);
    }
  } else {
    if( _get_ipaddr_str(buf, 128) < 0 ) {
      sprintf(addr, "localhost");
    } else {
      sprintf(addr, "%s", buf);
    }
  }

  g_message("ADDR[%s]", addr);
  return 0;
}

  int
_webbase_packet_restart(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_PACKET packet;
  guint packet_len;
  int reason;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(int);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &reason, packet.data, sizeof(int) );

  g_message("--------------------------------------------------------------");
  g_message("--------------------------------------------------------------");
  g_message("--------------------------------------------------------------");
  g_message("--------------------------------------------------------------");
  g_message("                  restart DVR by webra");
  g_message("                  reason : Openmode Changed");
  g_message("--------------------------------------------------------------");
  g_message("--------------------------------------------------------------");
  g_message("--------------------------------------------------------------");

#if WEB_FEAT_OPENMODE == 1
  scm_reboot_system(RR_INSTALLMODE_CHANGE, 5000);
#endif

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_RESTART, sizeof(int)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

/*******************************************************************************
 * find password scenario                                                      *
 ******************************************************************************/

#if WEB_FEAT_USE_FIND_PASSWORD == 1
static gchar g_veriCode[64];
static guint g_exp_timer = 0;
static int cnt_sec = 0;

  static gint
_generate_verification_code(gchar *code) {
  gint ger_num = 0;
  GTimeVal time;

  g_get_current_time(&time);

  ger_num = (time.tv_sec * 2 * 8502) % 100000;

  if (ger_num < 0)
    ger_num *= -1;

  g_sprintf(code, "%05d", ger_num);

  return 0;
}

  static int
ckeck_valid_user(char* id, int method, char* address) {

  char buff[256];
  int usr_cnt, i, ret = FALSE;

  usr_cnt = nf_sysdb_get_uint("usr.UCNT");

  for ( i = 0 ; i < usr_cnt ; i += 1) {
    memset(buff, 0x00, sizeof(buff));
    sprintf(buff, "usr.U%d.name", i);
    if ( strcmp(id, nf_sysdb_get_str_nocopy(buff)) == 0 ) {
      memset(buff, 0x00, sizeof(buff));
      if (method == 0) { // email
        sprintf(buff, "usr.U%d.email", i);
      } else if (method == 1) { // sms
        sprintf(buff, "usr.U%d.phone", i);
      } else {
        continue;
      }
      if ( strcmp(address, nf_sysdb_get_str_nocopy(buff)) == 0 ) {
        ret = TRUE;
        break;
      }
    }
  }
  return ret;
}

  static int
get_user_index(char* id) {
  char buff[256];
  int i, usr_cnt;

  usr_cnt = nf_sysdb_get_uint("usr.UCNT");

  for ( i = 0 ; i < usr_cnt ; i += 1) {
    memset(buff, 0x00, sizeof(buff));
    sprintf(buff, "usr.U%d.name", i);
    if ( strcmp(id, nf_sysdb_get_str_nocopy(buff)) == 0 ) {
      return i;
    }
  }
  return -1;
}

  static gboolean
_exp_update_proc(gpointer data) {
  char buf[64];
  if (g_exp_timer == 0) return FALSE;

  cnt_sec -= 1;
  if (cnt_sec < 0) {

    memset(g_veriCode, 0x00, sizeof(g_veriCode));
    if (g_exp_timer) {
      g_source_remove(g_exp_timer);
      g_exp_timer = 0;
    }

    return FALSE;
  }

  return TRUE;
}

  static gint
_send_mail_verification_code(gchar *code, char* address) {
  NF_MAIL_SEND_SERVER server_info;
  NF_MAIL_SEND_CONTENT content_info;

  GError *error = NULL;
  gint err_code = 0;

  memset(&server_info, 0x00, sizeof(NF_MAIL_SEND_SERVER));
  memset(&content_info, 0x00, sizeof(NF_MAIL_SEND_CONTENT));

  strcpy(server_info.smtp_server, "SMTP.DVRLINK.NET");
  strcpy(server_info.smtp_user, "test");
  strcpy(server_info.smtp_passwd, "test4smtp");
  server_info.smtp_port = 25;
  server_info.smtp_security = 0;

  content_info.to_cnt = 1;
  strcpy(content_info.subject, "verification code");
  strcpy(content_info.contents, code);
  strcpy(content_info.from, address);
  strcpy(content_info.to[0], address);

  if (nf_mail_send_test(&server_info, &content_info, &error) == FALSE) {
    if (error) {
      err_code = error->code;
      g_error_free(error);
    }
  }
  else err_code = 1;

  return err_code;
}

#if defined(WEB_FEAT_USE_SMS_SETTING)
  static gint
_send_sms_verification_code(gchar *code, char* number) {
  NF_SMS_SEND_DATA data;

  memset(&data, 0x00, sizeof(NF_SMS_SEND_DATA));

  strcpy(data.receiver[0], number);
  strcpy(data.text, code);
  data.receiver_cnt = 1;

  return nf_sms_find_s1_password(&data);
}
#endif

  static int
webbase_packet_recovery_get_user_list(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
  WEBBASE_PACKET packet;
  guint packet_len;
  int i;
  char buff[256];
  WEBBASE_RECOVERY_GET_USER_LIST user_list;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_RECOVERY_GET_USER_LIST);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &user_list, packet.data, sizeof(user_list));

  g_message("--------------------------------------------------------------");
  g_message("webbase_packet_recovery_get_user_list");
  user_list.user_cnt = (char)nf_sysdb_get_uint("usr.UCNT");
  for (i = 0; i < user_list.user_cnt ; i += 1) {
    memset( buff, 0x00, sizeof(buff));
    sprintf( buff, "usr.U%d.name", i);
    snprintf( user_list.user[i], sizeof(char) * 32, "%s", nf_sysdb_get_str_nocopy(buff) );

    memset( buff, 0x00, sizeof(buff));
    sprintf( buff, "usr.U%d.email", i);
    if (strlen ( nf_sysdb_get_str_nocopy(buff) ) > 0) {
      user_list.email[i] = 1;
    } else {
      user_list.email[i] = 0;
    }

#if defined(WEB_FEAT_USE_SMS_SETTING)
    memset( buff, 0x00, sizeof(buff));
    sprintf( buff, "usr.U%d.phone", i);
    if (strlen ( nf_sysdb_get_str_nocopy(buff) ) > 0) {
      user_list.sms[i] = 1;
    } else {
      user_list.sms[i] = 0;
    }
  }
#endif
  g_message("--------------------------------------------------------------");

  memcpy( packet.data, &user_list, sizeof(WEBBASE_RECOVERY_GET_USER_LIST));

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_RECOVERY_GET_USER_LIST, sizeof(WEBBASE_RECOVERY_GET_USER_LIST)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

  static int
webbase_packet_recovery_auth_user(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
  WEBBASE_PACKET packet;
  guint packet_len;
  WEBBASE_RECOVERY_AUTH_USER user;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_RECOVERY_AUTH_USER);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &user, packet.data, sizeof(WEBBASE_RECOVERY_AUTH_USER));

  g_message("--------------------------------------------------------------");
  g_message("webbase_packet_recovery_auth_user");
  g_message("user : %s", user.user);
  g_message("method : %d", user.method);
  g_message("address : %s", user.address);
  g_message("--------------------------------------------------------------");

  user.ret = ckeck_valid_user(user.user, user.method, user.address);

  memcpy( packet.data, &user, sizeof(WEBBASE_RECOVERY_AUTH_USER));

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_RECOVERY_AUTH_USER, sizeof(WEBBASE_RECOVERY_AUTH_USER)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

  static int
webbase_packet_recovery_send_auth_code(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
  WEBBASE_PACKET packet;
  guint packet_len;
  WEBBASE_RECOVERY_SEND_AUTH_CODE ret;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_RECOVERY_SEND_AUTH_CODE);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &ret, packet.data, sizeof(WEBBASE_RECOVERY_SEND_AUTH_CODE));

  g_message("--------------------------------------------------------------");
  g_message("webbase_packet_recovery_send_auth_code");
  g_message("user : %s", ret.user);
  g_message("method : %d", ret.method);
  g_message("address : %s", ret.address);
  g_message("--------------------------------------------------------------");

  ret.ret = FALSE;
  if ( ckeck_valid_user(ret.user, ret.method, ret.address) ) {
    _generate_verification_code(g_veriCode);
    switch(ret.method) {
      case 0: // email
        ret.ret = _send_mail_verification_code(g_veriCode, ret.address);
        break;
      case 1: // sms
        ret.ret = _send_sms_verification_code(g_veriCode, ret.address);
        break;
    }
  }

  if (ret.ret == TRUE) {
    // timer start
    cnt_sec = 601; // 10min 1sec
    g_exp_timer = g_timeout_add(1000, _exp_update_proc, 0);
  }

  memcpy( packet.data, &ret, sizeof(WEBBASE_RECOVERY_SEND_AUTH_CODE));

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_RECOVERY_SEND_AUTH_CODE, sizeof(WEBBASE_RECOVERY_SEND_AUTH_CODE)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

  static int
webbase_packet_recovery_input_auth_code(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
  WEBBASE_PACKET packet;
  guint packet_len;
  WEBBASE_RECOVERY_INPUT_AUTH_CODE code;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_RECOVERY_INPUT_AUTH_CODE);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &code, packet.data, sizeof(WEBBASE_RECOVERY_INPUT_AUTH_CODE));

  g_message("--------------------------------------------------------------");
  g_message("webbase_packet_recovery_input_auth_code");
  g_message("user : %s", code.user);
  g_message("auth_code : %s", code.auth_code);
  g_message("--------------------------------------------------------------");

  code.use_complex_pw = FALSE;
  code.ret = FALSE;

  if (strcmp(code.auth_code, g_veriCode) == 0) {
    code.ret = TRUE;
    code.use_complex_pw = nf_sysdb_get_bool("sys.security.enhanced_pw");
  }

  memcpy( packet.data, &code, sizeof(WEBBASE_RECOVERY_INPUT_AUTH_CODE));

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_RECOVERY_INPUT_AUTH_CODE, sizeof(WEBBASE_RECOVERY_INPUT_AUTH_CODE)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

  static int
webbase_packet_recovery_set_new_password(NfWebbase *self, int fd, WEBBASE_HEADER *buff_rcv) {
  WEBBASE_PACKET packet;
  guint packet_len;
  WEBBASE_RECOVERY_SET_NEW_PASSWORD passwd;
  GTimeVal tvTemp;
  int index;
  char buff[256];

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_RECOVERY_SET_NEW_PASSWORD);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &passwd, packet.data, sizeof(WEBBASE_RECOVERY_SET_NEW_PASSWORD));

  g_message("--------------------------------------------------------------");
  g_message("webbase_packet_recovery_set_new_password");
  g_message("user : %s", passwd.user);
  g_message("pw : %s", passwd.pw);
  g_message("auth_code : %s", passwd.auth_code);
  g_message("--------------------------------------------------------------");

  passwd.ret = FALSE;

  g_message("cmp : %d", strcmp(passwd.auth_code, g_veriCode));
  g_message("passwd.auth_code : %s", passwd.auth_code);
  g_message("g_veriCode : %s", g_veriCode);
  if (strcmp(passwd.auth_code, g_veriCode) == 0) {
    index = get_user_index(passwd.user);
    g_message("index : %d", index);
    if (index >= 0) {
      g_message("index >= 0");
      memset(buff, 0x00, sizeof(buff));
      sprintf(buff, "usr.U%d.pass", index);
      nf_sysdb_set_str(buff, passwd.pw);

      memset(&tvTemp, 0, sizeof(GTimeVal));
      g_get_current_time(&tvTemp);
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "usr.U%d.pw_last_changed", index);
      nf_sysdb_set_uint(buff, tvTemp.tv_sec);

      // 5 is WEBSVR_SYSDB_CATE_USR
      nf_sysdb_lock(5);
      nf_sysdb_save(_sysdb_cate_list[5]);
      nf_notify_fire_params("sysdb_change", 5, 0, 0, 0);
      nf_sysdb_unlock(5);
      nf_sysdbchange_make_authfile(NULL);
      passwd.ret = TRUE;
    }
  }

  memcpy( packet.data, &passwd, sizeof(WEBBASE_RECOVERY_SET_NEW_PASSWORD));

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_RECOVERY_SET_NEW_PASSWORD, sizeof(WEBBASE_RECOVERY_SET_NEW_PASSWORD)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}
#endif


//check init_pw_changed from db.
int _webbase_init_password_changed_check(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_PACKET    packet;
  WEBBASE_HEADER    header;

  guint packet_len;

  gchar login_user[33] = {0, };
  gchar login_group[33] = {0, };
  guint login_idx, init_pw_changed;

  char buff[128];

  packet_len = sizeof(WEBBASE_HEADER);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &header, &packet.header, sizeof(WEBBASE_HEADER));

  //memset( &header, 0x00, sizeof(header) );
  //memcpy( &header, buff_rcv, sizeof(header) );
  memset( login_user, 0x00, sizeof(login_user) );
  memset( buff, 0x00, sizeof(buff) );

  snprintf(login_user, sizeof(login_user), "%s", header.id);

  //get login user index.
  login_idx = getUsrGroup(login_user, login_group);

  //get init_pw_changed value.
  memset(buff, 0x00, sizeof(buff));
  snprintf(buff, sizeof(buff), "usr.U%d.init_pw_changed", login_idx);
  init_pw_changed = nf_sysdb_get_uint(buff);

  //check init_pw_changed value.
  if( (strcmp(login_user, "ADMIN") != 0) && init_pw_changed == 0 )
  {
    //in case of password is not changed yet.
    return WEBBASE_ERR_RET_NOT_INITIALIZED_PASSWORD;
  }

  //in case of password id changed.

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_RENEWCHECK, sizeof(WEBBASE_RECOVERY_SET_NEW_PASSWORD)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int _webbase_packet_init_password_changed_failed(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET     packet;
    guint packet_len;

#ifdef _WEBDEBUG_APP
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER);

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_CHECK_INIT_PASSWORD_FAIL, 0) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

//check if password is changed.
int _webbase_set_live_check_change_password(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_USER_CHANGE_PASSWORD  password;
  WEBBASE_PACKET    packet;
  WEBBASE_HEADER    header;

  guint packet_len;

  gchar login_user[33] = {0, };
  gchar login_group[33] = {0, };

  gchar pre_password[33] = {0,};

  guint login_idx;

  char buff[128];

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_USER_CHANGE_PASSWORD);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &header, &packet.header, sizeof(WEBBASE_HEADER));
  memcpy( &password, packet.data, sizeof(WEBBASE_USER_CHANGE_PASSWORD) );

  //memset( &header, 0x00, sizeof(header) );
  //memcpy( &header, buff_rcv, sizeof(header) );
  memset( login_user, 0x00, sizeof(login_user) );
  memset( buff, 0x00, sizeof(buff) );

  snprintf(login_user, sizeof(login_user), "%s", header.id);

  //get login user index.
  login_idx = getUsrGroup(login_user, login_group);

  //get password from db.
  memset(buff, 0x00, sizeof(buff));
  snprintf(buff, sizeof(buff), "usr.U%d.pass", login_idx);
  snprintf(pre_password, sizeof(pre_password), "%s", nf_sysdb_get_str_nocopy(buff));

  //g_message("%s packet.data:%s pre_pass:%s pass:%s", __FUNCTION__, packet.data, pre_password, password.password);


  //in case of password id changed.
  if(strcmp(password.password, pre_password) == 0)
  {
    memset(password.password, 0x00, sizeof(password.password));
    memcpy(packet.data, "1", sizeof(password));
  }
  else
  {
    memset(password.password, 0x00, sizeof(password.password));
    memcpy(packet.data, "0", sizeof(password));
  }

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_RENEWCHECK, sizeof(WEBBASE_RECOVERY_SET_NEW_PASSWORD)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int _webbase_get_live_get_password(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_USER_CHANGE_PASSWORD  password;
  WEBBASE_PACKET    packet;
  WEBBASE_HEADER    header;

  guint packet_len;

  gchar login_user[33] = {0, };
  gchar login_group[33] = {0, };

  gchar pre_password[33] = {0,};

  guint login_idx;

  char buff[128];

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_USER_CHANGE_PASSWORD);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &header, &packet.header, sizeof(WEBBASE_HEADER));

  memset( login_user, 0x00, sizeof(login_user) );
  memset( buff, 0x00, sizeof(buff) );

  //get login id from header.
  snprintf(login_user, sizeof(login_user), "%s", header.id);

  //get login user index.
  login_idx = getUsrGroup(login_user, login_group);

  //get password from db.
  memset(buff, 0x00, sizeof(buff));
  snprintf(buff, sizeof(buff), "usr.U%d.pass", login_idx);
  snprintf(password.password, sizeof(password), "%s", nf_sysdb_get_str_nocopy(buff));

  memcpy( &packet.data, &password.password, sizeof(WEBBASE_USER_CHANGE_PASSWORD));

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_RENEWCHECK, sizeof(WEBBASE_RECOVERY_SET_NEW_PASSWORD)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

////////

    static int
_webbase_packet_set_sequrinet_fact_enabled(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_PACKET    packet;
  WEBBASE_HEADER    header;
  guint on;
  guint packet_len;
  gchar login_user[33] = {0, };

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(guint);
  memcpy(&header, buff_rcv, sizeof(WEBBASE_HEADER) );

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &on, packet.data, sizeof(guint));

  g_message("%s[%d] : %d\n", __func__, __LINE__, on);
  memset( login_user, 0x00, sizeof(login_user) );

  snprintf(login_user, sizeof(login_user), "%s", header.id);

  switch(on) {
    case 0:
    case 1:
      if( (strcmp(login_user, "ADMIN") == 0)  )
      {
        g_message("%s[%d] : %d\n", __func__, __LINE__, on);
        nf_sysdb_set_bool("sys.sequrinet.factory_enabled", on);
      } else {
        g_message("%s[%d] : %d\n", __func__, __LINE__, on);
        on = 401;
      }
      break;
    default:
      on = (guint) nf_sysdb_get_bool("sys.sequrinet.factory_enabled");
      break;
  }

  memcpy( packet.data, &on, sizeof(guint));

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY,
    WEBBASE_FIELD_SET_SEQURINET_ENABLED, sizeof(guint))
    != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_video_status(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_VIDEO_STATUS status;
  WEBBASE_PACKET     packet;
  guint packet_len;

  gint ch, i;
  guint vloss = 0;
  guint novideo = 0;
  guint vid_valid = 0;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_VIDEO_STATUS);

  vloss = nf_notify_get_param0("vloss");
  novideo = nf_notify_get_param1("vloss");
  //vid_valid = nf_notify_get_param2("vloss");
  vid_valid = nf_notify_get_param_idx("vloss", 2);

  //memcpy( &packet, buff_rcv, packet_len );
  memset( &status, 0x00, sizeof(WEBBASE_VIDEO_STATUS));
  //memcpy( &status, packet.data, sizeof(WEBBASE_VIDEO_STATUS) );

  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++) {
    if (1 & (vloss >> ch)) {
      status.act_vloss[ch] = '1';
    } else {
      status.act_vloss[ch] = '0';
    }

    if (1 & (novideo >> ch)) {
      status.act_novideo[ch] = '1';
    } else {
      status.act_novideo[ch] = '0';
    }

    if (1 & (vid_valid >> ch)) {
      status.act_vid_valid[ch] = '1';
    } else {
      status.act_vid_valid[ch] = '0';
    }
  }

  status.act_vloss[ch] = '\0';
  status.act_novideo[ch] = '\0';
  status.act_vid_valid[ch] = '\0';

  memcpy( packet.data, &status, sizeof(WEBBASE_LIVE_STATUS) );

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_LIVE_STATUS);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_LIVE_STATUS, sizeof(WEBBASE_LIVE_STATUS)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

#if WEB_MODEL_TYPE == IPX_P4 || WEB_MODEL_TYPE == IPX_L4 || WEB_MODEL_TYPE == IPX_M4 || WEB_MODEL_TYPE == IPX_P4E || WEB_MODEL_TYPE == IPX_M4E
int webbase_packet_set_display(NfWebbase *self, int fd ,char *buff_rcv)
{
	WEBBASE_SET_DISPLAY display;
	WEBBASE_PACKET     packet;
	guint packet_len;

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SET_DISPLAY);
	memcpy( &packet, buff_rcv, packet_len );
	memset( &display, 0x00, sizeof(WEBBASE_SET_DISPLAY));
	memcpy( &display, packet.data, sizeof(WEBBASE_SET_DISPLAY));

	int i=0;
	int cnt=0;
	char *find=NULL;
	int display_ch[16] = {0,};
	int division=0;
	char str_division[18]={0,};
	char str_channel[50]={0,};
	char ch_arr[32]= {0,};
	NF_DISPLAY_E mode;
	char *rbuf;

	memset(ch_arr, 0xff, sizeof(ch_arr));

	display.result = WEBBASE_ERR_RET_SUCCESS;

	strncpy(str_division, display.division_mode, 16 - 1);
	strncpy(str_channel, display.channel_mapping, 48 - 1);

	if(strstr(str_division, "division"))
	{
		printf("\e[31m ## Find Division String[%s]! ## \e[0m\n", str_division);
	}
	else
	{
		printf("\e[31m ## Not Find Division String! ## \e[0m\n");
		display.result = WEBBASE_ERR_RET_PARAMETER;
	}

	find = strtok_r(str_division, "division", &rbuf);
	if(find)
	{
		division = atoi(find);
	}
	if(division == 0)
	{
		printf("\e[31m ## NOT INVALID DIVISION NUMBER !! ## \e[0m\n");
		display.result = WEBBASE_ERR_RET_PARAMETER;
	}

	printf("\e[31m ## division number[%d] \e[0m\n", division);

	find = NULL;

	find = strtok_r(str_channel, ",", &rbuf);

	while(find != NULL)
	{
		display_ch[i++]= atoi(find);
		find = strtok_r(NULL, ",", &rbuf);
		cnt++;
	}

	if(is_valid_channel_mapping(display_ch, cnt) < 0)
	{
		printf("\e[31m ## Exist Same Number! ## \e[0m\n");
		display.result = WEBBASE_ERR_RET_PARAMETER;
	}

	printf("\e[31m ## channel mapping cnt[%d] ## \e[0m\n", cnt);

	if(cnt < division)
	{
		printf("\e[31m ## Not invliad channel mapping ## \e[0m\n");
		display.result = WEBBASE_ERR_RET_PARAMETER;
	}

	for(i=0;i<cnt;i++)
	{
		ch_arr[display_ch[i]] = i;
		printf("\e[31m ### ch_arr[%d] : %d ### \e[0m\n",display_ch[i], i);
	}

	switch(division)
	{
		case 1:
		{
			mode = NF_DISPLAY_FULL;
			break;
		}
		case 4:
		{
			mode = NF_DISPLAY_QUAD;
			break;
		}
		case 6:
		{
			mode = NF_DISPLAY_HEXA_A;
			break;
		}
		case 8:
		{
			mode = NF_DISPLAY_OCTA_A;
			break;
		}
		case 9:
		{
			mode = NF_DISPLAY_NONA;
			break;
		}
		case 13:
		{
			mode = NF_DISPLAY_TRIDECA;
			break;
		}
		case 16:
		{
			mode = NF_DISPLAY_HEXADECA;
			break;
		}
	}

	if(display.result == WEBBASE_ERR_RET_SUCCESS)
	{
		if(scm_screen_live_div_change(ch_arr, mode) < 0)
		{
			printf("\e[31m ### Not Ready Do work ! ### \e[0m\n");
			display.result = WEBBASE_ERR_RET_NOT_DIPLAY_LIVE;
		}
	}
  	memcpy( packet.data, &display, sizeof(WEBBASE_SET_DISPLAY));

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_DISPLAY, sizeof(WEBBASE_SET_DISPLAY)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}
	return WEBBASE_ERR_RET_SUCCESS;
}
int is_valid_channel_mapping(int *num, int cnt)
{
	int i=0, j=0;
	if(cnt == 1)
	{
		if(num[0] >= WEB_NUM_VIDEO_CH)
		{
			return -1;
		}
	}

	for(i=0;i<cnt-1;i++)
	{
		if(num[i] >= WEB_NUM_VIDEO_CH)
			return -1;
		for(j=i+1;j<cnt;j++)
		{
			if(num[j] >= WEB_NUM_VIDEO_CH)
				return -1;
			if(num[i] == num[j])
				return -1;
		}
	}
	return 1;
}

#endif

#ifdef WEB_SUPPORT_AI == 1
int webbase_packet_get_setup_ai(NfWebbase *self, int fd ,char *buff_rcv)
{
	WEBBASE_SETUP_AI_DATA ai_setup;
	WEBBASE_PACKET packet;
	guint packet_len=0;

	gint ch = 0;

	g_message("%s IN", __FUNCTION__);

	memset(&packet, 0x00, sizeof(WEBBASE_PACKET));

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(int);
	printf("\e[31m 1 packet_len[%d] \e[0m\n", packet_len);

	memcpy(&packet, buff_rcv, packet_len );
	memcpy(&ch, packet.data, sizeof(int));

	printf("\e[31m ch[%d] \e[0m\n", ch);

	memset(&ai_setup, 0x00, sizeof(WEBBASE_SETUP_AI_DATA));

	get_ai_rule_setup(ch, &ai_setup);
	printf("\e[31m rule_cnt[%d]\e[0m\n", ai_setup.rule_cnt);

	packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SETUP_AI_DATA);
	printf("\e[31m 2 packet_len[%d] \e[0m\n", packet_len);

	memcpy( packet.data, &ai_setup, sizeof(WEBBASE_SETUP_AI_DATA));
	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SETUP_AI, sizeof(WEBBASE_SETUP_AI_DATA)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}

static int get_ai_rule_setup(int ch, WEBBASE_SETUP_AI_DATA *ai_setup)
{
	guint i = 0;
	guint rule_cnt = 0, counter_cnt = 0;
	guint index = 0;
	gboolean ai_act = FALSE;
	gboolean classicva_act = FALSE;
	gboolean built_in_va_act = FALSE;
	gchar buff[64];
	int x0 = 0, y0 = 0, x1 = 0, y1 = 0, x2 = 0, y2 = 0, x3 = 0, y3 = 0;
	int zone_add = -1, zone_minus = -1;
	char *str = NULL;
	char description_list[64];

	if ( ai_setup == NULL )
		return -1;

	memset(buff, 0x00, sizeof(buff));
	snprintf(buff, sizeof(buff), "cam.dvabx.cfg.R%d.act", ch);
	ai_act = nf_sysdb_get_bool(buff);

	memset(buff, 0x00, sizeof(buff));
	snprintf(buff, sizeof(buff), "cam.vca.cfg.R%d.act", ch);
	classicva_act = nf_sysdb_get_bool(buff);

	memset(buff, 0x00, sizeof(buff));
	snprintf(buff, sizeof(buff), "cam.dva.D%d.act", ch);
	built_in_va_act = nf_sysdb_get_bool(buff);

	if( classicva_act == TRUE )
	{
		ai_setup->ai_type = 0;
		// Zone Setup
		memset(buff, 0x00, sizeof(buff));
		snprintf(buff, sizeof(buff) - 1, "cam.vca.rule.R%d.nzones", ch);
		rule_cnt = ai_setup->rule_cnt = nf_sysdb_get_uint(buff);
		for ( i = 0; i < rule_cnt; i++ )
		{
			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.vca.rule.R%d.Z%d.name", ch, i);
			strncpy(ai_setup->rule_name[index], nf_sysdb_get_str_nocopy(buff), 32 - 1);
		
			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.vca.rule.R%d.Z%d.id", ch, i);
			ai_setup->rule_id[index] = nf_sysdb_get_uint(buff);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.vca.rule.R%d.Z%d.type", ch, i);
			ai_setup->rule_type[index] = nf_sysdb_get_uint(buff);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.vca.rule.R%d.Z%d.enabled", ch, i);
			ai_setup->rule_evt_type[index] = nf_sysdb_get_uint(buff);

			x0 = y0 = x1 = y1 = x2 = y2 = x3 = y3 = 0;
			if ( ai_setup->rule_type[index] == IVCA_RT_LINE )
			{
				ai_setup->rule_point_cnt[index] = 2;
				memset(buff, 0x00, sizeof(buff));
				snprintf(buff, sizeof(buff), "cam.vca.rule.R%d.Z%d.pt", ch, i);
				sscanf(nf_sysdb_get_str_nocopy(buff), "%d %d %d %d", &x0, &y0, &x1, &y1);
				snprintf(ai_setup->rule_point_coordinates[index], 128 - 1, "%.4f %.4f %.4f %.4f",
					x0 / 3840.0, y0 / 2160.0, x1 / 3840.0, y1 / 2160.0);
			}
			else if ( ai_setup->rule_type[index] == IVCA_RT_AREA )
			{
				ai_setup->rule_point_cnt[index] = 4;
				memset(buff, 0x00, sizeof(buff));
				snprintf(buff, sizeof(buff), "cam.vca.rule.R%d.Z%d.pt", ch, i);
				sscanf(nf_sysdb_get_str_nocopy(buff), "%d %d %d %d %d %d %d %d", &x0, &y0, &x1, &y1, &x2, &y2, &x3, &y3);
				snprintf(ai_setup->rule_point_coordinates[index], 128 - 1, "%.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f",
					x0 / 3840.0, y0 / 2160.0, x1 / 3840.0, y1 / 2160.0, x2 / 3840.0, y2 / 2160.0, x3 / 3840.0, y3 / 2160.0);

				memset(buff, 0x00, sizeof(buff));
				snprintf(buff, sizeof(buff), "cam.vca.rule.R%d.Z%d.time_sarlf", ch, i);
				strncpy(ai_setup->rule_time_threshold[index], nf_sysdb_get_str_nocopy(buff), 24 - 1);
			}
			else
				return -1;

			index++;
		}
		// Counter
		memset(buff, 0x00, sizeof(buff));
		snprintf(buff, sizeof(buff) - 1, "cam.vca.rule.R%d.ncounters", ch);
		counter_cnt = ai_setup->rule_cnt += nf_sysdb_get_uint(buff);

		for ( i = 0; i < counter_cnt; i++)
		{
			memset(buff, 0x00, sizeof(buff));
			x0 = y0 = x1 = y1 = x2 = y2 = x3 = y3 = 0;
			ai_setup->rule_type[index] = IVCA_RT_CNTR;
			
			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.vca.rule.R%d.C%d.name", ch, i);
			strncpy(ai_setup->rule_name[index], nf_sysdb_get_str_nocopy(buff), 32 - 1);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.vca.rule.R%d.C%d.id", ch, i);
			ai_setup->rule_id[index] = nf_sysdb_get_uint(buff) + 16;
			ai_setup->rule_point_cnt[index] = 4;

			snprintf(buff, sizeof(buff), "cam.vca.rule.R%d.C%d.pt", ch, i);
			sscanf(nf_sysdb_get_str_nocopy(buff), "%d %d %d %d %d %d %d %d", &x0, &y0, &x1, &y1, &x2, &y2, &x3, &y3);
			snprintf(ai_setup->rule_point_coordinates[index], 128 - 1, "%.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f",
				x0 / 3840.0, y0 / 2160.0, x1 / 3840.0, y1 / 2160.0, x2 / 3840.0, y2 / 2160.0, x3 / 3840.0, y3 / 2160.0);
							
			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.vca.rule.R%d.C%d.zid", ch, i);
			strncpy(ai_setup->rule_con_counter_id[index], nf_sysdb_get_str_nocopy(buff), 12 - 1);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.vca.rule.R%d.C%d.e_value", ch, i);
			ai_setup->rule_counter_evt_value[index] =  nf_sysdb_get_int(buff);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.vca.rule.R%d.C%d.reset_alert", ch, i);
			ai_setup->rule_counter_reset[index] =  nf_sysdb_get_bool(buff);
			
			index++;
		}
	}
	else if ( built_in_va_act == TRUE )
	{
		ai_setup->rule_cnt = 0;
		ai_setup->ai_type = 1;
		memset(description_list, 0x00, sizeof(description_list));
		if ( get_description_list(ch, DVA_INTRUSION_DETECTION, description_list) )
		{
			ai_setup->rule_cnt++;
			ai_setup->rule_type[index] = DVA_INTRUSION_DETECTION;
			strncpy(ai_setup->rule_name[index], "intrusion detection", 32 - 1);
			ai_setup->rule_point_cnt[index] = 4;

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff) - 1, "cam.dva.D%d.roi", ch);
			strncpy(ai_setup->rule_point_coordinates[index], nf_sysdb_get_str_nocopy(buff), 128 - 1);
			strncpy(ai_setup->rule_detection_type[index], description_list, sizeof(description_list) - 1);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff) - 1, "cam.dva.D%d.ignore_interval", ch);
			ai_setup->rule_ignoring_interval[index] = nf_sysdb_get_uint(buff);
			
			index++;
		}
		memset(description_list, 0x00, sizeof(description_list));
		if ( get_description_list(ch, DVA_ILLEGAL_PARKING, description_list) )
		{
			ai_setup->rule_cnt++;
			ai_setup->rule_type[index] = DVA_ILLEGAL_PARKING;
			strncpy(ai_setup->rule_name[index], "illegal parking", 32 - 1);
			ai_setup->rule_point_cnt[index] = 4;

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff) - 1, "cam.dva.D%d.roi", ch);
			strncpy(ai_setup->rule_point_coordinates[index], nf_sysdb_get_str_nocopy(buff), 128 - 1);
			strncpy(ai_setup->rule_detection_type[index], description_list, sizeof(description_list) - 1);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff) - 1, "cam.dva.D%d.ignore_interval", ch);
			ai_setup->rule_ignoring_interval[index] = nf_sysdb_get_uint(buff);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff) - 1, "cam.dva.D%d.ipz.dwell", ch);
			ai_setup->rule_parking_time[index] = nf_sysdb_get_uint(buff);
		}
	}
	else if( ai_act == TRUE )
	{
		ai_setup->ai_type = 2;
		// Zone Setup
		memset(buff, 0x00, sizeof(buff));
		snprintf(buff, sizeof(buff) - 1, "cam.dvabx.rule.R%d.nzones", ch);
		rule_cnt = ai_setup->rule_cnt = nf_sysdb_get_uint(buff);
		for ( i = 0; i < rule_cnt; i++ )
		{
			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.dvabx.rule.R%d.Z%d.name", ch, i);
			strncpy(ai_setup->rule_name[index], nf_sysdb_get_str_nocopy(buff), 32 - 1);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.dvabx.rule.R%d.Z%d.id", ch, i);
			ai_setup->rule_id[index] = nf_sysdb_get_uint(buff);
			
			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.dvabx.rule.R%d.Z%d.type", ch, i);
			ai_setup->rule_type[index] = nf_sysdb_get_uint(buff);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.dvabx.rule.R%d.Z%d.enabled", ch, i);
			ai_setup->rule_evt_type[index] = nf_sysdb_get_uint(buff);

			x0 = y0 = x1 = y1 = x2 = y2 = x3 = y3 = 0;
			if ( ai_setup->rule_type[index] == IVCA_RT_LINE )
			{
				ai_setup->rule_point_cnt[index] = 2;
				memset(buff, 0x00, sizeof(buff));
				snprintf(buff, sizeof(buff), "cam.dvabx.rule.R%d.Z%d.pt", ch, i);
				sscanf(nf_sysdb_get_str_nocopy(buff), "%d %d %d %d", &x0, &y0, &x1, &y1);
				snprintf(ai_setup->rule_point_coordinates[index], 128 - 1, "%.4f %.4f %.4f %.4f",
					x0 / 3840.0, y0 / 2160.0, x1 / 3840.0, y1 / 2160.0);
			}
			else if ( ai_setup->rule_type[index] == IVCA_RT_AREA )
			{
				ai_setup->rule_point_cnt[index] = 4;
				memset(buff, 0x00, sizeof(buff));
				snprintf(buff, sizeof(buff), "cam.dvabx.rule.R%d.Z%d.pt", ch, i);
				sscanf(nf_sysdb_get_str_nocopy(buff), "%d %d %d %d %d %d %d %d", &x0, &y0, &x1, &y1, &x2, &y2, &x3, &y3);
				snprintf(ai_setup->rule_point_coordinates[index], 128 - 1, "%.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f",
					x0 / 3840.0, y0 / 2160.0, x1 / 3840.0, y1 / 2160.0, x2 / 3840.0, y2 / 2160.0, x3 / 3840.0, y3 / 2160.0);

				memset(buff, 0x00, sizeof(buff));
				snprintf(buff, sizeof(buff), "cam.dvabx.rule.R%d.Z%d.time_sarlf", ch, i);
				strncpy(ai_setup->rule_time_threshold[index], nf_sysdb_get_str_nocopy(buff), 24 - 1);
			}
			else
				return -1;
			index++;
		}
		// Counter
		memset(buff, 0x00, sizeof(buff));
		snprintf(buff, sizeof(buff) - 1, "cam.dvabx.rule.R%d.ncounters", ch);
		counter_cnt = ai_setup->rule_cnt += nf_sysdb_get_uint(buff);

		for ( i = 0; i < counter_cnt; i++)
		{
			x0 = y0 = x1 = y1 = x2 = y2 = x3 = y3 = 0;
			ai_setup->rule_type[index] = IVCA_RT_CNTR;
			
			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.dvabx.rule.R%d.C%d.name", ch, i);
			strncpy(ai_setup->rule_name[index], nf_sysdb_get_str_nocopy(buff), 32 - 1);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.dvabx.rule.R%d.C%d.id", ch, i);
			ai_setup->rule_id[index] = nf_sysdb_get_uint(buff) + 16;
			ai_setup->rule_point_cnt[index] = 4;

			snprintf(buff, sizeof(buff), "cam.dvabx.rule.R%d.C%d.pt", ch, i);
			sscanf(nf_sysdb_get_str_nocopy(buff), "%d %d %d %d %d %d %d %d", &x0, &y0, &x1, &y1, &x2, &y2, &x3, &y3);
			snprintf(ai_setup->rule_point_coordinates[index], 128 - 1, "%.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f",
				x0 / 3840.0, y0 / 2160.0, x1 / 3840.0, y1 / 2160.0, x2 / 3840.0, y2 / 2160.0, x3 / 3840.0, y3 / 2160.0);
							
			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.dvabx.rule.R%d.C%d.zid", ch, i);
			strncpy(ai_setup->rule_con_counter_id[index], nf_sysdb_get_str_nocopy(buff), 12 - 1);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.dvabx.rule.R%d.C%d.e_value", ch, i);
			ai_setup->rule_counter_evt_value[index] =  nf_sysdb_get_int(buff);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff), "cam.dvabx.rule.R%d.C%d.reset_alert", ch, i);
			ai_setup->rule_counter_reset[index] =  nf_sysdb_get_bool(buff);

			index++;
		}
	}
	else
	{
		ai_setup->rule_cnt = 0;
		return -1;
	}
	
	return 0;
}
static gchar* _strip_square_brackets(gchar* param_in)
{
	if(param_in == NULL)
		return FALSE;

	gchar string_before[1024] = {0,};
	gchar string_after[1024] = {0,};
	gint index_string_before = 0;
	gint index_string_after = 0;
	gint lang_param_in = 0;

	memset(string_before, 0x00, sizeof(string_before));
	memset(string_after, 0x00, sizeof(string_after));

	snprintf(string_before, sizeof(string_before), "%s", param_in);
	snprintf(string_after, sizeof(string_after), "");
	lang_param_in = strnlen(string_before, sizeof(string_before));

	for(index_string_before=0; (index_string_before<lang_param_in); index_string_before++) 
	{
		if(string_before[index_string_before] == '[' || string_before[index_string_before] == ']') 
			continue;
		else
			string_after[index_string_after++] = string_before[index_string_before];
	}

	return string_after;
}

static int get_description_list(int ch, int type, char *desc_list)
{	
	int idz_cnt = 0, ipz_cnt = 0;
	int is_des = 0;
	gchar buff[64] = {0,};
	gchar *str = NULL;
	guint i = 0;
	guint index_for_loop = 0;
	guint idz_human_item_cnt = 0;
	guint idz_vehicle_item_cnt = 0;
	guint idz_animal_item_cnt = 0;
	guint ipz_item_cnt = 0;
	
	gchar idz_human_list[512] = {0,};
	gchar idz_vehicle_list[512] = {0,};
	gchar idz_animal_list[512] = {0,};
	gchar ipz_list[512] = {0,};
	
	gchar uxstring_idz_human_list[512] = {0,};
	gchar uxstring_idz_vehicle_list[512] = {0,};
	gchar uxstring_idz_animal_list[512] = {0,};
	gchar uxstring_ipz_list[512] = {0,};

	gchar striped_idz_human_list[512] = {0,};
	gchar striped_idz_vehicle_list[512] = {0,};
	gchar striped_idz_animal_list[512] = {0,};
	gchar striped_ipz_list[512] = {0,};

	gchar** splited_idz_human_list = NULL;
	gchar** splited_idz_vehicle_list = NULL;
	gchar** splited_idz_animal_list = NULL;
	gchar** splited_ipz_list = NULL;

	gchar** splited_tmp_item = NULL;

	memset(buff, 0x00, sizeof(buff));
	snprintf(buff, sizeof(buff) - 1, "cam.dva.D%d.idz.human.item_list", ch);
	snprintf(idz_human_list, sizeof(idz_human_list), "%s", nf_sysdb_get_str_nocopy(buff));

	memset(buff, 0x00, sizeof(buff));
	snprintf(buff, sizeof(buff) - 1, "cam.dva.D%d.idz.vehicle.item_list", ch);
	snprintf(idz_vehicle_list, sizeof(idz_vehicle_list), "%s", nf_sysdb_get_str_nocopy(buff));

	memset(buff, 0x00, sizeof(buff));
	snprintf(buff, sizeof(buff) - 1, "cam.dva.D%d.idz.animal.item_list", ch);
	snprintf(idz_animal_list, sizeof(idz_animal_list), "%s", nf_sysdb_get_str_nocopy(buff));

	memset(buff, 0x00, sizeof(buff));
	snprintf(buff, sizeof(buff) - 1, "cam.dva.D%d.ipz.item_list", ch);
	snprintf(ipz_list, sizeof(ipz_list), "%s", nf_sysdb_get_str_nocopy(buff));

	idz_human_item_cnt = dvatext_translate_to_uxstring_db(idz_human_list, uxstring_idz_human_list, sizeof(uxstring_idz_human_list));
	idz_vehicle_item_cnt = dvatext_translate_to_uxstring_db(idz_vehicle_list, uxstring_idz_vehicle_list, sizeof(uxstring_idz_vehicle_list));
	idz_animal_item_cnt = dvatext_translate_to_uxstring_db(idz_animal_list, uxstring_idz_animal_list, sizeof(uxstring_idz_animal_list));
	ipz_item_cnt = dvatext_translate_to_uxstring_db(ipz_list, uxstring_ipz_list, sizeof(uxstring_ipz_list));

	snprintf(striped_idz_human_list, sizeof(striped_idz_human_list), "%s", _strip_square_brackets(uxstring_idz_human_list));
    snprintf(striped_idz_vehicle_list, sizeof(striped_idz_vehicle_list), "%s", _strip_square_brackets(uxstring_idz_vehicle_list));
    snprintf(striped_idz_animal_list, sizeof(striped_idz_animal_list), "%s", _strip_square_brackets(uxstring_idz_animal_list));
    snprintf(striped_ipz_list, sizeof(striped_ipz_list), "%s", _strip_square_brackets(uxstring_ipz_list));

    splited_idz_human_list  = g_strsplit(striped_idz_human_list, ",", idz_human_item_cnt);
    splited_idz_vehicle_list = g_strsplit(striped_idz_vehicle_list, ",", idz_vehicle_item_cnt);
    splited_idz_animal_list = g_strsplit(striped_idz_animal_list, ",", idz_animal_item_cnt);
    splited_ipz_list = g_strsplit(striped_ipz_list, ",", ipz_item_cnt);

	for(index_for_loop=0; index_for_loop<idz_human_item_cnt; index_for_loop++) {
		splited_tmp_item = g_strsplit(splited_idz_human_list[index_for_loop], ":", 2);
		is_des = atoi(splited_tmp_item[1]);
		if ( is_des && type == DVA_INTRUSION_DETECTION )
		{
			sprintf(buff, "%s,", splited_tmp_item[0]);
			strcat(desc_list, buff);
			idz_cnt++;
		}
		
		g_strfreev(splited_tmp_item);
		splited_tmp_item = NULL;
	}

	for(index_for_loop=0; index_for_loop<idz_vehicle_item_cnt; index_for_loop++) {
		splited_tmp_item = g_strsplit(splited_idz_vehicle_list[index_for_loop], ":", 2);
		is_des = atoi(splited_tmp_item[1]);
		if ( is_des && type == DVA_INTRUSION_DETECTION )
		{
			sprintf(buff, "%s,", splited_tmp_item[0]);
			strcat(desc_list, buff);
			idz_cnt++;
		}
		
		g_strfreev(splited_tmp_item);
		splited_tmp_item = NULL;
	}

	for(index_for_loop=0; index_for_loop<idz_animal_item_cnt; index_for_loop++) {
		splited_tmp_item = g_strsplit(splited_idz_animal_list[index_for_loop], ":", 2);
		is_des = atoi(splited_tmp_item[1]);
		if ( is_des && type == DVA_INTRUSION_DETECTION )
		{
			sprintf(buff, "%s,", splited_tmp_item[0]);
			strcat(desc_list, buff);
			idz_cnt++;
		}
		g_strfreev(splited_tmp_item);
		splited_tmp_item = NULL;
	}

	for(index_for_loop=0; index_for_loop<ipz_item_cnt; index_for_loop++) {
		splited_tmp_item = g_strsplit(splited_ipz_list[index_for_loop], ":", 2);
		is_des = atoi(splited_tmp_item[1]);
		if ( is_des && type == DVA_ILLEGAL_PARKING )
		{
			sprintf(buff, "%s,", splited_tmp_item[0]);
			strcat(desc_list, buff);
			ipz_cnt++;
		}
		g_strfreev(splited_tmp_item);
		splited_tmp_item = NULL;
	}

	desc_list[strlen(desc_list)-1] = '\0';

	g_strfreev(splited_idz_human_list);
	g_strfreev(splited_idz_vehicle_list);
	g_strfreev(splited_idz_animal_list);
	g_strfreev(splited_ipz_list);

	if ( type == DVA_INTRUSION_DETECTION )
	{
		if ( idz_cnt == 0 )
			return 0;
	}

	if ( type == DVA_ILLEGAL_PARKING )
	{
		if ( ipz_cnt == 0 )
			return 0;
	}
 
	return 1;
}

int webbase_packet_get_search_ai_event_list(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_PACKET packet;
	FILE *fp;
  WEBBASE_AI_EVENT_LIST event_list;
  guint packet_len=0;
	int i = 0 ;

	memset(&packet, 0x00, sizeof(WEBBASE_PACKET));
	packet_len = sizeof(WEBBASE_HEADER);
	memcpy(&packet, buff_rcv, packet_len);

  memset(&event_list, 0x00, sizeof(WEBBASE_AI_EVENT_LIST));
  if ( g_file_test(GENERIC_FILE, G_FILE_TEST_EXISTS) ){
    fp = fopen(GENERIC_FILE, "r");

    if( fp != NULL ) {
      fgets(event_list.generic_event_list, sizeof(event_list.generic_event_list), fp);
    }   
    i = strlen(event_list.generic_event_list);
    if( i > 0){
      event_list.generic_event_list[i-1] = 0;
    }
    fclose(fp);
  }
  snprintf(event_list.built_in_event_list, sizeof(event_list.built_in_event_list), "%s", AI_BUILT_IN_LIST);
  snprintf(event_list.legacy_event_list, sizeof(event_list.legacy_event_list), "%s", AI_BOX_LEGACY_LIST);
	packet_len = sizeof(WEBBASE_HEADER) + sizeof(event_list);
	memcpy( packet.data, &event_list, sizeof(event_list));

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SEARCH_AI_EVENT_LIST, sizeof(event_list)) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_search_filter_list(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	WEBBASE_PACKET packet;
  guint packet_len=0;

	memset(&packet, 0x00, sizeof(WEBBASE_PACKET));
	packet_len = sizeof(WEBBASE_HEADER);

  g_message("%s, %d", __FUNCTION__, __LINE__);

	if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SEARCH_FILTER_LIST, 0) != WEBBASE_ERR_RET_SUCCESS)
	{
		return WEBBASE_ERR_RET_INTERNAL;
	}

	return WEBBASE_ERR_RET_SUCCESS;
}

#endif


////////////////////////////////////////////////////////////////////////////////

static const char MimeBase64[] = {
	'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H',
	'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P',
	'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X',
	'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f',
	'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n',
	'o', 'p', 'q', 'r', 's', 't', 'u', 'v',
	'w', 'x', 'y', 'z', '0', '1', '2', '3',
	'4', '5', '6', '7', '8', '9', '+', '/'
};

static int DecodeMimeBase64[256] = {
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,  // 00-0F 
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,  // 10-1F 
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,62,-1,-1,-1,63,  // 20-2F 
	52,53,54,55,56,57,58,59,60,61,-1,-1,-1,-1,-1,-1,  // 30-3F 
	-1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14,  // 40-4F 
	15,16,17,18,19,20,21,22,23,24,25,-1,-1,-1,-1,-1,  // 50-5F 
	-1,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,  // 60-6F 
	41,42,43,44,45,46,47,48,49,50,51,-1,-1,-1,-1,-1,  // 70-7F 
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,  // 80-8F 
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,  // 90-9F 
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,  // A0-AF 
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,  // B0-BF 
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,  // C0-CF 
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,  // D0-DF 
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,  // E0-EF 
	-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1   // F0-FF 
};

int webra_base64_encode(char *text, int numBytes, char *encodedText)
{
	unsigned char input[3]  = {0,0,0};
	unsigned char output[4] = {0,0,0,0};
	int   index, i, j;
	char *p, *plen;

	plen = text + numBytes - 1;
	j = 0;

	for  (i = 0, p = text;p <= plen; i++, p++) {
		index = i % 3;
		input[index] = *p;

		if (index == 2 || p == plen) {
			output[0] = ((input[0] & 0xFC) >> 2);
			output[1] = ((input[0] & 0x3) << 4) | ((input[1] & 0xF0) >> 4);
			output[2] = ((input[1] & 0xF) << 2) | ((input[2] & 0xC0) >> 6);
			output[3] = (input[2] & 0x3F);
			encodedText[j++] = MimeBase64[output[0]];
			encodedText[j++] = MimeBase64[output[1]];
			encodedText[j++] = index == 0? '=' : MimeBase64[output[2]];
			encodedText[j++] = index <  2? '=' : MimeBase64[output[3]];
			input[0] = input[1] = input[2] = 0;
		}
	}

	encodedText[j] = '\0';

	return j;
}

int webra_base64_decode(char *text, int numBytes, char *decodedText)
{
	const char* cp;
	int space_idx = 0; 
	int phase = 0;
	int d, prev_d = 0;
	unsigned char c;
	
	for ( cp = text; *cp != '\0'; ++cp ) {
		d = DecodeMimeBase64[(int) *cp];
		if ( d != -1 ) {
			switch ( phase ) {
				case 0:
					++phase;
					break;
				case 1:
					c = ( ( prev_d << 2 ) | ( ( d & 0x30 ) >> 4 ) );
					if ( space_idx < numBytes )
						decodedText[space_idx++] = c;
					++phase;
					break;
				case 2:
					c = ( ( ( prev_d & 0xf ) << 4 ) | ( ( d & 0x3c ) >> 2 ) );
					if ( space_idx < numBytes )
						decodedText[space_idx++] = c;
					++phase;
					break;
				case 3:
					c = ( ( ( prev_d & 0x03 ) << 6 ) | d );
					if ( space_idx < numBytes )
						decodedText[space_idx++] = c;
					phase = 0;
					break;
			}
			prev_d = d;
		}
	}
	
	return space_idx;
}


//////////////////////////////////////////////////////////////////////////////

//WEBBASE_FIELD_SET_AI_DETECT_IMAGE,

int webbase_packet_set_ai_detect_image(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_PACKET	    packet;
    guint packet_len;
	GTimeVal tv;
	int ch = -1;
	long timestamp = 0;

    // WEBBASE_AI_DETECT_IMAGE data;
	// ANALYTICS_ADDITIONAL_EVENT_T ai_data;

#ifdef __DEBUG_WEB_SYS_
    g_message("%s IN", __FUNCTION__);
#endif

    // packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_AI_DETECT_IMAGE);
    // memset(&packet, 0x00, sizeof(WEBBASE_PACKET));
    // memcpy( &packet, buff_rcv, packet_len );

  //   memset(&data, 0x00, sizeof(WEBBASE_AI_DETECT_IMAGE));
  //   memcpy(&data, packet.data, sizeof(WEBBASE_AI_DETECT_IMAGE));

	// memset(&ai_data, 0x00, sizeof(ai_data));
	// memcpy(ai_data.caption, data.caption, sizeof(data.caption));
	// memcpy(ai_data.title, data.title, sizeof(data.title));
	// memcpy(ai_data.description, data.description, sizeof(data.description));
	// memset(&tv, 0x00, sizeof(GTimeVal));
	
	// if ( !data.data[0] )
	// {
	// 	ai_data.jpeg_buff = NULL;
	// 	ai_data.jpeg_len = 0;
	// }
	// else
	// {
	// 	ai_data.jpeg_buff = (void*)data.data;
	// 	ai_data.jpeg_len = strlen(data.data);
	// }
	
	// ch = data.ch;
	// timestamp = data.timestamp;

	// if ( timestamp == 0 )
	// {
	// 	g_get_current_time(&tv);
	// 	ai_data.timestamp = tv;
	// }
	// else
	// {
	// 	tv.tv_sec = timestamp / 1000000;
	// 	tv.tv_usec = timestamp % 1000000;
	// }
  
	// scm_detect_analytics_additional_event(ch, &ai_data);

    // g_message("[%s:%d] caption : %s", __FUNCTION__, __LINE__, data.caption);
    // g_message("[%s:%d] title : %s", __FUNCTION__, __LINE__, data.title);
    // g_message("[%s:%d] description : %s", __FUNCTION__, __LINE__, data.description);
    g_message("[%s:%d] data ", __FUNCTION__, __LINE__);
    
    g_message("====================================");

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_AI_DETECT_IMAGE, 0) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;

}



//////////////////////////////////////////////////////////////////////////////
