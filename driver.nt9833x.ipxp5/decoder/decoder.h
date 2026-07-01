#ifndef __ITX_DECODER_H__
#define __ITX_DECODER_H__

#define DECODER_DEV_NAME        "decoder"
#define DECODER_DEV_NAME_MINOR1 "decoder_minor1"
#define DECODER_DEV_NAME_MINOR2 "decoder_minor2"

#define MODULE_NAME         "ITX_DECODER"
#define MODULE_VENDOR       "ITX security"
#define DOT                 "."

#define MODULE_MAJOR        "1"
#define MODULE_MINOR        "0"
#define MODULE_BUILD        "002"

#define DECODER_CHANNEL_NR                  16

/**
	must same -> include/nf_video_type.h in nf_host
**/
typedef enum _DECODER_VIDEO_IN_TYPE_E
{
	DECODER_IN_TYPE_UNKNOWN                 = 0,
	// 270Mbps
	DECODER_IN_TYPE_720x487i_60             = 1,
	DECODER_IN_TYPE_720x576i_50             = 2,
	// 1.485Gbps
	DECODER_IN_TYPE_1280x720p60_TYPE1       = 3,
	DECODER_IN_TYPE_1280x720p50             = 4,
	DECODER_IN_TYPE_1280x720p30_TYPE1       = 5,
	DECODER_IN_TYPE_1280x720p25             = 6,
	DECODER_IN_TYPE_1280x720p24_TYPE1       = 7,
	DECODER_IN_TYPE_1920x1080i60_TYPE1      = 8,
	DECODER_IN_TYPE_1920x1080i50            = 9,
	DECODER_IN_TYPE_1920x1080p30_TYPE1      = 10,
	DECODER_IN_TYPE_1920x1080p25            = 11,
	DECODER_IN_TYPE_1920x1080p24_TYPE1      = 12,
	// 1.485/1.001Gbps
	DECODER_IN_TYPE_1280x720p60_TYPE2       = 13,       // filed rate 1.001
	DECODER_IN_TYPE_1280x720p30_TYPE2       = 14,
	DECODER_IN_TYPE_1280x720p24             = 15,
	DECODER_IN_TYPE_1920x1080i60_TYPE2      = 16,
	DECODER_IN_TYPE_1920x1080p30_TYPE2      = 17,
	DECODER_IN_TYPE_1920x1080p24_TYPE2      = 18,
	// 2.97Gbps
	DECODER_IN_TYPE_1920x1080p60_TYPE1      = 19,
	DECODER_IN_TYPE_1920x1080p50            = 20,
	// 2.97Gbps/1.001Gbps
	DECODER_IN_TYPE_1920x1080p60_TYPE2      = 21,

	DECODER_IN_TYPE_SD                      = 22,
	DECODER_IN_TYPE_VDLOSS                  = 23,

	DECODER_IN_TYPE_1536P20                 = 24,

	DECODER_IN_TYPE_MAX_NR
} DECODER_VIDEO_IN_TYPE;

typedef enum _DECODER_VIDEO_VALUE_E
{
	DECODER_IN_TYPE_VAL_UNKNOWN                 = 0x0,
	// 270Mbps
	DECODER_IN_TYPE_VAL_720x487i_60             = 0x1,
	DECODER_IN_TYPE_VAL_720x576i_50             = 0x2,
	// 1.485Gbps
	DECODER_IN_TYPE_VAL_1280x720p60_TYPE1       = 0x3,
	DECODER_IN_TYPE_VAL_1280x720p50             = 0x4,
	DECODER_IN_TYPE_VAL_1280x720p30_TYPE1       = 0x5,
	DECODER_IN_TYPE_VAL_1280x720p25             = 0x6,
	DECODER_IN_TYPE_VAL_1280x720p24_TYPE1       = 0x7,
	DECODER_IN_TYPE_VAL_1920x1080i60_TYPE1      = 0x8,
	DECODER_IN_TYPE_VAL_1920x1080i50            = 0x9,
	DECODER_IN_TYPE_VAL_1920x1080p30_TYPE1      = 0xA,
	DECODER_IN_TYPE_VAL_1920x1080p25            = 0xB,
	DECODER_IN_TYPE_VAL_1920x1080p24_TYPE1      = 0xC,
	// 1.485/1.001Gbps
	DECODER_IN_TYPE_VAL_1280x720p60_TYPE2       = 0xD,      // filed rate 1.001
	DECODER_IN_TYPE_VAL_1280x720p30_TYPE2       = 0xE,
	DECODER_IN_TYPE_VAL_1280x720p24             = 0xF,
	DECODER_IN_TYPE_VAL_1920x1080i60_TYPE2      = 0x10,
	DECODER_IN_TYPE_VAL_1920x1080p30_TYPE2      = 0x11,
	DECODER_IN_TYPE_VAL_1920x1080p24_TYPE2      = 0x12,
	// 2.97Gbps
	DECODER_IN_TYPE_VAL_1920x1080p60_TYPE1      = 0x13,
	DECODER_IN_TYPE_VAL_1920x1080p50            = 0x14,
	// 2.97Gbps/1.001Gbps
	DECODER_IN_TYPE_VAL_1920x1080p60_TYPE2      = 0x15,

	DECODER_IN_TYPE_VAL_SD                      = 0x16,

	DECODER_IN_TYPE_VAL_VDLOSS                  = 0x17,

	DECODER_IN_TYPE_VAL_3M                      = 0x19,
	DECODER_IN_TYPE_VAL_5M                      = 0x1A,
	DECODER_IN_TYPE_VAL_4M                      = 0x1B,
	DECODER_IN_TYPE_VAL_4M_QHD                  = 0x1C,

	DECODER_IN_TYPE_1024x1536p                  = 0x1D,     // 3M Half
	DECODER_IN_TYPE_1344x1520p                  = 0x1E,     // 4M Half
	DECODER_IN_TYPE_1296x1944p                  = 0x1F,     // 5M Half
	DECODER_IN_TYPE_1280x1440p                  = 0x20,     // 4M_QHD Half

	DECODER_IN_TYPE_VAL_8M                      = 0x26,     // 8M
	DECODER_IN_TYPE_VAL_8M_HALF					= 0x27,     // 8M Half

} DECODER_VIDEO_VALUE;

// must sync wiht nf_host's nf_event.h
typedef enum _DECODER_HDCAM_TYPE_E
{
	DECODER_ANALOG_TYPE_TVI_G      = 0,        // TVI General
	DECODER_ANALOG_TYPE_TVI_H      = 1,        // TVI Hikvision
	DECODER_ANALOG_TYPE_AHD        = 2,
	DECODER_ANALOG_TYPE_EXSDI      = 3,
	DECODER_ANALOG_TYPE_SD         = 4,
	DECODER_ANALOG_TYPE_HDSDI      = 5,

	DECODER_ANALOG_TYPE_3M         = 6,
	DECODER_ANALOG_TYPE_5M         = 7,
	DECODER_ANALOG_TYPE_IPCAM      = 8,

	DECODER_ANALOG_TYPE_CVI        = 9,

	DECODER_ANALOG_TYPE_3M_TVI     = 6,        // Same DECODER_ANALOG_TYPE_3M
	DECODER_ANALOG_TYPE_3M_AHD     = 11,

	DECODER_ANALOG_TYPE_4M_AHD     = 12,
	DECODER_ANALOG_TYPE_4M_TVI     = 13,

	DECODER_ANALOG_TYPE_5M_TVI     = 7,
	DECODER_ANALOG_TYPE_5M_AHD     = 15,

	DECODER_ANALOG_TYPE_6M_TVI     = 16,
	DECODER_ANALOG_TYPE_6M_AHD     = 17,

	DECODER_ANALOG_TYPE_8M_TVI     = 18,
	DECODER_ANALOG_TYPE_8M_AHD     = 19,

	DECODER_ANALOG_TYPE_QHD_TVI    = 20,
	DECODER_ANALOG_TYPE_QHD_AHD    = 21,


	DECODER_ANALOG_TYPE_AUTO       = 100,

	DECODER_ANALOG_TYPE_MAX

} DECODER_ANALOG_TYPE;

typedef enum _DECODER_IDX_E     // Must Be Same to NF_SYSMAN_DECODER_ITX --> nf_host include/nf_sysman.h
{
	DECODER_IDX_CX26824         = 0,
	DECODER_IDX_CX26844         = 1,
	DECODER_IDX_CX26828         = 2,
	DECODER_IDX_CX26848         = 3,
	DECODER_IDX_CX25930         = 4,
	DECODER_IDX_IDEN1100        = 5,
	DECODER_IDX_TW2968          = 6,
	DECODER_IDX_TW2964          = 7,
	DECODER_IDX_TP2802          = 8,
	DECODER_IDX_NVP191X         = 9,
	DECODER_IDX_NVP6124         = 10,
	DECODER_IDX_NVP6114A        = 11,
	DECODER_IDX_HDSDI           = 12,
	DECODER_IDX_EN334           = 13,
	DECODER_IDX_EN332           = 14,
	DECODER_IDX_EN332S          = 13,
	DECODER_IDX_TP2833          = 15,
	DECODER_IDX_TP2833C         = 16,
	DECODER_IDX_TP2834          = 17,

	DECODER_IDX_TP2826C         = 18,
	DECODER_IDX_TP2827C         = 19,

	DECODER_IDX_TP2830			= 21,
	DECODER_IDX_TP2831			= 22,

	DECODER_IDX_MAX             = 30,

	DECODER_IDX_NONE            = 0xfe
} DECODER_IDX;

typedef enum _ITX_AUDIO_CH_E
{
	ITX_AUDIO_PB        = 0xFF
} ITX_AUDIO_CH;

typedef enum _DECODER_CNTL_EQ_E
{
	DECODER_EQ_OFF  = 0,
	DECODER_EQ_ON   = 1
} DECODER_CNTL_EQ;

struct decoder_debug_reg {
	unsigned char   dev;
	unsigned short   addr;
	unsigned int     data;
};

struct decoder_debug_reg_dump {
	unsigned char   dev;
	unsigned short   addr_start;
	unsigned short   addr_end;
};

struct decoder_video_picture {
	unsigned int    channel;
	unsigned int    brightness;
	unsigned int    hue;
	unsigned int    colour;
	unsigned int    contrast;
	unsigned int    sharpness;
	int             idx_decoder;
	unsigned int    rsvd1;
	unsigned int    rsvd2;
};

struct decoder_motion_data {
	int ch;
	int stream_num;
	int width;
	int height;
	u_int timestamp;
	u_int timestampl;
	u_char mraw[256];
};

#define DECODER_MD_CELL_NUM         (20 * 12)       // Sony effio mode
struct decoder_conf_md {
	int is_on;
	int ch;

	unsigned int is_pal;
	unsigned int sens_thresh;

	u_char mask_md_area[DECODER_MD_CELL_NUM];
};

typedef struct _cx26828_image_adjust
{
	unsigned char chip;
	unsigned char chn;
	unsigned char hue;
	unsigned char contrast;
	unsigned char brightness;
	unsigned char saturation;
	unsigned char sharpness;
	unsigned long item_sel;/* use such as "CX26828_SET_HUE|CX26828_SET_CONTRAST" */
} cx26828_image_adjust;

struct decoder_raster_cntl {
	int             idx;        // decoder idx
	int ch;
	int is_enable;
};

struct decoder_raster_cntl_once {
	unsigned int	mask_xor;
	unsigned int	mask;
};

struct decoder_cntl_delay {
	int         type_camera;
	int         idx;        // decoder idx
	int         ch;
	u_char      data;
};

struct decoder_cntl_ucc {
	int         idx;        // decoder idx
	int         ch;
	char        camid;
	u_char      cmd;
	u_int       param;
	u_int       mode;
};

struct decoder_cntl_loop {
	int         idx;        // decoder idx
	int         ch;
	int         is_enable;
};

struct decoder_video_type {
	u_int           status;
	char            type[DECODER_CHANNEL_NR];
	int             type_camera[DECODER_CHANNEL_NR];
	int             fps[DECODER_CHANNEL_NR];
}__attribute__((packed));

struct decoder_cntl_eq {
	int         idx;        // decoder idx
	int         ch;
	int         is_enable;
};

struct decoder_cntl_dump {
	int             is_read;
	int             idx;        // decoder idx
	int             chip;
	u_short         addr;
	u_char          data_read;
	int             data_read_word;
	u_char          data_write;
	u_int           data_write_word;
};

typedef struct {
	unsigned char channel;
	unsigned char command;
	unsigned char mode;
	unsigned int wait;
	unsigned int param;
}PTZ_DATA;

typedef struct decoder_cntl_scanmode {
	int             ch;
	int             mode;
	int             rsvd0;
	int             rsvd1;
} DECODER_SCANMODE;

typedef struct decoder_cntl_vloss {
	int             ch;
	int             is_vloss;
	int             rsvd1;
	int             rsvd2;
} DECODER_CNTL_VLOSS;

// For TP28xx
typedef struct decoder_cntl_state {
	int             chip;
	int             ch;
	int             state;
	int             rsvd0;
	int             rsvd1;
} DECODER_STATE;

typedef enum _DECODER_MODE_STATE_E {
	DECODER_MODE_STATE_TVI      = 0,
	DECODER_MODE_STATE_AHD      = 1,
	DECODER_MODE_STATE_CVBS     = 3,
	DECODER_MODE_STATE_HDC      = 4,
	DECODER_MODE_STATE_AHD_3M18 = 5,
	DECODER_MODE_STATE_AHD_3M25 = 6,
	DECODER_MODE_STATE_AHD_4M25 = 7,
	DECODER_MODE_STATE_AHD_4M15 = 8,
	DECODER_MODE_STATE_HDC_QHD  = 9,

	DECODER_MODE_STATE_HDSDI    = 10,
	DECODER_MODE_STATE_TVI_PELCO_C = 14,

} DECODER_MODE_STATE;


/**
 * For Debug
 **/
typedef enum _DECODER_IDX_DBG_E
{
	DECODER_IDX_DBG_AUDIO   = 0,
	DECODER_IDX_DBG_RASTER  = 1,
	DECODER_IDX_DBG_DECODER_INFO = 2,
	DECODER_IDX_DBG_UCC =   3,
	DECODER_IDX_DBG_LOOP        = 6,
	DECODER_IDX_DBG_TIMER			= 7

} DECODER_IDX_DBG;

struct decoder_dbg_audio {
	int ch;
};

struct decoder_dbg_timer {
	int is_stop;
};

struct decoder_dbg {
	int     decoder_idx;
	int     idx_dbg;
	struct decoder_dbg_audio dbg_audio;
	struct decoder_raster_cntl dbg_raster;
	struct decoder_cntl_ucc dbg_ucc;
	struct decoder_cntl_loop dbg_loop;
	struct decoder_dbg_timer dbg_timer;
};

struct decoder_std {
	int ch;
	int std;
};

struct decoder_mode {
	int ch;
	int mode;
	int std;
};

struct decoder_resol {
	int mode[16];
	char resol[16];
};

struct decoder_cntl_offset {
	int ch;
	int x;
	int y;
};

// ITX Ioctl
#define DECODER_IOCTL_MAGIC                     'd'
#define DECODER_IOCTL_MAXNR                     120


#define DECODER_SET_DAC_CH                      _IOR(DECODER_IOCTL_MAGIC, 40 , int)
#define DECODER_SET_DAC_CH1                     _IO(DECODER_IOCTL_MAGIC, 41 )
#define DECODER_SET_DAC_CH2                     _IO(DECODER_IOCTL_MAGIC, 42 )
#define DECODER_SET_DAC_CH3                     _IO(DECODER_IOCTL_MAGIC, 43 )
#define DECODER_SET_DAC_CH4                     _IO(DECODER_IOCTL_MAGIC, 44 )

#define DECODER_SET_DAC_PLAYBACK                _IO(DECODER_IOCTL_MAGIC, 45 )
#define DECODER_SET_DAC_MUTE                    _IOW(DECODER_IOCTL_MAGIC, 46 , int)
#define DECODER_SET_DAC_MUTE                    _IOW(DECODER_IOCTL_MAGIC, 46 , int)
#define DECODER_SET_PICTURE                     _IOW(DECODER_IOCTL_MAGIC, 47, struct decoder_video_picture)
#define DECODER_GET_VIDEOLOSS                   _IOR(DECODER_IOCTL_MAGIC, 48, unsigned int)         /* video loss */
#define DECODER_SET_NTSC                        _IO(DECODER_IOCTL_MAGIC, 49)                        /* ntsc tbl setting */
#define DECODER_SET_PAL                         _IO(DECODER_IOCTL_MAGIC, 50)                        /* pal tbl setting */
#define DECODER_SET_VL_ONOFF                    _IOW(DECODER_IOCTL_MAGIC, 51, unsigned int)
#define DECODER_SET_MD                          _IOW(DECODER_IOCTL_MAGIC, 52, struct decoder_conf_md)
#define DECODER_SET_MOTION_FLAG_ONOFF           _IOW(DECODER_IOCTL_MAGIC, 53, unsigned int)
#define DECODER_GET_MOTION_CELL                 _IOW(DECODER_IOCTL_MAGIC, 54, struct decoder_motion_data)
#define DECODER_GET_SIGTYPE                     _IOR(DECODER_IOCTL_MAGIC, 55, struct decoder_video_type)
#define DECODER_SET_VIDEOLOSS_POLLING_TIME      _IOR(DECODER_IOCTL_MAGIC, 56, int)
#define DECODER_DUMP                            _IOR(DECODER_IOCTL_MAGIC, 57, int)
#define DECODER_GET_STATUS                      _IOWR(DECODER_IOCTL_MAGIC, 58, struct decoder_debug_reg)
#define DECODER_SET_STATUS                      _IOW(DECODER_IOCTL_MAGIC, 59, struct decoder_debug_reg)

#define DECODER_RD_BYTE                         _IOWR(DECODER_IOCTL_MAGIC,  60, struct decoder_debug_reg)
#define DECODER_WR_BYTE                         _IOW(DECODER_IOCTL_MAGIC,   61, struct decoder_debug_reg)

#define DECODER_PART_DUMP                       _IOR(DECODER_IOCTL_MAGIC, 62, struct decoder_debug_reg_dump)

#define DECODER_SET_DEBOUNCE_SIGNAL             _IOR(DECODER_IOCTL_MAGIC, 70, unsigned int)
#define DECODER_GET_CAMERA_SIGNAL_STATUS        _IOR(DECODER_IOCTL_MAGIC, 71, unsigned int)
#define DECODER_DUMP_NEW                        _IOR(DECODER_IOCTL_MAGIC, 72, struct decoder_cntl_dump)
#define DECODER_CNTL_DELAY                      _IOR(DECODER_IOCTL_MAGIC, 73, struct decoder_cntl_delay)
#define DECODER_CNTL_EQ                         _IOW(DECODER_IOCTL_MAGIC, 74, struct decoder_cntl_eq)

// For CX25930
#define DECODER_CNTL_RASTER                     _IOR(DECODER_IOCTL_MAGIC, 80, struct decoder_raster_cntl)
#define DECODER_CNTL_RASTER_ONCE                _IOR(DECODER_IOCTL_MAGIC, 81, struct decoder_raster_cntl_once)

#define DECODER_SET_PTZ_CMD                     _IOW(DECODER_IOCTL_MAGIC, 90, PTZ_DATA)

#define DECODER_SET_SCANMODE                    _IOW(DECODER_IOCTL_MAGIC, 91, DECODER_SCANMODE)
#define DECODER_VIDEO_RESCAN                    _IOW(DECODER_IOCTL_MAGIC, 92, DECODER_SCANMODE)
#define DECODER_SET_SCANMODE_HOST               _IOW(DECODER_IOCTL_MAGIC, 93, DECODER_SCANMODE)

#define DECODER_CNTL_FORCE_VLOSS                _IOW(DECODER_IOCTL_MAGIC, 94, struct decoder_cntl_vloss)

#define DECODER_CNTL_GET_STD                    _IOW(DECODER_IOCTL_MAGIC, 96, struct decoder_std)
#define DECODER_CNTL_GET_MODE                   _IOW(DECODER_IOCTL_MAGIC, 97, struct decoder_mode)
#define DECODER_VIDEO_INIT                      _IOW(DECODER_IOCTL_MAGIC, 98, struct decoder_resol)
#define DECODER_CNTL_DISP_OFFSET                _IOW(DECODER_IOCTL_MAGIC, 99, struct decoder_cntl_offset)

#define DECODER_DEBUG                           _IOW(DECODER_IOCTL_MAGIC, 101, struct decoder_dbg)

#endif

