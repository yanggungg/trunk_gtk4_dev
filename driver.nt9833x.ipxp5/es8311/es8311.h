#ifndef __ITX_ES8311_H__
#define __ITX_ES8311_H__

#define ES8311_DRV_TRUE				1
#define ES8311_DRV_FALSE			0

#define I2C_NAME(x)					(x)->name

#define ES8311_DEV_NAME				"es8311"

#define ES8311_DEV_ADDR				0x19

struct es8311_data
{
	u_char addr;
	u_char data_wr;
	int data_rd;
};

/**
 * For IOCTL
**/
#define ES8311_IOCTL_MAGIC			'd'
#define ES8311_IOCTL_MAXNR			10

#define ES8311_I2C_READ		_IOR(ES8311_IOCTL_MAGIC, 0, struct es8311_data)
#define ES8311_I2C_WRITE	_IOW(ES8311_IOCTL_MAGIC, 1, struct es8311_data)

#endif

