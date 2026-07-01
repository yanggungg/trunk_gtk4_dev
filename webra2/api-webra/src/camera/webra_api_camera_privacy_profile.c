#include "webra_host.h"
#include "webra_host_api.h"
#include "nf_api_cam.h"
#include "nf_api_ipcam.h"
#include "nf_ipcam_defs.h"
#include "nf_ptz.h"

typedef struct _WEBBASE_CAM_PRIVMASK_PROFILE {
  gint ch;
  gint is_support;

  gint block_width;
  gint block_height;

  gint area_num;
} WEBBASE_CAM_PRIVMASK_PROFILE;

/*CAM PRIVACY PROFILE*/
  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_cam_privacy_profile_func()
{
#if WEB_FEAT_USE_PRIVACY_MASK == 1
  NFIPCamPrivacyMaskProfile privmask_profile;
  WEBBASE_CAM_PRIVMASK_PROFILE privmask;

#if defined(_ANF4G_0412D) || defined(_ANF4G_0824D) || defined(_ANF4G_1648D) || \
  defined(_ATM4G_1648D) || defined(_ATM4G_0824D) || defined(_ATM4G_0412D) || \
  defined(_UTM4G_1624D) || defined(_UTM4G_0812D) || defined(_UTM4G_0406D) 
  NF_VIDEO_PM pm_profile;
#endif

  int ch;
  int ret;

  for(ch=0; ch<NUM_ACTIVE_CH; ch++)
  {
#if defined(_ANF4G_0412D) || defined(_ANF4G_0824D) || defined(_ANF4G_1648D) || \
  defined(_ATM4G_1648D) || defined(_ATM4G_0824D) || defined(_ATM4G_0412D) || \
  defined(_UTM4G_1624D) || defined(_UTM4G_0812D) || defined(_UTM4G_0406D) 
    nf_live_get_pm_cell_block_size(ch, &pm_profile);    

    webra_return_int("%d/ch", ch, ch);
    webra_return_int("%d/is_support", pm_profile.is_support, ch);
    webra_return_int("%d/block_width", pm_profile.block_width, ch);
    webra_return_int("%d/block_height", pm_profile.block_height, ch);
    webra_return_int("%d/area_num", pm_profile.area_num, ch);

#else
    memset(&privmask_profile, 0x00, sizeof(privmask_profile));
    nf_ipcam_get_privacy_mask_profile(ch, &privmask_profile);
    
    webra_return_int("%d/ch", ch, ch);
    webra_return_int("%d/is_support", privmask_profile.is_support, ch);
    webra_return_int("%d/block_width", privmask_profile.block_width, ch);
    webra_return_int("%d/block_height", privmask_profile.block_height, ch);
    webra_return_int("%d/area_num", privmask_profile.area_num, ch);    
#endif
  }

#endif

  return WEBRA_HOST_RETURN_SUCCESS;
}
/*CAM PRIVACY PROFILE*/

  WEBRA_HOST_RETURN_CODE
webra_api_camera_get_privacy_func() {
  NFIPCamPrivacyMaskProfile privmask_profile;
  int ch = 0,
      area = 0,
      area_cnt = webra_db_get_uint("cam.privacy.PCNT"),
      corridor_view = 0,
      corridor_view_support = 0,
      sx = -1,
      sy = -1,
      ex = -1,
      ey = -1,
      t_sx = -1,
      t_sy = -1,
      t_ex = -1,
      t_ey = -1;
  

  for(ch = 0; ch < NUM_ACTIVE_CH; ch++)
  {
    corridor_view = 0;
    corridor_view_support = nf_ipcam_get_is_supported_corridor(ch);
    if(corridor_view_support) {
      nf_ipcam_get_corridor_mode(ch, &corridor_view);
    }

    memset(&privmask_profile, 0x00, sizeof(privmask_profile));
    nf_ipcam_get_privacy_mask_profile(ch, &privmask_profile);

    webra_return_boolean("%d/act", webra_db_get_boolean("cam.privacy.P%d.act", ch), ch);
    webra_return_uint("%d/color", webra_db_get_uint("cam.privacy.P%d.color", ch), ch);
    webra_return_uint("%d/ACNT", webra_db_get_uint("cam.privacy.P%d.area.ACNT", ch), ch);
    for(area = 0; area < area_cnt; area++)
    {
      t_sx = webra_db_get_int("cam.privacy.P%d.area.A%d.sx", ch, area);
      t_sy = webra_db_get_int("cam.privacy.P%d.area.A%d.sy", ch, area);
      t_ex = webra_db_get_int("cam.privacy.P%d.area.A%d.ex", ch, area);
      t_ey = webra_db_get_int("cam.privacy.P%d.area.A%d.ey", ch, area);

      if(corridor_view == 1) { // 90 degree OK
        sx = privmask_profile.block_width - t_ey - 1;
        sy = t_sx;
        ex = privmask_profile.block_width - t_sy - 1;
        ey = t_ex;
      }
      else if(corridor_view == 2) { // 270 degree
        sx = t_sy;
        sy = privmask_profile.block_height - t_ex - 1;
        ex = t_ey;
        ey = privmask_profile.block_height - t_sx - 1;
      } else {
        sx = t_sx;
        sy = t_sy;
        ex = t_ex;
        ey = t_ey;
      }

      webra_return_int("%d/%d/sx", sx, ch, area);
      webra_return_int("%d/%d/sy", sy, ch, area);
      webra_return_int("%d/%d/ex", ex, ch, area);
      webra_return_int("%d/%d/ey", ey, ch, area);
    }
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}

  WEBRA_HOST_RETURN_CODE
webra_api_camera_set_privacy_func() {
  NFIPCamPrivacyMaskProfile privmask_profile;
  int ch = 0,
      area = 0,
      area_cnt = webra_db_get_uint("cam.privacy.PCNT"),
      corridor_view = 0,
      corridor_view_support = 0,
      sx = -1,
      sy = -1,
      ex = -1,
      ey = -1,
      t_sx = -1,
      t_sy = -1,
      t_ex = -1,
      t_ey = -1;

  for(ch = 0; ch < NUM_ACTIVE_CH; ch++)
  {
    corridor_view = 0;
    corridor_view_support = nf_ipcam_get_is_supported_corridor(ch);
    if(corridor_view_support) {
      nf_ipcam_get_corridor_mode(ch, &corridor_view);
    }

    memset(&privmask_profile, 0x00, sizeof(privmask_profile));
    nf_ipcam_get_privacy_mask_profile(ch, &privmask_profile);

    if(!privmask_profile.is_support) {
      continue;
    }

    webra_db_set_boolean("cam.privacy.P%d.act", webra_param_boolean("%d/act", ch), ch);
    webra_db_set_uint("cam.privacy.P%d.color", webra_param_uint("%d/color", ch), ch);
    webra_db_set_uint("cam.privacy.P%d.area.ACNT", webra_param_uint("%d/ACNT", ch), ch);

    for(area = 0; area < area_cnt; area++)
    {
      t_sx = webra_param_int("%d/%d/sx", ch, area);
      t_sy = webra_param_int("%d/%d/sy", ch, area);
      t_ex = webra_param_int("%d/%d/ex", ch, area);
      t_ey = webra_param_int("%d/%d/ey", ch, area);

      if(corridor_view == 1) { // 90 degree
        sx = t_sy;
        sy = privmask_profile.block_width - t_ex - 1;
        ex = t_ey;
        ey = privmask_profile.block_width - t_sx - 1;
      }
      else if(corridor_view == 2) { // 270 degree
        sx = privmask_profile.block_height - t_ey - 1;
        sy = t_sx;
        ex = privmask_profile.block_height - t_sy - 1;
        ey = t_ex;
      } else {
        sx = t_sx;
        sy = t_sy;
        ex = t_ex;
        ey = t_ey;
      }

      if(sx < 0 || sy < 0 || ex < 0 || ey < 0) {
        sx = -1;
        sy = -1;
        ex = -1;
        ey = -1;
      }

      webra_db_set_int("cam.privacy.P%d.area.A%d.sx", sx, ch, area);
      webra_db_set_int("cam.privacy.P%d.area.A%d.sy", sy, ch, area);
      webra_db_set_int("cam.privacy.P%d.area.A%d.ex", ex, ch, area);
      webra_db_set_int("cam.privacy.P%d.area.A%d.ey", ey, ch, area);
    }
  }

  return WEBRA_HOST_RETURN_SUCCESS;
}