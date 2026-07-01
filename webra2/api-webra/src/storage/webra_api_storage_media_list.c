#include "webra_host.h"
#include "webra_host_api.h"
#include "scm.h"

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_storage_media_list_func()
{
__FUNC_IN__;

  MEDIA_INFO_T *media_info = NULL;
  int index, cnt;

  media_info = scm_new_media_list(&cnt);

  for (index = 0; index < cnt; index += 1) {
    webra_return_uint("%d/id", media_info[index].id, index);
    webra_return_string("%d/title", media_info[index].title, index);
  }

  scm_free_media_list(media_info);
__FUNC_OUT__;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////