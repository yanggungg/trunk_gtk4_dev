#include "webra_host.h"
#include "webra_host_api.h"
#include "webra_host_api_param.h"
#include "nf_api_dva_eventlog.h"
#include "nf_netsvr.h"
#include "nf_netsvr_drdef.h"
#include "dvatext.h"
#include "nf_webra_def.h"
#include "nf_meta_data.h"
#include <itx_ai_def.h>

    #define AI 0
    #define BUILT_IN 1
//  #define DEBUG_AI_EVENTLOG

    WEBRA_HOST_RETURN_CODE
webra_api_search_dva_event_func() {
#ifdef WEB_SUPPORT_AI == 1
    NF_LOG_DATA         *elem;

    NF_DVA_LOG_PARAM param;
    NF_DVA_LOG_PARAM param_temp;
    NF_DVA_LOG_RESULT_HEADER header;

    WEBBASE_DVA_LOG_DATA_LIST dva_log_list;

    struct tm stTime, edTime;

    int i, type = 0;
    int request_count=0, 
        result_count=0,
        send_size=0,
        result=0,
        engine=0;

    char convert_search_str[512];
    
    gboolean dston;
    guint64 logid,
            log_id_overflow,
            temp_start_time,
            temp_end_time;

    memset( &stTime, 0x00, sizeof(struct tm) );
    memset( &edTime, 0x00, sizeof(struct tm) );
    memset( &param, 0, sizeof(NF_DVA_LOG_PARAM) );
    memset( &param_temp, 0, sizeof(NF_DVA_LOG_PARAM) );
    memset( &param.log_param, 0, sizeof(NF_DVA_LOG_PARAM) );
    memset( &param.log_param.param1_mask, 0x00, sizeof(param.log_param.param1_mask) );

    request_count = param.log_param.request_count;

    if(request_count <= 0) {
        request_count = 30;
    }
    elem = g_malloc0(sizeof(NF_LOG_DATA) * request_count);

    stTime.tm_year = webra_param_uint("fromyear") - 1900;
    stTime.tm_mon = webra_param_uint("frommonth");
    stTime.tm_mday = webra_param_uint("fromday");
    stTime.tm_hour = webra_param_uint("fromhour");
    stTime.tm_min = webra_param_uint("fromminute");
    stTime.tm_sec = webra_param_uint("fromsecond");
    edTime.tm_year = webra_param_uint("toyear") - 1900;
    edTime.tm_mon = webra_param_uint("tomonth");
    edTime.tm_mday = webra_param_uint("today");
    edTime.tm_hour = webra_param_uint("tohour");
    edTime.tm_min = webra_param_uint("tominute");
    edTime.tm_sec = webra_param_uint("tosecond");
    dston = webra_db_get_boolean("sys.date.daylight");
    {
      param.log_param.time_begin.tv_sec = mktime(&stTime);
      param.log_param.time_end.tv_sec = mktime(&edTime);

      if (dston == TRUE) {
        if (_web_datetime_is_dst(param.log_param.time_begin.tv_sec)) {
            param.log_param.time_begin.tv_sec -= 3600;
        }
        if (_web_datetime_is_dst(param.log_param.time_end.tv_sec)) {
            param.log_param.time_end.tv_sec -= 3600;
        }
      }
    }

    param.log_param.request_count = webra_param_int("count");
    param.match_case = webra_param_int("match_case");
    param.match_whole = webra_param_int("match_whole");

    for(i = 0; i < WEBRA_FEATURE_CH; i++) {
        if(webra_param_int("check_ch%d", i) == 1) {
            param.log_param.param1_mask[LOG_P1_MASKOFS_DVA + i/8] |= (1<<((i%8)));
        } else {
            param.log_param.param1_mask[LOG_P1_MASKOFS_DVA + i/8] &= ~(1<<((i%8)));
        }
    }

    engine = webra_param_int("engine");
    param.log_param.mode = webra_param_uint("mode");
    param.dva_type_mask = webra_param_uint("dva_type_mask");
    param.log_param.type_mask = LT_MASK_DVA;

    if(engine == 0) { // AI BOX/AI CAMERA
      param.dva_type_mask = (1<<DVA_AI_DETECTION);
    } else { // BUILT-IN
      g_message("[WebRA] search keyword convert str : %s", webra_param_string("search_str"));
      // snprintf(param.search_str, sizeof(param.search_str), "%s", webra_param_string("search_str"));
      dvatext_translate_to_engitem(webra_param_string("search_str"), convert_search_str, sizeof(convert_search_str));
      snprintf(param.search_str, sizeof(param.search_str), "%s", convert_search_str);

      g_message("[WebRA] search keyword convert str : %s", param.search_str);

      if(param.log_param.mode == 0) {
        param.dva_type_mask = (1<<DVA_INTRUSION_DETECTION);
      } else { // type == 1
        param.dva_type_mask = (1<<DVA_ILLEGAL_PARKING);
      }
    }
    if(engine == 0) {
      param.dva_type_mask = (1<<DVA_AI_DETECTION);
    } else {
      if(param.log_param.mode == DVA_ILLEGAL_PARKING) {
        param.dva_type_mask = (1 << DVA_ILLEGAL_PARKING);
        type = DVA_ILLEGAL_PARKING;
      }
      // else if(get_log.mode == DVA_LPR) {
      //     param.dva_type_mask = (1 << DVA_LPR);
      //     type = DVA_LPR;
      // }
      else { // param.log_param.mode == DVA_INTRUSION_DETECTION
          param.dva_type_mask = (1 << DVA_INTRUSION_DETECTION);
          type = DVA_INTRUSION_DETECTION;
      }
    }

    param.log_param.direction = webra_param_uint("direction");

    if(param.log_param.direction == NF_LOG_PARAM_DIR_FORWARD) {
        g_message("Search NVR Direction : NF_LOG_PARAM_DIR_FORWARD");
        // param.log_param.time_search.tv_sec = param.log_param.time_begin;
        param.log_param.time_search.tv_sec = param.log_param.time_begin.tv_sec;
    } else {
        g_message("Search NVA Direction : NF_LOG_PARAM_DIR_BACKWARD");
        param.log_param.time_search.tv_sec = param.log_param.time_end.tv_sec;
    }

    g_message("[WebRA] Search DVA log begin : %ld", param.log_param.time_begin);
    g_message("[WebRA] Search DVA log end : %ld", param.log_param.time_end);
    
    logid = (guint64)webra_param_int("log_id");
    if(webra_param_int("log_id_overflow") != NULL || webra_param_int("log_id_overflow") > 0) {
        log_id_overflow = (guint64)webra_param_int("log_id_overflow");
        logid += (log_id_overflow * 100000000);
    }

    if(logid == 0) {
        param.log_param.mode = NF_LOG_PARAM_MODE_TIME;
        param.log_param.log_id = -1;

        g_message("Search DVA mode : NF_LOG_PARAM_MODE_TIME");
        g_message("Search DVA logid : %lld", param.log_param.log_id);
        g_message("Search DVA search : %ld", param.log_param.time_begin);
    }
    else {
        param.log_param.mode = NF_LOG_PARAM_MODE_LOGID;
        param.log_param.log_id = logid;

        g_message("Search DVA mode : NF_LOG_PARAM_MODE_LOGID");
        g_message("Search DVA logid : %lld", param.log_param.log_id);
        g_message("Search DVA search : %ld", param.log_param.time_end);
    }

    memcpy(&param_temp, &param, sizeof(NF_DVA_LOG_PARAM));
    result = nf_dva_eventlog_get(&param, &header, elem);

    result_count = header.log_result_header.result_count;

    gboolean isdst = nf_sysdb_get_bool("sys.date.daylight");

    for(i = 0; i < result_count; i++) {
      if (elem[i].type == DVA_AI_DETECTION) {

      } else {
        WEBBASE_DVA_LOG_DATA *temp = (WEBBASE_DVA_LOG_DATA *) & (elem[i].text);
        char name[64];
        GTimeVal tval;

        GUINT64_TO_GTIMEVAL(elem[i].timestamp, tval);

        dva_log_list.log_data[i].timestamp = tval.tv_sec;
        dva_log_list.log_data[i].timestampl = tval.tv_usec/5000;
        dva_log_list.log_data[i].type = elem[i].type;
        dva_log_list.log_data[i].param1 = elem[i].param1;
        dva_log_list.log_data[i].param2 = elem[i].param2;
        dva_log_list.log_data[i].log_id = elem[i].log_id;

        memset(name, 0x00, sizeof(name));
        memcpy(&dva_log_list.log_data[i].dva_log, temp, sizeof(WEBBASE_DVA_LOG_DATA));

        // snprintf(name, sizeof(name), "%s", param.search_str);

        guint timestamp = elem[i].timestamp / 1000000000;

        time_t ltime;
        struct tm st;
    
        ltime = (timestamp);
        websvr_get_localtime(&ltime, isdst, &st);
        webra_return_uint("log%d/year", st.tm_year+1900, i);
        webra_return_uint("log%d/mon", st.tm_mon, i);
        webra_return_uint("log%d/mday", st.tm_mday, i);
        webra_return_uint("log%d/hour", st.tm_hour, i);
        webra_return_uint("log%d/min", st.tm_min, i);
        webra_return_uint("log%d/sec", st.tm_sec, i);

        webra_return_int("log%d/timestamp", dva_log_list.log_data[i].timestamp, i);
        webra_return_uint("log%d/param1", elem[i].param1, i);
        webra_return_uint("log%d/param2", elem[i].param2, i);
        webra_return_uint("log%d/type", elem[i].type, i);
        webra_return_string("log%d/text", name, i);

        if(elem[i].type == DVA_INTRUSION_DETECTION) {
            memcpy(name, dva_log_list.log_data[i].dva_log.intrusion_detection.name, sizeof(dva_log_list.log_data[i].dva_log.intrusion_detection.name));
            dvatext_translate_to_uxitem(elem[i].text, name, sizeof(name));
            webra_return_uint("log%d/confidence", (int)(dva_log_list.log_data[i].dva_log.intrusion_detection.confidence * 100), i);
        }
        else if(elem[i].type == DVA_ILLEGAL_PARKING) {
            memcpy(name, dva_log_list.log_data[i].dva_log.illegal_parking.name, sizeof(dva_log_list.log_data[i].dva_log.illegal_parking.name));
            dvatext_translate_to_uxitem(elem[i].text, name, sizeof(name));
            webra_return_uint("log%d/confidence", (int)(dva_log_list.log_data[i].dva_log.illegal_parking.confidence * 100), i);
        }
        else if(elem[i].type == DVA_LPR) {
            memcpy(name, dva_log_list.log_data[i].dva_log.lpr.name, sizeof(dva_log_list.log_data[i].dva_log.illegal_parking.name));
            dvatext_translate_to_uxitem(elem[i].text, name, sizeof(name));
        }

        if(elem[i].log_id > 100000000) {
            guint64 tmp_overflow = elem[i].log_id / 100000000;
            guint64 tmp_log_id = elem[i].log_id - ( tmp_overflow * 100000000 );
            webra_return_long("log%d/log_id_overflow", tmp_overflow, i);
            webra_return_long("log%d/log_id", tmp_log_id, i);
        }
        else {
            webra_return_long("log%d/log_id_overflow", 0, i);
            webra_return_long("log%d/log_id", elem[i].log_id, i);
        }

      }
    }

    dva_log_list.count = result_count;
    webra_return_int("result_count", dva_log_list.count);

    g_message("[%d]result_count : %d", __LINE__, result_count);

    // if(header.log_result_header.result_count < request_count) {
    //     header.log_id_last = 0;
    // }
    // else {
    //     NF_LOG_DATA *elem_temp;
    //     NF_DVA_LOG_RESULT_HEADER header_temp;

    //     elem_temp = g_malloc0(sizeof(NF_LOG_DATA) * param.log_param.request_count);

    //     param.log_param.mode = NF_LOG_PARAM_MODE_LOGID;
    //     param.log_param.log_id = header.log_id_last;

    //     result = nf_dva_eventlog_get(&param, &header_temp, elem_temp);

    //     g_message("log count : %d", header_temp.log_result_header.result_count);
    //     g_message("next result : %d", result);
    //     g_message("Request count : %d", param.log_param.request_count);
    
    //     if(header_temp.log_result_header.result_count <= 0) {
    //     g_message("======= %d ========tt", __LINE__);
    //     header.log_id_last = 0;
    //     }

    //     g_free(elem_temp);
    // }

    g_free(elem);
    // g_free(elem_old);

    return WEBRA_HOST_RETURN_SUCCESS;
#endif
    
}

WEBRA_HOST_RETURN_CODE
webra_api_search_ai_get_event_list_func(){
    FILE *fp;
    char event_list[1024]={0,};
    int i = 0 ;

    if ( g_file_test(GENERIC_FILE, G_FILE_TEST_EXISTS) ){
        fp = fopen(GENERIC_FILE, "r");

        if( fp != NULL ) {
            fgets(event_list, sizeof(event_list), fp);
        }   
        i = strlen(event_list);
        if( i > 0){
            event_list[i-1] = 0;
        }

        fclose(fp);
    }

    webra_return_string("event_list_str", event_list);
    
    return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_search_ai_event_func() {
#ifdef WEB_SUPPORT_AI == 1
    NF_DVA_LOG_RESULT_HEADER header;
    NF_DVA_LOG_PARAM         param;
    NF_DVA_LOG_DATA    log_data_dlva;
    ai_rule_event_t      log_data_ai;
    ai_fr_log_t          log_data_ai_fr;
    ai_lpr_log_t         log_data_ai_lpr;
    ai_generic_log_t log_data_generic;
    int box_count = 0;

    NF_LOG_DATA elem[21];
    NF_LOG_INFO log_info;
    
    int index_log=0, index_result=0, index_rect=0, index_ch=0;
    int ret=0, dva_type_mask=0, type=0, engine=0;

    char convert_search_str[512];
    char search_topic[512];
    char confidence[10];
    char plate_number[10];
    char name[64];
    char caption_list[1024] = {0,};
    
    struct tm start_time, end_time;
    gboolean dst_on=FALSE;
    guint64 log_id=0, log_id_overflow=0, last_log_id=0;

    gboolean fr_group_selected_unassigned_only  = FALSE;

    //initializing
    memset(&header, 0x00, sizeof(NF_DVA_LOG_RESULT_HEADER));
    memset(&param, 0x00, sizeof(NF_DVA_LOG_PARAM));
    memset(&log_data_dlva, 0x00, sizeof(NF_DVA_LOG_DATA));
    memset(&log_data_ai, 0x00, sizeof(ai_rule_event_t));
    memset(&log_data_ai_fr, 0x00, sizeof(ai_fr_log_t));
    memset(&log_data_ai_lpr, 0x00, sizeof(ai_lpr_log_t));
    memset(convert_search_str, 0x00, sizeof(convert_search_str));
    memset(search_topic, 0x00, sizeof(search_topic));

    memset(&start_time, 0x00, sizeof(struct tm));
    memset(&end_time, 0x00, sizeof(struct tm));

    memset(elem, 0x00, sizeof(NF_LOG_DATA)*21);
    memset(&log_info, 0x00, sizeof(NF_LOG_INFO));

    memset(param.log_param.param1_mask, 0xff, sizeof(param.log_param.param1_mask));
    for(index_ch=0; index_ch<WEBRA_FEATURE_CH; index_ch++) {
        if (webra_param_uint("check_ch%d", index_ch) == 1) {
            param.log_param.param1_mask[LOG_P1_MASKOFS_DVA + index_ch/8] |= (1<<(index_ch%8));
        } else {
            param.log_param.param1_mask[LOG_P1_MASKOFS_DVA + index_ch/8] &= ~(1<<(index_ch%8));
        }
    }

    param.log_param.type_mask |= LT_MASK_DVA;
    param.log_param.request_count = webra_param_uint("count");
    if (param.log_param.request_count > 11) {
      param.log_param.request_count = 11;
    }
    if (param.log_param.request_count < 0) {
      param.log_param.request_count = 0;
    }

    start_time.tm_year = webra_param_uint("fromyear") - 1900;
    start_time.tm_mon = webra_param_uint("frommonth");
    start_time.tm_mday = webra_param_uint("fromday");
    start_time.tm_hour = webra_param_uint("fromhour");
    start_time.tm_min = webra_param_uint("fromminute");
    start_time.tm_sec = webra_param_uint("fromsecond");
    end_time.tm_year = webra_param_uint("toyear") - 1900;
    end_time.tm_mon = webra_param_uint("tomonth");
    end_time.tm_mday = webra_param_uint("today");
    end_time.tm_hour = webra_param_uint("tohour");
    end_time.tm_min = webra_param_uint("tominute");
    end_time.tm_sec = webra_param_uint("tosecond");
    
    dst_on = webra_db_get_boolean("sys.date.daylight");

    param.log_param.time_begin.tv_sec = mktime(&start_time);
    param.log_param.time_end.tv_sec = mktime(&end_time);

#ifdef DEBUG_AI_EVENTLOG
    g_message("%s %d start_time.tm_year: %d", __FUNCTION__, __LINE__, start_time.tm_year);
    g_message("%s %d start_time.tm_mon: %d", __FUNCTION__, __LINE__, start_time.tm_mon);
    g_message("%s %d start_time.tm_mday: %d", __FUNCTION__, __LINE__, start_time.tm_mday);
    g_message("%s %d start_time.tm_hour: %d", __FUNCTION__, __LINE__, start_time.tm_hour);
    g_message("%s %d start_time.tm_min: %d", __FUNCTION__, __LINE__, start_time.tm_min);
    g_message("%s %d start_time.tm_sec: %d", __FUNCTION__, __LINE__, start_time.tm_sec);
    g_message("%s %d end_time.tm_year: %d", __FUNCTION__, __LINE__, end_time.tm_year);
    g_message("%s %d end_time.tm_mon: %d", __FUNCTION__, __LINE__, end_time.tm_mon);
    g_message("%s %d end_time.tm_mday: %d", __FUNCTION__, __LINE__, end_time.tm_mday);
    g_message("%s %d end_time.tm_hour: %d", __FUNCTION__, __LINE__, end_time.tm_hour);
    g_message("%s %d end_time.tm_min: %d", __FUNCTION__, __LINE__, end_time.tm_min);
    g_message("%s %d end_time.tm_sec: %d", __FUNCTION__, __LINE__, end_time.tm_sec);
#endif
    //PARAM SETTING FOR GETTING LOG 
    if(dst_on == TRUE) {
        if (_web_datetime_is_dst(param.log_param.time_begin.tv_sec))
        {
            param.log_param.time_begin.tv_sec -= 3600;
        }
        if (_web_datetime_is_dst(param.log_param.time_end.tv_sec))
        {
            param.log_param.time_end.tv_sec -= 3600;
        }
    }

    if(param.log_param.time_end.tv_sec == 0) {
      param.log_param.time_end.tv_sec = param.log_param.time_begin.tv_sec + (1*60*10);
      param.log_param.time_end.tv_usec =   param.log_param.time_begin.tv_usec;
    }

    param.log_param.direction = webra_param_uint("direction");
    if(param.log_param.direction == 0) {
        param.log_param.direction = NF_LOG_PARAM_DIR_FORWARD;
        param.log_param.time_search.tv_sec = param.log_param.time_begin.tv_sec;
        param.log_param.time_search.tv_usec = param.log_param.time_begin.tv_usec;
    } else {
        param.log_param.direction = NF_LOG_PARAM_DIR_BACKWARD;
        param.log_param.time_search.tv_sec = param.log_param.time_end.tv_sec;
        param.log_param.time_search.tv_usec = param.log_param.time_end.tv_usec;
    }

    log_id = (guint64)webra_param_int("log_id");
    log_id_overflow = (guint64)webra_param_int("log_id_overflow");
    if(log_id_overflow != NULL && log_id_overflow > 0) {
        log_id += (log_id_overflow * 100000000);
    }

    if(log_id == 0 ) {
      param.log_param.mode = NF_LOG_PARAM_MODE_TIME;
      param.log_param.log_id = -1;
    } else {
      param.log_param.mode = NF_LOG_PARAM_MODE_LOGID;
      param.log_param.log_id = log_id;
    }

    engine = webra_param_uint("engine");
    type = webra_param_uint("type");

    if(engine == AI) { // AI BOX, AI CAMERA
        switch( type ){
        	case 999 :
                param.dva_type_mask |= (1<<DVA_AI_GENERIC); // GENERIC
        		param.dva_type_mask |= (1<<DVA_AI_DETECTION); // OBJ_DETECTION
        		param.dva_type_mask |= (1<<DVA_AI_FR_DETECTION); // FR_DETECTION
        		param.dva_type_mask |= (1<<DVA_AI_LPR_DETECTION); // LPR_DETECTION
                break;
            case 0 : 
                param.dva_type_mask = (1<<DVA_AI_DETECTION); // OBJ_DETECTION
                break;
            case 1 :
                param.dva_type_mask = (1<<DVA_AI_FR_DETECTION); // FR_DETECTION
                break;
            case 2 :
                param.dva_type_mask = (1<<DVA_AI_LPR_DETECTION); // LPR_DETECTION
                break;
        }
    } else { // BUILT-IN
        if(type == 0) {
            param.dva_type_mask = (1<<DVA_INTRUSION_DETECTION);
        } else {
            param.dva_type_mask = (1<<DVA_ILLEGAL_PARKING);
        }
    }

    if(engine == AI) {
        // SEARCH STRING SETTING
        switch( type ){
        	case 999 : // GENERIC
        		param.event_mask = webra_param_uint("event_type_mask"); // Only AI
		        param.match_case = webra_param_boolean("match_case");
		        param.match_whole = webra_param_boolean("match_whole");
		
		        snprintf(caption_list, sizeof(caption_list), "%s", webra_param_string("search_str"));
		        param.caption_list = caption_list;
		        param.caption_list_len = strlen(caption_list);
		
		        snprintf(param.search_str[0], sizeof(param.search_str[0]), "%s", webra_param_string("keyword0"));
		        snprintf(param.search_str[1], sizeof(param.search_str[1]), "%s", webra_param_string("keyword1"));
		        snprintf(param.search_str[2], sizeof(param.search_str[2]), "%s", webra_param_string("keyword2"));
		        param.search_str_len[0] = strlen(param.search_str[0]);
		        param.search_str_len[1] = strlen(param.search_str[1]);
		        param.search_str_len[2] = strlen(param.search_str[2]);
		
		        param.operation[0] = webra_param_uint("operation0");
		        param.operation[1] = webra_param_uint("operation1");
        		break;
            case 0 :  // OBJ_DETECTION
                snprintf((char*)(param.search_str), sizeof(param.search_str), "%s", webra_param_string("search_str"));
                break;
            case 1 : // FR_DETECTION 
                
                //NAME
                snprintf((char*)(param.search_str), sizeof(param.search_str), "%s", webra_param_string("fr_name_str"));
                param.search_str_enable = strlen((char*)(param.search_str)) != 0;
                
                //GROUPS
                    //UNREGISTED
                param.fr_unregistered_enable = webra_param_boolean("fr_unregistered_selected");
                param.fr_unassinged_group_enable = webra_param_boolean("fr_unassigned_group_selected");
                param.search_str1_enable = webra_param_boolean("fr_group_selected");
                snprintf(param.search_str1, sizeof(param.search_str1), "%s", webra_param_string("fr_groups_str"));

                // SPECIAL FILTER APPLY
                
                if( param.search_str1_enable ){

                    // 1. GROUP FILTER ENABLE BUT NO GROUP SELECTED WITH NOT SEARCH NAME => NO RESULT
                    if( !param.fr_unregistered_enable 
                    &&  ( strlen(param.search_str1) == 0 )
                    && !param.fr_unassinged_group_enable 
                    && !param.search_str_enable ){
                        g_message("[%s] [%d] NO GROUP SELECTED WITH NOT SEARCH NAME => NO RESULT  ", __FUNCTION__, __LINE__);
                        webra_return_int("result_count", 0);
                        return WEBRA_HOST_RETURN_SUCCESS;
                    }

                    // 2. UNREGISTED ONLY WITH SEARCH NAME => NO RESULT
                    if( param.fr_unregistered_enable 
                    &&  ( strlen(param.search_str1) == 0 )
                    && !param.fr_unassinged_group_enable 
                    && param.search_str_enable ){
                        g_message("[%s] [%d] UNREGISTED ONLY WITH SEARCH NAME => NO RESULT  ", __FUNCTION__, __LINE__);
                        webra_return_int("result_count", 0);
                        return WEBRA_HOST_RETURN_SUCCESS;
                    }

                    // 3. UNREGISTERED ONLY - unusable
                    if( param.fr_unregistered_enable 
                    && ( strlen(param.search_str1) == 0 ) 
                    && !param.fr_unassinged_group_enable 
                    && !param.search_str_enable ){
                        g_message("[%s] [%d] UNREGISTERED ONLY  ", __FUNCTION__, __LINE__);

                        fr_group_selected_unassigned_only = TRUE; // what?

                    }

                    // 4. GROUP - UNASSIGNED ONLY
                    if( !param.fr_unregistered_enable 
                    && ( strlen(param.search_str1) == 0 ) 
                    && param.fr_unassinged_group_enable 
                    ){
                        g_message("[%s] [%d] UNASSIGNED ONLY  ", __FUNCTION__, __LINE__);

                        fr_group_selected_unassigned_only = TRUE;

                    }

                    if( param.fr_unregistered_enable 
                    && ( strlen(param.search_str1) == 0 ) 
                    && param.fr_unassinged_group_enable 
                    ){

                        fr_group_selected_unassigned_only = TRUE;

                    }

                        
                }
                //GENDER
                snprintf(param.search_str2, sizeof(param.search_str2), "%s", webra_param_string("fr_gender_str"));
                param.search_str2_enable = strlen(param.search_str2) != 0;
                
                break;
            case 2 : // LPR_DETECTION
                //PLATE NUMBER
                snprintf((char*)(param.search_str), sizeof(param.search_str), "%s", webra_param_string("lpr_plate_str"));
                param.search_str_enable = strlen((char*)(param.search_str)) != 0;
                
                param.lpr_grp_mask = webra_param_uint("lpr_group_mask");
                break;
        }

        //param.search_str_len = strlen(param.search_str);
        param.search_str1_len = fr_group_selected_unassigned_only ? 1 : strlen(param.search_str1);
        param.search_str2_len = strlen(param.search_str2);
        
        param.event_mask = webra_param_uint("event_type_mask"); // Only AI
        
        #ifdef DEBUG_AI_EVENTLOG
            //g_message("%s %d param.search_str: %s", __FUNCTION__, __LINE__, param.search_str);
            g_message("%s %d param.search_str1: %s", __FUNCTION__, __LINE__, param.search_str1);
            g_message("%s %d param.search_str2: %s", __FUNCTION__, __LINE__, param.search_str2);
            g_message("%s %d param.search_str_enable: %d", __FUNCTION__, __LINE__, param.search_str_enable);
            g_message("%s %d param.search_str1_enable: %d", __FUNCTION__, __LINE__, param.search_str1_enable);
            g_message("%s %d param.search_str2_enable: %d", __FUNCTION__, __LINE__, param.search_str2_enable);
            g_message("%s %d param.fr_unassinged_group_enable: %d", __FUNCTION__, __LINE__, param.fr_unassinged_group_enable);
            g_message("%s %d param.fr_unregistered_enable: %d", __FUNCTION__, __LINE__, param.fr_unregistered_enable);
            g_message("%s %d param.lpr_grp_mask: %d", __FUNCTION__, __LINE__, param.lpr_grp_mask);
            g_message("%s %d param.event_mask: %d", __FUNCTION__, __LINE__, param.event_mask);
        #endif
        #ifdef DEBUG_AI_EVENTLOG
        g_message("[%s][%d] __ test generic param __ : dva_type_mask [%d] ", __FUNCTION__, __LINE__, param.dva_type_mask);
        g_message("[%s][%d] __ test generic param __ : event_mask [%d] ", __FUNCTION__, __LINE__, param.event_mask);
        g_message("[%s][%d] __ test generic param __ : match_case [%d] ", __FUNCTION__, __LINE__, param.match_case);
        g_message("[%s][%d] __ test generic param __ : match_whole [%d] ", __FUNCTION__, __LINE__, param.match_whole);
        g_message("[%s][%d] __ test generic param __ : caption list [%s] ", __FUNCTION__, __LINE__, param.caption_list);
        g_message("[%s][%d] __ test generic param __ : caption_list_len [%d] ", __FUNCTION__, __LINE__, param.caption_list_len);
        g_message("[%s][%d] __ test generic param __ : keyword0 [%s] ", __FUNCTION__, __LINE__, param.search_str[0]);
        g_message("[%s][%d] __ test generic param __ : keyword1 [%s] ", __FUNCTION__, __LINE__, param.search_str[1]);
        g_message("[%s][%d] __ test generic param __ : keyword2 [%s] ", __FUNCTION__, __LINE__, param.search_str[2]);
        g_message("[%s][%d] __ test generic param __ : keyword0 len [%d] ", __FUNCTION__, __LINE__, param.search_str_len[0]);
        g_message("[%s][%d] __ test generic param __ : keyword1 len [%d] ", __FUNCTION__, __LINE__, param.search_str_len[1]);
        g_message("[%s][%d] __ test generic param __ : keyword2 len [%d] ", __FUNCTION__, __LINE__, param.search_str_len[2]);
        g_message("[%s][%d] __ test generic param __ : operation0 [%d] ", __FUNCTION__, __LINE__, param.operation[0]);
        g_message("[%s][%d] __ test generic param __ : operation1 [%d] ", __FUNCTION__, __LINE__, param.operation[1]);
#endif
    } else { // BUILT-IN
        dvatext_translate_to_engitem(webra_param_string("search_str"), convert_search_str, sizeof(convert_search_str));
        snprintf((char*)(param.search_str), sizeof(param.search_str), "%s", convert_search_str);
    }

#ifdef DEBUG_AI_EVENTLOG
    g_message("param.dva_type_mask : %d ", param.dva_type_mask);
    g_message("[WebRA/ai_search] search keyword convert str : %s", param.search_str);
    g_message("param.event_mask : 0x%08x ", param.event_mask);
#endif


    //GETTING LOGS
    ret = nf_dva_eventlog_get(&param, &header, elem);
    // ret = nf_eventlog_get(&param, &header, elem, NULL);

    if(ret==0) {
      g_message("[%s %d] LOG RESULT IS 0", __FUNCTION__, __LINE__);
      g_message("%s %d", __FUNCTION__, __LINE__);
    }

#ifdef DEBUG_AI_EVENTLOG
    g_message("%s %d result_count: %d", __FUNCTION__, __LINE__, header.log_result_header.result_count);
#endif

    //GENERATE RETURN LOG 
    for(index_log=0, index_result=0; index_log<(header.log_result_header.result_count); index_log++) {
        
        box_count = 0;
        memset(confidence, 0x00, sizeof(confidence));
 
        // AI LOG TYPE FILTERRING  - AI GENERIC
        // ELEM - copy to -> ai_generic_log_t
        if(elem[index_log].type == LT_DVA && 
            ( elem[index_log].param2 == DVA_AI_GENERIC || elem[index_log].param2 == DVA_AI_DETECTION
            || elem[index_log].param2 == DVA_AI_FR_DETECTION || elem[index_log].param2 == DVA_AI_LPR_DETECTION )) {
            memset(&log_data_generic, 0x00, sizeof(ai_generic_log_t));
            memcpy(&log_data_generic, elem[index_log].text, sizeof(ai_generic_log_t));

			switch(log_data_generic.type) 
            {
                case IVCA_ET_GENERIC :
                    webra_return_string("%d/topic", log_data_generic.caption, index_log);
#ifdef DEBUG_AI_EVENTLOG
                    g_message("%s %d topic : %s / %s", __FUNCTION__, __LINE__, "generic", log_data_generic.caption);
#endif
                    break;
                default :
                    return FALSE;
            }

            webra_return_uint("%d/type", log_data_generic.type, index_log);
            webra_return_uint("%d/ch", log_data_generic.ch, index_log);
            for(index_rect=0; index_rect<2; index_rect++) {
                webra_return_real("%d/box/%d", log_data_generic.event_area[index_rect].x, index_log, box_count++);
                webra_return_real("%d/box/%d", log_data_generic.event_area[index_rect].y, index_log, box_count++);
            }
            
            // webra_return_uint("%d/confidence", (int)(log_data_generic.confidence * 100), index_log);
            webra_return_uint("%d/timestamp", log_data_generic.timestamp, index_log);
            webra_return_uint("%d/timestampl", log_data_generic.timestampl, index_log);
            webra_return_string("%d/caption", log_data_generic.caption, index_log);
            webra_return_string("%d/title", log_data_generic.title, index_log);
            webra_return_string("%d/discription", log_data_generic.description, index_log);
            

#ifdef DEBUG_AI_EVENTLOG
            g_message("%s %d log_data_generic.type: %d", __FUNCTION__, __LINE__, log_data_generic.type);
            g_message("%s %d log_data_generic.ch: %d", __FUNCTION__, __LINE__, log_data_generic.ch);
            g_message("%s %d log_data_generic.timestamp: %d", __FUNCTION__, __LINE__, log_data_generic.timestamp);
            g_message("%s %d log_data_generic.timestampl: %d", __FUNCTION__, __LINE__, log_data_generic.timestampl);
            g_message("%s %d log_data_generic.event_area[0].x: %f", __FUNCTION__, __LINE__, log_data_generic.event_area[0].x);
            g_message("%s %d log_data_generic.event_area[0].y: %f", __FUNCTION__, __LINE__, log_data_generic.event_area[0].y);
            
            g_message("%s %d log_data_generic.event_area[1].x: %f", __FUNCTION__, __LINE__, log_data_generic.event_area[1].x);
            g_message("%s %d log_data_generic.event_area[1].y: %f", __FUNCTION__, __LINE__, log_data_generic.event_area[1].y);

            g_message("%s %d log_data_generic.caption: %s", __FUNCTION__, __LINE__, log_data_generic.caption);
            g_message("%s %d log_data_generic.title: %s", __FUNCTION__, __LINE__, log_data_generic.title);
            g_message("%s %d log_data_generic.discription: %s", __FUNCTION__, __LINE__, log_data_generic.description);
            
#endif
        }
        else if(elem[index_log].type == LT_DVA && elem[index_log].param2 == DVA_AI_DETECTION) {
             memset(&log_data_ai, 0x00, sizeof(ai_rule_event_t));
             memcpy(&log_data_ai, elem[index_log].text, sizeof(ai_rule_event_t));

             switch(log_data_ai.type) 
             {
                 case IVCA_ET_DIR_POS :
                     webra_return_string("%d/topic", "forward direction", index_log);
 #ifdef DEBUG_AI_EVENTLOG
                     g_message("%s %d topic : %s", __FUNCTION__, __LINE__, "forward direction" );
 #endif
                     break;
                 case IVCA_ET_DIR_NEG :
                     webra_return_string("%d/topic", "reverse direction", index_log);
 #ifdef DEBUG_AI_EVENTLOG
                     g_message("%s %d topic : %s", __FUNCTION__, __LINE__, "reverse direction" );
 #endif
                     break;
                 case IVCA_ET_ENTER :
                     webra_return_string("%d/topic", "enter", index_log);
 #ifdef DEBUG_AI_EVENTLOG
                     g_message("%s %d topic : %s", __FUNCTION__, __LINE__, "enter" );
 #endif
                     break;
                 case IVCA_ET_EXIT :
                     webra_return_string("%d/topic", "exit", index_log);
 #ifdef DEBUG_AI_EVENTLOG
                     g_message("%s %d topic : %s", __FUNCTION__, __LINE__, "exit" );
 #endif
                     break;
                 case IVCA_ET_STOPPED :
                     webra_return_string("%d/topic", "stopped", index_log);
 #ifdef DEBUG_AI_EVENTLOG
                     g_message("%s %d topic : %s", __FUNCTION__, __LINE__, "stopped" );
 #endif
                     break;
                 case IVCA_ET_REMOVED :
                     webra_return_string("%d/topic", "removed", index_log);
 #ifdef DEBUG_AI_EVENTLOG
                     g_message("%s %d topic : %s", __FUNCTION__, __LINE__, "removed" );
 #endif
                     break;
                 case IVCA_ET_LOITERED :
                     webra_return_string("%d/topic", "loitering", index_log);
 #ifdef DEBUG_AI_EVENTLOG
                     g_message("%s %d topic : %s", __FUNCTION__, __LINE__, "loitering" );
 #endif
                     break;
                 case IVCA_ET_FALL :
                     webra_return_string("%d/topic", "fall", index_log);
 #ifdef DEBUG_AI_EVENTLOG
                     g_message("%s %d topic : %s", __FUNCTION__, __LINE__, "fall" );
 #endif
                     break;
                 case IVCA_ET_INTRUSION :
                     webra_return_string("%d/topic", "intrusion", index_log);
 #ifdef DEBUG_AI_EVENTLOG
                     g_message("%s %d topic : %s", __FUNCTION__, __LINE__, "intrusion" );
 #endif
                     break;
                 default :
                     return FALSE;
             }

             webra_return_uint("%d/type", log_data_ai.type, index_log);

             webra_return_uint("%d/object_id", log_data_ai.object_id, index_log);

             webra_return_uint("%d/rule_id", log_data_ai.rule_id, index_log);

             webra_return_uint("%d/ch", log_data_ai.ch, index_log);

             webra_return_string("%d/object_class", log_data_ai.object_class, index_log);


             for(index_rect=0; index_rect<4; index_rect++) {
                 webra_return_real("%d/box/%d", log_data_ai.bbx_position[index_rect], index_log, index_rect);
             }
             webra_return_uint("%d/timestamp", log_data_ai.timestamp, index_log);

             webra_return_uint("%d/timestampl", log_data_ai.timestampl, index_log);

             webra_return_uint("%d/process_time", log_data_ai.process_time, index_log);

 #ifdef DEBUG_AI_EVENTLOG
             g_message("%s %d log_data_ai.type: %d", __FUNCTION__, __LINE__, log_data_ai.type);
             g_message("%s %d log_data_ai.object_id: %d", __FUNCTION__, __LINE__, log_data_ai.object_id);
             g_message("%s %d log_data_ai.rule_id: %d", __FUNCTION__, __LINE__, log_data_ai.rule_id);
             g_message("%s %d log_data_ai.ch: %d", __FUNCTION__, __LINE__, log_data_ai.ch);
             g_message("%s %d log_data_ai.object_class: %s", __FUNCTION__, __LINE__, log_data_ai.object_class);
             g_message("%s %d log_data_ai.timestamp: %d", __FUNCTION__, __LINE__, log_data_ai.timestamp);
             g_message("%s %d log_data_ai.timestampl: %d", __FUNCTION__, __LINE__, log_data_ai.timestampl);
             g_message("%s %d log_data_ai.process_time: %d", __FUNCTION__, __LINE__, log_data_ai.process_time);
 #endif

             webra_return_uint("%d/confidence", (int)(log_data_ai.confidence * 100), index_log);
         }
        // AI LOG TYPE FILTERRING  - AI FR
        // ELEM - copy to -> ai_fr_log_t
        else if(elem[index_log].type == LT_DVA && elem[index_log].param2 == DVA_AI_FR_DETECTION) {
            memset(&log_data_ai_fr, 0x00, sizeof(ai_fr_log_t));
            memcpy(&log_data_ai_fr, elem[index_log].text, sizeof(ai_fr_log_t));

            switch(log_data_ai_fr.type) 
            {
                case IVCA_ET_FR :
                    webra_return_string("%d/topic", "face recognition", index_log);
#ifdef DEBUG_AI_EVENTLOG
                    g_message("%s %d topic : %s", __FUNCTION__, __LINE__, "face recognition" );
#endif
                    break;
                case IVCA_ET_LPR :
                    webra_return_string("%d/topic", "license plate recognition", index_log);
#ifdef DEBUG_AI_EVENTLOG
                    g_message("%s %d topic : %s", __FUNCTION__, __LINE__, "license plate recognition" );
#endif
                    break;
                default :
                    return FALSE;
            }

            webra_return_uint("%d/type", log_data_ai_fr.type, index_log);
            webra_return_uint("%d/object_id", log_data_ai_fr.object_id, index_log);
            webra_return_uint("%d/rule_id", log_data_ai_fr.rule_id, index_log);
            webra_return_uint("%d/ch", log_data_ai_fr.ch, index_log);
            for(index_rect=0; index_rect<4; index_rect++) {
                webra_return_real("%d/box/%d", log_data_ai_fr.bbx_position[index_rect], index_log, index_rect);
            }
            webra_return_uint("%d/timestamp", log_data_ai_fr.timestamp, index_log);
            webra_return_uint("%d/timestampl", log_data_ai_fr.timestampl, index_log);
            webra_return_uint("%d/process_time", log_data_ai_fr.process_time, index_log);
            webra_return_uint("%d/face_id", log_data_ai_fr.face_id, index_log);
            //webra_return_uint("%d/group_mask", log_data_ai_fr.group_mask, index_log);
            webra_return_string("%d/name", log_data_ai_fr.name, index_log);
            webra_return_uint("%d/age", log_data_ai_fr.age, index_log);
            webra_return_string("%d/gender", log_data_ai_fr.gender, index_log);
            webra_return_string("%d/group_name", log_data_ai_fr.group_name, index_log);

#ifdef DEBUG_AI_EVENTLOG
            g_message("%s %d log_data_ai_fr.type: %d", __FUNCTION__, __LINE__, log_data_ai_fr.type);
            g_message("%s %d log_data_ai_fr.object_id: %d", __FUNCTION__, __LINE__, log_data_ai_fr.object_id);
            g_message("%s %d log_data_ai_fr.rule_id: %d", __FUNCTION__, __LINE__, log_data_ai_fr.rule_id);
            g_message("%s %d log_data_ai_fr.ch: %d", __FUNCTION__, __LINE__, log_data_ai_fr.ch);
            g_message("%s %d log_data_ai_fr.timestamp: %d", __FUNCTION__, __LINE__, log_data_ai_fr.timestamp);
            g_message("%s %d log_data_ai_fr.timestampl: %d", __FUNCTION__, __LINE__, log_data_ai_fr.timestampl);
            g_message("%s %d log_data_ai_fr.process_time: %d", __FUNCTION__, __LINE__, log_data_ai_fr.process_time);
            g_message("%s %d log_data_ai_fr.age: %d", __FUNCTION__, __LINE__, log_data_ai_fr.age);
            g_message("%s %d log_data_ai_fr.name: %s", __FUNCTION__, __LINE__, log_data_ai_fr.name);
            g_message("%s %d log_data_ai_fr.gender: %s", __FUNCTION__, __LINE__, log_data_ai_fr.gender);
            g_message("%s %d log_data_ai_fr.face_id: %d", __FUNCTION__, __LINE__, log_data_ai_fr.face_id);
            g_message("%s %d log_data_ai_fr.group_name: %s", __FUNCTION__, __LINE__, log_data_ai_fr.group_name);

#endif

            webra_return_uint("%d/search_score", (int)(log_data_ai_fr.search_score * 100), index_log);


        }
        // AI LOG TYPE FILTERRING  - AI LPR
        // ELEM - copy to -> ai_fr_log_t
        else if(elem[index_log].type == LT_DVA && elem[index_log].param2 == DVA_AI_LPR_DETECTION) {
            memset(&log_data_ai_lpr, 0x00, sizeof(ai_lpr_log_t));
            memcpy(&log_data_ai_lpr, elem[index_log].text, sizeof(ai_lpr_log_t));

            switch(log_data_ai_lpr.type) 
            {
                case IVCA_ET_FR :
                    webra_return_string("%d/topic", "face recognition", index_log);
#ifdef DEBUG_AI_EVENTLOG
                    g_message("%s %d topic : %s", __FUNCTION__, __LINE__, "face recognition" );
#endif
                    break;
                case IVCA_ET_LPR :
                    webra_return_string("%d/topic", "license plate recognition", index_log);
#ifdef DEBUG_AI_EVENTLOG
                    g_message("%s %d topic : %s", __FUNCTION__, __LINE__, "license plate recognition" );
#endif
                    break;
                default :
                    return FALSE;
            }

            webra_return_uint("%d/type", log_data_ai_lpr.type, index_log);
            webra_return_uint("%d/object_id", log_data_ai_lpr.object_id, index_log);
            webra_return_uint("%d/rule_id", log_data_ai_lpr.rule_id, index_log);
            webra_return_uint("%d/ch", log_data_ai_lpr.ch, index_log);
            for(index_rect=0; index_rect<4; index_rect++) {
                webra_return_real("%d/box/%d", log_data_ai_lpr.bbx_position[index_rect], index_log, index_rect);
            }
            webra_return_uint("%d/timestamp", log_data_ai_lpr.timestamp, index_log);
            webra_return_uint("%d/timestampl", log_data_ai_lpr.timestampl, index_log);
            webra_return_uint("%d/process_time", log_data_ai_lpr.process_time, index_log);
            webra_return_uint("%d/group_mask", log_data_ai_lpr.group_mask, index_log);
            webra_return_string("%d/lp_text", log_data_ai_lpr.lp_text, index_log);

#ifdef DEBUG_AI_EVENTLOG
            g_message("%s %d log_data_ai_lpr.type: %d", __FUNCTION__, __LINE__, log_data_ai_lpr.type);
            g_message("%s %d log_data_ai_lpr.object_id: %d", __FUNCTION__, __LINE__, log_data_ai_lpr.object_id);
            g_message("%s %d log_data_ai_lpr.rule_id: %d", __FUNCTION__, __LINE__, log_data_ai_lpr.rule_id);
            g_message("%s %d log_data_ai_lpr.ch: %d", __FUNCTION__, __LINE__, log_data_ai_lpr.ch);
            g_message("%s %d log_data_ai_lpr.timestamp: %d", __FUNCTION__, __LINE__, log_data_ai_lpr.timestamp);
            g_message("%s %d log_data_ai_lpr.timestampl: %d", __FUNCTION__, __LINE__, log_data_ai_lpr.timestampl);
            g_message("%s %d log_data_ai_lpr.process_time: %d", __FUNCTION__, __LINE__, log_data_ai_lpr.process_time);
            g_message("%s %d log_data_ai_lpr.group_mask: %d", __FUNCTION__, __LINE__, log_data_ai_lpr.group_mask);
            g_message("%s %d log_data_ai_lpr.process_time: %s", __FUNCTION__, __LINE__, log_data_ai_lpr.lp_text);


#endif

            webra_return_uint("%d/confidence", (int)(log_data_ai_lpr.confidence * 100), index_log);


        } else { //(elem[index_log].type == DVA_INTRUSION_DETECTION || elem[index_log].type == DVA_ILLEGAL_PARKING)
            GTimeVal timestamp;

            GUINT64_TO_GTIMEVAL(elem[index_log].timestamp, timestamp);

            memset(name, 0x00, sizeof(name));
            memset(&log_data_dlva, 0x00, sizeof(NF_DVA_LOG_DATA));
            memcpy(&log_data_dlva, elem[index_log].text, sizeof(NF_DVA_LOG_DATA));

            if (elem[index_log].type == LT_DVA && elem[index_log].param2 == DVA_INTRUSION_DETECTION) {
                //DVA_MSG_IDZ
                dvatext_translate_to_uxitem(log_data_dlva.intrusion_detection.name, name, sizeof(name));
                webra_return_string("%d/name", name, index_log);
                // webra_return_string("%d/name", log_data_dlva.intrusion_detection.name, index_log);
                webra_return_uint("%d/confidence", (int)(log_data_dlva.intrusion_detection.confidence * 100), index_log);
                webra_return_uint("%d/timestamp", timestamp.tv_sec, index_log);
                webra_return_uint("%d/type", elem[index_log].type, index_log);
                webra_return_uint("%d/ch", elem[index_log].param1, index_log);
                webra_return_uint("%d/param2", elem[index_log].param2, index_log);
                //DVA_BBOX
                webra_return_uint("%d/box/width", log_data_dlva.intrusion_detection.bbox.width, index_log);
                webra_return_uint("%d/box/height", log_data_dlva.intrusion_detection.bbox.height, index_log);
                for(index_rect=0; index_rect<4; index_rect++) {
                    webra_return_real("%d/box/%d", log_data_dlva.intrusion_detection.bbox.coords[index_rect], index_log, index_rect);
                }
            } else if (elem[index_log].type == LT_DVA && elem[index_log].param2 == DVA_ILLEGAL_PARKING) {
                //DVA_MSG_IPZ
                dvatext_translate_to_uxitem(log_data_dlva.illegal_parking.name, name, sizeof(name));
                webra_return_string("%d/name", name, index_log);
                // webra_return_string("%d/name", log_data_dlva.illegal_parking.name, index_log);
                webra_return_uint("%d/confidence", (int)(log_data_dlva.illegal_parking.confidence * 100), index_log);
                webra_return_uint("%d/timestamp", timestamp.tv_sec, index_log);
                webra_return_uint("%d/type", elem[index_log].type, index_log);
                webra_return_uint("%d/ch", elem[index_log].param1, index_log);
                webra_return_uint("%d/param2", elem[index_log].param2, index_log);
                //DVA_BBOX
                webra_return_uint("%d/box/width", log_data_dlva.illegal_parking.bbox.width, index_log);
                webra_return_uint("%d/box/height", log_data_dlva.illegal_parking.bbox.height, index_log);
                for(index_rect=0; index_rect<4; index_rect++) {
                    webra_return_real("%d/box/%d", log_data_dlva.illegal_parking.bbox.coords[index_rect], index_log, index_rect);
                }
            }  else { //counter
                snprintf(confidence, sizeof(confidence), "%.2f", log_data_dlva.counter.confidence);
                //DVA_MSG_COUNTER
                dvatext_translate_to_uxitem(log_data_dlva.counter.name, name, sizeof(name));
                webra_return_string("%d/name", name, index_log);
                // webra_return_string("%d/name", log_data_dlva.counter.name, index_log);
                webra_return_uint("%d/count", log_data_dlva.counter.count, index_log);
                webra_return_uint("%d/timestamp", timestamp.tv_sec, index_log);
                webra_return_uint("%d/type", elem[index_log].type, index_log);
                webra_return_uint("%d/ch", elem[index_log].param1, index_log);
                webra_return_uint("%d/param2", elem[index_log].param2, index_log);
                //DVA_BBOX
                webra_return_uint("%d/box/width", log_data_dlva.counter.bbox.width, index_log);
                webra_return_uint("%d/box/height", log_data_dlva.counter.bbox.height, index_log);
                for(index_rect=0; index_rect<4; index_rect++) {
                    webra_return_real("%d/box/%d", log_data_dlva.counter.bbox.coords[index_rect], index_log, index_rect);
                }
            }
        }
        if(elem[index_log].log_id > 100000000) {
            guint64 tmp_overflow = elem[index_log].log_id / 100000000;
            guint64 tmp_log_id = elem[index_log].log_id - ( tmp_overflow * 100000000 );
            webra_return_long("%d/log_id_overflow", tmp_overflow, index_log);
            webra_return_long("%d/log_id", tmp_log_id, index_log);
        }
        else {
            webra_return_long("%d/log_id_overflow", 0, index_log);
            webra_return_long("%d/log_id", elem[index_log].log_id, index_log);
        }
    }

    webra_return_int("result_count", header.log_result_header.result_count);

    return WEBRA_HOST_RETURN_SUCCESS;
#endif
}
