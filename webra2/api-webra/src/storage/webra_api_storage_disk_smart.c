#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_api_disk.h"
#include "scm.h"
#include "var.h"
//#include "ix_func.h"  //for using FM_DATE_E enum.

#define MAX_DISK      16

enum {
  ST_INTERNAL = 0,
  ST_EXTERNAL = 1,
  ST_TYPE_NR
};

  WEBRA_HOST_RETURN_CODE
webra_api_storage_disk_smart_func()
{
  gint respons = TRUE;

  NF_DISK_INFO disk_info;
  NF_SMART_DISK_INFO smart_info;
  gboolean status;

  int group, i, disk_index;
  int in_disk_count = 0;
  int ex_disk_count = 0;
  gint is_ex_disk_support = 0;
  gchar buf[256];

  memset(&disk_info, 0x00, sizeof(NF_DISK_INFO));
  memset(&smart_info, 0x00, sizeof(NF_SMART_DISK_INFO));

  status = nf_disk_get_info(&disk_info, NULL);
  if(disk_info.total_disks > 16) {
  	return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  is_ex_disk_support = var_get_supported_ext_disk();
  webra_return_boolean("is_ex_disk_support", is_ex_disk_support);

  for(group = 0; group < ST_TYPE_NR; group++) { //start outer for
  	for(i = 0; i < MAX_DISK; i++) { //start inner for
  	  status = nf_smart_get_info(group, i, &smart_info, NULL);
      disk_index = smart_info.ucPortNo[group][i];

      //return disk index
      webra_return_int("disk_index_%d_%d", disk_index, group, i);

      if(status && disk_index != 0xff) {
        webra_return_uint("smart_status_%d_%d", smart_info.disk_status, group, i);

        webra_return_uint("readerr_%d_%d", smart_info.raw_read_error_rate.value, group, i);

        webra_return_uint("spinup_%d_%d", smart_info.spin_up_time.raw, group, i);

        webra_return_uint("realloc_%d_%d", smart_info.reallocated_sector_ct.raw, group, i);


        webra_return_uint("seekerr_%d_%d", smart_info.seek_error_rate.value, group, i);

        /*memset(buf, 0, sizeof(buf));
        snprintf(buf, sizeof(buf), "")
        webra_return_int(buf, smart_info.reallocation_event_ct);*/

        /*webra_return_int(buf, smart_info.current_pending_sector);*/

        /*webra_return_int(buf, smart_info.offline_uncorrectable);*/

        webra_return_uint("startstop_%d_%d", smart_info.start_stop_cnt, group, i);

        webra_return_uint("diskonhours_%d_%d", smart_info.power_on_hours, group, i);

        webra_return_uint("spinretry_%d_%d", smart_info.spin_retry_cnt, group, i);

        webra_return_uint("powercyc_%d_%d", smart_info.power_cycle_cnt, group, i);

        webra_return_uint("temperature_%d_%d", smart_info.temperature_celsius, group, i);

        webra_return_string("serial_%d_%d", disk_info.sSerialNo[group][i], group, i);

        if (group == ST_INTERNAL)
        {
          in_disk_count++;
        }
        else if (group == ST_EXTERNAL)
        {
          ex_disk_count++;
        }
      } //end inner for

      webra_return_uint("readerr_th_%d", smart_info.raw_read_error_rate.threshold, group);

      webra_return_int("seekerr_th_%d", smart_info.seek_error_rate.threshold, group);

      webra_return_int("realloc_th_%d", 100);

  	} //end outer for

    //return internal disk count
    webra_return_int("in_disk_count", in_disk_count);

    //return external disk count
    webra_return_int("ex_disk_count", ex_disk_count);
  }

  return respons;
}