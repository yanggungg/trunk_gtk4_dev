#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_api_disk.h"

  WEBRA_HOST_RETURN_CODE
webra_api_storage_disk_count_func()
{
  gint ret = TRUE;

  NF_DISK_INFO      dsk_info;
  gboolean status;

  memset(&dsk_info, 0x00, sizeof(NF_DISK_INFO));

  status = nf_disk_get_info(&dsk_info, NULL);

  webra_return_int("diskCnt", dsk_info.total_disks);
  return ret;
}