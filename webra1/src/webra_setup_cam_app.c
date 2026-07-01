#include "webra_fcgi.h"
#include "webra_fcgi_def.h"

#define MAX_RECT_LAYER 10

/*-----------------------------------------------------------------------------
 *  CAMARA -> CAMERA TITLE
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_camtitle[] =
{
    {NULL,}
};

gint _websvr_get_camtitle_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAMTITLE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }


    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_camtitle_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMTITLE camtitle;
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input cam title data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&camtitle, 0, sizeof(camtitle) );
    memcpy(&camtitle, packet->data, sizeof(WEBSVR_CAMTITLE) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        websvr_print_field("cam_title%d", ch, "%s", camtitle.title[ch]);
    }

    websvr_print_field("cam_usenum", -1, "%d", camtitle.cam_usenum);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_camtitle_proc = {
    .field = websvr_get_camtitle,
    .func_make = _websvr_get_camtitle_make_proc,
    .func_output =   _websvr_get_camtitle_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
#if WEB_NUM_VIDEO_CH == 4
WEBSVR_FIELD websvr_set_camtitle[] =
{
    {"cam_title0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_usenum",      WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,       WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};
#elif WEB_NUM_VIDEO_CH == 8
WEBSVR_FIELD websvr_set_camtitle[] =
{
    {"cam_title0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_usenum",      WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,       WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};
#else
WEBSVR_FIELD websvr_set_camtitle[] =
{
    {"cam_title0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title9",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title10",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title11",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title12",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title13",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title14",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_title15",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"cam_usenum",      WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,       WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};
#endif

gint _websvr_set_camtitle_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMTITLE camtitle;
    int ch;
    char buf[128];

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAMTITLE, sizeof(WEBSVR_CAMTITLE) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&camtitle.title, 0x00, sizeof(camtitle.title) );

    for ( ch = 0; ch < WEB_NUM_VIDEO_CH; ch++ )
    {
        memset(buf, 0x00, sizeof(buf));
        snprintf(buf, sizeof(buf), "cam_title%d", ch);
        memcpy(camtitle.title[ch], websvr_get_str(field, buf), sizeof(camtitle.title[ch]));
    }

    //camtitle.cam_usenum = websvr_get_int(field, "cam_usenum");

    memcpy( packet->data, &camtitle, sizeof(WEBSVR_CAMTITLE) );

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_camtitle_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMTITLE camtitle;
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input cam title data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&camtitle, 0, sizeof(camtitle) );
    memcpy(&camtitle, packet->data, sizeof(WEBSVR_CAMTITLE) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        websvr_print_field("cam_title%d", ch, "%s", camtitle.title[ch]);
    }

    //websvr_print_field("cam_usenum", -1, "%d", camtitle.cam_usenum);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_camtitle_proc = {
    .field = websvr_set_camtitle,
    .func_make = _websvr_set_camtitle_make_proc,
    .func_output =   _websvr_set_camtitle_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_camtitle_each[] =
{
    {"cam_title",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 50, 0, WEBSVR_CHK_CAMTITLE,  0, {0,} ,   0},
    {"channel",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 64,  0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {NULL,}
};

gint _websvr_set_camtitle_each_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMTITLE_EACH camtitle;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAMTITLE_EACH, sizeof(WEBSVR_CAMTITLE_EACH) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&camtitle, 0x00, sizeof(WEBSVR_CAMTITLE_EACH));
    memcpy(camtitle.title, websvr_get_str(field, "cam_title"), sizeof(camtitle.title));

    camtitle.channel = websvr_get_int(field, "channel");

    memcpy( packet->data, &camtitle, sizeof(WEBSVR_CAMTITLE_EACH) );

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_camtitle_each_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMTITLE_EACH camtitle;
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input cam title data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&camtitle, 0x00, sizeof(camtitle) );
    memcpy(&camtitle, packet->data, sizeof(WEBSVR_CAMTITLE_EACH) );

    websvr_print_field("cam_title", -1, "%s", camtitle.title);
    websvr_print_field("channel", -1, "%d", camtitle.channel);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_camtitle_each_proc = {
    .field = websvr_set_camtitle_each,
    .func_make = _websvr_set_camtitle_each_make_proc,
    .func_output =   _websvr_set_camtitle_each_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

/*-----------------------------------------------------------------------------
 *  CAMERA -> IMAGE SETUP
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_camimage[] =
{
    {NULL,}
};

gint _websvr_get_camimage_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAMIMAGE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_camimage_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMIMAGE image[WEB_NUM_VIDEO_CH];
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input image data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&image, 0, sizeof(image) );
    memcpy(&image, packet->data, sizeof(image) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
    	websvr_print_field("support%d", ch, "%d", image[ch].support);
        websvr_print_field("brightness%d", ch, "%d", image[ch].brightness);
        websvr_print_field("contrast%d", ch, "%d", image[ch].contrast);
        websvr_print_field("tint%d", ch, "%d", image[ch].tint);
        websvr_print_field("color%d", ch, "%d", image[ch].color);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_camimage_proc = {
    .field = websvr_get_camimage,
    .func_make = _websvr_get_camimage_make_proc,
    .func_output =   _websvr_get_camimage_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
#if WEB_NUM_VIDEO_CH == 4
WEBSVR_FIELD websvr_set_camimage[] =
{
    {"brightness0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};
#elif WEB_NUM_VIDEO_CH == 8
WEBSVR_FIELD websvr_set_camimage[] =
{
    {"brightness0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};
#else
WEBSVR_FIELD websvr_set_camimage[] =
{
    {"brightness0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness8",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast8",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint8",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color8",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness9",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast9",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint9",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color9",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness10",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast10",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint10",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color10",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness11",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast11",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint11",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color11",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness12",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast12",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint12",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color12",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness13",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast13",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint13",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color13",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness14",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast14",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint14",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color14",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"brightness15",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast15",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint15",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color15",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};
#endif

gint _websvr_set_camimage_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    WEBSVR_CAMIMAGE image[WEB_NUM_VIDEO_CH];
    char buff[125];
    gint ch;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAMIMAGE, sizeof(image) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "brightness%d", ch);
        image[ch].brightness = websvr_get_int(field, buff);
        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "contrast%d", ch);
        image[ch].contrast= websvr_get_int(field, buff);
        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "tint%d", ch);
        image[ch].tint= websvr_get_int(field, buff);
        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "color%d", ch);
        image[ch].color= websvr_get_int(field, buff);
    }
    memcpy(packet->data, &image, sizeof(image));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_camimage_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMIMAGE image[WEB_NUM_VIDEO_CH];
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input image data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&image, 0, sizeof(image) );
    memcpy(&image, packet->data, sizeof(image) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        websvr_print_field("brightness%d", ch, "%d", image[ch].brightness);
        websvr_print_field("contrast%d", ch, "%d", image[ch].contrast);
        websvr_print_field("tint%d", ch, "%d", image[ch].tint);
        websvr_print_field("color%d", ch, "%d", image[ch].color);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}


WEBSVR_PROC websvr_set_camimage_proc = {
    .field = websvr_set_camimage,
    .func_make = _websvr_set_camimage_make_proc,
    .func_output =   _websvr_set_camimage_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};
///////////////////////////////////////////////////////////////////////////////
#if DVR_TYPE == DVR_TYPE_NVR

WEBSVR_FIELD websvr_get_cam_poe_control[] =
{
    {NULL,}
};

gint _websvr_get_cam_poe_control_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_POE_CONTROL, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_poe_control_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_POE_GET poe;
  guint poe_on_off;
  gint ch, i;
  
  if (packet->data == NULL)
  {
    websvr_err_handler("%s poe data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&poe, 0, sizeof(poe) );
  memcpy(&poe, packet->data, sizeof(poe) );
  
  websvr_print_field("poe_on_off", -1, "%d", poe.poe_bit);
  
  
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_poe_control_proc = {
    .field          = websvr_get_cam_poe_control,
    .func_make      = _websvr_get_cam_poe_control_make_proc,
    .func_output    = _websvr_get_cam_poe_control_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};
///////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_cam_poe_control[] = {
  {"port", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CHANNEL,   0, {0,},  0},
  {"is_on", WEBSVR_CHK_POST, WEBSVR_CHK_BOOL, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_BOOLEAN,   0, {0,},  0},
  {"is_fail", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_BOOLEAN,   0, {0,},  0},
  {NULL,}
};

gint _websvr_set_cam_poe_control_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_POE_CONTROL poe;

  char buff[128];
  int ch;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_POE_CONTROL, sizeof(poe) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&poe, 0, sizeof(poe));

  memset(buff, 0, sizeof(buff));
  snprintf(buff, sizeof(buff), "port");
  poe.port = websvr_get_int(field, buff);
  memset(buff, 0, sizeof(buff));
  snprintf(buff, sizeof(buff), "is_on");
  poe.is_on = websvr_get_int(field, buff);
  memset(buff, 0, sizeof(buff));
  snprintf(buff, sizeof(buff), "is_fail");
  poe.is_fail = websvr_get_int(field, buff);

  memcpy(packet->data, &poe, sizeof(poe));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_poe_control_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_POE_CONTROL poe;

  gint ch;
  
  memset(&poe, 0, sizeof(WEBSVR_POE_CONTROL));
  memcpy(&poe, packet->data, sizeof(WEBSVR_POE_CONTROL));

  websvr_print_field("port", -1, "%d", poe.port);
  websvr_print_field("is_on", -1, "%d", poe.is_on);
  websvr_print_field("is_fail", -1, "%d", poe.is_fail);


  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_poe_control_proc = {
    .field = websvr_set_cam_poe_control,
    .func_make = _websvr_set_cam_poe_control_make_proc,
    .func_output =   _websvr_set_cam_poe_control_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};
#endif


/*-----------------------------------------------------------------------------
 *  CAMERA -> COVERT SETUP
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_covert[] =
{
    {NULL,}
};

gint _websvr_get_covert_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_COVERT, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_covert_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMCOVERT    camcovert[WEB_NUM_VIDEO_CH];
    gint ch, i;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input covert data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&camcovert, 0, sizeof(camcovert) );
    memcpy(&camcovert, packet->data, sizeof(camcovert) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        websvr_print_field("cv_admin%d", ch, "%d", camcovert[ch].cv_admin);
        websvr_print_field("cv_manager%d", ch, "%d", camcovert[ch].cv_manager);
        websvr_print_field("cv_user%d", ch, "%d", camcovert[ch].cv_user);
        websvr_print_field("cv_logoff%d", ch, "%d", camcovert[ch].cv_logoff);
    }

    for( i=0 ; i < 4 ; i++ ) {
      if( camcovert[0].cvt_disp & ( 1 << i ) ) {
        websvr_print_field("cvt_disp%d", i, "%d", 1);
      } else {
        websvr_print_field("cvt_disp%d", i, "%d", 0);
      }
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_covert_proc = {
    .field          = websvr_get_covert,
    .func_make      = _websvr_get_covert_make_proc,
    .func_output    = _websvr_get_covert_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
#if WEB_NUM_VIDEO_CH == 4
WEBSVR_FIELD websvr_set_covert[] =
{
    {"cv_admin0",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager0",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user0",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff0",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin1",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager1",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user1",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff1",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin2",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager2",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user2",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff2",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin3",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager3",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user3",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff3",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cvt_disp0",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cvt_disp1",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cvt_disp2",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cvt_disp3",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};

#elif WEB_NUM_VIDEO_CH == 8
WEBSVR_FIELD websvr_set_covert[] =
{
    {"cv_admin0",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager0",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user0",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff0",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin1",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager1",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user1",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff1",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin2",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager2",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user2",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff2",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin3",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager3",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user3",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff3",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin4",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager4",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user4",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff4",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin5",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager5",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user5",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff5",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin6",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager6",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user6",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff6",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin7",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager7",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user7",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff7",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cvt_disp0",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cvt_disp1",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cvt_disp2",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cvt_disp3",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};
#else
WEBSVR_FIELD websvr_set_covert[] =
{
    {"cv_admin0",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager0",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user0",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff0",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin1",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager1",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user1",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff1",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin2",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager2",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user2",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff2",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin3",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager3",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user3",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff3",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin4",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager4",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user4",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff4",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin5",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager5",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user5",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff5",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin6",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager6",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user6",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff6",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin7",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager7",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user7",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff7",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin8",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager8",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user8",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff8",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin9",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager9",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user9",            WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff9",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin10",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager10",        WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user10",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff10",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin11",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager11",        WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user11",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff11",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin12",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager12",        WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user12",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff12",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin13",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager13",        WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user13",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff13",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin14",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager14",        WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user14",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff14",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_admin15",          WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_manager15",        WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_user15",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cv_logoff15",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cvt_disp0",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cvt_disp1",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cvt_disp2",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cvt_disp3",           WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};
#endif

gint _websvr_set_covert_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMCOVERT    camcovert[WEB_NUM_VIDEO_CH];
    gchar  buf[256];
    gint   ch, i;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_COVERT, sizeof(camcovert) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    for ( ch = 0; ch < WEB_NUM_VIDEO_CH; ch++ )
    {
        memset(buf, 0, sizeof(buf));
        snprintf(buf, sizeof(buf), "cv_admin%d", ch);
        camcovert[ch].cv_admin = websvr_get_int(field, buf);

        snprintf(buf, sizeof(buf), "cv_manager%d", ch);
        camcovert[ch].cv_manager = websvr_get_int(field, buf);

        snprintf(buf, sizeof(buf), "cv_user%d", ch);
        camcovert[ch].cv_user = websvr_get_int(field, buf);

        snprintf(buf, sizeof(buf), "cv_logoff%d", ch);
        camcovert[ch].cv_logoff = websvr_get_int(field, buf);
    }

    camcovert[0].cvt_disp = 0;

#if defined(_HDI_0412) || defined(_HDY_0818) || defined(_HDY_1618)
    // TODO: cvt_disp
#else
    for( i=0 ; i < 4 ; i++ ) {
      snprintf(buf, sizeof(buf), "cvt_disp%d", i);
      if( websvr_get_int(field, buf) ) {
        camcovert[0].cvt_disp |= ( 1 << i );
      }
    }
#endif

    memcpy(packet->data, camcovert, sizeof(camcovert));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_covert_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMCOVERT    camcovert[WEB_NUM_VIDEO_CH];
    gint ch, i;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input covert data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&camcovert, 0, sizeof(camcovert) );
    memcpy(&camcovert, packet->data, sizeof(camcovert) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        websvr_print_field("cv_admin%d", ch, "%d", camcovert[ch].cv_admin);
        websvr_print_field("cv_manager%d", ch, "%d", camcovert[ch].cv_manager);
        websvr_print_field("cv_user%d", ch, "%d", camcovert[ch].cv_user);
        websvr_print_field("cv_logoff%d", ch, "%d", camcovert[ch].cv_logoff);
    }

    for( i=0 ; i < 4 ; i++ ) {
      if( camcovert[0].cvt_disp & ( 1 << i ) ) {
        websvr_print_field("cvt_disp%d", i, "%d", 1);
      } else {
        websvr_print_field("cvt_disp%d", i, "%d", 0);
      }
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_covert_proc = {
    .field          = websvr_set_covert,
    .func_make      = _websvr_set_covert_make_proc,
    .func_output    = _websvr_set_covert_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

/*-----------------------------------------------------------------------------
 *  CAMERA -> MOTION
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_set_cam_motion_act[] =
{
    {"act1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act3",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act4",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect3",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect4",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
#if WEB_NUM_VIDEO_CH >= 8
    {"act5",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act6",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act7",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act8",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect5",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect6",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect7",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect8",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
#endif
#if WEB_NUM_VIDEO_CH == 16
    {"act9",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act10",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act11",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act12",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act13",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act14",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act15",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act16",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect9",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect10",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect11",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect12",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect13",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect14",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect15",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect16",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
#endif
    {NULL,}
};

gint _websvr_set_cam_motion_act_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_MOTION_ACT motion;
    int                   i;
    char                  buf[20];

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_MOTION_ACT, sizeof(WEBSVR_CAM_MOTION_ACT) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&motion, 0, sizeof(WEBSVR_CAM_MOTION_ACT));

    for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "act%d", i+1);
      motion.act[i] = websvr_get_int(field, buf);
      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "detect%d", i+1);
      motion.detect[i] = websvr_get_int(field, buf);
    }

    memcpy(packet->data, &motion, sizeof(WEBSVR_CAM_MOTION_ACT));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_motion_act_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    int               i;
    WEBSVR_CAM_MOTION_ACT motion;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&motion, 0, sizeof(WEBSVR_CAM_MOTION_ACT) );
    memcpy(&motion, packet->data, sizeof(WEBSVR_CAM_MOTION_ACT) );

    for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
      websvr_print_field("act%d", i+1, "%d", motion.act[i]);
      websvr_print_field("detect%d", i+1, "%d", motion.detect[i]);
    }


    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_motion_act_proc = {
    .field = websvr_set_cam_motion_act,
    .func_make = _websvr_set_cam_motion_act_make_proc,
    .func_output =   _websvr_set_cam_motion_act_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_cam_motion_act[] =
{
    {NULL,}
};

gint _websvr_get_cam_motion_act_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_MOTION_ACT, sizeof(unsigned char) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_motion_act_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_MOTION_ACT motion;
    int i;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&motion, 0, sizeof(WEBSVR_CAM_MOTION_ACT) );
    memcpy(&motion, packet->data, sizeof(WEBSVR_CAM_MOTION_ACT) );

    for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
      websvr_print_field("act%d", i+1, "%d", motion.act[i]);
      websvr_print_field("detect%d", i+1, "%d", motion.detect[i]);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_motion_act_proc = {
    .field          = websvr_get_cam_motion_act,
    .func_make      = _websvr_get_cam_motion_act_make_proc,
    .func_output    = _websvr_get_cam_motion_act_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_cam_motion[] =
{
    {"chno",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act",         WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"sense_d",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"sense_n",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
#if WEB_MODEL_TYPE != UTM2G
    {"mini_d",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 96, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"mini_n",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 96, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"interval",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  1, 100, 0,     WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
#endif
    {"area",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  396, 2400, 0,  WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"time_start",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 23, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"time_end",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 23, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"interval",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  1, 100, 0,     WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},

#if WEB_MODEL_TYPE != UTM2G
    {"rectCnt",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r0x1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r0y1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r0x2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r0y2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r1x1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r1y1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r1x2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r1y2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r2x1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r2y1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r2x2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r2y2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r3x1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r3y1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r3x2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r3y2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r4x1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r4y1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r4x2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r4y2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r5x1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r5y1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r5x2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r5y2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r6x1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r6y1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r6x2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r6y2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r7x1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r7y1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r7x2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r7y2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r8x1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r8y1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r8x2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r8y2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r9x1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r9y1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r9x2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"r9y2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
#endif
    {NULL,}
};

gint _websvr_set_cam_motion_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_MOTION motion;
    int               i;
    char              buf[20];

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_MOTION, sizeof(WEBSVR_CAM_MOTION) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&motion, 0, sizeof(WEBSVR_CAM_MOTION));

    motion.ch = websvr_get_int(field, "chno");
    motion.act = websvr_get_int(field, "act");
    motion.detect = websvr_get_int(field, "detect");
    motion.sense_d = websvr_get_int(field, "sense_d");
    motion.sense_n = websvr_get_int(field, "sense_n");
#if WEB_MODEL_TYPE != UTM2G
    motion.mini_d = websvr_get_int(field, "mini_d");
    motion.mini_n = websvr_get_int(field, "mini_n");
    motion.interval = websvr_get_int(field, "interval");

#endif
    snprintf(motion.area, sizeof(motion.area), websvr_get_str(field, "area"));

    motion.time_start = websvr_get_int(field, "time_start");
    motion.time_end = websvr_get_int(field, "time_end");

#if WEB_MODEL_TYPE != UTM2G
    // motion rectangular layer
    motion.rectCnt = websvr_get_int(field, "rectCnt");

    for( i=0 ; i < MAX_RECT_LAYER ; i++ ) {
      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "r%dx1", i);
      motion.rect[i].x1 = websvr_get_int(field, buf);
      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "r%dy1", i);
      motion.rect[i].y1 = websvr_get_int(field, buf);
      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "r%dx2", i);
      motion.rect[i].x2 = websvr_get_int(field, buf);
      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "r%dy2", i);
      motion.rect[i].y2 = websvr_get_int(field, buf);
    }
#endif

    memcpy(packet->data, &motion, sizeof(WEBSVR_CAM_MOTION));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_motion_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    int               i;
    WEBSVR_CAM_MOTION motion;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&motion, 0, sizeof(WEBSVR_CAM_MOTION) );
    memcpy(&motion, packet->data, sizeof(WEBSVR_CAM_MOTION) );

    websvr_print_field("chno", -1, "%d", motion.ch);
    websvr_print_field("act", -1, "%d", motion.act);
    websvr_print_field("detect", -1, "%d", motion.detect);
    websvr_print_field("sense_d", -1, "%d", motion.sense_d);
    websvr_print_field("sense_n", -1, "%d", motion.sense_n);
#if WEB_MODEL_TYPE != UTM2G
    websvr_print_field("mini_d", -1, "%d", motion.mini_d);
    websvr_print_field("mini_n", -1, "%d", motion.mini_n);
    websvr_print_field("interval", -1, "%d", motion.interval);
#endif
    //websvr_print_field("sensitivity", -1, "%d", motion.sensitivity);
    websvr_print_field("area", -1, "%s", motion.area);

    websvr_print_field("time_start", -1, "%d", motion.time_start);
    websvr_print_field("time_end", -1, "%d", motion.time_end);

#if WEB_MODEL_TYPE != UTM2G
    // motion rectangular layer
    websvr_print_field("rectCnt", -1, "%d", motion.rectCnt);

    for( i=0 ; i < MAX_RECT_LAYER ; i++ ) {
      websvr_print_field("r%dx1",i, "%d", motion.rect[i].x1);
      websvr_print_field("r%dy1",i, "%d", motion.rect[i].y1);
      websvr_print_field("r%dx2",i, "%d", motion.rect[i].x2);
      websvr_print_field("r%dy2",i, "%d", motion.rect[i].y2);
    }

#endif
    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_motion_proc = {
    .field = websvr_set_cam_motion,
    .func_make = _websvr_set_cam_motion_make_proc,
    .func_output =   _websvr_set_cam_motion_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_cam_motion[] =
{
    {"chno",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};

gint _websvr_get_cam_motion_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    unsigned char chno;

    if (websvr_make_header(packet, WEBSVR_FIELD_GET_MOTION, sizeof(unsigned char) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }
    chno = websvr_get_int(field, "chno");

    memcpy(packet->data, &chno, sizeof(unsigned char));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_motion_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_MOTION motion;
    int i;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&motion, 0, sizeof(WEBSVR_CAM_MOTION) );
    memcpy(&motion, packet->data, sizeof(WEBSVR_CAM_MOTION) );

    websvr_print_field("chno", -1, "%d", motion.ch);
    websvr_print_field("act", -1, "%d", motion.act);
    websvr_print_field("detect", -1, "%d", motion.detect);
    websvr_print_field("sense_d", -1, "%d", motion.sense_d);
    websvr_print_field("sense_n", -1, "%d", motion.sense_n);
#if WEB_MODEL_TYPE != UTM2G
    websvr_print_field("mini_d", -1, "%d", motion.mini_d);
    websvr_print_field("mini_n", -1, "%d", motion.mini_n);
    websvr_print_field("interval", -1, "%d", motion.interval);
#endif
    //websvr_print_field("sensitivity", -1, "%d", motion.sensitivity);
    websvr_print_field("area", -1, "%s", motion.area);

    websvr_print_field("time_start", -1, "%d", motion.time_start);
    websvr_print_field("time_end", -1, "%d", motion.time_end);

#if WEB_MODEL_TYPE != UTM2G
    // motion rectangular layer
    websvr_print_field("rectCnt", -1, "%d", motion.rectCnt);

    for( i=0 ; i < MAX_RECT_LAYER ; i++ ) {
      websvr_print_field("r%dx1",i, "%d", motion.rect[i].x1);
      websvr_print_field("r%dy1",i, "%d", motion.rect[i].y1);
      websvr_print_field("r%dx2",i, "%d", motion.rect[i].x2);
      websvr_print_field("r%dy2",i, "%d", motion.rect[i].y2);
    }

#endif
    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_motion_proc = {
    .field          = websvr_get_cam_motion,
    .func_make      = _websvr_get_cam_motion_make_proc,
    .func_output    = _websvr_get_cam_motion_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_cam_motion_dvr[] =
{
    {"chno",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act",         WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"detect",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"sense_d",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"sense_n",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
#if WEB_MODEL_TYPE != UTM2G
    {"spatial_d",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"spatial_n",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"temporal_d",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"temporal_n",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"velocity_d",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"velocity_n",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
#endif
    {"area",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  396, 2400, 0,   WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"time_start",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 23, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"time_end",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 23, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},

    {NULL,}
};

gint _websvr_set_cam_motion_dvr_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_MOTION_DVR motion;
    int               i;
    char              buf[20];

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_MOTION_DVR, sizeof(WEBSVR_CAM_MOTION_DVR) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&motion, 0, sizeof(WEBSVR_CAM_MOTION_DVR));

    motion.ch = websvr_get_int(field, "chno");
    motion.act = websvr_get_int(field, "act");
    motion.detect = websvr_get_int(field, "detect");
    motion.sense_d = websvr_get_int(field, "sense_d");
    motion.sense_n = websvr_get_int(field, "sense_n");
#if WEB_MODEL_TYPE != UTM2G
    motion.spatial_d = websvr_get_int(field, "spatial_d");
    motion.spatial_n = websvr_get_int(field, "spatial_n");
    motion.temporal_d = websvr_get_int(field, "temporal_d");
    motion.temporal_n = websvr_get_int(field, "temporal_n");
    motion.velocity_d = websvr_get_int(field, "velocity_d");
    motion.velocity_n = websvr_get_int(field, "velocity_n");
#endif
    snprintf(motion.area, sizeof(motion.area), websvr_get_str(field, "area"));

    motion.time_start = websvr_get_int(field, "time_start");
    motion.time_end = websvr_get_int(field, "time_end");

    memcpy(packet->data, &motion, sizeof(WEBSVR_CAM_MOTION_DVR));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_motion_dvr_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    int               i;
    WEBSVR_CAM_MOTION_DVR motion;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&motion, 0, sizeof(WEBSVR_CAM_MOTION_DVR) );
    memcpy(&motion, packet->data, sizeof(WEBSVR_CAM_MOTION_DVR) );

    websvr_print_field("chno", -1, "%d", motion.ch);
    websvr_print_field("act", -1, "%d", motion.act);
    websvr_print_field("detect", -1, "%d", motion.detect);
    websvr_print_field("sense_d", -1, "%d", motion.sense_d);
    websvr_print_field("sense_n", -1, "%d", motion.sense_n);
#if WEB_MODEL_TYPE != UTM2G
    websvr_print_field("spatial_d", -1, "%d", motion.spatial_d);
    websvr_print_field("spatial_n", -1, "%d", motion.spatial_n);
    websvr_print_field("temporal_d", -1, "%d", motion.temporal_d);
    websvr_print_field("temporal_n", -1, "%d", motion.temporal_n);
    websvr_print_field("velocity_d", -1, "%d", motion.velocity_d);
    websvr_print_field("velocity_n", -1, "%d", motion.velocity_n);
#endif
    websvr_print_field("area", -1, "%s", motion.area);

    websvr_print_field("time_start", -1, "%d", motion.time_start);
    websvr_print_field("time_end", -1, "%d", motion.time_end);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_motion_dvr_proc = {
    .field = websvr_set_cam_motion_dvr,
    .func_make = _websvr_set_cam_motion_dvr_make_proc,
    .func_output =   _websvr_set_cam_motion_dvr_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_cam_motion_dvr[] =
{
    {"chno",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};

gint _websvr_get_cam_motion_dvr_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    unsigned char chno;

    if (websvr_make_header(packet, WEBSVR_FIELD_GET_MOTION_DVR, sizeof(unsigned char) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }
    chno = websvr_get_int(field, "chno");

    memcpy(packet->data, &chno, sizeof(unsigned char));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_motion_dvr_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_MOTION_DVR motion;
    int i;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&motion, 0, sizeof(WEBSVR_CAM_MOTION_DVR) );
    memcpy(&motion, packet->data, sizeof(WEBSVR_CAM_MOTION_DVR) );

    websvr_print_field("chno", -1, "%d", motion.ch);
    websvr_print_field("act", -1, "%d", motion.act);
    websvr_print_field("detect", -1, "%d", motion.detect);
    websvr_print_field("sense_d", -1, "%d", motion.sense_d);
    websvr_print_field("sense_n", -1, "%d", motion.sense_n);
#if WEB_MODEL_TYPE != UTM2G
    websvr_print_field("spatial_d", -1, "%d", motion.spatial_d);
    websvr_print_field("spatial_n", -1, "%d", motion.spatial_n);
    websvr_print_field("temporal_d", -1, "%d", motion.temporal_d);
    websvr_print_field("temporal_n", -1, "%d", motion.temporal_n);
    websvr_print_field("velocity_d", -1, "%d", motion.velocity_d);
    websvr_print_field("velocity_n", -1, "%d", motion.velocity_n);
#endif
    websvr_print_field("area", -1, "%s", motion.area);

    websvr_print_field("time_start", -1, "%d", motion.time_start);
    websvr_print_field("time_end", -1, "%d", motion.time_end);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_motion_dvr_proc = {
    .field          = websvr_get_cam_motion_dvr,
    .func_make      = _websvr_get_cam_motion_dvr_make_proc,
    .func_output    = _websvr_get_cam_motion_dvr_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_audio[] =
{
    {NULL,}
};

gint _websvr_get_audio_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_AUDIO, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_audio_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    gchar audio[WEB_NUM_VIDEO_CH];
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input audio data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&audio, 0, sizeof(audio) );
    memcpy(&audio, packet->data, sizeof(audio) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        //websvr_print_field("audio%d", ch, "%d", audio[ch]);
        websvr_print_field("audio%d", ch, "%d", ch);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_audio_proc = {
    .field = websvr_get_audio,
    .func_make = _websvr_get_audio_make_proc,
    .func_output =   _websvr_get_audio_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
#if WEB_NUM_VIDEO_CH == 4
WEBSVR_FIELD websvr_set_audio[] =
{
    {"audio0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};
#elif WEB_NUM_VIDEO_CH == 8
WEBSVR_FIELD websvr_set_audio[] =
{
    {"audio0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};
#else
WEBSVR_FIELD websvr_set_audio[] =
{
    {"audio0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio8",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio9",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio10",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio11",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio12",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio13",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio14",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"audio15",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};
#endif

gint _websvr_set_audio_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    gchar audio[WEB_NUM_VIDEO_CH];
    gchar  buff[256];
    gint   ch;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_AUDIO, sizeof(audio) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "audio%d", ch);
        audio[ch] = websvr_get_int(field, buff);
    }

    memcpy(packet->data, audio, sizeof(audio));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_audio_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    gchar audio[WEB_NUM_VIDEO_CH];
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input audio data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&audio, 0, sizeof(audio) );
    memcpy(&audio, packet->data, sizeof(audio) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        websvr_print_field("audio%d", ch, "%d", audio[ch]);
    }
    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_audio_proc = {
    .field = websvr_set_audio,
    .func_make = _websvr_set_audio_make_proc,
    .func_output =   _websvr_set_audio_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_ptz[] =
{
    {NULL,}
};

gint _websvr_get_ptz_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_PTZ, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_ptz_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMPTZ camptz;
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input color data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&camptz, 0, sizeof(camptz) );
    memcpy(&camptz, packet->data, sizeof(WEBSVR_CAMPTZ) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
#if DVR_TYPE == DVR_TYPE_NVR
        websvr_print_field("rs485_%d",   ch, "%d", camptz.ptz[ch].rs485);
#endif
        websvr_print_field("address%d",  ch, "%d", camptz.ptz[ch].address);
        websvr_print_field("protocol%d", ch, "%s", camptz.ptz[ch].protocol);
        websvr_print_field("baudrate%d", ch, "%d", camptz.ptz[ch].baudrate);
    }

    websvr_print_field("prtlstcnt", -1, "%d",camptz.prtlstcnt);

    for (ch = 0; ch < camptz.prtlstcnt; ch++)
    {
        websvr_print_field("prtlst%d", ch, "%s", camptz.prtlst[ch]);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_ptz_proc = {
    .field = websvr_get_ptz,
    .func_make = _websvr_get_ptz_make_proc,
    .func_output =   _websvr_get_ptz_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_ptz[] =
{
#if DVR_TYPE == DVR_TYPE_NVR
    {"rs485_0",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rs485_1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rs485_2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rs485_3",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
#endif
    {"address0",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"address1",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"address2",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"address3",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol0",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol1",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol2",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol3",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate0",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate1",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate2",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate3",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
#if WEB_NUM_VIDEO_CH >= 8
#if DVR_TYPE == DVR_TYPE_NVR
    {"rs485_4",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rs485_5",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rs485_6",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rs485_7",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
#endif
    {"address4",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"address5",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"address6",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"address7",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol4",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol5",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol6",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol7",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate4",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate5",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate6",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate7",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
#endif
#if WEB_NUM_VIDEO_CH == 16
#if DVR_TYPE == DVR_TYPE_NVR
    {"rs485_8",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rs485_9",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rs485_10",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rs485_11",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rs485_12",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rs485_13",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rs485_14",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rs485_15",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,      0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
#endif
    {"address8",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"address9",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"address10",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"address11",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"address12",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"address13",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"address14",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"address15",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 256,    0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol8",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol9",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol10",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol11",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol12",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol13",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol14",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"protocol15",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 13,     0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate8",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate9",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate10",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate11",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate12",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate13",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate14",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"baudrate15",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
# endif
    {NULL,}
};

gint _websvr_set_ptz_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMPTZ camptz;
    char buff[125];
    gint ch;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_PTZ, sizeof(WEBSVR_CAMPTZ) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&camptz, 0, sizeof(WEBSVR_CAMPTZ));

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
#if DVR_TYPE == DVR_TYPE_NVR
        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "rs485_%d", ch);
        camptz.ptz[ch].rs485 = websvr_get_int(field, buff);
#endif
        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "address%d", ch);
        camptz.ptz[ch].address = websvr_get_int(field, buff);
        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "protocol%d", ch);
        snprintf(camptz.ptz[ch].protocol, sizeof(camptz.ptz[ch].protocol), "%s", websvr_get_str(field, buff));
        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "baudrate%d", ch);
        camptz.ptz[ch].baudrate = websvr_get_int(field, buff);
    }
    memcpy(packet->data, &camptz, sizeof(WEBSVR_CAMPTZ));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_ptz_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMPTZ camptz;
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input color data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&camptz, 0, sizeof(camptz) );
    memcpy(&camptz, packet->data, sizeof(WEBSVR_CAMPTZ) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
#if DVR_TYPE == DVR_TYPE_NVR
        websvr_print_field("rs485_%d", ch, "%d", camptz.ptz[ch].rs485);
#endif
        websvr_print_field("address%d", ch, "%d", camptz.ptz[ch].address);
        websvr_print_field("protocol%d", ch, "%s", camptz.ptz[ch].protocol);
        websvr_print_field("baudrate%d", ch, "%d", camptz.ptz[ch].baudrate);
    }

    websvr_print_field("prtlstcnt", -1, "%d",camptz.prtlstcnt);

    for (ch = 0; ch < camptz.prtlstcnt; ch++)
    {
        websvr_print_field("prtlst%d", ch, "%s", camptz.prtlst[ch]);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_ptz_proc = {
    .field = websvr_set_ptz,
    .func_make = _websvr_set_ptz_make_proc,
    .func_output =   _websvr_set_ptz_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};


/*-----------------------------------------------------------------------------
 *  GET CAMERA PROFILE
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_cam_profile[] =
{
    {NULL,}
};

gint _websvr_get_cam_profile_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAMPROFILE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_profile_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_PROFILE profile[WEB_NUM_VIDEO_CH];
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input color data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&profile, 0, sizeof(profile) );
    memcpy(&profile, packet->data, sizeof(profile) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        websvr_print_field("conn%d", ch, "%d", profile[ch].connected);

        websvr_print_field("resolcapa%d", ch, "%s", profile[ch].resol.capa);
        websvr_print_field("resolcur%d", ch, "%s", profile[ch].resol.cur);
        websvr_print_field("fpscapa%d", ch, "%s", profile[ch].fps.capa);
        websvr_print_field("fps2capa%d", ch, "%s", profile[ch].fps2.capa);
        websvr_print_field("fpscur%d", ch, "%s", profile[ch].fps.cur);
        websvr_print_field("fps2cur%d", ch, "%s", profile[ch].fps2.cur);

        websvr_print_field("audin%d", ch, "%d", profile[ch].audio_in);
        websvr_print_field("audout%d", ch, "%d", profile[ch].audio_out);
        websvr_print_field("arin%d", ch, "%d", profile[ch].alarm_in);
        websvr_print_field("arout%d", ch, "%d", profile[ch].alarm_out);

    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_profile_proc = {
    .field          = websvr_get_cam_profile,
    .func_make      = _websvr_get_cam_profile_make_proc,
    .func_output    = _websvr_get_cam_profile_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

/*-----------------------------------------------------------------------------
 *  CAMERA MOTION PROFILE
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_cam_motion_profile[] =
{
    {"chno",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};

gint _websvr_get_cam_motion_profile_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAM_MOTION_PROFILE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_motion_profile_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_MOTION_PROFILE profile[WEB_NUM_VIDEO_CH];
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input color data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&profile, 0, sizeof(profile) );
    memcpy(&profile, packet->data, sizeof(profile) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        websvr_print_field("conn%d", ch, "%d", profile[ch].connected);

        websvr_print_field("cam_sensmin%d", ch, "%d", profile[ch].sensitivity_min);
        websvr_print_field("cam_sensmax%d", ch, "%d", profile[ch].sensitivity_max);
        websvr_print_field("cam_blockw%d", ch, "%d", profile[ch].block_width);
        websvr_print_field("cam_blockh%d", ch, "%d", profile[ch].block_height);
        websvr_print_field("cam_bl_min%d", ch, "%d", profile[ch].min_block);
        websvr_print_field("cam_bl_num%d", ch, "%d", profile[ch].num_blocks);
        websvr_print_field("cam_area_method%d", ch, "%d", profile[ch].area_method);
        websvr_print_field("cam_rect_num%d", ch, "%d", profile[ch].rect_num);
        websvr_print_field("cam_is_itx_cam%d", ch, "%d", profile[ch].is_itx_cam);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_motion_profile_proc = {
    .field          = websvr_get_cam_motion_profile,
    .func_make      = _websvr_get_cam_motion_profile_make_proc,
    .func_output    = _websvr_get_cam_motion_profile_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

/*-----------------------------------------------------------------------------
 *  CAMERA -> CAMERA TYPE (HD-SDI)
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_camtype[] =
{
    {NULL,}
};

gint _websvr_get_camtype_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAMTYPE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_camtype_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMTYPE cam_type[WEB_NUM_VIDEO_CH];
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input color data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&cam_type, 0, sizeof(cam_type) );
    memcpy(&cam_type, packet->data, sizeof(cam_type) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        websvr_print_field("camtype%d", ch, "%d", cam_type[ch].type);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_camtype_proc = {
    .field          = websvr_get_camtype,
    .func_make      = _websvr_get_camtype_make_proc,
    .func_output    = _websvr_get_camtype_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

// set
WEBSVR_FIELD websvr_set_camtype[] =
{
#if WEB_NUM_VIDEO_CH == 4
    {"camtype1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 255,  0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"camtype2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 255,  0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"camtype3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 255,  0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"camtype4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 255,  0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
#endif
};

gint _websvr_set_camtype_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMTYPE cam_type[WEB_NUM_VIDEO_CH];
    gint ch;
    gchar buf[128] = {0,};

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAMTYPE, sizeof(cam_type) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(cam_type, 0, sizeof(cam_type) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        snprintf(buf, sizeof(buf), "camtype%d", ch+1);
        cam_type[ch].type = websvr_get_int(field, buf);
    }

    memcpy( packet->data, cam_type, sizeof(cam_type));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_camtype_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAMTYPE cam_type[WEB_NUM_VIDEO_CH];
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input color data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&cam_type, 0, sizeof(cam_type) );
    memcpy(&cam_type, packet->data, sizeof(cam_type) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        websvr_print_field("camtype%d", ch, "%d", cam_type[ch].type);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_camtype_proc = {
    .field = websvr_set_camtype,
    .func_make = _websvr_set_camtype_make_proc,
    .func_output =   _websvr_set_camtype_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};


/*-----------------------------------------------------------------------------
 *   Camera Advanced Setup
 *-----------------------------------------------------------------------------*/
//TODO: get_setup
WEBSVR_FIELD websvr_get_camadvanced[] =
{
	{"ch", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};

gint _websvr_get_camadvanced_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	//TODO:
	WEBSVR_CAM_ADVANCED camAdvanced;

	if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAMADVANCED, sizeof(WEBSVR_CAM_ADVANCED) ) != WEBSVR_ERR_RET_SUCCESS )
	{
		return WEBSVR_ERR_RET_INTERNAL;
	}

	memset(&camAdvanced, 0x00, sizeof(camAdvanced) );

	camAdvanced.ch = websvr_get_int(field, "ch");

	memcpy( packet->data, &camAdvanced, sizeof(WEBSVR_CAM_ADVANCED) );

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_camadvanced_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	//TODO:
	WEBSVR_CAM_ADVANCED camAdvanced;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input cam advanced data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&camAdvanced, 0, sizeof(camAdvanced) );
    memcpy(&camAdvanced, packet->data, sizeof(WEBSVR_CAM_ADVANCED) );


    websvr_print_field("ch", -1, "%d", camAdvanced.ch);
    websvr_print_field("flag", -1, "%d", camAdvanced.flag);

    websvr_print_field("sharpness", -1, "%d", camAdvanced.sharpness);
    websvr_print_field("rotate", -1, "%d", camAdvanced.rotate);
    websvr_print_field("step", -1, "%d", camAdvanced.step);


    websvr_print_field("exposure_mode", -1, "%d", camAdvanced.exposure_mode);
    websvr_print_field("agc_gain", -1, "%d", camAdvanced.agc_gain);
    websvr_print_field("eshutter_speed", -1, "%d", camAdvanced.eshutter_speed);
    websvr_print_field("slow_shutter", -1, "%d", camAdvanced.slow_shutter);
    websvr_print_field("max_agc", -1, "%d", camAdvanced.max_agc);
    websvr_print_field("iris_control", -1, "%d", camAdvanced.iris_control);
    websvr_print_field("blc_control", -1, "%d", camAdvanced.blc_control);
    websvr_print_field("day_night_mode", -1, "%d", camAdvanced.day_night_mode);
    websvr_print_field("day_night_mode_sec", -1, "%d", camAdvanced.day_night_mode_sec);

    websvr_print_field("wb_mode", -1, "%d", camAdvanced.wb_mode);
    websvr_print_field("mwb_mode", -1, "%d", camAdvanced.mwb_mode);

    websvr_print_field("cam_adv_btn_cmd", -1, "%d", camAdvanced.cam_adv_btn_cmd);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_camadvanced_proc = {
    .field = websvr_get_camadvanced,
    .func_make = _websvr_get_camadvanced_make_proc,
    .func_output =   _websvr_get_camadvanced_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

/*-----------------------------------------------------------------------------
 *   Camera Advanced Setup
 *-----------------------------------------------------------------------------*/
//TODO: set_setup

WEBSVR_FIELD websvr_set_camadvanced[] =
{
	//TODO:
    {"ch",  				WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"flag",  				WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"sharpness",  			WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rotate",  			WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"step",  				WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"exposure_mode",  		WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"agc_gain",  			WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"eshutter_speed",  	WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  4, 65535, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"slow_shutter",  		WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"max_agc",  			WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"iris_control",  		WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"blc_control",  		WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"day_night_mode", 		WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"day_night_mode_sec",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"wb_mode",  			WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mwb_mode",  			WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"cam_adv_btn_cmd",  	WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_camadvanced_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	//TODO:
	WEBSVR_CAM_ADVANCED camAdvanced;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAMADVANCED, sizeof(WEBSVR_CAM_ADVANCED) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&camAdvanced, 0x00, sizeof(camAdvanced) );

	camAdvanced.ch = websvr_get_int(field, "ch");
	camAdvanced.flag = websvr_get_int(field, "flag");

	camAdvanced.sharpness = websvr_get_int(field, "sharpness");
	camAdvanced.rotate = websvr_get_int(field, "rotate");
	camAdvanced.step = websvr_get_int(field, "step");

	camAdvanced.exposure_mode = websvr_get_int(field, "exposure_mode");
	camAdvanced.agc_gain = websvr_get_int(field, "agc_gain");
	camAdvanced.eshutter_speed = websvr_get_int(field, "eshutter_speed");
	camAdvanced.slow_shutter = websvr_get_int(field, "slow_shutter");
	camAdvanced.max_agc = websvr_get_int(field, "max_agc");
	camAdvanced.iris_control = websvr_get_int(field, "iris_control");
	camAdvanced.blc_control = websvr_get_int(field, "blc_control");
	camAdvanced.day_night_mode = websvr_get_int(field, "day_night_mode");
	camAdvanced.day_night_mode_sec = websvr_get_int(field, "day_night_mode_sec");

	camAdvanced.wb_mode = websvr_get_int(field, "wb_mode");
	camAdvanced.mwb_mode = websvr_get_int(field, "mwb_mode");
	camAdvanced.cam_adv_btn_cmd = websvr_get_int(field, "cam_adv_btn_cmd");

    memcpy( packet->data, &camAdvanced, sizeof(WEBSVR_CAM_ADVANCED) );

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_camadvanced_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	//TODO:
	WEBSVR_CAM_ADVANCED camAdvanced;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input cam advanced setting data error", __FUNCTION__);
        //return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&camAdvanced, 0, sizeof(camAdvanced) );
    memcpy(&camAdvanced, packet->data, sizeof(WEBSVR_CAM_ADVANCED) );

    // TODO:
    websvr_print_field("ch", -1, "%d", camAdvanced.ch);
    websvr_print_field("flag", -1, "%d", camAdvanced.flag);

    websvr_print_field("sharpness", -1, "%d", camAdvanced.sharpness);
    websvr_print_field("rotate", -1, "%d", camAdvanced.rotate);
    websvr_print_field("step", -1, "%d", camAdvanced.step);

    websvr_print_field("exposure_mode", -1, "%d", camAdvanced.exposure_mode);
    websvr_print_field("agc_gain", -1, "%d", camAdvanced.agc_gain);
    websvr_print_field("eshutter_speed", -1, "%d", camAdvanced.eshutter_speed);
    websvr_print_field("slow_shutter", -1, "%d", camAdvanced.slow_shutter);
    websvr_print_field("max_agc", -1, "%d", camAdvanced.max_agc);
    websvr_print_field("iris_control", -1, "%d", camAdvanced.iris_control);
    websvr_print_field("blc_control", -1, "%d", camAdvanced.blc_control);
    websvr_print_field("day_night_mode", -1, "%d", camAdvanced.day_night_mode);
    websvr_print_field("day_night_mode_sec", -1, "%d", camAdvanced.day_night_mode_sec);

    websvr_print_field("wb_mode", -1, "%d", camAdvanced.wb_mode);
    websvr_print_field("mwb_mode", -1, "%d", camAdvanced.mwb_mode);

    websvr_print_field("cam_adv_btn_cmd", -1, "%d", camAdvanced.cam_adv_btn_cmd);
    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_camadvanced_proc = {
    .field = websvr_set_camadvanced,
    .func_make = _websvr_set_camadvanced_make_proc,
    .func_output =   _websvr_set_camadvanced_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

/*-----------------------------------------------------------------------------
 *   IP camera information for Camera Advanced Setup
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_camadvanced_ipcaminfo[] =
{
	{"ch", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};

gint _websvr_get_camadvanced_ipcaminfo_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	//TODO:
	WEBSVR_CAM_ADVANCED_IPCAMINFO ipcamInfo;

	if (websvr_make_header(packet, WEBSVR_FIELD_GET_IPCAMINFORMATION, sizeof(WEBSVR_CAM_ADVANCED_IPCAMINFO) ) != WEBSVR_ERR_RET_SUCCESS )
	{
		return WEBSVR_ERR_RET_INTERNAL;
	}

	memset(&ipcamInfo, 0x00, sizeof(ipcamInfo) );

	ipcamInfo.ch = websvr_get_int(field, "ch");

	memcpy( packet->data, &ipcamInfo, sizeof(WEBSVR_CAM_ADVANCED_IPCAMINFO) );

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_camadvanced_ipcaminfo_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	//TODO:
	WEBSVR_CAM_ADVANCED_IPCAMINFO ipcamInfo;
	int i;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input cam advanced data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&ipcamInfo, 0, sizeof(ipcamInfo) );
    memcpy(&ipcamInfo, packet->data, sizeof(WEBSVR_CAM_ADVANCED_IPCAMINFO) );

    websvr_print_field("ch", -1, "%d", ipcamInfo.ch);
    websvr_print_field("model", -1, "%s", ipcamInfo.modelname);
    websvr_print_field("fw_version", -1, "%s", ipcamInfo.fwVersion);
    websvr_print_field("support", -1, "%d", ipcamInfo.support);
    websvr_print_field("rotate_enabled", -1, "%d", ipcamInfo.rotate_enabled);
    websvr_print_field("rotate_cnt", -1, "%d", ipcamInfo.rotate_cnt);
    for (i = 0; i < ipcamInfo.rotate_cnt; i++)
	{
		websvr_print_field("rotate%d_index", i, "%d", ipcamInfo.rotate[i].index);
		websvr_print_field("rotate%d_caption", i, "%s", ipcamInfo.rotate[i].caption);
		websvr_print_field("rotate%d_enable", i, "%d", ipcamInfo.rotate[i].enable_category);
		websvr_print_field("rotate%d_disable", i, "%d", ipcamInfo.rotate[i].disable_category);
	}

    websvr_print_field("step_enabled", -1, "%d", ipcamInfo.step_enabled);
    websvr_print_field("step_cnt", -1, "%d", ipcamInfo.step_cnt);
	for (i = 0; i < ipcamInfo.step_cnt; i++)
	{
		websvr_print_field("step%d_index", i, "%d", ipcamInfo.step[i].index);
		websvr_print_field("step%d_caption", i, "%s", ipcamInfo.step[i].caption);
		websvr_print_field("step%d_enable", i, "%d", ipcamInfo.step[i].enable_category);
		websvr_print_field("step%d_disable", i, "%d", ipcamInfo.step[i].disable_category);
	}

    websvr_print_field("zoom_btn_enabled", -1, "%d", ipcamInfo.zoom_btn_enabled);
    websvr_print_field("focus_btn_enabled", -1, "%d", ipcamInfo.focus_btn_enabled);
    websvr_print_field("onepush_btn_enabled", -1, "%d", ipcamInfo.onepush_btn_enabled);
    websvr_print_field("calibration_btn_enabled", -1, "%d", ipcamInfo.calibration_btn_enabled);

    websvr_print_field("sharpness_enabled", -1, "%d", ipcamInfo.sharpness_enabled);
    websvr_print_field("sharpness_min", -1, "%d", ipcamInfo.sharpness.min);
    websvr_print_field("sharpness_max", -1, "%d", ipcamInfo.sharpness.max);

    websvr_print_field("exposure_enabled", -1, "%d", ipcamInfo.exposure_enabled);
    websvr_print_field("exposure_cnt", -1, "%d", ipcamInfo.exposure_cnt);
    for (i = 0; i < ipcamInfo.exposure_cnt; i++)
    {
    	websvr_print_field("exposure%d_index", i, "%d", ipcamInfo.exposure[i].index);
    	websvr_print_field("exposure%d_caption", i, "%s", ipcamInfo.exposure[i].caption);
    	websvr_print_field("exposure%d_enable", i, "%d", ipcamInfo.exposure[i].enable_category);
    	websvr_print_field("exposure%d_disable", i, "%d", ipcamInfo.exposure[i].disable_category);
    }

    websvr_print_field("agc_gain_min", -1, "%d", ipcamInfo.agc_gain.min);
    websvr_print_field("agc_gain_max", -1, "%d", ipcamInfo.agc_gain.max);
    websvr_print_field("eshutter_speed_min", -1, "%d", ipcamInfo.eshutter_speed.min);
    websvr_print_field("eshutter_speed_max", -1, "%d", ipcamInfo.eshutter_speed.max);

    websvr_print_field("slow_shutter_cnt", -1, "%d", ipcamInfo.slow_shutter_cnt);
    for (i = 0; i < ipcamInfo.slow_shutter_cnt; i++)
	{
    	websvr_print_field("slow_shutter%d_index", i, "%d", ipcamInfo.slow_shutter[i].index);
    	websvr_print_field("slow_shutter%d_caption", i, "%s", ipcamInfo.slow_shutter[i].caption);
    	websvr_print_field("slow_shutter%d_enable", i, "%d", ipcamInfo.slow_shutter[i].enable_category);
    	websvr_print_field("slow_shutter%d_disable", i, "%d", ipcamInfo.slow_shutter[i].disable_category);
    }
    websvr_print_field("max_agc_cnt", -1, "%d", ipcamInfo.max_agc_cnt);
    for (i = 0; i < ipcamInfo.max_agc_cnt; i++)
	{
    	websvr_print_field("max_agc%d_index", i, "%d", ipcamInfo.max_agc[i].index);
    	websvr_print_field("max_agc%d_caption", i, "%s", ipcamInfo.max_agc[i].caption);
    	websvr_print_field("max_agc%d_enable", i, "%d", ipcamInfo.max_agc[i].enable_category);
    	websvr_print_field("max_agc%d_disable", i, "%d", ipcamInfo.max_agc[i].disable_category);
    }
    websvr_print_field("iris_control_cnt", -1, "%d", ipcamInfo.iris_control_cnt);
    for (i = 0; i < ipcamInfo.iris_control_cnt; i++)
	{
    	websvr_print_field("iris_control%d_index", i, "%d", ipcamInfo.iris_control[i].index);
    	websvr_print_field("iris_control%d_caption", i, "%s", ipcamInfo.iris_control[i].caption);
    	websvr_print_field("iris_control%d_enable", i, "%d", ipcamInfo.iris_control[i].enable_category);
    	websvr_print_field("iris_control%d_disable", i, "%d", ipcamInfo.iris_control[i].disable_category);
    }
    websvr_print_field("blc_control_cnt", -1, "%d", ipcamInfo.blc_control_cnt);
    for (i = 0; i < ipcamInfo.blc_control_cnt; i++)
	{
    	websvr_print_field("blc_control%d_index", i, "%d", ipcamInfo.blc_control[i].index);
    	websvr_print_field("blc_control%d_caption", i, "%s", ipcamInfo.blc_control[i].caption);
    	websvr_print_field("blc_control%d_enable", i, "%d", ipcamInfo.blc_control[i].enable_category);
    	websvr_print_field("blc_control%d_disable", i, "%d", ipcamInfo.blc_control[i].disable_category);
    }
    websvr_print_field("day_night_mode_enabled", -1, "%d", ipcamInfo.day_night_mode_enabled);
    websvr_print_field("day_night_mode_cnt", -1, "%d", ipcamInfo.day_night_mode_cnt);
    for (i = 0; i < ipcamInfo.day_night_mode_cnt; i++)
	{
    	websvr_print_field("day_night_mode%d_index", i, "%d", ipcamInfo.day_night_mode[i].index);
		websvr_print_field("day_night_mode%d_caption", i, "%s", ipcamInfo.day_night_mode[i].caption);
		websvr_print_field("day_night_mode%d_enable", i, "%d", ipcamInfo.day_night_mode[i].enable_category);
		websvr_print_field("day_night_mode%d_disable", i, "%d", ipcamInfo.day_night_mode[i].disable_category);
    }
    websvr_print_field("day_night_mode_sec_cnt", -1, "%d", ipcamInfo.day_night_mode_sec_cnt);
    for (i = 0; i < ipcamInfo.day_night_mode_sec_cnt; i++)
	{
    	websvr_print_field("day_night_mode_sec%d_index", i, "%d", ipcamInfo.day_night_mode_sec[i].index);
    	websvr_print_field("day_night_mode_sec%d_caption", i, "%s", ipcamInfo.day_night_mode_sec[i].caption);
    	websvr_print_field("day_night_mode_sec%d_enable", i, "%d", ipcamInfo.day_night_mode_sec[i].enable_category);
    	websvr_print_field("day_night_mode_sec%d_disable", i, "%d", ipcamInfo.day_night_mode_sec[i].disable_category);
    }

    websvr_print_field("wb_mode_enabled", -1, "%d", ipcamInfo.wb_mode_enabled);
    websvr_print_field("wb_mode_cnt", -1, "%d", ipcamInfo.wb_mode_cnt);
    for (i = 0; i < ipcamInfo.wb_mode_cnt; i++)
	{
    	websvr_print_field("wb_mode%d_index", i, "%d", ipcamInfo.wb_mode[i].index);
    	websvr_print_field("wb_mode%d_caption", i, "%s", ipcamInfo.wb_mode[i].caption);
    	websvr_print_field("wb_mode%d_enable", i, "%d", ipcamInfo.wb_mode[i].enable_category);
    	websvr_print_field("wb_mode%d_disable", i, "%d", ipcamInfo.wb_mode[i].disable_category);
    }
    websvr_print_field("mwb_mode_cnt", -1, "%d", ipcamInfo.mwb_mode_cnt);
    for (i = 0; i < ipcamInfo.mwb_mode_cnt; i++)
	{
    	websvr_print_field("mwb_mode%d_index", i, "%d", ipcamInfo.mwb_mode[i].index);
    	websvr_print_field("mwb_mode%d_caption", i, "%s", ipcamInfo.mwb_mode[i].caption);
    	websvr_print_field("mwb_mode%d_enable", i, "%d", ipcamInfo.mwb_mode[i].enable_category);
    	websvr_print_field("mwb_mode%d_disable", i, "%d", ipcamInfo.mwb_mode[i].disable_category);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}


WEBSVR_PROC websvr_get_camadvanced_ipcaminfo_proc = {
	.field = websvr_get_camadvanced_ipcaminfo,
	.func_make = _websvr_get_camadvanced_ipcaminfo_make_proc,
	.func_output = _websvr_get_camadvanced_ipcaminfo_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};


/*-----------------------------------------------------------------------------
 *  Camera PTZ Presets
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_cam_ptzPreset[] =
{
  {NULL,}
};

gint _websvr_get_cam_ptzPreset_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAM_PTZPRESET, sizeof(WEBSVR_CAM_PTZPRESET) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_ptzPreset_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_CAM_PTZPRESET ptzPreset[WEB_NUM_VIDEO_CH];
  int i, j;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s cam ptzreset data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&ptzPreset, 0, sizeof(ptzPreset) );
  memcpy(&ptzPreset, packet->data, sizeof(ptzPreset) );

  for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
    websvr_print_field("ch%d", i, "%d", ptzPreset[i].ch);
    websvr_print_field("pcnt%d", i, "%d", ptzPreset[i].pcnt);

    for( j=0 ; j < 16 ; j++ ) {
      char title[12] = {0,};

      snprintf(title, sizeof(title), "num%do%d", i, j);
      websvr_print_field(title, -1, "%d", ptzPreset[i].number[j]);
      snprintf(title, sizeof(title), "name%do%d", i, j);
      websvr_print_field(title, -1, "%s", ptzPreset[i].name[j]);
    }
  }

  return WEBSVR_ERR_RET_SUCCESS;
}
WEBSVR_PROC websvr_get_cam_ptzPreset_proc = {
  .field = websvr_get_cam_ptzPreset,
  .func_make = _websvr_get_cam_ptzPreset_make_proc,
  .func_output =   _websvr_get_cam_ptzPreset_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

/*-----------------------------------------------------------------------------
 *  Camera tamper detection
 *-----------------------------------------------------------------------------*/

WEBSVR_FIELD websvr_set_cam_tamperdetection[] =
{
    {"chno",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
#if WEB_MODEL_TYPE == UTM2G

    {"rebl_time_start",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 23, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rebl_time_end",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 23, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"redirect_level_d",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"redirect_level_n",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"act1",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"act2",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"act3",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"act4",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark1",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark2",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark3",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark4",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

#if WEB_NUM_VIDEO_CH >= 8
    {"act5",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"act6",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"act7",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"act8",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark5",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark6",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark7",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark8",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
#endif
#if WEB_NUM_VIDEO_CH == 16
    {"act9",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"act10",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"act11",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"act12",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"act13",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"act14",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"act15",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"act16",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark9",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark10",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark11",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark12",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark13",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark14",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark15",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"mark16",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
#endif
#else
    {"rebl_area",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 1200, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rebl_act",       WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rebl_time_start",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 23, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"rebl_time_end",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 23, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"redirect_mark",     WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"redirect_level_d",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"redirect_level_n",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"redirect_spatial_d",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"redirect_spatial_n",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"redirect_temporal_d",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"redirect_temporal_n",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"blockage_mark",    WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"blockage_level_d",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"blockage_level_n",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"blockage_spatial_d",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"blockage_spatial_n",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"blockage_temporal_d",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"blockage_temporal_n",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"defocus_act",   WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"defocus_time_start",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 23, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"defocus_time_end",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 23, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"defocus_mark",   WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"defocus_level_d",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"defocus_level_n",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"defocus_spatial_d",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"defocus_spatial_n",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"defocus_temporal_d",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"defocus_temporal_n",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 30, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
#endif
    {NULL,}
};

gint _websvr_set_cam_tamperdetection_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  //TODO:
  WEBSVR_CAM_TAMPER_DETECTION tamper;
  gint i;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_TAMPER_DETECTION, sizeof(WEBSVR_CAM_TAMPER_DETECTION) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&tamper, 0x00, sizeof(tamper) );

    tamper.ch = websvr_get_int(field, "chno");
#if WEB_MODEL_TYPE == UTM2G
    for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "act%d", i+1);
      tamper.act_ch[i] = websvr_get_int(field, buf);
      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "mark%d", i+1);
      tamper.mark_ch[i] = websvr_get_int(field, buf);
    }
    tamper.rebl_time_start = websvr_get_int(field, "rebl_time_start");
    tamper.rebl_time_end = websvr_get_int(field, "rebl_time_end");
    tamper.redirect_level_d = websvr_get_int(field, "redirect_level_d");
    tamper.redirect_level_n = websvr_get_int(field, "redirect_level_n");

#else
    snprintf(tamper.rebl_area, sizeof(tamper.rebl_area), websvr_get_str(field, "rebl_area"));
    tamper.rebl_act = websvr_get_int(field, "rebl_act");
    tamper.rebl_time_start = websvr_get_int(field, "rebl_time_start");
    tamper.rebl_time_end = websvr_get_int(field, "rebl_time_end");

    tamper.redirect_mark = websvr_get_int(field, "redirect_mark");
    tamper.redirect_level_d = websvr_get_int(field, "redirect_level_d");
    tamper.redirect_level_n = websvr_get_int(field, "redirect_level_n");
    tamper.redirect_spatial_d = websvr_get_int(field, "redirect_spatial_d");
    tamper.redirect_spatial_n = websvr_get_int(field, "redirect_spatial_n");
    tamper.redirect_temporal_d = websvr_get_int(field, "redirect_temporal_d");
    tamper.redirect_temporal_n = websvr_get_int(field, "redirect_temporal_n");

    tamper.blockage_mark = websvr_get_int(field, "blockage_mark");
    tamper.blockage_level_d = websvr_get_int(field, "blockage_level_d");
    tamper.blockage_level_n = websvr_get_int(field, "blockage_level_n");
    tamper.blockage_spatial_d = websvr_get_int(field, "blockage_spatial_d");
    tamper.blockage_spatial_n = websvr_get_int(field, "blockage_spatial_n");
    tamper.blockage_temporal_d = websvr_get_int(field, "blockage_temporal_d");
    tamper.blockage_temporal_n = websvr_get_int(field, "blockage_temporal_n");

    tamper.defocus_act = websvr_get_int(field, "defocus_act");
    tamper.defocus_time_start = websvr_get_int(field, "defocus_time_start");
    tamper.defocus_time_end = websvr_get_int(field, "defocus_time_end");
    tamper.defocus_mark = websvr_get_int(field, "defocus_mark");
    tamper.defocus_level_d = websvr_get_int(field, "defocus_level_d");
    tamper.defocus_level_n = websvr_get_int(field, "defocus_level_n");
    tamper.defocus_spatial_d = websvr_get_int(field, "defocus_spatial_d");
    tamper.defocus_spatial_n = websvr_get_int(field, "defocus_spatial_n");
    tamper.defocus_temporal_d = websvr_get_int(field, "defocus_temporal_d");
    tamper.defocus_temporal_n = websvr_get_int(field, "defocus_temporal_n");
#endif
    memcpy( packet->data, &tamper, sizeof(WEBSVR_CAM_TAMPER_DETECTION) );

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_tamperdetection_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  //TODO:
  WEBSVR_CAM_TAMPER_DETECTION tamper;
  gint i;
    if (packet->data == NULL)
    {
        websvr_err_handler("%s input cam advanced setting data error", __FUNCTION__);
        //return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&tamper, 0, sizeof(tamper) );
    memcpy(&tamper, packet->data, sizeof(WEBSVR_CAM_TAMPER_DETECTION) );

    websvr_print_field("ch", -1, "%d", tamper.ch);
#if WEB_MODEL_TYPE == UTM2G
    for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
        websvr_print_field("act%d", i+1, "%d", tamper.act_ch[i]);
        websvr_print_field("mark%d", i+1, "%d", tamper.mark_ch[i]);
    }

    websvr_print_field("rebl_time_start", -1, "%d", tamper.rebl_time_start);
    websvr_print_field("rebl_time_end", -1, "%d", tamper.rebl_time_end);
    websvr_print_field("redirect_level_d", -1, "%d", tamper.redirect_level_d);
    websvr_print_field("redirect_level_n", -1, "%d", tamper.redirect_level_n);
#else
    websvr_print_field("rebl_area", -1, "%s", tamper.rebl_area);
    websvr_print_field("rebl_act", -1, "%d", tamper.rebl_act);
    websvr_print_field("rebl_time_start", -1, "%d", tamper.rebl_time_start);
    websvr_print_field("rebl_time_end", -1, "%d", tamper.rebl_time_end);

    websvr_print_field("redirect_mark", -1, "%d", tamper.redirect_mark);
    websvr_print_field("redirect_level_d", -1, "%d", tamper.redirect_level_d);
    websvr_print_field("redirect_level_n", -1, "%d", tamper.redirect_level_n);
    websvr_print_field("redirect_spatial_d", -1, "%d", tamper.redirect_spatial_d);
    websvr_print_field("redirect_spatial_n", -1, "%d", tamper.redirect_spatial_n);
    websvr_print_field("redirect_temporal_d", -1, "%d", tamper.redirect_temporal_d);
    websvr_print_field("redirect_temporal_n", -1, "%d", tamper.redirect_temporal_n);

    websvr_print_field("blockage_mark", -1, "%d", tamper.blockage_mark);
    websvr_print_field("blockage_level_d", -1, "%d", tamper.blockage_level_d);
    websvr_print_field("blockage_level_n", -1, "%d", tamper.blockage_level_n);
    websvr_print_field("blockage_spatial_d", -1, "%d", tamper.blockage_spatial_d);
    websvr_print_field("blockage_spatial_n", -1, "%d", tamper.blockage_spatial_n);
    websvr_print_field("blockage_temporal_d", -1, "%d", tamper.blockage_temporal_d);
    websvr_print_field("blockage_temporal_n", -1, "%d", tamper.blockage_temporal_n);

    websvr_print_field("defocus_act", -1, "%d", tamper.defocus_act);
    websvr_print_field("defocus_time_start", -1, "%d", tamper.defocus_time_start);
    websvr_print_field("defocus_time_end", -1, "%d", tamper.defocus_time_end);
    websvr_print_field("defocus_mark", -1, "%d", tamper.defocus_mark);
    websvr_print_field("defocus_level_d", -1, "%d", tamper.defocus_level_d);
    websvr_print_field("defocus_level_n", -1, "%d", tamper.defocus_level_n);
    websvr_print_field("defocus_spatial_d", -1, "%d", tamper.defocus_spatial_d);
    websvr_print_field("defocus_spatial_n", -1, "%d", tamper.defocus_spatial_n);
    websvr_print_field("defocus_temporal_d", -1, "%d", tamper.defocus_temporal_d);
    websvr_print_field("defocus_temporal_n", -1, "%d", tamper.defocus_temporal_n);
#endif
    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_tamperdetection_proc = {
    .field = websvr_set_cam_tamperdetection,
    .func_make = _websvr_set_cam_tamperdetection_make_proc,
    .func_output =   _websvr_set_cam_tamperdetection_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

WEBSVR_FIELD websvr_get_cam_tamperdetection[] =
{
  {"chno", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};

gint _websvr_get_cam_tamperdetection_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  //TODO:
  WEBSVR_CAM_TAMPER_DETECTION tamper;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAM_TAMPER_DETECTION, sizeof(WEBSVR_CAM_TAMPER_DETECTION) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&tamper, 0x00, sizeof(tamper) );

  tamper.ch = websvr_get_int(field, "chno");

  memcpy( packet->data, &tamper, sizeof(WEBSVR_CAM_TAMPER_DETECTION) );

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_tamperdetection_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  //TODO:
  WEBSVR_CAM_TAMPER_DETECTION tamper;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input cam tamperdetection data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&tamper, 0, sizeof(tamper) );
    memcpy(&tamper, packet->data, sizeof(WEBSVR_CAM_TAMPER_DETECTION) );

    websvr_print_field("chno", -1, "%d", tamper.ch);
#if WEB_MODEL_TYPE == UTM2G
    for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
        websvr_print_field("act%d", i+1, "%d", tamper.act_ch[i]);
        websvr_print_field("mark%d", i+1, "%d", tamper.mark_ch[i]);
    }
    websvr_print_field("rebl_time_start", -1, "%d", tamper.rebl_time_start);
    websvr_print_field("rebl_time_end", -1, "%d", tamper.rebl_time_end);
    websvr_print_field("redirect_level_d", -1, "%d", tamper.redirect_level_d);
    websvr_print_field("redirect_level_n", -1, "%d", tamper.redirect_level_n);
#else
    websvr_print_field("rebl_area", -1, "%s", tamper.rebl_area);
    websvr_print_field("rebl_act", -1, "%d", tamper.rebl_act);
    websvr_print_field("rebl_time_start", -1, "%d", tamper.rebl_time_start);
    websvr_print_field("rebl_time_end", -1, "%d", tamper.rebl_time_end);

    websvr_print_field("redirect_mark", -1, "%d", tamper.redirect_mark);
    websvr_print_field("redirect_level_d", -1, "%d", tamper.redirect_level_d);
    websvr_print_field("redirect_level_n", -1, "%d", tamper.redirect_level_n);
    websvr_print_field("redirect_spatial_d", -1, "%d", tamper.redirect_spatial_d);
    websvr_print_field("redirect_spatial_n", -1, "%d", tamper.redirect_spatial_n);
    websvr_print_field("redirect_temporal_d", -1, "%d", tamper.redirect_temporal_d);
    websvr_print_field("redirect_temporal_n", -1, "%d", tamper.redirect_temporal_n);

    websvr_print_field("blockage_mark", -1, "%d", tamper.blockage_mark);
    websvr_print_field("blockage_level_d", -1, "%d", tamper.blockage_level_d);
    websvr_print_field("blockage_level_n", -1, "%d", tamper.blockage_level_n);
    websvr_print_field("blockage_spatial_d", -1, "%d", tamper.blockage_spatial_d);
    websvr_print_field("blockage_spatial_n", -1, "%d", tamper.blockage_spatial_n);
    websvr_print_field("blockage_temporal_d", -1, "%d", tamper.blockage_temporal_d);
    websvr_print_field("blockage_temporal_n", -1, "%d", tamper.blockage_temporal_n);

    websvr_print_field("defocus_act", -1, "%d", tamper.defocus_act);
    websvr_print_field("defocus_time_start", -1, "%d", tamper.defocus_time_start);
    websvr_print_field("defocus_time_end", -1, "%d", tamper.defocus_time_end);
    websvr_print_field("defocus_mark", -1, "%d", tamper.defocus_mark);
    websvr_print_field("defocus_level_d", -1, "%d", tamper.defocus_level_d);
    websvr_print_field("defocus_level_n", -1, "%d", tamper.defocus_level_n);
    websvr_print_field("defocus_spatial_d", -1, "%d", tamper.defocus_spatial_d);
    websvr_print_field("defocus_spatial_n", -1, "%d", tamper.defocus_spatial_n);
    websvr_print_field("defocus_temporal_d", -1, "%d", tamper.defocus_temporal_d);
    websvr_print_field("defocus_temporal_n", -1, "%d", tamper.defocus_temporal_n);
#endif
    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_tamperdetection_proc = {
    .field = websvr_get_cam_tamperdetection,
    .func_make = _websvr_get_cam_tamperdetection_make_proc,
    .func_output =   _websvr_get_cam_tamperdetection_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

/*-----------------------------------------------------------------------------
 *  Camera Compatibility websvr_get_camcompatibility_imageprofile
 *-----------------------------------------------------------------------------*/
void websvr_print_ipcam_info_option_onvif(char *field_name, WEBSVR_IPCAM_INFORMATION_OPTION_ONVIF option, int index)
{
  char buf[1000];
  if (field_name == NULL)
    return;

  //sprintf(buf, "%s%d%s\0", field_name, "_category");
  sprintf(buf, "%s%d%s", field_name, index, "_category");
  websvr_print_field(buf, -1, "%d", option.category);
  sprintf(buf, "%s%d%s", field_name, index, "_value");
  websvr_print_field(buf, -1, "%d", option.value);
  sprintf(buf, "%s%d%s", field_name, index, "_selected");
  websvr_print_field(buf, -1, "%d", option.selected);
  sprintf(buf, "%s%d%s", field_name, index, "_dependent_category");
  websvr_print_field(buf, -1, "%d", option.dependent_category);
  sprintf(buf, "%s%d%s", field_name, index, "_enable_category");
  websvr_print_field(buf, -1, "%d", option.enable_category);
  sprintf(buf, "%s%d%s", field_name, index, "_disable_category");
  websvr_print_field(buf, -1, "%d", option.disable_category);
  sprintf(buf, "%s%d%s", field_name, index, "_visible_category");
  websvr_print_field(buf, -1, "%d", option.visible_category);
  sprintf(buf, "%s%d%s", field_name, index, "_invisible_category");
  websvr_print_field(buf, -1, "%d", option.invisible_category);
  sprintf(buf, "%s%d%s", field_name, index, "_caption");
  websvr_print_field(buf, -1, "%s", option.caption);

  sprintf(buf, "%s%d%s", field_name, index, "_category_high");
  websvr_print_field(buf, -1, "%d", option.category_high);
  sprintf(buf, "%s%d%s", field_name, index, "_dependent_category_high");
  websvr_print_field(buf, -1, "%d", option.dependent_category_high);
  sprintf(buf, "%s%d%s", field_name, index, "_enable_category_high");
  websvr_print_field(buf, -1, "%d", option.enable_category_high);
  sprintf(buf, "%s%d%s", field_name, index, "_disable_category_high");
  websvr_print_field(buf, -1, "%d", option.disable_category_high);
  sprintf(buf, "%s%d%s", field_name, index, "_visible_category_high");
  websvr_print_field(buf, -1, "%d", option.visible_category_high);
  sprintf(buf, "%s%d%s", field_name, index, "_invisible_category_high");
  websvr_print_field(buf, -1, "%d", option.invisible_category_high);

  return;
}

void websvr_print_ipcam_info_option(char *field_name, WEBSVR_IPCAM_INFORMATION_OPTION option, int index)
{
  char buf[1000];
  if (field_name == NULL)
    return;

  sprintf(buf, "%s%d%s", field_name, index, "_category");
  websvr_print_field(buf, -1, "%d", option.category);
  sprintf(buf, "%s%d%s", field_name, index, "_value");
  websvr_print_field(buf, -1, "%d", option.value);
  sprintf(buf, "%s%d%s", field_name, index, "_selected");
  websvr_print_field(buf, -1, "%d", option.selected);
  sprintf(buf, "%s%d%s", field_name, index, "_dependent_category");
  websvr_print_field(buf, -1, "%d", option.dependent_category);
  sprintf(buf, "%s%d%s", field_name, index, "_enable_category");
  websvr_print_field(buf, -1, "%d", option.enable_category);
  sprintf(buf, "%s%d%s", field_name, index, "_disable_category");
  websvr_print_field(buf, -1, "%d", option.disable_category);
  sprintf(buf, "%s%d%s", field_name, index, "_caption");
  websvr_print_field(buf, -1, "%s", option.caption);

  sprintf(buf, "%s%d%s", field_name, index, "_category_high");
  websvr_print_field(buf, -1, "%d", option.category_high);
  sprintf(buf, "%s%d%s", field_name, index, "_dependent_category_high");
  websvr_print_field(buf, -1, "%d", option.dependent_category_high);
  sprintf(buf, "%s%d%s", field_name, index, "_enable_category_high");
  websvr_print_field(buf, -1, "%d", option.enable_category_high);
  sprintf(buf, "%s%d%s", field_name, index, "_disable_category_high");
  websvr_print_field(buf, -1, "%d", option.disable_category_high);
  
  return;
}

void websvr_print_ipcam_info_value(char *field_name, WEBSVR_IPCAM_INFORMATION_VALUE value)
{
  char buf[1000];

  if (field_name == NULL)
      return;

  sprintf(buf, "%s%s", field_name, "_category");
  websvr_print_field(buf, -1, "%d", value.category);
  sprintf(buf, "%s%s", field_name, "_value");
  websvr_print_field(buf, -1, "%d", value.value);
  sprintf(buf, "%s%s", field_name, "_min");
  websvr_print_field(buf, -1, "%d", value.min);
  sprintf(buf, "%s%s", field_name, "_max");
  websvr_print_field(buf, -1, "%d", value.max);
  sprintf(buf, "%s%s", field_name, "_dependent_category");
  websvr_print_field(buf, -1, "%d", value.dependent_category);

  sprintf(buf, "%s%s", field_name, "_difference");
  websvr_print_field(buf, -1, "%d", value.difference);

  sprintf(buf, "%s%s", field_name, "_category_high");
  websvr_print_field(buf, -1, "%d", value.category_high);
  sprintf(buf, "%s%s", field_name, "_dependent_category_high");
  websvr_print_field(buf, -1, "%d", value.dependent_category_high);

  return;
}

WEBSVR_FIELD websvr_get_camcompatibility_imageprofile[] =
{
    {"ch", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};

gint _websvr_get_camcompatibility_imageprofile_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_CAM_COMPATIBILITY_IMAGE_PROFILE profile;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAMCOMPATIBILITY_IMAGE, sizeof(WEBSVR_CAM_COMPATIBILITY_IMAGE_PROFILE) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&profile, 0x00, sizeof(profile) );

  profile.ch = websvr_get_int(field, "ch");

  memcpy( packet->data, &profile, sizeof(WEBSVR_CAM_COMPATIBILITY_IMAGE_PROFILE) );

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_camcompatibility_imageprofile_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_CAM_COMPATIBILITY_IMAGE_PROFILE profile;
  int i;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam advanced data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&profile, 0, sizeof(profile) );
  memcpy(&profile, packet->data, sizeof(WEBSVR_CAM_COMPATIBILITY_IMAGE_PROFILE) );

  websvr_print_field("ch", -1, "%d", profile.ch);
  websvr_print_field("model", -1, "%s", profile.model);
  websvr_print_field("onvif_support", -1, "%d", profile.onvif_support);
  websvr_print_field("supported_image", -1, "%d", profile.supported_image);
  websvr_print_field("supported_image_high", -1, "%d", profile.supported_image_high);

  websvr_print_ipcam_info_value("brightness", profile.brightness);
  websvr_print_ipcam_info_value("contrast", profile.contrast);
  websvr_print_ipcam_info_value("sharpness", profile.sharpness);
  websvr_print_ipcam_info_value("color", profile.color);
  websvr_print_ipcam_info_value("tint", profile.tint);

  websvr_print_field("mirror_cnt", -1, "%d", profile.mirror_cnt);
  for (i = 0; i < profile.mirror_cnt; i++)
    websvr_print_ipcam_info_option_onvif("mirror", profile.mirror[i], i);

  websvr_print_field("focus_cnt", -1, "%d", profile.focus_cnt);
  for (i = 0; i < profile.focus_cnt; i++)
    websvr_print_ipcam_info_option_onvif("focus", profile.focus[i], i);
  websvr_print_ipcam_info_value("defaultspeed", profile.defaultspeed);
  websvr_print_ipcam_info_value("nearlimit", profile.nearlimit);
  websvr_print_ipcam_info_value("farlimit", profile.farlimit);
  websvr_print_ipcam_info_value("abposition", profile.abposition);
  websvr_print_ipcam_info_value("abspeed", profile.abspeed);
  websvr_print_ipcam_info_value("redistance", profile.redistance);
  websvr_print_ipcam_info_value("respeed", profile.respeed);
  websvr_print_ipcam_info_value("cospeed", profile.cospeed);

  websvr_print_field("wb_cnt", -1, "%d", profile.wb_cnt);
  for (i = 0; i < profile.wb_cnt; i++)
    websvr_print_ipcam_info_option_onvif("wb", profile.wb[i], i);
  websvr_print_ipcam_info_value("crgain", profile.crgain);
  websvr_print_ipcam_info_value("cbgain", profile.cbgain);

  websvr_print_field("mwb_cnt", -1, "%d", profile.mwb_cnt);
  for (i = 0; i < profile.mwb_cnt; i++)
    websvr_print_ipcam_info_option_onvif("mwb", profile.mwb[i], i);

  websvr_print_field("focus_limit_cnt", -1, "%d", profile.focus_limit_cnt);
  for (i = 0; i < profile.focus_limit_cnt; i++)
    websvr_print_ipcam_info_option_onvif("focus_limit", profile.focus_limit[i], i);

  websvr_print_field("stabilizer_cnt", -1, "%d", profile.stabilizer_cnt);
  for (i = 0; i < profile.stabilizer_cnt; i++)
    websvr_print_ipcam_info_option_onvif("stabilizer", profile.stabilizer[i], i);

  websvr_print_field("ir_correction_cnt", -1, "%d", profile.ir_correction_cnt);
  for (i = 0; i < profile.ir_correction_cnt; i++)
    websvr_print_ipcam_info_option_onvif("ir_correction", profile.ir_correction[i], i);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_camcompatibility_imageprofile_proc = {
    .field = websvr_get_camcompatibility_imageprofile,
    .func_make = _websvr_get_camcompatibility_imageprofile_make_proc,
    .func_output =   _websvr_get_camcompatibility_imageprofile_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

/*-----------------------------------------------------------------------------
 *  Camera Compatibility websvr_get_camcompatibility_exposureprofile
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_camcompatibility_exposureprofile[] =
{
    {"ch", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};

gint _websvr_get_camcompatibility_exposureprofile_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_CAM_COMPATIBILITY_EXPOSURE_PROFILE profile;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAMCOMPATIBILITY_EXPOSURE, sizeof(WEBSVR_CAM_COMPATIBILITY_EXPOSURE_PROFILE) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&profile, 0x00, sizeof(profile) );

  profile.ch = websvr_get_int(field, "ch");

  memcpy( packet->data, &profile, sizeof(WEBSVR_CAM_COMPATIBILITY_EXPOSURE_PROFILE) );

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_camcompatibility_exposureprofile_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_CAM_COMPATIBILITY_EXPOSURE_PROFILE profile;
  int i;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam advanced data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&profile, 0, sizeof(profile) );
  memcpy(&profile, packet->data, sizeof(WEBSVR_CAM_COMPATIBILITY_EXPOSURE_PROFILE) );

  websvr_print_field("supported_exposure", -1, "%d", profile.supported_exposure);
  websvr_print_field("supported_exposure_high", -1, "%d", profile.supported_exposure_high);

  websvr_print_field("mode_cnt", -1, "%d", profile.mode_cnt);
  for (i = 0; i < profile.mode_cnt; i++)
    websvr_print_ipcam_info_option_onvif("mode", profile.mode[i], i);

  websvr_print_field("priority_cnt", -1, "%d", profile.priority_cnt);
  for (i = 0; i < profile.priority_cnt; i++)
    websvr_print_ipcam_info_option_onvif("priority", profile.priority[i], i);

  websvr_print_field("blc_cnt", -1, "%d", profile.blc_cnt);
  for (i = 0; i < profile.blc_cnt; i++)
    websvr_print_ipcam_info_option_onvif("blc", profile.blc[i], i);
  websvr_print_ipcam_info_value("blclevel", profile.blclevel);

  websvr_print_field("antiflicker_cnt", -1, "%d", profile.antiflicker_cnt);
  websvr_print_field("antiflicker_motion_cnt", -1, "%d", profile.antiflicker_motion_cnt);
  for (i = 0; i < profile.antiflicker_cnt; i++)
    websvr_print_ipcam_info_option_onvif("antiflicker", profile.antiflicker[i], i);
  for (i = 0; i < profile.antiflicker_motion_cnt; i++)
    websvr_print_ipcam_info_option_onvif("antiflicker_motion", profile.antiflicker_motion[i], i);
  websvr_print_field("max_shutter_50_cnt", -1, "%d", profile.max_shutter_50_cnt);
  for (i = 0; i < profile.max_shutter_50_cnt; i++)
    websvr_print_ipcam_info_option_onvif("max_shutter_50", profile.max_shutter_50[i], i);
  websvr_print_field("max_shutter_60_cnt", -1, "%d", profile.max_shutter_60_cnt);
  for (i = 0; i < profile.max_shutter_60_cnt; i++)
    websvr_print_ipcam_info_option_onvif("max_shutter_60", profile.max_shutter_60[i], i);
  websvr_print_field("max_shutter_off_cnt", -1, "%d", profile.max_shutter_off_cnt);
  websvr_print_field("max_shutter_motion_off_cnt", -1, "%d", profile.max_shutter_motion_off_cnt);
  for (i = 0; i < profile.max_shutter_off_cnt; i++)
    websvr_print_ipcam_info_option_onvif("max_shutter_off", profile.max_shutter_off[i], i);
  for (i = 0; i < profile.max_shutter_motion_off_cnt; i++)
    websvr_print_ipcam_info_option_onvif("max_shutter_motion_off", profile.max_shutter_motion_off[i], i);

  websvr_print_ipcam_info_value("minetime", profile.minetime);
  websvr_print_ipcam_info_value("maxetime", profile.maxetime);
  websvr_print_ipcam_info_value("etime", profile.etime);
  websvr_print_field("slowshutter_cnt", -1, "%d", profile.slowshutter_cnt);
  for (i = 0; i < profile.slowshutter_cnt; i++)
    websvr_print_ipcam_info_option_onvif("slowshutter", profile.slowshutter[i], i);

  websvr_print_ipcam_info_value("mingain", profile.mingain);
  websvr_print_ipcam_info_value("maxgain", profile.maxgain);
  websvr_print_ipcam_info_value("gain", profile.gain);
  websvr_print_field("maxagc_cnt", -1, "%d", profile.maxagc_cnt);
  for (i = 0; i < profile.maxagc_cnt; i++)
    websvr_print_ipcam_info_option_onvif("maxagc", profile.maxagc[i], i);

  websvr_print_ipcam_info_value("miniris", profile.miniris);
  websvr_print_ipcam_info_value("maxiris", profile.maxiris);
  websvr_print_ipcam_info_value("iris", profile.iris);
  websvr_print_field("dc_iris_cnt", -1, "%d", profile.dc_iris_cnt);
  for (i = 0; i < profile.dc_iris_cnt; i++)
    websvr_print_ipcam_info_option_onvif("dc_iris", profile.dc_iris[i], i);

  websvr_print_field("wdr_cnt", -1, "%d", profile.wdr_cnt);
  for (i = 0; i < profile.wdr_cnt; i++)
    websvr_print_ipcam_info_option_onvif("wdr", profile.wdr[i], i);
  websvr_print_ipcam_info_value("wdrlevel", profile.wdrlevel);

  websvr_print_field("dnr_cnt", -1, "%d", profile.dnr_cnt);
  for (i = 0; i < profile.dnr_cnt; i++)
    websvr_print_ipcam_info_option_onvif("dnr", profile.dnr[i], i);

  websvr_print_ipcam_info_value("bottom", profile.bottom);
  websvr_print_ipcam_info_value("top", profile.top);
  websvr_print_ipcam_info_value("right", profile.right);
  websvr_print_ipcam_info_value("left", profile.left);

  websvr_print_field("ircut_cnt", -1, "%d", profile.ircut_cnt);
  for (i = 0; i < profile.ircut_cnt; i++)
    websvr_print_ipcam_info_option_onvif("ircut", profile.ircut[i], i);

  websvr_print_field("ircutm_cnt", -1, "%d", profile.ircutm_cnt);
  for (i = 0; i < profile.ircutm_cnt; i++)
    websvr_print_ipcam_info_option_onvif("ircutm", profile.ircutm[i], i);

  websvr_print_field("dnn_toggle_cnt", -1, "%d", profile.dnn_toggle_cnt);
  for (i = 0; i < profile.dnn_toggle_cnt; i++)
    websvr_print_ipcam_info_option_onvif("dnn_toggle", profile.dnn_toggle[i], i);

  websvr_print_field("adaptive_ir_cnt", -1, "%d", profile.adaptive_ir_cnt);
  for (i = 0; i < profile.adaptive_ir_cnt; i++)
    websvr_print_ipcam_info_option_onvif("adaptive_ir", profile.adaptive_ir[i], i);

  websvr_print_ipcam_info_value("dnn_sense_dton", profile.dnn_sense_dton);
  websvr_print_ipcam_info_value("dnn_sense_ntod", profile.dnn_sense_ntod);

  websvr_print_field("defog_cnt", -1, "%d", profile.defog_cnt);
  for (i = 0; i < profile.defog_cnt; i++)
    websvr_print_ipcam_info_option_onvif("defog", profile.defog[i], i);

  websvr_print_field("hlc_cnt", -1, "%d", profile.hlc_cnt);
  for (i = 0; i < profile.hlc_cnt; i++)
    websvr_print_ipcam_info_option_onvif("hlc", profile.hlc[i], i);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_camcompatibility_exposureprofile_proc = {
    .field = websvr_get_camcompatibility_exposureprofile,
    .func_make = _websvr_get_camcompatibility_exposureprofile_make_proc,
    .func_output =   _websvr_get_camcompatibility_exposureprofile_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

/*-----------------------------------------------------------------------------
 *  Camera Compatibility websvr_get_camcompatibility_focusprofile
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_camcompatibility_focusprofile[] =
{
    {"ch", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};

gint _websvr_get_camcompatibility_focusprofile_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_CAM_COMPATIBILITY_FOCUS_PROFILE profile;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAMCOMPATIBILITY_FOCUS, sizeof(WEBSVR_CAM_COMPATIBILITY_EXPOSURE_PROFILE) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&profile, 0x00, sizeof(profile) );

  profile.ch = websvr_get_int(field, "ch");

  memcpy( packet->data, &profile, sizeof(WEBSVR_CAM_COMPATIBILITY_FOCUS_PROFILE) );

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_camcompatibility_focusprofile_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_CAM_COMPATIBILITY_FOCUS_PROFILE profile;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam advanced data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&profile, 0, sizeof(profile) );
  memcpy(&profile, packet->data, sizeof(WEBSVR_CAM_COMPATIBILITY_FOCUS_PROFILE) );

  websvr_print_field("supported_focus", -1, "%d", profile.supported_focus);
  websvr_print_field("tem_comp_mode", -1, "%d", profile.tem_comp_mode);
  websvr_print_field("dnn_comp_mode", -1, "%d", profile.dnn_comp_mode);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_camcompatibility_focusprofile_proc = {
    .field = websvr_get_camcompatibility_focusprofile,
    .func_make = _websvr_get_camcompatibility_focusprofile_make_proc,
    .func_output =   _websvr_get_camcompatibility_focusprofile_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

/*-----------------------------------------------------------------------------
 *  Camera Compatibility websvr_set_camcompatibility
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_set_camcompatibility[] =
{
    {"ch",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    // image
    {"brightness",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"contrast",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"sharpness",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"color",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tint",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"mirror",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"focus",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"defaultspeed",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"nearlimit",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"farlimit",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"abposition",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"abspeed",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"redistance",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"respeed",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cospeed",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"wb",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"crgain",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cbgain",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"mwb",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"focus_limit",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"stabilizer",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"ir_correction",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    // exposure
    {"mode",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 262144, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"priority",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"blc",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"blclevel",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"minetime",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1000000, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"maxetime",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1000000, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"etime",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1000000, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"slowshutter",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"mingain",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"maxgain",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"gain",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"maxagc",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"miniris",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"maxiris",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"iris",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"dc_iris",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"wdr",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4194304, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"wdrlevel",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"dnr",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"antiflicker",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"max_shutter",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"ircut",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"dnn_toggle",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"adaptive_ir",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {"dnn_sense_dton",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"dnn_sense_ntod",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"defog",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"hlc",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
/*    {"bottom",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"top",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"right",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"left",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 131072, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},*/

    {"dnn_comp_mode",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"tem_comp_mode",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},

    {NULL,}
};

gint _websvr_set_camcompatibility_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_CAM_COMPATIBILITY_SETUP compatibility;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAMCOMPATIBILITY, sizeof(WEBSVR_CAM_COMPATIBILITY_SETUP) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&compatibility, 0x00, sizeof(compatibility) );

  compatibility.ch = websvr_get_int(field, "ch");

  compatibility.brightness = websvr_get_int(field, "brightness");
  compatibility.contrast = websvr_get_int(field, "contrast");
  compatibility.sharpness = websvr_get_int(field, "sharpness");
  compatibility.color = websvr_get_int(field, "color");
  compatibility.tint = websvr_get_int(field, "tint");
  compatibility.mirror = websvr_get_int(field, "mirror");

  compatibility.focus = websvr_get_int(field, "focus");
  compatibility.defaultspeed = websvr_get_int(field, "defaultspeed");
  compatibility.nearlimit = websvr_get_int(field, "nearlimit");
  compatibility.farlimit = websvr_get_int(field, "farlimit");
  compatibility.abposition = websvr_get_int(field, "abposition");
  compatibility.abspeed = websvr_get_int(field, "abspeed");
  compatibility.redistance = websvr_get_int(field, "redistance");
  compatibility.respeed = websvr_get_int(field, "respeed");
  compatibility.cospeed = websvr_get_int(field, "cospeed");

  compatibility.wb = websvr_get_int(field, "wb");
  compatibility.crgain = websvr_get_int(field, "crgain");
  compatibility.cbgain = websvr_get_int(field, "cbgain");
  compatibility.mwb = websvr_get_int(field, "mwb");

  compatibility.focus_limit = websvr_get_int(field, "focus_limit");
  compatibility.stabilizer = websvr_get_int(field, "stabilizer");
  compatibility.ir_correction = websvr_get_int(field, "ir_correction");

  compatibility.wdr = websvr_get_int(field, "wdr");
  compatibility.wdrlevel = websvr_get_int(field, "wdrlevel");
  compatibility.dnr = websvr_get_int(field, "dnr");
  compatibility.dnn_toggle = websvr_get_int(field, "dnn_toggle");
  compatibility.ircut = websvr_get_int(field, "ircut");

  compatibility.adaptive_ir = websvr_get_int(field, "adaptive_ir");

  compatibility.mode = websvr_get_int(field, "mode");
  compatibility.priority = websvr_get_int(field, "priority");
  compatibility.blc = websvr_get_int(field, "blc");
  compatibility.blclevel = websvr_get_int(field, "blclevel");

  compatibility.minetime = websvr_get_int(field, "minetime");
  compatibility.maxetime = websvr_get_int(field, "maxetime");
  compatibility.etime = websvr_get_int(field, "etime");
  compatibility.slowshutter = websvr_get_int(field, "maxgain");
  compatibility.slowshutter = websvr_get_int(field, "slowshutter");
  compatibility.mingain = websvr_get_int(field, "mingain");

  compatibility.gain = websvr_get_int(field, "gain");
  compatibility.maxagc = websvr_get_int(field, "maxagc");
  compatibility.miniris = websvr_get_int(field, "miniris");
  compatibility.maxiris = websvr_get_int(field, "maxiris");
  compatibility.iris = websvr_get_int(field, "iris");
  compatibility.dc_iris = websvr_get_int(field, "dc_iris");

  compatibility.max_shutter = websvr_get_int(field, "max_shutter");

  compatibility.antiflicker = websvr_get_int(field, "antiflicker");

  compatibility.dnn_sense_dton = websvr_get_int(field, "dnn_sense_dton");
  compatibility.dnn_sense_ntod = websvr_get_int(field, "dnn_sense_ntod");
  compatibility.defog = websvr_get_int(field, "defog");
  compatibility.hlc = websvr_get_int(field, "hlc");

  /*compatibility.ch = websvr_get_int(field, "ch");
  compatibility.ch = websvr_get_int(field, "ch");
  compatibility.ch = websvr_get_int(field, "ch");
  compatibility.ch = websvr_get_int(field, "ch");*/

  compatibility.dnn_comp_mode = websvr_get_int(field, "dnn_comp_mode");
  compatibility.tem_comp_mode = websvr_get_int(field, "tem_comp_mode");

  memcpy( packet->data, &compatibility, sizeof(WEBSVR_CAM_COMPATIBILITY_SETUP) );

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_camcompatibility_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_CAM_COMPATIBILITY_SETUP compatibility;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam compatibility data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&compatibility, 0, sizeof(compatibility) );
  memcpy(&compatibility, packet->data, sizeof(WEBSVR_CAM_COMPATIBILITY_SETUP) );

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_camcompatibility_proc = {
    .field = websvr_set_camcompatibility,
    .func_make = _websvr_set_camcompatibility_make_proc,
    .func_output =   _websvr_set_camcompatibility_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

/*-----------------------------------------------------------------------------
 *  Camera Compatibility websvr_set_camcompatibility
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_set_camcompatibility_button_cmd[] =
{
    {"ch",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {"cmd",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_camcompatibility_button_cmd_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_CAM_COMPATIBILITY_BUTTON_CMD button_cmd;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAMCOMPATIBILITY_BUTTON_CMD, sizeof(WEBSVR_CAM_COMPATIBILITY_BUTTON_CMD) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&button_cmd, 0x00, sizeof(button_cmd) );

  button_cmd.ch = websvr_get_int(field, "ch");
  snprintf(button_cmd.cmd, sizeof(button_cmd.cmd), websvr_get_str(field, "cmd"));

  memcpy( packet->data, &button_cmd, sizeof(WEBSVR_CAM_COMPATIBILITY_BUTTON_CMD) );

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_camcompatibility_button_cmd_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_CAM_COMPATIBILITY_BUTTON_CMD button_cmd;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam advanced data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&button_cmd, 0, sizeof(button_cmd) );
  memcpy(&button_cmd, packet->data, sizeof(WEBSVR_CAM_COMPATIBILITY_BUTTON_CMD) );

  websvr_print_field("ch", -1, "%d", button_cmd.ch);
  websvr_print_field("cmd", -1, "%s", button_cmd.cmd);
  websvr_print_field("result", -1, "%d", button_cmd.result);
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_camcompatibility_button_cmd_proc = {
    .field = websvr_set_camcompatibility_button_cmd,
    .func_make = _websvr_set_camcompatibility_button_cmd_make_proc,
    .func_output =   _websvr_set_camcompatibility_button_cmd_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

/*-----------------------------------------------------------------------------
 *  Camera Compatibility websvr_get_camcompatibility_copy_setting_info
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_camcompatibility_copy_setting_info[] =
{
    {"ch",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
    {NULL,}
};

gint _websvr_get_camcompatibility_copy_setting_info_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_CAM_COMPATIBILITY_COPY_SETTING_INFO cp_info;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAMCOMPATIBILITY_COPY_SETTING_INFO, sizeof(WEBSVR_CAM_COMPATIBILITY_COPY_SETTING_INFO) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&cp_info, 0x00, sizeof(cp_info) );

  cp_info.ch = websvr_get_int(field, "ch");

  memcpy( packet->data, &cp_info, sizeof(WEBSVR_CAM_COMPATIBILITY_COPY_SETTING_INFO) );

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_camcompatibility_copy_setting_info_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_CAM_COMPATIBILITY_COPY_SETTING_INFO cp_info;
  int i;
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam advanced data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&cp_info, 0, sizeof(cp_info) );
  memcpy(&cp_info, packet->data, sizeof(WEBSVR_CAM_COMPATIBILITY_COPY_SETTING_INFO) );

  websvr_print_field("ch", -1, "%d", cp_info.ch);
  for (i = 0; i < cp_info.ch_cnt; i++) {
    websvr_print_field("enable%d", i, "%d", cp_info.enable[i]);
    websvr_print_field("model%d", i, "%s", cp_info.model[i]);
    websvr_print_field("swver%d", i, "%s", cp_info.swver[i]);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_camcompatibility_copy_setting_info_proc = {
    .field = websvr_get_camcompatibility_copy_setting_info,
    .func_make = _websvr_get_camcompatibility_copy_setting_info_make_proc,
    .func_output =   _websvr_get_camcompatibility_copy_setting_info_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};
//websvr_get_camcompatibility_copy_setting_info_proc

/*-----------------------------------------------------------------------------
 *  CAMERA -> PRIVMASK
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_cam_privmask_profile[] =
{
    {NULL,}
};

gint _websvr_get_cam_privmask_profile_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAM_PRIVMASK_PROFILE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_privmask_profile_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_PRIVMASK_PROFILE profile[WEB_NUM_VIDEO_CH];
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input color data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&profile, 0, sizeof(profile) );
    memcpy(&profile, packet->data, sizeof(profile) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        websvr_print_field("support%d", ch, "%d", profile[ch].is_support);

        websvr_print_field("blockw%d", ch, "%d", profile[ch].block_width);
        websvr_print_field("blockh%d", ch, "%d", profile[ch].block_height);
        websvr_print_field("area_num%d", ch, "%d", profile[ch].area_num);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_privmask_profile_proc = {
    .field          = websvr_get_cam_privmask_profile,
    .func_make      = _websvr_get_cam_privmask_profile_make_proc,
    .func_output    = _websvr_get_cam_privmask_profile_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

WEBSVR_FIELD websvr_set_cam_privmask_act[] =
{
    {"act1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act3",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act4",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor3",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor4",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
#if WEB_NUM_VIDEO_CH >= 8
    {"act5",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act6",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act7",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act8",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor5",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor6",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor7",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor8",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
#endif
#if WEB_NUM_VIDEO_CH == 16
    {"act9",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act10",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act11",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act12",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act13",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act14",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act15",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"act16",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor9",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor10",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor11",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor12",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor13",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor14",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor15",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {"maskcolor16",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0,       WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
#endif
    {NULL,}
};

gint _websvr_set_cam_privmask_act_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_PRIVMASK_ACT privmask;
    int                   i;
    char                  buf[20];

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_PRIVMASK_ACT, sizeof(WEBSVR_CAM_PRIVMASK_ACT) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&privmask, 0, sizeof(WEBSVR_CAM_PRIVMASK_ACT));

    for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "act%d", i+1);
      privmask.act[i] = websvr_get_int(field, buf);
      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "maskcolor%d", i+1);
      privmask.maskcolor[i] = websvr_get_int(field, buf);
    }

    memcpy(packet->data, &privmask, sizeof(WEBSVR_CAM_PRIVMASK_ACT));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_privmask_act_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    int               i;
    WEBSVR_CAM_PRIVMASK_ACT privmask;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&privmask, 0, sizeof(WEBSVR_CAM_PRIVMASK_ACT) );
    memcpy(&privmask, packet->data, sizeof(WEBSVR_CAM_PRIVMASK_ACT) );

    for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
      websvr_print_field("act%d", i+1, "%d", privmask.act[i]);
      websvr_print_field("maskcolor%d", i+1, "%d", privmask.maskcolor[i]);
    }


    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_privmask_act_proc = {
    .field = websvr_set_cam_privmask_act,
    .func_make = _websvr_set_cam_privmask_act_make_proc,
    .func_output =   _websvr_set_cam_privmask_act_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_cam_privmask_act[] =
{
    {NULL,}
};

gint _websvr_get_cam_privmask_act_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAM_PRIVMASK_ACT, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_privmask_act_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_PRIVMASK_ACT privmask;
    int i;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&privmask, 0, sizeof(WEBSVR_CAM_PRIVMASK_ACT) );
    memcpy(&privmask, packet->data, sizeof(WEBSVR_CAM_PRIVMASK_ACT) );

    for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
      websvr_print_field("act%d", i+1, "%d", privmask.act[i]);
      websvr_print_field("maskcolor%d", i+1, "%d", privmask.maskcolor[i]);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_privmask_act_proc = {
    .field          = websvr_get_cam_privmask_act,
    .func_make      = _websvr_get_cam_privmask_act_make_proc,
    .func_output    = _websvr_get_cam_privmask_act_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////

char *makeMaskString(_RECT_T rect) {
  static char str[200] = {0,};
  char tmp[20] = {0,};

  str[0] = '\0';

  snprintf(tmp, sizeof(tmp), "%dx%dn%dx%d", rect.x1, rect.y1, rect.x2, rect.y2);

  strcat(str, tmp);

  return str;
}

/*
 * Return Value must be free
 */
_RECT_T *parseMaskString(char *maskstr) {
  char *spot_token;
  char *ptr[2];
  int n = 0;
  int xy[4];

  static _RECT_T *rect = NULL;

  int result = 0;

  if( rect == NULL )
    rect = malloc(sizeof(_RECT_T));

  // for each spot
  n = 0;
  spot_token = strtok_r(maskstr, "nx", &ptr[1]);
  while( spot_token != NULL ) {
    xy[n] = atoi(spot_token);

    spot_token = strtok_r(NULL, "nx", &ptr[1]);
    n++;
  }

  if( n > 4 ) {
    result = -2;
    goto error;
  }

  rect->x1 = xy[0];
  rect->y1 = xy[1];
  rect->x2 = xy[2];
  rect->y2 = xy[3];

  return rect;

error:
  free(rect);

  return NULL;
}

#if WEB_FEAT_USE_PRIVACY_MASK == 1
/*
 * PrivMask Data Format
 * CH1: [X1]x[Y1]n[X2]x[Y2]
 * X1 : 0~9999
 */
WEBSVR_FIELD websvr_set_cam_privmask[] =
{
  {"c0r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c0r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c0r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c0r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c0r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c0r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c0r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c0r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c0r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c0r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c1r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c1r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c1r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c1r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c1r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c1r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c1r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c1r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c1r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c1r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c2r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c2r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c2r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c2r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c2r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c2r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c2r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c2r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c2r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c2r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c3r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c3r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c3r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c3r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c3r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c3r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c3r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c3r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c3r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c3r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
#if WEB_NUM_VIDEO_CH >= 8
  {"c4r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c4r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c4r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c4r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c4r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c4r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c4r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c4r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c4r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c4r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c5r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c5r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c5r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c5r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c5r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c5r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c5r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c5r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c5r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c5r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c6r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c6r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c6r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c6r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c6r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c6r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c6r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c6r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c6r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c6r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c7r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c7r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c7r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c7r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c7r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c7r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c7r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c7r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c7r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c7r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
#endif
#if WEB_NUM_VIDEO_CH == 16
  {"c8r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c8r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c8r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c8r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c8r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c8r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c8r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c8r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c8r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c8r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c9r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c9r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c9r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c9r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c9r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c9r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c9r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c9r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c9r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c9r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c10r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c10r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c10r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c10r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c10r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c10r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c10r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c10r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c10r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c10r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c11r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c11r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c11r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c11r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c11r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c11r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c11r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c11r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c11r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c11r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c12r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c12r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c12r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c12r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c12r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c12r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c12r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c12r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c12r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c12r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c13r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c13r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c13r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c13r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c13r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c13r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c13r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c13r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c13r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c13r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c14r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c14r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c14r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c14r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c14r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c14r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c14r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c14r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c14r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c14r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c15r0",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c15r1",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c15r2",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c15r3",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c15r4",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c15r5",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c15r6",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c15r7",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c15r8",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"c15r9",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 20, 0,    WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
#endif
  {NULL,}
};

gint _websvr_set_cam_privmask_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_PRIVMASK privmask[WEB_NUM_VIDEO_CH];
    int               i, ch;
    char              buf[20];
    char              maskstr[200] = {0,};
    _RECT_T            *rect;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_PRIVMASK, sizeof(privmask) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&privmask, 0, sizeof(privmask));

    for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
      privmask[ch].ch = ch;
      for( i=0 ; i < WEB_MAX_PRIV_MASK ; i++ ) {
        snprintf(buf, sizeof(buf), "c%dr%d", ch, i);
        snprintf(maskstr, sizeof(maskstr),"%s", websvr_get_str(field, buf));

        rect = parseMaskString(maskstr);

        memcpy(&privmask[ch].rect[i], rect, sizeof(_RECT_T));;
      }
    }

    memcpy(packet->data, &privmask, sizeof(privmask));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_privmask_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_PRIVMASK privmask[WEB_NUM_VIDEO_CH];
    int               i, ch;
    char              buf[20];

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&privmask, 0, sizeof(privmask) );
    memcpy(&privmask, packet->data, sizeof(privmask) );

    for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
      for( i=0 ; i < WEB_MAX_PRIV_MASK ; i++ ) {
        snprintf(buf, sizeof(buf), "c%dr%d", ch, i);
        // privmask rectangular layer
        websvr_print_field(buf, -1, "%s", makeMaskString(privmask[ch].rect[i]));
      }
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_privmask_proc = {
    .field = websvr_set_cam_privmask,
    .func_make = _websvr_set_cam_privmask_make_proc,
    .func_output =   _websvr_set_cam_privmask_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_cam_privmask[] =
{
    {NULL,}
};

gint _websvr_get_cam_privmask_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAM_PRIVMASK, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_privmask_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_PRIVMASK privmask[WEB_NUM_VIDEO_CH];
    int i,ch;
    char              buf[20];

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&privmask, 0, sizeof(privmask) );
    memcpy(&privmask, packet->data, sizeof(privmask) );

    for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
      for( i=0 ; i < WEB_MAX_PRIV_MASK ; i++ ) {
        snprintf(buf, sizeof(buf), "c%dr%d", ch, i);
        // privmask rectangular layer
        websvr_print_field(buf, -1, "%s", makeMaskString(privmask[ch].rect[i]));
      }
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_privmask_proc = {
    .field          = websvr_get_cam_privmask,
    .func_make      = _websvr_get_cam_privmask_make_proc,
    .func_output    = _websvr_get_cam_privmask_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////

#endif // WEB_FEAT_USE_PRIVACY_MASK



#if WEB_FEAT_OPENMODE == 1
////////////////////////////////////////////////////////////////////////////////
// camera installation mode
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_cam_installmode[] =
{
  {"install_mode", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {NULL,}
};

gint _websvr_set_cam_installmode_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gboolean data;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_INSTALLMODE, sizeof(gboolean) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  data = websvr_get_int(field, "install_mode");
  memcpy(packet->data, &data, sizeof(gboolean));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_installmode_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gboolean data;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam instmode data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&data, packet->data, sizeof(gboolean) );
  websvr_print_field("install_mode", -1, "%d", data);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_installmode_proc = {
  .field = websvr_set_cam_installmode,
  .func_make = _websvr_set_cam_installmode_make_proc,
  .func_output =   _websvr_set_cam_installmode_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_cam_installmode[] =
{
  {NULL,}
};

gint _websvr_get_cam_installmode_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAM_INSTALLMODE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_installmode_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gboolean data;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam instmode data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&data, packet->data, sizeof(gboolean) );
  websvr_print_field("install_mode", -1, "%d", data);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_installmode_proc = {
  .field = websvr_get_cam_installmode,
  .func_make = _websvr_get_cam_installmode_make_proc,
  .func_output =   _websvr_get_cam_installmode_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};
////////////////////////////////////////////////////////////////////////////////
// end of camera installation mode
////////////////////////////////////////////////////////////////////////////////



////////////////////////////////////////////////////////////////////////////////
// open mode
////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_cam_openmode[] =
{
#if WEB_NUM_VIDEO_CH >= 4
  {"id_0",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_0",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_0",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},

  {"id_1",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_1",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_1",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},

  {"id_2",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_2",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_2",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},

  {"id_3",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_3",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_3",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
#endif
#if WEB_NUM_VIDEO_CH >= 8
  {"id_4",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_4",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_4",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},

  {"id_5",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_5",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_5",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},

  {"id_6",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_6",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_6",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},

  {"id_7",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_7",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_7",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
#endif
#if WEB_NUM_VIDEO_CH >= 16
  {"id_8",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_8",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_8",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_8",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},

  {"id_9",         WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_9",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_9",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_9",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},

  {"id_10",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_10",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_10",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_10", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},

  {"id_11",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_11",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_11",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_11", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},

  {"id_12",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_12",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_12",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_12", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},

  {"id_13",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_13",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_13",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_13", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},

  {"id_14",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_14",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_14",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_14", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},

  {"id_15",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"pwd_15",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,    64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"hostname_15",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
  {"http_port_15", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,} , 0},
#endif
  {NULL,}
};

gint _websvr_set_cam_openmode_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_CAMERA_OPENMODE openmode[16];
  int i;
  char buff[256];

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_OPENMODE, sizeof(WEB_CAMERA_OPENMODE) * 16 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  for (i = 0; i < WEB_NUM_VIDEO_CH; i += 1) {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "id_%d", i);
    snprintf(openmode[i].id, sizeof(openmode[i].id), "%s", websvr_get_str(field, buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "pwd_%d", i);
    snprintf(openmode[i].pwd, sizeof(openmode[i].pwd), "%s", websvr_get_str(field, buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "hostname_%d", i);
    snprintf(openmode[i].hostname, sizeof(openmode[i].hostname), "%s", websvr_get_str(field, buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "http_port_%d", i);
    openmode[i].http_port = websvr_get_int(field, buff);

  }

  memcpy(packet->data, &openmode, sizeof(WEB_CAMERA_OPENMODE) * 16 );

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_openmode_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_CAMERA_OPENMODE openmode[16];
  int i;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam instmode data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&openmode, packet->data, sizeof(WEB_CAMERA_OPENMODE) * 16 );

  for (i = 0; i < WEB_NUM_VIDEO_CH; i += 1) {
    websvr_print_field("id_%d",        i, "%s", openmode[i].id);
    websvr_print_field("pwd_%d",       i, "%s", openmode[i].pwd);
    websvr_print_field("hostname_%d",  i, "%s", openmode[i].hostname);
    websvr_print_field("http_port_%d", i, "%d", openmode[i].http_port);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_openmode_proc = {
  .field = websvr_set_cam_openmode,
  .func_make = _websvr_set_cam_openmode_make_proc,
  .func_output =   _websvr_set_cam_openmode_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_cam_openmode[] =
{
  {NULL,}
};

gint _websvr_get_cam_openmode_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAM_OPENMODE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_openmode_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_CAMERA_OPENMODE openmode[16];
  int i;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam instmode data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&openmode, packet->data, sizeof(WEB_CAMERA_OPENMODE) * 16  );

  for (i = 0; i < WEB_NUM_VIDEO_CH; i += 1) {
    websvr_print_field("id_%d",        i, "%s", openmode[i].id);
    websvr_print_field("pwd_%d",       i, "%s", openmode[i].pwd);
    websvr_print_field("hostname_%d",  i, "%s", openmode[i].hostname);
    websvr_print_field("http_port_%d", i, "%d", openmode[i].http_port);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_openmode_proc = {
  .field = websvr_get_cam_openmode,
  .func_make = _websvr_get_cam_openmode_make_proc,
  .func_output =   _websvr_get_cam_openmode_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_cam_openmode_list[] =
{
    {NULL,}
};

gint _websvr_get_cam_openmode_chlist_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAM_OPENMODE_CH_LIST, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_openmode_list_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAM_OPENMODE_LIST, 0 ) != WEBSVR_ERR_RET_SUCCESS ) {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_openmode_list_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_OpenmodeDeviceListInfo listInfo;
  WEBSVR_OpenmodeCamInfo *list_ptr;

  gint i;

  if (packet->data == NULL) {
    websvr_err_handler("%s input cam title data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&listInfo, 0, sizeof(listInfo) );
  memcpy(&listInfo, packet->data, sizeof(WEBSVR_OpenmodeDeviceListInfo) );

  websvr_print_field("assigned_cnt", -1, "%d", listInfo.assigned_cnt);
  websvr_print_field("recognized_cnt", -1, "%d", listInfo.recognized_cnt);
  websvr_print_field("entry_cnt", -1, "%d", listInfo.entry_cnt);;
  websvr_print_field("setup_needed_cnt", -1, "%d", listInfo.setup_needed_cnt);;

  list_ptr = (WEBSVR_OpenmodeCamInfo*) malloc(sizeof(WEBSVR_OpenmodeCamInfo) * listInfo.entry_cnt);

  if( list_ptr == NULL ) { return WEBSVR_ERR_RET_INTERNAL; }

  memcpy(list_ptr,
    ((char *)packet->data) + sizeof(WEBSVR_OpenmodeDeviceListInfo),
  sizeof(WEBSVR_OpenmodeCamInfo) * listInfo.entry_cnt );

  for( i=0 ; i < listInfo.entry_cnt ; i++ ) {

    websvr_print_field("index_%d", i, "%d", list_ptr[i].index);
    websvr_print_field("state_%d", i, "%d", list_ptr[i].state);

    websvr_print_field("ch_%d", i, "%d", list_ptr[i].ch);
    websvr_print_field("xid_%d", i, "%d", list_ptr[i].xid);

    websvr_print_field("hostname_%d", i, "%s", list_ptr[i].hostname);
    websvr_print_field("gwstr_%d", i, "%s", list_ptr[i].gwstr);
    websvr_print_field("maskstr_%d", i, "%s", list_ptr[i].maskstr);
    websvr_print_field("dns1str_%d", i, "%s", list_ptr[i].dns1str);
    websvr_print_field("dns2str_%d", i, "%s", list_ptr[i].dns2str);

    websvr_print_field("is_dhcp_%d", i, "%d", list_ptr[i].is_dhcp);
    websvr_print_field("ipaddr_%d", i, "%u", list_ptr[i].ipaddr);
    websvr_print_field("gw_%d", i, "%u", list_ptr[i].gw);
    websvr_print_field("mask_%d", i, "%u", list_ptr[i].mask);
    websvr_print_field("dns1_%d", i, "%u", list_ptr[i].dns1);
    websvr_print_field("dns2_%d", i, "%u", list_ptr[i].dns2);
    websvr_print_field("http_port_%d", i, "%d", list_ptr[i].http_port);
    websvr_print_field("rtsp_port_%d", i, "%d", list_ptr[i].rtsp_port);
    websvr_print_field("macaddr_%d", i, "%02x:%02x:%02x:%02x:%02x:%02x",
      list_ptr[i].macaddr[0], list_ptr[i].macaddr[1], list_ptr[i].macaddr[2],
      list_ptr[i].macaddr[3], list_ptr[i].macaddr[4], list_ptr[i].macaddr[5]);

    websvr_print_field("model_%d", i, "%s", list_ptr[i].model);
    websvr_print_field("model_std_%d", i, "%s", list_ptr[i].model_std);
    websvr_print_field("firmware_version_%d", i, "%s", list_ptr[i].firmware_version);
    websvr_print_field("firmware_version2_%d", i, "%s", list_ptr[i].firmware_version2);
    websvr_print_field("vendor_%d", i, "%s", list_ptr[i].vendor);
    websvr_print_field("sdkver_%d", i, "%s", list_ptr[i].sdkver);

    websvr_print_field("tail_%d", i, "%s", list_ptr[i].tail);
    websvr_print_field("media_xaddr_%d", i, "%s", list_ptr[i].media_xaddr);
    websvr_print_field("token_%d", i, "%s", list_ptr[i].token);

    websvr_print_field("u_%d", i, "%s", list_ptr[i].u);
    websvr_print_field("p_%d", i, "%s", list_ptr[i].p);

    websvr_print_field("auth_%d", i, "%d", list_ptr[i].auth);
    websvr_print_field("use_ssl_%d", i, "%d", list_ptr[i].use_ssl);
    websvr_print_field("u_done_%d", i, "%s", list_ptr[i].u_done);
    websvr_print_field("p_done_%d", i, "%s", list_ptr[i].p_done);

    websvr_print_field("preview_rtsp_%d", i, "%s", list_ptr[i].preview_rtsp);

  }

  if( list_ptr != NULL )
    free(list_ptr);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_openmode_chlist_proc = {
  .field = websvr_get_cam_openmode_list,
  .func_make = _websvr_get_cam_openmode_chlist_make_proc,
  .func_output =   _websvr_get_cam_openmode_list_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

WEBSVR_PROC websvr_get_cam_openmode_list_proc = {
  .field = websvr_get_cam_openmode_list,
  .func_make = _websvr_get_cam_openmode_list_make_proc,
  .func_output =   _websvr_get_cam_openmode_list_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_cam_openmode_void_api[] =
{
    {NULL,}
};

gint _websvr_set_cam_openmode_stop_streaming_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_OPENMODE_STOP_STREAMING, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}
gint _websvr_set_cam_openmode_cancel_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_OPENMODE_CANCEL, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}
gint _websvr_set_cam_openmode_apply_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_OPENMODE_APPLY, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}
gint _websvr_set_cam_openmode_finalize_installation_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_OPENMODE_FINALIZE_INSTALLATION, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}
gint _websvr_set_cam_openmode_scan_camera_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_OPENMODE_SCAN_CAMERA, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_openmode_void_api_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam openmode_search data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_openmode_stop_streaming_proc = {
  .field = websvr_set_cam_openmode_void_api,
  .func_make = _websvr_set_cam_openmode_stop_streaming_make_proc,
  .func_output = _websvr_set_cam_openmode_void_api_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

WEBSVR_PROC websvr_set_cam_openmode_cancel_proc = {
  .field = websvr_set_cam_openmode_void_api,
  .func_make = _websvr_set_cam_openmode_cancel_make_proc,
  .func_output = _websvr_set_cam_openmode_void_api_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

WEBSVR_PROC websvr_set_cam_openmode_apply_proc = {
  .field = websvr_set_cam_openmode_void_api,
  .func_make = _websvr_set_cam_openmode_apply_make_proc,
  .func_output = _websvr_set_cam_openmode_void_api_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

WEBSVR_PROC websvr_set_cam_openmode_finalize_installation_proc = {
  .field = websvr_set_cam_openmode_void_api,
  .func_make = _websvr_set_cam_openmode_finalize_installation_make_proc,
  .func_output = _websvr_set_cam_openmode_void_api_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

WEBSVR_PROC websvr_set_cam_openmode_scan_camera_proc = {
  .field = websvr_set_cam_openmode_void_api,
  .func_make = _websvr_set_cam_openmode_scan_camera_make_proc,
  .func_output = _websvr_set_cam_openmode_void_api_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_cam_openmode_add_device_manual[] =
{
  {"host", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0,   256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"port", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {NULL,}
};

gint _websvr_set_cam_openmode_add_device_manual_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_CAMERA_OPENMODE_API_PARAM param;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_OPENMODE_ADD_DEVICE_MANUAL, sizeof(WEB_CAMERA_OPENMODE_API_PARAM) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&param, 0x00, sizeof(WEB_CAMERA_OPENMODE_API_PARAM));

  snprintf(param.host, sizeof(param.host), "%s", websvr_get_str(field, "host"));
  param.port = websvr_get_int(field, "port");

  memcpy(packet->data, &param, sizeof(param));
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_openmode_add_device_manual_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam openmode_search data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_openmode_add_device_manual_proc = {
  .field = websvr_set_cam_openmode_add_device_manual,
  .func_make = _websvr_set_cam_openmode_add_device_manual_make_proc,
  .func_output = _websvr_set_cam_openmode_add_device_manual_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_cam_openmode_change_password[] =
{
  {"index", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"p",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {NULL,}
};

gint _websvr_set_cam_openmode_change_password_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_CAMERA_OPENMODE_API_PARAM param;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_OPENMODE_CHANGE_PASSWORD, sizeof(WEB_CAMERA_OPENMODE_API_PARAM) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&param, 0x00, sizeof(WEB_CAMERA_OPENMODE_API_PARAM));

  param.index = websvr_get_int(field, "index");
  snprintf(param.p, sizeof(param.p), "%s", websvr_get_str(field, "p"));

  memcpy(packet->data, &param, sizeof(param));
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_openmode_change_password_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_CAMERA_OPENMODE_API_PARAM param;
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam openmode_search data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memcpy(&param, packet->data, sizeof(WEB_CAMERA_OPENMODE_API_PARAM));
  websvr_print_field("result", -1, "%d", param.result);
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_openmode_change_password_proc = {
  .field = websvr_set_cam_openmode_change_password,
  .func_make = _websvr_set_cam_openmode_change_password_make_proc,
  .func_output = _websvr_set_cam_openmode_change_password_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_cam_openmode_set_login_info[] =
{
  {"index", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"u",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"p",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {NULL,}
};

gint _websvr_set_cam_openmode_set_login_info_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_CAMERA_OPENMODE_API_PARAM param;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_OPENMODE_SET_LOGIN_INFO, sizeof(WEB_CAMERA_OPENMODE_API_PARAM) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&param, 0x00, sizeof(WEB_CAMERA_OPENMODE_API_PARAM));

  param.index = websvr_get_int(field, "index");
  snprintf(param.u, sizeof(param.u), "%s", websvr_get_str(field, "u"));
  snprintf(param.p, sizeof(param.p), "%s", websvr_get_str(field, "p"));

  memcpy(packet->data, &param, sizeof(param));
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_openmode_set_login_info_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_CAMERA_OPENMODE_API_PARAM param;
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam openmode_search data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memcpy(&param, packet->data, sizeof(WEB_CAMERA_OPENMODE_API_PARAM));
  websvr_print_field("result", -1, "%d", param.result);
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_openmode_set_login_info_proc = {
  .field = websvr_set_cam_openmode_set_login_info,
  .func_make = _websvr_set_cam_openmode_set_login_info_make_proc,
  .func_output = _websvr_set_cam_openmode_set_login_info_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_cam_openmode_request_ip_assign[] =
{
  {"index",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0,   64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},

  {"is_dhcp",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0,    1, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},

  {"ipaddr",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0,    16, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"mask",      WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0,    16, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"gw",        WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0,    16, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"dns1",      WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0,    16, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"dns2",      WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0,    16, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},

  {NULL,}
};

gint _websvr_set_cam_openmode_request_ip_assign_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_CAMERA_OPENMODE_NETWORK_INFO net_info;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_OPENMODE_REQUEST_IP_ASSIGN, sizeof(WEB_CAMERA_OPENMODE_NETWORK_INFO )) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&net_info, 0x00, sizeof(WEB_CAMERA_OPENMODE_NETWORK_INFO));

  net_info.index    = websvr_get_int(field, "index");
  net_info.is_dhcp  = websvr_get_int(field, "is_dhcp");

  snprintf(net_info.ipaddr,  sizeof(net_info.ipaddr), "%s", websvr_get_str(field, "ipaddr"));
  snprintf(net_info.mask,    sizeof(net_info.mask),   "%s", websvr_get_str(field, "mask"));
  snprintf(net_info.gw,      sizeof(net_info.gw),     "%s", websvr_get_str(field, "gw"));
  snprintf(net_info.dns1,    sizeof(net_info.dns1),   "%s", websvr_get_str(field, "dns1"));
  snprintf(net_info.dns2,    sizeof(net_info.dns2),   "%s", websvr_get_str(field, "dns2"));

  memcpy(packet->data, &net_info, sizeof(net_info));
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_openmode_request_ip_assign_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam openmode_search data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_openmode_request_ip_assign_proc = {
  .field = websvr_set_cam_openmode_request_ip_assign,
  .func_make = _websvr_set_cam_openmode_request_ip_assign_make_proc,
  .func_output = _websvr_set_cam_openmode_request_ip_assign_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_cam_openmode_request_port_assign[] =
{
  {"index",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0,   64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},

  {"http_port", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"rtsp_port", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 65536, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {NULL,}
};

gint _websvr_set_cam_openmode_request_port_assign_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_CAMERA_OPENMODE_PORT_INFO port_info;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_OPENMODE_REQUEST_PORT_ASSIGN, sizeof(WEB_CAMERA_OPENMODE_PORT_INFO )) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&port_info, 0x00, sizeof(WEB_CAMERA_OPENMODE_PORT_INFO));

  port_info.index    = websvr_get_int(field, "index");

  port_info.http_port = websvr_get_int(field, "http_port");
  port_info.rtsp_port = websvr_get_int(field, "rtsp_port");

  memcpy(packet->data, &port_info, sizeof(port_info));
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_openmode_request_port_assign_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam openmode_search data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_openmode_request_port_assign_proc = {
  .field = websvr_set_cam_openmode_request_port_assign,
  .func_make = _websvr_set_cam_openmode_request_port_assign_make_proc,
  .func_output = _websvr_set_cam_openmode_request_port_assign_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_cam_openmode_set_preview[] =
{
  {"index", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {NULL,}
};

gint _websvr_set_cam_openmode_set_preview_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_CAMERA_OPENMODE_API_PARAM param;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_OPENMODE_SET_PREVIEW, sizeof(WEB_CAMERA_OPENMODE_API_PARAM) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&param, 0x00, sizeof(WEB_CAMERA_OPENMODE_API_PARAM));

  param.index = websvr_get_int(field, "index");

  memcpy(packet->data, &param, sizeof(param));
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_openmode_set_preview_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam openmode_search data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_openmode_set_preview_proc = {
  .field = websvr_set_cam_openmode_set_preview,
  .func_make = _websvr_set_cam_openmode_set_preview_make_proc,
  .func_output = _websvr_set_cam_openmode_set_preview_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_cam_openmode_set_channel[] =
{
  {"index", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {"ch",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {NULL,}
};

gint _websvr_set_cam_openmode_set_channel_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_CAMERA_OPENMODE_API_PARAM param;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAM_OPENMODE_SET_CHANNEL, sizeof(WEB_CAMERA_OPENMODE_API_PARAM) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&param, 0x00, sizeof(WEB_CAMERA_OPENMODE_API_PARAM));

  param.index = websvr_get_int(field, "index");
  param.ch    = websvr_get_int(field, "ch");

  memcpy(packet->data, &param, sizeof(param));
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_cam_openmode_set_channel_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam openmode_search data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_cam_openmode_set_channel_proc = {
  .field = websvr_set_cam_openmode_set_channel,
  .func_make = _websvr_set_cam_openmode_set_channel_make_proc,
  .func_output = _websvr_set_cam_openmode_set_channel_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_cam_openmode_ping_test[] =
{
  {"host", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 256, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {NULL,}
};

gint _websvr_get_cam_openmode_ping_test_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_PING_TEST param;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAM_OPENMODE_PING_TEST, sizeof(WEB_PING_TEST) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&param, 0x00, sizeof(WEB_PING_TEST));

  snprintf(param.data, sizeof(param.data), "%s", websvr_get_str(field, "host"));

  memcpy(packet->data, &param, sizeof(param));
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_openmode_ping_test_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_PING_TEST param;
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam openmode_search data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memcpy(&param, packet->data, sizeof(WEB_PING_TEST));
  websvr_print_field("result", -1, "%s", param.data);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_openmode_ping_test_proc = {
  .field = websvr_get_cam_openmode_ping_test,
  .func_make = _websvr_get_cam_openmode_ping_test_make_proc,
  .func_output = _websvr_get_cam_openmode_ping_test_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
// end of open mode
////////////////////////////////////////////////////////////////////////////////
#endif // WEB_FEAT_OPENMODE == 1


/*-----------------------------------------------------------------------------
 *  CAMARA -> DMVA
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_camdmva[] =
{
    {NULL,}
};

gint _websvr_get_camdmva_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_CAMDMVA, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }


    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_camdmva_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_DMVA camdmva;
    gint ch;
    char buf[WEB_NUM_VIDEO_CH + 1] = {0,};
    char *valist = buf;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input cam dmva data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&camdmva, 0, sizeof(camdmva) );
    memcpy(&camdmva, packet->data, sizeof(WEBSVR_CAM_DMVA) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        sprintf(valist += strlen(valist), "%d", camdmva.va_cam_list[ch]);
        websvr_print_field("va_sched%d", ch, "%s", camdmva.sched[ch]);
    }

    websvr_print_field("va_cam_list", -1, "%s", buf);

    return WEBSVR_ERR_RET_SUCCESS;
}


WEBSVR_PROC websvr_get_camdmva_proc = {
    .field = websvr_get_camdmva,
    .func_make = _websvr_get_camdmva_make_proc,
    .func_output =   _websvr_get_camdmva_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};



/////////////////////////
///va camera list
/////////////////////////
WEBSVR_FIELD websvr_get_va_cam_list[] =
{
    {NULL,}
};

gint _websvr_get_va_cam_list_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_VA_CAM_LIST, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }


    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_va_cam_list_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_VA_CAM_LIST va_list;
    gint ch;
    char buf[WEB_NUM_VIDEO_CH + 1] = {0,};
    char *valist = buf;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input cam dmva data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&va_list, 0, sizeof(va_list) );
    memcpy(&va_list, packet->data, sizeof(WEBSVR_VA_CAM_LIST) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        sprintf(valist += strlen(valist), "%d", va_list.va_cam_list[ch]);
    }

    websvr_print_field("va_cam_list", -1, "%s", buf);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_va_cam_list_proc = {
    .field = websvr_get_va_cam_list,
    .func_make = _websvr_get_va_cam_list_make_proc,
    .func_output =   _websvr_get_va_cam_list_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
// [OpenAPI] this api get/set analytics type with bitmask form.
WEBSVR_FIELD websvr_get_analytics_config[] = {
  {NULL,}
};

gint _websvr_get_analytics_config_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_ANALYTICS_CONFIG, 0) != WEBSVR_ERR_RET_SUCCESS) {
      return WEBSVR_ERR_RET_INTERNAL;
  }
  
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_analytics_config_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_VA_CAM_LIST analytics_config;
  guint ch=0;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam dmva data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&analytics_config, 0x00, sizeof(WEBSVR_VA_CAM_LIST) );
  memcpy(&analytics_config, packet->data, sizeof(WEBSVR_VA_CAM_LIST) );

  for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    websvr_print_field("analytics_config_%d", ch, "%u", analytics_config.va_cam_list[ch]);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_analytics_config_proc = {
  .field = websvr_get_analytics_config,
  .func_make = _websvr_get_analytics_config_make_proc,
  .func_output = _websvr_get_analytics_config_output_proc,
  .func_send = NULL,
  .func_receive = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_camdmva[] =
{
#if WEB_NUM_VIDEO_CH >= 4
    {"schedule_0", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"schedule_1", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"schedule_2", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"schedule_3", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_0", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_1", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_2", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_3", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
#endif
#if WEB_NUM_VIDEO_CH >= 8
    {"schedule_4", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"schedule_5", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"schedule_6", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"schedule_7", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_4", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_5", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_6", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_7", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},

#endif
#if WEB_NUM_VIDEO_CH >= 16
    {"schedule_8", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"schedule_9", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"schedule_10", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"schedule_11", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"schedule_12", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"schedule_13", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"schedule_14", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"schedule_15", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 169, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_8", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_9", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_10", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_11", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_12", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_13", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_14", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
    {"path_15", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,   0, 50, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
#endif

    {NULL,}
};

gint _websvr_set_camdmva_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_VAXML camdmva[WEB_NUM_VIDEO_CH];
    char path_buf[128];
    char schedule_buf[128];
    int ch;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_CAMDMVA, sizeof(camdmva) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }
    
    memset(&camdmva, 0x00, sizeof(camdmva) );

    for ( ch = 0; ch < WEB_NUM_VIDEO_CH; ch++ )
    {
        memset(path_buf, 0x00, sizeof(path_buf));
        snprintf(path_buf, sizeof(path_buf), "path_%d", ch);
        memcpy(camdmva[ch].path, websvr_get_str(field, path_buf), sizeof(camdmva[ch].path));

        memset(schedule_buf, 0x00, sizeof(schedule_buf));
        snprintf(schedule_buf, sizeof(schedule_buf), "schedule_%d", ch);
        memcpy(camdmva[ch].schedule, websvr_get_str(field, schedule_buf), sizeof(camdmva[ch].schedule));
    }


    
    memcpy( packet->data, &camdmva, sizeof(camdmva) );

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_camdmva_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_VAXML camdmva[WEB_NUM_VIDEO_CH];
    gint ch;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input cam dmva data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&camdmva, 0, sizeof(camdmva) );
    memcpy(&camdmva, packet->data, sizeof(camdmva) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        websvr_print_field("path_%d", ch, "%s", camdmva[ch].path);
        websvr_print_field("va_sched%d", ch, "%s", camdmva[ch].schedule);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_camdmva_proc = {
    .field = websvr_set_camdmva,
    .func_make = _websvr_set_camdmva_make_proc,
    .func_output =   _websvr_set_camdmva_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};



////////////////////////////////

WEBSVR_FIELD websvr_set_vcareset[] =
{
    {"chno",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 64, 0,      WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
    {NULL,}
};

gint _websvr_set_vcareset_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_VCARESET vcareset;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_VCARESET, sizeof(vcareset) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }
    
    memset(&vcareset, 0x00, sizeof(vcareset) );

    vcareset.ch    = websvr_get_int(field, "chno");
    memcpy( packet->data, &vcareset, sizeof(vcareset) );

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_vcareset_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_CAM_VCARESET vcareset;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input cam dmva data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&vcareset, 0, sizeof(vcareset) );
    memcpy(&vcareset, packet->data, sizeof(vcareset) );

    // websvr_print_field("path_%d", ch, "%s", vcareset[ch].path);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_vcareset_proc = {
    .field = websvr_set_vcareset,
    .func_make = _websvr_set_vcareset_make_proc,
    .func_output =   _websvr_set_vcareset_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};


//////////////////////////

WEBSVR_FIELD websvr_get_dmva_supported[] =
  {
    {NULL,}
  };

gint _websvr_get_dmva_supported_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_DMVA_INFO, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
      return WEBSVR_ERR_RET_INTERNAL;
    }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_dmva_supported_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DMVA_INFO dmva_info;

  if (packet->data == NULL)
    {
      websvr_err_handler("%s input cam dmva data error", __FUNCTION__);
      return WEBSVR_ERR_RET_INTERNAL;
    }

  memset(&dmva_info, 0, sizeof(dmva_info) );
  memcpy(&dmva_info, packet->data, sizeof(dmva_info) );

  websvr_print_field("dmvasupported", -1, "%d", dmva_info.support);

  return WEBSVR_ERR_RET_SUCCESS;
}
WEBSVR_PROC websvr_get_dmva_supported_proc = {
  .field = websvr_get_dmva_supported,
  .func_make = _websvr_get_dmva_supported_make_proc,
  .func_output =   _websvr_get_dmva_supported_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

/*-----------------------------------------------------------------------------
 *  CAMERA -> ANALOG TYPE 
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_analogtype[] =
{
    {NULL,}
};

gint _websvr_get_analogtype_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_ANALOGTYPE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_analogtype_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_ANALOGTYPE    analogtype[WEB_NUM_VIDEO_CH];
    gint ch = 0;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input analogtype data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }
    memset(&analogtype, 0, sizeof(analogtype) );
    memcpy(&analogtype, packet->data, sizeof(analogtype) );

    for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
    {
        websvr_print_field("analogtype%d", ch, "%d", analogtype[ch].analogtype);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_analogtype_proc = {
    .field          = websvr_get_analogtype,
    .func_make      = _websvr_get_analogtype_make_proc,
    .func_output    = _websvr_get_analogtype_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

/*-----------------------------------------------------------------------------
 *  CAMERA -> PTZ SUPPORT 
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_cam_ptzsupp[] =
{
  {NULL,}
};

gint _websvr_get_cam_ptzsupp_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_PTZ_SUPPORT param;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_PTZ_SUPPORT, sizeof(WEB_PTZ_SUPPORT) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&param, 0x00, sizeof(WEB_PTZ_SUPPORT));
  memcpy(packet->data, &param, sizeof(param));
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_cam_ptzsupp_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_PTZ_SUPPORT param;
  gint ch;
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input cam openmode_search data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memcpy(&param, packet->data, sizeof(WEB_PTZ_SUPPORT));
  for(ch = 0; ch < WEB_NUM_VIDEO_CH ; ch += 1) {
    websvr_print_field("ptz_supp_%d", ch, "%d", param.ptz_supp[ch]);
    websvr_print_field("preset_supp_%d", ch, "%d", param.preset_supp[ch]);
    websvr_print_field("zoom_supp_%d", ch, "%d", param.zoom_supp[ch]);
    websvr_print_field("focus_supp_%d", ch, "%d", param.focus_supp[ch]);
    websvr_print_field("iris_supp_%d", ch, "%d", param.iris_supp[ch]);
    websvr_print_field("onepush_supp_%d", ch, "%d", param.onepush_supp[ch]);
    websvr_print_field("calibration_supp_%d", ch, "%d", param.calibration_supp[ch]);
    websvr_print_field("home_supp_%d", ch, "%d", param.home_supp[ch]);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_cam_ptzsupp_proc = {
  .field = websvr_get_cam_ptzsupp,
  .func_make = _websvr_get_cam_ptzsupp_make_proc,
  .func_output = _websvr_get_cam_ptzsupp_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL
};

// Direct Configure setup
WEBSVR_FIELD websvr_get_setup_ai_ext_rule[] =
{
	{NULL,}
};
gint _websvr_get_setup_ai_ext_rule_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	// WEBSVR_SETUP_AI_EXT_RULE setup;
	
  //   if (websvr_make_header(packet, WEBSVR_FIELD_GET_SETUP_AI_EXT_RULE, sizeof(setup) ) != WEBSVR_ERR_RET_SUCCESS )
  //   {
  //       return WEBSVR_ERR_RET_INTERNAL;
  //   }

  //   memset(&setup, 0, sizeof(WEBSVR_SETUP_AI_EXT_RULE));
  // 	memcpy(packet->data, &setup, sizeof(setup));

    return WEBSVR_ERR_RET_SUCCESS;
}
gint _websvr_get_setup_ai_ext_rule_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	// WEBSVR_SETUP_AI_EXT_RULE setup;
	// int ch = 0;
	
	// if (packet->data == NULL)
	// {
	// 	websvr_err_handler("%s input info data error", __FUNCTION__);
	// 	return WEBSVR_ERR_RET_INTERNAL;
	// }
	
	// memset(&setup, 0, sizeof(setup) );
	// memcpy(&setup, packet->data, sizeof(setup) );

	// for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
	// {
	// 	websvr_print_field("ch%d", ch, "%d", setup.mode[ch]);
	// }
	return WEBSVR_ERR_RET_SUCCESS;
}
WEBSVR_PROC websvr_get_setup_ai_ext_rule_proc = {
    .field = websvr_get_setup_ai_ext_rule,
    .func_make = _websvr_get_setup_ai_ext_rule_make_proc,
    .func_output =   _websvr_get_setup_ai_ext_rule_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};
