#ifndef _GOBJ_MEDIA_H_
#define _GOBJ_MEDIA_H_

#include "gobj.h"
#include "gobjbuddybuffer.h"
#include "gobjlistbuffer.h"

typedef enum
{
	GOBJ_ID_IPLIVE = 0,
	GOBJ_ID_PLAYBACK = 1,
	GOBJ_ID_NUN
} GOBJSRC_ID;

typedef enum {
	GOBJ_MEDIA_SOURCE_DEC_MAIN,
	GOBJ_MEDIA_SOURCE_DEC_COMMON
} GOBJMediaSourceType;

typedef struct _GOBJDecPort GOBJDecPort;
struct _GOBJDecPort
{
        int GOBJ_MAX_IPLIVE_CHANNEL;
        int GOBJ_MAX_IPLIVE_1ST_CHANNEL;
        int GOBJ_MAX_IPLIVE_2ND_CHANNEL;

        int GOBJ_MAX_PLAYBACK_CHANNEL;
        int GOBJ_MAX_PLAYBACK_1ST_CHANNEL;
        int GOBJ_MAX_PLAYBACK_2ND_CHANNEL;

        int GOBJ_MAX_IPLIVE_COMMON_CHANNEL;
        int GOBJ_MAX_IPLIVE_COMMON_1ST_CHANNEL;
        int GOBJ_MAX_IPLIVE_COMMON_2ND_CHANNEL;

        int GOBJ_IPLIVE_CHANNEL_OFFSET;
        int GOBJ_IPLIVE_1ST_CHANNEL_OFFSET;
        int GOBJ_IPLIVE_2ND_CHANNEL_OFFSET;

        int GOBJ_PLAYBACK_CHANNEL_OFFSET;
        int GOBJ_PLAYBACK_1ST_CHANNEL_OFFSET;
        int GOBJ_PLAYBACK_2ND_CHANNEL_OFFSET;

        int GOBJ_IPLIVE_COMMON_CHANNEL_OFFSET;
        int GOBJ_IPLIVE_COMMON_1ST_CHANNEL_OFFSET;
        int GOBJ_IPLIVE_COMMON_2ND_CHANNEL_OFFSET;
        	
        int GOBJ_AV_PORT;		
        int GOBJ_MAX_MAIN_DISP_PORT;
        int GOBJ_MAX_COMMON_DISP_PORT;
};

#define GOBJ_MAX_ANALOG_LIVE_CHANNEL 32
#define GOBJ_MAX_AV_PORT 512
#define GOBJ_ANALOG_VIDEO_PORT_NUM     32
#define GOBJ_DECODE_VIDEO_PORT_NUM   32

//#define GOBJ_MAX_MEDIA_PORT (20) /*depend on HW */
#define GOBJ_MAX_MEDIA_PORT ( \
		GOBJ_DECODE_VIDEO_PORT_NUM  \
		)   /*depend on HW */

/*
 * typedef 
 */
typedef void *(*GOBJDecodeFxnStartup) (int channel_id);
typedef int (*GobjMediaFxnGetJpegStream) (int ch, void *jpeg_buf, int width, int height, int size);
typedef void (*GOBJmediaPipeFxnCbHandoff)(GObject *buffer, gpointer user_data);
typedef struct _GOBJDecodeParam GOBJDecodeParam;

typedef enum
{
	GOBJ_MEDIA_NR_str_0 = 0,
	GOBJ_MEDIA_NR_str_1 = 1,
	GOBJ_MEDIA_NR_str_2 = 2,
	GOBJ_MEDIA_NR_str_3 = 3,
	GOBJ_MEDIA_NR_str_4 = 4,
	GOBJ_MEDIA_NR_str_5 = 5,
	GOBJ_MEDIA_NR_str_6 = 6,
	GOBJ_MEDIA_NR_str_7 = 7,
	GOBJ_MEDIA_NR_str_8 = 8,
	GOBJ_MEDIA_NR_str_9 = 9,
	GOBJ_MEDIA_NR_str_MAX = 10    
} GOBJMediaNrStrength;

typedef enum {
	GOBJ_JpegSnap_LiveSnap      = 0,
	GOBJ_JpegSnap_LiveStream = 1,
	GOBJ_JpegSnap_PlaySnap     = 2	
}NMFJpegSnap_Mode;

typedef enum
{
	GOBJ_MEDIA_STATUS_STOP = 0,
	GOBJ_MEDIA_STATUS_START = 1
} GOBJMediaStatus;

typedef enum
{
	GOBJ_MEDIA_ENABLE_DECODE_STATE_OFF = 0,
	GOBJ_MEDIA_ENABLE_DECODE_STATE_ON = 1
} GOBJMediaEnableDecodeState;

typedef enum {
	GOBJ_MEDIA_ID_MAIN = 0,
	GOBJ_MEDIA_ID_SUB = 1,
	GOBJ_MEDIA_ID_THIRD = 2,
	GOBJ_MEDIA_ID_THIRD_1 = 3,
    GOBJ_MEDIA_ID_ZERO = 4,
    GOBJ_MEDIA_ID_ZERO_1 = 5,	
	GOBJ_MEDIA_ID_NONE = 6,	
	GOBJ_MEDIA_ID_NUM
}GOBJMediaOutputID;

enum {
	GOBJ_MEDIA_JPEG_ENC_STOP   = 0,
	GOBJ_MEDIA_JPEG_ENC_START  = 1,
};

typedef enum {
	GOBJ_MEDIA_LIVE      = 0,
	GOBJ_MEDIA_PLAYBACK  = 1
}GOBJMediaMode;

typedef struct _GOBJDispMuxUserData_t {
	GOBJMediaOutputID disp_id[4];  //FIXME, DISPMUX_MAX_MEDIA_LAYER
}GOBJDispMuxUserData;

typedef struct _GOBJMediaObj GOBJMediaObj;
struct _GOBJMediaObj
{
	GOBJVideoRect vr[GOBJ_MEDIA_ID_NUM][GOBJ_MAX_MEDIA_PORT];
	gboolean enable_audio;
	void *h_audio;
	gint     dec_port[GOBJ_MAX_AV_PORT];
	GOBJMediaEnableDecodeState enable_decode_state[GOBJ_MAX_AV_PORT];
	gboolean enable_decode_trigger[GOBJ_MAX_AV_PORT];
	gboolean enable_jpeg_live[GOBJ_MAX_AV_PORT];
	GobjMediaFxnGetJpegStream fxn_get_jpeg_live_stream;
	GMutex *mutex;
	GCond *cond_image;
	GMutex *mutex_image;
	GCond *cond_jpeg_img;
	GMutex *mutex_jpeg_img;	
	GOBJMediaUserConfigMode    prev_config_mode[GOBJ_MEDIA_ID_NUM];
	GOBJMediaStatus running_status;
	int disp_channels[GOBJ_MEDIA_ID_NUM][GOBJ_MAX_MEDIA_PORT];
	int disp_width[GOBJ_MEDIA_ID_NUM];
	int disp_height[GOBJ_MEDIA_ID_NUM];
	int disp_channel_num;
	int dispmux_trans_port; /*port for jpeg transcode */
	gboolean skip_pframe_push[GOBJ_MAX_AV_PORT];

	GMutex *mutex_jpegsnap;
	GMutex *mutex_jpeg;
	GCond *cond_jpeg;

	gboolean skip_pframe_signaled[GOBJ_MAX_AV_PORT];

	GOBJ_VIDEO_SRC_PATH video_src[GOBJ_MAX_MEDIA_PORT];
	GOBJ_VIDEO_SRC_PATH video_main_disp_src[GOBJ_MAX_MEDIA_PORT];
	GOBJ_VIDEO_SRC_PATH video_sub_disp_src[GOBJ_MAX_MEDIA_PORT];
	GOBJ_VIDEO_SRC_PATH video_spot_disp_src[GOBJ_MAX_MEDIA_PORT];	

	gint cam_width[GOBJ_MAX_MEDIA_PORT+GOBJ_MAX_MEDIA_PORT];
	gint cam_height[GOBJ_MAX_MEDIA_PORT+GOBJ_MAX_MEDIA_PORT];	
	gboolean is_h_greater_than_w_init[GOBJ_MAX_MEDIA_PORT + GOBJ_MAX_MEDIA_PORT];

	GOBJmediaPipeFxnCbHandoff fxn_get_meta_data;
	int offset_2nd;
};


GOBJMediaObj *gobj_media_new(    GOBJ_VIDEO_OUT_TYPE  *disp_video_type,
		int media_channel_num, /*max 20*/
		int audio_channel_num,  
		int max_disp_layer, 
		int audio_fd,
		void *user_data,
		GobjVideoSignalType *video_signal_type);

/*enable media layer */
int gobj_media_start(GOBJMediaObj *h_media, GOBJVideoRect vr[GOBJ_MAX_MEDIA_PORT], int audio_channel, int layer);

int gobj_media_change(GOBJMediaObj *h_media, GOBJVideoRect vr[GOBJ_MAX_MEDIA_PORT], int audio_channel, gboolean is_fast_change, int layer);


int gobj_media_mode_start(GOBJMediaObj *h_media,
		GOBJMediaUserConfigMode    config_mode,
		int video_window_startx, // start x
		int video_window_starty, // start y     
		int video_window_width,
		int video_window_height,
		int channels[GOBJ_MAX_MEDIA_PORT],     //in
		gboolean coverts[GOBJ_MAX_MEDIA_PORT], //in
		int audio_channel,
		int layer);

int gobj_media_mode_change(GOBJMediaObj *h_media, 
		GOBJMediaUserConfigMode    config_mode,
		int video_window_startx, // start x
		int video_window_starty, // start y
		int video_window_width,
		int video_window_height,
		int channels[GOBJ_MAX_MEDIA_PORT],     //in
		gboolean coverts[GOBJ_MAX_MEDIA_PORT], //in
		int audio_channel,
		int layer);

/*disable media layer */
int gobj_media_stop(GOBJMediaObj *h_media);

int gobj_media_push_buffers(GOBJSRC_ID src_id, GobjListBuffer *list_buffer);

void gobj_media_signal_skip_pframe_release(void);

struct _GOBJDecodeParam
{
	gint dec_port;
	GOBJMediaEnableDecodeState enable_decode_state;
};

int gobj_media_decode_change(GOBJMediaObj *h_media, 
		GOBJDecodeParam dec_param[GOBJ_MAX_AV_PORT],
		int layer
		);


static inline GOBJVideoRect *gobj_media_get_current_vr(GOBJMediaObj *h_media, int layer)
{
	return h_media->vr[layer];
}

int gobj_media_get_user_vr(GOBJMediaObj *h_media,
		GOBJMediaUserConfigMode    config_mode,
		int screen_basex,
		int screen_basey,
		int screen_width,
		int screen_height,
		int channels[GOBJ_MAX_MEDIA_PORT],     //in
		gboolean coverts[GOBJ_MAX_MEDIA_PORT], //in
		GOBJVideoRect *vr,
		int layer
		);

int gobj_media_decode_image(GOBJMediaObj *h_media, 
		gpointer h_iframe_buf, 
		gint width, gint height, 
		guint bits_per_pixel,
		gpointer out_buffer_addr); 

int gobj_media_get_jpeg(GOBJMediaObj *h_media, gpointer h_iframe_buf, int *ch, int *size, gpointer out_buffer_addr);

typedef enum {
	GOBJJpegSnap_LiveSnap      = 0,
	GOBJJpegSnap_LiveStream = 1,
	GOBJJpegSnap_PlaySnap     = 2	
}GOBJJpegSnap_Mode;

int gobj_media_get_jpeg_snapshot(GOBJMediaObj * h_media, int ch, GOBJJpegSnap_Mode snap_mode, 
		GOBJJpegEncSrcSize srcSize, int timeimg, int dst, void *in_data, void **jpeg_buf, 
                                                               int * width, int * height, int * size, unsigned int *time_stamp);

typedef struct _DispmuxEncCbParam GOBJEncodeCbParam;
typedef struct _DispmuxEncodeParam GOBJEncodeParam;
typedef struct _DispmuxMotionCbParam GOBJMdDataCbParam;

typedef int (*GobjMediaFxnGetEncodeStream) (GOBJEncodeCbParam *cbdata, char *stream_buf);
typedef int (*GobjMediaFxnGetMotionData) (GOBJMdDataCbParam *cbdata, char *md_buf);

int gobj_media_register_get_encode_stream(void *h_media,
		GobjMediaFxnGetEncodeStream fxn_get_encode_stream
		);
int gobj_media_register_get_encode_zero_stream(void *h_media,
		GobjMediaFxnGetEncodeStream fxn_get_encode_stream
		);		
int gobj_media_register_get_jpeg_stream(void *h_media,
		GobjMediaFxnGetEncodeStream fxn_get_encode_stream
		);
int gobj_media_register_get_motion_data(void *h_media,
		GobjMediaFxnGetMotionData fxn_get_motion_data
		);
int gobj_media_encode_start(GOBJMediaObj *h_media,
		GOBJEncodeParam encode_param[GOBJ_MAX_ANALOG_LIVE_CHANNEL*2]    /* 1st and 2nd stream */
		);
int gobj_media_encode_change(  void *h_media,
		unsigned int ch_mask, 
		unsigned int cam_evt_ch_mask,
		GOBJEncodeParam *param, int max_num_param);

typedef void (*GOBJMediaResolutionChangedCb)(
    int channel,
    int width,
    int height,
    int source,
    void *user_data
);

extern GOBJMediaResolutionChangedCb g_gobj_media_res_changed_cb;
extern void *g_gobj_media_res_changed_user_data;

static inline void
gobj_media_set_resolution_changed_callback(
    GOBJMediaResolutionChangedCb callback,
    void *user_data)
{
    g_gobj_media_res_changed_cb      = callback;
    g_gobj_media_res_changed_user_data = user_data;
}	

typedef GOBJMediaResolutionChangedCb GOBJPlaybackResolutionChangedCb;
extern GOBJPlaybackResolutionChangedCb g_gobj_playback_res_changed_cb;
extern void *g_gobj_playback_res_changed_user_data;

static inline void
gobj_media_set_playback_resolution_changed_callback(
    GOBJPlaybackResolutionChangedCb callback,
    void *user_data)
{
    g_gobj_playback_res_changed_cb      = callback;
    g_gobj_playback_res_changed_user_data = user_data;
}

int dispmux_put_audio_stream(void *h_audio, void *h_stream_buf, char *stream_buf, int stream_size,  int codec_type /*TBD*/);

typedef struct _DispmuxPrivacy_t GOBJCapCoverParam;
int gobj_media_capture_cover_create(  int ch, int objId, GOBJCapCoverParam param );
int gobj_media_capture_cover_change_param(  int ch, int objId, GOBJCapCoverParam param );
int gobj_media_capture_cover_destroy( int ch, int objId );
int gobj_media_pip_layer_enable( int layer );
int gobj_media_pip_layer_disable( int layer );
int gobj_media_sd_enable( int layer );
int gobj_media_sd_disable( int layer );
int gobj_media_pip_ch_hide( int layer, int ch, int mode );
int gobj_media_pip_ch_show( int layer, int ch, int mode );
int gobj_media_get_pm_cell_block_size( int ch, GOBJDispPMProfile *pm_profile );
int gobj_media_set_nr( int ch, GOBJMediaNrStrength strength );
int gobj_media_set_video_src(int ch, int src, int layer);
int gobj_media_set_geo_org_channel(char *ch_addr, int chNum, int layer );
GOBJDecPort *gboj_media_get_dec_port();
int gobj_media_queue_flush(int path);
int gobj_media_get_capture_resolution( int ch, int *cap_w, int *cap_h );
int gobj_media_set_cam_rel( int ch_mask, void *rel );
void gobj_media_pause_frame_push(int ch);
int gobj_media_set_main_only_dec(int enable);
#endif  /*_GOBJ_MEDIA_H_*/
