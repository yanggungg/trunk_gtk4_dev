/* set tabspace4 */
/*******************************************************************************
*  (c) COPYRIGHT 2010 ITXSecurity                                              *
*  ALL RIGHT RESERVED                                                          *
*                                                                              *
********************************************************************************

DESCRIPTION:

................................................................................
*/

#ifndef _DISPMUX_H_
#define _DISPMUX_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#include "gobj.h"

#define DISPMUX_MAX_ENCODE_PORTS	16  // must be same as 'GOBJ_MAX_ANALOG_LIVE_CHANNEL' in
#define DISPMUX_MAX_DECODE_PORTS	18	/*D1x16, HDx1, singlex1 */
#define DISPMUX_MAX_DISPLAY_LAYER   4 //3

#define DISPMUX_MAX_WIDTH       (1920)
#define DISPMUX_MAX_HEIGHT      (1080)

#define DISPMUX_MAX_DUPE_NUM (4) 

#define stm_2nd_width 352 //704 
#define stm_2nd_height 240 //480

#define KB ((unsigned int)1024)

/** \brief Utility define for Megabyte, i.e 1024*1024 bytes */
#define MB (KB*KB)
#define msleep(T) usleep(T*1000)

typedef enum
{
    DISP_MAIN   = 0,
    DISP_SUB    = 1,
    DISP_THIRD  = 2,
    DISP_THIRD_1 = 3,
    DISP_ZERO    = 4,
    DISP_ZERO_1  = 5,
    DISP_NONE    = 6,
    DISP_NUM
} DispmuxDispID;

typedef enum
{
    DISPMUX_E_OK = 0,
    DISPMUX_E_FAIL = -1,
    DISPMUX_E_RUNTIME_CHANGE_FAIL = -2,
    DISPMUX_E_SCALER_FAIL = -3,
    DISPMUX_E_BUF_SIZE_FAIL = -4    
} DispmuxError;

typedef enum
{
	DISPMUX_DISP_LIVE = 0,
	DISPMUX_DISP_PB = 1
} DispmuxDispMode;

typedef enum
{
    DISPMUX_VIDEO_ANALOG_SIGNAL,
    DISPMUX_VIDEO_DIGITAL_SIGNAL
} DispmuxVideoSignalType;

typedef enum
{
    DISPMUX_BOARD_TYPE_INVAILD = 0,
    DISPMUX_BOARD_TYPE_ANF0816 = 1,
    DISPMUX_BOARD_TYPE_ATM0816 = 2,
    DISPMUX_BOARD_TYPE_UTM0816 = 3,
    DISPMUX_BOARD_TYPE_ANF0816_TAKE = 4,
    DISPMUX_BOARD_TYPE_UTM0816_HGB = 5,
    DISPMUX_BOARD_TYPE_ANF0816_HGB  = 6
} DispmuxBoardType;

typedef enum
{
    MAIN_SIZE,
    SECOND_SIZE,
    USER_SIZE
} JpegEncSrcSize;

typedef enum {
    JpegSnap_LiveSnap      = 0,
    JpegSnap_LiveStream = 1,
    JpegSnap_PlaySnap     = 2
} JpegSnap_Mode;

typedef struct _DispmuxJpegParam DispmuxJpegParam;
struct _DispmuxJpegParam
{
    int ch;
    int osd;
    int dst;
    JpegEncSrcSize srcSize;
    JpegSnap_Mode mode;
    int user_width;
    int user_height;    
    int width;
    int height;    
    void *data;
    int size;
    unsigned int timestamp;    
};


/*
 * Encode Param
 */
typedef struct _DispmuxEncodeParam DispmuxEncodeParam;

typedef enum
{
	JPEG_ENC_WEBRA               = 0, // webra(motion sensor menu)
	JPEG_ENC_LIVE                = 1, // live snap
	JPEG_ENC_DIV_DISPLAY         = 2, // swms divs display
	JPEG_ENC_DEC                 = 3, // dec snap
	JPEG_ENC_DEC_PAUSE           = 4, // dec pause snap
	JPEG_ENC_PATH_MAX            = 5 
} JpegEncMode;

typedef struct _DispmuxMDRes_t  DispmuxMDRes_t;
typedef struct _DispmuxMDCfg_t  DispmuxMDCfg_t;

typedef enum
{
    DEC_MAIN = 0,
    DEC_COMMON  = 1,
    DEC_USER    = 2
} DecPath;

typedef struct _DispmuxDecBuffer DispmuxDecBuffer;
struct _DispmuxDecBuffer
{
    DecPath path;
    int dec_port_id;
    void *h_stream_buf;
    char *stream_buf;
    int stream_size;
};

struct _DispmuxPmProfile
{
	int ch;
	int is_support;
	int block_width;
	int block_height;
	int area_num;
};

typedef struct _DispmuxEncCbParam DispmuxEncCbParam;
typedef struct _DispmuxMotionCbParam DispmuxMotionCbParam;

typedef struct _DispmuxPrivacy_t DispmuxPrivacyParam;
typedef struct _DispmuxPmProfile DispmuxPmProfile;

typedef struct _DispmuxEncTableInfo DispmuxEncTableInfo;
struct _DispmuxEncTableInfo
{
	DispmuxEncodeParam params[32]; // 16 + 16
	unsigned int id_mask;    
	unsigned int id_resol_mask;
    int param_num;
};

/*******************************************************************************
 * Function Type
 */
 
/*  decode to input display buffer */
typedef int (*DispmuxFxnPutDecodeSingleStream) (int dec_port_id, 
										void **h_stream_buf,
										char **stream_buf);	//h.264 data start address
/* decode to display buffer */
typedef int (*DispmuxFxnPutDecodeStream) (int dec_port_id, 
										void **h_stream_buf,
										char **stream_buf);	//h.264 data start address

//typedef int (*DispmuxFxnGetEncodeStream) (DispmuxEncCbParam* cbdata,
//										char *stream_buf);	//h.264 data start address
typedef int (*DispmuxFxnGetEncodeStream) (DispmuxEncCbParam* cbdata,
										void *cmux_buf);	//h.264 data start address

typedef int (*DispmuxFxnGetMotionData) (DispmuxMotionCbParam* cbdata,
										void *md_buf);	//motion data start address

									
typedef void (*DispmuxFxnDisplayHandoff) (char **display_buf, 	//Display Framebuffer Handoff function
										GOBJVideoRect *vr, 
										int vr_num, 
                                        int layer
                                        );	 
typedef void (*DispmuxFxnDecodeHandoff) (char **Decode_buf, 		//Decode Framebuffer Handoff function
										int dec_port_id,
										int decode_buf_width,
										int decode_buf_height,
										int size,
										unsigned int jpg_timestamp,
										GOBJVideoRect vr
										); 

typedef void (*DispmuxFxnMotionDetectionCb) (DispmuxMDRes_t *md_res); 

typedef void (*DispmuxFxnJpegEncCb) (char **buf, 		
										int ch,
										int width,
										int height,
										int size,
										unsigned int jpg_timestamp,
										GOBJVideoRect vr); 


/*******************************************************************************
 * APIs
 */
void *dispmux_new(	GOBJ_VIDEO_OUT_TYPE *disp_video_type, 	
						int channel_num, /*max 20*/
						int max_disp_layer,	/*1~3*/
						DispmuxFxnUnref fxn_unref,
                    				int encoding_stream_offset,	/*stream offset for icodec header*/
                    				DispmuxDispID *disp_out_type,
				              DispmuxVideoSignalType *video_signal_type);
/* return: 
 * DISPMUX_E_RUNTIME_CHANGE_FAIL: 
 *          does not support runtime config change in current configuration .
 *          You must do dispmux_stop, change_pipe_config and dispmux_start. 
 */
int dispmux_change_pipe_config(void *h_dispmux);

int dispmux_change_geometry(void *h_dispmux, 	
                    GOBJVideoRect *vr, int vr_num, int layer, int now_change, int mode );

/* display start */
int dispmux_start(void *h_dispmux );

/* display stop */
int dispmux_stop(void *h_dispmux);
/* return: 0 success
		  -1 invalid geometry */

/* Push the decode frame buffer for Pause Zoom (Netra Only)*/
int dispmux_put_decode_stream (  void *h_dispmux,
                                int dec_port_id, void *h_stream_buf, 
								char *stream_buf, 
								int stream_size,
								DecPath path,
								int resol
							 );	//h.264 data start address

int dispmux_put_decode_stream_raw(  void *h_dispmux,
                                int dec_port_id, void *h_stream_buf, 
								char *stream_buf, 
								int stream_size,
								DispmuxFxnDisplayHandoff fxn_display_handoff, // Thumnail
								int resol,
								int width,
								int height
							 );							        

int dispmux_put_list_decode_stream(  void *h_dispmux,
                                                                    DispmuxDecBuffer *listbuffer, int list_cnt);
								
/* Push the decode frame buffer for Pause Zoom (Netra Only)*/
int dispmux_pause_frame(void *h_dispmux, int dec_port_id,  int is_pb);

int dispmux_jpeg_enc(void *h_dispmux , int ch , JpegEncMode flag, DispmuxFxnJpegEncCb fxn_jpeg_cb);

int dispmux_set_time(void *h_dispmux, unsigned long long tick, int set);

int dispmux_set_sys_time_init(void *h_dispmux, unsigned long long time);

int dispmux_set_sys_time_sync(void *h_dispmux, unsigned long long time);

int dispmux_register_get_encode_stream(void *h_dispmux,
								DispmuxFxnGetEncodeStream fxn_get_encode_stream
								);

int dispmux_register_zero_callback(void *h_dispmux, 
									DispmuxEncCbParam *cb_param);

int dispmux_register_get_motion_data(void *h_dispmux,
                                DispmuxFxnGetMotionData fxn_get_md_data
                                );

int dispmux_register_get_jpeg_stream(void *h_dispmux,
                                DispmuxFxnGetEncodeStream fxn_get_encode_stream
                                );

int dispmux_encode_start(void *h_dispmux, 	
								unsigned int port_id_mask,
								DispmuxEncodeParam encode_param[DISPMUX_MAX_ENCODE_PORTS],
								int param_num
						);
						
int dispmux_encode_change(void *h_dispmux,  
						         unsigned int port_id_mask,
                                                    unsigned int port_id_resol_mask,
                                                    DispmuxEncodeParam *encode_param,
                                                    int max_param_num );

int dispmux_capture_set_crop_info( void *h_dispmux, int ch, int x, int y, int w, int h, int onOff );
int dispmux_create_rgn(  void *h_dispmux, int ch, int rgnId, DispmuxPrivacyParam privacy_param );
int dispmux_change_rgn(  void *h_dispmux, int ch, int rgnId, DispmuxPrivacyParam privacy_param );
int dispmux_destroy_rgn( void *h_dispmux, int ch, int rgnId );
int dispmux_pip_layer_disable(void *h_dispmux, int layer);
int dispmux_pip_layer_enable(void *h_dispmux , int layer);	
int dispmux_sd_display_disable( void *h_dispmux, int layer);
int dispmux_sd_display_enable( void *h_dispmux, int layer);
int dispmux_set_cam_rel(void *h_dispmux, int ch_mask, void *rel );
int dispmux_vi_set_config(void *h_dispmux, int ch, int resol, int type, int vloss );
int dispmux_get_rgn_cell_block_size(void *h_dispmux, int ch, DispmuxPmProfile *info );
void dispmux_queue_flush(int path, int chan);
int dispmux_get_disp_resolution(int layer, int *w, int *h);
#endif  /*_DISPMUX_H_*/
