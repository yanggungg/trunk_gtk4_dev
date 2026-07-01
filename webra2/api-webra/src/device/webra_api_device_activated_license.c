#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_common.h"
#include "scm.h"

    WEBRA_HOST_RETURN_CODE
webra_api_device_activated_license_func()
{
    guint is_activated_dmva = 0,
          is_activated_dlva = 0,
          is_activated_aibox = 0,
          ch = 0;

    for(ch = 0; ch < WEBRA_FEATURE_CH; ch++) {
        webra_return_uint("is_activated_dmva/%d", scm_license_is_activated_dmva(ch), ch);
        webra_return_uint("is_activated_aicam/%d", scm_license_is_activated_aicam(ch), ch);
    }
    
    is_activated_dlva = scm_license_is_activated_dlva();
    webra_return_uint("is_activated_dlva", is_activated_dlva);

    is_activated_aibox = scm_license_is_activated_aibox();
    webra_return_uint("is_activated_aibox", is_activated_aibox);

    return WEBRA_HOST_RETURN_SUCCESS;
}