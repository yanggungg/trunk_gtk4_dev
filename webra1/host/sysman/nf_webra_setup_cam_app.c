#include <sys/errno.h>
#include <stdlib.h>
#include "nf_common.h"
#include "nf_sysdb.h"
#include "nf_network.h"
#include "nf_ptz.h"
#include "nf_api_cam.h"
#include "nf_api_ipcam.h"
#include "nf_api_disk.h"
#include "nf_util_netif.h"
#include "nf_api_play.h"
#include "nf_ptz.h"
#include "nf_event.h"

#include "nf_webra_setup_cam_app.h"
#include "scm.h"
#include "ivca_def.h"
#include "nf_record.h"

#if DVR_TYPE == DVR_TYPE_NVR
#include "nf_api_openmode.h"
#include "nf_api_live.h"
#endif //(DVR_TYPE == DVR_TYPE_NVR)

#if defined(_ANF4G_0412D) || defined(_ANF4G_0824D) || defined(_ANF4G_1648D) || \
  defined(_ATM4G_1648D) || defined(_ATM4G_0824D) || defined(_ATM4G_0412D) || \
  defined(_UTM4G_1624D) || defined(_UTM4G_0812D) || defined(_UTM4G_0406D)
#include "nf_video_type.h"
#endif

#define __DEBUG_WEB_CAM__

#ifdef __DEBUG_WEB_CAM
#define WEB_DBG(s...) g_message(s)
#else
#define WEB_DBG(s...)
#endif

#define __API2DEBUG

#define MAX_MOTION_LAYER_RECT 10

int getUsrGroup(const char *login_user, char *login_group);

#if 0
  int
webbase_packet_get_camera_covert(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_COVERT		 covert;
  WEBBASE_PACKET	   	 packet;

  char *login_user,
       login_group[33] = {0,};

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(man);

  memset( &man, 0, sizeof(man) );
  memcpy( &packet, buff_rcv, packet_len );

  if( login_idx == i ) {
    char buf1[16], buf2[16];

    if( strcmp(login_group, "ADMIN") == 0 ) {
      strcpy(buf1, "cv_admin");
    } else if( strcmp(login_group, "MANAGER") ) == 0 {
      strcpy(buf1, "cv_manager");
    } else if( strcmp(login_group, "USER") ) == 0 {
      strcpy(buf1, "cv_user");
    } else {
      strcpy(buf1, "cv_logoff");
      g_message("not valid group[%s]", login_group);
    }

    // get covert information
    for( ch = 0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
      // user covert
      if( man[i].covert[ch] == '1' ) {
        usrcovert |= (1 << ch);
      }

      // group covert
      snprintf(buf2, sizeof(buf2), "cam.C%d.%s", ch, buf1);
      if( nf_sysdb_get_bool(buf2) ) {
        camcovert |= (1 << ch);
      }

      man[i].covert[ch] = (usrcovert | camcovert) ? '1' : '0';
    }
    g_message("%s usrcovert[%s]\n", __func__, man[i].covert);

  }
}
#endif

  int
webbase_packet_set_cameratitle(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAMTITLE		 cameratitle;
  WEBBASE_PACKET	   		 packet;
  int write_len;
  int i;
  guint packet_len;
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAMTITLE);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &cameratitle, packet.data, sizeof(WEBBASE_CAMTITLE) );

  for(i = 0; i < WEB_NUM_VIDEO_CH; i++) {
    if (g_utf8_strlen(cameratitle.title[i], 50 + 4) > 20) {
      return WEBBASE_ERR_RET_INTERNAL;
    }
  }
  for(i=0;i<WEB_NUM_VIDEO_CH;i++)
  {
    char buf[128];
    snprintf(buf, sizeof(buf), "cam.C%d.title", i);
    nf_sysdb_set_str(buf, cameratitle.title[i]);

#ifdef __DEBUG_WEB_CAM
    g_message("%s cameratitle.title[%d][%s]", __FUNCTION__, i, cameratitle.title[i]);
#endif
  }

  nf_sysdb_set_bool("cam.SHOW", cameratitle.cam_usenum);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAMTITLE, sizeof(WEBBASE_CAMTITLE)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

  int
webbase_packet_get_cameratitle(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAMTITLE		 cameratitle;
  WEBBASE_PACKET	   packet;
  int i;
  int write_len;
  guint packet_len;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAMTITLE);

  memset( &cameratitle, 0x00, sizeof(WEBBASE_CAMTITLE) );
#ifdef __DEBUG_WEB_CAM
  g_message("%s WEB_NUM_VIDEO_CH[%d]", __FUNCTION__, WEB_NUM_VIDEO_CH);
#endif
  for(i=0;i<WEB_NUM_VIDEO_CH;i++)
  {
    char buf[128];
    char *cam_title;
    snprintf(buf, sizeof(buf), "cam.C%d.title", i);

    cam_title = nf_sysdb_get_str_nocopy(buf);
    if(cam_title == NULL)
    {
      g_warning("%s cam_title[%d] == NULL", __FUNCTION__, i);
      return WEBBASE_ERR_RET_INTERNAL;
    }

    snprintf(cameratitle.title[i], sizeof(cameratitle.title[i]), "%s", cam_title);

#ifdef __DEBUG_WEB_CAM
    g_message("%s cameratitle.title[%d][%s]", __FUNCTION__, i, cameratitle.title[i]);
#endif
  }

  cameratitle.cam_usenum = nf_sysdb_get_bool("cam.SHOW");

#ifdef __DEBUG_WEB_CAM
  g_message("%s cameratitle.title[%d]", __FUNCTION__, cameratitle.cam_usenum);
#endif

  memcpy( packet.data, &cameratitle, sizeof(WEBBASE_CAMTITLE) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAMTITLE, sizeof(WEBBASE_CAMTITLE)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

  int
webbase_packet_set_cameratitle_each(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAMTITLE_EACH		 cameratitle;
  WEBBASE_PACKET	   		 packet;
  int write_len=0;
  int i=0;
  guint packet_len=0;
  char buf[128];
  gint channel=0;

  memset(buf, 0x00, sizeof(buf));

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAMTITLE_EACH);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &cameratitle, packet.data, sizeof(WEBBASE_CAMTITLE_EACH) );

  if (g_utf8_strlen(cameratitle.title, 50 + 4) > 20) {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  channel = cameratitle.channel;
  snprintf(buf, sizeof(buf), "cam.C%d.title", channel);
  nf_sysdb_set_str(buf, cameratitle.title);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAMTITLE_EACH, sizeof(WEBBASE_CAMTITLE_EACH)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_camimage(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAMIMAGE image[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET	   packet;
#if DVR_TYPE == DVR_TYPE_NVR
  NFIPCamImageProfile ipcamProfile;
#endif
  guint packet_len;
  guint write_len;
  gchar buff[256];

  int ch;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(image);
  memset(image, 0x00, sizeof(image));

  for(ch=0;ch<WEB_NUM_VIDEO_CH;ch++)
  {
#if DVR_TYPE == DVR_TYPE_NVR
    if (!nf_ipcam_get_image_profile(ch, &ipcamProfile))
      return 0;

    image[ch].support = ipcamProfile.supported;
#elif DVR_TYPE == DVR_TYPE_HDY
    if( HDI_CAMTYPE_MASK & (1<<ch) ) {
      // HD not support
      image[ch].support = 0;
    } else {
      image[ch].support = 0xff;
    }
#else
    image[ch].support = 0xff;
#endif

    snprintf(buff, sizeof(buff),"cam.C%d.bright", ch);
    image[ch].brightness = nf_sysdb_get_uint(buff);

    snprintf(buff, sizeof(buff),"cam.C%d.tint", ch);
    image[ch].tint = nf_sysdb_get_uint(buff);

    snprintf(buff, sizeof(buff),"cam.C%d.color", ch);
    image[ch].color = nf_sysdb_get_uint(buff);


    snprintf(buff, sizeof(buff),"cam.C%d.contrast", ch);
    image[ch].contrast = nf_sysdb_get_uint(buff);
#ifdef __DEBUG_WEB_CAM
    g_message("%s image[%d].brightness[%d] image[%d].tint[%d] image[%d].color[%d] image[%d].contrast[%d]",
        __FUNCTION__, ch, image[ch].brightness ,ch, image[ch].tint ,ch, image[ch].color ,ch, image[ch].contrast);
#endif
  }

  memcpy( packet.data, &image, sizeof(image) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAMIMAGE, sizeof(image)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_camimage(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAMIMAGE		 image[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET	   		 packet;
  int write_len;
  int ch;
  guint packet_len;
  char buff[128];

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(image);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( image, packet.data, sizeof(image) );

  for(ch=0;ch<WEB_NUM_VIDEO_CH;ch++)
  {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff),"cam.C%d.bright", ch);
    nf_sysdb_set_uint(buff, image[ch].brightness);
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff),"cam.C%d.tint", ch);
    nf_sysdb_set_uint(buff, image[ch].tint);
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff),"cam.C%d.color", ch);
    nf_sysdb_set_uint(buff, image[ch].color);
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff),"cam.C%d.contrast", ch);
    nf_sysdb_set_uint(buff, image[ch].contrast);
  }

  memset(image, 0, sizeof(image));

  for(ch=0;ch<WEB_NUM_VIDEO_CH;ch++)
  {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff),"cam.C%d.bright", ch);
    image[ch].brightness = nf_sysdb_get_uint(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff),"cam.C%d.tint", ch);
    image[ch].tint = nf_sysdb_get_uint(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff),"cam.C%d.color", ch);
    image[ch].color = nf_sysdb_get_uint(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff),"cam.C%d.contrast", ch);
    image[ch].contrast = nf_sysdb_get_uint(buff);

    #if WEB_MODEL_TYPE == IPX_L || WEB_MODEL_TYPE == IPX_P || WEB_MODEL_TYPE == IPX_VE || WEB_MODEL_TYPE == IPX_ECO
    #else
      nf_cam_set_attr(ch, image[ch].brightness, image[ch].contrast, image[ch].tint, image[ch].color);
    #endif
  }

  memcpy( packet.data, &image, sizeof(image) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAMIMAGE, sizeof(image)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_analogtype(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_ANALOGTYPE       analogtype[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET      packet;
  WEBBASE_HEADER          header;
  guint packet_len;
  guint write_len;
  int ch, i;
  char buf[128];

  g_message("%s %d IN", __FUNCTION__, __LINE__);

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_ANALOGTYPE);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &header, &packet.header, sizeof(WEBBASE_HEADER));
  memset(analogtype, 0x00, sizeof(analogtype));

  g_message("%s %d ", __FUNCTION__, __LINE__);

  for(ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    snprintf(buf, sizeof(buf), "cam.C%d.analog_type", ch);
    analogtype[ch].analogtype = nf_sysdb_get_uint(buf);
  }

  g_message("%s %d DONE", __FUNCTION__, __LINE__);

  memcpy( packet.data, &analogtype, sizeof(analogtype) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_ANALOGTYPE, sizeof(analogtype)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  g_message("%s %d SEND", __FUNCTION__, __LINE__);

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_covert(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAMCOVERT       camcovert[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET	    packet;
  WEBBASE_HEADER          header;
  guint packet_len;
  guint write_len;
  int ch, i;
  char buf[128];

  uint covert;

  char *login_user;

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAMCOVERT);
#if 1
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &header, &packet.header, sizeof(WEBBASE_HEADER));

  login_user = header.id;

  // get current user's covert
  covert = getUsrCovert(login_user);
#endif

  memset(camcovert, 0x00, sizeof(camcovert));

  for(ch = 0; ch < WEB_NUM_VIDEO_CH; ch++)
  {
    snprintf(buf, sizeof(buf), "cam.C%d.cv_admin", ch);
    camcovert[ch].cv_admin = nf_sysdb_get_bool(buf);

    snprintf(buf, sizeof(buf), "cam.C%d.cv_manager", ch);
    camcovert[ch].cv_manager = nf_sysdb_get_bool(buf);

    snprintf(buf, sizeof(buf), "cam.C%d.cv_user", ch);
    camcovert[ch].cv_user = nf_sysdb_get_bool(buf);

    snprintf(buf, sizeof(buf), "cam.C%d.cv_logoff", ch);
    camcovert[ch].cv_logoff = nf_sysdb_get_bool(buf);

#if 1
    camcovert[ch].covert = (covert & (1<<ch) ) ? 1 : 0;
#endif

#ifdef __DEBUG_WEB_CAM
    g_message("%s cam[%d] covert[%d]", __FUNCTION__, ch, camcovert[ch].covert);
#endif

  }

  camcovert[0].cvt_disp = 0;

#if DVR_TYPE == DVR_TYPE_NVR || DVR_TYPE == DVR_TYPE_HDY || WEB_MODEL_TYPE == UTM2G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ANF4G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ATM4G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_UTM4G
  for( i=0 ; i < 4 ; i++ ) {
    snprintf(buf, sizeof(buf), "usr.grp.G%d.cvt_disp", i);
    if( nf_sysdb_get_bool(buf) ) {
      camcovert[0].cvt_disp |= ( 1<<i );
    }
  }
#endif

  memcpy( packet.data, &camcovert, sizeof(camcovert) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_COVERT, sizeof(camcovert)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_covert(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAMCOVERT       camcovert[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET          packet;

  int write_len;
  int ch;
  guint packet_len;

  gchar                   buf[128];

  gchar                   covert_admin[16+1] = "0000000000000000";
  gchar                   covert_man[16+1] = "0000000000000000";
  gchar                   covert_usr[16+1] = "0000000000000000";

  gchar                   nameman[33] = {0, },
                          nameusr[33] = {0, };

  guint                   usrcnt;
  gint                    i;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(camcovert);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &camcovert, packet.data, sizeof(camcovert) );

  for(ch=0;ch<WEB_NUM_VIDEO_CH;ch++)
  {
    snprintf(buf, sizeof(buf), "cam.C%d.cv_admin", ch);
    nf_sysdb_set_bool(buf, camcovert[ch].cv_admin);

    if( camcovert[ch].cv_admin )
      covert_admin[ch] = '1';
    else
      covert_admin[ch] = '0';

    snprintf(buf, sizeof(buf), "cam.C%d.cv_manager", ch);
    nf_sysdb_set_bool(buf, camcovert[ch].cv_manager);

    if( camcovert[ch].cv_manager )
      covert_man[ch] = '1';
    else
      covert_man[ch] = '0';

    snprintf(buf, sizeof(buf), "cam.C%d.cv_user", ch);
    nf_sysdb_set_bool(buf, camcovert[ch].cv_user);

    if( camcovert[ch].cv_user )
      covert_usr[ch] = '1';
    else
      covert_usr[ch] = '0';

    snprintf(buf, sizeof(buf), "cam.C%d.cv_logoff", ch);
    nf_sysdb_set_bool(buf, camcovert[ch].cv_logoff);
  }

#if DVR_TYPE == DVR_TYPE_NVR || DVR_TYPE == DVR_TYPE_HDY  || WEB_MODEL_TYPE == UTM2G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ANF4G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_ATM4G || WEB_MODEL_TYPE == WEB_MODEL_TYPE_UTM4G
  for( i=0 ; i < 4 ; i++ ) {
    snprintf(buf, sizeof(buf), "usr.grp.G%d.cvt_disp", i);
    nf_sysdb_set_bool(buf, (camcovert[0].cvt_disp & (1<<i)) ? TRUE : FALSE);
  }
#endif

#ifdef __DEBUG_WEB_CAM
  g_message("%s covert_admin[%s]", __func__, covert_admin);
  g_message("%s covert_man[%s]", __func__, covert_man);
  g_message("%s covert_usr[%s]", __func__, covert_usr);
#endif

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_COVERT, sizeof(camcovert)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_motion_dvr_act(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_MOTION_DVR_ACT   motion_act;
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  int i;
  char buf[128];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_MOTION_DVR_ACT);

  memset( &motion_act, 0, sizeof(WEBBASE_CAM_MOTION_DVR_ACT) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &motion_act, packet.data, sizeof(WEBBASE_CAM_MOTION_DVR_ACT) );

  for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.act", i);
    nf_sysdb_set_bool(buf, motion_act.act[i]);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.detect", i);
    nf_sysdb_set_uint(buf, motion_act.detect[i]);
  }
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_MOTION_DVR_ACT, sizeof(WEBBASE_CAM_MOTION_DVR_ACT)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_motion_dvr_act(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_MOTION_DVR_ACT    motion_act;
  WEBBASE_PACKET	    packet;
  guint packet_len;
  guint write_len;
  int i;

  char buf[128];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_MOTION_DVR_ACT);
  memset(&motion_act, 0x00, sizeof(WEBBASE_CAM_MOTION_DVR_ACT));

  memcpy( &packet, buff_rcv, sizeof(WEBBASE_HEADER) + sizeof(unsigned char) );

  for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.act", i);
    motion_act.act[i] = nf_sysdb_get_bool(buf);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.detect", i);
    motion_act.detect[i] = nf_sysdb_get_uint(buf);
  }

  memcpy( packet.data, &motion_act, sizeof(WEBBASE_CAM_MOTION_DVR_ACT) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_MOTION_DVR_ACT, sizeof(WEBBASE_CAM_MOTION_DVR_ACT)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;

}




int webbase_packet_set_motion_dvr(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_MOTION_DVR	motion;
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  int i;
  char buf[128];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_MOTION_DVR);

  memset( &motion, 0, sizeof(WEBBASE_CAM_MOTION_DVR) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &motion, packet.data, sizeof(WEBBASE_CAM_MOTION_DVR) );

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.act", motion.ch);
  nf_sysdb_set_bool(buf, motion.act);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.detect", motion.ch);
  nf_sysdb_set_uint(buf, motion.detect);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.sense_d", motion.ch);
  nf_sysdb_set_uint(buf, motion.sense_d);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.sense_n", motion.ch);
  nf_sysdb_set_uint(buf, motion.sense_n);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.spatial_d", motion.ch);
  nf_sysdb_set_uint(buf, motion.spatial_d);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.spatial_n", motion.ch);
  nf_sysdb_set_uint(buf, motion.spatial_n);

  snprintf(buf, sizeof(buf), "alarm.motion.M%d.temporal_d", motion.ch);
  nf_sysdb_set_uint(buf, motion.temporal_d);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.temporal_n", motion.ch);
  nf_sysdb_set_uint(buf, motion.temporal_n);

  snprintf(buf, sizeof(buf), "alarm.motion.M%d.velocity_d", motion.ch);
  nf_sysdb_set_uint(buf, motion.velocity_d);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.velocity_n", motion.ch);
  nf_sysdb_set_uint(buf, motion.velocity_n);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.area", motion.ch);
  nf_sysdb_set_str(buf, motion.area);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.time_start", motion.ch);
  nf_sysdb_set_uint(buf, motion.time_start);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.time_end", motion.ch);
  nf_sysdb_set_uint(buf, motion.time_end);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_MOTION_DVR, sizeof(WEBBASE_CAM_MOTION_DVR)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_motion_dvr(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_MOTION_DVR	    motion;
  WEBBASE_PACKET	    packet;
  guint packet_len;
  guint write_len;
  int i;

  char buf[128];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_MOTION_DVR);
  memset(&motion, 0x00, sizeof(WEBBASE_CAM_MOTION_DVR));

  memcpy( &packet, buff_rcv, sizeof(WEBBASE_HEADER) + sizeof(unsigned char) );
  memcpy( &motion.ch, packet.data, sizeof(unsigned char) );

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.act", motion.ch);
  motion.act = nf_sysdb_get_bool(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.detect", motion.ch);
  motion.detect = nf_sysdb_get_uint(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.sense_d", motion.ch);
  motion.sense_d = nf_sysdb_get_uint(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.sense_n", motion.ch);
  motion.sense_n = nf_sysdb_get_uint(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.spatial_d", motion.ch);
  motion.spatial_d = nf_sysdb_get_uint(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.spatial_n", motion.ch);
  motion.spatial_n = nf_sysdb_get_uint(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.temporal_d", motion.ch);
  motion.temporal_d = nf_sysdb_get_uint(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.temporal_n", motion.ch);
  motion.temporal_n = nf_sysdb_get_uint(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.velocity_d", motion.ch);
  motion.velocity_d = nf_sysdb_get_uint(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.velocity_n", motion.ch);
  motion.velocity_n = nf_sysdb_get_uint(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.area", motion.ch);
  snprintf(motion.area, sizeof(motion.area), nf_sysdb_get_str_nocopy(buf));

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.time_start", motion.ch);
  motion.time_start = nf_sysdb_get_uint(buf);
  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.time_end", motion.ch);
  motion.time_end = nf_sysdb_get_uint(buf);

  memcpy( packet.data, &motion, sizeof(WEBBASE_CAM_MOTION_DVR) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_MOTION_DVR, sizeof(WEBBASE_CAM_MOTION_DVR)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;

}

int webbase_packet_set_motion_act(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_MOTION_ACT   motion_act;
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  int i;
  char buf[128];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_MOTION_ACT);

  memset( &motion_act, 0, sizeof(WEBBASE_CAM_MOTION_ACT) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &motion_act, packet.data, sizeof(WEBBASE_CAM_MOTION_ACT) );

  for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.act", i);
    nf_sysdb_set_bool(buf, motion_act.act[i]);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.detect", i);
    nf_sysdb_set_uint(buf, motion_act.detect[i]);
  }
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_MOTION_ACT, sizeof(WEBBASE_CAM_MOTION_ACT)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_motion_act(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_MOTION_DVR_ACT    motion_act;
  WEBBASE_PACKET	    packet;
  guint packet_len;
  guint write_len;
  int i;

  char buf[128];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_MOTION_DVR_ACT);
  memset(&motion_act, 0x00, sizeof(WEBBASE_CAM_MOTION_DVR_ACT));

  memcpy( &packet, buff_rcv, sizeof(WEBBASE_HEADER) + sizeof(unsigned char) );

  for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.act", i);
    motion_act.act[i] = nf_sysdb_get_bool(buf);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.detect", i);
    motion_act.detect[i] = nf_sysdb_get_uint(buf);
  }

  memcpy( packet.data, &motion_act, sizeof(WEBBASE_CAM_MOTION_DVR_ACT) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_MOTION_ACT, sizeof(WEBBASE_CAM_MOTION_DVR_ACT)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;

}

int webbase_packet_set_motion(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_MOTION	motion;
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  int i;
  char buf[128];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_MOTION);

  memset( &motion, 0, sizeof(WEBBASE_CAM_MOTION) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &motion, packet.data, sizeof(WEBBASE_CAM_MOTION) );

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.act", motion.ch);
  nf_sysdb_set_bool(buf, motion.act);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.detect", motion.ch);
  nf_sysdb_set_uint(buf, motion.detect);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.sense_d", motion.ch);
  nf_sysdb_set_uint(buf, motion.sense_d);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.sense_n", motion.ch);
  nf_sysdb_set_uint(buf, motion.sense_n);
#if WEB_MODEL_TYPE != UTM2G
  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.mini_d", motion.ch);
  nf_sysdb_set_uint(buf, motion.mini_d);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.mini_n", motion.ch);
  nf_sysdb_set_uint(buf, motion.mini_n);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.interval", motion.ch);
  nf_sysdb_set_uint(buf, motion.interval);
#endif
#if DVR_TYPE == DVR_TYPE_NVR
  // rectangle layer
  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.rect.RCNT", motion.ch);
  nf_sysdb_set_uint(buf, motion.rectCnt);

  for( i=0 ; i < MAX_MOTION_LAYER_RECT ; i++ ) {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.rect.R%d.row1", motion.ch, i);
    nf_sysdb_set_uint(buf, motion.rect[i].y1);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.rect.R%d.col1", motion.ch, i);
    nf_sysdb_set_uint(buf, motion.rect[i].x1);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.rect.R%d.row2", motion.ch, i);
    nf_sysdb_set_uint(buf, motion.rect[i].y2);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.rect.R%d.col2", motion.ch, i);
    nf_sysdb_set_uint(buf, motion.rect[i].x2);

  }
#endif // DVR_TYPE

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.area", motion.ch);
  nf_sysdb_set_str(buf, motion.area);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.time_start", motion.ch);
  nf_sysdb_set_uint(buf, motion.time_start);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.time_end", motion.ch);
  nf_sysdb_set_uint(buf, motion.time_end);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_MOTION, sizeof(WEBBASE_CAM_MOTION)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_motion(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_MOTION	    motion;
  WEBBASE_PACKET	    packet;
  guint packet_len;
  guint write_len;
  int i;

  char buf[128];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_MOTION);
  memset(&motion, 0x00, sizeof(WEBBASE_CAM_MOTION));

  memcpy( &packet, buff_rcv, sizeof(WEBBASE_HEADER) + sizeof(unsigned char) );
  memcpy( &motion.ch, packet.data, sizeof(unsigned char) );

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.act", motion.ch);
  motion.act = nf_sysdb_get_bool(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.detect", motion.ch);
  motion.detect = nf_sysdb_get_uint(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.sense_d", motion.ch);
  motion.sense_d = nf_sysdb_get_uint(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.sense_n", motion.ch);
  motion.sense_n = nf_sysdb_get_uint(buf);
#if WEB_MODEL_TYPE != UTM2G
  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.mini_d", motion.ch);
  motion.mini_d = nf_sysdb_get_uint(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.mini_n", motion.ch);
  motion.mini_n = nf_sysdb_get_uint(buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.interval", motion.ch);
  motion.interval = nf_sysdb_get_uint(buf);
#endif
#if DVR_TYPE == DVR_TYPE_NVR
  // rectangluar layer
  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.rect.RCNT", motion.ch);
  motion.rectCnt = nf_sysdb_get_uint(buf);

  for( i=0 ; i < MAX_MOTION_LAYER_RECT ; i++ ) {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.rect.R%d.row1", motion.ch, i);
    motion.rect[i].y1 = nf_sysdb_get_uint(buf);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.rect.R%d.col1", motion.ch, i);
    motion.rect[i].x1 = nf_sysdb_get_uint(buf);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.rect.R%d.row2", motion.ch, i);
    motion.rect[i].y2 = nf_sysdb_get_uint(buf);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "alarm.motion.M%d.rect.R%d.col2", motion.ch, i);
    motion.rect[i].x2 = nf_sysdb_get_uint(buf);

#ifdef __DEBUG_WEB_CAM
    g_message("rect[%d] x1=%d", i, motion.rect[i].x1);
    g_message("rect[%d] y1=%d", i, motion.rect[i].y1);
    g_message("rect[%d] x2=%d", i, motion.rect[i].x2);
    g_message("rect[%d] y2=%d", i, motion.rect[i].y2);
#endif
  }
#endif // DVR_TYPE

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.area", motion.ch);
  snprintf(motion.area, sizeof(motion.area), nf_sysdb_get_str_nocopy(buf));

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.time_start", motion.ch);
  motion.time_start = nf_sysdb_get_uint(buf);
  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "alarm.motion.M%d.time_end", motion.ch);
  motion.time_end = nf_sysdb_get_uint(buf);

  memcpy( packet.data, &motion, sizeof(WEBBASE_CAM_MOTION) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_MOTION, sizeof(WEBBASE_CAM_MOTION)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;

}

int webbase_packet_get_ptz(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAMPTZ		camptz;
  WEBBASE_PACKET	   packet;
  //	NF_PTZ_PROTOCOL_INFO ptzinfo[40];
  guint packet_len;
  guint write_len;
  gchar buf[256];
  int ch, protocolCnt;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAMPTZ);
  memset(&camptz, 0x00, sizeof(WEBBASE_CAMPTZ));

  //camptz.prtlstcnt = nf_ptz_protocol_get_cnt();
  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "sys.info.ptz.PCNT");
  camptz.prtlstcnt = protocolCnt = nf_sysdb_get_uint(buf);
  g_message("[webra] camptz.prtlstcnt %d ", protocolCnt);
  g_return_val_if_fail( camptz.prtlstcnt > 0, WEBBASE_ERR_RET_INTERNAL);

  for (ch = 0; ch < camptz.prtlstcnt; ch++)
  {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "sys.info.ptz.P%d.name", ch);
    snprintf(camptz.prtlst[ch],sizeof(camptz.prtlst[ch]), "%s",  nf_sysdb_get_str_nocopy(buf));
  }

  for(ch=0;ch<WEB_NUM_VIDEO_CH;ch++)
  {
#if DVR_TYPE == DVR_TYPE_NVR
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.ptz.P%d.rs485", ch);
    camptz.ptz[ch].rs485 = nf_sysdb_get_bool(buf);
#endif
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.ptz.P%d.addr", ch);
    camptz.ptz[ch].address = nf_sysdb_get_uint(buf);
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.ptz.P%d.protocol", ch);
    snprintf(camptz.ptz[ch].protocol, sizeof (camptz.ptz[ch].protocol), "%s", camptz.prtlst[nf_sysdb_get_uint(buf)]);
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.ptz.P%d.baud", ch);
    camptz.ptz[ch].baudrate = nf_sysdb_get_uint(buf);
  }

  memcpy( packet.data, &camptz, sizeof(WEBBASE_CAMPTZ) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_PTZ, sizeof(WEBBASE_CAMPTZ)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_ptz(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAMPTZ		camptz;
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  gchar buf[256];
  int ch;
  int i;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAMPTZ);
  memset(&camptz, 0x00, sizeof(WEBBASE_CAMPTZ));

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &camptz, packet.data, sizeof(WEBBASE_CAMPTZ) );

  //camptz.prtlstcnt = nf_ptz_protocol_get_cnt();
  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "sys.info.ptz.PCNT");
  camptz.prtlstcnt = nf_sysdb_get_uint(buf);
  g_return_val_if_fail( camptz.prtlstcnt > 0, WEBBASE_ERR_RET_INTERNAL);
  g_message("[webra] camptz.prtlstcnt %d ", camptz.prtlstcnt);

  for (ch = 0; ch < camptz.prtlstcnt; ch++)
  {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "sys.info.ptz.P%d.name", ch);
    snprintf(camptz.prtlst[ch],sizeof(camptz.prtlst[ch]), "%s",  nf_sysdb_get_str_nocopy(buf));
  }

  for(ch=0;ch<WEB_NUM_VIDEO_CH;ch++)
  {
#if DVR_TYPE == DVR_TYPE_NVR
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.ptz.P%d.rs485", ch);
    nf_sysdb_set_bool(buf, camptz.ptz[ch].rs485);
#endif
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.ptz.P%d.addr", ch);
    nf_sysdb_set_uint(buf, camptz.ptz[ch].address);
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.ptz.P%d.protocol", ch);
    for (i = 0; i < camptz.prtlstcnt; i++)
    {
      if (!strncmp(camptz.prtlst[i], camptz.ptz[ch].protocol, sizeof(camptz.prtlst[i])))
      {
        nf_sysdb_set_uint(buf, i);
        break;
      }
    }
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.ptz.P%d.baud", ch);
    nf_sysdb_set_uint(buf, camptz.ptz[ch].baudrate);
  }

  memcpy( packet.data, &camptz, sizeof(WEBBASE_CAMPTZ) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_PTZ, sizeof(WEBBASE_CAMPTZ)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_audio(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  guchar	audiostatus[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  gchar buf[256];
  int ch;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(audiostatus);
  memset(audiostatus, 0x00, sizeof(audiostatus));

  for(ch=0;ch<WEB_NUM_VIDEO_CH;ch++)
  {
    snprintf(buf, sizeof(buf), "cam.C%d.audio_ch", ch);
    audiostatus[ch] = nf_sysdb_get_uint(buf);
  }

  memcpy( packet.data, &audiostatus, sizeof(audiostatus) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_AUDIO, sizeof(audiostatus)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_audio(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  guchar					audiostatus[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET	   		 packet;
  int write_len;
  int ch;
  guint packet_len;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(audiostatus);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &audiostatus, packet.data, sizeof(audiostatus) );

  for(ch=0;ch<WEB_NUM_VIDEO_CH;ch++)
  {
    char buf[128];

    snprintf(buf, sizeof(buf), "cam.C%d.audio_ch", ch);
    nf_sysdb_set_uint(buf, audiostatus[ch]);

  }

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_AUDIO, sizeof(audiostatus)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;

}


/*--------------------------------------------------------
 *  CAMERA PROFILE
 *--------------------------------------------------------*/

/*
   gchar* size_info[SIZE_INFO_MAX] = {
   "352x240",              //B
   "704x240",              //C
   "704x480",              //D
   "704x480P",             //E
   "352x288",              //F
   "704x288",              //G
   "704x576",              //H
   "704x576P",             //I
   "640x480",              //J
   "720x480",              //K
   "720x576",              //L
   "800x600",              //M
   "1024x768",             //N
   "1280x1024",    //O
   "1600x1200",    //P
   "1280x720",             //Q
   "1920x1080",    //R
   "640x352",              //S
   "UNKNOWN"};             //UNKNOWN
   NF_RESOLUTION_E resol;
   case 'a':	ret = NF_RES_960H_NTSC_4CIFP;	break;
   case 'b':	ret = NF_RES_960H_PAL_4CIFP;	break;

   gchar* fps_info[FPS_INFO_MAX] = {
   "30",   //A
   "25",   //A
   "15",   //B
   "12",   //B
   "7",    //C
   "6",    //C
   "4",    //D
   "3",    //D
   "2",    //E
   "1",    //F
   "0"};   //G

   gchar* quality_info[5] = {
   "SUPER",                        //A
   "HIGHEST",                  //B
   "HIGH",                             //C
   "STANDARD",                 //D
   "LOW"};                             //E

*/

void resol_bitmask_to_char(const guint64 bits, const gboolean ispal, gchar str[])
{
  gchar *resChar = str;

#if DVR_TYPE == DVR_TYPE_NVR

#ifdef NF_IPCAM_RES_3840x2160
  if( bits & NF_IPCAM_RES_3840x2160 ) {
    *resChar++ = 'r';
  }
#endif
#ifdef NF_IPCAM_RES_2592x1520
  if( bits & NF_IPCAM_RES_2592x1520) {
    *resChar++ = 's';
  }
#endif
#ifdef NF_IPCAM_RES_3200x2400
  if( bits & NF_IPCAM_RES_3200x2400 ) {
    *resChar++ = 'q';
  }
#endif
#ifdef NF_IPCAM_RES_3072x2048
  if( bits & NF_IPCAM_RES_3072x2048 ) {
    *resChar++ = 'p';
  }
#endif
#ifdef NF_IPCAM_RES_2880x2160
  if( bits & NF_IPCAM_RES_2880x2160 ) {
    *resChar++ = 'o';
  }
#endif
#ifdef NF_IPCAM_RES_3200x1800
  if( bits & NF_IPCAM_RES_3200x1800 ) {
    *resChar++ = 'n';
  }
#endif
#ifdef NF_IPCAM_RES_2880x1800
  if( bits & NF_IPCAM_RES_2880x1800 ) {
    *resChar++ = 'm';
  }
#endif
#ifdef NF_IPCAM_RES_2992x1680
  if( bits & NF_IPCAM_RES_2992x1680 ) {
    *resChar++ = 'l';
  }
#endif
#ifdef NF_IPCAM_RES_2592x1944
  if( bits & NF_IPCAM_RES_2592x1944 ) {
    *resChar++ = 'k';
  }
#endif
#ifdef NF_IPCAM_RES_2592x1920
  if( bits & NF_IPCAM_RES_2592x1920 ) {
    *resChar++ = 'j';
  }
#endif
#ifdef NF_IPCAM_RES_2560x1920
  if( bits & NF_IPCAM_RES_2560x1920 ) {
    *resChar++ = 'i';
  }
#endif
#ifdef NF_IPCAM_RES_2560x1600
  if( bits & NF_IPCAM_RES_2560x1600 ) {
    *resChar++ = 'h';
  }
#endif
#ifdef NF_IPCAM_RES_2688x1520
  if( bits & NF_IPCAM_RES_2688x1520 ) {
    *resChar++ = 'g';
  }
#endif
#ifdef NF_IPCAM_RES_2560x1440
  if( bits & NF_IPCAM_RES_2560x1440 ) {
    *resChar++ = 'f';
  }
#endif
#ifdef NF_IPCAM_RES_2048x1536
  if( bits & NF_IPCAM_RES_2048x1536 ) {
    *resChar++ = 'e';
  }
#endif
#ifdef NF_IPCAM_RES_2304x1296
  if( bits & NF_IPCAM_RES_2304x1296 ) {
    *resChar++ = 'd';
  }
#endif
#ifdef NF_IPCAM_RES_3000x3000
  if( bits & NF_IPCAM_RES_3000x3000) {
    *resChar++ = '1';
  }
#endif
#ifdef NF_IPCAM_RES_2048x2048
  if( bits & NF_IPCAM_RES_2048x2048) {
    *resChar++ = '2';
  }
#endif
#ifdef NF_IPCAM_RES_1280x1280
  if( bits & NF_IPCAM_RES_1280x1280) {
    *resChar++ = '3';
  }
#endif
#ifdef NF_IPCAM_RES_640x640
  if( bits & NF_IPCAM_RES_640x640) {
    *resChar++ = '4';
  }
#endif
#ifdef NF_IPCAM_RES_320x320
  if( bits & NF_IPCAM_RES_320x320) {
    *resChar++ = '5';
  }
#endif
  if( bits & NF_IPCAM_RES_1920x1080I ) {
    *resChar++ = 'W';
  }
  if( bits & NF_IPCAM_RES_1920x1080  ) {
    *resChar++ = 'R';
  }
#ifdef NF_IPCAM_RES_1600x1200
  if( bits & NF_IPCAM_RES_1600x1200 ) {
    *resChar++ = 'P';
  }
#endif
  if( bits & NF_IPCAM_RES_1440x900   ) {
    *resChar++ = 'Z';
  }
  if( bits & NF_IPCAM_RES_1280x1024  ) {
    *resChar++ = 'O';
  }
  if( bits & NF_IPCAM_RES_1280x720I  ) {
    *resChar++ = 'V';
  }
  if( bits & NF_IPCAM_RES_1280x720   ) {
    *resChar++ = 'Q';
  }
  if( bits & NF_IPCAM_RES_1024x768   ) {
    *resChar++ = 'N';
  }
#ifdef NF_IPCAM_RES_800x600
  if( bits & NF_IPCAM_RES_800x600 ) {
    *resChar++ = 'M';
  }
#endif
  if( bits & NF_IPCAM_RES_800x450    ) {
    *resChar++ = 'Y';
  }
  if( bits & NF_IPCAM_RES_720x576    ) {
    *resChar++ = 'L';
  }
  if( bits & NF_IPCAM_RES_720x480    ) {
    *resChar++ = 'K';
  }
  if( bits & NF_IPCAM_RES_640x480    ) {
    *resChar++ = 'J';
  }
  if( bits & NF_IPCAM_RES_640x400    ) {
    *resChar++ = 'X';
  }
  if( bits & NF_IPCAM_RES_640x360I   ) {
    *resChar++ = 'U';
  }
  if( bits & NF_IPCAM_RES_640x360    ) {
    *resChar++ = 'T';
  }
  if( bits & NF_IPCAM_RES_640x352    ) {
    *resChar++ = 'S';
  }
  if( bits & NF_IPCAM_RES_704x480   ) {
    *resChar++ = 'E';
  }
  if( bits & NF_IPCAM_RES_352x240  ) {
    *resChar++ = 'B';
  }
  if( bits & NF_IPCAM_RES_704x576   ) {
    *resChar++ = 'I';
  }
  if( bits & NF_IPCAM_RES_352x288  ) {
    *resChar++ = 'F';
  }
  if( bits & NF_IPCAM_RES_320x240    ) {
    //*resChar++ = '';
  }
  if( bits & NF_IPCAM_RES_320x180    ) {
    *resChar++ = 'c';
  }

  *resChar = '\0';
#elif DVR_TYPE == DVR_TYPE_DVR4G
  if(bits & NF_CAM_RES_1920x1080) {
    *resChar++ = 'R';
  }
  if(bits & NF_CAM_RES_1920x1080_WIDE) {
    //*resChar++ = 'R';
  }
  if(bits & NF_CAM_RES_1600x1200) {
    *resChar++ = 'P';
  }
  if(bits & NF_CAM_RES_1440x900) {
    //*resChar++ = 'Z';
  }
  if(bits & NF_CAM_RES_1280x1024) {
    *resChar++ = 'O';
  }
  if(bits & NF_CAM_RES_1280x720) {
    *resChar++ = 'Q';
  }
  if(bits & NF_CAM_RES_1280x720_WIDE) {
    *resChar++ = 'Q';
  }
  if(bits & NF_CAM_RES_1024x768) {
    *resChar++ = 'N';
  }
  if(bits & NF_CAM_RES_960x576) {
    *resChar++ = 'b';
  }
  if(bits & NF_CAM_RES_960x480) {
    *resChar++ = 'a';
  }
  if(bits & NF_CAM_RES_800x600) {
    *resChar++ = 'M';
  }
  if(bits & NF_CAM_RES_800x450) {
    //*resChar++ = 'Y';
  }
  if(bits & NF_CAM_RES_720x576) {
    *resChar++ = 'L';
  }
  if(bits & NF_CAM_RES_720x480) {
    *resChar++ = 'K';
  }
  if(bits & NF_CAM_RES_704x576) {
    *resChar++ = 'H';
  }
  if(bits & NF_CAM_RES_704x480) {
    *resChar++ = 'D';
  }
  if(bits & NF_CAM_RES_704x288) {
    *resChar++ = 'G';
  }
  if(bits & NF_CAM_RES_704x240) {
    *resChar++ = 'C';
  }
  if(bits & NF_CAM_RES_640x480) {
    *resChar++ = 'J';
  }
  if(bits & NF_CAM_RES_640x400) {
    //*resChar++ = 'X';
  }
  if(bits & NF_CAM_RES_640x360) {
    *resChar++ = 'T';
  }
  if(bits & NF_CAM_RES_640x360I) {
    //*resChar++ = 'U';
  }
  if(bits & NF_CAM_RES_640x352) {
    *resChar++ = 'S';
  }
  if(bits & NF_CAM_RES_352x288) {
    *resChar++ = 'F';
  }
  if(bits & NF_CAM_RES_352x240) {
    *resChar++ = 'B';
  }
  if(bits & NF_CAM_RES_320x240) {
    //*resChar++ = '';
  }
  if(bits & NF_CAM_RES_320x180) {
    *resChar++ = 'c';
  }

  *resChar++ = '\0';
#else
  //TODO code here for non-NVR
#endif
}

void fps_bitmask_to_char(const guint bits, const gboolean ispal, gchar str[])
{
  uint i;
  uint pos = 0;
  gchar *fpsChar = str;

#if DVR_TYPE == DVR_TYPE_NVR
  if( bits & NF_IPCAM_FPS_300 ) {
    *fpsChar++ = 'A';
  }

  if( bits & NF_IPCAM_FPS_250 ) {
    *fpsChar++ = 'A';
  }

  if( bits & NF_IPCAM_FPS_150 ) {
    *fpsChar++ = 'B';
  }

  if( bits & NF_IPCAM_FPS_120 ) {
    *fpsChar++ = 'B';
  }

  if( bits & NF_IPCAM_FPS_100 ) {
    *fpsChar++ = 'B';
  }

  if( bits & NF_IPCAM_FPS_70 ) {
    *fpsChar++ = 'C';
  }

  if( bits & NF_IPCAM_FPS_60 ) {
    *fpsChar++ = 'C';
  }

  if( bits & NF_IPCAM_FPS_40 ) {
    *fpsChar++ = 'D';
  }

  if( bits & NF_IPCAM_FPS_30 ) {
    *fpsChar++ = 'D';
  }

  if( bits & NF_IPCAM_FPS_20 ) {
    *fpsChar++ = 'E';
  }

  if( bits & NF_IPCAM_FPS_10 ) {
    *fpsChar++ = 'F';
  }

  *fpsChar = '\0';
#else
  //TODO code here for non-NVR
#endif
}

  static int
isLimitedPtz(char *name) {
  if ( strcmp(name, "NPT-2003") == 0 )
    return 1;
  if ( strcmp(name, "NPTi-2003") == 0)
    return 1;
  if ( strcmp(name, "LTV-ISDNI20-M2") == 0 )
    return 1;
  if ( strcmp(name, "LTV-ISDNO20-M2") == 0)
    return 1;

  return 0;
}

int webbase_packet_get_camprofile(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_PROFILE     profile[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET	    packet;

#if DVR_TYPE == DVR_TYPE_NVR
  NFIPCamModelInfo        model;
  NFIPCamConfInfo         conf;
#endif

  guint capa;
  guint cur;
  guint camtype;

  guint packet_len;
  guint write_len;
  gchar buf[256];
  int ch, idx_of_resol;
  gboolean ispal;

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(profile);
  memset(&profile, 0x00, sizeof(profile));

  ispal = DISPLAY_IS_PAL;

  for(ch=0;ch<WEB_NUM_VIDEO_CH;ch++) {
#if DVR_TYPE == DVR_TYPE_NVR
    int ret;
    ret = nf_ipcam_get_model_info(ch, &model, NULL);

    if( ret == 1 ) {
      // camera connected
      profile[ch].connected = 1;
      nf_ipcam_get_config_info(ch, &conf, NULL);

      profile[ch].audio_in = conf.audio_in;
      profile[ch].audio_out = conf.audio_out;
      profile[ch].alarm_in = conf.alarm_in;
      profile[ch].alarm_out = conf.alarm_out;

      nf_ipcam_get_resol(ch, 0, &capa, &cur, 0);

    } else {
      profile[ch].connected = 0;

      cur = NF_IPCAM_RES_1920x1080;

      // This is Default
      if (ispal) {
        capa = (NF_IPCAM_RES_1920x1080 | NF_IPCAM_RES_1280x720 | NF_IPCAM_RES_640x352 );
      } else {
        capa = (NF_IPCAM_RES_1920x1080 | NF_IPCAM_RES_1280x720 | NF_IPCAM_RES_640x352 );
      }

    }
    resol_bitmask_to_char(capa, ispal, &profile[ch].resol.capa);
    resol_bitmask_to_char(cur, ispal, &profile[ch].resol.cur);

    ///////////////////////
    // FPS
    // 1st stream fps
    if ( nf_ipcam_get_fps(ch, 0, &capa, &cur, 0) > 0 ) {
    } else {
    }

    if( cur == 0 ) {
      if (ispal) {
        cur = NF_IPCAM_FPS_250;
      } else {
        cur = NF_IPCAM_FPS_300;
      }
    }
    fps_bitmask_to_char(capa, ispal, &profile[ch].fps.capa);
    fps_bitmask_to_char(cur, ispal, &profile[ch].fps.cur);

    // 2nd stream fps
    if( nf_ipcam_get_fps(ch, 1, &capa, &cur, 0) > 0 ) {
    } else {
    }
    if( cur == 0 ) {
      if (ispal) {
        cur = NF_IPCAM_FPS_250;
      } else {
        cur = NF_IPCAM_FPS_300;
      }
    }
    fps_bitmask_to_char(capa, ispal, &profile[ch].fps2.capa);
    fps_bitmask_to_char(cur, ispal, &profile[ch].fps2.cur);
    // FPS
    ///////////////////////


#elif DVR_TYPE == DVR_TYPE_HDY
    // hybrid model
    if( HDI_CAMTYPE_MASK & ( 1 << ch ) ) {
      // HD
      gint32 std = nf_live_get_video_standard(ch);

      if( std > 0 ) {
        profile[ch].connected = 1;

        switch( std ) {
          case HDI_VIDEO_IN_TYPE_1920x1080p30: // 1080p, 30fps
          case HDI_VIDEO_IN_TYPE_1920x1080p25:
            strcpy (profile[ch].resol.capa, "RT");
            break;
          case HDI_VIDEO_IN_TYPE_1280x720p30:
          case HDI_VIDEO_IN_TYPE_1280x720p60:
          case HDI_VIDEO_IN_TYPE_1280x720p25:
          case HDI_VIDEO_IN_TYPE_1280x720p50:
            strcpy (profile[ch].resol.capa, "QT");
            break;
          default:
            break;
        }
#if defined(_HDS_0806) || defined(_HDS_1609)
        strcpy (profile[ch].fps.capa, "ABCDEFG");
#else
        strcpy (profile[ch].fps.capa, "ABCDEF");
#endif
      } else {
        profile[ch].connected = 0;

        strcpy (profile[ch].resol.capa, "RQT");
#if defined(_HDS_0806) || defined(_HDS_1609)
        strcpy (profile[ch].fps.capa, "ABCDEFG");
#else
        strcpy (profile[ch].fps.capa, "ABCDEF");
#endif
      }
      profile[ch].vidtype = 1;

    } else {
      // SD
      profile[ch].connected = 1;

      profile[ch].vidtype = 2;
      if( DISPLAY_IS_PAL ) {
        sprintf(profile[ch].resol.capa, "HGF");
      } else {
        sprintf(profile[ch].resol.capa, "DCB");
      }
      sprintf(profile[ch].fps.capa, "ABCDEF");
    }

#elif DVR_TYPE == DVR_TYPE_HDI
    gint32 std = nf_live_get_video_standard(ch);

    if( std > 0 ) {
      profile[ch].connected = 1;
      profile[ch].vidtype = 1;
      snprintf(buf, sizeof(buf), "cam.C%d.type", ch);
      camtype = nf_sysdb_get_uint(buf);

      switch( std ) {
        case HDI_VIDEO_IN_TYPE_1920x1080p30: // 1080p, 30fps
        case HDI_VIDEO_IN_TYPE_1920x1080p25:
          strcpy (profile[ch].resol.capa, "RT");
          break;
        case HDI_VIDEO_IN_TYPE_1280x720p30:
        case HDI_VIDEO_IN_TYPE_1280x720p60:
        case HDI_VIDEO_IN_TYPE_1280x720p25:
        case HDI_VIDEO_IN_TYPE_1280x720p50:
          strcpy (profile[ch].resol.capa, "QT");
          break;
        default:
          break;
      }
      strcpy (profile[ch].fps.capa, "ABCDEF");
    } else {
      profile[ch].connected = 0;

      strcpy (profile[ch].resol.capa, "RQT");
      strcpy (profile[ch].fps.capa, "ABCDEF");
    }
#elif DVR_TYPE == DVR_TYPE_DVR
    profile[ch].connected = 1;
    profile[ch].vidtype = 2;

    if( DISPLAY_IS_PAL ) {
      sprintf(profile[ch].resol.capa, "bHGF");
    } else {
      sprintf(profile[ch].resol.capa, "aDCB");
    }
    sprintf(profile[ch].fps.capa, "ABCDEF");
#elif DVR_TYPE == DVR_TYPE_DVR4G
    profile[ch].connected = 1;
    profile[ch].vidtype = 2;

    guint tmp_resol_capa, tmp_resol_cur, resol_capa;
    CAP_RES_E max_cap_resol = CAP_RES_MAX;

    nf_live_get_resol(ch, 0, &tmp_resol_capa, &tmp_resol_cur, 0);

    sprintf(profile[ch].fps.capa, "ABCDEF");

    resol_bitmask_to_char(tmp_resol_capa, DISPLAY_IS_PAL, &profile[ch].resol.capa);

#else

#endif
  }

  memcpy( packet.data, &profile, sizeof(profile) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAMPROFILE, sizeof(profile)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_cam_motion_profile(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_MOTION_PROFILE  motion_profile[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET	        packet;

#if DVR_TYPE == DVR_TYPE_NVR
  NFIPCamModelInfo        model;
  NFIPCamMotionProfile    motion_info;
  NFIPCamSetupMotionArea  motion_area_info;
#endif

  guint packet_len;
  guint write_len;
  gchar buf[256];
  int ch;
  int ret;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(motion_profile);
  memset(&motion_profile, 0x00, sizeof(motion_profile));

  for(ch=0;ch<WEB_NUM_VIDEO_CH;ch++)
  {
#if DVR_TYPE == DVR_TYPE_NVR
    ret = nf_ipcam_get_model_info(ch, &model, NULL);

    if( ret == 1 ) {
      nf_ipcam_get_motion_profile(ch, &motion_info, NULL);

      motion_profile[ch].connected = 1;
      motion_profile[ch].sensitivity_min = motion_info.sensitivity_min;
      motion_profile[ch].sensitivity_max = motion_info.sensitivity_max;
      motion_profile[ch].block_width = motion_info.block_width;
      motion_profile[ch].block_height = motion_info.block_height;
      motion_profile[ch].min_block = motion_info.min_block;
      motion_profile[ch].num_blocks = motion_info.num_blocks;
      motion_profile[ch].area_method = motion_info.area_method;
      motion_profile[ch].rect_num = motion_info.rect_num;
      motion_profile[ch].is_itx_cam = motion_info.is_itx_cam;

    } else {
      motion_profile[ch].connected = 0;
      motion_profile[ch].sensitivity_min = 0;
      motion_profile[ch].sensitivity_max = 0;
      motion_profile[ch].block_width = 0;
      motion_profile[ch].block_height = 0;
      motion_profile[ch].min_block = 0;
      motion_profile[ch].num_blocks = 0;
      motion_profile[ch].area_method = MAM_NONE;
      motion_profile[ch].rect_num = 0;
      motion_profile[ch].is_itx_cam = 0;
    }
#elif !(defined(_HDM_1648D) || defined(_HDM_0824D))
    {
      MOTION_DATA_PROFILE mot_profile;

      nf_live_get_motion_profile(ch, &mot_profile, NULL);

      motion_profile[ch].connected = 1;
      motion_profile[ch].sensitivity_min = mot_profile.sensitivity_min;
      motion_profile[ch].sensitivity_max = mot_profile.sensitivity_max;
      motion_profile[ch].block_width = mot_profile.block_width;
      motion_profile[ch].block_height = mot_profile.block_height;
      motion_profile[ch].min_block = mot_profile.min_block;
      motion_profile[ch].num_blocks = mot_profile.num_blocks;
      motion_profile[ch].area_method = mot_profile.area_method;
      motion_profile[ch].rect_num = mot_profile.rect_num;
      motion_profile[ch].is_itx_cam = mot_profile.is_itx_cam;
    }
#else
    motion_profile[ch].area_method = -1;

#endif
  }

  memcpy( packet.data, &motion_profile, sizeof(motion_profile) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAM_MOTION_PROFILE, sizeof(motion_profile)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_cameratype(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAMTYPE         cam_type[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET          packet;
  int write_len;
  int i;
  guint packet_len;

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(cam_type);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &cam_type, packet.data, sizeof(cam_type) );

  for(i=0;i<WEB_NUM_VIDEO_CH;i++)
  {
    char buf[128];

    snprintf(buf, sizeof(buf), "cam.C%d.type", i);
    nf_sysdb_set_uint(buf, cam_type[i].type);

#ifdef __DEBUG_WEB_CAM
    g_message("%s cam_type.type[%d][%d]", __FUNCTION__, i, cam_type[i].type);
#endif
  }

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAMTYPE, sizeof(cam_type)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_cameratype(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAMTYPE         cam_type[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET          packet;
  int ch;
  int write_len;
  gchar buf[128];
  guint packet_len;
  gboolean sig_type;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(cam_type);
  memset( &cam_type, 0x00, sizeof(cam_type) );

  for(ch=0;ch<WEB_NUM_VIDEO_CH;ch++)
  {
#if defined(HDI_CAMTYPE_MASK)
    if( HDI_CAMTYPE_MASK & ( 1 << ch ) ) {
      // HD
      gint32 std = nf_live_get_video_standard(ch);

      cam_type[ch].type = std;
    } else {
      // SD
      if( DISPLAY_IS_PAL ) {
        cam_type[ch].type = 98;
      } else {
        cam_type[ch].type = 99;
      }
    }
#endif

#ifdef __DEBUG_WEB_CAM
    g_message("%s cam_type.type[%d]", __FUNCTION__, cam_type[ch].type);
#endif

  }

  memcpy( packet.data, &cam_type, sizeof(cam_type) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAMTYPE, sizeof(cam_type)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

#if DVR_TYPE == DVR_TYPE_NVR
///////////////////////////////////////////////////////////////////////////////////////////////
// for Advanced image setup.
///////////////////////////////////////////////////////////////////////////////////////////////
gint GetCamAdvancedDb(char *_dbName, int _ch, guint _ipcamValue)
{
  gint ret = 0;
  char buf[128];

  snprintf(buf, sizeof(buf), _dbName, _ch);
  ret = (gint)nf_sysdb_get_uint(buf);

  if (ret != _ipcamValue && _ipcamValue != -1)
  {
    ret = (gint)_ipcamValue;
  }
  return  ret;
}

gboolean SetCamAdvancedDb(char *_dbName, int _ch, gint _data)
{
  char buf[128];

  snprintf(buf, sizeof(buf), _dbName, _ch);

  return nf_sysdb_set_uint(buf, (guint)_data);
}

static void home_btn_cb(NFIPCamProgress* progress, gpointer user_data)
{
  static gint rate = 0;

  if(progress) {

    switch(progress->status) {
      case NF_IPCAM_STATUS_BEGIN:
        {
          rate = 0;
          //evt_send_to_viewer(INFY_IPCAM_CALIBRATION_BEGIN, 0, 0, GINT_TO_POINTER(rate));
        }
        break;

      case NF_IPCAM_STATUS_PENDING:
        //evt_send_to_viewer(INFY_IPCAM_CALIBRATION_PENDING, 0, 0, NULL);
        break;

      case NF_IPCAM_STATUS_FAILED_REQ:
        //evt_send_to_viewer(INFY_IPCAM_CALIBRATION_REQ_FAIL, 0, 0, NULL);
        break;

      case NF_IPCAM_STATUS_TIMEOUT:
        //evt_send_to_viewer(INFY_IPCAM_CALIBRATION_TIMEOUT, 0, 0, NULL);
        break;

      case NF_IPCAM_STATUS_END_SUCCESS:
        {
          rate = 100;
          //evt_send_to_viewer(INFY_IPCAM_CALIBRATION_END, 0, 0, GINT_TO_POINTER(rate));
        }
        break;
    }
  }
}
// TODO : set cam for preview option
gboolean SetCamAdvancedPtzApi(WEBBASE_CAM_ADVANCED *_data)
{
  NF_PTZ_CMD	ptz_cmd;

  // btn
  ptz_cmd.ch = _data->ch;

  switch (_data->cam_adv_btn_cmd)
  {
    case WEBBASE_CAM_ADV_BTN_CMD_ZOOM_WIDE:
      //			g_message("zoom wide call.");
      ptz_cmd.cmd = NF_PTZ_CMD_ZOOM_WIDE;
      ptz_cmd.params[0] = _data->step;
      nf_ptz_cmd(&ptz_cmd);
      break;
    case WEBBASE_CAM_ADV_BTN_CMD_ZOOM_TELE:
      //			g_message("zoom tele call.");
      ptz_cmd.cmd = NF_PTZ_CMD_ZOOM_TELE;
      ptz_cmd.params[0] = _data->step;
      nf_ptz_cmd(&ptz_cmd);
      break;
    case WEBBASE_CAM_ADV_BTN_CMD_FOCUS_NEAR:
      //			g_message("focus near call.");
      ptz_cmd.cmd = NF_PTZ_CMD_FOCUS_NEAR;
      ptz_cmd.params[0] = _data->step;
      nf_ptz_cmd(&ptz_cmd);
      break;
    case WEBBASE_CAM_ADV_BTN_CMD_FOCUS_FAR:
      //			g_message("focus far call.");
      ptz_cmd.cmd = NF_PTZ_CMD_FOCUS_FAR;
      ptz_cmd.params[0] = _data->step;
      nf_ptz_cmd(&ptz_cmd);
      break;
    case WEBBASE_CAM_ADV_BTN_CMD_ONEPUSH:
      //			g_message("ptz onepush call.");
      // FIXME : make call back. -> handle popup progress msg on webra.
      nf_ipcam_set_oneshot(_data->ch, NULL, NULL, NULL);
      break;
    case WEBBASE_CAM_ADV_BTN_CMD_HOME:
      //			g_message("ptz home call.");
      // FIXME : make call back. -> handle popup progress msg on webra.
      nf_ipcam_set_lens_default(_data->ch, home_btn_cb, NULL, NULL);
      break;
    case WEBBASE_CAM_ADV_BTN_CMD_STOP:
      //			g_message("zoom stop call.");
      ptz_cmd.cmd = NF_PTZ_CMD_STOP;
      nf_ptz_cmd(&ptz_cmd);
      break;
    default:
      break;
  }

  return 1;
}

#if 0
gboolean SetCamAdvancedApi(WEBBASE_CAM_ADVANCED *_data)
{
  NFIPCamSetupImage info;
  gchar buff[256];

  if ( 0 > _data->ch)   		 	return 0;
  if ( 0 > _data->exposure_mode)  return 0;
  if ( 0 > _data->eshutter_speed) return 0;
  if ( 0 > _data->slow_shutter)   return 0;
  if ( 0 > _data->max_agc)    	return 0;
  if ( 0 > _data->iris_control)   return 0;
  if ( 0 > _data->blc_control)    return 0;
  if ( 0 > _data->day_night_mode) return 0;
  if ( 0 > _data->day_night_mode_sec)    	return 0;
  if ( 0 > _data->wb_mode)    	return 0;
  if ( 0 > _data->mwb_mode)    	return 0;
  if ( 0 > _data->sharpness)    	return 0;

  snprintf(buff, sizeof(buff),"cam.C%d.bright", _data->ch);
  info.brightness = nf_sysdb_get_uint(buff);

  snprintf(buff, sizeof(buff),"cam.C%d.tint", _data->ch);
  info.tint = nf_sysdb_get_uint(buff);

  snprintf(buff, sizeof(buff),"cam.C%d.color", _data->ch);
  info.color = nf_sysdb_get_uint(buff);

  snprintf(buff, sizeof(buff),"cam.C%d.contrast", _data->ch);
  info.contrast = nf_sysdb_get_uint(buff);

  info.ch = _data->ch;
  info.exposure = _data->exposure_mode;
  info.eshutter_speed = _data->eshutter_speed;
  info.slow_shutter = _data->slow_shutter;
  info.max_agc = _data->max_agc;
  info.agc = _data->agc_gain;
  info.iris = _data->iris_control;
  info.blc = _data->blc_control;
  info.day_night = _data->day_night_mode;
  info.det_time = _data->day_night_mode_sec;
  info.white_balance = _data->wb_mode;
  info.mwb = _data->mwb_mode;
  info.sharpness = _data->sharpness;

#ifdef __DEBUG_WEB_CAM
  g_message("in SetCamAdvancedApi  ch : %d", info.ch);
  g_message("in SetCamAdvancedApi sharpness : %d", info.sharpness);
  g_message("in SetCamAdvancedApi rotate : %d", _data->rotate);
  g_message("in SetCamAdvancedApi exposure_mode : %d", info.exposure);
  g_message("in SetCamAdvancedApi agc_gain : %d", info.agc);
  g_message("in SetCamAdvancedApi eshutter_speed : %d", info.eshutter_speed);
  g_message("in SetCamAdvancedApi slow_shutter : %d", info.slow_shutter);
  g_message("in SetCamAdvancedApi max_agc : %d", info.max_agc);
  g_message("in SetCamAdvancedApi iris_control : %d", info.iris);
  g_message("in SetCamAdvancedApi blc_control : %d", info.blc);
  g_message("in SetCamAdvancedApi day_night_mode : %d", info.day_night);
  g_message("in SetCamAdvancedApi day_night_mode_sec : %d", info.det_time);
  g_message("in SetCamAdvancedApi wb_mode : %d", info.white_balance);
  g_message("in SetCamAdvancedApi mwb_mode : %d", info.mwb);
#endif

  nf_ipcam_set_rotation(info.ch, _data->rotate, NULL, NULL, NULL);

  if(nf_ipcam_set_image(info.ch, &info, NULL, NULL, NULL))
    g_message("in SetCamAdvancedApi - nf_ipcam_set_image success");
  else
    g_message("in SetCamAdvancedApi - nf_ipcam_set_image fail");

  return 1;
}
#endif

int webbase_packet_get_advanced(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_ADVANCED    advanced;
  WEBBASE_PACKET          packet;
  NFIPCamImageProfile ipcamProfile;
  int ch = -1, i, tempValue;
  gint packet_len;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_ADVANCED);
  memcpy( &packet, buff_rcv, (size_t)packet_len );
  memcpy( &advanced, packet.data, sizeof(WEBBASE_CAM_ADVANCED) );

  ch = advanced.ch;
  if (!nf_ipcam_get_image_profile(ch, &ipcamProfile))
    return 0;
#ifdef __DEBUG_WEB_CAM
  g_message("requested chennel : %d", advanced.ch);
#endif

  //TODO:
  advanced.flag = CAM_ADVANCED_GET_SUCCESS;
  advanced.sharpness = GetCamAdvancedDb("cam.C%d.sharpness", ch, ipcamProfile.sharpness.value);
  advanced.rotate = GetCamAdvancedDb("cam.C%d.rotate", ch, -1);
  advanced.step = 50;
  for (i = 0; i < ipcamProfile.exposure_cnt; i++)
    if (ipcamProfile.exposure[i].selected == 1)
      tempValue = ipcamProfile.exposure[i].value;
  advanced.exposure_mode = GetCamAdvancedDb("cam.C%d.exposure_mode", ch, tempValue);
  advanced.agc_gain = GetCamAdvancedDb("cam.C%d.agc_gain", ch, ipcamProfile.agc.value);
  advanced.eshutter_speed = GetCamAdvancedDb("cam.C%d.shutter_speed", ch, ipcamProfile.eshutter.value);
  for (i = 0; i < ipcamProfile.slowshutter_cnt; i++)
    if (ipcamProfile.slowshutter[i].selected == 1)
      tempValue = ipcamProfile.slowshutter[i].value;
  advanced.slow_shutter = GetCamAdvancedDb("cam.C%d.slow_shutter", ch, tempValue);
  for (i = 0; i < ipcamProfile.maxagc_cnt; i++)
    if (ipcamProfile.maxagc[i].selected == 1)
      tempValue = ipcamProfile.maxagc[i].value;
  advanced.max_agc = GetCamAdvancedDb("cam.C%d.max_agc", ch, tempValue);
  for (i = 0; i < ipcamProfile.dc_iris_cnt; i++)
    if (ipcamProfile.dc_iris[i].selected == 1)
      tempValue = ipcamProfile.dc_iris[i].value;
  advanced.iris_control = GetCamAdvancedDb("cam.C%d.iris_control", ch, tempValue);
  for (i = 0; i < ipcamProfile.blc_cnt; i++)
    if (ipcamProfile.blc[i].selected == 1)
      tempValue = ipcamProfile.blc[i].value;
  advanced.blc_control = GetCamAdvancedDb("cam.C%d.blc_control", ch, tempValue);
  for (i = 0; i < ipcamProfile.dnn_cnt; i++)
    if (ipcamProfile.dnn[i].selected == 1)
      tempValue = ipcamProfile.dnn[i].value;
  advanced.day_night_mode = GetCamAdvancedDb("cam.C%d.day_night_mode", ch, tempValue);
  for (i = 0; i < ipcamProfile.dnn_toggle_cnt; i++)
    if (ipcamProfile.dnn_toggle[i].selected == 1)
      tempValue = ipcamProfile.dnn_toggle[i].value;
  advanced.day_night_mode_sec = GetCamAdvancedDb("cam.C%d.day_night_duration", ch, tempValue);
  for (i = 0; i < ipcamProfile.wb_cnt; i++)
    if (ipcamProfile.wb[i].selected == 1)
      tempValue = ipcamProfile.wb[i].value;
  advanced.wb_mode = GetCamAdvancedDb("cam.C%d.wb_mode", ch, tempValue);
  for (i = 0; i < ipcamProfile.mwb_cnt; i++)
    if (ipcamProfile.mwb[i].selected == 1)
      tempValue = ipcamProfile.mwb[i].value;
  advanced.mwb_mode = GetCamAdvancedDb("cam.C%d.mwb_mode", ch, tempValue);

  memcpy( packet.data, &advanced, sizeof(WEBBASE_CAM_ADVANCED) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAMADVANCED, sizeof(WEBBASE_CAM_ADVANCED)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_advanced(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_ADVANCED    advanced;
  WEBBASE_PACKET      packet;
  int error = 0;
  gint packet_len;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_ADVANCED);
  memcpy( &packet, buff_rcv, (size_t)packet_len );
  memcpy( &advanced, packet.data, sizeof(WEBBASE_CAM_ADVANCED) );

  //TODO:
  if (advanced.flag == CAM_ADVANCED_SET_ALL)
  {
    // db data save
    if (!SetCamAdvancedDb("cam.C%d.sharpness", advanced.ch, advanced.sharpness)) error = 1;
    nf_ipcam_set_rotation(advanced.ch, advanced.rotate, NULL, NULL, NULL);
    if (!SetCamAdvancedDb("cam.C%d.rotate", advanced.ch, advanced.rotate)) error = 1;
    if (!SetCamAdvancedDb("cam.C%d.exposure_mode", advanced.ch, advanced.exposure_mode)) error = 1;
    if (!SetCamAdvancedDb("cam.C%d.agc_gain", advanced.ch, advanced.agc_gain)) error = 1;
    if (!SetCamAdvancedDb("cam.C%d.eshutter_speed", advanced.ch, advanced.eshutter_speed)) error = 1;
    if (!SetCamAdvancedDb("cam.C%d.slow_shutter", advanced.ch, advanced.slow_shutter)) error = 1;
    if (!SetCamAdvancedDb("cam.C%d.max_agc", advanced.ch, advanced.max_agc)) error = 1;
    if (!SetCamAdvancedDb("cam.C%d.iris_control", advanced.ch, advanced.iris_control)) error = 1;
    if (!SetCamAdvancedDb("cam.C%d.blc_control", advanced.ch, advanced.blc_control)) error = 1;
    if (!SetCamAdvancedDb("cam.C%d.day_night_mode", advanced.ch, advanced.day_night_mode)) error = 1;
    if (!SetCamAdvancedDb("cam.C%d.day_night_mode_sec", advanced.ch, advanced.day_night_mode_sec)) error = 1;
    if (!SetCamAdvancedDb("cam.C%d.wb_mode", advanced.ch, advanced.wb_mode)) error = 1;
    if (!SetCamAdvancedDb("cam.C%d.mwb_mode", advanced.ch, advanced.mwb_mode)) error = 1;

    if (error)
      advanced.flag = CAM_ADVANCED_GET_FAIL;
    else
      advanced.flag = CAM_ADVANCED_GET_SUCCESS;
  }
  else if (advanced.flag == CAM_ADVANCED_SET_PREVIEW)
  {
    // cam api
    if (advanced.cam_adv_btn_cmd != 0)
      SetCamAdvancedPtzApi(&advanced);
#if 0
    else
      SetCamAdvancedApi(&advanced);
#endif
    advanced.flag = CAM_ADVANCED_GET_SUCCESS;
  }
  else
  {
    advanced.flag = CAM_ADVANCED_GET_FAIL; // error.
  }

  memcpy( packet.data, &advanced, sizeof(WEBBASE_CAM_ADVANCED) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAMADVANCED, sizeof(WEBBASE_CAM_ADVANCED)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

int GetIpcamZoomSupp(int ch)
{
  int i;
  int cnt = var_get_ch_count();
  int ret;
  unsigned int val = 0;

  ret = nf_ipcam_get_image_supported_func(ch, &val, NULL);

  if (ret == IPCAM_SETUP_RTN_DONE) {
    if (val & NF_IPCAM_IMAGE_ZOOM) return 1;
  }
  return 0;
}

int GetIpcamFocusSupp(int ch)
{
  int i;
  int cnt = var_get_ch_count();
  int ret;
  unsigned int val = 0;

  ret = nf_ipcam_get_image_supported_func(ch, &val, NULL);

  if (ret == IPCAM_SETUP_RTN_DONE) {
    if (val & NF_IPCAM_IMAGE_FOCUS) return 1;
  }
  return 0;
}

int GetipcamIrisSupp(int ch)
{
  int i;
  int cnt = var_get_ch_count();
  int ret;
  unsigned int val = 0;

  ret = nf_ipcam_get_image_supported_func(ch, &val, NULL);

  if (ret == IPCAM_SETUP_RTN_DONE) {
    if (val & NF_IPCAM_IMAGE_PIRIS) return 1;
  }
  return 0;
}

int GetIpcamOnepushSupp(int ch)
{
  int i;
  int cnt = var_get_ch_count();
  int ret;
  unsigned int val = 0;

  ret = nf_ipcam_get_image_supported_func(ch, &val, NULL);

  if (ret == IPCAM_SETUP_RTN_DONE) {
    if (val & NF_IPCAM_IMAGE_ONEPUSH) return 1;
  }
  return 0;
}

int GetIpcamCalibrationSupp(int ch)
{
  int i;
  int cnt = var_get_ch_count();
  int ret;
  unsigned int val = 0;

  ret = nf_ipcam_get_image_supported_func(ch, &val, NULL);

  if (ret == IPCAM_SETUP_RTN_DONE) {
    #ifdef NF_IPCAM_EXPOSURE_ONVIF_DC_IRIS_CAL
    if (val & NF_IPCAM_EXPOSURE_ONVIF_DC_IRIS_CAL) return 1;
    #endif
  }
  return 0;
}

gboolean CopyIpCamInfoOption(WEBBASE_IPCAM_INFORMATION_OPTION *_dest, NFIPCamOption *_src, int _cnt)
{
  int i;
  for (i = 0; i < _cnt; i++)
  {
    _dest[i].index = _src[i].value;
    memset(_dest[i].caption, 0x00, sizeof(_dest[i].caption));
    snprintf(_dest[i].caption, sizeof(_dest[i].caption), _src[i].caption);
    _dest[i].enable_category = _src[i].enable_category;
    _dest[i].disable_category = _src[i].disable_category;
  }
  return 1;
}

gboolean CopyIpCamInfoValue(WEBBASE_IPCAM_INFORMATION_VALUE *_dest, NFIPCamValue _src)
{
  _dest->max = _src.max;
  _dest->min = _src.min;
  return 1;
}

gboolean GetIpCamInformation(int _ch, WEBBASE_CAM_ADVANCED_IPCAMINFO *_info)
{
  NFIPCamImageProfile ipcamProfile;
#ifdef __DEBUG_WEB_CAM
  int i;
  g_message("%s IN", __FUNCTION__);
#endif
  if (!nf_ipcam_get_image_profile(_ch, &ipcamProfile))
    return 0;

#ifdef __DEBUG_WEB_CAM
  // TODO: print log.
  g_message("================ IN Get Ip Cam Information function ==================");
  g_message("  supported : %d", ipcamProfile.supported);
  g_message("  sharpness min : %d", ipcamProfile.sharpness.min);
  g_message("  sharpness max : %d", ipcamProfile.sharpness.max);
  g_message("======================================================================");

  g_message("  exposure_cnt : %d", ipcamProfile.exposure_cnt);
  for (i = 0; i < ipcamProfile.exposure_cnt; i++)
    g_message("  exposure [%d] : [%d] %s", i, ipcamProfile.exposure[i].value, ipcamProfile.exposure[i].caption);

  g_message("  agc min : %d", ipcamProfile.agc.min);
  g_message("  agc max : %d", ipcamProfile.agc.max);
  g_message("  eshutter min : %d", ipcamProfile.eshutter.min);
  g_message("  eshutter max : %d", ipcamProfile.eshutter.max);

  g_message("  slow_shutter_cnt : %d", ipcamProfile.slowshutter_cnt);
  for (i = 0; i < ipcamProfile.slowshutter_cnt; i++)
    g_message("  slowshutter [%d] : [%d] %s", i, ipcamProfile.slowshutter[i].value, ipcamProfile.slowshutter[i].caption);

  g_message("  max_agc_cnt : %d", ipcamProfile.maxagc_cnt);
  for (i = 0; i < ipcamProfile.maxagc_cnt; i++)
    g_message("  maxagc [%d] : [%d] %s", i, ipcamProfile.maxagc[i].value, ipcamProfile.maxagc[i].caption);

  g_message("  iris_control_cnt : %d", ipcamProfile.dc_iris_cnt);
  for (i = 0; i < ipcamProfile.dc_iris_cnt; i++)
    g_message("  iris_control [%d] : [%d] %s", i, ipcamProfile.dc_iris[i].value, ipcamProfile.dc_iris[i].caption);

  g_message("  blc_control_cnt : %d", ipcamProfile.blc_cnt);
  for (i = 0; i < ipcamProfile.blc_cnt; i++)
    g_message("  blc [%d] : [%d] %s", i, ipcamProfile.blc[i].value, ipcamProfile.blc[i].caption);

  g_message("  day_night_mode_cnt : %d", ipcamProfile.dnn_cnt);
  for (i = 0; i < ipcamProfile.dnn_cnt; i++)
    g_message("  dnn [%d] : [%d] %s", i, ipcamProfile.dnn[i].value, ipcamProfile.dnn[i].caption);

  g_message("  day_night_mode_sec_cnt : %d", ipcamProfile.dnn_toggle_cnt);
  for (i = 0; i < ipcamProfile.dnn_toggle_cnt; i++)
    g_message("  dnn_toggle [%d] : [%d] %s", i, ipcamProfile.dnn_toggle[i].value, ipcamProfile.dnn_toggle[i].caption);
  g_message("======================================================================");

  g_message("  wb_mode_cnt : %d", ipcamProfile.wb_cnt);
  for (i = 0; i < ipcamProfile.wb_cnt; i++)
    g_message("  wb [%d] : [%d] %s", i, ipcamProfile.wb[i].value, ipcamProfile.wb[i].caption);

  g_message("  mwb_mode_cnt : %d", ipcamProfile.mwb_cnt);
  for (i = 0; i < ipcamProfile.mwb_cnt; i++)
    g_message("  mwb [%d] : [%d] %s", i, ipcamProfile.mwb[i].value, ipcamProfile.mwb[i].caption);
  g_message("======================================================================");
#endif

  _info->support = ipcamProfile.supported;
  if (ipcamProfile.supported & NF_IPCAM_IMAGE_EXPOSURE)
    _info->exposure_enabled = 1;
  else
    _info->exposure_enabled = 0;

  if (ipcamProfile.supported & NF_IPCAM_IMAGE_DNN)
    _info->day_night_mode_enabled = 1;
  else
    _info->day_night_mode_enabled = 0;

  if (ipcamProfile.supported & NF_IPCAM_IMAGE_WB)
    _info->wb_mode_enabled = 1;
  else
    _info->wb_mode_enabled = 0;

  if (ipcamProfile.supported & NF_IPCAM_IMAGE_SHARPNESS)
    _info->sharpness_enabled = 1;
  else
    _info->sharpness_enabled = 0;

  if (ipcamProfile.supported & NF_IPCAM_IMAGE_MIRRORING)
    _info->rotate_enabled = 1;
  else
    _info->rotate_enabled = 0;

  _info->step_enabled = _info->zoom_btn_enabled = GetIpcamZoomSupp(_ch);
  _info->focus_btn_enabled = GetIpcamFocusSupp(_ch);
  _info->onepush_btn_enabled = GetIpcamOnepushSupp(_ch);
  _info->calibration_btn_enabled = GetIpcamCalibrationSupp(_ch);

  CopyIpCamInfoValue(&(_info->sharpness), ipcamProfile.sharpness);
  CopyIpCamInfoValue(&(_info->agc_gain), ipcamProfile.agc);
  CopyIpCamInfoValue(&(_info->eshutter_speed), ipcamProfile.eshutter);

  _info->exposure_cnt = ipcamProfile.exposure_cnt;
  CopyIpCamInfoOption(_info->exposure, ipcamProfile.exposure, NF_IPCAM_IMAGE_EXP_MODE_NR);

  _info->slow_shutter_cnt = ipcamProfile.slowshutter_cnt;
  CopyIpCamInfoOption(_info->slow_shutter, ipcamProfile.slowshutter, NF_IPCAM_IMAGE_SLSH_MODE_NR);

  _info->max_agc_cnt = ipcamProfile.maxagc_cnt;
  CopyIpCamInfoOption(_info->max_agc, ipcamProfile.maxagc, NF_IPCAM_IMAGE_MAGC_MODE_NR);

  _info->iris_control_cnt = ipcamProfile.dc_iris_cnt;
  CopyIpCamInfoOption(_info->iris_control, ipcamProfile.dc_iris, NF_IPCAM_IMAGE_IRIS_NR);

  _info->blc_control_cnt = ipcamProfile.blc_cnt;
  CopyIpCamInfoOption(_info->blc_control, ipcamProfile.blc, NF_IPCAM_IMAGE_BLC_NR);

  _info->day_night_mode_cnt = ipcamProfile.dnn_cnt;
  CopyIpCamInfoOption(_info->day_night_mode, ipcamProfile.dnn, NF_IPCAM_IMAGE_DN_NR);

  _info->day_night_mode_sec_cnt = ipcamProfile.dnn_toggle_cnt;
  CopyIpCamInfoOption(_info->day_night_mode_sec, ipcamProfile.dnn_toggle, NF_IPCAM_IMAGE_TGTIME_NR);


  _info->wb_mode_cnt = ipcamProfile.wb_cnt;
  CopyIpCamInfoOption(_info->wb_mode, ipcamProfile.wb, NF_IPCAM_IMAGE_WB_MODE_NR);

  _info->mwb_mode_cnt = ipcamProfile.mwb_cnt;
  CopyIpCamInfoOption(_info->mwb_mode, ipcamProfile.mwb, NF_IPCAM_IMAGE_MWB_MODE_NR);

#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return 1;
}

int webbase_packet_get_ipcaminfo(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_ADVANCED_IPCAMINFO	ipcamInfo;
  WEBBASE_PACKET	packet;
  NFIPCamModelInfo model;

  int ch = -1;
  guint packet_len;
#ifdef __DEBUG_WEB_CAM
  int i;
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_ADVANCED_IPCAMINFO);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &ipcamInfo, packet.data, sizeof(WEBBASE_CAM_ADVANCED_IPCAMINFO) );

  ch = ipcamInfo.ch;

#ifdef __DEBUG_WEB_CAM
  g_message("requested chennel : %d", ipcamInfo.ch);
#endif
  memset(&ipcamInfo, 0x00 , sizeof(ipcamInfo));

  if ( nf_ipcam_get_model_info(ch, &model, NULL) == IPCAM_SETUP_RTN_FAILED)
  {
#ifdef __DEBUG_WEB_CAM
    g_message("---------------------- unknown model ----------------------");
#endif
    snprintf(ipcamInfo.modelname, sizeof(ipcamInfo.modelname), "Not connected");
    snprintf(ipcamInfo.fwVersion, sizeof(ipcamInfo.fwVersion), "Not connected");
  }
  else
  {
    //TODO: get model ,fw versio
    snprintf(ipcamInfo.modelname, sizeof(ipcamInfo.modelname), model.name);
    snprintf(ipcamInfo.fwVersion, sizeof(ipcamInfo.fwVersion), model.swver);
  }
  //get items.

  if (!GetIpCamInformation(ch, &ipcamInfo))
    return WEBBASE_ERR_RET_SUCCESS;

  if (ipcamInfo.rotate_enabled)
  {
    ipcamInfo.rotate_cnt = 2;
    memset(ipcamInfo.rotate, 0x00, sizeof(ipcamInfo.rotate));
    ipcamInfo.rotate[0].index = 0;
    snprintf(ipcamInfo.rotate[0].caption, sizeof(ipcamInfo.rotate[0].caption), "0");
    ipcamInfo.rotate[0].enable_category = 0;
    ipcamInfo.rotate[0].disable_category = 0;
    ipcamInfo.rotate[1].index = 1;
    snprintf(ipcamInfo.rotate[1].caption, sizeof(ipcamInfo.rotate[1].caption), "180");
    ipcamInfo.rotate[1].enable_category = 0;
    ipcamInfo.rotate[1].disable_category = 0;
  }
  else
    ipcamInfo.rotate_cnt = 0;

  if (ipcamInfo.step_enabled)
  {
    int i;
    int step[] = {  1,  3,  5,  7,  10, 15, 20, 25,
                  30, 40, 50, 60, 70, 80, 90, 100};

    ipcamInfo.step_cnt = 16;

    memset(ipcamInfo.step, 0x00, sizeof(ipcamInfo.step));

    for( i=0 ; i < ipcamInfo.step_cnt; i++ ) {
      ipcamInfo.step[i].index = step[i];
      snprintf(ipcamInfo.step[i].caption, sizeof(ipcamInfo.step[i].caption), "%d", step[i]);
      ipcamInfo.step[i].enable_category = 0;
      ipcamInfo.step[i].disable_category = 0;
    }
  }
  else
    ipcamInfo.step_cnt = 0;
#ifdef __DEBUG_WEB_CAM
  // TODO: print log.
  g_message("======================================================================");
  g_message("  model : %s", ipcamInfo.modelname);
  g_message("  fw : %s", ipcamInfo.fwVersion);
  g_message("======================================================================");
  g_message("  rotate enabled : %d", ipcamInfo.rotate_enabled);
  g_message("  rotate enabled : %d", ipcamInfo.rotate_cnt);
  g_message("  rotate enabled : %d", ipcamInfo.rotate[i].index);
  for (i = 0; i < ipcamInfo.rotate_cnt; i++)
    g_message("  rotate [%d] : [%d] %s", i, ipcamInfo.rotate[i].index, ipcamInfo.rotate[i].caption);
  g_message("  focus enabled : %d", ipcamInfo.focus_btn_enabled);
  g_message("  onepush enabled : %d", ipcamInfo.onepush_btn_enabled);
  g_message("  step enabled : %d", ipcamInfo.step_enabled);
  for (i = 0; i < ipcamInfo.step_cnt; i++)
    g_message("  step [%d] : [%d] %s", i, ipcamInfo.step[i].index, ipcamInfo.step[i].caption);
  g_message("======================================================================");
  g_message("  sharpness enabled : %d", ipcamInfo.sharpness_enabled);
  g_message("======================================================================");
  g_message("  exposure enabled : %d", ipcamInfo.exposure_enabled);
  g_message("  exposure_cnt : %d", ipcamInfo.exposure_cnt);
  for (i = 0; i < ipcamInfo.exposure_cnt; i++)
    g_message("  exposure [%d] : [%d] %s", i, ipcamInfo.exposure[i].index, ipcamInfo.exposure[i].caption);
  g_message("  slow_shutter_cnt : %d", ipcamInfo.slow_shutter_cnt);
  for (i = 0; i < ipcamInfo.slow_shutter_cnt; i++)
    g_message("  slow_shutter [%d] : [%d] %s", i, ipcamInfo.slow_shutter[i].index, ipcamInfo.slow_shutter[i].caption);
  g_message("  max_agc_cnt : %d", ipcamInfo.max_agc_cnt);
  for (i = 0; i < ipcamInfo.max_agc_cnt; i++)
    g_message("  max_agc [%d] : [%d] %s", i, ipcamInfo.max_agc[i].index, ipcamInfo.max_agc[i].caption);
  g_message("  iris_control_cnt : %d", ipcamInfo.iris_control_cnt);
  for (i = 0; i < ipcamInfo.iris_control_cnt; i++)
    g_message("  iris_control [%d] : [%d] %s", i, ipcamInfo.iris_control[i].index, ipcamInfo.iris_control[i].caption);
  g_message("  blc_control_cnt : %d", ipcamInfo.blc_control_cnt);
  for (i = 0; i < ipcamInfo.blc_control_cnt; i++)
    g_message("  exposure [%d] : [%d] %s", i, ipcamInfo.blc_control[i].index, ipcamInfo.blc_control[i].caption);
  g_message("  day_night_mode_enabled : %d", ipcamInfo.day_night_mode_enabled);
  g_message("  day_night_mode_cnt : %d", ipcamInfo.day_night_mode_cnt);
  for (i = 0; i < ipcamInfo.day_night_mode_cnt; i++)
    g_message("  day_night_mode [%d] : [%d] %s", i, ipcamInfo.day_night_mode[i].index, ipcamInfo.day_night_mode[i].caption);
  g_message("  day_night_mode_sec_cnt : %d", ipcamInfo.day_night_mode_sec_cnt);
  for (i = 0; i < ipcamInfo.day_night_mode_sec_cnt; i++)
    g_message("  day_night_mode_sec [%d] : [%d] %s", i, ipcamInfo.day_night_mode_sec[i].index, ipcamInfo.day_night_mode_sec[i].caption);
  g_message("======================================================================");
  g_message("  wb_mode_enabled : %d", ipcamInfo.wb_mode_enabled);
  g_message("  wb_mode_cnt : %d", ipcamInfo.wb_mode_cnt);
  for (i = 0; i < ipcamInfo.wb_mode_cnt; i++)
    g_message("  wb_mode [%d] : [%d] %s", i, ipcamInfo.wb_mode[i].index, ipcamInfo.wb_mode[i].caption);
  g_message("  mwb_mode_cnt : %d", ipcamInfo.mwb_mode_cnt);
  for (i = 0; i < ipcamInfo.mwb_mode_cnt; i++)
    g_message("  mwb_mode [%d] : [%d] %s", i, ipcamInfo.mwb_mode[i].index, ipcamInfo.mwb_mode[i].caption);
  g_message("======================================================================");
#endif

  memcpy( packet.data, &ipcamInfo, sizeof(WEBBASE_CAM_ADVANCED_IPCAMINFO) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_IPCAMINFORMATION, sizeof(WEBBASE_CAM_ADVANCED_IPCAMINFO)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}


/*--------------------------------------------------------
 *  Camera Compatibility
 *--------------------------------------------------------*/
void log_compatibility_image(WEBBASE_CAM_COMPATIBILITY_IMAGE_PROFILE profile)
{
  int i;

  g_message("=============================================================");
  g_message("get_campatibility_image");
  g_message("ch = %d", profile.ch);
  g_message("camera model = %s", profile.model);

  g_message("support onvif = %d", profile.onvif_support);
  g_message("supported_image = %d", profile.supported_image);

  g_message("brightness = %d", profile.brightness.value);
  g_message("brightness_min = %d", profile.brightness.min);
  g_message("brightness_max = %d", profile.brightness.max);

  g_message("contrast = %d", profile.contrast.value);
  g_message("contrast_min = %d", profile.contrast.min);
  g_message("contrast_max = %d", profile.contrast.max);

  g_message("sharpness = %d", profile.sharpness.value);
  g_message("sharpness_min = %d", profile.sharpness.min);
  g_message("sharpness_max = %d", profile.sharpness.max);

  g_message("color = %d", profile.color.value);
  g_message("color_min = %d", profile.color.min);
  g_message("color_max = %d", profile.color.max);

  g_message("color = %d", profile.tint.value);
  g_message("color_min = %d", profile.tint.min);
  g_message("color_max = %d", profile.tint.max);

  g_message("mirror_cnt = %d", profile.mirror_cnt);
  for (i = 0; i < profile.mirror_cnt; i++)
  {
    g_message("rotate item %d = %s", i, profile.mirror[i].caption);
    g_message("selected %d = %d", i, profile.mirror[i].selected);
    g_message("value %d = %d", i, profile.mirror[i].value);
  }

  g_message("focus_cnt = %d", profile.focus_cnt);
  for (i = 0; i< profile.focus_cnt; i++)
  {
    g_message("focus item %d = %s", i, profile.focus[i].caption);
    g_message("selected %d = %d", i, profile.focus[i].selected);
    g_message("value %d = %d", i, profile.focus[i].value);
  }

  g_message("defaultspeed = %d", profile.defaultspeed.value);
  g_message("defaultspeed_min = %d", profile.defaultspeed.min);
  g_message("defaultspeed_max = %d", profile.defaultspeed.max);

  g_message("nearlimit = %d", profile.nearlimit.value);
  g_message("nearlimit_min = %d", profile.nearlimit.min);
  g_message("nearlimit_max = %d", profile.nearlimit.max);

  g_message("farlimit = %d", profile.farlimit.value);
  g_message("farlimit_min = %d", profile.farlimit.min);
  g_message("farlimit_max = %d", profile.farlimit.max);

  g_message("abposition = %d", profile.abposition.value);
  g_message("abposition_min = %d", profile.abposition.min);
  g_message("abposition_max = %d", profile.abposition.max);

  g_message("abspeed = %d", profile.abspeed.value);
  g_message("abspeed_min = %d", profile.abspeed.min);
  g_message("abspeed_max = %d", profile.abspeed.max);

  g_message("redistance = %d", profile.redistance.value);
  g_message("redistance_min = %d", profile.redistance.min);
  g_message("redistance_max = %d", profile.redistance.max);

  g_message("respeed = %d", profile.respeed.value);
  g_message("respeed_min = %d", profile.respeed.min);
  g_message("respeed_max = %d", profile.respeed.max);

  g_message("cospeed = %d", profile.cospeed.value);
  g_message("cospeed_min = %d", profile.cospeed.min);
  g_message("cospeed_max = %d", profile.cospeed.max);

  g_message("wb_cnt = %d", profile.wb_cnt);
  for (i = 0; i< profile.wb_cnt; i++)
  {
    g_message("wb item %d = %s", i, profile.wb[i].caption);
    g_message("selected %d = %d", i, profile.wb[i].selected);
    g_message("value %d = %d", i, profile.wb[i].value);
  }
  g_message("crgain = %d", profile.crgain.value);
  g_message("crgain_min = %d", profile.crgain.min);
  g_message("crgain_max = %d", profile.crgain.max);

  g_message("cbgain = %d", profile.cbgain.value);
  g_message("cbgain_min = %d", profile.cbgain.min);
  g_message("cbgain_max = %d", profile.cbgain.max);

  g_message("mwb_cnt = %d", profile.mwb_cnt);
  for (i = 0; i< profile.mwb_cnt; i++)
  {
    g_message("mwb item %d = %s", i, profile.mwb[i].caption);
    g_message("selected %d = %d", i, profile.mwb[i].selected);
    g_message("value %d = %d", i, profile.mwb[i].value);
  }
  g_message("=============================================================");
  // end test code
}

void log_compatibility_exposure(WEBBASE_CAM_COMPATIBILITY_EXPOSURE_PROFILE profile)
{
  int i;

  g_message("=============================================================");
  g_message("webbase_packet_get_compatibility_exposure");

  g_message("supported_exposure = %d", profile.supported_exposure);
  g_message("mode_cnt = %d", profile.mode_cnt);
  for (i = 0; i< profile.mode_cnt; i++)
  {
    g_message("mode item %d = %s", i, profile.mode[i].caption);
    g_message("selected %d = %d", i, profile.mode[i].selected);
    g_message("value %d = %d", i, profile.mode[i].value);
  }
  g_message("priority_cnt = %d", profile.priority_cnt);
  for (i = 0; i< profile.priority_cnt; i++)
  {
    g_message("priority item %d = %s", i, profile.priority[i].caption);
    g_message("selected %d = %d", i, profile.priority[i].selected);
    g_message("value %d = %d", i, profile.priority[i].value);
  }

  g_message("blc_cnt = %d", profile.blc_cnt);
  for (i = 0; i< profile.blc_cnt; i++)
  {
    g_message("blc item %d = %s", i, profile.blc[i].caption);
    g_message("selected %d = %d", i, profile.blc[i].selected);
    g_message("value %d = %d", i, profile.blc[i].value);
  }

  g_message("blclevel = %d", profile.blclevel.value);
  g_message("blclevel_min = %d", profile.blclevel.min);
  g_message("blclevel_max = %d", profile.blclevel.max);

  g_message("minetime = %d", profile.minetime.value);
  g_message("minetime_min = %d", profile.minetime.min);
  g_message("minetime_max = %d", profile.minetime.max);

  g_message("maxetime = %d", profile.maxetime.value);
  g_message("maxetime_min = %d", profile.maxetime.min);
  g_message("maxetime_max = %d", profile.maxetime.max);

  g_message("etime = %d", profile.etime.value);
  g_message("etime_min = %d", profile.etime.min);
  g_message("etime_max = %d", profile.etime.max);

  g_message("slowshutter_cnt = %d", profile.slowshutter_cnt);
  for (i = 0; i< profile.slowshutter_cnt; i++)
  {
    g_message("priority item %d = %s", i, profile.slowshutter[i].caption);
    g_message("selected %d = %d", i, profile.slowshutter[i].selected);
    g_message("value %d = %d", i, profile.slowshutter[i].value);
  }


  g_message("mingain = %d", profile.mingain.value);
  g_message("mingain_min = %d", profile.mingain.min);
  g_message("mingain_max = %d", profile.mingain.max);

  g_message("maxgain = %d", profile.maxgain.value);
  g_message("maxgain_min = %d", profile.maxgain.min);
  g_message("maxgain_max = %d", profile.maxgain.max);

  g_message("gain = %d", profile.gain.value);
  g_message("gain_min = %d", profile.gain.min);
  g_message("gain_max = %d", profile.gain.max);

  g_message("maxagc_cnt = %d", profile.maxagc_cnt);
  for (i = 0; i< profile.maxagc_cnt; i++)
  {
    g_message("priority item %d = %s", i, profile.maxagc[i].caption);
    g_message("selected %d = %d", i, profile.maxagc[i].selected);
    g_message("value %d = %d", i, profile.maxagc[i].value);
  }

  g_message("miniris = %d", profile.miniris.value);
  g_message("miniris_min = %d", profile.miniris.min);
  g_message("miniris_max = %d", profile.miniris.max);

  g_message("maxiris = %d", profile.maxiris.value);
  g_message("maxiris_min = %d", profile.maxiris.min);
  g_message("maxiris_max = %d", profile.maxiris.max);

  g_message("iris = %d", profile.iris.value);
  g_message("iris_min = %d", profile.iris.min);
  g_message("iris_max = %d", profile.iris.max);

  g_message("dc_iris_cnt = %d", profile.dc_iris_cnt);
  for (i = 0; i< profile.dc_iris_cnt; i++)
  {
    g_message("priority item %d = %s", i, profile.dc_iris[i].caption);
    g_message("selected %d = %d", i, profile.dc_iris[i].selected);
    g_message("value %d = %d", i, profile.dc_iris[i].value);
  }

#ifndef WDR_IS_NOT_DEFINED_IN_EXPOSURE
  g_message("wdr_cnt = %d", profile.wdr_cnt);
  for (i = 0; i< profile.wdr_cnt; i++)
  {
    g_message("wdr item %d = %s", i, profile.wdr[i].caption);
    g_message("selected %d = %d", i, profile.wdr[i].selected);
    g_message("value %d = %d", i, profile.wdr[i].value);
  }
  g_message("wdrlevel = %d", profile.wdrlevel.value);
  g_message("wdrlevel_min = %d", profile.wdrlevel.min);
  g_message("wdrlevel_max = %d", profile.wdrlevel.max);

  g_message("dnr_cnt = %d", profile.dnr_cnt);
  for (i = 0; i< profile.dnr_cnt; i++)
  {
    g_message("dnr item %d = %s", i, profile.dnr[i].caption);
    g_message("selected %d = %d", i, profile.dnr[i].selected);
    g_message("value %d = %d", i, profile.dnr[i].value);
  }
#endif // WDR_IS_NOT_DEFINED_IN_EXPOSURE

  g_message("bottom = %d", profile.bottom.value);
  g_message("bottom_min = %d", profile.bottom.min);
  g_message("bottom_max = %d", profile.bottom.max);

  g_message("top = %d", profile.top.value);
  g_message("top_min = %d", profile.top.min);
  g_message("top_max = %d", profile.top.max);

  g_message("right = %d", profile.right.value);
  g_message("right_min = %d", profile.right.min);
  g_message("right_max = %d", profile.right.max);

  g_message("left = %d", profile.left.value);
  g_message("left_min = %d", profile.left.min);
  g_message("left_max = %d", profile.left.max);

  g_message("ircut_cnt = %d", profile.ircut_cnt);
  for (i = 0; i< profile.ircut_cnt; i++)
  {
    g_message("ircut item %d = %s", i, profile.ircut[i].caption);
    g_message("selected %d = %d", i, profile.ircut[i].selected);
    g_message("value %d = %d", i, profile.ircut[i].value);
  }

  g_message("dnn_toggle_cnt = %d", profile.dnn_toggle_cnt);
  for (i = 0; i< profile.dnn_toggle_cnt; i++)
  {
    g_message("dnn_toggle item %d = %s", i, profile.dnn_toggle[i].caption);
    g_message("selected %d = %d", i, profile.dnn_toggle[i].selected);
    g_message("value %d = %d", i, profile.dnn_toggle[i].value);
  }

  g_message("adaptive_ir = %d", profile.adaptive_ir_cnt);
  for (i = 0; i< profile.adaptive_ir_cnt; i++)
  {
    g_message("adaptive_ir item %d = %s", i, profile.adaptive_ir[i].caption);
    g_message("selected %d = %d", i, profile.adaptive_ir[i].selected);
    g_message("value %d = %d", i, profile.adaptive_ir[i].value);
  }
  g_message("=============================================================");
}

int copy_ipcam_info_option_onvif(WEBBASE_IPCAM_INFORMATION_OPTION_ONVIF *dest, NFIPCamOption_onvif src)
{
  dest->category_high = (unsigned int)(src.category >> 32);
  dest->dependent_category_high = (unsigned int)(src.dependent_category >> 32);
  dest->enable_category_high = (unsigned int)(src.enable_category >> 32);
  dest->disable_category_high = (unsigned int)(src.disable_category >> 32);
  dest->visible_category_high = (unsigned int)(src.visible_category >> 32);
  dest->invisible_category_high = (unsigned int)(src.invisible_category >> 32);

  dest->category = (unsigned int)(src.category & 0x00000000FFFFFFFFL);
  dest->value = src.value;
  dest->selected = src.selected;
  dest->dependent_category = (unsigned int)(src.dependent_category & 0x00000000FFFFFFFFL);
  dest->enable_category = (unsigned int)(src.enable_category & 0x00000000FFFFFFFFL);
  dest->disable_category = (unsigned int)(src.disable_category & 0x00000000FFFFFFFFL);
  dest->visible_category = (unsigned int)(src.visible_category & 0x00000000FFFFFFFFL);
  dest->invisible_category = (unsigned int)(src.invisible_category & 0x00000000FFFFFFFFL);
  memcpy(dest->caption, src.caption, sizeof(src.caption));

  return 1;
}

int copy_ipcam_info_option(WEBBASE_IPCAM_INFORMATION_OPTION *dest, NFIPCamOption src)
{
  dest->category_high = (unsigned int)(src.category >> 32);
  dest->dependent_category_high = (unsigned int)(src.dependent_category >> 32);
  dest->enable_category_high = (unsigned int)(src.enable_category >> 32);
  dest->disable_category_high = (unsigned int)(src.disable_category >> 32);

  dest->category = (unsigned int)(src.category & 0x00000000FFFFFFFF);
  dest->value = src.value;
  dest->selected = src.selected;
  dest->dependent_category = (unsigned int)(src.dependent_category & 0x00000000FFFFFFFF);
  dest->enable_category = (unsigned int)(src.enable_category & 0x00000000FFFFFFFF);
  dest->disable_category = (unsigned int)(src.disable_category & 0x00000000FFFFFFFF);
  memcpy(dest->caption, src.caption, sizeof(src.caption));

  return 1;
}

int copy_ipcam_info_value(WEBBASE_IPCAM_INFORMATION_VALUE *dest, NFIPCamValue src)
{
  dest->category_high = (unsigned int)(src.category >> 32);
  dest->dependent_category_high = (unsigned int)(src.dependent_category >> 32);

  dest->category = (unsigned int)(src.category & 0x00000000FFFFFFFF);
  dest->value = src.value;
  dest->max = src.max;
  dest->min = src.min;
  dest->dependent_category = (unsigned int)(src.dependent_category & 0x00000000FFFFFFFF);
  dest->difference = src.difference;

  return 1;
}

int webbase_packet_get_compatibility_image(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_COMPATIBILITY_IMAGE_PROFILE profile;
  NFIPCamImageProfile_onvif onvif;
  WEBBASE_PACKET         packet;
  NFIPCamModelInfo model;
  guint packet_len;
  gint i;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_COMPATIBILITY_IMAGE_PROFILE);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &profile, packet.data, sizeof(WEBBASE_CAM_COMPATIBILITY_IMAGE_PROFILE) );
  memset( &onvif, 0x00, sizeof(NFIPCamImageProfile_onvif) );

  if (profile.ch < 0 || NUM_ACTIVE_CH < profile.ch)
      return WEBBASE_ERR_RET_INTERNAL;

  if (nf_ipcam_is_onvif_support(profile.ch) == 0)
    profile.onvif_support = 0;
  else
    profile.onvif_support = 1;

  if (nf_ipcam_get_model_info(profile.ch, &model, NULL) == IPCAM_SETUP_RTN_FAILED)
    snprintf(profile.model, sizeof(profile.model), "Not connected");
  else
    snprintf(profile.model, sizeof(profile.model), model.name);

  if (nf_ipcam_get_image_profile_onvif(profile.ch, &onvif) == IPCAM_SETUP_RTN_DONE)
  {
    profile.supported_image_high = (unsigned int)(onvif.supported_image >> 32);
    profile.supported_image = (unsigned int)(onvif.supported_image & 0x00000000FFFFFFFF);

    copy_ipcam_info_value(&profile.brightness,onvif.brightness);
    copy_ipcam_info_value(&profile.contrast,onvif.contrast);
    copy_ipcam_info_value(&profile.sharpness,onvif.sharpness);
    copy_ipcam_info_value(&profile.color, onvif.color);
    copy_ipcam_info_value(&profile.tint, onvif.tint);

    profile.wb_cnt = onvif.wb_cnt;
    for (i = 0; i < profile.wb_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.wb[i], onvif.wb[i]);
    }
    copy_ipcam_info_value(&profile.crgain, onvif.crgain);
    copy_ipcam_info_value(&profile.cbgain, onvif.cbgain);

    profile.mwb_cnt = onvif.mwb_cnt;
    for (i = 0; i < profile.mwb_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.mwb[i], onvif.mwb[i]);
    }

    profile.mirror_cnt = onvif.mirror_cnt;
    for (i = 0; i < profile.mirror_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.mirror[i], onvif.mirror[i]);
    }

    profile.focus_cnt = onvif.focus_cnt;
    for (i = 0; i < profile.focus_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.focus[i], onvif.focus[i]);
    }
    copy_ipcam_info_value(&profile.defaultspeed, onvif.defaultspeed);
    copy_ipcam_info_value(&profile.nearlimit, onvif.nearlimit);
    copy_ipcam_info_value(&profile.farlimit, onvif.farlimit);
    copy_ipcam_info_value(&profile.abposition, onvif.abposition);
    copy_ipcam_info_value(&profile.abspeed, onvif.abspeed);
    copy_ipcam_info_value(&profile.redistance, onvif.redistance);
    copy_ipcam_info_value(&profile.respeed, onvif.respeed);
    copy_ipcam_info_value(&profile.cospeed, onvif.cospeed);

    profile.focus_limit_cnt = onvif.focus_limit_cnt;
    for (i = 0; i < profile.focus_limit_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.focus_limit[i], onvif.focus_limit[i]);
    }

    profile.stabilizer_cnt = onvif.stabilizer_cnt;
    for (i = 0; i < profile.stabilizer_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.stabilizer[i], onvif.stabilizer[i]);
    }

    profile.ir_correction_cnt = onvif.ir_correction_cnt;
    for (i = 0; i < profile.ir_correction_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.ir_correction[i], onvif.ir_correction[i]);
    }
  }

#ifdef __DEBUG_WEB_CAM
  log_compatibility_image(profile);
#endif

  memcpy( packet.data, &profile, sizeof(WEBBASE_CAM_COMPATIBILITY_IMAGE_PROFILE) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAMCOMPATIBILITY_IMAGE, sizeof(WEBBASE_CAM_COMPATIBILITY_IMAGE_PROFILE)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_compatibility_exposure(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_COMPATIBILITY_EXPOSURE_PROFILE profile;
  NFIPCamExposureProfile_onvif onvif;
  WEBBASE_PACKET         packet;
  guint packet_len;
  gint i;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_COMPATIBILITY_EXPOSURE_PROFILE);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &profile, packet.data, sizeof(WEBBASE_CAM_COMPATIBILITY_EXPOSURE_PROFILE) );
  memset( &onvif, 0x00, sizeof(NFIPCamExposureProfile_onvif) );

  if (profile.ch < 0 || NUM_ACTIVE_CH < profile.ch)
    return WEBBASE_ERR_RET_INTERNAL;

  if (nf_ipcam_get_exposure_profile_onvif(profile.ch, &onvif) == IPCAM_SETUP_RTN_DONE)
  {
    profile.supported_exposure_high = (unsigned int)(onvif.supported_exposure >> 32);
    profile.supported_exposure = (unsigned int)(onvif.supported_exposure & 0x00000000FFFFFFFF);

    profile.mode_cnt = onvif.mode_cnt;
    for (i = 0; i < profile.mode_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.mode[i], onvif.mode[i]);
    }



    profile.priority_cnt = onvif.priority_cnt;
    for (i = 0; i < profile.priority_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.priority[i], onvif.priority[i]);
    }

    profile.blc_cnt = onvif.blc_cnt;
    for (i = 0; i < profile.blc_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.blc[i], onvif.blc[i]);
    }
    copy_ipcam_info_value(&profile.blclevel, onvif.blclevel);

    /* antiflicker */
    profile.antiflicker_cnt = onvif.antiflicker_cnt;
    for (i = 0; i < profile.antiflicker_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.antiflicker[i], onvif.antiflicker[i]);
    }
#ifdef NF_IPCAM_EXPOSURE_ANTI_FLICKER_MOTION
    /* antiflicker motion */
    profile.antiflicker_motion_cnt = onvif.antiflicker_motion_cnt;
    for (i = 0; i < profile.antiflicker_motion_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.antiflicker_motion[i], onvif.antiflicker_motion[i]);
    }
#endif
    /* max_shutter_50 */
    profile.max_shutter_50_cnt = onvif.max_shutter_50_cnt;
    for (i = 0; i < profile.max_shutter_50_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.max_shutter_50[i], onvif.max_shutter_50[i]);
    }
    /* max_shutter_60 */
    profile.max_shutter_60_cnt = onvif.max_shutter_60_cnt;
    for (i = 0; i < profile.max_shutter_60_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.max_shutter_60[i], onvif.max_shutter_60[i]);
    }
    /* max_shutter_off */
    profile.max_shutter_off_cnt = onvif.max_shutter_off_cnt;
    for (i = 0; i < profile.max_shutter_off_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.max_shutter_off[i], onvif.max_shutter_off[i]);
    }
#ifdef NF_IPCAM_EXPOSURE_MAX_SHUTTER_MOTION_OFF
    /*max_shutter_motion_off*/
    profile.max_shutter_motion_off_cnt = onvif.max_shutter_motion_off_cnt;
    for (i = 0; i < profile.max_shutter_motion_off_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.max_shutter_motion_off[i], onvif.max_shutter_motion_off[i]);
      g_message("%s max_shutter_motion off low: %u", __FUNCTION__, profile.max_shutter_motion_off[i].invisible_category);
      g_message("%s max_shutter_motion off high: %u", __FUNCTION__, profile.max_shutter_motion_off[i].invisible_category_high);
    }
#endif

    copy_ipcam_info_value(&profile.minetime, onvif.minetime);
    copy_ipcam_info_value(&profile.maxetime, onvif.maxetime);
    copy_ipcam_info_value(&profile.etime, onvif.etime);
    profile.slowshutter_cnt = onvif.slowshutter_cnt;
    for (i = 0; i < profile.slowshutter_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.slowshutter[i], onvif.slowshutter[i]);
    }

    copy_ipcam_info_value(&profile.mingain, onvif.mingain);
    copy_ipcam_info_value(&profile.maxgain, onvif.maxgain);
    copy_ipcam_info_value(&profile.gain, onvif.gain);
    profile.maxagc_cnt = onvif.maxagc_cnt;
    for (i = 0; i < profile.maxagc_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.maxagc[i], onvif.maxagc[i]);
    }

    copy_ipcam_info_value(&profile.miniris, onvif.miniris);
    copy_ipcam_info_value(&profile.maxiris, onvif.maxiris);
    copy_ipcam_info_value(&profile.iris, onvif.iris);
    profile.dc_iris_cnt = onvif.dc_iris_cnt;
    for (i = 0; i < profile.dc_iris_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.dc_iris[i], onvif.dc_iris[i]);
    }

#ifndef WDR_IS_NOT_DEFINED_IN_EXPOSURE
    profile.wdr_cnt = onvif.wdr_cnt;
    for (i = 0; i < profile.wdr_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.wdr[i], onvif.wdr[i]);
    }
    copy_ipcam_info_value(&profile.wdrlevel, onvif.wdrlevel);

    profile.dnr_cnt = onvif.dnr_cnt;
    for (i = 0; i < profile.dnr_cnt; i++)
    {
      copy_ipcam_info_option_onvif(&profile.dnr[i], onvif.dnr[i]);
    }
#endif //WDR_IS_NOT_DEFINED_IN_EXPOSURE

    copy_ipcam_info_value(&profile.bottom, onvif.bottom);
    copy_ipcam_info_value(&profile.top, onvif.top);
    copy_ipcam_info_value(&profile.right, onvif.right);
    copy_ipcam_info_value(&profile.left, onvif.left);
  }

#ifdef __DEBUG_WEB_CAM
  log_compatibility_exposure(profile);
#endif

  profile.ircut_cnt = onvif.ircut_cnt;
  for (i = 0; i < profile.ircut_cnt; i++)
  {
    copy_ipcam_info_option_onvif(&profile.ircut[i], onvif.ircut[i]);
  }

  profile.ircutm_cnt = onvif.ircutm_cnt;
  for (i = 0; i < profile.ircutm_cnt; i++)
  {
    copy_ipcam_info_option_onvif(&profile.ircutm[i], onvif.ircutm[i]);
  }

  profile.dnn_toggle_cnt = onvif.dnn_toggle_cnt;
  for (i = 0; i < profile.dnn_toggle_cnt; i++)
  {
    copy_ipcam_info_option_onvif(&profile.dnn_toggle[i], onvif.dnn_toggle[i]);
  }

  profile.adaptive_ir_cnt = onvif.adaptive_ir_cnt;
  for (i = 0; i < profile.adaptive_ir_cnt; i++)
  {
    copy_ipcam_info_option_onvif(&profile.adaptive_ir[i], onvif.adaptive_ir[i]);
  }

  copy_ipcam_info_value(&profile.dnn_sense_dton, onvif.dnn_sense_dton);
  copy_ipcam_info_value(&profile.dnn_sense_ntod, onvif.dnn_sense_ntod);

  profile.defog_cnt = onvif.defog_cnt;
  for (i = 0; i < profile.defog_cnt; i++)
  {
    copy_ipcam_info_option_onvif(&profile.defog[i], onvif.defog[i]);
  }

  profile.hlc_cnt = onvif.hlc_cnt;
  for (i = 0; i < profile.hlc_cnt; i++)
  {
    copy_ipcam_info_option_onvif(&profile.hlc[i], onvif.hlc[i]);
  }

  memcpy( packet.data, &profile, sizeof(WEBBASE_CAM_COMPATIBILITY_EXPOSURE_PROFILE) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAMCOMPATIBILITY_EXPOSURE, sizeof(WEBBASE_CAM_COMPATIBILITY_EXPOSURE_PROFILE)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_compatibility_focus(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_COMPATIBILITY_FOCUS_PROFILE profile;
  NFIPCamFocusCompProfile onvif;
  WEBBASE_PACKET         packet;
  guint packet_len;
  gint i;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_COMPATIBILITY_FOCUS_PROFILE);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &profile, packet.data, sizeof(WEBBASE_CAM_COMPATIBILITY_FOCUS_PROFILE) );
  memset( &onvif, 0x00, sizeof(NFIPCamFocusCompProfile) );

  if (profile.ch < 0 || NUM_ACTIVE_CH < profile.ch)
    return WEBBASE_ERR_RET_INTERNAL;

  if (nf_ipcam_get_focus_profile(profile.ch, &onvif) == IPCAM_SETUP_RTN_DONE)
  {
    profile.supported_focus = onvif.supported;
    profile.tem_comp_mode = onvif.tem_comp_mode;
    profile.dnn_comp_mode = onvif.dnn_comp_mode;
  }

  memcpy( packet.data, &profile, sizeof(WEBBASE_CAM_COMPATIBILITY_FOCUS_PROFILE) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAMCOMPATIBILITY_FOCUS, sizeof(WEBBASE_CAM_COMPATIBILITY_FOCUS_PROFILE)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

gboolean SetDbUint(char *_dbName, int _ch, gint _data)
{
  char buf[128];

  snprintf(buf, sizeof(buf), _dbName, _ch);

  return nf_sysdb_set_uint(buf, (guint)_data);
}

gboolean SetDbInt(char *_dbName, int _ch, gint _data)
{
  char buf[128];

  snprintf(buf, sizeof(buf), _dbName, _ch);

  return nf_sysdb_set_int(buf, _data);
}

gboolean SetDbBool(char *_dbName, int _ch, gint _data)
{
  char buf[128];

  snprintf(buf, sizeof(buf), _dbName, _ch);

  return nf_sysdb_set_bool(buf, _data);
}

int webbase_packet_set_compatibility(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_COMPATIBILITY_SETUP compatibility;
  WEBBASE_PACKET         packet;
  guint packet_len, ch, error;
  gchar buf[1200];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_COMPATIBILITY_SETUP);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &compatibility, packet.data, sizeof(WEBBASE_CAM_COMPATIBILITY_SETUP) );

  ch = compatibility.ch;

  nf_sysdb_lock(NF_SYSDB_CATE_CAM);

  if (!SetDbUint("cam.C%d.bright", ch, compatibility.brightness)) error = 1;
  if (!SetDbUint("cam.C%d.contrast", ch, compatibility.contrast)) error = 1;
  if (!SetDbUint("cam.C%d.sharpness", ch, compatibility.sharpness)) error = 1;
  if (!SetDbUint("cam.C%d.color", ch, compatibility.color)) error = 1;
  if (!SetDbUint("cam.C%d.tint", ch, compatibility.tint)) error = 1;

  if (!SetDbUint("cam.C%d.rotate", ch, compatibility.mirror)) error = 1;

  if (!SetDbUint("cam.C%d.focus_mode", ch, compatibility.focus)) error = 1;
  if (!SetDbInt("cam.C%d.focus_default_speed", ch, compatibility.defaultspeed)) error = 1;
  if (!SetDbInt("cam.C%d.focus_near_limit", ch, compatibility.nearlimit)) error = 1;
  if (!SetDbInt("cam.C%d.focus_far_limit", ch, compatibility.farlimit)) error = 1;
  if (!SetDbInt("cam.C%d.focus_abposition", ch, compatibility.abposition)) error = 1;
  if (!SetDbInt("cam.C%d.focus_abspeed", ch, compatibility.abspeed)) error = 1;
  if (!SetDbInt("cam.C%d.focus_redistance", ch, compatibility.redistance)) error = 1;
  if (!SetDbInt("cam.C%d.focus_respeed", ch, compatibility.respeed)) error = 1;
  if (!SetDbInt("cam.C%d.focus_cospeed", ch, compatibility.cospeed)) error = 1;

  if (!SetDbUint("cam.C%d.wb_mode", ch, compatibility.wb)) error = 1;
  if (!SetDbInt("cam.C%d.wb_crgain", ch, compatibility.crgain)) error = 1;
  if (!SetDbInt("cam.C%d.wb_cbgain", ch, compatibility.cbgain)) error = 1;
  if (!SetDbUint("cam.C%d.mwb_mode", ch, compatibility.mwb)) error = 1;

  if (!SetDbUint("cam.C%d.wdr_mode", ch, compatibility.wdr)) error = 1;
  if (!SetDbInt("cam.C%d.wdr_level", ch, compatibility.wdrlevel)) error = 1;
  if (!SetDbUint("cam.C%d.dnr_control", ch, compatibility.dnr)) error = 1;
  if (!SetDbUint("cam.C%d.day_night_mode", ch, compatibility.ircut)) error = 1;
  if (!SetDbUint("cam.C%d.day_night_duration", ch, compatibility.dnn_toggle)) error = 1;
  if (!SetDbUint("cam.C%d.adaptive_ir", ch, compatibility.adaptive_ir)) error = 1;
  if (!SetDbUint("cam.C%d.dnn_dton", ch, compatibility.dnn_sense_dton)) error = 1;
  if (!SetDbUint("cam.C%d.dnn_ntod", ch, compatibility.dnn_sense_ntod)) error = 1;

  if (!SetDbUint("cam.C%d.defog", ch, compatibility.defog)) error = 1;
  if (!SetDbUint("cam.C%d.hlc", ch, compatibility.hlc)) error = 1;
  if (!SetDbUint("cam.C%d.exposure_mode", ch, compatibility.mode)) error = 1;
  if (!SetDbUint("cam.C%d.exposure_priority", ch, compatibility.priority)) error = 1;
  if (!SetDbUint("cam.C%d.blc_control", ch, compatibility.blc)) error = 1;
  if (!SetDbInt("cam.C%d.blc_level", ch, compatibility.blclevel)) error = 1;
  if (!SetDbUint("cam.C%d.antiflicker", ch, compatibility.antiflicker)) error = 1;
  if (!SetDbUint("cam.C%d.max_shutter", ch, compatibility.max_shutter)) error = 1;

  if (!SetDbInt("cam.C%d.min_etime", ch, compatibility.minetime)) error = 1;
  if (!SetDbInt("cam.C%d.max_etime", ch, compatibility.maxetime)) error = 1;
  if (!SetDbInt("cam.C%d.etime", ch, compatibility.etime)) error = 1;
  if (!SetDbUint("cam.C%d.slow_shutter", ch, compatibility.slowshutter)) error = 1;
  // cam.C%d.shutter_speed
  if (!SetDbInt("cam.C%d.min_gain", ch, compatibility.mingain)) error = 1;
  if (!SetDbInt("cam.C%d.max_gain", ch, compatibility.maxgain)) error = 1;
  // cam.C%d.agc_gain
  if (!SetDbInt("cam.C%d.gain", ch, compatibility.gain)) error = 1;
  if (!SetDbUint("cam.C%d.max_agc", ch, compatibility.maxagc)) error = 1;
  if (!SetDbInt("cam.C%d.min_iris", ch, compatibility.miniris)) error = 1;
  if (!SetDbInt("cam.C%d.max_iris", ch, compatibility.maxiris)) error = 1;
  if (!SetDbInt("cam.C%d.iris", ch, compatibility.iris)) error = 1;
  if (!SetDbUint("cam.C%d.iris_control", ch, compatibility.dc_iris)) error = 1;

  if (!SetDbUint("cam.C%d.focus_limit", ch, compatibility.focus_limit)) error = 1;
  if (!SetDbUint("cam.C%d.stabilizer", ch, compatibility.stabilizer)) error = 1;
  if (!SetDbUint("cam.C%d.ir_correction", ch, compatibility.ir_correction)) error = 1;

  if (!SetDbBool("cam.C%d.focus_dnn_comp", ch, compatibility.dnn_comp_mode)) error = 1;
  if (!SetDbBool("cam.C%d.focus_tem_comp", ch, compatibility.tem_comp_mode)) error = 1;

  nf_notify_fire_params("sysdb_change", NF_SYSDB_CATE_CAM, 0, 0, 0);
  nf_sysdb_unlock(NF_SYSDB_CATE_CAM);
  if (error == 1)
    ;

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAMCOMPATIBILITY, sizeof(WEBBASE_CAM_COMPATIBILITY_SETUP)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

static void compatibility_home_cb(NFIPCamProgress* progress, gpointer user_data)
{
  gint* pt = (int *)user_data;
  if(progress) {
    switch(progress->status) {
    case NF_IPCAM_STATUS_BEGIN:
      *pt = BTN_CMD_STATE_HOME_STATUS_BEGIN;
      break;
    case NF_IPCAM_STATUS_PENDING:
      *pt = BTN_CMD_STATE_HOME_STATUS_PENDING;
      break;
    case NF_IPCAM_STATUS_FAILED_REQ:
      *pt = BTN_CMD_STATE_HOME_STATUS_FAILED_REQ;
      break;
    case NF_IPCAM_STATUS_TIMEOUT:
      *pt = BTN_CMD_STATE_HOME_STATUS_TIMEOUT;
      break;
    case NF_IPCAM_STATUS_END_SUCCESS:
      *pt = BTN_CMD_STATE_HOME_STATUS_END_SUCCESS;
      break;
    }
  }
}

static void compatibility_onepush_cb(NFIPCamProgress* progress, gpointer user_data)
{
  gint* pt = (int *)user_data;
#if 0
  if(progress) {
    switch(progress->status) {
    case NF_IPCAM_STATUS_BEGIN:
      *pt = BTN_CMD_STATE_ONEPUSH_STATUS_BEGIN;
      break;
    case NF_IPCAM_STATUS_PENDING:
      *pt = BTN_CMD_STATE_ONEPUSH_STATUS_PENDING;
      break;
    case NF_IPCAM_STATUS_FAILED_REQ:
      *pt = BTN_CMD_STATE_ONEPUSH_STATUS_FAILED_REQ;
      break;
    case NF_IPCAM_STATUS_TIMEOUT:
      *pt = BTN_CMD_STATE_ONEPUSH_STATUS_TIMEOUT;
      break;
    case NF_IPCAM_STATUS_END_SUCCESS:
      *pt = BTN_CMD_STATE_ONEPUSH_STATUS_END_SUCCESS;
      break;
    }
  }
#endif
}

static void compatibility_calibration_cb(NFIPCamProgress* progress, gpointer user_data)
{
  gint* pt = (int *)user_data;
}

int btn_cmd_timeout(gpointer time)
{
  int *remain = (int *)time;
  g_message("----------------------------------------------------");
  g_message("          Home or Onepush func timeout fail!");
  g_message("----------------------------------------------------");
  *remain = 1;
}

int webbase_packet_set_compatibility_button_cmd(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_COMPATIBILITY_BUTTON_CMD cmd;
  WEBBASE_PACKET         packet;
  NF_PTZ_CMD  ptz_cmd;
  guint packet_len, ch;
  static gint currstate = BTN_CMD_STATE_CMD_READY,
      flag = BTN_CMD_FLAG_IN_ACTION_NONE,
      timeout = 0;
  gpointer cb_result;

  const gint DEFAULT_POSITION_STEP = 5;

  gchar buf[1200];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_COMPATIBILITY_BUTTON_CMD);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &cmd, packet.data, sizeof(WEBBASE_CAM_COMPATIBILITY_BUTTON_CMD) );

  ptz_cmd.ch = cmd.ch;

  if (!strcmp(cmd.cmd, "image_focus_one_push")){
    nf_ipcam_set_oneshot(cmd.ch, compatibility_onepush_cb, &currstate, NULL);
    cmd.result = BTN_CMD_STATE_HOME_STATUS_END_SUCCESS;
  } else if (!strcmp(cmd.cmd, "image_focus_home")) {
    nf_ipcam_set_lens_default(cmd.ch, compatibility_home_cb, &currstate, NULL);
    cmd.result = BTN_CMD_STATE_HOME_STATUS_END_SUCCESS;
  }else if (!strcmp(cmd.cmd, "image_focus_near")) {
    ptz_cmd.cmd = NF_PTZ_CMD_FOCUS_NEAR;
    ptz_cmd.params[0] = DEFAULT_POSITION_STEP;
    cmd.result = nf_ptz_cmd(&ptz_cmd);

    ptz_cmd.params[0] = 0;
    ptz_cmd.cmd = NF_PTZ_CMD_STOP;
    nf_ptz_cmd(&ptz_cmd);

  } else if (!strcmp(cmd.cmd, "image_focus_far")) {
    ptz_cmd.cmd = NF_PTZ_CMD_FOCUS_FAR;
    ptz_cmd.params[0] = DEFAULT_POSITION_STEP;
    cmd.result = nf_ptz_cmd(&ptz_cmd);

    ptz_cmd.params[0] = 0;
    ptz_cmd.cmd = NF_PTZ_CMD_STOP;
    nf_ptz_cmd(&ptz_cmd);

  }
#ifdef NF_IPCAM_EXPOSURE_ONVIF_DC_IRIS_CAL
  else if(!strcmp(cmd.cmd, "exposure_iris_cal")){
    nf_ipcam_set_dc_iris_calibration(cmd.ch, compatibility_calibration_cb, &currstate, NULL);
    cmd.result = BTN_CMD_STATE_HOME_STATUS_END_SUCCESS;
  }
#endif
  else {
    cmd.result = BTN_CMD_STATE_CMD_READY;
  }

#if 0
  if (timeout > 30) {
    currstate = BTN_CMD_STATE_CMD_READY;
    flag = BTN_CMD_FLAG_IN_ACTION_NONE;
    timeout = 0;
  }

  if (flag == BTN_CMD_FLAG_IN_ACTION_NONE && currstate == BTN_CMD_STATE_CMD_READY) {
    if (!strcmp(cmd.cmd, "image_focus_one_push")){
      flag = BTN_CMD_FLAG_IN_ACTION_ONEPUSH;
      nf_ipcam_set_oneshot(cmd.ch, compatibility_onepush_cb, &currstate, NULL);
      cmd.result = BTN_CMD_STATE_CMD_PENDING;
    } else if (!strcmp(cmd.cmd, "image_focus_home")) {
      flag = BTN_CMD_FLAG_IN_ACTION_HOME;
      nf_ipcam_set_lens_default(cmd.ch, compatibility_home_cb, &currstate, NULL);
      cmd.result = BTN_CMD_STATE_CMD_PENDING;
    }else if (!strcmp(cmd.cmd, "image_focus_near")) {
      flag = BTN_CMD_FLAG_IN_ACTION_FOCUSING;
      ptz_cmd.cmd = NF_PTZ_CMD_FOCUS_NEAR;
      ptz_cmd.params[0] = DEFAULT_POSITION_STEP;
      cmd.result = nf_ptz_cmd(&ptz_cmd);

      ptz_cmd.params[0] = 0;
      ptz_cmd.cmd = NF_PTZ_CMD_STOP;
      nf_ptz_cmd(&ptz_cmd);

      flag = BTN_CMD_FLAG_IN_ACTION_NONE;

    } else if (!strcmp(cmd.cmd, "image_focus_far")) {
      flag = BTN_CMD_FLAG_IN_ACTION_FOCUSING;
      ptz_cmd.cmd = NF_PTZ_CMD_FOCUS_FAR;
      ptz_cmd.params[0] = DEFAULT_POSITION_STEP;
      cmd.result = nf_ptz_cmd(&ptz_cmd);

      ptz_cmd.params[0] = 0;
      ptz_cmd.cmd = NF_PTZ_CMD_STOP;
      nf_ptz_cmd(&ptz_cmd);

      flag = BTN_CMD_FLAG_IN_ACTION_NONE;
    } else {
      cmd.result = BTN_CMD_STATE_CMD_READY;
    }
  } else {
    cmd.result = currstate;

    timeout++;
    switch ( currstate ) {
    case BTN_CMD_STATE_CMD_READY:
      flag = BTN_CMD_FLAG_IN_ACTION_NONE;
      timeout = 0;
      break;
    case BTN_CMD_STATE_CMD_SUCCESS:
      flag = BTN_CMD_FLAG_IN_ACTION_NONE;
      currstate = BTN_CMD_STATE_CMD_READY;
      timeout = 0;
      break;
    case BTN_CMD_STATE_CMD_BEGIN:
      break;
    case BTN_CMD_STATE_CMD_PENDING:
      break;
    case BTN_CMD_STATE_CMD_FAILED_REQ:
      flag = BTN_CMD_FLAG_IN_ACTION_NONE;
      currstate = BTN_CMD_STATE_CMD_READY;
      timeout = 0;
      break;
    case BTN_CMD_STATE_CMD_TIMEOUT:
      flag = BTN_CMD_FLAG_IN_ACTION_NONE;
      currstate = BTN_CMD_STATE_CMD_READY;
      timeout = 0;
      break;
    default:
      break;
    }
  }
#endif
  memcpy( packet.data, &cmd, sizeof(WEBBASE_CAM_COMPATIBILITY_BUTTON_CMD) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAMCOMPATIBILITY_BUTTON_CMD, sizeof(WEBBASE_CAM_COMPATIBILITY_BUTTON_CMD)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_compatibility_copy_setting_info(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_CAM_COMPATIBILITY_COPY_SETTING_INFO cp_info;
  WEBBASE_PACKET         packet;
  guint packet_len, ch, i;
  NFIPCamModelInfo model;
  gchar curr_model[64], curr_swver[128];

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_COMPATIBILITY_COPY_SETTING_INFO);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &cp_info, packet.data, sizeof(WEBBASE_CAM_COMPATIBILITY_COPY_SETTING_INFO) );
  memset(&curr_model, 0x00, sizeof(curr_model));

  ch = cp_info.ch;

  if (ch < 0 || NUM_ACTIVE_CH < ch)
    return WEBBASE_ERR_RET_INTERNAL;

  if (nf_ipcam_get_model_info(ch, &model, NULL) == IPCAM_SETUP_RTN_DONE) {
    snprintf(curr_model, sizeof(curr_model), model.name);
    snprintf(curr_swver, sizeof(curr_model), model.swver);
  }
  else
    return WEBBASE_ERR_RET_INTERNAL;

  cp_info.ch_cnt = NUM_ACTIVE_CH;

  for(i = 0; i < NUM_ACTIVE_CH; i++ ) {
    if (nf_ipcam_get_model_info(i, &model, NULL) == IPCAM_SETUP_RTN_DONE) {
      snprintf(cp_info.model[i], sizeof(char) * 64, model.name);
      snprintf(cp_info.swver[i], sizeof(char) * 128, model.swver);
      if ( (strcmp(curr_model, model.name) == 0) && (strcmp(curr_swver, model.swver) == 0) )
        cp_info.enable[i] = TRUE;
      else
        cp_info.enable[i] = FALSE;
    }
    else {
      snprintf(cp_info.model[i], sizeof(char) * 64, "Not connected");
      cp_info.enable[i] = FALSE;
    }
  }

  memcpy( packet.data, &cp_info, sizeof(WEBBASE_CAM_COMPATIBILITY_COPY_SETTING_INFO) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAMCOMPATIBILITY_COPY_SETTING_INFO, sizeof(WEBBASE_CAM_COMPATIBILITY_COPY_SETTING_INFO)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_poe_control(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {

  WEBBASE_PACKET     packet;
  WEBBASE_POE_GET    poe;
  guint packet_len;
  guint poe_api;
  guint poe_db = 0;
  gchar buf[128];
  int ch;



#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(poe);

  memset( &ch, 0x00, sizeof(poe) );
  for(ch = 0; ch < WEB_NUM_VIDEO_CH; ch++) {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.C%d.poe_on_off", ch);
    if(nf_sysdb_get_bool(buf))
      poe.poe_bit |= (1 << ch);
    else
      poe.poe_bit &= ~(1 << ch);
  }

// made to comment for IPX M4 build... fix me.
// #ifndef SCM_POE_ONOFF_NOT_DEFINED
//   poe_api = nf_live_get_poe_port_status();
// #endif

  memcpy( packet.data, &poe, sizeof(poe) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_POE_CONTROL, sizeof(poe)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif

  return WEBBASE_ERR_RET_SUCCESS;
}
int webbase_packet_set_poe_control(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_POE_CONTROL poe;
  WEBBASE_PACKET     packet;
  WEBBASE_HEADER    header;

  guint packet_len;
  gchar buf[128];
  gint act = 2;
  int scm_success;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(poe);

  memcpy(&packet, buff_rcv, packet_len );
  memcpy(&poe, packet.data, sizeof(poe));

#ifndef SCM_POE_ONOFF_NOT_DEFINED
  scm_success = scm_set_ipcam_poe_onoff(poe.port, poe.is_on);
#endif

  if(scm_success == -1) {
    poe.is_fail = 0;
  }
  else {
    poe.is_fail = 1;
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.C%d.poe_on_off", poe.port);
    nf_sysdb_set_bool(buf, poe.is_on);
  }

  memcpy(packet.data, &poe, sizeof(poe));

  if ((nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_POE_CONTROL, sizeof(poe)) != WEBBASE_ERR_RET_SUCCESS))
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;

}

#endif // DVR_TYPE == DVR_TYPE_NVR

int webbase_packet_get_cam_ptzpreset(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_PTZPRESET       ptz_preset[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET          packet;
  int ch, j;
  int write_len;
  gchar buf[128];
  guint packet_len;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(ptz_preset);
  memset( &ptz_preset, 0x00, sizeof(ptz_preset) );

#if WEB_FEAT_USE_PTZPRESET
  for(ch=0;ch<WEB_NUM_VIDEO_CH;ch++)
  {
    ptz_preset[ch].ch = ch;

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.ptz.P%d.preset.PCNT", ch);
    ptz_preset[ch].pcnt = nf_sysdb_get_uint(buf);

    for( j=0 ; j < 16 ; j++ ) {
      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "cam.ptz.P%d.preset.P%d.number", ch, j);
      ptz_preset[ch].number[j] = nf_sysdb_get_uint(buf);

      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "cam.ptz.P%d.preset.P%d.name", ch, j);
      snprintf(ptz_preset[ch].name[j], sizeof(ptz_preset[ch].name[j]),
          "%s", nf_sysdb_get_str_nocopy(buf));

#ifdef __DEBUG_WEB_CAM
      g_message("ptz_preset [%d][%d] num[%d] name[%s]",
          ch, j, ptz_preset[ch].number[j], ptz_preset[ch].name[j]);
#endif
    }
  }
#endif //WEB_FEAT_USE_PTZPRESET
  memcpy( packet.data, &ptz_preset, sizeof(ptz_preset) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAM_PTZPRESET, sizeof(ptz_preset)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

/*
 * =====================================
 * CAMERA PRIV MASK
 * =====================================
 */
#if WEB_FEAT_USE_PRIVACY_MASK == 1
int webbase_packet_get_cam_privmask_profile(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_PRIVMASK_PROFILE  privmask_profile[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET	        packet;
#if defined(_ANF4G_0412D) || defined(_ANF4G_0824D) || defined(_ANF4G_1648D) || \
  defined(_ATM4G_1648D) || defined(_ATM4G_0824D) || defined(_ATM4G_0412D) || \
  defined(_UTM4G_1624D) || defined(_UTM4G_0812D) || defined(_UTM4G_0406D)
  NF_VIDEO_PM pm_profile;
#endif

  guint packet_len;
  guint write_len;
  gchar buf[256];
  int ch;
  int ret;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(privmask_profile);
  memset(&privmask_profile, 0x00, sizeof(privmask_profile));

  for(ch=0;ch<WEB_NUM_VIDEO_CH;ch++)
  {
#if defined(_ANF4G_0412D) || defined(_ANF4G_0824D) || defined(_ANF4G_1648D) || \
  defined(_ATM4G_1648D) || defined(_ATM4G_0824D) || defined(_ATM4G_0412D) || \
  defined(_UTM4G_1624D) || defined(_UTM4G_0812D) || defined(_UTM4G_0406D)
    nf_live_get_pm_cell_block_size(ch, &pm_profile);

    privmask_profile[ch].ch = ch;
    privmask_profile[ch].is_support = pm_profile.is_support;
    privmask_profile[ch].block_width = pm_profile.block_width;
    privmask_profile[ch].block_height = pm_profile.block_height;
    privmask_profile[ch].area_num = pm_profile.area_num;

#else
    nf_ipcam_get_privacy_mask_profile(ch, &privmask_profile[ch]);
#endif
  }

  memcpy( packet.data, &privmask_profile, sizeof(privmask_profile) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAM_PRIVMASK_PROFILE, sizeof(privmask_profile)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_cam_privmask_act(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_PRIVMASK_ACT   privmask_act;
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  int i;
  char buf[128];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_PRIVMASK_ACT);

  memset( &privmask_act, 0, sizeof(WEBBASE_CAM_PRIVMASK_ACT) );
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &privmask_act, packet.data, sizeof(WEBBASE_CAM_PRIVMASK_ACT) );

  for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.privacy.P%d.act", i);
    nf_sysdb_set_bool(buf, privmask_act.act[i]);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.privacy.P%d.color", i);
    nf_sysdb_set_uint(buf, privmask_act.maskcolor[i]);
  }

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_PRIVMASK_ACT, sizeof(WEBBASE_CAM_PRIVMASK_ACT)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_cam_privmask_act(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_PRIVMASK_ACT    privmask_act;
  WEBBASE_PACKET	    packet;
  guint packet_len;
  guint write_len;
  int i;

  char buf[128];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_PRIVMASK_ACT);
  memset(&privmask_act, 0x00, sizeof(WEBBASE_CAM_PRIVMASK_ACT));

  memcpy( &packet, buff_rcv, sizeof(WEBBASE_HEADER) + sizeof(unsigned char) );

  for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.privacy.P%d.act", i);
    privmask_act.act[i] = nf_sysdb_get_bool(buf);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.privacy.P%d.color", i);
    privmask_act.maskcolor[i] = nf_sysdb_get_uint(buf);
  }

  memcpy( packet.data, &privmask_act, sizeof(WEBBASE_CAM_PRIVMASK_ACT) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAM_PRIVMASK_ACT, sizeof(WEBBASE_CAM_PRIVMASK_ACT)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;

}

  int
webbase_packet_set_cam_privmask(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_PRIVMASK	privmask[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET	   packet;
  guint packet_len;
  guint write_len;
  int i, ch;
  char buf[128];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(privmask);

  memset( &privmask, 0, sizeof(privmask));
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &privmask, packet.data, sizeof(privmask));

  for( ch=0 ;  ch < WEB_NUM_VIDEO_CH ; ch ++ ) {
    for( i=0 ; i < WEB_MAX_PRIV_MASK ; i++ ) {
      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "cam.privacy.P%d.area.ACNT", ch);
      nf_sysdb_set_uint(buf, privmask[ch].rectCnt);

      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "cam.privacy.P%d.area.A%d.sx", ch, i);
      nf_sysdb_set_int(buf, privmask[ch].rect[i].x1);

      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "cam.privacy.P%d.area.A%d.sy", ch, i);
      nf_sysdb_set_int(buf, privmask[ch].rect[i].y1);

      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "cam.privacy.P%d.area.A%d.ex", ch, i);
      nf_sysdb_set_int(buf, privmask[ch].rect[i].x2);

      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "cam.privacy.P%d.area.A%d.ey", ch, i);
      nf_sysdb_set_int(buf, privmask[ch].rect[i].y2);
    }
  }

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_PRIVMASK, sizeof(privmask)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

  int
webbase_packet_get_cam_privmask(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_PRIVMASK	    privmask[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET	    packet;
  guint packet_len;
  guint write_len;
  int i, ch;

  char buf[128];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(privmask);
  memset(&privmask, 0x00, sizeof(privmask));

  for( ch=0 ;  ch < WEB_NUM_VIDEO_CH ; ch ++ ) {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.privacy.P%d.area.ACNT", ch);
    privmask[ch].rectCnt = nf_sysdb_get_uint(buf);

    for( i=0 ; i < WEB_MAX_PRIV_MASK ; i++ ) {
      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "cam.privacy.P%d.area.A%d.sx", ch, i);
      privmask[ch].rect[i].x1 = nf_sysdb_get_int(buf);

      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "cam.privacy.P%d.area.A%d.sy", ch, i);
      privmask[ch].rect[i].y1 = nf_sysdb_get_int(buf);

      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "cam.privacy.P%d.area.A%d.ex", ch, i);
      privmask[ch].rect[i].x2 = nf_sysdb_get_int(buf);

      memset(buf, 0, sizeof(buf));
      snprintf(buf, sizeof(buf), "cam.privacy.P%d.area.A%d.ey", ch, i);
      privmask[ch].rect[i].y2 = nf_sysdb_get_int(buf);

#ifdef __DEBUG_WEB_CAM
      g_message("rect[%d] x1=%d", i, privmask[ch].rect[i].x1);
      g_message("rect[%d] y1=%d", i, privmask[ch].rect[i].y1);
      g_message("rect[%d] x2=%d", i, privmask[ch].rect[i].x2);
      g_message("rect[%d] y2=%d", i, privmask[ch].rect[i].y2);
#endif
    }
  }

  memcpy( packet.data, &privmask, sizeof(privmask) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAM_PRIVMASK, sizeof(privmask)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;

}

#endif // WEB_FEAT_USE_PRIVACY_MASK == 1

int webbase_packet_get_cam_tamper_detection(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_TAMPER_DETECTION     tamper;
  WEBBASE_PACKET     packet;
  guint packet_len;
  gint  ch;
  gint i;
  gchar buf[1200];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_TAMPER_DETECTION);
  memset( &tamper, 0x00, sizeof(WEBBASE_CAM_TAMPER_DETECTION) );

  memcpy( &packet, buff_rcv, sizeof(WEBBASE_HEADER) + sizeof(gint) );
  memcpy( &ch, packet.data, sizeof(gint) );

  tamper.ch = ch;

  //cameratitle.cam_usenum = nf_sysdb_get_bool("cam.SHOW");
#if WEB_MODEL_TYPE == UTM2G
  for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
    memset(buf, 0x00, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.tamper.P%d.rebl_act", i);
    tamper.act_ch[i] = nf_sysdb_get_bool(buf);
    memset(buf, 0x00, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_mark", i);
    tamper.mark_ch[i] = nf_sysdb_get_bool(buf);
  }
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.rebl_time_start", ch);
  tamper.rebl_time_start = nf_sysdb_get_uint(buf);

  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.rebl_time_end", ch);
  tamper.rebl_time_end = nf_sysdb_get_uint(buf);

  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_level_d", ch);
  tamper.redirect_level_d = nf_sysdb_get_uint(buf);

  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_level_n", ch);
  tamper.redirect_level_n = nf_sysdb_get_uint(buf);
#else
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.rebl_area", ch);
  snprintf(tamper.rebl_area, sizeof(tamper.rebl_area),"%s", nf_sysdb_get_str_nocopy(buf));
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.rebl_act", ch);
  tamper.rebl_act = nf_sysdb_get_bool(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.rebl_time_start", ch);
  tamper.rebl_time_start = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.rebl_time_end", ch);
  tamper.rebl_time_end = nf_sysdb_get_uint(buf);

  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_mark", ch);
  tamper.redirect_mark = nf_sysdb_get_bool(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_level_d", ch);
  tamper.redirect_level_d = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_level_n", ch);
  tamper.redirect_level_n = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_spatial_d", ch);
  tamper.redirect_spatial_d = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_spatial_n", ch);
  tamper.redirect_spatial_n = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_temporal_d", ch);
  tamper.redirect_temporal_d = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_temporal_n", ch);
  tamper.redirect_temporal_n = nf_sysdb_get_uint(buf);

  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_mark", ch);
  tamper.blockage_mark = nf_sysdb_get_bool(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_level_d", ch);
  tamper.blockage_level_d = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_level_n", ch);
  tamper.blockage_level_n = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_spatial_d", ch);
  tamper.blockage_spatial_d = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_spatial_n", ch);
  tamper.blockage_spatial_n = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_temporal_d", ch);
  tamper.blockage_temporal_d = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_temporal_n", ch);
  tamper.blockage_temporal_n = nf_sysdb_get_uint(buf);

  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_act", ch);
  tamper.defocus_act = nf_sysdb_get_bool(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_time_start", ch);
  tamper.defocus_time_start = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_time_end", ch);
  tamper.defocus_time_end = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_mark", ch);
  tamper.defocus_mark = nf_sysdb_get_bool(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_level_d", ch);
  tamper.defocus_level_d = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_level_n", ch);
  tamper.defocus_level_n = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_spatial_d", ch);
  tamper.defocus_spatial_d = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_spatial_n", ch);
  tamper.defocus_spatial_n = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_temporal_d", ch);
  tamper.defocus_temporal_d = nf_sysdb_get_uint(buf);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_temporal_n", ch);
  tamper.defocus_temporal_n = nf_sysdb_get_uint(buf);
#endif
  memcpy( packet.data, &tamper, sizeof(WEBBASE_CAM_TAMPER_DETECTION) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAM_TAMPER_DETECTION, sizeof(WEBBASE_CAM_TAMPER_DETECTION)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_cam_tamper_detection(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_CAM_TAMPER_DETECTION     tamper;
  WEBBASE_PACKET         packet;
  guint packet_len, ch;
  gchar buf[1200];
  gint i;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_TAMPER_DETECTION);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &tamper, packet.data, sizeof(WEBBASE_CAM_TAMPER_DETECTION) );

  ch = tamper.ch;

  //cameratitle.cam_usenum = nf_sysdb_get_bool("cam.SHOW");
#if WEB_MODEL_TYPE == UTM2G
  for( i=0 ; i < WEB_NUM_VIDEO_CH ; i++ ) {
    memset(&buf, 0x00, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.tamper.P%d.rebl_act", i);
    nf_sysdb_set_bool(buf, tamper.act_ch[i]);
    memset(&buf, 0x00, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_mark", i);
    nf_sysdb_set_bool(buf, tamper.mark_ch[i]);
  }
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.rebl_time_start", ch);
  nf_sysdb_set_uint(buf, tamper.rebl_time_start);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.rebl_time_end", ch);
  nf_sysdb_set_uint(buf, tamper.rebl_time_end);

  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_level_d", ch);
  nf_sysdb_set_uint(buf, tamper.redirect_level_d);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_level_d", ch);
  nf_sysdb_set_uint(buf, tamper.redirect_level_d);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_level_d", ch);
  nf_sysdb_set_uint(buf, tamper.redirect_level_d);

  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_level_n", ch);
  nf_sysdb_set_uint(buf, tamper.redirect_level_n);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_level_n", ch);
  nf_sysdb_set_uint(buf, tamper.redirect_level_n);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_level_n", ch);
  nf_sysdb_set_uint(buf, tamper.redirect_level_n);

#else
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.rebl_area", ch);
  nf_sysdb_set_str(buf, tamper.rebl_area);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.rebl_act", ch);
  nf_sysdb_set_bool(buf, tamper.rebl_act);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.rebl_time_start", ch);
  nf_sysdb_set_uint(buf, tamper.rebl_time_start);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.rebl_time_end", ch);
  nf_sysdb_set_uint(buf, tamper.rebl_time_end);

  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_mark", ch);
  nf_sysdb_set_bool(buf, tamper.redirect_mark);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_level_d", ch);
  nf_sysdb_set_uint(buf, tamper.redirect_level_d);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_level_n", ch);
  nf_sysdb_set_uint(buf, tamper.redirect_level_n);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_spatial_d", ch);
  nf_sysdb_set_uint(buf, tamper.redirect_spatial_d);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_spatial_n", ch);
  nf_sysdb_set_uint(buf, tamper.redirect_spatial_n);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_temporal_d", ch);
  nf_sysdb_set_uint(buf, tamper.redirect_temporal_d);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.redirect_temporal_n", ch);
  nf_sysdb_set_uint(buf, tamper.redirect_temporal_n);

  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_mark", ch);
  nf_sysdb_set_bool(buf, tamper.blockage_mark);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_level_d", ch);
  nf_sysdb_set_uint(buf, tamper.blockage_level_d);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_level_n", ch);
  nf_sysdb_set_uint(buf, tamper.blockage_level_n);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_spatial_d", ch);
  nf_sysdb_set_uint(buf, tamper.blockage_spatial_d);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_spatial_n", ch);
  nf_sysdb_set_uint(buf, tamper.blockage_spatial_n);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_temporal_d", ch);
  nf_sysdb_set_uint(buf, tamper.blockage_temporal_d);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.blockage_temporal_n", ch);
  nf_sysdb_set_uint(buf, tamper.blockage_temporal_n);

  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_act", ch);
  nf_sysdb_set_bool(buf, tamper.defocus_act);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_time_start", ch);
  nf_sysdb_set_uint(buf, tamper.defocus_time_start);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_time_end", ch);
  nf_sysdb_set_uint(buf, tamper.defocus_time_end);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_mark", ch);
  nf_sysdb_set_bool(buf, tamper.defocus_mark);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_level_d", ch);
  nf_sysdb_set_uint(buf, tamper.defocus_level_d);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_level_n", ch);
  nf_sysdb_set_uint(buf, tamper.defocus_level_n);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_spatial_d", ch);
  nf_sysdb_set_uint(buf, tamper.defocus_spatial_d);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_spatial_n", ch);
  nf_sysdb_set_uint(buf, tamper.defocus_spatial_n);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_temporal_d", ch);
  nf_sysdb_set_uint(buf, tamper.defocus_temporal_d);
  memset(&buf, 0x00, sizeof(buf));
  snprintf(buf, sizeof(buf), "cam.tamper.P%d.defocus_temporal_n", ch);
  nf_sysdb_set_uint(buf, tamper.defocus_temporal_n);
#endif

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_TAMPER_DETECTION, sizeof(WEBBASE_CAM_TAMPER_DETECTION)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

#if WEB_FEAT_OPENMODE == 1
/////////////////////////////////////////////////////////////////////
//////////////////////// install mode ///////////////////////////////
/////////////////////////////////////////////////////////////////////
int webbase_packet_set_cam_instmode(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_PACKET packet;
  guint packet_len;
  bool data;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(int);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &data, packet.data, sizeof(int) );
  nf_sysdb_set_bool("cam.install.mode", data);

  if(data == TRUE) {
    nf_ipcam_opmode_change();
  }

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_INSTALLMODE, sizeof(int)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_get_cam_instmode(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  int data;
  WEBBASE_PACKET packet;
  guint packet_len;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(int);
  data = nf_sysdb_get_bool("cam.install.mode");
  memcpy( packet.data, &data, sizeof(int) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAM_INSTALLMODE, sizeof(int)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

/////////////////////////////////////////////////////////////////////
//////////////////////// open mode //////////////////////////////////
/////////////////////////////////////////////////////////////////////
  int
webbase_packet_set_cam_openmode(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEB_CAMERA_OPENMODE openmode[16];
  WEBBASE_PACKET packet;
  guint packet_len, i, tempIp;
  char buf[128];

  packet_len = sizeof(WEBBASE_HEADER) + ( sizeof(WEB_CAMERA_OPENMODE) * 16);
  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &openmode, packet.data, sizeof(WEB_CAMERA_OPENMODE) * 16 );

  for (i = 0; i < WEB_NUM_VIDEO_CH; i += 1) {
    if (strlen(openmode[i].id) > 0 && strlen(openmode[i].pwd) > 0) {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.logininfo.L%d.id", i);
    nf_sysdb_set_str(buf, openmode[i].id);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.logininfo.L%d.pwd", i);
    nf_sysdb_set_str(buf, openmode[i].pwd);
    }

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.logininfo.L%d.hostname", i);
    nf_sysdb_set_str(buf, openmode[i].hostname);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.logininfo.L%d.http_port", i);
    nf_sysdb_set_uint(buf, openmode[i].http_port);
  }

  memcpy( packet.data, &openmode, sizeof(WEB_CAMERA_OPENMODE) * 16 );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_OPENMODE, sizeof(WEB_CAMERA_OPENMODE) * 16) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

  int
webbase_packet_get_cam_openmode(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEB_CAMERA_OPENMODE openmode[16];
  WEBBASE_PACKET packet;
  struct sockaddr_in  addr;
  guint packet_len, i;
  char buf[128];

  packet_len = sizeof(WEBBASE_HEADER) + ( sizeof(WEB_CAMERA_OPENMODE) * 16 );
  //g_message("===========================");
  //g_message("===========================");
  //g_message("===========================");
  //g_message("%s IN", __FUNCTION__);



  for (i = 0; i < WEB_NUM_VIDEO_CH; i += 1) {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.logininfo.L%d.id", i);
    snprintf(openmode[i].id, sizeof(openmode[i].id), nf_sysdb_get_str_nocopy(buf));
    //g_message(" id : %s", openmode[i].id);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.logininfo.L%d.pwd", i);
    snprintf(openmode[i].pwd, sizeof(openmode[i].pwd), nf_sysdb_get_str_nocopy(buf));
    //g_message(" pwd : %s", openmode[i].pwd);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.logininfo.L%d.hostname", i);
    snprintf(openmode[i].hostname, sizeof(openmode[i].hostname), nf_sysdb_get_str_nocopy(buf));
    //g_message(" hostname : %s", openmode[i].hostname);

    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.logininfo.L%d.http_port", i);
    openmode[i].http_port = nf_sysdb_get_uint(buf);
    //g_message(" http_port : %d", openmode[i].http_port);

  }
  //g_message("===========================");
  //g_message("===========================");
  //g_message("===========================");
  memcpy( packet.data, &openmode, sizeof(WEB_CAMERA_OPENMODE) * 16 );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAM_OPENMODE, sizeof(WEB_CAMERA_OPENMODE) * 16) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

/////////////////////////////////////////////////////////////////////

  static void
_dump_hex(void *ptr, int size)
{
#define cols 16

  int hexline, hexcol, i;
  unsigned char *b = ptr;
  int row = size / cols + 1;

  g_message("====== api2 hex ========");

  for( i=0, hexline = 0 ; hexline < row ; hexline++ ) {
    for( hexcol = 0 ; hexcol < cols ; hexcol++ , i++ ) {
      if( hexcol % 4 == 0 ) {
        printf(" |");
      }
      printf(" %02x", b[i]);
    }
    printf(" |\n");
  }

  g_message("====== api2 hex ========");
}

////// API end //////

  static int
openmode_get_chlist(gchar *data, int size)
{
  gchar *ptr;
  NFOpenmodeDeviceList *dlist = NULL;
  NFOpenmodeCamInfo *info = NULL;

  gint i;

  dlist = nf_openmode_get_ch_list();
  if (dlist == 0) return -1;

  info = dlist->head;
  if (info == 0) return -1;

  ptr = data;

  memcpy(ptr, dlist, sizeof(WEBBASE_OpenmodeDeviceListInfo));
  g_message("assigned_cnt    [%d]", dlist->assigned_cnt);
  g_message("entry_cnt       [%d]", dlist->entry_cnt);
  g_message("recognized_cnt  [%d]", dlist->recognized_cnt);
  g_message("setup_needed_cnt[%d]", dlist->setup_needed_cnt);
#ifdef API2DEBUG
    //_dump_hex(ptr, 32);
#endif

  ptr += sizeof(WEBBASE_OpenmodeDeviceListInfo);

  for( i=0 ; i < dlist->entry_cnt ; i++ ) {
    memcpy(ptr, info, sizeof(WEBBASE_OpenmodeCamInfo));
    //ptr = info;
#ifdef API2DEBUG
    //_dump_hex(ptr, 312);
#endif
    ptr += sizeof(WEBBASE_OpenmodeCamInfo);

    info = info->next;
  }

  return sizeof(WEBBASE_OpenmodeDeviceListInfo) + (dlist->entry_cnt * sizeof(WEBBASE_OpenmodeCamInfo));
}

  static int
openmode_get_list(gchar *data, int size)
{
  gchar *ptr;
  NFOpenmodeDeviceList *dlist = NULL;
  NFOpenmodeCamInfo *info = NULL;

  gint i;

  dlist = nf_openmode_get_list();
  if (dlist == 0) return -1;

  info = dlist->head;
  if (info == 0) return -1;

  ptr = data;

  memcpy(ptr, dlist, sizeof(WEBBASE_OpenmodeDeviceListInfo));
  g_message("assigned_cnt    [%d]", dlist->assigned_cnt);
  g_message("entry_cnt       [%d]", dlist->entry_cnt);
  g_message("recognized_cnt  [%d]", dlist->recognized_cnt);
  g_message("setup_needed_cnt[%d]", dlist->setup_needed_cnt);
#ifdef API2DEBUG
    //_dump_hex(ptr, 32);
#endif

  ptr += sizeof(WEBBASE_OpenmodeDeviceListInfo);

  for( i=0 ; i < dlist->entry_cnt ; i++ ) {
    memcpy(ptr, info, sizeof(WEBBASE_OpenmodeCamInfo));
    //ptr = info;
#ifdef API2DEBUG
    //_dump_hex(ptr, 312);
#endif
    ptr += sizeof(WEBBASE_OpenmodeCamInfo);

    info = info->next;
  }

  return sizeof(WEBBASE_OpenmodeDeviceListInfo) + (dlist->entry_cnt * sizeof(WEBBASE_OpenmodeCamInfo));
}

//////////////////////////////////////////////////////////////////
  int
webbase_packet_get_cam_openmode_chlist(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_OpenmodeDeviceList cam_openmode_list;
  WEBBASE_PACKET     packet;
  guint packet_len;
  guint data_len;

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif

  // for initialize current list.
  nf_openmode_init_detection_list();
  data_len = openmode_get_chlist(packet.data, WEBBASE_DATA_BUFF);

  packet_len = sizeof(WEBBASE_HEADER) + data_len;

#ifdef __DEBUG_WEB_CAM
  g_message("openmode list data_len %d", data_len);
#endif
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAM_OPENMODE_CH_LIST, data_len) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_get_cam_openmode_list(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_OpenmodeDeviceList cam_openmode_list;
  WEBBASE_PACKET     packet;
  guint packet_len;
  guint data_len;

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  data_len = openmode_get_list(packet.data, WEBBASE_DATA_BUFF);

  packet_len = sizeof(WEBBASE_HEADER) + data_len;

#ifdef __DEBUG_WEB_CAM
  g_message("openmode list data_len %d", data_len);
#endif
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAM_OPENMODE_LIST, data_len) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_set_cam_openmode_stop_streaming(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_PACKET     packet;
  guint packet_len;
  int ret;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(int);

  ret = scm_enter_openmode_install();

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN2", __FUNCTION__);
#endif

  memcpy( packet.data, &ret, sizeof(int) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_OPENMODE_STOP_STREAMING, sizeof(int)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_set_cam_openmode_cancel(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_PACKET     packet;
  guint packet_len;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + 0;

  g_message("===========================");
  g_message("===========================");
  g_message("===========================");
  g_message("%s IN", __FUNCTION__);
  g_message(" nf_openmode_cancel");
  nf_openmode_cancel();
  g_message("===========================");
  g_message("===========================");
  g_message("===========================");

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN2", __FUNCTION__);
#endif
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_OPENMODE_CANCEL, 0) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_set_cam_openmode_apply(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_PACKET     packet;
  guint packet_len;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + 0;
  g_message("===========================");
  g_message("===========================");
  g_message("===========================");
  g_message("%s IN", __FUNCTION__);
  g_message(" nf_openmode_apply");
  nf_openmode_apply();
  g_message("===========================");
  g_message("===========================");
  g_message("===========================");
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN2", __FUNCTION__);
#endif
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_OPENMODE_APPLY, 0) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_set_cam_openmode_finalize_installation(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_PACKET     packet;
  guint packet_len;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + 0;

  g_message("===========================");
  g_message("===========================");
  g_message("===========================");
  g_message("%s IN", __FUNCTION__);
  g_message(" nf_openmode_finalize_installation");
  scm_leave_openmode_install();
  //nf_openmode_finalize_installation();
  g_message("===========================");
  g_message("===========================");
  g_message("===========================");

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN2", __FUNCTION__);
#endif
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_OPENMODE_FINALIZE_INSTALLATION, 0) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_set_cam_openmode_scan_camera(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_PACKET packet;
  guint packet_len;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif

  packet_len = sizeof(WEBBASE_HEADER) + 0;

  nf_openmode_scan_camera();

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN2", __FUNCTION__);
#endif
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_OPENMODE_SCAN_CAMERA, 0) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_set_cam_add_device_manual(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEB_CAMERA_OPENMODE_API_PARAM param;
  WEBBASE_PACKET packet;
  guint packet_len;
  #ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEB_CAMERA_OPENMODE_API_PARAM);
  memcpy( &packet, buff_rcv, (size_t)packet_len );
  memcpy( &param, packet.data, sizeof(WEB_CAMERA_OPENMODE_API_PARAM) );

  g_message("===========================");
  g_message("===========================");
  g_message("===========================");
  g_message("%s IN", __FUNCTION__);
  g_message(" host : %s", param.host);
  g_message(" port : %d", param.port);
  nf_openmode_add_device_manual(param.host, param.port);
  g_message("===========================");
  g_message("===========================");
  g_message("===========================");


#ifdef __DEBUG_WEB_CAM
  g_message("%s IN2", __FUNCTION__);
#endif
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_OPENMODE_ADD_DEVICE_MANUAL, sizeof(WEB_CAMERA_OPENMODE_API_PARAM)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_set_cam_openmode_change_password(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEB_CAMERA_OPENMODE_API_PARAM param;
  WEBBASE_PACKET     packet;
  guint packet_len;
  int ret;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEB_CAMERA_OPENMODE_API_PARAM);
  memcpy( &packet, buff_rcv, (size_t)packet_len );
  memcpy( &param, packet.data, sizeof(WEB_CAMERA_OPENMODE_API_PARAM) );

  g_message("===========================");
  g_message("===========================");
  g_message("===========================");
  g_message("%s IN", __FUNCTION__);
  g_message(" index : %d", param.index);
  g_message(" p : %s", param.p);
  scm_openmode_change_pw(param.index, param.p, IRPL_OPENMODE_CHANGE_PW);
  g_message("===========================");
  g_message("===========================");
  g_message("===========================");

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN2", __FUNCTION__);
#endif
  memcpy( packet.data, &param, sizeof(WEB_CAMERA_OPENMODE_API_PARAM));
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_OPENMODE_CHANGE_PASSWORD, sizeof(WEB_CAMERA_OPENMODE_API_PARAM)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_set_cam_openmode_set_login_info(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEB_CAMERA_OPENMODE_API_PARAM param;
  WEBBASE_PACKET     packet;
  guint packet_len;
  int ret;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEB_CAMERA_OPENMODE_API_PARAM);
  memcpy( &packet, buff_rcv, (size_t)packet_len );
  memcpy( &param, packet.data, sizeof(WEB_CAMERA_OPENMODE_API_PARAM) );

  g_message("===========================");
  g_message("===========================");
  g_message("===========================");
  g_message("%s IN", __FUNCTION__);
  g_message(" index : %d", param.index);
  g_message(" u : %s", param.u);
  g_message(" p : %s", param.p);
  param.result = (int)nf_openmode_set_login_info(param.index, param.u, param.p);
  g_message("===========================");
  g_message("===========================");
  g_message("===========================");

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN2", __FUNCTION__);
#endif
  memcpy( packet.data, &param, sizeof(WEB_CAMERA_OPENMODE_API_PARAM));
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_OPENMODE_SET_LOGIN_INFO, sizeof(WEB_CAMERA_OPENMODE_API_PARAM)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_set_cam_openmode_request_ip_assign(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEB_CAMERA_OPENMODE_NETWORK_INFO network_info;
  NFOpenmodeSetupNetwork info;
  WEBBASE_PACKET     packet;
  guint packet_len;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEB_CAMERA_OPENMODE_NETWORK_INFO);
  memcpy( &packet, buff_rcv, (size_t)packet_len );
  memcpy( &network_info, packet.data, sizeof(WEB_CAMERA_OPENMODE_NETWORK_INFO) );

  g_message("===========================");
  g_message("===========================");
  g_message("===========================");
  g_message("%s IN", __FUNCTION__);
  g_message(" index     : %d", network_info.index);
  g_message(" is_dhcp   : %d", network_info.is_dhcp);
  g_message(" ipaddr    : %s", network_info.ipaddr);
  g_message(" mask      : %s", network_info.mask);
  g_message(" gw        : %s", network_info.gw);
  g_message("===========================");
  g_message("===========================");
  g_message("===========================");

  // network_info.index
  info.is_dhcp  = network_info.is_dhcp;
  info.ipaddr   = ipStringToUint(network_info.ipaddr);
  info.mask     = ipStringToUint(network_info.mask);
  info.gw       = ipStringToUint(network_info.gw);
  info.dns1     = ipStringToUint(network_info.dns1);
  info.dns2     = ipStringToUint(network_info.dns2);

#if defined(IRPL_OPENMODE_IPSETUP)
  scm_openmode_ipsetup(network_info.index, &info, IRPL_OPENMODE_IPSETUP);
#endif

  g_message("===========================");
  g_message("%s IN", __FUNCTION__);
  g_message(" is_dhcp   : %d", network_info.is_dhcp);
  g_message(" ipaddr    : %u", info.ipaddr);
  g_message(" mask      : %u", info.mask);
  g_message(" gw        : %u", info.gw);
  g_message(" dns1      : %u", info.dns1);
  g_message(" dns2      : %u", info.dns2);
  g_message("===========================");

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN2", __FUNCTION__);
#endif
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_OPENMODE_REQUEST_IP_ASSIGN, sizeof(WEB_CAMERA_OPENMODE_NETWORK_INFO)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_set_cam_openmode_request_port_assign(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEB_CAMERA_OPENMODE_PORT_INFO port_info;
  NFOpenmodeSetupPorts info;
  WEBBASE_PACKET     packet;
  guint packet_len;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEB_CAMERA_OPENMODE_PORT_INFO);
  memcpy( &packet, buff_rcv, (size_t)packet_len );
  memcpy( &port_info, packet.data, sizeof(WEB_CAMERA_OPENMODE_PORT_INFO) );

  g_message("===========================");
  g_message("===========================");
  g_message("===========================");
  g_message("%s IN", __FUNCTION__);
  g_message(" index     : %d", port_info.index);
  g_message(" http_port : %d", port_info.http_port);
  g_message(" rtsp_port : %d", port_info.rtsp_port);
  g_message("===========================");
  g_message("===========================");
  g_message("===========================");

  info.http_port = port_info.http_port;
  info.rtsp_port = port_info.rtsp_port;

  scm_openmode_portsetup(port_info.index, &info, IRPL_OPENMODE_PORTSETUP);

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN2", __FUNCTION__);
#endif
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_OPENMODE_REQUEST_PORT_ASSIGN, sizeof(WEB_CAMERA_OPENMODE_PORT_INFO)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_set_cam_openmode_set_preview(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEB_CAMERA_OPENMODE_API_PARAM param;
  WEBBASE_PACKET     packet;
  guint packet_len;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEB_CAMERA_OPENMODE_API_PARAM);
  memcpy( &packet, buff_rcv, (size_t)packet_len );
  memcpy( &param, packet.data, sizeof(WEB_CAMERA_OPENMODE_API_PARAM) );

  g_message("===========================");
  g_message("===========================");
  g_message("===========================");
  g_message("%s IN", __FUNCTION__);
  g_message(" index : %d", param.index);
  nf_openmode_set_preview(param.index, 0);
  g_message("===========================");
  g_message("===========================");
  g_message("===========================");


#ifdef __DEBUG_WEB_CAM
  g_message("%s IN2", __FUNCTION__);
#endif
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_OPENMODE_SET_PREVIEW, sizeof(WEB_CAMERA_OPENMODE_API_PARAM)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
#ifdef __DEBUG_WEB_CAM
  g_message("%s OUT", __FUNCTION__);
#endif
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_set_cam_openmode_set_channel(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEB_CAMERA_OPENMODE_API_PARAM param;
  WEBBASE_PACKET     packet;
  guint packet_len;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEB_CAMERA_OPENMODE_API_PARAM);
  memcpy( &packet, buff_rcv, (size_t)packet_len );
  memcpy( &param, packet.data, sizeof(WEB_CAMERA_OPENMODE_API_PARAM) );

  g_message("===========================");
  g_message("===========================");
  g_message("===========================");
  g_message(" index : %d", param.index);
  g_message(" ch : %d", param.ch);
  if (param.ch == 256) param.ch = -1;
  nf_openmode_set_channel(param.index, param.ch);
  g_message("===========================");
  g_message("===========================");
  g_message("===========================");

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAM_OPENMODE_SET_CHANNEL, sizeof(WEB_CAMERA_OPENMODE_API_PARAM)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_get_cam_openmode_ping_test(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEB_PING_TEST param;
  WEBBASE_PACKET packet;
  guint packet_len;
  gint buff_len;

  char host[256 + 1];
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEB_PING_TEST);
  memcpy( &packet, buff_rcv, (size_t)packet_len );
  memcpy( &param, packet.data, sizeof(WEB_PING_TEST) );
  strncpy(host, param.data, 256);
  memset(param.data, 0x00, sizeof(char) * 4096 + 1);
  g_message("===========================");
  g_message(" host : %s", host);
  g_message(" buff : %s", param.data);
  g_message(" buff_len : %ld", sizeof(param.data));
  buff_len = sizeof(param.data);
  if (nf_netif_ping_test( host, param.data, &buff_len) ) {
    g_message("ping test success");
    g_message("-------------------------------------------");
    g_message("%s", param.data);
    g_message("-------------------------------------------");
  } else {
    g_message("ping test fail");
  }
  g_message("===========================");

  memcpy( packet.data, &param, sizeof(WEB_PING_TEST));
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAM_OPENMODE_PING_TEST, sizeof(WEB_PING_TEST)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

#endif // WEB_FEAT_OPENMODE == 1

  int
webbase_packet_set_cameradmva(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{

  WEBBASE_CAM_VAXML     cameradmva[WEB_NUM_VIDEO_CH];
  WEBBASE_PACKET         packet;
  int write_len;
  char buf[128];
  int ch;

  guint packet_len;
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(cameradmva);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &cameradmva, packet.data, sizeof(cameradmva) );

  #ifdef _SUPPORT_DMVA
  for( ch=0 ;  ch < WEB_NUM_VIDEO_CH ; ch ++ ) {
    if(strlen(cameradmva[ch].path) > 2){

      nf_ipcam_va_config_xml_import(cameradmva[ch].path,ch);
    }
  }

  for( ch=0 ;  ch < WEB_NUM_VIDEO_CH ; ch ++ ) {
    memset(buf, 0, sizeof(buf));
    snprintf(buf, sizeof(buf), "cam.vca.cfg.R%d.sched", ch);
    nf_sysdb_set_str(buf, cameradmva[ch].schedule);
  }
  #endif
  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_CAMDMVA, sizeof(WEBBASE_CAM_DMVA)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

  int
webbase_packet_get_cameradmva(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{

  WEBBASE_CAM_DMVA     cameradmva;
  WEBBASE_PACKET     packet;
  int i;
  int write_len;
  guint packet_len;

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_CAM_DMVA);

  memset( &cameradmva, 0x00, sizeof(WEBBASE_CAM_DMVA) );
#ifdef __DEBUG_WEB_CAM
  g_message("%s WEB_NUM_VIDEO_CH[%d]", __FUNCTION__, WEB_NUM_VIDEO_CH);
#endif
  #ifdef _SUPPORT_DMVA
  for(i=0;i<WEB_NUM_VIDEO_CH;i++)
  {
    char buf[128];
    char *cam_sched;
    snprintf(buf, sizeof(buf), "cam.vca.cfg.R%d.sched", i);

    //va cam list;
    cameradmva.va_cam_list[i] = nf_ipcam_is_support_va(i);

#ifdef __DEBUG_WEB_CAM
    g_message("va camera list ch[%d] support[%d]\n",i,cameradmva.va_cam_list[i]);
#endif

    cam_sched = nf_sysdb_get_str_nocopy(buf);
    if(cam_sched == NULL)
    {
      g_warning("%s cam_sched[%d] == NULL", __FUNCTION__, i);
      return WEBBASE_ERR_RET_INTERNAL;
    }

    snprintf(cameradmva.sched[i], sizeof(cameradmva.sched[i]), "%s", cam_sched);


#ifdef __DEBUG_WEB_CAM
    g_message("%s cameradmva.sched[%d][%s]\n", __FUNCTION__, i, cameradmva.sched[i]);

#endif
  }
#endif
  memcpy( packet.data, &cameradmva, sizeof(WEBBASE_CAM_DMVA) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_CAMDMVA, sizeof(WEBBASE_CAM_DMVA)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;

}

///////////

//ANALYSIS TYPE
#define ANALYSIS_NONE 0
#define ANALYSIS_AI_BOX 1
#define ANALYSIS_AI_CAMERA 2
#define ANALYSIS_BUILT_IN 3
#define ANALYSIS_CLASSIC_VA 4

// copy & pasted from webra_api_camera_analysis.c (WebRA2.0)
//   guint
// _get_analysis_type(guint param_channel) {
//   if(param_channel < 0) {param_channel = 0;}
//   if(param_channel > WEB_NUM_VIDEO_CH) {param_channel = (WEB_NUM_VIDEO_CH-1);}

//   gboolean dlva_act=FALSE, classicva_act=FALSE, fisheye_act=FALSE, ai_act=FALSE;
//   gboolean dlva_idz_act=FALSE, dlva_ipz_act=FALSE; //for dlva detection type
//   gboolean ai_box_act=FALSE, ai_camera_act=FALSE; //for ai 
//   gchar buf[128];

//   //get each act value from DB
//   memset(buf, 0x00, sizeof(buf));
//   snprintf(buf, sizeof(buf), "cam.dva.D%d.act", param_channel);
//   dlva_act=nf_sysdb_get_bool(buf);

//   memset(buf, 0x00, sizeof(buf));
//   snprintf(buf, sizeof(buf), "cam.vca.cfg.R%d.act", param_channel);
//   classicva_act=nf_sysdb_get_bool(buf);

//   memset(buf, 0x00, sizeof(buf));
//   snprintf(buf, sizeof(buf), "cam.dvabx.cfg.R%d.act", param_channel);
//   ai_act=nf_sysdb_get_bool(buf);

//   memset(buf, 0x00, sizeof(buf));
//   snprintf(buf, sizeof(buf), "cam.dvabx.cfg.R%d.devbox", param_channel);
//   ai_box_act=nf_sysdb_get_bool(buf);

//   memset(buf, 0x00, sizeof(buf));
//   snprintf(buf, sizeof(buf), "cam.dvabx.cfg.R%d.devcam", param_channel);
//   ai_camera_act=nf_sysdb_get_bool(buf);
  
//   if(ai_act == TRUE) {
//     if(ai_box_act == TRUE) {
//       return ANALYSIS_AI_BOX;
//     } else {
//       return ANALYSIS_AI_CAMERA;
//     }
//   } else if(dlva_act == TRUE) {
//     return ANALYSIS_BUILT_IN;
//   } else if(classicva_act == TRUE) {
//     return ANALYSIS_CLASSIC_VA;
//   } else {
//     return ANALYSIS_NONE;
//   }

//   return ANALYSIS_NONE;
// }

  int
webbase_packet_get_analytics_config(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv) {
  WEBBASE_VA_CAM_LIST analytics_config;
  WEBBASE_PACKET packet;
  guint packet_len=0;
  guint current_type=0, index_ch;
  gchar buf[128];

  memset(&packet, 0x00, sizeof(WEBBASE_PACKET));
  memset(&analytics_config, 0x00, sizeof(WEBBASE_VA_CAM_LIST));
  memset(buf, 0x00, sizeof(buf));

  memcpy(packet.data, &analytics_config, sizeof(WEBBASE_VA_CAM_LIST));
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_VA_CAM_LIST);

  for(index_ch=0; index_ch<WEB_NUM_VIDEO_CH; index_ch++) {
    //init
    memset(buf, 0x00, sizeof(buf));
    current_type = 0;

    //calc
    current_type = _get_analysis_type(index_ch);
    if(current_type == ANALYSIS_NONE) {
      analytics_config.va_cam_list[index_ch] = (0);
    }
    if(current_type == ANALYSIS_CLASSIC_VA) {
      analytics_config.va_cam_list[index_ch] |= (1<<0);
    }
    if(current_type == ANALYSIS_BUILT_IN) {
      analytics_config.va_cam_list[index_ch] |= (1<<1);
    }
    if(current_type == ANALYSIS_AI_BOX) {
      analytics_config.va_cam_list[index_ch] |= (1<<2);
    }
    if(current_type == ANALYSIS_AI_CAMERA) {
      analytics_config.va_cam_list[index_ch] |= (1<<3);
    }
  }

  memcpy(packet.data, &analytics_config, sizeof(WEBBASE_VA_CAM_LIST));

  if(nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_ANALYTICS_CONFIG, sizeof(WEBBASE_VA_CAM_LIST)) != WEBBASE_ERR_RET_SUCCESS) {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}
///////////

  int
webbase_packet_get_supported_dmva(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{

  WEBBASE_DMVA_INFO info;
  WEBBASE_PACKET     packet;
  int write_len;
  guint packet_len;

#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_DMVA_INFO);
#ifdef _SUPPORT_DMVA
  info.support = var_get_supported_dmva();
#else
  info.support = 0;
#endif

  memcpy( packet.data, &info, sizeof(WEBBASE_DMVA_INFO) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_DMVA_INFO, sizeof(WEBBASE_FIELD_GET_DMVA_INFO)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;

}


  int
webbase_packet_get_va_cam_list(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{

  WEBBASE_VA_CAM_LIST     va_cam;
  WEBBASE_PACKET     packet;
  int i;
  int write_len;
  guint packet_len;
#ifdef _SUPPORT_DMVA
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  memset(&va_cam, 0x00, sizeof(WEBBASE_VA_CAM_LIST));
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_VA_CAM_LIST);

  for(i=0;i<WEB_NUM_VIDEO_CH;i++)
  {
    //va cam list;
    va_cam.va_cam_list[i] = nf_ipcam_is_support_va(i);
#ifdef __DEBUG_WEB_CAM
    g_message("va camera list ch[%d] support[%d]\n",i,va_cam.va_cam_list[i]);
#endif
  }

  #endif
  memcpy( packet.data, &va_cam, sizeof(WEBBASE_VA_CAM_LIST) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_VA_CAM_LIST, sizeof(WEBBASE_VA_CAM_LIST)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;

}

  int
webbase_packet_set_vcaReset(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  #ifdef _SUPPORT_DMVA
  WEBBASE_CAM_VCARESET     vcareset;
  WEBBASE_PACKET         packet;

  guint packet_len;
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(vcareset);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &vcareset, packet.data, sizeof(vcareset) );

  nf_ipcam_set_va_reset(vcareset.ch,NULL,NULL,NULL);

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_VCARESET, sizeof(WEBBASE_CAM_VCARESET)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
  #else
  return FALSE;
  #endif
}
//////////////////////////////////////////////////////////////////

  int
webbase_packet_get_ptz_support(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  gint ch;
  WEB_PTZ_SUPPORT param;
  WEBBASE_PACKET     packet;
  guint packet_len;
#ifdef __DEBUG_WEB_CAM
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEB_PTZ_SUPPORT);
  memcpy( &packet, buff_rcv, (size_t)packet_len );
  memcpy( &param, packet.data, sizeof(WEB_PTZ_SUPPORT) );

  for (ch = 0 ; ch < WEB_NUM_VIDEO_CH ; ch += 1) {
    param.ptz_supp[ch] = scm_get_ipcam_ptz_supp(ch);
    param.preset_supp[ch] = scm_get_ipcam_preset_supp(ch);
    param.zoom_supp[ch] = scm_get_ipcam_zoom_supp(ch);
    param.focus_supp[ch] = scm_get_ipcam_focus_supp(ch);
    param.iris_supp[ch] = scm_get_ipcam_iris_supp(ch);
    param.onepush_supp[ch] = scm_get_ipcam_onepush_supp(ch);
    param.calibration_supp[ch] = scm_get_ipcam_calibration_supp(ch);
  }

  memcpy( packet.data, &param, sizeof(WEB_PTZ_SUPPORT));

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_PTZ_SUPPORT, sizeof(WEB_PTZ_SUPPORT)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}

//////////////////////////////////////////////////////////////////

  int
webbase_packet_get_setup_ai_rule_ext(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
	// WEBBASE_SETUP_AI_EXT_RULE setup;
	// WEBBASE_PACKET packet;
	// int i = 0;
	// char buff[64];
	// int devbox = 0, ai_cam = 0, built_in_va = 0, basic_va = 0;

	// guint packet_len = 0;
  // packet_len = sizeof(WEBBASE_HEADER) + sizeof(setup);

	// memset(&setup, 0x00, sizeof(setup));

	// for ( i = 0; i < WEB_NUM_VIDEO_CH; i++)
	// {
	// 	memset(buff, 0x00, sizeof(buff));
	// 	snprintf(buff, 64 - 1, "cam.dvabx.cfg.R%d.devbox", i);
	// 	devbox = nf_sysdb_get_bool(buff);
		
	// 	memset(buff, 0x00, sizeof(buff));
	// 	snprintf(buff, 64 - 1, "cam.dvabx.cfg.R%u.devcam", i);
	// 	ai_cam = nf_sysdb_get_bool(buff);
		
	// 	memset(buff, 0x00, sizeof(buff));
	// 	snprintf(buff, 64 - 1, "cam.dva.D%d.act", i);
	// 	built_in_va = nf_sysdb_get_bool(buff);

	// 	memset(buff, 0x00, sizeof(buff));
	// 	snprintf(buff, 64 - 1, "cam.vca.cfg.R%u.act", i);
	// 	basic_va = nf_sysdb_get_bool(buff);

	// 	if ( !devbox && !ai_cam && !built_in_va && !basic_va )
	// 		setup.mode[i] = 0;
	// 	else if ( devbox )
	// 		setup.mode[i] = 2;
	// 	else
	// 		setup.mode[i] = 1;
	// }

	// memcpy( packet.data, &setup, sizeof(WEBBASE_SETUP_AI_EXT_RULE) );

	// if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SETUP_AI_EXT_RULE, sizeof(WEBBASE_SETUP_AI_EXT_RULE)) != WEBBASE_ERR_RET_SUCCESS)
	// {
	// 	return WEBBASE_ERR_RET_INTERNAL;
	// }
	return WEBBASE_ERR_RET_SUCCESS;
}
//////////////////////////////////////////////////////////////////