#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_common.h"
#include "scm.h"

typedef 
struct _WEB_SUPPORT_VA{
      guint supported_dmva ; // dmva : Support classic va
      guint supported_dlva ; // dlva : Support built-in ai
      guint supported_aicam; // aicam : Can use and connect AI pro cam
      guint supported_aibox; // aibox : Can use and connect AI box
} WEB_SUPPORT_VA;

gboolean
isThatVendor( char* vendorname ){
      return ( strcmp( webra_db_get_string("sys.info.vendor"), vendorname ) == 0 );
} 

void
getVaSupportType( WEB_SUPPORT_VA* support ){
      
      // DEFAULT
      support->supported_dmva  = scm_is_supported_dmva();
      support->supported_dlva  = scm_is_supported_dlva();
      support->supported_aicam = scm_is_supported_aicam();
      support->supported_aibox = scm_is_supported_aibox();

#ifdef WEB_MODEL_M4
      if ( isThatVendor("VIDECON") && ( nf_sysman_get_pba_type() == NF_SYSMAN_PBA_TYPE_B ) ){
            support->supported_dlva  = FALSE;
            support->supported_aibox = FALSE;
      }
#endif
}

      WEBRA_HOST_RETURN_CODE
webra_api_device_supported_va_func()
{
    guint is_supported_va = 0;
    WEB_SUPPORT_VA support = {0,};

    is_supported_va = scm_is_supported_va(); // va = dmva + dlva + aicam + aibox
    webra_return_uint("is_supported_va", is_supported_va);
    getVaSupportType( &support );

    webra_return_uint("is_supported_dmva",  support.supported_dmva);
    webra_return_uint("is_supported_dlva",  support.supported_dlva);
    webra_return_uint("is_supported_aicam", support.supported_aicam);
    webra_return_uint("is_supported_aibox", support.supported_aibox);

    return WEBRA_HOST_RETURN_SUCCESS;
}
