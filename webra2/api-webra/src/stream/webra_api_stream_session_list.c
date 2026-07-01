#include "webra_host.h"
#include "webra_host_api.h"
#include "scm.h"

  WEBRA_HOST_RETURN_CODE
webra_api_stream_session_list_func()
{
  gboolean ret = TRUE;
  // guint session_cnt =
  gint session_cnt;
  SESSION_LIST_T *session_list = NULL;

  int i;

  char id[64];
  char userid[64];
  char type[64];
  char addr[64];

  session_list = scm_new_net_session_list(&session_cnt);
  if (!session_list) {
      webra_return_uint("session_cnt", 0);
    return TRUE;
  }

  webra_return_uint("session_cnt",session_cnt);
  
  for(i = 0 ; i < session_cnt ; i++ ){
    memset(id, 0x00, sizeof(id));
    memset(userid, 0x00, sizeof(userid));
    memset(type, 0x00, sizeof(type));
    memset(addr, 0x00, sizeof(addr));

    snprintf(id, sizeof(id), "user%d/id", i);
    webra_return_uint(id,session_list[i].id);

    snprintf(userid, sizeof(userid), "user%d/userid", i);
    webra_return_string(userid,session_list[i].user_id);

    snprintf(type, sizeof(type), "user%d/type", i);
    webra_return_uint(type,session_list[i].type);

    snprintf(addr, sizeof(addr), "user%d/addr", i);
    webra_return_string(addr,session_list[i].addr);
  }

  scm_free_net_session_list(session_list);

  return ret;
}