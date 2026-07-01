#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_api_cam.h"
#include "nf_api_ipcam.h"
#include "nf_ipcam_defs.h"
#include "nf_ptz.h"

/*RESOLITION & FPS CONVERTER*/
static void resol_bitmask_to_char(const guint64 bits, const gboolean ispal, gchar str[])
{
  gchar *resChar = str;

#if DVR_TYPE == DVR_TYPE_NVR

#ifdef NF_IPCAM_RES_3840x2160
  if( bits & NF_IPCAM_RES_3840x2160 ) {
    *resChar++ = 'r';
  }
#endif
#ifdef NF_IPCAM_RES_2592x1520
  if( bits & NF_IPCAM_RES_2592x1520) {
    *resChar++ = 's';
  }
#endif
#ifdef NF_IPCAM_RES_3200x2400
  if( bits & NF_IPCAM_RES_3200x2400 ) {
    *resChar++ = 'q';
  }
#endif
#ifdef NF_IPCAM_RES_3072x2048
  if( bits & NF_IPCAM_RES_3072x2048 ) {
    *resChar++ = 'p';
  }
#endif
#ifdef NF_IPCAM_RES_2880x2160
  if( bits & NF_IPCAM_RES_2880x2160 ) {
    *resChar++ = 'o';
  }
#endif
#ifdef NF_IPCAM_RES_3200x1800
  if( bits & NF_IPCAM_RES_3200x1800 ) {
    *resChar++ = 'n';
  }
#endif
#ifdef NF_IPCAM_RES_2880x1800
  if( bits & NF_IPCAM_RES_2880x1800 ) {
    *resChar++ = 'm';
  }
#endif
#ifdef NF_IPCAM_RES_2992x1680
  if( bits & NF_IPCAM_RES_2992x1680 ) {
    *resChar++ = 'l';
  }
#endif
#ifdef NF_IPCAM_RES_2592x1944
  if( bits & NF_IPCAM_RES_2592x1944 ) {
    *resChar++ = 'k';
  }
#endif
#ifdef NF_IPCAM_RES_2592x1920
  if( bits & NF_IPCAM_RES_2592x1920 ) {
    *resChar++ = 'j';
  }
#endif
#ifdef NF_IPCAM_RES_2560x1920
  if( bits & NF_IPCAM_RES_2560x1920 ) {
    *resChar++ = 'i';
  }
#endif
#ifdef NF_IPCAM_RES_2560x1600
  if( bits & NF_IPCAM_RES_2560x1600 ) {
    *resChar++ = 'h';
  }
#endif
#ifdef NF_IPCAM_RES_2688x1520
  if( bits & NF_IPCAM_RES_2688x1520 ) {
    *resChar++ = 'g';
  }
#endif
#ifdef NF_IPCAM_RES_2560x1440
  if( bits & NF_IPCAM_RES_2560x1440 ) {
    *resChar++ = 'f';
  }
#endif
#ifdef NF_IPCAM_RES_2048x1536
  if( bits & NF_IPCAM_RES_2048x1536 ) {
    *resChar++ = 'e';
  }
#endif
#ifdef NF_IPCAM_RES_2304x1296
  if( bits & NF_IPCAM_RES_2304x1296 ) {
    *resChar++ = 'd';
  }
#endif
#ifdef NF_IPCAM_RES_3000x3000
  if( bits & NF_IPCAM_RES_3000x3000) {
    *resChar++ = '1';
  }
#endif
#ifdef NF_IPCAM_RES_2048x2048
  if( bits & NF_IPCAM_RES_2048x2048) {
    *resChar++ = '2';
  }
#endif
#ifdef NF_IPCAM_RES_1280x1280
  if( bits & NF_IPCAM_RES_1280x1280) {
    *resChar++ = '3';
  }
#endif
#ifdef NF_IPCAM_RES_640x640
  if( bits & NF_IPCAM_RES_640x640) {
    *resChar++ = '4';
  }
#endif
#ifdef NF_IPCAM_RES_320x320
  if( bits & NF_IPCAM_RES_320x320) {
    *resChar++ = '5';
  }
#endif
  if( bits & NF_IPCAM_RES_1920x1080I ) {
    *resChar++ = 'W';
  }
  if( bits & NF_IPCAM_RES_1920x1080  ) {
    *resChar++ = 'R';
  }
#ifdef NF_IPCAM_RES_1600x1200
  if( bits & NF_IPCAM_RES_1600x1200 ) {
    *resChar++ = 'P';
  }
#endif
  if( bits & NF_IPCAM_RES_1440x900   ) {
    *resChar++ = 'Z';
  }
  if( bits & NF_IPCAM_RES_1280x1024  ) {
    *resChar++ = 'O';
  }
  if( bits & NF_IPCAM_RES_1280x720I  ) {
    *resChar++ = 'V';
  }
  if( bits & NF_IPCAM_RES_1280x720   ) {
    *resChar++ = 'Q';
  }
  if( bits & NF_IPCAM_RES_1024x768   ) {
    *resChar++ = 'N';
  }
#ifdef NF_IPCAM_RES_800x600
  if( bits & NF_IPCAM_RES_800x600 ) {
    *resChar++ = 'M';
  }
#endif
  if( bits & NF_IPCAM_RES_800x450    ) {
    *resChar++ = 'Y';
  }
  if( bits & NF_IPCAM_RES_720x576    ) {
    *resChar++ = 'L';
  }
  if( bits & NF_IPCAM_RES_720x480    ) {
    *resChar++ = 'K';
  }
  if( bits & NF_IPCAM_RES_640x480    ) {
    *resChar++ = 'J';
  }
  if( bits & NF_IPCAM_RES_640x400    ) {
    *resChar++ = 'X';
  }
  if( bits & NF_IPCAM_RES_640x360I   ) {
    *resChar++ = 'U';
  }
  if( bits & NF_IPCAM_RES_640x360    ) {
    *resChar++ = 'T';
  }
  if( bits & NF_IPCAM_RES_640x352    ) {
    *resChar++ = 'S';
  }
  if( bits & NF_IPCAM_RES_704x480   ) {
    *resChar++ = 'E';
  }
  if( bits & NF_IPCAM_RES_352x240  ) {
    *resChar++ = 'B';
  }
  if( bits & NF_IPCAM_RES_704x576   ) {
    *resChar++ = 'I';
  }
  if( bits & NF_IPCAM_RES_352x288  ) {
    *resChar++ = 'F';
  }
  if( bits & NF_IPCAM_RES_320x240    ) {
    //*resChar++ = '';
  }
  if( bits & NF_IPCAM_RES_320x180    ) {
    *resChar++ = 'c';
  }

  *resChar = '\0';
#elif DVR_TYPE == DVR_TYPE_DVR4G
  if(bits & NF_CAM_RES_1920x1080) {
    *resChar++ = 'R';
  }
  if(bits & NF_CAM_RES_1920x1080_WIDE) {
    //*resChar++ = 'R';
  }
  if(bits & NF_CAM_RES_1600x1200) {
    *resChar++ = 'P';
  }
  if(bits & NF_CAM_RES_1440x900) {
    //*resChar++ = 'Z';
  }
  if(bits & NF_CAM_RES_1280x1024) {
    *resChar++ = 'O';
  }
  if(bits & NF_CAM_RES_1280x720) {
    *resChar++ = 'Q';
  }
  if(bits & NF_CAM_RES_1280x720_WIDE) {
    *resChar++ = 'Q';
  }
  if(bits & NF_CAM_RES_1024x768) {
    *resChar++ = 'N';
  }
  if(bits & NF_CAM_RES_960x576) {
    *resChar++ = 'b';
  }
  if(bits & NF_CAM_RES_960x480) {
    *resChar++ = 'a';
  }
  if(bits & NF_CAM_RES_800x600) {
    *resChar++ = 'M';
  }
  if(bits & NF_CAM_RES_800x450) {
    //*resChar++ = 'Y';
  }
  if(bits & NF_CAM_RES_720x576) {
    *resChar++ = 'L';
  }
  if(bits & NF_CAM_RES_720x480) {
    *resChar++ = 'K';
  }
  if(bits & NF_CAM_RES_704x576) {
    *resChar++ = 'H';
  }
  if(bits & NF_CAM_RES_704x480) {
    *resChar++ = 'D';
  }
  if(bits & NF_CAM_RES_704x288) {
    *resChar++ = 'G';
  }
  if(bits & NF_CAM_RES_704x240) {
    *resChar++ = 'C';
  }
  if(bits & NF_CAM_RES_640x480) {
    *resChar++ = 'J';
  }
  if(bits & NF_CAM_RES_640x400) {
    //*resChar++ = 'X';
  }
  if(bits & NF_CAM_RES_640x360) {
    *resChar++ = 'T';
  }
  if(bits & NF_CAM_RES_640x360I) {
    //*resChar++ = 'U';
  }
  if(bits & NF_CAM_RES_640x352) {
    *resChar++ = 'S';
  }
  if(bits & NF_CAM_RES_352x288) {
    *resChar++ = 'F';
  }
  if(bits & NF_CAM_RES_352x240) {
    *resChar++ = 'B';
  }
  if(bits & NF_CAM_RES_320x240) {
    //*resChar++ = '';
  }
  if(bits & NF_CAM_RES_320x180) {
    *resChar++ = 'c';
  }

  *resChar++ = '\0';
#else
  //TODO code here for non-NVR
#endif
}

static void fps_bitmask_to_char(const guint64 bits, const gboolean ispal, gchar str[])
{
  gchar *fpsChar = str;

#if DVR_TYPE == DVR_TYPE_NVR
  if( bits & NF_IPCAM_FPS_300 ) {
    *fpsChar++ = 'A';
  }

  if( bits & NF_IPCAM_FPS_250 ) {
    *fpsChar++ = 'A';
  }

  if( bits & NF_IPCAM_FPS_150 ) {
    *fpsChar++ = 'B';
  }

  if( bits & NF_IPCAM_FPS_120 ) {
    *fpsChar++ = 'B';
  }

  if( bits & NF_IPCAM_FPS_100 ) {
    *fpsChar++ = 'B';
  }

  if( bits & NF_IPCAM_FPS_70 ) {
    *fpsChar++ = 'C';
  }

  if( bits & NF_IPCAM_FPS_60 ) {
    *fpsChar++ = 'C';
  }

  if( bits & NF_IPCAM_FPS_40 ) {
    *fpsChar++ = 'D';
  }

  if( bits & NF_IPCAM_FPS_30 ) {
    *fpsChar++ = 'D';
  }

  if( bits & NF_IPCAM_FPS_20 ) {
    *fpsChar++ = 'E';
  }

  if( bits & NF_IPCAM_FPS_10 ) {
    *fpsChar++ = 'F';
  }

  *fpsChar = '\0';
#else
  //TODO code here for non-NVR
#endif
}
/*RESOLITION & FPS CONVERTER*/

/*GET CAM PROFILE*/
  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_camprofile_func()
{
#if DVR_TYPE == DVR_TYPE_NVR
  NFIPCamModelInfo model;
  NFIPCamConfInfo  conf;
#endif
 
  guint64 capa = 0;
  guint64 cur = 0;

  guint camtype;

  gboolean ispal;

  gchar str_capa[17];
  gchar str_cur[2];

  int ch;
  int idx_of_resol;
  int ret;
  int bm_support_camera = 0;

  memset(str_capa, 0x00, sizeof(str_capa));
  memset(str_cur, 0x00, sizeof(str_cur));

  ch = webra_param_int("ch");
  ispal = DISPLAY_IS_PAL;

  for(ch=0; ch<WEBRA_MAX_CHANNEL; ch++) {
#if DVR_TYPE == DVR_TYPE_NVR
  ret = nf_ipcam_get_model_info(ch, &model, NULL);
  bm_support_camera = nf_ipcam_get_supported_dlva_ch_mask();
  webra_return_int("bm_support_camera", bm_support_camera);

  if(ret == 1) //camera connected
  {
    webra_return_int("%d/connected", 1, ch);
    nf_ipcam_get_config_info(ch, &conf, NULL);

    webra_return_int("%d/audio/in", conf.audio_in, ch);
    webra_return_int("%d/audio/out", conf.audio_out, ch);
    webra_return_int("%d/alarm/in", conf.alarm_in, ch);
    webra_return_int("%d/alarm/out", conf.alarm_out, ch);

    nf_ipcam_get_resol(ch, 0, (uint64_t)(&capa), (uint64_t)(&cur), 0);
  }
  else  //not connected
  {
    webra_return_int("%d/connected", 0, ch);
    cur = NF_IPCAM_RES_1920x1080;

    if (ispal) {
      capa = (NF_IPCAM_RES_1920x1080 | NF_IPCAM_RES_1280x720 | NF_IPCAM_RES_640x352);
    }
    else {
      capa = (NF_IPCAM_RES_1920x1080 | NF_IPCAM_RES_1280x720 | NF_IPCAM_RES_640x352);
    }
  }

  //resolution start
  resol_bitmask_to_char(capa, ispal, str_capa);
  resol_bitmask_to_char(cur, ispal, str_cur);

  webra_return_string("%d/resol/capa", str_capa, ch);
  webra_return_string("%d/resol/cur", str_cur, ch);
  //resolution end

  //1st fps start
  nf_ipcam_get_fps(ch, 0, &capa, &cur, 0);

  if(cur == 0) {
    if(ispal) {
      cur = NF_IPCAM_FPS_250;
    }
    else {
      cur = NF_IPCAM_FPS_300;
    }
  }

  fps_bitmask_to_char(capa, ispal, str_capa);
  fps_bitmask_to_char(cur, ispal, str_cur);

  webra_return_string("%d/fps/first/capa", str_capa, ch);
  webra_return_string("%d/fps/first/cur", str_cur, ch);
  //1st fps end

  //2nd fps start
  nf_ipcam_get_fps(ch, 1, &capa, &cur, 0);

  if(cur == 0) {
    if(ispal) {
      cur = NF_IPCAM_FPS_250;
    }
    else {
      cur = NF_IPCAM_FPS_300;
    }
  }

  fps_bitmask_to_char(capa, ispal, str_capa);
  fps_bitmask_to_char(cur, ispal, str_cur);

  webra_return_string("%d/fps/second/capa", str_capa, ch);
  webra_return_string("%d/fps/second/cur", str_cur, ch);
  //2nd fps end

#elif DVR_TYPE == DVR_TYPE_HDY //hybrid model
  if(HDI_CAMTYPE_MASK & (1<<ch)) //HD
  {
    gint32 std = nf_live_get_video_standard(ch);

    if(std > 0) {
      webra_return_string("%d/connected", 1, ch);

      switch(std) {
        case HDI_VIDEO_IN_TYPE_1920x1080p30: // 1080p, 30fps
        case HDI_VIDEO_IN_TYPE_1920x1080p25:
          webra_return_string("%d/resol/capa", "RT", ch);
          break;
        case HDI_VIDEO_IN_TYPE_1280x720p30:
        case HDI_VIDEO_IN_TYPE_1280x720p60:
        case HDI_VIDEO_IN_TYPE_1280x720p25:
        case HDI_VIDEO_IN_TYPE_1280x720p50:
          webra_return_string("%d/resol/capa", "QT", ch);
          break;
        default:
          break;
      }

#if defined(_HDS_0806) || defined(_HDS_1609)
      webra_return_string("%d/fps/capa", "ABCDEFG", ch);
#else
      webra_return_string("%d/fps/capa", "ABCDEF", ch);
#endif
    }
    webra_return_uint("%d/vidtype", 1, ch);
  }
  else //SD
  {
    if(DISPLAY_IS_PAL)
    {
      webra_return_string("%d/resol/capa", "HGF", ch);
    }
    else
    {
      webra_return_string("%d/resol/capa", "DCB", ch);
    }

    webra_return_string("%d/connected", 1, ch);
    webra_return_uint("%d/vidtype", 2, ch);
    webra_return_string("%d/fps/capa", "ABCDEF", ch);
  }
#elif DVR_TYPE == DVR_TYPE_HDI
  gint32 std = nf_live_get_video_standard(ch);

  if(std > 0)
  {
    switch(std)
    {
      case HDI_VIDEO_IN_TYPE_1920x1080p30: // 1080p, 30fps
      case HDI_VIDEO_IN_TYPE_1920x1080p25:
        webra_return_string("%d/resol/capa", "RT", ch);
        break;
      case HDI_VIDEO_IN_TYPE_1280x720p30:
      case HDI_VIDEO_IN_TYPE_1280x720p60:
      case HDI_VIDEO_IN_TYPE_1280x720p25:
      case HDI_VIDEO_IN_TYPE_1280x720p50:
        webra_return_string("%d/resol/capa", "QT", ch);
        break;
      default:
        break;
    }

    webra_return_string("%d/connected", 1, ch);
    webra_return_uint("%d/vidtype", 1, ch);
    webra_return_string("%d/fps/capa", "ABCDEF", ch);
  }
  else
  {
    webra_return_string("%d/connected", 0, ch);
    webra_return_string("%d/resol/capa", "RQT", ch);
    webra_return_string("%d/fps/capa", "ABCDEF", ch);
  }
#elif DVR_TYPE == DVR_TYPE_DVR
  webra_return_string("%d/connected", 1, ch);
  webra_return_uint("%d/vidtype", 2, ch);

  if(DISPLAY_IS_PAL)
  {
    webra_return_string("%d/resol/capa", "bHGF", ch);
  }
  else
  {
    webra_return_string("%d/resol/capa", "aDCB", ch);
  }
  webra_return_string("%d/fps/capa", "ABCDEF", ch);

#elif DVR_TYPE == DVR_TYPE_DVR4G
  guint tmp_resol_capa;
  guint tmp_resol_cur;
  guint resol_capa;

  CAP_RES_E max_cap_resol = CAP_RES_MAX;  //max resolution enum value.
  nf_live_get_resol(ch, 0, &tmp_resol_capa, &tmp_resol_cur, 0);  //get resolution value.
  resol_bitmask_to_char(tmp_resol_capa, DISPLAY_IS_PAL, str_capa);  //convert bitmask to string

  webra_return_string("%d/fps/capa", "ABCDEF", ch);
  webra_return_string("%d/resol/capa", str_capa, ch);
  webra_return_string("%d/connected", 1, ch);
  webra_return_uint("%d/vidtype", 2, ch);
#else

#endif
  }
  return WEBRA_HOST_RETURN_SUCCESS; 
}
/*GET CAM PROFILE*/

/*GET CAM PROFILE2*/
/* This API was created to receive the minimal response for the 64 channel recording setup page. */

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_camprofile2_func()
{
  NFIPCamModelInfo model;
 
  guint64 capa;
  guint64 cur;

  gboolean ispal;

  gchar str_capa[17];
  gchar str_cur[2];

  int ch;
  int idx_of_resol;
  int ret;
  int bm_support_camera = 0;

  memset(str_capa, 0x00, sizeof(str_capa));
  memset(str_cur, 0x00, sizeof(str_cur));

  ch = webra_param_int("ch");
  ispal = DISPLAY_IS_PAL;

  for(ch=0; ch<WEBRA_MAX_CHANNEL; ch++) {
    ret = nf_ipcam_get_model_info(ch, &model, NULL);

    if(ret == 1) //camera connected
    {
      nf_ipcam_get_resol(ch, 0, &capa, &cur, 0);
    }
    else  //not connected
    {
      cur = NF_IPCAM_RES_1920x1080;

      if (ispal) {
        capa = (NF_IPCAM_RES_1920x1080 | NF_IPCAM_RES_1280x720 | NF_IPCAM_RES_640x352);
      }
      else {
        capa = (NF_IPCAM_RES_1920x1080 | NF_IPCAM_RES_1280x720 | NF_IPCAM_RES_640x352);
      }
    }

    //resolution start
    resol_bitmask_to_char(capa, ispal, str_capa);
    resol_bitmask_to_char(cur, ispal, str_cur);

    webra_return_string("%d/resol/capa", str_capa, ch);
    webra_return_string("%d/resol/cur", str_cur, ch);
    //resolution end

    //1st fps start
    nf_ipcam_get_fps(ch, 0, &capa, &cur, 0);

    if(cur == 0) {
      if(ispal) {
        cur = NF_IPCAM_FPS_250;
      }
      else {
        cur = NF_IPCAM_FPS_300;
      }
    }

    fps_bitmask_to_char(capa, ispal, str_capa);
    fps_bitmask_to_char(cur, ispal, str_cur);

    webra_return_string("%d/fps/first/capa", str_capa, ch);
    webra_return_string("%d/fps/first/cur", str_cur, ch);
    //1st fps end

    //2nd fps start
    nf_ipcam_get_fps(ch, 1, &capa, &cur, 0);

    if(cur == 0) {
      if(ispal) {
        cur = NF_IPCAM_FPS_250;
      }
      else {
        cur = NF_IPCAM_FPS_300;
      }
    }

    fps_bitmask_to_char(capa, ispal, str_capa);
    fps_bitmask_to_char(cur, ispal, str_cur);

    webra_return_string("%d/fps/second/capa", str_capa, ch);
    // webra_return_string("%d/fps/second/cur", str_cur, ch);
    //2nd fps end
  }

  return WEBRA_HOST_RETURN_SUCCESS; 
}
/*GET CAM PROFILE2*/

  WEBRA_HOST_RETURN_CODE 
webra_api_camera_get_stream_func()
{
  int channel = 0;
  int result = 0;
  int i = 0;
  char str_resol_capa[17];
  char str_resol_cur[2];

  int max_fps_information = 0;
  int corridor_view = 0,
      corridor_view_support = 0;

  gboolean ispal;

  NFIPCamEncoderCap encoder_cap;
  
  ispal = DISPLAY_IS_PAL;
  channel = webra_param_int("ch");
  memset(&encoder_cap, 0x00, sizeof(NFIPCamEncoderCap));

  result = nf_ipcam_get_encoder_capability(channel, &encoder_cap);
  
  if(result == IPCAM_SETUP_RTN_FAILED) //error
  { 
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  webra_return_uint("encoder_cnt", encoder_cap.encoder_cnt);
  webra_return_uint("ch", channel);

  memset(str_resol_capa, 0x00, sizeof(str_resol_capa));
  resol_bitmask_to_char(encoder_cap.res_support[0], ispal, str_resol_capa);

  //ITX 4M CAMERA EXCEPTION CHECK
  if(str_resol_capa != NULL) {
    for(i=0; str_resol_capa[i] != '\0'; i++) {
      nf_ipcam_get_max_fps_information(channel, str_resol_capa[i], &max_fps_information);
      if(max_fps_information != 0) {break;}
    }
  }

  if(max_fps_information == IPCAM_SETUP_RTN_FAILED)
  {
    max_fps_information = 30;
  }

  webra_return_uint("fps/first_resol_maxfps", max_fps_information);

  for(i=0; i<encoder_cap.encoder_cnt; i++)
  {
    memset(str_resol_capa, 0x00, sizeof(str_resol_capa));
    memset(str_resol_cur, 0x00, sizeof(str_resol_cur));

    resol_bitmask_to_char(encoder_cap.res_support[i], ispal, str_resol_capa);
    resol_bitmask_to_char(encoder_cap.res_default[i], ispal, str_resol_cur);

    webra_return_string("resolution/support/%d", str_resol_capa, i);
    webra_return_string("resolution/current/%d", str_resol_cur, i);

    webra_return_uint("fps/max/%d", encoder_cap.fps_max[i], i);
    webra_return_uint("fps/current/%d", encoder_cap.fps_max_default[i], i);

    webra_return_uint("bitrate/max/%d", encoder_cap.bitrate_max[i], i);
    webra_return_uint("bitrate/min/%d", encoder_cap.bitrate_min[i], i);
#if defined(_IPX_1648P4) || defined(_IPX_0824P4) \
    || defined(_IPX_1648L4) || defined(_IPX_0824L4) || defined(_IPX_0412L4) \
    || defined(_IPX_1648M4) || defined(_IPX_0824M4) || defined(_IPX_0412M4) \
    || defined(_IPX_32P4E) || defined(_IPX_1648P4E) || defined(_IPX_0824P4E) \
    || defined(_IPX_1648M4E) || defined(_IPX_0824M4E) || defined(_IPX_0412M4E)\
  || defined(_IPX_32M4E) || defined(_IPX_32P5) || defined(_IPX_32M5)
    webra_return_uint("vcodec/support/%d", encoder_cap.vcodec_support[i], i);
    webra_return_uint("vcodec/current/%d", encoder_cap.vcodec_default[i], i);
#endif
    webra_return_uint("bitrate/max/current/%d", encoder_cap.br_max_default[i], i);
    webra_return_uint("bitrate/min/current/%d", encoder_cap.br_min_default[i], i);

    webra_return_uint("bitrate_ctrl/support/%d", encoder_cap.bitctrl_support[i], i);
    webra_return_uint("bitrate_ctrl/current/%d", encoder_cap.bitctrl_default[i], i);
  }

  corridor_view_support = nf_ipcam_get_is_supported_corridor(channel);
  nf_ipcam_get_corridor_mode(channel, &corridor_view);
  webra_return_uint("corridor/support", corridor_view_support);
  webra_return_uint("corridor/value", corridor_view);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE 
webra_api_camera_set_stream_func()
{
  int channel = 0;
  int result = 0;
  int i = 0;

  char str_resol_cur[2];
  gboolean ispal;

  NFIPCamEncoderCap encoder_cap;

  channel = webra_param_int("ch");
  ispal = DISPLAY_IS_PAL;

  memset(&encoder_cap, 0x00, sizeof(NFIPCamEncoderCap));

  result = nf_ipcam_get_encoder_capability(channel, &encoder_cap);

  if(result == IPCAM_SETUP_RTN_FAILED)
  {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  webra_db_set_uint("cam.C%d.corridor_view", webra_param_uint("corridor/value"), channel);

  for(i=0; i<encoder_cap.encoder_cnt; i++)
  {
    
    webra_db_set_uint("cam.C%d.stream.S%d.fps", webra_param_uint("fps/current/%d", i), channel, i);
    
    if(webra_param_string("resolution/current/%d", i) != NULL) {
      webra_db_set_string("cam.C%d.stream.S%d.size", webra_param_string("resolution/current/%d", i), channel, i);
    }
    
    webra_db_set_uint("cam.C%d.stream.S%d.max_bps", webra_param_uint("bitrate/max/current/%d", i), channel, i);
    webra_db_set_uint("cam.C%d.stream.S%d.min_bps", webra_param_uint("bitrate/min/current/%d", i), channel, i);
    
    if(webra_param_string("bitrate_ctrl/current/%d", i) != NULL) {
      webra_db_set_string("cam.C%d.stream.S%d.bitctrl", webra_param_string("bitrate_ctrl/current/%d", i), channel, i);
    }

    if(webra_param_string("vcodec/current/%d", i) != NULL) {
      webra_db_set_string("cam.C%d.stream.S%d.vcodec", webra_param_string("vcodec/current/%d", i), channel, i);
    }

  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_ptz_support_func()
{
  int result=0;
  unsigned long long ch=0;
  unsigned long long bits_support_ptz=0;
  
  for(ch=0; ch<WEBRA_MAX_CHANNEL; ch++) {
    result=0; //initializing result value.
    // result=scm_get_ipcam_ptz_supp(ch);

    if(result == 0) {
      bits_support_ptz |= (1ULL<<ch);
    }
  } 

  webra_return_uint("bits_support_ptz", bits_support_ptz);

  return WEBRA_HOST_RETURN_SUCCESS;
}
