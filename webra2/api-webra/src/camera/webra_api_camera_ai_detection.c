#include "webra_host.h"
#include "webra_host_api.h"
#include "scm.h"

#define SESSIONID "ISESSIONID"

GList* _list_dlva_setup_opened_session = NULL;

  void
_strip_square_brackets(gchar* param_in, gchar* dest, int dest_size) {
  if(param_in == NULL) {return FALSE;};

  gchar string_before[256] = {0,};
  gchar string_after[256] = {0,};
  gint index_string_before = 0;
  gint index_string_after = 0;
  gint lang_param_in = 0;

  memset(string_before, 0x00, sizeof(string_before));
  memset(string_after, 0x00, sizeof(string_after));

  snprintf(string_before, sizeof(string_before), "%s", param_in);
  snprintf(string_after, sizeof(string_after), "");
  lang_param_in = strnlen(string_before, sizeof(string_before));

  for(index_string_before=0; (index_string_before<lang_param_in); index_string_before++) {
    if(string_before[index_string_before] == '[' || string_before[index_string_before] == ']') {
      continue;
    } else {
      string_after[index_string_after++] = string_before[index_string_before];
    }
  }

  snprintf( dest, dest_size, "%s", string_after);
}

  WEBRA_HOST_RETURN_CODE 
webra_api_camera_get_dlva_func() {
  guint ch = 0;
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

  gboolean tmp_value = FALSE;
  gboolean idz_vehicle_motorbike_value = FALSE;
  gboolean idz_vehicle_bicycle_value = FALSE;
  gboolean idz_animal_bird_value = FALSE;
  gboolean idz_animal_cat_value = FALSE;
  gboolean idz_animal_dog_value = FALSE;
  gboolean idz_animal_cow_value = FALSE;
  gboolean idz_animal_horse_value = FALSE;
  gboolean ipz_motorbike_value = FALSE;
  gboolean ipz_bicycle_value = FALSE;

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    memset(idz_human_list, 0x00, sizeof(idz_human_list));
    memset(idz_vehicle_list, 0x00, sizeof(idz_vehicle_list));
    memset(idz_animal_list, 0x00, sizeof(idz_animal_list));
    memset(ipz_list, 0x00, sizeof(ipz_list));

    memset(striped_idz_human_list, 0x00, sizeof(striped_idz_human_list));
    memset(striped_idz_vehicle_list, 0x00, sizeof(striped_idz_vehicle_list));
    memset(striped_idz_animal_list, 0x00, sizeof(striped_idz_animal_list));
    memset(striped_ipz_list, 0x00, sizeof(striped_ipz_list));

    memset(uxstring_idz_human_list, 0x00, sizeof(uxstring_idz_human_list));
    memset(uxstring_idz_vehicle_list, 0x00, sizeof(uxstring_idz_vehicle_list));
    memset(uxstring_idz_animal_list, 0x00, sizeof(uxstring_idz_animal_list));
    memset(uxstring_ipz_list, 0x00, sizeof(uxstring_ipz_list));

    snprintf(idz_human_list, sizeof(idz_human_list), "%s", webra_db_get_string("cam.dva.D%d.idz.human.item_list", ch));
    snprintf(idz_vehicle_list, sizeof(idz_vehicle_list), "%s", webra_db_get_string("cam.dva.D%d.idz.vehicle.item_list", ch));
    snprintf(idz_animal_list, sizeof(idz_animal_list), "%s", webra_db_get_string("cam.dva.D%d.idz.animal.item_list", ch));
    snprintf(ipz_list, sizeof(ipz_list), "%s", webra_db_get_string("cam.dva.D%d.ipz.item_list", ch));
    idz_human_item_cnt = dvatext_translate_to_uxstring_db(idz_human_list, uxstring_idz_human_list, sizeof(uxstring_idz_human_list));
    idz_vehicle_item_cnt = dvatext_translate_to_uxstring_db(idz_vehicle_list, uxstring_idz_vehicle_list, sizeof(uxstring_idz_vehicle_list));
    idz_animal_item_cnt = dvatext_translate_to_uxstring_db(idz_animal_list, uxstring_idz_animal_list, sizeof(uxstring_idz_animal_list));
    ipz_item_cnt = dvatext_translate_to_uxstring_db(ipz_list, uxstring_ipz_list, sizeof(uxstring_ipz_list));

    webra_return_uint("%d/idz/human/item_cnt", idz_human_item_cnt, ch);
    webra_return_uint("%d/idz/vehicle/item_cnt", idz_vehicle_item_cnt, ch);
    webra_return_uint("%d/idz/animal/item_cnt", idz_animal_item_cnt, ch);
    webra_return_uint("%d/ipz/item_cnt", ipz_item_cnt, ch);
    
    _strip_square_brackets(uxstring_idz_human_list, striped_idz_human_list, sizeof(striped_idz_human_list));
    _strip_square_brackets(uxstring_idz_vehicle_list, striped_idz_vehicle_list, sizeof(striped_idz_vehicle_list));
    _strip_square_brackets(uxstring_idz_animal_list, striped_idz_animal_list, sizeof(striped_idz_animal_list));
    _strip_square_brackets(uxstring_ipz_list, striped_ipz_list, sizeof(striped_ipz_list));

    splited_idz_human_list  = g_strsplit(striped_idz_human_list, ",", idz_human_item_cnt);
    splited_idz_vehicle_list = g_strsplit(striped_idz_vehicle_list, ",", idz_vehicle_item_cnt);
    splited_idz_animal_list = g_strsplit(striped_idz_animal_list, ",", idz_animal_item_cnt);
    splited_ipz_list = g_strsplit(striped_ipz_list, ",", ipz_item_cnt);

    for(index_for_loop=0; strlen(striped_idz_human_list) != 0 && index_for_loop<idz_human_item_cnt; index_for_loop++) {
      splited_tmp_item = g_strsplit(splited_idz_human_list[index_for_loop], ":", 2);
      tmp_value = atoi(splited_tmp_item[1]);
      webra_return_uint("%d/idz/human/item_list/%s", tmp_value, ch,splited_tmp_item[0]);
      g_strfreev(splited_tmp_item);
      splited_tmp_item = NULL;
    }
    
    for(index_for_loop=0; strlen(striped_idz_vehicle_list) != 0 && index_for_loop<idz_vehicle_item_cnt; index_for_loop++) {
      splited_tmp_item = g_strsplit(splited_idz_vehicle_list[index_for_loop], ":", 2);
      tmp_value = atoi(splited_tmp_item[1]);
      webra_return_uint("%d/idz/vehicle/item_list/%s", tmp_value, ch, splited_tmp_item[0]);
      g_strfreev(splited_tmp_item);
      splited_tmp_item = NULL;
    }
    
    for(index_for_loop=0; strlen(striped_idz_animal_list) != 0 && index_for_loop<idz_animal_item_cnt; index_for_loop++) {
      splited_tmp_item = g_strsplit(splited_idz_animal_list[index_for_loop], ":", 2);
      tmp_value = atoi(splited_tmp_item[1]);
      webra_return_uint("%d/idz/animal/item_list/%s", tmp_value, ch, splited_tmp_item[0]);
      g_strfreev(splited_tmp_item);
      splited_tmp_item = NULL;
    }
    
    for(index_for_loop=0; strlen(striped_ipz_list) != 0 && index_for_loop<ipz_item_cnt; index_for_loop++) {
      splited_tmp_item = g_strsplit(splited_ipz_list[index_for_loop], ":", 2);
      tmp_value = atoi(splited_tmp_item[1]);
      webra_return_uint("%d/ipz/item_list/%s", tmp_value, ch, splited_tmp_item[0]);
      g_strfreev(splited_tmp_item);
      splited_tmp_item = NULL;
    }

    g_strfreev(splited_idz_human_list);
    g_strfreev(splited_idz_vehicle_list);
    g_strfreev(splited_idz_animal_list);
    g_strfreev(splited_ipz_list);

    webra_return_boolean("%d/act", webra_db_get_boolean("cam.dva.D%d.act", ch), ch);
    webra_return_uint("%d/ignore_interval", webra_db_get_uint("cam.dva.D%d.ignore_interval", ch), ch);
    webra_return_boolean("%d/idz/act", webra_db_get_boolean("cam.dva.D%d.idz.act", ch), ch);
    webra_return_string("%d/idz/human/desc", webra_db_get_string("cam.dva.D%d.idz.human.desc", ch), ch);
    webra_return_string("%d/idz/vehicle/desc", webra_db_get_string("cam.dva.D%d.idz.vehicle.desc", ch), ch);
    webra_return_string("%d/idz/animal/desc", webra_db_get_string("cam.dva.D%d.idz.animal.desc", ch), ch);
    webra_return_boolean("%d/ipz/act", webra_db_get_boolean("cam.dva.D%d.ipz.act", ch), ch);
    webra_return_string("%d/ipz/desc", webra_db_get_string("cam.dva.D%d.ipz.desc", ch), ch);
    webra_return_uint("%d/ipz/dwell", webra_db_get_uint("cam.dva.D%d.ipz.dwell", ch), ch);

    // counter
    webra_return_boolean("%d/idz/counter/active", webra_db_get_boolean("cam.dva.D%d.idz.counter.active", ch), ch);
    webra_return_uint("%d/idz/counter/d_color", webra_db_get_uint("cam.dva.D%d.idz.counter.d_color", ch), ch);
    webra_return_boolean("%d/idz/counter/noti", webra_db_get_boolean("cam.dva.D%d.idz.counter.noti", ch), ch);
    webra_return_uint("%d/idz/counter/e_value", webra_db_get_uint("cam.dva.D%d.idz.counter.e_value", ch), ch);
    webra_return_boolean("%d/idz/counter/reset", webra_db_get_boolean("cam.dva.D%d.idz.counter.reset", ch), ch);

    // static object filter
    webra_return_boolean("%d/idz/en_static_filter", webra_db_get_boolean("cam.dva.D%d.idz.en_static_filter", ch), ch);
    webra_return_uint("%d/idz/static_filter_sense", webra_db_get_uint("cam.dva.D%d.idz.static_filter_sense", ch), ch);

    // threshold
    webra_return_uint("%d/idz/c_threshold", webra_db_get_uint("cam.dva.D%d.idz.c_threshold", ch), ch);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}
  WEBRA_HOST_RETURN_CODE 
webra_api_camera_set_dlva_func() {
  guint ch = 0;
  gchar tmp_string[512] = {0, };
  gchar tmp_engstring[512] = {0, };

  guint tmp_value = 0;

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    tmp_value = 0;

    webra_db_set_boolean("cam.dva.D%d.act", webra_param_boolean("%d/act", ch), ch);
    webra_db_set_uint("cam.dva.D%d.ignore_interval", webra_param_uint("%d/ignore_interval", ch), ch);
    webra_db_set_boolean("cam.dva.D%d.idz.act", webra_param_boolean("%d/idz/act", ch), ch);
    
    // set idz human item list
    memset(tmp_string, 0x00, sizeof(tmp_string));
    memset(tmp_engstring, 0x00, sizeof(tmp_engstring));
    snprintf(tmp_string, sizeof(tmp_string), "[person:%d]", webra_param_uint("%d/idz/human/item_list/person", ch));
    webra_db_set_string("cam.dva.D%d.idz.human.item_list", tmp_string, ch);

    // set idz vehicle item list
    memset(tmp_string, 0x00, sizeof(tmp_string));
    memset(tmp_engstring, 0x00, sizeof(tmp_engstring));
    snprintf(tmp_string, sizeof(tmp_string), "[bike:%d],[bus:%d],[car:%d]",
            webra_param_uint("%d/idz/vehicle/item_list/bike", ch),
            webra_param_uint("%d/idz/vehicle/item_list/bus", ch),
            webra_param_uint("%d/idz/vehicle/item_list/car", ch));

    // g_message("%s %d tmp_string[%d] %s", __FUNCTION__, __LINE__, ch, tmp_string);
    // g_message("%s %d tmp_string[%d] %s", __FUNCTION__, __LINE__, ch, tmp_string);
    // g_message("%s %d tmp_string[%d] %s", __FUNCTION__, __LINE__, ch, tmp_string);
    // g_message("%s %d tmp_string[%d] %s", __FUNCTION__, __LINE__, ch, tmp_string);
    // g_message("%s %d tmp_string[%d] %s", __FUNCTION__, __LINE__, ch, tmp_string);

    dvatext_translate_to_engstring_db(tmp_string, tmp_engstring, sizeof(tmp_engstring));

    // g_message("%s %d tmp_engstring[%d] %s", __FUNCTION__, __LINE__, ch, tmp_engstring);
    // g_message("%s %d tmp_engstring[%d] %s", __FUNCTION__, __LINE__, ch, tmp_engstring);
    // g_message("%s %d tmp_engstring[%d] %s", __FUNCTION__, __LINE__, ch, tmp_engstring);
    // g_message("%s %d tmp_engstring[%d] %s", __FUNCTION__, __LINE__, ch, tmp_engstring);
    // g_message("%s %d tmp_engstring[%d] %s", __FUNCTION__, __LINE__, ch, tmp_engstring);

    webra_db_set_string("cam.dva.D%d.idz.vehicle.item_list", tmp_engstring, ch);

    // set idz animal item list
    memset(tmp_string, 0x00, sizeof(tmp_string));
    memset(tmp_engstring, 0x00, sizeof(tmp_engstring));
    snprintf(tmp_string, sizeof(tmp_string), "[animal:%d]", webra_param_uint("%d/idz/animal/item_list/animal", ch));
    dvatext_translate_to_engstring_db(tmp_string, tmp_engstring, sizeof(tmp_engstring));
    webra_db_set_string("cam.dva.D%d.idz.animal.item_list", tmp_engstring, ch);

    webra_db_set_boolean("cam.dva.D%d.ipz.act", webra_param_boolean("%d/ipz/act", ch), ch);
    webra_db_set_uint("cam.dva.D%d.ipz.dwell", webra_param_uint("%d/ipz/dwell", ch), ch);

    // set ipz item list
    memset(tmp_string, 0x00, sizeof(tmp_string));
    memset(tmp_engstring, 0x00, sizeof(tmp_engstring));
    snprintf(tmp_string, sizeof(tmp_string), "[bike:%d],[bus:%d],[car:%d]",
            webra_param_uint("%d/ipz/item_list/bike", ch),
            webra_param_uint("%d/ipz/item_list/bus", ch),
            webra_param_uint("%d/ipz/item_list/car", ch));
    dvatext_translate_to_engstring_db(tmp_string, tmp_engstring, sizeof(tmp_engstring));
    webra_db_set_string("cam.dva.D%d.ipz.item_list", tmp_engstring, ch);

    // counter
    webra_db_set_boolean("cam.dva.D%d.idz.counter.active", webra_param_boolean("%d/idz/counter/active", ch), ch);
    webra_db_set_uint("cam.dva.D%d.idz.counter.d_color", webra_param_uint("%d/idz/counter/d_color", ch), ch);
    webra_db_set_boolean("cam.dva.D%d.idz.counter.noti", webra_param_boolean("%d/idz/counter/noti", ch), ch);
    webra_db_set_uint("cam.dva.D%d.idz.counter.e_value", webra_param_uint("%d/idz/counter/e_value", ch), ch);
    webra_db_set_boolean("cam.dva.D%d.idz.counter.reset", webra_param_boolean("%d/idz/counter/reset", ch), ch);

    // static object filter
    webra_db_set_boolean("cam.dva.D%d.idz.en_static_filter", webra_param_boolean("%d/idz/en_static_filter", ch), ch);
    webra_db_set_uint("cam.dva.D%d.idz.static_filter_sense", webra_param_uint("%d/idz/static_filter_sense",ch), ch);

    // threshold
    webra_db_set_uint("cam.dva.D%d.idz.c_threshold", webra_param_uint("%d/idz/c_threshold", ch), ch);  
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_close_dlva_setup_func() {
  guint channel = 0;
  gboolean activate = FALSE;
  guint index = 0;
  guint dlva_activated_channel_bitmask = 0;
  GTimeVal timestamp;
  gint dlva_ch_stored_in_sess = -1;

  NfSessionManager* manager = nf_session_manager_getInstance();
  NfSession* sess ;
  gchar *sessid = webra_host_cookie_get(SESSIONID);
  sess = nf_session_manager_findSession(manager, sessid);

  memset(&timestamp, 0x00, sizeof(GTimeVal));
  g_get_current_time(&timestamp);

  dlva_ch_stored_in_sess = webra_host_session_get_stored_int_value(sessid, CATE_STORED_DLVA_CH);
  
  for(index=0; index<WEBRA_FEATURE_CH; index++) {
    if(webra_db_get_boolean("cam.dva.D%d.act", index) == TRUE) {
      dlva_activated_channel_bitmask |= (1<<index);
    }
  }

  channel = webra_param_uint("channel");
  activate = webra_param_boolean("activate");


  g_message("%s %d close is called! [ch:%d] [activate:%d]", __FUNCTION__, __LINE__, channel, activate);
  scm_dlva_detector_setup_close_channel(channel);
  if (dlva_ch_stored_in_sess >= 0) {
    if(dlva_ch_stored_in_sess == channel) {
      g_message("%s %d stored_in_sess[%d] same with channel[%d]", __FUNCTION__, __LINE__, dlva_ch_stored_in_sess, channel);
      webra_host_session_update_stored_int_value(nf_session_get_uniqid(sess), CATE_STORED_DLVA_CH, -1);
    } else {
      g_message("%s %d stored_in_sess[%d] diff with channel[%d]", __FUNCTION__, __LINE__, dlva_ch_stored_in_sess, channel);
    }
  }

  scm_dlva_detector_live_start_chmask(dlva_activated_channel_bitmask);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_change_dlva_setup_func() {
  guint orig_channel = 0;
  guint targ_channel = 0;
  guint dlva_activated_channel_bitmask = 0;
  GTimeVal timestamp;
  unsigned long long index = 0;

  memset(&timestamp, 0x00, sizeof(GTimeVal));
  
  orig_channel = webra_param_uint("orig_channel");
  targ_channel = webra_param_uint("targ_channel");

  g_get_current_time(&timestamp);

  NfSessionManager* manager = nf_session_manager_getInstance();
  NfSession* sess ;
  gchar *sessid = webra_host_cookie_get(SESSIONID);
  sess = nf_session_manager_findSession(manager, sessid);

  for(index=0; index<WEBRA_FEATURE_CH; index++) {
    if(webra_db_get_boolean("cam.dva.D%d.act", index) == TRUE) {
      dlva_activated_channel_bitmask |= (1ULL<<index);
    }
  }


  g_message("%s %d close is called! target:%d", __FUNCTION__, __LINE__, orig_channel);
  scm_dlva_detector_setup_close_channel(orig_channel);
  g_message("%s %d open is called! target:%d", __FUNCTION__, __LINE__, targ_channel);
  scm_dlva_detector_setup_open_channel(targ_channel);

  webra_host_session_update_stored_int_value(nf_session_get_uniqid(sess), CATE_STORED_DLVA_CH, targ_channel);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_open_dlva_setup_func() {
  guint targ_channel = 0;
  guint dlva_activated_channel_bitmask = 0;
  GTimeVal timestamp;
  gint dlva_ch_stored_in_sess = -1;
  unsigned long long index = 0;

  memset(&timestamp, 0x00, sizeof(GTimeVal));
  
  targ_channel = webra_param_uint("targ_channel");

  g_get_current_time(&timestamp);

  NfSessionManager* manager = nf_session_manager_getInstance();
  NfSession* sess ;
  gchar *sessid = webra_host_cookie_get(SESSIONID);
  sess = nf_session_manager_findSession(manager, sessid);

  for(index=0; index<WEBRA_FEATURE_CH; index++) {
    if(webra_db_get_boolean("cam.dva.D%d.act", index) == TRUE) {
      dlva_activated_channel_bitmask |= (1ULL<<index);
    }
  }


  dlva_ch_stored_in_sess = webra_host_session_get_stored_int_value(sessid, CATE_STORED_DLVA_CH);
  if(dlva_ch_stored_in_sess < 0) {
    g_message("%s %d open is called! target:%d", __FUNCTION__, __LINE__, targ_channel);
    scm_dlva_detector_setup_open_channel(targ_channel);
    webra_host_session_update_stored_int_value(nf_session_get_uniqid(sess), CATE_STORED_DLVA_CH, targ_channel);
  }

  webra_return_int("dlva_ch_stored_in_sess", dlva_ch_stored_in_sess);

  return WEBRA_HOST_RETURN_SUCCESS;
}