#include "webra_host.h"
#include "webra_host_api.h"

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_cam_ptz_protocol_func()
{
  guint cnt = webra_db_get_uint("sys.info.ptz.PCNT");
  gint i = 0;
  gchar *name;

  webra_return_uint("protocol/cnt", cnt);
  for ( i = 0 ; i < cnt ; i++ ) {
    name = webra_db_get_string("sys.info.ptz.P%d.name",i);
    webra_return_string("protocol/%d", name, i);
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}
/*CAM MOTION PROFILE*/
