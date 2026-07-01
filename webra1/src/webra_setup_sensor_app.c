#include "webra_fcgi.h"

/*-----------------------------------------------------------------------------
 *  EVENT & ACTION Setup Menu
 *  +-- ALARM_OUTPUT
 *  +-- EVENT NOTIFICATION
 *  +-- ALARM SENSOR
 *  +-- MOTION SENSOR
 *  +-- VIDEO LOSS
 *  +-- VCA EVENT
 *  +-- SYSTEM EVENT
 *  +-- TEXT-IN EVENT (later)
 *
 *-----------------------------------------------------------------------------*/
///////////////////////////////////////////////////////////////////////////////

void setPtzPreset(char *str, unsigned char preset[])
{
  char **tmp;
  int ch;

  tmp = g_strsplit(str, "p", -1);

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    preset[ch] = strtoul(tmp[ch], NULL, 10);
  }

  g_strfreev(tmp);
}

void getPtzPreset(const char *str, unsigned char preset[])
{
  char tmp[320] = {0,};
  char pre[4] = {0,};
  int ch;

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    snprintf(pre, sizeof(pre), "%d", preset[ch]);
    strcat(tmp, pre);

    if( ch < WEB_NUM_VIDEO_CH-1 ) {
      strcat(tmp, "p");
    }
  }

  strcpy(str, tmp);
}

/*-----------------------------------------------------------------------------
 *  ALARM OUTPUT
 *-----------------------------------------------------------------------------*/
///////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_event_alarm_output[] =
{
#if WEB_NUM_ALARM >= 1
    {"name0",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 64,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type0",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration0",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched0",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 168,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
#endif
#if WEB_NUM_ALARM >= 2
    {"name1",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 64,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type1",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration1",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched1",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 168,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
#endif
#if WEB_NUM_ALARM >= 4
    {"name2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
#endif
#if WEB_NUM_ALARM >= 5
    {"name4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
#endif
#if WEB_NUM_ALARM >= 8
    {"name5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
#endif
#if WEB_NUM_ALARM >= 9
    {"name8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type8",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration8",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
#endif
#if WEB_NUM_ALARM >= 12
    {"name9",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name10", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name11", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type9",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type10", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type11", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration9",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration10", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration11", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched9",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched10", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched11", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
#endif
#if WEB_NUM_ALARM >= 16
    {"name12", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name13", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name14", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name15", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type12", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type13", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type14", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type15", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration12", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration13", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration14", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration15", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched12", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched13", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched14", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched15", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
#endif
#if WEB_NUM_ALARM >= 17
    {"name16", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type16", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration16", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched16", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
#endif
#if WEB_NUM_ALARM == 20 // Maximum 20 (16+4)
    {"name17", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name18", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name19", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type17", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type18", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type19", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration17", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration18", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"duration19", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched17", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched18", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sched19", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 168, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
#endif
    {NULL,}
};

gint _websvr_set_event_alarm_output_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_ALARM_OUTPUT alarm_output[WEB_NUM_ALARM];
  gint ch;
  char buff[128];

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_EVENT_ALARM_OUTPUT, sizeof(alarm_output) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&alarm_output, 0, sizeof(alarm_output));

  // alarm relay in IPCAM
  for (ch = 0; ch < WEB_NUM_ALARM ; ch++)
  {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "name%d", ch);
    snprintf(alarm_output[ch].name, sizeof(alarm_output[ch].name), "%s" ,websvr_get_str(field, buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "op_type%d", ch);
    alarm_output[ch].op_type= websvr_get_int(field, buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "duration%d", ch);
    alarm_output[ch].duration= websvr_get_int(field, buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "sched%d", ch);
    snprintf(alarm_output[ch].sched, sizeof(alarm_output[ch].sched), "%s" ,websvr_get_str(field, buff));
  }

  memcpy(packet->data, &alarm_output, sizeof(alarm_output));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_event_alarm_output_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_ALARM_OUTPUT alarm_output[WEB_NUM_ALARM];
  gint ch;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&alarm_output, 0, sizeof(alarm_output) );
  memcpy(&alarm_output, packet->data, sizeof(alarm_output) );

  for (ch = 0; ch < WEB_NUM_ALARM; ch++)
  {
    websvr_print_field("name%d", ch, "%s", alarm_output[ch].name);
    websvr_print_field("relay_type%d", ch, "%d", alarm_output[ch].relay_type);
    websvr_print_field("op_type%d", ch, "%d", alarm_output[ch].op_type);
    websvr_print_field("duration%d", ch, "%d", alarm_output[ch].duration);
    websvr_print_field("sched%d", ch, "%s", alarm_output[ch].sched);

  }
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_event_alarm_output_proc = {
    .field              = websvr_set_event_alarm_output,
    .func_make          = _websvr_set_event_alarm_output_make_proc,
    .func_output        = _websvr_set_event_alarm_output_output_proc,
    .func_send          = NULL,
    .func_receive       = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_event_alarm_output[] =
{
    {NULL,}
};

gint _websvr_get_event_alarm_output_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_EVENT_ALARM_OUTPUT, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_event_alarm_output_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_ALARM_OUTPUT alarm_output[WEB_NUM_ALARM];
  gint ch;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&alarm_output, 0, sizeof(alarm_output) );
  memcpy(&alarm_output, packet->data, sizeof(alarm_output) );

  for (ch = 0; ch < WEB_NUM_ALARM; ch++)
  {
    websvr_print_field("name%d", ch, "%s", alarm_output[ch].name);
    websvr_print_field("relay_type%d", ch, "%d", alarm_output[ch].relay_type);
    websvr_print_field("op_type%d", ch, "%d", alarm_output[ch].op_type);
    websvr_print_field("duration%d", ch, "%d", alarm_output[ch].duration);
    websvr_print_field("sched%d", ch, "%s", alarm_output[ch].sched);

  }
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_event_alarm_output_proc = {
    .field								=	websvr_get_event_alarm_output,
    .func_make							=	_websvr_get_event_alarm_output_make_proc,
    .func_output						=  	_websvr_get_event_alarm_output_output_proc,
    .func_send							= 	NULL,
    .func_receive						=  	NULL,
};

/*-----------------------------------------------------------------------------
 *  EVENT & ACTION -> EVENT Notification
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_set_event_notifi[] =
{
    {"buzzer_duration",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup_duration",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup_multi",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup_spot",         WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup_duration",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup_spot",         WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 9999, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email_freq",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 60,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email_jpeg",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
#ifdef WEB_FEAT_USE_EMAIL_SERVER
    {"email_serv",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#endif
    {"email_cnt",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 8,    0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email_address0",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 60,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email_address1",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 60,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email_address2",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 60,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email_address3",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 60,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email_address4",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 60,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email_address5",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 60,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email_address6",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 60,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email_address7",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 60,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},

    {"ftp_dir_mode",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0,  3,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp_dir_path",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 32,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp_fname_mode",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0,  3,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp_fname_prefix",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 32,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp_weblink",         WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0,  1,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp_freq",            WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 9999,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp_jpeg",            WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0,  1,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp_host",            WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 32,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp_port",            WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 65535,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp_username",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 64,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp_passwd",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 16,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},

    {"sms_server",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 64,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sms_appid",           WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 64,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sms_user",            WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 64,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sms_password",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 64,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sms_sched_from",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 65535,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sms_sched_to",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 65535,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sms_count",           WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 65535,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"sms_security",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 65535,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
#if WEB_FEAT_USE_SEQURINET == 1
    {"push_freq",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 9999,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"push_pushservice",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 9999,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
#endif
    {NULL,}
};

gint _websvr_set_event_notifi_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_NOTIFI notifi;
  char buff[128];
  int i;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_EVENT_NOTIFI, sizeof(WEBSVR_EVENT_NOTIFI) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&notifi, 0, sizeof(WEBSVR_EVENT_NOTIFI));

  notifi.buzzer.duration = websvr_get_int(field, "buzzer_duration");
  notifi.display.vpopup_duration = websvr_get_int(field, "vpopup_duration");
  notifi.display.vpopup_multi = websvr_get_int(field, "vpopup_multi");
  notifi.display.vpopup_spot = websvr_get_int(field, "vpopup_spot");

  notifi.display.opopup_duration = websvr_get_int(field, "opopup_duration");
  notifi.display.opopup_spot = websvr_get_int(field, "opopup_spot");

  notifi.email.freq = websvr_get_int(field, "email_freq");
  notifi.email.jpeg = websvr_get_int(field, "email_jpeg");
#ifdef WEB_FEAT_USE_EMAIL_SERVER
  notifi.email.serv = websvr_get_int(field, "email_serv");
#endif
  notifi.email.cnt = websvr_get_int(field, "email_cnt");

  for( i=0 ; i < 8 ; i++ ) {
    snprintf(buff, sizeof(buff), "email_address%d", i);
    snprintf(notifi.email.address[i], sizeof(notifi.email.address[i]),
        "%s", websvr_get_str(field, buff));
  }

#ifdef WEB_FEAT_USE_FTP_SETTING
  notifi.ftp.dir_mode = websvr_get_int(field, "ftp_dir_mode");;
  snprintf(notifi.ftp.dir_path, sizeof(notifi.ftp.dir_path),
      "%s", websvr_get_str(field, "ftp_dir_path"));
  notifi.ftp.fname_mode = websvr_get_int(field, "ftp_fname_mode");;
  snprintf(notifi.ftp.fname_prefix, sizeof(notifi.ftp.fname_prefix),
      "%s", websvr_get_str(field, "ftp_fname_prefix"));
  notifi.ftp.weblink = websvr_get_int(field, "ftp_weblink");
  notifi.ftp.freq = websvr_get_int(field, "ftp_freq");
  notifi.ftp.jpeg = websvr_get_int(field, "ftp_jpeg");
  snprintf(notifi.ftp.host, sizeof(notifi.ftp.host),
      "%s", websvr_get_str(field, "ftp_host"));
  notifi.ftp.port = websvr_get_int(field, "ftp_port");
  snprintf(notifi.ftp.username, sizeof(notifi.ftp.username),
      "%s", websvr_get_str(field, "ftp_username"));
  snprintf(notifi.ftp.passwd, sizeof(notifi.ftp.passwd),
      "%s", websvr_get_str(field, "ftp_passwd"));
#endif

#ifdef WEB_FEAT_USE_SMS_SETTING
  snprintf(notifi.sms.server, sizeof(notifi.sms.server),
      "%s", websvr_get_str(field, "sms_server"));
  snprintf(notifi.sms.appid, sizeof(notifi.sms.appid),
      "%s", websvr_get_str(field, "sms_appid"));
  snprintf(notifi.sms.user, sizeof(notifi.sms.user),
      "%s", websvr_get_str(field, "sms_user"));
  snprintf(notifi.sms.password, sizeof(notifi.sms.password),
      "%s", websvr_get_str(field, "sms_password"));
  notifi.sms.sched_from = websvr_get_int(field, "sms_sched_from");
  notifi.sms.sched_to = websvr_get_int(field, "sms_sched_to");
  notifi.sms.count = websvr_get_int(field, "sms_count");
  notifi.sms.security = websvr_get_int(field, "sms_security");
#endif

#if WEB_FEAT_USE_SEQURINET == 1
  notifi.push.freq = websvr_get_int(field, "push_freq");
  notifi.push.pushservice = websvr_get_int(field, "push_pushservice");
#endif

  memcpy(packet->data, &notifi, sizeof(WEBSVR_EVENT_NOTIFI));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_event_notifi_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_NOTIFI notifi;
  int i;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&notifi, 0, sizeof(WEBSVR_EVENT_NOTIFI) );
  memcpy(&notifi, packet->data, sizeof(WEBSVR_EVENT_NOTIFI) );

  websvr_print_field("buzzer_duration", -1, "%d", notifi.buzzer.duration);
  websvr_print_field("vpopup_duration", -1, "%d", notifi.display.vpopup_duration);
  websvr_print_field("vpopup_multi", -1, "%d", notifi.display.vpopup_multi);
  websvr_print_field("vpopup_spot", -1, "%d", notifi.display.vpopup_spot);

  websvr_print_field("opopup_duration", -1, "%d", notifi.display.opopup_duration);
  websvr_print_field("opopup_spot", -1, "%d", notifi.display.opopup_spot);

  websvr_print_field("email_freq", -1, "%d", notifi.email.freq);
  websvr_print_field("email_jpeg", -1, "%d", notifi.email.jpeg);

#ifdef WEB_FEAT_USE_EMAIL_SERVER
  websvr_print_field("email_serv", -1, "%d", notifi.email.serv);
#endif

  websvr_print_field("email_cnt", -1, "%d", notifi.email.cnt);

  for( i=0 ; i < 8 ; i++ ) {
    if( i < notifi.email.cnt ) {
      websvr_print_field("email_address%d", i, "%s", notifi.email.address[i]);
    } else {
      websvr_print_field("email_address%d", i, "%s", "");
    }
  }

#ifdef WEB_FEAT_USE_FTP_SETTING
  websvr_print_field("ftp_dir_mode", -1, "%d", notifi.ftp.dir_mode);
  websvr_print_field("ftp_dir_path", i, "%s", notifi.ftp.dir_path);
  websvr_print_field("ftp_fname_mode", -1, "%d", notifi.ftp.fname_mode);
  websvr_print_field("ftp_fname_prefix", i, "%s", notifi.ftp.fname_prefix);
  websvr_print_field("ftp_weblink", -1, "%d", notifi.ftp.weblink);
  websvr_print_field("ftp_freq", -1, "%d", notifi.ftp.freq);
  websvr_print_field("ftp_jpeg", -1, "%d", notifi.ftp.jpeg);
  websvr_print_field("ftp_host", i, "%s", notifi.ftp.host);
  websvr_print_field("ftp_port", -1, "%d", notifi.ftp.port);
  websvr_print_field("ftp_username", i, "%s", notifi.ftp.username);
  websvr_print_field("ftp_passwd", i, "%s", notifi.ftp.passwd);
#endif

#ifdef WEB_FEAT_USE_SMS_SETTING
  websvr_print_field("sms_server", i, "%s", notifi.sms.server);
  websvr_print_field("sms_appid", i, "%s", notifi.sms.appid);
  websvr_print_field("sms_user", i, "%s", notifi.sms.user);
  websvr_print_field("sms_password", i, "%s", notifi.sms.password);
  websvr_print_field("sms_sched_from", -1, "%d", notifi.sms.sched_from);
  websvr_print_field("sms_sched_to", -1, "%d", notifi.sms.sched_to);
  websvr_print_field("sms_count", -1, "%d", notifi.sms.count);
  websvr_print_field("sms_security", -1, "%d", notifi.sms.security);
#endif

#if WEB_FEAT_USE_SEQURINET == 1
  websvr_print_field("push_freq", i, "%d", notifi.push.freq);
  websvr_print_field("push_pushservice", i, "%d", notifi.push.pushservice);
#endif

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_event_notifi_proc = {
    .field              = websvr_set_event_notifi,
    .func_make          = _websvr_set_event_notifi_make_proc,
    .func_output        = _websvr_set_event_notifi_output_proc,
    .func_send          = NULL,
    .func_receive       = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_event_notifi[] =
{
    {NULL,}
};

gint _websvr_get_event_notifi_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_EVENT_NOTIFI, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_event_notifi_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_NOTIFI notifi;
  int i;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&notifi, 0, sizeof(WEBSVR_EVENT_NOTIFI) );
  memcpy(&notifi, packet->data, sizeof(WEBSVR_EVENT_NOTIFI) );

  websvr_print_field("buzzer_duration", -1, "%d", notifi.buzzer.duration);

  websvr_print_field("vpopup_duration", -1, "%d", notifi.display.vpopup_duration);
  websvr_print_field("vpopup_multi", -1, "%d", notifi.display.vpopup_multi);
  websvr_print_field("vpopup_spot", -1, "%d", notifi.display.vpopup_spot);

  websvr_print_field("opopup_duration", -1, "%d", notifi.display.opopup_duration);
  websvr_print_field("opopup_spot", -1, "%d", notifi.display.opopup_spot);

  websvr_print_field("email_freq", -1, "%d", notifi.email.freq);
  websvr_print_field("email_jpeg", -1, "%d", notifi.email.jpeg);
#ifdef WEB_FEAT_USE_EMAIL_SERVER
  websvr_print_field("email_serv", -1, "%d", notifi.email.serv);
#endif
  websvr_print_field("email_cnt", -1, "%d", notifi.email.cnt);

  for( i=0 ; i < 8 ; i++ ) {
    if( i < notifi.email.cnt ) {
      websvr_print_field("email_address%d", i, "%s", notifi.email.address[i]);
    } else {
      websvr_print_field("email_address%d", i, "%s", "");
    }
  }
#ifdef WEB_FEAT_USE_FTP_SETTING
  websvr_print_field("ftp_dir_mode", -1, "%d", notifi.ftp.dir_mode);
  websvr_print_field("ftp_dir_path", i, "%s", notifi.ftp.dir_path);
  websvr_print_field("ftp_fname_mode", -1, "%d", notifi.ftp.fname_mode);
  websvr_print_field("ftp_fname_prefix", i, "%s", notifi.ftp.fname_prefix);
  websvr_print_field("ftp_weblink", -1, "%d", notifi.ftp.weblink);
  websvr_print_field("ftp_freq", -1, "%d", notifi.ftp.freq);
  websvr_print_field("ftp_jpeg", -1, "%d", notifi.ftp.jpeg);
  websvr_print_field("ftp_host", i, "%s", notifi.ftp.host);
  websvr_print_field("ftp_port", -1, "%d", notifi.ftp.port);
  websvr_print_field("ftp_username", i, "%s", notifi.ftp.username);
  websvr_print_field("ftp_passwd", i, "%s", notifi.ftp.passwd);
#endif

#ifdef WEB_FEAT_USE_SMS_SETTING
  websvr_print_field("sms_server", i, "%s", notifi.sms.server);
  websvr_print_field("sms_appid", i, "%s", notifi.sms.appid);
  websvr_print_field("sms_user", i, "%s", notifi.sms.user);
  websvr_print_field("sms_password", i, "%s", notifi.sms.password);
  websvr_print_field("sms_sched_from", -1, "%d", notifi.sms.sched_from);
  websvr_print_field("sms_sched_to", -1, "%d", notifi.sms.sched_to);
  websvr_print_field("sms_count", -1, "%d", notifi.sms.count);
  websvr_print_field("sms_security", -1, "%d", notifi.sms.security);
#endif

#if WEB_FEAT_USE_SEQURINET == 1
  websvr_print_field("push_freq", -1, "%d", notifi.push.freq);
  websvr_print_field("push_pushservice", -1, "%d", notifi.push.pushservice);
#endif

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_event_notifi_proc = {
    .field          = websvr_get_event_notifi,
    .func_make      = _websvr_get_event_notifi_make_proc,
    .func_output    = _websvr_get_event_notifi_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

#ifdef WEB_FEAT_USE_FTP_SETTING
///////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_test_event_ftp[] =
{
    {"ftp_server",            WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 32,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp_port",            WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 65535,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp_user",        WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 64,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp_passwd",          WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 16,   0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {NULL,}
};

gint _websvr_test_event_ftp_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_FTP ftp;

  if (websvr_make_header(packet, WEBSVR_FIELD_TEST_EVENT_FTP, sizeof(WEBSVR_EVENT_FTP) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&ftp, 0, sizeof(WEBSVR_EVENT_FTP));

  snprintf(ftp.server, sizeof(ftp.server),
      "%s", websvr_get_str(field, "ftp_server"));
  ftp.port = websvr_get_int(field, "ftp_port");
  snprintf(ftp.user, sizeof(ftp.user),
      "%s", websvr_get_str(field, "ftp_user"));
  snprintf(ftp.passwd, sizeof(ftp.passwd),
      "%s", websvr_get_str(field, "ftp_passwd"));

  memcpy(packet->data, &ftp, sizeof(WEBSVR_EVENT_FTP));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_test_event_ftp_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_FTP ftp;
  int i = -1;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&ftp, 0, sizeof(WEBSVR_EVENT_FTP) );
  memcpy(&ftp, packet->data, sizeof(WEBSVR_EVENT_FTP) );

  websvr_print_field("ftp_server", i, "%s", ftp.server);
  websvr_print_field("ftp_port", -1, "%d", ftp.port);
  websvr_print_field("ftp_user", i, "%s", ftp.user);
  websvr_print_field("ftp_passwd", i, "%s", ftp.passwd);
  websvr_print_field("ftp_ret", i, "%d", ftp.ret);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_test_event_ftp_proc = {
    .field          = websvr_test_event_ftp,
    .func_make      = _websvr_test_event_ftp_make_proc,
    .func_output    = _websvr_test_event_ftp_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

#endif


#ifdef WEB_FEAT_USE_SMS_SETTING
///////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_test_event_sms[] =
{
    {"server",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"appid",     WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"user",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"password",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"number",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {NULL,}
};

gint _websvr_test_event_sms_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_SMS_TEST sms;

  if (websvr_make_header(packet, WEBSVR_FIELD_TEST_EVENT_SMS, sizeof(WEB_SMS_TEST) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&sms, 0, sizeof(WEB_SMS_TEST));

  snprintf(sms.server, sizeof(sms.server), "%s", websvr_get_str(field, "server"));
  snprintf(sms.appid, sizeof(sms.appid), "%s", websvr_get_str(field, "appid"));
  snprintf(sms.user, sizeof(sms.user), "%s", websvr_get_str(field, "user"));
  snprintf(sms.password, sizeof(sms.password), "%s", websvr_get_str(field, "password"));
  snprintf(sms.number, sizeof(sms.number), "%s", websvr_get_str(field, "number"));

  memcpy(packet->data, &sms, sizeof(WEB_SMS_TEST));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_test_event_sms_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEB_SMS_TEST sms;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&sms, packet->data, sizeof(WEB_SMS_TEST) );

  websvr_print_field("server", -1, "%s", sms.server);
  websvr_print_field("appid", -1, "%s", sms.appid);
  websvr_print_field("user", -1, "%s", sms.user);
  websvr_print_field("password", -1, "%s", sms.password);
  websvr_print_field("number", -1, "%s", sms.number);
  websvr_print_field("ret", -1, "%d", sms.ret);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_test_event_sms_proc = {
    .field          = websvr_test_event_sms,
    .func_make      = _websvr_test_event_sms_make_proc,
    .func_output    = _websvr_test_event_sms_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};
#endif

/*-----------------------------------------------------------------------------
 *  ALARM SENSOR
 *-----------------------------------------------------------------------------*/
///////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_event_alarm_sensor[] =
{
#if WEB_NUM_SENSOR >= 1
    {"name0",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type0",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera0",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout0",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer0",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup0",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup0",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email0",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp0",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile0",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush0",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ptzpre0",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz0",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#if WEB_NUM_SENSOR >= 4
    {"name1",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type1",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera1",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout1",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email1",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile1",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush1",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name2",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type2",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera2",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout2",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email2",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile2",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush2",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name3",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type3",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera3",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout3",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer3",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup3",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup3",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email3",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp3",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile3",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush3",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ptzpre1",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre2",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre3",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz3",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#if WEB_NUM_SENSOR >= 6
    {"name4",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type4",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera4",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout4",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer4",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup4",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup4",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email4",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp4",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile4",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush4",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name5",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type5",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera5",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout5",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer5",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup5",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup5",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email5",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp5",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile5",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush5",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ptzpre4",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre5",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz4",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz5",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#if WEB_NUM_SENSOR >= 8
    {"name6",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type6",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera6",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout6",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer6",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup6",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup6",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email6",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp6",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile6",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush6",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name7",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type7",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera7",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout7",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer7",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup7",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup7",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email7",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp7",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile7",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush7",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ptzpre6",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre7",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz6",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz7",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#if WEB_NUM_SENSOR >= 10
    {"name8",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type8",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera8",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout8",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer8",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup8",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup8",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email8",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp8",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile8",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush8",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name9",       WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type9",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera9",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout9",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer9",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup9",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup9",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email9",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp9",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile9",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush9",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ptzpre8",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre9",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz8",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz9",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#if WEB_NUM_SENSOR >= 16
    {"name10",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type10",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera10",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout10",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer10",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup10",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup10",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email10",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp10",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name11",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type11",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera11",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout11",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer11",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup11",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup11",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email11",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp11",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name12",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type12",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera12",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout12",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer12",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup12",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup12",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email12",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp12",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name13",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type13",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera13",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout13",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer13",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup13",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup13",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email13",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp13",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name14",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type14",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera14",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout14",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer14",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup14",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup14",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email14",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp14",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name15",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type15",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera15",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout15",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer15",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup15",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup15",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email15",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp15",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ptzpre10",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre11",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre12",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre13",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre14",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre15",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz10",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz11",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz12",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz13",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz14",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz15",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#if WEB_NUM_SENSOR == 18
    {"name16",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type16",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera16",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout16",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer16",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup16",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup16",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email16",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp16",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile16",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush16",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"name17",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"op_type17",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera17",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout17",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"buzzer17",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"vpopup17",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"opopup17",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"email17",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ftp17",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile17",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush17",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ptzpre16",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre17",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz16",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz17",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
    {NULL,}
};

gint _websvr_set_event_event_alarm_sensor_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_SENSOR alarm_sensor[WEB_NUM_SENSOR];
  gint ch;
  char buff[128];
  char ptzpre[320] = {0,};

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_EVENT_ALARM_SENSOR, sizeof(alarm_sensor) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&alarm_sensor, 0, sizeof(alarm_sensor));


  for (ch=0 ; ch < WEB_NUM_SENSOR ; ch++) {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "name%d", ch);
    snprintf(alarm_sensor[ch].name, sizeof(alarm_sensor[ch].name), "%s" ,websvr_get_str(field, buff));
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "op_type%d", ch);
    alarm_sensor[ch].op_type = websvr_get_int(field, buff);
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "lcamera%d", ch);
    snprintf(alarm_sensor[ch].lcamera, sizeof(alarm_sensor[ch].lcamera), "%s" ,websvr_get_str(field, buff));
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "arout%d", ch);
    snprintf(alarm_sensor[ch].arout, sizeof(alarm_sensor[ch].arout), "%s" ,websvr_get_str(field, buff));
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "buzzer%d", ch);
    alarm_sensor[ch].buzzer = websvr_get_int(field, buff);
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "vpopup%d", ch);
    alarm_sensor[ch].vpopup = websvr_get_int(field, buff);
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "opopup%d", ch);
    alarm_sensor[ch].opopup = websvr_get_int(field, buff);
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "email%d", ch);
    alarm_sensor[ch].email = websvr_get_int(field, buff);
#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "ftp%d", ch);
    alarm_sensor[ch].ftp = websvr_get_int(field, buff);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "mobile%d", ch);
    alarm_sensor[ch].mobile = websvr_get_int(field, buff);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "mobilepush%d", ch);
    alarm_sensor[ch].mobilepush = websvr_get_int(field, buff);
#endif
    // ptz preset
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "ptzpre%d", ch);
    snprintf(ptzpre, sizeof(ptzpre), "%s", websvr_get_str(field, buff));
    setPtzPreset(ptzpre, alarm_sensor[ch].ptzpre);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usePtz%d", ch);
    alarm_sensor[ch].usePtz = websvr_get_int(field, buff);
  }

  memcpy(packet->data, &alarm_sensor, sizeof(alarm_sensor));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_event_event_alarm_sensor_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_SENSOR alarm_sensor[WEB_NUM_SENSOR];
  gint ch;
  char ptzpreStr[320] = {0,};

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&alarm_sensor, 0, sizeof(alarm_sensor) );
  memcpy(&alarm_sensor, packet->data, sizeof(alarm_sensor) );

  for (ch = 0; ch < WEB_NUM_SENSOR; ch++)
  {
    websvr_print_field("name%d",    ch, "%s", alarm_sensor[ch].name);
    websvr_print_field("op_type%d", ch, "%d", alarm_sensor[ch].op_type);
    websvr_print_field("lcamera%d", ch, "%s", alarm_sensor[ch].lcamera);
    websvr_print_field("arout%d",   ch, "%s", alarm_sensor[ch].arout);
    websvr_print_field("buzzer%d",  ch, "%d", alarm_sensor[ch].buzzer);
    websvr_print_field("vpopup%d",  ch, "%d", alarm_sensor[ch].vpopup);
    websvr_print_field("opopup%d",  ch, "%d", alarm_sensor[ch].opopup);
    websvr_print_field("email%d",   ch, "%d", alarm_sensor[ch].email);
#ifdef WEB_FEAT_USE_FTP_SETTING
    websvr_print_field("ftp%d",     ch, "%d", alarm_sensor[ch].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    websvr_print_field("mobile%d",     ch, "%d", alarm_sensor[ch].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    websvr_print_field("mobilepush%d",     ch, "%d", alarm_sensor[ch].mobilepush);
#endif
    // ptz preset
    getPtzPreset(ptzpreStr,alarm_sensor[ch].ptzpre);
    websvr_print_field("ptzpre%d", ch, "%s", ptzpreStr);
    websvr_print_field("usePtz%d", ch, "%d", alarm_sensor[ch].usePtz);
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_event_alarm_sensor_proc = {
    .field              = websvr_set_event_alarm_sensor,
    .func_make          = _websvr_set_event_event_alarm_sensor_make_proc,
    .func_output        = _websvr_set_event_event_alarm_sensor_output_proc,
    .func_send          = NULL,
    .func_receive       = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_event_alarm_sensor[] =
{
    {NULL,}
};

gint _websvr_get_event_alarm_sensor_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_EVENT_ALARM_SENSOR, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_event_alarm_sensor_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_SENSOR alarm_sensor[WEB_NUM_SENSOR];
  gint ch;
  char ptzpreStr[320] = {0,};

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&alarm_sensor, 0, sizeof(alarm_sensor) );
  memcpy(&alarm_sensor, packet->data, sizeof(alarm_sensor) );

  for (ch = 0; ch < WEB_NUM_SENSOR; ch++)
  {
    websvr_print_field("name%d",    ch, "%s", alarm_sensor[ch].name);
    websvr_print_field("op_type%d", ch, "%d", alarm_sensor[ch].op_type);
    websvr_print_field("lcamera%d", ch, "%s", alarm_sensor[ch].lcamera);
    websvr_print_field("arout%d",   ch, "%s", alarm_sensor[ch].arout);
    websvr_print_field("buzzer%d",  ch, "%d", alarm_sensor[ch].buzzer);
    websvr_print_field("vpopup%d",  ch, "%d", alarm_sensor[ch].vpopup);
    websvr_print_field("opopup%d",  ch, "%d", alarm_sensor[ch].opopup);
    websvr_print_field("email%d",   ch, "%d", alarm_sensor[ch].email);
#ifdef WEB_FEAT_USE_FTP_SETTING
    websvr_print_field("ftp%d",   ch, "%d", alarm_sensor[ch].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    websvr_print_field("mobile%d",     ch, "%d", alarm_sensor[ch].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    websvr_print_field("mobilepush%d",     ch, "%d", alarm_sensor[ch].mobilepush);
#endif
    // ptz preset
    getPtzPreset(ptzpreStr,alarm_sensor[ch].ptzpre);
    websvr_print_field("ptzpre%d", ch, "%s", ptzpreStr);
    websvr_print_field("usePtz%d", ch, "%d", alarm_sensor[ch].usePtz);
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_event_alarm_sensor_proc = {
    .field          = websvr_get_event_alarm_sensor,
    .func_make      = _websvr_get_event_alarm_sensor_make_proc,
    .func_output    = _websvr_get_event_alarm_sensor_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

gint _websvr_get_event_alarm_input_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_SENSOR alarm_sensor[WEB_NUM_SENSOR];
  gint ch;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&alarm_sensor, 0, sizeof(alarm_sensor) );
  memcpy(&alarm_sensor, packet->data, sizeof(alarm_sensor) );

  for (ch = 0; ch < WEB_NUM_SENSOR; ch++)
  {
    websvr_print_field("operation%d", ch, "%d", 1);
    websvr_print_field("desc%d", ch, "%s", alarm_sensor[ch].name);
    websvr_print_field("type%d", ch, "%d", alarm_sensor[ch].op_type);
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_event_alarm_input_proc = {
    .field          = websvr_get_event_alarm_sensor,
    .func_make      = _websvr_get_event_alarm_sensor_make_proc,
    .func_output    = _websvr_get_event_alarm_input_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

/*-----------------------------------------------------------------------------
 *  MOTION SENSOR
 *-----------------------------------------------------------------------------*/
///////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_event_motion[] =
{
#if WEB_NUM_VIDEO_CH >= 4
    {"interval0",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout0",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer0",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup0",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email0",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp0",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile0",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush0",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"interval1",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout1",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email1",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile1",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush1",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"interval2",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout2",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email2",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile2",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush2",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"interval3",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout3",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer3",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup3",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email3",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp3",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile3",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush3",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ptzpre0", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre1", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre2", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre3", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz0", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz1", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz2", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz3", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#if WEB_NUM_VIDEO_CH >= 8
    {"interval4",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout4",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer4",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup4",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email4",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp4",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile4",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush4",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"interval5",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout5",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer5",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup5",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email5",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp5",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile5",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush5",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"interval6",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout6",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer6",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup6",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email6",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp6",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile6",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush6",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"interval7",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout7",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer7",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup7",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email7",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp7",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile7",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush7",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ptzpre4", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre5", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre6", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre7", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz4", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz5", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz6", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz7", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#if WEB_NUM_VIDEO_CH == 16
    {"interval8",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout8",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer8",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup8",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email8",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp8",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile8",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush8",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"interval9",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout9",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer9",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup9",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email9",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp9",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile9",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush9",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"interval10",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout10",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer10",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup10",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email10",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp10",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"interval11",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout11",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer11",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup11",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email11",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp11",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"interval12",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout12",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer12",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup12",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email12",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp12",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"interval13",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout13",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer13",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup13",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email13",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp13",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"interval14",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout14",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer14",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup14",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email14",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp14",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"interval15",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 9999,    0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout15",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer15",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup15",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email15",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp15",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobile15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"mobilepush15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ptzpre8", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre9", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre10",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre11",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre12",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre13",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre14",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre15",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz8", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz9", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
    {NULL,}
};

gint _websvr_set_event_motion_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_MOTION motion[WEB_NUM_VIDEO_CH];
  int ch;
  char buff[128];
  char ptzpre[320] = {0,};

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_EVENT_MOTION, sizeof(motion) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&motion, 0, sizeof(motion));

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    /* ignore interval */
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "interval%d", ch);
    motion[ch].interval = websvr_get_int(field,buff);

    /* alarm out */
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "arout%d", ch);
    snprintf(motion[ch].arout,  sizeof(motion[ch].arout),  "%s" ,
        websvr_get_str(field, buff));

    /* buzzer */
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "buzzer%d", ch);
    motion[ch].buzzer = websvr_get_int(field,buff);

    /* video popup */
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "vpopup%d", ch);
    motion[ch].vpopup = websvr_get_int(field,buff);

    /* email popup */
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "email%d", ch);
    motion[ch].email = websvr_get_int(field,buff);

#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "ftp%d", ch);
    motion[ch].ftp = websvr_get_int(field,buff);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "mobile%d", ch);
    motion[ch].mobile = websvr_get_int(field,buff);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "mobilepush%d", ch);
    motion[ch].mobilepush = websvr_get_int(field,buff);
#endif
    // ptz preset
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "ptzpre%d", ch);
    snprintf(ptzpre, sizeof(ptzpre), "%s", websvr_get_str(field, buff));
    setPtzPreset(ptzpre, motion[ch].ptzpre);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usePtz%d", ch);
    motion[ch].usePtz = websvr_get_int(field, buff);
  }

  memcpy(packet->data, &motion, sizeof(motion));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_event_motion_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_MOTION motion[WEB_NUM_VIDEO_CH];
  int ch;
  char ptzpreStr[320] = {0,};

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&motion, 0, sizeof(motion) );
  memcpy(&motion, packet->data, sizeof(motion) );

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    websvr_print_field("interval%d", ch, "%d", motion[ch].interval);
    websvr_print_field("arout%d", ch, "%s", motion[ch].arout);
    websvr_print_field("buzzer%d", ch, "%d", motion[ch].buzzer);
    websvr_print_field("vpopup%d", ch, "%d", motion[ch].vpopup);
    websvr_print_field("email%d", ch, "%d", motion[ch].email);
#ifdef WEB_FEAT_USE_FTP_SETTING
    websvr_print_field("ftp%d", ch, "%d", motion[ch].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    websvr_print_field("mobile%d", ch, "%d", motion[ch].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    websvr_print_field("mobilepush%d", ch, "%d", motion[ch].mobilepush);
#endif
    // ptz preset
    getPtzPreset(ptzpreStr,motion[ch].ptzpre);
    websvr_print_field("ptzpre%d", ch, "%s", ptzpreStr);
    websvr_print_field("usePtz%d", ch, "%d", motion[ch].usePtz);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_event_motion_proc = {
    .field              = websvr_set_event_motion,
    .func_make          = _websvr_set_event_motion_make_proc,
    .func_output        = _websvr_set_event_motion_output_proc,
    .func_send          = NULL,
    .func_receive       = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_event_motion[] =
{
    {NULL,}
};

gint _websvr_get_event_motion_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_EVENT_MOTION, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_event_motion_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_MOTION motion[WEB_NUM_VIDEO_CH];
  int ch;
  char ptzpreStr[320] = {0,};

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&motion, 0, sizeof(motion) );
  memcpy(&motion, packet->data, sizeof(motion) );

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    websvr_print_field("interval%d", ch, "%d", motion[ch].interval);
    websvr_print_field("arout%d", ch, "%s", motion[ch].arout);
    websvr_print_field("buzzer%d", ch, "%d", motion[ch].buzzer);
    websvr_print_field("vpopup%d", ch, "%d", motion[ch].vpopup);
    websvr_print_field("email%d", ch, "%d", motion[ch].email);
#ifdef WEB_FEAT_USE_FTP_SETTING
    websvr_print_field("ftp%d", ch, "%d", motion[ch].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    websvr_print_field("mobile%d", ch, "%d", motion[ch].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    websvr_print_field("mobilepush%d", ch, "%d", motion[ch].mobilepush);
#endif
    // ptz preset
    getPtzPreset(ptzpreStr,motion[ch].ptzpre);
    websvr_print_field("ptzpre%d", ch, "%s", ptzpreStr);
    websvr_print_field("usePtz%d", ch, "%d", motion[ch].usePtz);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_event_motion_proc = {
    .field          = websvr_get_event_motion,
    .func_make      = _websvr_get_event_motion_make_proc,
    .func_output    = _websvr_get_event_motion_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

///////////////////////////////////////////////////////////////////////////////

/*-----------------------------------------------------------------------------
 *  EVENT & ACTION -> VIDEO LOSS
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_set_event_vloss[] =
{
#if WEB_NUM_VIDEO_CH >= 4
    {"arout0",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"arout1",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"arout2",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"arout3",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email0",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email1",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email2",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email3",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp0",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp3",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile0",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile1",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile2",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile3",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush0",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush1",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush2",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush3",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre0",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre1",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre2",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre3",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#ifdef WEB_FEAT_VLOSS_IGNORING_INTERVAL
    {"vlossIgnoreInterval0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 20 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 20 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 20 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 20 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#endif
#if WEB_NUM_VIDEO_CH >= 8
    {"arout4",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"arout5",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"arout6",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"arout7",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email4",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email5",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email6",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email7",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp4",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp5",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp6",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp7",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile4",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile5",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile6",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile7",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush4",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush5",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush6",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush7",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre4",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre5",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre6",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre7",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#ifdef WEB_FEAT_VLOSS_IGNORING_INTERVAL
    {"vlossIgnoreInterval0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#endif
#if WEB_NUM_VIDEO_CH == 16
    {"arout8",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"arout9",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"arout10", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"arout11", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"arout12", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"arout13", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"arout14", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"arout15", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer8", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer9", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email8",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email9",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email10", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email11", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email12", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email13", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email14", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email15", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp8",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp9",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp10",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp11",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp12",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp13",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp14",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp15",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile8",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile9",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush8",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush9",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre8", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre9", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre10",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre11",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre12",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre13",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre14",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre15",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz8", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz9", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#ifdef WEB_FEAT_VLOSS_IGNORING_INTERVAL
    {"vlossIgnoreInterval0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval8",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval9",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval10",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval11",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval12",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval13",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval14",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vlossIgnoreInterval15",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 15 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#endif
    {NULL,}
};

gint _websvr_set_event_vloss_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_VLOSS vloss[WEB_NUM_VIDEO_CH];
  char buff[128];
  char ptzpre[320] = {0,};

  gint ch;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_EVENT_VLOSS, sizeof(vloss) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&vloss, 0, sizeof(vloss));

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "arout%d", ch);
    snprintf(vloss[ch].arout, sizeof(vloss[ch].arout), "%s", websvr_get_str(field, buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "buzzer%d", ch);
    vloss[ch].buzzer = websvr_get_int(field, buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "email%d", ch);
    vloss[ch].email = websvr_get_int(field, buff);
#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "ftp%d", ch);
    vloss[ch].ftp = websvr_get_int(field, buff);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "mobile%d", ch);
    vloss[ch].mobile = websvr_get_int(field, buff);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "mobilepush%d", ch);
    vloss[ch].mobilepush = websvr_get_int(field, buff);
#endif
    // ptz preset
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "ptzpre%d", ch);
    snprintf(ptzpre, sizeof(ptzpre), "%s", websvr_get_str(field, buff));
    setPtzPreset(ptzpre, vloss[ch].ptzpre);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usePtz%d", ch);
    vloss[ch].usePtz = websvr_get_int(field, buff);

#ifdef WEB_FEAT_VLOSS_IGNORING_INTERVAL
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "vlossIgnoreInterval%d", ch);
    vloss[ch].vlossIgnoreInterval = websvr_get_int(field, buff);
#endif
  }

  memcpy(packet->data, &vloss, sizeof(vloss));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_event_vloss_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_VLOSS vloss[WEB_NUM_VIDEO_CH];
  char ptzpreStr[320] = {0,};
  gint ch;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&vloss, 0, sizeof(vloss) );
  memcpy(&vloss, packet->data, sizeof(vloss) );

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    websvr_print_field("arout%d", ch, "%s", vloss[ch].arout);
    websvr_print_field("buzzer%d", ch, "%d", vloss[ch].buzzer);
    websvr_print_field("email%d", ch, "%d", vloss[ch].email);
#ifdef WEB_FEAT_USE_FTP_SETTING
    websvr_print_field("ftp%d", ch, "%d", vloss[ch].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    websvr_print_field("mobile%d", ch, "%d", vloss[ch].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    websvr_print_field("mobilepush%d", ch, "%d", vloss[ch].mobilepush);
#endif
    // ptz preset
    getPtzPreset(ptzpreStr,vloss[ch].ptzpre);
    websvr_print_field("ptzpre%d", ch, "%s", ptzpreStr);
    websvr_print_field("usePtz%d", ch, "%d", vloss[ch].usePtz);
#ifdef WEB_FEAT_VLOSS_IGNORING_INTERVAL
    websvr_print_field("vlossIgnoreInterval%d", ch, "%d", vloss[ch].vlossIgnoreInterval);
#endif
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_event_vloss_proc = {
    .field								=	websvr_set_event_vloss,
    .func_make							=	_websvr_set_event_vloss_make_proc,
    .func_output						=  	_websvr_set_event_vloss_output_proc,
    .func_send							= 	NULL,
    .func_receive						=  	NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_event_vloss[] =
{
    {NULL,}
};

gint _websvr_get_event_vloss_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_EVENT_VLOSS, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_event_vloss_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_VLOSS vloss[WEB_NUM_VIDEO_CH];
  char ptzpreStr[320] = {0,};
  gint ch;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&vloss, 0, sizeof(vloss) );
  memcpy(&vloss, packet->data, sizeof(vloss) );

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    websvr_print_field("arout%d", ch, "%s", vloss[ch].arout);
    websvr_print_field("buzzer%d", ch, "%d", vloss[ch].buzzer);
    websvr_print_field("email%d", ch, "%d", vloss[ch].email);
#ifdef WEB_FEAT_USE_FTP_SETTING
    websvr_print_field("ftp%d", ch, "%d", vloss[ch].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    websvr_print_field("mobile%d", ch, "%d", vloss[ch].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    websvr_print_field("mobilepush%d", ch, "%d", vloss[ch].mobilepush);
#endif
    // ptz preset
    getPtzPreset(ptzpreStr,vloss[ch].ptzpre);
    websvr_print_field("ptzpre%d", ch, "%s", ptzpreStr);
    websvr_print_field("usePtz%d", ch, "%d", vloss[ch].usePtz);
#ifdef WEB_FEAT_VLOSS_IGNORING_INTERVAL    
    websvr_print_field("vlossIgnoreInterval%d", ch, "%d", vloss[ch].vlossIgnoreInterval);
#endif
  }


  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_event_vloss_proc = {
    .field								=	websvr_get_event_vloss,
    .func_make							=	_websvr_get_event_vloss_make_proc,
    .func_output						=  	_websvr_get_event_vloss_output_proc,
    .func_send							= 	NULL,
    .func_receive						=  	NULL,
};

/*-----------------------------------------------------------------------------
 *  EVENT & ACTION -> VCA EVENT
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_set_event_vca[] =
{
#if WEB_NUM_VIDEO_CH >= 4
    {"buzzer0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email0",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email1",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email2",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email3",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp0",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp3",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile0",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile1",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile2",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile3",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush0",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush1",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush2",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush3",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#if WEB_NUM_VIDEO_CH >= 8
    {"buzzer4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email4",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email5",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email6",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email7",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp4",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp5",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp6",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp7",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile4",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile5",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile6",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile7",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush4",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush5",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush6",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush7",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#if WEB_NUM_VIDEO_CH == 16
    {"buzzer8", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer9", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"buzzer15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup8", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup9", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"vpopup15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email8",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email9",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email10", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email11", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email12", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email13", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email14", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"email15", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp8",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp9",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp10",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp11",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp12",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp13",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp14",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ftp15",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile8",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile9",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobile15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush8",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush9",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"mobilepush15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
    {NULL,}
};

gint _websvr_set_event_vca_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_VCA vca[WEB_NUM_VIDEO_CH];
  char buff[128];

  gint ch;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_EVENT_VCA, sizeof(vca) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&vca, 0, sizeof(vca));

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "buzzer%d", ch);
    vca[ch].buzzer = websvr_get_int(field, buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "vpopup%d", ch);
    vca[ch].vpopup = websvr_get_int(field, buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "email%d", ch);
    vca[ch].email = websvr_get_int(field, buff);
#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "ftp%d", ch);
    vca[ch].ftp = websvr_get_int(field, buff);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "mobile%d", ch);
    vca[ch].mobile = websvr_get_int(field, buff);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "mobilepush%d", ch);
    vca[ch].mobilepush = websvr_get_int(field, buff);
#endif
  }

  memcpy(packet->data, &vca, sizeof(vca));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_event_vca_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_VCA vca[WEB_NUM_VIDEO_CH];
  gint ch;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&vca, 0, sizeof(vca) );
  memcpy(&vca, packet->data, sizeof(vca) );

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    websvr_print_field("buzzer%d", ch, "%d", vca[ch].buzzer);
    websvr_print_field("vpopup%d", ch, "%d", vca[ch].vpopup);
    websvr_print_field("email%d", ch, "%d", vca[ch].email);
#ifdef WEB_FEAT_USE_FTP_SETTING
    websvr_print_field("ftp%d", ch, "%d", vca[ch].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    websvr_print_field("mobile%d", ch, "%d", vca[ch].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    websvr_print_field("mobilepush%d", ch, "%d", vca[ch].mobilepush);
#endif
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_event_vca_proc = {
    .field								=	websvr_set_event_vca,
    .func_make							=	_websvr_set_event_vca_make_proc,
    .func_output						=  	_websvr_set_event_vca_output_proc,
    .func_send							= 	NULL,
    .func_receive						=  	NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_event_vca[] =
{
    {NULL,}
};

gint _websvr_get_event_vca_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_EVENT_VCA, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_event_vca_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_VCA vca[WEB_NUM_VIDEO_CH];

  gint ch;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&vca, 0, sizeof(vca) );
  memcpy(&vca, packet->data, sizeof(vca) );

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    websvr_print_field("buzzer%d", ch, "%d", vca[ch].buzzer);
    websvr_print_field("vpopup%d", ch, "%d", vca[ch].vpopup);
    websvr_print_field("email%d", ch, "%d", vca[ch].email);
#ifdef WEB_FEAT_USE_FTP_SETTING
    websvr_print_field("ftp%d", ch, "%d", vca[ch].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    websvr_print_field("mobile%d", ch, "%d", vca[ch].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    websvr_print_field("mobilepush%d", ch, "%d", vca[ch].mobilepush);
#endif
  }


  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_event_vca_proc = {
    .field								=	websvr_get_event_vca,
    .func_make							=	_websvr_get_event_vca_make_proc,
    .func_output						=  	_websvr_get_event_vca_output_proc,
    .func_send							= 	NULL,
    .func_receive						=  	NULL,
};

///////////////////////////////////////////////////////////////////////////////
/*-----------------------------------------------------------------------------
 *  TAMPER
 *-----------------------------------------------------------------------------*/
///////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_event_tamper[] =
{
#if WEB_NUM_VIDEO_CH >= 4
    {"lcamera0",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL , 0, 64, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"arout0",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer0",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup0",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email0",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp0",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile0",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush0",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera1",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout1",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup1",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email1",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp1",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile1",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush1",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera2",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout2",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup2",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email2",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp2",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile2",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush2",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera3",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout3",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer3",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup3",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email3",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp3",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile3",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush3",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ptzpre0", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre1", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre2", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre3", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz0", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz1", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz2", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz3", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#if WEB_NUM_VIDEO_CH >= 8
    {"lcamera4",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout4",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer4",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup4",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email4",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp4",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile4",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush4",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera5",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout5",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer5",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup5",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email5",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp5",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile5",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush5",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera6",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout6",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer6",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup6",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email6",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp6",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile6",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush6",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera7",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout7",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer7",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup7",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email7",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp7",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile7",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush7",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ptzpre4", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre5", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre6", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre7", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre8", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz4", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz5", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz6", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz7", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
#if WEB_NUM_VIDEO_CH == 16
    {"lcamera8",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout8",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer8",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup8",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email8",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp8",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile8",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush8",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera9",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout9",      WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer9",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup9",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email9",      WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp9",        WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile9",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush9",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera10",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout10",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer10",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup10",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email10",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp10",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera11",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout11",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer11",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup11",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email11",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp11",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera12",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout12",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer12",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup12",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email12",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp12",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera13",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout13",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer13",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup13",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email13",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp13",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera14",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout14",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer14",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup14",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email14",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp14",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"lcamera15",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"arout15",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,   WEBSVR_CHK_OPTIONAL,  0, 32,      0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"buzzer15",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"vpopup15",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email15",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1,       0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"ftp15",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobile15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"mobilepush15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,} , 0},
    {"ptzpre8", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre9", WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre10",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre11",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre12",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre13",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre14",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"ptzpre15",WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 320, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz8", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz9", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz10",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz11",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz12",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz13",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz14",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"usePtz15",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1 , 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
    {NULL,}
};

gint _websvr_set_event_tamper_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_TAMPER tamper[WEB_NUM_VIDEO_CH];
  int ch;
  char buff[128];
  char ptzpre[320] = {0,};

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_EVENT_TAMPER, sizeof(tamper) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&tamper, 0, sizeof(tamper));

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    /* linked camera */
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "lcamera%d", ch);
    snprintf(tamper[ch].lcamera,  sizeof(tamper[ch].lcamera),  "%s" ,
        websvr_get_str(field, buff));

    /* alarm out */
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "arout%d", ch);
    snprintf(tamper[ch].arout,  sizeof(tamper[ch].arout),  "%s" ,
        websvr_get_str(field, buff));

    /* buzzer */
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "buzzer%d", ch);
    tamper[ch].buzzer = websvr_get_int(field,buff);

    /* video popup */
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "vpopup%d", ch);
    tamper[ch].vpopup = websvr_get_int(field,buff);

    /* email popup */
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "email%d", ch);
    tamper[ch].email = websvr_get_int(field,buff);

#ifdef WEB_FEAT_USE_FTP_SETTING
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "ftp%d", ch);
    tamper[ch].ftp = websvr_get_int(field, buff);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "mobile%d", ch);
    tamper[ch].mobile = websvr_get_int(field, buff);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "mobilepush%d", ch);
    tamper[ch].mobilepush = websvr_get_int(field, buff);
#endif

    // ptz preset
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "ptzpre%d", ch);
    snprintf(ptzpre, sizeof(ptzpre), "%s", websvr_get_str(field, buff));
    setPtzPreset(ptzpre, tamper[ch].ptzpre);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usePtz%d", ch);
    tamper[ch].usePtz = websvr_get_int(field, buff);
  }

  memcpy(packet->data, &tamper, sizeof(tamper));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_event_tamper_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_TAMPER tamper[WEB_NUM_VIDEO_CH];
  int ch;
  char ptzpreStr[320] = {0,};

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&tamper, 0, sizeof(tamper) );
  memcpy(&tamper, packet->data, sizeof(tamper) );

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    websvr_print_field("lcamera%d", ch, "%s", tamper[ch].lcamera);
    websvr_print_field("arout%d", ch, "%s", tamper[ch].arout);
    websvr_print_field("buzzer%d", ch, "%d", tamper[ch].buzzer);
    websvr_print_field("vpopup%d", ch, "%d", tamper[ch].vpopup);
    websvr_print_field("email%d", ch, "%d", tamper[ch].email);
#ifdef WEB_FEAT_USE_FTP_SETTING
    websvr_print_field("ftp%d",     ch, "%d", tamper[ch].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    websvr_print_field("mobile%d",     ch, "%d", tamper[ch].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    websvr_print_field("mobilepush%d",     ch, "%d", tamper[ch].mobilepush);
#endif

    // ptz preset
    getPtzPreset(ptzpreStr,tamper[ch].ptzpre);
    websvr_print_field("ptzpre%d", ch, "%s", ptzpreStr);
    websvr_print_field("usePtz%d", ch, "%d", tamper[ch].usePtz);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_event_tamper_proc = {
    .field              = websvr_set_event_tamper,
    .func_make          = _websvr_set_event_tamper_make_proc,
    .func_output        = _websvr_set_event_tamper_output_proc,
    .func_send          = NULL,
    .func_receive       = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_event_tamper[] =
{
    {NULL,}
};

gint _websvr_get_event_tamper_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_EVENT_TAMPER, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_event_tamper_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_TAMPER tamper[WEB_NUM_VIDEO_CH];
  int ch;
  char ptzpreStr[320] = {0,};

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&tamper, 0, sizeof(tamper) );
  memcpy(&tamper, packet->data, sizeof(tamper) );

  for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
    websvr_print_field("lcamera%d", ch, "%s", tamper[ch].lcamera);
    websvr_print_field("arout%d", ch, "%s", tamper[ch].arout);
    websvr_print_field("buzzer%d", ch, "%d", tamper[ch].buzzer);
    websvr_print_field("vpopup%d", ch, "%d", tamper[ch].vpopup);
    websvr_print_field("email%d", ch, "%d", tamper[ch].email);
#ifdef WEB_FEAT_USE_FTP_SETTING
    websvr_print_field("ftp%d",   ch, "%d", tamper[ch].ftp);
#endif
#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
    websvr_print_field("mobile%d",     ch, "%d", tamper[ch].mobile);
#endif
#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
    websvr_print_field("mobilepush%d",     ch, "%d", tamper[ch].mobilepush);
#endif

    // ptz preset
    getPtzPreset(ptzpreStr,tamper[ch].ptzpre);
    websvr_print_field("ptzpre%d", ch, "%s", ptzpreStr);
    websvr_print_field("usePtz%d", ch, "%d", tamper[ch].usePtz);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_event_tamper_proc = {
    .field          = websvr_get_event_tamper,
    .func_make      = _websvr_get_event_tamper_make_proc,
    .func_output    = _websvr_get_event_tamper_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

//
///////////////////////////////////////////////////////////////////////////////
/*-----------------------------------------------------------------------------
 *  EVENT & ACTION -> SYSTEM EVENT
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_set_event_system[] =
{
    {"disk_over_arout",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_over_buzzer",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_over_opopup",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_over_email",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_over_ftp",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_over_mobile",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_over_mobilepush",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

    {"disk_full_arout",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_full_buzzer",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_full_opopup",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_full_email",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_full_ftp",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_full_mobile",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_full_mobilepush",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

    {"disk_exhau_arout",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_exhau_buzzer",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_exhau_opopup",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_exhau_email",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_exhau_ftp",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_exhau_mobile",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_exhau_mobilepush",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_exhau_threshold",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 50, 90,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

    {"disk_smart_arout",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_smart_buzzer",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_smart_opopup",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_smart_email",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_smart_ftp",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_smart_mobile",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_smart_mobilepush",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

    {"disk_nodisk_arout",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_nodisk_buzzer",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_nodisk_opopup",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_nodisk_email",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_nodisk_ftp",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_nodisk_mobile",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"disk_nodisk_mobilepush",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

    {"rec_pstart_arout",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"rec_pstart_buzzer",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"rec_pstart_email",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"rec_pstart_ftp",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"rec_pstart_mobile",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"rec_pstart_mobilepush",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

    {"sys_booting_arout",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_booting_buzzer",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_booting_opopup",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_booting_email",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_booting_ftp",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_booting_mobile",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_booting_mobilepush",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

    {"sys_logon_fail_arout",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_logon_fail_buzzer",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_logon_fail_opopup",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_logon_fail_email",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_logon_fail_ftp",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_logon_fail_mobile",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_logon_fail_mobilepush",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_logon_fail_count",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 1, 5,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

    {"sys_fan_fail_arout",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_fan_fail_buzzer",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_fan_fail_opopup",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_fan_fail_email",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_fan_fail_ftp",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_fan_fail_mobile",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_fan_fail_mobilepush",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

    {"sys_temper_fail_arout",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_temper_fail_buzzer",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_temper_fail_opopup",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_temper_fail_email",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_temper_fail_ftp",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_temper_fail_mobile",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_temper_fail_mobilepush",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

#if DVR_TYPE == DVR_TYPE_NVR
    {"sys_POE_fail_arout",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_POE_fail_buzzer",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_POE_fail_opopup",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_POE_fail_email",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_POE_fail_ftp",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_POE_fail_mobile",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_POE_fail_mobilepush",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"sys_POE_fail_threshold",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 100,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif

    {"net_eth_trouble_arout",   WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_eth_trouble_buzzer",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    {"net_eth_trouble_opopup",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
    {"net_eth_trouble_email",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_eth_trouble_ftp",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_eth_trouble_mobile",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_eth_trouble_mobilepush",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

    {"net_rfail_arout",    WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_rfail_buzzer",   WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    {"net_rfail_opopup",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
    {"net_rfail_email",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_rfail_ftp",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_rfail_mobile",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_rfail_mobilepush",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_rfail_count",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 1, 5,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},

    {"net_ddns_fail_arout",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_ddns_fail_buzzer",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    {"net_ddns_fail_opopup",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
    {"net_ddns_fail_email",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_ddns_fail_ftp",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_ddns_fail_mobile",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_ddns_fail_mobilepush",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_ddns_fail_count",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 1, 5,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
    {"net_dhcp_fail_arout",     WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_dhcp_fail_buzzer",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_dhcp_fail_opopup",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_dhcp_fail_email",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_dhcp_fail_ftp",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_dhcp_fail_mobile",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_dhcp_fail_mobilepush",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 1,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"net_dhcp_fail_count",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 1, 5,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
    {NULL,}
};

gint _websvr_set_event_system_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_SYSTEM system;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_EVENT_SYSTEM, sizeof(WEBSVR_EVENT_SYSTEM) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&system, 0, sizeof(WEBSVR_EVENT_SYSTEM));

  snprintf(system.disk_over.arout, sizeof(system.disk_over.arout), "%s",
      websvr_get_str(field, "disk_over_arout"));
  system.disk_over.buzzer = websvr_get_int(field, "disk_over_buzzer");
  system.disk_over.opopup = websvr_get_int(field, "disk_over_opopup");
  system.disk_over.email =  websvr_get_int(field, "disk_over_email");

  snprintf(system.disk_full.arout, sizeof(system.disk_full.arout), "%s",
      websvr_get_str(field, "disk_full_arout"));
  system.disk_full.buzzer = websvr_get_int(field, "disk_full_buzzer");
  system.disk_full.opopup = websvr_get_int(field, "disk_full_opopup");
  system.disk_full.email = websvr_get_int(field, "disk_full_email");

  snprintf(system.disk_exhau.arout, sizeof(system.disk_exhau.arout), "%s",
      websvr_get_str(field, "disk_exhau_arout"));
  system.disk_exhau.buzzer = websvr_get_int(field, "disk_exhau_buzzer");
  system.disk_exhau.opopup = websvr_get_int(field, "disk_exhau_opopup");
  system.disk_exhau.email = websvr_get_int(field, "disk_exhau_email");
  system.disk_exhau.threshold = websvr_get_int(field, "disk_exhau_threshold");

  snprintf(system.disk_smart.arout, sizeof(system.disk_smart.arout), "%s",
      websvr_get_str(field, "disk_smart_arout"));
  system.disk_smart.buzzer = websvr_get_int(field, "disk_smart_buzzer");
  system.disk_smart.opopup = websvr_get_int(field, "disk_smart_opopup");
  system.disk_smart.email = websvr_get_int(field, "disk_smart_email");

  snprintf(system.disk_nodisk.arout, sizeof(system.disk_nodisk.arout), "%s",
      websvr_get_str(field, "disk_nodisk_arout"));
  system.disk_nodisk.buzzer = websvr_get_int(field, "disk_nodisk_buzzer");
  system.disk_nodisk.opopup = websvr_get_int(field, "disk_nodisk_opopup");
  system.disk_nodisk.email = websvr_get_int(field, "disk_nodisk_email");
  //system.disk_nodisk.count = websvr_get_int(field, "disk_nodisk_count");

  snprintf(system.rec_pstart.arout, sizeof(system.rec_pstart.arout), "%s",
      websvr_get_str(field, "rec_pstart_arout"));
  system.rec_pstart.buzzer = websvr_get_int(field, "rec_pstart_buzzer");
  system.rec_pstart.email = websvr_get_int(field, "rec_pstart_email");

  snprintf(system.sys_booting.arout, sizeof(system.sys_booting.arout), "%s",
      websvr_get_str(field, "sys_booting_arout"));
  system.sys_booting.buzzer = websvr_get_int(field, "sys_booting_buzzer");
  system.sys_booting.opopup = websvr_get_int(field, "sys_booting_opopup");
  system.sys_booting.email = websvr_get_int(field, "sys_booting_email");

  snprintf(system.sys_logon_fail.arout, sizeof(system.sys_logon_fail.arout), "%s",
      websvr_get_str(field, "sys_logon_fail_arout"));
  system.sys_logon_fail.buzzer = websvr_get_int(field, "sys_logon_fail_buzzer");
  system.sys_logon_fail.opopup = websvr_get_int(field, "sys_logon_fail_opopup");
  system.sys_logon_fail.email = websvr_get_int(field, "sys_logon_fail_email");
  system.sys_logon_fail.count = websvr_get_int(field, "sys_logon_fail_count");

  snprintf(system.sys_fan_fail.arout, sizeof(system.sys_fan_fail.arout), "%s",
      websvr_get_str(field, "sys_fan_fail_arout"));
  system.sys_fan_fail.buzzer = websvr_get_int(field, "sys_fan_fail_buzzer");
  system.sys_fan_fail.opopup = websvr_get_int(field, "sys_fan_fail_opopup");
  system.sys_fan_fail.email = websvr_get_int(field, "sys_fan_fail_email");

  snprintf(system.sys_temper_fail.arout, sizeof(system.sys_temper_fail.arout), "%s",
      websvr_get_str(field, "sys_temper_fail_arout"));
  system.sys_temper_fail.buzzer = websvr_get_int(field, "sys_temper_fail_buzzer");
  system.sys_temper_fail.opopup = websvr_get_int(field, "sys_temper_fail_opopup");
  system.sys_temper_fail.email = websvr_get_int(field, "sys_temper_fail_email");

#if DVR_TYPE == DVR_TYPE_NVR
  snprintf(system.sys_POE_fail.arout, sizeof(system.sys_POE_fail.arout), "%s",
      websvr_get_str(field, "sys_POE_fail_arout"));
  system.sys_POE_fail.buzzer = websvr_get_int(field, "sys_POE_fail_buzzer");
  system.sys_POE_fail.opopup = websvr_get_int(field, "sys_POE_fail_opopup");
  system.sys_POE_fail.email = websvr_get_int(field, "sys_POE_fail_email");
  system.sys_POE_fail.threshold = websvr_get_int(field, "sys_POE_fail_threshold");
#endif

  snprintf(system.net_eth_trouble.arout, sizeof(system.net_eth_trouble.arout), "%s",
      websvr_get_str(field, "net_eth_trouble_arout"));
  system.net_eth_trouble.buzzer = websvr_get_int(field, "net_eth_trouble_buzzer");
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  system.net_eth_trouble.opopup = websvr_get_int(field, "net_eth_trouble_opopup");
#endif
  system.net_eth_trouble.email = websvr_get_int(field, "net_eth_trouble_email");

  snprintf(system.net_rfail.arout, sizeof(system.net_rfail.arout), "%s",
      websvr_get_str(field, "net_rfail_arout"));
  system.net_rfail.buzzer = websvr_get_int(field, "net_rfail_buzzer");
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  system.net_rfail.opopup = websvr_get_int(field, "net_rfail_opopup");
#endif
  system.net_rfail.email = websvr_get_int(field, "net_rfail_email");
  system.net_rfail.count = websvr_get_int(field, "net_rfail_count");

  snprintf(system.net_ddns_fail.arout, sizeof(system.net_ddns_fail.arout), "%s",
      websvr_get_str(field, "net_ddns_fail_arout"));
  system.net_ddns_fail.buzzer = websvr_get_int(field, "net_ddns_fail_buzzer");
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  system.net_ddns_fail.opopup = websvr_get_int(field, "net_ddns_fail_opopup");
#endif
  system.net_ddns_fail.email = websvr_get_int(field, "net_ddns_fail_email");
  system.net_ddns_fail.count = websvr_get_int(field, "net_ddns_fail_count");

#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  snprintf(system.net_dhcp_fail.arout, sizeof(system.net_dhcp_fail.arout), "%s",
      websvr_get_str(field, "net_dhcp_fail_arout"));
  system.net_dhcp_fail.buzzer = websvr_get_int(field, "net_dhcp_fail_buzzer");
  system.net_dhcp_fail.opopup = websvr_get_int(field, "net_dhcp_fail_opopup");
  system.net_dhcp_fail.email = websvr_get_int(field, "net_dhcp_fail_email");
  system.net_dhcp_fail.count = websvr_get_int(field, "net_dhcp_fail_count");
#endif

#ifdef WEB_FEAT_USE_FTP_SETTING
  system.disk_over.ftp =  websvr_get_int(field, "disk_over_ftp");
  system.disk_full.ftp = websvr_get_int(field, "disk_full_ftp");
  system.disk_exhau.ftp = websvr_get_int(field, "disk_exhau_ftp");
  system.disk_smart.ftp = websvr_get_int(field, "disk_smart_ftp");
  system.disk_nodisk.ftp = websvr_get_int(field, "disk_nodisk_ftp");
  system.rec_pstart.ftp = websvr_get_int(field, "rec_pstart_ftp");
  system.sys_booting.ftp = websvr_get_int(field, "sys_booting_ftp");
  system.sys_logon_fail.ftp = websvr_get_int(field, "sys_logon_fail_ftp");
  system.sys_fan_fail.ftp = websvr_get_int(field, "sys_fan_fail_ftp");
  system.sys_temper_fail.ftp = websvr_get_int(field, "sys_temper_fail_ftp");
#if DVR_TYPE == DVR_TYPE_NVR
  system.sys_POE_fail.ftp = websvr_get_int(field, "sys_POE_fail_ftp");
#endif // DVR_TYPE == DVR_TYPE_NVR
  system.net_eth_trouble.ftp = websvr_get_int(field, "net_eth_trouble_ftp");
  system.net_rfail.ftp = websvr_get_int(field, "net_rfail_ftp");
  system.net_ddns_fail.ftp = websvr_get_int(field, "net_ddns_fail_ftp");
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  system.net_dhcp_fail.ftp = websvr_get_int(field, "net_dhcp_fail_ftp");
#endif
#endif // WEB_FEAT_USE_FTP_SETTING

#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
  system.disk_over.mobile =  websvr_get_int(field, "disk_over_mobile");
  system.disk_full.mobile = websvr_get_int(field, "disk_full_mobile");
  system.disk_exhau.mobile = websvr_get_int(field, "disk_exhau_mobile");
  system.disk_smart.mobile = websvr_get_int(field, "disk_smart_mobile");
  system.disk_nodisk.mobile = websvr_get_int(field, "disk_nodisk_mobile");
  system.rec_pstart.mobile = websvr_get_int(field, "rec_pstart_mobile");
  system.sys_booting.mobile = websvr_get_int(field, "sys_booting_mobile");
  system.sys_logon_fail.mobile = websvr_get_int(field, "sys_logon_fail_mobile");
  system.sys_fan_fail.mobile = websvr_get_int(field, "sys_fan_fail_mobile");
  system.sys_temper_fail.mobile = websvr_get_int(field, "sys_temper_fail_mobile");
#if DVR_TYPE == DVR_TYPE_NVR
  system.sys_POE_fail.mobile = websvr_get_int(field, "sys_POE_fail_mobile");
#endif // DVR_TYPE == DVR_TYPE_NVR
  system.net_eth_trouble.mobile = websvr_get_int(field, "net_eth_trouble_mobile");
  system.net_rfail.mobile = websvr_get_int(field, "net_rfail_mobile");
  system.net_ddns_fail.mobile = websvr_get_int(field, "net_ddns_fail_mobile");
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  system.net_dhcp_fail.mobile = websvr_get_int(field, "net_dhcp_fail_mobile");
#endif
#endif // WEB_FEAT_USE_MOBILE_SMS_SETTING

#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
  system.disk_over.mobilepush =  websvr_get_int(field, "disk_over_mobilepush");
  system.disk_full.mobilepush = websvr_get_int(field, "disk_full_mobilepush");
  system.disk_exhau.mobilepush = websvr_get_int(field, "disk_exhau_mobilepush");
  system.disk_smart.mobilepush = websvr_get_int(field, "disk_smart_mobilepush");
  system.disk_nodisk.mobilepush = websvr_get_int(field, "disk_nodisk_mobilepush");
  system.rec_pstart.mobilepush = websvr_get_int(field, "rec_pstart_mobilepush");
  system.sys_booting.mobilepush = websvr_get_int(field, "sys_booting_mobilepush");
  system.sys_logon_fail.mobilepush = websvr_get_int(field, "sys_logon_fail_mobilepush");
  system.sys_fan_fail.mobilepush = websvr_get_int(field, "sys_fan_fail_mobilepush");
  system.sys_temper_fail.mobilepush = websvr_get_int(field, "sys_temper_fail_mobilepush");
#if DVR_TYPE == DVR_TYPE_NVR
  system.sys_POE_fail.mobilepush = websvr_get_int(field, "sys_POE_fail_mobilepush");
#endif // DVR_TYPE == DVR_TYPE_NVR
  system.net_eth_trouble.mobilepush = websvr_get_int(field, "net_eth_trouble_mobilepush");
  system.net_rfail.mobilepush = websvr_get_int(field, "net_rfail_mobilepush");
  system.net_ddns_fail.mobilepush = websvr_get_int(field, "net_ddns_fail_mobilepush");
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  system.net_dhcp_fail.mobilepush = websvr_get_int(field, "net_dhcp_fail_mobilepush");
#endif
#endif // WEB_FEAT_USE_MOBILE_PUSH_SETTING
  memcpy(packet->data, &system, sizeof(WEBSVR_EVENT_SYSTEM));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_event_system_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_SYSTEM system;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&system, 0, sizeof(WEBSVR_EVENT_SYSTEM) );
  memcpy(&system, packet->data, sizeof(WEBSVR_EVENT_SYSTEM) );

  websvr_print_field("disk_over_arout",  -1, "%s", system.disk_over.arout);
  websvr_print_field("disk_over_buzzer", -1, "%d", system.disk_over.buzzer);
  websvr_print_field("disk_over_opopup", -1, "%d", system.disk_over.opopup);
  websvr_print_field("disk_over_email",  -1, "%d", system.disk_over.email);

  websvr_print_field("disk_full_arout",  -1, "%s", system.disk_full.arout);
  websvr_print_field("disk_full_buzzer", -1, "%d", system.disk_full.buzzer);
  websvr_print_field("disk_full_opopup", -1, "%d", system.disk_full.opopup);
  websvr_print_field("disk_full_email",  -1, "%d", system.disk_full.email);

  websvr_print_field("disk_exhau_arout",  -1, "%s", system.disk_exhau.arout);
  websvr_print_field("disk_exhau_buzzer", -1, "%d", system.disk_exhau.buzzer);
  websvr_print_field("disk_exhau_opopup", -1, "%d", system.disk_exhau.opopup);
  websvr_print_field("disk_exhau_email",  -1, "%d", system.disk_exhau.email);
  websvr_print_field("disk_exhau_threshold",  -1, "%u", system.disk_exhau.threshold);

  websvr_print_field("disk_smart_arout",  -1, "%s", system.disk_smart.arout);
  websvr_print_field("disk_smart_buzzer", -1, "%d", system.disk_smart.buzzer);
  websvr_print_field("disk_smart_opopup", -1, "%d", system.disk_smart.opopup);
  websvr_print_field("disk_smart_email",  -1, "%d", system.disk_smart.email);

  websvr_print_field("disk_nodisk_arout",  -1, "%s", system.disk_nodisk.arout);
  websvr_print_field("disk_nodisk_buzzer", -1, "%d", system.disk_nodisk.buzzer);
  websvr_print_field("disk_nodisk_opopup", -1, "%d", system.disk_nodisk.opopup);
  websvr_print_field("disk_nodisk_email",  -1, "%d", system.disk_nodisk.email);

  //websvr_print_field("disk_nodisk_count",  -1, "%d", system.disk_nodisk.count);

  websvr_print_field("rec_pstart_arout",  -1, "%s", system.rec_pstart.arout);
  websvr_print_field("rec_pstart_buzzer", -1, "%d", system.rec_pstart.buzzer);
  websvr_print_field("rec_pstart_email",  -1, "%d", system.rec_pstart.email);

  websvr_print_field("sys_booting_arout",  -1, "%s", system.sys_booting.arout);
  websvr_print_field("sys_booting_buzzer", -1, "%d", system.sys_booting.buzzer);
  websvr_print_field("sys_booting_opopup", -1, "%d", system.sys_booting.opopup);
  websvr_print_field("sys_booting_email",  -1, "%d", system.sys_booting.email);

  websvr_print_field("sys_logon_fail_arout",  -1, "%s", system.sys_logon_fail.arout);
  websvr_print_field("sys_logon_fail_buzzer", -1, "%d", system.sys_logon_fail.buzzer);
  websvr_print_field("sys_logon_fail_opopup", -1, "%d", system.sys_logon_fail.opopup);
  websvr_print_field("sys_logon_fail_email",  -1, "%d", system.sys_logon_fail.email);
  websvr_print_field("sys_logon_fail_count",  -1, "%d", system.sys_logon_fail.count);

  websvr_print_field("sys_fan_fail_arout",  -1, "%s", system.sys_fan_fail.arout);
  websvr_print_field("sys_fan_fail_buzzer", -1, "%d", system.sys_fan_fail.buzzer);
  websvr_print_field("sys_fan_fail_opopup", -1, "%d", system.sys_fan_fail.opopup);
  websvr_print_field("sys_fan_fail_email",  -1, "%d", system.sys_fan_fail.email);


  websvr_print_field("sys_temper_fail_arout",  -1, "%s", system.sys_temper_fail.arout);
  websvr_print_field("sys_temper_fail_buzzer", -1, "%d", system.sys_temper_fail.buzzer);
  websvr_print_field("sys_temper_fail_opopup", -1, "%d", system.sys_temper_fail.opopup);
  websvr_print_field("sys_temper_fail_email",  -1, "%d", system.sys_temper_fail.email);

#if DVR_TYPE == DVR_TYPE_NVR
  websvr_print_field("sys_POE_fail_arout",  -1, "%s", system.sys_POE_fail.arout);
  websvr_print_field("sys_POE_fail_buzzer", -1, "%d", system.sys_POE_fail.buzzer);
  websvr_print_field("sys_POE_fail_opopup", -1, "%d", system.sys_POE_fail.opopup);
  websvr_print_field("sys_POE_fail_email",  -1, "%d", system.sys_POE_fail.email);
  websvr_print_field("sys_POE_fail_threshold",  -1, "%d", system.sys_POE_fail.threshold);
#endif

  websvr_print_field("net_eth_trouble_arout",  -1, "%s", system.net_eth_trouble.arout);
  websvr_print_field("net_eth_trouble_buzzer", -1, "%d", system.net_eth_trouble.buzzer);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  websvr_print_field("net_eth_trouble_opopup", -1, "%d", system.net_eth_trouble.opopup);
#endif
  websvr_print_field("net_eth_trouble_email",  -1, "%d", system.net_eth_trouble.email);

  websvr_print_field("net_rfail_arout",  -1, "%s", system.net_rfail.arout);
  websvr_print_field("net_rfail_buzzer", -1, "%d", system.net_rfail.buzzer);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  websvr_print_field("net_rfail_opopup", -1, "%d", system.net_rfail.opopup);
#endif
  websvr_print_field("net_rfail_email",  -1, "%d", system.net_rfail.email);
  websvr_print_field("net_rfail_count",  -1, "%d", system.net_rfail.count);

  websvr_print_field("net_ddns_fail_arout",  -1, "%s", system.net_ddns_fail.arout);
  websvr_print_field("net_ddns_fail_buzzer", -1, "%d", system.net_ddns_fail.buzzer);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  websvr_print_field("net_ddns_fail_opopup", -1, "%d", system.net_ddns_fail.opopup);
#endif
  websvr_print_field("net_ddns_fail_email",  -1, "%d", system.net_ddns_fail.email);
  websvr_print_field("net_ddns_fail_count",  -1, "%d", system.net_ddns_fail.count);

#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  websvr_print_field("net_dhcp_fail_arout",  -1, "%s", system.net_dhcp_fail.arout);
  websvr_print_field("net_dhcp_fail_buzzer", -1, "%d", system.net_dhcp_fail.buzzer);
  websvr_print_field("net_dhcp_fail_opopup", -1, "%d", system.net_dhcp_fail.opopup);
  websvr_print_field("net_dhcp_fail_email",  -1, "%d", system.net_dhcp_fail.email);
  websvr_print_field("net_dhcp_fail_count",  -1, "%d", system.net_dhcp_fail.count);
#endif
#ifdef WEB_FEAT_USE_FTP_SETTING
  websvr_print_field("disk_over_ftp",  -1, "%d", system.disk_over.ftp);
  websvr_print_field("disk_full_ftp",  -1, "%d", system.disk_full.ftp);
  websvr_print_field("disk_exhau_ftp",  -1, "%d", system.disk_exhau.ftp);
  websvr_print_field("disk_smart_ftp",  -1, "%d", system.disk_smart.ftp);
  websvr_print_field("disk_nodisk_ftp",  -1, "%d", system.disk_nodisk.ftp);
  websvr_print_field("rec_pstart_ftp",  -1, "%d", system.rec_pstart.ftp);
  websvr_print_field("sys_booting_ftp",  -1, "%d", system.sys_booting.ftp);
  websvr_print_field("sys_logon_fail_ftp",  -1, "%d", system.sys_logon_fail.ftp);
  websvr_print_field("sys_fan_fail_ftp",  -1, "%d", system.sys_fan_fail.ftp);
  websvr_print_field("sys_temper_fail_ftp",  -1, "%d", system.sys_temper_fail.ftp);
#if DVR_TYPE == DVR_TYPE_NVR
  websvr_print_field("sys_POE_fail_ftp",  -1, "%d", system.sys_POE_fail.ftp);
#endif
  websvr_print_field("net_eth_trouble_ftp",  -1, "%d", system.net_eth_trouble.ftp);
  websvr_print_field("net_rfail_ftp",  -1, "%d", system.net_rfail.ftp);
  websvr_print_field("net_ddns_fail_ftp",  -1, "%d", system.net_ddns_fail.ftp);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  websvr_print_field("net_dhcp_fail_ftp",  -1, "%d", system.net_dhcp_fail.ftp);
#endif
#endif

#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
  websvr_print_field("disk_over_mobile",  -1, "%d", system.disk_over.mobile);
  websvr_print_field("disk_full_mobile",  -1, "%d", system.disk_full.mobile);
  websvr_print_field("disk_exhau_mobile",  -1, "%d", system.disk_exhau.mobile);
  websvr_print_field("disk_smart_mobile",  -1, "%d", system.disk_smart.mobile);
  websvr_print_field("disk_nodisk_mobile",  -1, "%d", system.disk_nodisk.mobile);
  websvr_print_field("rec_pstart_mobile",  -1, "%d", system.rec_pstart.mobile);
  websvr_print_field("sys_booting_mobile",  -1, "%d", system.sys_booting.mobile);
  websvr_print_field("sys_logon_fail_mobile",  -1, "%d", system.sys_logon_fail.mobile);
  websvr_print_field("sys_fan_fail_mobile",  -1, "%d", system.sys_fan_fail.mobile);
  websvr_print_field("sys_temper_fail_mobile",  -1, "%d", system.sys_temper_fail.mobile);
#if DVR_TYPE == DVR_TYPE_NVR
  websvr_print_field("sys_POE_fail_mobile",  -1, "%d", system.sys_POE_fail.mobile);
#endif
  websvr_print_field("net_eth_trouble_mobile",  -1, "%d", system.net_eth_trouble.mobile);
  websvr_print_field("net_rfail_mobile",  -1, "%d", system.net_rfail.mobile);
  websvr_print_field("net_ddns_fail_mobile",  -1, "%d", system.net_ddns_fail.mobile);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  websvr_print_field("net_dhcp_fail_mobile",  -1, "%d", system.net_dhcp_fail.mobile);
#endif
#endif

#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
  websvr_print_field("disk_over_mobilepush",  -1, "%d", system.disk_over.mobilepush);
  websvr_print_field("disk_full_mobilepush",  -1, "%d", system.disk_full.mobilepush);
  websvr_print_field("disk_exhau_mobilepush",  -1, "%d", system.disk_exhau.mobilepush);
  websvr_print_field("disk_smart_mobilepush",  -1, "%d", system.disk_smart.mobilepush);
  websvr_print_field("disk_nodisk_mobilepush",  -1, "%d", system.disk_nodisk.mobilepush);
  websvr_print_field("rec_pstart_mobilepush",  -1, "%d", system.rec_pstart.mobilepush);
  websvr_print_field("sys_booting_mobilepush",  -1, "%d", system.sys_booting.mobilepush);
  websvr_print_field("sys_logon_fail_mobilepush",  -1, "%d", system.sys_logon_fail.mobilepush);
  websvr_print_field("sys_fan_fail_mobilepush",  -1, "%d", system.sys_fan_fail.mobilepush);
  websvr_print_field("sys_temper_fail_mobilepush",  -1, "%d", system.sys_temper_fail.mobilepush);
#if DVR_TYPE == DVR_TYPE_NVR
  websvr_print_field("sys_POE_fail_mobilepush",  -1, "%d", system.sys_POE_fail.mobilepush);
#endif
  websvr_print_field("net_eth_trouble_mobilepush",  -1, "%d", system.net_eth_trouble.mobilepush);
  websvr_print_field("net_rfail_mobilepush",  -1, "%d", system.net_rfail.mobilepush);
  websvr_print_field("net_ddns_fail_mobilepush",  -1, "%d", system.net_ddns_fail.mobilepush);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  websvr_print_field("net_dhcp_fail_mobilepush",  -1, "%d", system.net_dhcp_fail.mobilepush);
#endif
#endif
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_event_system_proc = {
    .field								=	websvr_set_event_system,
    .func_make							=	_websvr_set_event_system_make_proc,
    .func_output						=  	_websvr_set_event_system_output_proc,
    .func_send							= 	NULL,
    .func_receive						=  	NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_event_system[] =
{
    {NULL,}
};

gint _websvr_get_event_system_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_EVENT_SYSTEM, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_event_system_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_SYSTEM system;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&system, 0, sizeof(WEBSVR_EVENT_SYSTEM) );
  memcpy(&system, packet->data, sizeof(WEBSVR_EVENT_SYSTEM) );

  websvr_print_field("disk_over_arout",  -1, "%s", system.disk_over.arout);
  websvr_print_field("disk_over_buzzer", -1, "%d", system.disk_over.buzzer);
  websvr_print_field("disk_over_opopup", -1, "%d", system.disk_over.opopup);
  websvr_print_field("disk_over_email",  -1, "%d", system.disk_over.email);

  websvr_print_field("disk_full_arout",  -1, "%s", system.disk_full.arout);
  websvr_print_field("disk_full_buzzer", -1, "%d", system.disk_full.buzzer);
  websvr_print_field("disk_full_opopup", -1, "%d", system.disk_full.opopup);
  websvr_print_field("disk_full_email",  -1, "%d", system.disk_full.email);

  websvr_print_field("disk_exhau_arout",      -1, "%s", system.disk_exhau.arout);
  websvr_print_field("disk_exhau_buzzer",     -1, "%d", system.disk_exhau.buzzer);
  websvr_print_field("disk_exhau_opopup",     -1, "%d", system.disk_exhau.opopup);
  websvr_print_field("disk_exhau_email",      -1, "%d", system.disk_exhau.email);
  websvr_print_field("disk_exhau_threshold",  -1, "%u", system.disk_exhau.threshold);

  websvr_print_field("disk_smart_arout",  -1, "%s", system.disk_smart.arout);
  websvr_print_field("disk_smart_buzzer", -1, "%d", system.disk_smart.buzzer);
  websvr_print_field("disk_smart_opopup", -1, "%d", system.disk_smart.opopup);
  websvr_print_field("disk_smart_email",  -1, "%d", system.disk_smart.email);

  websvr_print_field("disk_nodisk_arout",  -1, "%s", system.disk_nodisk.arout);
  websvr_print_field("disk_nodisk_buzzer", -1, "%d", system.disk_nodisk.buzzer);
  websvr_print_field("disk_nodisk_opopup", -1, "%d", system.disk_nodisk.opopup);
  websvr_print_field("disk_nodisk_email",  -1, "%d", system.disk_nodisk.email);
  //websvr_print_field("disk_nodisk_count",  -1, "%d", system.disk_nodisk.count);

  websvr_print_field("rec_pstart_arout",  -1, "%s", system.rec_pstart.arout);
  websvr_print_field("rec_pstart_buzzer", -1, "%d", system.rec_pstart.buzzer);
  websvr_print_field("rec_pstart_email",  -1, "%d", system.rec_pstart.email);

  websvr_print_field("sys_booting_arout",  -1, "%s", system.sys_booting.arout);
  websvr_print_field("sys_booting_buzzer", -1, "%d", system.sys_booting.buzzer);
  websvr_print_field("sys_booting_opopup", -1, "%d", system.sys_booting.opopup);
  websvr_print_field("sys_booting_email",  -1, "%d", system.sys_booting.email);

  websvr_print_field("sys_logon_fail_arout",  -1, "%s", system.sys_logon_fail.arout);
  websvr_print_field("sys_logon_fail_buzzer", -1, "%d", system.sys_logon_fail.buzzer);
  websvr_print_field("sys_logon_fail_opopup", -1, "%d", system.sys_logon_fail.opopup);
  websvr_print_field("sys_logon_fail_email",  -1, "%d", system.sys_logon_fail.email);
  websvr_print_field("sys_logon_fail_count",  -1, "%d", system.sys_logon_fail.count);

  websvr_print_field("sys_fan_fail_arout",  -1, "%s", system.sys_fan_fail.arout);
  websvr_print_field("sys_fan_fail_buzzer", -1, "%d", system.sys_fan_fail.buzzer);
  websvr_print_field("sys_fan_fail_opopup", -1, "%d", system.sys_fan_fail.opopup);
  websvr_print_field("sys_fan_fail_email",  -1, "%d", system.sys_fan_fail.email);

  websvr_print_field("sys_temper_fail_arout",  -1, "%s", system.sys_temper_fail.arout);
  websvr_print_field("sys_temper_fail_buzzer", -1, "%d", system.sys_temper_fail.buzzer);
  websvr_print_field("sys_temper_fail_opopup", -1, "%d", system.sys_temper_fail.opopup);
  websvr_print_field("sys_temper_fail_email",  -1, "%d", system.sys_temper_fail.email);

#if DVR_TYPE == DVR_TYPE_NVR
  websvr_print_field("sys_POE_fail_arout",  -1, "%s", system.sys_POE_fail.arout);
  websvr_print_field("sys_POE_fail_buzzer", -1, "%d", system.sys_POE_fail.buzzer);
  websvr_print_field("sys_POE_fail_opopup", -1, "%d", system.sys_POE_fail.opopup);
  websvr_print_field("sys_POE_fail_email",  -1, "%d", system.sys_POE_fail.email);
  websvr_print_field("sys_POE_fail_threshold",  -1, "%d", system.sys_POE_fail.threshold);
#endif

  websvr_print_field("net_eth_trouble_arout",  -1, "%s", system.net_eth_trouble.arout);
  websvr_print_field("net_eth_trouble_buzzer", -1, "%d", system.net_eth_trouble.buzzer);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  websvr_print_field("net_eth_trouble_opopup", -1, "%d", system.net_eth_trouble.opopup);
#endif
  websvr_print_field("net_eth_trouble_email",  -1, "%d", system.net_eth_trouble.email);

  websvr_print_field("net_rfail_arout",  -1, "%s", system.net_rfail.arout);
  websvr_print_field("net_rfail_buzzer", -1, "%d", system.net_rfail.buzzer);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  websvr_print_field("net_rfail_opopup", -1, "%d", system.net_rfail.opopup);
#endif
  websvr_print_field("net_rfail_email",  -1, "%d", system.net_rfail.email);
  websvr_print_field("net_rfail_count",  -1, "%d", system.net_rfail.count);

  websvr_print_field("net_ddns_fail_arout",  -1, "%s", system.net_ddns_fail.arout);
  websvr_print_field("net_ddns_fail_buzzer", -1, "%d", system.net_ddns_fail.buzzer);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  websvr_print_field("net_ddns_fail_opopup", -1, "%d", system.net_ddns_fail.opopup);
#endif
  websvr_print_field("net_ddns_fail_email",  -1, "%d", system.net_ddns_fail.email);
  websvr_print_field("net_ddns_fail_count",  -1, "%d", system.net_ddns_fail.count);

#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  websvr_print_field("net_dhcp_fail_arout",  -1, "%s", system.net_dhcp_fail.arout);
  websvr_print_field("net_dhcp_fail_buzzer", -1, "%d", system.net_dhcp_fail.buzzer);
  websvr_print_field("net_dhcp_fail_opopup", -1, "%d", system.net_dhcp_fail.opopup);
  websvr_print_field("net_dhcp_fail_email",  -1, "%d", system.net_dhcp_fail.email);
  websvr_print_field("net_dhcp_fail_count",  -1, "%d", system.net_dhcp_fail.count);
#endif
#ifdef WEB_FEAT_USE_FTP_SETTING
  websvr_print_field("sys_booting_ftp",  -1, "%d", system.sys_booting.ftp);
  websvr_print_field("rec_pstart_ftp",  -1, "%d", system.rec_pstart.ftp);
  websvr_print_field("disk_nodisk_ftp",  -1, "%d", system.disk_nodisk.ftp);
  websvr_print_field("disk_smart_ftp",  -1, "%d", system.disk_smart.ftp);
  websvr_print_field("disk_exhau_ftp",      -1, "%d", system.disk_exhau.ftp);
  websvr_print_field("disk_over_ftp",  -1, "%d", system.disk_over.ftp);
  websvr_print_field("disk_full_ftp",  -1, "%d", system.disk_full.ftp);
  websvr_print_field("sys_logon_fail_ftp",  -1, "%d", system.sys_logon_fail.ftp);
  websvr_print_field("sys_fan_fail_ftp",  -1, "%d", system.sys_fan_fail.ftp);
#if DVR_TYPE == DVR_TYPE_NVR
  websvr_print_field("sys_POE_fail_ftp",  -1, "%d", system.sys_POE_fail.ftp);
#endif
  websvr_print_field("sys_temper_fail_ftp",  -1, "%d", system.sys_temper_fail.ftp);
  websvr_print_field("net_eth_trouble_ftp",  -1, "%d", system.net_eth_trouble.ftp);
  websvr_print_field("net_rfail_ftp",  -1, "%d", system.net_rfail.ftp);
  websvr_print_field("net_ddns_fail_ftp",  -1, "%d", system.net_ddns_fail.ftp);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  websvr_print_field("net_dhcp_fail_ftp",  -1, "%d", system.net_dhcp_fail.ftp);
#endif
#endif

#if WEB_FEAT_USE_MOBILE_SMS_SETTING == 1
  websvr_print_field("disk_over_mobile",  -1, "%d", system.disk_over.mobile);
  websvr_print_field("disk_full_mobile",  -1, "%d", system.disk_full.mobile);
  websvr_print_field("disk_exhau_mobile",  -1, "%d", system.disk_exhau.mobile);
  websvr_print_field("disk_smart_mobile",  -1, "%d", system.disk_smart.mobile);
  websvr_print_field("disk_nodisk_mobile",  -1, "%d", system.disk_nodisk.mobile);
  websvr_print_field("rec_pstart_mobile",  -1, "%d", system.rec_pstart.mobile);
  websvr_print_field("sys_booting_mobile",  -1, "%d", system.sys_booting.mobile);
  websvr_print_field("sys_logon_fail_mobile",  -1, "%d", system.sys_logon_fail.mobile);
  websvr_print_field("sys_fan_fail_mobile",  -1, "%d", system.sys_fan_fail.mobile);
  websvr_print_field("sys_temper_fail_mobile",  -1, "%d", system.sys_temper_fail.mobile);
#if DVR_TYPE == DVR_TYPE_NVR
  websvr_print_field("sys_POE_fail_mobile",  -1, "%d", system.sys_POE_fail.mobile);
#endif
  websvr_print_field("net_eth_trouble_mobile",  -1, "%d", system.net_eth_trouble.mobile);
  websvr_print_field("net_rfail_mobile",  -1, "%d", system.net_rfail.mobile);
  websvr_print_field("net_ddns_fail_mobile",  -1, "%d", system.net_ddns_fail.mobile);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  websvr_print_field("net_dhcp_fail_mobile",  -1, "%d", system.net_dhcp_fail.mobile);
#endif
#endif

#if WEB_FEAT_USE_MOBILE_PUSH_SETTING == 1
  websvr_print_field("disk_over_mobilepush",  -1, "%d", system.disk_over.mobilepush);
  websvr_print_field("disk_full_mobilepush",  -1, "%d", system.disk_full.mobilepush);
  websvr_print_field("disk_exhau_mobilepush",  -1, "%d", system.disk_exhau.mobilepush);
  websvr_print_field("disk_smart_mobilepush",  -1, "%d", system.disk_smart.mobilepush);
  websvr_print_field("disk_nodisk_mobilepush",  -1, "%d", system.disk_nodisk.mobilepush);
  websvr_print_field("rec_pstart_mobilepush",  -1, "%d", system.rec_pstart.mobilepush);
  websvr_print_field("sys_booting_mobilepush",  -1, "%d", system.sys_booting.mobilepush);
  websvr_print_field("sys_logon_fail_mobilepush",  -1, "%d", system.sys_logon_fail.mobilepush);
  websvr_print_field("sys_fan_fail_mobilepush",  -1, "%d", system.sys_fan_fail.mobilepush);
  websvr_print_field("sys_temper_fail_mobilepush",  -1, "%d", system.sys_temper_fail.mobilepush);
#if DVR_TYPE == DVR_TYPE_NVR
  websvr_print_field("sys_POE_fail_mobilepush",  -1, "%d", system.sys_POE_fail.mobilepush);
#endif
  websvr_print_field("net_eth_trouble_mobilepush",  -1, "%d", system.net_eth_trouble.mobilepush);
  websvr_print_field("net_rfail_mobilepush",  -1, "%d", system.net_rfail.mobilepush);
  websvr_print_field("net_ddns_fail_mobilepush",  -1, "%d", system.net_ddns_fail.mobilepush);
#ifdef WEB_FEAT_USE_SEARCH_IP_CONFLICT
  websvr_print_field("net_dhcp_fail_mobilepush",  -1, "%d", system.net_dhcp_fail.mobilepush);
#endif
#endif
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_event_system_proc = {
    .field								=	websvr_get_event_system,
    .func_make							=	_websvr_get_event_system_make_proc,
    .func_output						=  	_websvr_get_event_system_output_proc,
    .func_send							= 	NULL,
    .func_receive						=  	NULL,
};

///////////////////////////////////////////////////////////////////////////////
// event log
WEBSVR_FIELD websvr_set_event_log[] =
{
  {"text",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 50,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  
#if WEB_NUM_VIDEO_CH >= 16
  {"channel",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 16,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#elif WEB_NUM_VIDEO_CH >= 8
  {"channel",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 8,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#else
  {"channel",    WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, 4,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
  {NULL,}
};

gint websvr_set_event_log_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_EVENT_LOG event_log;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_EVENT_LOG, sizeof(WEBSVR_EVENT_LOG) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&event_log, 0x00, sizeof(WEBSVR_EVENT_LOG));
  snprintf(event_log.text, sizeof(event_log.text), "%s", websvr_get_str(field, "text"));
  event_log.channel = websvr_get_int(field, "channel");
  memcpy(packet->data, &event_log, sizeof(WEBSVR_EVENT_LOG));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint websvr_set_event_log_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	WEBSVR_EVENT_LOG event_log;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&event_log, 0, sizeof(WEBSVR_EVENT_LOG) );
  memcpy(&event_log, packet->data, sizeof(WEBSVR_EVENT_LOG) );

  
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_event_log_proc = {
  .field = websvr_set_event_log,
  .func_make = websvr_set_event_log_make_proc,
  .func_output = websvr_set_event_log_output_proc,
  .func_send = NULL,
  .func_receive = NULL,
};

///////////////////////////////////////////////////////////////////////////////
// virtual alarm
WEBSVR_FIELD websvr_set_alarm_input_trigger[] =
{
#if WEB_NUM_VIDEO_CH >= 32
  {"cam_alarm_in",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 32,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"alarm_in",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 32,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#elif WEB_NUM_VIDEO_CH >= 16
  {"cam_alarm_in",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 16,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"alarm_in",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 16,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#elif WEB_NUM_VIDEO_CH >= 8
  {"cam_alarm_in",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 8,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"alarm_in",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 8,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#else
  {"cam_alarm_in",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 4,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"alarm_in",    WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 4,  0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
  {NULL,}
};

gint websvr_set_alarm_input_trigger_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_ALARM_INPUT_TRIGGER alarm_input_trigger;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_ALARM_INPUT_TRIGGER, sizeof(WEBSVR_ALARM_INPUT_TRIGGER) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&alarm_input_trigger, 0x00, sizeof(WEBSVR_ALARM_INPUT_TRIGGER));
  snprintf(alarm_input_trigger.cam_alarm_in, sizeof(alarm_input_trigger.cam_alarm_in), "%s", websvr_get_str(field, "cam_alarm_in"));
  snprintf(alarm_input_trigger.alarm_in, sizeof(alarm_input_trigger.alarm_in), "%s", websvr_get_str(field, "alarm_in"));
  memcpy(packet->data, &alarm_input_trigger, sizeof(WEBSVR_ALARM_INPUT_TRIGGER));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint websvr_set_alarm_input_trigger_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_alarm_input_trigger_proc = {
  .field = websvr_set_alarm_input_trigger,
  .func_make = websvr_set_alarm_input_trigger_make_proc,
  .func_output = websvr_set_alarm_input_trigger_output_proc,
  .func_send = NULL,
  .func_receive = NULL,
};
