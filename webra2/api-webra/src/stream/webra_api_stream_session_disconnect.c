#include "webra_host.h"
#include "webra_host_api.h"

  WEBRA_HOST_RETURN_CODE
webra_api_stream_session_disconnect_func()
{
  gboolean ret = TRUE;
  // idx : session index
  guint sess_id = webra_param_uint("idx");

  zlog_debug(webra_log_get_host_zc(),"disconn session id [%d]\n", sess_id);
  scm_disconnect_session(sess_id);

  webra_return_string("result", "success");

  return ret;
}