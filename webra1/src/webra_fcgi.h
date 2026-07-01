#ifndef __NF_WEBRAFCGI_H__
#define __NF_WEBRAFCGI_H__

#include "fcgi_config.h"
#include "fastcgi.h"
#include "fcgios.h"
#include "fcgi_stdio.h"

#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif

extern char **environ;

#include "qdecoder.h"

#include <unistd.h>
#include <arpa/inet.h>
#include <sys/un.h>
#include <string.h>
#include <stdlib.h>
#include <string.h>

#include "webra_fcgi_app.h"

#define WEBSVR_SOCKET_TIMEOUT 5

/*******************************************************************************
 * enum                                                                        *
 ******************************************************************************/
typedef enum _WEBSVR_PROTOCOL_E {
	//--- predefined packet type	 1 ~ 32
	WEBSVR_PROTOCOL_REQUEST			= 1,	// request
	WEBSVR_PROTOCOL_REPLY			= 2,	// Rsponse


	//--- predefined request codes   33 ~ 64
	WEBSVR_PROTOCOL_CONNECT			= 33,
	WEBSVR_PROTOCOL_DISCONNECT		= 34,


	//--- basic error code		// 200 ~ 232
	WEBSVR_PROTOCOL_SUCCESS			= 200,
	WEBSVR_PROTOCOL_PROTOCOL		= 201,	// protocol error
	WEBSVR_PROTOCOL_UNKNOWNREQUEST	= 202,
	WEBSVR_PROTOCOL_FAULT			= 203,	// invalid parameters/data
	WEBSVR_PROTOCOL_FAIL			= 204,	// request failed
	WEBSVR_PROTOCOL_INTERNAL		= 205,	// internal implementation error
	WEBSVR_PROTOCOL_NETWORK			= 206,
	WEBSVR_PROTOCOL_ERROR_PRINT		= 207,

}WEBSVR_PROTOCOL_E;

typedef enum _WEBSVR_CHK_E {
	// TYPE
	WEBSVR_CHK_UINT,
	WEBSVR_CHK_STR,
	WEBSVR_CHK_BOOL,

	// METHOD
	WEBSVR_CHK_GET,
	WEBSVR_CHK_POST,
	WEBSVR_CHK_COOKIE,
	WEBSVR_CHK_METHOD_NR,

	// FORMAT
	WEBSVR_CHK_ID,
	WEBSVR_CHK_PASSWD,
	WEBSVR_CHK_IPADDRESS,
	WEBSVR_CHK_CMDCODE,
	WEBSVR_CHK_CAMTITLE,
	WEBSVR_CHK_CHANNEL,
	WEBSVR_CHK_IPVER,
	WEBSVR_CHK_BOOLEAN,

	// OPTIONAL
	WEBSVR_CHK_OPTIONAL,
	WEBSVR_CHK_N_OPTIONAL,

}WEBSVR_CHK_E;

typedef enum _WEBSVR_ERR_CHK_E {

	WEBSVR_ERR_CHK_FILEDNAME	= 1 << 0,
	WEBSVR_ERR_CHK_METHOD		= 1 << 1,
	WEBSVR_ERR_CHK_TYPE			= 1 << 2,
	WEBSVR_ERR_CHK_OPTIONAL		= 1 << 3,
	WEBSVR_ERR_CHK_PARAMMIN		= 1 << 4,
	WEBSVR_ERR_CHK_PARAMMAX		= 1 << 5,
	WEBSVR_ERR_CHK_REALSIZE		= 1 << 6,
	WEBSVR_ERR_CHK_FORMAT		= 1 << 7,
	WEBSVR_ERR_CHK_QENTRY		= 1 << 8,
	WEBSVR_ERR_CHK_GVALUE		= 1 << 9,
	WEBSVR_ERR_CHK_OUTFORMAT	= 1 << 10,
	WEBSVR_ERR_CHK_NODATA		= 1 << 11,

}WEBSVR_ERR_CHECK_E;

typedef enum _WEBSVR_ERR_RET_E {
	WEBSVR_ERR_RET_SUCCESS			= 0,

	WEBSVR_ERR_RET_SOCKET 			= 1,
	WEBSVR_ERR_RET_INTERNAL			= 2,
	WEBSVR_ERR_RET_PARAMETER		= 3,
	WEBSVR_ERR_RET_AUTH				= 4,
	WEBSVR_ERR_RET_SETUP_SAVE		= 5,
	WEBSVR_ERR_RET_ARCH_SAVE		= 6,
	WEBSVR_ERR_RET_REC_INVALID    = 7,
  	WEBSVR_ERR_RET_NOT_LIVE_SAVE  = 8,
  	WEBSVR_ERR_RET_CHECK_PASSWORD   = 9,
    WEBSVR_ERR_RET_NOT_INITIALIZED_PASSWORD = 10,
    WEBSVR_ERR_RET_NOT_DISPLAY_LIVE = 11,

	WEBSVR_ERR_RET_SEND				= WEBSVR_ERR_RET_INTERNAL,
	WEBSVR_ERR_RET_RECV				= WEBSVR_ERR_RET_INTERNAL,
	WEBSVR_ERR_RET_SUCCESS_HTMLOUT		= 0x2000,
	WEBSVR_ERR_RET_SUCCESS_VAXML	= 0x3397,
	WEBSVR_ERR_RET_SUCCESS_JPG		= 0x3398,
        WEBSVR_ERR_RET_SUCCESS_MJPG             = 0x3246,
        WEBSVR_ERR_RET_STOP_MJPG                = 0x3247,

}WEBSVR_ERR_RET_E;

typedef enum _WEBSVR_SYSDB_CATE_E {

	WEBSVR_SYSDB_CATE_FACTORY_DEFAULT = 0xFFFF0000,
	WEBSVR_SYSDB_CATE_LOAD_DATA	= 0xEEEE0000,

	WEBSVR_SYSDB_CATE_SYS		= 0,

	WEBSVR_SYSDB_CATE_NET		= 1,
	WEBSVR_SYSDB_CATE_AUDIO		= 2,
	WEBSVR_SYSDB_CATE_DISK		= 3,
	WEBSVR_SYSDB_CATE_CAM		= 4,
	WEBSVR_SYSDB_CATE_USR		= 5,

	WEBSVR_SYSDB_CATE_ALARM		= 6,
	WEBSVR_SYSDB_CATE_ACT		= 7,
	WEBSVR_SYSDB_CATE_DISP		= 8,
	WEBSVR_SYSDB_CATE_REC		= 9,
	WEBSVR_SYSDB_CATE_IPCAM		= 10,

	WEBSVR_SYSDB_CATE_IPREC		= 11,
	WEBSVR_SYSDB_CATE_NR		= 12

} WEBSVR_SYSDB_CATE_E;

/*******************************************************************************
 * function                                                                    *
 ******************************************************************************/
void	websvr_print_handler(const char* Message, ...);
void    websvr_print_field(const char* key, int idx, const char* val, ...);
void	websvr_err_handler(const char* errMessage, ...);

gint 	websvr_get_int(WEBSVR_FIELD *field, const gchar *keyname);
gchar* 	websvr_get_str(WEBSVR_FIELD *field, const gchar *keyname);

void websvr_get_localtime(const time_t *ttime, const gint dst, struct tm *stTime);

#endif
