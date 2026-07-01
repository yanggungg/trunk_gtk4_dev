#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_util_function.h"

  WEBRA_HOST_RETURN_CODE
webra_api_jpeg_get_raw_func()
{
  guint target_channel=0, width=0, height=0, size=0;
  struct tm param_target_time;
  GTimeVal real_target_time, min_target_time, max_target_time, out_time;
  gboolean dst_on=FALSE, result=FALSE;
  gchar* out_buffer = NULL;
  gchar base64_buffer[MAX_DATA_SIZE];

  memset(&param_target_time, 0x00, sizeof(struct tm));
  memset(&real_target_time, 0x00, sizeof(GTimeVal));
  memset(base64_buffer, 0x00, sizeof(base64_buffer));

  target_channel = webra_param_uint("channel");
  param_target_time.tm_year = webra_param_uint("year") - 1900;
  param_target_time.tm_mon = webra_param_uint("month");
  param_target_time.tm_mday = webra_param_uint("day");
  param_target_time.tm_hour = webra_param_uint("hour");
  param_target_time.tm_min = webra_param_uint("minute");
  param_target_time.tm_sec = webra_param_uint("second");

  dst_on = webra_db_get_boolean("sys.date.daylight");

  // g_message("%s %d param_target_time.tm_year: %d", __FUNCTION__, __LINE__, param_target_time.tm_year);
  // g_message("%s %d param_target_time.tm_mon: %d", __FUNCTION__, __LINE__, param_target_time.tm_mon);
  // g_message("%s %d param_target_time.tm_mday: %d", __FUNCTION__, __LINE__, param_target_time.tm_mday);
  // g_message("%s %d param_target_time.tm_hour: %d", __FUNCTION__, __LINE__, param_target_time.tm_hour);
  // g_message("%s %d param_target_time.tm_min: %d", __FUNCTION__, __LINE__, param_target_time.tm_min);
  // g_message("%s %d param_target_time.tm_sec: %d", __FUNCTION__, __LINE__, param_target_time.tm_sec);

  real_target_time.tv_sec = mktime(&param_target_time);

  if(dst_on == TRUE) {
    if(_web_datetime_is_dst(real_target_time.tv_sec)) {
      real_target_time.tv_sec -= 3600;
    }
  }

  min_target_time.tv_sec = real_target_time.tv_sec;
  min_target_time.tv_usec = real_target_time.tv_usec;
  max_target_time.tv_sec = real_target_time.tv_sec+1;
  max_target_time.tv_usec = real_target_time.tv_usec;


  result = nf_play_get_thumbnail_jpeg(target_channel,
                                      min_target_time, max_target_time,
                                      &width, &height,
                                      &size,
                                      &out_buffer,
                                      &out_time,
                                      NF_SECOND_SIZE);
  if (result == TRUE) {
    base64_encode(out_buffer, size, base64_buffer);
    webra_return_string("thumbnail", base64_buffer);
  }

  if(out_buffer!=NULL) {
    g_free(out_buffer);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}