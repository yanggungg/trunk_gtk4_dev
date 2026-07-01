#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_common.h"

#if 0
  WEBRA_HOST_RETURN_CODE
webra_api_device_get_vloss_notify_func()
{
  gint ret = TRUE;

  guint vloss = nf_notify_get_param0("vloss");
  guint vloss1 = nf_notify_get_param1("vloss");

  webra_return_uint("vloss", vloss);
  webra_return_uint("vloss1", vloss1);
  
  return ret;
}
#else

  WEBRA_HOST_RETURN_CODE
webra_api_device_get_vloss_notify_func()
{
  gint ret = TRUE;
  unsigned long long ch = 0;
  unsigned long long vloss = nf_notify_get_param0("vloss");
  guint vloss1 = nf_notify_get_param1("vloss");
  guint vid_valid = nf_notify_get_param_idx("vloss", 2);
  //guint novideo = nf_notify_get_param1("vloss");
  
  gchar *userid = webra_host_cookie_get("userid");
  gchar *grpid  = webra_host_cookie_get("grpid");

  guint novideo = var_get_novideo_mask();
  //webra_api_device_covert.c 참고
  guint user_covert = 0;
  guint covert = 0;
  if(userid != NULL) {
    covert = getUsrCovert(userid);
  } else {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }
  gboolean cvt_disp = FALSE;
  
  if(grpid != NULL) {
    if(strcmp(grpid, "ADMIN") == 0) {
      cvt_disp = webra_db_get_boolean("usr.grp.G0.cvt_disp");
    } else if(strcmp(grpid, "MANAGER") == 0) {
      cvt_disp = webra_db_get_boolean("usr.grp.G1.cvt_disp");
    } else if(strcmp(grpid, "USER") == 0) {
      cvt_disp = webra_db_get_boolean("usr.grp.G2.cvt_disp");
    } else {
      cvt_disp = webra_db_get_boolean("usr.grp.G3.cvt_disp");
    }
  }
  
  for( ch = 0 ; ch < WEBRA_MAX_CHANNEL ; ch ++ ) {
    gint status = 0;
    gboolean cam_covert;
    // 0 : connect
    // 1 : video loss
    // 2 : no video
    // 3 : covert - no video <- this status is causing error to video loss event.
    // 4 : covert - covert <- this status is causing error to video loss event.
    if( vloss & ( 1ULL << ch ) ) {
      status = 1;
    }
    
    if( novideo & ( 1ULL << ch ) ) {
      status = 2;
    }
    
    // if(grpid != NULL) {
    //   if(strcmp(grpid, "ADMIN") == 0) {
    //     cam_covert = webra_db_get_boolean("cam.C%d.cv_admin", ch);
    //   } else if(strcmp(grpid, "MANAGER") == 0) {
    //     cam_covert = webra_db_get_boolean("cam.C%d.cv_manager", ch);
    //   } else if(strcmp(grpid, "USER") == 0) {
    //     cam_covert = webra_db_get_boolean("cam.C%d.cv_user", ch);
    //   } else {
    //     cam_covert = webra_db_get_boolean("cam.C%d.cv_logoff", ch);
    //   }

    //   if(cam_covert) {
    //     if( cvt_disp )
    //       status = 4;
    //     else 
    //       status = 3;
    //   }
    // }
    
    // if(covert != NULL) {
    //   gboolean usr_covert = (covert & (1ULL<<ch) ) ? TRUE : FALSE;
    //   if(usr_covert) {
    //     if( cvt_disp )
    //       status = 4;
    //     else 
    //       status = 3;
    //   }

    // }
    
    webra_return_uint("camera_status/%d", status, ch);
  }

  webra_return_uint("novideo", novideo);
  webra_return_uint("vloss", vloss);
  webra_return_uint("vloss1", vloss1);
  webra_return_uint("vid_valid", vid_valid);
  webra_return_string("userid", userid);
  webra_return_string("grpid", grpid);
  return ret;
}
#endif
