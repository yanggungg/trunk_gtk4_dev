#include "webra_host.h"
#include "webra_host_api.h"
#include "scm.h"

#if WEBRA_FEATURE_PRODUCT == PRODUCT_NVR
#include "nf_api_openmode.h"
#include "nf_api_live.h"
#endif //WEBRA_FEATURE_PRODUCT == PRODUCT_NVR
/*----------------*/
/* OPENMODE start */
// defined as enum in nf_api_openmode.h
//
#if WEBRA_FEATURE_OPENMODE == TRUE
#ifndef WEBBASE_DATA_BUFF
#define WEBBASE_DATA_BUFF            (1024*64)*2
#endif

typedef struct _WEBBASE_OpenmodeDeviceListInfo WEBBASE_OpenmodeDeviceListInfo;
struct _WEBBASE_OpenmodeDeviceListInfo
{
  gint assigned_cnt;
  gint entry_cnt;
  gint recognized_cnt;
  gint setup_needed_cnt;

  gint reserved;
};

typedef struct _WEBBASE_OpenmodeCamInfo WEBBASE_OpenmodeCamInfo;
struct _WEBBASE_OpenmodeCamInfo {
  gint index;
  gint state;

  gint ch;
  guint xid;

  gchar hostname[256];
  gchar gwstr[16];
  gchar maskstr[16];
  gchar dns1str[16];
  gchar dns2str[16];
  gchar eth_dev[16];

  gint is_dhcp;
  guint ipaddr;
  guint gw;
  guint mask;
  guint dns1;
  guint dns2;
  gint http_port;
  gint rtsp_port;
  guchar macaddr[8];

  gint ipaddr_pri;

  gchar model[64];
  gchar model_std[64];
  gchar firmware_version[64];
  gchar firmware_version2[64];
  gchar vendor[64];
  gchar sdkver[64];

  gchar tail[256];
  gchar media_xaddr[256];
  gchar token[64];

  gchar u[64];
  gchar p[64];

  gint auth;
  gint use_ssl;
  gchar u_done[64];
  gchar p_done[64];

  gchar preview_rtsp[256];

  /* virtual camera */ 
  guint virtual_camera; 
  guint vcam_cnt; 
  gchar vcam_rtsp_addr[2][256];
  guint vcam_audio_flag; 
  
  gchar zoom_module_name[64];
  gchar zoom_module_fwver[64];

  gchar capa_version[16];
}; // _NFOpenmodeCamInfo


typedef struct _WEBBASE_OpenmodeDeviceList WEBBASE_OpenmodeDeviceList;
struct _WEBBASE_OpenmodeDeviceList {
  WEBBASE_OpenmodeDeviceListInfo listinfo;
  WEBBASE_OpenmodeCamInfo *camInfo;
};

typedef struct _WEB_CAMERA_OPENMODE_API_PARAM_T {
  gint  index;
  gint  ch;
  gchar host[256];
  gint  port;
  gchar p[64];
  gchar u[64];
  gint  result;
} WEB_CAMERA_OPENMODE_API_PARAM;

typedef struct _WEB_CAMERA_OPENMODE_NETWORK_INFO_T {
  gint  index;

  gint  is_dhcp;
  gchar ipaddr[16];
  gchar mask[16];
  gchar gw[16];
  gchar dns1[16];
  gchar dns2[16];
} WEB_CAMERA_OPENMODE_NETWORK_INFO;

typedef struct _WEB_CAMERA_OPENMODE_PORT_INFO_T {
  gint  index;

  gint http_port;
  gint rtsp_port;
} WEB_CAMERA_OPENMODE_PORT_INFO;

typedef struct _WEB_CAMERA_OPENMODE_T {
  gchar id[64];
  gchar pwd[64];
  gchar hostname[256];
  guint http_port;
  
  // virtual camera
  guint rtsp_port;
  gchar rtsp_addr_main[256];
  gchar rtsp_addr_second[256];
  gchar vcam_model[64];
  guint vcam;
  guint vcam_cnt;
  gchar mac_addr[13];
  gint ethernet;

} WEB_CAMERA_OPENMODE;

typedef struct _WEB_PING_TEST_T {
  char data[4096 + 1];
} WEB_PING_TEST;

typedef struct _WEB_CAMERA_OPENMODE_SEARCH_SORT_T {
  int   key;
  int   direction;
  int   result;
} WEB_CAMERA_OPENMODE_SEARCH_SORT;

/*----------------*/
/* OPENMODE end   */
/*----------------*/


  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_mode_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  uint mode = webra_param_int("mode");

  if(mode == 0) {
    webra_db_set_boolean("cam.install.mode", FALSE);
  } else {
    webra_db_set_boolean("cam.install.mode", TRUE);
    if(mode == 1) {
      webra_db_set_boolean("cam.install.dual_lan", FALSE);
    } else {
      webra_db_set_boolean("cam.install.dual_lan", TRUE);
    }
    nf_ipcam_opmode_change();
  }

  webra_return_uint("mode", mode);
  
  scm_reboot_system(RR_INSTALLMODE_CHANGE, 3);
  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_openmode_get_mode_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  gboolean mode = webra_db_get_boolean("cam.install.mode");
  gboolean dual_lan = webra_db_get_boolean("cam.install.dual_lan");

  // webra_return_boolean("mode", mode);
  // webra_return_boolean("dual_lan", dual_lan);
  if(mode == FALSE) {
    webra_return_uint("mode", 0);
  } else {
    if(dual_lan == FALSE) {
      webra_return_uint("mode", 1);
    } else {
      webra_return_uint("mode", 2);
    }
  }
  
  return ret;
}


/////////////////////////////////////////////////////////////////////
//////////////////////// open mode //////////////////////////////////
/////////////////////////////////////////////////////////////////////

  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_openmode_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  WEB_CAMERA_OPENMODE openmode[WEBRA_FEATURE_CH];
  memset(openmode, 0x00, sizeof(WEB_CAMERA_OPENMODE)*WEBRA_FEATURE_CH);

  int i = 0;
  for (i = 0; i < WEBRA_FEATURE_CH; i += 1) {
    snprintf(openmode[i].id, sizeof(openmode[i].id), "%s",webra_param_string("cam%d_u",i));
    snprintf(openmode[i].pwd, sizeof(openmode[i].pwd), "%s",webra_param_string("cam%d_p",i));
    snprintf(openmode[i].hostname, sizeof(openmode[i].hostname), "%s",webra_param_string("cam%d_hostname",i));

    openmode[i].http_port = webra_param_int("cam%d_http_port",i);
    openmode[i].rtsp_port = webra_param_int("cam%d_rtsp_port",i);

    char* param_rtsp_addr_main = webra_param_string("cam%d_rtsp_addr_main", i);
    char* param_rtsp_addr_second = webra_param_string("cam%d_rtsp_addr_second", i);
    char* param_vcam_model = webra_param_string("cam%d_vcam_model", i);
    char* param_mac_addr = webra_param_string("cam%d_mac_addr", i);
    char* param_eth_str = webra_param_string("cam%d_eth_str", i);
    
    if(param_rtsp_addr_main != NULL){
      snprintf(openmode[i].rtsp_addr_main, sizeof(openmode[i].rtsp_addr_main), "%s", param_rtsp_addr_main);
    }
    if(param_rtsp_addr_second != NULL){
      snprintf(openmode[i].rtsp_addr_second, sizeof(openmode[i].rtsp_addr_second), "%s", param_rtsp_addr_second);
    }
    if(param_vcam_model != NULL){
      snprintf(openmode[i].vcam_model, sizeof(openmode[i].vcam_model), "%s",param_vcam_model);
    }
    if(param_mac_addr != NULL){
      snprintf(openmode[i].mac_addr, sizeof(openmode[i].mac_addr), "%s", param_mac_addr);
    }
    if(param_eth_str != NULL){
      if(!strcmp(param_eth_str, "LAN1")) {
        openmode[i].ethernet = 0;
      } 
      else if(!strcmp(param_eth_str, "LAN2")) {
        openmode[i].ethernet = 1;
      } 
      else {
        openmode[i].ethernet = -1;
      }
    }

      openmode[i].vcam = webra_param_int("cam%d_vcam",i);
      openmode[i].vcam_cnt = webra_param_int("cam%d_vcam_cnt",i);
    
    // guint rtsp_port;
    // gchar rtsp_addr_main[256];
    // gchar rtsp_addr_second[256];
    // gchar vcam_model[64];
    // guint vcam;
    // guint vcam_cnt;
  }

  // gboolean mode = webra_param_boolean("mode");
  // webra_db_set_boolean("cam.install.mode", mode);


  for (i = 0; i < WEBRA_FEATURE_CH; i += 1) {
    webra_db_set_string("cam.logininfo.L%d.id",openmode[i].id, i);
    webra_db_set_string("cam.logininfo.L%d.pwd",openmode[i].pwd, i);
    webra_db_set_string("cam.logininfo.L%d.hostname",openmode[i].hostname, i);
    webra_db_set_uint("cam.logininfo.L%d.http_port",openmode[i].http_port, i);
      
    webra_db_set_uint("cam.logininfo.L%d.rtsp_port",openmode[i].rtsp_port, i);
    webra_db_set_string("cam.logininfo.L%d.rtsp_addr_main",openmode[i].rtsp_addr_main, i);
    webra_db_set_string("cam.logininfo.L%d.mac", openmode[i].mac_addr, i);

    webra_db_set_string("cam.logininfo.L%d.rtsp_addr_second",openmode[i].rtsp_addr_second, i);
    webra_db_set_uint("cam.logininfo.L%d.vcam",openmode[i].vcam, i);
    webra_db_set_uint("cam.logininfo.L%d.vcam_cnt",openmode[i].vcam_cnt, i);

    if( openmode[i].vcam == 1 && openmode[i].vcam_model != NULL) {
      webra_db_set_string("cam.C%d.model_nm",openmode[i].vcam_model, i);
    }
    if(openmode[i].ethernet >= 0) {
      webra_db_set_uint("cam.logininfo.L%d.ethernet", openmode[i].ethernet, i);
    }
  }

  return ret;
}



  static void
_dump_hex(void *ptr, int size)
{
#define cols 16

  int hexline, hexcol, i;
  unsigned char *b = ptr;
  int row = size / cols + 1;

  g_message("====== api2 hex ========");

  for( i=0, hexline = 0 ; hexline < row ; hexline++ ) {
    for( hexcol = 0 ; hexcol < cols ; hexcol++ , i++ ) {
      if( hexcol % 4 == 0 ) {
        printf(" |");
      }
      printf(" %02x", b[i]);
    }
    printf(" |\n");
  }

  g_message("====== api2 hex ========");
}

////////////////////////////////////////////////////////////


  static int
openmode_get_chlist(gchar *data, int size)
{
  gchar *ptr;
  NFOpenmodeDeviceList *dlist = NULL;
  NFOpenmodeCamInfo *info = NULL;

  gint i = -1;

  dlist = nf_openmode_get_ch_list();
  if (dlist == 0) return -1;

  info = dlist->head;
  if (info == 0) return -1;

  ptr = data;

  memcpy(ptr, dlist, sizeof(WEBBASE_OpenmodeDeviceListInfo));
#ifdef API2DEBUG
    //_dump_hex(ptr, 32);
#endif

  ptr += sizeof(WEBBASE_OpenmodeDeviceListInfo);

  for( i=0 ; i < dlist->entry_cnt ; i++ ) {
    memcpy(ptr, info, sizeof(WEBBASE_OpenmodeCamInfo));
    //ptr = info;
#ifdef API2DEBUG
    //_dump_hex(ptr, 312);
#endif
    ptr += sizeof(WEBBASE_OpenmodeCamInfo);

    info = info->next;
  }

  return sizeof(WEBBASE_OpenmodeDeviceListInfo) + (dlist->entry_cnt * sizeof(WEBBASE_OpenmodeCamInfo));
}


  static gchar*
openmode_get_list()
{
  //gchar *ptr;
  gchar *data;
  NFOpenmodeDeviceList *dlist = NULL;
  NFOpenmodeCamInfo *info = NULL;

  gint i;

  dlist = nf_openmode_get_list();

  if (dlist == 0) return NULL;;

  info = dlist->head;
  if (info == 0) return NULL;
  
  data = (gchar *)malloc(sizeof(WEBBASE_OpenmodeDeviceListInfo) + sizeof(WEBBASE_OpenmodeCamInfo) * dlist->entry_cnt);

  memcpy(data, dlist, sizeof(WEBBASE_OpenmodeDeviceListInfo));

  for( i=0 ; i < dlist->entry_cnt ; i++ ) {
    memcpy(data + sizeof(WEBBASE_OpenmodeDeviceListInfo) + sizeof(WEBBASE_OpenmodeCamInfo) * i,
           info,
           sizeof(WEBBASE_OpenmodeCamInfo));
    info = info->next;
  }

  return data;
}


/////////////////////////////////////////////////////////

  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_openmode_chlist_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  WEBBASE_OpenmodeDeviceListInfo listInfo;
  WEBBASE_OpenmodeCamInfo *list_ptr;

  gchar  data_buf[WEBBASE_DATA_BUFF];
  guint data_len;
  int i = 0;

  nf_openmode_init_detection_list();

  data_len = openmode_get_chlist(data_buf, WEBBASE_DATA_BUFF);

  if (data_buf == NULL) {
    websvr_err_handler("%s input cam title data error", __FUNCTION__);
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  memset(&listInfo, 0, sizeof(listInfo) );

  memcpy(&listInfo, data_buf, sizeof(WEBBASE_OpenmodeDeviceListInfo) );

  webra_return_int("assigned_cnt", listInfo.assigned_cnt);
  webra_return_int("recognized_cnt", listInfo.recognized_cnt);
  webra_return_int("entry_cnt", listInfo.entry_cnt);;
  webra_return_int("setup_needed_cnt", listInfo.setup_needed_cnt);;
  list_ptr = (WEBBASE_OpenmodeCamInfo*) malloc(sizeof(WEBBASE_OpenmodeCamInfo) * listInfo.entry_cnt);
  if( list_ptr == NULL ) { return WEBRA_HOST_RETURN_INTERNEL_ERROR; }

  memcpy(list_ptr,
    ((char *)data_buf) + sizeof(WEBBASE_OpenmodeDeviceListInfo),
  sizeof(WEBBASE_OpenmodeCamInfo) * listInfo.entry_cnt );

  for( i=0 ; i < listInfo.entry_cnt ; i++ ) {
    webra_return_int("%d/index", list_ptr[i].index, i);
    webra_return_int("%d/state", list_ptr[i].state, i);

    webra_return_int("%d/ch", list_ptr[i].ch, i);
    webra_return_uint("%d/xid", list_ptr[i].xid, i);

    webra_return_string("%d/hostname", list_ptr[i].hostname, i);
    webra_return_string("%d/gwstr", list_ptr[i].gwstr, i);
    webra_return_string("%d/maskstr", list_ptr[i].maskstr, i);
    webra_return_string("%d/dns1str", list_ptr[i].dns1str, i);
    webra_return_string("%d/dns2str", list_ptr[i].dns2str, i);
    webra_return_string("%d/eth_dev", list_ptr[i].eth_dev, i);

    webra_return_int("%d/is_dhcp", list_ptr[i].is_dhcp, i);
    webra_return_uint("%d/ipaddr", list_ptr[i].ipaddr, i);
    webra_return_uint("%d/gw", list_ptr[i].gw, i);
    webra_return_uint("%d/mask", list_ptr[i].mask, i);
    webra_return_uint("%d/dns1", list_ptr[i].dns1, i);
    webra_return_uint("%d/dns2", list_ptr[i].dns2, i);
    webra_return_int("%d/http_port", list_ptr[i].http_port, i);
    webra_return_int("%d/rtsp_port", list_ptr[i].rtsp_port, i);
    
    gchar mac[64];
    snprintf(mac, sizeof(mac), "%02x:%02x:%02x:%02x:%02x:%02x",list_ptr[i].macaddr[0], list_ptr[i].macaddr[1], list_ptr[i].macaddr[2],
      list_ptr[i].macaddr[3], list_ptr[i].macaddr[4], list_ptr[i].macaddr[5]);
    webra_return_string("%d/macaddr", mac, i);

    webra_return_string("%d/model", list_ptr[i].model, i);
    webra_return_string("%d/model_std", list_ptr[i].model_std, i);
    webra_return_string("%d/firmware_version", list_ptr[i].firmware_version, i);
    webra_return_string("%d/firmware_version2", list_ptr[i].firmware_version2, i);
    webra_return_string("%d/vendor", list_ptr[i].vendor, i);
    webra_return_string("%d/sdkver", list_ptr[i].sdkver, i);

    webra_return_string("%d/tail", list_ptr[i].tail, i);
    webra_return_string("%d/media_xaddr", list_ptr[i].media_xaddr, i);
    webra_return_string("%d/token", list_ptr[i].token, i);

    webra_return_string("%d/u", list_ptr[i].u, i);
    webra_return_string("%d/p", list_ptr[i].p, i);

    webra_return_int("%d/auth", list_ptr[i].auth, i);
    webra_return_int("%d/use_ssl", list_ptr[i].use_ssl, i);
    webra_return_string("%d/u_done", list_ptr[i].u_done, i);
    webra_return_string("%d/p_done", list_ptr[i].p_done, i);

    webra_return_string("%d/preview_rtsp", list_ptr[i].preview_rtsp, i);

    // vertual camera
    if(list_ptr[i].vcam_rtsp_addr[0] != NULL) {
      webra_return_int("%d/virtual_camera", list_ptr[i].virtual_camera, i);
      webra_return_int("%d/vcam_cnt", list_ptr[i].vcam_cnt, i);
      webra_return_string("%d/vcam_rtsp_addr0", list_ptr[i].vcam_rtsp_addr[0], i);
      webra_return_string("%d/vcam_rtsp_addr1", list_ptr[i].vcam_rtsp_addr[1], i);
      webra_return_int("%d/vcam_audio_flag", list_ptr[i].vcam_audio_flag, i);
    }
  }

  if( list_ptr != NULL )
    free(list_ptr);


  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_openmode_list_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  WEBBASE_OpenmodeDeviceList cam_openmode_list;
  WEBBASE_OpenmodeDeviceListInfo listInfo;
  WEBBASE_OpenmodeCamInfo *list_ptr;

  gchar *data_buf;
  guint data_len;
  int i = 0;
  
  nf_openmode_init_detection_list();

  data_buf = openmode_get_list();

  if (data_buf == NULL) {
    //websvr_err_handler("%s input cam title data error", __FUNCTION__);
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  memset(&listInfo, 0, sizeof(listInfo) );
  memcpy(&listInfo, data_buf, sizeof(WEBBASE_OpenmodeDeviceListInfo) );
  webra_return_int("assigned_cnt", listInfo.assigned_cnt);
  webra_return_int("recognized_cnt", listInfo.recognized_cnt);
  webra_return_int("entry_cnt", listInfo.entry_cnt);;
  webra_return_int("setup_needed_cnt", listInfo.setup_needed_cnt);;

  list_ptr = (WEBBASE_OpenmodeCamInfo*) malloc(sizeof(WEBBASE_OpenmodeCamInfo) * listInfo.entry_cnt);

  if( list_ptr == NULL ) {
    if(data_buf != NULL) {
      g_free(data_buf);
    }
    
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  memcpy(list_ptr,
    ((char *)data_buf) + sizeof(WEBBASE_OpenmodeDeviceListInfo),
  sizeof(WEBBASE_OpenmodeCamInfo) * listInfo.entry_cnt );
  
  for( i=0 ; i < listInfo.entry_cnt ; i++ ) {
    webra_return_int("%d/index", list_ptr[i].index, i);
    webra_return_int("%d/state", list_ptr[i].state, i);

    webra_return_int("%d/ch", list_ptr[i].ch, i);
    webra_return_uint("%d/xid", list_ptr[i].xid, i);

    webra_return_string("%d/hostname", list_ptr[i].hostname, i);
    webra_return_string("%d/gwstr", list_ptr[i].gwstr, i);
    webra_return_string("%d/maskstr", list_ptr[i].maskstr, i);
    webra_return_string("%d/dns1str", list_ptr[i].dns1str, i);
    webra_return_string("%d/dns2str", list_ptr[i].dns2str, i);
    webra_return_string("%d/eth_dev", list_ptr[i].eth_dev, i);

    webra_return_int("%d/is_dhcp", list_ptr[i].is_dhcp, i);
    webra_return_uint("%d/ipaddr", list_ptr[i].ipaddr, i);
    webra_return_uint("%d/gw", list_ptr[i].gw, i);
    webra_return_uint("%d/mask", list_ptr[i].mask, i);
    webra_return_uint("%d/dns1", list_ptr[i].dns1, i);
    webra_return_uint("%d/dns2", list_ptr[i].dns2, i);
    webra_return_int("%d/http_port", list_ptr[i].http_port, i);
    webra_return_int("%d/rtsp_port", list_ptr[i].rtsp_port, i);
    
    gchar mac[64];
    snprintf(mac, sizeof(mac), "%02x:%02x:%02x:%02x:%02x:%02x",list_ptr[i].macaddr[0], list_ptr[i].macaddr[1], list_ptr[i].macaddr[2],
      list_ptr[i].macaddr[3], list_ptr[i].macaddr[4], list_ptr[i].macaddr[5]);
    webra_return_string("%d/macaddr", mac, i);

    webra_return_string("%d/model", list_ptr[i].model, i);
    webra_return_string("%d/model_std", list_ptr[i].model_std, i);
    webra_return_string("%d/firmware_version", list_ptr[i].firmware_version, i);
    webra_return_string("%d/firmware_version2", list_ptr[i].firmware_version2, i);
    webra_return_string("%d/vendor", list_ptr[i].vendor, i);
    webra_return_string("%d/sdkver", list_ptr[i].sdkver, i);

    webra_return_string("%d/tail", list_ptr[i].tail, i);
    webra_return_string("%d/media_xaddr", list_ptr[i].media_xaddr, i);
    webra_return_string("%d/token", list_ptr[i].token, i);

    webra_return_string("%d/u", list_ptr[i].u, i);
    webra_return_string("%d/p", list_ptr[i].p, i);

    webra_return_int("%d/auth", list_ptr[i].auth, i);
    webra_return_int("%d/use_ssl", list_ptr[i].use_ssl, i);
    webra_return_string("%d/u_done", list_ptr[i].u_done, i);
    webra_return_string("%d/p_done", list_ptr[i].p_done, i);

    webra_return_string("%d/preview_rtsp", list_ptr[i].preview_rtsp, i);
    // vertual camera
    if(list_ptr[i].vcam_rtsp_addr[0] != NULL) {
      webra_return_int("%d/virtual_camera", list_ptr[i].virtual_camera, i);
      webra_return_int("%d/vcam_cnt", list_ptr[i].vcam_cnt, i);
      webra_return_string("%d/vcam_rtsp_addr0", list_ptr[i].vcam_rtsp_addr[0], i);
      webra_return_string("%d/vcam_rtsp_addr1", list_ptr[i].vcam_rtsp_addr[1], i);
      webra_return_int("%d/vcam_audio_flag", list_ptr[i].vcam_audio_flag, i);
    }
  }
  
  if( list_ptr != NULL )
    free(list_ptr);

  if(data_buf != NULL) {
    g_free(data_buf);
  }
  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_openmode_stop_streaming_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  int scm_ret;
  scm_ret = scm_enter_openmode_install();
  webra_return_int("scm_ret", scm_ret);

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_openmode_cancel_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  nf_openmode_cancel();

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_openmode_apply_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  nf_openmode_apply();

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_openmode_finalize_installation_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  scm_leave_openmode_install();

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_openmode_scan_camera_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  nf_openmode_scan_camera();

  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_add_device_manual_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  WEB_CAMERA_OPENMODE_API_PARAM param;

  snprintf(param.host, sizeof(param.host), "%s",webra_param_string("host"));
  param.port = webra_param_int("port");
  g_message(" host : %s", param.host);
  g_message(" port : %d", param.port);
  if( nf_openmode_add_device_manual(param.host, param.port) == OPENMODE_RTN_FAIL ){
    ret = WEBRA_HOST_RETURN_INTERNEL_ERROR;
  } 

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_add_vcamera_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  WEB_CAMERA_OPENMODE_API_PARAM param;
  gchar *main = webra_param_string("main");
  gchar *second = webra_param_string("second");
  if(second == NULL) {
    second = "";
  }
  gchar *model_name = webra_param_string("model_name");
  OPENMODE_STATE_VIRTUAL_CAM_ADD *vstatus;

  nf_openmode_add_virtual_camera(main, second, model_name, &vstatus);
  webra_return_int("add_vstatus", vstatus);

  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_openmode_change_password_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  WEB_CAMERA_OPENMODE_API_PARAM param;

  param.index = webra_param_int("index");
  snprintf(param.p, sizeof(param.p), "%s",webra_param_string("p"));

  g_message(" index : %d", param.index);
  g_message(" p : %s", param.p);
  scm_openmode_change_pw(param.index, param.p, IRPL_OPENMODE_CHANGE_PW);

  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_openmode_set_login_info_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  WEB_CAMERA_OPENMODE_API_PARAM param;

  param.index = webra_param_int("index");
  snprintf(param.u, sizeof(param.u), "%s",webra_param_string("u"));
  snprintf(param.p, sizeof(param.p), "%s",webra_param_string("p"));

  g_message(" index : %d", param.index);
  g_message(" u : %s", param.u);
  g_message(" p : %s", param.p);
  param.result = (int)nf_openmode_set_login_info(param.index, param.u, param.p);
  
  webra_return_int("param_result", param.result);

  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_openmode_request_ip_assign_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  WEB_CAMERA_OPENMODE_NETWORK_INFO network_info;
  NFOpenmodeSetupNetwork info;

  network_info.index = webra_param_int("index");
  info.is_dhcp  = webra_param_uint("is_dhcp");
  info.ipaddr   = webra_param_uint("ipaddr");
  info.mask     = webra_param_uint("mask");
  info.gw       = webra_param_uint("gw");
  info.dns1     = webra_param_uint("dns1");
  info.dns2     = webra_param_uint("dns2");

  scm_openmode_ipsetup(network_info.index, &info, IRPL_OPENMODE_IPSETUP);


  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_openmode_request_port_assign_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  
  WEB_CAMERA_OPENMODE_PORT_INFO port_info;
  NFOpenmodeSetupPorts info;

  port_info.index = webra_param_int("index");
  info.http_port = webra_param_int("http_port");
  info.rtsp_port = webra_param_int("rtsp_port");

  scm_openmode_portsetup(port_info.index, &info, IRPL_OPENMODE_PORTSETUP);


  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_openmode_set_preview_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  WEB_CAMERA_OPENMODE_API_PARAM param;

  param.index = webra_param_int("index");

  g_message(" index : %d", param.index);
  nf_openmode_set_preview(param.index, 0);

  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_openmode_set_cam_openmode_set_channel_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  WEB_CAMERA_OPENMODE_API_PARAM param;

  param.index = webra_param_int("index");
  param.ch = webra_param_int("ch");
  g_message(" index : %d", param.index);
  g_message(" ch : %d", param.ch);

  if (param.ch == 256) param.ch = -1;
  nf_openmode_set_channel(param.index, param.ch);

  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_openmode_get_cam_openmode_ping_test_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;

  WEB_PING_TEST param;
  gint buff_len;
  char host[256 + 1];
  // sprintf(host, "%s",webra_param_string("host"));
  snprintf(param.data, sizeof(param.data), "%s",webra_param_string("host"));
  strncpy(host, param.data, 256);
  memset(param.data, 0x00, sizeof(char) * 4096 + 1);
  g_message("===========================");
  g_message(" host : %s", host);
  g_message(" buff : %s", param.data);
  g_message(" buff_len : %d", sizeof(param.data));
  
  buff_len = sizeof(param.data);
  if (nf_netif_ping_test( host, param.data, &buff_len) ) {
    g_message("ping test success");
    g_message("-------------------------------------------");
    g_message("%s", param.data);
    g_message("-------------------------------------------");
    webra_return_string("test_ret", param.data);
  } else {
    g_message("ping test fail");
    webra_return_string("test_ret", "fail");
  }
  

  return ret;
}


#endif
