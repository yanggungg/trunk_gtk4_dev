#include <sys/errno.h>
#include "nf_common.h"
#include "nf_network.h"
#include "nf_ptz.h"
#include "nf_api_cam.h"
#include "nf_api_disk.h"
#include "nf_util_netif.h"
#include "nf_api_play.h"
#include "nf_ptz.h"

//if api function 'nf_dev_keypad_get_pt_is_key' is added to ipx-trunk,
//then delete under include 'nf_util_device.h', please.
#include "nf_util_device.h"

#include "nf_webra_setup_sound_app.h"

//#define __DEBUG_WEB_SOUND_

int webbase_packet_get_sound_audio(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_SOUND_AUDIO	audio;
  WEBBASE_PACKET	   packet;	
  guint packet_len;
  guint write_len;
  gchar buf[256];
  int i;
#ifdef __DEBUG_WEB_SOUND_
  g_message("%s IN", __FUNCTION__);
#endif	
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SOUND_AUDIO);
  memset(&audio, 0x00, sizeof(WEBBASE_SOUND_AUDIO));

  audio.liveaudio = nf_sysdb_get_uint("audio.live");
  audio.audioch = nf_sysdb_get_uint("audio.ch");
  audio.netaudiotrans = nf_sysdb_get_bool("audio.tx");
  audio.netaudiorecv = nf_sysdb_get_bool("audio.rx");
  
  audio.keypad = nf_sysdb_get_bool("audio.keybuzzer"); //get information about keypad sound is on or off.

  #ifdef _GET_FRONT_KEY_EXIST
    nf_dev_keypad_get_pt_is_key(&audio.isKeypad);  //get information about front-keypad is exist or not.
  #else 
    audio.isKeypad = FALSE;
  #endif

  audio.remote = nf_sysdb_get_bool("audio.remote");

#if DVR_TYPE == DVR_TYPE_DVR || DVR_TYPE == DVR_TYPE_HDI || DVR_TYPE == DVR_TYPE_HDY
  for( i=0 ; i < NUM_ACTIVE_CH ; i++ ) {
    snprintf(buf, sizeof(buf), "audio.C%d.in_dev", i);
    audio.indev[i] = nf_sysdb_get_uint(buf);
  }
#endif

  memcpy( packet.data, &audio, sizeof(WEBBASE_SOUND_AUDIO) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_SOUND_AUDIO, sizeof(WEBBASE_SOUND_AUDIO)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;	
}

int webbase_packet_set_sound_audio(NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_SOUND_AUDIO	audio;
  WEBBASE_PACKET	   		 packet;	
  guint write_len;
  guint packet_len;
  gchar buf[256];
  int i;
#ifdef __DEBUG_WEB_SOUND_
  g_message("%s IN",__FUNCTION__);
#endif	
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_SOUND_AUDIO);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &audio, packet.data, sizeof(WEBBASE_SOUND_AUDIO) );

  nf_sysdb_set_uint("audio.live", audio.liveaudio);
  nf_sysdb_set_uint("audio.ch",audio.audioch);
  nf_sysdb_set_bool("audio.tx", audio.netaudiotrans);
  nf_sysdb_set_bool("audio.rx", audio.netaudiorecv);
  nf_sysdb_set_bool("audio.keybuzzer", audio.keypad);
  nf_sysdb_set_bool("audio.remote", audio.remote);

#if DVR_TYPE == DVR_TYPE_DVR || DVR_TYPE == DVR_TYPE_HDI || DVR_TYPE == DVR_TYPE_HDY
  for( i=0 ; i < NUM_ACTIVE_CH ; i++ ) {
    snprintf(buf, sizeof(buf), "audio.C%d.in_dev", i);
    nf_sysdb_set_uint(buf, audio.indev[i]);
  }
#endif

#ifdef __DEBUG_WEB_SOUND_
  g_message("audio.live=%d", audio.liveaudio);
  g_message("audio.ch=%d",audio.audioch);
  g_message("audio.tx=%d", audio.netaudiotrans);
  g_message("audio.rx=%d", audio.netaudiorecv);
  g_message("audio.keybuzzer=%d", audio.keypad);
  g_message("audio.remote=%d", audio.remote);

#if DVR_TYPE == DVR_TYPE_DVR || DVR_TYPE == DVR_TYPE_HDI || DVR_TYPE == DVR_TYPE_HDY
  for( i=0 ; i < NUM_ACTIVE_CH ; i++ ) {
    g_message("audio.C%d.in_dev=%d", i, audio.indev[i]);
  }
#endif

#endif
  memset(&audio, 0x00, sizeof(WEBBASE_SOUND_AUDIO));

  audio.liveaudio = nf_sysdb_get_uint("audio.live");
  audio.audioch = nf_sysdb_get_uint("audio.ch");
  audio.netaudiotrans = nf_sysdb_get_bool("audio.tx");
  audio.netaudiorecv = nf_sysdb_get_bool("audio.rx");
  audio.keypad = nf_sysdb_get_bool("audio.keybuzzer");
  audio.remote = nf_sysdb_get_bool("audio.remote");

  memcpy( packet.data, &audio, sizeof(WEBBASE_SOUND_AUDIO) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_SOUND_AUDIO, sizeof(WEBBASE_SOUND_AUDIO)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;	

}

