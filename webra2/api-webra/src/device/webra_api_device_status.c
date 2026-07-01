#include "webra_host.h"
#include "webra_host_api.h"
#include "webra_host_db.h"
#include "nf_common.h"
#include "nf_notify.h"
#include "nf_sysman.h"
#include "scm.h"

// typedef enum _NF_DVR_STATUS_E
// {
//   NF_DVR_STATUS_INIT = 0,

//   NF_DVR_STATUS_LIVE = 1,
//   NF_DVR_STATUS_ZOOM = 2,   // ZOOM

//   NF_DVR_STATUS_PLAYBACK = 3,
//   NF_DVR_STATUS_RUN_PLAYBACK = 4, // PLAY
//   NF_DVR_STATUS_ARCHIVE = 5,
//   NF_DVR_STATUS_RUN_ARCHIVE = 6,

//   NF_DVR_STATUS_SETUP = 7, 

//   NF_DVR_STATUS_SHUTDOWN = 8,

//   NF_DVR_STATUS_LIVE_RUN_ARCHIVE = 9,// choissi 2009-11-24 <bf><c0><c8><c4> 2:13:54
//   NF_DVR_STATUS_LIVE_AUTO_SYNC = 10, // choissi 2009-11-24 <bf><c0><c8><c4> 2:13:54
//   NF_DVR_STATUS_LIVE_FWUPGRADE = 11, // choissi 2012-12-10 <bf><c0><c8><c4> 8:42:17

//   NF_DVR_STATUS_PTZ = 12,|

//   NF_DVR_STATUS_NR

// } NF_DVR_STATUS_E;

// typedef enum _RAID_ST {
//   RST_NORMAL = 0,
//   RST_DEGRADE,
//   RST_REBUILD,
//   RST_BROKEN
// }RAID_ST;

extern guint WEBBASE_AI_RULEDATA_CHANGED;

  WEBRA_HOST_RETURN_CODE
webra_api_device_get_status_func()
{
  gint ret = TRUE;

  gint dvr_online = 0;
  gboolean dvr_ready = 0;
  gboolean fs_is_online = 0;

  fs_is_online = nf_notify_get_param0("fs_status");
  int status = nf_notify_get_param0("dvr_status");
  
  int disk_raid = nf_notify_get_param0("disk_raid");
  int boot_event_status = get_boot_event_status();

  webra_return_int("raid_status", disk_raid);
  webra_return_int("status", status);
  webra_return_int("boot_event_status", boot_event_status);
  
  if (nf_notify_get_param0("dvr_status") == NF_DVR_STATUS_INIT) {
    dvr_ready = FALSE;
  } else {
    dvr_ready = TRUE;
  }

  // dvr_online
  // 0 : fs is not online
  // 1 : disk not exist
  // 2 : online
  if ( !fs_is_online && !dvr_ready ) {
    dvr_online = 0;
  } else if ( !fs_is_online && dvr_ready ) {
    dvr_online = 1;
  } else {
    dvr_online = 2;
  }

  webra_return_int("online", dvr_online);
  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_device_get_ai_ruledata_changed_func(){
  g_message("[WebRA] WEBBASE_AI_RULEDATA_CHANGED fetch! [%d] [%u]", WEBBASE_AI_RULEDATA_CHANGED, (unsigned)time(NULL));
  webra_return_int("ruledata_changed", WEBBASE_AI_RULEDATA_CHANGED);
  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_device_send_boot_event_func() {
  int status = webra_param_int("status");

  if(status >= 0) {
    set_boot_event_status(-1);
  }

  switch (status)
  {
    case -1:
      scm_reboot_system(RR_NA, 8000);
      break;
    case 0:
      // cmm_send_message(CMMPT_SCM, IRPL_BOOT_NODISK, (gint)DISK_NOSYNC, 0, 0);
      scm_boot_service(INFY_NODISK_BY_WEB);
      break;
    case 1:
      // cmm_send_message(CMMPT_SCM, IRPL_BOOT_DISK_NEED_FORMAT, DISK_SYNC, 0, 0);
      scm_boot_service(INFY_FORMAT_BY_WEB);
      break;
    default:
      break;
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}