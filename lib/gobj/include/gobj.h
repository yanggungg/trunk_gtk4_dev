#ifndef	__GOBJ_H__
#define	__GOBJ_H__

#define	align(t, s, n)		( (s + n - 1) & ((t)~(n - 1)) )
#define	icodec_align(s, n)	align(u32, sizeof(struct _icodec_header_t) + (s), n)

typedef struct _icodec_header_t icodec_header_t;
typedef unsigned long long u64;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef long long s64;
typedef int s32;
typedef short s16;
typedef char s8;

typedef enum _GOBJ_VIDEO_OUT_TYPE 
{
	GOBJ_VIDEO_OUT_TYPE_1920x1080p60 = 0,
	GOBJ_VIDEO_OUT_TYPE_1920x1080i60 = 1,
	GOBJ_VIDEO_OUT_TYPE_1680x1050p60 = 2,
	GOBJ_VIDEO_OUT_TYPE_1280x720p60 = 3,
	GOBJ_VIDEO_OUT_TYPE_1280x1024p60 = 4,
	GOBJ_VIDEO_OUT_TYPE_1024x768p60 = 5,
	GOBJ_VIDEO_OUT_TYPE_800x600p60 = 6,
	GOBJ_VIDEO_OUT_TYPE_720x576i50 = 7,
	GOBJ_VIDEO_OUT_TYPE_720x480i60 = 8,

	GOBJ_VIDEO_OUT_TYPE_1920x1080p30 = 9,
	GOBJ_VIDEO_OUT_TYPE_1280x720p30  = 10,
	GOBJ_VIDEO_OUT_TYPE_1920x1080p50 = 11,
	GOBJ_VIDEO_OUT_TYPE_1920x1080p25 = 12,	

	GOBJ_VIDEO_OUT_TYPE_1280x1024p75 = 13,
	GOBJ_VIDEO_OUT_TYPE_1280x1024p85 = 14,
	GOBJ_VIDEO_OUT_TYPE_1280x720p50 = 15,

	GOBJ_VIDEO_OUT_TYPE_1024x768p75 = 16, 
	GOBJ_VIDEO_OUT_TYPE_800x600p75 = 17,
	GOBJ_VIDEO_OUT_TYPE_640x480p60 = 18,
	GOBJ_VIDEO_OUT_TYPE_640x480p75 = 19,
	GOBJ_VIDEO_OUT_TYPE_1920x1080i50 = 20,

	GOBJ_VIDEO_OUT_TYPE_1920x1080p24 = 21,
	GOBJ_VIDEO_OUT_TYPE_1280x720p25  = 22,
	GOBJ_VIDEO_OUT_TYPE_1280x720p24  = 23,

	GOBJ_VIDEO_OUT_TYPE_2560x1440p30  = 24,
	GOBJ_VIDEO_OUT_TYPE_2560x1440p60  = 25,
	GOBJ_VIDEO_OUT_TYPE_2560x1600p60  = 26,
	GOBJ_VIDEO_OUT_TYPE_3840x2160p24  = 27,
	GOBJ_VIDEO_OUT_TYPE_3840x2160p25  = 28,
	GOBJ_VIDEO_OUT_TYPE_3840x2160p30  = 29,
	GOBJ_VIDEO_OUT_TYPE_3840x2160p50  = 30,
	GOBJ_VIDEO_OUT_TYPE_3840x2160p60  = 31	
}GOBJ_VIDEO_OUT_TYPE;

typedef enum _GOBJ_CAMERA_RESOL_E
{
	GOBJ_CAMERA_RESOL_1280x720_25p,   // 0
	GOBJ_CAMERA_RESOL_1280x720_30p,   // 1
	GOBJ_CAMERA_RESOL_1280x720_50p,   // 2
	GOBJ_CAMERA_RESOL_1280x720_60p,   // 3
	GOBJ_CAMERA_RESOL_1920x1080_25p,  // 4
	GOBJ_CAMERA_RESOL_1920x1080_30p,  // 5
	GOBJ_CAMERA_RESOL_1920x1080_50i,  // 6
	GOBJ_CAMERA_RESOL_1920x1080_60i,  // 7
	GOBJ_CAMERA_RESOL_960x576,        // 8
	GOBJ_CAMERA_RESOL_960x480,        // 9
	GOBJ_CAMERA_RESOL_720x576,        // 10
	GOBJ_CAMERA_RESOL_720x480,        // 11
	GOBJ_CAMERA_RESOL_2048x1536P_18P, // 12
	GOBJ_CAMERA_RESOL_2560x1440P_15P, // 13
	GOBJ_CAMERA_RESOL_2688x1520P_15P, // 14
	GOBJ_CAMERA_RESOL_2592x1944P_12P, // 15
	GOBJ_CAMERA_RESOL_1024x1536P,     // 16
	GOBJ_CAMERA_RESOL_1280x1440P,	 // 17	
	GOBJ_CAMERA_RESOL_1344x1520P,     // 18     
	GOBJ_CAMERA_RESOL_1296x1944P,     // 19
	GOBJ_CAMERA_RESOL_2048x1536P,     // 20    
	GOBJ_CAMERA_RESOL_2560x1440P,     // 21
	GOBJ_CAMERA_RESOL_2688x1520P,     // 22         
	GOBJ_CAMERA_RESOL_2592x1944P,     // 23
	GOBJ_CAMERA_RESOL_2592x1944P_20P, // 24
	GOBJ_CAMERA_RESOL_2560x2160P,     // 25
	GOBJ_CAMERA_RESOL_3840x2160P,     // 26    
       GOBJ_CAMERA_RESOL_1920x2160P,     // 27
       GOBJ_CAMERA_RESOL_3840x2160P_8P,  // 28	
	GOBJ_CAMERA_RESOL_unknown0,
	GOBJ_CAMERA_RESOL_unknown1,
	GOBJ_CAMERA_RESOL_unknown2,
	GOBJ_CAMERA_RESOL_unknown3,
	GOBJ_MAX_CAMERA_RESOL
}GOBJ_CAMERA_RESOL_E;

typedef enum _GOBJ_CAMERA_TYPE_E
{
	GOBJ_CAMERA_AHD2COMMA0,
	GOBJ_CAMERA_TVI2COMMA0,
	GOBJ_CAMERA_CVI2COMMA0,	
	GOBJ_CAMERA_HDSDI,
	GOBJ_CAMERA_IPCAM,
	GOBJ_MAX_CAMERA_TYPE
}GOBJ_CAMERA_TYPE_E;

typedef enum _GOBJ_SIGNAL_TYPE 
{
	GOBJ_SIGNAL_NTSC = 0,
	GOBJ_SIGNAL_PAL = 1
} GOBJ_SIGNAL_TYPE;

typedef enum _GOBJ_ENC_RC_E
{
	GOBJ_ENC_RC_CBR,
	GOBJ_ENC_RC_VBR,
	GOBJ_ENC_RC_VBR2,	
	GOBJ_ENC_RC_MAX
} GOBJ_ENC_RC_E;

typedef enum
{
	GOBJ_MAIN_SIZE,
	GOBJ_SECOND_SIZE,
	GOBJ_USER_SIZE
} GOBJJpegEncSrcSize;

/* Resolutions */
typedef enum {
	RES_NTSC_NONE		= 0x00,

	RES_NTSC_CIF		= 0x01,
	RES_NTSC_2CIF		= 0x02,
	RES_NTSC_4CIF		= 0x04,
	RES_NTSC_4CIFP		= 0x84,

	RES_PAL_CIF			= 0x11,
	RES_PAL_2CIF		= 0x12,
	RES_PAL_4CIF		= 0x14,
	RES_PAL_4CIFP		= 0x94,

	RES_640x480			= 0x85,
	RES_720x480			= 0x86,
	RES_720x576			= 0x87,
	RES_800x600			= 0x88,
	RES_1024x768		= 0x89,
	RES_1280x1024		= 0x8A,
	RES_1600x1200		= 0x8B,
	RES_1280x720		= 0x8C,
	RES_1920x1080		= 0x8D,
	RES_640x352			= 0x8E,
	RES_640x360			= 0x8F,

	RES_640x360I		= 0x90,
	RES_1280x720I		= 0x92,
	RES_1920x1080I		= 0x93,

	RES_640x400			= 0xA0,
	RES_800x450			= 0xA1,
	RES_1440x900 		= 0xA2,

// a,b¿ ux¿¿  960h ¿¿¿ ¿¿¿ 
	
	RES_320x180			= 0xA3,  	// c

/*	RESERVED Resolutions

	7bit = progressive
	6bit = 960h
	5bit = none
	4bit = is_pal
*/
	// 2015-07-08 ¿¿ 1:26:12 choissi
	// http://222.112.8.34:8080/browse/SWIPXVETHR-441
	
	RES_2304x1296		= 0xA4,  	// d (3M) 16:9
	RES_2048x1536 		= 0xA5,  	// e (3M) 4:3	QXGA 
	RES_2560x1440		= 0xA6,  	// f (3.6M) 16:9 WQHD

	RES_2688x1520 		= 0xA7,  	// g (4M) 16:9
	RES_2560x1600 		= 0xA8,  	// h (4.1M) 16:10 WQXGA
	
	RES_2560x1920 		= 0xA9,  	// i (5M) 4:3 5M IPCAM ActiveX ¿¿ ¿¿¿
	RES_2592x1920 		= 0xAA,  	// j (5M) 4:3 ¿¿ ¿¿¿ / ¿¿ 5M ¿¿ / ¿¿ ¿¿ 5M¿ ¿¿¿ ¿ ¿¿¿¿ ¿¿¿¿ ¿¿ ¿¿
	RES_2592x1944  		= 0xAB,  	// k (5M) 4:3
	RES_2992x1680 		= 0xAC,  	// l (5M) 16:9 (bosh)

	// ¿¿¿ CP8.0¿¿ ¿¿¿¿ ¿¿¿ ¿¿ ¿¿¿ ¿¿¿¿ ¿¿ ¿¿¿
	RES_2880x1800 		= 0xAD,  	// m (5.2M) 16:10 
	RES_3200x1800		= 0xAE,  	// n (5.7M) 16:9 WQXGA+			

	RES_2880x2160		= 0xAF,  	// o (6M) 4:3
	RES_3072x2048 		= 0xE0,  	// p (6M) 3:2  (hikvision)

	RES_3200x2400 		= 0xE1,  	// q (7.7M) 4:3 QUXGA	 
	RES_3840x2160		= 0xE2,  	// r (8M) 16:9	
	RES_2592x1520 		= 0xE3,  	// s (3.9M)
	RES_1920x1440		= 0xE4,
	RES_1920x1536		= 0xE5,
	RES_1344x1520		= 0xE6,
	RES_1296x1944		= 0xE7,
	RES_1280x1440		= 0xE8,
	RES_1024x1536		= 0xE9,
	RES_1280x960		= 0xEA,	

/*
	NF_RES_ 				= 0xE4,  	// t
	NF_RES_ 				= 0xE5,  	// u
	NF_RES_ 				= 0xE6,  	// v
	NF_RES_ 				= 0xE7,  	// w
	NF_RES_ 				= 0xE8,  	// x
	NF_RES_ 				= 0xE9,  	// y
	NF_RES_ 				= 0xEA,  	// z
	NF_RES_ 				= 0xEB,  	// 0
	NF_RES_ 				= 0xEC,  	// 1
	NF_RES_ 				= 0xED,  	// 2
	NF_RES_ 				= 0xEE,  	// 3
	NF_RES_ 				= 0xEF,  	// 4
	
*/	
//  for FISHEYE Camera
    RES_3000x3000                = 0xF1,	// '1'
    RES_2048x2048                = 0xF2,	// '2'
    RES_1280x1280                = 0xF3,	// '3'
    RES_640x640                  = 0xF4,	// '4'
    RES_320x320                  = 0xF5,	// '5'
    RES_2560x1944		 = 0xF6,	// '6'
    RES_2560x1520		 = 0xF7,	// '7'    

//  7G
       RES_1280x1520                = 0xF8,	// '0'
       RES_1280x1944                = 0xF9,	// '8'
       RES_1280x2160                = 0xFa,	// '9'		
       RES_1920x2160                = 0xFb,	// ':'
       RES_2560x2160				   = 0xfc,  // '='    

	RES_960H_NTSC_CIF	= 0x41,
	RES_960H_NTSC_2CIF	= 0x42,
	RES_960H_NTSC_4CIF	= 0x44,
	RES_960H_NTSC_4CIFP	= 0xC4,
			
	RES_960H_PAL_CIF		= 0x51,
	RES_960H_PAL_2CIF	= 0x52,
	RES_960H_PAL_4CIF	= 0x54,
	RES_960H_PAL_4CIFP	= 0xD4,

        // hallway res
	RES_360x640		= 0xB0,
	RES_480x640		= 0xB1,
	RES_480x704		= 0xB2,
	RES_576x704		= 0xB3,
	RES_720x1280		= 0xB4,
	RES_768x1024		= 0xB5,
	RES_1024x1280	= 0xB6,
	RES_1080x1920	= 0xB7,
	RES_1536x2048	= 0xB8,
	RES_1296x2304	= 0xB9,
	RES_1520x2592	= 0xBE,
	RES_1944x2592	= 0xBF,
	RES_2160x3840	= 0xC0	
			
	/* WARNING : whenever you add enum, tell to SST manager and NMF manager. */		
#if 0
	NF_RES_1CIF				= 0x01,
	NF_RES_2CIF				= 0x02, 	
	NF_RES_4CIF				= 0x04,
	NF_RES_4CIFP			= 0x84
#endif	
} icodec_resolution_e;

/* Frame types */
typedef enum {
	FRAME_TYPE_P		= 0,	/* P frame */
	FRAME_TYPE_I		= 1,	/* I frame */
	FRAME_TYPE_NULL		= 2,	/* Null frame */
	FRAME_TYPE_START	= 3,	/* Start frame */
	FRAME_TYPE_END		= 4,	/* End frame (end of clip) */
	FRAME_TYPE_RI		= 5,	/* Reverse I frame */
	FRAME_TYPE_AUDIO	= 10,	/* Audio frame */       //not used(20080828)
	FRAME_TYPE_ENDDATA	= 8,	/* End of data frame(no more data) */
	FRAME_TYPE_STARTDATA= 9		/* Start of data frame(first data of the entire) */	
} icodec_frame_type_e;

/* Codec types */
typedef enum {
	CODEC_TYPE_ICODEC	= 0,	/* ICODEC (traditional) */
	CODEC_TYPE_H264		= 1,	/* H.264 Base Profile, P-ref OTM */
	CODEC_TYPE_H264K	= 2,	/* H.264Base Profile, I-ref(key frame mode) , NF,ANF,ATM */
	CODEC_TYPE_JPEG		= 3,	/* Jpeg */
	CODEC_TYPE_MPEG4K	= 4,	/* Mpeg4 I-ref HTM, UTM*/
	CODEC_TYPE_MPEG4	= 5,	/* Mpeg4 P-ref IPCAM */

	// 2009-11-07 ¿ÀÈÄ 1:37:19 choissi
	CODEC_TYPE_H264MP	= 6,	/* H.264 Main Profile, P-ref */
	CODEC_TYPE_H264MPK	= 7,	/* H.264 Main Profile, I-ref */

	// 2016-03-11 ¿ÀÀü 11:42:07 choissi	
	CODEC_TYPE_H265K   	= 9,	/* H.265 I-ref */
	CODEC_TYPE_H265   	= 10,	/* H.265 P-ref */
	CODEC_TYPE_H265R	= 11,   /* H.265 P-ref for cam reserved ( fixme!! )*/

	CODEC_TYPE_MAX		= 12,

	/* WARNING : whenever you add enum, tell to SST manager and GOBJ manager, and increase MAX value. */	

	// choissi 2008-08-28 ¿ÀÈÄ 8:36:54
	CODEC_TYPE_URAW		= 0,	/* If frametype == AUDIO, uraw */
	CODEC_TYPE_ARAW		= 1,	/* If frametype == AUDIO, araw */
	CODEC_TYPE_G723		= 2,	/* If frametype == AUDIO, g723 */
	//onvif_porting
	CODEC_TYPE_METADATA	= 10,	/* METADATA */	
	CODEC_TYPE_NONE		= 10,	/* don't encoding or transfer */
	//onvif_porting

	/* WARNING : whenever you add enum, tell to SST manager and GOBJ manager. */	

} icodec_codec_type_e;

/* Record reasons */
typedef enum {
	REC_RT_NOTHING		= 0,	/* None */
	REC_RT_TIMER		= 1,	/* By timer (schedule) */
	REC_RT_ALARM		= 2,	/* By alarm */
	REC_RT_MOTION		= 3,	/* By motion */
	REC_RT_USER			= 4,	/* By user event */
	REC_RT_MANUAL		= 5,	/* By manual (panic) */
	REC_RT_PRE			= 6		/* Pre recorded */
} icodec_record_reason_type_e;

//+CFAC, 20110705
typedef enum _GOBJ_QUALITY_E {
	GOBJ_QUALITY_LEVEL01   = 0,
	GOBJ_QUALITY_LEVEL02,
	GOBJ_QUALITY_LEVEL03,
	GOBJ_QUALITY_LEVEL04,
	GOBJ_QUALITY_LEVEL05,
	GOBJ_QUALITY_LEVEL06,
	GOBJ_QUALITY_LEVEL07,
	GOBJ_QUALITY_LEVEL08,
	GOBJ_QUALITY_LEVEL09,
	GOBJ_QUALITY_LEVEL10,
	GOBJ_QUALITY_LEVEL_NUM
}GOBJ_QUALITY_E;

/* I-codec frame header version 1*/
struct _icodec_header_t {
	unsigned char chan;
	unsigned char codec;
	unsigned char flags; /*rec reason, 2nd stream */
	unsigned char version;			/* header version: 3 */
	unsigned int frameSize;			/* Frame size exclude header size */
	unsigned char frameType;
	unsigned char timeStampL;			/* 5 msec sub tick for uTimeStamp */
	unsigned char resolution;
	unsigned char frameRate;
	unsigned int timeStamp;			/* Second tick since 1970 GMT */
	//	u64 timeStamp2;			/* Nanosecond tick since 1970 GMT */
	unsigned long gstBuffer;
	//    unsigned int reserved;	//20101112 code version3
	unsigned short timeStampMS;	//Timestamp msec
	unsigned char extension_version;	//1~10: codec3 header extension version 0: no extension
	unsigned char extension_size_32;	//extension header size
} __attribute__((packed));


typedef enum
{
	CR32 = 32,
	CR16 = 16,
	CR08 = 8,
	CR04 = 4,
	CR02 = 2,
	CR01 = 1,
	CR00 = 0
}icodec_encode_frame_rate_e;

typedef enum
{
	GOBJ_VIDEO_LAYER_0 = 0,
	GOBJ_VIDEO_LAYER_1 = 1,
	GOBJ_VIDEO_LAYER_2 = 2,
	GOBJ_VIDEO_LAYER_3 = 3
} GOBJ_VIDEO_LAYER;

typedef enum _GOBJ_VIDEO_SRC_PATH
{
	GOBJ_VIDEO_CAPTURE = 0,
	GOBJ_VIDEO_DECODER = 1,
	GOBJ_VIDEO_IPCAM   = 2
} GOBJ_VIDEO_SRC_PATH;

typedef enum
{
	GOBJ_VIDEO_ANALOG_SIGNAL,
	GOBJ_VIDEO_DIGITAL_SIGNAL
} GobjVideoSignalType;

typedef enum _GOBJMediaUserConfigMode
{
	GOBJ_MEDIA_USER_LIVE_NONE = 0,     /* blank */
	GOBJ_MEDIA_USER_LIVE_FULL = 1, 
	GOBJ_MEDIA_USER_LIVE_QUAD = 2,     /* 4 */
	GOBJ_MEDIA_USER_LIVE_HEXA_A = 3,   /* 6 */
	GOBJ_MEDIA_USER_LIVE_HEXA_B = 4,   /* 6 */
	GOBJ_MEDIA_USER_LIVE_OCTA_A = 5,   /* 8 */
	GOBJ_MEDIA_USER_LIVE_OCTA_B = 6,   /* 8 */
	GOBJ_MEDIA_USER_LIVE_NONA = 7,     /* 9 */
	GOBJ_MEDIA_USER_LIVE_TRIDECA = 8,  /* 13 */
	GOBJ_MEDIA_USER_LIVE_HEXADECA = 9, /* 16 */
	GOBJ_MEDIA_USER_LIVE_ZOOM = 10,        
	GOBJ_MEDIA_USER_LIVE_HEXA_C = 100, /* 6 for test*/

	GOBJ_MEDIA_USER_PLAY_NONE = 11,        /* blank */
	GOBJ_MEDIA_USER_PLAY_FULL = 12,    
	GOBJ_MEDIA_USER_PLAY_QUAD = 13,        /* 4 */
	GOBJ_MEDIA_USER_PLAY_HEXA_A = 14,  /* 6 */
	GOBJ_MEDIA_USER_PLAY_HEXA_B = 15,  /* 6 */
	GOBJ_MEDIA_USER_PLAY_OCTA_A = 16,  /* 8 */
	GOBJ_MEDIA_USER_PLAY_OCTA_B = 17,  /* 8 */
	GOBJ_MEDIA_USER_PLAY_NONA = 18,        /* 9 */
	GOBJ_MEDIA_USER_PLAY_TRIDECA = 19, /* 13 */
	GOBJ_MEDIA_USER_PLAY_HEXADECA = 20,    /* 16 */
	GOBJ_MEDIA_USER_PLAY_ZOOM  = 21,   
	GOBJ_MEDIA_USER_PLAY_THUMBNAIL  = 22,
	GOBJ_MEDIA_USER_LIVE_VCA = 23,
	GOBJ_MEDIA_USER_PLAY_SMART = 24,	/* Smart search */     
	GOBJ_MEDIA_USER_LIVE_ZOOM_1 = 25,        /* calibration */  
	GOBJ_MEDIA_USER_PLAY_HEXA_C = 101, /* 6 for test */

	GOBJ_MEDIA_USER_LIVE_DECA = 23, /* 10 */
	GOBJ_MEDIA_USER_PLAY_DECA = 24, /* 10 */		

	GOBJ_MEDIA_USER_LIVE_HEXATRICONTA = 30, /* 36 */
	GOBJ_MEDIA_USER_PLAY_HEXATRICONTA = 31, /* 36 */			
		
    GOBJ_MEDIA_USER_LIVE_TETRAICOSA   = 32, /* 24 */	    
    GOBJ_MEDIA_USER_LIVE_DOTRIACONTA = 33, /* 32 */
}GOBJMediaUserConfigMode;

typedef struct _GOBJVideoRect GOBJVideoRect;
struct _GOBJVideoRect
{
	int video_channel_id;
	int out_xpos;
	int out_ypos;
	int out_width;
	int out_height;
	int out_zorder;
	int out_crop_left;
	int out_crop_right;
	int out_crop_top;
	int out_crop_bottom;
	int set_covert; /*covert or clear buffer */
	int video_channel_src;
};

/* callback functions */
typedef void (*DispmuxFxnUnref)(void *h_buf, int size);

struct _DispmuxEncCbParam {
	unsigned int chan;
	unsigned int flags;
	unsigned int bit_rate;
	unsigned int width;
	unsigned int height;
	unsigned int frame_rate;
	unsigned int i_interval;
	unsigned int qp;	
	unsigned int frame_type;
	unsigned int change;
	unsigned int frame_size;
	unsigned long long timestamp;
	unsigned int reserved;
};

struct _DispmuxEncodeParam {
	int ch;
	int gop_i;
	icodec_codec_type_e         codec_type;
	icodec_encode_frame_rate_e  frame_rate;
	icodec_record_reason_type_e rec_reason;
	icodec_resolution_e         resolution;

	//captainnn
	unsigned int width;
	unsigned int height;
	int video_loss;

	//+CFAC, 20110705
	int flags;
	int quality;
	int bit_rate;

	GOBJ_CAMERA_RESOL_E gobj_cam_resol;
	GOBJ_CAMERA_TYPE_E gobj_cam_type;
	GOBJ_ENC_RC_E gobj_enc_rc;

	int reserved;
};

struct _DispmuxMotionCbParam {
	int ch;
	unsigned int width;
	unsigned int height;
	unsigned int stride;
};

/*
 * motion Configration
 */
#define MAX_MD_COL      (11) //(20)
#define MAX_MD_ROW		(24) //(18)	
#define MD_MAX_CHAN     (16)

struct _DispmuxMDCfg_t{
	unsigned char	enable;                 /* 1:enable, 0:disable */
	unsigned char	sensitivity;            /* sensitivity : 0~10, TBD */
	unsigned char	num_block;              /* number of block(s) to detect motion */
	unsigned char	reserved;
	unsigned int	md_area[MAX_MD_ROW];    /* 20x18 motion detection area mask */
}__attribute__((packed));   //76byte

struct _DispmuxMDCmd_t{
	unsigned char	eval_interval;      /* evaluation interval: 1~30[frame] */
	unsigned char	sensor_display;     /* 1:display, 0:no-display*/
	unsigned char	sensor_color;       /* 0:gray, 1:white, 2:red, 3:green, 4:blue, 5:yellow*/
	unsigned char   reserved;
	struct _DispmuxMDCfg_t	md_cfg;
}__attribute__((packed));   //80byte

struct _DispmuxMDRes_t{
	unsigned char	ch;                 /* ch number: 0~15 */
	unsigned char	detected;           /* 1: detected, 0: not detected */
	unsigned char	reserved[2];
	unsigned int	md_area[MAX_MD_ROW];/* 20x18 motion detection area mask */
}__attribute__((packed));   //76byte

/*
 * Privacy Mask
 */

struct _DispmuxRegion_t
{
	int s32X;
	int s32Y;
	unsigned int u32Width;
	unsigned int u32Height;
};

struct _DispmuxPrivacy_t
{
	int s32Show;
	struct _DispmuxRegion_t stRect;
	unsigned int u32Color;
	unsigned int u32Layer;
};

typedef struct _DispmuxPmProfile GOBJDispPMProfile;

#endif
