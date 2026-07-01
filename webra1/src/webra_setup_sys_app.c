#include "webra_fcgi.h"
#include <time.h>
#include "cJSON.h"

/*-----------------------------------------------------------------------------
 *  SYSTEM -> DATE/TIME -> SYNC
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_system_datetime_sync[] =
{
    {"nettimeservsetup",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_system_datetime_sync_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    char nettimeservsetup[64];

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_SYSTEM_DATETIME_SYNC, sizeof(nettimeservsetup) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(nettimeservsetup, 0, sizeof(nettimeservsetup));

    snprintf(nettimeservsetup,sizeof(nettimeservsetup), "%s",websvr_get_str(field, "nettimeservsetup"));

    memcpy(packet->data, nettimeservsetup, sizeof(nettimeservsetup));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_datetime_sync_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    char nettimeservsetup[64];

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input sys datetime sysnc data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(nettimeservsetup, 0, sizeof(nettimeservsetup) );
    memcpy(nettimeservsetup, packet->data, sizeof(nettimeservsetup) );

    websvr_print_field("nettimeservsetup", -1, "%s", nettimeservsetup);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_datetime_sync_proc = {
    .field = websvr_set_system_datetime_sync,
    .func_make = _websvr_set_system_datetime_sync_make_proc,
    .func_output =   _websvr_set_system_datetime_sync_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

/*-----------------------------------------------------------------------------
 *  SYSTEM->DATETIME
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_system_datetime[] =
{
    {NULL,}
};

gint _websvr_get_system_datetime_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_SYSTEM_DATETIME, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_system_datetime_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_DATETIME datetime;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input sound audio data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&datetime, 0, sizeof(WEBSVR_SYS_DATETIME) );
    memcpy(&datetime, packet->data, sizeof(WEBSVR_SYS_DATETIME) );

    websvr_print_field("dateformat", -1, "%d", datetime.dateformat);
    websvr_print_field("timeformat", -1, "%d", datetime.timeformat);

    websvr_print_field("nettimeservsetup", -1, "%s", datetime.nettimeservsetup);
    websvr_print_field("autotimesync", -1, "%d", datetime.autotimesync);
    websvr_print_field("syncinterval", -1, "%d", datetime.syncinterval);
    websvr_print_field("synctime", -1, "%d", datetime.synctime);

    websvr_print_field("timezone", -1, "%d", datetime.timezone);
    websvr_print_field("dst", -1, "%d", datetime.dst);
    websvr_print_field("curr_gmttime", -1, "%d", datetime.curr_gmttime);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_system_datetime_proc = {
    .field = websvr_get_system_datetime,
    .func_make = _websvr_get_system_datetime_make_proc,
    .func_output =   _websvr_get_system_datetime_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_system_datetime[] =
{
    {"dateformat",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 3, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"timeformat",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"nettimeservsetup",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"autotimesync",    WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"syncinterval",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 9999, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"synctime",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 23, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"timezone",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 80, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"timezone",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 80, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"dst",         WEBSVR_CHK_POST, WEBSVR_CHK_BOOL,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"curr_gmttime",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 4102466400, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"cmd_gmttime",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 4102466400, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"change_flag",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_system_datetime_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_DATETIME datetime;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_SYSTEM_DATETIME, sizeof(WEBSVR_SYS_DATETIME) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&datetime, 0, sizeof(WEBSVR_SYS_DATETIME));

    datetime.dateformat = websvr_get_int(field, "dateformat");
    datetime.timeformat = websvr_get_int(field, "timeformat");

    snprintf(datetime.nettimeservsetup,sizeof(datetime.nettimeservsetup),"%s", websvr_get_str(field, "nettimeservsetup"));
    datetime.autotimesync = websvr_get_int(field, "autotimesync");
    datetime.syncinterval = websvr_get_int(field, "syncinterval");
    datetime.synctime = websvr_get_int(field, "synctime");

    datetime.timezone = websvr_get_int(field, "timezone");
    datetime.dst = websvr_get_int(field, "dst");
    datetime.curr_gmttime = websvr_get_int(field, "curr_gmttime");
    datetime.cmd_gmttime = websvr_get_int(field, "cmd_gmttime");
    datetime.change_flag = websvr_get_int(field, "change_flag");
    memcpy(packet->data, &datetime, sizeof(WEBSVR_SYS_DATETIME));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_datetime_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_DATETIME datetime;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input sound audio data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&datetime, 0, sizeof(WEBSVR_SYS_DATETIME) );
    memcpy(&datetime, packet->data, sizeof(WEBSVR_SYS_DATETIME) );

    websvr_print_field("dateformat", -1, "%d", datetime.dateformat);
    websvr_print_field("timeformat", -1, "%d", datetime.timeformat);

    websvr_print_field("nettimeservsetup", -1, "%s", datetime.nettimeservsetup);
    websvr_print_field("autotimesync", -1, "%d", datetime.autotimesync);
    websvr_print_field("syncinterval", -1, "%d", datetime.syncinterval);
    websvr_print_field("synctime", -1, "%d", datetime.synctime);

    websvr_print_field("timezone", -1, "%d", datetime.timezone);
    websvr_print_field("dst", -1, "%d", datetime.dst);
    websvr_print_field("curr_gmttime", -1, "%d", datetime.curr_gmttime);
    websvr_print_field("cmd_gmttime", -1, "%d", datetime.cmd_gmttime);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_datetime_proc = {
    .field = websvr_set_system_datetime,
    .func_make = _websvr_set_system_datetime_make_proc,
    .func_output =   _websvr_set_system_datetime_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_system_change_time[] =
{
    {"curr_gmttime",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 4102466400, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"cmd_gmttime",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 4102466400, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    
    {"year",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 9999, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"month",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 12, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"day",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 31, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"hour",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 24, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"minute",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 60, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"second",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 60, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    
    {"change_flag",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_system_change_time_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_CHANGE_TIME time;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_SYSTEM_CHANGE_TIME, sizeof(WEBSVR_SYS_CHANGE_TIME) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&time, 0, sizeof(WEBSVR_SYS_CHANGE_TIME));
    time.curr_gmttime = websvr_get_int(field, "curr_gmttime");
    time.cmd_gmttime = websvr_get_int(field, "cmd_gmttime");

    time.year = websvr_get_int(field, "year");
    time.month = websvr_get_int(field, "month");
    time.day = websvr_get_int(field, "day");
    time.hour = websvr_get_int(field, "hour");
    time.minute = websvr_get_int(field, "minute");
    time.second = websvr_get_int(field, "second");

    time.change_flag = websvr_get_int(field, "change_flag");
    memcpy(packet->data, &time, sizeof(WEBSVR_SYS_CHANGE_TIME));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_change_time_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_CHANGE_TIME time;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input sound audio data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&time, 0, sizeof(WEBSVR_SYS_CHANGE_TIME) );
    memcpy(&time, packet->data, sizeof(WEBSVR_SYS_CHANGE_TIME) );

    websvr_print_field("curr_gmttime", -1, "%d", time.curr_gmttime);
    websvr_print_field("cmd_gmttime", -1, "%d", time.cmd_gmttime);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_change_time_proc = {
    .field = websvr_set_system_change_time,
    .func_make = _websvr_set_system_change_time_make_proc,
    .func_output =   _websvr_set_system_change_time_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,

};

/*-----------------------------------------------------------------------------
 *  SYSTEM->MANAGEMENT
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_system_btn[] =
{
  {"btn", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, WEBSVR_SYS_BTN_NR, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
  {NULL,}
};

gint _websvr_set_system_btn_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SYS_BTN btn;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_SYSTEM_BUTTON_CMD, sizeof(WEBSVR_SYS_BTN) ) != WEBSVR_ERR_RET_SUCCESS )
  {
      return WEBSVR_ERR_RET_INTERNAL;
  }

  btn.btn = websvr_get_int(field, "btn");
  memcpy(packet->data, &btn, sizeof(WEBSVR_SYS_BTN));
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_btn_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SYS_BTN btn;

  if (packet->data == NULL)
  {
      websvr_err_handler("%s input  data error", __FUNCTION__);
      return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&btn, packet->data, sizeof(WEBSVR_SYS_BTN) );

  websvr_print_field("btn", -1, "%d", btn.btn);
  websvr_print_field("ret", -1, "%d", btn.ret);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_btn_proc = {
    .field = websvr_set_system_btn,
    .func_make = _websvr_set_system_btn_make_proc,
    .func_output =   _websvr_set_system_btn_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_system_manage[] =
{
    {"passwd_enable",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"passwd_expired",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 100, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"passwd_renew",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"auto_logout",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"duration",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 999, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#if DVR_TYPE == DVR_TYPE_NVR
    {"system_id",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#else
#ifdef WEB_FEAT_USE_SYSTEMID_SETTING
    {"system_id",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#endif
#endif

    {NULL,}
};

gint _websvr_set_system_manage_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_MANAGE manage;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_SYSTEM_MANAGE, sizeof(WEBSVR_SYS_MANAGE) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&manage, 0, sizeof(WEBSVR_SYS_MANAGE));

    manage.passwd_enable = websvr_get_int(field, "passwd_enable");
    manage.passwd_expired = websvr_get_int(field, "passwd_expired");

    manage.passwd_renew = websvr_get_int(field, "passwd_renew");

    manage.auto_logout = websvr_get_int(field, "auto_logout");
    manage.duration = websvr_get_int(field, "duration");
#if DVR_TYPE == DVR_TYPE_NVR
    snprintf(manage.system_id, sizeof(manage.system_id), "%s", websvr_get_str(field, "system_id"));
#else
#ifdef WEB_FEAT_USE_SYSTEMID_SETTING
    snprintf(manage.system_id, sizeof(manage.system_id), "%s", websvr_get_str(field, "system_id"));
#endif
#endif

    memcpy(packet->data, &manage, sizeof(WEBSVR_SYS_MANAGE));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_manage_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_MANAGE manage;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input info data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&manage, 0, sizeof(WEBSVR_SYS_MANAGE) );
    memcpy(&manage, packet->data, sizeof(WEBSVR_SYS_MANAGE) );

    websvr_print_field("passwd_enable", -1, "%d", manage.passwd_enable);
    websvr_print_field("passwd_expired", -1, "%u", manage.passwd_expired);

    websvr_print_field("passwd_renew", -1, "%d", manage.passwd_renew);

    websvr_print_field("auto_logout", -1, "%d", manage.auto_logout);
    websvr_print_field("duration", -1, "%d", manage.duration);

#if DVR_TYPE == DVR_TYPE_NVR
    websvr_print_field("system_id", -1, "%s", manage.system_id);
#else
#ifdef WEB_FEAT_USE_SYSTEMID_SETTING
    websvr_print_field("system_id", -1, "%s", manage.system_id);
#endif
#endif
    
    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_manage_proc = {
    .field          = websvr_set_system_manage,
    .func_make      = _websvr_set_system_manage_make_proc,
    .func_output    = _websvr_set_system_manage_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_system_manage[] =
{
    {NULL,}
};

gint _websvr_get_system_manage_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_SYSTEM_MANAGE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_system_manage_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_MANAGE manage;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input info data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&manage, 0, sizeof(WEBSVR_SYS_MANAGE) );
    memcpy(&manage, packet->data, sizeof(WEBSVR_SYS_MANAGE) );

    websvr_print_field("passwd_enable", -1, "%d", manage.passwd_enable);
    websvr_print_field("passwd_expired", -1, "%u", manage.passwd_expired);

    websvr_print_field("passwd_renew", -1, "%u", manage.passwd_renew);
    
    websvr_print_field("auto_logout", -1, "%d", manage.auto_logout);
    websvr_print_field("duration", -1, "%d", manage.duration);

#if DVR_TYPE == DVR_TYPE_NVR
    websvr_print_field("poe_limit", -1, "%u", manage.poe_limit);
    websvr_print_field("poe_limit_hub", -1, "%u", manage.poe_limit_hub);
#endif
    websvr_print_field("sig_type", -1, "%u", manage.sig_type);
#if DVR_TYPE == DVR_TYPE_NVR
    websvr_print_field("system_id", -1, "%s", manage.system_id);
#else
#ifdef WEB_FEAT_USE_SYSTEMID_SETTING
    websvr_print_field("system_id", -1, "%s", manage.system_id);
#endif
#endif

    websvr_print_field("external_event", -1, "%.1f", manage.external_event);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_system_manage_proc = {
    .field          = websvr_get_system_manage,
    .func_make      = _websvr_get_system_manage_make_proc,
    .func_output    = _websvr_get_system_manage_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};


/*-----------------------------------------------------------------------------
 *  SYSTEM->INFORMATION
 *-----------------------------------------------------------------------------*/
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_system_info_save[] =
{
    {NULL,}
};

gint _websvr_set_system_info_save_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_info_save_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_info_save_proc = {
    .field = websvr_set_system_info_save,
    .func_make = _websvr_set_system_info_save_make_proc,
    .func_output =   _websvr_set_system_info_save_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_system_info_load[] =
{
    {NULL,}
};

gint _websvr_set_system_info_load_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_info_load_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_info_load_proc = {
    .field = websvr_set_system_info_load,
    .func_make = _websvr_set_system_info_load_make_proc,
    .func_output =   _websvr_set_system_info_load_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_system_info[] =
{
    {NULL,}
};

gint _websvr_get_system_info_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_SYSTEM_INFO, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_system_info_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_INFO sysinfo;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input info data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&sysinfo, 0, sizeof(WEBSVR_SYS_INFO) );
    memcpy(&sysinfo, packet->data, sizeof(WEBSVR_SYS_INFO) );

    websvr_print_field("model", -1, "%s", sysinfo.model);
    websvr_print_field("swver", -1, "%s", sysinfo.swver);
    websvr_print_field("swverdate", -1, "%s", sysinfo.swverdate);
    websvr_print_field("hwver", -1, "%s", sysinfo.hwver);
    websvr_print_field("vstype", -1, "%s", "NTSC");

    websvr_print_field("diskcap", -1, "%.1f GB / %.1f GB",
            sysinfo.diskcap / 1024.0, sysinfo.diskuse / 1024.0);
    websvr_print_field("diskcap2", -1, "%.1f GB", sysinfo.diskcap / 1024.0);
    websvr_print_field("diskuse2", -1, "%.1f GB", sysinfo.diskuse / 1024.0);

    websvr_print_field("disknum", -1, "%d", sysinfo.disknum);
    websvr_print_field("ipaddr", -1, "%s", sysinfo.ipaddr);
    websvr_print_field("macaddr", -1, "%s", sysinfo.macaddr);
    websvr_print_field("ddnsdomain", -1, "%s", sysinfo.ddnsdomain);
    websvr_print_field("netclntport", -1, "%d", sysinfo.netclntport);
    websvr_print_field("webservport", -1, "%d", sysinfo.webservport);

    websvr_print_field("sysname", -1, "%s", sysinfo.sysname);
    websvr_print_field("password", -1, "%d", sysinfo.password);

	websvr_print_field("swfakever", -1, "%s", sysinfo.swfakever);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_system_info_proc = {
    .field = websvr_get_system_info,
    .func_make = _websvr_get_system_info_make_proc,
    .func_output =   _websvr_get_system_info_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};


////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_system_resolution[] =
{
    {NULL,}
};

gint _websvr_get_system_resolution_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_SYSTEM_RESOLUTION, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_system_resolution_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_RESOLUTION resolution;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input info data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&resolution, 0, sizeof(WEBSVR_SYS_RESOLUTION) );
    memcpy(&resolution, packet->data, sizeof(WEBSVR_SYS_RESOLUTION) );
    websvr_print_field("resolution", -1, "%s(%s)", resolution.type, resolution.resolution);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_system_resolution_proc = {
    .field = websvr_get_system_resolution,
    .func_make = _websvr_get_system_resolution_make_proc,
    .func_output =   _websvr_get_system_resolution_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_system_status[] =
{
    {NULL,}
};

gint _websvr_get_system_status_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_SYSTEM_STATUS, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_system_status_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_STATUS sysstatus;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input info data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&sysstatus, 0, sizeof(WEBSVR_SYS_STATUS) );
    memcpy(&sysstatus, packet->data, sizeof(WEBSVR_SYS_STATUS) );

    websvr_print_field("cam_mask", -1, "%d", sysstatus.cam_mask);
    websvr_print_field("ain_cam", -1, "%d", sysstatus.ain_cam_mask);
    websvr_print_field("ain_dvr", -1, "%d", sysstatus.ain_dvr_mask);
    websvr_print_field("aout_cam", -1, "%d", sysstatus.aout_cam_mask);
    websvr_print_field("aout_dvr", -1, "%d", sysstatus.aout_dvr_mask);

    websvr_print_field("ain_cam_num", -1, "%d", sysstatus.ain_cam_num);
    websvr_print_field("ain_dvr_num", -1, "%d", sysstatus.ain_dvr_num);
    websvr_print_field("aout_cam_num", -1, "%d", sysstatus.aout_cam_num);
    websvr_print_field("aout_dvr_num", -1, "%d", sysstatus.aout_dvr_num);
    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_system_status_proc = {
    .field = websvr_get_system_status,
    .func_make = _websvr_get_system_status_make_proc,
    .func_output =   _websvr_get_system_status_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

/*-----------------------------------------------------------------------------
 *  SYSTEM->CONTROL_DEVICE
 *-----------------------------------------------------------------------------*/
///////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_system_controldev[] =
{
    {"systemid",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 255, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"protocol",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 255, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"baud",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 115200, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"secom_dual_act",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"secom_dual_ip",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"secom_dual_port",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 65535, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"rmcID",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 99, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_system_controldev_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_CONTROL control;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_SYSTEM_CONTROLDEV, sizeof(WEBSVR_SYS_CONTROL) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&control, 0, sizeof(WEBSVR_SYS_CONTROL));

    control.systemid = websvr_get_int(field, "systemid");
    control.procotol = websvr_get_int(field, "protocol");
    control.baudrate = websvr_get_int(field, "baud");

    control.rmcID = websvr_get_int(field, "rmcID");

    control.secom_dual_act = websvr_get_int(field, "secom_dual_act");
    snprintf(control.secom_dual_ip, sizeof(control.secom_dual_ip), "%s", websvr_get_str(field, "secom_dual_ip"));
    control.secom_dual_port = websvr_get_int(field, "secom_dual_port");

    memcpy(packet->data, &control, sizeof(WEBSVR_SYS_CONTROL));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_controldev_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_CONTROL control;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&control, 0, sizeof(WEBSVR_SYS_CONTROL) );
    memcpy(&control, packet->data, sizeof(WEBSVR_SYS_CONTROL) );

    websvr_print_field("systemid", -1, "%d", control.systemid);
    websvr_print_field("protocol", -1, "%d", control.procotol);
    websvr_print_field("baud", -1, "%d", control.baudrate);
    websvr_print_field("posenable", -1, "%d", control.posenable);

    websvr_print_field("rmcID", -1, "%d", control.rmcID);

    websvr_print_field("secom_dual_act", -1, "%d", control.secom_dual_act);
    websvr_print_field("secom_dual_ip", -1, "%s", control.secom_dual_ip);
    websvr_print_field("secom_dual_port", -1, "%d", control.secom_dual_port);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_controldev_proc = {
    .field = websvr_set_system_controldev,
    .func_make = _websvr_set_system_controldev_make_proc,
    .func_output =   _websvr_set_system_controldev_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_system_controldev[] =
{
    {NULL,}
};

gint _websvr_get_system_controldev_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_SYSTEM_CONTROLDEV, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_system_controldev_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_CONTROL control;
    gint i;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&control, 0, sizeof(WEBSVR_SYS_CONTROL) );
    memcpy(&control, packet->data, sizeof(WEBSVR_SYS_CONTROL) );

    websvr_print_field("systemid", -1, "%d", control.systemid);
    websvr_print_field("protocol", -1, "%d", control.procotol);
    websvr_print_field("baud", -1, "%d", control.baudrate);
    websvr_print_field("posenable", -1, "%d", control.posenable);

    websvr_print_field("protocol_cnt", -1, "%d", control.protocol_cnt);

    for( i=0 ; i < control.protocol_cnt; i++ ) {
      websvr_print_field("protocol_name%d", i, "%s", control.protocol_name[i]);
    }

    websvr_print_field("secom_dual_act", -1, "%d", control.secom_dual_act);
    websvr_print_field("secom_dual_ip", -1, "%s", control.secom_dual_ip);
    websvr_print_field("secom_dual_port", -1, "%d", control.secom_dual_port);

    websvr_print_field("rmcID", -1, "%d", control.rmcID);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_system_controldev_proc = {
    .field = websvr_get_system_controldev,
    .func_make = _websvr_get_system_controldev_make_proc,
    .func_output =   _websvr_get_system_controldev_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

WEBSVR_FIELD websvr_get_system_datetime_tzinfo[] =
{
    {NULL,}
};

gint _websvr_get_system_datetime_tzinfo_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_SYSTEM_DATETIME_TZINFO, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_system_datetime_tzinfo_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_DATETIME_TZINFO tzinfo;
    int i;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&tzinfo, 0, sizeof(WEBSVR_SYS_DATETIME_TZINFO) );
    memcpy(&tzinfo, packet->data, sizeof(WEBSVR_SYS_DATETIME_TZINFO) );

    websvr_print_field("tz_idx", -1, "%d", tzinfo.tz_idx);
    websvr_print_field("tz_name", -1, "%s", tzinfo.tz_name);
    websvr_print_field("count", -1, "%d", tzinfo.tz_cnt);

    for(i=0;i<tzinfo.tz_cnt;++i)
        websvr_print_field("data%d", i, "%s", tzinfo.tz_arr[i]);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_system_datetime_tzinfo_proc = {
    .field                              =   websvr_get_system_datetime_tzinfo,
    .func_make                          =   _websvr_get_system_datetime_tzinfo_make_proc,
    .func_output                        =   _websvr_get_system_datetime_tzinfo_output_proc,
    .func_send                          =   NULL,
    .func_receive                       =   NULL,
};

#if 0
/* --------------------------------------- */
WEBSVR_FIELD websvr_get_json_system_datetime_tzinfo[] =
{
    {NULL,}
};

gint _websvr_get_json_system_datetime_tzinfo_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_SYSTEM_DATETIME_TZINFO_RAW, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_json_system_datetime_tzinfo_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_DATETIME_TZINFO tzinfo;
    int i;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&tzinfo, 0, sizeof(WEBSVR_SYS_DATETIME_TZINFO) );
    memcpy(&tzinfo, packet->data, sizeof(WEBSVR_SYS_DATETIME_TZINFO) );

    websvr_print_field("tz_idx", -1, "%d", tzinfo.tz_idx);
    websvr_print_field("tz_name", -1, "%s", tzinfo.tz_name);
    websvr_print_field("count", -1, "%d", tzinfo.tz_cnt);

    for(i=0;i<tzinfo.tz_cnt;++i)
        websvr_print_field("data%d", i, "%s", tzinfo.tz_arr[i]);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_json_system_datetime_tzinfo_proc = {
    .field                              =   websvr_get_json_system_datetime_tzinfo,
    .func_make                          =   _websvr_get_json_system_datetime_tzinfo_make_proc,
    .func_output                        =   _websvr_get_json_system_datetime_tzinfo_output_proc,
    .func_send                          =   NULL,
    .func_receive                       =   NULL,
};
#else
WEBSVR_PROC websvr_get_json_system_datetime_tzinfo_proc = {
  .field = NULL,
  .func_make = NULL,
  .func_output = NULL,
  .func_send = NULL,
  .func_receive = NULL,
};
#endif

/*-----------------------------------------------------------------------------
 *  HTTP API 1.4
 *  System health data
 *  api : get_setup.system.health
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_system_health[] =
{
  {NULL,}
};

gint _websvr_get_system_health_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SYSTEM_HEALTH, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_system_health_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SYS_HEALTH health;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&health, 0, sizeof(WEBSVR_SYS_HEALTH) );
  memcpy(&health, packet->data, sizeof(WEBSVR_SYS_HEALTH) );

  websvr_print_field("fan_fail", -1, "%d", health.fan_fail);
  websvr_print_field("fan_rpm_cpu", -1, "%d", health.fan_rpm_cpu);
  websvr_print_field("fan_rpm_sys1", -1, "%d", health.fan_rpm_sys1);
  websvr_print_field("fan_rpm_sys2", -1, "%d", health.fan_rpm_sys2);
  websvr_print_field("temperature_fail", -1, "%d", health.temperature_fail);
  websvr_print_field("temperature_cpu", -1, "%d", health.temperature_cpu);
  websvr_print_field("temperature_sys", -1, "%d", health.temperature_sys);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_system_health_proc = {
  .field        = websvr_get_system_health,
  .func_make    = _websvr_get_system_health_make_proc,
  .func_output  = _websvr_get_system_health_output_proc,
  .func_send    = NULL,
  .func_receive = NULL,
};

/*-----------------------------------------------------------------------------
 *  HTTP API 1.4
 *  System health data (linux proc filesystem)
 *  api : get_setup.system.proc
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_system_proc[] =
{
    {"type",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_get_system_proc_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SYS_PROC proc;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SYSTEM_PROC, sizeof(WEBSVR_SYS_PROC) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&proc, 0, sizeof(WEBSVR_SYS_PROC));

  snprintf(proc.type ,sizeof(proc.type),"%s", websvr_get_str(field, "type"));

  memcpy(packet->data, &proc, sizeof(WEBSVR_SYS_PROC));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_system_proc_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SYS_PROC proc;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&proc, 0x00, sizeof(WEBSVR_SYS_PROC) );
  memcpy(&proc, packet->data, sizeof(WEBSVR_SYS_PROC) );

  websvr_print_handler(proc.contents);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_system_proc_proc = {
  .field        = websvr_get_system_proc,
  .func_make    = _websvr_get_system_proc_make_proc,
  .func_output  = _websvr_get_system_proc_output_proc,
  .func_send    = NULL,
  .func_receive = NULL,
};

////////////////////////////////////////////////////////////////////////////////
// get system security
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_system_security[] =
{
    {NULL,}
};

gint _websvr_get_system_security_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_SYSTEM_SECURITY, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_system_security_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_SECURITY security;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input info data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&security, 0, sizeof(WEBSVR_SYS_SECURITY) );
    memcpy(&security, packet->data, sizeof(WEBSVR_SYS_SECURITY) );

    websvr_print_field("audio_support", -1, "%d", security.audio_support);
    websvr_print_field("snapshot_support", -1, "%d", security.snapshot_support);
    websvr_print_field("enhanced_password", -1, "%d", security.enhanced_password);
    websvr_print_field("password_check", -1, "%d", security.password_check);

#if 0
    websvr_print_field("diagnostic_data", -1, "%d", security.diagnostic_data);
    websvr_print_field("ftp_host", -1, "%s", security.ftp_host);
    websvr_print_field("ftp_port", -1, "%d", security.ftp_port);
    websvr_print_field("ftp_user", -1, "%s", security.ftp_user);
    websvr_print_field("ftp_pass", -1, "%s", security.ftp_pass);
#endif

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_system_security_proc = {
    .field          = websvr_get_system_security,
    .func_make      = _websvr_get_system_security_make_proc,
    .func_output    = _websvr_get_system_security_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
// set system security
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_system_security[] =
{
    {"audio_support",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"snapshot_support",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"enhanced_password", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"password_check",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#if 0
    {"diagnostic_data", WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp_host", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp_port", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 65535, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp_user", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp_passwd", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 16, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
    {NULL,}
};

gint _websvr_set_system_security_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SYS_SECURITY security;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_SYSTEM_SECURITY, sizeof(WEBSVR_SYS_SECURITY) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&security, 0, sizeof(WEBSVR_SYS_SECURITY));

    security.audio_support = websvr_get_int(field, "audio_support");
    security.snapshot_support = websvr_get_int(field, "snapshot_support");
    security.enhanced_password = websvr_get_int(field, "enhanced_password");
    security.password_check = websvr_get_int(field, "password_check");

#if 0
    security.diagnostic_data = websvr_get_int(field, "diagnostic_data");
    snprintf(security.ftp_host, sizeof(security.ftp_host), "%s", websvr_get_str(field, "ftp_host"));
    security.ftp_port = websvr_get_int(field, "ftp_port");
    snprintf(security.ftp_user, sizeof(security.ftp_user), "%s", websvr_get_str(field, "ftp_user"));
    snprintf(security.ftp_pass, sizeof(security.ftp_pass), "%s", websvr_get_str(field, "ftp_passwd"));
#endif

    memcpy(packet->data, &security, sizeof(WEBSVR_SYS_SECURITY));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_security_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SYS_SECURITY security;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input info data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&security, 0, sizeof(WEBSVR_SYS_SECURITY) );
    memcpy(&security, packet->data, sizeof(WEBSVR_SYS_SECURITY) );

    websvr_print_field("audio_support", -1, "%d", security.audio_support);
    websvr_print_field("snapshot_support", -1, "%d", security.snapshot_support);
    websvr_print_field("enhanced_password", -1, "%d", security.enhanced_password);
    websvr_print_field("password_check", -1, "%d", security.password_check);

#if 0
    websvr_print_field("diagnostic_data", -1, "%d", security.diagnostic_data);
    websvr_print_field("ftp_host", -1, "%s", security.ftp_host);
    websvr_print_field("ftp_port", -1, "%d", security.ftp_port);
    websvr_print_field("ftp_user", -1, "%s", security.ftp_user);
    websvr_print_field("ftp_pass", -1, "%s", security.ftp_pass);
#endif

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_security_proc = {
    .field          = websvr_set_system_security,
    .func_make      = _websvr_set_system_security_make_proc,
    .func_output    = _websvr_set_system_security_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////////
// get mac address
WEBSVR_FIELD websvr_get_system_macaddress[] =
{
    {NULL,}
};

gint _websvr_get_system_macaddress_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SYSTEM_MACADDRESS, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_system_macaddress_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SYS_MACADDRESS addr;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input info data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&addr, 0, sizeof(WEBSVR_SYS_MACADDRESS) );
  memcpy(&addr, packet->data, sizeof(WEBSVR_SYS_MACADDRESS) );

  websvr_print_field("mac_address", -1, "%s", addr.macaddress);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_system_macaddress_proc = {
    .field = websvr_get_system_macaddress,
    .func_make = _websvr_get_system_macaddress_make_proc,
    .func_output =   _websvr_get_system_macaddress_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////////
// set system verify fw url
WEBSVR_FIELD websvr_set_system_verify_fw_url[] =
{
    {"urlName",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 1024, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_system_verify_fw_url_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SYS_VERIFY_FW_URL url;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_VERIFY_FW_URL, sizeof(url) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&url, 0, sizeof(url));
  snprintf(url.urlName, sizeof(url.urlName), "%s", websvr_get_str(field, "urlName"));
  memcpy(packet->data, &url, sizeof(url));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_verify_fw_url_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SYS_VERIFY_FW_URL url;
  memset(&url, 0, sizeof(WEBSVR_SYS_VERIFY_FW_URL) );
  memcpy(&url, packet->data, sizeof(WEBSVR_SYS_VERIFY_FW_URL) );

  websvr_print_field("urlName", -1, "%s", url.urlName);
  websvr_print_field("result", -1, "%d", url.result);
  websvr_print_field("currentVersion", -1, "%s", url.currentVersion);
  websvr_print_field("targetVersion", -1, "%s", url.targetVersion);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_verify_fw_url_proc = {
    .field = websvr_set_system_verify_fw_url,
    .func_make = _websvr_set_system_verify_fw_url_make_proc,
    .func_output =   _websvr_set_system_verify_fw_url_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////////
// set system network fw update
WEBSVR_FIELD websvr_set_system_network_fw_update[] =
{
    {"urlName",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 1024, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_system_network_fw_update_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SYS_NETWORK_FW_UPDATE fwupdate;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_NETWORK_FW_UPDATE, sizeof(fwupdate) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&fwupdate, 0, sizeof(fwupdate));
  snprintf(fwupdate.urlName, sizeof(fwupdate.urlName), "%s", websvr_get_str(field, "urlName"));
  memcpy(packet->data, &fwupdate, sizeof(fwupdate));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_network_fw_update_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SYS_NETWORK_FW_UPDATE fwupdate;
  memset(&fwupdate, 0, sizeof(WEBSVR_SYS_NETWORK_FW_UPDATE) );
  memcpy(&fwupdate, packet->data, sizeof(WEBSVR_SYS_NETWORK_FW_UPDATE) );

  websvr_print_field("urlName", -1, "%s", fwupdate.urlName);
  websvr_print_field("result", -1, "%d", fwupdate.result);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_network_fw_update_proc = {
    .field = websvr_set_system_network_fw_update,
    .func_make = _websvr_set_system_network_fw_update_make_proc,
    .func_output =   _websvr_set_system_network_fw_update_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////////
// db data up/down load

// upload
WEBSVR_FIELD websvr_set_system_db_file[] = {
  {NULL,}
};

gint _websvr_set_system_db_file_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_SET_SYSTEM_DBFILE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_db_file_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gint error;

  if (packet->data == NULL) {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memcpy(&error, packet->data, sizeof(gint) );

  websvr_print_field("error", -1, "%d", error);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_db_file_proc = {
  .field        = websvr_set_system_db_file,
  .func_make    = _websvr_set_system_db_file_make_proc,
  .func_output  = _websvr_set_system_db_file_output_proc,
  .func_send    = NULL,
  .func_receive = NULL,
};

////////////////////////////////////////////////////////////////////////////////////

// download
WEBSVR_FIELD websvr_get_system_db_file[] = {
  {NULL,}
};

gint _websvr_get_system_db_file_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SYSTEM_DBFILE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

#define TIME_BUFF_SIZE 32
#define DOWNLOAD_DB_FILENAME "system_data"
#define WEB_DATETIME_FORMAT "%y%m%d_%H%M%S"

gint _websvr_get_system_db_file_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  qentry_t *req = NULL;
  int errcode;
  int fileSize;
  char* fileData;

  time_t     tm_time;
  struct tm  st_time;
  char       time_buff[TIME_BUFF_SIZE];
  FILE *fp;

  if (packet->data == NULL) {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&errcode, packet->data, sizeof(errcode) );

  if (errcode != 0 )
    return WEBSVR_ERR_RET_INTERNAL;

  fp = fopen(DOWNLOAD_DB_FILE_PATH, "rt");

  if (fp == NULL)
    return WEBSVR_ERR_RET_INTERNAL;

  if (0 != access(DOWNLOAD_DB_FILE_PATH, F_OK) || 0 != access(DOWNLOAD_DB_FILE_PATH, R_OK)) {
    fclose(fp);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  // Get file size.
  fseek(fp, 0L, SEEK_END);
  fileSize = ftell(fp);
  rewind(fp);

  // Read file data.
  fileData = (char*)malloc(fileSize);
  fread(fileData, sizeof(char), fileSize, fp);
  fclose(fp);

  time(&tm_time);
  localtime_r(&tm_time, &st_time);
  strftime(time_buff, TIME_BUFF_SIZE, WEB_DATETIME_FORMAT, &st_time);
  // Create response header.
  req = qcgireq_parse(NULL, 0);
  printf("Content-Length: %d\r\n", fileSize);
  printf("Content-Disposition: inline;filename=\"%s_%s.ndb\"\r\n", DOWNLOAD_DB_FILENAME, time_buff);
  qcgires_setcontenttype(req, "multipart/form-data");

  fflush(stdout);

  // Write response data.(sysdata file)
  fwrite(fileData, fileSize, 1, stdout);
  free(fileData);
  req->free(req);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_system_db_file_proc = {
  .field        = websvr_get_system_db_file,
  .func_make    = _websvr_get_system_db_file_make_proc,
  .func_output  = _websvr_get_system_db_file_output_proc,
  .func_send    = NULL,
  .func_receive = NULL,
};
////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////
// set system restart
WEBSVR_FIELD websvr_set_system_restart[] =
{
    {"reason",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 10, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {NULL,}
};

gint _websvr_set_system_restart_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  int reason;

  if (websvr_make_header(packet, WEBSVR_FIELD_RESTART, sizeof(int) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  reason = websvr_get_int(field, "reason");
  memcpy(packet->data, &reason, sizeof(int));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_restart_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  int result;
  memcpy(&result, packet->data, sizeof(int) );

  websvr_print_field("result", -1, "%d", result);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_restart_proc = {
    .field = websvr_set_system_restart,
    .func_make = _websvr_set_system_restart_make_proc,
    .func_output =   _websvr_set_system_restart_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

/////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_sysname_info[] =
{
    {NULL,}
};

gint _websvr_get_sysname_info_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_SYSTEM_INFO, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_sysname_info_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_SYS_INFO sysinfo;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input info data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&sysinfo, 0, sizeof(WEBSVR_SYS_INFO) );
    memcpy(&sysinfo, packet->data, sizeof(WEBSVR_SYS_INFO) );

    websvr_print_field("sysname", -1, "%s", sysinfo.sysname);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_sysname_info_proc = {
    .field = websvr_get_sysname_info,
    .func_make = _websvr_get_sysname_info_make_proc,
    .func_output =   _websvr_get_sysname_info_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};


/////////////////////////////////////////////////////////////////////////////////////////////////////////
#if DVR_TYPE == DVR_TYPE_NVR
WEBSVR_FIELD websvr_set_system_reboot[] = {
  {NULL,}
};

gint _websvr_set_system_reboot_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SYS_RESTART restart;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_RESTART, sizeof(restart)) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_reboot_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SYS_RESTART restart;

  if (packet->data == NULL) {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  memset(&restart, 0, sizeof(restart) );
  memcpy(&restart, packet->data, sizeof(restart) );

  websvr_print_field("error", -1, "%d", restart.error);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_reboot_proc = {
  .field        = websvr_set_system_reboot,
  .func_make    = _websvr_set_system_reboot_make_proc,
  .func_output  = _websvr_set_system_reboot_output_proc,
  .func_send    = NULL,
  .func_receive = NULL,
};

/////////////////////////////////////////////////////////////////////////
#endif

// VA License Key
WEBSVR_FIELD websvr_get_setup_system_license[] =
{
    {NULL,}
};

gint _websvr_get_setup_system_license_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_SETUP_SYSTEM_LICENSE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_setup_system_license_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_VA_LICENSE_DATA_LIST license_list;
    int license_cnt=0, i=0;
    char buff[WEBRA1_COMMON_SIZE]={0,};
    char value[WEBRA1_COMMON_SIZE]={0,};

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input info data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&license_list, 0, sizeof(WEBSVR_VA_LICENSE_DATA_LIST) );
    memcpy(&license_list, packet->data, sizeof(WEBSVR_VA_LICENSE_DATA_LIST) );

    if ( license_list.license_cnt == 0 )
    {
    	websvr_print_field("license_cnt", -1, "%d", license_list.license_cnt);
    }
    else
    {
    	websvr_print_field("license_cnt", -1, "%d", license_list.license_cnt);
    	for ( i = 0; i < license_list.license_cnt; i++)
    	{
    		memset(buff, 0x00, sizeof(buff));
    		snprintf(buff, WEBRA1_COMMON_SIZE - 1, "name%d", i);
    		websvr_print_field(buff, -1, "%s", license_list.name[i]);

    		memset(buff, 0x00, sizeof(buff));
    		memset(value, 0x00, sizeof(value));
    		snprintf(buff, WEBRA1_COMMON_SIZE - 1, "param%d_1", i);
    		snprintf(value, WEBRA1_COMMON_SIZE - 1, "0x%08X", license_list.param1[i]);
    		websvr_print_field(buff, -1, "%s", value);

    		memset(buff, 0x00, sizeof(buff));
    		memset(value, 0x00, sizeof(value));
    		snprintf(buff, WEBRA1_COMMON_SIZE - 1, "param%d_2", i);
    		snprintf(value, WEBRA1_COMMON_SIZE - 1, "0x%08X", license_list.param2[i]);
    		websvr_print_field(buff, -1, "%s", value);

    		memset(buff, 0x00, sizeof(buff));
    		snprintf(buff, WEBRA1_COMMON_SIZE - 1, "created%d", i);
    		websvr_print_field(buff, -1, "%d", license_list.created[i]);

    		memset(buff, 0x00, sizeof(buff));
    		snprintf(buff, WEBRA1_COMMON_SIZE - 1, "key%d", i);
    		websvr_print_field(buff, -1, "%s", license_list.key[i]);
    	}
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_setup_system_license_proc = {
    .field = websvr_get_setup_system_license,
    .func_make = _websvr_get_setup_system_license_make_proc,
    .func_output =   _websvr_get_setup_system_license_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};
WEBSVR_FIELD websvr_get_setup_system_license_cam[] =
{
	{"ch",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 63, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {NULL,}
};

gint _websvr_get_setup_system_license_cam_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	int ch;
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_SETUP_SYSTEM_LICENSE_CAM, sizeof(int) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    ch = websvr_get_int(field, "ch");
  	memcpy(packet->data, &ch, sizeof(int));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_setup_system_license_cam_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_VA_LICENSE_DATA_LIST license_list;
    int license_cnt=0, i=0;
    char buff[WEBRA1_COMMON_SIZE]={0,};
    char value[WEBRA1_COMMON_SIZE]={0,};

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input info data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&license_list, 0, sizeof(WEBSVR_VA_LICENSE_DATA_LIST) );
    memcpy(&license_list, packet->data, sizeof(WEBSVR_VA_LICENSE_DATA_LIST) );

    if ( license_list.license_cnt == 0 )
    {
    	websvr_print_field("license_cnt", -1, "%d", license_list.license_cnt);
    }
    else
    {
    	websvr_print_field("license_cnt", -1, "%d", license_list.license_cnt);
    	for ( i = 0; i < license_list.license_cnt; i++)
    	{
    		memset(buff, 0x00, sizeof(buff));
    		snprintf(buff, WEBRA1_COMMON_SIZE - 1, "name%d", i);
    		websvr_print_field(buff, -1, "%s", license_list.name[i]);

    		memset(buff, 0x00, sizeof(buff));
    		memset(value, 0x00, sizeof(value));
    		snprintf(buff, WEBRA1_COMMON_SIZE - 1, "param%d_1", i);
    		snprintf(value, WEBRA1_COMMON_SIZE - 1, "0x%08X", license_list.param1[i]);
    		websvr_print_field(buff, -1, "%s", value);

    		memset(buff, 0x00, sizeof(buff));
    		memset(value, 0x00, sizeof(value));
    		snprintf(buff, WEBRA1_COMMON_SIZE - 1, "param%d_2", i);
    		snprintf(value, WEBRA1_COMMON_SIZE - 1, "0x%08X", license_list.param2[i]);
    		websvr_print_field(buff, -1, "%s", value);

    		memset(buff, 0x00, sizeof(buff));
    		snprintf(buff, WEBRA1_COMMON_SIZE - 1, "created%d", i);
    		websvr_print_field(buff, -1, "%d", license_list.created[i]);

    		memset(buff, 0x00, sizeof(buff));
    		snprintf(buff, WEBRA1_COMMON_SIZE - 1, "key%d", i);
    		websvr_print_field(buff, -1, "%s", license_list.key[i]);
    	}
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_setup_system_license_cam_proc = {
    .field = websvr_get_setup_system_license_cam,
    .func_make = _websvr_get_setup_system_license_cam_make_proc,
    .func_output =   _websvr_get_setup_system_license_cam_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};
WEBSVR_FIELD websvr_set_setup_system_license[] =
{
	{"license_key",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 36, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
	{"created",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 4102466400, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_setup_system_license_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	WEBSVR_VA_LICENSE_SETUP_DATA key;
	
    if (websvr_make_header(packet, WEBSVR_FIELD_SET_SETUP_SYSTEM_LICENSE, sizeof(key) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&key, 0, sizeof(WEBSVR_VA_LICENSE_SETUP_DATA));
  	snprintf(key.license_key, sizeof(key.license_key), "%s", websvr_get_str(field, "license_key"));
  	key.created = websvr_get_int(field, "created");
  	memcpy(packet->data, &key, sizeof(key));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_setup_system_license_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_VA_LICENSE_SETUP_DATA license;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input info data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&license, 0, sizeof(WEBSVR_VA_LICENSE_SETUP_DATA) );
    memcpy(&license, packet->data, sizeof(WEBSVR_VA_LICENSE_SETUP_DATA) );

    websvr_print_field("ret", -1, "%d", license.ret);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_setup_system_license_proc = {
    .field = websvr_set_setup_system_license,
    .func_make = _websvr_set_setup_system_license_make_proc,
    .func_output =   _websvr_set_setup_system_license_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////
// get nand all-in-one upgrade rate
WEBSVR_FIELD websvr_set_system_nand_fw_rate[] =
{
    {NULL,}
};

gint _websvr_set_system_nand_fw_rate_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_NAND_FWUP_RATE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_system_nand_fw_rate_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_FWUP_STATE state;
  int step = 0;
  int nf_state = 0;
  int prepare_valid_noti = 0;
  int result = 0;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input info data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&state, 0x00, sizeof(state));
  memcpy(&state, packet->data, sizeof(state));

  step = state.step;
  nf_state = state.nf_state;
  prepare_valid_noti = state.prepare_valid_noti;

  // result -101 : Backup fail
  // result -100 : Upgrade fail(Need reboot or After reboot)
  // result -3 : prepare update fail (be reboot)
  // result -2 : Validate fail or upgrade fail (Do not need reboot)
  // result -1 : Local cancel
  // result 0 : None
  // result 1 : Wait local ui confirm (auto 10 sec)
  // result 2 : Valid checking
  // result 3 : backup
  // result 4 : prepare updating
  // result 5 : prepare reboot
  // result 200 : Upgrade Success

  if(prepare_valid_noti == 0 && step == 1) {
    result = -1;
  }
  else if(step == 0 && nf_state == 64) {
    result = 200;
  }
  else if(step == 0 && nf_state == 65) {
    result = -100;
  }
  else if(step == 0 && nf_state == 66) {
    result = -101;
  }
  else {
    result = step;
  }

  websvr_print_field("status", -1, "%d", result);

  websvr_print_field("s_step", -1, "%d", step);
  websvr_print_field("nf_state", -1, "%d", nf_state);
  websvr_print_field("w_step", -1, "%d", prepare_valid_noti);
  

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_system_nand_fw_rate_proc = {
    .field = websvr_set_system_nand_fw_rate,
    .func_make = _websvr_set_system_nand_fw_rate_make_proc,
    .func_output =   _websvr_set_system_nand_fw_rate_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

// GET Direct Configure URL
WEBSVR_FIELD websvr_get_setup_direct_configure[] =
{
	{NULL,}
};
gint _websvr_get_setup_direct_configure_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_DIRECT_CONFIGURE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}
gint _websvr_get_setup_direct_configure_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	// WEBSVR_GET_DIRECT_CONFIGURE direct;
	// int ch = 0;
	
	// if (packet->data == NULL)
	// {
	// 	websvr_err_handler("%s input info data error", __FUNCTION__);
	// 	return WEBSVR_ERR_RET_INTERNAL;
	// }
	
	// memset(&direct, 0, sizeof(direct) );
	// memcpy(&direct, packet->data, sizeof(direct) );

	// for (ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
	// {
	// 	if ( direct.enable[ch] )
	// 		websvr_print_field("ch%d", ch, "%s", direct.direct_url[ch]);
	// }
	return WEBSVR_ERR_RET_SUCCESS;
}
WEBSVR_PROC websvr_get_setup_direct_configure_proc = {
    .field = websvr_get_setup_direct_configure,
    .func_make = _websvr_get_setup_direct_configure_make_proc,
    .func_output =   _websvr_get_setup_direct_configure_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

// SET Direct Configure setup
WEBSVR_FIELD websvr_set_setup_direct_configure[] =
{
	{"mode",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 4, 0, WEBSVR_CHK_BOOLEAN,	NULL, {0,} ,   0},
	{"duration",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,	WEBSVR_CHK_N_OPTIONAL,  0, 86400, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,	0},
	{NULL,}

};
gint _websvr_set_setup_direct_configure_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	// WEBSVR_SET_DIRECT_CONFIGURE direct;
	
  //   if (websvr_make_header(packet, WEBSVR_FIELD_SET_DIRECT_CONFIGURE, sizeof(direct) ) != WEBSVR_ERR_RET_SUCCESS )
  //   {
  //       return WEBSVR_ERR_RET_INTERNAL;
  //   }

  //   memset(&direct, 0, sizeof(WEBSVR_SET_DIRECT_CONFIGURE));
  // 	snprintf(direct.mode, sizeof(direct.mode), "%s", websvr_get_str(field, "mode"));
  // 	direct.duration = websvr_get_int(field, "duration");
  // 	memcpy(packet->data, &direct, sizeof(direct));

    return WEBSVR_ERR_RET_SUCCESS;
}
gint _websvr_set_setup_direct_configure_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	if (packet->data == NULL)
	{
		websvr_err_handler("%s input info data error", __FUNCTION__);
		return WEBSVR_ERR_RET_INTERNAL;
	}
	return WEBSVR_ERR_RET_SUCCESS;
}
WEBSVR_PROC websvr_set_setup_direct_configure_proc = {
    .field = websvr_set_setup_direct_configure,
    .func_make = _websvr_set_setup_direct_configure_make_proc,
    .func_output =   _websvr_set_setup_direct_configure_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};
