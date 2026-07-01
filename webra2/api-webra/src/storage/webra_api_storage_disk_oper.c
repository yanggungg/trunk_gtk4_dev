#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_api_disk.h"
#include "iux_msg.h"

static gchar* _get_login_password(gchar *id)
{
    gint i;
    gint usrcnt = nf_sysdb_get_uint("usr.UCNT");

    g_return_val_if_fail( id != NULL, NULL );

    for (i = 0; i < usrcnt; i++)
    {
        gchar *db_user_name;
        gchar buff[256];

        snprintf(buff, sizeof(buff), "usr.U%d.name", i);
        db_user_name = nf_sysdb_get_str_nocopy(buff);

        if ( !strncmp(db_user_name, id, strlen(db_user_name) ) )
        {
            snprintf(buff, sizeof(buff), "usr.U%d.pass", i);
            return nf_sysdb_get_str(buff);
        }
    }

    return NULL;
}

  WEBRA_HOST_RETURN_CODE
webra_api_storage_disk_format_func()
{
  gint ret = TRUE;

  gchar *user_id;
  gchar *passwd;
  gchar *param_passwd;

  user_id = webra_param_string("user_id");
  param_passwd = webra_param_string("passwd");
  passwd = _get_login_password(user_id);

  if(passwd == NULL || strcmp(param_passwd, passwd) != 0) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  scm_format_storage(IRET_SCM_FORMAT_STORAGE);

  return ret;
}
