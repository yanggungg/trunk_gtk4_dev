#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_ptz.h"
#include "nf_api_ipcam.h"

// #define _WEBDEBUG_LIVE
//DVRIN_PROTOCOL_PTZ
typedef enum _WEBBASE_PTZ_CMD_E {

  WEBBASE_PTZ_CMD_PAN_LEFT,     // 0
  WEBBASE_PTZ_CMD_PAN_RIGHT,
  WEBBASE_PTZ_CMD_TILT_UP,
  WEBBASE_PTZ_CMD_TILT_DOWN,
  WEBBASE_PTZ_CMD_ZOOM_WIDE,
  WEBBASE_PTZ_CMD_ZOOM_TELE,    // 5

  WEBBASE_PTZ_CMD_PT_LEFT_UP,
  WEBBASE_PTZ_CMD_PT_LEFT_DOWN,
  WEBBASE_PTZ_CMD_PT_RIGHT_UP,
  WEBBASE_PTZ_CMD_PT_RIGHT_DOWN,

  WEBBASE_PTZ_CMD_IRIS_OPEN,      // 10
  WEBBASE_PTZ_CMD_IRIS_CLOSE,
  WEBBASE_PTZ_CMD_FOCUS_NEAR,
  WEBBASE_PTZ_CMD_FOCUS_FAR,

  WEBBASE_PTZ_CMD_STOP,           // 14

  WEBBASE_PTZ_CMD_SET_PRESET,
  WEBBASE_PTZ_CMD_CLEAR_PRESET,
  WEBBASE_PTZ_CMD_GOTO_PRESET,
  WEBBASE_PTZ_CMD_STOP_SWING,
  WEBBASE_PTZ_CMD_SET_SWING,
  WEBBASE_PTZ_CMD_RUN_SWING,
  WEBBASE_PTZ_CMD_STOP_PATTERN,
  WEBBASE_PTZ_CMD_SET_PATTERN,
  WEBBASE_PTZ_CMD_RUN_PATTERN,

  WEBBASE_PTZ_CMD_PAN_LEFT_CON,   //Continuous PTZ
  WEBBASE_PTZ_CMD_PAN_RIGHT_CON,
  WEBBASE_PTZ_CMD_TILT_UP_CON,
  WEBBASE_PTZ_CMD_TILT_DOWN_CON,
  WEBBASE_PTZ_CMD_ZOOM_WIDE_CON,
  WEBBASE_PTZ_CMD_ZOOM_TELE_CON,

  WEBBASE_PTZ_CMD_PT_LEFT_UP_CON,
  WEBBASE_PTZ_CMD_PT_LEFT_DOWN_CON,
  WEBBASE_PTZ_CMD_PT_RIGHT_UP_CON,
  WEBBASE_PTZ_CMD_PT_RIGHT_DOWN_CON,

  WEBBASE_PTZ_CMD_IRIS_OPEN_CON,
  WEBBASE_PTZ_CMD_IRIS_CLOSE_CON,
  WEBBASE_PTZ_CMD_FOCUS_NEAR_CON,
  WEBBASE_PTZ_CMD_FOCUS_FAR_CON,
  WEBSVR_PTZ_CMD_SWING = 999, // from webra
  WEBBASE_PTZ_CMD_NR,

} WEBBASE_PTZ_CMD_E;

typedef enum _WEBSVR_CAM_COMPATIBILITY_BTN_CMD_RTN_E {
  // for flag
  BTN_CMD_FLAG_IN_ACTION_NONE = 0,
  BTN_CMD_FLAG_IN_ACTION_HOME,
  BTN_CMD_FLAG_IN_ACTION_ONEPUSH,
  BTN_CMD_FLAG_IN_ACTION_FOCUSING,

   // for state
  BTN_CMD_STATE_CMD_READY = 0,
  BTN_CMD_STATE_CMD_SUCCESS,
  BTN_CMD_STATE_CMD_BEGIN,
  BTN_CMD_STATE_CMD_PENDING,
  BTN_CMD_STATE_CMD_FAILED_REQ,
  BTN_CMD_STATE_CMD_TIMEOUT,

  BTN_CMD_STATE_HOME_STATUS_END_SUCCESS = 1,
  BTN_CMD_STATE_HOME_STATUS_BEGIN,
  BTN_CMD_STATE_HOME_STATUS_PENDING,
  BTN_CMD_STATE_HOME_STATUS_FAILED_REQ,
  BTN_CMD_STATE_HOME_STATUS_TIMEOUT,

  BTN_CMD_STATE_ONEPUSH_STATUS_END_SUCCESS = 1,
  BTN_CMD_STATE_ONEPUSH_STATUS_BEGIN,
  BTN_CMD_STATE_ONEPUSH_STATUS_PENDING,
  BTN_CMD_STATE_ONEPUSH_STATUS_FAILED_REQ,
  BTN_CMD_STATE_ONEPUSH_STATUS_TIMEOUT
 }WEBSVR_CAM_COMPATIBILITY_BTN_CMD_RTN_E;


  WEBRA_HOST_RETURN_CODE
webra_api_ptz_ptzcontroller_func()
{
  gint ret = TRUE;
  // TODO
  // 파라미터 처리.
  // Channel, cmd, param1, param2
  guint ch = webra_param_int("ch");
  guint cmd = webra_param_int("cmd");
  guint param0 = webra_param_int("p0");
  guint param1 = webra_param_int("p1");
  NF_PTZ_CMD ptz_cmd;
  gboolean posstepflag = FALSE;
  gint i, tmpParam = 1;
  char buf[256];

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


    default : break;
  }
  ptz_cmd.ch = ch;
  ptz_cmd.cmd = cmd;

  if ( (cmd == NF_PTZ_CMD_SET_PRESET) || (cmd == NF_PTZ_CMD_GOTO_PRESET) || (cmd >= WEBBASE_PTZ_CMD_PAN_LEFT_CON && cmd <= NF_PTZ_CMD_FOCUS_FAR_CON))
  {
    if(cmd == NF_PTZ_CMD_GOTO_PRESET || cmd == NF_PTZ_CMD_SET_PRESET)
      ptz_cmd.params[0] = param0;
    else 
      ptz_cmd.params[0] = param0*10;


    if(param0 == 241){
      // nf_ipcam_set_lens_default(ch, )
      nf_ipcam_set_lens_default(ptz_cmd.ch, NULL, 0, NULL);
    } else if(param0 == 240) {
      nf_ipcam_set_oneshot(ptz_cmd.ch, NULL, 0, NULL);
    }
  }
  else
  {
    ptz_cmd.params[0] = 0;
  }

  // if ( (cmd == NF_PTZ_CMD_SET_PRESET) || (cmd == NF_PTZ_CMD_GOTO_PRESET) )
  // {
  //   ptz_cmd.params[0] = param0;
  // }
  // else
  // {
  //   ptz_cmd.params[0] = 0;
  // }

  ptz_cmd.params[1] = param1;
#ifdef _WEBDEBUG_LIVE
  g_message("%s ch[%d] cmd[%d] param0[%d] param1[%d]", __FUNCTION__, ch, cmd, param0, param1);
#endif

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


  return ret;
}

static void compatibility_home_cb(NFIPCamProgress* progress, gpointer user_data)
{
  gint* pt = (int *)user_data;
  if(progress) {
    switch(progress->status) {
    case NF_IPCAM_STATUS_BEGIN:
      *pt = BTN_CMD_STATE_HOME_STATUS_BEGIN;
      break;
    case NF_IPCAM_STATUS_PENDING:
      *pt = BTN_CMD_STATE_HOME_STATUS_PENDING;
      break;
    case NF_IPCAM_STATUS_FAILED_REQ:
      *pt = BTN_CMD_STATE_HOME_STATUS_FAILED_REQ;
      break;
    case NF_IPCAM_STATUS_TIMEOUT:
      *pt = BTN_CMD_STATE_HOME_STATUS_TIMEOUT;
      break;
    case NF_IPCAM_STATUS_END_SUCCESS:
      *pt = BTN_CMD_STATE_HOME_STATUS_END_SUCCESS;
      break;
    }
  }
}

  WEBRA_HOST_RETURN_CODE
webra_api_ptz_get_preset_func()
{
  gint ret = TRUE;
  guint ch = webra_param_int("ch");
  int i = 0;

  guint preset_cnt = webra_db_get_uint("cam.ptz.P%d.preset.PCNT", ch);

  webra_return_uint("cnt", preset_cnt);
  for( i = 0 ; i < preset_cnt ; i ++ ) {
    guint preset_number = webra_db_get_uint("cam.ptz.P%d.preset.P%d.number", ch,i);
    gchar *preset_name = webra_db_get_string("cam.ptz.P%d.preset.P%d.name", ch,i);
    webra_return_uint("preset/%d/number", preset_number, i);
    webra_return_string("preset/%d/name", preset_name, i);
  }
  
  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_ptz_run_preset_func()
{
  gint ret = TRUE;
  guint ch = webra_param_int("ch");
  guint cmd = webra_param_int("cmd");

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_ptz_get_tour_func()
{
  WEBRA_HOST_RETURN_CODE ret = WEBRA_HOST_RETURN_SUCCESS;
  int i = 0;
  
  for( i = 0 ; i < WEBRA_FEATURE_CH ; i ++ ) {
    guint tour = webra_db_get_uint("cam.ptz.P%d.mode", i);
    webra_return_uint("tour/%d/status", tour, i);
  }
  
  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_ptz_run_tour_func()
{
  WEBRA_HOST_RETURN_CODE ret = WEBRA_HOST_RETURN_SUCCESS;

  gint ch = webra_param_int("ch");
  guint cmd = webra_param_uint("cmd");

  guint mode = webra_db_get_uint("cam.ptz.P%d.mode", cmd, ch);
  webra_db_set_uint("cam.ptz.P%d.mode", cmd, ch);

  nf_ptz_pattern_start(ch, cmd);

  return ret;
}

