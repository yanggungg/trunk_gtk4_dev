#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_api_cam.h"
#include "nf_api_ipcam.h"
#include "nf_ipcam_defs.h"
#include "nf_ptz.h"
#include "nf_event.h"

extern guint _get_analysis_type(guint param_channel);

gint
_motion_info_check_and_set( NFIPCamMotionProfile** motion_info, int ch ){
  int ret = 0;

  if( motion_info != NULL && *motion_info == NULL ){
    
    *motion_info = malloc( sizeof(NFIPCamMotionProfile) );
    memset( *motion_info, 0x00, sizeof(NFIPCamMotionProfile) );
    nf_ipcam_sync_ai_motion( ch );
    ret = nf_ipcam_get_motion_profile(ch, *motion_info, NULL);
    if( !ret ) return FALSE;

  }

  return TRUE;

}


void 
_return_none_ipcam_motion_profile( char* parent, int ch ){
  char  prefix[64] = {0,};
  char  key[256]   = {0,};

  ( parent == NULL || strlen(parent) == 0 ) ? sprintf( prefix, "%s", "" ) :  sprintf( prefix, "%s/", parent );

  #if DVR_TYPE == DVR_TYPE_NVR
  #elif !(defined(_HDM_1648D) || defined(_HDM_0824D))
    MOTION_DATA_PROFILE mot_profile;
    nf_live_get_motion_profile(ch, &mot_profile, NULL);

    snprintf( key, sizeof(key), "%s%s", prefix, "connected"           );      webra_return_uint   ( key,        1                                    );
    snprintf( key, sizeof(key), "%s%s", prefix, "sensitivity_min"     );      webra_return_int    ( key,        mot_profile.sensitivity_min          );       
    snprintf( key, sizeof(key), "%s%s", prefix, "sensitivity_max"     );      webra_return_int    ( key,        mot_profile.sensitivity_max          );       
    snprintf( key, sizeof(key), "%s%s", prefix, "block_width"         );      webra_return_int    ( key,        mot_profile.block_width              );   
    snprintf( key, sizeof(key), "%s%s", prefix, "block_height"        );      webra_return_int    ( key,        mot_profile.block_height             );     
    snprintf( key, sizeof(key), "%s%s", prefix, "min_block"           );      webra_return_int    ( key,        mot_profile.min_block                ); 
    snprintf( key, sizeof(key), "%s%s", prefix, "num_blocks"          );      webra_return_int    ( key,        mot_profile.num_blocks               );   
    snprintf( key, sizeof(key), "%s%s", prefix, "area_method"         );      webra_return_int    ( key,        mot_profile.area_method              );   
    snprintf( key, sizeof(key), "%s%s", prefix, "rect_num"            );      webra_return_int    ( key,        mot_profile.rect_num                 ); 
    snprintf( key, sizeof(key), "%s%s", prefix, "is_itx_cam"          );      webra_return_int    ( key,        mot_profile.is_itx_cam               );   
  
  #else
    snprintf( key, sizeof(key), "%s%s", strcat( prefix, "area_method"            ) );   webra_return_int( key , -1);
  #endif
}


void
_return_ipcam_motion_profile( NFIPCamMotionProfile*   motion_info, char* parent ){
  // NFIPCamSetupMotionArea    motion_area_info;

  char  prefix[64] = {0,};
  char  key[256]   = {0,};

  ( parent == NULL || strlen(parent) == 0 ) ? sprintf( prefix, "%s", "" ) :  sprintf( prefix, "%s/", parent );

  if( motion_info != NULL )
  {
    snprintf( key, sizeof(key), "%s%s", prefix, "connected"             );      webra_return_uint   ( key,        1                                     );
    snprintf( key, sizeof(key), "%s%s", prefix, "sensitivity_min"       );      webra_return_int    ( key,        motion_info->sensitivity_min          );       
    snprintf( key, sizeof(key), "%s%s", prefix, "sensitivity_max"       );      webra_return_int    ( key,        motion_info->sensitivity_max          );       
    snprintf( key, sizeof(key), "%s%s", prefix, "block_width"           );      webra_return_int    ( key,        motion_info->block_width              );   
    snprintf( key, sizeof(key), "%s%s", prefix, "block_height"          );      webra_return_int    ( key,        motion_info->block_height             );     
    snprintf( key, sizeof(key), "%s%s", prefix, "min_block"             );      webra_return_int    ( key,        motion_info->min_block                ); 
    snprintf( key, sizeof(key), "%s%s", prefix, "num_blocks"            );      webra_return_int    ( key,        motion_info->num_blocks               );   
    snprintf( key, sizeof(key), "%s%s", prefix, "area_method"           );      webra_return_int    ( key,        motion_info->area_method              );   
    snprintf( key, sizeof(key), "%s%s", prefix, "rect_num"              );      webra_return_int    ( key,        motion_info->rect_num                 ); 
    snprintf( key, sizeof(key), "%s%s", prefix, "is_itx_cam"            );      webra_return_int    ( key,        motion_info->is_itx_cam               );   
    snprintf( key, sizeof(key), "%s%s", prefix, "isSmartMotionSupport"  );      webra_return_boolean( key,        motion_info->smart_motion_support     );                 
    
  }
  else
  {
    snprintf( key, sizeof(key), "%s%s",  prefix, "connected"             );      webra_return_uint   ( key,  0 );
    snprintf( key, sizeof(key), "%s%s",  prefix, "sensitivity_min"       );      webra_return_int    ( key,  0 );       
    snprintf( key, sizeof(key), "%s%s",  prefix, "sensitivity_max"       );      webra_return_int    ( key,  0 );       
    snprintf( key, sizeof(key), "%s%s",  prefix, "block_width"           );      webra_return_int    ( key,  0 );   
    snprintf( key, sizeof(key), "%s%s",  prefix, "block_height"          );      webra_return_int    ( key,  0 );     
    snprintf( key, sizeof(key), "%s%s",  prefix, "min_block"             );      webra_return_int    ( key,  0 ); 
    snprintf( key, sizeof(key), "%s%s",  prefix, "num_blocks"            );      webra_return_int    ( key,  0 );   
    snprintf( key, sizeof(key), "%s%s",  prefix, "area_method"           );      webra_return_int    ( key,  0 );   
    snprintf( key, sizeof(key), "%s%s",  prefix, "rect_num"              );      webra_return_int    ( key,  0 ); 
    snprintf( key, sizeof(key), "%s%s",  prefix, "is_itx_cam"            );      webra_return_int    ( key,  0 );   
    snprintf( key, sizeof(key), "%s%s",  prefix, "isSmartMotionSupport"  );      webra_return_boolean( key,  0 );                 
  }
  
}


void
_return_smart_motion_profile( NFIPCamMotionProfile*  motion_info, char* parent, int ch ) {

    NFIPCamMotionSmartOption  smart_motion_option; 
    int   idx = 0;
    char  prefix[64] = {0,};
    char  key[256]   = {0,};
    
    ( parent == NULL || strlen(parent) == 0 ) ? sprintf( prefix, "%s", "" ) :  sprintf( prefix, "%s/", parent );


    snprintf( key, sizeof(key), "%s%s", prefix, "isSupport"            ); webra_return_boolean ( key,  motion_info->smart_motion_support);
    snprintf( key, sizeof(key), "%s%s", prefix, "analasysType"         ); webra_return_int     ( key,  _get_analysis_type(ch));
    snprintf( key, sizeof(key), "%s%s", prefix, "useSmartMotion"       ); webra_return_int     ( key,  webra_db_get_boolean("alarm.motion.M%d.smart_motion", ch));
    snprintf( key, sizeof(key), "%s%s", prefix, "useSmartAlarmEvent"   ); webra_return_int     ( key,  webra_db_get_boolean("alarm.motion.M%d.use_ai_alarmevt", ch));
      
    if( motion_info != NULL ){

      snprintf( key, sizeof(key), "%s%s", prefix, "smart_obj_option_size" ); webra_return_int     ( key,  motion_info->smart_motion_option_size );

      memset( &smart_motion_option, 0x00 , sizeof( NFIPCamMotionSmartOption ) );
      for( idx = 0 ; idx < motion_info->smart_motion_option_size; idx++ ){
        memcpy( &smart_motion_option, &( motion_info->smart_motion_options[idx] ), sizeof( NFIPCamMotionSmartOption ));
      
        snprintf( key, sizeof(key), "%s%s/%d/%s", prefix, "smart_obj_option" , idx,  "name"      );  webra_return_string ( key, smart_motion_option.name       );
        snprintf( key, sizeof(key), "%s%s/%d/%s", prefix, "smart_obj_option" , idx,  "enable"    );  webra_return_boolean( key, smart_motion_option.enable     );
        snprintf( key, sizeof(key), "%s%s/%d/%s", prefix, "smart_obj_option" , idx,  "threshold" );  webra_return_int    ( key, smart_motion_option.threshold  );
      }

    }else{

      snprintf( key, sizeof(key), "%s%s", prefix, "smart_obj_option_size" ); webra_return_int     ( key,  0 );

    }

}

void
_return_motion_area(int ch, char* prefix) {
  NFIPCamMotionProfile* motion_info = NULL;
  gchar  key[256]   = {0,},
         db_area[1401] = {0,},
         new_area[1401] = {0,};

  int corridor_view = 0,
      corridor_view_support = 0,
      width = 0,
      height = 0,
      width_index = 0,
      height_index = 0,
      motion_info_status = 0;
  
  motion_info_status = _motion_info_check_and_set( &motion_info, ch );
  corridor_view_support = nf_ipcam_get_is_supported_corridor(ch);
  if(corridor_view_support) {
    nf_ipcam_get_corridor_mode(ch, &corridor_view);
  }
  // corridor_view = webra_db_get_uint("cam.C%d.corridor_view", ch);
  snprintf(db_area, sizeof(db_area), "%s", webra_db_get_string( "alarm.motion.M%d.area", ch ));

  if( motion_info_status && motion_info != NULL ){
    width = motion_info->block_height;
    height = motion_info->block_width;

    snprintf(new_area, sizeof(new_area), "%s", db_area);

    if( corridor_view == 1 ) { // 90 degree
      int i = 0;
      for( width_index = 0; width_index < width; width_index++ ) 
      {
        for( height_index = height-1; height_index >= 0; height_index-- ) 
        {
          new_area[i] = db_area[width*height_index + width_index];
          i++;
        }
      }
    } else if( corridor_view == 2 ) { // 270 degree
      int i = 0;
      for ( width_index = width-1; width_index >= 0; width_index-- ) 
      {
        for( height_index = 0; height_index < height; height_index++ ) 
        {
          new_area[i] = db_area[width*height_index + width_index];
          i++;
        }
      }
    }

    snprintf( key, sizeof(key), "%s%s", prefix, "area"); webra_return_string ( key, new_area );
    free( motion_info ); 
  }
}

void
_set_motion_area(int ch, char* area) {
  NFIPCamMotionProfile motion_info;
  gchar param_area[1401] = {0,},
        db_area[1401] = {0,};

  int corridor_view = 0,
      corridor_view_support = 0,
      width = 0,
      height = 0,
      width_index = 0,
      height_index = 0,
      motion_info_status = 0;
  
  memset( &motion_info, 0x00, sizeof(NFIPCamMotionProfile) );
  motion_info_status = nf_ipcam_get_motion_profile(ch, &motion_info, NULL);
  
  if(motion_info_status) {
    corridor_view_support = nf_ipcam_get_is_supported_corridor(ch);
    if(corridor_view_support) {
      nf_ipcam_get_corridor_mode(ch, &corridor_view);
    }
    // corridor_view = webra_db_get_uint("cam.C%d.corridor_view", ch);

    snprintf(param_area, sizeof(param_area), "%s", area);

    width = motion_info.block_width;
    height = motion_info.block_height;

    snprintf( db_area, sizeof(db_area), "%s", param_area);
    
    if( corridor_view == 1 ) { // 90 degree
      int i = 0;

      for( width_index = 0; width_index < width; width_index++ ) 
      {
        for( height_index = 1; height_index <= height; height_index++ ) 
        {
          db_area[i] = param_area[width*height_index - width_index - 1];
          i++;
        }
      }
    } else if( corridor_view == 2 ) { // 270 degree
      int i = 0;

      for ( width_index = 0; width_index < width; width_index++ ) 
      {
        for( height_index = (height - 1); height_index >= 0; height_index-- ) 
        {
          db_area[i] = param_area[width*height_index + width_index];
          i++;
        }
      }
    }

    webra_db_set_string( "alarm.motion.M%d.area" , db_area, ch);
  }
}

void
_return_ipcam_motion( NFIPCamMotionProfile*  motion_info, char* parent, int ch ){
  char  prefix[64] = {0,};
  char  key[256]   = {0,};

  ( parent == NULL || strlen(parent) == 0 ) ? sprintf( prefix, "%s", "" ) :  sprintf( prefix, "%s/", parent );

  snprintf( key, sizeof(key), "%s%s", prefix, "sense_d"      ); webra_return_int ( key,  webra_db_get_uint( "alarm.motion.M%d.sense_d"   ,   ch ) );
  snprintf( key, sizeof(key), "%s%s", prefix, "sense_n"      ); webra_return_int ( key,  webra_db_get_uint( "alarm.motion.M%d.sense_n"   ,   ch ) );
  snprintf( key, sizeof(key), "%s%s", prefix, "mini_d"       ); webra_return_int ( key,  webra_db_get_uint( "alarm.motion.M%d.mini_d"    ,   ch ) );
  snprintf( key, sizeof(key), "%s%s", prefix, "mini_n"       ); webra_return_int ( key,  webra_db_get_uint( "alarm.motion.M%d.mini_n"    ,   ch ) );
  snprintf( key, sizeof(key), "%s%s", prefix, "interval"     ); webra_return_int ( key,  webra_db_get_uint( "alarm.motion.M%d.interval"  ,   ch ) );
  snprintf( key, sizeof(key), "%s%s", prefix, "time_start"   ); webra_return_int ( key,  webra_db_get_uint( "alarm.motion.M%d.time_start",   ch ) );
  snprintf( key, sizeof(key), "%s%s", prefix, "time_end"     ); webra_return_int ( key,  webra_db_get_uint( "alarm.motion.M%d.time_end"  ,   ch ) );
  // snprintf( key, sizeof(key), "%s%s", prefix, "area"         ); webra_return_string ( key,  webra_db_get_string( "alarm.motion.M%d.area"      ,   ch ) );
  _return_motion_area(ch, prefix);
}

/*CAM MOTION PROFILE*/
  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_cam_motion_profile_func(){

  NFIPCamMotionProfile* motion_info = NULL;
  int                   ch = 0, 
                        motion_info_status = FALSE ;
  char                  prefix[32] = {0,};

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++){
    snprintf( prefix, sizeof(prefix), "%d", ch);
    
    #if DVR_TYPE == DVR_TYPE_NVR
      motion_info_status = _motion_info_check_and_set( &motion_info, ch );
      _return_ipcam_motion_profile( motion_info, prefix );

      if( motion_info != NULL ){
        free( motion_info );
      }
        
    #else
        _return_none_ipcam_motion_profile( prefix, ch );
    #endif 
    
  }

  return WEBRA_HOST_RETURN_SUCCESS;

}

void
_return_corridor_view(int ch) {
  int corridor_view = 0,
      corridor_view_support = 0;

  corridor_view_support = nf_ipcam_get_is_supported_corridor(ch);
  if(corridor_view_support) {
    nf_ipcam_get_corridor_mode(ch, &corridor_view);
  }

  webra_return_int("corridor/support", corridor_view_support);
  webra_return_int("corridor/value", corridor_view);
}

/*CAM MOTION PROFILE*/
  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_cam_smart_motion_func(){

  NFIPCamMotionProfile* motion_info = NULL;
  int                   motion_info_status = FALSE,
                        ch = 0; //index for channel loop
  char                  prefix[32] = {0,};

  for( ch=0; ch < WEBRA_FEATURE_CH ; ch++ ) {
    motion_info_status = _motion_info_check_and_set( &motion_info, ch );
    snprintf( prefix, sizeof(prefix), "%d", ch );
    _return_smart_motion_profile( motion_info, prefix, ch );

    if( motion_info != NULL ){
      free( motion_info );
    }
    
  }

  return WEBRA_HOST_RETURN_SUCCESS;

}


WEBRA_HOST_RETURN_CODE
webra_api_camera_get_cam_motion_func(){
  NFIPCamMotionProfile* motion_info = NULL;
  int                   motion_info_status = FALSE,
                        ch = webra_param_int("ch"),
                        corridor_view = 0,
                        corridor_view_support = 0;

  motion_info_status = _motion_info_check_and_set( &motion_info,  ch );
  
  _return_ipcam_motion_profile( motion_info, "profile" );
  _return_smart_motion_profile( motion_info, "smart_motion", ch );
  _return_ipcam_motion        ( motion_info, "motion", ch );
  _return_corridor_view       ( ch );

  if( motion_info != NULL ){
      free( motion_info );
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}


#define IDX_OBJ_NAME        0
#define IDX_OBJ_THRESHOLD   1
#define IDX_OBJ_ENABLE      2
  WEBRA_HOST_RETURN_CODE
webra_api_camera_set_cam_smart_motion_func(){
  int ch = webra_param_int("ch"); 
  int tmpUseSmartMotion = 0;
  int tmpUseAlarmEvent = 0;
  char* tmpInterestObj = NULL;
  char tmpInterestObjString[512] = {0,};
  
  gchar **obj_list = NULL; 
  gchar **obj_attr = NULL;
  gchar tmp_obj_str[128] = {0,};
  int obj_count = 0, index_loop = 0;

  gboolean isAtLeastChecked = FALSE;

  NFIPCamMotionProfile* motion_info = NULL;
  int                   is_smartmotion_support = FALSE;

  _motion_info_check_and_set( &motion_info,  ch );
  is_smartmotion_support = motion_info->smart_motion_support;
  
  if( motion_info != NULL ){
      free( motion_info );
  }

  if( !is_smartmotion_support ){
    return WEBRA_HOST_RETURN_SUCCESS;
  }

  // Interest Obj : Need to validate
  tmpInterestObj = webra_param_string("smartInterestObj");
  // MAKING STRUCTED INTEREST OBJ STRING 
  obj_list = g_strsplit( tmpInterestObj, "," , -1 );
  obj_count = g_strv_length(obj_list);

  for(index_loop=0; index_loop < obj_count; index_loop++) { 
    obj_attr = g_strsplit ( obj_list[index_loop], ":" , 3 );

    isAtLeastChecked = isAtLeastChecked || atoi(obj_attr[IDX_OBJ_ENABLE]);
    snprintf( tmp_obj_str, sizeof(tmp_obj_str), "%s:%03d:%d,", obj_attr[IDX_OBJ_NAME], atoi(obj_attr[IDX_OBJ_THRESHOLD]), atoi(obj_attr[IDX_OBJ_ENABLE]) );
    strcat( tmpInterestObjString, tmp_obj_str );
    if( obj_attr != NULL )  g_strfreev( obj_attr );
  }
  if( obj_list != NULL ) g_strfreev( obj_list );


  // Remove last comma
  if( strlen(tmpInterestObjString) > 0 ){ 
    tmpInterestObjString[ strlen(tmpInterestObjString) - 1 ] = '\0'; 
  }

  if(tmpInterestObj != NULL && strlen(tmpInterestObjString) > 0 ) {
    webra_db_set_string("alarm.motion.M%d.smart_interest_obj", tmpInterestObjString, ch);
  }

  //set smart motion
  tmpUseSmartMotion = webra_param_int("useSmartMotion");
  if (tmpUseSmartMotion != 0) {
    tmpUseSmartMotion=TRUE;
  } else {
    tmpUseSmartMotion=FALSE;
  }
  webra_db_set_boolean("alarm.motion.M%d.smart_motion", tmpUseSmartMotion, ch);

  //set smart alarm event
  tmpUseAlarmEvent = webra_param_int("useSmartAlarmEvent");
  if (tmpUseAlarmEvent != 0) {
    tmpUseAlarmEvent=TRUE;
  } else {
    tmpUseAlarmEvent=FALSE;
  }
  webra_db_set_boolean("alarm.motion.M%d.use_ai_alarmevt", tmpUseAlarmEvent, ch);

  
  return WEBRA_HOST_RETURN_SUCCESS;
}

WEBRA_HOST_RETURN_CODE
webra_api_camera_set_cam_motion_func(){
    int ch = webra_param_int("ch");
    
    webra_db_set_uint( "alarm.motion.M%d.sense_d" ,      webra_param_uint("sense_d"   )   , ch);
    webra_db_set_uint( "alarm.motion.M%d.sense_n" ,      webra_param_uint("sense_n"   )   , ch);
    webra_db_set_uint( "alarm.motion.M%d.mini_d" ,       webra_param_uint("mini_d"    )   , ch);
    webra_db_set_uint( "alarm.motion.M%d.mini_n" ,       webra_param_uint("mini_n"    )   , ch);
    webra_db_set_uint( "alarm.motion.M%d.interval" ,     webra_param_uint("interval"  )   , ch);
    webra_db_set_uint( "alarm.motion.M%d.time_start" ,   webra_param_uint("time_start")   , ch);
    webra_db_set_uint( "alarm.motion.M%d.time_end" ,     webra_param_uint("time_end"  )   , ch);
    // webra_db_set_string( "alarm.motion.M%d.area" ,         webra_param_string("area"      )   , ch);
    _set_motion_area( ch, webra_param_string("area") );

  return WEBRA_HOST_RETURN_SUCCESS;
}
