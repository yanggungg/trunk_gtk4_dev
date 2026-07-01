#include "webra_host.h"
#include "webra_host_api.h"

static uint getUsrCovert(const char *login_user)
{
  int usrcnt;
  int i;
  char buff[128];
  char group_cv[16], buf2[32];
  char ucovert[33] = {0,};
  char gcovert[33] = {0,};
  char login_group[33] = {0,};

  guint ch = 0;
  unsigned long long usrcovert = 0, camcovert = 0;
  unsigned long long covert = 0;

  int login_idx;

  usrcnt = nf_sysdb_get_uint("usr.UCNT");
  zlog_debug(webra_log_get_host_zc(),"u[%s]", login_user);
  for( i=0 ; i < usrcnt ; i++ ) {
    char user[33];

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.name", i);

    if( strcmp( login_user, nf_sysdb_get_str_nocopy(buff) ) == 0 ) {
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "usr.U%d.grpname", i);
      snprintf( login_group, sizeof(login_group), "%s", nf_sysdb_get_str_nocopy(buff) );
      login_idx = i;

      zlog_debug(webra_log_get_host_zc(),"g [%s]", login_group);

      if( strcmp( login_group, "ADMIN" ) == 0 ) {
        strncpy(group_cv, "cv_admin", sizeof(group_cv));
      } else if( strcmp( login_group, "MANAGER" ) == 0 ) {
        strncpy(group_cv, "cv_manager", sizeof(group_cv));
      } else if( strcmp( login_group, "USER" ) == 0 ) {
        strncpy(group_cv, "cv_user", sizeof(group_cv));
      } else {
        g_warning("login group cannot be [%s]", login_group);
        strncpy(group_cv, "cv_logoff", sizeof(group_cv));
      }
      snprintf(ucovert, sizeof(ucovert),"%s", webra_db_get_string("usr.U%d.covert", i));

      for( ch = 0 ; ch < WEBRA_MAX_CHANNEL ; ch++ ) {
        // user covert
        if( ucovert[ch] == '1' ) {
          usrcovert |= (1ULL << (unsigned long long)ch);
        }

        // group covert
        snprintf(buf2, sizeof(buf2), "cam.C%d.%s", ch, group_cv);
        if( nf_sysdb_get_bool(buf2) ) {
          camcovert |= (1ULL << (unsigned long long)ch);
        }
      }
      covert = (usrcovert | camcovert);
      break;
    }
  }

  return covert;
}


  WEBRA_HOST_RETURN_CODE
webra_api_device_get_covert_func()
{
  gint ret = TRUE;
  int i = 0;
  guint ch = 0;
  unsigned long long covert = 0;
  gchar *userid = webra_host_cookie_get("userid");
  
  covert = getUsrCovert(userid);

  for(ch = 0; ch < WEBRA_MAX_CHANNEL; ch++)
  {
    gboolean cv_admin = webra_db_get_boolean("cam.C%d.cv_admin", ch);
    webra_return_boolean("covert/%d/cv_admin", cv_admin, ch);
    gboolean cv_manager = webra_db_get_boolean("cam.C%d.cv_manager", ch);
    webra_return_boolean("covert/%d/cv_manager", cv_manager, ch);
    gboolean cv_user = webra_db_get_boolean("cam.C%d.cv_user", ch);
    webra_return_boolean("covert/%d/cv_user", cv_user, ch);
    gboolean cv_logoff = webra_db_get_boolean("cam.C%d.cv_logoff", ch);
    webra_return_boolean("covert/%d/cv_logoff", cv_logoff, ch);
#if 1
    gboolean usr_covert = (covert & (1ULL<<(unsigned long long)ch) ) ? TRUE : FALSE;
    webra_return_boolean("covert/%d/usr_covert", usr_covert, ch);
#endif
    // g_message("%s cam[%d] covert[%d]", __FUNCTION__, ch, camcovert[ch].covert);
  }

  for( i=0 ; i < 4 ; i++ ) {
    gboolean cvt_disp = webra_db_get_boolean("usr.grp.G%d.cvt_disp", i);
    if( i == 0 )
      webra_return_boolean("covert/cvt_disp/admin", cvt_disp);
    else if( i == 1 )
      webra_return_boolean("covert/cvt_disp/manager", cvt_disp);
    else if( i == 2 )
      webra_return_boolean("covert/cvt_disp/user", cvt_disp);
    else
      webra_return_boolean("covert/cvt_disp/logoff", cvt_disp);
  }

  return ret;
}

