#ifndef __WEBRA_API_LIST_RECORD_H__
#define __WEBRA_API_LIST_RECORD_H__

////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
/// webra_api_record_panic.c
///
WEBRA_HOST_RETURN_CODE webra_api_record_panic_func();

WEBRA_API_PARAM webra_api_record_panic_param[] = {
  {NULL,}
};

WEBRA_API_PROC webra_api_record_panic_proc = {
  webra_api_record_panic_param,
  &webra_api_record_panic_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

////////////////////////////////////////////////////////////////////////////////
/// webra_api_record_motion.c

WEBRA_HOST_RETURN_CODE webra_api_record_set_continuous_func();

WEBRA_API_PARAM webra_api_record_set_continuous_param[] = {
  {"C0/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C1/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C2/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C3/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C4/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C5/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C6/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C7/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C8/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {"C0/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C1/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C2/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C3/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C4/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C5/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C6/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C7/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C8/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {"C0/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C1/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C2/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C3/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C4/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C5/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C6/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C7/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C8/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {"C0/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C1/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C2/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C3/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C4/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C5/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C6/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C7/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C8/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {"C0/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C1/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C2/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C3/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C4/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C5/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C6/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C7/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"C8/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {NULL,}
};

WEBRA_API_PROC webra_api_record_set_continuous_proc = {
  webra_api_record_set_continuous_param,
  &webra_api_record_set_continuous_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

////////////////////////////////////////////////////////////////////////////////
/// webra_api_record_motion.c

WEBRA_HOST_RETURN_CODE webra_api_record_set_motion_func();

WEBRA_API_PARAM webra_api_record_set_motion_param[] = {
  {"M0/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M1/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M2/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M3/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M4/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M5/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M6/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M7/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M8/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {"M0/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M1/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M2/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M3/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M4/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M5/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M6/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M7/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M8/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {"M0/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M1/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M2/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M3/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M4/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M5/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M6/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M7/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M8/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {"M0/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M1/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M2/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M3/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M4/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M5/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M6/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M7/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M8/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {"M0/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M1/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M2/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M3/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M4/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M5/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M6/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M7/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"M8/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {NULL,}
};

WEBRA_API_PROC webra_api_record_set_motion_proc = {
  webra_api_record_set_motion_param,
  &webra_api_record_set_motion_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

////////////////////////////////////////////////////////////////////////////////
/// webra_api_record_motion.c

WEBRA_HOST_RETURN_CODE webra_api_record_set_alarm_func();

WEBRA_API_PARAM webra_api_record_set_alarm_param[] = {
  {"A0/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A1/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A2/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A3/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A4/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A5/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A6/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A7/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A8/size", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {"A0/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A1/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A2/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A3/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A4/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A5/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A6/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A7/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A8/fps", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {"A0/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A1/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A2/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A3/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A4/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A5/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A6/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A7/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A8/quality", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {"A0/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A1/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A2/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A3/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A4/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A5/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A6/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A7/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A8/audio", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {"A0/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A1/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A2/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A3/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A4/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A5/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A6/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A7/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},
  {"A8/mode", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 769, WEBRA_VALID_NONE},

  {NULL,}
};

WEBRA_API_PROC webra_api_record_set_alarm_proc = {
  webra_api_record_set_alarm_param,
  &webra_api_record_set_alarm_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

////////////////////////////////////////////////////////////////////////////////
/// webra_api_record_timeline.c

WEBRA_HOST_RETURN_CODE webra_api_record_timeline_func();
WEBRA_HOST_RETURN_CODE webra_api_record_dateinfo_func();
WEBRA_HOST_RETURN_CODE webra_api_record_firstlastdate_func();

WEBRA_API_PARAM webra_api_record_timeline_param[] = {
  {"timestamp",   WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 0xffffffff,  WEBRA_VALID_NONE},
  {"resolution",  WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL,  1, 86400,       WEBRA_VALID_NONE},
  {"count",       WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL,  0, 9999,        WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_dateinfo_param[] = {
  {"year",    WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 9999, WEBRA_VALID_NONE },
  {"month",   WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 12, WEBRA_VALID_NONE },
  {"chmask",  WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE },
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_firstlastdate_param[] = {
  {NULL,}
};

WEBRA_API_PROC webra_api_record_timeline_proc = {
  webra_api_record_timeline_param,
  &webra_api_record_timeline_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_dateinfo_proc = {
  webra_api_record_dateinfo_param,
  &webra_api_record_dateinfo_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_firstlastdate_proc = {
  webra_api_record_firstlastdate_param,
  &webra_api_record_firstlastdate_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

////////////////////////////////////////////////////////////////////////////////
/// webra_api_record_archive.c
///

WEBRA_HOST_RETURN_CODE webra_api_record_query_start_func();
WEBRA_HOST_RETURN_CODE webra_api_record_query_end_func();
WEBRA_HOST_RETURN_CODE webra_api_record_burning_start_func();
WEBRA_HOST_RETURN_CODE webra_api_record_burning_cancel_func();
WEBRA_HOST_RETURN_CODE webra_api_record_burning_end_func();
WEBRA_HOST_RETURN_CODE webra_api_record_reserve_data_func();
WEBRA_HOST_RETURN_CODE webra_api_record_get_reserved_avi_info_func();
WEBRA_HOST_RETURN_CODE webra_api_record_get_reserved_snap_info_func();
WEBRA_HOST_RETURN_CODE webra_api_record_get_reserved_preserve_info_func();
WEBRA_HOST_RETURN_CODE webra_api_record_release_avi_data_by_id();
WEBRA_HOST_RETURN_CODE webra_api_record_release_snapshot_data_by_id();
WEBRA_HOST_RETURN_CODE webra_api_record_release_preserve_data_by_no();
WEBRA_HOST_RETURN_CODE webra_api_record_release_avi_data_all();
WEBRA_HOST_RETURN_CODE webra_api_record_release_snapshot_data_all();
WEBRA_HOST_RETURN_CODE webra_api_record_release_preserve_data_all();
WEBRA_HOST_RETURN_CODE webra_api_record_ftp_connection_test();

WEBRA_API_PARAM webra_api_record_query_start_param[] = {
  {"start_time",    WEBRA_PARAM_UINT,     WEBRA_NOT_OPTIONAL, 0, 0xffffffff,  WEBRA_VALID_NONE},
  {"end_time",      WEBRA_PARAM_UINT,     WEBRA_NOT_OPTIONAL, 0, 0xffffffff,  WEBRA_VALID_NONE},

  {"ch_mask",       WEBRA_PARAM_STRING,      WEBRA_NOT_OPTIONAL, 0, 64,      WEBRA_VALID_NONE},
  {"audio_mask",    WEBRA_PARAM_STRING,      WEBRA_NOT_OPTIONAL, 0, 64,      WEBRA_VALID_NONE},

  {"inc_log",       WEBRA_PARAM_BOOLEAN,  WEBRA_IS_OPTIONAL,  0, 1,           WEBRA_VALID_NONE},
  {"inc_text",      WEBRA_PARAM_BOOLEAN,  WEBRA_IS_OPTIONAL,  0, 1,           WEBRA_VALID_NONE},
  {"inc_ri",        WEBRA_PARAM_BOOLEAN,  WEBRA_IS_OPTIONAL,  0, 1,           WEBRA_VALID_NONE},
  {"inc_codec",     WEBRA_PARAM_BOOLEAN,  WEBRA_IS_OPTIONAL,  0, 1,           WEBRA_VALID_NONE},
  {"inc_player",    WEBRA_PARAM_BOOLEAN,  WEBRA_IS_OPTIONAL,  0, 1,           WEBRA_VALID_NONE},
  {"no_audio_text", WEBRA_PARAM_BOOLEAN,  WEBRA_IS_OPTIONAL,  0, 1,           WEBRA_VALID_NONE},
  {"inc_pos_log",   WEBRA_PARAM_BOOLEAN,  WEBRA_IS_OPTIONAL,  0, 1,           WEBRA_VALID_NONE},

  {"tag",           WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,  0, 32,          WEBRA_VALID_NONE},
  {"user",          WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL, 0, 32,          WEBRA_VALID_NONE},
  {"memo",          WEBRA_PARAM_STRING,   WEBRA_IS_OPTIONAL,  0, 256,         WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_query_end_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_burning_start_param[] = {
  {"data_format",   WEBRA_PARAM_INT,    WEBRA_NOT_OPTIONAL, 0, 2,     WEBRA_VALID_NONE},
  {"arch_type",     WEBRA_PARAM_INT,    WEBRA_NOT_OPTIONAL, 0, 2,     WEBRA_VALID_NONE},
  {"arch_id",       WEBRA_PARAM_INT,    WEBRA_NOT_OPTIONAL, 0, 65536, WEBRA_VALID_NONE},
  {"media_idx",     WEBRA_PARAM_INT,    WEBRA_NOT_OPTIONAL, 0, 256,   WEBRA_VALID_NONE},
  {"erase",         WEBRA_PARAM_BOOLEAN,WEBRA_NOT_OPTIONAL, 0, 1,     WEBRA_VALID_NONE},
  
  {"password",      WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 16,    WEBRA_VALID_NONE},

  {"user",          WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 32,    WEBRA_VALID_NONE},
  {"tag",           WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 32,    WEBRA_VALID_NONE},
  {"memo",          WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 256,   WEBRA_VALID_NONE},

  {NULL,}
};

WEBRA_API_PARAM webra_api_record_burning_cancel_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_burning_end_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_reserve_data_param[] = {
  {"tag",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL,  0, 32, WEBRA_VALID_NONE},
  {"user", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 32, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_get_reserved_avi_info_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_get_reserved_snap_info_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_get_reserved_preserve_info_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_release_avi_data_param[] = {
  {"arch_id", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 65536, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_release_snapshot_data_param[] = {
  {"arch_id", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 65536, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_release_preserve_data_param[] = {
  {"no", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 65536, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_release_avi_data_all_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_release_snapshot_data_all_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_release_preserve_data_all_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_record_ftp_connection_test_param[] = {
  {NULL,}
};

WEBRA_API_PROC webra_api_record_query_start_proc = {
  webra_api_record_query_start_param,
  &webra_api_record_query_start_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_query_end_proc = {
  webra_api_record_query_end_param,
  &webra_api_record_query_end_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_burning_start_proc = {
  webra_api_record_burning_start_param,
  &webra_api_record_burning_start_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_burning_cancel_proc = {
  webra_api_record_burning_cancel_param,
  &webra_api_record_burning_cancel_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_burning_end_proc = {
  webra_api_record_burning_end_param,
  &webra_api_record_burning_end_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_reserve_data_proc = {
  webra_api_record_reserve_data_param,
  &webra_api_record_reserve_data_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_get_reserved_avi_info_proc = {
  webra_api_record_get_reserved_avi_info_param,
  &webra_api_record_get_reserved_avi_info_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_get_reserved_snap_info_proc = {
  webra_api_record_get_reserved_snap_info_param,
  &webra_api_record_get_reserved_snap_info_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_get_reserved_preserve_info_proc = {
  webra_api_record_get_reserved_preserve_info_param,
  &webra_api_record_get_reserved_preserve_info_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_release_avi_data_proc = {
  webra_api_record_release_avi_data_param,
  &webra_api_record_release_avi_data_by_id,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_release_snapshot_data_proc = {
  webra_api_record_release_snapshot_data_param,
  &webra_api_record_release_snapshot_data_by_id,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_release_preserve_data_proc = {
  webra_api_record_release_preserve_data_param,
  &webra_api_record_release_preserve_data_by_no,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_release_avi_data_all_proc = {
  webra_api_record_release_avi_data_all_param,
  &webra_api_record_release_avi_data_all,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_release_snapshot_data_all_proc = {
  webra_api_record_release_snapshot_data_all_param,
  &webra_api_record_release_snapshot_data_all,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_release_preserve_data_all_proc = {
  webra_api_record_release_preserve_data_all_param,
  &webra_api_record_release_preserve_data_all,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_record_ftp_connection_test_proc = {
  webra_api_record_ftp_connection_test_param,
  &webra_api_record_ftp_connection_test,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

////////////////////////////////////////////////////////////////////////////////
/// webra_api_record_thumbnail.c
///
WEBRA_HOST_RETURN_CODE webra_api_record_thumbnail_func();

WEBRA_API_PARAM webra_api_record_thumbnail_param[] = {
  {"ch",    WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 63,  WEBRA_VALID_NONE},
  {"starttime", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 4294967294,  WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PROC webra_api_record_thumbnail_proc = {
  webra_api_record_thumbnail_param,
  &webra_api_record_thumbnail_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};
////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_API_LIST_RECORD_H__
