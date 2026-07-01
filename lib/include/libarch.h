/* set tabspace4 */
/*******************************************************************************
*  (c) COPYRIGHT 2008 Intellix                                                 *
*  ALL RIGHT RESERVED                                                          *
*                                                                              *
*  Jongbin Yim,  jongbina@intellix.co.kr                                       *
********************************************************************************

REVISION HISTORY:

Date       Name           Description
__________ ______________ ______________________________________________________
06/13/2008 Jongbin Yim    Created.

................................................................................

DESCRIPTION:

  This file contains structures, definitions and API prototypes for the
  NF Archiving module.
  This file is based on the document "NF Archiving APIs".

................................................................................
*/

#ifndef	_NF_ARCHIVE_H_
#define	_NF_ARCHIVE_H_

/*******************************************************************************
 * includes                                                                    *
 ******************************************************************************/
#include <semaphore.h>
#include "libsst.h"

/*******************************************************************************
 * defines                                                                     *
 ******************************************************************************/
#define LITTLEENDIAN 0
#define BIGENDIAN 1

/*******************************************************************************
 * typedefs                                                                    *
 ******************************************************************************/
// 2016-10-27 오후 2:11:40 choissi 
typedef int (*arch_cipher_fxn_t)(u32 mode, u32 algo, 
								u8 *key,  u8 *iv,  
								u8 *inbuf, u8 *outbuf, 
								u32 len );
								
void arch_set_cipher_fxn( arch_cipher_fxn_t fxn );
void arch_set_cipher_param( u32 enable, u32 algo, u8 *key, u8 *iv);
/* Extra mask for querying */
typedef enum _arch_emask_e {
	ARCH_EMASK_LOG		= 0x01,
	ARCH_EMASK_TEXT		= 0x02,
	ARCH_EMASK_RI		= 0x04,
	ARCH_EMASK_CODEC	= 0x08,
	ARCH_EMASK_PLAYER	= 0x10,
	ARCH_EMASK_NO_AUDIO_TEXT = 0x20,
	ARCH_EMASK_POS_LOG	= 0x40,
	ARCH_EMASK_MULTI_ARCH	= 0x80,
} arch_emask_e;

/* Direction for archiving list mangement */
typedef enum _arch_dir_e {
	ARCH_DIR_FORWARD	= 0,
	ARCH_DIR_BACKWARD	= 1
} arch_dir_e;

/* Archiving status */
typedef enum _arch_status_e {
	ARCH_STATUS_NOTHING		= 0,
	ARCH_STATUS_QUERYING	= 1,
	ARCH_STATUS_ERASING		= 2,
	ARCH_STATUS_EXTRACTING	= 3,
	ARCH_STATUS_BURNING		= 4,
	ARCH_STATUS_WRITING		= 5,
	ARCH_STATUS_SENDING		= 6
} arch_status_e;

/* Error codes */
typedef enum _arch_error_e {
	ARCH_ERR_NONE				= 0,
	ARCH_ERR_INVMODE			= 1,
	ARCH_ERR_INVDEV				= 2,
	ARCH_ERR_INVPARAM			= 3,
	ARCH_ERR_INVMEDIA			= 4,
	ARCH_ERR_MEDIA_FULL			= 5,
	ARCH_ERR_MEDIA_NOTERASABLE	= 6,
	ARCH_ERR_FAIL				= 7,
	ARCH_ERR_FAIL_DEVERR		= 8,
	ARCH_ERR_REQMORE			= 9,
	ARCH_ERR_LISTEMPTY			= 10,
	ARCH_ERR_LISTFULL			= 11,
	ARCH_ERR_LISTADDED			= 12,
	ARCH_ERR_CANCELED			= 13,
	ARCH_ERR_DATALOCKED			= 14,
	ARCH_ERR_MAX_AVAILABLE_SIZE		=15,

	//  added by chcha for ftp
	ARCH_ERR_FTP_CONN = 16,
	ARCH_ERR_FTP_AUTH = 17,
	ARCH_ERR_FTP_FAIL = 18,

	// added by yesing for temp multi session error
	ARCH_ERR_MULTISESSION_ERROR = 19,
	ARCH_ERR_DISABLE_MULTISESSION= 20,
	ARCH_ERR_MAX_TIME_ADJUSTED= 21,
	ARCH_ERR_NO_VIDEO_DATA = 22,
	ARCH_ERR_DATA_OR_BUG = 23,
	ARCH_ERR_AUDIO_DATA_GATHERED_AT_THE_END = 24
} arch_error_e;

typedef struct _arch_dev_info_t {
	u8	ucDevId;
	u8	ucDevType;			/* SCSI peripheral device type. 00h to 1Fh */
	u8	ucMediaChecked;
	u8	ucReserved[5];
	u64	ulMediaSize;		/* Valid only when MediaChecked is set. */
	u64	ulMediaAvail;		/* Available media space */
	s8	sVendor[9];
	s8	sProduct[17];
	s8	sRev[5];
	s8 	sDev[6];
	u8	ucReserved2[2];
} __attribute((packed)) arch_dev_info_t;

typedef struct _arch_progress_t {
	u8	ucStatus;			/* ARCH_STATUS_XXX */
	u8	ucReserved[3];
	u32	uCurrent;			/* %% progress = uCurrent * 100 / uTotal */
	u32	uTotal;
	u32	uTimeElapsed;
	u32	uTimeRemain;
} __attribute((packed)) arch_progress_t;

/* Callback function type */
typedef void (*arch_cb_fxn_t)(int result, void *context);

struct error_info{
        u32     ch;
        u32     time;
        u32     duration;
};

typedef enum _arch_dvr_tpye_e {
	ARCH_DVR_TYPE_NONE		= 0,
	ARCH_DVR_TYPE_AVR		= 1,
	ARCH_DVR_TYPE_XVR		= 2,
	ARCH_DVR_TYPE_HTM		= 3,
	ARCH_DVR_TYPE_NF		= 4,
	ARCH_DVR_TYPE_HNF		= 5,
	ARCH_DVR_TYPE_PNF		= 6,
	ARCH_DVR_TYPE_UTM		= 7,
	ARCH_DVR_TYPE_ATM		= 10,
	ARCH_DVR_TYPE_ANF		= 11,
	ARCH_DVR_TYPE_OTM		= 20,
	ARCH_DVR_TYPE_SNF		= 21,
	ARCH_DVR_TYPE_STM		= 30,
	ARCH_DVR_TYPE_IPX		= 40,
	ARCH_DVR_TYPE_HDSDI	= 41,
	ARCH_DVR_TYPE_HDY		= 42,
	ARCH_DVR_TYPE_NETRA_ANF= 43
} arch_dvr_type_e;

/*******************************************************************************
 * globals                                                                     *
 ******************************************************************************/

/*******************************************************************************
 * locals                                                                      *
 ******************************************************************************/

/*******************************************************************************
 * function prototypes                                                         *
 ******************************************************************************/
int arch_manager_start(void);
int arch_manager_stop(void);

/***** APIs for normal querying ***********************************************/
/**
 * Queries snnapshot archiving.
 * @ch: channel number
 * @t_image: time stamp of the image, in nano second tick, GMT
 * @image_size: size of the image, in bytes
 * @image: pointer for memory storing image
 * @tag: tag string
 * @user: user name string
 * @memo: memo string
 * @info: output buffer to store the query result
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVPARAM
 *  -ARCH_ERR_FAIL
 */
int arch_query_snap(u8 ch, u64 t_image, u32 image_size, void *image,
		s8 *tag, s8 *user, s8 *memo, arch_snap_info_t *info);

/**
 * Queries AVI movie archiving.
 * @t_beg: begin time to query, in nano second tick, GMT
 * @t_end: end time to query, in nano second tick, GMT
 * @chmask: bitwise channel selection information
 * @emask: extra data selection information (ARCH_EMASK_XXX)
 * @tag: tag string
 * @user: user name string
 * @memo: memo string
 * @info: output buffer to store the query result
 * @fxn_cb: callback function for completion for non-blocking mode
 * @ctx_cb: context for the callback function
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVPARAM
 *  -ARCH_ERR_FAIL
 */
int arch_query_avi(u8 hide, u64 t_beg, u64 t_end, u64 chmask, u8 emask,
		s8 *tag, s8 *user, s8 *memo, arch_avi_info_t *info,
		arch_cb_fxn_t fxn_cb, void *ctx_cb);

/**
 * Queries AVI movie archiving.
 * @t_beg: begin time to query, in nano second tick, GMT
 * @t_end: end time to query, in nano second tick, GMT
 * @chmask: bitwise channel selection information
 * @emask: extra data selection information (ARCH_EMASK_XXX)
 * @tag: tag string
 * @user: user name string
 * @memo: memo string
 * @limit : query size limit(MB)
 * @fix_time_pos : to recalucate query time if query size was exceed to limit.
 * @info: output buffer to store the query result
 * @fxn_cb: callback function for completion for non-blocking mode
 * @ctx_cb: context for the callback function
 * @limit : size limit in MB
 * @option : 0(nothing), 1(start time fix & calculate to limit time), 2(end time fix & calculate to limit time)
 *               3(end time will be changed to size limit(start time fix)), 4(start time will be changed to size limit(end time fix))
 *               2, 4 options are not yet supported.
 * @whole_check : if set to one, query start time to end time without stopping at limitMb
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVPARAM
 *  -ARCH_ERR_FAIL
 */
 
int arch_query_avi_ex(u8 hide, u64 t_beg, u64 t_end, u64 chmask, u8 emask, s8 *tag, s8 *user,
	s8 *memo, arch_avi_info_t *result, arch_cb_fxn_t fxn_cb, void *ctx_cb, u32 limitMb, u32 option, u32 whole_check);
	
/***** APIs for archiving in the local playback mode **************************/
/**
 * Starts AVI movie archiving in the local playback mode.
 * @chmask: bitwise channel selection information
 * @emask: extra data selection information (ARCH_EMASK_XXX)
 * @tag: tag string
 * @user: user name string
 * @memo: memo string
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVMODE
 *  -ARCH_ERR_INVPARAM
 *  -ARCH_ERR_FAIL
 */
int arch_pb_start_avi(u64 chmask, u8 emask, s8 *tag, s8 *user, s8 *memo);

/**
 * Queries AVI movie archiving in the local playback mode.
 * @info: output buffer to store the query result
 * @fxn_cb: callback function for completion for non-blocking mode
 * @ctx_cb: context for the callback function
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVMODE
 *  -ARCH_ERR_INVPARAM
 *  -ARCH_ERR_FAIL
 */
int arch_pb_query_avi(arch_avi_info_t *info, arch_cb_fxn_t fxn_cb, void *ctx_cb);


/**
 * Queries AVI movie archiving in the local playback mode.
 * @info: output buffer to store the query result
 * @fxn_cb: callback function for completion for non-blocking mode
 * @ctx_cb: context for the callback function
 * @limit : size limit in MB
 * @option : 0(nothing), 1(start time fix & calculate to limit time), 2(end time fix & calculate to limit time)
 *               3(end time will be changed to size limit(start time fix)), 4(start time will be changed to size limit(end time fix))
 *               2, 4 options are not yet supported.
 * @whole_check : if set to one, query start time to end time without stopping at limitMb
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVMODE
 *  -ARCH_ERR_INVPARAM
 *  -ARCH_ERR_FAIL
 */
int arch_pb_query_avi_ex(arch_avi_info_t *result, arch_cb_fxn_t fxn_cb, void *ctx_cb, 
		u32 limitMb, u32 option, u32 whole_check);
/**
 * Stops AVI movie archiving in the local playback mode.
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVMODE
 *  -ARCH_ERR_FAIL
 */
int arch_pb_stop_avi(void);


/***** APIs for handling the query result *************************************/
/**
 * Modifies currently queried archiving information.
 * @tag: tag string
 * @user: user name string
 * @memo: memo string
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVMODE
 *  -ARCH_ERR_FAIL
 */
int arch_info_modify(s8 *tag, s8 *user, s8 *memo);

/**
 * Destroys currently queried archiving information.
 * @fxn_cb: callback function for completion for non-blocking mode
 * @ctx_cb: context for the callback function
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVMODE
 *  -ARCH_ERR_FAIL
 */
int arch_info_destroy(arch_cb_fxn_t fxn_cb, void *ctx_cb);

/**
 * Adds an archiving entry (currently queried) to the list.
 * @fxn_cb: callback function for completion for non-blocking mode
 * @ctx_cb: context for the callback function
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVMODE
 *  -ARCH_ERR_FAIL
 *  -ARCH_ERR_LISTFULL
 *  -ARCH_ERR_LISTADDED
 */
int arch_info_add(arch_cb_fxn_t fxn_cb, void *ctx_cb);


/***** APIs for archiving list (bookmark) management **************************/
/**
 * Gets the number of the entries in the archiving list.
 * @type: archiving type, 0 for snapshot, 1 for avi movie, 2 for raw data
 *        (ARCH_TYPE_XXX)
 * @fxn_cb: callback function for completion for non-blocking mode
 * @ctx_cb: context for the callback function
 * @return: non negative total entry count for the specified type of list.
 * Available errors:
 *  -ARCH_ERR_INVPARAM
 *  -ARCH_ERR_FAIL
 *  -ARCH_ERR_LISTEMPTY
 */
int arch_list_get_count(u8 type, arch_cb_fxn_t fxn_cb, void *ctx_cb);

/**
 * Gets stored snapshot archiving list entries.
 * @dir: direction, 0 for forward, 1 for backward (ARCH_DIR_XXX)
 * @arch_id: start archiving id for search
 * @rcount: request count
 * @get_image: flag to get real image
 * @list: output buffer to store the result, list[rcount]
 * @fxn_cb: callback function for completion for non-blocking mode
 * @ctx_cb: context for the callback function
 * @return: non negative obtained entry count if successful,
 *          negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVPARAM
 *  -ARCH_ERR_FAIL
 *  -ARCH_ERR_LISTEMPTY
 */
int arch_list_get_snap(u8 dir, u16 arch_id, u16 rcount, u8 get_image,
		arch_snap_info_t *list, arch_cb_fxn_t fxn_cb, void *ctx_cb);

/**
 * Gets stored AVI movie archiving list entries.
 * @dir: direction, 0 for forward, 1 for backward (ARCH_DIR_XXX)
 * @arch_id: start archiving id for search
 * @rcount: request count
 * @list: output buffer to store the result, list[rcount]
 * @fxn_cb: callback function for completion for non-blocking mode
 * @ctx_cb: context for the callback function
 * @return: non negative obtained entry count if successful,
 *          negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVPARAM
 *  -ARCH_ERR_FAIL
 *  -ARCH_ERR_LISTEMPTY
 */
int arch_list_get_avi(u8 dir, u16 arch_id, u16 rcount,
		arch_avi_info_t *list, arch_cb_fxn_t fxn_cb, void *ctx_cb);

/**
 * Deletes an archiving entry from the list.
 * @type: archiving type, 0 for snapshot, 1 for avi movie, 2 for raw data
 *        (ARCH_TYPE_XXX)
 * @arch_id: archiving id of an entry to delete from the list
 * @fxn_cb: callback function for completion for non-blocking mode
 * @ctx_cb: context for the callback function
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVPARAM
 *  -ARCH_ERR_FAIL
 */
int arch_list_delete(u8 type, u16 arch_id, arch_cb_fxn_t fxn_cb, void *ctx_cb);



/* ftp connection test = creating directory, changing directory, writing ftp_test file */
int arch_ftp_test(arch_cb_fxn_t fxn_cb, void *ctx_cb);


/***** APIs for burning (writing) *********************************************/
/**
 * Starts the burning operation.
 * @type: archiving type, 0 for snapshot, 1 for avi movie, 2 for raw data
 *        (ARCH_TYPE_XXX)
 * @arch_id: archiving id of an entry to burn or 0 for currently queried
 * @dev_id: archiving device id
 * @erase: flag to erase the medium prior to burn
 * @fxn_cb: callback function for completion for non-blocking mode
 * @ctx_cb: context for the callback function
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVMODE
 *  -ARCH_ERR_INVDEV
 *  -ARCH_ERR_INVPARAM
 *  -ARCH_ERR_INVMEDIA
 *  -ARCH_ERR_MEDIA_FULL
 *  -ARCH_ERR_MEDIA_NOTERASABLE
 *  -ARCH_ERR_FAIL
 *  -ARCH_ERR_FAIL_DEVERR
 *  -ARCH_ERR_REQMORE
 */
int arch_burn_start(u8 type, u16 arch_id, u8 dev_id, u8 erase,
		arch_cb_fxn_t fxn_cb, void *ctx_cb);

/**
 * Stops the burning operation. (clean up)
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVMODE
 *  -ARCH_ERR_FAIL
 */
int arch_burn_end(void);

/**
 * Cancels the non-blocking burning operation.
 * @fxn_cb: callback function for completion for non-blocking mode
 * @ctx_cb: context for the callback function
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVMODE
 *  -ARCH_ERR_FAIL
 */
int arch_burn_cancel(arch_cb_fxn_t fxn_cb, void *ctx_cb);


/***** APIs for archiving device handling *************************************/
/**
 * Gets the archiving device list. (device table)
 * @dev_table: output buffer to store the archiving devcie table
 *             dev_table[ARCH_MAX_DEVICES]
 * @fxn_cb: callback function for completion for non-blocking mode
 * @ctx_cb: context for the callback function
 * @return: non negative obtained device count if successful,
 *          negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVPARAM
 *  -ARCH_ERR_FAIL
 */
int arch_dev_get_list(arch_dev_info_t *dev_table,
		arch_cb_fxn_t fxn_cb, void *ctx_cb);

/**
 * Registers user callback function for the device change notification.
 * @fxn_cb: callback function for device change notification
 * @ctx_cb: context for the callback function
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_FAIL
 */
int arch_dev_set_notify(arch_cb_fxn_t fxn_cb, void *ctx_cb);

/**
 * Unregisters user callback function for the device change notification.
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_FAIL
 */
int arch_dev_unset_notify(void);


/***** Miscellaneous APIs *****************************************************/
/**
 * Gets the archiving progress.
 * @progress: output buffer to store the progress
 * @return: 0 if successful, negative if failed. (-error code)
 * Available errors:
 *  -ARCH_ERR_INVMODE
 *  -ARCH_ERR_FAIL
 */
int arch_get_progress(arch_progress_t *progress);

int arch_dev_get_size(arch_dev_info_t *dev_table,
		arch_cb_fxn_t fxn_cb, void *ctx_cb);
		
int arch_set_timezone(u8 timezone, u8 dst);		
int arch_log_set_string(u8 type, u8 num, u8 *string, u16 size);
void arch_set_sarkozy(u8 enable);
int arch_get_error_info(struct error_info** p);

#define modify_091027	1
#if modify_091027
int get_archiving_flag(void);
void set_archiving_flag(int val);
#endif

struct ftp_driver_t {
	char server[256];
	int port;
	char username[64];
	char password[64];
	char dir_name[256];

	unsigned int       is_pasv;
	unsigned int       is_anon;

	unsigned int       timeout_conn_sec;
	unsigned int       conn_retry_cnt;
	unsigned int       timeout_rx_sec;
	unsigned int       timeout_tx_sec;
};

struct cam_name_t {
	char name[128];
};

void arch_set_ftp_en(u8 enable);
void arch_set_ftp_info(struct ftp_driver_t *ftp);
void arch_set_size_limit(u32 size);
void arch_set_no_au_ch_sel(u8 enable);
void arch_set_dvr_type(u8 type);

void arch_set_cam_title(struct cam_name_t cam[32]);
void arch_set_system_name(s8 *name);

// 2014-09-10 오후 7:22:51 choissi
void arch_set_mac_addr(s8 *mac);

#define MAX_FILE_NUMBER 300				//means 300GB

//Multi archiving
extern u8 multiarch;
void arch_set_multi(u32 type);
void arch_set_takex_log(u8 enable);

#define MULTI_PLAYER 1
#define POS_PLAYER 2
extern u8 set_player;
void arch_set_player(u32 type);

extern u8 en_multi;
void arch_set_en_multi(u32 type);
void arch_set_camera_type(u32 type);

int arch_scanODD(s8 *odd_name);
	
#endif	/* _NF_ARCHIVE_H_ */
