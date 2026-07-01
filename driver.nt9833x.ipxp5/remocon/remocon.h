#ifndef REMOCON_H_
#define REMOCON_H_

#define DEV_NAME_RC            "remocon"

#define RC_POLLING_INTERVAL(x)    ((x)*HZ/100)

//remocon base address
#if 0
	#define RC_BASE_ADDR            0x20070000
	#define RC_DATAH_OFFSET         (RC_BASE_ADDR + 0x020)
	#define RC_DATAL_OFFSET         (RC_BASE_ADDR + 0x024)
	#define RC_ENABLE_OFFSET        (RC_BASE_ADDR + 0x000)
	#define RC_START_OFFSET         (RC_BASE_ADDR + 0x034)

	#define RC_RECEIVE_OFFSET       0x00000900
	#define RC_CONTINUOUS_OFFSET    0x00000904
	#define RC_CLR_OFFSET           0x00000908        /** dirty bit **/
	//#define RC_ADDR               (CS4 + RC_OFFSET)
#else
	#define RC_BASE_ADDR            0xFE540000
	#define RC_PARAM0				0x4
	#define RC_PARAM1				0x8
	#define RC_PARAM2				0xC
	#define RC_STATUS				0x10
	#define RC_DATA					0x14
#endif

// Remote Controller definition
#define RC_IOCTL_MAGIC          'r'
#define RC_IOCTL_MAXNR          6

#define RC_ONOFF                    _IOW(RC_IOCTL_MAGIC,    0,  int)
#define RC_CHG_ID                   _IOW(RC_IOCTL_MAGIC,    1,  unsigned int)
#define RC_BUZZER_ON                _IO(RC_IOCTL_MAGIC,     2)
#define RC_BUZZER_OFF               _IO(RC_IOCTL_MAGIC,     3)
#define RC_INPUT_COUNT              _IOR(RC_IOCTL_MAGIC,    4,  unsigned int)       /** add by pakkhman 091021 **/
#define RC_SET_CONTINUOUS_INTERVAL  _IOW(RC_IOCTL_MAGIC,    5,  unsigned int)       /** add by pakkhman 110126 **/

#define RC_INDEX_MAX_NUM                    128
#define RC_TYPE_MAX_LEN                     32
#define RC_TYPE_PROC_CMD                    "rc_type="

/** Remote Controller definition **/
#define REMOCONID_IDVR400T              0x803f                  //0x2008                // 0x1004                       // 0x0820
#define REMOCONID_IDVRLOREX             0x803f          /** edit by chcha 110408, 0x803f is reverse-bit-order of 0xfc01 **/
#define REMOCONID_SAMSUNG               0x3000          /** add by pakkhman 091001 **/ 
#define REMOCONID_UNKNOWN               0x0000
#define PRODUCTID_SAMSUNG               0
#define REMOCONID_IRC200                0x2005
#define REMOCONID_ICA_ITX                0x807f

#define NF_RC_AVR4816_ITX                   "AVR4816-ITX"
#define NF_RC_SVR4816_ITX                   "SVR4816-ITX"
#define NF_RC_AVR4_ITX                      "AVR4-ITX"
#define NF_RC_ANF0824CL                     "LOREX"
#define NF_RC_ANF0824CS                     "ANF-0824C"
#define NF_RC_LOREX_TYPE2                   "LOREX_TYPE2"
#define NF_RC_UNKNOWN                       "UNKNOWN"
#define NF_RC_IRC200                       "IRC200"
#define NF_RC_ICA_ITX                       "ICA_ITX"

typedef enum _NF_RC_KEY_IDX_E
{
	RC_BUTTON_POWER     = 0x00,
	RC_BUTTON_ARCHIVE   = 0x01,
	RC_BUTTON_ID        = 0x02,
	RC_BUTTON_RETURN    = 0x03,
	RC_BUTTON_SETUP     = 0x04,
	RC_BUTTON_KEYLOCK   = 0x05,
	RC_BUTTON_AUDIO             = 0x06,         /** 1 up enter **/
	RC_BUTTON_ENTER     = 0x07,
	RC_BUTTON_SEQ       = 0x08,
	RC_BUTTON_ZOOM      = 0x09,
	RC_BUTTON_RESERVED2 = 0x0a,         /** next to return **/
	RC_BUTTON_RESERVED3 = 0x0b,         /** next to enter **/
	RC_BUTTON_RESERVED1 = 0x0c,         /** 2 up enter **/
	RC_BUTTON_10        = 0x0d,
	RC_BUTTON_FR        = 0x10,
	RC_BUTTON_FF        = 0x11,
	RC_BUTTON_UP        = 0x12,
	RC_BUTTON_DOWN      = 0x13,
	RC_BUTTON_LEFT      = 0x14,
	RC_BUTTON_PAUSE     = 0x15,
	RC_BUTTON_RIGHT     = 0x16,
	RC_BUTTON_DISP      = 0x18,
	RC_BUTTON_SEARCH    = 0x19,
	RC_BUTTON_PTZ       = 0x1a,
	RC_BUTTON_PANIC     = 0x1b,
	RC_BUTTON_1         = 0x1c,
	RC_BUTTON_2         = 0x1d,
	RC_BUTTON_3         = 0x1e,
	RC_BUTTON_4         = 0x40,
	RC_BUTTON_5         = 0x41,
	RC_BUTTON_6         = 0x42,
	RC_BUTTON_7         = 0x44,
	RC_BUTTON_8         = 0x45,
	RC_BUTTON_9         = 0x46,
	RC_BUTTON_0         = 0x47,
	RC_BUTTON_UNKNOWN   = 0xff

} NF_RC_KEY_IDX_E;


typedef enum _RC_IRC200_KEY_IDX_E
{
	RC_BUTTON_LOGOUT    = 0x48,
	RC_BUTTON_ALARM     = 0x7d,     // same ANF0824C_RC_ALARM
	RC_BUTTON_FREEZE    = 0x7b,     // same ANF0824C_RC_FREEZE
	RC_BUTTON_LOG       = 0x49,
	RC_BUTTON_SNAPSHOT  = 0x50,
	RC_BUTTON_BJUMP     = 0x51,
	RC_BUTTON_FJUMP     = 0x52,
	RC_BUTTON_RESERVE   = 0x56,
	RC_BUTTON_ZOOM_W    = 0x57,
	RC_BUTTON_ZOOM_T    = 0x58,
	RC_BUTTON_PRESET    = 0x7e,     // same ANF0824C_RC_PRESET
	RC_BUTTON_AF        = 0x53,
	RC_BUTTON_FOCUS_N   = 0x54,
	RC_BUTTON_FOCUS_F   = 0x55,     // same RC_BUTTON_COMBO_MENU
	RC_BUTTON_REWIND    = 0x21,     /** < same front panel value **/
	RC_BUTTON_MENU      = 0x6e      // same RC_BUTTON_COMBO_MENU
}RC_IRC200_KEY_IDX_E;

typedef enum _ANF0824_RC_KEY_IDX_E
{
	ANF0824_RC_COMPONENT        = 0x60,
	ANF0824_RC_INFO             = 0x61,
	ANF0824_RC_RESERVED1        = 0x62,
	ANF0824_RC_VOL_PLUS         = 0x63,
	ANF0824_RC_VOL_MINUS        = 0x64,
	ANF0824_RC_AUDIO            = 0x65,
	ANF0824_RC_PIC_FR           = 0x66,
	ANF0824_RC_VGA              = 0x67,
	ANF0824_RC_MODE             = 0x68,
	ANF0824_RC_DVR              = 0x69,
	ANF0824_RC_UNKNOWN          = 0xff
} ANF0824_RC_KEY_IDX_E;

typedef enum _ANF0824C_RC_KEY_IDX_E                     /** samaung combo **/
{
	ANF0824C_RC_VIEW                    = 0x70,
	ANF0824C_RC_OPEN_CLOSE              = 0x71,
	ANF0824C_RC_P_FR                    = 0x72,         /** |<< **/
	ANF0824C_RC_PB_PLAY                 = 0x73,         /** <|| **/
	ANF0824C_RC_PN_PLAY                 = 0x74,         /** ||> **/
	ANF0824C_RC_P_FF                    = 0x75,         /** |<< **/
	ANF0824C_RC_STOP                    = 0x76,         /** [] **/
	ANF0824C_RC_T                               = 0x77,         /** T **/
	ANF0824C_RC_W                               = 0x78,         /** W **/
	ANF0824C_RC_SCROLL_UP               = 0x79,         /** ^   scroll up **/
	ANF0824C_RC_SCROLL_DOWN             = 0x7a,         /** scroll down **/
	ANF0824C_RC_FREEZE                  = 0x7b,         /** freeze **/
	ANF0824C_RC_AUDIO                   = 0x7c,         /** audio **/
	ANF0824C_RC_ALARM                   = 0x7d,         /** alarm **/
	ANF0824C_RC_PRESET                  = 0x7e,         /** preset **/
	ANF0824C_RC_RECLOCK                 = 0x7f,         /** rec lock **/
} ANF0824C_RC_KEY_IDX_E;

#endif

