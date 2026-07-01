#include "webra_fcgi.h"


////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_capability[] =
{
  {NULL,}
};
gint _websvr_get_capability_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_GET_CAPABILITY capability;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAPABILITY, sizeof(WEBSVR_GET_CAPABILITY)) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&capability, 0, sizeof(WEBSVR_GET_CAPABILITY));

  memcpy(packet->data, &capability, sizeof(WEBSVR_GET_CAPABILITY));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_capability_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_GET_CAPABILITY capability;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s auxiliary support data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&capability, 0, sizeof(capability) );
  memcpy(&capability, packet->data, sizeof(capability) );

//    printf("act_cam_mic %s",capability.act_cam_mic);
//  printf("capability.camera_type %s",capability.camera_type);

    websvr_print_field("act_cam_mic", -1, "%s", capability.act_cam_mic);
    websvr_print_field("act_camera_type", -1, "%s", capability.camera_type);
    websvr_print_field("rtsp_stream_rule0", -1, "%s", capability.stream_uri_rule0);
    websvr_print_field("rtsp_stream_rule1", -1, "%s", capability.stream_uri_rule1);


  return WEBSVR_ERR_RET_SUCCESS;
}


WEBSVR_PROC websvr_get_capability_proc = {
  .field                =  websvr_get_capability,
  .func_make              =  _websvr_get_capability_make_proc,
  .func_output            =    _websvr_get_capability_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
};

WEBSVR_FIELD websvr_get_live_status[] =
{
  {"interval",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   3, 10, 0, WEBSVR_CHK_UINT,   NULL, {0,} ,   0},
  {"curr_gmttime",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 0xffffffff, 0, WEBSVR_CHK_UINT,   NULL, {0,} ,   0},
  {NULL,}
};

gint _websvr_get_live_status_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_LIVE_STATUS_TIME status = {0,};

  memset(&status, 0x00, sizeof(WEBSVR_LIVE_STATUS_TIME) );
  
  status.interval = websvr_get_int(field, "interval");
  status.stime = websvr_get_int(field, "curr_gmttime");
  
  if (!status.interval) { status.interval = 3; }
  if (!status.stime) { status.stime = 0; }

  memcpy(packet->data, &status, sizeof(WEBSVR_LIVE_STATUS_TIME));
  
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_LIVE_STATUS, sizeof(WEBSVR_LIVE_STATUS_TIME) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_live_status_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_LIVE_STATUS status;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&status, 0, sizeof(WEBSVR_LIVE_STATUS) );
  memcpy(&status, packet->data, sizeof(WEBSVR_LIVE_STATUS) );

  websvr_print_field("act_alarm", -1, "%s", status.act_alarm);
  websvr_print_field("act_alarm_dvr", -1, "%s", status.act_alarm_dvr);
  websvr_print_field("act_motion", -1, "%s", status.act_motion);
  websvr_print_field("act_vloss", -1, "%s", status.act_vloss);
  websvr_print_field("act_novideo", -1, "%s", status.act_novideo);
  websvr_print_field("act_vid_valid", -1, "%s", status.act_vid_valid);
  websvr_print_field("act_alarm_out", -1, "%s", status.act_alarm_out);
  websvr_print_field("act_alarm_out_dvr", -1, "%s", status.act_alarm_out_dvr);
  websvr_print_field("act_recording", -1, "%s", status.act_recording);
  websvr_print_field("rise_alarm", -1, "%s", status.rise_alarm);
  websvr_print_field("rise_alarm_dvr", -1, "%s", status.rise_alarm_dvr);
  websvr_print_field("rise_motion", -1, "%s", status.rise_motion);
  websvr_print_field("rise_vloss", -1, "%s", status.rise_vloss);
  websvr_print_field("rise_novideo", -1, "%s", status.rise_novideo);
  websvr_print_field("rise_vid_valid", -1, "%s", status.rise_vid_valid);
  websvr_print_field("rise_alarm_out", -1, "%s", status.rise_alarm_out);
  websvr_print_field("rise_alarm_out_dvr", -1, "%s", status.rise_alarm_out_dvr);
  websvr_print_field("rise_recording", -1, "%s", status.rise_recording);

  //websvr_print_field("op_type", -1, "%s", status.op_type);

  websvr_print_field("user_auth", -1, "%s", getenv("REMOTE_USER"));

  websvr_print_field("record_fps", -1, "%u", status.record_fps);
  websvr_print_field("net_client", -1, "%u", status.net_client);
  websvr_print_field("disk_used", -1, "%u", status.disk_used);
  websvr_print_field("disk_total", -1, "%u", status.disk_total);
  websvr_print_field("disk_full", -1, "%u", status.disk_full);
  websvr_print_field("disk_smart", -1, "%u", status.disk_smart);
  websvr_print_field("fs_online", -1, "%u", status.fs_online);
  websvr_print_field("dvr_status", -1, "%u", status.dvr_status);
  websvr_print_field("sysdb_cam_title", -1, "%u", status.sysdb_cam_title);
  websvr_print_field("sysdb_covert", -1, "%u", status.sysdb_covert);
  websvr_print_field("sysdb_ptz", -1, "%u", status.sysdb_ptz);
  websvr_print_field("sysdb_tformat", -1, "%u", status.sysdb_tformat);
  websvr_print_field("sysdb_tzone", -1, "%u", status.sysdb_tzone);

  websvr_print_field("curr_gmttime", -1, "%u", status.curr_gmttime);

  return WEBSVR_ERR_RET_SUCCESS;
}


WEBSVR_PROC websvr_get_live_status_proc = {
  .field                =  websvr_get_live_status,
  .func_make              =  _websvr_get_live_status_make_proc,
  .func_output            =    _websvr_get_live_status_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_live_ptz[] =
{

  {"channel",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 64, 0, WEBSVR_CHK_UINT,   NULL, {0,} ,   0},
  {"cmd",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, WEBSVR_PTZ_CMD_NR, 0, WEBSVR_CHK_UINT,   NULL, {0,} ,   0},
  {"param1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 255, 0, WEBSVR_CHK_UINT,   NULL, {0,} ,   0},
  {"param2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,   0, 255, 0, WEBSVR_CHK_UINT,   NULL, {0,} ,   0},
  {NULL,}
};

gint _websvr_set_live_ptz_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_LIVE_PTZ ptz;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_LIVE_PTZ, sizeof(WEBSVR_LIVE_PTZ) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&ptz, 0, sizeof(WEBSVR_LIVE_PTZ));

  ptz.channel = websvr_get_int(field, "channel");
  ptz.action = websvr_get_int(field, "cmd");
  ptz.param1 = websvr_get_int(field, "param1");
  ptz.param2 = websvr_get_int(field, "param2");

  memcpy(packet->data, &ptz, sizeof(WEBSVR_LIVE_PTZ));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_live_ptz_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  websvr_print_field("user_auth", -1, "%s", getenv("REMOTE_USER"));

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_live_ptz_proc = {
  .field                =  websvr_set_live_ptz,
  .func_make              =  _websvr_set_live_ptz_make_proc,
  .func_output            =    _websvr_set_live_ptz_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_live_log[] =
{
  {NULL,}
};

gint _websvr_get_live_log_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_LIVE_LOG, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_live_log_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SEARCH_SEARCHBYEVENT_LOG log;
  WEBSVR_LOG_DATA_OLD *log_data;
  gint dlen;
  gint data_size;
  int i;

  time_t ltime;
  //  struct tm st_buff;
  //  struct tm *st = &st_buff;
  struct tm st;

  // Time Refresh
  //  memset(&st, 0x00, sizeof(struct tm) );
  //  mktime(&st);

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&log, 0, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT_LOG) );
  memcpy(&log, packet->data, sizeof(WEBSVR_SEARCH_SEARCHBYEVENT_LOG) );

  dlen = packet->header.dlen;

  data_size = dlen - sizeof(WEBSVR_SEARCH_SEARCHBYEVENT_LOG);

  if (data_size < 0)
  {
    websvr_err_handler("%s data size error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  log_data = g_malloc0(data_size);

  memcpy(log_data, packet->data + sizeof(WEBSVR_SEARCH_SEARCHBYEVENT_LOG), data_size );

  websvr_print_field("result_count", -1, "%d", log.header.result_count);

  /*
     &log = text_type|text_p1aram|text_p2aram|text_logid|text_text
     &date = year|month|day|hour|minute|second
     */
  for (i = 0; i < log.header.result_count; i++)
  {
    log_data[i].text[sizeof(log_data[i].text)-1] = '\0';

    websvr_print_field("log%d", i, "%d!%d!%d!%lld!%s",
        log_data[i].type,
        log_data[i].param1,
        log_data[i].param2,
        log_data[i].log_id, // FIXME log_id is uint64
        log_data[i].text);

    ltime = (log_data[i].timestamp);

    gint dston = log.dstTime.dston[i];
    //    st  = websvr_get_localtime(&ltime,dston);
    websvr_get_localtime(&ltime,dston, &st);

    websvr_print_field("date%d", i, "%d!%d!%d!%d!%d!%d",
        st.tm_year+1900,
        st.tm_mon,
        st.tm_mday,
        st.tm_hour,
        st.tm_min,
        st.tm_sec);
  }

  g_free(log_data);

  websvr_print_field("user_auth", -1, "%s", getenv("REMOTE_USER"));

  return WEBSVR_ERR_RET_SUCCESS;
}


WEBSVR_PROC websvr_get_live_log_proc = {
  .field                =  websvr_get_live_log,
  .func_make              =  _websvr_get_live_log_make_proc,
  .func_output            =    _websvr_get_live_log_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_live_alarm[] =
{

  {"channel",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 64, 0, WEBSVR_CHK_UINT,   NULL, {0,} ,   0},
  {"on",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_UINT,   NULL, {0,} ,   0},
  {"relay",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_UINT,   NULL, {0,} ,   0},
  //  {"channel",   WEBSVR_CHK_GET, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 16, 0, WEBSVR_CHK_UINT,   NULL, {0,} ,   0},
  //  {"on",     WEBSVR_CHK_GET, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_UINT,   NULL, {0,} ,   0},
  {NULL,}
};

gint _websvr_set_live_alarm_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_LIVE_ALARM  alarm;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_LIVE_ALARM, sizeof(WEBSVR_LIVE_ALARM)) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&alarm, 0, sizeof(WEBSVR_LIVE_ALARM));

  alarm.channel = websvr_get_int(field, "channel");
  alarm.on = websvr_get_int(field, "on");
  alarm.relay = websvr_get_int(field, "relay");

  memcpy(packet->data, &alarm, sizeof(WEBSVR_LIVE_ALARM));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_live_alarm_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  websvr_print_field("user_auth", -1, "%s", getenv("REMOTE_USER"));

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_live_alarm_proc = {
  .field        = websvr_set_live_alarm,
  .func_make      = _websvr_set_live_alarm_make_proc,
  .func_output      = _websvr_set_live_alarm_output_proc,
  .func_send      = NULL,
  .func_receive      = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_live_alarm_mask[] =
{

  {"channel_mask",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 65, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
  {"on",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_UINT,     NULL, {0,} ,   0},
  {"relay",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_UINT,   NULL, {0,} ,   0},
  {NULL,}
};

gint _websvr_set_live_alarm_mask_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_LIVE_ALARM_MASK alarm_mask;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_LIVE_ALARM_MASK, sizeof(WEBSVR_LIVE_ALARM_MASK)) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&alarm_mask, 0, sizeof(WEBSVR_LIVE_ALARM_MASK));

  snprintf(alarm_mask.channel_mask, sizeof(alarm_mask.channel_mask), websvr_get_str(field, "channel_mask"));
  alarm_mask.on = websvr_get_int(field, "on");
  alarm_mask.relay = websvr_get_int(field, "relay");

  memcpy(packet->data, &alarm_mask, sizeof(WEBSVR_LIVE_ALARM_MASK));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_live_alarm_mask_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  websvr_print_field("user_auth", -1, "%s", getenv("REMOTE_USER"));

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_live_alarm_mask_proc = {
  .field        = websvr_set_live_alarm_mask,
  .func_make      = _websvr_set_live_alarm_mask_make_proc,
  .func_output      = _websvr_set_live_alarm_mask_output_proc,
  .func_send      = NULL,
  .func_receive      = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_live_relay_run[] =
{
  #if WEB_NUM_ALARM_CAM > 0
    {"channel",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,  32, 32+WEB_NUM_ALARM_DVR, 0, WEBSVR_CHK_UINT,   NULL, {0,} ,   0},
  #else
    {"channel",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,  0, WEB_NUM_ALARM_DVR, 0, WEBSVR_CHK_UINT,   NULL, {0,} ,   0},
  #endif
  {NULL,}
};

gint _websvr_set_live_relay_run_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_LIVE_RELAY relay;
  //make header.
  if (websvr_make_header(packet, WEBSVR_FIELD_SET_LIVE_RELAY, sizeof(WEBSVR_LIVE_RELAY) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  //memory initializing.
  memset(&relay, 0, sizeof(WEBSVR_LIVE_RELAY));

  //set channel to relay packet.
  relay.channel = websvr_get_int(field, "channel");

  //write relay data to packet->data.
  memcpy(packet->data, &relay, sizeof(WEBSVR_LIVE_RELAY));

  //return success message.
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_live_relay_run_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  //if data of packet is null, then return Internal error.
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  websvr_print_field("user_auth", -1, "%s", getenv("REMOTE_USER"));

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_live_relay_run_proc = {
  .field                = websvr_set_live_relay_run,
  .func_make              = _websvr_set_live_relay_run_make_proc,
  .func_output            =   _websvr_set_live_relay_run_output_proc,
  .func_send              =   NULL,
  .func_receive           =   NULL,
};
////////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_live_panic_run[] =
{
  {NULL,}
};

gint _websvr_set_live_panic_run_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  //make header
  if (websvr_make_header(packet, WEBSVR_FIELD_SET_LIVE_PANIC, sizeof(0) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_live_packet_run_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_live_panic_run_proc = {
  .field                  =  websvr_set_live_panic_run,
  .func_make              =  _websvr_set_live_panic_run_make_proc,
  .func_output            =  _websvr_set_live_packet_run_output_proc,
  .func_send              =  NULL,
  .func_receive           =  NULL,
};
////////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_live_change_password[] =
{
    {"pre_passwd",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
    {"passwd",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_live_change_password_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet){
  WEBSVR_CHANGE_PASSWORD password;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CHANGE_PASSWORD, sizeof(WEBSVR_CHANGE_PASSWORD) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&password, 0, sizeof(WEBSVR_CHANGE_PASSWORD));
  snprintf(password.password , sizeof(password.password), "%s", websvr_get_str(field, "passwd"));
  snprintf(password.pre_password, sizeof(password.pre_password), "%s", websvr_get_str(field, "pre_passwd"));
  memcpy(packet->data, &password, sizeof(WEBSVR_CHANGE_PASSWORD));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_live_change_password_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet){
  WEBSVR_CHANGE_PASSWORD password;

  if (packet->data == NULL) {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy( &password, packet->data, sizeof(password) );
  websvr_print_field("passwd", -1, "%s", password.password);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_live_change_password_proc = {
  .field                = websvr_set_live_change_password,
  .func_make            = _websvr_set_live_change_password_make_proc,
  .func_output          = _websvr_set_live_change_password_output_proc,
  .func_send            = NULL,
  .func_receive         = NULL,
};
////////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_live_check_change_password[] =
{
    {"passwd",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,   NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_live_check_change_password_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet){
  WEBSVR_USER_CHANGE_PASSWORD password;

  if (websvr_make_header(packet, WEBSVR_FIELD_CHECK_CHANGE_PASSWORD, sizeof(WEBSVR_USER_CHANGE_PASSWORD) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&password, 0, sizeof(WEBSVR_USER_CHANGE_PASSWORD));
  snprintf(password.password , sizeof(password.password), "%s", websvr_get_str(field, "passwd"));
  memcpy(packet->data, &password, sizeof(WEBSVR_USER_CHANGE_PASSWORD));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_live_check_change_password_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet){
  WEBSVR_USER_CHANGE_PASSWORD password;

  if (packet->data == NULL) {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy( &password, packet->data, sizeof(password) );
  websvr_print_field("passwd", -1, "%s", password.password);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_live_check_change_password_proc = {
  .field                = websvr_set_live_check_change_password,
  .func_make            = _websvr_set_live_check_change_password_make_proc,
  .func_output          = _websvr_set_live_check_change_password_output_proc,
  .func_send            = NULL,
  .func_receive         = NULL,
};

////////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_live_get_password[] =
{
  {NULL,}
};

gint _websvr_get_live_get_password_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet){

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_PASSWORD, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_live_get_password_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet){
  WEBSVR_USER_CHANGE_PASSWORD password;

  if (packet->data == NULL) {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy( &password, packet->data, sizeof(password) );
  websvr_print_field("passwd", -1, "%s", password.password);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_live_get_password_proc = {
  .field                = websvr_get_live_get_password,
  .func_make            = _websvr_get_live_get_password_make_proc,
  .func_output          = _websvr_get_live_get_password_output_proc,
  .func_send            = NULL,
  .func_receive         = NULL,
};
/////////////////////////////////////////////////////////////////////////////////
#if DVR_TYPE == DVR_TYPE_NVR
WEBSVR_FIELD websvr_get_auxiliary_support[] =
{
    {"chno",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0,      WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {NULL,}
};

gint _websvr_get_auxiliary_support_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_AUXILIARY_SUPPORT aux;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_AUXILIARY_SUPPORT, sizeof(WEBSVR_AUXILIARY_SUPPORT) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

  memset(&aux, 0x00, sizeof(aux) );

    aux.ch    = websvr_get_int(field, "chno");
    memcpy( packet->data, &aux, sizeof(aux) );


    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_auxiliary_support_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_AUXILIARY_SUPPORT aux;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s auxiliary support data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&aux.support, 0, sizeof(int) );
  memcpy(&aux.support, packet->data, sizeof(int) );

  websvr_print_field("aux", -1, "%d", aux.support);


  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_auxiliary_support_proc = {
    .field          = websvr_get_auxiliary_support,
    .func_make      = _websvr_get_auxiliary_support_make_proc,
    .func_output    = _websvr_get_auxiliary_support_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};
///////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_auxiliary_cmd_search[] =
{
    {"chno",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0,      WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {NULL,}
};

gint _websvr_get_auxiliary_cmd_search_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_AUXILIARY_SEARCH_CMD aux;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_AUXILIARY_CMD_SEARCH, sizeof(aux) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&aux, 0x00, sizeof(aux) );

    aux.ch    = websvr_get_int(field, "chno");

    memcpy( packet->data, &aux, sizeof(aux) );

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_auxiliary_cmd_search_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_AUXILIARY_SEARCH_CMD aux;
  int i = 0;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s auxiliary support data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&aux, 0, sizeof(aux) );
  memcpy(&aux, packet->data, sizeof(aux) );

  for(i = 0; i < aux.info.size; i++) {
    websvr_print_field("aux%d", i, "%s", aux.info.commands[i]);
  }


  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_auxiliary_cmd_search_proc = {
    .field          = websvr_get_auxiliary_cmd_search,
    .func_make      = _websvr_get_auxiliary_cmd_search_make_proc,
    .func_output    = _websvr_get_auxiliary_cmd_search_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

///////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_auxiliary_cmd_send[] =
{
    {"chno",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0,      WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"cmd",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0,      WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {NULL,}
};

gint _websvr_set_auxiliary_cmd_send_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_AUXILIARY_SEND_CMD aux;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_AUXILIARY_CMD_SEND, sizeof(aux) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&aux, 0x00, sizeof(aux) );

    aux.ch    = websvr_get_int(field, "chno");
    aux.cmd_index = websvr_get_int(field, "cmd");

    memcpy( packet->data, &aux, sizeof(aux) );

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_auxiliary_cmd_send_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_AUXILIARY_SEND_CMD aux;
  int ret;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s auxiliary support data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&ret, 0, sizeof(int) );
  memcpy(&ret, packet->data, sizeof(int) );

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_auxiliary_cmd_send_proc = {
    .field          = websvr_set_auxiliary_cmd_send,
    .func_make      = _websvr_set_auxiliary_cmd_send_make_proc,
    .func_output    = _websvr_set_auxiliary_cmd_send_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};


#endif

///////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_ipexpress_info[] =
{
  {NULL,}
};

gint _websvr_get_ipexpress_info_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_IPEXPRESS_INFO, sizeof(0x00) ) != WEBSVR_ERR_RET_SUCCESS )
  {
      return WEBSVR_ERR_RET_INTERNAL;
  }
 
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_ipexpress_info_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_IPEXPRESS_INFO ipexpress_info;

  if (packet->data == NULL)
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&ipexpress_info, 0x00, sizeof(ipexpress_info));
  memcpy(&ipexpress_info, packet->data, sizeof(ipexpress_info));

  websvr_print_field("proxy", -1, "%s", ipexpress_info.proxy);
  websvr_print_field("ddns_address", -1, "%s", ipexpress_info.ddns_address);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_ipexpress_proc = {
    .field          = websvr_get_ipexpress_info,
    .func_make      = _websvr_get_ipexpress_info_make_proc,
    .func_output    = _websvr_get_ipexpress_info_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};
