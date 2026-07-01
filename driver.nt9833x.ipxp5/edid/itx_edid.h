#ifndef __ITX_EDID_H__
#define __ITX_EDID_H__

#define EDID_TRUE						1
#define EDID_FALSE						0

#define EDID_I2C_MAX					2

#define I2C_NAME(x)                     (x)->name

#define EDID_DEV_NAME					 "edid"

#define EDID_RETURN_FAIL				0
#define EDID_RETURN_PASS				1

#define FPGA_I2C_EDID                   (0)
#define FPGA_I2C_PSE                    (1)

#define EDID_ROM_ADDR					0xA0
#define EDID_BLOCK_0_OFFSET				0x00
#define ReadBlockEDID(a,b,c)			I2CReadBlock(EDID_ROM_ADDR, a, b, c)
#define I2CReadByte						gpio_i2c_read
#define I2CWriteByte					gpio_i2c_write

#define EDID_BLOCK_SIZE					128
#define EDID_EXT_TOT_SIZE               512
#define EDID_TOT_SIZE                   (EDID_BLOCK_SIZE + EDID_EXT_TOT_SIZE)
#define EDID_EXT_MAX                    4

#define EDID_SLAVEADDR                                       (0x000)
#define EDID_SUBADDR                                         (0x001)
#define EDID_STATUS                                          (0x002)
#define EDID_CMD                                             (0x004)

#define EDID_WDATA                                           (0x008)
#define EDID_RDATA                                           (0x009)

#define EDID_ADDR                                           (0xa0)
#define DDC_WRITE_CMD                                       (0)
#define DDC_READ_CMD                                        (1)
#define FBMON_FIX_HEADER                                    (1)

#define DDC_EDID_HEADER                                     0x00
#define DDC_EDID_HEADER_END                                 0x07
#define DDC_ID_MANUFACTURER_NAME                            0x08
#define DDC_ID_MANUFACTURER_NAME_END                        0x09
#define DDC_ID_MODEL                                        0x0a
#define DDC_EDID_STRUCT_VERSION                             0x12
#define DDC_EDID_STRUCT_REVISION                            0x13
#define DDC_DPMS_FLAGS                                      0x18
#define DDC_ESTABLISHED_TIMING_1                            0x23
#define DDC_ESTABLISHED_TIMING_2                            0x24
#define MANUFACTURERS_TIMINGS                               0x25

#define EDID_EXT_FLAG                                   0x7e

#define EDID_LENGTH                                         0x80

#if 0
/**
	Hisilicon
**/
#define HI_MUX_CTRL_BASE           (0x200F0000)
#define HI_MUX_CTRL_REG146         (0x248)           // GPIO 18-0 ==> HDMI CEC
#define HI_MUX_CTRL_REG147         (0x24C)           // GPIO 18-1 ==> HDMI SDA
#define HI_MUX_CTRL_REG148         (0x250)           // GPIO 18-2 ==> HDMI SCL
#endif

struct edid_data
{
    unsigned char raw_data[EDID_TOT_SIZE];
	int ext_edid;
	int is_fail;
};


/**
 * For IOCTL
**/
#define EDID_IOCTL_MAGIC			'd'
#define EDID_IOCTL_MAXNR			10


#define EDID_GET_RAW_DATA_VGA			_IOR(EDID_IOCTL_MAGIC, 0 , struct edid_data)
#define EDID_GET_RAW_DATA_HDMI			_IOR(EDID_IOCTL_MAGIC, 1 , struct edid_data)

#endif

