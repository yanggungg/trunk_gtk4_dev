#include "webra_host.h"
#include "webra_host_api.h"

#include "scm.h"

  WEBRA_HOST_RETURN_CODE
webra_api_system_get_system_information_func()
{
  guint sensor_count = 0;
  guint i = 0;
  uint swvertime = 0;  //last fw update date(timestamp)
  unsigned char swverdate[64];  //last fw update date(string)

  guint dFormat, tFormat;  //date format, time format
  FM_DATE_E fm_date;  //enum: date format
  FM_TIME_E fm_time;  //enum: time format

  char resol[16];
  char output[16];
  memset(resol, 0x00, sizeof(resol));
  memset(output, 0x00, sizeof(output));
  strncpy(resol, nf_sysman_get_resolution(), sizeof(resol)-1);
  strncpy(output, nf_sysman_get_output_mode(), sizeof(output)-1);
  webra_return_string("resolution", resol);
  webra_return_string("output", output);

  char dvr_addr_str[256];
  scm_get_dvr_addr_str(dvr_addr_str, sizeof(dvr_addr_str));
  webra_return_string("dvr_addr_str", dvr_addr_str);

  swvertime = nf_sysdb_get_uint("sys.info.fwup_time");  //get last fw update date from db.
  dFormat = nf_sysdb_get_uint("sys.date.dateform");  //get date format from db.
  tFormat = webra_db_get_uint("sys.date.timeform");  //get time format from db.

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

  if( swvertime != 0 ) {
      convert_datetime( swvertime, fm_date, fm_time, swverdate );
  } else {
      snprintf(swverdate,sizeof(swverdate),"N/A");
  }
  webra_return_string("swverdate", swverdate);

  return WEBRA_HOST_RETURN_SUCCESS;
}

