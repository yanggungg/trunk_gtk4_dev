#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_api_cam.h"
#include "nf_api_ipcam.h"
#include "nf_ipcam_defs.h"
#include "nf_ptz.h"

typedef enum _WEBBASE_CAM_COMPATIBILITY_BTN_CMD_RTN_E {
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
}WEBBASE_CAM_COMPATIBILITY_BTN_CMD_RTN_E;



//BUTTON SUPPORT CHECK
static int GetIpcamZoomSupp(int ch){
  unsigned int val = 0;
  int ret = 0;

  ret = nf_ipcam_get_image_supported_func(ch, &val, NULL);

  if(ret == IPCAM_SETUP_RTN_DONE) {
    if(val & NF_IPCAM_IMAGE_ZOOM) {
      return 1;
    }
  }

  return 0;
}

static int GetIpcamFocusSupp(int ch){
  unsigned int val = 0;
  int ret = 0;

  ret = nf_ipcam_get_image_supported_func(ch, &val, NULL);

  if(ret == IPCAM_SETUP_RTN_DONE) {
    if(val & NF_IPCAM_IMAGE_FOCUS) {
      return 1;
    }
  }

  return 0;
}

static int GetIpcamIrisSupp(int ch){
  unsigned int val = 0;
  int ret = 0;

  ret = nf_ipcam_get_image_supported_func(ch, &val, NULL);

  if(ret == IPCAM_SETUP_RTN_DONE) {
    if(val & NF_IPCAM_IMAGE_PIRIS) {
      return 1;
    }
  }

  return 0;
}

static int GetIpcamOnepushSupp(int ch){
  unsigned int val = 0;
  int ret = 0;

  ret = nf_ipcam_get_image_supported_func(ch, &val, NULL);

  if(ret == IPCAM_SETUP_RTN_DONE) {
    if(val & NF_IPCAM_IMAGE_ONEPUSH) {
      return 1;
    }
  }

  return 0;
}

static int GetIpcamCalibrationSupp(int ch){
  unsigned int val = 0;
  int ret = 0;

  ret = nf_ipcam_get_image_supported_func(ch, &val, NULL);

  if(ret == IPCAM_SETUP_RTN_DONE){
    if(val & NF_IPCAM_EXPOSURE_ONVIF_DC_IRIS_CAL) {
      return 1;
    }
  }

  return 0;
}
//BUTTON SUPPORT CHECK

//BUTTON CALLBACK
void compatibility_home_cb(NFIPCamProgress* progress, gpointer user_data){
  gint* pt = (int *)user_data;
  if(progress) {
    switch(progress->status) {
      case NF_IPCAM_STATUS_BEGIN:
      {
        *pt = BTN_CMD_STATE_HOME_STATUS_BEGIN;
        break;
      }
      case NF_IPCAM_STATUS_PENDING:
      {
        *pt = BTN_CMD_STATE_HOME_STATUS_PENDING;
        break;
      }
      case NF_IPCAM_STATUS_FAILED_REQ:
      {
        *pt = BTN_CMD_STATE_HOME_STATUS_FAILED_REQ;
        break;
      }
      case NF_IPCAM_STATUS_TIMEOUT:
      {
        *pt = BTN_CMD_STATE_HOME_STATUS_TIMEOUT;
         break;
      }
      case NF_IPCAM_STATUS_END_SUCCESS:
      {
        *pt = BTN_CMD_STATE_HOME_STATUS_END_SUCCESS;
        break;
      }
    }
  }
}

void compatibility_onepush_cb(NFIPCamProgress* progress, gpointer user_data){

}

void compatibility_calibration_cb(NFIPCamProgress* progress, gpointer user_data){

}
//BUTTON CALLBACK

//COMPATIBILITY BUTTON CMD
  WEBRA_HOST_RETURN_CODE
webra_api_camera_compatibility_button_cmd_func()
{
  NF_PTZ_CMD ptz_cmd;
  static gint currstate = BTN_CMD_STATE_CMD_READY;
  static gint flag      = BTN_CMD_FLAG_IN_ACTION_NONE;
  static gint timeout   = 0;
  gchar cmd[64];
  gpointer cb_result;

  memset(cmd, 0x00, sizeof(cmd));
  const gint DEFAULT_POSITION_STEP = 50;
  ptz_cmd.ch = webra_param_int("ch");
  snprintf(cmd, sizeof(cmd), webra_param_string("cmd"));

  if (!strcmp(cmd, "onepush")) {
    nf_ipcam_set_oneshot(ptz_cmd.ch, compatibility_onepush_cb, &currstate, NULL);
    webra_return_uint("result", BTN_CMD_STATE_HOME_STATUS_END_SUCCESS);
  }
  else if(!strcmp(cmd, "home")) {
    nf_ipcam_set_lens_default(ptz_cmd.ch, compatibility_home_cb, &currstate, NULL);
    webra_return_uint("result", BTN_CMD_STATE_HOME_STATUS_END_SUCCESS);
  }
  else if(!strcmp(cmd, "focusnear")) {
    ptz_cmd.cmd = NF_PTZ_CMD_FOCUS_NEAR;
    ptz_cmd.params[0] = DEFAULT_POSITION_STEP;
    webra_return_uint("result", nf_ptz_cmd(&ptz_cmd));

    // ptz_cmd.params[0] = 0;
    // ptz_cmd.cmd = NF_PTZ_CMD_STOP;
    // nf_ptz_cmd(&ptz_cmd);
  }
  else if(!strcmp(cmd, "focusfar")) {
    ptz_cmd.cmd = NF_PTZ_CMD_FOCUS_FAR;
    ptz_cmd.params[0] = DEFAULT_POSITION_STEP;
    webra_return_uint("result", nf_ptz_cmd(&ptz_cmd));

    // ptz_cmd.params[0] = 0;
    // ptz_cmd.cmd = NF_PTZ_CMD_STOP;
    // nf_ptz_cmd(&ptz_cmd);
  }
  else if(!strcmp(cmd, "calibration")) {
    nf_ipcam_set_dc_iris_calibration(ptz_cmd.ch, compatibility_calibration_cb, &currstate, NULL);
    webra_return_uint("result", BTN_CMD_STATE_HOME_STATUS_END_SUCCESS);
  }
  else if(!strcmp(cmd, "stop")) {
    ptz_cmd.cmd = NF_PTZ_CMD_STOP;
    ptz_cmd.params[0] = 0;
    webra_return_uint("result", nf_ptz_cmd(&ptz_cmd));
  }
  else {
    webra_return_uint("result", BTN_CMD_STATE_CMD_READY);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}
//COMPATIBILITY BUTTON CMD


int webra_return_onvif_option(char* title, int index, NFIPCamOption_onvif src)
{
  webra_return_uint("%s/%d/category_high", (unsigned int)(src.category >> 32), title, index);
  webra_return_uint("%s/%d/dependent_category_high", (unsigned int)(src.dependent_category >> 32), title, index);
  webra_return_uint("%s/%d/enable_category_high", (unsigned int)(src.enable_category >> 32), title, index);
  webra_return_uint("%s/%d/disable_category_high", (unsigned int)(src.disable_category >> 32), title, index);
  webra_return_uint("%s/%d/visible_category_high", (unsigned int)(src.visible_category >> 32), title, index);
  webra_return_uint("%s/%d/invisible_category_high", (unsigned int)(src.invisible_category >> 32), title, index);
  webra_return_uint("%s/%d/category", (unsigned int)(src.category & 0x00000000FFFFFFFFL), title, index);
  webra_return_uint("%s/%d/dependent_category", (unsigned int)(src.dependent_category & 0x00000000FFFFFFFFL), title, index);
  webra_return_uint("%s/%d/enable_category", (unsigned int)(src.enable_category & 0x00000000FFFFFFFFL), title, index);
  webra_return_uint("%s/%d/disable_category", (unsigned int)(src.disable_category & 0x00000000FFFFFFFFL), title, index);
  webra_return_uint("%s/%d/visible_category", (unsigned int)(src.visible_category & 0x00000000FFFFFFFFL), title, index);
  webra_return_uint("%s/%d/invisible_category", (unsigned int)(src.invisible_category & 0x00000000FFFFFFFFL), title, index);
  webra_return_uint("%s/%d/value", (unsigned int)(src.value), title, index);
  webra_return_uint("%s/%d/selected", (unsigned int)(src.selected), title, index);
  webra_return_string("%s/%d/caption", src.caption, title, index);

  return 0;
}

int webra_return_onvif_value(char* title, NFIPCamValue src)
{
  webra_return_uint("%s/category_high", (unsigned int)(src.category >> 32), title);
  webra_return_uint("%s/dependent_category_high", (unsigned int)(src.dependent_category >> 32), title);
  webra_return_uint("%s/category", (unsigned int)(src.category & 0x00000000FFFFFFFFL), title);
  webra_return_uint("%s/dependent_category", (unsigned int)(src.dependent_category & 0x00000000FFFFFFFFL), title);

  webra_return_int("%s/value", (int)(src.value), title);
  webra_return_uint("%s/max", (unsigned int)(src.max), title);
  webra_return_int("%s/min", (unsigned int)(src.min), title);
  webra_return_int("%s/difference", (unsigned int)(src.difference), title);

  return 0;
}

//GET COMPATIBILITY IMAGE
  WEBRA_HOST_RETURN_CODE
webra_api_camera_compatibility_get_image_func()
{
  NFIPCamImageProfile_onvif onvif;
  NFIPCamModelInfo model;

  int i = 0;
  int channel = 0;

  channel = webra_param_int("ch");
  webra_return_uint("ch", channel);

  if(channel < 0 || channel >NUM_ACTIVE_CH) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  memset(&onvif, 0x00, sizeof(NFIPCamImageProfile_onvif));
  memset(&model, 0x00, sizeof(NFIPCamModelInfo));

  //checking onvif support start
  if (nf_ipcam_is_onvif_support(channel) == 0) {
    webra_return_uint("onvif_support", 0);  //not support onvif
  }
  else {
    webra_return_uint("onvif_support", 1);  //support onvif
  }
  //checking onvif support end

  //get model name start
  if (nf_ipcam_get_model_info(channel, &model, NULL) == IPCAM_SETUP_RTN_FAILED) {
    webra_return_string("model", "Not connected");
  }
  else {
    webra_return_string("model", model.name);
  }
  //get model name end

  //get start
  if (nf_ipcam_get_image_profile_onvif(channel, &onvif) == IPCAM_SETUP_RTN_DONE) {
    webra_return_uint("supported/image/high", (unsigned int)(onvif.supported_image >> 32));
    webra_return_uint("supported/image/low", (unsigned int)(onvif.supported_image & 0x00000000FFFFFFFFL));
  }

  //brightness start
  webra_return_onvif_value("brightness", onvif.brightness);
  //brightness end

  //contrast start
  webra_return_onvif_value("contrast", onvif.contrast);
  //contrast end

  //sharpness start
  webra_return_onvif_value("sharpness", onvif.sharpness);
  //sharpness end

  //color start
  webra_return_onvif_value("color", onvif.color);
  //color end

  //tint start
  webra_return_onvif_value("tint", onvif.tint);
  //tint end

  //wb get start
  webra_return_uint("wb/cnt", onvif.wb_cnt);
  for(i = 0; i<onvif.wb_cnt; i++) {
    webra_return_onvif_option("wb", i, onvif.wb[i]);
  }
  //wb get end

  //crgain start
  webra_return_onvif_value("crgain", onvif.crgain);
  //crgain end

  //cbgain start
  webra_return_onvif_value("cbgain", onvif.cbgain);
  //cbgain end

  //mwb get start
  webra_return_uint("mwb/cnt", onvif.mwb_cnt);
  for(i = 0; i<onvif.mwb_cnt; i++) {
    webra_return_onvif_option("mwb", i, onvif.mwb[i]);
  }
  //mwb get end

  //mirror get start
  webra_return_uint("mirror/cnt", onvif.mirror_cnt);
  for(i = 0; i<onvif.mirror_cnt; i++) {
    webra_return_onvif_option("mirror", i, onvif.mirror[i]);
  }
  //mirror get end

  //focus get start
  webra_return_uint("focus/cnt", onvif.focus_cnt);
  //focus mode의 옵션이 하나뿐일 때, 무조건 그 옵션을 선택된 값으로 초기화합니다.
  //이 코드를 제거할 경우 53H20L(Xiangmai Cam) 연동시 문제가 발생합니다.
  if(onvif.focus_cnt == 1) {
    onvif.focus[0].selected = 1;
  }

  for(i = 0; i<onvif.focus_cnt; i++) {
    webra_return_onvif_option("focus", i, onvif.focus[i]);
  }
  //focus get end

  //defaultspeed start
  webra_return_onvif_value("defaultspeed", onvif.defaultspeed);
  //defaultspeed end

  //nearlimit start
  webra_return_onvif_value("nearlimit", onvif.nearlimit);
  //nearlimit end

  //farlimit start
  webra_return_onvif_value("farlimit", onvif.farlimit);
  //farlimit end

  //abposition start
  webra_return_onvif_value("abposition", onvif.abposition);
  //abposition end

  //abspeed start
  webra_return_onvif_value("abspeed", onvif.abspeed);
  //abspeed end

  //redistance start
  webra_return_onvif_value("redistance", onvif.redistance);
  //redistance end

  //respeed start
  webra_return_onvif_value("respeed", onvif.respeed);
  //respeed end

  //cospeed start
  webra_return_onvif_value("cospeed", onvif.cospeed);
  //cospeed end

  //focus_limit get start
  webra_return_uint("focus_limit/cnt", onvif.focus_limit_cnt);
  for(i = 0; i<onvif.focus_limit_cnt; i++) {
    webra_return_onvif_option("focus_limit", i, onvif.focus_limit[i]);
  }
  //focus_limit get end

  //stabilizer get start
  webra_return_uint("stabilizer/cnt", onvif.stabilizer_cnt);
  for(i = 0; i<onvif.stabilizer_cnt; i++) {
    webra_return_onvif_option("stabilizer", i, onvif.stabilizer[i]);
  }
  //stabilizer get end

  //ir_correction get start
  webra_return_uint("ir_correction/cnt", onvif.ir_correction_cnt);
  for(i = 0; i<onvif.ir_correction_cnt; i++) {
    webra_return_onvif_option("ir_correction", i, onvif.ir_correction[i]);
  }
  //ir_correction get end

  //poe info
  webra_return_boolean("poe_on_off", webra_db_get_boolean("cam.C%d.poe_on_off", channel));
  //poe info

  //get end

#ifdef __DEBUG_WEB_CAM
  //log_compatibility_image(profile);
#endif

  return WEBRA_HOST_RETURN_SUCCESS;
}
//GET COMPATIBILITY IMAGE

//GET COMPATIBILITY EXPOSURE
  WEBRA_HOST_RETURN_CODE
webra_api_camera_compatibility_get_exposure_func()
{
  NFIPCamExposureProfile_onvif onvif;

  int i = 0;
  int channel = 0;

  channel = webra_param_int("ch");
  webra_return_uint("ch", channel);

  if(channel < 0 || channel >NUM_ACTIVE_CH) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  memset(&onvif, 0x00, sizeof(NFIPCamExposureProfile_onvif));

  //get start
  if(nf_ipcam_get_exposure_profile_onvif(channel, &onvif) == IPCAM_SETUP_RTN_DONE)
  {
    webra_return_uint("supported/exposure/high", (unsigned int)(onvif.supported_exposure >> 32));
    webra_return_uint("supported/exposure/low", (unsigned int)(onvif.supported_exposure & 0x00000000FFFFFFFF));

    //exposure mode get start
    webra_return_uint("mode/cnt", onvif.mode_cnt);
    for(i = 0; i<onvif.mode_cnt; i++) {
      webra_return_onvif_option("mode", i, onvif.mode[i]);
    }
    //exposure mode get end

    //priority start
    webra_return_uint("priority/cnt", onvif.priority_cnt);
    for(i = 0; i<onvif.priority_cnt; i++) {
      webra_return_onvif_option("priority", i, onvif.priority[i]);
    }
    //priority end

    //blc start
    webra_return_uint("blc/cnt", onvif.blc_cnt);
    for(i = 0; i<onvif.blc_cnt; i++) {
      webra_return_onvif_option("blc", i, onvif.blc[i]);
    }
    //blc end

    //blclevel start
    webra_return_onvif_value("blclevel", onvif.blclevel);
    //blclevel end

    //antiflicker start
    webra_return_uint("antiflicker/cnt", onvif.antiflicker_cnt);
    for(i=0; i<onvif.antiflicker_cnt; i++){
      webra_return_onvif_option("antiflicker", i, onvif.antiflicker[i]);
    }
    //antiflicker end

    //antiflicker motion start
    webra_return_uint("antiflicker_motion/cnt", onvif.antiflicker_motion_cnt);
    for(i=0; i<onvif.antiflicker_motion_cnt; i++){
      webra_return_onvif_option("antiflicker_motion", i, onvif.antiflicker_motion[i]);
    }
    //antiflicker motion end

    //antiflicker_motion_off start
    webra_return_uint("antiflicker_motion_off/cnt", onvif.antiflicker_motion_off_cnt);
    for(i=0; i<onvif.antiflicker_motion_off_cnt; i++){
      webra_return_onvif_option("antiflicker_motion_off", i, onvif.antiflicker_motion_off[i]);
    }
    //antiflicker_motion_off end

    //antiflicker_auto_off start
    webra_return_uint("antiflicker_auto_off/cnt", onvif.antiflicker_auto_off_cnt);
    for(i=0; i<onvif.antiflicker_auto_off_cnt; i++){
      webra_return_onvif_option("antiflicker_auto_off", i, onvif.antiflicker_auto_off[i]);
    }
    //antiflicker_motion_auto_off end

    //max shutter 50 start
    webra_return_uint("max_shutter_50/cnt", onvif.max_shutter_50_cnt);
    for(i=0; i<onvif.max_shutter_50_cnt; i++){
      webra_return_onvif_option("max_shutter_50", i, onvif.max_shutter_50[i]);
    }
    //max shutter 50 end

    //max shutter 60 start
    webra_return_uint("max_shutter_60/cnt", onvif.max_shutter_60_cnt);
    for(i=0; i<onvif.max_shutter_60_cnt; i++){
      webra_return_onvif_option("max_shutter_60", i, onvif.max_shutter_60[i]);
    }
    //max shutter 60 end

    //max shutter off start
    webra_return_uint("max_shutter_off/cnt", onvif.max_shutter_off_cnt);
    for(i=0; i<onvif.max_shutter_off_cnt; i++){
      webra_return_onvif_option("max_shutter_off", i, onvif.max_shutter_off[i]);
    }
    //max shutter off end

    //max shutter motion off start
    webra_return_uint("max_shutter_motion_off/cnt", onvif.max_shutter_motion_off_cnt);
    for(i=0; i<onvif.max_shutter_motion_off_cnt; i++){
      webra_return_onvif_option("max_shutter_motion_off", i, onvif.max_shutter_motion_off[i]);
    }
    //max shutter motion off end

    //max shutter motion off on start
    webra_return_uint("max_shutter_motion_off_on/cnt", onvif.max_shutter_motion_off_on_cnt);
    for(i=0; i<onvif.max_shutter_motion_off_on_cnt; i++){
      webra_return_onvif_option("max_shutter_motion_off_on", i, onvif.max_shutter_motion_off_on[i]);
    }
    //max shutter motion off on end

    //max shutter auto off off start
    webra_return_uint("max_shutter_auto_off_off/cnt", onvif.max_shutter_auto_off_off_cnt);
    for(i=0; i<onvif.max_shutter_auto_off_off_cnt; i++){
      webra_return_onvif_option("max_shutter_auto_off_off", i, onvif.max_shutter_auto_off_off[i]);
    }
    //max shutter auto off off end

    //max shutter auto off on tv start
    webra_return_uint("max_shutter_auto_off_on_tv/cnt", onvif.max_shutter_auto_off_on_tv_cnt);
    for(i=0; i<onvif.max_shutter_auto_off_on_tv_cnt; i++){
      webra_return_onvif_option("max_shutter_auto_off_on_tv", i, onvif.max_shutter_auto_off_on_tv[i]);
    }
    //max shutter auto off on tv end

    //max shutter auto off on start
    webra_return_uint("max_shutter_auto_off_on/cnt", onvif.max_shutter_auto_off_on_cnt);
    for(i=0; i<onvif.max_shutter_auto_off_on_cnt; i++){
      webra_return_onvif_option("max_shutter_auto_off_on", i, onvif.max_shutter_auto_off_on[i]);
    }
    //max shutter auto off on end

    //base shutter speed table start
    int width_base_shutter_speed_table = sizeof(onvif.base_shutter_speed_table[0]) / sizeof(onvif.base_shutter_speed_table[0][0]);
    int height_base_shutter_speed_table = sizeof(onvif.base_shutter_speed_table) / sizeof(onvif.base_shutter_speed_table[0]);

    int index_row = 0;
    int index_col = 0;

    webra_return_uint("base_shutter_table/width", width_base_shutter_speed_table);
    webra_return_uint("base_shutter_table/height", height_base_shutter_speed_table);

    for(index_row=0; index_row<height_base_shutter_speed_table; index_row++)
    {
      for(index_col=0; index_col<width_base_shutter_speed_table; index_col++)
      {
        webra_return_uint("base_shutter_table/%d/%d/low", (onvif.base_shutter_speed_table[index_row][index_col] & 0x00000000FFFFFFFFL), index_row, index_col);
        webra_return_uint("base_shutter_table/%d/%d/high", (onvif.base_shutter_speed_table[index_row][index_col] >> 32), index_row, index_col);
      }
    }
    //base shutter speed table end

    //base shutter speed 100 start
    webra_return_uint("base_shutter_100/cnt", onvif.base_shutter_100_cnt);
    for(i=0; i<onvif.base_shutter_100_cnt; i++){
      webra_return_onvif_option("base_shutter_100", i, onvif.base_shutter_100[i]);
    }
    //base shutter speed 100 end

    //base shutter speed 120 start
    webra_return_uint("base_shutter_120/cnt", onvif.base_shutter_120_cnt);
    for(i=0; i<onvif.base_shutter_120_cnt; i++){
      webra_return_onvif_option("base_shutter_120", i, onvif.base_shutter_120[i]);
    }
    //base shutter speed 120 end

    //base shutter speed 100 300 start
    webra_return_uint("base_shutter_100_300/cnt", onvif.base_shutter_100_300_cnt);
    for(i=0; i<onvif.base_shutter_100_300_cnt; i++){
      webra_return_onvif_option("base_shutter_100_300", i, onvif.base_shutter_100_300[i]);
    }
    //base shutter speed 100 300 end

    //base shutter speed 100 5000 start
    webra_return_uint("base_shutter_100_5000/cnt", onvif.base_shutter_100_5000_cnt);
    for(i=0; i<onvif.base_shutter_100_5000_cnt; i++){
      webra_return_onvif_option("base_shutter_100_5000", i, onvif.base_shutter_100_5000[i]);
    }
    //base shutter speed 100 5000 end

    //base shutter speed 120 360 start
    webra_return_uint("base_shutter_120_360/cnt", onvif.base_shutter_120_360_cnt);
    for(i=0; i<onvif.base_shutter_120_360_cnt; i++){
      webra_return_onvif_option("base_shutter_120_360", i, onvif.base_shutter_120_360[i]);
    }
    //base shutter speed 120 360 end

    //base shutter speed 120 5000 start
    webra_return_uint("base_shutter_120_5000/cnt", onvif.base_shutter_120_5000_cnt);
    for(i=0; i<onvif.base_shutter_120_5000_cnt; i++){
      webra_return_onvif_option("base_shutter_120_5000", i, onvif.base_shutter_120_5000[i]);
    }
    //base shutter speed 120 5000 end

    //base shutter speed 120 262 start
    webra_return_uint("base_shutter_120_262/cnt", onvif.base_shutter_120_262_cnt);
    for(i=0; i<onvif.base_shutter_120_262_cnt; i++){
      webra_return_onvif_option("base_shutter_120_262", i, onvif.base_shutter_120_262[i]);
    }
    //base shutter speed 120 262 end

    //base shutter speed 30 262 start
    webra_return_uint("base_shutter_30_262/cnt", onvif.base_shutter_30_262_cnt);
    for(i=0; i<onvif.base_shutter_30_262_cnt; i++){
      webra_return_onvif_option("base_shutter_30_262", i, onvif.base_shutter_30_262[i]);
    }
    //base shutter speed 30 262 end

    //base shutter speed 25 100 start
    webra_return_uint("base_shutter_25_100/cnt", onvif.base_shutter_25_100_cnt);
    for(i=0; i<onvif.base_shutter_25_100_cnt; i++){
      webra_return_onvif_option("base_shutter_25_100", i, onvif.base_shutter_25_100[i]);
    }
    //base shutter speed 25 100 end

    //base shutter speed 25 300 start
    webra_return_uint("base_shutter_25_300/cnt", onvif.base_shutter_25_300_cnt);
    for(i=0; i<onvif.base_shutter_25_300_cnt; i++){
      webra_return_onvif_option("base_shutter_25_300", i, onvif.base_shutter_25_300[i]);
    }
    //base shutter speed 25 300 end

    //base shutter speed 25 5000 start
    webra_return_uint("base_shutter_25_5000/cnt", onvif.base_shutter_25_5000_cnt);
    for(i=0; i<onvif.base_shutter_25_5000_cnt; i++){
      webra_return_onvif_option("base_shutter_25_5000", i, onvif.base_shutter_25_5000[i]);
    }
    //base shutter speed 25 5000 end

    //base shutter speed 30 120 start
    webra_return_uint("base_shutter_30_120/cnt", onvif.base_shutter_30_120_cnt);
    for(i=0; i<onvif.base_shutter_30_120_cnt; i++){
      webra_return_onvif_option("base_shutter_30_120", i, onvif.base_shutter_30_120[i]);
    }
    //base shutter speed 30 120 end

    //base shutter speed 30 360 start
    webra_return_uint("base_shutter_30_360/cnt", onvif.base_shutter_30_360_cnt);
    for(i=0; i<onvif.base_shutter_30_360_cnt; i++){
      webra_return_onvif_option("base_shutter_30_360", i, onvif.base_shutter_30_360[i]);
    }
    //base shutter speed 30 360 end

    //base shutter speed 30 5000 start
    webra_return_uint("base_shutter_30_5000/cnt", onvif.base_shutter_30_5000_cnt);
    for(i=0; i<onvif.base_shutter_30_5000_cnt; i++){
      webra_return_onvif_option("base_shutter_30_5000", i, onvif.base_shutter_30_5000[i]);
    }
    //base shutter speed 30 5000 end

    //minetime start
    webra_return_onvif_value("minetime", onvif.minetime);
    //minetime end

    //maxetime start
    webra_return_onvif_value("maxetime", onvif.maxetime);
    //maxetime end

    //etime start
    webra_return_onvif_value("etime", onvif.etime);
    //etime end

    //slowshutter start
    webra_return_uint("slowshutter/cnt", onvif.slowshutter_cnt);
    for(i=0; i<onvif.slowshutter_cnt; i++){
      webra_return_onvif_option("slowshutter", i, onvif.slowshutter[i]);
    }
    //slowhsutter end

    //mingain start
    webra_return_onvif_value("mingain", onvif.mingain);
    //mingain end

    //maxgain start
    webra_return_onvif_value("maxgain", onvif.maxgain);
    //maxgain end

    //gain start
    webra_return_onvif_value("gain", onvif.gain);
    //gain end

    //maxagc start
    webra_return_uint("maxagc/cnt", onvif.maxagc_cnt);
    for(i=0; i<onvif.maxagc_cnt; i++){
      webra_return_onvif_option("maxagc", i, onvif.maxagc[i]);
    }
    //maxagc end

    //miniris start
    webra_return_onvif_value("miniris", onvif.miniris);
    //miniris end

    //maxiris start
    webra_return_onvif_value("maxiris", onvif.maxiris);
    //maxiris end

    //iris start
    webra_return_onvif_value("iris", onvif.iris);
    //iris end

    //dc_iris start
    webra_return_uint("dc_iris/cnt", onvif.dc_iris_cnt);
    for(i=0; i<onvif.dc_iris_cnt; i++){
      webra_return_onvif_option("dc_iris", i, onvif.dc_iris[i]);
    }
    //dc_iris end

    //dc_iris_motion start
    webra_return_uint("dc_iris_motion/cnt", onvif.dc_iris_motion_cnt);
    for(i=0; i<onvif.dc_iris_motion_cnt; i++){
      webra_return_onvif_option("dc_iris_motion", i, onvif.dc_iris_motion[i]);
    }
    //dc iris motion end

    //wdr start
    webra_return_uint("wdr/cnt", onvif.wdr_cnt);
    for(i=0; i<onvif.wdr_cnt; i++){
      webra_return_onvif_option("wdr", i, onvif.wdr[i]);
    }
    //wdr end

    //wdrlevel start
    webra_return_onvif_value("wdrlevel", onvif.wdrlevel);
    //wdrlevel end

    //dnr start
    webra_return_uint("dnr/cnt", onvif.dnr_cnt);
    for(i=0; i<onvif.dnr_cnt; i++){
      webra_return_onvif_option("dnr", i, onvif.dnr[i]);
    }
    //dnr end

    //iris start
    webra_return_onvif_value("iris", onvif.iris);
    //iris end

    //bottom start
    webra_return_onvif_value("bottom", onvif.bottom);
    //bottom end

    //top start
    webra_return_onvif_value("top", onvif.top);
    //top end

    //left start
    webra_return_onvif_value("left", onvif.left);
    //left end

    //right start
    webra_return_onvif_value("right", onvif.right);
    //right end

    //ircut start
    webra_return_uint("ircut/cnt", onvif.ircut_cnt);
    for(i=0; i<onvif.ircut_cnt; i++){
      webra_return_onvif_option("ircut", i, onvif.ircut[i]);
    }
    //ircut end

    //ircutm start
    webra_return_uint("ircutm/cnt", onvif.ircutm_cnt);
    for(i=0; i<onvif.ircutm_cnt; i++){
      webra_return_onvif_option("ircutm", i, onvif.ircutm[i]);
    }
    //ircutm end

    //dnn_toggle start
    webra_return_uint("dnn_toggle/cnt", onvif.dnn_toggle_cnt);
    for(i=0; i<onvif.dnn_toggle_cnt; i++){
      webra_return_onvif_option("dnn_toggle", i, onvif.dnn_toggle[i]);
    }
    //dnn_toggle end

    //adaptive_ir start
    webra_return_uint("adaptive_ir/cnt", onvif.adaptive_ir_cnt);
    for(i=0; i<onvif.adaptive_ir_cnt; i++){
      webra_return_onvif_option("adaptive_ir", i, onvif.adaptive_ir[i]);
    }
    //adaptive_ir end

    //dnn_sense_dton start
    webra_return_onvif_value("dnn_sense_dton", onvif.dnn_sense_dton);
    //dnn_sense_dton end

    //dnn_sense_ntod start
    webra_return_onvif_value("dnn_sense_ntod", onvif.dnn_sense_ntod);
    //dnn_sense_ntod end

    //defog start
    webra_return_uint("defog/cnt", onvif.defog_cnt);
    for(i=0; i<onvif.defog_cnt; i++){
      webra_return_onvif_option("defog", i, onvif.defog[i]);
    }
    //defog end

    //hlc start
    webra_return_uint("hlc/cnt", onvif.hlc_cnt);
    for(i=0; i<onvif.hlc_cnt; i++){
      webra_return_onvif_option("hlc", i, onvif.hlc[i]);
    }
    //hlc end

    /* COLORVU PROFILE */
    /* ****** READ ME ****** */
    // Color Vue profile is independent attribute cause by category bitmask was fulled.
    // So, don't use category bitmask dependency. 
    // If camera support Colorvu then need to control ui use independent code.

    webra_return_boolean( "is_support_colorvu" , onvif.supported_colorvu == 1 );
    webra_return_onvif_value( "colorvu_level", onvif.colorvu_level );
    webra_return_uint( "colorvu_ctrl_cnt" , 2 );
    // Manual / Off 
    char CTRL_CAPTIONS[2][64] = { "MANUAL", "AUTO" };
    int CTRL_VALUES[2] = {  NF_IPCAM_COLORVU_CTRL_MANUAL, NF_IPCAM_COLORVU_CTRL_AUTO };
    for( i=0; i< 2/* maybe onvif.colovu_ctrl_cnt */; i++ ){
      NFIPCamOption_onvif option={0,};
      memcpy( option.caption, CTRL_CAPTIONS[i], sizeof(option.caption) );
      option.value   = CTRL_VALUES[i];
      if( option.value == onvif.colorvu_ctrl.value ){
        option.selected = TRUE;
      }
      webra_return_onvif_option( "colorvu_ctrl", i, option );
    }
    /* COLORVUE PROFILE */


    //dnn schedule time start
    webra_return_uint("dnn_schedule/category_high", (unsigned int)(onvif.dnn_schedule.category >> 32));
    webra_return_uint("dnn_schedule/category", (unsigned int)(onvif.dnn_schedule.category & 0x00000000FFFFFFFFL));

    webra_return_uint("dnn_schedule/start/hour", onvif.dnn_schedule.start.hour);
    webra_return_uint("dnn_schedule/start/min", onvif.dnn_schedule.start.min);
    webra_return_uint("dnn_schedule/end/hour", onvif.dnn_schedule.end.hour);
    webra_return_uint("dnn_schedule/end/min", onvif.dnn_schedule.end.min);
    //dnn schedule time end

#ifdef __DEBUG_WEB_CAM
  //log_compatibility_exposure(profile);
#endif
  }
  //get end

	return WEBRA_HOST_RETURN_SUCCESS;
}
//GET COMPATIBILITY EXPOSURE

//GET COMPATIBILITY FOCUS
  WEBRA_HOST_RETURN_CODE
webra_api_camera_compatibility_get_focus_func()
{
  int channel = 0;
  NFIPCamFocusCompProfile onvif;
  memset(&onvif, 0x00, sizeof(NFIPCamFocusCompProfile));

  channel = webra_param_int("ch");
  webra_return_uint("ch", channel);

  if(channel < 0 || channel >NUM_ACTIVE_CH) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  if(nf_ipcam_get_focus_profile(channel, &onvif) == IPCAM_SETUP_RTN_DONE) {
    webra_return_uint("supported/focus", onvif.supported);
    webra_return_uint("tem_comp_mode", onvif.tem_comp_mode);
    webra_return_uint("dnn_comp_mode", onvif.dnn_comp_mode);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}
//GET COMPATIBILITY FOCUS

//SET COMPATIBILITY
  WEBRA_HOST_RETURN_CODE
webra_api_camera_compatibility_set_func()
{
  guint channel = 0;
  channel = webra_param_uint("ch");
  uint error = 0;
  webra_return_uint("ch", channel);

  if(webra_host_api_setup_save_check() == NF_DVR_STATUS_LIVE){
    g_message("[%s] [%d]\n",__func__, __LINE__);
    uint mode = webra_param_uint("mode");
    uint antiflicker = webra_param_uint("antiflicker");
    uint antiflicker_motion = webra_param_uint("antiflicker_motion");
    uint antiflicker_auto_off = webra_param_uint("antiflicker_auto_off");
    uint antiflicker_motion_off = webra_param_uint("antiflicker_motion_off");

    uint dc_iris = webra_param_uint("dc_iris");
    uint dc_iris_motion = webra_param_uint("dc_iris_motion");

    uint max_shutter = 0;

    uint max_shutter_50 = webra_param_uint("max_shutter_50");
    uint max_shutter_60 = webra_param_uint("max_shutter_60");
    uint max_shutter_off = webra_param_uint("max_shutter_off");
    uint max_shutter_motion_off = webra_param_uint("max_shutter_motion_off");
    uint max_shutter_motion_off_on = webra_param_uint("max_shutter_motion_off_on");
    uint max_shutter_auto_off_off = webra_param_uint("max_shutter_auto_off_off");
    uint max_shutter_auto_off_on = webra_param_uint("max_shutter_auto_off_on");
    uint max_shutter_auto_off_on_tv = webra_param_uint("max_shutter_auto_off_on_tv");

    uint wdr = webra_param_uint("wdr");

    uint ircut = webra_param_uint("ircut");
    uint ircutm = webra_param_uint("ircutm");

    switch(mode)
    {
      case 16:       //MANUAL
      case 128:      //AUTO
      case 1048576:  //HI_MANUAL
      default:
        //antiflicker = antiflicker;
      break;
      case 262144:    //AUTO(M)
      case 2097152:   //HI_MOTION
        antiflicker = antiflicker_motion_off;
      break;
      case 524288:    //HI_AUTO
        antiflicker = antiflicker_auto_off;
      break;
    }

    switch(antiflicker)
    {
      case 1:  //60
      default:
        max_shutter = max_shutter_60;
      break;
      case 2:  //50
        max_shutter = max_shutter_50;
      break;
      case 4:  //off
        if(mode == 262144 || mode == 2097152)  //AUTO(M)
        {
          if(wdr == 16777216)
          {
            max_shutter = max_shutter_motion_off;
          }
          else
          {
            max_shutter = max_shutter_motion_off_on;
          }

          dc_iris = dc_iris_motion;
        }
        else if(mode == 524288)
        {
          if(wdr == 16777216)
          {
            max_shutter = max_shutter_auto_off_off;
          }
          else
          {
            max_shutter = max_shutter_off;
          }
        }
        else
        {
          max_shutter = max_shutter_off;
        }
      break;
    }

    switch(mode)
    {
      case 16384: //AUTO
      default:
      break;
      case 32768: //MANUAL
        ircut = ircutm;
      break;
    }

    //g_message("[%s] [%d]\n",__func__, __LINE__);
    //webra_db_set_uint("cam.C%d.exposure_mode", webra_param_uint("%d/mode", channel), channel);
    //webra_db_set_uint("cam.C%d.antiflicker", webra_param_uint("%d/antiflicker", channel), channel);
    //webra_db_set_uint("cam.C%d.max_shutter", webra_param_uint("%d/max_shutter", channel), channel);
    //webra_db_set_uint("cam.C%d.wdr_mode", webra_param_uint("wdr"), channel);

    //g_message("[%s] [%d] antiflicker: %d\n",__func__, __LINE__, antiflicker);
    //g_message("[%s] [%d] antiflicker_motion: %d\n",__func__, __LINE__, antiflicker_motion);
    //g_message("[%s] [%d] antiflicker_auto_off: %d\n",__func__, __LINE__, antiflicker_auto_off);
    //g_message("[%s] [%d] antiflicker_motion_off: %d\n",__func__, __LINE__, antiflicker_motion_off);

    //g_message("[%s] [%d] etime: %d\n",__func__, __LINE__, webra_param_uint("etime"));
    //g_message("[%s] [%d] gain: %d\n",__func__, __LINE__, webra_param_uint("gain"));

    //lock
    nf_sysdb_lock(NF_SYSDB_CATE_CAM);
    if(!SetDbUint("cam.C%d.exposure_mode", channel, mode)) error = 1;
    if(!SetDbUint("cam.C%d.antiflicker", channel, antiflicker)) error = 1;
    if(!SetDbUint("cam.C%d.max_shutter", channel, max_shutter)) error = 1;
    if(!SetDbUint("cam.C%d.wdr_mode", channel, wdr)) error = 1;
    if(!SetDbUint("cam.C%d.iris_control", channel, dc_iris)) error = 1;
    if(!SetDbUint("cam.C%d.base_shutter", channel, webra_param_uint("base_shutter"))) error = 1;

    //g_message("[%s] [%d]\n",__func__, __LINE__);
    g_message("*************************\n[%s] [%d]\n*************************\n",__func__, __LINE__);

    g_message("%s %d [brightness:%d] [ch:%d]", __func__, __LINE__, webra_param_uint("brightness"), channel);
    g_message("%s %d [contrast:%d] [ch:%d]", __func__, __LINE__, webra_param_uint("contrast"), channel);
    g_message("%s %d [color:%d] [ch:%d]", __func__, __LINE__, webra_param_uint("color"), channel);
    g_message("%s %d [tint:%d] [ch:%d]", __func__, __LINE__, webra_param_uint("tint"), channel);
    g_message("%s %d [focus_default_speed:%d] [ch:%d]", __func__, __LINE__, webra_param_uint("focus_default_speed"), channel);
    g_message("%s %d [focus_near_limit:%d] [ch:%d]", __func__, __LINE__, webra_param_uint("focus_near_limit"), channel);
    g_message("%s %d [focus_far_limit:%d] [ch:%d]", __func__, __LINE__, webra_param_uint("focus_far_limit"), channel);
    g_message("%s %d [focus_abposition:%d] [ch:%d]", __func__, __LINE__, webra_param_uint("focus_abposition"), channel);
    g_message("%s %d [dnn_start_hour:%d] [ch:%d]", __func__, __LINE__, webra_param_uint("dnn_start_hour"), channel);
    g_message("%s %d [dnn_start_min:%d] [ch:%d]", __func__, __LINE__, webra_param_uint("dnn_start_min"), channel);
    g_message("%s %d [wb_cbgain:%d] [ch:%d]", __func__, __LINE__, webra_param_uint("wb_cbgain"), channel);
    g_message("%s %d [defog:%d] [ch:%d]", __func__, __LINE__, webra_param_uint("defog"), channel);

    if(!SetDbUint("cam.C%d.bright", channel, webra_param_uint("brightness"))) error = 1;
    if(!SetDbUint("cam.C%d.contrast", channel, webra_param_uint("contrast"))) error = 1;
    if(!SetDbUint("cam.C%d.sharpness", channel, webra_param_uint("sharpness"))) error = 1;
    if(!SetDbUint("cam.C%d.color", channel, webra_param_uint("color"))) error = 1;
    if(!SetDbUint("cam.C%d.tint", channel, webra_param_uint("tint"))) error = 1;
    if(!SetDbInt("cam.C%d.focus_default_speed", channel, webra_param_uint("defaultspeed"))) error = 1;
    if(!SetDbInt("cam.C%d.focus_near_limit", channel, webra_param_uint("nearlimit"))) error = 1;
    if(!SetDbInt("cam.C%d.focus_far_limit", channel, webra_param_uint("farlimit"))) error = 1;
    if(!SetDbInt("cam.C%d.focus_abposition", channel, webra_param_uint("abposition"))) error = 1;
    if(!SetDbInt("cam.C%d.focus_abspeed", channel, webra_param_uint("abspeed"))) error = 1;
    if(!SetDbInt("cam.C%d.focus_redistance", channel, webra_param_uint("redistance"))) error = 1;
    if(!SetDbInt("cam.C%d.focus_respeed", channel, webra_param_uint("respeed"))) error = 1;
    if(!SetDbInt("cam.C%d.wb_crgain", channel, webra_param_int("crgain"))) error = 1;
    if(!SetDbInt("cam.C%d.wb_cbgain", channel, webra_param_int("cbgain"))) error = 1;
    if(!SetDbInt("cam.C%d.wdr_level", channel, webra_param_uint("wdrlevel"))) error = 1;
    if(!SetDbUint("cam.C%d.dnn_dton", channel, webra_param_uint("dnn_sense_dton"))) error = 1;
    if(!SetDbUint("cam.C%d.dnn_ntod", channel, webra_param_uint("dnn_sense_ntod"))) error = 1;
    if(!SetDbInt("cam.C%d.blc_level", channel, webra_param_uint("blclevel"))) error = 1;
    if(!SetDbInt("cam.C%d.min_etime", channel, webra_param_int("minetime"))) error = 1;
    if(!SetDbInt("cam.C%d.max_etime", channel, webra_param_int("maxetime"))) error = 1;
    if(!SetDbInt("cam.C%d.etime", channel, webra_param_int("etime"))) error = 1;
    if(!SetDbInt("cam.C%d.min_gain", channel, webra_param_int("mingain"))) error = 1;
    if(!SetDbInt("cam.C%d.max_gain", channel, webra_param_int("maxgain"))) error = 1;
    if(!SetDbInt("cam.C%d.gain", channel, webra_param_int("gain"))) error = 1;
    if(!SetDbInt("cam.C%d.min_iris", channel, webra_param_uint("miniris"))) error = 1;
    if(!SetDbInt("cam.C%d.max_iris", channel, webra_param_uint("maxiris"))) error = 1;
    if(!SetDbInt("cam.C%d.iris", channel, webra_param_uint("iris"))) error = 1;
    if(!SetDbUint("cam.C%d.max_agc", channel, webra_param_uint("maxagc"))) error = 1;

    if(!SetDbBool("cam.C%d.focus_dnn_comp", channel, webra_param_int("dnn_comp_mode"))) error = 1;
    if(!SetDbBool("cam.C%d.focus_tem_comp", channel, webra_param_int("tem_comp_mode"))) error = 1;

    if(!SetDbUint("cam.C%d.dnn_start_hour", channel, webra_param_uint("dnn_start_hour"))) error = 1;
    if(!SetDbUint("cam.C%d.dnn_start_min", channel, webra_param_uint("dnn_start_min"))) error = 1;
    if(!SetDbUint("cam.C%d.dnn_end_hour", channel, webra_param_uint("dnn_end_hour"))) error = 1;
    if(!SetDbUint("cam.C%d.dnn_end_min", channel, webra_param_uint("dnn_end_min"))) error = 1;

    if(!SetDbUint("cam.C%d.rotate", channel, webra_param_uint("mirror"))) error = 1;
    if(!SetDbUint("cam.C%d.focus_mode", channel, webra_param_uint("focus"))) error = 1;
    if(!SetDbUint("cam.C%d.wb_mode", channel, webra_param_uint("wb"))) error = 1;
    if(!SetDbUint("cam.C%d.mwb_mode", channel, webra_param_uint("mwb"))) error = 1;

    if(!SetDbUint("cam.C%d.dnr_control", channel, webra_param_uint("dnr"))) error = 1;
    if(!SetDbUint("cam.C%d.day_night_mode", channel, webra_param_uint("ircut"))) error = 1;
    if(!SetDbUint("cam.C%d.day_night_duration", channel, webra_param_uint("dnn_toggle"))) error = 1;
    if(!SetDbUint("cam.C%d.adaptive_ir", channel, webra_param_uint("adaptive_ir"))) error = 1;
    if(!SetDbUint("cam.C%d.defog", channel, webra_param_uint("defog"))) error = 1;
    if(!SetDbUint("cam.C%d.hlc", channel, webra_param_uint("hlc"))) error = 1;
    if(!SetDbUint("cam.C%d.blc_control", channel, webra_param_uint("blc"))) error = 1;
    if(!SetDbUint("cam.C%d.slow_shutter", channel, webra_param_uint("slowshutter"))) error = 1;

    if(!SetDbUint("cam.C%d.focus_limit", channel, webra_param_uint("focus_limit"))) error = 1;
    if(!SetDbUint("cam.C%d.stabilizer", channel, webra_param_uint("stabilizer"))) error = 1;
    if(!SetDbUint("cam.C%d.ir_correction", channel, webra_param_uint("ir_correction"))) error = 1;
    //webra_db_set_uint("cam.C%d.exposure_prioirty", webra_param_uint("priority"), channel);
    //g_message("[%s] [%d]\n",__func__, __LINE__);
    
    /* color vu */
     if(!SetDbUint("cam.C%d.illumination_level", channel, webra_param_uint("illumination_level"))) error = 1;
    if(!SetDbUint("cam.C%d.illumination_level_ctl", channel, webra_param_uint("illumination_ctrl"))) error = 1;
    
    
    nf_notify_fire_params("sysdb_change", NF_SYSDB_CATE_CAM, 0, 0, 0);
    nf_sysdb_unlock(NF_SYSDB_CATE_CAM);
    //g_message("[%s] [%d]\n",__func__, __LINE__);
    //unlock

    return WEBRA_HOST_RETURN_SUCCESS;
  } else {
    if(webra_host_api_setup_save_check() == NF_DVR_STATUS_SETUP){
      //webra_host_ret = WEBRA_HOST_RETURN_DVR_IN_SETUP;
      return WEBRA_HOST_RETURN_DVR_IN_SETUP;
    } else {
      //webra_host_ret = WEBRA_HOST_RETURN_DVR_IN_ARCH;
      return WEBRA_HOST_RETURN_DVR_IN_ARCH;
    }
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}
//SET COMPATIBILITY

//COPY TO SETTING
  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_copy_setting_info_func()
{
  NFIPCamModelInfo model;
  gchar curr_model[64], curr_swver[128];
  guint i = 0;
  guint channel = 0;

  memset(&curr_model, 0x00, sizeof(curr_model));
  memset(&curr_swver, 0x00, sizeof(curr_swver));

  channel = webra_param_uint("ch");

  g_message("%s %d channel: %d", __FUNCTION__, __LINE__, channel);

  if(channel < 0 || channel > WEBRA_MAX_CHANNEL)
  {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  if(nf_ipcam_get_model_info(channel, &model, NULL) == IPCAM_SETUP_RTN_DONE)
  {
    snprintf(curr_model, sizeof(curr_model), model.name);
    snprintf(curr_swver, sizeof(curr_swver), model.swver);

    g_message("%s %d curr_model: %s / %s", __FUNCTION__, __LINE__, curr_model, model.name);
    g_message("%s %d curr_swver: %s / %s", __FUNCTION__, __LINE__, curr_swver, model.swver);
  }
  else
  {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  for(i=0; i<WEBRA_MAX_CHANNEL; i++)
  {
    if(nf_ipcam_get_model_info(i, &model, NULL) == IPCAM_SETUP_RTN_DONE)
    {
      webra_return_string("%d/model", model.name, i);
      webra_return_string("%d/swver", model.swver, i);

      if((strcmp(curr_model, model.name) == 0) && (strcmp(curr_swver, model.swver) == 0))
      {
        webra_return_boolean("%d/enable", TRUE, i);

        g_message("%s %d curr_model: %s / %s [cmp: %d]", __FUNCTION__, __LINE__, curr_model, model.name, strcmp(curr_model, model.name));
        g_message("%s %d curr_swver: %s / %s [cmp: %d]", __FUNCTION__, __LINE__, curr_swver, model.swver, strcmp(curr_swver, model.swver));
      }
      else
      {
        webra_return_boolean("%d/enable", FALSE, i);
      }
    }
    else
    {
      webra_return_string("%d/model", "Not connected", i);
      webra_return_string("%d/swver", "", i);
      webra_return_boolean("%d/enable", FALSE, i);
    }
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}
//COPY TO SETTING

//POE ON OFF
  WEBRA_HOST_RETURN_CODE
webra_api_camera_poe_control_func()
{
  int scm_success;
  gint channel;
  gint port;
  gboolean is_on;
  int *is_fail;

  if(webra_host_api_setup_save_check() == NF_DVR_STATUS_LIVE){

    channel = webra_param_int("ch");
    is_on = webra_param_boolean("is_on");

    scm_success = scm_set_ipcam_poe_onoff(channel, is_on);

    if(scm_success == -1)
    {
      is_fail = 0;
    }
    else
    {
      is_fail = 1;
      webra_db_set_boolean("cam.C%d.poe_on_off", is_on, channel);
    }

    webra_return_uint("ch", channel);
    webra_return_boolean("is_on", is_on);
    webra_return_boolean("is_fail", is_fail);

    return WEBRA_HOST_RETURN_SUCCESS;
  } else {
    if(webra_host_api_setup_save_check() == NF_DVR_STATUS_SETUP) {
      return WEBRA_HOST_RETURN_DVR_IN_SETUP;
    } else {
      return WEBRA_HOST_RETURN_DVR_IN_ARCH;
    }
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}
//POE ON OFF

//GET CALIBRATION STATE
  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_cali_stat_func() {
  int result = nf_ipcam_update_dc_iris_cal_state();

  //RTN_ERROR = -1
  //RTN_NORMAL
  //RTN_RUNNING
  //RTN_END
  //RTN_TIMEOUT

  webra_return_int("result", result);
  return WEBRA_HOST_RETURN_SUCCESS;
}
//

//GET ROI
  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_roi_func() {
  //init
  int ch = 0;
  int result = 0;

  int mode = 0;
  int quality = 0;

  int index_area = 0;
  int corridor_view = 0,
      corridor_view_support = 0,
      tx = 0,
      ty = 0,
      bx = 0,
      by = 0,
      t_tx = 0,
      t_ty = 0,
      t_bx = 0,
      t_by = 0;

  NFIPCamROIAreaProfile info;
  memset(&info, 0x00, sizeof(NFIPCamROIAreaProfile));

  //get param
  ch = webra_param_uint("ch");

  //get corridor view
  corridor_view_support = nf_ipcam_get_is_supported_corridor(ch);
  if(corridor_view_support) {
    nf_ipcam_get_corridor_mode(ch, &corridor_view);
  }

  //nf api call
  result = nf_ipcam_get_roi_area_profile(ch, &info);

  //return db
  webra_return_uint("mode", webra_db_get_uint("cam.ROI.C%d.mode", ch));
  webra_return_int("quality", webra_db_get_int("cam.ROI.C%d.quality", ch));

  for(index_area = 0; index_area < info.area_num; index_area++) {
    t_tx = webra_db_get_int("cam.ROI.C%d.area.A%d.tx", ch, index_area);
    t_ty = webra_db_get_int("cam.ROI.C%d.area.A%d.ty", ch, index_area);
    t_bx = webra_db_get_int("cam.ROI.C%d.area.A%d.bx", ch, index_area);
    t_by = webra_db_get_int("cam.ROI.C%d.area.A%d.by", ch, index_area);

    if(corridor_view == 0 
      || (t_tx == 0 && t_ty == 0 && t_bx == 0 && t_by == 0) ) {
        tx = t_tx;
        ty = t_ty;
        bx = t_bx;
        by = t_by;
    }
    else if(corridor_view == 1) { // 90 degree OK
      tx = info.block_width - t_by;
      ty = t_tx;
      bx = info.block_width - t_ty;
      by = t_bx;
    }
    else if(corridor_view == 2) { // 270 degree
      tx = t_ty;
      ty = info.block_height - t_bx;
      bx = t_by;
      by = info.block_height - t_tx;
    }

    webra_return_int("area/%d/level", webra_db_get_int("cam.ROI.C%d.area.A%d.level", ch, index_area), index_area);
    webra_return_int("area/%d/tx", tx, index_area);
    webra_return_int("area/%d/ty", ty, index_area);
    webra_return_int("area/%d/bx", bx, index_area);
    webra_return_int("area/%d/by", by, index_area);
  }

  //return
  webra_return_uint("ch", info.ch);
  webra_return_uint("block_width", info.block_width);
  webra_return_uint("block_height", info.block_height);
  webra_return_uint("area_num", info.area_num);
  webra_return_uint("chipset", info.chipset);   //3516A/3516D/3516C
  webra_return_uint("isOption", info.isOption); //support mode/quality
  webra_return_uint("isSupport", info.isSupport);

  return WEBRA_HOST_RETURN_SUCCESS;
}

//SET ROI
  WEBRA_HOST_RETURN_CODE
webra_api_camera_set_roi_func() {
  //init
  int ch = webra_param_uint("ch");
  int result = 0;

  int mode = 0;
  int quality = 0;

  int index_area = 0;
  int corridor_view = 0,
      corridor_view_support = 0,
      tx = 0,
      ty = 0,
      bx = 0,
      by = 0,
      t_tx = 0,
      t_ty = 0,
      t_bx = 0,
      t_by = 0;

  NFIPCamROIAreaProfile info;
  memset(&info, 0x00, sizeof(NFIPCamROIAreaProfile));

  //get corridor view
  corridor_view_support = nf_ipcam_get_is_supported_corridor(ch);
  if(corridor_view_support) {
    nf_ipcam_get_corridor_mode(ch, &corridor_view);
  }

  //get param
  ch = webra_param_uint("ch");

  //nf api call
  result = nf_ipcam_get_roi_area_profile(ch, &info);

  //return db
  webra_db_set_uint("cam.ROI.C%d.mode", webra_param_uint("mode"), ch);
  webra_db_set_int("cam.ROI.C%d.quality", webra_param_int("quality"), ch);

  for(index_area = 0; index_area < info.area_num; index_area++) {
    t_tx = webra_param_int("area/%d/tx", index_area);
    t_ty = webra_param_int("area/%d/ty", index_area);
    t_bx = webra_param_int("area/%d/bx", index_area);
    t_by = webra_param_int("area/%d/by", index_area);

    if(corridor_view == 0 
      || (t_tx == 0 && t_ty == 0 && t_bx == 0 && t_by == 0) ) {
      tx = t_tx;
      ty = t_ty;
      bx = t_bx;
      by = t_by;
    }
    else if(corridor_view == 1) { // 90 degree
      tx = t_ty;
      ty = info.block_width - t_bx;
      bx = t_by;
      by = info.block_width - t_tx;
    }
    else if(corridor_view == 2) { // 270 degree
      tx = info.block_height - t_by;
      ty = t_tx;
      bx = info.block_height - t_ty;
      by = t_bx;
    }

    webra_db_set_int("cam.ROI.C%d.area.A%d.level", webra_param_int("area/%d/level", index_area), ch, index_area);
    webra_db_set_int("cam.ROI.C%d.area.A%d.tx", tx, ch, index_area);
    webra_db_set_int("cam.ROI.C%d.area.A%d.ty", ty, ch, index_area);
    webra_db_set_int("cam.ROI.C%d.area.A%d.bx", bx, ch, index_area);
    webra_db_set_int("cam.ROI.C%d.area.A%d.by", by, ch, index_area);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_corridor_view_func() {
  int ch = 0,
      corridor_view = 0,
      corridor_view_support = 0;

  for(ch = 0; ch < NUM_ACTIVE_CH; ch++) {
    corridor_view = 0;
    corridor_view_support = nf_ipcam_get_is_supported_corridor(ch);

    if(corridor_view_support) {
      nf_ipcam_get_corridor_mode(ch, &corridor_view);
    }

    webra_return_uint("%d/value", corridor_view, ch);
    webra_return_uint("%d/isSupported", corridor_view_support, ch);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}


void
_return_analysis_embedded_osd( guint ch , gboolean isSave){
  if(!isSave) {
    nf_ipcam_get_embedded_osd( ch );
  }

  webra_return_uint("embeddedOsd/displayMode",      webra_db_get_uint( "cam.dvabx.osd.R%d.display_mode", ch ) );
  webra_return_uint("embeddedOsd/objectColor",      webra_db_get_uint( "cam.dvabx.osd.R%d.object_color", ch ) );
  webra_return_uint("embeddedOsd/ruleColor",        webra_db_get_uint( "cam.dvabx.osd.R%d.rule_color", ch ) );
  webra_return_uint("embeddedOsd/eventColor",       webra_db_get_uint( "cam.dvabx.osd.R%d.event_color", ch ) );
  webra_return_uint("embeddedOsd/lineWidth",        webra_db_get_uint( "cam.dvabx.osd.R%d.line_width", ch ) );
  webra_return_uint("embeddedOsd/lineTransparency", webra_db_get_uint( "cam.dvabx.osd.R%d.line_transparency", ch ) );
  webra_return_string("embeddedOsd/objectType",     webra_db_get_string( "cam.dvabx.osd.R%d.object_type", ch ) );

}

void
_set_analysis_embedded_osd( guint ch ){
  
  webra_db_set_uint(  "cam.dvabx.osd.R%d.display_mode"     , webra_param_uint("embeddedOsd/displayMode")      , ch );
  webra_db_set_uint(  "cam.dvabx.osd.R%d.object_color"     , webra_param_uint("embeddedOsd/objectColor")      , ch );
  webra_db_set_uint(  "cam.dvabx.osd.R%d.rule_color"       , webra_param_uint("embeddedOsd/ruleColor")        , ch );
  webra_db_set_uint(  "cam.dvabx.osd.R%d.event_color"      , webra_param_uint("embeddedOsd/eventColor")       , ch );
  webra_db_set_uint(  "cam.dvabx.osd.R%d.line_width"       , webra_param_uint("embeddedOsd/lineWidth")        , ch );
  webra_db_set_uint(  "cam.dvabx.osd.R%d.line_transparency", webra_param_uint("embeddedOsd/lineTransparency") , ch );
  webra_db_set_string("cam.dvabx.osd.R%d.object_type"      , webra_param_string("embeddedOsd/objectType")     , ch );

}