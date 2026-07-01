#ifndef __NF_WEBRA_H__
#define __NF_WEBRA_H__

#include "nf_object.h"
#include <sys/time.h>
#include <unistd.h>
#include "nf_notify.h"
#include "nf_logevtdef.h"
#include "nf_api_eventlog.h"
#include "nf_api_dva_eventlog.h"
#include "nf_webra_app.h"
#include "nf_webra_def.h"
#include "ix_func.h"

#include "iux_afx.h"
#include "cmm.h"
#include "ix_mem.h"
#include "nf_hw.h"

#define WEBBASE_DATA_BUFF		1024 * 256/* (1024*64)*2 */
#define MAX_CLNT_CNT  			1000
#define HEADER_STRLEN			32
#define MAX_QUEUE_SIZE 			(WEBBASE_DATA_BUFF * 4)

#define MAX_CAM_TITLE   (16*13)
#define MAX_LIVE_LOG   (64)
#define	MAX_LOG_DATA	(sizeof(NF_LOG_DATA_OLD)*MAX_LOG_CNT)
#define SIZE_LOG_BUFF	(sizeof(int)+MAX_CAM_TITLE+sizeof(NF_LOG_RESULT_HEADER)+MAX_LOG_DATA)

//#define _DEBUG_WEB

static char *__tty_color[] = {
  "\033[0;40;30m",             /* 0   black on black */
  "\033[0;40;31m",             /* 1   red */
  "\033[0;40;32m",             /* 2   green */
  "\033[0;40;33m",             /* 3   brown */
  "\033[0;40;34m",             /* 4   blue */
  "\033[0;40;35m",             /* 5   magenta */
  "\033[0;40;36m",             /* 6   cyan */
  "\033[0;40;37m",             /* 7   light gray */
  "\033[1;40;30m",             /* 0   gray */
  "\033[1;40;31m",             /* 1   brightred */
  "\033[1;40;32m",             /* 2   brightgreen */
  "\033[1;40;33m",             /* 3   yellow */
  "\033[1;40;34m",             /* 4   brightblue */
  "\033[1;40;35m",             /* 5   brighmagenta */
  "\033[1;40;36m",             /* 6   brightcyan */
  "\033[1;40;37m",             /* 7   white */
};

typedef enum _WEBBASE_PROTOCOL_E {
	//--- predefined packet type	 1 ~ 32
	WEBBASE_PROTOCOL_REQUEST			= 1,	// request
	WEBBASE_PROTOCOL_REPLY				= 2,	// Rsponse


	//--- predefined request codes   33 ~ 64
	WEBBASE_PROTOCOL_CONNECT			= 33,
	WEBBASE_PROTOCOL_DISCONNECT			= 34,


	//--- basic error code		// 200 ~ 232
	WEBBASE_PROTOCOL_SUCCESS			= 200,
	WEBBASE_PROTOCOL_PROTOCOL			= 201,	// protocol error
	WEBBASE_PROTOCOL_UNKNOWNREQUEST		= 202,
	WEBBASE_PROTOCOL_FAULT				= 203,	// invalid parameters/data
	WEBBASE_PROTOCOL_FAIL				= 204,	// request failed
	WEBBASE_PROTOCOL_INTERNAL			= 205,	// internal implementation error
	WEBBASE_PROTOCOL_NETWORK			= 206,
	WEBBASE_PROTOCOL_ERROR_PRINT		= 207,

}WEBBASE_PROTOCOL_E;

typedef enum _WEBBASE_ERR_RET_E {
	WEBBASE_ERR_RET_SOCKET 				= -1,
	WEBBASE_ERR_RET_SUCCESS				= 1,
	WEBBASE_ERR_RET_INTERNAL,
	WEBBASE_ERR_RET_PARAMETER,
	WEBBASE_ERR_RET_AUTH,
	WEBBASE_ERR_RET_DVRINSETUP,
	WEBBASE_ERR_RET_DVRINARCH,
    WEBBASE_ERR_RET_REC_INVALID,
    WEBBASE_ERR_RET_NOT_LIVE,
    WEBBASE_ERR_RET_INCORRECT_PASSWORD = 9,
  WEBBASE_ERR_RET_NOT_INITIALIZED_PASSWORD = 10,
  WEBBASE_ERR_RET_NOT_DIPLAY_LIVE = 11,
}WEBBASE_ERR_RET_E;

typedef enum _WEBBASE_QUEUE_STATUS_E{
	QUEUE_SUCCESS  				= 0,
	//status
	QUEUE_IS_FULL  				= 1,
	QUEUE_IS_EMPTY 				= 2,
	QUEUE_IS_AVAILABLE 			= 3,

	// error
	QUEUE_RET_DATA_SIZE 		= 10,
	QUEUE_RET_QUEUE_FULL 		= 11,
	QUEUE_RET_QUEUE_EMPTY 		= 12,
}WEBBASE_QUEUE_STATUS_E;

typedef enum _WEBBASE_OUTPUT_MODE_E {
	WEBBASE_OUTPUT_WEBRA = 0,
	WEBBASE_OUTPUT_API = 1,
	WEBBASE_OUTPUT_XML = 2
}WEBBASE_OUTPUT_MODE_E;

////////////////////////////////////////////////////////////////////////////////
/////////////////////////////STRUCTURE//////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
/* Packet Structure*/
////////////////////////////////////////////////////////////////////////////////
typedef struct _WEBBASE_HEADER_T {
	guchar							type;
	guint							code;
	guint							dlen;
	gchar							id[HEADER_STRLEN];
	gchar							pwd[HEADER_STRLEN];
	guchar							ipaddr[HEADER_STRLEN];
	gchar							ipver;
	guint							output_mode;
} WEBBASE_HEADER;

typedef struct _WEBBASE_PACKET_T {
	WEBBASE_HEADER 		header;
	//gchar 				data[WEBBASE_DATA_BUFF];
  gchar 				data[MAX_QUEUE_SIZE];
} WEBBASE_PACKET;

typedef struct _WEBBASE_PACKET_JPG_T {
	WEBBASE_HEADER 		header;
	gchar 				data[MAX_QUEUE_SIZE];
} WEBBASE_PACKET_JPG;

typedef struct _WEBBASE_PACKET_THUMBNAIL_T {
	WEBBASE_HEADER 		header;
	gchar 				data[MAX_QUEUE_SIZE];
} WEBBASE_PACKET_THUMBNAIL;

typedef struct _WEBBASE_PACKET_VAXML_T {
	WEBBASE_HEADER 		header;
	char 				data[MAX_QUEUE_SIZE];
} WEBBASE_PACKET_VAXML;

typedef struct _WEBBASE_QUEUE_T
{
	char queue[MAX_QUEUE_SIZE];	// Queue : 64K * 4
	gint head;
	gint tail;
	gint wpos;
	gint destpos;
}WEBBASE_QUEUE;

typedef struct _WEBBASE_SELECT_T {
	fd_set 				rset;
	struct 	timeval 	tv;
	gint 				clntCnt;
} WEBBASE_SELECT;

////////////////////////////////////////////////////////////////////////////////
/////////////////////////////OBJECT/////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
/* type macro */
#define NF_TYPE_WEBBASE						(nf_webbase_get_type ())

#define NF_IS_WEBBASE(obj)					(G_TYPE_CHECK_INSTANCE_TYPE ((obj),	NF_TYPE_WEBBASE))
#define NF_IS_WEBBASE_CLASS(klass)			(G_TYPE_CHECK_CLASS_TYPE ((klass),	NF_TYPE_WEBBASE))

#define NF_WEBBASE_GET_CLASS(obj)			(G_TYPE_INSTANCE_GET_CLASS ((obj),	NF_TYPE_WEBBASE, NfWebbaseClass))
#define NF_WEBBASE(obj)						(G_TYPE_CHECK_INSTANCE_CAST ((obj),	NF_TYPE_WEBBASE, NfWebbase))
#define NF_WEBBASE_CLASS(klass)				(G_TYPE_CHECK_CLASS_CAST ((klass),	NF_TYPE_WEBBASE, NfWebbaseClass))

#define NF_WEBBASE_CAST(obj)				((NfWebbase*)(obj))
#define NF_WEBBASE_CLASS_CAST(klass)		((NfWebbaseClass*)(klass))

struct _NfWebbase {
	NfObject 	 		object;

	/*< public >*/
	gint				init_done;
	GThread *			thread;
	gint				thread_run;
	gint				thread_status;
	gint 				serv_sock;
	WEBBASE_SELECT 		select_val;
	gint				sysdb_change;
	//gint 				cur_clnt_sock;
	WEBBASE_QUEUE *		wqueue[MAX_CLNT_CNT];

	GAsyncQueue			*live_log_queue;

	gint				web_port;
	gchar               web_ddnssvr[64];
	gint				web_port_change;

	gint				https_on;
	gint				httpauth_method;	// 0:basic, 1:digest
	gboolean			is_running;
};


struct _NfWebbaseClass {
  NfObjectClass	parent_class;
};

typedef struct _NfWebbase 		NfWebbase;
typedef struct _NfWebbaseClass 	NfWebbaseClass;
////////////////////////////////////////////////////////////////////////////////
/////////////////////////////function///////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
gboolean 	nf_webbase_init( int wait );
gint 		nf_webbase_packet_code( NfWebbase *self, int fd ,WEBBASE_HEADER *buff_rcv);
gint 		nf_webbase_send(gint fd, WEBBASE_PACKET *packet, gint packet_len, gint type, guint code, guint dlen);
void	 	nf_webbase_live_log_push(WEBBASE_LIVE_LOG *log_data);
WEBBASE_LIVE_LOG* nf_webbase_live_log_pop(void);
void 		nf_sysdbchange_make_authfile(WEBBASE_USR_MAN *man);
WEBBASE_LIVE_STATUS nf_webbase_live_status_cstack_get_interval_read(gint interval, gulong currtime);

uint getUsrCovert(const char *login_user);

int convert_date(time_t time, FM_DATE_E dfmt, char *buf);
int convert_time(time_t time, FM_TIME_E tfmt, char *buf);
int convert_datetime(time_t tm, FM_DATE_E dfmt, FM_TIME_E tfmt, gchar *str);

#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
/////////////////////////////////////////////////////
// scm msg
int webbase_get_scm_msg(int index, WEB_SCM_MSG *msg);
int webbase_get_scm_msg_first_index();
int webbase_get_scm_msg_last_index();
CMMPORT web_uxm_get_cmmport();
#endif
#endif

