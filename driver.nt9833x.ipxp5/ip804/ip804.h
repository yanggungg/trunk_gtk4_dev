#ifndef IP804_H_
#define IP804_H_

#define IP804_DEV_NAME					"ip804"
#define I2C_NAME(x)						(x)->name

typedef struct _IP804_INFO_T
{	
	int		is_discovery;
	int		is_active;		// a/d status
	int		port_class;
	int		func_status;
	
	int		consumption;
	u_int	voltage;
	u_int	current_mA;

	int		reserved;
	
} IP804_INFO;

typedef struct _IP804_CHIP_INFO_T
{
	u_char id[2];
	int is_connected[2];

} IP804_CHIP_INFO;

typedef struct _IP804_PORT_INFO_T
{
	IP804_INFO info[16];
} IP804_PORT_INFO;

typedef struct _IP804_DATA_INFO_T
{
	u_char port;
	u_char command;
	u_char data;
} IP804_DATA_INFO;

typedef struct _IP804_PORT_ONOFF_T
{
	int port;
	int is_fail;
} IP804_PORT_ONOFF;

typedef enum _IP804_CMD_E
{
	CMD_STATUS_POWER				= 0x10,
	CMD_OPETATING_MODE			= 0x12,
	CMD_DETECTION_ENABLE			= 0x14,
	CMD_POWER_CONTROLL			= 0x19,
	CMD_ID_READ					= 0x1B,
	
	CMD_CURRENT_LSB				= 0x30,
	CMD_CURRENT_MSB				= 0x31,
	CMD_VOLTAGE_LSB				= 0x32,
	CMD_VOLTAGE_MSB				= 0x33,
	
	CMD_PORT_CLASS				= 0x0c,

	CMD_CUT1					= 0x47,
	CMD_LIM1					= 0x48,
	CMD_CUT2					= 0x4c,
	CMD_LIM2					= 0x4d,
	CMD_CUT3					= 0x51,
	CMD_LIM3					= 0x52,
	CMD_CUT4					= 0x56,
	CMD_LIM4					= 0x57,
} IP804_CMD ;

#define IP804_IOCTL_MAGIC      					'p'
#define IP804_GET_INFO						_IOR(IP804_IOCTL_MAGIC,		0,	struct _IP804_PORT_INFO_T)
#define IP804_WRITE							_IOW(IP804_IOCTL_MAGIC,		1,	struct _IP804_DATA_INFO_T)
#define IP804_PORT_ON						_IOW(IP804_IOCTL_MAGIC,		2,	struct _IP804_PORT_ONOFF_T)
#define IP804_PORT_OFF						_IOW(IP804_IOCTL_MAGIC,		3,	struct _IP804_PORT_ONOFF_T)
#define IP804_REG_READ						_IOW(IP804_IOCTL_MAGIC,		4,	unsigned int)
#define IP804_GET_INFO_PORT				   _IOWR(IP804_IOCTL_MAGIC,		5,	struct _IP804_INFO_T)
#define IP804_GET_CHIP_INFORMATION			_IOR(IP804_IOCTL_MAGIC,		6,	struct _IP804_CHIP_INFO_T)
#define IP804_SET_AUTO_MODE				     _IO(IP804_IOCTL_MAGIC,	7)
#define IP804_RESET						     _IO(IP804_IOCTL_MAGIC,	8)
#define IP804_IOCTL_MAXNR							9

#endif

