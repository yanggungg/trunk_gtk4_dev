#ifndef __WEBRA_API_LIST_LOG_H__
#define __WEBRA_API_LIST_LOG_H__

////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_get_log_live_func();
gboolean _webbase_live_log_init();
gboolean _web_datetime_is_dst( time_t tick);
void websvr_get_localtime(const time_t *ttime, const gint dst, struct tm *stTime);

WEBRA_HOST_RETURN_CODE webra_api_log_set_search_searchbyevent_func();
WEBRA_HOST_RETURN_CODE webra_api_search_pos_event_func();
WEBRA_HOST_RETURN_CODE webra_api_search_dva_event_func();
WEBRA_HOST_RETURN_CODE webra_api_search_ai_event_func();
WEBRA_HOST_RETURN_CODE webra_api_search_ai_get_event_list_func();

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_get_log_live_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_log_set_search_searchbyevent_param[] = {
  {"alarmevent",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"motionevent",   WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"recordevent",   WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"setupevent",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"smartevent",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"systemevent",   WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"vlossevent",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"netevent",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#if DVR_TYPE == DVR_TYPE_NVR
  {"ipcamevent",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"vaevent",       WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#endif
  {"posevent",      WEBRA_PARAM_UINT,   WEBRA_IS_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#if WEB_FEAT_USE_TAMPER
  {"tamperevent",   WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#endif
  {"debugevent",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"toyear",        WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   1980, 2036, WEBRA_VALID_NONE},
  {"tomonth",       WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 12, WEBRA_VALID_NONE},
  {"today",         WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 31, WEBRA_VALID_NONE},
  {"tohour",        WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 24, WEBRA_VALID_NONE},
  {"tominute",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"tosecond",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"fromyear",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   1980, 2036, WEBRA_VALID_NONE},
  {"frommonth",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 12, WEBRA_VALID_NONE},
  {"fromday",       WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 31, WEBRA_VALID_NONE},
  {"fromhour",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 24, WEBRA_VALID_NONE},
  {"fromminute",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"fromsecond",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"logsort",       WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"dst",           WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"chmask",          WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   -1, 32, WEBRA_VALID_NONE},
  {"mode",          WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"log_id",        WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 999999999, WEBRA_VALID_NONE},
  {"log_id_overflow", WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 999999999, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_search_pos_event_param[] = {
  {"toyear",        WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   1980, 2036, WEBRA_VALID_NONE},
  {"tomonth",       WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 12, WEBRA_VALID_NONE},
  {"today",         WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 31, WEBRA_VALID_NONE},
  {"tohour",        WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 24, WEBRA_VALID_NONE},
  {"tominute",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"tosecond",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"fromyear",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   1980, 2036, WEBRA_VALID_NONE},
  {"frommonth",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 12, WEBRA_VALID_NONE},
  {"fromday",       WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 31, WEBRA_VALID_NONE},
  {"fromhour",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 24, WEBRA_VALID_NONE},
  {"fromminute",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"fromsecond",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"log_id",        WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   -1, 999999999, WEBRA_VALID_NONE},
  {"log_id_overflow", WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   -1, 999999999, WEBRA_VALID_NONE},
  {"direction",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"count",         WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 100, WEBRA_VALID_NONE},
  {"match_case",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"match_whole",   WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"search_str0",    WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"search_str1",    WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"search_str2",    WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"operation0",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE },
  {"operation1",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch0",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch1",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch2",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch3",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#if WEBRA_FEATURE_CH > 4
  {"check_ch4",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch5",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch6",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch7",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#endif
#if WEBRA_FEATURE_CH > 8
  {"check_ch8",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch9",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch10",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch11",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch12",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch13",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch14",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch15",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#endif
#if WEBRA_FEATURE_CH > 16
  {"check_ch16",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch17",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch18",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch19",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch20",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch21",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch22",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch23",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch24",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch25",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch26",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch27",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch28",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch29",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch30",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch31",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#endif
  {NULL,}
};

WEBRA_API_PARAM webra_api_search_dva_event_param[] = {
  {"toyear",        WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   1980, 2036, WEBRA_VALID_NONE},
  {"tomonth",       WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 12, WEBRA_VALID_NONE},
  {"today",         WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 31, WEBRA_VALID_NONE},
  {"tohour",        WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 24, WEBRA_VALID_NONE},
  {"tominute",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"tosecond",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"fromyear",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   1980, 2036, WEBRA_VALID_NONE},
  {"frommonth",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 12, WEBRA_VALID_NONE},
  {"fromday",       WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 31, WEBRA_VALID_NONE},
  {"fromhour",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 24, WEBRA_VALID_NONE},
  {"fromminute",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"fromsecond",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"engine",        WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"type",        WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"mode",          WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"dva_type_mask", WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"search_str",    WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"direction",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"log_id",        WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   -1, 999999999, WEBRA_VALID_NONE},
  {"log_id_overflow", WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   -1, 999999999, WEBRA_VALID_NONE},
  {"count",         WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 100, WEBRA_VALID_NONE},
  {"match_case",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"match_whole",   WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch0",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch1",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch2",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch3",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#if WEBRA_FEATURE_CH > 4
  {"check_ch4",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch5",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch6",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch7",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#endif
#if WEBRA_FEATURE_CH > 8
  {"check_ch8",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch9",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch10",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch11",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch12",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch13",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch14",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch15",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#endif
#if WEBRA_FEATURE_CH > 16
  {"check_ch16",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch17",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch18",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch19",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch20",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch21",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch22",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch23",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch24",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch25",     WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch26",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch27",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch28",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch29",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch30",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch31",    WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#endif
  {NULL,}
};

WEBRA_API_PARAM webra_api_search_ai_event_param[] = {
  {"toyear",        WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   1980, 2036, WEBRA_VALID_NONE},
  {"tomonth",       WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 12, WEBRA_VALID_NONE},
  {"today",         WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 31, WEBRA_VALID_NONE},
  {"tohour",        WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 24, WEBRA_VALID_NONE},
  {"tominute",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"tosecond",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"fromyear",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   1980, 2036, WEBRA_VALID_NONE},
  {"frommonth",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 12, WEBRA_VALID_NONE},
  {"fromday",       WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 31, WEBRA_VALID_NONE},
  {"fromhour",      WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 24, WEBRA_VALID_NONE},
  {"fromminute",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  {"fromsecond",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 60, WEBRA_VALID_NONE},
  // {"mode",          WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"engine",        WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"type",          WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 999, WEBRA_VALID_NONE},
  {"event_type_mask", WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 999999999, WEBRA_VALID_NONE},
  // {"dva_type_mask", WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  // {"search_category",    WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"search_str",    WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 1024, WEBRA_VALID_NONE},
  {"direction",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"log_id",        WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   -1, 999999999, WEBRA_VALID_NONE},
  {"log_id_overflow", WEBRA_PARAM_INT,   WEBRA_NOT_OPTIONAL,   -1, 999999999, WEBRA_VALID_NONE},
  {"count",         WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 30, WEBRA_VALID_NONE},
  {"keyword0",    WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 512, WEBRA_VALID_NONE},
  {"keyword1",    WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 512, WEBRA_VALID_NONE},
  {"keyword2",    WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 512, WEBRA_VALID_NONE},
  {"operation0",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"operation1",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"match_case",    WEBRA_PARAM_BOOLEAN,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"match_whole",   WEBRA_PARAM_BOOLEAN,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch0",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch1",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch2",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch3",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#if WEBRA_FEATURE_CH > 4
  {"check_ch4",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch5",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch6",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch7",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#endif
#if WEBRA_FEATURE_CH > 8
  {"check_ch8",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch9",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch10",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch11",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch12",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch13",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch14",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch15",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#endif
#if WEBRA_FEATURE_CH > 16
  {"check_ch16",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch17",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch18",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch19",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch20",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch21",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch22",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch23",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch24",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch25",     WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch26",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch27",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch28",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch29",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch30",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"check_ch31",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
#endif
  {"fr_group_selected",    WEBRA_PARAM_BOOLEAN,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"fr_unregistered_selected",    WEBRA_PARAM_BOOLEAN,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"fr_unassigned_group_selected",    WEBRA_PARAM_BOOLEAN,   WEBRA_NOT_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  {"fr_name_str",    WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"fr_groups_str",    WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 1024, WEBRA_VALID_NONE},
  {"fr_gender_str",    WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"lpr_plate_str",    WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {"lpr_group_mask",    WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL,   0, 4294967295, WEBRA_VALID_NONE},
  // {"lpr_country_selected",    WEBRA_PARAM_UINT,   WEBRA_OPTIONAL,   0, 1, WEBRA_VALID_NONE},
  // {"lpr_country_str",    WEBRA_PARAM_STRING,   WEBRA_OPTIONAL,   0, 64, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_search_ai_get_event_list_param[] = {
  {NULL,}
};


////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PROC webra_api_get_log_live_proc = {
  webra_api_get_log_live_param,
  &webra_api_get_log_live_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_log_set_search_searchbyevent_proc = {
  webra_api_log_set_search_searchbyevent_param,
  &webra_api_log_set_search_searchbyevent_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_search_pos_event_proc = {
  webra_api_search_pos_event_param,
  &webra_api_search_pos_event_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_search_dva_event_proc = {
  webra_api_search_dva_event_param,
  &webra_api_search_dva_event_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_search_ai_event_proc = {
  webra_api_search_ai_event_param,
  &webra_api_search_ai_event_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_search_ai_groups_proc = {
  webra_api_search_ai_event_param,
  &webra_api_search_ai_event_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_search_ai_get_event_list_proc = {
  webra_api_search_ai_get_event_list_param,
  &webra_api_search_ai_get_event_list_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_API_LIST_LOG_H__
