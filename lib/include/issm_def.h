#ifndef __ITX_SSM_DEF__
#define __ITX_SSM_DEF__

#define ISSM_MAX_CH		(32)

/*
 * ISSM RETURN VALUE
 */
typedef enum {
	ISSM_OK					= 0,
	ISSM_ERROR				= -1,

	// only used for issm_put_stream() of playback
	ISSM_NOT_EXIST_TASK		= -2,

	//
	ISSM_ERROR_RECV_PARTIAL	= -3,
	ISSM_ERROR_SEND_PARTIAL = -4
} ISSM_RETURN_VALUE;

/*
 * ISSM Setup Structure
 */
typedef struct _ISSM_SETUP {
	int rtsp_port;
	char rtsp_realm[100];
} ISSM_SETUP;


/*
 * ISSM Callback
 */
typedef enum {
	ISSM_CB_IDX_GET_PASSWORD			= 0,
	ISSM_CB_IDX_GET_UDP_PORT			= 1,
	ISSM_CB_IDX_GET_STREAMING_INFO		= 2,
	ISSM_CB_IDX_NOTIFY_BITRATE_UD		= 3,
	ISSM_CB_IDX_GET_MCAST_INFO			= 4,
	ISSM_CB_IDX_GET_SVR_IP				= 5,
	ISSM_CB_IDX_NOTIFY_PB_START			= 6,
	ISSM_CB_IDX_NOTIFY_PB_END			= 7,
	ISSM_CB_IDX_PLAY_AUDIO				= 8,
	ISSM_CB_IDX_GET_DATE_INFO			= 9,
	ISSM_CB_IDX_GET_COVERT				= 10,
	ISSM_CB_IDX_SESSION_CHANGED			= 11,
	ISSM_CB_IDX_GET_ENC_KEY				= 12,
	ISSM_CB_IDX_GET_AUDIO_BACKCH_PORT	= 13,
	ISSM_CB_IDX_NOTIFY_AUTH_FAIL		= 14,
	ISSM_CB_IDX_NOTIFY_AUTH_SUCCESS		= 15,
	ISSM_CB_IDX_GET_IS_BLOCKED_IP		= 16,
	ISSM_CB_IDX_GET_PB_CODEC_INFO		= 17,
	// for miranda
	ISSM_CB_IDX_GET_UUID				= 51,
	ISSM_CB_IDX_GET_SIGNATURE			= 52,
	ISSM_CB_IDX_IS_SIGNING				= 53,
	ISSM_CB_IDX_END						= 54,
} ISSM_CB_IDX;

typedef struct _ISSM_CB_USERINFO {
	int ep_id;
	char id[128];
	char password[128];
	int is_audio_tx_enable;
	int is_audio_rx_enable;
} ISSM_CB_USERINFO;

typedef struct _ISSM_CB_UDP_PORT {
	int port_start;
	int port_end;
} ISSM_CB_UDP_PORT;

typedef struct _ISSM_CB_GET_PLAYBACK_CODEC_INFO {
	// IN
	int ep_id;
	int ep_track_id;
	long long s_t;
	long long e_t;

	// OUT
	int video_type;
	int audio_type;

	char h264_sps[1000];
	unsigned int h264_sps_len;
	char h264_pps[1000];
	unsigned int h264_pps_len;
} ISSM_CB_GET_PLAYBACK_CODEC_INFO;

typedef struct _ISSM_CB_GET_FRAME_INFO {
	unsigned long	length;
	unsigned int	rtp_timestamp;
	int				frame_type;
	unsigned int	ich_sec;
	unsigned char	ich_msec;
	int	height;
	int width;
	int	ich_flags;
	int ch_num;
	int rtp_ext_size;
	unsigned char *rtp_ext;

	// for onvif
	int onvif_ext_e;
} ISSM_CB_GET_FRAME_INFO;

typedef struct _ISSM_CB_GET_STREAMING_INFO {
	// IN
	int ep_id;
	int task_id;
	int streaming_protocol;
	int stream_idx;
	int second_stream_change;
	unsigned long long v_ch_mask;
	// Out
	int bitrate_step;
	int is_i_only;
	int is_1fps_streaming[ISSM_MAX_CH];
	int is_worst_step;
} ISSM_CB_GET_STREAMING_INFO;

typedef struct _ISSM_CB_NOTIFY_BITRATE_UD {
	int ep_id;
	int task_id;
	int streaming_protocol;
	int stream_idx;
	int bitrate_step;
	int is_req_up;
	int is_req_down;
	long long check_time;
	void *all_tasks_bitrate_status;
} ISSM_CB_NOTIFY_BITRATE_UD;

typedef struct __ISSM_CB_GET_MCAST_INFO {
	int ep_id;
	int ep_track_id;
	int is_ipv6;

	char mcast_addr[100];
	int mcast_port1;
	int mcast_port2;
	int mcast_ttl;
} ISSM_CB_GET_MCAST_INFO;

typedef struct __ISSM_CB_GET_SVR_IP {
	char ipv4[100];
	char ipv6[100];
} ISSM_CB_GET_SVR_IP;

typedef struct __ISSM_CB_GET_DATE_INFO {
	unsigned int dst;
	unsigned int time_zone;
} ISSM_CB_GET_DATE_INFO;

typedef struct __ISSM_CB_GET_COVERT {
	int ep_id;
	int ep_track_id;
	int ch;
	char user_id[128];
	unsigned long long covert_bitmask;
} ISSM_CB_GET_COVERT;

typedef struct __ISSM_CB_GET_ENC_KEY {
	int enc_type;
	int enc_key_size;
	unsigned char enc_key[200];
} ISSM_CB_GET_ENC_KEY;

typedef struct __ISSM_CB_GET_UUID {
	char *uuid;
} ISSM_CB_GET_UUID;

typedef struct __ISSM_CB_IS_SIGNING {
	int ep_id;
} ISSM_CB_IS_SIGNING;

typedef struct __ISSM_CB_GET_SIGNATURE {
	int ep_id;
	char *src;
	int src_len;
	char sig[128];
} ISSM_CB_GET_SIGNATURE;

typedef struct __ISSM_CB_NOTIFY_PB_START {
	int pb_task_id;
	int pb_task_track_id;
	int pb_streaming_protocol;

	unsigned long long itx_v_ch_mask;			// "Live_video_channel_mask", "Pb_video_channel_mask"
	unsigned int itx_a_ch_mask;			// "Live_audio_channel_mask", "Pb_audio_channel_mask"
	unsigned int itx_m_ch_mask;			// "Live_meta_channel_mask"
	unsigned int itx_i_frame_only;		// "Live_iframe_only"
	unsigned int itx_stream_index;		// "Live_stream_index"
	unsigned int itx_pb_start_time;		// "Pb_start_time"
	unsigned int itx_pb_end_time;		// "Pb_end_time"
	unsigned int itx_pb_direction;		// "Pb_direction"
	unsigned int itx_pb_speed;			// "Pb_speed"
	unsigned int itx_pb_is_start_end;	// "Pb_is_start_end"
	int is_rate_ctl_on;
	char rec_id[100];
} ISSM_CB_NOTIFY_PB_START;

typedef struct __ISSM_CB_NOTIFY_PB_END {
	int pb_task_id;
} ISSM_CB_NOTIFY_PB_END;

typedef struct _ISSM_CB_AUDIO_BACKCH_PORT {
	int port_start;
	int port_end;
} ISSM_CB_AUDIO_BACKCH_PORT;

typedef struct _ISSM_CB_NOTIFY_AUTH_FAIL {
	char ip[100];
} ISSM_CB_NOTIFY_AUTH_FAIL;

typedef struct _ISSM_CB_NOTIFY_AUTH_SUCCESS {
	char ip[100];
	char id[100];
} ISSM_CB_NOTIFY_AUTH_SUCCESS;

typedef struct _ISSM_CB_GET_IS_BLOCKED_IP {
	char ip[100];
	int is_blocked;
} ISSM_CB_GET_IS_BLOCKED_IP;

typedef int (*ISSM_CB_FUNC_STANDARD)(void *p_data);
typedef void* (*ISSM_CB_FUNC_RET_DATA)(void *p_data);
typedef int (*ISSM_CB_FUNC_REF_DATA)(void *p_data, void *p_ref);


/*
 * ISSM Entrypoint Structure
 */
typedef struct _ISSM_EP_ENTRY {
	char addr[100];				// [device ip]:[port]/[addr]
	int ch;

	int internet_protocol;		// bitmask : ISSM_EP_IP
	int streaming_protocol;		// 			 ISSM_EP_SP
	int authorization_type;		// 			 ISSM_EP_AUTH_TYPE
	int auth_digest_type;		// bitmask : ISSM_EP_AUTH_DIGEST_TYPE
	int recording_type;			// bitmask : ISSM_EP_RECORDING_TYPE
} ISSM_EP_ENTRY;

typedef struct _ISSM_EP_TRACK {
	char track[100];			// [device ip]:[port]/[addr]/[track]
	char onvif_track_token[100];
	int track_type;				//           ISSM_EP_TRACK_TYPE
	int encryption_type;		//           ISSM_EP_ENCRYPT_TYPE

	int video_type;				//           ISSM_EP_VIDEO_TYPE
	int audio_type;				//           ISSM_EP_AUDIO_TYPE
	int application_type;		//           ISSM_EP_EXTENTION_TYPE

	int qos;					//			 DSCP

	ISSM_CB_FUNC_STANDARD func_p_ref;
	ISSM_CB_FUNC_STANDARD func_p_unref;
	ISSM_CB_FUNC_RET_DATA func_p_get_data;
	ISSM_CB_FUNC_REF_DATA func_p_get_info;
} ISSM_EP_TRACK;

typedef enum {
	ISSM_EP_IP_NONE					= 0,
	ISSM_EP_IP_TCP					= 1<<0,
	ISSM_EP_IP_UDP					= 1<<1,
	ISSM_EP_IP_MULTICAST			= 1<<2
} ISSM_EP_IP;

typedef enum {
	ISSM_EP_SP_NONE					= 0,
	ISSM_EP_SP_RTSP					= 1<<0,
	ISSM_EP_SP_ITX_RTSP				= 1<<1,
	ISSM_EP_SP_MIRANDA				= 1<<2,
	ISSM_EP_SP_ONVIF_REPLAY			= 1<<3,
} ISSM_EP_SP;

typedef enum {
	ISSM_EP_AUTH_TYPE_NONE			= 0,
	ISSM_EP_AUTH_TYPE_BASIC			= 1<<0,
	ISSM_EP_AUTH_TYPE_DIGEST		= 1<<1,
	ISSM_EP_AUTH_TYPE_LOCAL_PASS	= 1<<2,
} ISSM_EP_AUTH_TYPE;

typedef enum {
	ISSM_EP_AUTH_DIGEST_TYPE_NONE		= 0,	// https://tools.ietf.org/html/rfc2069
	ISSM_EP_AUTH_DIGEST_TYPE_RFC2617	= 1<<1, // https://tools.ietf.org/html/rfc2617
	ISSM_EP_AUTH_DIGEST_TYPE_MD5		= 1<<2,	// https://tools.ietf.org/html/rfc7616
	ISSM_EP_AUTH_DIGEST_TYPE_SHA256		= 1<<3,
	ISSM_EP_AUTH_DIGEST_TYPE_SHA512		= 1<<4, // Not supported.
} ISSM_EP_AUTH_DIGEST_TYPE;

typedef enum {
	ISSM_EP_RECORDING_TYPE_NONE		= 0,
	ISSM_EP_RECORDING_TYPE_CAM		= 1<<0,
	ISSM_EP_RECORDING_TYPE_DVR		= 1<<1,
	ISSM_EP_RECORDING_TYPE_LIVE		= 1<<2,
	ISSM_EP_RECORDING_TYPE_PLAYBACK	= 1<<3,
} ISSM_EP_RECORDING_TYPE;

typedef enum {
	ISSM_EP_TRACK_TYPE_NONE			= 0,
	ISSM_EP_TRACK_TYPE_VIDEO		= 1<<0,
	ISSM_EP_TRACK_TYPE_AUDIO		= 1<<1,
	ISSM_EP_TRACK_TYPE_APPLICATION	= 1<<2,
	ISSM_EP_TRACK_TYPE_BACKCHANNEL	= 1<<3,
} ISSM_EP_TRACK_TYPE;

typedef enum {
	ISSM_EP_ENCRYPT_TYPE_NONE		= 0,
	ISSM_EP_ENCRYPT_TYPE_SEED128	= 1<<0,
} ISSM_EP_ENCRYPT_TYPE;

typedef enum {
	ISSM_EP_VIDEO_TYPE_NONE			= 0,
	ISSM_EP_VIDEO_TYPE_H264			= 1<<0,
	ISSM_EP_VIDEO_TYPE_H265			= 1<<1,
	ISSM_EP_VIDEO_TYPE_MJPEG		= 1<<2,
	ISSM_EP_VIDEO_TYPE_DYNAMIC		= 1<<3,
} ISSM_EP_VIDEO_TYPE;

typedef enum {
	ISSM_EP_AUDIO_TYPE_NONE			= 0,
	ISSM_EP_AUDIO_TYPE_MULAW		= 1<<0,
	ISSM_EP_AUDIO_TYPE_MULAW_IN		= 1<<1,
	ISSM_EP_AUDIO_TYPE_AAC			= 1<<2,
	ISSM_EP_AUDIO_TYPE_DYNAMIC		= 1<<3,
} ISSM_EP_AUDIO_TYPE;

typedef enum {
	ISSM_EP_APPLICATION_TYPE_NONE	= 0,
	ISSM_EP_APPLICATION_TYPE_ONVIF	= 1<<0,
} ISSM_EP_EXTENTION_TYPE;

enum ISSM_TM_RTSP_STATUS {
	ISSM_TM_RTSP_STATUS_NONE			= 0,
	ISSM_TM_RTSP_STATUS_REQ				= 1<<0,
	ISSM_TM_RTSP_STATUS_STREAMING		= 1<<2,
	ISSM_TM_RTSP_STATUS_PAUSE			= 1<<3,
	ISSM_TM_RTSP_STATUS_CLOSE			= 1<<4,
	ISSM_TM_RTSP_STATUS_RESERVED_CLOSE	= 1<<5,
};

typedef enum {
	ISSM_TASK_CONTROL_NONE					= 0,
	ISSM_TASK_CONTROL_GET_BITRATE_STEP		= 1,
	ISSM_TASK_CONTROL_SET_BITRATE_STEP		= 2,
	ISSM_TASK_CONTROL_SET_BW_LIMIT			= 3,
	ISSM_TASK_CONTROL_I_ONLY_ON				= 4,
	ISSM_TASK_CONTROL_I_ONLY_OFF			= 5,
	ISSM_TASK_CONTROL_P_DROP_UNTIL_I		= 6,
	ISSM_TASK_CONTROL_P_DROP_WHEN_I			= 7,
	ISSM_TASK_CONTROL_EMPTY_FRAME_QUEUE		= 8,
	ISSM_TASK_CONTROL_CLOSE					= 9,
	ISSM_TASK_CONTROL_CLOSE_WHEN_QUE_EMPTY	= 10,
	ISSM_TASK_CONTROL_END					= 11,
} ISSM_TASK_CONTROL;


/*
 * ISSM TASK CONTROL Structure
 */
typedef struct _ISSM_TASK_C_SET_BITRATE {
	int bitrate_step;
	int stream_idx;				// 0 : main,	1 : second
	int is_i_only;				// 0 : no,		1 : yes
	int is_worst_step;			// 0 : no,		1 : yes
} ISSM_TASK_C_SET_BITRATE;

typedef struct _ISSM_TASK_C_SET_BW_LIMIT {
	long long bw_limit;				// Bytes
} ISSM_TASK_C_SET_BW_LIMIT;

/*
 * ISSM Tasks Info Structure
 */
typedef struct _ISSM_TASK_INFO {
	int	task_id;
	unsigned char task_uuid[37];
	unsigned char user_agent[100];
	int ep_id;
	char login_id[128];
	char client_ip[64];
	long long session_open_time;

	int internet_protocol;					// ISSM_EP_IP
	int streaming_protocol;
	int recording_type;
	int client_status;						// ISSM_TM_RTSP_STATUS
	long long timeout;
	long long timeout_interval;
	int ttl;
	int mcast_task_id;

	// Standard
	int is_v_track;
	int is_a_track;
	int is_m_track;

	int v_track_s_port1;
	int v_track_s_port2;
	int v_track_c_port1;
	int v_track_c_port2;
	int a_track_s_port1;
	int a_track_s_port2;
	int a_track_c_port1;
	int a_track_c_port2;
	int m_track_s_port1;
	int m_track_s_port2;
	int m_track_c_port1;
	int m_track_c_port2;

	// ITX
	int stream_index;
	int second_stream_change;
	unsigned int start_time;
	unsigned int end_time;
	unsigned long long ch_video_mask;
	unsigned long long ch_audio_mask;
	unsigned long long ch_meta_mask;
	unsigned int client_channel_count;

	// playback
	unsigned char direction;
	unsigned char speed;
} ISSM_TASK_INFO;

typedef struct _ISSM_TASK_INFOS {
	unsigned int task_cnt;
	ISSM_TASK_INFO *task_info;
} ISSM_TASK_INFOS;


#define EEE printf("[%s][%d] ISSM_ERROR\n", __FUNCTION__, __LINE__);
#define ISSM_ERR_P(arg) printf("[%s][%d] ISSM_ERROR : %s\n", __FUNCTION__, __LINE__, arg);


#endif
