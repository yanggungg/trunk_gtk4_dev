
#ifndef _GPIO_I2C_MULTI_H
#define _GPIO_I2C_MULTI_H


#define GPIO_I2C_READ_MULTI   0x01
#define GPIO_I2C_WRITE_MULTI  0x03
typedef unsigned char		byte;

unsigned char gpio_tp2802_i2c_read(unsigned char devaddress, unsigned char address);
void gpio_tp2802_i2c_write(unsigned char devaddress, unsigned char address, unsigned char value);
byte siiReadSegmentBlockEDID(byte SlaveAddr, byte Segment, byte Offset, byte *Buffer, byte Length);


#endif

