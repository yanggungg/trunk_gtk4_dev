#ifndef __ITX_SSM__
#define __ITX_SSM__

#include "issm_def.h"

//////////////////////////////////////
// ISSM Version
#define ISSM_VERSION "0.1.5"
int issm_version();

//////////////////////////////////////
// ISSM Setup
int issm_init();
int issm_close();

int issm_create_entrypoint(ISSM_EP_ENTRY p_ep_entry, int *p_ep_id);
int issm_modify_entrypoint(int p_ep_id, ISSM_EP_ENTRY p_ep_entry);
int issm_delete_entrypoint(int p_ep_id);
int issm_refresh_entrypoint(int p_ep_id);

int issm_create_track(int p_ep_id, ISSM_EP_TRACK p_ep_track, int *p_track_id);
int issm_modify_track(int p_ep_id, int p_track_id, ISSM_EP_TRACK p_ep_track);
int issm_delete_track(int p_ep_id, int p_track_id);

int issm_put_stream(int p_ep_id, int p_track_id, int p_pb_task_id, void *p_stream_data_pointer);
int issm_register_callback_func(int p_idx, ISSM_CB_FUNC_STANDARD p_cb_func);
int issm_set_task_control(int p_task_id, int p_control_type, void *p_data);

int issm_register_http_tunneling_fd(int p_fd);

//////////////////////////////////////
// ISSM Update NVR Info
int issm_set_alive_ch_mask(unsigned long long p_ch_mask);
int issm_set_max_v_ch(unsigned int p_max_v_ch);
int issm_set_max_a_ch(unsigned int p_max_a_ch);

//////////////////////////////////////
// ISSM Configuration
int issm_set_thread_priority(int p_priority);
int issm_set_ipv6_support(int p_is_set);
int issm_set_rtsp_port(int p_port);
int issm_set_sock_send_buf_size(int p_sock_send_buf_size);
int issm_set_rtsp_realm(char *p_realm);
int issm_set_mtu_size(unsigned int p_mtu_size);
int issm_set_http_tunneling_port(int p_port);

int issm_set_send_sock_buffer_size(int p_sec);
int issm_set_recv_sock_buffer_size(int p_sec);

int issm_set_max_connection(int p_max_connection, int p_itx_rtsp_max_connection, int p_playback_max_channel);
int issm_set_session_timeout(int p_session_timeout);
int issm_set_rtsp_tcp_keepalive_check(int p_is_on);
int issm_set_rtsp_keepalive_check(int p_is_on);
int issm_set_bitrate_control_data(int p_max_queueing, long long p_bitrate_up_interval, long long p_bitrate_down_interval);

int issm_set_check_rtsp_cseq(int p_is_on);

//////////////////////////////////////
// ISSM Get Info
int issm_get_task_infos(ISSM_TASK_INFOS **p_task_infos);
int issm_free_task_infos(ISSM_TASK_INFOS **p_task_infos);
int issm_get_listen_socket_is_created();

//////////////////////////////////////
// for developer
long long issm_get_curr_time_msec();
int issm_print_entrypoint(int p_id);
int issm_print_entrypoints();
int issm_set_streaming_info_print(int is_on);

//////////////////////////////////////
// for onvif
int issm_set_ep_track_timeout(int p_ep_id, int p_ep_track_id, int p_timeout_interval);
int issm_set_multicast_start(int p_ep_id, int p_is_ipv6);
int issm_set_multicast_stop(int p_task_id);

//////////////////////////////////////
// for miranda ddk(pelco)
int issm_miranda_setup_unicast(int p_ep_id, int p_track_id, char *p_ipaddr, int p_port, int p_ttl);
int issm_miranda_setup_multicast(int p_ep_id, int p_track_id, char *p_ipaddr, int p_port, int p_ttl);
int issm_miranda_play(int p_task_id);
int issm_miranda_keep_alive(int p_task_id, int p_new_timeout);
int issm_miranda_pause(int p_task_id);
int issm_miranda_tear_down(int p_task_id);
int issm_miranda_get_active_video_sessionids(void *p_glib_int_array);
int issm_miranda_get_active_audio_sessionids(void *p_glib_int_array);
int issm_miranda_get_session_info(int p_task_id, void *p_session_info);
int issm_miranda_set_utcoff_dstoff(short p_utcoff, short p_dstoff);
int issm_miranda_set_low_latency(int p_is_on);

#endif
