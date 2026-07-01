#ifndef __NF_UTIL_FW_H__
#define __NF_UTIL_FW_H__

#include "nf_util_flash.h"

#define FW_UPGRADE_MAX_BUFFER					256
#define FW_UPGRADE_MAX_MTD_NUM					32
#define FW_UPGRADE_UBL_MTD_NUM					0
#define FW_UPGRADE_MAX_IMG_TYPE_NUM				16	


#define FW_UPGRADE_MAX_MAGIC_BUF				4
#define FW_UPGRADE_NF_MAGIC_S					"ITXS"
#define FW_UPGRADE_NF_MAGIC_E					"ITXE"
#define FW_UPGRADE_NAME_TITLE					"nf_firmware"

#define FW_UPGRADE_NAND_PAGE_SIZE				2048
#define FW_UPGRADE_NAND_OOB_SIZE				64

#if 0
	#define FW_UPGRADE_MTD_PING_NUM					4
	#define FW_UPGRADE_MTD_PONG_NUM					14
#else	// Novatek FW Param
	#define FW_UPGRADE_MTD_PING_NUM					12
	#define FW_UPGRADE_MTD_PONG_NUM					26
#endif

#if defined(ITX_NAND_256M)
	#define FW_UPGRADE_BACKUP_PARTITION_DATA_ADDR	0xE900000
	#define FW_UPGRADE_BACKUP_PARTITION_RAM_ADDR	0xEA00000
#else
	#define FW_UPGRADE_BACKUP_PARTITION_DATA_ADDR	0x6900000
	#define FW_UPGRADE_BACKUP_PARTITION_RAM_ADDR	0x6A00000
#endif


typedef enum _NF_FW_UPGRADE_MTD_NUM_E
{
	FW_UPGRADE_UBOOT_MTD_NUM                = 4,

	FW_UPGRADE_UBOOT_PING_MTD_NUM           = 4,
	FW_UPGRADE_LOGO_PING_MTD_NUM            = 9,
	FW_UPGRADE_KERNEL_PING_MTD_NUM          = 6,
	FW_UPGRADE_FILESYS_PING_MTD_NUM         = 7,

	FW_UPGRADE_UBOOT_PONG_MTD_NUM           = 22,
	FW_UPGRADE_LOGO_PONG_MTD_NUM            = 27,
	FW_UPGRADE_KERNEL_PONG_MTD_NUM          = 24,
	FW_UPGRADE_FILESYS_PONG_MTD_NUM         = 25,

} NF_FW_UPGRADE_MTD_NUM;

typedef enum _NF_FW_TYPE_E
{
	NF_FW_TYPE_UBOOT	=	0,
	NF_FW_TYPE_KERNEL	=	1,
	NF_FW_TYPE_DSP 		=	2,
	NF_FW_TYPE_FILESYS 	=	3,
	NF_FW_TYPE_LOGO	 	=	4,
	NF_FW_TYPE_FPGA 	=	5,
	NF_FW_TYPE_RSVD_B 	=	6
} NF_FW_TYPE_E;

typedef struct _NF_FW_IMAGE_HEADER_T
{
	gchar	magic[4]; 				// "ITXS"
	image_header_t	fwheader;

	gchar	model[64];
	gchar	vendor[32];
	gchar	lang[32];
	gchar	option[64];
	gchar	version[64];
	guint   seq;
	gchar	reserved[4][32];

	guint	sec_cnt;
	image_header_t sec_header[16];

} NF_FW_IMAGE_HEADER;

#if 0
#define FW_UPGRADE_PRGT_ERROR				1
#define FW_UPGRADE_PRGT_OK					0

typedef struct _NF_FW_PRGT_T
{
	short	type;
	short	state;

	gint	is_error;              // OK:0 //ERR:1

	guint	current; 
	guint	total;
	guint	privates[4];
} NF_FW_PRGT;

typedef enum _NF_FW_PRGT_TYPE_E
{
	NF_FW_PRGT_TYPE_PRE					= 0,
	NF_FW_PRGT_TYPE_UBOOT				= 1,
	NF_FW_PRGT_TYPE_KERNEL				= 2,
	NF_FW_PRGT_TYPE_DSP					= 3,
	NF_FW_PRGT_TYPE_FS					= 4,
	NF_FW_PRGT_TYPE_LOGO				= 5,
	NF_FW_PRGT_TYPE_FPGA				= 6,
	NF_FW_PRGT_TYPE_FINISH				= 7
} NF_FW_PRGT_TYPE;

typedef enum _NF_FW_PRGT_PRE_E
{
	NF_FW_PRGT_PRE_START				= 0,
	NF_FW_PRGT_PRE_THREAD_CREAT			= 1,
	NF_FW_PRGT_PRE_SEQ					= 2,
	NF_FW_PRGT_PRE_FILE_OPEN			= 3,
	NF_FW_PRGT_PRE_FILE_READ			= 4,
	NF_FW_PRGT_PRE_S_MAGIC_CHECK		= 5	
} NF_FW_PRGT_PRE_E;

typedef enum _NF_FW_PRGT_FINISH_E
{
	NF_FW_PRGT_FNI_START				= 0,
	NF_FW_PRGT_FNI_E_MAGIC_CHECK		= 1, 
	NF_FW_PRGT_FNI_SEQ_UPDATE			= 2,
	NF_FW_PRGT_FNI_SET_UPDATE_VARIABLE	= 3, 
	NF_FW_PRGT_FNI_UPDATE_FNISH			= 4
} NF_FW_PRGT_FINISH_E;

typedef enum _NF_FW_PRGT_IMG_E
{
	NF_FW_PRGT_IMG_START				= 0,
	NF_FW_PRGT_IMG_ERASE				= 1,
	NF_FW_PRGT_IMG_WRITE				= 2,
	NF_FW_PRGT_IMG_CRC_CHECK			= 3,
} NF_FW_PRGT_IMG_E;
#endif

typedef struct _NF_FW_IMAGE_LIST_T
{
	gchar	filename[FW_UPGRADE_MAX_BUFFER];
	NF_FW_IMAGE_HEADER	fwheader;
} NF_FW_IMAGE_LIST; 

#define FW_LIST_SIZE					sizeof(NF_FW_IMAGE_LIST)

#define FW_UPGRADE_NF_MAGIC_U 			"ITXU"
typedef struct _NF_FW_UPGRADE_CHECK_T
{
	gchar	magic[4];
	gint	is_upgrade;
} NF_FW_UPGRADE_CHECK;

#define IMAGE_TABLE_MAX_NUM         16

typedef struct _NF_FW_IMAGE_LIST_TABLE_T
{
	gchar   name[32];
	gint    ping_mtd_num;
	gint    pong_mtd_num;
	guint   data_len;
	guint   crc_check_len;
	guint   checksum;
	gint    autoplace;
	gint    writeoob;
	gint    img_type;
	gint    is_header_write;
	guint   rsvd1;
	guint   rsvd2;
} NF_FW_IMAGE_LIST_TABLE;

gboolean nf_fw_start_upgrade(gchar *fw_filename, guint fwup_status);
gboolean nf_fw_file_validate_check(const gchar *filename);
gboolean nf_fw_crc_check(gint mtd_num, guint file_checksum, guint filesize, gint img_type, gint prgt_type, gboolean is_header_write);
gboolean nf_fw_set_seq(guint *ping_seq, guint *pong_seq, gint is_first, NF_FW_IMAGE_LIST *nand_imglist);
gboolean nf_fw_update_uboot(FILE *fp, glong offset_uboot, NF_FW_IMAGE_LIST_TABLE *img_list_table, gint table_index);
void nf_fw_print_imgh(image_header_t *img_header);

gboolean nf_fw_set_app_param(void);

typedef enum _NF_FWUP_STATUS_E
{
	NF_FWUP_STATUS_DONE						= 0,
	NF_FWUP_STATUS_FAIL						= 1,
	NF_FWUP_STATUS_NET_FAIL					= 2,
	NF_FWUP_STATUS_RAM_FAIL					= 3,
	NF_FWUP_STATUS_NET_DOWN_FAIL			= 4,
	NF_FWUP_STATUS_UPGRADE					= 0x10,
	NF_FWUP_STATUS_UPGRADE_DONE				= 0x20,
	NF_FWUP_STATUS_UPGRADE_FAIL				= 0x21,
	NF_FWUP_STATUS_DB_FAIL					= 0x22,
	NF_FWUP_STATUS_UPGRADE_NET				= 0x30,
	NF_FWUP_STATUS_UPGRADE_NET_DONE			= 0x40,
	NF_FWUP_STATUS_UPGRADE_NET_FAIL			= 0x41,
	NF_FWUP_STATUS_NET_DB_FAIL				= 0x42,
	NF_FWUP_STATUS_UPGRADE_RAM				= 0x50,
	NF_FWUP_STATUS_UPGRADE_RAM_DONE			= 0x60,
	NF_FWUP_STATUS_UPGRADE_RAM_FAIL			= 0x61,
	NF_FWUP_STATUS_RAM_DB_FAIL				= 0x62,
	NF_FWUP_STATUS_UPGRADE_NET_DOWN			= 0x80,
	NF_FWUP_STATUS_UPGRADE_NET_DOWN_DONE	= 0x81,
	NF_FWUP_STATUS_UPGRADE_NET_DOWN_FAIL	= 0x82,

	NF_FWUP_STATUS_UPGRADE_FACTORY			= 0x90,

	NF_FWUP_STATUS_UNKNOWN					= 0xFF,
} NF_FWUP_STATUS_E;

#endif

