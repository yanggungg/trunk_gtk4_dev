#include "webra_fcgi.h"

#define USE_INDEV   0
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_sound_audio[] =
{
    {NULL,}
};

gint _websvr_get_sound_audio_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    if (websvr_make_header(packet, WEBSVR_FIELD_GET_SOUND_AUDIO, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_sound_audio_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SOUND_AUDIO audio;
    int i;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input sound audio data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&audio, 0, sizeof(WEBSVR_SOUND_AUDIO) );
    memcpy(&audio, packet->data, sizeof(WEBSVR_SOUND_AUDIO) );

    websvr_print_field("live", -1, "%d", audio.liveaudio);
    //websvr_print_field("audioch", -1, "%d", audio.audioch);
    //websvr_print_field("mic", -1, "%d", audio.mic);
    websvr_print_field("keypad", -1, "%d", audio.keypad);
    websvr_print_field("remote", -1, "%d", audio.remote);
    websvr_print_field("netaudiorecv", -1, "%d", audio.netaudiorecv);
    websvr_print_field("netaudiotrans", -1, "%d", audio.netaudiotrans);
    websvr_print_field("isKeypad", -1, "%d", audio.isKeypad);

    for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
        websvr_print_field("indev%d", i, "%d", audio.indev[i]);
    }
    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_sound_audio_proc = {
    .field          = websvr_get_sound_audio,
    .func_make      = _websvr_get_sound_audio_make_proc,
    .func_output    = _websvr_get_sound_audio_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_sound_audio[] =
{
    //{"audioch",         WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    //{"mic",             WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"remote",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"keypad",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"live",            WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 255, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"netaudiorecv",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"netaudiotrans",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#if USE_INDEV
#if WEB_NUM_VIDEO_CH == 4
    {"indev0",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"indev1",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"indev2",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"indev3",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#elif WEB_NUM_VIDEO_CH == 8
    {"indev0",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"indev1",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"indev2",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"indev3",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"indev4",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"indev5",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"indev6",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"indev7",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#endif
#endif
    {NULL,}
};

gint _websvr_set_sound_audio_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SOUND_AUDIO audio;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_SOUND_AUDIO, sizeof(WEBSVR_SOUND_AUDIO) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&audio, 0, sizeof(WEBSVR_SOUND_AUDIO));

    audio.liveaudio = websvr_get_int(field, "live");
    //audio.audioch = websvr_get_int(field, "audioch");
    //audio.mic = websvr_get_int(field, "mic");
    audio.keypad = websvr_get_int(field, "keypad");
    audio.remote = websvr_get_int(field, "remote");
    audio.netaudiorecv = websvr_get_int(field, "netaudiorecv");
    audio.netaudiotrans = websvr_get_int(field, "netaudiotrans");

#if USE_INDEV
    for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
        snprintf(buf, sizeof(buf), "indev%d", i);
        audio.indev[i] = websvr_get_int(field, buf);
    }
#endif
    memcpy(packet->data, &audio, sizeof(WEBSVR_SOUND_AUDIO));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_sound_audio_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SOUND_AUDIO audio;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input sound audio data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&audio, 0, sizeof(WEBSVR_SOUND_AUDIO) );
    memcpy(&audio, packet->data, sizeof(WEBSVR_SOUND_AUDIO) );

    websvr_print_field("live", -1, "%d", audio.liveaudio);
    //websvr_print_field("audioch", -1, "%d", audio.audioch);
    //websvr_print_field("mic", -1, "%d", audio.mic);
    websvr_print_field("keypad", -1, "%d", audio.keypad);
    websvr_print_field("remote", -1, "%d", audio.remote);
    websvr_print_field("netaudiorecv", -1, "%d", audio.netaudiorecv);
    websvr_print_field("netaudiotrans", -1, "%d", audio.netaudiotrans);

#if USE_INDEV
    for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
        websvr_print_field("indev%d", i, "%d", audio.indev[i]);
    }
#endif
    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_sound_audio_proc = {
    .field          = websvr_set_sound_audio,
    .func_make      = _websvr_set_sound_audio_make_proc,
    .func_output    = _websvr_set_sound_audio_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

