#ifndef __ITX_NVP1918C_H__
#define __ITX_NVP1918C_H__

#define I2C_NAME(x)						(x)->name

#define NVP191X_MAX_NR					4

#define NVP1918A_I2C_ADDR				(0x60)
#define NVP1918B_I2C_ADDR				(0x62)
#define NVP1918C_I2C_ADDR				(0x64)
#define NVP1918D_I2C_ADDR				(0x66)
#define NVP1918_REG_DEV_ID				(0xF4)
#define NVP1918_REG_DEV_REV				(0xF5)
#define NVP1918_DEVICE_PART_ID			(0x82)
#define NVP1914_DEVICE_PART_ID			(0x81)
#define NVP6114_DEVICE_PART_ID			(0x83)

#define NVP191X_MIX_OUTSEL				(0x123)
#define NVP191X_NOVID					(0x1D8)		// Bank1
#define NVP191X_MOTION					(0x1D9)

#define NVP191X_MOTION_CELL_CH0			(0x220)
#define NVP191X_MOTION_CELL_CH1			(0x238)
#define NVP191X_MOTION_CELL_CH2			(0x250)
#define NVP191X_MOTION_CELL_CH3			(0x268)
#define NVP191X_MOTION_CELL_CH4			(0x280)
#define NVP191X_MOTION_CELL_CH5			(0x298)
#define NVP191X_MOTION_CELL_CH6			(0x2B0)
#define NVP191X_MOTION_CELL_CH7			(0x2C8)

#define BANK_SELECT						0xff

#define NVP191X_MIX_OUTSEL_PLAYBACK		0xFF

typedef enum _NVP191X_CHIP_E
{
	NVP191X_CHIP_0		= 0,
	NVP191X_CHIP_1		= 1,
	NVP191X_CHIP_2		= 2,
	NVP191X_CHIP_3		= 3,

} NVP191X_CHIP;

typedef enum _NVP191X_BANK_E
{
	NVP191X_BANK_0		= 0,
	NVP191X_BANK_1		= 1,
	NVP191X_BANK_2		= 2,
	NVP191X_BANK_3		= 3,
	NVP191X_BANK_4		= 4

} NVP191X_BANK;

typedef struct _nvp191x_video_loss
{
	unsigned int chip;
	unsigned int ch;
	unsigned int is_lost;
} nvp191x_video_loss;

struct _nvp191x_i2c
{
	int				chip;
	unsigned short	addr;
	unsigned char	data;
};

#if 1
	// For IOCTL
	#define NVP191X_IOC_MAGIC				'c'

	#define NVP191X_GET_VIDEOLOSS			_IOWR(NVP191X_IOC_MAGIC, 1, unsigned int)
	#define NVP191X_SET_VL_ONOFF            _IOW(NVP191X_IOC_MAGIC, 51, unsigned int)
	#define NVP191X_I2C_WRITE				_IOWR(NVP191X_IOC_MAGIC, 70, struct _nvp191x_i2c)
	#define NVP191X_I2C_READ				_IOWR(NVP191X_IOC_MAGIC, 71, struct _nvp191x_i2c)
#else
	#define DECODER_IOCTL_MAGIC             'd'
	#define DECODER_IOCTL_MAXNR             71

	#define DECODER_GET_VIDEOLOSS           _IOR(DECODER_IOCTL_MAGIC, 48, unsigned int)
	#define DECODER_SET_VL_ONOFF            _IOW(DECODER_IOCTL_MAGIC, 51, unsigned int)

#endif

u_int nvp191x_get_status_vloss(void);
int nvp191x_is_vloss_on(int ch);
int nvp191x_is_init(void);

#endif

