#ifndef BOARD_PP_H_
#define BOARD_PP_H_

//#define USE_DUAL_STREAM

#define BUFFER_MAX		4
struct _BOARD_PP_BUZZER_T
{
	unsigned int	type;
	unsigned int	dwell_time;
};


#if 1
typedef struct _BOARD_PP_FAN_INFO_T
{
	u_short speed_cpu_fan;
	u_short speed_sys_fan1;
	u_short speed_sys_fan2;
	char temper_cpu;
	char temper_sys;
	char cpufan_duty;
	char sysfan_duty;
	char thresh_cpu;
	char thresh_sys;
	char sysfan_mode;
	char cpufan_mode;
} BOARD_PP_FAN_INFO;
#endif

//ksi_test
struct mac_addr_info
{
	unsigned char mac_addr[10][6];
};

struct mac_load_info
{
	unsigned char mac_addr[6];
	unsigned int port_num;
};

#define I2C_NAME(x)                     (x)->name
/** i2c gpio eeprom **/
#define EEPROM_BANK_SIZE 256
typedef enum _BOARD_PP_EEPROM_BANK_E
{
	EEPROM_BANK0   = 0,   
	EEPROM_BANK1   = 1,   
	EEPROM_BANK2   = 2,   
	EEPROM_BANK3   = 3,   
	EEPROM_BANK_NR     

} BOARD_PP_EEPROM_BANK;

typedef struct _BOARD_PP_EEPROM_INFO_T
{
	int bank;
	u_char data[EEPROM_BANK_SIZE];
	u_char addr;
	u_char length;
} BOARD_PP_EEPROM_INFO;

typedef struct _BOARD_PP_GPIO_INFO
{
	unsigned char gpio;
	unsigned char pin;
	unsigned char data;
} BOARD_PP_GPIO_INFO;

#if 1
#define BOARD_PP_POLLING_INTERVAL(x)  ((x)*HZ/100)		// kernel 2.4 -> 0.3sec
#else
#define DIFF_TIME		(30)
#define BOARD_PP_POLLING_INTERVAL(x)  ((x*10)*(HZ/USER_HZ))		// kernel 2.6 -> if x is 3, 0.3sec
#endif

#define BOARD_PP_DEV_NAME					"board_pp"
//#define	BOARD_PP_DEV_MAJOR					249
#define	BOARD_PP_DEV_MAJOR					237
#define	BOARD_PP_DEV_MINOR					0

typedef struct _BOARD_PP_PROTECT_DATA
{
	unsigned char enc_data[256];
	unsigned char dec_data[256];
	unsigned int enc_len;
	unsigned int dec_len;
} BOARD_PP_PROTECT_DATA;

#if 1
/** board pp define **/
#define	BOARD_RESET_OFFSET					0x00000001
#define	BOARD_NTSC_PAL_OFFSET				0x00000008  //don't used in ipx  - used in atm / hdi
#define	BOARD_LOOT_OUT1_ENABLE_OFFSET		0x00000026 
#define	BOARD_LOOT_OUT2_ENABLE_OFFSET		0x00000027 
#define	BOARD_FAN_CTRL_OFFSET				0x00000402
#define	BOARD_CPU_FAN_SPEED_OFFSET			0x00000300
#define	BOARD_CPU_FAN_FAULT_OFFSET			0x00000301
#define	BOARD_SYS_FAN_SPEED_OFFSET			0x00000302
#define	BOARD_SYS_FAN_FAULT_OFFSET			0x00000303
#define	BOARD_SYS_AVS_CTRL_OFFSET			0x00000040

/**
    Fan & Temperature
**/
#define BOARD_PP_FAN_TEMP_BASE                      (0x300)
#define BOARD_PP_SYS1_RPM_L					(BOARD_PP_FAN_TEMP_BASE + 0x00)
#define BOARD_PP_SYS1_RPM_H					(BOARD_PP_FAN_TEMP_BASE + 0x01)
#define BOARD_PP_SYS2_RPM_L					(BOARD_PP_FAN_TEMP_BASE + 0x02)
#define BOARD_PP_SYS2_RPM_H					(BOARD_PP_FAN_TEMP_BASE + 0x03)
#define BOARD_PP_CPU_RPM_L					(BOARD_PP_FAN_TEMP_BASE + 0x04)
#define BOARD_PP_CPU_RPM_H					(BOARD_PP_FAN_TEMP_BASE + 0x05)
#define BOARD_PP_SYS_TEMP					(BOARD_PP_FAN_TEMP_BASE + 0x06)
#define BOARD_PP_CPU_TEMP					(BOARD_PP_FAN_TEMP_BASE + 0x07)
#define BOARD_PP_SYSFAN_TEMP_TRESH			(BOARD_PP_FAN_TEMP_BASE + 0x08)
#define BOARD_PP_CPUFAN_TEMP_TRESH			(BOARD_PP_FAN_TEMP_BASE + 0x09)
#define BOARD_PP_SYSFAN_SLAVE_ADDR			(BOARD_PP_FAN_TEMP_BASE + 0x0A)
#define BOARD_PP_CPUFAN_SLAVE_ADDR			(BOARD_PP_FAN_TEMP_BASE + 0x0B)
#define BOARD_PP_SYSFAN_CTRL				(BOARD_PP_FAN_TEMP_BASE + 0x0C)
#define BOARD_PP_CPUFAN_CTRL				(BOARD_PP_FAN_TEMP_BASE + 0x0D)

#define BOARD_PP_FAN_MODE_MANUAL			0
#define BOARD_PP_FAN_MODE_AUTO				1
#define BOARD_PP_FAN_OFF					2

#define BOARD_PP_SYSFAN_THRESH_DEFAULT		30
#define BOARD_PP_CPUFAN_THRESH_DEFAULT		50

#define FPGA_FAN_CTRL_VAL(x, y)				((x<<6) | (y & 0x3f)) // x mode , y dut
#endif


#define BOARD_BUZZER_GPIO_NUM				1
#define BOARD_IS_PAL_GPIO_NUM				40
#define BOARD_IS_D1_GPIO_NUM				41

#define BOARD_PP_BUZZER_OFF_VALUE			0
#define BOARD_PP_BUZZER_ON_VALUE			1

#define BOARD_PP_SET_RS485_RX				0
#define BOARD_PP_SET_RS485_TX				1

#define BOARD_PP_IOCTL_MAGIC      			'l'

#define BOARD_PP_BOARD_RESET				_IOW(BOARD_PP_IOCTL_MAGIC,	0,	unsigned int)
#define BOARD_PP_FAN_CTL_ON_OFF				_IOW(BOARD_PP_IOCTL_MAGIC,	1,	unsigned int)
#define BOARD_PP_BUZZER_ON					_IO(BOARD_PP_IOCTL_MAGIC,	2)
#define BOARD_PP_BUZZER_ON_TYPE				_IOW(BOARD_PP_IOCTL_MAGIC,	3,	struct _BOARD_PP_BUZZER_T)
#define BOARD_PP_BUZZER_OFF					_IO(BOARD_PP_IOCTL_MAGIC, 	4)
#define BOARD_PP_IS_GPIO_PAL				_IOR(BOARD_PP_IOCTL_MAGIC,	5,	unsigned int)
#define BOARD_PP_IS_GPIO_D1                 _IOR(BOARD_PP_IOCTL_MAGIC,  6,  unsigned int)
#define BOARD_PP_GET_FAN_INFO				_IOR(BOARD_PP_IOCTL_MAGIC,	7,	BOARD_PP_FAN_INFO)
#define BOARD_PP_SET_SYSFAN_THRESH			_IOW(BOARD_PP_IOCTL_MAGIC,	8,	char)
#define BOARD_PP_SET_CPUFAN_THRESH			_IOW(BOARD_PP_IOCTL_MAGIC,	9,	char)
#define BOARD_PP_GET_SYSFAN_DUTY			_IOR(BOARD_PP_IOCTL_MAGIC,	10,	unsigned char)
#define BOARD_PP_GET_CPUFAN_DUTY			_IOR(BOARD_PP_IOCTL_MAGIC,	12,	unsigned char)
#define BOARD_PP_SET_SYSFAN_DUTY			_IOW(BOARD_PP_IOCTL_MAGIC,	13,	unsigned char)
#define BOARD_PP_SET_CPUFAN_DUTY			_IOW(BOARD_PP_IOCTL_MAGIC,	14,	unsigned char)
#define BOARD_PP_GET_SYSFAN_MODE			_IOR(BOARD_PP_IOCTL_MAGIC,	15,	unsigned char)
#define BOARD_PP_GET_CPUFAN_MODE			_IOR(BOARD_PP_IOCTL_MAGIC,	16,	unsigned char)
#define BOARD_PP_SET_SYSFAN_MODE			_IOW(BOARD_PP_IOCTL_MAGIC,	17,	unsigned char)
#define BOARD_PP_SET_CPUFAN_MODE			_IOW(BOARD_PP_IOCTL_MAGIC,	18,	unsigned char)
#define BOARD_PP_SET_HOSTCOMM_ADDR			_IOR(BOARD_PP_IOCTL_MAGIC,   19, unsigned int)
#define BOARD_PP_GET_DIP_SWITCH				_IOR(BOARD_PP_IOCTL_MAGIC,   20, unsigned char)
#define BOARD_PP_SET_LOOP_OUT				_IOW(BOARD_PP_IOCTL_MAGIC,   21, unsigned int)
#define BOARD_PP_SET_RS485_RTSN				_IOW(BOARD_PP_IOCTL_MAGIC,   22, unsigned int)
#define BOARD_PP_GET_EEPROM_DATA 			_IOWR(BOARD_PP_IOCTL_MAGIC,   23, BOARD_PP_EEPROM_INFO)
#define BOARD_PP_SET_EEPROM_DATA			_IOW(BOARD_PP_IOCTL_MAGIC,   24, BOARD_PP_EEPROM_INFO)
#define BOARD_PP_BUZZER_FORCE_ON			_IO(BOARD_PP_IOCTL_MAGIC,	25)
#define BOARD_PP_BUZZER_FORCE_OFF			_IO(BOARD_PP_IOCTL_MAGIC,	26)
#define BOARD_PP_GET_GPIO					_IOWR(BOARD_PP_IOCTL_MAGIC, 27, BOARD_PP_GPIO_INFO)
#define BOARD_PP_SET_GPIO					_IOW(BOARD_PP_IOCTL_MAGIC,	28, BOARD_PP_GPIO_INFO)
#define BOARD_PP_DEC_DATA					_IOWR(BOARD_PP_IOCTL_MAGIC,	29, BOARD_PP_PROTECT_DATA)
#define BOARD_PP_CNTL_BUZZER_IRDA			_IO(BOARD_PP_IOCTL_MAGIC,	30)
#define BOARD_PP_SET_LT8618_RESOLUTION_CHANGE	_IOW(BOARD_PP_IOCTL_MAGIC,   31, unsigned char)
#define BOARD_PP_GET_NET_LINK_STATUS		_IOWR(BOARD_PP_IOCTL_MAGIC,	32, int)

#define BOARD_PP_IOCTL_MAXNR				33


#define MUX_CTRL_BASE           (0x120F0000)
#define MUX_CTRL_REG20	        *(volatile unsigned int *)(_pin_mux_base + 0x050)           // GPIO 
#define MUX_CTRL_REG21          *(volatile unsigned int *)(_pin_mux_base + 0x054)           // GPIO 
#define MUX_CTRL_REG22          *(volatile unsigned int *)(_pin_mux_base + 0x058)           // GPIO 
#define MUX_CTRL_REG24          *(volatile unsigned int *)(_pin_mux_base + 0x060)           // GPIO 
#define MUX_CTRL_REG27          *(volatile unsigned int *)(_pin_mux_base + 0x06C)           // GPIO 
#define MUX_CTRL_REG28          *(volatile unsigned int *)(_pin_mux_base + 0x070)           // GPIO 
#define MUX_CTRL_REG30          *(volatile unsigned int *)(_pin_mux_base + 0x078)           // GPIO 
#define MUX_CTRL_REG31          *(volatile unsigned int *)(_pin_mux_base + 0x07C)           // GPIO 
#define MUX_CTRL_REG32          *(volatile unsigned int *)(_pin_mux_base + 0x080)           // GPIO 
#define MUX_CTRL_REG33          *(volatile unsigned int *)(_pin_mux_base + 0x084)           // GPIO 
#define MUX_CTRL_REG36          *(volatile unsigned int *)(_pin_mux_base + 0x090)           // GPIO 
#define MUX_CTRL_REG37          *(volatile unsigned int *)(_pin_mux_base + 0x094)           // GPIO 
#define MUX_CTRL_REG82          *(volatile unsigned int *)(_pin_mux_base + 0x148)           // GPIO 
#define MUX_CTRL_REG83          *(volatile unsigned int *)(_pin_mux_base + 0x14C)           // GPIO 
#define MUX_CTRL_REG84          *(volatile unsigned int *)(_pin_mux_base + 0x150)           // GPIO 
#define MUX_CTRL_REG85          *(volatile unsigned int *)(_pin_mux_base + 0x154)           // GPIO 
#define MUX_CTRL_REG86          *(volatile unsigned int *)(_pin_mux_base + 0x158)           // GPIO 
#define MUX_CTRL_REG87          *(volatile unsigned int *)(_pin_mux_base + 0x15C)           // GPIO 
#define MUX_CTRL_REG92          *(volatile unsigned int *)(_pin_mux_base + 0x170)           // GPIO 

// LT8618 EXTERNAL HDMI RESOLUTION
#define LT8618_RES_480P60_	0
#define LT8618_RES_576P50_	1
#define LT8618_RES_720P60_  2
#define LT8618_RES_720P50_  3
#define LT8618_RES_720P30_  4
#define LT8618_RES_720P25_  5
#define LT8618_RES_1080P60_	6
#define LT8618_RES_1080P50_ 7
#define LT8618_RES_1080P30_ 8
#define LT8618_RES_1080P25_ 9
#define LT8618_RES_1080i60_ 10
#define LT8618_RES_1080i50_ 11
#define LT8618_RES_4K30_ 12
#define LT8618_RES_800x600P60_ 13
#define	LT8618_RES_1024x768P60_ 14
#define	LT8618_RES_1280x1024P60_ 15

void board_pp_gpio_output_ctrl(int gpio_num, int is_set, int enable_bit);
u_char board_pp_gpio_input_ctrl(int gpio_num, int read_bit);
void board_pp_gpio_output_enable(int gpio_num, int is_output, int enable_bit);

void keypad_buzzer_on_off(unsigned long long);
void remocon_buzzer_on_off(void);
int board_pp_get_model_type(void);
int get_model_type(char *str_search, int len, char *str_name);
int board_pp_get_sig_type(void);
int board_pp_get_ch_num(void);
#endif

