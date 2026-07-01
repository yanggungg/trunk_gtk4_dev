#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_util_jpeg.h"

static char *         _jpegvlossname = "vloss.jpg";
static char *         _jpegfailname = "imgfail.jpg";
#define     VLOSS_FILENAME "/NFDVR/webra/lighttpd/htdocs/images/vloss.jpg"
#define     IMGFAIL_FILENAME "/NFDVR/webra/lighttpd/htdocs/images/imgfail.jpg"

typedef struct _WEBBASE_USR_COVERT_INFO_T {
    unsigned int    covert;
    gboolean    covert_disp;
} WEBBASE_USR_COVERT_INFO;

typedef struct _JPEG_REQUEST_T {
  gint ch;
  gint q;
} JPEG_REQUEST;

static void _get_jpeg_vloss_path(gchar* path)
{
    snprintf(path, 256, "../images/%s", _jpegvlossname );
#ifdef __DEBUG__WEB_JPEG
    g_message("%s path[%s]", __FUNCTION__, path);
#endif
}

static void _get_jpeg_fail_path(gchar* path)
{
    snprintf(path, 256, "../images/%s", _jpegfailname );
#ifdef __DEBUG__WEB_JPEG
    g_message("%s path[%s]", __FUNCTION__, path);
#endif
}


  WEBRA_HOST_RETURN_CODE
webra_api_jpeg_get_path_func()
{
  gint ret = TRUE;

  WEBBASE_USR_COVERT_INFO covert;
  guint packet_len;
  JPEG_REQUEST jpg_req;
  gchar buff[128] = {0,};

  gint status = 0;
  gboolean cam_covert;

  gchar *userid;
  gchar *grpid;

  gboolean cvt_disp = FALSE;

  // unsigned long long ch = 0;
  guint ch = 0;
  guint retry_cnt = 40; //30; //60;
  char filepath[256];
  gint openmode = 0;
  gboolean is_request = 0;
  NF_JPEG_MAN_SNAPSHOT *snapshot = NULL;
  //g_message("%s IN", __FUNCTION__);

  ch = webra_param_uint("ch");
  openmode = webra_param_int("openmode");

  if(openmode == NULL) {
    openmode = 0;
  }

  userid = webra_host_cookie_get("userid");
  grpid = webra_host_cookie_get("grpid");

  if( ch > WEBRA_MAX_CHANNEL) {
    return FALSE;
  }

#if defined(_HDS_0806) || defined(_HDS_1609)
#define JPEG_REQUEST_TIMING 550
#define JPEG_CHECK_TIMING 1200
#elif DVR_TYPE == HDY
#define JPEG_REQUEST_TIMING 550
#define JPEG_CHECK_TIMING 550
#elif DVR_TYPE == UTM2G
#define JPEG_REQUEST_TIMING 200
#define JPEG_CHECK_TIMING 3000
#elif defined(_IPX_0824VE) || defined(_IPX_0412VE) || defined(_IPX_0824ECO)|| defined(_IPX_0412ECO)
#define JPEG_REQUEST_TIMING 2500
#define JPEG_CHECK_TIMING 6000
#else
#define JPEG_REQUEST_TIMING 2500 //1500
#define JPEG_CHECK_TIMING 6000 //3000
#endif
  covert.covert = getUsrCovert(userid);
  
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

  if( nf_notify_get_param0( "vloss" ) & (0x1<<ch) && !openmode) {
    _get_jpeg_vloss_path(filepath); // FIXME req VLOSS IMAGE
  }else{

    do {
      
      if( nf_jpeg_man_check_snapshot( ch, NF_SECOND_SIZE, JPEG_CHECK_TIMING ) )
      {
        if( nf_jpeg_man_get_snapshot( ch, NF_SECOND_SIZE, &snapshot ) )
        {
          snprintf(filepath, sizeof(filepath)-1,"../jpeg/ch%02d_%d_%06d.jpg",
                  ch, snapshot->ctime.tv_sec, snapshot->ctime.tv_usec);

          nf_jpeg_man_free_snapshot(snapshot);
          g_message("!!!!!!!!!!!!! retry_cnt [%s][%d][%d]\n",__FUNCTION__,__LINE__,retry_cnt);
          
          if(covert.covert & (1 << ch)){
            g_message("[%s] [%d] [DEBUG] ch%02d is channel coverted.", __FUNCTION__, __LINE__, ch);
            snprintf(filepath, sizeof(filepath)-1,"../images/vloss.jpg");
          }

          if(grpid != NULL) {
            if(strcmp(grpid, "ADMIN") == 0) {
              cam_covert = webra_db_get_boolean("cam.C%d.cv_admin", ch);
            } else if(strcmp(grpid, "MANAGER") == 0) {
              cam_covert = webra_db_get_boolean("cam.C%d.cv_manager", ch);
            } else if(strcmp(grpid, "USER") == 0) {
              cam_covert = webra_db_get_boolean("cam.C%d.cv_user", ch);
            } else {
              cam_covert = webra_db_get_boolean("cam.C%d.cv_logoff", ch);
            }

            if(cam_covert) {
              g_message("[%s] [%d] [DEBUG] ch%02d is group coverted.", __FUNCTION__, __LINE__, ch);
              snprintf(filepath, sizeof(filepath)-1,"../images/vloss.jpg");
            }
          } else {
            g_message("[%s] [%d] [DEBUG] group id is null.", __FUNCTION__, __LINE__, ch);
          }

          break;
        } else {
          //g_message("[%s] [%d] [DEBUG] nf_jpeg_man_get_snapshot() result is not TRUE. maybe error occurred in this function.", __FUNCTION__, __LINE__);
        }
      } else {
        //g_message("[%s] [%d] [DEBUG] nf_jpeg_man_check_snapshot() result is not TRUE. maybe error occurred in this function.", __FUNCTION__, __LINE__);
      }

      //if( !is_request ) // jpeg �청
      is_request = nf_jpeg_man_request_snapshot( ch, NF_SECOND_SIZE, JPEG_REQUEST_TIMING );

      g_usleep(33000);
    }while( --retry_cnt > 0 );

    if(retry_cnt == 0)
    {
       g_message("FAIL retry_cnt [%s][%d][%d]\n",__FUNCTION__,__LINE__,retry_cnt);
      _get_jpeg_fail_path(filepath);
    }
  }

  g_message("[%s] [%d] [DEBUG] filepath: %s", __FUNCTION__, __LINE__, filepath);
  webra_return_string("filepath", filepath);

  return ret;
}
