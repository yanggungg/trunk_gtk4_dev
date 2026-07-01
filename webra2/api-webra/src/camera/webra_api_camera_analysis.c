#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_api_dlva.h"
#include "iva_cntr.h"
#include "iux_afx.h"
#include "nf_network.h"
#include "nf_util_netif.h"
#include "webra_host_string.h"
#include "scm.h"
#include <netinet/in.h>
#include "nf_ipcam_sql_utils.h"
#include "nf_ipcam_defs.h"

//DLVA DETECTION TYPE
#define DLVA_INTRUSION_DETECTION 0
#define DLVA_ILLEGAL_PARKING 1

//ANALYSIS TYPE
#define ANALYSIS_NONE 0
#define ANALYSIS_AI_BOX 1
#define ANALYSIS_AI_CAMERA 2
#define ANALYSIS_BUILT_IN 3
#define ANALYSIS_CLASSIC_VA 4

#define LPR_PAGE_SIZE 18
#define FR_PAGE_SIZE 30

#define PARAM_UINT_NOT_FOUND 0xFFFFFFFF
#define PARAM_STRING_NOT_FOUND NULL

gboolean
validate_count_value(gint param_channel, gchar* param_string);
int
_get_valid_channel( int param_channel );

void
_void(){}

guint _get_aibox_ip_by_ch( guint ch ){
  return webra_db_get_uint("cam.ai_box.A%d.addr", ch);
}

gboolean _is_aibox_info_changed( guint ch, char *mac ){
  return !( strcmp( webra_db_get_string("cam.ai_box.A%d.mac", ch), mac ) == 0 );
}

void 
_ip_value_uint_to_str(guint ip, gchar* str_ipaddr){
  struct sockaddr_in tmp_aibox_addr;
  memset(&tmp_aibox_addr, 0x00, sizeof(tmp_aibox_addr));

  tmp_aibox_addr.sin_addr.s_addr=(unsigned long)ip;
  tmp_aibox_addr.sin_addr.s_addr=htonl(tmp_aibox_addr.sin_addr.s_addr);
  snprintf(str_ipaddr, 16, inet_ntoa(tmp_aibox_addr.sin_addr));
}

guint 
_ip_value_str_to_uint(gchar* str_ipaddr){
  guint uint_ipaddr = 0;
  struct sockaddr_in tmp_aibox_addr;
  memset(&tmp_aibox_addr, 0x00, sizeof(tmp_aibox_addr));

  inet_aton(str_ipaddr, &(tmp_aibox_addr.sin_addr));
  uint_ipaddr=(guint)ntohl(tmp_aibox_addr.sin_addr.s_addr);

  return uint_ipaddr;
}

  guint
_get_analysis_type(guint param_channel) {
  if(param_channel < 0) {param_channel = 0;}
  if(param_channel > WEBRA_FEATURE_CH) {param_channel = (WEBRA_FEATURE_CH-1);}

  gboolean dlva_act=FALSE, classicva_act=FALSE, fisheye_act=FALSE, ai_act=FALSE;
  gboolean dlva_idz_act=FALSE, dlva_ipz_act=FALSE; //for dlva detection type
  gboolean ai_box_act=FALSE, ai_camera_act=FALSE; //for ai 

  //get each act value from DB
  dlva_act=webra_db_get_boolean("cam.dva.D%d.act", param_channel); //get dlva activate
  classicva_act=webra_db_get_boolean("cam.vca.cfg.R%d.act", param_channel); //get dmva activate
  ai_act=webra_db_get_boolean("cam.dvabx.cfg.R%d.act", param_channel); //get ai activate
  ai_box_act=webra_db_get_boolean("cam.dvabx.cfg.R%d.devbox", param_channel); //get aibox activate
  ai_camera_act=webra_db_get_boolean("cam.dvabx.cfg.R%d.devcam", param_channel); //get aicamera activate

  if(ai_act == TRUE) {
    if(ai_box_act == TRUE) {
      return ANALYSIS_AI_BOX;
    } else {
      return ANALYSIS_AI_CAMERA;
    }
  } else if(dlva_act == TRUE) {
    return ANALYSIS_BUILT_IN;
  } else if(classicva_act == TRUE) {
    return ANALYSIS_CLASSIC_VA;
  } else {
    return ANALYSIS_NONE;
  }

  return ANALYSIS_NONE;
}
  guint 
_is_aicam(guint param_channel){
  return ( _get_analysis_type(param_channel) == ANALYSIS_AI_CAMERA ) && nf_api_is_ai_camera(param_channel);
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_change_nvr_activation_func() {
  unsigned long long mask_ch = 0;
  guint ch = 0;

  ch = webra_param_uint("ch");

  webra_db_set_boolean("cam.dvabx.cfg.R%d.en_engine",webra_param_uint("act"), ch);
  mask_ch = 1ULL << ch;
  nf_notify_fire_params("sysdb_change", NF_SYSDB_CATE_CAM, mask_ch, SYSDB_SUB_CATE_CAM_AI, 0);
  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_type_func() {
  int index=0; //for loop

  for(index=0; index<WEBRA_FEATURE_CH; index++) {
    webra_return_int("%d", _get_analysis_type(index), index);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_search_aibox_list_func(){
  gint ret = TRUE;
  gint index = 0, index_algorithm=0, index_ch=0;
  gchar tmp_mac[128];
  gchar tmp_ip[20];
  unsigned int list_size = 0;
  aibox_search_list *list = NULL;
  aibox_connection_info tmp_aibox_info;
  ai_connection_info *ptr_connection_info;
  ai_connection_info tmp_connection_info[WEBRA_FEATURE_CH];
  struct sockaddr_in addr;

  memset(&tmp_aibox_info, 0x00, sizeof(tmp_aibox_info));
  memset(tmp_mac, 0x00, sizeof(tmp_mac));
  memset(tmp_connection_info, 0x00, sizeof(tmp_connection_info));

  list = nf_api_aibox_search_list(10); //searching aibox
  list_size = nf_api_aibox_list_get_size(list); //get searched aibox list
  ptr_connection_info = nf_api_get_ai_connection_info(list); //get connection information
  if(ptr_connection_info != NULL) {
    memcpy(tmp_connection_info, ptr_connection_info, sizeof(ai_connection_info)*WEBRA_FEATURE_CH);
  }

  if (list_size > 10) {list_size=10;}

  for(index=0; index<list_size; index++) {
    memset(&tmp_aibox_info, 0x00, sizeof(tmp_aibox_info));
    memset(tmp_mac, 0x00, sizeof(tmp_mac));
    memset(tmp_ip, 0x00, sizeof(tmp_ip));
    memset(&addr, 0x00, sizeof(addr));

    memcpy(&tmp_aibox_info, nf_api_aibox_list_get_data(list, index), sizeof(tmp_aibox_info));

    g_sprintf(tmp_mac, "%02x:%02x:%02x:%02x:%02x:%02x", 
                        tmp_aibox_info.mac[0], tmp_aibox_info.mac[1], tmp_aibox_info.mac[2], tmp_aibox_info.mac[3],
                        tmp_aibox_info.mac[4], tmp_aibox_info.mac[5], tmp_aibox_info.mac[6], tmp_aibox_info.mac[7]);

    addr.sin_addr.s_addr = nf_api_aibox_connection_info_get_ip(&tmp_aibox_info);

    webra_return_uint("searched/%d/connection_ip", addr.sin_addr.s_addr, index);
    webra_return_string("searched/%d/mac", tmp_mac, index);
  }
  webra_return_int("searched/count", list_size);


  for(index_ch=0; index_ch<WEBRA_FEATURE_CH; index_ch++) {
    memset(tmp_mac, 0x00, sizeof(tmp_mac));
    memset(&addr, 0x00, sizeof(addr));

    g_sprintf(tmp_mac, "%02x:%02x:%02x:%02x:%02x:%02x", 
                        tmp_connection_info[index_ch].mac[0], tmp_connection_info[index_ch].mac[1], tmp_connection_info[index_ch].mac[2], tmp_connection_info[index_ch].mac[3],
                        tmp_connection_info[index_ch].mac[4], tmp_connection_info[index_ch].mac[5], tmp_connection_info[index_ch].mac[6], tmp_connection_info[index_ch].mac[7]);

    addr.sin_addr.s_addr = (unsigned long)tmp_connection_info[index_ch].aibox_ip;

    webra_return_uint("connection/%d/aibox_ip", addr.sin_addr.s_addr, index_ch);
    webra_return_string("connection/%d/mac", tmp_mac, index_ch);
    webra_return_string("connection/%d/algorithm", tmp_connection_info[index_ch].algorithm, index_ch);
  }

  if(list != NULL) {
    g_message("%s %d free!", __FUNCTION__, __LINE__);
    nf_api_aibox_list_free(list);
  }

  if(ptr_connection_info != NULL) {
    free(ptr_connection_info);
  }

  return ret;
}

#define AIBOX_INIT -1
#define AIBOX_DEAD 0
#define AIBOX_ALIVE 1

// result_aibox_alive MUST BE WEBRA_FEATURE_CH size ARRAY
  gboolean
_make_aibox_alive_table(gint* result_aibox_alive){
  if (result_aibox_alive == NULL) {return FALSE;}

  guint index_ch=0, index_addr=0;
  guint tmp_aibox_addr=0;
  gboolean tmp_aibox_alive=FALSE;
  
  gint arr_aibox_alive[WEBRA_FEATURE_CH];
  guint arr_aibox_addr[WEBRA_FEATURE_CH];

  memset(arr_aibox_alive, 0x00, sizeof(arr_aibox_alive));
  memset(arr_aibox_addr, 0x00, sizeof(arr_aibox_addr));

  for(index_ch=0; index_ch<WEBRA_FEATURE_CH; index_ch++) {
    arr_aibox_alive[index_ch] = AIBOX_INIT;
    arr_aibox_addr[index_ch] = webra_db_get_uint("cam.ai_box.A%d.addr", index_ch);
  }

  for(index_ch=0; index_ch<WEBRA_FEATURE_CH; index_ch++) {
    if ((arr_aibox_alive[index_ch] == AIBOX_INIT)) {
      if(arr_aibox_addr[index_ch] == 0) {
        arr_aibox_alive[index_ch] = AIBOX_DEAD;
      } else {
        tmp_aibox_alive = nf_api_aibox_server_state_is_alive(arr_aibox_addr[index_ch], 3);

        //set result to arr_aibox_alive[index_ch]
        if (tmp_aibox_alive == TRUE) {
          arr_aibox_alive[index_ch] = AIBOX_ALIVE;
        } else {
          arr_aibox_alive[index_ch] = AIBOX_DEAD;
        }


        //copy result to same address channel
        for(index_addr=0; index_addr<WEBRA_FEATURE_CH; index_addr++) {
          if((arr_aibox_addr[index_addr] != 0) && (arr_aibox_addr[index_addr] == arr_aibox_addr[index_ch])) {
            arr_aibox_alive[index_addr] = arr_aibox_alive[index_ch];
          }
        }

      }

    }

  }

  for(index_ch=0; index_ch<WEBRA_FEATURE_CH; index_ch++) {
    result_aibox_alive[index_ch] = arr_aibox_alive[index_ch];
  }

  return TRUE;
}

aibox_algorithm_name*
_set_aibox_algorithm( aibox_algorithm_name *result_algorithm, guint ch ){
  aibox_algorithm_name* tmp_algorithm_all_channel = NULL;
  guint addr = _get_aibox_ip_by_ch(ch);

  tmp_algorithm_all_channel = nf_api_get_algorithms_all_ch(addr); 

  snprintf(result_algorithm->value, sizeof(result_algorithm->value), "%s", tmp_algorithm_all_channel[ch].value);
  snprintf(result_algorithm->text, sizeof(result_algorithm->text), "%s", tmp_algorithm_all_channel[ch].text);
  snprintf(result_algorithm->algo_type, sizeof(result_algorithm->algo_type), "%s", tmp_algorithm_all_channel[ch].algo_type);

  return tmp_algorithm_all_channel;
}

void
_set_aicam_algorithm( aibox_algorithm_name *result_algorithm, guint ch ){
  ai_license_data* tmp_ai_cam_info = NULL;

  tmp_ai_cam_info = nf_api_selected_aicamera_algorithm_data(ch); 

  snprintf(result_algorithm->value, sizeof(result_algorithm->value), "%s", tmp_ai_cam_info->value);
  snprintf(result_algorithm->text, sizeof(result_algorithm->text), "%s", tmp_ai_cam_info->name);
  snprintf(result_algorithm->algo_type, sizeof(result_algorithm->algo_type), "%s", tmp_ai_cam_info->algo_type);
}


  gboolean
_make_aibox_selected_algorithm_table(aibox_algorithm_name* result_algorithm_table, int size_of_algorithm_table, gint *alive_table) {
  if (result_algorithm_table == NULL) {return FALSE;}

  gboolean arr_aibox_init[WEBRA_FEATURE_CH] = {0,}; //FOR INITIALIZE CHECK
  gint arr_aibox_addr[WEBRA_FEATURE_CH] = {0,},
       i, j;
  aibox_algorithm_name arr_algorithm_table[WEBRA_FEATURE_CH] = {0,};
  aibox_algorithm_name* tmp_algorithm_all_channel = NULL;
  
  ai_license_data *tmp_ai_cam_info  = NULL;

  gchar is_aicam = FALSE;

  memset(arr_aibox_addr, 0x00, sizeof(arr_aibox_addr));
  memset(arr_aibox_init, 0x00, sizeof(arr_aibox_init));
  memset(arr_algorithm_table, 0x00, sizeof(arr_algorithm_table));

  //get address from db
  for(i=0; i<WEBRA_FEATURE_CH; i++) {
    arr_aibox_init[i] = FALSE;
    arr_aibox_addr[i] = webra_db_get_uint("cam.ai_box.A%d.addr", i);
  }

  for(i=0; i<WEBRA_FEATURE_CH; i++) {
    arr_aibox_init[i] = TRUE;
    if (( arr_aibox_addr[i] != 0 && alive_table[i] == AIBOX_ALIVE ) ) {

      tmp_algorithm_all_channel = _set_aibox_algorithm( &arr_algorithm_table[i], i );
      
      for(j=0; j<WEBRA_FEATURE_CH; j++) {
        if((arr_aibox_addr[i] == arr_aibox_addr[j]) && (arr_aibox_init[j] == FALSE)) {
          arr_aibox_init[j] = TRUE;
          snprintf(arr_algorithm_table[j].value, sizeof(arr_algorithm_table[j].value), "%s", tmp_algorithm_all_channel[j].value);
          snprintf(arr_algorithm_table[j].text, sizeof(arr_algorithm_table[j].text), "%s", tmp_algorithm_all_channel[j].text);
          snprintf(arr_algorithm_table[j].algo_type, sizeof(arr_algorithm_table[j].algo_type), "%s", tmp_algorithm_all_channel[j].algo_type);
        }
      }
    }
    else if( _is_aicam( i ) ){
      _set_aicam_algorithm( &arr_algorithm_table[i], i );
    }
  }

  memcpy(result_algorithm_table, arr_algorithm_table, size_of_algorithm_table);

  return TRUE;
}


  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_aibox_func(){
  guint ch=0;
  guint aibox_addr=0;
  gchar aibox_host_addr[128]={0,};
  guint index_aibox_algorithm=0;
  guint count_aibox_algorithm=0;
  gchar nvr_owner[32];
  gchar aibox_mac[129];
  gchar str_aibox_addr[20];
  gchar aibox_algorithm[129];
  gchar *id, *pw;

  gint login_check = 0;
  gint arr_aibox_alive[WEBRA_FEATURE_CH];
  

  struct sockaddr_in tmp_aibox_addr;
  struct sockaddr_in tmp_aibox_host_addr;
  ai_capa_t *aibox_capa = NULL;
  GList *aibox_capa_iter = NULL;
  aibox_algorithm_name algorithm_table[WEBRA_FEATURE_CH];

  gint is_aicam = FALSE;

  memset(arr_aibox_alive, 0x00, sizeof(arr_aibox_alive));
  memset(algorithm_table, 0x00, sizeof(algorithm_table));
  memset(nvr_owner, 0x00, sizeof(nvr_owner));
  
  nf_api_get_nvr_owner(nvr_owner);
  webra_return_string("nvr_owner", nvr_owner);

  _make_aibox_alive_table(arr_aibox_alive);
  
  _make_aibox_selected_algorithm_table(algorithm_table, sizeof(algorithm_table), arr_aibox_alive);
  

  // for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
  //   g_message("%s %d aibox_ch[%d] is alive[%d]", __FUNCTION__, __LINE__, ch, arr_aibox_alive[ch]);
  // }

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    //init before fetch
    aibox_addr=0;

    memset(aibox_mac, 0x00, sizeof(aibox_mac));
    memset(str_aibox_addr, 0x00, sizeof(str_aibox_addr));
    memset(aibox_algorithm, 0x00, sizeof(aibox_algorithm));
    memset(aibox_host_addr, 0x00, sizeof(aibox_host_addr));
    

    aibox_addr=_get_aibox_ip_by_ch(ch);
    snprintf(aibox_mac, sizeof(aibox_mac), "%s", webra_db_get_string("cam.ai_box.A%d.mac", ch));
    is_aicam = _is_aicam(ch);

    webra_return_boolean("alive", arr_aibox_alive[ch]);

    if( ( (aibox_addr != 0) && (arr_aibox_alive[ch] == AIBOX_ALIVE) ) ||  is_aicam) {
      if( !is_aicam ){
        nf_api_get_aibox_url(ch, aibox_host_addr);
      }

      //get connected aibox information
      aibox_capa=NULL;
      aibox_capa=nf_api_get_capability(aibox_addr, ch);
      // nf_api_selected_aibox_algorithm(ch, aibox_addr, aibox_algorithm);

      webra_return_string("%d/algorithm", algorithm_table[ch].value, ch);
      webra_return_string("%d/algorithm_text", algorithm_table[ch].text, ch);
      webra_return_string("%d/algorithm_type", algorithm_table[ch].algo_type, ch);
      
      if(aibox_capa != NULL) {
        for(index_aibox_algorithm=0; index_aibox_algorithm<aibox_capa->algorithm_count; index_aibox_algorithm++) {
          webra_return_int("%d/support_algorithm/%d/disable", (aibox_capa->algorithm_list[index_aibox_algorithm].disabled), ch, index_aibox_algorithm);
          webra_return_string("%d/support_algorithm/%d/value", (aibox_capa->algorithm_list[index_aibox_algorithm].value), ch, index_aibox_algorithm);
          webra_return_string("%d/support_algorithm/%d/text", (aibox_capa->algorithm_list[index_aibox_algorithm].text), ch, index_aibox_algorithm);
          webra_return_string("%d/support_algorithm/%d/type", (aibox_capa->algorithm_list[index_aibox_algorithm].algo_type), ch, index_aibox_algorithm);
        }
        webra_return_uint("%d/support_algorithm/count", aibox_capa->algorithm_count, ch);
      } else {
        // Default value
        webra_return_int("%d/support_algorithm/%d/disable", 0, ch, 0);
        webra_return_string("%d/support_algorithm/%d/value", "", ch, 0);
        webra_return_string("%d/support_algorithm/%d/text", "None", ch, 0);

        webra_return_uint("%d/support_algorithm/count", 1, ch);
      }

      nf_api_capability_free(aibox_capa);
      id = webra_db_get_string("cam.ai_box.A%d.id", ch);
      pw = webra_db_get_string("cam.ai_box.A%d.pass", ch);
      login_check = nf_api_aibox_login_check(aibox_addr, id, pw);
    } else {
      // Default value
      webra_return_int("%d/support_algorithm/%d/disable", 0, ch, 0);
      webra_return_string("%d/support_algorithm/%d/value", "", ch, 0);
      webra_return_string("%d/support_algorithm/%d/text", "None", ch, 0);

      webra_return_uint("%d/support_algorithm/count", 1, ch);
      webra_return_string("%d/algorithm", "", ch);
      webra_return_string("%d/algorithm_text", "None", ch);
    }


    // webra_return_uint("%d/linklocal_ip", aibox_addr, ch);
    webra_return_string("%d/host_url", aibox_host_addr, ch);
    webra_return_uint("%d/addr", aibox_addr, ch);
    webra_return_string("%d/mac", aibox_mac, ch);
    // webra_return_string("%d/algorithm", aibox_algorithm, ch);
    if(login_check == 0) {
      webra_return_boolean("%d/aibox_login_check", TRUE, ch);
    } else {
      webra_return_boolean("%d/aibox_login_check", FALSE, ch);
    }
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_set_analysis_aibox_func(){
  guint mac_addr[6]={0, 0, 0, 0 ,0, 0};
  gchar aibox_mac[129];
  gchar *ptr_param_addr=NULL;
  gchar *ptr_algorithm=NULL;
  guint aibox_addr=0;
  struct sockaddr_in addr;
  gchar str_aibox_addr[20];
  gchar aibox_algorithm[129];
  gchar aibox_selected_algorithm[129];
  guint index_aibox_algorithm = 0;
  ai_capa_t *aibox_capa=NULL;
  ai_connection_info tmp_connection_info[WEBRA_FEATURE_CH];
  guint analysis_type=0;
  guint ch=0;
  unsigned long long mask_ch=0;

  gchar nvr_owner[32];
  gchar aibox_owner[32];
  gboolean needToPushingAiBoxSetting[WEBRA_FEATURE_CH];
  gboolean is_alive = FALSE;

  memset(mac_addr, 0x00, sizeof(mac_addr));
  memset(aibox_mac, 0x00, sizeof(aibox_mac));
  memset(str_aibox_addr, 0x00, sizeof(str_aibox_addr));
  memset(nvr_owner, 0x00, sizeof(nvr_owner));
  memset(aibox_owner, 0x00, sizeof(aibox_owner));
  memset(tmp_connection_info, 0x00, sizeof(tmp_connection_info));
  memset(needToPushingAiBoxSetting, 0x00, sizeof(needToPushingAiBoxSetting));

  nf_api_get_nvr_owner(nvr_owner);

  //fetch selected algorithm list from AI BOX
  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    aibox_addr = 0;

    memset(&addr, 0x00, sizeof(addr));
    memset(aibox_mac, 0x00, sizeof(aibox_mac));
    memset(str_aibox_addr, 0x00, sizeof(str_aibox_addr));
    memset(aibox_algorithm, 0x00, sizeof(aibox_algorithm));

    snprintf(str_aibox_addr, sizeof(str_aibox_addr), "%s", webra_param_string("%d/addr", ch));

    //convert ip address (string to integer)
    inet_aton(str_aibox_addr, &(addr.sin_addr));
    aibox_addr = (guint)ntohl(addr.sin_addr.s_addr);
    if (aibox_addr != 0) {
      nf_api_selected_aibox_algorithm(ch, aibox_addr, tmp_connection_info[ch].algorithm);
    }
  }

  // 1. check owner information from AI BOX
  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    aibox_addr = 0;
    analysis_type = _get_analysis_type(ch);
    if(analysis_type == ANALYSIS_AI_BOX || analysis_type == ANALYSIS_AI_CAMERA) {
      memset(&addr, 0x00, sizeof(addr));
      memset(aibox_mac, 0x00, sizeof(aibox_mac));
      memset(str_aibox_addr, 0x00, sizeof(str_aibox_addr));
      memset(aibox_algorithm, 0x00, sizeof(aibox_algorithm));

      snprintf(aibox_mac, sizeof(aibox_mac), "%s", webra_param_string("%d/mac", ch));
      snprintf(str_aibox_addr, sizeof(str_aibox_addr), "%s", webra_param_string("%d/addr", ch));
      ptr_algorithm = webra_param_string("%d/algorithm", ch);
      if (ptr_algorithm == NULL) {
        snprintf(aibox_algorithm, sizeof(aibox_algorithm), "");
      } else {
        snprintf(aibox_algorithm, sizeof(aibox_algorithm), "%s", webra_param_string("%d/algorithm", ch));
      }

      //convert ip address (string to integer)
      inet_aton(str_aibox_addr, &(addr.sin_addr));
      aibox_addr = (guint)ntohl(addr.sin_addr.s_addr);

      nf_api_get_aibox_owner(aibox_addr, aibox_owner);

      // 2. set owner information if need to change Algorithm or no owner
      if(strncmp(nvr_owner, aibox_owner, sizeof(nvr_owner)) != 0) {
        is_alive = nf_api_aibox_connection_is_alive(ch, aibox_addr);
        if(is_alive == FALSE) {
          g_message("[%d] owner setting: aibox[%u] owner[%s -> %s]", ch, aibox_addr, aibox_owner, nvr_owner);
          nf_api_set_aibox_owner(aibox_addr);
        }
      }

    }
  }

  // 3. set NVR setting to AI BOX and D.B.
  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    aibox_addr = 0;
    analysis_type = _get_analysis_type(ch);
    if(analysis_type == ANALYSIS_AI_BOX || analysis_type == ANALYSIS_AI_CAMERA) {
      ptr_param_addr = NULL;
      memset(aibox_mac, 0x00, sizeof(aibox_mac));
      memset(str_aibox_addr, 0x00, sizeof(str_aibox_addr));
      memset(aibox_algorithm, 0x00, sizeof(aibox_algorithm));

      ptr_param_addr = webra_param_string("%d/addr", ch);

      snprintf(aibox_mac, sizeof(aibox_mac), "%s", webra_param_string("%d/mac", ch));
      if (ptr_param_addr != NULL) {
        snprintf(str_aibox_addr, sizeof(str_aibox_addr), "%s", ptr_param_addr);
      } else {
        snprintf(str_aibox_addr, sizeof(str_aibox_addr), "0.0.0.0");
      }
      snprintf(aibox_algorithm, sizeof(aibox_algorithm), "%s", webra_param_string("%d/algorithm", ch));

      //convert ip address (string to integer)
      inet_aton(str_aibox_addr, &(addr.sin_addr));
      aibox_addr = (guint)ntohl(addr.sin_addr.s_addr);
      
      webra_db_set_uint("cam.ai_box.A%d.addr", aibox_addr, ch);
      webra_db_set_string("cam.ai_box.A%d.mac", aibox_mac, ch);

      nf_api_aibox_set(ch, aibox_addr, aibox_algorithm);
      mask_ch |= (1ULL<<ch);
    }
  }

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    aibox_addr = _get_aibox_ip_by_ch(ch);
    analysis_type = _get_analysis_type(ch);

    if((analysis_type == ANALYSIS_AI_BOX || analysis_type == ANALYSIS_AI_CAMERA)
        && aibox_addr != 0) {
      aibox_capa = nf_api_get_capability(aibox_addr, aibox_algorithm);
      nf_api_selected_aibox_algorithm(ch, aibox_addr, aibox_selected_algorithm);

      for(index_aibox_algorithm=0; index_aibox_algorithm<aibox_capa->algorithm_count; index_aibox_algorithm++) {
        if (strncmp(aibox_selected_algorithm, (aibox_capa->algorithm_list[index_aibox_algorithm].value), sizeof(aibox_selected_algorithm)) == 0) {
          webra_return_int("%d/support_algorithm/%d/disable", 0, ch, index_aibox_algorithm);
        } else {
          webra_return_int("%d/support_algorithm/%d/disable", (aibox_capa->algorithm_list[index_aibox_algorithm].disabled), ch, index_aibox_algorithm);
        }
        webra_return_string("%d/support_algorithm/%d/value", (aibox_capa->algorithm_list[index_aibox_algorithm].value), ch, index_aibox_algorithm);
        webra_return_string("%d/support_algorithm/%d/text", (aibox_capa->algorithm_list[index_aibox_algorithm].text), ch, index_aibox_algorithm);
        webra_return_string("%d/support_algorithm/%d/type", (aibox_capa->algorithm_list[index_aibox_algorithm].algo_type), ch, index_aibox_algorithm);
      }
      webra_return_uint("%d/support_algorithm/count", aibox_capa->algorithm_count, ch);
      webra_return_string("%d/algorithm", aibox_selected_algorithm, ch);
      if(aibox_capa != NULL) {
        nf_api_capability_free(aibox_capa);
      }
    } else {
      webra_return_int("%d/support_algorithm/%d/disable", 0, ch, 0);
      webra_return_string("%d/support_algorithm/%d/value", "", ch, 0);
      webra_return_string("%d/support_algorithm/%d/text", "None", ch, 0);
      webra_return_string("%d/algorithm", "", ch);

      webra_return_uint("%d/support_algorithm/count", 1, ch);
    }

  }

  g_message("sysdb_change:cam mask_ch:%d", mask_ch);
  nf_notify_fire_params("sysdb_change", NF_SYSDB_CATE_CAM, mask_ch, SYSDB_SUB_CATE_CAM_AI, 0);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_set_analysis_algorithm_without_owner_func() {
  // set algorithm to aibox. this api don't care about owner information.
  // this api is made for cancel feature in properties tab.
  uint ch=0;
  uint addr=0;
  gint arr_aibox_alive[WEBRA_FEATURE_CH];
  gboolean is_exist_dead_aibox = FALSE;

  memset(arr_aibox_alive, 0x00, sizeof(arr_aibox_alive));

  _make_aibox_alive_table(arr_aibox_alive);

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    addr = _get_aibox_ip_by_ch(ch);
    
    if(addr != 0 && arr_aibox_alive[ch] == AIBOX_ALIVE) {
      nf_api_aibox_set(ch, addr, webra_param_string("%d/algorithm", ch));
    }

    if(addr != 0 && arr_aibox_alive[ch] == AIBOX_DEAD) {
      is_exist_dead_aibox = TRUE;
    }
  }

  webra_return_boolean("is_exist_dead_aibox", is_exist_dead_aibox);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_schedule_func(){
  guint ch=0;
  gchar schedule_data[169]; // (168 +\0)

  memset(schedule_data, 0x00, sizeof(schedule_data));

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    memset(schedule_data, 0x00, sizeof(schedule_data));

    snprintf(schedule_data, sizeof(schedule_data), "%s", webra_db_get_string("cam.vca.cfg.R%d.sched", ch));

    webra_return_string("%d", schedule_data, ch);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_set_analysis_schedule_func(){
  guint ch=0;
  guint index_string=0;
  gchar schedule_data[169];
  
  GTimeVal curr_time;
  NfSessionManager *sessMan = nf_session_manager_getInstance();
  NfSession *sess;
  gchar *sessid;
  gchar remote_host[128] = {0, };
  gchar remote_user[128] = {0, };
  gchar log_param[128] = {0, };

  memset(schedule_data, 0x00, sizeof(schedule_data));

  memset(remote_host, 0x00, sizeof(remote_host));
  memset(remote_user, 0x00, sizeof(remote_user));
  memset(log_param, 0x00, sizeof(log_param));

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    memset(schedule_data, 0x00, sizeof(schedule_data));

    snprintf(schedule_data, sizeof(schedule_data), "%s", webra_param_string("%d", ch));
  
    for(index_string=0; index_string<strnlen(schedule_data, sizeof(schedule_data)); index_string++){
      if (schedule_data[index_string] != '0' && schedule_data[index_string] != '1') {
        schedule_data[index_string]='0';
      }
    }

    webra_db_set_string("cam.vca.cfg.R%d.sched", schedule_data, ch); //vca schedule
    webra_db_set_string("cam.dva.D%d.sched", schedule_data, ch); //built-in schedule
    webra_db_set_string("cam.dvabx.cfg.R%d.sched", schedule_data, ch); //ai schedule
  }

  sessid = webra_host_socket_get_header_sessid();
  if(sessid == NULL) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  sess = nf_session_manager_findSession(sessMan, sessid);
  if( sess != NULL) {
    snprintf(remote_user, sizeof(remote_user), nf_session_get_usrid(sess));
  }

  g_snprintf(remote_host, sizeof(remote_host), "%s", webra_host_socket_get_header_remote_host());
  g_snprintf(log_param, sizeof(log_param), "%s@%s", remote_user, remote_host);
  g_get_current_time(&curr_time);
  nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CAMERA_VCA, log_param);

  return WEBRA_HOST_RETURN_SUCCESS;
}

#define MAX_SUPPORT_MASK_OPTION 20

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_va_config_xml_func(){
  guint ch=0;
  gchar va_xml_data[MAX_DATA_SIZE]; //classic va rule data
  gchar base64_va_xml_data[MAX_DATA_SIZE];

  memset(va_xml_data, 0x00, sizeof(va_xml_data));
  memset(base64_va_xml_data, 0x00, sizeof(base64_va_xml_data));
  
  ch=webra_param_uint("channel");
  if(ch<0) {ch=0;}
  if(ch>WEBRA_FEATURE_CH) {ch=WEBRA_FEATURE_CH-1;}
  nf_ipcam_va_config_xml_export(va_xml_data, ch, 0);
  base64_encode(va_xml_data, strlen(va_xml_data), base64_va_xml_data);

  webra_return_string("va", base64_va_xml_data);
  webra_return_uint("channel", ch);

  // @deprecated: this function needs so many costs.
  // for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
  //   memset(va_xml_data, 0x00, sizeof(va_xml_data));
  //   memset(base64_va_xml_data, 0x00, sizeof(base64_va_xml_data));
    
  //   nf_ipcam_va_config_xml_export(va_xml_data, ch);
  //   base64_encode(va_xml_data, strlen(va_xml_data), base64_va_xml_data);
    
  //   webra_return_string("%d/va", base64_va_xml_data, ch);
  //   // is_changed only using _set_function, and front-end level.
  //   webra_return_boolean("%d/is_changed_va", FALSE, ch);
  // }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_set_analysis_va_config_xml_func(){
  gint filelength=0;
  FILE *fp=NULL;
  guint ch=0;
  gchar va_xml_data[MAX_DATA_SIZE];
  gchar base64_va_xml_data[MAX_DATA_SIZE];
  gchar filepath[50];

  GMarkupParseContext *context=NULL;

  memset(filepath, 0x00, sizeof(filepath));
  memset(va_xml_data, 0x00, sizeof(va_xml_data));
  memset(base64_va_xml_data, 0x00, sizeof(base64_va_xml_data));

  ch=webra_param_uint("channel");
  if(ch<0) {ch=0;}
  if(ch>=WEBRA_FEATURE_CH) {ch=WEBRA_FEATURE_CH-1;}

  snprintf(base64_va_xml_data, sizeof(base64_va_xml_data), "%s", webra_param_string("xml_data"));
  base64_decode(base64_va_xml_data, strlen(base64_va_xml_data), va_xml_data);

  if(validate_count_value(ch, va_xml_data) == FALSE) {
    return WEBRA_HOST_RETURN_INVALID_PARAM;
  }

  filelength=strlen(va_xml_data);

  return WEBRA_HOST_RETURN_SUCCESS;
}

WEBRA_AI_CAM_TYPE
_get_aicam_type( int ch ){
  switch( nf_ipcam_get_cam_ai_type(ch) ){
    case CAM_AI_TYPE_NORMAL :
      return WEBRA_CAM_AI_TYPE_NONE;
    case CAM_AI_TYPE_PRO : // PRO/ULTRA
      return WEBRA_CAM_AI_TYPE_HAS_AIBOX_MODULE;
    case CAM_AI_TYPE_CLAIR2 : // CAM_AI_TYPE_CLAIR2
      return WEBRA_CAM_AI_TYPE_RULE_EDITABLE_USE_CAM_ENGINE;
    default : // CAM_AI_TYPE_CLAIR1
      return WEBRA_CAM_AI_TYPE_RULE_EDITABLE_USE_NVR_ENGINE;
  }
}

gboolean
_is_need_sync_rule_info_channel( int ch ){
  if ( _get_aicam_type( ch ) == WEBRA_CAM_AI_TYPE_RULE_EDITABLE_USE_CAM_ENGINE ){
    return TRUE;
  }else{
    return FALSE;
  }
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_support_func() {
  guint ch=0;
  guint bitmask_support_dlva=0;
  guint support_classicva=0;
  guint support_dlva=0;
  guint support_ai_box=0;
  guint support_ai_camera=0;

  int license_classicva=0;
  int license_dlva=0;

  bitmask_support_dlva=nf_ipcam_get_supported_dlva_ch_mask();
  license_dlva=scm_license_is_activated_dlva();

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    support_classicva=nf_ipcam_is_support_va(ch);
    license_classicva=scm_license_is_activated_dmva(ch);
    if(license_classicva == 0) {support_classicva=0;}

    if(license_dlva == 0) {support_dlva=0;}
    else if (bitmask_support_dlva & (1ULL<<ch) != 0) {support_dlva=1;}
    else {support_dlva=0;}

    
    support_ai_box=1; //dummy data; 

    switch( _get_aicam_type( ch ) ){
      case WEBRA_CAM_AI_TYPE_NONE :
        support_ai_camera = FALSE;
        break;
      default : // CAM_AI_TYPE_PRO, CAM_AI_TYPE_CLAIR2... Engine supportable camera
        support_ai_camera = TRUE;
        break;
    }

    webra_return_int("%d/classicva", support_classicva, ch);
    webra_return_int("%d/dlva", support_dlva, ch);
    webra_return_int("%d/ai_box", support_ai_box, ch);
    webra_return_int("%d/ai_camera", support_ai_camera, ch);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

WEBRA_HOST_RETURN_CODE
webra_api_camera_get_aicam_info_func(){
  int ch = _get_valid_channel( webra_param_uint( "channel" ) );
  gboolean isSave = webra_param_boolean("isSave");
  CAM_PROFILE_T profile;

  memset( &profile, 0x00, sizeof( CAM_PROFILE_T ) );
  scm_get_cam_profile(ch, &profile);
  webra_return_uint("feature_type", _get_aicam_type( ch ) );
  webra_return_string("host_url", profile.conf.ipaddr );
  
  _return_analysis_embedded_osd( ch , isSave);
  return WEBRA_HOST_RETURN_SUCCESS;
}


 WEBRA_HOST_RETURN_CODE
webra_api_camera_set_aicam_info_func(){
  guint ch = _get_valid_channel( webra_param_uint( "channel" ) );
  
  _set_analysis_embedded_osd( ch );

  nf_notify_fire_params("sysdb_change", NF_SYSDB_CATE_CAM, ( 1 << ch ), SYSDB_SUB_CATE_CAM_AI, 0); 

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_activate_func() {
  guint ch=0;
  gboolean dlva_act=FALSE, classicva_act=FALSE, fisheye_act=FALSE, ai_act=FALSE;

  gboolean dlva_idz_act=FALSE, dlva_ipz_act=FALSE; //for dlva detection type
  gboolean ai_box_act=FALSE, ai_camera_act=FALSE; //for ai 
  guint dlva_detection_type=0;
  guint analysis_type=0;

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    //init each channel parameter
    dlva_act=0;
    classicva_act=0;
    fisheye_act=0;
    ai_act=0;

    dlva_idz_act=0;
    dlva_ipz_act=0;
    dlva_detection_type=DLVA_INTRUSION_DETECTION; //default

    ai_box_act=0;
    ai_camera_act=0;
    analysis_type=0;

    //get each act value from DB
    dlva_act=webra_db_get_boolean("cam.dva.D%d.act", ch); //get dlva activate
    classicva_act=webra_db_get_boolean("cam.vca.cfg.R%d.act", ch); //get dmva activate
    fisheye_act=webra_db_get_boolean("cam.fisheye_itx.F%d.act", ch); //get fisheye activate

    //maybe I need to thinking about DLVA type.
    dlva_idz_act=webra_db_get_boolean("cam.dva.D%d.idz.act", ch);
    dlva_ipz_act=webra_db_get_boolean("cam.dva.D%d.ipz.act", ch);

    ai_act=webra_db_get_boolean("cam.dvabx.cfg.R%d.act", ch); //get ai activate
    ai_box_act=webra_db_get_boolean("cam.dvabx.cfg.R%d.devbox", ch); //get aibox activate
    ai_camera_act=webra_db_get_boolean("cam.dvabx.cfg.R%d.devcam", ch); //get aicamera activate

    if(ai_act == TRUE) {
      if(ai_box_act == TRUE) {
        analysis_type=ANALYSIS_AI_BOX;
      } else {
        analysis_type=ANALYSIS_AI_CAMERA;
      }
    } else if(dlva_act == TRUE) {
      analysis_type=ANALYSIS_BUILT_IN;

      if (dlva_idz_act == TRUE) {
        dlva_detection_type=DLVA_INTRUSION_DETECTION;
      } else  if(dlva_ipz_act == TRUE){
        dlva_detection_type=DLVA_ILLEGAL_PARKING;
      }
    } else if(classicva_act == TRUE) {
      analysis_type=ANALYSIS_CLASSIC_VA;
    } else {
      analysis_type=ANALYSIS_NONE;
    }

    webra_return_uint("%d/type", analysis_type, ch);
    webra_return_uint("%d/dlva/detectionType", dlva_detection_type, ch);
    webra_return_uint("%d/fisheye", fisheye_act, ch);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_set_analysis_activate_func() {
  guint ch=0;
  guint analysis_type=0;
  guint dlva_detection_type=0;
  guint aibox_db_addr=0;
  guint built_in_count=0;
  guint dlva_activated_channel_bitmask=0;

  gboolean dlva_act=FALSE, classicva_act=FALSE, ai_act=FALSE;
  gboolean dlva_idz_act=FALSE, dlva_ipz_act=FALSE;
  gboolean ai_box_act=FALSE, ai_camera_act=FALSE;
  gboolean is_alive = FALSE;

  aibox_search_list *list=NULL;
  ai_connection_info *ptr_connection_info=NULL;
  gchar aibox_owner[32];
  gchar nvr_owner[32];
  gchar aibox_addr[32];
  gchar aibox_mac[128];
  gchar aibox_algorithm[128];
  
  GTimeVal curr_time;
  NfSessionManager *sessMan = nf_session_manager_getInstance();
  NfSession *sess;
  gchar *sessid;
  gchar remote_host[128] = {0, };
  gchar remote_user[128] = {0, };
  gchar log_param[128] = {0, };
  guint param_aibox_addr=0;
  struct sockaddr_in tmp_addr;

  memset(aibox_owner, 0x00, sizeof(aibox_owner));
  memset(nvr_owner, 0x00, sizeof(nvr_owner));
  memset(aibox_addr, 0x00, sizeof(aibox_addr));
  memset(aibox_mac, 0x00, sizeof(aibox_mac));
  memset(&tmp_addr, 0x00, sizeof(tmp_addr));
  memset(aibox_algorithm, 0x00, sizeof(aibox_algorithm));

  memset(remote_host, 0x00, sizeof(remote_host));
  memset(remote_user, 0x00, sizeof(remote_user));
  memset(log_param, 0x00, sizeof(log_param));
  
  nf_api_get_nvr_owner(nvr_owner);

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    //initializing
    dlva_act=FALSE;
    classicva_act=FALSE;
    ai_act=FALSE;

    // dlva_idz_act=FALSE;
    // dlva_ipz_act=FALSE;
    dlva_detection_type=DLVA_INTRUSION_DETECTION; //default

    ai_box_act=FALSE;
    ai_camera_act=FALSE;

    memset(aibox_addr, 0x00, sizeof(aibox_addr));
    memset(aibox_mac, 0x00, sizeof(aibox_mac));
    memset(&tmp_addr, 0x00, sizeof(tmp_addr));

    analysis_type=webra_param_uint("%d/type", ch);
    dlva_detection_type=webra_param_uint("%d/dlva/detectionType", ch);
    aibox_db_addr = webra_param_uint("%d/aibox/addr", ch);

    snprintf(aibox_mac, sizeof(aibox_mac), "%s", webra_param_string("%d/aibox/mac", ch));

    //analysis_type branch -> priority is sync with Local UX scenario
    if(analysis_type == ANALYSIS_AI_BOX) {
      //stream setting occured at set_analysis_aibox
      ai_act=TRUE;
      ai_box_act=TRUE;
    } else if(analysis_type == ANALYSIS_AI_CAMERA) {
      //stream setting occured at set_analysis_aibox
      ai_act=TRUE;
      ai_camera_act=TRUE;
    } else if(analysis_type == ANALYSIS_BUILT_IN) {
      dlva_act=TRUE;
      built_in_count++;
    } else if(analysis_type == ANALYSIS_CLASSIC_VA) {
      classicva_act=TRUE;
    } else { /*analysis_type == ANALYSIS_NONE*/
      ai_act=FALSE;
      ai_box_act=FALSE;
      ai_camera_act=FALSE;
      dlva_act=FALSE;
      classicva_act=FALSE;
    }

    if(aibox_db_addr != 0) {
      memset(aibox_owner, 0x00, sizeof(aibox_owner));
      nf_api_get_aibox_owner(aibox_db_addr, aibox_owner);
    }

    if(analysis_type != ANALYSIS_AI_BOX) {
      if (strncmp(nvr_owner, aibox_owner, sizeof(nvr_owner)) == 0) {
        nf_api_aibox_delete_video_stream(ch, aibox_db_addr);
      }

      webra_db_set_uint("cam.ai_box.A%d.addr", 0, ch);
      webra_db_set_string("cam.ai_box.A%d.mac", "", ch);
    } else {
      is_alive = FALSE;

      is_alive = nf_api_aibox_connection_is_alive(ch, aibox_db_addr);
      if ((strncmp(nvr_owner, aibox_owner, sizeof(nvr_owner)) != 0)
          && (is_alive == FALSE)) {
        //  nf_api_set_aibox_owner(aibox_db_addr);
      }
      
      webra_db_set_uint("cam.ai_box.A%d.addr", aibox_db_addr, ch);
      webra_db_set_string("cam.ai_box.A%d.mac", aibox_mac, ch);
    }

    nf_sysdb_lock(NF_SYSDB_CATE_CAM);
    webra_db_set_boolean("cam.dvabx.cfg.R%d.act", ai_act, ch);
    webra_db_set_boolean("cam.dvabx.cfg.R%d.devbox", ai_box_act, ch);
    webra_db_set_boolean("cam.dvabx.cfg.R%d.devcam", ai_camera_act, ch);
    webra_db_set_boolean("cam.dva.D%d.act", dlva_act, ch); //do not change ipz, lpr.
    webra_db_set_boolean("cam.vca.cfg.R%d.act", classicva_act, ch);
    nf_sysdb_unlock(NF_SYSDB_CATE_CAM);
  }

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    memset(aibox_owner, 0x00, sizeof(aibox_owner));
    memset(aibox_algorithm, 0x00, sizeof(aibox_algorithm));

    analysis_type=_get_analysis_type(ch);
    aibox_db_addr = _get_aibox_ip_by_ch(ch);
    nf_api_selected_aibox_algorithm(ch, aibox_db_addr, aibox_algorithm);
    
    if(analysis_type == ANALYSIS_AI_BOX || analysis_type == ANALYSIS_AI_CAMERA) {
      if (aibox_db_addr != 0) {
        nf_api_aibox_set_video_stream(ch, aibox_db_addr, aibox_algorithm);
      }
    }

    if((built_in_count > 0) && (webra_db_get_boolean("cam.dva.D%d.act", ch) == TRUE)) {
      dlva_activated_channel_bitmask |= (1ULL<<ch);
      scm_set_gpu_mode_function(GPU_DLVA);
    }
  }

  g_message("%s %d dlva_activated_channel_bitmask: %d", __FUNCTION__, __LINE__, dlva_activated_channel_bitmask);
  g_message("%s %d built_in_count: %d", __FUNCTION__, __LINE__, built_in_count);
  scm_dlva_detector_live_start_chmask(dlva_activated_channel_bitmask);

  sessid = webra_host_socket_get_header_sessid();
  if(sessid == NULL) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  sess = nf_session_manager_findSession(sessMan, sessid);
  if( sess != NULL) {
    snprintf(remote_user, sizeof(remote_user), nf_session_get_usrid(sess));
  }

  g_snprintf(remote_host, sizeof(remote_host), "%s", webra_host_socket_get_header_remote_host());
  g_snprintf(log_param, sizeof(log_param), "%s@%s", remote_user, remote_host);
  g_get_current_time(&curr_time);
  nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CAMERA_VCA, log_param);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_counter_data_func() {
  guint index_day=0;
  guint index_hour=0;
  struct tm *data_time=NULL;
  IVACR_T counter;
  IVACR_DATA_T counter_data;
  gchar* param_ch_mask=NULL;
  gchar str_ch_mask[65];
  unsigned long long int_ch_mask=0, index_ch=0;

  memset(&counter, 0x00, sizeof(IVACR_T));
  memset(&counter_data, 0x00, sizeof(IVACR_DATA_T));
  memset(str_ch_mask, 0x00, sizeof(str_ch_mask));

  // counter = iva_cntr_create();
  counter.chmask = var_get_ch_mask();

  param_ch_mask = webra_param_string("ch_mask");
  if(param_ch_mask != NULL) {
    snprintf(str_ch_mask, sizeof(str_ch_mask), "%s", webra_param_string("ch_mask"));
  }

  if(str_ch_mask == NULL || strnlen(str_ch_mask, sizeof(str_ch_mask)) == 0) {
    int_ch_mask = 0xffffffffffffffffull;
  } else {
    for(index_ch=0; index_ch<WEBRA_FEATURE_CH; index_ch++) {
      if (str_ch_mask[index_ch] == '1') {
        int_ch_mask |= (1ULL<<index_ch);
      }
    }

  }

  iva_cntr_set_filter_chmask(&counter, int_ch_mask);

	iva_cntr_get_counter_data(&counter, &counter_data);

  for(index_day=0; index_day<7; index_day++) {
    data_time=NULL;
    data_time=localtime(&(counter_data.day[index_day].ttime));
    webra_return_uint("day/%d/year", (data_time->tm_year)+1900, index_day);
    webra_return_uint("day/%d/month", (data_time->tm_mon)+1, index_day);
    webra_return_uint("day/%d/day", data_time->tm_mday, index_day);
    webra_return_uint("day/%d/hour", data_time->tm_hour, index_day);
    webra_return_uint("day/%d/min", data_time->tm_min, index_day);
    webra_return_uint("day/%d/sec", data_time->tm_sec, index_day);

    webra_return_uint("day/%d/count", counter_data.day[index_day].cnt, index_day);
  }

  for(index_hour=0; index_hour<24; index_hour++) {
    data_time=NULL;
    data_time=localtime(&(counter_data.hour[index_hour].ttime));
    webra_return_uint("hour/%d/year", (data_time->tm_year)+1900, index_hour);
    webra_return_uint("hour/%d/month", (data_time->tm_mon)+1, index_hour);
    webra_return_uint("hour/%d/day", data_time->tm_mday, index_hour);
    webra_return_uint("hour/%d/hour", data_time->tm_hour, index_hour);
    webra_return_uint("hour/%d/min", data_time->tm_min, index_hour);
    webra_return_uint("hour/%d/sec", data_time->tm_sec, index_hour);
    webra_return_uint("hour/%d/count", counter_data.hour[index_hour].cnt, index_hour);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_set_analysis_counter_reset_func() {
  iva_cntr_reset();

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_aibox_owner_func() {
  gint index_ch=0;
  guint int_aibox_ipaddr=0;
  gchar str_aibox_ipaddr[32];

  gchar nvr_owner[32];
  gchar aibox_owner[32];
  gint aibox_alive_table[WEBRA_FEATURE_CH] = {0,};


  struct sockaddr_in addr;

  memset(nvr_owner, 0x00, sizeof(nvr_owner));
  memset(aibox_owner, 0x00, sizeof(aibox_owner));
  memset(str_aibox_ipaddr, 0x00, sizeof(str_aibox_ipaddr));
  memset(&addr, 0x00, sizeof(addr));

  nf_api_get_nvr_owner(nvr_owner);

  _make_aibox_alive_table(aibox_alive_table);
  
  for(index_ch=0; index_ch<WEBRA_FEATURE_CH; index_ch++) {
    memset(aibox_owner, 0x00, sizeof(aibox_owner));
    memset(str_aibox_ipaddr, 0x00, sizeof(str_aibox_ipaddr));

    int_aibox_ipaddr = webra_param_uint("%d/addr", index_ch);

    if ( aibox_alive_table[index_ch] == AIBOX_ALIVE ){
      nf_api_get_aibox_owner(int_aibox_ipaddr, aibox_owner);
      webra_return_string("aibox/%d/owner", aibox_owner, index_ch);
      webra_return_boolean("aibox/%d/alive", TRUE, index_ch);
    }else{
      webra_return_string("aibox/%d/owner", "", index_ch);
      webra_return_boolean("aibox/%d/alive", FALSE, index_ch);
    }
  }

  webra_return_string("nvr/owner", nvr_owner);

  return WEBRA_HOST_RETURN_SUCCESS;
}

gboolean
_return_channel_aibox_info(guint ch){
  guint type = _get_analysis_type(ch), 
        aibox_ip = _get_aibox_ip_by_ch(ch) ;
  gchar *id, *pw;
  gboolean login_check = FALSE,
           is_aicam = FALSE,
           is_alive = FALSE;

  gchar owner[32]={0,};
  gchar aibox_host_addr[128]={0,};

  if ( type == ANALYSIS_AI_CAMERA || type == ANALYSIS_AI_BOX  ){

    if( aibox_ip != 0 ){
      is_alive = nf_api_aibox_server_state_is_alive( aibox_ip , 3 );
    }
    is_aicam = _is_aicam(ch);

    if( is_alive == AIBOX_ALIVE || is_aicam ){

      if( is_aicam == TRUE ){
        nf_api_get_nvr_owner(owner);
      }else{
        nf_api_get_aibox_owner(aibox_ip, owner);
      }

      webra_return_string("owner", owner);

      id = webra_db_get_string("cam.ai_box.A%d.id", ch);
      pw = webra_db_get_string("cam.ai_box.A%d.pass", ch);

      g_message("[%s][%d] id : %s ", __FUNCTION__, __LINE__, id);
      g_message("[%s][%d] pwd : %s ", __FUNCTION__, __LINE__, pw);
      g_message("[%s][%d] ip : %u ", __FUNCTION__, __LINE__, aibox_ip);

      login_check = ( nf_api_aibox_login_check(aibox_ip, id, pw) == DLVA_API_RET_OK );

      nf_api_get_aibox_url(ch, aibox_host_addr);
    }

    webra_return_boolean("alive", is_alive || is_aicam );
    webra_return_boolean("aibox_login_check", login_check);
    webra_return_uint("ip_addr", aibox_ip );
    webra_return_string("host_url", aibox_host_addr);

    return is_alive || is_aicam;

  }else{
    webra_return_boolean("alive", FALSE);

    return FALSE;
  }
}

WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_aibox_info_func(){

  _return_channel_aibox_info( webra_param_uint("ch") );

  return WEBRA_HOST_RETURN_SUCCESS;
}


  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_aibox_algorithm_func() {
  guint channel = 0;
  guint int_addr = 0;
  ai_capa_t *aibox_capa = NULL;
  guint index_aibox_algorithm = 0;
  gboolean is_aicam = FALSE;

  aibox_algorithm_name algorithm_name;

  memset(&algorithm_name, 0x00, sizeof(algorithm_name));

  channel = webra_param_uint("channel");
  int_addr =  webra_db_get_uint("cam.ai_box.A%d.addr", channel);

  if ( _return_channel_aibox_info( channel ) ) {

    is_aicam = _is_aicam(channel);

    if( is_aicam == TRUE ){
      _set_aicam_algorithm( &algorithm_name, channel);
    }else{
      _set_aibox_algorithm(&algorithm_name, channel);
    }

    
    webra_return_string("algorithm", algorithm_name.value);
    webra_return_string("algorithm_text", algorithm_name.text);
    webra_return_string("algorithm_type", algorithm_name.algo_type);
    

    aibox_capa=nf_api_get_capability(int_addr, channel);
    if (aibox_capa != NULL) {
      for(index_aibox_algorithm=0; index_aibox_algorithm<aibox_capa->algorithm_count; index_aibox_algorithm++) {
        webra_return_int("support_algorithm/%d/disable", (aibox_capa->algorithm_list[index_aibox_algorithm].disabled), index_aibox_algorithm);
        webra_return_string("support_algorithm/%d/value", (aibox_capa->algorithm_list[index_aibox_algorithm].value), index_aibox_algorithm);
        webra_return_string("support_algorithm/%d/text", (aibox_capa->algorithm_list[index_aibox_algorithm].text), index_aibox_algorithm);
        webra_return_string("support_algorithm/%d/type", (aibox_capa->algorithm_list[index_aibox_algorithm].algo_type), index_aibox_algorithm);
      }
      webra_return_uint("support_algorithm/count", aibox_capa->algorithm_count);
    }
    nf_api_capability_free(aibox_capa);
  } else {
    webra_return_string("algorithm", "");
    webra_return_string("algorithm_text", "None");
    webra_return_int("support_algorithm/0/disable", 0);
    webra_return_string("support_algorithm/0/value", "");
    webra_return_string("support_algorithm/0/text", "None");
    webra_return_uint("support_algorithm/count", 1);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_set_analysis_aibox_algorithm_func() {
  guint int_addr=0;
  guint db_addr=0;
  gchar mac[128];
  gint mac_addr[6]={0, 0, 0, 0 ,0, 0};
  gchar str_addr[32];
  gchar algorithm[128];
  gchar* ptr_algorithm=NULL;
  guint index_aibox_algorithm=0, index_channel=0;
  gint arr_aibox_alive[WEBRA_FEATURE_CH];
  ai_connection_info connection[WEBRA_FEATURE_CH];
  guint channel=0;
  unsigned long long mask_ch=0;
  aibox_algorithm_name algorithm_table[WEBRA_FEATURE_CH] = {0,};

  ai_capa_t *aibox_capa=NULL;
  struct sockaddr_in tmp_addr;

  gchar nvr_owner[32];
  gchar aibox_owner[32];

  memset(str_addr, 0x00, sizeof(str_addr));
  memset(mac, 0x00, sizeof(mac));
  memset(algorithm, 0x00, sizeof(algorithm));
  memset(nvr_owner, 0x00, sizeof(nvr_owner));
  memset(aibox_owner, 0x00, sizeof(aibox_owner));
  memset(&tmp_addr, 0x00, sizeof(tmp_addr));
  memset(mac_addr, 0x00, sizeof(mac_addr));
  memset(arr_aibox_alive, 0x00, sizeof(arr_aibox_alive));
  memset(&connection, 0x00, sizeof(&connection));

  channel = webra_param_uint("channel");
  int_addr =  webra_param_uint("addr");
  snprintf(mac, sizeof(mac), "%s", webra_param_string("mac"));
  ptr_algorithm = webra_param_string("algorithm");
  if (ptr_algorithm == NULL) {
    snprintf(algorithm, sizeof(algorithm), "");
  } else {
    snprintf(algorithm, sizeof(algorithm), "%s", webra_param_string("algorithm"));
  }

  nf_api_get_nvr_owner(nvr_owner);
  webra_db_set_uint("cam.ai_box.A%d.addr", int_addr, channel);
  webra_db_set_string("cam.ai_box.A%d.mac", mac, channel);

  if (nf_api_aibox_server_state_is_alive(int_addr, 3) == FALSE) {
    return WEBRA_HOST_RETURN_TARGET_AIBOX_IS_OFFLINE;
  }

  _make_aibox_alive_table(arr_aibox_alive);

  //backup current selected algorithm(AI BOX)
  for(index_channel=0; index_channel<WEBRA_FEATURE_CH; index_channel++) {
    db_addr = webra_db_get_uint("cam.ai_box.A%d.addr", index_channel);
    if((db_addr!=0) && (int_addr!=0) && (int_addr==db_addr) && (arr_aibox_alive[index_channel]==AIBOX_ALIVE)) {
      nf_api_selected_aibox_algorithm(index_channel, int_addr, connection[index_channel].algorithm);
    }
  }
  //overwrite param algorithm to backuped algorithm
  snprintf(connection[channel].algorithm, sizeof(connection[channel].algorithm), "%s", algorithm);

  //set owner to AI BOX
  if ((int_addr != 0) && (arr_aibox_alive[channel] == AIBOX_ALIVE)) {
    nf_api_get_aibox_owner(int_addr, aibox_owner);
    if(strncmp(nvr_owner, aibox_owner, sizeof(nvr_owner)) != 0) {
      nf_api_set_aibox_owner(int_addr);
    }

    // nf_api_aibox_set(channel, int_addr, algorithm);
  }

  //set algorithm to AI BOX
  for(index_channel=0; index_channel<WEBRA_FEATURE_CH; index_channel++) {
    db_addr = webra_db_get_uint("cam.ai_box.A%d.addr", index_channel);
    if((db_addr!=0) && (int_addr!=0) && (int_addr==db_addr) && (arr_aibox_alive[index_channel]==AIBOX_ALIVE)) {
      nf_api_aibox_set(index_channel, db_addr, connection[index_channel].algorithm);
      // mask_ch |= (1<<index_channel);
    }
  }
  
  _make_aibox_selected_algorithm_table(algorithm_table, sizeof(algorithm_table), arr_aibox_alive);

  //return AI BOX Capability
  for(index_channel=0; index_channel<WEBRA_FEATURE_CH; index_channel++) {
    db_addr = webra_db_get_uint("cam.ai_box.A%d.addr", index_channel);
    webra_return_boolean("%d/alive", arr_aibox_alive[index_channel], index_channel);

    if(( (db_addr!=0) && (arr_aibox_alive[index_channel] == AIBOX_ALIVE)) || _is_aicam(index_channel) ) {
      memset(algorithm, 0x00, sizeof(algorithm));
      memset(aibox_owner, 0x00, sizeof(aibox_owner));
      // nf_api_selected_aibox_algorithm(index_channel, db_addr, algorithm);
      // webra_return_string("%d/algorithm", algorithm, index_channel);
      webra_return_string("%d/algorithm", algorithm_table[index_channel].value, index_channel);
      webra_return_string("%d/algorithm_type", algorithm_table[index_channel].algo_type, index_channel);
      webra_return_string("%d/algorithm_text", algorithm_table[index_channel].text, index_channel);
      

      nf_api_get_aibox_owner(db_addr, aibox_owner);
      webra_return_string("%d/owner", aibox_owner, index_channel);

      aibox_capa = nf_api_get_capability(db_addr, index_channel);
      if (aibox_capa != NULL) {
        for(index_aibox_algorithm = 0; index_aibox_algorithm<(aibox_capa->algorithm_count); index_aibox_algorithm++) {
          if (strncmp(algorithm, (aibox_capa->algorithm_list[index_aibox_algorithm].value), sizeof(algorithm)) == 0) {
            webra_return_int("%d/support_algorithm/%d/disable", 0, index_channel, index_aibox_algorithm);
          } else {
            webra_return_int("%d/support_algorithm/%d/disable", (aibox_capa->algorithm_list[index_aibox_algorithm].disabled), index_channel, index_aibox_algorithm);
          }
          webra_return_string("%d/support_algorithm/%d/value", (aibox_capa->algorithm_list[index_aibox_algorithm].value), index_channel, index_aibox_algorithm);
          webra_return_string("%d/support_algorithm/%d/text", (aibox_capa->algorithm_list[index_aibox_algorithm].text), index_channel, index_aibox_algorithm);
          webra_return_string("%d/support_algorithm/%d/type", (aibox_capa->algorithm_list[index_aibox_algorithm].algo_type),index_channel, index_aibox_algorithm);
        }
        webra_return_uint("%d/support_algorithm/count", aibox_capa->algorithm_count, index_channel);
        nf_api_capability_free(aibox_capa);
        g_message("%s %d free!", __FUNCTION__, __LINE__);
      } else {
        webra_return_string("%d/algorithm", "", index_channel);
        webra_return_int("%d/support_algorithm/%d/disable", 0, index_channel, 0);
        webra_return_string("%d/support_algorithm/%d/value", "", index_channel, 0);
        webra_return_string("%d/support_algorithm/%d/text", "None", index_channel, 0);
        webra_return_uint("%d/support_algorithm/count", 1, index_channel);
      }

    } else {
      webra_return_string("%d/algorithm", "", index_channel);
      webra_return_int("%d/support_algorithm/%d/disable", 0, index_channel, 0);
      webra_return_string("%d/support_algorithm/%d/value", "", index_channel, 0);
      webra_return_string("%d/support_algorithm/%d/text", "None", index_channel, 0);
      webra_return_uint("%d/support_algorithm/count", 1, index_channel);
    }

  }

  mask_ch |= (1ULL<<channel);
  g_message("sysdb_change:cam mask_ch:%d", mask_ch);
  nf_notify_fire_params("sysdb_change", NF_SYSDB_CATE_CAM, mask_ch, SYSDB_SUB_CATE_CAM_AI, 0);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_init_analysis_aibox_func() {
  guint int_target_addr=0;
  guint index_aibox_algorithm=0;
  guint param_channel=0;
  gchar str_target_addr[32];
  gchar str_target_mac[128];

  guint int_db_addr=0;
  gchar str_db_mac[128];
  gchar str_algorithm[32];
  gchar str_backup_algorithm[32];

  gchar nvr_owner[32];
  gchar aibox_owner[32];

  gchar *result=NULL;
  gchar *ptr_algorithm=NULL;
  struct sockaddr_in tmp_addr;
  ai_capa_t *aibox_capa=NULL;
  guint channel=0;
  unsigned long long mask_ch=0;

  memset(str_target_addr, 0x00, sizeof(str_target_addr));
  // // memset(str_target_mac, 0x00, sizeof(str_target_mac));
  memset(str_db_mac, 0x00, sizeof(str_db_mac));
  memset(str_algorithm, 0x00, sizeof(str_algorithm));

  memset(nvr_owner, 0x00, sizeof(nvr_owner));
  memset(aibox_owner, 0x00, sizeof(aibox_owner));
  memset(&tmp_addr, 0x00, sizeof(tmp_addr));

  memset(str_backup_algorithm, 0x00, sizeof(str_backup_algorithm));

  // fetch target aibox information from param.
  ptr_algorithm = webra_param_string("algorithm");
  if(ptr_algorithm == NULL) {
    snprintf(str_algorithm, sizeof(str_algorithm), "");
  } else {
    snprintf(str_algorithm, sizeof(str_algorithm), "%s", ptr_algorithm);
  }
  param_channel = webra_param_uint("channel");
  snprintf(str_target_mac, sizeof(str_target_mac), "%s", webra_param_string("mac"));
  snprintf(str_target_addr, sizeof(str_target_addr), "%s", webra_param_string("addr"));
  inet_aton(str_target_addr, &(tmp_addr.sin_addr));
  int_target_addr = (guint)ntohl(tmp_addr.sin_addr.s_addr);
  
  nf_api_get_nvr_owner(nvr_owner); // fetch nvr owner information
  result = nf_api_get_aibox_owner(int_target_addr, aibox_owner); // fetch target aibox owner information

  webra_return_string("nvr_owner", nvr_owner);

  //backup current algorithm
  for(channel=0; channel<WEBRA_FEATURE_CH; channel++) {
    if (webra_db_get_uint("cam.ai_box.A%d.addr", channel) == int_target_addr) {
      snprintf(str_backup_algorithm, sizeof(str_backup_algorithm), "%s", str_algorithm);
      // g_message("%s %d backup_algorithm[%d]: %s", __FUNCTION__, __LINE__, channel, str_backup_algorithm);
    }

  }

  if (result == NULL) {
    g_warning("%s %d can't connect target ai box", __FUNCTION__, __LINE__);
    return WEBRA_HOST_RETURN_TARGET_AIBOX_IS_OFFLINE;
  } else if (strncmp(nvr_owner, aibox_owner, sizeof(nvr_owner)) != 0){
    nf_api_set_aibox_owner(int_target_addr); // set OWNER

    // set DB to target AI BOX
    for(channel=0; channel<WEBRA_FEATURE_CH; channel++) {
      int_db_addr = webra_db_get_uint("cam.ai_box.A%d.addr", channel);

      if(int_db_addr == int_target_addr) {
        if(channel == param_channel) {
          nf_api_aibox_set(channel, int_target_addr, str_backup_algorithm);
        } else {
          nf_api_aibox_set(channel, int_target_addr, NULL);
        }
      }

    }
  }

  // Update OWNER information
  for(channel=0; channel<WEBRA_FEATURE_CH; channel++) {
    int_db_addr = 0;

    memset(str_db_mac, 0x00, sizeof(str_db_mac));
    memset(aibox_owner, 0x00, sizeof(aibox_owner));
    memset(str_algorithm, 0x00, sizeof(str_algorithm));

    snprintf(str_db_mac, sizeof(str_db_mac), "%s", webra_db_get_string("cam.ai_box.A%d.mac", channel));
    int_db_addr = webra_db_get_uint("cam.ai_box.A%d.addr", channel);


    if(int_db_addr != 0) {
      nf_api_get_aibox_owner(int_db_addr, aibox_owner);
      aibox_capa = nf_api_get_capability(int_db_addr, channel);
      nf_api_selected_aibox_algorithm(channel, int_db_addr, str_algorithm);
      webra_return_string("%d/algorithm", str_algorithm, channel);
      mask_ch |= (1ULL<<channel);
      webra_return_string("%d/owner", aibox_owner, channel);
      
      if(aibox_capa != NULL) {
        for(index_aibox_algorithm=0; index_aibox_algorithm<aibox_capa->algorithm_count; index_aibox_algorithm++) {
          webra_return_int("%d/support_algorithm/%d/disable", (aibox_capa->algorithm_list[index_aibox_algorithm].disabled), channel, index_aibox_algorithm);
          webra_return_string("%d/support_algorithm/%d/value", (aibox_capa->algorithm_list[index_aibox_algorithm].value), channel, index_aibox_algorithm);
          webra_return_string("%d/support_algorithm/%d/text", (aibox_capa->algorithm_list[index_aibox_algorithm].text), channel, index_aibox_algorithm);
          webra_return_string("%d/support_algorithm/%d/type", (aibox_capa->algorithm_list[index_aibox_algorithm].algo_type), channel, index_aibox_algorithm);
        }

        webra_return_uint("%d/support_algorithm/count", aibox_capa->algorithm_count, channel);
      } else {
        webra_return_int("%d/support_algorithm/%d/disable", 0, channel, 0);
        webra_return_string("%d/support_algorithm/%d/value", "", channel, 0);
        webra_return_string("%d/support_algorithm/%d/text", "None", channel, 0);

        webra_return_uint("%d/support_algorithm/count", 1, channel);
        webra_return_string("%d/algorithm", "", channel);
      }

      nf_api_capability_free(aibox_capa);

    } else {
      webra_return_int("%d/support_algorithm/%d/disable", 0, channel, 0);
      webra_return_string("%d/support_algorithm/%d/value", "", channel, 0);
      webra_return_string("%d/support_algorithm/%d/text", "None", channel, 0);

      webra_return_uint("%d/support_algorithm/count", 1, channel);
      webra_return_string("%d/algorithm", "", channel);
    }

  }

  g_message("sysdb_change:cam mask_ch:%d", mask_ch);
  nf_notify_fire_params("sysdb_change", NF_SYSDB_CATE_CAM, mask_ch, SYSDB_SUB_CATE_CAM_AI, 0);
  
  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE  // sync with AIBOX when user enter property tab
webra_api_camera_sync_analysis_algorithm_func() {
  gint arr_aibox_alive[WEBRA_FEATURE_CH];
  guint channel=0;
  guint int_db_addr=0;
  gchar selected_algorithm[32];
  gchar aibox_owner[32];
  gint result=0;
  gint is_aicam = FALSE;
  aibox_algorithm_name algorithm_name = {0,};

  memset(arr_aibox_alive, 0x00, sizeof(arr_aibox_alive));

  _make_aibox_alive_table(arr_aibox_alive);

  // return WEBRA_HOST_RETURN_TARGET_AIBOX_IS_OFFLINE; //for debug

  for(channel=0; channel<WEBRA_FEATURE_CH; channel++) {
    result = DLVA_API_RET_OK;
    memset( &algorithm_name, 0x00, sizeof(algorithm_name));
    memset(selected_algorithm, 0x00, sizeof(selected_algorithm));
    memset(aibox_owner, 0x00, sizeof(aibox_owner));
    is_aicam = _is_aicam(channel);

    int_db_addr = webra_db_get_uint("cam.ai_box.A%d.addr", channel);
    webra_return_boolean("%d/alive", arr_aibox_alive[channel], channel);

    if (( (int_db_addr != 0) && (arr_aibox_alive[channel] == AIBOX_ALIVE) ) || is_aicam) {
      if ( is_aicam ){
        nf_api_get_nvr_owner(aibox_owner);
        _set_aicam_algorithm( &algorithm_name, channel );
        snprintf( selected_algorithm , sizeof(selected_algorithm), "%s", algorithm_name.value);
      }else{
        result = nf_api_selected_aibox_algorithm(channel, int_db_addr, selected_algorithm);
        nf_api_get_aibox_owner(int_db_addr, aibox_owner);
      }
      // if(result == DLVA_API_RET_OK) {
      webra_return_string("%d/owner", aibox_owner, channel);
      webra_return_string("%d/algorithm", selected_algorithm, channel);
      g_message("%s %d get algorithm success! [%d] [addr: %u] [error:%d]", __FUNCTION__, __LINE__, channel, int_db_addr, result);
      // } else {
      //   webra_return_string("%d/algorithm", "", channel);
      //   g_message("%s %d get algorithm failed(1)! [%d] [addr: %u] [error:%d]", __FUNCTION__, __LINE__, channel, int_db_addr, result);
      // }
    } else {
      webra_return_string("%d/algorithm", "", channel);
      webra_return_string("%d/owner", "", channel);
      g_message("%s %d get algorithm failed(2)! [%d] [addr: %u] [error:%d]", __FUNCTION__, __LINE__, channel, int_db_addr, result);
    }
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_fr_config_func() {
  guint ch = 0;
  guint zone_cnt = 0;
  guint i = 0, j = 0, npts = 0;
  unsigned long group_mask = 0;
  gchar *pt, *ptx, *pty, *group_filter, *filter;
  gchar buf[1024]; 
  // gchar tmp_grp_mask[WEBRA_FEATURE_CH][4][8+1];

  // memset(tmp_grp_mask, 0x00, sizeof(tmp_grp_mask));
  memset(buf, 0x00, sizeof(buf));

  for(ch = 0; ch < WEBRA_FEATURE_CH; ch++ ) {
    zone_cnt = webra_db_get_uint("cam.dvabx.face.rule.R%d.ZCNT", ch);

    webra_return_uint("%d/zone_cnt", zone_cnt, ch);

    // rule
    for(i = 0; i < zone_cnt; i++) {
      webra_return_boolean("%d/%d/act", webra_db_get_boolean("cam.dvabx.face.rule.R%d.Z%d.act", ch, i), ch, i);
      webra_return_int("%d/%d/id", webra_db_get_int("cam.dvabx.face.rule.R%d.Z%d.id", ch, i), ch, i);
      webra_return_string("%d/%d/name", webra_db_get_string("cam.dvabx.face.rule.R%d.Z%d.name", ch, i), ch, i);
      webra_return_uint("%d/%d/type", webra_db_get_uint("cam.dvabx.face.rule.R%d.Z%d.type", ch, i), ch, i);
      npts = webra_db_get_uint("cam.dvabx.face.rule.R%d.Z%d.npts", ch, i);
      webra_return_uint("%d/%d/npts", npts, ch, i);
      webra_return_uint("%d/%d/d_color", webra_db_get_uint("cam.dvabx.face.rule.R%d.Z%d.d_color", ch, i), ch, i);
      webra_return_uint("%d/%d/threshold", webra_db_get_uint("cam.dvabx.face.rule.R%d.Z%d.threshold", ch, i), ch, i);
      webra_return_string("%d/%d/pt", webra_db_get_string("cam.dvabx.face.rule.R%d.Z%d.pt", ch, i), ch, i);

      // //pt
      // webra_return_string("%d/%d/pt/str", webra_db_get_string("cam.dvabx.face.rule.R%d.Z%d.pt", ch, i), ch, i);
      // memset(buf, 0x00, sizeof(buf));
      // snprintf(buf, sizeof(buf), "%s", webra_db_get_string("cam.dvabx.face.rule.R%d.Z%d.pt", ch, i));
      // pt = buf;
      // for(j = 0; j < npts; j++ ) {
      //   ptx = strtok_r(pt, " \t", &pt);
      //   if(!ptx) break;
      //   pty = strtok_r(pt, " \t", &pt);
      //   if(!pty) break;

      //   webra_return_uint("%d/%d/pt/%d/x", atoi(ptx), ch, i, j);
      //   webra_return_uint("%d/%d/pt/%d/y", atoi(pty), ch, i, j);
      // }

      // // group_act
      // webra_return_string("%d/%d/grp_mask", webra_db_get_string("cam.dvabx.face.rule.R%d.Z%d.grp_mask", ch, i), ch, i);
      // memset(buf, 0x00, sizeof(buf));
      // snprintf(buf, sizeof(buf), "%s", webra_db_get_string("cam.dvabx.face.rule.R%d.Z%d.grp_mask", ch, i));
      // group_mask = strtoul(buf, NULL, 2);
      // for(j = 0; j < MAX_GROUP; j++) {
      //   if(group_mask & ( 1 << (8-j) )) {
      //     webra_return_boolean("%d/%d/group_act/%d", TRUE, ch, i, j);
      //   } else {
      //     webra_return_boolean("%d/%d/group_act/%d", FALSE, ch, i, j);
      //   }
      // }

      // memset(buf, 0x00, sizeof(buf));
      // snprintf(buf, sizeof(buf), "%s", webra_db_get_string("cam.dvabx.face.rule.R%d.Z%d.group_filter", ch, i));
      // // snprintf(buf, sizeof(buf), "%s", "fil,ter,group");

      // filter = strtok(buf, ",");
      // while(filter != NULL) {
      //   webra_return_string("%d/%d/group_filter/%d", filter, ch, i);
      //   filter = strtok(NULL, ",");
      // }
      webra_return_string("%d/%d/group_filter", webra_db_get_string("cam.dvabx.face.rule.R%d.Z%d.group_filter", ch, i), ch, i);
    }

    // option
    // webra_return_uint("%d/zone_cnt", webra_db_get_uint("cam.dvabx.face.opt.RCNT", ch), ch);
    webra_return_boolean("%d/sw_obj_bb", webra_db_get_boolean("cam.dvabx.face.opt.R%d.sw_obj_bb", ch), ch);
    webra_return_boolean("%d/sw_grp_name", webra_db_get_boolean("cam.dvabx.face.opt.R%d.sw_grp_name", ch), ch);
    webra_return_boolean("%d/sw_rule", webra_db_get_boolean("cam.dvabx.face.opt.R%d.sw_rule", ch), ch);
    webra_return_boolean("%d/sw_rule_name", webra_db_get_boolean("cam.dvabx.face.opt.R%d.sw_rule_name", ch), ch);
  }
  
  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_set_analysis_fr_config_func() {
  guint ch=0, 
        index_string=0,
        index_zone=0,
        index_group=0,
        index_npts=0,
        max_zone=0,
        max_npts=0,
        ptx=0,
        pty=0;
  gchar buf[256],
        pt_buf[256],
        grp_buf[256];
  gboolean group_status = FALSE;
  unsigned long long mask_ch=0;
  
  memset(buf, 0x00, sizeof(buf));
  memset(pt_buf, 0x00, sizeof(pt_buf));
  memset(grp_buf, 0x00, sizeof(grp_buf));

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    max_zone = webra_db_get_uint("cam.dvabx.face.rule.R%d.ZCNT", ch);
    for(index_zone = 0; index_zone < max_zone; index_zone++ ) {
      webra_db_set_boolean("cam.dvabx.face.rule.R%d.Z%d.act", webra_param_boolean("%d/%d/act", ch, index_zone), ch, index_zone);
      webra_db_set_int("cam.dvabx.face.rule.R%d.Z%d.id", webra_param_int("%d/%d/id", ch, index_zone), ch, index_zone);
      webra_db_set_string("cam.dvabx.face.rule.R%d.Z%d.name", webra_param_string("%d/%d/name", ch, index_zone), ch, index_zone);
      webra_db_set_uint("cam.dvabx.face.rule.R%d.Z%d.type", webra_param_uint("%d/%d/type", ch, index_zone), ch, index_zone);
      webra_db_set_uint("cam.dvabx.face.rule.R%d.Z%d.npts", webra_param_uint("%d/%d/npts", ch, index_zone), ch, index_zone);
      webra_db_set_uint("cam.dvabx.face.rule.R%d.Z%d.d_color", webra_param_uint("%d/%d/d_color", ch, index_zone), ch, index_zone);
      webra_db_set_uint("cam.dvabx.face.rule.R%d.Z%d.threshold", webra_param_uint("%d/%d/threshold", ch, index_zone), ch, index_zone);

      // make pt
      // max_npts = webra_db_get_uint("cam.dvabx.face.rule.R%d.Z%d.npts", ch, index_zone);

      // memset(pt_buf, 0x00, sizeof(pt_buf));
      // for(index_npts = 0; index_npts < max_npts; index_npts++ ) {
      //   memset(buf, 0x00, sizeof(buf));
      //   ptx = webra_param_uint("%d/%d/pt/%d/x", ch, index_zone, index_npts);
      //   snprintf(buf, sizeof(buf), "%d", ptx);
      //   if(index_npts == 0) {
      //     // pt_str = buf;
      //     snprintf(pt_buf, sizeof(pt_buf), "%s", buf);
      //   } else {
      //     strcat(pt_buf, " ");
      //     strcat(pt_buf, buf);
      //   }
      //   strcat(pt_buf, " ");
      //   memset(buf, 0x00, sizeof(buf));
      //   pty = webra_param_uint("%d/%d/pt/%d/y", ch, index_zone, index_npts);
      //   snprintf(buf, sizeof(buf), "%d", pty);
      //   strcat(pt_buf, buf);
      // }
      // webra_db_set_string("cam.dvabx.face.rule.R%d.Z%d.pt", pt_buf, ch, index_zone);
      webra_db_set_string("cam.dvabx.face.rule.R%d.Z%d.pt", webra_param_string("%d/%d/pt", ch, index_zone), ch, index_zone);

      // memset(grp_buf, 0x00, sizeof(grp_buf));
      // for(index_group = 0; index_group < MAX_GROUP; index_group++ ) {
      //   group_status = webra_param_boolean("%d/%d/group_act/%d", ch, index_zone, index_group);
      //   if(group_status) {
      //     strcat(grp_buf, "1");
      //   } else {
      //     strcat(grp_buf, "0");
      //   }
      // }
      // webra_db_set_string("cam.dvabx.face.rule.R%d.Z%d.grp_mask", grp_buf, ch, index_zone);

      webra_db_set_string("cam.dvabx.face.rule.R%d.Z%d.group_filter", webra_param_string("%d/%d/group_filter",ch, index_zone), ch, index_zone);
    }
    
    webra_db_set_boolean("cam.dvabx.face.opt.R%d.sw_obj_bb", webra_param_boolean("%d/sw_obj_bb", ch) , ch);
    webra_db_set_boolean("cam.dvabx.face.opt.R%d.sw_grp_name", webra_param_boolean("%d/sw_grp_name", ch) , ch);
    webra_db_set_boolean("cam.dvabx.face.opt.R%d.sw_rule", webra_param_boolean("%d/sw_rule", ch) , ch);
    webra_db_set_boolean("cam.dvabx.face.opt.R%d.sw_rule_name", webra_param_boolean("%d/sw_rule_name", ch) , ch);

    mask_ch |= (1<<ch);
  }

  g_message("%s, %d, sysdb_change:cam mask_ch:%d", __FUNCTION__, __LINE__, mask_ch);
  nf_notify_fire_params("sysdb_change", NF_SYSDB_CATE_CAM, mask_ch, SYSDB_SUB_CATE_CAM_AI, 0);

  return WEBRA_HOST_RETURN_SUCCESS;
}

// 둘 다 없어질 예정.
  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_lpr_config_func() {
  guint ch = 0;
  guint zone_cnt = 0;
  guint i = 0, j = 0, npts = 0;
  unsigned long group_mask = 0;
  gchar *pt, *ptx, *pty, *next_pt;
  gchar buf[256]; 

  memset(buf, 0x00, sizeof(buf));

  for(ch = 0; ch < WEBRA_FEATURE_CH; ch++ ) {
    zone_cnt = webra_db_get_uint("cam.dvabx.plateno.rule.R%d.ZCNT", ch);

    webra_return_uint("%d/zone_cnt", zone_cnt, ch);

    // rule
    for(i = 0; i < zone_cnt; i++) {
      webra_return_boolean("%d/%d/act", webra_db_get_boolean("cam.dvabx.plateno.rule.R%d.Z%d.act", ch, i), ch, i);
      webra_return_int("%d/%d/id", webra_db_get_int("cam.dvabx.plateno.rule.R%d.Z%d.id", ch, i), ch, i);
      webra_return_string("%d/%d/name", webra_db_get_string("cam.dvabx.plateno.rule.R%d.Z%d.name", ch, i), ch, i);
      webra_return_uint("%d/%d/type", webra_db_get_uint("cam.dvabx.plateno.rule.R%d.Z%d.type", ch, i), ch, i);
      npts = webra_db_get_uint("cam.dvabx.plateno.rule.R%d.Z%d.npts", ch, i);
      webra_return_uint("%d/%d/npts", npts, ch, i);
      webra_return_uint("%d/%d/d_color", webra_db_get_uint("cam.dvabx.plateno.rule.R%d.Z%d.d_color", ch, i), ch, i);
      webra_return_uint("%d/%d/threshold", webra_db_get_uint("cam.dvabx.plateno.rule.R%d.Z%d.threshold", ch, i), ch, i);
      webra_return_string("%d/%d/pt", webra_db_get_string("cam.dvabx.plateno.rule.R%d.Z%d.pt", ch, i), ch, i);

      // //pt
      // webra_return_string("%d/%d/pt/str", webra_db_get_string("cam.dvabx.plateno.rule.R%d.Z%d.pt", ch, i), ch, i);
      // memset(buf, 0x00, sizeof(buf));
      // snprintf(buf, sizeof(buf), "%s", webra_db_get_string("cam.dvabx.plateno.rule.R%d.Z%d.pt", ch, i));
      // pt = buf;
      // for(j = 0; j < npts; j++ ) {
      //   ptx = strtok_r(pt, " \t", &pt);
      //   if(!ptx) break;
      //   pty = strtok_r(pt, " \t", &pt);
      //   if(!pty) break;

      //   webra_return_uint("%d/%d/pt/%d/x", atoi(ptx), ch, i, j);
      //   webra_return_uint("%d/%d/pt/%d/y", atoi(pty), ch, i, j);
      // }


      // group_act
      webra_return_string("%d/%d/grp_mask", webra_db_get_string("cam.dvabx.plateno.rule.R%d.Z%d.grp_mask", ch, i), ch, i);
      memset(buf, 0x00, sizeof(buf));
      snprintf(buf, sizeof(buf), "%s", webra_db_get_string("cam.dvabx.plateno.rule.R%d.Z%d.grp_mask", ch, i));
      group_mask = strtoul(buf, NULL, 2);
      for(j = 0; j < MAX_GROUP; j++) {
        if(group_mask & ( 1 << (8-j) )) {
          webra_return_boolean("%d/%d/group_act/%d", TRUE, ch, i, j);
        } else {
          webra_return_boolean("%d/%d/group_act/%d", FALSE, ch, i, j);
        }
      }
    }

    // option
    // webra_return_uint("%d/zone_cnt", webra_db_get_uint("cam.dvabx.plateno.opt.RCNT", ch), ch);
    webra_return_boolean("%d/sw_obj_bb", webra_db_get_boolean("cam.dvabx.plateno.opt.R%d.sw_obj_bb", ch), ch);
    webra_return_boolean("%d/sw_grp_name", webra_db_get_boolean("cam.dvabx.plateno.opt.R%d.sw_grp_name", ch), ch);
    webra_return_boolean("%d/sw_rule", webra_db_get_boolean("cam.dvabx.plateno.opt.R%d.sw_rule", ch), ch);
    webra_return_boolean("%d/sw_rule_name", webra_db_get_boolean("cam.dvabx.plateno.opt.R%d.sw_rule_name", ch), ch);
    webra_return_boolean("%d/sw_plate_number", webra_db_get_boolean("cam.dvabx.plateno.opt.R%d.sw_plate_number", ch), ch);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_set_analysis_lpr_config_func() {
  guint ch=0, 
        index_string=0,
        index_zone=0,
        index_group=0,
        index_npts=0,
        max_zone=0,
        max_npts=0,
        ptx=0,
        pty=0;
        
  gchar buf[256],
        pt_buf[256],
        grp_buf[256];
  gboolean group_status = FALSE;
  unsigned long long mask_ch=0;
  
  memset(buf, 0x00, sizeof(buf));
  memset(pt_buf, 0x00, sizeof(pt_buf));
  memset(grp_buf, 0x00, sizeof(grp_buf));

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    max_zone = webra_db_get_uint("cam.dvabx.plateno.rule.R%d.ZCNT", ch);
    for(index_zone = 0; index_zone < max_zone; index_zone++ ) {
      webra_db_set_boolean("cam.dvabx.plateno.rule.R%d.Z%d.act", webra_param_boolean("%d/%d/act", ch, index_zone), ch, index_zone);
      webra_db_set_int("cam.dvabx.plateno.rule.R%d.Z%d.id", webra_param_int("%d/%d/id", ch, index_zone), ch, index_zone);
      webra_db_set_string("cam.dvabx.plateno.rule.R%d.Z%d.name", webra_param_string("%d/%d/name", ch, index_zone), ch, index_zone);
      webra_db_set_uint("cam.dvabx.plateno.rule.R%d.Z%d.type", webra_param_uint("%d/%d/type", ch, index_zone), ch, index_zone);
      webra_db_set_uint("cam.dvabx.plateno.rule.R%d.Z%d.npts", webra_param_uint("%d/%d/npts", ch, index_zone), ch, index_zone);
      webra_db_set_uint("cam.dvabx.plateno.rule.R%d.Z%d.d_color", webra_param_uint("%d/%d/d_color", ch, index_zone), ch, index_zone);
      webra_db_set_uint("cam.dvabx.plateno.rule.R%d.Z%d.threshold", webra_param_uint("%d/%d/threshold", ch, index_zone), ch, index_zone);


      // make pt
      // max_npts = webra_db_get_uint("cam.dvabx.plateno.rule.R%d.Z%d.npts", ch, index_zone);

      // memset(pt_buf, 0x00, sizeof(pt_buf));
      // for(index_npts = 0; index_npts < max_npts; index_npts++ ) {
      //   memset(buf, 0x00, sizeof(buf));
      //   ptx = webra_param_uint("%d/%d/pt/%d/x", ch, index_zone, index_npts);
      //   snprintf(buf, sizeof(buf), "%d", ptx);
      //   if(index_npts == 0) {
      //     // pt_str = buf;
      //     snprintf(pt_buf, sizeof(pt_buf), "%s", buf);
      //   } else {
      //     strcat(pt_buf, " ");
      //     strcat(pt_buf, buf);
      //   }
      //   strcat(pt_buf, " ");
      //   memset(buf, 0x00, sizeof(buf));
      //   pty = webra_param_uint("%d/%d/pt/%d/y", ch, index_zone, index_npts);
      //   snprintf(buf, sizeof(buf), "%d", pty);
      //   strcat(pt_buf, buf);
      // }
      // webra_db_set_string("cam.dvabx.plateno.rule.R%d.Z%d.pt", pt_buf, ch, index_zone);
      webra_db_set_string("cam.dvabx.plateno.rule.R%d.Z%d.pt", webra_param_string("%d/%d/pt", ch, index_zone), ch, index_zone);

      memset(grp_buf, 0x00, sizeof(grp_buf));
      for(index_group = 0; index_group < MAX_GROUP; index_group++ ) {
        group_status = webra_param_boolean("%d/%d/group_act/%d", ch, index_zone, index_group);
        if(group_status) {
          strcat(grp_buf, "1");
        } else {
          strcat(grp_buf, "0");
        }
      }
      webra_db_set_string("cam.dvabx.plateno.rule.R%d.Z%d.grp_mask", grp_buf, ch, index_zone);
    }
    
    webra_db_set_boolean("cam.dvabx.plateno.opt.R%d.sw_obj_bb", webra_param_boolean("%d/sw_obj_bb", ch) , ch);
    webra_db_set_boolean("cam.dvabx.plateno.opt.R%d.sw_grp_name", webra_param_boolean("%d/sw_grp_name", ch) , ch);
    webra_db_set_boolean("cam.dvabx.plateno.opt.R%d.sw_rule", webra_param_boolean("%d/sw_rule", ch) , ch);
    webra_db_set_boolean("cam.dvabx.plateno.opt.R%d.sw_rule_name", webra_param_boolean("%d/sw_rule_name", ch) , ch);
    webra_db_set_boolean("cam.dvabx.plateno.opt.R%d.sw_plate_number", webra_param_boolean("%d/sw_plate_number", ch), ch);

    mask_ch |= (1<<ch);
  }

  g_message("sysdb_change:cam mask_ch:%d", mask_ch);
  nf_notify_fire_params("sysdb_change", NF_SYSDB_CATE_CAM, mask_ch, SYSDB_SUB_CATE_CAM_AI, 0);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_aibox_fr_group_list_func() {
  fr_group_info *group_info = 0;
  guint aibox_ip = 0,
        analysis_type = 0,
        ch = 0;
  gint size = 0,
       i = 0;

  ch = webra_param_uint("ch");
  analysis_type = _get_analysis_type(ch);

  aibox_ip = webra_param_uint("addr");

  if(aibox_ip == 0) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }


  // Default : All
  webra_return_int("current_ch/group_list/%d/id", AIBOX_GROUP_SERACH_ALL, 0);
  webra_return_string("current_ch/group_list/%d/name", "All Groups", 0);
  webra_return_int("current_ch/group_list/%d/face_count", 0, 0);
  webra_return_boolean("current_ch/group_list/%d/is_default_option", TRUE, 0);

  if(analysis_type == ANALYSIS_AI_BOX) {
    group_info = nf_api_fr_group_list_get(aibox_ip, &size);
  } else if(analysis_type == ANALYSIS_AI_CAMERA) {
    group_info = nf_api_aicam_fr_group_list_get(ch, &size);
  } else {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  for(i = 0; i < size; i++) {
    webra_return_uint("current_ch/group_list/%d/id", group_info[i].id, i+1);
    webra_return_string("current_ch/group_list/%d/name", group_info[i].name, i+1);
    webra_return_uint("current_ch/group_list/%d/face_count", group_info[i].face_count, i+1);
  }
  // Default : Unassigned
  webra_return_int("current_ch/group_list/%d/id", AIBOX_GROUP_SERACH_UNASSIGNED, size+1);
  webra_return_string("current_ch/group_list/%d/name", "Unassigned", size+1);
  webra_return_int("current_ch/group_list/%d/face_count", 0, size+1);
  webra_return_boolean("current_ch/group_list/%d/is_default_option", TRUE, size+1);
  
  webra_return_uint("current_ch/group_list/size", size+2);

  if(group_info) free(group_info);
  group_info = 0;

  return WEBRA_HOST_RETURN_SUCCESS;
}


WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_aibox_fr_face_list_page_func() {
  face_info* fr_info_list = NULL;
  fr_group_info *group_list = NULL;
  fr_db_search_option search_option = {0,};
  GTimeVal timestamp;

  guint size = 0, 
        ch = -1, 
        aibox_ip = 0,
        group_id = 0,
        page_index = 0,
        page_size = 0,
        max_page_num = 0,
        i = 0, j = 0;

    int ret = 0;

  ch = webra_param_uint("ch");
  aibox_ip = _get_aibox_ip_by_ch(ch);

  group_id = webra_param_uint("group_id");

  page_index = webra_param_uint("page_option/page_index");
  page_size = webra_param_uint("page_option/page_size");

  if ( page_size == PARAM_UINT_NOT_FOUND ){
      page_size = FR_PAGE_SIZE;
  }

  search_option.name = webra_param_string("search_option/name");
  search_option.memo = webra_param_string("search_option/memo");

  ret = nf_api_aibox_fr_face_list_get_paging(
        //input
        aibox_ip,  
        page_index,         //페이지 인덱스
        page_size,          //한번에 보여줄 페이지 크기

        //search option
        group_id,
        &search_option,

        //output
        &max_page_num,      
        &fr_info_list,
        &size); 

  if( ret == DLVA_API_RET_OK ){

      for( i = 0; i < size; i++ ){
        webra_return_uint(   "%d/id", (fr_info_list+i)->id, i );
        webra_return_string( "%d/name", (fr_info_list+i)->name, i );
        webra_return_string( "%d/image_url", (fr_info_list+i)->image_url, i );
        webra_return_string( "%d/memo", (fr_info_list+i)->memo, i );

        //not yet
        memset(&timestamp, 0x00, sizeof(GTimeVal));
        g_get_current_time(&timestamp);
        webra_return_uint( "%d/expired_date", timestamp.tv_sec, i );

        webra_return_uint( "%d/groups/size", (fr_info_list+i)->group_length, i , j );
        group_list = (fr_info_list+i)->group_list;
        for( j = 0 ; j < (fr_info_list+i)->group_length; j++ ){
          webra_return_uint( "%d/groups/%d/id", (group_list+j)->id, i , j );
          webra_return_string( "%d/groups/%d/name", (group_list+j)->name, i , j );
          webra_return_string( "%d/groups/%d/face_count", (group_list+j)->face_count, i , j );
        }
      }

      webra_return_uint("size", size);
      webra_return_uint("max_page_num", max_page_num);

      free_face_info_list( fr_info_list, size );

      webra_return_int("aibox_req_state", 0);

      return WEBRA_HOST_RETURN_SUCCESS;

    }else{
      webra_return_int("aibox_req_state", -1);

      return WEBRA_HOST_RETURN_INTERNEL_ERROR;

    }
}


void _set_image_data( jpeg_image_data *image_data , char* image_source){
  gchar *base64_img_data = NULL,
         *image_buff = NULL;
  
  base64_img_data = malloc(MAX_DATA_SIZE);
  memset(base64_img_data, 0x00, MAX_DATA_SIZE);
  
  image_buff = malloc(MAX_DATA_SIZE);
  memset(image_buff, 0x00, MAX_DATA_SIZE);
  
  sprintf(base64_img_data, "%s", image_source);

  image_data->size = base64_decode(base64_img_data, strlen(base64_img_data), image_buff);
  image_data->memory = image_buff;
  
  if( base64_img_data != NULL ) free(base64_img_data);
  
}
void
_make_param_to_face_info(face_info *fr_data , jpeg_image_data *image_data){
  // makeLpData start
  const int BUF_OF_LIST = 128;
  char** group_id_list = NULL;
  guint* group_id_list_int = malloc( sizeof(guint) * BUF_OF_LIST ), tmp = NULL;
  guint expired_date = 0,
        i = 0, k = 1;
        
  fr_data->id = webra_param_uint("id");
  if( fr_data->id == PARAM_UINT_NOT_FOUND ){
    fr_data->id = 0;
  }
  
  expired_date = webra_param_uint("expired_date");
  if( expired_date == PARAM_UINT_NOT_FOUND ){
    expired_date = 0;
  }

  _set_image_data( image_data, webra_param_string("image") );
  webra_param_string("name") != NULL ? snprintf( fr_data->name , sizeof(fr_data->name), "%s",   webra_param_string("name")  ) : _void();
  webra_param_string("memo")  != NULL ? snprintf( fr_data->memo , sizeof(fr_data->memo), "%s",    webra_param_string("memo")   ) : _void();
  
  group_id_list = g_strsplit(webra_param_string("group_id_list"), ",", -1 );
  
  for( i = 0; *(group_id_list+i) != NULL ; i++ ){
    
    if( i > (BUF_OF_LIST*k) ){
      tmp = malloc( sizeof(guint) * BUF_OF_LIST * (k+1) );
      memcpy( tmp, group_id_list_int , sizeof( sizeof(guint) * BUF_OF_LIST * k ) );
      free( group_id_list_int );
      group_id_list_int = tmp;
      k++;
    }
    *(group_id_list_int+i) = atoi(*(group_id_list+i));
  }
  
  fr_data->group_length = i;
  // fr_data->group_list = malloc( sizeof(lpr_group_info) * fr_data->group_length );
  
  #ifdef MAX_AIBOX_DB_GROUP_SIZE
    if ( fr_data->group_length > MAX_AIBOX_DB_GROUP_SIZE ) { fr_data->group_length = MAX_AIBOX_DB_GROUP_SIZE; } 
  #endif
  for( i = 0; i < fr_data->group_length; i++ ){
    fr_data->group_list[i].id = *(group_id_list_int+i);
  }
  
  // free
  if ( group_id_list != NULL ) g_strfreev(group_id_list);
  if ( group_id_list_int != NULL ) free(group_id_list_int);
  
  // makeLpData end
}
WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_aibox_fr_face_update_data_func(){
  face_info *fr_data = NULL;
  jpeg_image_data image_data = {0,};
  guint ch = 0,
        aibox_ip = 0;
  int ret_id = 0;

  
  ch = webra_param_uint("ch");
  aibox_ip = _get_aibox_ip_by_ch(ch);
  
  fr_data = malloc(sizeof(face_info));
  memset(fr_data, 0x00, sizeof(face_info));
  
  
  _make_param_to_face_info( fr_data , &image_data );

  ret_id = nf_api_aibox_fr_modify(aibox_ip, fr_data, &image_data);
  
  if ( image_data.memory != NULL ) free( image_data.memory );
  if ( fr_data != NULL ) free( fr_data );
  if( ret_id < DLVA_API_RET_OK ) { // DLVA_API_RET_OK == 0 , error case is minus
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }
  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_aibox_fr_face_list_func() {
  face_info *face_info = 0;
  gint face_cnt = 0;
  guint aibox_ip = 0,
        analysis_type = 0,
        ch = 0,
        i = 0,
        j = 0;
  
  ch = webra_param_uint("ch");
  analysis_type = _get_analysis_type(ch);

  aibox_ip = webra_param_uint("addr");

  if(analysis_type == ANALYSIS_AI_BOX) {
    face_info = aibox_fr_face_list_get(aibox_ip, &face_cnt);
  } else if(analysis_type == ANALYSIS_AI_CAMERA) {
    nf_api_aicam_fr_face_list_get(ch, &face_info, &face_cnt);
  } else {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  if(face_cnt < 0) return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  webra_return_int("face_list/aibox_face_cnt", face_cnt);

  if(face_cnt > 1000) {
    face_cnt = 1000;
  }
  webra_return_int("face_list/face_cnt", face_cnt);
  for(i = 0; i < face_cnt; i++ ) {
    webra_return_int("face_list/%d/id", face_info[i].id, i);
    webra_return_string("face_list/%d/name", face_info[i].name, i);
    webra_return_string("face_list/%d/memo", face_info[i].memo, i);
    webra_return_string("face_list/%d/image_url", face_info[i].image_url, i);
    webra_return_int("face_list/%d/group_cnt", face_info[i].group_length, i);
    for(j = 0; j < face_info[i].group_length; j++) {
      webra_return_int("face_list/%d/group_list/%d/id", face_info[i].group_list[j].id, i, j);
      webra_return_int("face_list/%d/group_list/%d/face_count", face_info[i].group_list[j].face_count, i, j);
      webra_return_string("face_list/%d/group_list/%d/name", face_info[i].group_list[j].name, i, j);
    }
  }

  if(face_info) free_face_info_list(face_info, face_cnt);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_aibox_fr_face_image_func() {
  jpeg_image_data image_info={0,};

  guint aibox_ip = 0,
        analysis_type = 0,
        ch = 0,
        j = 0;
  
  gchar base64_img_data[MAX_DATA_SIZE]={0,};
  face_info info = {0,};
  GTimeVal timestamp;

  ch = webra_param_uint("ch");
  aibox_ip = webra_param_uint("addr");
  info.id = webra_param_uint("id");

  analysis_type = _get_analysis_type(ch);

  if(analysis_type == ANALYSIS_AI_BOX) {
    
    nf_api_aibox_fr_get(aibox_ip, info.id, &info, &image_info);

  } else if(analysis_type == ANALYSIS_AI_CAMERA) {
    nf_api_aicam_fr_get(ch, info.id, &info, &image_info);
  } else {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }


  base64_encode(image_info.memory, image_info.size, base64_img_data);

  webra_return_string("face_image", base64_img_data);

  // one info data
  webra_return_uint(   "id", info.id );
  webra_return_string( "name", info.name );
  webra_return_string( "image_url", info.image_url );
  webra_return_string( "memo", info.memo );

  //not yet
  memset(&timestamp, 0x00, sizeof(GTimeVal));
  g_get_current_time(&timestamp);
  webra_return_uint( "expired_date", timestamp.tv_sec );

  webra_return_uint( "groups/size", info.group_length , j );
  for( j = 0 ; j < info.group_length; j++ ){
    webra_return_uint( "groups/%d/id", info.group_list[j].id , j );
    webra_return_string( "groups/%d/name", info.group_list[j].name , j );
    webra_return_string( "groups/%d/face_count", info.group_list[j].face_count , j );
  }
  
  if(image_info.memory) free(image_info.memory);

  return WEBRA_HOST_RETURN_SUCCESS;  
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_aibox_fr_face_add_func() {
  jpeg_image_data img_to_aibox;
  guint aibox_ip = 0,
        img_index = 0,
        analysis_type = 0,
        ch = 0,
        i = 0,
        group_cnt = 0;
  
  gchar img_data[MAX_DATA_SIZE];
  gchar base64_img_data[MAX_DATA_SIZE];
  gchar buf[256];
  gchar *name, *group_filter, *filter, *memo;
  gint *filter_id = 0;
  gint return_id = 0;
  
  memset(buf, 0x00, sizeof(buf));
  memset(img_data, 0x00, sizeof(img_data));
  memset(base64_img_data, 0x00, sizeof(base64_img_data));
  memset(&img_to_aibox, 0x00, sizeof(img_to_aibox));

  ch = webra_param_uint("ch");
  analysis_type = _get_analysis_type(ch);

  aibox_ip = webra_param_uint("addr");

  snprintf(base64_img_data, sizeof(base64_img_data), "%s", webra_param_string("image"));
  img_to_aibox.size = base64_decode(base64_img_data, strlen(base64_img_data), img_data);
  img_to_aibox.memory = img_data;

  group_cnt = webra_param_uint("group_cnt");
  filter_id = malloc(sizeof(gint) * group_cnt);

  snprintf(buf, sizeof(buf), "%s", webra_param_string("group_str"));

  group_filter = buf;
  for(i = 0; i < group_cnt; i++ ) {
    filter = strtok_r(group_filter, ",", &group_filter);
    if(!filter) break;

    filter_id[i] = atoi(filter);
    g_message("filter : %s", filter);
    g_message("filter_id[%d] : %d", i, filter_id[i]);
  }

  name = webra_param_string("name");
  memo = webra_param_string("memo");

  if(analysis_type == ANALYSIS_AI_BOX) {
    return_id =  nf_api_fr_face_add(aibox_ip, img_to_aibox, name, filter_id, group_cnt);
  } else if(analysis_type == ANALYSIS_AI_CAMERA) {
    return_id = nf_api_aicam_fr_face_modify(ch, img_to_aibox, name, filter_id);
  } else {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  free(filter_id);

  if(return_id == 0) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  } else {
    webra_return_int("img_index", return_id);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_aibox_fr_face_delete_func() {
  guint aibox_ip = 0,
        face_id = 0,
        analysis_type = 0,
        ch = 0;
  gint ret = 0;
  

  ch = webra_param_uint("ch");
  analysis_type = _get_analysis_type(ch);

  aibox_ip = webra_param_uint("addr");

  face_id = webra_param_uint("face_id");

  if(analysis_type == ANALYSIS_AI_BOX) {
    ret = aibox_fr_face_delete(aibox_ip, face_id);
  } else if(analysis_type == ANALYSIS_AI_CAMERA) {
    ret = aicam_fr_face_delete(ch, face_id);
  } else {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  if(!ret) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_aibox_fr_face_modify_func() {
  jpeg_image_data img_to_aibox;
  guint aibox_ip = 0,
        face_id = 0,
        analysis_type = 0,
        ch = 0;
  gint ret = 0;
  
  gchar img_data[MAX_DATA_SIZE];
  gchar base64_img_data[MAX_DATA_SIZE];
  gchar *name;
  
  memset(img_data, 0x00, sizeof(img_data));
  memset(base64_img_data, 0x00, sizeof(base64_img_data));
  memset(&img_to_aibox, 0x00, sizeof(img_to_aibox));

  ch = webra_param_uint("ch");
  analysis_type = _get_analysis_type(ch);

  aibox_ip = webra_param_uint("addr");

  snprintf(base64_img_data, sizeof(base64_img_data), "%s", webra_param_string("image"));
  img_to_aibox.size = base64_decode(base64_img_data, strlen(base64_img_data), img_data);
  img_to_aibox.memory = img_data;

  name = webra_param_string("name");
  face_id = webra_param_uint("face_id");

  if(analysis_type == ANALYSIS_AI_BOX) {
    ret = nf_api_fr_face_modify(aibox_ip, img_to_aibox, name, face_id);
  } else if(analysis_type == ANALYSIS_AI_CAMERA) {
    ret = nf_api_aicam_fr_face_modify(ch, img_to_aibox, name, face_id);
  } else {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  if(ret < 0) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  } 

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_aibox_fr_group_add_func() {
  guint aibox_ip = 0;
  gint ret = 0;
  gchar *group_name;

  aibox_ip = webra_param_uint("addr");
  group_name = webra_param_string("name");

  ret = nf_api_fr_group_add(aibox_ip, group_name);
  if(ret <= 0) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  } else {
    webra_return_uint("group_id", ret);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_aibox_fr_group_delete_func() {
  guint aibox_ip = 0,
        group_id = 0;
  gint ret = 0;

  aibox_ip = webra_param_uint("addr");
  group_id = webra_param_uint("group_id");

  ret = aibox_fr_group_delete(aibox_ip, group_id);
  if(!ret) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_aibox_aibox_login_check_func() {
  guint aibox_ip = 0,
        ch = 0,
        target_ch = -1;
  gint ret = 0;
  gchar *id, *pw, mac[128] = {0,};
  
  target_ch = webra_param_uint("ch");
  aibox_ip = _get_aibox_ip_by_ch( target_ch );
  snprintf( mac, sizeof( mac ), "%s", webra_db_get_string("cam.ai_box.A%d.mac", target_ch ) ) ;
  id = webra_param_string("id");
  pw = webra_param_string("pw");

  ret = nf_api_aibox_login_check(aibox_ip, id, pw);

  if(ret < 0) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  } else {
    for(ch = 0; ch < WEBRA_FEATURE_CH; ch++) {
      if( ( strcmp( mac , webra_db_get_string("cam.ai_box.A%d.mac", ch ) ) == 0 ) ) {
        webra_db_set_string("cam.ai_box.A%d.id", id, ch);
        webra_db_set_string("cam.ai_box.A%d.pass", pw, ch);
      }
    }
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_aibox_fr_group_bind_func() {
  guint aibox_ip = 0,
        face_id = 0,
        group_cnt = 0,
        i = 0;
  gint ret = 0;
  
  char **group_list = NULL;

  aibox_ip = webra_param_uint("addr");
  face_id = webra_param_uint("face_id");
  group_list = g_strsplit( webra_param_string("bind_group_str") , ",", -1 );

  for( ; *(group_list+i) != NULL ; i++ ) {

    nf_api_fr_face_group_bind(aibox_ip, face_id, atoi(*(group_list+i)));
  }

  g_strfreev(group_list);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_aibox_fr_group_unbind_func() {
  guint aibox_ip = 0,
        face_id = 0,
        group_cnt = 0,
        i = 0;
  gint ret = 0;
  char **group_list = NULL;

  aibox_ip = webra_param_uint("addr");
  face_id = webra_param_uint("face_id");
  group_list = g_strsplit( webra_param_string("unbind_group_str") , ",", -1 );

  for( ; *(group_list+i) != NULL ; i++ ) {

    nf_api_fr_face_group_unbind(aibox_ip, face_id, atoi(*(group_list+i)));

  }
  g_strfreev(group_list);

  return WEBRA_HOST_RETURN_SUCCESS;
}

WEBRA_HOST_RETURN_CODE 
webra_api_camera_analysis_lpr_get_groups_func() {
  int i = 0;
  lpr_group_info* lpr_group_list = NULL;
  lpr_group_info group = {0,};
  guint ch = webra_param_uint("ch"),
        size = 0;

  nf_api_lpr_group_list_get( _get_aibox_ip_by_ch(ch), 
                            &lpr_group_list,
                            &size);

  // Default : All
  webra_return_string("%d/name", "All Groups", 0);
  webra_return_string("%d/memo", "", 0);
  webra_return_int("%d/id", AIBOX_GROUP_SERACH_ALL, 0);
  webra_return_boolean("%d/is_default_option", TRUE, 0);

  for( i = 0 ; i < size ; i ++ ){
    group = *(lpr_group_list+i);
    webra_return_string("%d/name", group.name, i+1);
    webra_return_string("%d/memo", group.memo, i+1);
    webra_return_int("%d/id", group.id, i+1);
  }

  // Default : Unassigned
  webra_return_string("%d/name", "Unassigned", size+1);
  webra_return_string("%d/memo", "", size+1);
  webra_return_int("%d/id", AIBOX_GROUP_SERACH_UNASSIGNED, size+1);
  webra_return_boolean("%d/is_default_option", TRUE, size+1);

  webra_return_uint("size", size+2);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE 
webra_api_camera_get_analysis_lpr_delete_group_func(){
  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE 
webra_api_camera_get_analysis_lpr_add_group_func(){
  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE 
webra_api_camera_get_analysis_lpr_get_groups_func() { 
  int i = 0;
  lpr_group_info* lpr_group_list = NULL;
  lpr_group_info group = {0,};
  guint ch = webra_param_uint("ch"),
        size = 0;

  nf_api_lpr_group_list_get( _get_aibox_ip_by_ch(ch), 
                            &lpr_group_list,
                            &size);

  for( i = 0 ; i < size ; i ++ ){
    group = *(lpr_group_list+i);
    webra_return_string("lpr_group_name_%d", group.name, i);
  }
  // Default : Unassigned
  webra_return_string("lpr_group_name_%d", "Unassgined", size);

  webra_return_uint("size", size+1);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_lpr_update_group_func() {

  /*
    // from Aibox pseudo
    lpr_group_struct group = {0,};
    guint  i = 0;

    group.id = webra_param_uint("id");
    snpintf(group.name, sizeof(group.name), "%s", webra_param_string("name"));
    snpintf(group.memo, sizeof(group.memo), "%s", webra_param_string("memo"));
    

    webra_return_uint("result", nf_lpr_group_update(&group));

  */


  guint group_id = 0,
        i = 0,
        ret = 0;
  gchar *group_name;

  for(i = 0; i < 8; i++) {
    group_id = webra_param_uint("group_id%d", i);
    group_name = webra_param_string("group_name%d", i);
    nf_sql_update_lpr_group_name_from_id(group_id, group_name);
  }
  
  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_lpr_get_data_func() {

    // from Aibox pseudo
    lp_info* lp_info_list = NULL;
    lpr_group_info *group_list = NULL;
    lpr_db_search_option lp_search_option = {0,};
    GTimeVal timestamp;

    guint size = 0, 
          ch = -1, 
          aibox_ip = 0,
          group_id = 0,
          page_index = 0,
          page_size = 0,
          max_page_num = 0,
          i = 0, j = 0;

    int ret = 0;

    ch = webra_param_uint("ch");
    aibox_ip = _get_aibox_ip_by_ch(ch);
    group_id = webra_param_uint("group_id");
    page_index = webra_param_uint("page_option/page_index");

    

    //make option
    page_size = webra_param_uint("page_option/page_size");

    if ( page_size == PARAM_UINT_NOT_FOUND ){
      page_size = LPR_PAGE_SIZE;
    }

    //search option
    lp_search_option.memo = webra_param_string("search_option/memo");
    lp_search_option.name = webra_param_string("search_option/owner");
    lp_search_option.phone = webra_param_string("search_option/phone");
    lp_search_option.plate = webra_param_string("search_option/plate_number");

    ret = nf_api_aibox_lpr_list_get(
        //input
        aibox_ip,  
        page_index,         //페이지 인덱스
        page_size,          //한번에 보여줄 페이지 크기

        //search option
        group_id,
        &lp_search_option,

        //output
        &max_page_num,      
        &lp_info_list,
        &size); 
        
    
    if( ret == DLVA_API_RET_OK ){

      for( i = 0; i < size; i++ ){
        webra_return_uint(   "%d/id", (lp_info_list+i)->id, i );
        webra_return_string( "%d/lp_text", (lp_info_list+i)->plate, i );
        webra_return_string( "%d/phone", (lp_info_list+i)->phone, i );
        webra_return_string( "%d/owner", (lp_info_list+i)->name, i );
        webra_return_string( "%d/memo", (lp_info_list+i)->memo, i );

        //not yet
        memset(&timestamp, 0x00, sizeof(GTimeVal));
        g_get_current_time(&timestamp);
        webra_return_uint( "%d/expired_date", timestamp.tv_sec, i );

        webra_return_uint( "%d/groups/size", (lp_info_list+i)->group_length, i , j );
        group_list = (lp_info_list+i)->group_list;
        for( j = 0 ; j < (lp_info_list+i)->group_length; j++ ){
          webra_return_uint( "%d/groups/%d/id", (group_list+j)->id, i , j );
          webra_return_string( "%d/groups/%d/name", (group_list+j)->name, i , j );
          webra_return_string( "%d/groups/%d/memo", (group_list+j)->memo, i , j );
        }
      }
      webra_return_uint("size", size);
      webra_return_uint("max_page_num", max_page_num);

      free_lp_info_list( lp_info_list, size );

      webra_return_uint("aibox_req_state", 0);

      return WEBRA_HOST_RETURN_SUCCESS;

    }else{
      webra_return_uint("aibox_req_state", -1);

      return WEBRA_HOST_RETURN_INTERNEL_ERROR;
    }
}


WEBRA_HOST_RETURN_CODE
webra_api_camera_set_analysis_lpr_add_group_func(){
  guint ch = 0, aibox_ip = 0;
  int ret_id = 0;
  char* group_name = NULL;

  ch = webra_param_uint("ch");
  group_name = webra_param_string("group_name");

  aibox_ip = _get_aibox_ip_by_ch(ch);

  ret_id = nf_api_lpr_group_add( aibox_ip, group_name );

  if( ret_id == 0 ){
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

void
_make_param_to_lp_info(lp_info *lp_data){
  // makeLpData start
  const int BUF_OF_LIST = 128;
  char** group_id_list = NULL;
  guint* group_id_list_int = malloc( sizeof(guint) * BUF_OF_LIST ), tmp = NULL;
  guint expired_date = 0,
        i = 0, k = 1;

  lp_data->id = webra_param_uint("id");
  if( lp_data->id == PARAM_UINT_NOT_FOUND ){
    lp_data->id = 0;
  }

  expired_date = webra_param_uint("expired_date");
  if( expired_date == PARAM_UINT_NOT_FOUND ){
    expired_date = 0;
  }

  webra_param_string("text")  != NULL ? snprintf( lp_data->plate , sizeof(lp_data->plate), "%s",  webra_param_string("text")   ) : _void(); 
  webra_param_string("phone")     != NULL ? snprintf( lp_data->phone , sizeof(lp_data->phone), "%s",    webra_param_string("phone")      ) : _void();
  webra_param_string("owner") != NULL ? snprintf( lp_data->name , sizeof(lp_data->name), "%s",   webra_param_string("owner")  ) : _void();
  webra_param_string("memo")  != NULL ? snprintf( lp_data->memo , sizeof(lp_data->memo), "%s",    webra_param_string("memo")   ) : _void();
  

  group_id_list = g_strsplit(webra_param_string("group_id_list"), ",", -1 );
  
  for( i = 0; *(group_id_list+i) != NULL ; i++ ){
    
    if( i > (BUF_OF_LIST*k) ){
      
      tmp = malloc( sizeof(guint) * BUF_OF_LIST * (k+1) );
      memcpy( tmp, group_id_list_int , sizeof( sizeof(guint) * BUF_OF_LIST * k ) );
      free( group_id_list_int );
      group_id_list_int = tmp;
      k++;
    }
    *(group_id_list_int+i) = atoi(*(group_id_list+i));
  }
  
  lp_data->group_length = i;
  // lp_data->group_list = malloc( sizeof(lpr_group_info) * lp_data->group_length );

  #ifdef MAX_AIBOX_DB_GROUP_SIZE
    if ( lp_data->group_length > MAX_AIBOX_DB_GROUP_SIZE ) { lp_data->group_length = MAX_AIBOX_DB_GROUP_SIZE; }
  #endif
    
  for( i = 0; i < lp_data->group_length; i++ ){
    lp_data->group_list[i].id = *(group_id_list_int+i);
  }
  
  // free
  if ( group_id_list != NULL ) g_strfreev(group_id_list);
  if ( group_id_list_int != NULL ) free(group_id_list_int);
  
  // makeLpData end
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_lpr_insert_data_func() {
  lp_info *lp_data = malloc(sizeof(lp_info));
  guint ch = 0,
        aibox_ip = 0;
  int ret_id = 0;

  ch = webra_param_uint("ch");
  aibox_ip = _get_aibox_ip_by_ch(ch);

  memset(lp_data, 0x00, sizeof(lp_info));
  
  _make_param_to_lp_info( lp_data );

  // add
  ret_id = nf_api_lpr_add(aibox_ip, lp_data);
  if ( lp_data != NULL ) free_lp_info( lp_data );

  if( ret_id < DLVA_API_RET_OK ) { // DLVA_API_RET_OK == 0 , error case is minus
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_lpr_update_data_func() {
  lp_info *lp_data = malloc(sizeof(lp_info));
  guint ch = 0,
        aibox_ip = 0;
  int ret_id = 0;

  ch = webra_param_uint("ch");
  aibox_ip = _get_aibox_ip_by_ch(ch);

  memset(lp_data, 0x00, sizeof(lp_info));
  
  _make_param_to_lp_info( lp_data );

  // add
  ret_id = nf_api_lpr_modify(aibox_ip, lp_data);
  //if ( lp_data != NULL ) free_lp_info( lp_data );

  if( ret_id < DLVA_API_RET_OK ) { // DLVA_API_RET_OK == 0 , error case is minus
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_lpr_delete_data_func() {

  guint ch = 0,
        aibox_ip = 0,
        lp_id = 0;
  int ret_id = 0;

  ch = webra_param_uint("ch");
  aibox_ip = _get_aibox_ip_by_ch(ch);
  lp_id = webra_param_uint("id");

  // del
  ret_id = aibox_lpr_delete(aibox_ip, lp_id);

  if( ret_id < DLVA_API_RET_OK ) { // DLVA_API_RET_OK == 0 , error case is minus
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_lpr_delete_all_func() {
  guint ch = 0,
        aibox_ip = 0;
  int ret_id = 0;

  ch = webra_param_uint("ch");
  aibox_ip = _get_aibox_ip_by_ch(ch);

  // del all
  ret_id = nf_api_aibox_lpr_delete_all(aibox_ip);

  if( ret_id < DLVA_API_RET_OK ) { // DLVA_API_RET_OK == 0 , error case is minus
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

WEBRA_HOST_RETURN_CODE
webra_api_analysis_get_nvr_owner_func(){
  gchar nvr_owner[32];

  memset(nvr_owner, 0x00, sizeof(nvr_owner));

  nf_api_get_nvr_owner(nvr_owner);
  
  webra_return_string("nvr_owner", nvr_owner);
    

  return WEBRA_HOST_RETURN_SUCCESS;
}


WEBRA_HOST_RETURN_CODE
webra_api_analysis_get_aibox_connection_info_func(char *result){
  guint status = 0,  i = 0;

  char mac[32] = {0,}, host_url[128] = {0,}, inner_ip[16] = {0,};

  for(i = 0; i < WEBRA_MAX_CHANNEL; i++ ){
    
    memset(host_url, 0x00, sizeof(host_url));
    memset(inner_ip, 0x00, sizeof(inner_ip));
    
    status = nf_api_get_aibox_connection_status(i);

    switch( status ){
      case NF_AIBOX_CONFIG_OFF :
      case NF_AIBOX_CONFIG_ON :  
      case NF_AIBOX_CONN_FAILED : 
        break;
      case NF_AIBOX_STREAM_CONN_FAILED :
      case NF_AIBOX_CONNECTING : 
      case NF_AIBOX_CONN_SUCCESS :
        nf_api_get_aibox_url(i, host_url);
        break;
    }

    snprintf(mac, sizeof(mac), "%s", webra_db_get_string("cam.ai_box.A%d.mac", i));
    _ip_value_uint_to_str( webra_db_get_uint("cam.ai_box.A%d.addr", i), inner_ip);

    webra_return_string("%d/mac", mac, i);
    webra_return_string("%d/host_url", host_url, i);
    webra_return_string("%d/inner_ip", inner_ip, i);
    
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}



WEBRA_HOST_RETURN_CODE
webra_api_analysis_get_nvr_support_algorithm_func(char *result){
  char buff[128] = {0,};

  snprintf(buff, sizeof(buff), "%s", webra_db_get_string("sys.info.vendor"));

  webra_return_string("%d", "", 0);
  webra_return_string("%d", "mot", 1);

  if( strcmp( buff, "VIDECON" ) != 0 ){
    // webra_return_string("%d", "fr", 2);
    // webra_return_string("%d", "lpr", 3);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}


WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_lpr_get_bulk_csv_format_func(char *result){
  int i = 0 ;
  char* langauge = webra_param_string("langauge");

  //dummy
  for( i = 0 ; i < 5 ; i++ ){
    webra_return_string("%d/A", "NAME",i);
    webra_return_string("%d/B", "PLATE",i);
    webra_return_string("%d/C", "PHONE",i);
    webra_return_string("%d/D", "MEMO",i);
    webra_return_string("%d/E", "GROUP",i);
  }

  webra_return_int("size", i);

  return WEBRA_HOST_RETURN_SUCCESS;
}


WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_lpr_bulk_upload_func(char *result){
  guint ch = webra_param_uint("ch");
  int ret = 0;
  char* filepath = webra_param_string("filepath");

  ret = nf_api_lpr_bulk_upload( _get_aibox_ip_by_ch(ch), filepath );

  g_message("[%s][%d] return value : %d", __FUNCTION__, __LINE__, ret);

  if( ret < DLVA_API_RET_OK ) { // DLVA_API_RET_OK == 0 , error case is minus
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_lpr_get_trigger_list_func(char *result){
  return WEBRA_HOST_RETURN_SUCCESS;
}

WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_lpr_get_rule_func(char *result){
  guint ch = webra_param_uint("ch");
  lpr_rule lpr_rule_info = {0,};
  int i = 0 , j = 0;
  int ret = 0;

  //something get

  //dummy
  sprintf( lpr_rule_info.name , "%s", "TEST LPR" );
  lpr_rule_info.rmode = LPR_EVT_MODE_ALL;
  lpr_rule_info.zone_size = 4;
  lpr_rule_info.zone[0].x = 0.1f;
  lpr_rule_info.zone[0].y = 0.1f;

  lpr_rule_info.zone[1].x = 0.2f;
  lpr_rule_info.zone[1].y = 0.1f;

  lpr_rule_info.zone[2].x = 0.2f;
  lpr_rule_info.zone[2].y = 0.2f;

  lpr_rule_info.zone[3].x = 0.1f;
  lpr_rule_info.zone[3].y = 0.2f;
  //dummy

  webra_return_string("name", lpr_rule_info.name);

  webra_return_int("mode_list/size", 3);

  webra_return_int("mode_list/%d/value", LPR_EVT_MODE_ALL, 0);
  webra_return_string("mode_list/%d/name", "all", 0);

  webra_return_int("mode_list/%d/value", LPR_EVT_MODE_IN_GROUP, 1);
  webra_return_string("mode_list/%d/name", "ingroup", 1);

  webra_return_int("mode_list/%d/value", LPR_EVT_MODE_UNREGISTER, 2);
  webra_return_string("mode_list/%d/name", "unregi", 2);

  webra_return_int("mode/value", lpr_rule_info.rmode);
  switch( lpr_rule_info.rmode ){
    case LPR_EVT_MODE_ALL : 
      webra_return_string("mode/name","all");
      break;
    case LPR_EVT_MODE_IN_GROUP : 
      webra_return_string("mode/name","ingroup");
      break;
    case LPR_EVT_MODE_UNREGISTER : 
      webra_return_string("mode/name","unregi");
      break;
  }

  webra_return_int("selected_group_id/size", lpr_rule_info.group_size);
  for( i=0 ; i < lpr_rule_info.group_size; i++ ){
    webra_return_int("selected_group_id/%d", lpr_rule_info.group_id_list[i], i);
  }

  webra_return_int("zone/size", lpr_rule_info.zone_size);
  for( i=0 ; i < lpr_rule_info.zone_size; i++ ){
    webra_return_real("zone/%d/x", lpr_rule_info.zone[i].x, i);
    webra_return_real("zone/%d/y", lpr_rule_info.zone[i].y, i);
  }
  
  if( ret < DLVA_API_RET_OK ) { // DLVA_API_RET_OK == 0 , error case is minus
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

int
_make_param_to_lpr_rule_info( lpr_rule *lpr_rule_info, guint ch ){
  
  gchar **point_list = NULL, **point = NULL, **group_list = NULL;
  char * name = NULL, * points = NULL, * group_id_list = NULL;
  int size = 0 ;
  gboolean ret = TRUE;

  lpr_rule_info->ch = ch;
  lpr_rule_info->aibox_ch = webra_param_int( "aibox_ch" );
  lpr_rule_info->rmode = webra_param_int( "mode" );

  name = webra_param_string( "name" );
  points = webra_param_string("points");
  group_id_list = webra_param_string("group_id_list");

  if(  name != NULL ){
    snprintf( lpr_rule_info->name, sizeof( lpr_rule_info->name ), "%s", name );
  }

  if( points != NULL && ret ){
    point_list = g_strsplit( points, ",", -1 );
    for( size = 0 ; *(point_list+size) != NULL; size++ ){
      
      if( size == MAX_AIBOX_DB_ZONE_SIZE ){
        ret = FALSE;
        break;
      }  

      point = g_strsplit( *(point_list+size), " ", -1 );
      if ( point[0] != NULL && point[1] != NULL ){
        lpr_rule_info->zone[size].x = atof(point[0]);
        lpr_rule_info->zone[size].y = atof(point[1]);
      }else{
        ret = FALSE;
        break;
      };
      if( point != NULL ) g_strfreev(point);
    }
    lpr_rule_info->zone_size = size;
  }

  if( group_id_list != NULL && ret ){
    group_list = g_strsplit( group_id_list, ",", -1 );
    for(  size = 0 ; *(group_list+size) != NULL; size++ ){
      if( size == MAX_AIBOX_DB_GROUP_SIZE ){
        ret = FALSE;
        break;
      } 
      lpr_rule_info->group_id_list[size] = atoi(*(group_list+size));
    }
    lpr_rule_info->group_size = size;
  }

  if( point != NULL ) g_strfreev(point);
  if( group_list != NULL ) g_strfreev(group_list);
  if( point_list != NULL ) g_strfreev(point_list);

  return ret;

}

WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_lpr_add_rule_func(char *result){
  
  lpr_rule lpr_rule_info = {0,};
  int ret = 0;
  guint ch = webra_param_uint("ch");
  guint aibox_ip = _get_aibox_ip_by_ch(ch);

  if ( _make_param_to_lpr_rule_info( &lpr_rule_info, ch ) == FALSE ){
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }
  
  // ret = nf_api_add_lpr_rule( aibox_ip , &lpr_rule_info );
  ret = DLVA_API_RET_OK;
  
  if( ret < DLVA_API_RET_OK ) { // DLVA_API_RET_OK == 0 , error case is minus
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_lpr_modify_rule_func(char *result){
  
  lpr_rule lpr_rule_info = {0,};
  int ret = 0;
  guint ch = webra_param_uint("ch");
  guint aibox_ip = _get_aibox_ip_by_ch(ch);

  if ( _make_param_to_lpr_rule_info( &lpr_rule_info, ch ) == FALSE ){
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }
  
  // ret = nf_api_modify_lpr_rule( aibox_ip , &lpr_rule_info );
  ret = DLVA_API_RET_OK;

  if( ret < DLVA_API_RET_OK ) { // DLVA_API_RET_OK == 0 , error case is minus
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_lpr_delete_rule_func(char *result){
  //int nf_api_delete_lpr_rule(unsigned int aibox_ip, int trigger_id, const char *name)
  lpr_rule lpr_rule_info = {0,};
  int ret = 0;
  guint ch = webra_param_uint("ch");
  guint aibox_ip = _get_aibox_ip_by_ch(ch);
  int trigger_id = -1;

  if ( _make_param_to_lpr_rule_info( &lpr_rule_info, ch ) == FALSE ){
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }
  
  // ret = nf_api_delete_lpr_rule( aibox_ip , trigger_id, lpr_rule_info.name );
  ret = DLVA_API_RET_OK;

  if( ret < DLVA_API_RET_OK ) { // DLVA_API_RET_OK == 0 , error case is minus
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_fr_get_rule_func(char *result){
  guint ch = webra_param_uint("ch");
  int ret = 0;

  if( ret < DLVA_API_RET_OK ) { // DLVA_API_RET_OK == 0 , error case is minus
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

WEBRA_HOST_RETURN_CODE
webra_api_camera_analysis_fr_set_rule_func(char *result){
  guint ch = webra_param_uint("ch");
  int ret = 0;
  
  if( ret < DLVA_API_RET_OK ) { // DLVA_API_RET_OK == 0 , error case is minus
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

WEBRA_HOST_RETURN_CODE
webra_api_camera_set_embedded_mode_func() {
  gint cur_ch = webra_param_int("cur_ch");
  gint prev_ch = webra_param_int("prev_ch");

  if( prev_ch > -1 ) {
    nf_ipcam_set_embedded_osd_mode(prev_ch, 1); // 1: embedded mode rollback
  }
  
  if( cur_ch > -1 ) {
    nf_ipcam_set_embedded_osd_mode(cur_ch, 0); // 0: embedded mode off
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

WEBRA_HOST_RETURN_CODE
webra_api_camera_sync_analysis_ipcam_func() {
  guint ch = 0;
  gint type = 0;

  for( ch = 0; ch < WEBRA_FEATURE_CH; ch++ ) {
    type = nf_ipcam_get_cam_ai_type(ch);

    if( type == CAM_AI_TYPE_CLAIR2 ) {
      nf_ipcam_get_embedded_osd(ch);
      nf_ipcam_get_ai_rule_engine(ch);
    }
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}
