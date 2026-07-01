#include "webra_fcgi.h"

char *unconvertParam2(char *src)
{
    char str[385] = {0,};
    int hr=0, ch=0;

    for( hr=0 ; hr < 24 ; hr ++ ) {
        for( ch=0 ; ch < 16 ; ch ++ ) {
            str[ch*24+hr] = src[hr*16+ch];
        }
    }

    strcpy(src, str);

    return src;
}

int unconvertParam(char *dest, const char *src, int len)
{
    int hr=0, ch=0;

    memset(dest, 0, len);

    for( hr=0 ; hr < 24 ; hr ++ ) {
        for( ch=0 ; ch < 16 ; ch ++ ) {
            dest[ch*24+hr] = src[hr*16+ch];
        }
    }

    return 0;
}

int convertParam(char *dest, const char *src, int len)
{
    int hr=0, ch=0;

    memset(dest, 0, len);

    for( hr=0 ; hr < 24 ; hr ++ ) {
        for( ch=0 ; ch < 16 ; ch ++ ) {
            dest[hr*16+ch] = src[ch*24+hr];
        }
    }

    return 0;
}

////////////////////////////////////////////////////////////////////////////////
/*-----------------------------------------------------------------------------
 *  RECORDING->OPERATION MODE
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_set_rec_operation[] =
{
    {"recmode",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"hd_priority", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"autocfg",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 7, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"schedmode",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"prerec",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"postrec",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 180, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"panicrec",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 3600, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"bitrate",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {"m_size",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"m_fps",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"m_q",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"m_aud",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {"a_size",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"a_fps",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"a_q",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"a_aud",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {"ma_size",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ma_fps",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ma_q",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ma_aud",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {"im_size1",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"im_fps1",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"im_q1",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"im_size2",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"im_fps2",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"im_q2",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"im_aud",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {"ia_size1",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ia_fps1",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ia_q1",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ia_size2",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ia_fps2",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ia_q2",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ia_aud",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {"ima_size1",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ima_fps1",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ima_q1",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ima_size2",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ima_fps2",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ima_q2",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ima_aud",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {NULL,}
};

gint _websvr_set_rec_operation_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_OPERATION oper;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_RECORD_OPERATION, sizeof(WEBSVR_REC_OPERATION) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&oper, 0, sizeof(WEBSVR_REC_OPERATION));

    oper.rec_mode = websvr_get_int(field, "recmode");
    oper.hd_priority = websvr_get_int(field, "hd_priority");
    oper.auto_config = websvr_get_int(field, "autocfg");
    oper.sched_mode = websvr_get_int(field, "schedmode");
    oper.pre_rec_time = websvr_get_int(field, "prerec");
    oper.post_rec_time = websvr_get_int(field, "postrec");
    oper.panic_time = websvr_get_int(field, "panicrec");
    oper.bitrate = websvr_get_int(field, "bitrate");

    snprintf( oper.motion.size, sizeof(oper.motion.size),
            "%s", websvr_get_str(field, "m_size"));
    snprintf( oper.motion.fps, sizeof(oper.motion.fps),
            "%s", websvr_get_str(field, "m_fps"));
    snprintf( oper.motion.quality, sizeof(oper.motion.quality),
            "%s", websvr_get_str(field, "m_q"));
    snprintf( oper.motion.audio, sizeof(oper.motion.audio),
            "%s", websvr_get_str(field, "m_aud"));

    snprintf( oper.alarm.size, sizeof(oper.alarm.size),
            "%s", websvr_get_str(field, "a_size"));
    snprintf( oper.alarm.fps, sizeof(oper.alarm.fps),
            "%s", websvr_get_str(field, "a_fps"));
    snprintf( oper.alarm.quality, sizeof(oper.alarm.quality),
            "%s", websvr_get_str(field, "a_q"));
    snprintf( oper.alarm.audio, sizeof(oper.alarm.audio),
            "%s", websvr_get_str(field, "a_aud"));

    snprintf( oper.motion_alarm.size, sizeof(oper.motion_alarm.size),
            "%s", websvr_get_str(field, "ma_size"));
    snprintf( oper.motion_alarm.fps, sizeof(oper.motion_alarm.fps),
            "%s", websvr_get_str(field, "ma_fps"));
    snprintf( oper.motion_alarm.quality, sizeof(oper.motion_alarm.quality),
            "%s", websvr_get_str(field, "ma_q"));
    snprintf( oper.motion_alarm.audio, sizeof(oper.motion_alarm.audio),
            "%s", websvr_get_str(field, "ma_aud"));

    // intensive motion
    snprintf( oper.intensive_m.normal.size, sizeof(oper.intensive_m.normal.size),
            "%s", websvr_get_str(field, "im_size1"));
    snprintf( oper.intensive_m.normal.fps, sizeof(oper.intensive_m.normal.fps),
            "%s", websvr_get_str(field, "im_fps1"));
    snprintf( oper.intensive_m.normal.quality, sizeof(oper.intensive_m.normal.quality),
            "%s", websvr_get_str(field, "im_q1"));

    snprintf( oper.intensive_m.alarm.size, sizeof(oper.intensive_m.alarm.size),
            "%s", websvr_get_str(field, "im_size2"));
    snprintf( oper.intensive_m.alarm.fps, sizeof(oper.intensive_m.alarm.fps),
            "%s", websvr_get_str(field, "im_fps2"));
    snprintf( oper.intensive_m.alarm.quality, sizeof(oper.intensive_m.alarm.quality),
            "%s", websvr_get_str(field, "im_q2"));

    snprintf( oper.intensive_m.normal.audio, sizeof(oper.intensive_m.normal.audio),
            "%s", websvr_get_str(field, "im_aud"));

    // intensive alarm
    snprintf( oper.intensive_a.normal.size, sizeof(oper.intensive_a.normal.size),
            "%s", websvr_get_str(field, "ia_size1"));
    snprintf( oper.intensive_a.normal.fps, sizeof(oper.intensive_a.normal.fps),
            "%s", websvr_get_str(field, "ia_fps1"));
    snprintf( oper.intensive_a.normal.quality, sizeof(oper.intensive_a.normal.quality),
            "%s", websvr_get_str(field, "ia_q1"));

    snprintf( oper.intensive_a.alarm.size, sizeof(oper.intensive_a.alarm.size),
            "%s", websvr_get_str(field, "ia_size2"));
    snprintf( oper.intensive_a.alarm.fps, sizeof(oper.intensive_a.alarm.fps),
            "%s", websvr_get_str(field, "ia_fps2"));
    snprintf( oper.intensive_a.alarm.quality, sizeof(oper.intensive_a.alarm.quality),
            "%s", websvr_get_str(field, "ia_q2"));

    snprintf( oper.intensive_a.normal.audio, sizeof(oper.intensive_a.normal.audio),
            "%s", websvr_get_str(field, "ia_aud"));

    // intensive motion alarm
    snprintf( oper.intensive_ma.normal.size, sizeof(oper.intensive_ma.normal.size),
            "%s", websvr_get_str(field, "ima_size1"));
    snprintf( oper.intensive_ma.normal.fps, sizeof(oper.intensive_ma.normal.fps),
            "%s", websvr_get_str(field, "ima_fps1"));
    snprintf( oper.intensive_ma.normal.quality, sizeof(oper.intensive_ma.normal.quality),
            "%s", websvr_get_str(field, "ima_q1"));

    snprintf( oper.intensive_ma.alarm.size, sizeof(oper.intensive_ma.alarm.size),
            "%s", websvr_get_str(field, "ima_size2"));
    snprintf( oper.intensive_ma.alarm.fps, sizeof(oper.intensive_ma.alarm.fps),
            "%s", websvr_get_str(field, "ima_fps2"));
    snprintf( oper.intensive_ma.alarm.quality, sizeof(oper.intensive_ma.alarm.quality),
            "%s", websvr_get_str(field, "ima_q2"));

    snprintf( oper.intensive_ma.normal.audio, sizeof(oper.intensive_ma.normal.audio),
            "%s", websvr_get_str(field, "ima_aud"));

    memcpy(packet->data, &oper, sizeof(WEBSVR_REC_OPERATION));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_rec_operation_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_OPERATION oper;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&oper, 0, sizeof(WEBSVR_REC_OPERATION) );
    memcpy(&oper, packet->data, sizeof(WEBSVR_REC_OPERATION) );

    websvr_print_field("recmode", -1, "%d", oper.rec_mode);
    websvr_print_field("hd_priority", -1, "%d", oper.hd_priority);
    websvr_print_field("autocfg", -1, "%d", oper.auto_config);
    websvr_print_field("schedmode", -1, "%d", oper.sched_mode);
    websvr_print_field("prerec",  -1, "%d", oper.pre_rec_time);
    websvr_print_field("postrec", -1, "%d", oper.post_rec_time);
    websvr_print_field("panicrec", -1, "%d", oper.panic_time);
    websvr_print_field("bitrate", -1, "%d", oper.bitrate);

    websvr_print_field("m_size", -1, "%s", oper.motion.size);
    websvr_print_field("m_fps", -1 , "%s", oper.motion.fps);
    websvr_print_field("m_q", -1, "%s", oper.motion.quality);
    websvr_print_field("m_aud", -1, "%s", oper.motion.audio);

    websvr_print_field("a_size", -1, "%s", oper.alarm.size);
    websvr_print_field("a_fps", -1 , "%s", oper.alarm.fps);
    websvr_print_field("a_q", -1, "%s", oper.alarm.quality);
    websvr_print_field("a_aud", -1, "%s", oper.alarm.audio);

    websvr_print_field("ma_size", -1, "%s", oper.motion_alarm.size);
    websvr_print_field("ma_fps", -1 , "%s", oper.motion_alarm.fps);
    websvr_print_field("ma_q", -1, "%s", oper.motion_alarm.quality);
    websvr_print_field("ma_aud", -1, "%s", oper.motion_alarm.audio);

    // intensive motion
    websvr_print_field("im_size1", -1, "%s", oper.intensive_m.normal.size);
    websvr_print_field("im_fps1", -1 , "%s", oper.intensive_m.normal.fps);
    websvr_print_field("im_q1", -1, "%s", oper.intensive_m.normal.quality);

    websvr_print_field("im_size2", -1, "%s", oper.intensive_m.alarm.size);
    websvr_print_field("im_fps2", -1 , "%s", oper.intensive_m.alarm.fps);
    websvr_print_field("im_q2", -1, "%s", oper.intensive_m.alarm.quality);

    websvr_print_field("im_aud", -1, "%s", oper.intensive_m.normal.audio);

    // intensive alarm
    websvr_print_field("ia_size1", -1, "%s", oper.intensive_a.normal.size);
    websvr_print_field("ia_fps1", -1 , "%s", oper.intensive_a.normal.fps);
    websvr_print_field("ia_q1", -1, "%s", oper.intensive_a.normal.quality);

    websvr_print_field("ia_size2", -1, "%s", oper.intensive_a.alarm.size);
    websvr_print_field("ia_fps2", -1 , "%s", oper.intensive_a.alarm.fps);
    websvr_print_field("ia_q2", -1, "%s", oper.intensive_a.alarm.quality);

    websvr_print_field("ia_aud", -1, "%s", oper.intensive_a.normal.audio);

    // intensive motion alarm
    websvr_print_field("ima_size1", -1, "%s", oper.intensive_ma.normal.size);
    websvr_print_field("ima_fps1", -1 , "%s", oper.intensive_ma.normal.fps);
    websvr_print_field("ima_q1", -1, "%s", oper.intensive_ma.normal.quality);

    websvr_print_field("ima_size2", -1, "%s", oper.intensive_ma.alarm.size);
    websvr_print_field("ima_fps2", -1 , "%s", oper.intensive_ma.alarm.fps);
    websvr_print_field("ima_q2", -1, "%s", oper.intensive_ma.alarm.quality);

    websvr_print_field("ima_aud", -1, "%s", oper.intensive_ma.normal.audio);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_rec_operation_proc = {
    .field          = websvr_set_rec_operation,
    .func_make      = _websvr_set_rec_operation_make_proc,
    .func_output    = _websvr_set_rec_operation_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_rec_operation[] =
{
    {NULL,}
};

gint _websvr_get_rec_operation_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_RECORD_OPERATION, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_rec_operation_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_OPERATION oper;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&oper, 0, sizeof(WEBSVR_REC_OPERATION) );
    memcpy(&oper, packet->data, sizeof(WEBSVR_REC_OPERATION) );

    websvr_print_field("recmode", -1, "%d", oper.rec_mode);
    websvr_print_field("hd_priority", -1, "%d", oper.hd_priority);
    websvr_print_field("autocfg", -1, "%d", oper.auto_config);
    websvr_print_field("schedmode", -1, "%d", oper.sched_mode);
    websvr_print_field("prerec",  -1, "%d", oper.pre_rec_time);
    websvr_print_field("postrec", -1, "%d", oper.post_rec_time);
    websvr_print_field("panicrec", -1, "%d", oper.panic_time);
    websvr_print_field("bitrate", -1, "%d", oper.bitrate);

    websvr_print_field("m_size", -1, "%s", oper.motion.size);
    websvr_print_field("m_fps", -1 , "%s", oper.motion.fps);
    websvr_print_field("m_q", -1, "%s", oper.motion.quality);
    websvr_print_field("m_aud", -1, "%s", oper.motion.audio);

    websvr_print_field("a_size", -1, "%s", oper.alarm.size);
    websvr_print_field("a_fps", -1 , "%s", oper.alarm.fps);
    websvr_print_field("a_q", -1, "%s", oper.alarm.quality);
    websvr_print_field("a_aud", -1, "%s", oper.alarm.audio);

    websvr_print_field("ma_size", -1, "%s", oper.motion_alarm.size);
    websvr_print_field("ma_fps", -1 , "%s", oper.motion_alarm.fps);
    websvr_print_field("ma_q", -1, "%s", oper.motion_alarm.quality);
    websvr_print_field("ma_aud", -1, "%s", oper.motion_alarm.audio);

    // intensive motion
    websvr_print_field("im_size1", -1, "%s", oper.intensive_m.normal.size);
    websvr_print_field("im_fps1", -1 , "%s", oper.intensive_m.normal.fps);
    websvr_print_field("im_q1", -1, "%s", oper.intensive_m.normal.quality);

    websvr_print_field("im_size2", -1, "%s", oper.intensive_m.alarm.size);
    websvr_print_field("im_fps2", -1 , "%s", oper.intensive_m.alarm.fps);
    websvr_print_field("im_q2", -1, "%s", oper.intensive_m.alarm.quality);

    websvr_print_field("im_aud", -1, "%s", oper.intensive_m.normal.audio);

    // intensive alarm
    websvr_print_field("ia_size1", -1, "%s", oper.intensive_a.normal.size);
    websvr_print_field("ia_fps1", -1 , "%s", oper.intensive_a.normal.fps);
    websvr_print_field("ia_q1", -1, "%s", oper.intensive_a.normal.quality);

    websvr_print_field("ia_size2", -1, "%s", oper.intensive_a.alarm.size);
    websvr_print_field("ia_fps2", -1 , "%s", oper.intensive_a.alarm.fps);
    websvr_print_field("ia_q2", -1, "%s", oper.intensive_a.alarm.quality);

    websvr_print_field("ia_aud", -1, "%s", oper.intensive_a.normal.audio);

    // intensive motion alarm
    websvr_print_field("ima_size1", -1, "%s", oper.intensive_ma.normal.size);
    websvr_print_field("ima_fps1", -1 , "%s", oper.intensive_ma.normal.fps);
    websvr_print_field("ima_q1", -1, "%s", oper.intensive_ma.normal.quality);

    websvr_print_field("ima_size2", -1, "%s", oper.intensive_ma.alarm.size);
    websvr_print_field("ima_fps2", -1 , "%s", oper.intensive_ma.alarm.fps);
    websvr_print_field("ima_q2", -1, "%s", oper.intensive_ma.alarm.quality);

    websvr_print_field("ima_aud", -1, "%s", oper.intensive_ma.normal.audio);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_rec_operation_proc = {
    .field          = websvr_get_rec_operation,
    .func_make      = _websvr_get_rec_operation_make_proc,
    .func_output    = _websvr_get_rec_operation_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
/*-----------------------------------------------------------------------------
 *  RECORDING -> PANIC RECORDING
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_set_rec_panic[] =
{

    {"size",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {NULL,}
};

gint _websvr_set_rec_panic_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_PANIC panic;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_RECORD_PANIC, sizeof(WEBSVR_REC_PANIC) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&panic, 0, sizeof(WEBSVR_REC_PANIC));

    snprintf(panic.size, sizeof(panic.size), "%s", websvr_get_str(field, "size"));
    snprintf(panic.fps, sizeof(panic.size), "%s", websvr_get_str(field, "fps"));
    snprintf(panic.quality, sizeof(panic.size), "%s", websvr_get_str(field, "quality"));
    snprintf(panic.audio, sizeof(panic.size), "%s", websvr_get_str(field, "audio"));


    memcpy(packet->data, &panic, sizeof(WEBSVR_REC_PANIC));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_rec_panic_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_PANIC panic;
    WEBSVR_HEADER  header;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&header, 0, sizeof(WEBSVR_HEADER) );
    memcpy(&header, &(packet->header), sizeof(WEBSVR_HEADER) );

    if ( header.type == WEBSVR_PROTOCOL_FAIL )
    {
        websvr_print_field("success", -1, "fail");
    }
    else
    {
        websvr_print_field("success", -1, "success");
    }

    memset(&panic, 0, sizeof(WEBSVR_REC_PANIC) );
    memcpy(&panic, packet->data, sizeof(WEBSVR_REC_PANIC) );

    websvr_print_field("size", -1, "%s", panic.size);
    websvr_print_field("fps", -1, "%s", panic.fps);
    websvr_print_field("quality", -1, "%s", panic.quality);
    websvr_print_field("audio", -1, "%s", panic.audio);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_rec_panic_proc = {
    .field = websvr_set_rec_panic,
    .func_make = _websvr_set_rec_panic_make_proc,
    .func_output =   _websvr_set_rec_panic_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_rec_panic[] =
{
    {NULL,}
};

gint _websvr_get_rec_panic_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    if (websvr_make_header(packet, WEBSVR_FIELD_GET_RECORD_PANIC, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_rec_panic_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_PANIC panic;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&panic, 0, sizeof(WEBSVR_REC_PANIC) );
    memcpy(&panic, packet->data, sizeof(WEBSVR_REC_PANIC) );

    websvr_print_field("recmode", -1, "%d", panic.rec_mode);
    websvr_print_field("sizetype", -1, "%s", panic.sizetype);
    websvr_print_field("size", -1, "%s", panic.size);
    websvr_print_field("fps", -1, "%s", panic.fps);
    websvr_print_field("quality", -1, "%s", panic.quality);
    websvr_print_field("audio", -1, "%s", panic.audio);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_rec_panic_proc = {
    .field = websvr_get_rec_panic,
    .func_make = _websvr_get_rec_panic_make_proc,
    .func_output =   _websvr_get_rec_panic_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
/*-----------------------------------------------------------------------------
 * RECORDING -> NETWORK STREAMING
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_set_rec_net_streaming[] =
{

    {"size",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"stream_control", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {NULL,}
};

gint _websvr_set_rec_net_streaming_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_PANIC panic;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_RECORD_NET_STREAMING, sizeof(WEBSVR_REC_PANIC) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&panic, 0, sizeof(WEBSVR_REC_PANIC));

    snprintf(panic.size, sizeof(panic.size), "%s", websvr_get_str(field, "size"));
    snprintf(panic.fps, sizeof(panic.size), "%s", websvr_get_str(field, "fps"));
    snprintf(panic.quality, sizeof(panic.size), "%s", websvr_get_str(field, "quality"));
    panic.stream_control = websvr_get_int(field, "stream_control");

    memcpy(packet->data, &panic, sizeof(WEBSVR_REC_PANIC));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_rec_net_streaming_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_PANIC panic;
    WEBSVR_HEADER  header;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&header, 0, sizeof(WEBSVR_HEADER) );
    memcpy(&header, &(packet->header), sizeof(WEBSVR_HEADER) );

    if ( header.type == WEBSVR_PROTOCOL_FAIL )
    {
        websvr_print_field("success", -1, "fail");
    }
    else
    {
        websvr_print_field("success", -1, "success");
    }

    memset(&panic, 0, sizeof(WEBSVR_REC_PANIC) );
    memcpy(&panic, packet->data, sizeof(WEBSVR_REC_PANIC) );

    websvr_print_field("size", -1, "%s", panic.size);
    websvr_print_field("fps", -1, "%s", panic.fps);
    websvr_print_field("stream_control", -1, "%d", panic.stream_control);
    websvr_print_field("quality", -1, "%s", panic.quality);
#ifdef DUAL_STREAM
    websvr_print_field("netstream_mode", -1, "%d", panic.netstream_mode);
#endif

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_rec_net_streaming_proc = {
    .field = websvr_set_rec_net_streaming,
    .func_make = _websvr_set_rec_net_streaming_make_proc,
    .func_output =   _websvr_set_rec_net_streaming_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_rec_net_streaming[] =
{
    {NULL,}
};

gint _websvr_get_rec_net_streaming_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    if (websvr_make_header(packet, WEBSVR_FIELD_GET_RECORD_NET_STREAMING, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_rec_net_streaming_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_PANIC panic;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&panic, 0, sizeof(WEBSVR_REC_PANIC) );
    memcpy(&panic, packet->data, sizeof(WEBSVR_REC_PANIC) );

    websvr_print_field("recmode", -1, "%d", panic.rec_mode);
    websvr_print_field("sizetype", -1, "%s", panic.sizetype);
    websvr_print_field("size", -1, "%s", panic.size);
    websvr_print_field("fps", -1, "%s", panic.fps);
    websvr_print_field("quality", -1, "%s", panic.quality);
#ifdef DUAL_STREAM
    websvr_print_field("netstream_mode", -1, "%d", panic.netstream_mode);
#endif
    websvr_print_field("stream_control", -1, "%d", panic.stream_control);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_rec_net_streaming_proc = {
    .field = websvr_get_rec_net_streaming,
    .func_make = _websvr_get_rec_net_streaming_make_proc,
    .func_output =   _websvr_get_rec_net_streaming_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
/*-----------------------------------------------------------------------------
 *  RECORDING -> ALARM RECORDING
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_set_rec_alarm_weekly[] =
{
    {"size0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};
gint _websvr_set_rec_alarm_weekly_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM alarm[7];
    char buff[128];
    gint ch;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_RECORD_ALARM_WEEKLY, sizeof(alarm) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&alarm, 0, sizeof(alarm));

    for (ch = 0; ch < 9; ch++)
    {
        if( ch == 7 ) continue; // skip 7 (day)

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "size%d", ch);
        snprintf(alarm[ch].size, sizeof(alarm[ch].size), "%s", unconvertParam2(websvr_get_str(field, buff)));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "fps%d", ch);
        snprintf(alarm[ch].fps, sizeof(alarm[ch].fps), "%s", unconvertParam2(websvr_get_str(field, buff)));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "quality%d", ch);
        snprintf(alarm[ch].quality, sizeof(alarm[ch].quality), "%s", unconvertParam2(websvr_get_str(field, buff)));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "audio%d", ch);
        snprintf(alarm[ch].audio, sizeof(alarm[ch].audio), "%s", unconvertParam2(websvr_get_str(field, buff)));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "mode%d", ch);
        snprintf(alarm[ch].mode, sizeof(alarm[ch].mode), "%s", websvr_get_str(field, buff));
    }
    memcpy(packet->data, &alarm, sizeof(alarm));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_rec_alarm_weekly_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM alarm[7];
    gint ch;
    WEBSVR_HEADER  header;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&header, 0, sizeof(WEBSVR_HEADER) );
    memcpy(&header, &(packet->header), sizeof(WEBSVR_HEADER) );

    if ( header.type == WEBSVR_PROTOCOL_FAIL )
    {
        websvr_print_field("success", -1, "fail");
    }
    else
    {
        websvr_print_field("success", -1, "success");
    }

    memset(&alarm, 0, sizeof(alarm) );
    memcpy(&alarm, packet->data, sizeof(alarm) );

    for (ch = 0; ch < 9; ch++)
    {
        if( ch == 7 ) continue; // skip 7 (day)

        websvr_print_field("size%d", ch, "%s", alarm[ch].size);
        websvr_print_field("fps%d", ch, "%s", alarm[ch].fps);
        websvr_print_field("quality%d", ch, "%s", alarm[ch].quality);
        websvr_print_field("audio%d", ch, "%s", alarm[ch].audio);

        websvr_print_field("mode%d", ch, "%s", alarm[ch].mode);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_rec_alarm_weekly_proc = {
    .field = websvr_set_rec_alarm_weekly,
    .func_make = _websvr_set_rec_alarm_weekly_make_proc,
    .func_output =   _websvr_set_rec_alarm_weekly_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_rec_alarm_day[] =
{

    {"size7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_rec_alarm_day_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM alarm;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_RECORD_ALARM_DAY, sizeof(WEBSVR_REC_ALARM) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&alarm, 0, sizeof(WEBSVR_REC_ALARM));

    snprintf(alarm.size, sizeof(alarm.size), "%s", unconvertParam2(websvr_get_str(field, "size7")));
    snprintf(alarm.fps, sizeof(alarm.size), "%s", unconvertParam2(websvr_get_str(field, "fps7")));
    snprintf(alarm.quality, sizeof(alarm.size), "%s", unconvertParam2(websvr_get_str(field, "quality7")));
    snprintf(alarm.audio, sizeof(alarm.size), "%s", unconvertParam2(websvr_get_str(field, "audio7")));

    snprintf(alarm.mode, sizeof(alarm.size), "%s", websvr_get_str(field, "mode7"));

    memcpy(packet->data, &alarm, sizeof(WEBSVR_REC_ALARM));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_rec_alarm_day_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM alarm;
    WEBSVR_HEADER  header;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&header, 0, sizeof(WEBSVR_HEADER) );
    memcpy(&header, &(packet->header), sizeof(WEBSVR_HEADER) );

    if ( header.type == WEBSVR_PROTOCOL_FAIL )
    {
        websvr_print_field("success", -1, "fail");
    }
    else
    {
        websvr_print_field("success", -1, "success");
    }

    memset(&alarm, 0, sizeof(WEBSVR_REC_ALARM) );
    memcpy(&alarm, packet->data, sizeof(WEBSVR_REC_ALARM) );

    websvr_print_field("size7", -1, "%s", alarm.size);
    websvr_print_field("fps7", -1, "%s", alarm.fps);
    websvr_print_field("quality7", -1, "%s", alarm.quality);
    websvr_print_field("audio7", -1, "%s", alarm.audio);

    websvr_print_field("mode7", -1, "%s", alarm.mode);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_rec_alarm_day_proc = {
    .field = websvr_set_rec_alarm_day,
    .func_make = _websvr_set_rec_alarm_day_make_proc,
    .func_output =   _websvr_set_rec_alarm_day_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_rec_alarm[] =
{
    {NULL,}
};

gint _websvr_get_rec_alarm_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_RECORD_ALARM, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_rec_alarm_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    WEBSVR_REC_ALARM_GET getalarm;
    char str[385] = {0,};
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&getalarm, 0, sizeof(WEBSVR_REC_ALARM_GET) );
    memcpy(&getalarm, packet->data, sizeof(WEBSVR_REC_ALARM_GET) );

    websvr_print_field("videotype", -1, "%s", getalarm.mode.videotype);
    websvr_print_field("schedule", -1, "%d", getalarm.mode.schedule);
    websvr_print_field("recmode", -1, "%d", getalarm.mode.rec_mode);

    for (ch = 0; ch < 9; ch++)
    {
#if 0
        websvr_print_field("size%d", ch, "%s", getalarm.alarm[ch].size);
        websvr_print_field("fps%d", ch, "%s", getalarm.alarm[ch].fps);
        websvr_print_field("quality%d", ch, "%s", getalarm.alarm[ch].quality);
        websvr_print_field("audio%d", ch, "%s", getalarm.alarm[ch].audio);
#else
        convertParam(str, getalarm.alarm[ch].size, sizeof(str));
        websvr_print_field("size%d", ch, "%s",      str);
        convertParam(str, getalarm.alarm[ch].fps, sizeof(str));
        websvr_print_field("fps%d", ch, "%s",       str);
        convertParam(str, getalarm.alarm[ch].quality, sizeof(str));
        websvr_print_field("quality%d", ch, "%s",   str);
        convertParam(str, getalarm.alarm[ch].audio, sizeof(str));
        websvr_print_field("audio%d", ch, "%s",     str);
#endif

        websvr_print_field("mode%d", ch, "%s", getalarm.alarm[ch].mode);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_rec_alarm_proc = {
    .field = websvr_get_rec_alarm,
    .func_make = _websvr_get_rec_alarm_make_proc,
    .func_output =   _websvr_get_rec_alarm_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
/*  don't use */
WEBSVR_FIELD websvr_set_rec_alarm_actweekly[] =
{
    {"mode0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_rec_alarm_actweekly_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM_ACT_MODE alarm[9];
    char buff[128];
    gint ch;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_RECORD_ALARM_ACTWEEKLY, sizeof(alarm) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&alarm, 0, sizeof(alarm));

    for (ch = 0; ch < 9; ch++)
    {
        if( ch == 7 ) continue; // skip 7 (day)

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "mode%d", ch);
        snprintf(alarm[ch].mode, sizeof(alarm[ch].mode), "%s", websvr_get_str(field, buff));
    }
    memcpy(packet->data, &alarm, sizeof(alarm));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_rec_alarm_actweekly_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM_ACT_MODE alarm[7];
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&alarm, 0, sizeof(alarm) );
    memcpy(&alarm, packet->data, sizeof(alarm) );

    for (ch = 0; ch < 9; ch++)
    {
        if( ch == 7 ) continue; // skip 7 (day)

        websvr_print_field("mode%d", ch, "%s", alarm[ch].mode);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_rec_alarm_actweekly_proc = {
    .field = websvr_set_rec_alarm_actweekly,
    .func_make = _websvr_set_rec_alarm_actweekly_make_proc,
    .func_output =   _websvr_set_rec_alarm_actweekly_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_rec_alarm_actday[] =
{

    {"mode7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {NULL,}
};

gint _websvr_set_rec_alarm_actday_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM_ACT_MODE alarm;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_RECORD_ALARM_ACTDAY, sizeof(WEBSVR_REC_ALARM_ACT_MODE) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&alarm, 0, sizeof(WEBSVR_REC_ALARM_ACT_MODE));

    snprintf(alarm.mode, sizeof(alarm.mode), "%s", websvr_get_str(field, "mode7"));

    memcpy(packet->data, &alarm, sizeof(WEBSVR_REC_ALARM_ACT_MODE));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_rec_alarm_actday_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM_ACT_MODE alarm;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&alarm, 0, sizeof(WEBSVR_REC_ALARM_ACT_MODE) );
    memcpy(&alarm, packet->data, sizeof(WEBSVR_REC_ALARM_ACT_MODE) );

    websvr_print_field("mode7", -1, "%s", alarm.mode);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_rec_alarm_actday_proc = {
    .field = websvr_set_rec_alarm_actday,
    .func_make = _websvr_set_rec_alarm_actday_make_proc,
    .func_output =   _websvr_set_rec_alarm_actday_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_rec_alarm_act[] =
{
    {NULL,}
};

gint _websvr_get_rec_alarm_act_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_RECORD_ALARM_ACT, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_rec_alarm_act_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    WEBSVR_REC_ALARM_ACT_GET getalarm;
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&getalarm, 0, sizeof(WEBSVR_REC_ALARM_ACT_GET) );
    memcpy(&getalarm, packet->data, sizeof(WEBSVR_REC_ALARM_ACT_GET) );

    websvr_print_field("videotype", -1, "%s", getalarm.mode.videotype);
    websvr_print_field("schedule", -1, "%d", getalarm.mode.schedule);
    websvr_print_field("recmode", -1, "%d", getalarm.mode.rec_mode);

    for (ch = 0; ch < 9; ch++)
    {
        websvr_print_field("mode%d", ch, "%s", getalarm.alarm[ch].mode);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_rec_alarm_act_proc = {
    .field = websvr_get_rec_alarm_act,
    .func_make = _websvr_get_rec_alarm_act_make_proc,
    .func_output =   _websvr_get_rec_alarm_act_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};
/*  don't use */

////////////////////////////////////////////////////////////////////////////////
/*-----------------------------------------------------------------------------
 *  RECORDING -> MOTION RECORDING
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_set_rec_motion_weekly[] =
{
    {"size0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {NULL,}
};

gint _websvr_set_rec_motion_weekly_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM alarm[7];
    char buff[128];
    gint ch;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_RECORD_MOTION_WEEKLY, sizeof(alarm) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&alarm, 0, sizeof(alarm));

    for (ch = 0; ch < 9; ch++)
    {
        if( ch == 7 ) continue; // skip 7 (day)

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "size%d", ch);
        snprintf(alarm[ch].size, sizeof(alarm[ch].size), "%s", unconvertParam2(websvr_get_str(field, buff)));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "fps%d", ch);
        snprintf(alarm[ch].fps, sizeof(alarm[ch].fps), "%s", unconvertParam2(websvr_get_str(field, buff)));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "quality%d", ch);
        snprintf(alarm[ch].quality, sizeof(alarm[ch].quality), "%s", unconvertParam2(websvr_get_str(field, buff)));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "audio%d", ch);
        snprintf(alarm[ch].audio, sizeof(alarm[ch].audio), "%s", unconvertParam2(websvr_get_str(field, buff)));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "mode%d", ch);
        snprintf(alarm[ch].mode, sizeof(alarm[ch].mode), "%s", websvr_get_str(field, buff));
    }
    memcpy(packet->data, &alarm, sizeof(alarm));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_rec_motion_weekly_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM alarm[7];
    gint ch;
    WEBSVR_HEADER  header;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&header, 0, sizeof(WEBSVR_HEADER) );
    memcpy(&header, &(packet->header), sizeof(WEBSVR_HEADER) );

    if ( header.type == WEBSVR_PROTOCOL_FAIL )
    {
        websvr_print_field("success", -1, "fail");
    }
    else
    {
        websvr_print_field("success", -1, "success");
    }

    memset(&alarm, 0, sizeof(alarm) );
    memcpy(&alarm, packet->data, sizeof(alarm) );

    for (ch = 0; ch < 9; ch++)
    {
        if( ch == 7 ) continue; // skip 7 (day)

#if 1
        websvr_print_field("size%d", ch, "%s", alarm[ch].size);
        websvr_print_field("fps%d", ch, "%s", alarm[ch].fps);
        websvr_print_field("quality%d", ch, "%s", alarm[ch].quality);
        websvr_print_field("audio%d", ch, "%s", alarm[ch].audio);
#else
        convertParam(str, alarm[ch].size, sizeof(str));
        websvr_print_field("size%d", ch, "%s",      str);
        convertParam(str, alarm[ch].fps, sizeof(str));
        websvr_print_field("fps%d", ch, "%s",       str);
        convertParam(str, alarm[ch].quality, sizeof(str));
        websvr_print_field("quality%d", ch, "%s",   str);
        convertParam(str, alarm[ch].audio, sizeof(str));
        websvr_print_field("audio%d", ch, "%s",     str);
#endif
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_rec_motion_weekly_proc = {
    .field = websvr_set_rec_motion_weekly,
    .func_make = _websvr_set_rec_motion_weekly_make_proc,
    .func_output =   _websvr_set_rec_motion_weekly_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_rec_motion_day[] =
{
    {"size7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_rec_motion_day_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM alarm = {0, };

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_RECORD_MOTION_DAY, sizeof(WEBSVR_REC_ALARM) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&alarm, 0, sizeof(WEBSVR_REC_ALARM));

#if 1
    snprintf(alarm.size, sizeof(alarm.size), "%s", unconvertParam2(websvr_get_str(field, "size7")));
    snprintf(alarm.fps, sizeof(alarm.fps), "%s", unconvertParam2(websvr_get_str(field, "fps7")));
    snprintf(alarm.quality, sizeof(alarm.quality), "%s", unconvertParam2(websvr_get_str(field, "quality7")));
    snprintf(alarm.audio, sizeof(alarm.audio), "%s", unconvertParam2(websvr_get_str(field, "audio7")));
#else
    unconvertParam(str, websvr_get_str(field, "size7"), sizeof(str));
    snprintf(alarm.size, sizeof(alarm.size), "%s", str);
    unconvertParam(str, websvr_get_str(field, "fps7"), sizeof(str));
    snprintf(alarm.fps, sizeof(alarm.fps), "%s", str);
    unconvertParam(str, websvr_get_str(field, "quality7"), sizeof(str));
    snprintf(alarm.quality, sizeof(alarm.quality), "%s", str);
    unconvertParam(str, websvr_get_str(field, "audio7"), sizeof(str));
    snprintf(alarm.audio, sizeof(alarm.audio), "%s", str);
#endif

    snprintf(alarm.mode, sizeof(alarm.size), "%s", websvr_get_str(field, "mode7"));

    memcpy(packet->data, &alarm, sizeof(WEBSVR_REC_ALARM));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_rec_motion_day_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM alarm;
    WEBSVR_HEADER  header;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&header, 0, sizeof(WEBSVR_HEADER) );
    memcpy(&header, &(packet->header), sizeof(WEBSVR_HEADER) );

    if ( header.type == WEBSVR_PROTOCOL_FAIL )
    {
        websvr_print_field("success", -1, "fail");
    }
    else
    {
        websvr_print_field("success", -1, "success");
    }

    memset(&alarm, 0, sizeof(WEBSVR_REC_ALARM) );
    memcpy(&alarm, packet->data, sizeof(WEBSVR_REC_ALARM) );

#if 1
    websvr_print_field("size7", -1, "%s", alarm.size);
    websvr_print_field("fps7", -1, "%s", alarm.fps);
    websvr_print_field("quality7", -1, "%s", alarm.quality);
    websvr_print_field("audio7", -1, "%s", alarm.audio);
#else
    convertParam(str, alarm.size, sizeof(str));
    websvr_print_field("size7", ch, "%s",      str);
    convertParam(str, alarm.fps, sizeof(str));
    websvr_print_field("fps7", ch, "%s",       str);
    convertParam(str, alarm.quality, sizeof(str));
    websvr_print_field("quality7", ch, "%s",   str);
    convertParam(str, alarm.audio, sizeof(str));
    websvr_print_field("audio7", ch, "%s",     str);
#endif
    websvr_print_field("mode7", -1, "%s", alarm.mode);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_rec_motion_day_proc = {
    .field = websvr_set_rec_motion_day,
    .func_make = _websvr_set_rec_motion_day_make_proc,
    .func_output =   _websvr_set_rec_motion_day_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_rec_motion[] =
{
    {NULL,}
};

gint _websvr_get_rec_motion_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_RECORD_MOTION, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_rec_motion_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    WEBSVR_REC_ALARM_GET getalarm;
    gint ch;
    char str[385] = {0, };

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&getalarm, 0, sizeof(WEBSVR_REC_ALARM_GET) );
    memcpy(&getalarm, packet->data, sizeof(WEBSVR_REC_ALARM_GET) );

    websvr_print_field("videotype", -1, "%s", getalarm.mode.videotype);
    websvr_print_field("schedule", -1, "%d", getalarm.mode.schedule);
    websvr_print_field("recmode", -1, "%d", getalarm.mode.rec_mode);

    for (ch = 0; ch < 9; ch++)
    {
#if 0
        websvr_print_field("size%d", ch, "%s", getalarm.alarm[ch].size);
        websvr_print_field("fps%d", ch, "%s", getalarm.alarm[ch].fps);
        websvr_print_field("quality%d", ch, "%s", getalarm.alarm[ch].quality);
        websvr_print_field("audio%d", ch, "%s", getalarm.alarm[ch].audio);
#else
        convertParam(str, getalarm.alarm[ch].size, sizeof(str));
        websvr_print_field("size%d", ch, "%s",      str);
        convertParam(str, getalarm.alarm[ch].fps, sizeof(str));
        websvr_print_field("fps%d", ch, "%s",       str);
        convertParam(str, getalarm.alarm[ch].quality, sizeof(str));
        websvr_print_field("quality%d", ch, "%s",   str);
        convertParam(str, getalarm.alarm[ch].audio, sizeof(str));
        websvr_print_field("audio%d", ch, "%s",     str);
#endif

        websvr_print_field("mode%d", ch, "%s", getalarm.alarm[ch].mode);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_rec_motion_proc = {
    .field = websvr_get_rec_motion,
    .func_make = _websvr_get_rec_motion_make_proc,
    .func_output =   _websvr_get_rec_motion_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
/* don't use */
#if 0
WEBSVR_FIELD websvr_set_rec_motion_actweekly[] =
{
    {"mode0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_rec_motion_actweekly_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM_ACT_MODE alarm[7];
    char buff[128];
    gint ch;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_RECORD_MOTION_ACTWEEKLY, sizeof(alarm) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&alarm, 0, sizeof(alarm));

    for (ch = 0; ch < 9; ch++)
    {
        if( ch == 7 ) continue; // skip 7 (day)

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "mode%d", ch);
        snprintf(alarm[ch].mode, sizeof(alarm[ch].mode), "%s", websvr_get_str(field, buff));
    }
    memcpy(packet->data, &alarm, sizeof(alarm));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_rec_motion_actweekly_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM_ACT_MODE alarm[7];
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&alarm, 0, sizeof(alarm) );
    memcpy(&alarm, packet->data, sizeof(alarm) );

    for (ch = 0; ch < 9; ch++)
    {
        if( ch == 7 ) continue; // skip 7 (day)

        websvr_print_field("mode%d", ch, "%s", alarm[ch].mode);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_rec_motion_actweekly_proc= {
    .field = websvr_set_rec_motion_actweekly,
    .func_make = _websvr_set_rec_motion_actweekly_make_proc,
    .func_output =   _websvr_set_rec_motion_actweekly_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_rec_motion_actday[] =
{

    {"mode7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {NULL,}
};

gint _websvr_set_rec_motion_actday_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM_ACT_MODE alarm;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_RECORD_MOTION_ACTDAY, sizeof(WEBSVR_REC_ALARM_ACT_MODE) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&alarm, 0, sizeof(WEBSVR_REC_ALARM_ACT_MODE));

    snprintf(alarm.mode, sizeof(alarm.mode), "%s", websvr_get_str(field, "mode7"));

    memcpy(packet->data, &alarm, sizeof(WEBSVR_REC_ALARM_ACT_MODE));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_rec_motion_actday_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM_ACT_MODE alarm;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&alarm, 0, sizeof(WEBSVR_REC_ALARM_ACT_MODE) );
    memcpy(&alarm, packet->data, sizeof(WEBSVR_REC_ALARM_ACT_MODE) );

    websvr_print_field("mode7", -1, "%s", alarm.mode);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_rec_motion_actday_proc = {
    .field = websvr_set_rec_motion_actday,
    .func_make = _websvr_set_rec_motion_actday_make_proc,
    .func_output =   _websvr_set_rec_motion_actday_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_rec_motion_act[] =
{
    {NULL,}
};

gint _websvr_get_rec_motion_act_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    if (websvr_make_header(packet, WEBSVR_FIELD_GET_RECORD_MOTION_ACT, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_rec_motion_act_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    WEBSVR_REC_ALARM_ACT_GET getalarm;
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&getalarm, 0, sizeof(WEBSVR_REC_ALARM_ACT_GET) );
    memcpy(&getalarm, packet->data, sizeof(WEBSVR_REC_ALARM_ACT_GET) );

    websvr_print_field("videotype", -1, "%s", getalarm.mode.videotype);
    websvr_print_field("schedule", -1, "%d", getalarm.mode.schedule);
    websvr_print_field("recmode", -1, "%d", getalarm.mode.rec_mode);

    for (ch = 0; ch < 9; ch++)
    {
        websvr_print_field("mode%d", ch, "%s", getalarm.alarm[ch].mode);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_rec_motion_act_proc = {
    .field = websvr_get_rec_motion_act,
    .func_make = _websvr_get_rec_motion_act_make_proc,
    .func_output =   _websvr_get_rec_motion_act_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};
#endif
/* don't use */




////////////////////////////////////////////////////////////////////////////////
/*-----------------------------------------------------------------------------
 * RECORDING -> CONTINUOUS
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_set_rec_continuous_day[] =
{
    {"size7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_rec_continuous_day_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM alarm;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_RECORD_CONTINUOUS_DAY, sizeof(WEBSVR_REC_ALARM) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&alarm, 0, sizeof(WEBSVR_REC_ALARM));

    snprintf(alarm.size, sizeof(alarm.size), "%s", unconvertParam2(websvr_get_str(field, "size7")));
    snprintf(alarm.fps, sizeof(alarm.fps), "%s", unconvertParam2(websvr_get_str(field, "fps7")));
    snprintf(alarm.quality, sizeof(alarm.quality), "%s", unconvertParam2(websvr_get_str(field, "quality7")));
    snprintf(alarm.audio, sizeof(alarm.audio), "%s", unconvertParam2(websvr_get_str(field, "audio7")));
    snprintf(alarm.mode, sizeof(alarm.mode), "%s", websvr_get_str(field, "mode7"));

    memcpy(packet->data, &alarm, sizeof(WEBSVR_REC_ALARM));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_rec_continuous_day_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM alarm;
    WEBSVR_HEADER  header;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&header, 0, sizeof(WEBSVR_HEADER) );
    memcpy(&header, &(packet->header), sizeof(WEBSVR_HEADER) );

    if ( header.type == WEBSVR_PROTOCOL_FAIL )
    {
        websvr_print_field("success", -1, "fail");
    }
    else
    {
        websvr_print_field("success", -1, "success");
    }

    memset(&alarm, 0, sizeof(WEBSVR_REC_ALARM) );
    memcpy(&alarm, packet->data, sizeof(WEBSVR_REC_ALARM) );

    websvr_print_field("size7", -1, "%s", alarm.size);
    websvr_print_field("fps7", -1, "%s", alarm.fps);
    websvr_print_field("quality7", -1, "%s", alarm.quality);
    websvr_print_field("audio7", -1, "%s", alarm.audio);
    websvr_print_field("mode7", -1, "%s", alarm.mode);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_rec_continuous_day_proc = {
    .field = websvr_set_rec_continuous_day,
    .func_make = _websvr_set_rec_continuous_day_make_proc,
    .func_output =   _websvr_set_rec_continuous_day_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

/////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_rec_continuous[] =
{
    {NULL,}
};

gint _websvr_get_rec_continuous_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_RECORD_CONTINUOUS, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_rec_continuous_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM_GET getalarm;
    gint ch;
    char str[385] = {0,};

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&getalarm, 0, sizeof(WEBSVR_REC_ALARM_GET) );
    memcpy(&getalarm, packet->data, sizeof(WEBSVR_REC_ALARM_GET) );

    websvr_print_field("videotype", -1, "%s", getalarm.mode.videotype);
    websvr_print_field("schedule", -1, "%d", getalarm.mode.schedule);
    websvr_print_field("recmode", -1, "%d", getalarm.mode.rec_mode);

    for (ch = 0; ch < 9; ch++)
    {
#if 0
        websvr_print_field("size%d", ch, "%s", getalarm.alarm[ch].size);
        websvr_print_field("fps%d", ch, "%s", getalarm.alarm[ch].fps);
        websvr_print_field("quality%d", ch, "%s", getalarm.alarm[ch].quality);
        websvr_print_field("audio%d", ch, "%s", getalarm.alarm[ch].audio);
#else
        convertParam(str, getalarm.alarm[ch].size, sizeof(str));
        websvr_print_field("size%d", ch, "%s",      str);
        convertParam(str, getalarm.alarm[ch].fps, sizeof(str));
        websvr_print_field("fps%d", ch, "%s",       str);
        convertParam(str, getalarm.alarm[ch].quality, sizeof(str));
        websvr_print_field("quality%d", ch, "%s",   str);
        convertParam(str, getalarm.alarm[ch].audio, sizeof(str));
        websvr_print_field("audio%d", ch, "%s",     str);
#endif
        websvr_print_field("mode%d", ch, "%s", getalarm.alarm[ch].mode);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_rec_continuous_proc = {
    .field = websvr_get_rec_continuous,
    .func_make = _websvr_get_rec_continuous_make_proc,
    .func_output =   _websvr_get_rec_continuous_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

///////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_rec_continuous_weekly[] =
{
    {"size0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"size8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"fps8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"quality8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audio8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mode8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 384, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_rec_continuous_weekly_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM alarm[9];
    char buff[128];
    gint ch;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_RECORD_CONTINUOUS_WEEKLY, sizeof(alarm) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&alarm, 0, sizeof(alarm));

    for (ch = 0; ch < 9; ch++)
    {
        if( ch == 7 ) continue; // skip 7 (day)

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "size%d", ch);
        snprintf(alarm[ch].size, sizeof(alarm[ch].size), "%s", unconvertParam2(websvr_get_str(field, buff)));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "fps%d", ch);
        snprintf(alarm[ch].fps, sizeof(alarm[ch].fps), "%s", unconvertParam2(websvr_get_str(field, buff)));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "quality%d", ch);
        snprintf(alarm[ch].quality, sizeof(alarm[ch].quality), "%s", unconvertParam2(websvr_get_str(field, buff)));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "audio%d", ch);
        snprintf(alarm[ch].audio, sizeof(alarm[ch].audio), "%s", unconvertParam2(websvr_get_str(field, buff)));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "mode%d", ch);
        snprintf(alarm[ch].mode, sizeof(alarm[ch].mode), "%s", websvr_get_str(field, buff));
    }
    memcpy(packet->data, &alarm, sizeof(alarm));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_rec_continuous_weekly_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_REC_ALARM alarm[9];
    gint ch;
    WEBSVR_HEADER  header;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&header, 0, sizeof(WEBSVR_HEADER) );
    memcpy(&header, &(packet->header), sizeof(WEBSVR_HEADER) );

    if ( header.type == WEBSVR_PROTOCOL_FAIL )
    {
        websvr_print_field("success", -1, "fail");
    }
    else
    {
        websvr_print_field("success", -1, "success");
    }

    memset(&alarm, 0, sizeof(alarm) );
    memcpy(&alarm, packet->data, sizeof(alarm) );

    for (ch = 0; ch < 9; ch++)
    {
        if( ch == 7 ) continue; // skip 7 (day)

        websvr_print_field("size%d", ch, "%s", alarm[ch].size);
        websvr_print_field("fps%d", ch, "%s", alarm[ch].fps);
        websvr_print_field("quality%d", ch, "%s", alarm[ch].quality);
        websvr_print_field("audio%d", ch, "%s", alarm[ch].audio);
        websvr_print_field("mode%d", ch, "%s", alarm[ch].mode);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_rec_continuous_weekly_proc = {
    .field = websvr_set_rec_continuous_weekly,
    .func_make = _websvr_set_rec_continuous_weekly_make_proc,
    .func_output =   _websvr_set_rec_continuous_weekly_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

/////////////////////////////////////////
// Record setup -> audio mapping
//
WEBSVR_FIELD websvr_set_rec_audio_mapping[] =
{
    {"audio_ch",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  16, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_rec_audio_mapping_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_REC_AUDIO_MAPPING map;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_RECORD_AUDIO_MAPPING, sizeof(WEBSVR_REC_AUDIO_MAPPING) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&map, 0x00, sizeof(WEBSVR_REC_AUDIO_MAPPING));

  snprintf(map.audio_ch, sizeof(map.audio_ch), "%s", websvr_get_str(field, "audio_ch"));
  memcpy(packet->data, &map, sizeof(WEBSVR_REC_AUDIO_MAPPING));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_rec_audio_mapping_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_REC_AUDIO_MAPPING map;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&map, packet->data, sizeof(WEBSVR_REC_AUDIO_MAPPING) );
  websvr_print_field("audio_ch", -1, "%s", map.audio_ch);
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_rec_audio_mapping_proc = {
    .field = websvr_set_rec_audio_mapping,
    .func_make = _websvr_set_rec_audio_mapping_make_proc,
    .func_output =   _websvr_set_rec_audio_mapping_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

//////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_rec_audio_mapping[] =
{
    {NULL,}
};

gint _websvr_get_rec_audio_mapping_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_RECORD_AUDIO_MAPPING, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_rec_audio_mapping_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_REC_AUDIO_MAPPING map;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&map, packet->data, sizeof(WEBSVR_REC_AUDIO_MAPPING) );
  websvr_print_field("audio_ch", -1, "%s", map.audio_ch);
  websvr_print_field("recmode", -1, "%d", map.recmode);
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_rec_audio_mapping_proc = {
    .field = websvr_get_rec_audio_mapping,
    .func_make = _websvr_get_rec_audio_mapping_make_proc,
    .func_output =   _websvr_get_rec_audio_mapping_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

///////////////////////////////////////////////////////////////////////////////
// alarm Recording
// status
WEBSVR_FIELD websvr_get_alarm_recording_status[] =
{
  {NULL,}
};

gint websvr_get_alarm_recording_status_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	if (websvr_make_header(packet, WEBSVR_FIELD_GET_ALARM_RECORDING_STATUS, sizeof(WEBSVR_ALARM_RECORD) ) != WEBSVR_ERR_RET_SUCCESS )
	{
		return WEBSVR_ERR_RET_INTERNAL;
	}

	return WEBSVR_ERR_RET_SUCCESS;
}

gint websvr_get_alarm_recording_status_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	WEBSVR_ALARM_RECORD alarm;
	if (packet->data == NULL)
	{
		websvr_err_handler("%s input data error", __FUNCTION__);
		return WEBSVR_ERR_RET_INTERNAL;
	}
	memset(&alarm, 0, sizeof(WEBSVR_ALARM_RECORD) );
	memcpy(&alarm, packet->data, sizeof(WEBSVR_ALARM_RECORD) );

	websvr_print_field("act_a_recording", -1, "%s", alarm.alarm_record);

	return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_alarm_recording_status_proc = {
	.field = websvr_get_alarm_recording_status,
	.func_make = websvr_get_alarm_recording_status_make_proc,
	.func_output = websvr_get_alarm_recording_status_output_proc,
	.func_send = NULL,
	.func_receive = NULL,
};

//trigger
WEBSVR_FIELD websvr_set_alarm_recording_trigger[] =
{
#if WEB_NUM_VIDEO_CH >= 16
  {"a_recording",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 16,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#elif WEB_NUM_VIDEO_CH >= 8
  {"a_recording",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 8,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#else
  {"a_recording",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 4,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
  {NULL,}
};

gint websvr_set_alarm_recording_trigger_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	if (websvr_make_header(packet, WEBSVR_FIELD_SET_ALARM_RECORDING_TRIGGER, sizeof(WEBSVR_ALARM_RECORD) ) != WEBSVR_ERR_RET_SUCCESS )
	{
		return WEBSVR_ERR_RET_INTERNAL;
	}

	WEBSVR_ALARM_RECORD record;

	memset(&record, 0x00, sizeof(WEBSVR_ALARM_RECORD));
	snprintf(record.alarm_record, sizeof(record.alarm_record), "%s", websvr_get_str(field, "a_recording"));
	memcpy(packet->data, &record, sizeof(WEBSVR_ALARM_RECORD));

	return WEBSVR_ERR_RET_SUCCESS;
}

gint websvr_set_alarm_recording_trigger_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	if (packet->data == NULL)
	{
		websvr_err_handler("%s input data error", __FUNCTION__);
		return WEBSVR_ERR_RET_INTERNAL;
	}
	return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_alarm_recording_trigger_proc = {
	.field = websvr_set_alarm_recording_trigger,
	.func_make = websvr_set_alarm_recording_trigger_make_proc,
	.func_output = websvr_set_alarm_recording_trigger_output_proc,
	.func_send = NULL,
	.func_receive = NULL,
};

///////////////////////////////////////////////////////////////////////////////
// panic Recording
// status
WEBSVR_FIELD websvr_get_panic_recording_status[] =
{
	{NULL,}
};

gint websvr_get_panic_recording_status_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	if (websvr_make_header(packet, WEBSVR_FIELD_GET_PANIC_RECORDING_STATUS, sizeof(WEBSVR_PANIC_RECORD) ) != WEBSVR_ERR_RET_SUCCESS )
	{
		return WEBSVR_ERR_RET_INTERNAL;
	}

	return WEBSVR_ERR_RET_SUCCESS;
}

gint websvr_get_panic_recording_status_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

	WEBSVR_PANIC_RECORD record;

	if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

	memset(&record, 0, sizeof(WEBSVR_PANIC_RECORD) );
    memcpy(&record, packet->data, sizeof(WEBSVR_PANIC_RECORD) );

    websvr_print_field("act_p_recording", -1, "%d", record.panic_record);

	return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_panic_recording_status_proc = {
	.field = websvr_get_panic_recording_status,
	.func_make = websvr_get_panic_recording_status_make_proc,
	.func_output = websvr_get_panic_recording_status_output_proc,
	.func_send = NULL,
	.func_receive = NULL,
};

//trigger
WEBSVR_FIELD websvr_set_panic_recording_trigger[] =
{
	{"p_recording",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 2,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
	{NULL,}
};

gint websvr_set_panic_recording_trigger_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	if (websvr_make_header(packet, WEBSVR_FIELD_SET_PANIC_RECORDING_TRIGGER, sizeof(WEBSVR_PANIC_RECORD) ) != WEBSVR_ERR_RET_SUCCESS )
	{
		return WEBSVR_ERR_RET_INTERNAL;
	}

	WEBSVR_PANIC_RECORD record;

	memset(&record, 0x00, sizeof(WEBSVR_PANIC_RECORD));
	record.panic_record = websvr_get_int(field, "p_recording");
	memcpy(packet->data, &record, sizeof(WEBSVR_PANIC_RECORD));

	return WEBSVR_ERR_RET_SUCCESS;
}

gint websvr_set_panic_recording_trigger_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	WEBSVR_PANIC_RECORD record;

	memset(&record, 0, sizeof(WEBSVR_PANIC_RECORD) );
	memcpy(&record, packet->data, sizeof(WEBSVR_PANIC_RECORD) );

	if (packet->data == NULL)
	{
	    websvr_err_handler("%s input data error", __FUNCTION__);
	    return WEBSVR_ERR_RET_INTERNAL;
	}
	websvr_print_field("p_recording", -1, "%d", record.panic_record);
	return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_panic_recording_trigger_proc = {
	.field = websvr_set_panic_recording_trigger,
	.func_make = websvr_set_panic_recording_trigger_make_proc,
	.func_output = websvr_set_panic_recording_trigger_output_proc,
	.func_send = NULL,
	.func_receive = NULL,
};
