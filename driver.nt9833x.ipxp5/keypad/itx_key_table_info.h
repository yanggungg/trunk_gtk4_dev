#ifndef __itx_key_table_info_H__
#define __itx_key_table_info_H__ 

/** pannel type **/
#define ITX_PANEL_ITX_1						"ITX-1"
#define ITX_PANEL_ITX_2						"ITX-2"
#define ITX_PANEL_ITX_5						"ITX-5"					/** 20100209 comment : same pcb FHK102 **/
#define ITX_PANEL_DIGIMERGE2U				"Digimerge2u"			/** pcb : FHF101 / name : PVR **/
#define ITX_PANEL_ITX_1_8CH					"ITX-1_8CH"
#define ITX_PANEL_ITX_2_8CH					"ITX-2_8CH"
#define ITX_PANEL_ITX_5_8CH					"ITX-5_8CH"
#define ITX_PANEL_DIGIMERGE2U_8CH			"Digimerge2u_8CH"
#define ITX_PANEL_NOVUS_8CH					"NOVUS_8CH"
#define ITX_PANEL_SVR4000_4CH				"SVR4000_4CH"			/** orion 4ch for atm0424  SVR 4000 pcb : FSB3000**/
#define ITX_PANEL_SVR4000_8CH				"SVR4000_8CH"			/** SVR 4000 **/
#define ITX_PANEL_SVR4000_16CH				"SVR4000_16CH"			/** SVR 4000 **/
#define ITX_PANEL_CAMLUX_4CH				"CAMLUX_4CH"
#define ITX_PANEL_CAMLUX_8CH				"CAMLUX_8CH"			/** pcb : FHE301A **/
#define ITX_PANEL_CAMLUX_16CH				"CAMLUX_16CH"			/** pcb : FHE301A **/
#define ITX_PANEL_SVR5000_4CH				"SVR5000_4CH"			/** this panel only use avr series **/
#define ITX_PANEL_SVR5000_8CH				"SVR5000_8CH"			/** pcb : FHV100 **/		// 20
#define ITX_PANEL_SVR5000_16CH				"SVR5000_16CH"			/** pcb : FHV100 **/
#define ITX_PANEL_SVR3000_4CH				"SVR3000_4CH"			/** same NF_PANEL_FVE104 **/
#define ITX_PANEL_SVR3000_8CH				"SVR3000_8CH"
#define ITX_PANEL_SVR3000_16CH				"SVR3000_16CH"
#define ITX_PANEL_HONEYWELL_16CH			"HONEYWELL_16CH"		/** FHW102 **/
#define ITX_PANEL_SVR2000					"SVR2000"
#define ITX_PANEL_4CH_2_5					"4CH-2-5"				/** 20100108 add => 20100201 modify **/
#define ITX_PANEL_CBC_8CH					"CBC_8CH"				/** 20100118 add => same NF_PANEL_ITX_2_8CH **/
#define ITX_PANEL_IAC_A_8CH					"IAC-A_8CH"					/** 20100118 add **/
#define ITX_PANEL_NOVUS_16CH				"NOVUS_16CH"				/** 20100118 add **/		// 30
#define ITX_PANEL_IAC_B_16CH				"IAC-B_16CH"				/** 20100303 add FHK201 **/
#define ITX_PANEL_4CH_ITX_1					"4CH-ITX-1"				/** 20100304 add ITX-1 1.5U Main Chassis **/
#define ITX_PANEL_4CH_2_1					"4CH-2-1"				/** 20100402 add / FRIY **/
#define ITX_PANEL_4CH_2_9					"4CH-2-9"				/** 20100402 add / FRIZ **/
#define ITX_PANEL_4CH_2_10					"4CH-2-10"				/** 20100402 add / FRIZ **/
#define ITX_PANEL_IAC_B_8CH					"IAC-B_8CH"					/** 20100518 add **/		// 40
#define ITX_PANEL_IAC_C_16CH				"IAC-C_16CH"			/** 20100528 add / FHK302 **/
#define ITX_PANEL_IAC_C_8CH					"IAC-C_8CH"				/** 20100528 add **/
#define ITX_PANEL_4CASE_3_1					"4CASE_3-1"				/** 20100607 add / modified 20100609 FHW200 **/
#define ITX_PANEL_IAC_A_16CH				"IAC-A_16CH"			/** 20100625 add / FHK102 **/
#define ITX_PANEL_4CASE_3_1_TAKENAKA		"4CASE_3-1_TAKENAKA"    /** 20101112 add / FHW200 **/
#define ITX_PANEL_4CH_2_5_CBC				"4CH-2-5_CBC"           /** 20110106 add **/

#define ITX_PANEL_FIPN501					"FIPN501"				/** 20110526 add for IPX Light PCB : FIPN501 **/		// 50
#define ITX_PANEL_FIPN2100A					"FIPN2100A"				/** 20120605 add for IPX Pro   PCB : IFPN2100A **/
#define ITX_PANEL_ITXP_2					"ITXP-2"				/** 20120426 ITX-2 2.0U Case **/
#define ITX_PANEL_ITX5_2					"ITX5-2"				/** 20120625 ITX5-2 2.0U Case **/

#define ITX_PANEL_FIPN2200					"FIPN2200"				/** 20121024 add for IPX Pro **/
#define ITX_PANEL_FIPN2300					"FIPN2300"				/** 20121024 add for IPX Pro **/
#define ITX_PANEL_FIPN2400					"FIPN2400"				/** 20121024 add for IPX Pro **/
#define ITX_PANEL_FNSA100					"FNSA100"

#define ITX_PANEL_UTM2412					"UTM2412"

#define ITX_PANEL_FNAB2101A					"FNAB2101A"				/** 20130304 add for anf3gh 8/16ch **/

#define ITX_PANEL_CASE4_1					"CASE4_1"				/** 20130531 add for atm3gh 8/16ch **/

#define ITX_PANEL_FAFS5000					"FAFS5000"				/** 20140108 add for atm3gh 4/8/16ch **/
#define ITX_PANEL_FNAB2102					"FNAB2102"				/** 20140115 add for anf3gh 8/16ch **/
#define ITX_PANEL_FHV5200A					"FHV5200A"				/** 20140919 add **/

#define ITX_PANEL_UNKNOWN					"UNKNOWN_PANEL_TYPE"

#define KEY_INDEX_MAX_NUM					64
#define LED_INDEX_MAX_NUM					64
#define JOG_INDEX_MAX_NUM					2
#define SHUTTLE_INDEX_MAX_NUM				50

#define PANNEL_TYPE_MAX_LEN					32

#define ITX_PT_NR							(54)
 
typedef struct _PANNEL_KEY_TABLE_T
{
	char			name[PANNEL_TYPE_MAX_LEN];
	u_int			bit_mask0;
	u_int			bit_mask1;
	unsigned char	key_val[KEY_INDEX_MAX_NUM];
} __attribute__ ((packed)) PANNEL_KEY_TABLE;

typedef struct _PANNEL_LED_TABLE_T
{
	char			name[PANNEL_TYPE_MAX_LEN];
	unsigned char	led_val[LED_INDEX_MAX_NUM];
	int				is_reverse[LED_INDEX_MAX_NUM];
} __attribute__ ((packed)) PANNEL_LED_TABLE;

typedef struct _PANNEL_JOG_TABLE_T
{
	char name[PANNEL_TYPE_MAX_LEN];
	u_int key_val[JOG_INDEX_MAX_NUM];
	int is_top;
	int	shift_val;
} __attribute__ ((packed)) PANNEL_JOG_TABLE;

typedef struct _PANNEL_SHUTTLE_TABLE_T
{              
	char name[PANNEL_TYPE_MAX_LEN];
	u_int key_val[SHUTTLE_INDEX_MAX_NUM];
	int is_top;
	int	shift_val;
	u_char bit_mask;
} __attribute__ ((packed)) PANNEL_SHUTTLE_TABLE;

enum _ITX_KEY_MAP_E {
	KEY_CH1				= 0,
	KEY_CH2				= 1,
	KEY_CH3				= 2,
	KEY_CH4				= 3,
	KEY_CH5				= 4,
	KEY_CH6				= 5,
	KEY_CH7				= 6,
	KEY_CH8				= 7,
	KEY_CH9				= 8,
	KEY_CH10			= 9,
	KEY_CH11			= 10,
	KEY_CH12			= 11,
	KEY_CH13			= 12,
	KEY_CH14			= 13,
	KEY_CH15			= 14,
	KEY_CH16			= 15,
	KEY_POWER			= 16,
	KEY_DISP			= 17,
	KEY_SEQ				= 18,
	KEY_PANIC			= 19,
	KEY_ZOOM			= 20,
	KEY_LOCK			= 21,
	KEY_ARCH			= 22,
	KEY_PTZ				= 23,
	KEY_SETUP			= 24,
	KEY_SEARCH			= 25,
	KEY_LEFT			= 26,
	KEY_UP				= 27,
	KEY_RIGHT			= 28,
	KEY_RETURN			= 29,
	KEY_DOWN			= 30,
	KEY_ENTER			= 31,
	KEY_RW				= 32,		/** << rewind **/
	KEY_BW				= 33,		/** <| backward **/
	KEY_PAUSE			= 34,
	KEY_FW				= 35,		/** |> foward **/
	KEY_FF				= 36,		/** >> **/
	KEY_HOLD			= 37,
	KEY_FREEZE			= 38,
	KEY_TEN				= 39,       /** 1+ **/
	KEY_0				= 40,
	KEY_ALARM			= 41,
	KEY_MENU			= 0x2A,
	
	KEY_COMBO_MODE		= 0x68,

	KEY_NONE			= 0xff
};

enum _ITX_LED_MAP_E {
	ITX_LED_NUM1		= 0,
	ITX_LED_NUM2		= 1,
	ITX_LED_NUM3		= 2,
	ITX_LED_NUM4		= 3,
	ITX_LED_NUM5		= 4,
	ITX_LED_NUM6		= 5,
	ITX_LED_NUM7		= 6,
	ITX_LED_NUM8		= 7,
	ITX_LED_NUM9		= 8,
	ITX_LED_NUM10		= 9,
	ITX_LED_NUM11		= 10,
	ITX_LED_NUM12		= 11,
	ITX_LED_NUM13		= 12,
	ITX_LED_NUM14		= 13,
	ITX_LED_NUM15		= 14,
	ITX_LED_NUM16		= 15,
	ITX_LED_XXX1		= 16,
	ITX_LED_DISPLAY		= 17,
	ITX_LED_SEQUENCE	= 18,
	ITX_LED_PANIC		= 19,
	ITX_LED_ZOOM		= 20,
	ITX_LED_LOCK		= 21,
	ITX_LED_ARCHIVING	= 22,
	ITX_LED_PTZ			= 23,
	ITX_LED_SETUP		= 24,
	ITX_LED_SEARCH		= 25,
	ITX_LED_LEFT		= 26,
	ITX_LED_UP			= 27,
	ITX_LED_RIGHT		= 28,
	ITX_LED_RETURN		= 29,
	ITX_LED_DOWN		= 30,
	ITX_LED_ENTER		= 31,
	ITX_LED_RW			= 32,
	ITX_LED_BP			= 33,                   /** backward **/
	ITX_LED_PAUSE		= 34,
	ITX_LED_FP			= 35,                   /** Foward **/
	ITX_LED_FF			= 36,
	ITX_LED_POWER		= 37,
	ITX_LED_REC			= 38,
	ITX_LED_NET			= 39,
	ITX_LED_ALARM		= 40,
	ITX_LED_HDD1		= 41,
	ITX_LED_HDD2		= 42,
	ITX_LED_HDD3		= 43,
	ITX_LED_HDD4		= 44,
	ITX_LED_HDD5		= 45,
	ITX_LED_ESATA		= 46,
	
	ITX_LED_NONE		= 0xff
};

// JOG definition
typedef enum _JOG_MAP_E
{
	ITX_JOG_RIGHT      = 0x01,
	ITX_JOG_LEFT       = 0x00,
	ITX_JOG_UNKNOWN    = 0xff
} NF_JOG_KEY_IDX_E;

// shuttle definition
typedef enum _NF_ST_KEY_IDX_E
{
	ST_ROTATE_1         = 0x01,
	ST_ROTATE_5         = 0x05,
	ST_ROTATE_7         = 0x07,
	ST_ROTATE_3         = 0x03,
	ST_ROTATE_B         = 0x0b,
	ST_ROTATE_F         = 0x0f,
	ST_ROTATE_D         = 0x0d,
	ST_ROTATE_9         = 0x09,

	ST_ROTATE_0         = 0x00,
	ST_ROTATE_4         = 0x04,
	ST_ROTATE_C         = 0x0c,
	ST_ROTATE_8         = 0x08,
	ST_ROTATE_A         = 0x0A,
	ST_ROTATE_2         = 0x02,
	ST_ROTATE_E         = 0x0e,
	ST_ROTATE_6         = 0x06,
	ST_ROTATE_UKNOWN    = 0xff,
} NF_ST_KEY_IDX_E;

typedef enum ITX_PANEL_INDEX_E
{
	ITX_PANEL_INDEX_ITX_1               = 0,
	ITX_PANEL_INDEX_ITX_2               = 1,
	ITX_PANEL_INDEX_ITX_5               = 2,
	ITX_PANEL_INDEX_DIGIMERGE2U         = 3,
	ITX_PANEL_INDEX_ITX_1_8CH           = 4,
	ITX_PANEL_INDEX_ITX_2_8CH           = 5,
	ITX_PANEL_INDEX_ITX_5_8CH           = 6,
	ITX_PANEL_INDEX_DIGIMERGE2U_8CH     = 7,
	ITX_PANEL_INDEX_NOVUS_8CH           = 8,
	ITX_PANEL_INDEX_SVR4000_4CH         = 9,
	ITX_PANEL_INDEX_SVR4000_8CH         = 10,
	ITX_PANEL_INDEX_SVR4000_16CH        = 11,
	ITX_PANEL_INDEX_CAMLUX_4CH          = 12,
	ITX_PANEL_INDEX_CAMLUX_8CH          = 13,
	ITX_PANEL_INDEX_CAMLUX_16CH         = 14,
	ITX_PANEL_INDEX_SVR5000_4CH         = 15,
	ITX_PANEL_INDEX_SVR5000_8CH         = 16,
	ITX_PANEL_INDEX_SVR5000_16CH        = 17,
	ITX_PANEL_INDEX_SVR3000_4CH         = 18,
	ITX_PANEL_INDEX_SVR3000_8CH         = 19,
	ITX_PANEL_INDEX_SVR3000_16CH        = 20,
	ITX_PANEL_INDEX_HONEYWELL           = 21,
	ITX_PANEL_INDEX_SVR2000             = 22,
	ITX_PANEL_INDEX_4CH_2_5             = 23,
	ITX_PANEL_INDEX_CBC_8CH             = 24,
	ITX_PANEL_INDEX_IAC_A_8CH           = 25,
	ITX_PANEL_INDEX_NOVUS_16CH          = 26,
	ITX_PANEL_INDEX_IAC_B_16CH          = 27,
	ITX_PANEL_INDEX_4CH_ITX_1           = 28,
	ITX_PANEL_INDEX_4CH_2_1             = 29,
	ITX_PANEL_INDEX_4CH_2_9             = 30,
	ITX_PANEL_INDEX_4CH_2_10            = 31,
	ITX_PANEL_INDEX_IAC_B_8CH           = 32,
	ITX_PANEL_INDEX_IAC_C_16CH          = 33,
	ITX_PANEL_INDEX_IAC_C_8CH           = 34,
	ITX_PANEL_INDEX_4CASE_3_1           = 35,
	ITX_PANEL_INDEX_IAC_A_16CH          = 36,
	ITX_PANEL_INDEX_4CASE_3_1_TAKENAKA  = 37,
	ITX_PANEL_INDEX_4CH_2_5_CBC         = 38,
	ITX_PANEL_INDEX_FIPN501             = 39,
	ITX_PANEL_INDEX_FIPN2100A           = 40,
	ITX_PANEL_INDEX_ITXP_2              = 41,
	ITX_PANEL_INDEX_ITX5_2				= 42,
	ITX_PANEL_INDEX_FIPN2200			= 43,
	ITX_PANEL_INDEX_FIPN2300			= 44,
	ITX_PANEL_INDEX_FIPN2400			= 45,
	ITX_PANEL_INDEX_FNSA100				= 46,
    ITX_PANEL_INDEX_UTM2412             = 47,
    ITX_PANEL_INDEX_FNAB2101A           = 48,
    ITX_PANEL_INDEX_CASE4_1		        = 49,
	ITX_PANEL_INDEX_FAFS5000			= 50,
    ITX_PANEL_INDEX_FNAB2102            = 51,
    ITX_PANEL_INDEX_FHV5200A		        = 52,
	ITX_PANEL_INDEX_UNKNOWN				= 53,

	ITX_PANEL_INDEX_MAX					= 54
}ITX_PANEL_INDEX;

#endif
