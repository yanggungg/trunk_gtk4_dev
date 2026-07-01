#ifndef MICOM_H_
#define MICOM_H_

#define MICOM_DEV_NAME				"MICOM"
#define MICOM_UART_DEV				"/dev/ttyS3"

#define MICOM_CMD_GET_KEY_DATA		0x00
#define MICOM_CMD_SET_LED			0x10
#define MICOM_CMD_GET_LED			0x10
#define MICOM_CMD_GET_ALARM_IN		0x20
#define MICOM_CMD_GET_ARI			0x21
#define MICOM_CMD_GET_PANIC			0x22
#define MICOM_CMD_SET_ALARM_OUT		0x30
#define MICOM_CMD_SET_TEMP			0x50
#define MICOM_CMD_GET_TEMP			0x51
#define MICOM_CMD_GET_FAN_DUTY		0x52
#define MICOM_CMD_SET_FAN_DUTY		0x52
#define MICOM_CMD_GET_FAN1_STATUS	0x53
#define MICOM_CMD_GET_FAN2_STATUS	0x54
#define MICOM_CMD_GET_FAN1_RPM		0x55
#define MICOM_CMD_GET_FAN2_RPM		0x56
#define MICOM_CMD_GET_FAN1_STD_RPM	0x57
#define MICOM_CMD_GET_FAN2_STD_RPM	0x58
#define MICOM_CMD_SET_SPOT			0xA0
#define MICOM_CMD_GET_MICOM_VER		0xF0

#define MICOM_CMD_SET_DECODER1		0xA1
#define MICOM_CMD_SET_DECODER2		0xA2
#define MICOM_CMD_SET_DECODER3		0xA3
#define MICOM_CMD_SET_DECODER4		0xA4
#define MICOM_CMD_SET_DECODER5		0xA5
#define MICOM_CMD_SET_DECODER6		0xA6

#define MICOM_CMD_SET_DECODER7		0xB0		// for offset x, y
#define MICOM_CMD_SET_DECODER8		0xB1		// for offset x, y

#define MICOM_CMD_SET_PRIV1			0xB2
#define MICOM_CMD_SET_PRIV2			0xB3
#define MICOM_CMD_SET_PRIV3			0xB4
#define MICOM_CMD_SET_PRIV4			0xB5
#define MICOM_CMD_SET_PRIV5			0xB6
#define MICOM_CMD_SET_PRIV6			0xB7
#define MICOM_CMD_SET_PRIV7			0xB8
#define MICOM_CMD_SET_PRIV8			0xB9
#define MICOM_CMD_SET_PRIV9			0xBA
#define MICOM_CMD_SET_PRIV10		       0xBB

#define MICOM_CMD_SET_PRIV11			0xBC
#define MICOM_CMD_SET_PRIV12			0xBD
#define MICOM_CMD_SET_PRIV13			0xBE
#define MICOM_CMD_SET_PRIV14			0xBF
#define MICOM_CMD_SET_PRIV15			0xC0
#define MICOM_CMD_SET_PRIV16			0xC1
#define MICOM_CMD_SET_PRIV17			0xC2
#define MICOM_CMD_SET_PRIV18			0xC3
#define MICOM_CMD_SET_PRIV19			0xC4
#define MICOM_CMD_SET_PRIV20		       0xC5

#define MICOM_CMD_SET_PRIV21			0xC6
#define MICOM_CMD_SET_PRIV22			0xC7
#define MICOM_CMD_SET_PRIV23			0xC8
#define MICOM_CMD_SET_PRIV24			0xC9
#define MICOM_CMD_SET_PRIV25			0xCA
#define MICOM_CMD_SET_PRIV26			0xCB
#define MICOM_CMD_SET_PRIV27			0xCD
#define MICOM_CMD_SET_PRIV28			0xCE
#define MICOM_CMD_SET_PRIV29			0xCF
#define MICOM_CMD_SET_PRIV30		       0xD0

#define MICOM_CMD_SET_PRIV31			0xD1
#define MICOM_CMD_SET_PRIV32			0xD2
#define MICOM_CMD_SET_PRIV33			0xD3
#define MICOM_CMD_SET_PRIV34			0xD4
#define MICOM_CMD_SET_PRIV35			0xD5
#define MICOM_CMD_SET_PRIV36			0xD6
#define MICOM_CMD_SET_PRIV37			0xD7
#define MICOM_CMD_SET_PRIV38			0xD8
#define MICOM_CMD_SET_PRIV39			0xD9
#define MICOM_CMD_SET_PRIV40		       0xDA

#define MICOM_CMD_WR_LEN			0x8
#define MICOM_APROM_MAGIC			"APROM"

unsigned long long micom_read(u_char addr, u_char length, int idx);
int micom_write(u_char addr, u_char length, char* data);
void micom_reset(int is_read);

typedef enum _MICOM_IDX_E
{
	MICOM_IDX_KEYPAD_LED	= 11,
	MICOM_IDX_KEYPAD_KEY	= 12,
	MICOM_IDX_SENSOR		= 13,
	MICOM_IDX_FAN			= 14,
	MICOM_IDX_ALARM_OUT		= 15,
	MICOM_IDX_SPOT			= 16,
	MICOM_IDX_MICOM_IO		= 17,
	MICOM_IDX_MICOM_DECODER	= 18,
	MICOM_IDX_MICOM_PRIV	= 19,
} MICOM_IDX;

#define MICOM_INFO_SIZE_BUFFER		64
struct micom_info {
	unsigned char addr;
	int length;
	int idx;
	char data_wr[MICOM_INFO_SIZE_BUFFER];
	char data_rd[MICOM_INFO_SIZE_BUFFER];

	unsigned long long data;
};

struct micom_data
{
	unsigned char micom_data[8];
};

#define MICOM_IOCTL_MAGIC			't'

#define MICOM_READ					_IOR(MICOM_IOCTL_MAGIC,      0, struct micom_info)
#define MICOM_READ_CHAR				_IOR(MICOM_IOCTL_MAGIC,      1, struct micom_info)
#define MICOM_WRITE					_IOW(MICOM_IOCTL_MAGIC,      2, struct micom_info)
#define MICOM_UP_FLAG_SET			_IOW(MICOM_IOCTL_MAGIC, 3, int)
#define MICOM_UP_FLAG_GET			_IOR(MICOM_IOCTL_MAGIC, 4, int)
#define MICOM_GETC					_IOR(MICOM_IOCTL_MAGIC, 5, unsigned char)
#define MICOM_PUTS					_IOW(MICOM_IOCTL_MAGIC, 6, struct micom_data)
#define MICOM_APROM_CHECK			_IOR(MICOM_IOCTL_MAGIC, 7, int)
#define MICOM_RESET_GPIO			_IO(MICOM_IOCTL_MAGIC, 8)

#define MICOM_IOCTL_MAXNR			10


#endif

