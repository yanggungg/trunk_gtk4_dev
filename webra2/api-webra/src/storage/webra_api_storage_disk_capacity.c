#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_api_disk.h"
#include "ix_func.h"  //for using FM_DATE_E enum.
#include "var.h"

#define MAX_DISK      16

  static int
convert_date(time_t time, FM_DATE_E dfmt, char *buf, int size_buf);
    static int
convert_time(time_t time, FM_TIME_E tfmt, char *buf, int size_buf);
  static int
convert_datetime(time_t tm, FM_DATE_E dfmt, FM_TIME_E tfmt, gchar *str);

enum {
  ST_INTERNAL = 0,
  ST_EXTERNAL = 1,
  ST_TYPE_NR
};

/* HTTP API 1.4 */
typedef struct _WEBBASE_DISK_INFO_API_UNIT_T {
  gint start_time;
  gint end_time;
  gchar model[32];
  guint64 capacity;
  gint is_sysdisk;
}WEBBASE_DISK_INFO_API_UNIT;

typedef struct _WEBBASE_DISK_INFO_API_T {
  gint start_time;
  gint end_time;
  gint disk_write_mode;
  gint disk_rtl_time;
  guint64 total_capacity;
  gint used_capacity;
  gint in_disk_count;
  gint ex_disk_count;
  // disks[0][]: internal disk,
  // disks[1][]: external disk,
  // disks[][16]: max disk num is 16;
  WEBBASE_DISK_INFO_API_UNIT disks[2][16];
}WEBBASE_DISK_INFO_API;


  WEBRA_HOST_RETURN_CODE
webra_api_storage_disk_capacity_func()
{
  gint respons = TRUE;

  NF_DISK_INFO            original_info;
  NF_DISK_REC_DISK_TIME   rec_disk_time[2][MAX_DISK];
  NF_DISK_REC_TIME        rec_time;
  NF_SMART_DISK_INFO      smart_disk_info;

  int i, group, type = ST_INTERNAL;
  int disk_index = 0;
  guint total_start_time = 0, total_end_time = 0;
  guint disk_start_time = 0, disk_end_time = 0;
  guint64 total_capacity = 0;
  gint used_capacity = 0;
  gint in_disk_count = 0;
  gint ex_disk_count = 0;
  gint is_ex_disk_support = 0;
  gchar model[32];
  gboolean ret;

  guint dFormat, tFormat;

  gchar disk_start_time_str[40];
  gchar disk_end_time_str[40];
  gchar total_start_time_str[40];
  gchar total_end_time_str[40];

  FM_DATE_E fm_date;
  FM_TIME_E fm_time;

  memset( &original_info, 0x00, sizeof(NF_DISK_INFO));
  memset( rec_disk_time, 0x00, sizeof(NF_DISK_REC_DISK_TIME) * MAX_DISK * 2 );
  //memset( smart_disk_info, 0x00, sizeof(NF_SMART_DISK_INFO) * MAX_DISK * 2 );

  ret = nf_disk_get_info(&original_info, NULL);
  if (!ret) return WEBRA_HOST_RETURN_INTERNEL_ERROR;

  if( original_info.total_disks > 16 )
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;

  ret = nf_disk_rec_time(0, &rec_time, NULL);
  if( !ret) return WEBRA_HOST_RETURN_INTERNEL_ERROR;

  is_ex_disk_support = var_get_supported_ext_disk();
  webra_return_boolean("is_ex_disk_support", is_ex_disk_support);

  total_start_time = rec_time.min_time;
  total_end_time = rec_time.max_time;
  total_capacity = 0;
  used_capacity = nf_notify_get_param0("disk_usage") / 1024;

  //Get time format start
  dFormat = webra_db_get_uint("sys.date.dateform");
  tFormat = webra_db_get_uint("sys.date.timeform");

  if( dFormat == 0 ) {
    fm_date = YYYYMMDD;
  } else if( dFormat == 1 ) {
    fm_date = MMDDYYYY;
  } else {
    fm_date = DDMMYYYY;
  }

  if( tFormat == 0 ) {
    fm_time = H24;
  } else {
    fm_time = H12;
  }
  //Get time format end

  //start group loop
  for(group = ST_INTERNAL; group < ST_TYPE_NR; group++)
  {
    disk_index = 0;
    total_start_time = 0, total_end_time = 0;
    total_capacity = 0; //init total capacity.

    char buff[25];

    //start disk loop
    for(i=0; i<MAX_DISK; i++) {

      if( original_info.ucPortNo[group][i] != 0xff ) {
        disk_index = original_info.ucPortNo[group][i];
      } else {
        continue;
      }

      if( !(original_info.disk_state[group][i] & 0x01) )  { // disk existence
        continue;
      }

      //return disk index.
      webra_return_int("disk_index_%d_%d", disk_index, group, i);

      //get disk time.
      nf_disk_rec_disk_time(group, i, 1, &rec_disk_time[group][i], NULL);

      //compare disk start time with entire start time.
      disk_start_time = rec_disk_time[group][i].min_time;
      if(total_start_time == 0 || (disk_start_time != 0 && disk_start_time < total_start_time)) {
        total_start_time = disk_start_time;
      }

      //comapre disk end time with entire end time.
      disk_end_time = rec_disk_time[group][i].max_time;
      if(total_end_time == 0 || disk_end_time > total_end_time) {
        total_end_time = disk_end_time;
      }

      //init disk start/end time
      memset(&disk_start_time_str, 0x00, sizeof(char)*40);
      memset(&disk_end_time_str, 0x00, sizeof(char)*40);

      //return disk start time
      if(disk_start_time != 0){
        convert_datetime((time_t)disk_start_time, fm_date, fm_time, disk_start_time_str);
      }
      webra_return_string("start_time_%d_%d", disk_start_time_str, group, i);

      //return disk end time.
      if(disk_end_time != 0){
        convert_datetime((time_t)disk_end_time, fm_date, fm_time, disk_end_time_str);
      }
      webra_return_string("end_time_%d_%d", disk_end_time_str, group, i);

      //return disk model name.
      memset(model, 0x00, sizeof(char) * 12);
      memcpy(model, original_info.model_num[group][i], 12);
      model[12] = '\0';
      g_strstrip(model);
      webra_return_string("model_%d_%d", model, group, i);

      //return disk capacity (convert guint64 to string)
      memset(buff, 0x00, sizeof(buff));
      snprintf(buff, sizeof(buff), "%" G_GUINT64_FORMAT, original_info.disk_size[group][i]);
      webra_return_string("capacity_%d_%d", buff, group, i);

      //return disk status
      webra_return_boolean("status_%d_%d", original_info.disk_size[group][i], group, i);

      //get smart status
      /*ret = nf_smart_get_info(group, i, &smart_disk_info[group][i], NULL);
      if(!ret) {
        webra_return_uint("smart_stat_%d_%d", smart_disk_info[group][i].disk_status, group, i);
      }*/

      memset(&smart_disk_info, 0x00, sizeof(NF_SMART_DISK_INFO));
      ret = nf_smart_get_info(group, i, &smart_disk_info, NULL);
      if(ret) {
        webra_return_uint("smart_stat_%d_%d", smart_disk_info.disk_status, group, i);
      }

      //calc total capacity
      total_capacity += original_info.disk_size[group][i];

      if (group == ST_INTERNAL)
      {
        in_disk_count++;
      }
      else if (group == ST_EXTERNAL)
      {
        ex_disk_count++;
      }
    }
    //end disk loop.

    //return total capacity(convert guint64 to string)
    memset(buff, 0x00, sizeof(buff));
    snprintf(buff, sizeof(buff), "%" G_GUINT64_FORMAT, total_capacity);
    webra_return_string("total_capacity_%d", buff, group);
    //webra_return_long("total_capacity_%d", total_capacity, group);

    //return total start time
    if(total_start_time != 0) {
      convert_datetime((time_t)total_start_time, fm_date, fm_time, total_start_time_str);
      webra_return_string("total_start_time_%d", total_start_time_str, group);
    }

    //return total end time
    if(total_end_time != 0) {
      convert_datetime((time_t)total_end_time, fm_date, fm_time, total_end_time_str);
      webra_return_string("total_end_time_%d", total_end_time_str, group);
    }
  }

  //return internal disk count
  webra_return_int("in_disk_count", in_disk_count);

  //return external disk count
  webra_return_int("ex_disk_count", ex_disk_count);


  //return respons;
  return WEBRA_HOST_RETURN_SUCCESS;
}

  static int
convert_date(time_t time, FM_DATE_E dfmt, char *buf, int size_buf)
{
  struct tm ttm;
  localtime_r(&time, &ttm);

  switch( dfmt ) {
    case YYYYMMDD: // YYYYMMDD
      snprintf(buf, size_buf, "%04d-%02d-%02d",
              ttm.tm_year + 1900,
              ttm.tm_mon + 1,
              ttm.tm_mday);
      break;
    case MMDDYYYY: // MMDDYYYY
      snprintf(buf, size_buf, "%02d-%02d-%04d",
              ttm.tm_mon + 1,
              ttm.tm_mday,
              ttm.tm_year + 1900);
      break;
    case DDMMYYYY: // DDMMYYYY
      snprintf(buf, size_buf, "%02d-%02d-%04d",
              ttm.tm_mday,
              ttm.tm_mon + 1,
              ttm.tm_year + 1900);
      break;
    default:
      snprintf(buf, size_buf, "-");
      break;
  }

  return strlen(buf);
}

    static int
convert_time(time_t time, FM_TIME_E tfmt, char *buf, int size_buf)
{
    guint temp;
    struct tm ttm;

    localtime_r(&time, &ttm);

    temp = ttm.tm_hour;

    if( tfmt == H12 ) {
        if( temp > 12 )
            temp -= 12;
        else if( temp == 0 )
            temp = 12;
    }

    switch( tfmt ) {
        case H24:
            snprintf(buf, size_buf, "%02d:%02d:%02d",
                    temp, ttm.tm_min, ttm.tm_sec);
            break;
        case H12:
            snprintf(buf, size_buf, "%02d:%02d:%02d %s",
                    temp, ttm.tm_min, ttm.tm_sec,
                    (ttm.tm_hour >= 12 ? "PM" : "AM"));
            break;

        default:
            snprintf(buf, size_buf, "-");
            break;

    }

    return strlen(buf);
}

#define SPACE " "

  static int
convert_datetime(time_t tm, FM_DATE_E dfmt, FM_TIME_E tfmt, gchar *str)
{
    gchar strDate[16] = {0,};
    gchar strTime[16] = {0,};
    gint len = 0;

    len += convert_date(tm, dfmt, strDate, sizeof(strDate));
    len += strlen(SPACE);
    len += convert_time(tm, tfmt, strTime, sizeof(strTime));

    strncpy(str, strDate, sizeof(strDate));
    strncat(str, SPACE, sizeof(SPACE));
    strncat(str, strTime, sizeof(strTime));

    return len;
}
