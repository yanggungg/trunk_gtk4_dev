#ifndef __NF_UTIL_FW_PRGT_H__
#define __NF_UTIL_FW_PRGT_H__

#define FW_UPGRADE_PRGT_ERROR               1
#define FW_UPGRADE_PRGT_OK                  0

typedef struct _NF_FW_PRGT_T
{   
	short   type;
	short   state;

	gint    is_error;              // OK:0 //ERR:1
	
	guint   current; 
	guint   total;
	guint   privates[4];
} NF_FW_PRGT;

typedef enum _NF_FW_PRGT_TYPE_E
{   
	NF_FW_PRGT_TYPE_PRE                 = 0,
	NF_FW_PRGT_TYPE_UBOOT               = 1,
	NF_FW_PRGT_TYPE_KERNEL              = 2,
	NF_FW_PRGT_TYPE_DSP                 = 3,
	NF_FW_PRGT_TYPE_FS                  = 4,
	NF_FW_PRGT_TYPE_LOGO                = 5,
	NF_FW_PRGT_TYPE_FPGA                = 6,
	NF_FW_PRGT_TYPE_FINISH              = 7
} NF_FW_PRGT_TYPE;

typedef enum _NF_FW_PRGT_PRE_E
{
	NF_FW_PRGT_PRE_START                = 0,
	NF_FW_PRGT_PRE_THREAD_CREAT         = 1,
	NF_FW_PRGT_PRE_SEQ                  = 2,
	NF_FW_PRGT_PRE_FILE_OPEN            = 3,
	NF_FW_PRGT_PRE_FILE_READ            = 4,
	NF_FW_PRGT_PRE_S_MAGIC_CHECK        = 5
} NF_FW_PRGT_PRE_E;

typedef enum _NF_FW_PRGT_FINISH_E
{
	NF_FW_PRGT_FNI_START                = 0,
	NF_FW_PRGT_FNI_E_MAGIC_CHECK        = 1,
	NF_FW_PRGT_FNI_SEQ_UPDATE           = 2,
	NF_FW_PRGT_FNI_SET_UPDATE_VARIABLE  = 3,
	NF_FW_PRGT_FNI_UPDATE_FNISH         = 4
} NF_FW_PRGT_FINISH_E;

typedef enum _NF_FW_PRGT_IMG_E
{
	NF_FW_PRGT_IMG_START                = 0,
	NF_FW_PRGT_IMG_ERASE                = 1,
	NF_FW_PRGT_IMG_WRITE                = 2,
	NF_FW_PRGT_IMG_CRC_CHECK            = 3,
} NF_FW_PRGT_IMG_E;

typedef enum _NF_UTIL_FLASH_PRGT_E
{
	NF_UTIL_FLASH_PRGT_NONE     = 0,

	NF_UTIL_FLASH_PRGT_ERASE_BEGIN  = 1,
	NF_UTIL_FLASH_PRGT_ERASE_RUN    = 2,
	NF_UTIL_FLASH_PRGT_ERASE_FINISH = 3,
	NF_UTIL_FLASH_PRGT_ERASE_FAIL   = 4,

	NF_UTIL_FLASH_PRGT_WRITE_BEGIN  = 5,
	NF_UTIL_FLASH_PRGT_WRITE_RUN    = 6,
	NF_UTIL_FLASH_PRGT_WRITE_FINISH = 7,
	NF_UTIL_FLASH_PRGT_WRITE_FAIL   = 8,

	NF_UTIL_FLASH_PRGT_NR
} NF_UTIL_FLASH_PRGT_E;

typedef struct _NF_UTIL_FLASH_PROGRESS_T
{
	guint state;            /*  NF_UTIL_FLASH_CB_E      */
	guint cur_block_cnt;    /*  processed block count   */
	guint tot_block_cnt;
	guint bad_block_cnt;
} NF_UTIL_FLASH_PROGRESS;

typedef void (*cb_flash_fxn_t)(NF_UTIL_FLASH_PROGRESS *data, gpointer context);

gboolean nf_flash_get_progress( NF_UTIL_FLASH_PROGRESS *data );

#endif

