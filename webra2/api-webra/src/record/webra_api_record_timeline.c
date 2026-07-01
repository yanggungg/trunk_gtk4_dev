#include "webra_host.h"
#include "webra_host_api.h"
#include "scm.h"

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_timeline_func()
{
__FUNC_IN__;
  time_t   timestamp = webra_param_uint("timestamp");
  gint     resolution = webra_param_int("resolution"),
           count = webra_param_int("count"),
           i, j, ch;
  gboolean result_timeline_get = FALSE;

  NF_TIMELINE_PARAM timeline_param;
  gchar *timeline_return = NULL,
        *timeline_ch = NULL;

  webra_return_uint("timestamp", timestamp);
  webra_return_int("resolution", resolution);
  webra_return_int("count", count);

  memset(&timeline_param, 0, sizeof(NF_TIMELINE_PARAM));
  ifn_timet_to_gtv(timestamp, &timeline_param.time_begin);
  timeline_param.resolution = resolution;
  timeline_param.count = count;
  timeline_param.max_channel = ch = var_get_ch_count();//ch_cnt;
  timeline_param.split_channel = 1;

  switch (ch) {
    case 4:
      timeline_param.channel_mask = 0xFll;
      break;
    case 8:
      timeline_param.channel_mask = 0xFFll;
      break;
    case 16:
      timeline_param.channel_mask = 0xFFFFll;
      break;
    case 32:
      timeline_param.channel_mask = 0xFFFFFFFFll;
      break;
    case 64:
      timeline_param.channel_mask = 0xFFFFFFFFFFFFFFFFull;
      break;
  }

  timeline_param.hide = 0;
  timeline_ch = g_malloc0(sizeof(gchar) * count + 1);

  result_timeline_get = scm_get_timeline(&timeline_param, &timeline_return);
  webra_return_boolean("result", result_timeline_get == -1 ? FALSE : TRUE );
  webra_return_int("ch", ch);

  //nf_debug_hexdump( timeline_return, count * ch);
  if(result_timeline_get >= 0){
    for (i = 0; i < ch; i += 1) {
      memset(timeline_ch, 0x00, sizeof(gchar) * count + 1);

      for ( j = 0 ; j < count ; j += 1) {
        timeline_ch[j] = (timeline_return[count * i + j] & 0x0f) + 0x30;
      }
      webra_return_string("data/%d", timeline_ch, i);
      //nf_debug_hexdump( timeline_ch, count);
    }
  }

  g_free(timeline_ch);
  if(timeline_return != NULL){
    g_free(timeline_return);
  }


__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_dateinfo_func()
{
__FUNC_IN__;

  guint year = webra_param_uint("year"),
        month = webra_param_uint("month"),
        count;
  
  unsigned long long ch=0, int_ch_mask=0;

  gchar record_day[31] = {0};
  gchar str_ch_mask[65];

  memset(str_ch_mask, 0x00, sizeof(str_ch_mask));

  snprintf(str_ch_mask, sizeof(str_ch_mask), "%s", webra_param_string("chmask"));

  for(ch=0; ch<WEBRA_FEATURE_CH; ch++) {
    if (str_ch_mask[ch] == '1') {
      int_ch_mask |= (1ULL<<ch);
    }
  }

  if (scm_get_recinfo(year, month, int_ch_mask, (gchar*)(&record_day)) != 0) {
    webra_host_return_log("scm_get_recinfo failed");
  }

  for (count = 0 ; count < 31 ; count += 1) {
    webra_return_int("record_day/%d", record_day[count], count);
  }

__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_record_firstlastdate_func()
{
__FUNC_IN__;
  long int first_t, last_t;

  first_t = last_t = 0;
  scm_get_record_time(&first_t, &last_t);

  webra_return_uint("first_date", first_t);
  webra_return_uint("last_date", last_t);
__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
