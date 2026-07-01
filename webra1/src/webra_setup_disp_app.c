#include "webra_fcgi.h"

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_osd[] =
{
    {NULL,}
};

gint _websvr_get_osd_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_OSD, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_osd_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_OSD osd;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input osd data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&osd, 0, sizeof(WEBSVR_OSD) );
    memcpy(&osd, packet->data, sizeof(WEBSVR_OSD) );

    websvr_print_field("cam_title", -1, "%d", osd.camera_title);
    websvr_print_field("recod_mode", -1, "%d", osd.record_mode_icon);
#if WEB_MODEL_TYPE != UTM2G
    websvr_print_field("audio_mode", -1, "%d", osd.audio_mode_icon);
#endif
    websvr_print_field("status_bar_timeout", -1, "%d", osd.status_bar_timeout);
    websvr_print_field("timeline_fs", -1, "%d", osd.timeline_fs);

    websvr_print_field("border", -1, "%d", osd.border);
    websvr_print_field("border_color", -1, "%d", osd.border_color);

    websvr_print_field("language", -1, "%s", osd.language);

    websvr_print_field("user_name", -1, "%d", osd.user_name);
    websvr_print_field("zoom_pip", -1, "%d", osd.zoom_pip);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_osd_proc = {
    .field              = websvr_get_osd,
    .func_make          = _websvr_get_osd_make_proc,
    .func_output        = _websvr_get_osd_output_proc,
    .func_send          = NULL,
    .func_receive       = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_osd[] =
{
    {"cam_title",               WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"recod_mode",              WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#if WEB_MODEL_TYPE != UTM2G
    {"audio_mode",              WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#endif
    {"status_bar_timeout",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 60, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"timeline_fs",             WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 3, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"border",                  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"border_color",            WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 5, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"language",                WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 128, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {"zoom_pip",               WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 5, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"user_name",               WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {NULL,}
};

gint _websvr_set_osd_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_OSD osd;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_OSD, sizeof(WEBSVR_OSD) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&osd, 0, sizeof(WEBSVR_OSD));

    osd.camera_title = websvr_get_int(field, "cam_title");
    osd.record_mode_icon = websvr_get_int(field, "recod_mode");
#if WEB_MODEL_TYPE != UTM2G
    osd.audio_mode_icon = websvr_get_int(field, "audio_mode");
#endif
    osd.status_bar_timeout = websvr_get_int(field, "status_bar_timeout");
    osd.timeline_fs = websvr_get_int(field, "timeline_fs");
    osd.border = websvr_get_int(field, "border");
    osd.border_color = websvr_get_int(field, "border_color");

    snprintf(osd.language, sizeof(osd.language), "%s", websvr_get_str(field, "language"));

    osd.zoom_pip = websvr_get_int(field, "zoom_pip");
    osd.user_name = websvr_get_int(field, "user_name");

    memcpy(packet->data, &osd, sizeof(WEBSVR_OSD));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_osd_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_OSD osd;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input osd data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&osd,0, sizeof(WEBSVR_OSD) );
    memcpy(&osd, packet->data, sizeof(WEBSVR_OSD) );

    websvr_print_field("cam_title", -1, "%d", osd.camera_title);
    websvr_print_field("recod_mode", -1, "%d", osd.record_mode_icon);
    websvr_print_field("audio_mode", -1, "%d", osd.audio_mode_icon);

    websvr_print_field("status_bar_timeout", -1, "%d", osd.status_bar_timeout);
    websvr_print_field("timeline_fs", -1, "%d", osd.timeline_fs);

    websvr_print_field("border", -1, "%d", osd.border);
    websvr_print_field("border_color", -1, "%d", osd.border_color);

    websvr_print_field("language", -1, "%s", osd.language);

    websvr_print_field("zoom_pip", -1, "%d", osd.zoom_pip);
    websvr_print_field("user_name", -1, "%d", osd.user_name);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_osd_proc = {
    .field              = websvr_set_osd,
    .func_make          = _websvr_set_osd_make_proc,
    .func_output        = _websvr_set_osd_output_proc,
    .func_send          = NULL,
    .func_receive       = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_monitor[] =
{
    {NULL,}
};

gint _websvr_get_monitor_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_MONITOR, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_monitor_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_MONITOR monitor;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input monitor data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&monitor, 0, sizeof(WEBSVR_MONITOR) );
    memcpy(&monitor, packet->data, sizeof(WEBSVR_MONITOR) );

    websvr_print_field("seq_dwell", -1, "%d", monitor.seq_dwell);
    websvr_print_field("spot_dwell", -1, "%d", monitor.spot_dwell);
    websvr_print_field("aspect_ratio", -1, "%d", monitor.aspect_ratio);
#if 0 // defined(_HDI_MODEL)
    websvr_print_field("monitor_type", -1, "%d", monitor.type);
#endif

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_monitor_proc = {
    .field          = websvr_get_monitor,
    .func_make      = _websvr_get_monitor_make_proc,
    .func_output    = _websvr_get_monitor_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_monitor[] =
{
    {"seq_dwell",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 60, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#if WEB_MODEL_TYPE == UTM2G
    {"spot_dwell",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 60, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#endif
#if 0 // defined(_HDI_MODEL)
    {"monitor_type",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#endif
#if 0
    {"spot_dwell",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 60, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"aspect_ratio",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#endif
    {NULL,}
};

gint _websvr_set_monitor_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_MONITOR monitor;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_MONITOR, sizeof(WEBSVR_MONITOR) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&monitor, 0, sizeof(WEBSVR_MONITOR));

    monitor.seq_dwell = websvr_get_int(field, "seq_dwell");
#if WEB_MODEL_TYPE == UTM2G
    monitor.spot_dwell = websvr_get_int(field, "spot_dwell");
#endif
#if 0
    
    monitor.aspect_ratio = websvr_get_int(field, "aspect_ratio");
#endif
#if 0 // defined(_HDI_MODEL)
    monitor.type = websvr_get_int(field, "monitor_type");
#endif

    memcpy(packet->data, &monitor, sizeof(monitor));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_monitor_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_MONITOR monitor;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input monitor data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&monitor, 0, sizeof(WEBSVR_MONITOR) );
    memcpy(&monitor, packet->data, sizeof(WEBSVR_MONITOR) );

    websvr_print_field("seq_dwell", -1, "%d", monitor.seq_dwell);
#if WEB_MODEL_TYPE == UTM2G
    websvr_print_field("spot_dwell", -1, "%d", monitor.spot_dwell);
#endif
#if 0
    
    websvr_print_field("aspect_ratio", -1, "%d", monitor.aspect_ratio);
#endif
#if 0 //defined(_HDI_MODEL)
    websvr_print_field("monitor_type", -1, "%d", monitor.type);
#endif

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_monitor_proc = {
    .field              = websvr_set_monitor,
    .func_make          = _websvr_set_monitor_make_proc,
    .func_output        = _websvr_set_monitor_output_proc,
    .func_send          = NULL,
    .func_receive       = NULL,
};

////////////////////////////////////////////////////////////////////////////////
// websvr_get_disp_sequence_all
WEBSVR_FIELD websvr_get_disp_sequence[] =
{
    {NULL,}
};

gint _websvr_get_disp_sequence_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_DISPLAY_SEQUENCE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

char sequenceTypeToAlphabet(int number) {
  char ret = '\0';
  switch(number) {
  case 0: ret = 'A'; break;
  case 1: ret = 'B'; break;
  case 2: ret = 'C'; break;
  case 3: ret = 'D'; break;
  case 4: ret = 'E'; break;
  case 5: ret = 'F'; break;
  case 6: ret = 'G'; break;
  case 7: ret = 'H'; break;
  case 8: ret = 'I'; break;
  case 9: ret = 'J'; break;
  case 10: ret = 'K'; break;
  case 11: ret = 'L'; break;
  case 12: ret = 'M'; break;
  case 13: ret = 'N'; break;
  case 14: ret = 'O'; break;
  case 15: ret = 'P'; break;
  default: break;
  }
  return ret;
}

gint _websvr_get_disp_sequence_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISP_SEQUENCE sequence;
  gint i, j;
  char typebuf[64], chbuf[64];
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input sequence data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&sequence, 0, sizeof(WEBSVR_DISP_SEQUENCE) );
  memcpy(&sequence, packet->data, sizeof(WEBSVR_DISP_SEQUENCE) );

  websvr_print_field("sq_mcnt", -1, "%d", sequence.mcnt);
  websvr_print_field("sq_dwell", -1, "%d", sequence.dwell);
  for(i = 0; i < sequence.mcnt ; i += 1) {
    websvr_print_field("sq_name%d", i, "%s", sequence.sequence[i].name);
    websvr_print_field("sq_creator%d", i, "%s", sequence.sequence[i].creator);
    websvr_print_field("sq_valid_mode%d", i, "%d", sequence.sequence[i].valid_mode);
    websvr_print_field("sq_tcnt%d", i, "%d", sequence.sequence[i].tcnt);

    memset(typebuf, 0x00, sizeof(typebuf));
    memset(chbuf, 0x00, sizeof(chbuf));

    for (j = 0; j < sequence.sequence[i].tcnt; j += 1) {
      typebuf[j] = sequenceTypeToAlphabet(sequence.sequence[i].type[j]);
      chbuf[j] = sequence.sequence[i].ch[j];
    }
    websvr_print_field("sq_type%d", i, "%s", typebuf);
    websvr_print_field("sq_ch%d", i, "%s", chbuf);
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_disp_sequence_proc = {
    .field          = websvr_get_disp_sequence,
    .func_make      = _websvr_get_disp_sequence_make_proc,
    .func_output    = _websvr_get_disp_sequence_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};
