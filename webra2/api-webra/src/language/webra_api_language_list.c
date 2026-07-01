#include "webra_host.h"
#include "webra_host_api.h"

  WEBRA_HOST_RETURN_CODE
webra_api_language_list_func()
{
  gint ret = TRUE;
  int i=0;
  gchar *lang_key;
  gchar *lang_name;
  gint lang_cnt;
  lang_cnt = webra_db_get_int("disp.osd.cnt_lang");
  // webra_return_int("cnt", lang_cnt);
  for (i = 0; i < lang_cnt; i++)
  {
    lang_key = webra_db_get_string("disp.osd.A%d",i);
    lang_name = webra_db_get_string("disp.osd.L%d",i);

    if( strcmp(lang_key, "") != 0 ){
      webra_return_string("lang/%s", lang_key, lang_name);
    }
  }
  return ret;
}