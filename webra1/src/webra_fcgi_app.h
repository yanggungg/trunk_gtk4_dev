#ifndef __NF_WEBRAFCGIAPP_H__
#define __NF_WEBRAFCGIAPP_H__

#include <stdio.h>

#include <glib.h>
#include <glib-object.h>

#include "webra_fcgi_def.h"

/*******************************************************************************
 * define                                                                      *
 ******************************************************************************/
#define WEBSVR_BUFF_SIZE 1024*256
#define WEBSVR_MAX_LOG_CNT 64
#define WEBSVR_MAX_SEARCH_LOG_CNT 128

#if WEB_NUM_VIDEO_CH == 64
  #define T_CH_MASK   (0xFFFFFFFFFFFFFFFF)
#elif WEB_NUM_VIDEO_CH == 32
  #define T_CH_MASK   (0xFFFFFFFF)
#elif WEB_NUM_VIDEO_CH == 16
  #define T_CH_MASK   (0x0000FFFF)
#elif WEB_NUM_VIDEO_CH == 8
  #define T_CH_MASK   (0x000000FF)
#elif WEB_NUM_VIDEO_CH == 4
  #define T_CH_MASK   (0x0000000F)
#else
  #error "invalid channel mask"
#endif

/*******************************************************************************
 * struct                                                                      *
 ******************************************************************************/
typedef struct _WEBSVR_SELECT_T {
    fd_set 							rset;
    struct 	timeval 				tv;
    gint 							clntsock;
} WEBSVR_SELECT;

typedef struct _WEBSVR_INFO_T {
    gint							net_reset;
    gint							clnt_sock;
    WEBSVR_SELECT   				select_val;
    qentry_t *						req_post;
    qentry_t *						req_get;
    qentry_t *						req_cookie;
}WEBSVR_INFO;

typedef struct _WEBSVR_HEADER_T {
    guchar							type;
    guint							code;
    guint							dlen;
    gchar							id[32];
    gchar							pwd[32];
    gchar							ipaddr[32];
    gchar							ipver;
    guint							output_mode;
}WEBSVR_HEADER;

typedef struct _WEBSVR_PACKET_T {
    WEBSVR_HEADER 					header;
    gchar 							data[WEBSVR_BUFF_SIZE * 4];
    gint 							packet_len;				// send data 전체 길이
}WEBSVR_PACKET;

typedef struct _WEBSVR_PACKET_JPG_T {
    WEBSVR_HEADER 					header;
    gchar 							data[WEBSVR_BUFF_SIZE*4];
    gint 							packet_len;				// send data 전체 길이
}WEBSVR_PACKET_JPG;

// Command
typedef struct _WEBSVR_FIELD_T {
    gchar*							name;
    gint							method;
    gint							type;
    gboolean						optional;
    guint							param_min;
    guint							param_max;
    guint							param_real_size;
    gint							param_format;
    qentry_t*						qentry;
    GValue							gValue;
    gint							error;
}WEBSVR_FIELD;

typedef struct _WEBSVR_PROC_T {
    WEBSVR_FIELD *field;

        gint	(*func_make)(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet);
    gint	(*func_output)(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet);
    gint	(*func_send)(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet);
    gint	(*func_receive)(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet);
}WEBSVR_PROC;

typedef struct _WEBSVR_CMD_T {
    gchar*								name;
    WEBSVR_PROC*						proc[WEBSVR_FIELD_NR];
}WEBSVR_CMD;

typedef gint	(*WEBSVR_PROC_FUNC_PTR)(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet);
/*******************************************************************************
 * application                                                                 *
 ******************************************************************************/
typedef struct _WEBSVR_SEARCH_SEARCHBYEVENT_T {
    unsigned int        start_time;
    unsigned int        end_time;
    unsigned char       start_time_sub;
    unsigned char       end_time_sub;
    unsigned char       direction;
    unsigned char       mode;
    unsigned int        log_id;
    unsigned int        log_id_sub;
    unsigned int        max_count;
    unsigned int        type_mask;
    unsigned char       param1mask[352];
    unsigned long long        channel_mask;
} WEBSVR_SEARCH_SEARCHBYEVENT;

typedef struct _WEBSVR_LOG_RESULT_HEADER_T {
    guint   request_count;
    guint   result_count;
    /*
     * Followed LogCmdData_t type array,
     * array size = uRequestCount,
     * data size = uRequestCount * sizeof(LogCmdData_t)
     */
} WEBSVR_LOG_RESULT_HEADER;

typedef struct _WEBSVR_LOG_RESULT_VDA_DATA_T {
  WEBSVR_LOG_RESULT_HEADER log_result_header;
  guint64 log_id_first;
  guint64 log_id_last;
  guint64 log_id_last_prev;
} WEBSVR_LOG_RESULT_VDA_HEADER;

typedef struct  _WEBSVR_LOG_DATA_T {
    guint64         timestamp;
    guchar          type;
    guchar          param1;
    guchar          param2;
    guchar          text_len;
    guchar          reserved[4];
    guint64         log_id;
    gchar           text[256];
} WEBSVR_LOG_DATA;

typedef struct  _WEBSVR_LOG_DATA_OLD_T{
    guint   timestamp;      // sec
    guchar  timestampl;     // 5m second
    guchar  type;           // log_evt_type_e
    guchar  param1;
    guchar  param2;
    guint64 log_id;
    gchar   text[256];      // string
} WEBSVR_LOG_DATA_OLD;

typedef struct _WEBSVR_SEARCH_SEARCHBYEVENT_LOG_T {
    int     result_count;
    WEBSVR_SEARCH_LOG_DST dstTime;
    WEBSVR_LOG_RESULT_HEADER header;
} WEBSVR_SEARCH_SEARCHBYEVENT_LOG;

/* typedef struct _WEBSVR_SEARCH_SEARCHBYEVENT_VDA_LOG_T { */
/*     int     result_count; */
/*     WEBSVR_SEARCH_LOG_DST dstTime; */
/*     WEBSVR_LOG_RESULT_VDA_HEADER header; */
/* } WEBSVR_SEARCH_SEARCHBYEVENT_VDA_LOG; */

/*******************************************************************************
 * function                                                                    *
 ******************************************************************************/
gint 	websvr_make_header(WEBSVR_PACKET *packet, guint code, guint data_size);

#endif
