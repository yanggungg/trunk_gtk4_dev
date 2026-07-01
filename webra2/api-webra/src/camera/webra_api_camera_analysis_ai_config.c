#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_api_dlva.h"
#include "iux_afx.h"
#include "nf_network.h"
#include "nf_util_netif.h"
#include "webra_host_string.h"
#include "scm.h"
#include <netinet/in.h>
#include <math.h>

#include "nf_api_ipcam.h"
#include "nf_ipcam_defs.h"


/* SAME WITH DB VALUE DOMAIN ( rec.video.V0.stream.S0.rotation ) */
#define WEB_ROT_OPT_NONE 0 
#define WEB_ROT_OPT_90DEG 1 
#define WEB_ROT_OPT_270DEG 2
/* EXTRA OPT FOR WEBRA PROCESS */ 
#define WEB_ROT_OPT_NEG90DEG 3
#define WEB_ROT_OPT_NEG270DEG 4

gboolean _is_need_sync_rule_info_channel( int ch );


gboolean
validate_count_value(gint param_channel, gchar* param_string){
  if(param_string == NULL) {return FALSE;}
  if(param_channel < 0) {param_channel = 0;}
  if(param_channel > WEBRA_FEATURE_CH) {param_channel = WEBRA_FEATURE_CH;}

  gchar haystack[MAX_DATA_SIZE/4];
  gchar buff[128];
  gchar buff_line[128];
  gint val=0;
  
  gchar *needle=NULL;
  gint index_count=0, index_needle=0;

  memset(haystack, 0x00, sizeof(haystack));
  memset(buff, 0x00, sizeof(buff));
  memset(buff_line, 0x00, sizeof(buff_line));
  
  snprintf(haystack, sizeof(haystack), "%s", param_string);

  //counter valid check
  for(index_count=0; index_count<16; index_count++) {
    //initialize
    memset(buff, 0x00, sizeof(buff));
    memset(buff_line, 0x00, sizeof(buff_line));
    val = 0;

    //make needle
    snprintf(buff, sizeof(buff), "<item key=\"cam.dvabx.rule.R%d.C%d.id\"", param_channel, index_count);
    needle = g_strstr_len(haystack, strlen(haystack), buff); //search needle from haystack.
    if(needle != NULL) { //found needle!
      for(index_needle=0; needle[index_needle] != '\n'; index_needle++) {
        buff_line[index_needle] = needle[index_needle]; //copy needle to buffer_line until new-line start.
      }
      buff_line[index_needle] = '\0'; //add terminal symbol (make buff_line to string).
      // g_message("%s %d buff_line: %s", __FUNCTION__, __LINE__, buff_line);

      needle = g_strstr_len(buff_line, strlen(buff_line), "val"); //serach needle from haystack(needle is 'val').
      if(needle != NULL) {
        sscanf(needle, "val=\"%d\" \>", &val); //extract val from searched needle.
        g_message("%s %d %s val: %d", __FUNCTION__, __LINE__, buff_line, val);

        if(val >= 16) { //error if val is exceed 16.
          return FALSE;
        }
      }
    }

  }

  return TRUE;
}


typedef struct _WEBRA_AI_SETUP_BASE_AREA{
  guint basewidth;
  guint baseheight;
} WEBRA_AI_SETUP_BASE_AREA;

WEBRA_AI_SETUP_BASE_AREA
get_ai_setup_base_area( guint rotationState ){
  WEBRA_AI_SETUP_BASE_AREA baseArea = {0,};

  switch( rotationState ){
    case WEB_ROT_OPT_NONE : 
    case WEB_ROT_OPT_NEG90DEG : 
    case WEB_ROT_OPT_NEG270DEG : 
      baseArea.basewidth = 1920*2;
      baseArea.baseheight = 1080*2;
      break;
    case WEB_ROT_OPT_90DEG : 
    case WEB_ROT_OPT_270DEG : 
      baseArea.basewidth = 1080*2;
      baseArea.baseheight = 1920*2;
      break;
  }

  return baseArea;

}


WEBRA_AI_SETUP_BASE_AREA
get_ai_setup_capa_max_resolution( guint rotateState, int ch ){
  WEBRA_AI_SETUP_BASE_AREA capaMaxResolution = { 1920, 1080 };
  char str_resol_capa[17] = {0,};
  int resolWidth = 0, resolHeight = 0, tmpWidth = 0, tmpHeight = 0, index = 64 ;
  NFIPCamEncoderCap encoder_cap = {0,};

  if( 
    nf_ipcam_get_encoder_capability( ch, &encoder_cap ) != IPCAM_SETUP_RTN_FAILED
    && encoder_cap.encoder_cnt > 0 
  ){ 

    for( index; index >= 0; index-- ){
      if( encoder_cap.res_support[0] & ( (guint64)1 << index ) ){
        nf_ipcam_change_ipcamres_to_size( ( (guint64)1 << index ), &tmpWidth, &tmpHeight );  
        if( ( tmpWidth * tmpHeight ) >= ( resolWidth * resolHeight ) ){
          resolWidth = tmpWidth;
          resolHeight = tmpHeight;
        }
      }
    }
    
    switch( rotateState ){
      case WEB_ROT_OPT_NONE : 
      case WEB_ROT_OPT_NEG90DEG : 
      case WEB_ROT_OPT_NEG270DEG : 
        capaMaxResolution.basewidth = resolWidth;
        capaMaxResolution.baseheight = resolHeight;
        break;
      case WEB_ROT_OPT_90DEG : 
      case WEB_ROT_OPT_270DEG : 
        capaMaxResolution.basewidth = resolHeight;
        capaMaxResolution.baseheight = resolWidth;
        break;
    }

  }

  return capaMaxResolution;

}

void
decend_charp_array( char** array, guint length ){
  int i = 0 , j = 0;
  char* tmp = 0 ;

  if( length <= 0 ){
    return;
  }

  for( i = 0 ; i < length-1; i++ ){
    for( j = i+1 ; j < length; j++ ){
      if( array[i] < array[j] ){
        tmp = array[i];
        array[i] = array[j];
        array[j] = tmp;
      }
    }
  }
}

guint rtrim( char* trimStr ){
  int i = strlen( trimStr ) - 1;
  if( i >= 0 ){
    while( trimStr[i] == ' ' ){
      trimStr[i] = '\0';
      i--;
    } 
    return i+1; 
  }else{
    return -1;
  }
}

int
get_target_uint_value( char* fullStr, char* findTmpl, char endChar ){
  char* startIdx = strstr( fullStr, findTmpl ) + strlen( findTmpl );
  guint length = 0;
  char asciiInt[256] ={0,};

  if( startIdx == NULL ){ return 0; }

  while( *( startIdx + length ) != endChar ){ length++; }

  if( length > 0 ){
    memcpy( asciiInt, startIdx, length );
    return atoi( asciiInt );
  }else{
    return -1;
  }
}

void
rotate_coord_string_by_rotation_state( gchar* coordString, gchar* rotatedCoordString, guint rotationState ){
  gchar** coordTokens = g_strsplit( coordString, " ", -1 );
  gchar tmp[128] = {0,};
  guint index = 0, tokenCount = g_strv_length( coordTokens );
  double theta = 0;
  guint x1 = 0 , y1 = 0;
  long x2 = 0, y2 = 0; 
  WEBRA_AI_SETUP_BASE_AREA baseArea = get_ai_setup_base_area( rotationState );
  
  switch( rotationState ){
    case WEB_ROT_OPT_NONE : 
      theta = 0;
      break;
    case WEB_ROT_OPT_90DEG : 
      theta = ( M_PI * 90 ) / 180;
      break;
    case WEB_ROT_OPT_270DEG : 
      theta = ( M_PI * 270 ) / 180;
      break;
    case WEB_ROT_OPT_NEG90DEG : 
      theta = ( M_PI * -90 ) / 180;
      break;
    case WEB_ROT_OPT_NEG270DEG : 
      theta = ( M_PI * -270 ) / 180;
      break;
  }

  for( index = 0; index < tokenCount; index += 2 ){
    x1 = atoi( coordTokens[ index ] );
    y1 = atoi( coordTokens[ index+1 ] );
    x2 = (long)( ( cos( theta ) * x1 )  - ( sin( theta ) * y1 ) );
    y2 = (long)( ( sin( theta ) * x1 )  + ( cos( theta ) * y1 ) );

    switch( rotationState ){
      case WEB_ROT_OPT_90DEG : 
      case WEB_ROT_OPT_NEG270DEG : 
        x2 += baseArea.basewidth;
        break;
      case WEB_ROT_OPT_270DEG : 
      case WEB_ROT_OPT_NEG90DEG : 
        y2 += baseArea.baseheight;
        break;
    }

    snprintf( tmp, 128, "%ld %ld ", x2, y2 );
    strcat( rotatedCoordString, tmp );

  }
  rtrim( rotatedCoordString );
  g_strfreev( coordTokens );
}

void
proccessing_counter_coords( char* counterCoordString ){
  char** coordToken = g_strsplit( counterCoordString, " ", -1 );
  snprintf( counterCoordString, 64, "%s %s 0 0 0 0 0 0", coordToken[0], coordToken[1] );
  g_strfreev( coordToken );
}

gboolean
convert_to_rotated_rule_points( char* aiXmlString, int ch, guint rotationState ){
  char afterToken[ MAX_DATA_SIZE/4 ]
  , rotatedPointStr[256]
  , coordPointStr[256];
  char  TMPL_COUNTER_PT_START[128] = "<item key=\"cam.dvabx.rule.R%d.C%d.pt\" type=\"STRING\" val=\"",
        TMPL_ZONE_PT_START[128] = "<item key=\"cam.dvabx.rule.R%d.Z%d.pt\" type=\"STRING\" val=\"",
        TMPL_NCOUNTERS_START[128] = "<item key=\"cam.dvabx.rule.R%d.ncounters\" type=\"UINT\" val=\"",
        TMPL_NZONES_START[128] = "<item key=\"cam.dvabx.rule.R%d.nzones\" type=\"UINT\" val=\"",
        startString[128];
  int index = 0, lastStrIndex = 0, coordStrLength,
       nCounter = 0, nZone    = 0;
  char* ptArray[64] = {0,};
  guint ruleTypeArray[64] = {0,};
  guint ptArrLength = 0;
  
  snprintf( startString, sizeof( TMPL_NCOUNTERS_START ), TMPL_NCOUNTERS_START, ch );
  if( strstr( aiXmlString, startString ) == NULL ){
    return FALSE;
  }
  nCounter = get_target_uint_value( aiXmlString, startString, '\"' );

  snprintf( startString, sizeof( TMPL_NZONES_START ), TMPL_NZONES_START, ch );
  if( strstr( aiXmlString, startString ) == NULL ){
    return FALSE;
  }
  nZone = get_target_uint_value( aiXmlString, startString, '\"' );

  if( nCounter == -1 || nZone == -1 ){ return -1; }

  // FIND COUNTER COORD STARTING POINT 
  for( index=0; index < nCounter; index++ ){
    snprintf( startString, sizeof( TMPL_COUNTER_PT_START ),TMPL_COUNTER_PT_START, ch, index  );
    ruleTypeArray[ ptArrLength ] = 0; // COUNTER 
    ptArray[ ptArrLength++ ] = strstr( aiXmlString, startString ) + strlen( startString );
  }
  // FIND ZONE COORD STARTING POINT 
  for( index=0; index < nZone; index++ ){
    snprintf( startString, sizeof( TMPL_ZONE_PT_START ), TMPL_ZONE_PT_START, ch, index  );
    ruleTypeArray[ ptArrLength ] = 1; // ZONE
    ptArray[ ptArrLength++ ] = strstr( aiXmlString, startString ) + strlen( startString );
  }

  decend_charp_array( ptArray, ptArrLength );

  for( index = 0; index < ptArrLength; index++ ){
    memset( rotatedPointStr, 0, sizeof( rotatedPointStr ) );
    memset( afterToken, 0, sizeof( afterToken ) );
    coordStrLength = 0;
    while( *( ptArray[ index ] + coordStrLength ) != '\"' ){ coordStrLength++; }
    memcpy( coordPointStr, ptArray[ index ], coordStrLength );
    coordPointStr[ coordStrLength ] = '\0';
    coordStrLength = rtrim( coordPointStr );

    rotate_coord_string_by_rotation_state( coordPointStr, rotatedPointStr, rotationState );

    if( ruleTypeArray[ index ] == 0 ) // COUNTER 
    {
      // IGNORE ANOTHER POINT
      proccessing_counter_coords( rotatedPointStr );  
    }

    // Save after token
    memcpy( 
            afterToken, 
            ptArray[ index ] + coordStrLength, 
            strlen( aiXmlString ) - ( ( ptArray[ index ] + coordStrLength ) - aiXmlString )
          );
    
    // Append Rotated point str and after token
    memcpy( ptArray[ index ], rotatedPointStr, strlen( rotatedPointStr ) );
    memcpy( ptArray[ index ] + strlen( rotatedPointStr ),  afterToken, strlen( afterToken )+1 );
  }

  return TRUE;
  
}

int
_get_valid_channel( int param_channel ){
  
  if( param_channel < 0 ) { param_channel = 0; }
  if( param_channel >= WEBRA_FEATURE_CH ) { param_channel = WEBRA_FEATURE_CH - 1; }
  
  return param_channel;
}


gboolean
_logging_ai_set(){
  
  char curr_username[128]={0,};
  char curr_remotehost[128]={0,};
  char log_param[128*3]={0,};
  GTimeVal current_time;

  memset(curr_username, 0x00, sizeof(curr_username));
  memset(curr_remotehost, 0x00, sizeof(curr_remotehost));
  memset(log_param, 0x00, sizeof(log_param));

  g_snprintf(curr_remotehost, sizeof(curr_remotehost), "%s", webra_host_socket_get_header_remote_host());
  NfSessionManager* manager = nf_session_manager_getInstance();
  gchar *sessid = webra_host_cookie_get("ISESSIONID");

  if(sessid == NULL) {
    return FALSE;
  }

  NfSession* sess = nf_session_manager_findSession(manager, sessid);

  g_snprintf(curr_username, sizeof(curr_username), "%s", nf_session_get_usrid(sess));
  g_snprintf(log_param, sizeof(log_param), "%s@%s", curr_username, curr_remotehost);

  g_get_current_time(&current_time);
  

  nf_eventlog_put_param( &current_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_CAMERA_VCA, log_param);

  return TRUE;
}

#define USE_TYPE1
static void
_return_ai_rule_points( char* prefix ,int index, DLVA_POINT* zone_list, size_t zone_size ){

  gint i = 0, point_change_flag = FALSE;
  // guint x=0, y=0;
  double x=0.0, y=0.0;
  char buff[2500] = {0,} , buff2[64] = {0,};
  char points_return_field[256] = "%d/points"
      ,points_return_field_x[256] = "%d/points/%d/x"
      ,points_return_field_y[256] = "%d/points/%d/y";

  if( prefix != NULL ){
    snprintf( points_return_field, sizeof(points_return_field),  "%s/%s", prefix, "%d/points");
    snprintf( points_return_field_x, sizeof(points_return_field_x), "%s/%s", prefix, "%d/points/%d/x");
    snprintf( points_return_field_y, sizeof(points_return_field_y), "%s/%s", prefix, "%d/points/%d/y");
  }


  for( i = 0; i < zone_size ; i++ ){
    x = (double)zone_list[i].x;
    y = (double)zone_list[i].y;
    // type1 : point list 
    #ifdef USE_TYPE1
    webra_return_real( points_return_field_x, x, index, i);
    webra_return_real( points_return_field_y, y, index, i);
  }
    #else
    // type2 : point string
    memset(buff2, 0x00, sizeof(buff2));
    snprintf(buff2, sizeof(buff2), "%f %f", (float)x, (float)y);
    if( point_change_flag ){
      sprintf(buff, "%s %s", buff, buff2);
    }else{
      sprintf(buff, "%s", buff2);
      point_change_flag = TRUE;
    }
  }

  webra_return_string(points_return_field, buff, index);
  #endif

}

int
return_ai_rules( int channel, char* prefix ){
  gint rule_size = 0;
  aibox_rule_data* rules = NULL;
  int result = 0;
  gint i = 0;

  char event_type_return_field[256] = "%d/event_type",
       name_type_return_field[256] = "%d/name",
       count_return_field[256] = "count";

  if( prefix != NULL ){
    snprintf( event_type_return_field, sizeof(event_type_return_field), "%s/%s", prefix, "%d/event_type");
    snprintf( name_type_return_field, sizeof(name_type_return_field), "%s/%s", prefix, "%d/name");
    snprintf( count_return_field, sizeof(count_return_field), "%s/%s", prefix, "count");
  }
  result = nf_api_get_aibox_rules(channel, &rules, &rule_size);

  webra_return_int(count_return_field, rule_size);
  
  if(rules != NULL){
    for ( i = 0; i < rule_size ; i++ ){
      webra_return_string(event_type_return_field, rules[i].event_type, i);
      webra_return_string(name_type_return_field, rules[i].name, i);
      _return_ai_rule_points( prefix, i, rules[i].zone_list, rules[i].zone_size );
      // some additional flag 
    }
    
    free(rules);
  }

  return result;
}

guint
_get_rotate_state( int ch ){
  return webra_db_get_uint( "cam.C%d.corridor_view", ch );
}

gboolean
webra_api_camera_get_analysis_rule_setting_limit_func(){
  int ch = webra_param_uint("channel");

  WEBRA_AI_SETUP_BASE_AREA baseArea = get_ai_setup_base_area( _get_rotate_state( ch ) );
  WEBRA_AI_SETUP_BASE_AREA capaMaxResolution = get_ai_setup_capa_max_resolution( _get_rotate_state( ch ), ch );
  
  switch( _get_aicam_type( ch ) ){
    case WEBRA_CAM_AI_TYPE_RULE_EDITABLE_USE_CAM_ENGINE :
      webra_return_uint("limit/counter_limit", 8 );
      webra_return_uint("limit/zone_limit", 8 );
    break;
    default :
      webra_return_uint("limit/counter_limit", IVCA_MAX_CNTRS );
      webra_return_uint("limit/zone_limit", IVCA_MAX_ZONES );
    break;
  }

  webra_return_uint("limit/base_width", baseArea.basewidth );
  webra_return_uint("limit/base_height", baseArea.baseheight );
  webra_return_uint("limit/capa_max_width", capaMaxResolution.basewidth );
  webra_return_uint("limit/capa_max_height", capaMaxResolution.baseheight );
  webra_return_uint("limit/area_point_limit", IVCA_MAX_PTSPERZONE);

  return WEBRA_HOST_RETURN_SUCCESS;
}

gboolean
webra_api_camera_get_analysis_counter_count_func(){
  int ch = webra_param_uint("channel");
  guint index_counter=0;
  int counter[ IVCA_MAX_CNTRS ];
  int count_counter=0;
  
  memset(counter, 0x00, sizeof(counter));
  
  count_counter = nf_get_counter_value( ch, counter );
  for( index_counter=0; index_counter< IVCA_MAX_CNTRS; index_counter++ ) {
    if( index_counter < count_counter ) {
      webra_return_int( "counter/%d", counter[index_counter], index_counter );
    } else {
      webra_return_int( "counter/%d", 0, index_counter );
    }
  }
  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_analysis_ai_config_xml_func(){
  guint ch = _get_valid_channel( webra_param_uint( "channel" ) );
  //aibox, aicamera rule data
  gchar ai_xml_data[MAX_DATA_SIZE/4] = {0,}, 
        base64_ai_xml_data[MAX_DATA_SIZE/4] = {0,};


  // RULE EDITABLE CAMERA SYNC
  if( _is_need_sync_rule_info_channel( ch ) ){
    nf_ipcam_get_ai_rule_engine( ch );
  }

  nf_ipcam_ai_config_xml_export(ai_xml_data, ch, 0);
  if( !convert_to_rotated_rule_points( ai_xml_data, ch , _get_rotate_state( ch ) ) ){
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }
  
  base64_encode( ai_xml_data, strlen(ai_xml_data), base64_ai_xml_data );

  webra_return_string( "ai_config/xml_data", base64_ai_xml_data );
  webra_return_uint( "ai_config/engine_activation", webra_db_get_boolean( "cam.dvabx.cfg.R%d.en_engine", ch ) );

  return WEBRA_HOST_RETURN_SUCCESS;
}

 WEBRA_HOST_RETURN_CODE
webra_api_camera_set_analysis_ai_config_xml_func(){
  FILE *fp = NULL;
  guint ch = _get_valid_channel( webra_param_uint( "channel" ) );
  gchar filepath[50] = {0,}
        , ai_xml_data[MAX_DATA_SIZE/4] = {0,}
        , base64_ai_xml_data[MAX_DATA_SIZE/4] = {0,};
  guint rotateState = _get_rotate_state( ch ); 

  snprintf(base64_ai_xml_data, sizeof(base64_ai_xml_data), "%s", webra_param_string("xml_data"));
  base64_decode(base64_ai_xml_data, strlen(base64_ai_xml_data), ai_xml_data);

  switch( rotateState ){
    case WEB_ROT_OPT_90DEG :
      rotateState = WEB_ROT_OPT_NEG90DEG;
      break;
    case WEB_ROT_OPT_270DEG : 
      rotateState = WEB_ROT_OPT_NEG270DEG;
      break;
  }

  if( !convert_to_rotated_rule_points( ai_xml_data, ch , rotateState ) ){
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  if( validate_count_value(ch, ai_xml_data) == FALSE ) {
    return WEBRA_HOST_RETURN_INVALID_PARAM;
  }

  snprintf(filepath, sizeof(filepath), "/tmp/ai_%d", ch);

  fp = fopen( filepath, "w" );
  fprintf( fp, "%s", ai_xml_data );
  fclose( fp );

  if( strlen( ai_xml_data ) >= 100 ) {
    nf_ipcam_ai_config_xml_import( filepath, ch );
  }

  if( !_logging_ai_set() ) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  nf_notify_fire_params("sysdb_change", NF_SYSDB_CATE_CAM, ( 1 << ch ), SYSDB_SUB_CATE_CAM_AI, 0);

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE  
webra_api_camera_analysis_get_aibox_rule_func() {

  guint channel=0;
  gint result=0;

  channel=webra_param_uint("channel");
  result = return_ai_rules(channel, NULL);

  return WEBRA_HOST_RETURN_SUCCESS;
}