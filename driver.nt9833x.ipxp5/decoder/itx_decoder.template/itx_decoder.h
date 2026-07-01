#ifndef __ITX_DECODER_H__
#define __ITX_DECODER_H__

#define DECODER_DEV_NAME		"decoder"
#define DECODER_DEV_NAME_MINOR1	"decoder_minor1"
#define DECODER_DEV_NAME_MINOR2	"decoder_minor2"

#define MODULE_NAME         "ITX_DECODER"
#define MODULE_VENDOR       "ITX security"
#define DOT                 "."

#define MODULE_MAJOR        "1"
#define MODULE_MINOR        "0"
#define MODULE_BUILD        "002"

#define DECODER_CHANNEL_NR					16

/**
	must same -> include/nf_video_type.h in nf_host
**/
typedef enum _DECODER_VIDEO_IN_TYPE_E
{
	DECODER_IN_TYPE_UNKNOWN                 = 0,
	// 270Mbps
	DECODER_IN_TYPE_720x487i_60             = 1,
	VIDEO_IN_TYPE_720x576i_50               = 2,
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
	DECODER_IN_TYPE_VDLOSS					= 23,
	DECODER_IN_TYPE_MAX_NR
} DECODER_VIDEO_IN_TYPE;

typedef enum _DECODER_VIDEO_VALUE_E
{
	DECODER_IN_TYPE_VAL_UNKNOWN                   = 0x0,
	// 270Mbps
	DECODER_IN_TYPE_VAL_720x487i_60               = 0x1,
	DECODER_IN_TYPE_VAL_720x576i_50               = 0x2,
	// 1.485Gbps
	DECODER_IN_TYPE_VAL_1280x720p60_TYPE1         = 0x3,
	DECODER_IN_TYPE_VAL_1280x720p50               = 0x4,
	DECODER_IN_TYPE_VAL_1280x720p30_TYPE1         = 0x5,
	DECODER_IN_TYPE_VAL_1280x720p25               = 0x6,
	DECODER_IN_TYPE_VAL_1280x720p24_TYPE1         = 0x7,
	DECODER_IN_TYPE_VAL_1920x1080i60_TYPE1        = 0x8,
	DECODER_IN_TYPE_VAL_1920x1080i50              = 0x9,
	DECODER_IN_TYPE_VAL_1920x1080p30_TYPE1        = 0xA,
	DECODER_IN_TYPE_VAL_1920x1080p25              = 0xB,
	DECODER_IN_TYPE_VAL_1920x1080p24_TYPE1        = 0xC,
	// 1.485/1.001Gbps
	DECODER_IN_TYPE_VAL_1280x720p60_TYPE2         = 0xD,      // filed rate 1.001
	DECODER_IN_TYPE_VAL_1280x720p30_TYPE2         = 0xE,
	DECODER_IN_TYPE_VAL_1280x720p24               = 0xF,
	DECODER_IN_TYPE_VAL_1920x1080i60_TYPE2        = 0x10,
	DECODER_IN_TYPE_VAL_1920x1080p30_TYPE2        = 0x11,
	DECODER_IN_TYPE_VAL_1920x1080p24_TYPE2        = 0x12,
	// 2.97Gbps
	DECODER_IN_TYPE_VAL_1920x1080p60_TYPE1        = 0x13,
	DECODER_IN_TYPE_VAL_1920x1080p50              = 0x14,
	// 2.97Gbps/1.001Gbps
	DECODER_IN_TYPE_VAL_1920x1080p60_TYPE2        = 0x15,

	DECODER_IN_TYPE_VAL_SD                        = 0x16,

	DECODER_IN_TYPE_VAL_VDLOSS                    = 0x17,
} DECODER_VIDEO_VALUE;		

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
struct drcoder_conf_md {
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

struct drcoder_raster_cntl {
	int ch;
	int is_enable;
};

struct decoder_video_type {
	u_int           status;
	char            type[DECODER_CHANNEL_NR];
}__attribute__((packed));

// ITX Ioctl
#define DECODER_IOCTL_MAGIC                     'd'
#define DECODER_IOCTL_MAXNR						100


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
#define DECODER_SET_MD                          _IOW(DECODER_IOCTL_MAGIC, 52, struct drcoder_conf_md)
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

#define DECODER_SET_DEBOUNCE_SIGNAL				_IOR(DECODER_IOCTL_MAGIC, 70, unsigned int)
#define DECODER_GET_CAMERA_SIGNAL_STATUS        _IOR(DECODER_IOCTL_MAGIC, 71, unsigned int)

// For CX25930
#define DECODER_CNTL_RASTER						_IOR(DECODER_IOCTL_MAGIC, 80, struct drcoder_raster_cntl)

#endif

