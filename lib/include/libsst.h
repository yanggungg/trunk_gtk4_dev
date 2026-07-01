/* set tabspace4 */
/*******************************************************************************
*  (c) COPYRIGHT 2007 Intellix                                                 *
*  ALL RIGHT RESERVED                                                          *
*                                                                              *
*  Jongbin Yim,  jongbina@intellix.co.kr                                       *
********************************************************************************

REVISION HISTORY:

Date       Name           Description
__________ ______________ ______________________________________________________
11/23/2007 Jongbin Yim    Created.

................................................................................

DESCRIPTION:

  This file contains structures, definitions and API prototypes for the
  SST library. This file will be provided with the SST library. (paired set)
  This file will be used by the ifs file system driver. (with __KERNEL__ option)
  This file is based on the document "NFDVR Storage Streamer Specification".
  To use the libsst.a libpthread must be added. (LDFLAGS)

................................................................................
*/

/**
 * @file  libsst.h
 * @brief  Describes the interface to the SST library.
 */

#ifndef	_LIBSST_H_
#define	_LIBSST_H_

/*******************************************************************************
 * includes                                                                    *
 ******************************************************************************/

#ifndef	__KERNEL__
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <pthread.h>
#endif	/* __KERNEL__ */

/*******************************************************************************
 * defines                                                                     *
 ******************************************************************************/

#define	LIBNAME		"libsst"		/**< Name of this library */

/* ENABLE/DISABLE OPTIONS */
#define SST_USE_MIRRORING		0

/* Callback events */
#define	SST_EVT_NONE			0	/**< No event */
#define	SST_EVT_DISKFULL		1	/**< Disk full event */
#define	SST_EVT_OWSTART			2	/**< Overwrite start event */
#define	SST_EVT_OVERLAP			3	/**< Playback overlap event */
#define	SST_EVT_IOERR			4	/**< I/O error event */
#define  SST_EVT_DEVICE_CON             5
#define  SST_EVT_DEVICE_DISCON  6
#define  SST_EVT_UNCIOERROR             7       /**< RAID disk failure */



#define	SST_EVT_FSSTARTBEG		16	/**< File system starting is begun */
#define	SST_EVT_FSSTARTCMPL		17	/**< File system starting is completed */
#define	SST_EVT_FORMATBEG		18	/**< Formatting is begun */
#define	SST_EVT_FORMATCMPL		19	/**< Formatting is completed */
#define	SST_EVT_RECOVERYBEG		20	/**< Recoverying is begun */
#define	SST_EVT_RECOVERYCMPL	21	/**< Recoverying is completed */
#define	SST_EVT_FSSTOPBEG		22	/**< File system stopping is begun */
#define	SST_EVT_FSSTOPCMPL		23	/**< File system stopping is completed */
#define	SST_EVT_DELDATABEG		24	/**< Data deleting is begun */
#define	SST_EVT_DELDATACMPL		25	/**< Data deleting is completed */
#define	SST_EVT_PRESERVEBEG		26	/**< Data preserving is begun */
#define	SST_EVT_PRESERVECMPL	27	/**< Data preserving is completed */
#define	SST_EVT_DISKCHKBEG		28	/**< Disk checking is begun */
#define	SST_EVT_DISKCHKCMPL		29	/**< Disk checking is completed */
#define	SST_EVT_DISKCHKBAD		30	/**< Bad block is detected when checking */
#define	SST_EVT_DISKCHKCANCEL	31	/**< Disk checking is canceled */
#define	SST_EVT_RTLIMITCOMPL	32	/**< File system starting is begun */
#define 	SST_EVT_GET_ESTG_INFO	33
#define  SST_EVT_RAIDIOERR		34  /**< RAID disk failure */
#define  SST_EVT_DISKIOERR		35  /**< Disk failure */
#define  SST_EVT_RTLIMITSTART		36  /**< Disk failure */
#define	SST_EVT_HOLDSYSTEM			37
#define	SST_EVT_PRIVACYBEG		38
#define	SST_EVT_PRIVACYCMPL		39
#define	SST_EVT_SAVE_SYSTEM_ID		40
#define	SST_EVT_MAX				41	/**< Maximum value (!= count) */

/* Progress types */
#define	SST_PRGT_NONE			0	/**< Nothing, there is no operation */
#define	SST_PRGT_FSSTART		1	/**< Progress for file system start */
#define	SST_PRGT_FSSTOP			2	/**< Progress for file system stop */
#define	SST_PRGT_FORMAT			3	/**< Progress for format */
#define	SST_PRGT_RECOVERY		4	/**< Progress for recovery */
#define	SST_PRGT_DELETE			5	/**< Progress for delete */
#define	SST_PRGT_PRESERVE		6	/**< Progress for preserve */
#define	SST_PRGT_CHKDISK		7	/**< Progress for check disk */
#define SST_PRGT_RTLIMIT        8	/**< Progress for recording time limit */
#define	SST_PRGT_PRIVACY		9	/**< Progress for privacy */
#define	SST_PRGT_MAX			9	/**< Maximum value (!= count) */


/* Error codes */
#define	SST_ERR_NONE			0	/**< No error */
#define	SST_ERR_SEQERR			1	/**< Call sequence error */
#define	SST_ERR_INVPARAM		2	/**< Invalid parameter */
#define	SST_ERR_INVSTM			3	/**< Invalid stream id or not present */
#define	SST_ERR_STMBSY			4	/**< Improper stream id or already opened */
#define	SST_ERR_STMERR			5	/**< The stream has internal errors */
#define	SST_ERR_DATALOCKED		6	/**< Some of the data are locked */
#define	SST_ERR_DISKFULL		7	/**< Disks are full */
#define	SST_ERR_NODISK			8	/**< There is no disk */
#define	SST_ERR_NOMEM			9	/**< There is not enough memory */
#define	SST_ERR_NOSPACE			10	/**< There is not enough space on disks */
#define	SST_ERR_IO				11	/**< An I/O error is occurred */
#define	SST_ERR_TIMEOUT			12	/**< Request timed out */
#define	SST_ERR_NODATA			13	/**< There is no data */
#define	SST_ERR_ENDDATA			14	/**< End data is reached */
#define	SST_ERR_EMPTY			15	/**< The stream is empty */
#define SST_ERR_OVERLAP 		16	/**< The (playback) stream is overlapped */
#define SST_ERR_MAX_AVAILABLE_SIZE	17	/* about 20GB*/
#define SST_ERR_NO_IFRAME			18	/* There is no iframe in this Macroblock */
#define SST_ERR_MAX_TIME_ADJUSTED 	19	/* max time adjusted if fix_time_pos > 0 && size_limit */
#define SST_ERR_NO_VIDEO_DATA	 	20	/* there is only log & pos_log data when query is operated.*/
#define SST_ERR_WRITE_LOG_TO_RAM	 21	/* */
#define SST_ERR_NAND_LOG_TO_SST_LIBRARY	 22	/* NAND_LOG_TO_SST_LIBRARY(ifsdrv.ko -> libsst.so) */

//raid
#define SST_ERR_RAID_NO_CTRL 				23
#define SST_ERR_RAID_NOT_ENOUGH_DISK		24
#define SST_ERR_RAID_FW_UP_FAIL				25
#define SST_ERR_RAID_NO_REBUILD				26
#define SST_ERR_RAID_NO_EVENET				27
#define SST_ERR_RAID_API						28

//Check sst_err_string & NF_SST_ERR_E in nf_api_disk.h, after adding the "Error codes".

#define	SST_ERR_MAX				22	/**< Maximum value (!= count) */
//check error string in sst_debug.c whenever add error code

//captainnn
#define	SST_MAX_CH				128


#define	align(t, s, n)		( (s + n - 1) & ((t)~(n - 1)) )
#define	icodec_align(s, n)	align(u32, sizeof(struct icodec_header_t) + (s), n)

#define p64(name, s) printf("%s %u-%u(%u)\n", name, (u32)(s >> 32), (u32)(s & 0xffffffff), (u32)(s/1000000000LL))
#define T64ToStampx(name, s, x)							\
	{												\
		u32 sec, ms;								\
		sec = s / 1000000000LL;						\
		ms = (s - sec*1000000000LL) / 5000000ll;	\
		sprintf(x, "%s Sec(%u), 5ms(%u)\n", name, sec, ms);	\
	}

#define T64ToStamp(name, s)							\
	{												\
		u32 sec, ms;								\
		sec = s / 1000000000LL;						\
		ms = (s - sec*1000000000LL) / 5000000ll;	\
		printf("%s Sec(%u), 5ms(%u)\n", name, sec, ms);	\
	}


#define T64ToSecMs(s, sec, ms)						\
	{												\
		sec = s / 1000000000LL;						\
		ms = (s - sec*1000000000LL) / 5000000ll;	\
	}

#ifndef MIN
	#define MIN(X, Y) ((X)<(Y)?(X):(Y))
#endif

#ifndef MIN3
	#define	MIN3(x, y, z)		( ( MIN(x, y) > z ) ? z : MIN(x, y) )
#endif

#ifndef MAX
	#define MAX(X, Y) ((X)>(Y)?(X):(Y))
#endif

#ifndef MAX3
	#define	MAX3(x, y, z)		( ( MAX(x, y) > z ) ? MAX(x, y) : z )
#endif

/** @cond INTERNAL */

#define F_LEV1					(1024*4)
#define F_LEV1_ALIGN			16
#define F_LEV2					(1024*8)
#define F_LEV2_ALIGN			32
#define F_LEV3					(1024*16)
#define F_LEV3_ALIGN			64
#define F_LEV4					(1024*32)
#define	F_LEV4_ALIGN			128
#define F_OTHER_ALIGN 			128

/** @endcond */

/*******************************************************************************
 * typedefs                                                                    *
 ******************************************************************************/

#if !defined(__KERNEL__) && !defined(_NMF_H_)
//#if !defined(_NMF_H_)
/** @brief  64bit unsigned */
typedef unsigned long long u64;
/** @brief  32bit unsigned */
typedef unsigned int u32;
/** @brief  16bit unsigned */
typedef unsigned short u16;
/** @brief  8bit unsigned */
typedef unsigned char u8;

/** @brief  64bit signed */
typedef long long s64;
/** @brief  32bit signed */
typedef int s32;
/** @brief  16bit signed */
typedef short s16;
/** @brief  8bit signed */
typedef char s8;
#endif	/* __KERNEL__, _NMF_H_ */

/* Callback function types */
/** @brief  Memory allocation function type */
typedef void *(*sst_malloc_fxn_t)(u32 size, u32 align);
/** @brief  Memory free function type */
typedef void (*sst_mfree_fxn_t)(void *mem, u32 size);
/** @brief  Virtual to physical address conversion function type */
typedef u32 (*sst_mvtop_fxn_t)(void *virt);
/** @brief  Physical to virtual address conversion function type */
typedef void *(*sst_mptov_fxn_t)(unsigned long phys);
/** @brief  Event callback function type */
typedef void (*sst_event_fxn_t)(int eventnum, int arg, void *context);

/**
 * @brief  Playback Types
 */
enum _pb_type_e {
	PB_TYPE_LOCAL			= 0,
	PB_TYPE_REMOTE			= 1
};

/**
 * @brief  Marco Block Types
 */
enum _mb_type_e {
	FREEMB	= 0,
	IFMB	= 1,
	RDMB	= 2,
	RIMB	= 3,
	LDMB	= 4,
	TDMB	= 5,
	ADMB	= 6
};

#if 0 //ndef _NMF_H_

/**
 * @brief  Resolutions
 */
typedef enum _icodec_resolution_e {
	RES_NTSC_CIF		= 0x01,	/**< NTSC CIF */
	RES_NTSC_2CIF		= 0x02,	/**< NTSC 2CIF */
	RES_NTSC_4CIF		= 0x04,	/**< NTSC 4CIF */
	RES_NTSC_4CIFP		= 0x84,	/**< NTSC 4CIF progressive */
	RES_PAL_CIF			= 0x11,	/**< PAL CIF */
	RES_PAL_2CIF		= 0x12,	/**< PAL 2CIF */
	RES_PAL_4CIF		= 0x14,	/**< PAL 4CIF */
	RES_PAL_4CIFP		= 0x94,	/**< PAL 4CIF progressive */

	RES_640x480			= 0x85,	/**< 640x480 */
	RES_720x480			= 0x86,	/**< 720x480 */
	RES_720x576			= 0x87,	/**< 720x576 */
	RES_800x600			= 0x88,	/**< 800x600 */
	RES_1024x768		= 0x89,	/**< 1024x768 */
	RES_1280x1024		= 0x8A,	/**< 1280x1024 */
	RES_1600x1200		= 0x8B,	/**< 1600x1200 */
	RES_1280x720		= 0x8C,	/**< 1280x720 */
	RES_1920x1080		= 0x8D,	/**< 1600x1200 */
	RES_640x352			= 0x8E,
	RES_640x360			= 0x8F,	/* T */

	RES_640x360I		= 0x90,	/* U */		//for future	//PAL bit�� �����.
	RES_1280x720I		= 0x92,	/* V */		//for future	//PAL bit�� �����.
	RES_1920x1080I		= 0x93,	/* W */		//for future	//PAL bit�� �����.

	RES_640x400			= 0xA0,            // X
	RES_800x450			= 0xA1,            // Y
	RES_1440x900		= 0xA2,            // Z

	RES_320x180			= 0xA3,            // c
	
	// 2015-07-08 ���� 1:26:12 choissi
	// http://222.112.8.34:8080/browse/SWIPXVETHR-441
	
	RES_2304x1296		= 0xA4,  	// d (3M) 16:9
	RES_2048x1536 		= 0xA5,  	// e (3M) 4:3	QXGA 
	RES_2560x1440		= 0xA6,  	// f (3.6M) 16:9 WQHD

	RES_2688x1520 		= 0xA7,  	// g (4M) 16:9
	RES_2560x1600 		= 0xA8,  	// h (4.1M) 16:10 WQXGA
	
	RES_2560X1920 		= 0xA9,  	// i (5M) 4:3 5M IPCAM ActiveX ���� �ػ�
	RES_2592x1920 		= 0xAA,  	// j (5M) 4:3 ���� �ػ� / �ڻ� 5M ���� / ���� ���� 5M�� ������ �� �ػ��� ���ɼ��� Ŀ�� �߰�
	RES_2592x1944  		= 0xAB,  	// k (5M) 4:3
	RES_2992x1680 		= 0xAC,  	// l (5M) 16:9 (bosh)

	// �Ʒ��� CP8.0���� �������� ���ϳ� ���� �߰��� ����Ǿ� �̸� ������
	RES_2880x1800 		= 0xAD,  	// m (5.2M) 16:10 
	RES_3200x1800		= 0xAE,  	// n (5.7M) 16:9 WQXGA+			

	RES_2880x2160		= 0xAF,  	// o (6M) 4:3
	RES_3072x2048 		= 0xE0,  	// p (6M) 3:2  (hikvision)

	RES_3200x2400 		= 0xE1,  	// q (7.7M) 4:3 QUXGA	 
	RES_3840x2160		= 0xE2,  	// r (8M) 16:9		

        // �ڻ� 4M ���̽Ǹ��� ī�޶� 
	RES_2592x1520		= 0xE3,  	// s (3.9M) 
	RES_1920x1440 		= 0xE4,  // t (2.8M) Axis Fisheye camera"
	RES_1920x1536         = 0xE5,  // u (2.9M) hikvision 2.9M	

	RES_1344x1520		= 0xE6,  	// v (1M)   // 4M Half	
	RES_1296x1944		= 0xE7,  	// w (1.2M) // 5M Half
	RES_1280x1440		= 0xE8,  	// x	    // 4M QHD Half
	RES_1024x1536		= 0xE9,  	// y	    // 3M Half	

	//i3
	RES_1280x960		= 0xEA,  // z

	// for FISHEYE Camera
	RES_3000x3000 = 0xF1, // '1'
	RES_2048x2048 = 0xF2, // '2'
	RES_1280x1280 = 0xF3, // '3'
	RES_640x640 = 0xF4, // '4'
	RES_320x320 = 0xF5, // '5'
	
	RES_2560x1944				= 0xF6,	// '6'
	RES_2560x1520				= 0xF7,	// '7'
//  7G
       RES_1280x1520                = 0xF8,	// '0'
       RES_1280x1944                = 0xF9,	// '8'
       RES_1280x2160                = 0xFa,	// '9'	
       RES_1920x2160                = 0xFb,	// '9'	

	RES_960H_NTSC_CIF	= 0x41,		/*960x240 */
	RES_960H_NTSC_2CIF	= 0x42,
	RES_960H_NTSC_4CIF	= 0x44,
	RES_960H_NTSC_4CIFP	= 0xC4,	                    
	RES_960H_PAL_CIF	= 0x51,
	RES_960H_PAL_2CIF	= 0x52,
	RES_960H_PAL_4CIF	= 0x54,
	RES_960H_PAL_4CIFP	= 0xD4,
	/* 
		whenever you add the resolution, 
		check thread_arch_mananger.c(_res_string, isAnalogCam), thread_arch_multi_manager.c, ifs_record.c
		& Backup Player(ItxMediaType.h), ItxCodec.cpp
	*/

	// hallway res
	RES_360x640		= 0xB0,
	RES_480x640		= 0xB1,
	RES_480x704		= 0xB2,
	RES_576x704		= 0xB3,
	RES_720x1280		= 0xB4,
	RES_768x1024		= 0xB5,
	RES_1024x1280	= 0xB6,
	RES_1080x1920	= 0xB7,
	RES_1536x2048	= 0xB8,
	RES_1296x2304	= 0xB9,
	RES_1520x2592	= 0xBE,
	RES_1944x2592	= 0xBF,
	RES_2160x3840	= 0xC0,
	
} icodec_resolution_e;

/**
 * @brief  Frame types
 */
typedef enum _icodec_frame_type_e {
	FRAME_TYPE_P		= 0,	/**< P frame */
	FRAME_TYPE_I		= 1,	/**< I frame */
	FRAME_TYPE_NULL		= 2,	/**< Null frame */
	FRAME_TYPE_START	= 3,	/**< Start frame */
	FRAME_TYPE_END		= 4,	/**< End frame (end of clip) */
	FRAME_TYPE_RI		= 5,	/**< Reverse I frame */
	FRAME_TYPE_AUDIO	= 10,	/**< Audio frame */
	FRAME_TYPE_AUDIO_MUTE = 11,	/**< Mute Frame for Multi archiving */

// choissi 2008-08-28 ���� 8:36:54
	FRAME_TYPE_ENDDATA	= 8,	/* End of data frame(no more data) */
	FRAME_TYPE_STARTDATA	= 9,	/* Start of data frame(first data of the entire) */
	FRAME_TYPE_PRIVACYDATA	= 13,	/* section deleting at S1 project */
	FRAME_TYPE_OVERLAP   = 14,    /* overlapped data */
	
	FRAME_TYPE_MAX		=15	
} icodec_frame_type_e;

/**
 * @brief  Codec types
 */
typedef enum _icodec_codec_type_e {
	CODEC_TYPE_ICODEC	= 0,	/**< ICODEC (traditional) */
	CODEC_TYPE_H264		= 1,	/**< H.264 */
	CODEC_TYPE_H264K	= 2,	/**< H.264 key frame mode */
	CODEC_TYPE_JPEG		= 3,	/**< Jpeg */
	CODEC_TYPE_MPEG4K	= 4,		/**< Mpeg4 */
	CODEC_TYPE_MPEG4	= 5,	/* Mpeg4 P-ref IPCAM */

	// 2009-11-07 ���� 1:37:19 choissi
	CODEC_TYPE_H264MP	= 6,	/* H.264 Main Profile, P-ref */
	CODEC_TYPE_H264MPK	= 7,	/* H.264 Main Profile, I-ref */

	// 2016-03-11 ���� 11:42:07 choissi
	CODEC_TYPE_H265K     = 9,    /* H.265 I-ref */
	CODEC_TYPE_H265      = 10,   /* H.265 P-ref */
	CODEC_TYPE_H265R     = 11,   /* H.265 P-ref for cam reserved ( fixme!! )*/
	CODEC_TYPE_MAX       = 12,

	CODEC_TYPE_URAW		= 0,	/* If frametype == AUDIO, uraw */
	CODEC_TYPE_ARAW		= 1,	/* If frametype == AUDIO, araw */
	CODEC_TYPE_G723		= 2		/* If frametype == AUDIO, g723 */
} icodec_codec_type_e;

/**
 * @brief  Record reasons
 */
typedef enum _record_reason_type_e {
	REC_RT_NOTHING		= 0,	/**< None */
	REC_RT_TIMER		= 1,	/**< By timer (schedule) */
	REC_RT_ALARM		= 2,	/**< By alarm */
	REC_RT_MOTION		= 3,	/**< By motion */
	REC_RT_USER			= 4,	/**< By user event */
	REC_RT_MANUAL		= 5,	/**< By manual (panic) */
	REC_RT_PRE			= 6,		/**< Pre recorded */
	REC_RT_REASON_MAX	= 7
} record_reason_type_e;

/**
 * @brief  I-codec frame header structure
 */
struct icodec_header_t {
	u8 ucChan;					/**< Channel number */
	u8 ucCodec;					/**< Codec type, icodec_codec_type_e() */
	u8 ucFlags;					/**< Flags */
	u8 ucVersion;				/**< Header version */
	u32 uFrameSize;				/**< Frame size exclude header size */
	u8 ucFrameType;				/**< Frame type, icodec_frame_type_e() */
	u8 ucTimeStampL;			/**< 5 msec sub tick for uTimeStamp */
	u8 ucResolution;			/**< Resolution, icodec_resolution_e() */
	u8 ucFrameRate;				/**< Frame rate */					/* 1fps=32, 2=16, 3=8, 7=4, 15=2, 30=1 */
	u32 uTimeStamp;				/**< Second tick since 1970 GMT */
	u64 ulTimeStamp2;			/**< Nanosecond tick since 1970 GMT */
	u32 reserved;			/**< Nanosecond tick since 1970 GMT */
} __attribute((packed));
#endif  /*_NMF_H_*/

/**
 * @brief  RI data structure, may be the same as RI data definision
 *  in the IFS16N specification
 */
struct ri_elem_t {
	u32 uStartTime;				/**< Start time in seconds, GMT */
	u32 uEndTime;				/**< End time in seconds, GMT */
	u8 ucStartTimeL;			/**< 5 msec sub tick for start time */
	u8 ucEndTimeL;				/**< 5 msec sub tick for end time */
	u8 ucChannelNumber;			/**< Channel number of this clip */
	u8 ucFrameRate;				/**< Frame rate of this clip */
	u8 ucResolution;			/**< Image resolution of this clip */
	u8 ucQuality;				/**< Image quality of this clip */
	u8 ucRecordRT;				/**< Record reason and type of this clip */
	u8 ucLinktoNext;			/**< Set to 1 if next RI is linked to this RI */
	u32 uClipSize;				/**< Size of this clip in bytes */
	u32 uClipFrames;			/**< Total frames in this clip */
	u32 uStartLBId;				/**< Starting Logical Block Id of this clip */
	u32 uEndLBId;				/**< Ending Logical Block Id of this clip */
} __attribute((packed));

/**
 * @brief  Log data structure
 */
struct log_data_t {
	u64 ulTimeStamp;			/**< Timestamp of this log in seconds, GMT */
	u8 ucType;					/**< Log/event type */
	u8 ucParam1;				/**< Log/event specific first parameter */
	u8 ucParam2;				/**< Log/event specific second parameter */
	u8 ucReserved[5];			/**< Reserved, must set to 0 */
	u64 ulLogID;				/**< Log ID */
	s8 sText[256];				/**< Additional text for this log */
} __attribute((packed));

/**
 * @brief  Disk information data structure
 */
struct disk_info_t {
	u8 ucTotalDisks;			/**< Total number of disks in the system */
	u8 ucFormattedDisks;		/**< Formatted disks in the system */
	u8 ucRemovedDisks;			/**< Removed disks (previously existed) */
	u8 ucAddedDisks;			/**< Added disks (Newly attached) */
	u8 ucGroupDisks[2];			/**< Disks in each group */
	u8 ucReserved[2];			/**< Reserved, must set to 0 */
	u8 ucDiskState[2][16];		/**< State for each disk */
	s8 sModelNum[2][16][32];	/**< Model number for each disk */
	u64 uDiskSize[2][16];		/**< Size for each disk, in Kbytes */
	u8 sSerialNo[2][16][22];	/**< Serial number for each disk. */
	u8 ucPortNo[2][16];			/**< Physical port number */
} __attribute((packed));

/* For ucDiskState field */
#define _EXIST_					0x01	/**< Existence flag */
#define _ADDED_					0x02	/**< Added flag */
#define _REMOVED_				0x04	/**< Removed flag */
#define _FORMATTED_				0x08	/**< Formatted flag */
#define _CONFLICTED_			0x10	/**< Conflict flag */
#define _SYSTEM_CONFLICTED_	0x20	/**< System disk conflict flag */
#define _MIRROR_				0x40
#define _SYSTEM_DISK_REMOVED_   0x80

struct disk_io_err_t {
	u32 err_cnt[32];
} __attribute((packed));

/**
 * @brief  For preserved list
 */
struct prlist_t {
#define	SST_PRID_MAX			223		/**< Max. preserved data ID */
	u8 ucPreservedID;			/**< Preserved data ID, valid from 1 to 223 */
	u8 ucReserved[3];			/**< Reserved, may be set to 0 */
	u32 uTimeBeg;				/**< Start time of this data, in seconds, GMT */
	u32 uTimeEnd;				/**< End time of this data, in seconds, GMT */
	u32 uSize;					/**< Allocated size for this data, in Mbytes */
} __attribute((packed));

/**
 * @brief  SST progress data structure
 */
struct sst_progress_t {
	u8 ucType;					/**< Progress type */
	u8 ucPdid;
	u8 ucReserved[2];			/**< Reserved, may be set to 0 */
	u32 uCurrent;				/**< Current value */
	u32 uTotal;					/**< Total value */
	u32 uTimeElapsed;			/**< Elapsed time in seconds */
	u32 uTimeRemain;			/**< Estimation of remaining time in seconds */
	u32 uPrivate[3];			/**< Progress type specific */
} __attribute((packed));

/**
 * @brief  SST status structure, for debug
 */
struct sst_sstat_t {
	u32 uVersion;				/**< SST version */
	u32 uMaxStreams;			/**< Max. available streams */
	u32 uOpened;				/**< Opened streams */
	u32 uOpenRecStreams;		/**< Opened recording streams */
	u32 uOpenPlayStreams;		/**< Opened playback streams */
	u32 uOpenRIStreams;			/**< Opened RI streams */
	u32 uOpenLogStreams;		/**< Opened log streams */
	u32 uOpenArchStreams;		/**< Opened archiving streams */
	u32 uFrameAllocCount;		/**< Allocated frame count by the SST */
	u32 uFrameFreeCount;		/**< Freed frame count by the SST */
	u32 uOwnedFrameCount;		/**< Count of the frames held by the SST */
	u32 uOwnedFrameSize;		/**< Size of the frames held by the SST */
} __attribute((packed));

/**
 * @brief  File system status structure, for debug
 */
struct sst_fstat_t {
	/* About file system status */
	u32 uVersion;				/**< File system driver version */
	u32 uFsVersion;				/**< Current file system version */
	u8 ucMaxChannels;			/**< Maximum recordable channels */
	u8 ucStarted;				/**< File system started flag */
	u8 ucSysDisk;				/**< Physical disk id of the system disk */
	u8 ucNumDisks;				/**< Number of disks */
	u8 ucRecChans;				/**< Recording channel count */
	u8 ucWriteMode;				/**< Disk writing mode */
	u8 ucDiskFull;				/**< Disk full status, 1 if full */
	u8 ucDeleteMode;			/**< Data delete mode for record time limit */
	u32 uRecTimeLimit;			/**< Record time limit value, 0 if disabled */
	u32 uRecMBId;				/**< Currently recording Macro Block Id */
	u32 uRecLBId;				/**< Currently recording Block Id */
	u32 uWOSMBId;				/**< Write once started Macro Block Id */
	u32 uFreeMBs;				/**< Free Macro Blocks */
	u32 uTotalMBs;				/**< Total Macro Blocks */
	u32 uLockedMBs;				/**< Locked Macro Blocks */

	/* About disk io */
	u32 uDiskReadRate;			/**< Disk reading rate, in bytes / second */
	u32 uDiskWriteRate;			/**< Disk writing rate, in bytes / second */
	u32 uDiskReads;				/**< Disk reading count, in blocks */
	u32 uDiskWrites;			/**< Disk writing count, in blocks */
	u32 uDiskAccessUsage;		/**< Disk access usage, in mseconds / second */
	u32 uDiskAvgSeekTime;		/**< Average disk seek time, in mseconds */
} __attribute((packed));

struct _timeusage {
	u32	uStartTime;
	u32	uEndTime;
	u32 uMBCount;
} __attribute((packed));

struct timeusage {
	u8		cnt;
	struct _timeusage entry[128];
} __attribute((packed));
/**
 * @brief  Archiving data type
 */
typedef enum _arch_type_e {
	ARCH_TYPE_SNAP	= 0,		/**< Snapshot archiving */
	ARCH_TYPE_AVI	= 1,		/**< AVI movie archiving */
	ARCH_TYPE_RAW	= 2			/**< RAW movie archiving */
} arch_type_e;

typedef struct _arch_query_avi_param_t_ {
	u8  uchide;
	u64	uTimeBeg;
	u64	uTimeEnd;
	u8	ucTimeBegL;				/* 5msec sub tick */
	u8	ucTimeEndL;
	u8	reserved;
	u8	ucExtraMask;			/* Extra mask. */
	u64	ulChannelMask;			/* Bitwise Video/Audio data channel mask. */
	char	sTag[32];			/* Include Null */
	char	sUser[32];
	char	sMemo[256];
	u32 size_limitMB;			/* MB unit */
	u32 fix_time_pos;		/* recalculate start time or end time for size_limit, 1:fix start, 2:fix end, 0:none*/
	u32 whole_check;		/* to find size of whole channel */
} __attribute((packed)) arch_query_avi_param_t;

typedef struct _arch_snap_info_t {
	u16	usArchId;			/* Archive entry id. */
	u8	ucChannel;			/* Channel number of the image. */
	u8	ucReserved;
	u32	uExtractCount;		/* Extracted count. */
	u64	ulTimeArch;			/* Archived time. */
	u64	ulTimeImage;		/* Image time. */
	u32	uTotalSize;			/* Image size in bytes. */
	void	*pImage;		/* Pointer for image buffer. */
	s8	sTag[32];
	s8	sUser[32];
	s8	sMemo[256];
} __attribute((packed)) arch_snap_info_t;

typedef struct _arch_avi_info_t {
	u16	usArchId;			/* Archive entry id. */
	u8	ucReserved[2];
	u32	uExtractCount;		/* Extracted count. */
	u64	ulTimeArch;			/* Archived time. */
	u64	ulTimeBeg;			/* AVI start time. */
	u64	ulTimeEnd;			/* AVI end time. */
	u64	ulChannelMask;		/* Bitwise Video/Audio data channel mask. */
	u8	ucExtraMask;		/* Extra mask. ARCH_EMASK_XXX. */
	u8	ucReserved2[3];
	u32	uTotalSize;			/* Total size in Kbytes. */
	u32	uChSize[64];		/* Sizes of each channel in Kbytes. */
	s8	sTag[32];
	s8	sUser[32];
	s8	sMemo[256];
} __attribute((packed)) arch_avi_info_t;

typedef struct _arch_raw_info_t {
	u16	usArchId;			/* Archive entry id. */
	u8	ucReserved[2];
	u32	uExtractCount;		/* Extracted count. */
	u64	ulTimeArch;			/* Archived time. */
	u64	ulTimeBeg;			/* Start time. */
	u64	ulTimeEnd;			/* End time. */
	u8	ucExtraMask;		/* Extra mask. ARCH_EMASK_XXX. */
	u8	ucReserved2[7];
	u32	uTotalSize;			/* Total size in Kbytes. */
	s8	sTag[32];
	s8	sUser[32];
	s8	sMemo[256];
} __attribute((packed)) arch_raw_info_t;

/*-----------------start define typedefs for getting avi file-----------------*/
typedef struct _ArchBurnParam_t
{
	u8 	ucIsErase;
	u8	ucArchType;
	u8	ucDevId;			/* Archiving device id. */
	u16	usArchId;			/* Set to 0 for current archiving info. */
} ArchBurnParam_t;

typedef struct _ArchFileInfo_t
{
	u16 usArchId;
	u16 usFileId;
	u8 ucChannel;
	//u8 ucReserved[3];
	u8 ucReserved[2];
	u8 ftp_err;
	u64 uTimeBeg;
	u64 uTimeEnd;
	//u8 ucTimeBegL;
	//u8 ucTimeEndL;
	u8 ucVideoActive;
	u8 ucAudioActive;
	u32 uFrames;
	u32 uClips;
	u32 uIndex_cnt;
	u32 uSize;
	time_t mtime;
	char sFileName[64+128];
	u8 ucFreeData;
	u8 ucReservedd[3];
	void *pData;
	void *ExtraData;
	u32 cur_pos;				//for multi arch
	u32 pre_time_div;			//for multi arch
	u32 *ucReserved2;
	u64 start_time;
	u64 end_time;
	u64 multi_channel;
	struct _ArchFileInfo_t *next;
} ArchFileInfo_t;

typedef struct _ArchFileListHeader_t
{
	u16 usArchId;
	u16 usResultCount;
	u64 tot_size;
	ArchFileInfo_t *pFInfo_List;
} __attribute((packed)) ArchFileListHeader_t;
/*----------------------end typedefs for getting avi file---------------------*/

/**
 * @brief   Time infomation for privacy function.
 */
struct privacy_time_t {
	u32 uStartTime;
	u32 uEndTime;
} __attribute((packed));

/*******************************************************************************
 * globals                                                                     *
 ******************************************************************************/

extern const char *sst_evt_string[];
extern const char *sst_err_string[];

/*******************************************************************************
 * locals                                                                      *
 ******************************************************************************/

/*******************************************************************************
 * function prototypes                                                         *
 ******************************************************************************/

/*
 * API prototypes
 */
#ifndef	__KERNEL__
/* Initialization */
int sst_init(u32 max_channels, u32 max_streams,
		sst_malloc_fxn_t fxn_malloc,
		sst_mfree_fxn_t fxn_mfree,
		sst_mvtop_fxn_t fxn_mvtop,
		sst_mptov_fxn_t fxn_mptov,
		sst_event_fxn_t fxn_event, void *ctx_event,
		unsigned long mem_start, u32 mem_size);
int sst_exit(void);

/* Record */
int sst_record_open(u8 ch, u8 pre_max, u8 reason, u8 codec,
		u8 resolution, u8 rate, u8 quality);
int sst_record_open_size(u8 ch, u8 pre_max, u8 reason, u8 codec,
		u8 resolution, u8 rate, u8 quality, u32 sizeKB);
int sst_record_close(int r_sid, u8 pre_int);
int sst_record_flush(int r_sid);
int sst_record_put_frame(int r_sid, struct icodec_header_t *frame);
int sst_record_put_frame_ex(int r_sid, struct icodec_header_t **frame, u32 cnt);
int sst_check_disk_full(u8 *status);

/* Playback */
int sst_play_open(u8 pr_id, u8 ch, u8 rate, u8 dir, u8 rctrl,
		u8 hide, u64 t_beg, u64 t_end, u64 t_search, u8 type);
int sst_play_open_ex(u8 pr_id, u8 ch, u8 rate, u8 dir, u8 rctrl,
		u8 hide, u64 t_beg, u64 t_end, u64 t_search, u8 type , u8 i_only, u8 one_frame);
#define NORMAL_PB 			0x0
#define PRESERVE_PB			0x1
int sst_set_pb_mode(u32 mode, u32 param1);
int sst_play_open_for_preserve(u8 pr_id, u8 ch, u8 rate, u8 dir, u8 rctrl,
		u8 hide, u64 t_beg, u64 t_end, u64 t_search, u8 type, u32 sess_id);
int sst_play_close(int p_sid);
int sst_play_get_fcount(int p_sid);
int sst_play_wait_frame(int *p_sid, u32 len, u32 count, u32 timeout);
int sst_play_check_frame(int p_sid, struct icodec_header_t *frame_header);
int sst_play_get_frame(int p_sid,
		struct icodec_header_t **frame, u32 timeout);
int sst_play_check_starttime(int p_sid, u64 *s_time);
int sst_play_check_overlap(int p_sid, u8 *status);
int sst_play_set_ratectrltbl(void *table, u32 len);
int sst_play_get_image(u8 pr_id, u8 ch, u8 hide, u64 t_search,
		u8 t_limit, struct icodec_header_t **frame);

/* ARCHIVING PLAYER */
typedef struct _avi_dev_info_t {
	u8	ucDevId;
	u8	ucDevType;			/* SCSI peripheral device type. 00h to 1Fh */
	u8	ucMediaChecked;
	u8	ucReserved[3];
	u16 ucHostNum;
	u64	ulMediaSize;		/* Valid only when MediaChecked is set. */
	u64	ulMediaAvail;		/* Available media space */
	s8	sVendor[9];
	s8	sProduct[17];
	s8	sRev[5];
	s8 	sDev[6];
	u8	ucReserved2[2];
} __attribute__((packed)) avi_dev_info_t;

/* Callback function type */
typedef void (*avi_cb_fxn_t)(int result, void *context);


/* AVI arch Player */
int sst_avi_start(void);
int sst_avi_dev_set_notify(avi_cb_fxn_t fxn_cb, void *ctx_cb);
int sst_avi_dev_get_list(avi_dev_info_t *dev_table, avi_cb_fxn_t fxn_cb, void *ctx_cb);
int sst_avi_dev_get_size(avi_dev_info_t *dev_table, avi_cb_fxn_t fxn_cb, void *ctx_cb);
int sst_avi_get_file_num(u32 dev_id);
int sst_avi_get_file_list(u32 dev_id, u8 **file_table);
int sst_avi_set_play_filename(s8* full_name);
int sst_avi_dev_unset_notify(void);
int sst_avi_finish(void);


/* MUL arch Player */
typedef struct _arch_log_info_t
{
	u8 burning_type;			//burning or Erasing &burning
	u8 device[17];			//archiving device name
	u8 reservde[2];
	u32 reserved_at;			//reserved time
	u32 archived_at;			//archived time
	u32 movie_start;			//video start time in this file
	u32 movie_end;			//video end time in this file
	u64 ch_sel;				//selected channel information
	u8 log;					//log select info
	u8 pos_log;				//pos_log select info
	u8 tag[32];				//tag info
	u8 user[32];				//user name info
	u8 memo[256];			//memo info
	u8 dst;					//dst info
	u8 timezone;				//timezone info
	u32 extra_mask;			//extra mask filed info(only use in sst)
	u8 created_cnt;			//created file count
	u8 reserved2[2];
	u32 file_size;				//bytes
}arch_log_info_t;

#define MAX_VIDEO_CHAN 32
typedef struct _info_in_junk_t
{
	u32 v_frames[MAX_VIDEO_CHAN];	//count of video frame
	u32 a_frames[MAX_VIDEO_CHAN];	//count of audio frame
	u32 t_frames[MAX_VIDEO_CHAN];	//count of txt frame
	u32 v_size[MAX_VIDEO_CHAN];		//size of video data(bytes)
	u32 a_size[MAX_VIDEO_CHAN];		//size of audio data(bytes)
	u32 t_size[MAX_VIDEO_CHAN];		//size of txt data(bytes)
	u32 a_header_size[MAX_VIDEO_CHAN];// size of audio header(only in mul file)(bytes)
	u32 start_time_ch[MAX_VIDEO_CHAN];	//start time for channel
	u32 end_time_ch[MAX_VIDEO_CHAN];	//end time for channel
	arch_log_info_t arch_log_info;
}info_in_junk_t;

int sst_mul_enable(u8 type);
int sst_check_thread_start();
int sst_mul_set_ch(u32 ch);
int sst_mul_get_info(const char *fullname, info_in_junk_t *info);
int sst_check_md5(const char *fullname);
int sst_md5_get_progress(void);
int sst_check_file(const char *fullname);
int sst_verify_cancel(void);
#define MUL_EN 1

#define VIDEO_TYPE_NTSC		1
#define VIDEO_TYPE_PAL		2
int sst_set_board_type(u8 type);
//int sst_set_borard_version();
int sst_set_codec_type(u32 video_type, u32 audio_type);


/* RI */
int sst_tl_get(u32 time, u32 resolution, u16 count, u8 maxch,
		u8 split, u8 hide, u64 chmask, u8 **tl_data);
int sst_ri_get_open(u8 ch, u8 dir, u8 hide, u64 t_beg, u64 t_end, u64 t_search);
int sst_ri_get_close(int r_sid);
int sst_ri_get(int r_sid, int rcount, struct ri_elem_t *ri_data);

/* Log */
int sst_cp_nand_log(void);
int sst_log_put(struct log_data_t *log);
int sst_log_get_open(u8 mode, u8 dir, u8 hide, u32 typemask,
		u8 *p1mask, u64 t_beg, u64 t_end, u64 t_search, u64 logid);
int sst_log_get_close(int l_sid);
int sst_log_get(int l_sid, int rcount, struct log_data_t *log_data);
int sst_get_nand_log(struct log_data_t *log);

/* Archiving */
int sst_arch_start(u64 channels, u8 emask);
int sst_arch_stop(void);
int sst_arch_cancel(void);
int sst_arch_set_ECount(u16 usArchId, u8 ucType, u32 uCount);
int sst_arch_query(void* pParam, u8 type, void *res);
int sst_arch_open(u8 pr_id, u8 mode, u8 ch,
		u8 hide, u64 t_beg, u64 t_end, u64 t_search);
int sst_arch_close(int a_sid);
int sst_arch_get_head(int a_sid, struct icodec_header_t *frame, u32 timeout);
int sst_arch_get_frame(int p_sid, struct icodec_header_t **frame, u32 timeout);
int sst_arch_get_list(u8 type, u8 dir,
		u16 start_id, u32 rcount, void *arch_list);
int sst_arch_add_list(void);
int sst_arch_del_list(u8 type, u16 arch_id);
int sst_arch_get_info(u8 type, u16 arch_id, void *info);
int sst_arch_get_data(u8 type, u16 arch_id, void *data, u32 *uSize);
int sst_arch_modify(s8 *tag, s8 *user, s8 *memo);
int sst_arch_get_list_count(u8 type);

/* Tools */
int sst_fs_start(u8 format_flag, u8 nb_flag,
		sst_event_fxn_t fxn_event, void *ctx_event);
int sst_fs_stop(u8 nb_flag,
		sst_event_fxn_t fxn_event, void *ctx_event);
int sst_fs_delete_data(u32 t_delete, u8 nb_flag,
		sst_event_fxn_t fxn_event, void *ctx_event);
int sst_set_privacy_frame(void *f_addr, u32 f_sz);
int sst_set_privacy_section(u32 ch_mask, struct privacy_time_t *time_info, u8 nb_flag,
		sst_event_fxn_t fxn_event, void *ctx_event);
#define ENABLE_PRIVACY_FRAME

/* add 2014-01-07 ���� 8:05:13 choissi */
void *sst_get_privacy_frame();
u32   sst_get_privacy_size();

typedef struct _sst_privacy_info_t {
	u32 start_time;
	u32 end_time;
	u32 ch_mask;
	u8 reserved[4];
} sst_privacy_info_t;

int sst_set_privacy_conf( sst_privacy_info_t *info, u32 count );
int sst_is_privacy_frame_arch( struct icodec_header_t *frame );
int sst_is_privacy_frame_play( struct icodec_header_t *frame );
int sst_fs_preserve_data(u32 t_preserve, u8 nb_flag,
		sst_event_fxn_t fxn_event, void *ctx_event);
int sst_disk_format(u8 disk_id, u8 all, u8 nb_flag,
		sst_event_fxn_t fxn_event, void *ctx_event);
int sst_disk_check_start(u8 group, u8 nb_flag,
		sst_event_fxn_t fxn_event, void *ctx_event);
int sst_disk_check_stop(void);
int sst_override_disk(u32 mirror_id);
/* Miscellaneous */
int sst_disk_get_info(struct disk_info_t *disk_info);
int sst_fs_get_lasttime(u64 *t_last);
int sst_fs_get_wmode(u8 *w_mode);
int sst_fs_set_wmode(u8 w_mode, u8 restart_wo);
int sst_fs_get_rtlimit(u32 *rtlimit, u8 *d_mode);
int sst_fs_set_rtlimit(u32 rtlimit, u8 d_mode, u8 nb_flag,	sst_event_fxn_t fxn_event, void *ctx_event);
int sst_fs_get_diskview(u8 disk_id, u32 rcount, u32 *esize, u8 *view_data);
int sst_fs_get_diskusage(u8 disk_id, u32 *used, u32 *total, u8 mode);
int _sst_fs_get_disk_time(u8 disk_id, u8 *rcount, struct _timeusage *time_data, u8 type);
int sst_fs_get_disk_time(u8 disk_id, struct timeusage *time_data);
int sst_fs_get_prlist(u8 start_id, u8 dir, u8 rcount, struct prlist_t *prlist);
int sst_fs_del_prlist(u8 pr_id);
int sst_get_progress(u8 type, struct sst_progress_t *progress);
int sst_raw_read(u16 pdid, u32 sector, u32 size, void *buffer);
int sst_raw_write(u16 pdid, u32 sector, u32 size, void *buffer);
int sst_get_capacity(u16 pdid);
int sst_get_disk_io_err_cnt(struct disk_io_err_t *disk_io_err);
int sst_get_rec_mbid(u16 *pdid, u32 *mbid);

/* preserve data  */
int sst_ps_get_total_info(void);
struct ps_get_info_entry{
	u32 no;
	u32 sess_id;
	u32 start_timestamp;
	u32 end_timestamp;
	u32 mb_cnt;
	u32 status;
};

int sst_ps_get_info(u32 start_no, u32 count, struct ps_get_info_entry *buffer);

struct log_entry{
	u64 ulTimeStamp;			/**< Timestamp of this log in seconds, GMT */
	u8 ucType;					/**< Log/event type */
	u8 ucParam1;				/**< Log/event specific first parameter */
	u8 ucParam2;				/**< Log/event specific second parameter */
	u8 ucReserved[5];			/**< Reserved, must set to 0 */
	u64 ulLogID;				/**< Log ID */
	s8 sText[256];				/**< Additional text for this log */
};

int sst_ps_open_log_stream(u32 sses_id);
int sst_ps_get_log_stream(u32 count, struct log_entry *buffer );
int sst_ps_close_log_stream(void);
int sst_ps_set_delete_mode(u32 mode);

/* Debug */
int sst_debug_getsstat(struct sst_sstat_t *statbuf);
int sst_debug_getfstat(struct sst_fstat_t *statbuf);
int sst_debug_bread(u32 bid, u32 size, void *buffer);
int sst_debug_bwrite(u32 bid, u32 size, void *buffer);
const char *sst_get_error_string(int errorno);
const char *sst_get_event_string(int eventno);

/* Mblg */
int sst_init_mblg_manager(u32 volume);
int sst_exit_mblg_manager(void);
int sst_mblg_create(u8 ldid, u8 type);
int sst_mblg_delete(u8 ldid, u8 type);
int sst_mblg_update( u32 mbid, u32 startT, u32 endT, u32 *channel);
int sst_mblg_insert(u8 type, u32 mbid);
int sst_mblg_crop(u8 type, u32 *mbid);
int sst_mblg_del_by_time(u8 type, u32 time);
int sst_mblg_search_by_time(u8 type, u32 time, u8 ch, u32 *mbid, u8 direction);
int sst_mblg_search_by_mb(u8 type, u32 mbid, u8 where, u32 *search_mbid);

//---------------------------------------------------------------------
// The following structure defines the structure of a Drive Attribute
//---------------------------------------------------------------------


#define	NUM_SMART_ATTRIBUTES		 30
struct smart_attr_t
{
	u8	ucAttrID;			// Attribute ID number.(0x01 to 0xFF)
	u8	ucStatusFlags[2];		// see bit definitions below
	u8	ucValue;			// Current Attribute value.(0x01 to 0xFE)
	// vendor specific in ATA3...
	u8	ucWorstValue;		// How bad has it ever been?
	u8	ucRawValue[6];		// Un-normalized value
	u8	ucReserved;			// ...
};

//---------------------------------------------------------------------
// The following structure defines the structure of a Warranty Threshold
// Obsoleted in ATA4~!
//---------------------------------------------------------------------
struct smart_attr_thrs_t
{
	u8	ucAttrID;			// Attribute ID number.(0x01 to 0xFF)
	u8	ucThreshold;		// Attribute Threshold.(0x00 to 0xFF, 0xFE is invalid)
	u8	ucReserved[10];		// ...
};

// SMART read data result sector structure
struct smart_attr_sector_t
{
	u16	usRevision;
	struct smart_attr_t	attrValue[NUM_SMART_ATTRIBUTES];
	u8	ucOfflineStatus;
	u8	ucSelftestStatus;
	u16	usOfflineTimeout;
	u8	ucVendor1;
	u8	ucOfflineCapability;
	u16	usSMARTCapability;
	u8	ucErrorLoggingCapability;
	u8	ucVendor2;
	u8	ucShortSelftestPollTime;
	u8	ucExtendedSelftestPollTime;
	u8	ucReserved[12];
	u8	ucVendor3[125];
	u8	ucChecksum;
};

// SMART read thresholds result sector structure
struct smart_thrs_sector_t
{
	u16	usRevision;
	struct smart_attr_thrs_t	thrsValue[NUM_SMART_ATTRIBUTES];
	u8	ucReserved[18];
	u8	ucVendor[131];
	u8	ucChecksum;
};

struct recording_se_time_t{
	u32	 	target_time;
	u32		time_for_ch[SST_MAX_CH];
};


int sst_get_se_time ( struct recording_se_time_t* time_info, u8 hide, u8 mode );

/*S.M.A.R.T*/
s8* sst_get_smart_data(u32 drive, struct smart_attr_sector_t **smartval,struct smart_thrs_sector_t **smartthres );
int sst_init_powerontime ( u16 pdid  );
int sst_get_powerontime ( u16 pdid , u32* PowerOnTime );
int sst_test_cmd(void);



/*ESTG*/

#define Serial_Drv	"/dev/ttyS0"
#define HDD_Drv		"/dev/ifsdrv"
#define disk_max		8
#define raid_max		4

/*raid mode */
#define MIRROR 	3
#define BIG		0
#define JBOD		1

/* disk status */
#define ONLINE			0
#define REBUILD			1
#define VERIFY			2
#define UNPLUGGED		3

/* Error codes */
typedef enum estg_error_e {

	ESTG_ERR_NONE		= 0,
	ESTG_ERR_DID		= 1,
	ESTG_ERR_MBOX 	= 2,
	ESTG_ERR_SERIAL 	= 3, 
	ESTG_ERR_SETMODE	= 4,
	ESTG_ERR_REINIT	= 5,
	ESTG_ERR_CABLE	= 6,
	ESTG_ERR_START	= 7,
	ESTG_ERR_STOP		= 8,
	ESTG_ERR_BUZZER	= 9

}estg_error_t;

typedef struct estg_disk_s {

	s8	model[40];
	s8	serial[20];
	u64	capacity;
	
} __attribute((packed)) estg_disk_t;

typedef struct estg_raid_s {

	u8	mode;
	u8	pin_conf;	
	u8	set_result;

} __attribute((packed)) estg_raid_t;	

typedef struct estg_progress_s {

	u64	complete_sector; 
	u64 	remain_sector;
	u32	remain_time;
	u8 	percent;

}__attribute((packed)) estg_progress_t;	

typedef struct estg_disk_info_s {

	estg_disk_t 	disk[disk_max];
	
}estg_disk_info_t;

typedef struct estg_disk_status_s {

	u8	status[disk_max];

}estg_disk_status_t;

typedef struct estg_raid_mode_s {

	estg_raid_t	raid[raid_max];

}estg_raid_mode_t;

typedef struct estg_progress_state_s {

	estg_progress_t	progress[raid_max];

}estg_progress_state_t;

typedef struct estg_cable_s {

	u8 type;

}estg_cable_t;

/* Callback function type */
typedef void (*estg_cb_fxn_t)(int result, void *context);

int estg_start(void);
int estg_stop(estg_cb_fxn_t fxn_cb, void *ctx_cb);

int estg_get_info(int did, estg_disk_info_t *disk_info, estg_cb_fxn_t fxn_cb, void *ctx_cb);
int estg_get_mode(int did, estg_raid_mode_t *raid_mode, estg_cb_fxn_t fxn_cb, void *ctx_cb);
int estg_set_mode(int did, estg_raid_mode_t *raid_mode, estg_cb_fxn_t fxn_cb, void *ctx_cb);
int estg_get_status(int did, estg_disk_status_t *disk_status, estg_cb_fxn_t fxn_cb, void *ctx_cb);
int estg_get_progress(int did, estg_progress_state_t *progress_state, estg_cb_fxn_t fxn_cb, void *ctx_cb);
int estg_reinit(int did, estg_cb_fxn_t fxn_cb, void *ctx_cb);
int estg_set_cable(int did, estg_cable_t *type, estg_cb_fxn_t fxn_cb, void *ctx_cb);
int estg_get_cable(int did, estg_cable_t *type, estg_cb_fxn_t fxn_cb, void *ctx_cb);
int estg_set_buzzer(int did, int time, estg_cb_fxn_t fxn_cb, void * ctx_cb);
int e232_ESTG_init(int fd);
int open_e232(void);


struct mdstat_ent {

	char		*dev;		/*dev name*/
	int		devnum; 	/*dev minor num*/
	int		active; 		/* 1 if active */
	char		*level; 		/*raid1 if mirroring */
	char		*pattern; 	/* U for up, _ for down */
	int		percent; 	/* -1 if no resync */
	int		resync; 		/* 1 if resync */
	int		finish;		/* -1 if no resync */

	char *source_dev;
	char *partner_dev;
	
	struct mdstat_ent *next;
};

#if SST_USE_MIRRORING
int sst_free_raid_state(struct mdstat_ent* entry);
int sst_get_raid_state(struct mdstat_ent** entry);
int sst_raid_start ( void );
int sst_raid_stop(void);
int sst_unuse_mirror(u16 mirror_id);
int sst_make_mirror(u16 mirror_id);

int sst_make_before_mirror(u16 mirror_id);
#endif

/***************************************************************************************
  *                  RAID 
 ***************************************************************************************/
 
enum RAID_EVENTTYPE
{
	RAID_CONTROLLER_CHANGED_PLUGIN = 1,
	RAID_CONTROLLER_CHANGED_UNPLUGGED,
	RAID_RAIDSTATE_NORMAL_PLUGIN,
	RAID_RAIDSTATE_NORMAL_FROM_REBUILDING, 
	RAID_RAIDSTATE_BROKEN_PLUGIN,
	RAID_RAIDSTATE_BROKEN_UNPLUGGED,
	RAID_RAIDSTATE_BROKEN_FROM_REBUILDING,  
	RAID_RAIDSTATE_DEGRADE_PLUGIN,
	RAID_RAID_RAIDSTATE_DEGRADE_UNPLUGGED,
	RAID_RAIDSTATE_DEGRADE_FROM_REBUILDING, 
	RAID_RAID_RAIDSTATE_REBUILDING_PLUGIN,
	RAID_RAIDSTATE_REBUILDING_UNPLUGGED,
	RAID_RAIDSTATE_REBUILDING_INPROGRESS, 
	RAID_RAIDSTATE_BACKUP_PLUGIN,
	RAID_RAIDSTATE_CHANGED_REBUILD_PRIORITY,
	RAID_RAIDSTATE_CHANGED_STANDBY_TIMER,
	RAID_RAIDSTATE_CHANGED_PASSWORD,
	RAID_DISKSTATE_PLUGIN,
	RAID_DISKSTATE_UNPLUGGED,
	RAID_DISKSTATE_ERROR,
	RAID_DISKSTATE_RAIDOWNERCHANGE, 
	RAID_DISKSTATE_NONRAIDTORAID,
	RAID_DISKSTATE_RAIDTONONRAID,
	RAID_DISKSTATE_NONRAIDTOSPARE,
	RAID_DISKSTATE_SPARETONONRAID,
	RAID_STATE_CONTROLLERCHANGED,
	RAID_STATE_RAIDCONFIGURE,
	RAID_MAX_EVENTTYPE
};
#if 0
#include "JMB39x_raidapi.h"
#else
#include <stdint.h>
//#include "JMB39x_raidapi.h"
//typedef unsigned char	u8;
//typedef char			bool;
#pragma pack(1)

#define MODELNAME_LENGTH								41
#define SERIALNUMBER_LENGTH								21
#define DISK_FIRMWAREVERSION_LENGTH						9

/* Maximum JMB32X controller support in one machine */
#define MAX_CONTROLLER_SUPPORT				4
/* Maximum disks support in one RAID */
#define MAX_DISK_IN_RAID					5
/* Maximum disks support per controller */
#define MAX_DISK_IN_CONTROLLER				5
/* Maximum raids support per controller */
#define MAX_RAID_IN_CONTROLLER				5


 #if 1
 /************************************************************************
 * RAID member.
 ************************************************************************/
typedef struct _RAID_MEMBER
{
	u8		Ready;											/* 1 = Member disk is ready			*/
	u8		Lba48BitSupport;								/* 1 = LBA 48 bit support			*/
	u8		SATAPage;										/* Use page 0 or 1 on this RAID		*/
	u8		SATAPort;										/* SATA port number					*/
	u32		SATABase;										/* Page start address (1 unit=32MB)	*/
	u32		SATASize;										/* Page size (1 unit = 32MB)		*/
} RAID_MEMBER;

/************************************************************************
 * RAID port.
 ************************************************************************/
 typedef struct _RAID_PORT
{
	u8			ModelName[MODELNAME_LENGTH];					/* Model name of RAID				*/
	u8			SerialNumber[SERIALNUMBER_LENGTH];				/* Serial number of RAID			*/
	u8			EZBackupSupport;								/* 1 = EZBackup support				*/
	u8			PMP;											/* Port Multiplier					*/
	u32			Capacity;										/* RAID capacity (1 unit = 32MB)	*/
	u16			CapacityOffset;									/* RAID capacity low word			*/
	u8			PortState;										/* 1 = RAID port is active			*/
	u8			RaidEnable;										/* 1 = RAID is enabled				*/
	u8			RaidStatus;										/* RAID status (normal, degrade...)	*/
	u8			RaidLevel;										/* RAID level						*/
	u8			Password[8];									/* RAID password					*/
	u8			MarkType;										/* Rebuild/Compare/Verify/Expansion	*/
	u8			MarkMember;										/* Active member					*/
	u32			MarkLevel;										/* Active level						*/
	u16			MarkLevelOffset;								/* rebuiled size[15:0]  			*/
	u8			RebuildPriority;								/* Rebuild priority					*/
	u16			StandbyTimer;									/* Standby timer					*/
	u8			RaidMemberCount;								/* Total members in the RAID		*/
	RAID_MEMBER		RaidMember[MAX_DISK_IN_RAID];					/* Member info						*/
	unsigned char	AESState;										/* This RAID using AES or not		*/
	unsigned char	AESActive;										/* This RAID AES (key) active or not*/
} RAID_PORT;

/************************************************************************
 * SATA port.
 ************************************************************************/
typedef struct _SATA_PORT
{
	u8			ModelName[MODELNAME_LENGTH];					/* Model name of disk				*/
	u8			SerialNumber[SERIALNUMBER_LENGTH];				/* Serial number of disk			*/
	u8			FirmwareVersion[DISK_FIRMWAREVERSION_LENGTH];	/* Firmware verion of disk			*/
	u8			EZBackupSupport;								/* 1=This disk support EZBackup		*/
	u8			PMP;											/* Port Multiplier port				*/
	u32			Capacity;										/* Disk capacity (1 unit = 32MB)	*/
	u16			CapacityOffset;									/* Disk low word					*/
	u8			PortType;										/* Port type (Null, Disk, DVD, RAID)*/
	u8			PortSpeed;										/* Port speed (Null, 1.5G or 3G)	*/
	u8			Page0State;										/* Page 0 step						*/
	u8			Page0RaidIndex;									/* RAID index of page 0				*/
	u8			Page0MemberIndex;								/* Member index of page 0			*/
	u8			Page1State;										/* Page 1 step						*/
	u8			Page1RaidIndex;									/* RAID index of page 1				*/
	u8			Page1MemberIndex;								/* Member index of page 1			*/
	u8			Page0RaidName[MODELNAME_LENGTH];				/* Page 0 RAID name					*/
	u8			Page0RaidSerialNumber[SERIALNUMBER_LENGTH];		/* Page 0 RAID serial number		*/
	u8			Page1RaidName[MODELNAME_LENGTH];				/* Page 1 RAID name					*/
	u8			Page1RaidSerialNumber[SERIALNUMBER_LENGTH];		/* Page 1 RAID serial number		*/
	u32			Page0RaidSegBase;								/* Page 0 RAID segment base			*/
	u32			Page0RaidSize;									/* Page 0 RAID size					*/
	u32			Page1RaidSegBase;								/* Page 1 RAID segment base			*/
	u32			Page1RaidSize;									/* Page 1 RAID size					*/
	u8			Page0RaidEZBackupSupport;						/* 1=Page 0 RAID support EZBackup	*/
	u8			Page1RaidEZBackupSupport;						/* 1=Page 1 RAID support EZBackup	*/
	u16			PortErrorStatus;								/* SATA port error status			*/
} SATA_PORT;

/************************************************************************
 * Controller.
 ************************************************************************/
typedef struct _CONTROLLER
{
	u16			ChipId;											/* Chip ID of the controller		*/
	u8			ParentCtrlIndex;								/* Parent controller index			*/
	u8			SuperUserPassword[8];							/* Superuser password				*/
	u8			DriveName[256+8];									/* OS Physical name of ctrl			*/
	u32			SerialNumber;									/* Controller serial number			*/
	SATA_PORT		Sata[MAX_DISK_IN_CONTROLLER];					/* SATA port info					*/
	RAID_PORT		Raid[MAX_RAID_IN_CONTROLLER];					/* RAID port info					*/
	unsigned char	AESPowerOnState;								/* AES power on state				*/
} CONTROLLER;

/************************************************************************
 * Firmware info.
 ************************************************************************/
typedef struct _FIRMWARE_INFO
{
	u16		FirmwareVersion;								/* Firmware version					*/
	u8			FlashNumber;									/* Total flash support				*/
	u8			ChipType;										/* Chip type						*/
	u32		FunctionSupport;								/* Firmware function support		*/
	u32		ProductID;										/* Product ID						*/
	u8			ProductName[32];								/* Product name						*/
	u8			Manufacturer[32];								/* Manufacturer						*/
	u16		FirmwareDateCode;								/* Firmware date code				*/
} FIRMWARE_INFO;

/************************************************************************
 * Event type.
 ************************************************************************/
typedef struct _EVENT_TYPE
{
	u32		EventType;										/* Event type						*/
	u8			ControllerID;									/* Ctrl id of this event 			*/
	u8			RaidID;											/* RAID id of this event			*/
	u8			DiskID;											/* Disk id of this event			*/
} EVENT_TYPE;

#endif
#pragma pack()
#endif

u8 sst_raid_init(void);
u8 sst_raid_get_ctrl_cnt(void);
int sst_raid_create(u8 cid, u32 did_mask, u32 raid_level);
int sst_raid_delete(u8 cid, u8 rid);
int sst_raid_get_ctrl_info(u8 cid, CONTROLLER *cont);
int sst_raid_get_raid_info(u8 cid, RAID_PORT *aRAID);
int sst_raid_get_disk_info(u8 cid, SATA_PORT *aSATA);
int sst_raid_get_fw_ver(u8 cid, FIRMWARE_INFO *tFwInfo);
int sst_raid_upgrade_fw(u8 cid, s8* filename);

//per ==== -1 means failed during rebuilding.
int sst_raid_get_rebuild_per(u8 cid, u8 rid, u8* per);
int sst_raid_set_rebuild_priority(u8 cid, u8 rid, u8 pri);
int sst_raid_add_spare_disk(u8 cid, u8 did, u8 rid);
int sst_raid_del_spare_disk(u8 cid, u8 did, u8 rid);
int sst_raid_pause_rebuilding(u8 cid, u8 rid);
int sst_raid_resume_rebuilding(u8 cid, u8 rid);
int sst_raid_get_smart(u8 cid, u8 did);
int sst_raid_get_status(u8 cid, u8 *nEventCount, EVENT_TYPE *aEventInfo);

#endif	/* __KERNEL__ */

#endif	/* _LIBSST_H_ */

