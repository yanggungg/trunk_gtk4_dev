#ifndef __WEBRA_API_H__
#define __WEBRA_API_H__

#include <glib.h>
#include <glib-object.h>

#include "webra_api_param.h"
#include "webra_feature.h"
#include "webra_host_api_auth.h"
#include "webra_host_db.h"
#include "webra_host_return.h"
#include "webra_host_json.h"
#include "nf_sysdb.h"
#include "nf_auth.h"

////////////////////////////////////////////////////////////////////////////////
#define WEBRA_MAX_API_LENGTH 256
////////////////////////////////////////////////////////////////////////////////

typedef struct _WEBRA_API_PROC_T {
  WEBRA_API_PARAM         *param;
  WEBRA_HOST_RETURN_CODE  (*func)(void);
  NF_SYSDB_CATE_E         db_category;
  gint                    allowed_group;
  gint                    group_authority;
} WEBRA_API_PROC;

typedef struct _WEBRA_API_CMD_T {
  gchar           *name;
  WEBRA_API_PROC  *proc;
} WEBRA_API_CMD;

////////////////////////////////////////////////////////////////////////////////
gboolean                webra_api_init();
WEBRA_HOST_RETURN_CODE  webra_api_main(json_t* query_json);
////////////////////////////////////////////////////////////////////////////////

gboolean webra_host_api_get_authority(gchar* api_name, AUTH_IDX auth_idx);
gboolean webra_host_api_get_authority_mask(gchar* api_name, gint *mask);
gboolean webra_host_api_set_authority(gchar* api_name, AUTH_IDX auth_idx, gboolean flag);
gboolean webra_host_api_set_authority_mask(gchar* api_name, gint mask);
////////////////////////////////////////////////////////////////////////////////

#endif //__WEBRA_API_H__
