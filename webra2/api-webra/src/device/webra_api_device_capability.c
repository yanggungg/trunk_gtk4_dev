#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_common.h"

  WEBRA_HOST_RETURN_CODE
webra_api_device_capability_func()
{
  gint ret = WEBRA_HOST_RETURN_SUCCESS;
  gchar email_address[128] = {0, };

  webra_return_boolean("openmode/status", webra_db_get_boolean("cam.install.mode"));
  webra_return_boolean("openmode/WEBRA_FEATURE_OPENMODE", WEBRA_FEATURE_OPENMODE);
  // IPX P3E MODEL
  webra_return_boolean("openmode/WEBRA_FEATURE_ALWAYS_OPENMODE", WEBRA_FEATURE_ALWAYS_OPENMODE);
  webra_return_boolean("openmode/dual_lan_status", webra_db_get_boolean("cam.install.dual_lan"));
  webra_return_boolean("openmode/WEBRA_FEATURE_DUAL_LAN", WEBRA_FEATURE_DUAL_LAN);

#if defined(_FIXED_POE_POWER_LIMIT) 
  webra_return_boolean("FIXED_POE_POWER_LIMIT", TRUE);
#else
  webra_return_boolean("FIXED_POE_POWER_LIMIT", FALSE);
#endif

#if defined(_SUPPORT_HUB)
  webra_return_boolean("NOT_SUPPORT_POE_HUB", FALSE);
#else
  webra_return_boolean("NOT_SUPPORT_POE_HUB", TRUE);
#endif

#if defined(_SUPPORT_HUB) && defined(GUI_16CH_SUPPORT) && (defined(_IPX_1648P4E) || defined(_IPX_1648M4E))
  webra_return_boolean("NOT_SUPPORT_POE_HUB_LIMIT", TRUE);
#elif defined(_SUPPORT_HUB)
  webra_return_boolean("NOT_SUPPORT_POE_HUB_LIMIT", FALSE);
#else
  webra_return_boolean("NOT_SUPPORT_POE_HUB_LIMIT", TRUE);
#endif

#if defined(_NOT_SUPPORT_POECHECK)
  webra_return_boolean("NOT_SUPPORT_POECHECK", TRUE);
#else
  webra_return_boolean("NOT_SUPPORT_POECHECK", FALSE);
#endif

  // REC MODE
  webra_return_uint("rec_mode", webra_db_get_uint("rec.mode"));

#if defined(_SUPPORT_DMVA)
  webra_return_boolean("support_dmva", TRUE);
#else
  webra_return_boolean("support_dmva", FALSE);
#endif

  webra_return_boolean("support_local_api", TRUE);

  snprintf(email_address, sizeof(email_address), "%s", webra_db_get_string("net.email.testmail"));
  if(email_address != NULL && strncmp(email_address, "choissi@debug.com", sizeof(email_address)) == 0) {
    webra_return_boolean("debug_mode", TRUE);
  } else {
    webra_return_boolean("debug_mode", FALSE);
  }

  return ret;
}
