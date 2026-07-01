#ifndef __NF_WEBRA_APP_H__
#define __NF_WEBRA_APP_H__

#include "nf_webra.h"
#include "nf_api_disk.h"
#include "nf_api_ipcam.h"
#include "nf_util_time.h"

#define LC_SYS		((LT_MASK_SYSTEM_STARTED) | (LT_MASK_SYSTEM_SHUTDOWN) | (LT_MASK_ABNORMAL_SHUTDOWN_DETECTED) | (LT_MASK_SYSTEM_RECOVERED)| (LT_MASK_SYSTEM_TIME_CHANGED) | (LT_MASK_SYSTEM_FW_UPGRADE) | (LT_MASK_SYSTEM_FORMAT) | (LT_MASK_SYSTEM_CHECKDISK) | (LT_MASK_SYSTEM_EVENT))
#define LC_LOGIN	((LT_MASK_LOCAL_LOG_ON) | (LT_MASK_LOCAL_LOG_OFF) | (LT_MASK_REMOTE_LOG_ON) | (LT_MASK_REMOTE_LOG_OFF))

#define LC_SYSTEM	(LC_SYS | LC_LOGIN)
#define LC_SETUP	((LT_MASK_RECORD_SETUP_CHANGED) | (LT_MASK_SYSTEM_SETUP_CHANGED))
#define LC_ALARM	((LT_MASK_SENSOR_INPUT))
#define LC_MOTION	((LT_MASK_MOTION_DETECTION))
#define LC_VIDEO	((LT_MASK_VIDEO_IN) | (LT_MASK_VIDEO_LOSS))

#define LC_TAMPER		((LT_MASK_TAMPER))

#define LC_SMART	((LT_MASK_SMART_WARNING) | (LT_MASK_HDD_OVER_TEMP) | (LT_MASK_HDD_FULL) | (LT_MASK_HDD_OW))
#define LC_RECORD	((LT_MASK_RECORD_STARTED) | (LT_MASK_RECORD_STOPPED))
#define LC_NETWORK 	(LT_MASK_NETWORK_EVENT)
#define LC_IPCAM	(LT_MASK_IPCAM)

#define LC_VA 	(LT_MASK_VCA)
#define LC_POS 	(LT_MASK_SYSTEM_POS)
#define LC_DVA  (LT_MASK_DVA)

#define LC_ALLTYPE	(LC_SYSTEM | LC_SETUP | LC_ALARM | LC_MOTION | LC_VIDEO | LC_TAMPER | LC_SMART | LC_RECORD | LC_NETWORK | LC_IPCAM | LC_VA | LC_POS | LC_DVA)


#define MAX_LOG_CNT 	128

//#define _WEBDEBUG_APP
////////////////////////////////////////////////////////////////////////////////
///////////////////ENUM/////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////Application/////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
typedef struct _WEBBASE_LIVE_LOG_T {
	gint log_cnt;
	NF_LOG_DATA *buff[MAX_LOG_CNT];
} WEBBASE_LIVE_LOG;

#endif//__NF_WEBRA_APP_H__
