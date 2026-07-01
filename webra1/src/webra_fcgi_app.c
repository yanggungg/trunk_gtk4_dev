#include "webra_fcgi.h"
#include "cJSON.h"
#include <sys/stat.h>
#include <sys/errno.h>

extern char *proc_name;
extern gchar *simple_login_usrid;
extern gchar *simple_login_passwd;

#define MAX_DATA_SIZE ((1024*64) * 2) * 4
#define MAX_LENGTH 65535

////////////////////////////////////////////////////////////////////////////////
static gboolean is_wait_file(int pid)
{
  char tmp[64];
  struct stat buf;

  sprintf(tmp, "/tmp/mjpeg_%d", pid);

  return ( stat( tmp, &buf ) == 0) ? 1:0;
}

static void rm_wait_file(int pid)
{
  char tmp[64];
  sprintf(tmp, "/tmp/mjpeg_%d", pid);
  remove(tmp);
}
///////////////

gint websvr_make_header(WEBSVR_PACKET *packet, guint code, guint data_size)
{
  WEBSVR_HEADER *header;

  header = &(packet->header);

  header->type = WEBSVR_PROTOCOL_REQUEST;
  header->code = code;
  header->dlen = data_size;

  if ( getenv("AUTH_TYPE") != NULL ) {
    snprintf(header->id, sizeof(header->id), "%s", getenv("REMOTE_USER"));
    snprintf(header->ipaddr, sizeof(header->ipaddr), "%s", getenv("REMOTE_ADDR"));
  } else {
    if( simple_login_usrid != NULL && simple_login_passwd != NULL ) {
      snprintf(header->id, sizeof(header->id), "%s", simple_login_usrid);
      snprintf(header->pwd, sizeof(header->ipaddr), "%s", simple_login_passwd);
      snprintf(header->ipaddr, sizeof(header->ipaddr), "%s", getenv("REMOTE_ADDR"));
    } else {
      return WEBSVR_ERR_RET_AUTH;
    }
  }

  packet->packet_len = sizeof(WEBSVR_HEADER) + header->dlen;

  return WEBSVR_ERR_RET_SUCCESS;
}

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_cate_cam_save[] =
{
  {NULL,}
};

gint _websvr_cate_cam_save_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gint cate;

  if (websvr_make_header(packet, WEBSVR_FIELD_CAM_SAVE, sizeof(gint) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  cate = WEBSVR_SYSDB_CATE_CAM;
  memcpy(packet->data, &cate, sizeof(gint));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_cate_cam_save_recv_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_cate_cam_save_proc = {
  .field								=	websvr_cate_cam_save,
  .func_make							=	_websvr_cate_cam_save_make_proc,
  .func_output						=  	NULL,
  .func_send							= 	NULL,
  .func_receive						=  	_websvr_cate_cam_save_recv_proc,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_cate_disp_save[] =
{
  {NULL,}
};

gint _websvr_cate_disp_save_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gint cate;

  if (websvr_make_header(packet, WEBSVR_FIELD_DISP_SAVE, sizeof(gint) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  cate = WEBSVR_SYSDB_CATE_DISP;
  memcpy(packet->data, &cate, sizeof(gint));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_cate_disp_save_recv_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_cate_disp_save_proc = {
  .field								=	websvr_cate_disp_save,
  .func_make							=	_websvr_cate_disp_save_make_proc,
  .func_output						=  	NULL,
  .func_send							= 	NULL,
  .func_receive						=  	_websvr_cate_disp_save_recv_proc,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_cate_audio_save[] =
{
  {NULL,}
};

gint _websvr_cate_audio_save_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gint cate;

  if (websvr_make_header(packet, WEBSVR_FIELD_AUDIO_SAVE, sizeof(gint) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  cate = WEBSVR_SYSDB_CATE_AUDIO;
  memcpy(packet->data, &cate, sizeof(gint));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_cate_audio_save_recv_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_cate_audio_save_proc = {
  .field								=	websvr_cate_audio_save,
  .func_make							=	_websvr_cate_audio_save_make_proc,
  .func_output						=  	NULL,
  .func_send							= 	NULL,
  .func_receive						=  	_websvr_cate_audio_save_recv_proc,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_cate_sys_save[] =
{
  {NULL,}
};

gint _websvr_cate_sys_save_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gint cate;

  if (websvr_make_header(packet, WEBSVR_FIELD_SYS_SAVE, sizeof(gint) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  cate = WEBSVR_SYSDB_CATE_SYS;
  memcpy(packet->data, &cate, sizeof(gint));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_cate_sys_save_recv_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_cate_sys_save_proc = {
  .field								=	websvr_cate_sys_save,
  .func_make							=	_websvr_cate_sys_save_make_proc,
  .func_output						=  	NULL,
  .func_send							= 	NULL,
  .func_receive						=  	_websvr_cate_sys_save_recv_proc,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_cate_alarm_save[] =
{
  {NULL,}
};

gint _websvr_cate_alarm_save_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gint cate;

  if (websvr_make_header(packet, WEBSVR_FIELD_ALARM_SAVE, sizeof(gint) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  cate = WEBSVR_SYSDB_CATE_ALARM;
  memcpy(packet->data, &cate, sizeof(gint));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_cate_alarm_save_recv_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_cate_alarm_save_proc = {
  .field								=	websvr_cate_alarm_save,
  .func_make							=	_websvr_cate_alarm_save_make_proc,
  .func_output						=  	NULL,
  .func_send							= 	NULL,
  .func_receive						=  	_websvr_cate_alarm_save_recv_proc,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_cate_act_save[] =
{
  {NULL,}
};

gint _websvr_cate_act_save_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gint cate;

  if (websvr_make_header(packet, WEBSVR_FIELD_ACT_SAVE, sizeof(gint) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  cate = WEBSVR_SYSDB_CATE_ACT;
  memcpy(packet->data, &cate, sizeof(gint));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_cate_act_save_recv_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_cate_act_save_proc = {
  .field								=	websvr_cate_act_save,
  .func_make							=	_websvr_cate_act_save_make_proc,
  .func_output						=  	NULL,
  .func_send							= 	NULL,
  .func_receive						=  	_websvr_cate_act_save_recv_proc,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_cate_usr_save[] =
{
  {NULL,}
};

gint _websvr_cate_usr_save_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gint cate;

  if (websvr_make_header(packet, WEBSVR_FIELD_USR_SAVE, sizeof(gint) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  cate = WEBSVR_SYSDB_CATE_USR;
  memcpy(packet->data, &cate, sizeof(gint));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_cate_usr_save_recv_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_cate_usr_save_proc = {
  .field								=	websvr_cate_usr_save,
  .func_make							=	_websvr_cate_usr_save_make_proc,
  .func_output						=  	NULL,
  .func_send							= 	NULL,
  .func_receive						=  	_websvr_cate_usr_save_recv_proc,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_cate_net_save[] =
{
  {NULL,}
};

gint _websvr_cate_net_save_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gint cate;

  if (websvr_make_header(packet, WEBSVR_FIELD_NET_SAVE, sizeof(gint) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  cate = WEBSVR_SYSDB_CATE_NET;
  memcpy(packet->data, &cate, sizeof(gint));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_cate_net_save_recv_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_cate_net_save_proc = {
  .field								=	websvr_cate_net_save,
  .func_make							=	_websvr_cate_net_save_make_proc,
  .func_output						=  	NULL,
  .func_send							= 	NULL,
  .func_receive						=  	_websvr_cate_net_save_recv_proc,
};
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_cate_storage_save[] =
{
  {NULL,}
};

gint _websvr_cate_storage_save_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gint cate;

  if (websvr_make_header(packet, WEBSVR_FIELD_STORAGE_SAVE, sizeof(gint) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  cate = WEBSVR_SYSDB_CATE_DISK;
  memcpy(packet->data, &cate, sizeof(gint));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_cate_storage_save_recv_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_cate_storage_save_proc = {
  .field        = websvr_cate_storage_save,
  .func_make    = _websvr_cate_storage_save_make_proc,
  .func_output  = NULL,
  .func_send    = NULL,
  .func_receive = _websvr_cate_storage_save_recv_proc,
};
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_cate_rec_save[] =
{
  {NULL,}
};

gint _websvr_cate_rec_save_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gint cate;

  if (websvr_make_header(packet, WEBSVR_FIELD_REC_SAVE, sizeof(gint) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  cate = WEBSVR_SYSDB_CATE_REC;
  memcpy(packet->data, &cate, sizeof(gint));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_cate_rec_save_recv_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_cate_rec_save_proc = {
  .field								=	websvr_cate_rec_save,
  .func_make							=	_websvr_cate_rec_save_make_proc,
  .func_output						=  	NULL,
  .func_send							= 	NULL,
  .func_receive						=  	_websvr_cate_rec_save_recv_proc,
};
////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_login[] =
{
  {"usrid", 		WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 	0, 32, 0, WEBSVR_CHK_ID, 	  	0, {0,},  0},
  {"passwd", 	WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 	0, 32, 0, WEBSVR_CHK_PASSWD,  	0, {0,},  0},
  {"ipaddr", 	WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 	0, 32, 0, WEBSVR_CHK_IPADDRESS, 0, {0,},  0},
  {"ipver", 	WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 4, 16, 0, WEBSVR_CHK_IPVER, 	0, {0,},  0},
  {NULL,}
};

gint _websvr_login_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_HEADER *header;
  WEBSVR_LOGIN login;

  header = &packet->header;

  memset(&login, 0, sizeof(WEBSVR_LOGIN) );

  header->type = WEBSVR_PROTOCOL_REQUEST;
  header->code = WEBSVR_FIELD_LOGIN;
  header->dlen = sizeof(WEBSVR_LOGIN);

  if( getenv("AUTH_TYPE") != NULL ) {
    snprintf(header->id, sizeof(header->id), "%s", websvr_get_str(field, "usrid"));
    snprintf(header->pwd, sizeof(header->pwd), "%s", websvr_get_str(field, "passwd"));
    memcpy( login.id, websvr_get_str(field, "usrid"), sizeof(login.id) );
    memcpy( login.passwd, websvr_get_str(field, "passwd"), sizeof(login.id) );
  } else {
    ///// Simple Login ////
    if( simple_login_usrid != NULL && simple_login_passwd != NULL ) {
      snprintf(header->id, sizeof(header->id), "%s", simple_login_usrid);
      snprintf(header->pwd, sizeof(header->pwd), "%s", simple_login_passwd);
      memcpy( login.id, simple_login_usrid, sizeof(login.id) );
      memcpy( login.passwd, simple_login_passwd, sizeof(login.id) );
    } else {
      return WEBSVR_ERR_RET_AUTH;
    }
    ///////////////////////
  }
  memcpy( packet->data, &login, sizeof(login) );

  packet->packet_len = sizeof(WEBSVR_HEADER) + sizeof(WEBSVR_LOGIN);

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_login_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_LOGIN login;
  qentry_t *req = NULL;

  memset(&login, 0, sizeof(login) );
  memcpy(&login, packet->data, sizeof(WEBSVR_LOGIN) );

  if ( login.id == NULL || login.passwd == NULL ) {
    return WEBSVR_ERR_RET_AUTH;
  }

  req = qcgireq_parse(NULL, 0);

  qcgires_setcookie(req, "usrid", login.id, 0, "/", NULL, false);
  qcgires_setcookie(req, "passwd", login.passwd, 0, "/", NULL, false);

  req->free(req);

#if 0
  if ( _login_file_create(login.id, login.passwd ) == -1 )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
#endif

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_login_proc = {
  .field								=	websvr_login,
  .func_make							=	_websvr_login_make_proc,
  .func_output						=  	_websvr_login_output_proc,
  .func_send							= 	NULL,
  .func_receive						=  	NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_dvr_ledon[] =
{
  {NULL,}
};

gint _websvr_dvr_ledon_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

  if (websvr_make_header(packet, WEBSVR_FIELD_DVR_LEDON, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_dvr_ledon_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_dvr_ledon_proc = {
  .field								=	websvr_dvr_ledon,
  .func_make							=	_websvr_dvr_ledon_make_proc,
  .func_output						=  	_websvr_dvr_ledon_output_proc,
  .func_send							= 	NULL,
  .func_receive						=  	NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_jpeg_image[] =
{
  {"chno", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 	0, 16, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {"q", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 	0, 16, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {NULL,}
};

gint _websvr_get_jpeg_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  JPEG_REQUEST jpg_req;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_JPEG, sizeof(JPEG_REQUEST) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&jpg_req, 0, sizeof(JPEG_REQUEST));
  jpg_req.ch = websvr_get_int(field, "chno");
  jpg_req.q  = websvr_get_int(field, "q");

  memcpy(packet->data, &jpg_req, sizeof(JPEG_REQUEST));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_jpeg_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  char filepath[256];

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(filepath, 0, sizeof(filepath) );
  memcpy(filepath, packet->data, sizeof(filepath) );

  websvr_print_field("filepath", -1, "%s", filepath);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_jpeg_image_proc = {
  .field              =   websvr_get_jpeg_image,
  .func_make          =   _websvr_get_jpeg_make_proc,
  .func_output        =   _websvr_get_jpeg_output_proc,
  .func_send          =   NULL,
  .func_receive       =   NULL,
};




////////////////////////////////////////////////////////////////////////////////

#define RFC1123FMT "%a, %d %b %Y %H:%M:%S GMT"

WEBSVR_FIELD websvr_get_jpeg_raw_field[] =
{
  {"chno", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 	0, 64, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {"q", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 	0, 16, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {NULL,}
};

gint _websvr_get_jpeg_raw_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  JPEG_REQUEST jpg_req;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_JPEG_RAW, sizeof(JPEG_REQUEST) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&jpg_req, 0, sizeof(JPEG_REQUEST));
  jpg_req.ch = websvr_get_int(field, "chno");
  jpg_req.q  = websvr_get_int(field, "q");

  memcpy(packet->data, &jpg_req, sizeof(JPEG_REQUEST));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_jpeg_raw_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  qentry_t *req = NULL;
  int data_size;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  data_size = packet->header.dlen;

  req = qcgireq_parse(NULL, 0);

#if 0
  now = time(NULL);
  strftime(timebuf, sizeof(timebuf), RFC1123FMT, gmtime(&now));
  printf("Date: %s\r\n", timebuf);
#endif

  qcgires_setcontenttype(req, "image/jpeg");
#if 0
  printf("Cache-Control: no-cache\r\n");
  printf("Content-Length: %d\r\n", data_size);
  fflush(stdout);

  /*	lighttpd output example

        HTTP/1.1 200 OK
        Transfer-Encoding: chunked
        Content-Type: image/jpeg
Date: Wed, 28 Oct 2009 11:45:18 GMT
Server: lighttpd/1.4.20....19
Cache-Control: no-cache
*/

#endif
  fwrite(packet->data , data_size, 1, stdout);
  req->free(req);

  return WEBSVR_ERR_RET_SUCCESS_JPG;
}

WEBSVR_PROC websvr_get_jpeg_raw_proc = {
  .field								=	websvr_get_jpeg_raw_field,
  .func_make							=	_websvr_get_jpeg_raw_make_proc,
  .func_output						=  	_websvr_get_jpeg_raw_output_proc,
  .func_send							= 	NULL,
  .func_receive						=  	NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_jpeg_from_stream_field[] =
{
  {"chno", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 	0, 64, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {"q", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 	0, 16, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {"stream", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 	0, 1, 1, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {NULL,}
};

gint _websvr_get_jpeg_from_stream_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  JPEG_REQUEST jpg_req;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_JPEG_FROM_STREAM, sizeof(JPEG_REQUEST) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&jpg_req, 0, sizeof(JPEG_REQUEST));
  jpg_req.ch = websvr_get_int(field, "chno");
  jpg_req.q  = websvr_get_int(field, "q");
  jpg_req.stream = websvr_get_int(field, "stream");

  memcpy(packet->data, &jpg_req, sizeof(JPEG_REQUEST));

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_jpeg_from_stream_proc = {
  .field								=	websvr_get_jpeg_from_stream_field,
  .func_make							=	_websvr_get_jpeg_from_stream_make_proc,
  .func_output						=  	_websvr_get_jpeg_raw_output_proc,
  .func_send							= 	NULL,
  .func_receive						=  	NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_jpeg_raw_from_playback_field[] =
{
  {"ch", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 	0, 63, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {"quality", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 	1, 100, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {"s_time", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 	0, 4102466400, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {"s_msec", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 	0, 1000, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {NULL,}
};

gint _websvr_get_jpeg_raw_from_playback_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  JPEG_REQUEST_FROM_PLAYBACK jpg_req;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_JPEG_RAW_FROM_PLAYBACK, sizeof(JPEG_REQUEST_FROM_PLAYBACK) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&jpg_req, 0, sizeof(JPEG_REQUEST_FROM_PLAYBACK));
  jpg_req.ch = websvr_get_int(field, "ch");
  jpg_req.quality  = websvr_get_int(field, "quality");
  jpg_req.s_time = websvr_get_int(field, "s_time");
  jpg_req.s_msec = websvr_get_int(field, "s_msec");

  memcpy(packet->data, &jpg_req, sizeof(JPEG_REQUEST_FROM_PLAYBACK));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_jpeg_raw_from_playback_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  qentry_t *req = NULL;
  int data_size;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  data_size = packet->header.dlen;

  req = qcgireq_parse(NULL, 0);

#if 0
  now = time(NULL);
  strftime(timebuf, sizeof(timebuf), RFC1123FMT, gmtime(&now));
  printf("Date: %s\r\n", timebuf);
#endif

  qcgires_setcontenttype(req, "image/jpeg");
#if 0
  printf("Cache-Control: no-cache\r\n");
  printf("Content-Length: %d\r\n", data_size);
  fflush(stdout);

  /*	lighttpd output example

        HTTP/1.1 200 OK
        Transfer-Encoding: chunked
        Content-Type: image/jpeg
Date: Wed, 28 Oct 2009 11:45:18 GMT
Server: lighttpd/1.4.20....19
Cache-Control: no-cache
*/

#endif
  fwrite(packet->data , data_size, 1, stdout);
  req->free(req);

  return WEBSVR_ERR_RET_SUCCESS_JPG;
}

WEBSVR_PROC websvr_get_jpeg_raw_from_playback_proc = {
  .field								=	websvr_get_jpeg_raw_from_playback_field,
  .func_make							=	_websvr_get_jpeg_raw_from_playback_make_proc,
  .func_output						=  	_websvr_get_jpeg_raw_from_playback_output_proc,
  .func_send							= 	NULL,
  .func_receive						=  	NULL,
};


////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_jpeg_from_playback_stream_field[] =
{
  {"ch", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 	0, 63, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {"quality", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 	1, 100, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {"s_time", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 	0, 4102466400, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {"s_msec", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 	0, 1000, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {"stream", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 	0, 1, 1, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {NULL,}
};

gint _websvr_get_jpeg_from_playback_stream_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  JPEG_REQUEST_FROM_PLAYBACK jpg_req;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_JPEG_FROM_PLAYBACK_STREAM, sizeof(JPEG_REQUEST_FROM_PLAYBACK) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&jpg_req, 0, sizeof(JPEG_REQUEST_FROM_PLAYBACK));
  jpg_req.ch = websvr_get_int(field, "ch");
  jpg_req.quality  = websvr_get_int(field, "quality");
  jpg_req.s_time = websvr_get_int(field, "s_time");
  jpg_req.s_msec = websvr_get_int(field, "s_msec");
  jpg_req.stream = websvr_get_int(field, "stream");

  memcpy(packet->data, &jpg_req, sizeof(JPEG_REQUEST_FROM_PLAYBACK));

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_jpeg_from_playback_stream_proc = {
  .field								=	websvr_get_jpeg_from_playback_stream_field,
  .func_make							=	_websvr_get_jpeg_from_playback_stream_make_proc,
  .func_output						=  	_websvr_get_jpeg_raw_from_playback_output_proc,
  .func_send							= 	NULL,
  .func_receive						=  	NULL,
};


////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_thumbnail[] =
{
  {"ch", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 	0, 16, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  // {"timestamp", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 	0, 0xffffffff, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {"year",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   1980, 2036, 0, WEBSVR_CHK_BOOLEAN,   0, {0,} ,   0},
  {"month",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 12, 0, WEBSVR_CHK_BOOLEAN,   0, {0,} ,   0},
  {"day",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 31, 0, WEBSVR_CHK_BOOLEAN,   0, {0,} ,   0},
  {"hour",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 24, 0, WEBSVR_CHK_BOOLEAN,   0, {0,} ,   0},
  {"minute",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 60, 0, WEBSVR_CHK_BOOLEAN,   0, {0,} ,   0},
  {"second",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 60, 0, WEBSVR_CHK_BOOLEAN,   0, {0,} ,   0},
  {"dst",       WEBSVR_CHK_POST, WEBSVR_CHK_UINT,   WEBSVR_CHK_OPTIONAL,   0, 1, 0, WEBSVR_CHK_BOOLEAN,   0, {0,} ,   0},
  {NULL,}
};

gint _websvr_get_thumbnail_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  THUMBNAIL_REQUEST thumbnail_req;
  struct tm param_target_time;
  GTimeVal real_target_time;
  guint dst_on = 0;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_THUMBNAIL, sizeof(THUMBNAIL_REQUEST) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&thumbnail_req, 0x00, sizeof(THUMBNAIL_REQUEST));
  memset(&param_target_time, 0x00, sizeof(struct tm));
  memset(&real_target_time, 0x00, sizeof(GTimeVal));

  param_target_time.tm_year = websvr_get_int(field, "year");
  param_target_time.tm_mon = websvr_get_int(field, "month");
  param_target_time.tm_mday = websvr_get_int(field, "day");
  param_target_time.tm_hour = websvr_get_int(field, "hour");
  param_target_time.tm_min = websvr_get_int(field, "minute");
  param_target_time.tm_sec = websvr_get_int(field, "second");

  dst_on = websvr_get_int(field, "dst");

  real_target_time.tv_sec = mktime(&param_target_time);

  if(dst_on) {
    if(_web_datetime_is_dst(real_target_time.tv_sec)) {
      real_target_time.tv_sec -= 3600;
    }
  }

  thumbnail_req.ch = websvr_get_int(field, "ch");
  // thumbnail_req.timestamp = websvr_get_int(field, "timestamp");
  thumbnail_req.timestamp = real_target_time.tv_sec;

  memcpy(packet->data, &thumbnail_req, sizeof(THUMBNAIL_REQUEST));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_thumbnail_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  char filepath[MAX_DATA_SIZE];

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(filepath, 0, sizeof(filepath) );
  memcpy(filepath, packet->data, sizeof(filepath) );

  websvr_print_field("filepath", -1, "%s", filepath);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_thumbnail_proc = {
  .field              =   websvr_get_thumbnail,
  .func_make          =   _websvr_get_thumbnail_make_proc,
  .func_output        =   _websvr_get_thumbnail_output_proc,
  .func_send          =   NULL,
  .func_receive       =   NULL,
};


////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_va_xml_raw_field[] =
{
  {"chno", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,   0, 64, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
  {"ext", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,   0, 1, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
  {NULL,}
};

gint _websvr_get_va_xml_raw_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  XML_REQUEST va_req;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_VAXML_RAW, sizeof(XML_REQUEST) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&va_req, 0, sizeof(XML_REQUEST));
  va_req.ch = websvr_get_int(field, "chno");
  va_req.ext = websvr_get_int(field, "ext");

  memcpy(packet->data, &va_req, sizeof(XML_REQUEST));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_va_xml_raw_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  qentry_t *req = NULL;
  int data_size;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  data_size = packet->header.dlen;

  req = qcgireq_parse(NULL, 0);

#if 0
  now = time(NULL);
  strftime(timebuf, sizeof(timebuf), RFC1123FMT, gmtime(&now));
  printf("Date: %s\r\n", timebuf);
#endif

  qcgires_setcontenttype(req, "text/xml");
#if 0
  printf("Cache-Control: no-cache\r\n");
  printf("Content-Length: %d\r\n", data_size);
  fflush(stdout);

  /*  lighttpd output example

        HTTP/1.1 200 OK
        Transfer-Encoding: chunked
        Content-Type: image/jpeg
Date: Wed, 28 Oct 2009 11:45:18 GMT
Server: lighttpd/1.4.20....19
Cache-Control: no-cache
*/

#endif
  fwrite(packet->data , data_size, 1, stdout);
  req->free(req);

  return WEBSVR_ERR_RET_SUCCESS_VAXML;
}

WEBSVR_PROC websvr_get_va_xml_raw_proc = {
  .field                = websvr_get_va_xml_raw_field,
  .func_make              = _websvr_get_va_xml_raw_make_proc,
  .func_output            =   _websvr_get_va_xml_raw_output_proc,
  .func_send              =   NULL,
  .func_receive           =   NULL,
};


////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_mjpeg_field[] =
{
  {"chno", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,       0, 64, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
  {"q", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,        0, 16, 0, WEBSVR_CHK_CMDCODE,   0, {0,},  0},
  {NULL,}
};

gint _websvr_get_mjpeg_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  JPEG_REQUEST jpg_req;

  if( strstr( proc_name, "mjpeg") == NULL ) {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_JPEG_RAW, sizeof(JPEG_REQUEST) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&jpg_req, 0, sizeof(JPEG_REQUEST));
  jpg_req.ch = websvr_get_int(field, "chno");
  jpg_req.q  = websvr_get_int(field, "q");

  memcpy(packet->data, &jpg_req, sizeof(JPEG_REQUEST));

  return WEBSVR_ERR_RET_SUCCESS;
}

extern int _output_mjpeg_header; // webra_fcgi

gint _websvr_get_mjpeg_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  int data_size;
  int remain, nReadBytes;
  char *data_ptr = NULL;

  if (packet->data == NULL)
  {
    //websvr_err_handler("%s input data error", __FUNCTION__);
    usleep(500*1000);
    return WEBSVR_ERR_RET_SUCCESS_MJPG;
  }

  data_size = packet->header.dlen;

  if( _output_mjpeg_header == 0 )
  {
    //qcgires_setcontenttype(req, "multipart/x-mixed-replace; boundary=myboundary");
    printf("HTTP/1.1 200 OK\r\nContent-type: multipart/x-mixed-replace; boundary=myboundary\r\n\r\n");
    printf("\r\n--myboundary\r\n");
  }

  remain = data_size;
  data_ptr = packet->data;

  printf("Content-Type: image/jpeg\r\nContent-Length: %d\r\n\r\n", remain+2+12+2);
  while(remain > 0)
  {
    nReadBytes = remain > 1024 ? 1024 : remain;
    nReadBytes = fwrite(data_ptr, 1, nReadBytes, stdout);

    if (nReadBytes > 0){
        remain -= nReadBytes;
        data_ptr += nReadBytes;
    }else{
        goto error_ret;
    }
  }
  printf("\r\n--myboundary\r\n");
  usleep(200*1000);

  int pid;
  pid = getpid();
  if(is_wait_file(pid))
  {
    rm_wait_file(pid);
    sleep(5);
  }

  return WEBSVR_ERR_RET_SUCCESS_MJPG;

error_ret:
  return WEBSVR_ERR_RET_STOP_MJPG;
}

WEBSVR_PROC websvr_get_mjpeg_proc = {
  .field                                                        =       websvr_get_mjpeg_field,
  .func_make                                                    =       _websvr_get_mjpeg_make_proc,
  .func_output                                                  =       _websvr_get_mjpeg_output_proc,
  .func_send                                                    =       NULL,
  .func_receive                                                 =       NULL,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_login_passwd[] =
{
  {NULL,}
};

gint _websvr_get_login_passwd_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_LOGIN_PASSWORD, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_login_passwd_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gchar passwd[256];

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(passwd, 0, sizeof(passwd) );
  memcpy(passwd, packet->data, sizeof(passwd) );

  websvr_print_field("login_passwd", -1, "%s", passwd);
  websvr_print_field("login_id", -1, "%s", getenv("REMOTE_USER") );

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_login_passwd_proc = {
  .field								=	websvr_get_login_passwd,
  .func_make							=	_websvr_get_login_passwd_make_proc,
  .func_output						=  	_websvr_get_login_passwd_output_proc,
  .func_send							= 	NULL,
  .func_receive						=  	NULL,
};

//===========================================================
//

/*-----------------------------------------------------------------------------
 *  GET LIVELOG
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_smartlog[] =
{
  {NULL,}
};

gint
_websvr_get_smartlog_make_proc( WEBSVR_INFO *info,
                                WEBSVR_FIELD *field,
                                WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SMARTLOG, sizeof(gint) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint
_websvr_get_smartlog_output_proc( WEBSVR_INFO *info,
                                  WEBSVR_FIELD *field,
                                  WEBSVR_PACKET *packet)
{
  qentry_t *req = NULL;
  int ret;
  char filepath[256] = {0, };

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(filepath, packet->data, sizeof(filepath) );

  req = qcgireq_parse(NULL, 0);
  ret = qcgires_redirect(req, filepath);

  req->free(req);

  if( ret ) {
    return WEBSVR_ERR_RET_SUCCESS;
  } else {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}
WEBSVR_PROC websvr_get_log_smartlog = {
  .field              =   websvr_get_smartlog,
  .func_make          =   _websvr_get_smartlog_make_proc,
  .func_output        =   _websvr_get_smartlog_output_proc,
  .func_send          =   NULL,
  .func_receive       =   NULL,
};

WEBSVR_FIELD websvr_get_nandlog[] =
{
  {NULL,}
};

gint
_websvr_get_nandlog_make_proc(WEBSVR_INFO *info,
                              WEBSVR_FIELD *field,
                              WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_NANDLOG, sizeof(gint) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint
_websvr_get_nandlog_output_proc(WEBSVR_INFO *info,
                                WEBSVR_FIELD *field,
                                WEBSVR_PACKET *packet)
{
  qentry_t *req = NULL;
  int ret;
  char filepath[256] = {0, };

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(filepath, packet->data, sizeof(filepath) );

  req = qcgireq_parse(NULL, 0);
  ret = qcgires_redirect(req, filepath);

  req->free(req);

  if( ret ) {
    return WEBSVR_ERR_RET_SUCCESS;
  } else {
    return WEBSVR_ERR_RET_INTERNAL;
  }
}

WEBSVR_PROC websvr_get_log_nandlog = {
  .field              =   websvr_get_nandlog,
  .func_make          =   _websvr_get_nandlog_make_proc,
  .func_output        =   _websvr_get_nandlog_output_proc,
  .func_send          =   NULL,
  .func_receive       =   NULL,
};

WEBSVR_FIELD websvr_get_log_field[] =
{
  {"menu",WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_ID, 0, {0,}, 0},
  {"p1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 32, 0, WEBSVR_CHK_ID, 0, {0,}, 0},
  {"p2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 32, 0, WEBSVR_CHK_ID, 0, {0,}, 0},
  {"p3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 32, 0, WEBSVR_CHK_ID, 0, {0,}, 0},
  {NULL,}
};

gint
_websvr_get_log_make_proc(WEBSVR_INFO *info,
                          WEBSVR_FIELD *field,
                          WEBSVR_PACKET *packet)
{
  WEBSVR_LOG_REQ logreq;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_LOG, sizeof(logreq) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  snprintf(logreq.menu,   sizeof(logreq.menu), "%s", websvr_get_str(field, "menu") );
  snprintf(logreq.p1,     sizeof(logreq.p1), "%s", websvr_get_str(field, "p1") );
  snprintf(logreq.p2,     sizeof(logreq.p2), "%s", websvr_get_str(field, "p2") );
  snprintf(logreq.p3,     sizeof(logreq.p3), "%s", websvr_get_str(field, "p3") );

  memcpy(packet->data, &logreq, sizeof(logreq));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint
_websvr_get_log_output_proc(WEBSVR_INFO *info,
                            WEBSVR_FIELD *field,
                            WEBSVR_PACKET *packet)
{
  qentry_t *req = NULL;
  int ret;
  char url[256] = {0, };

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(url, packet->data, sizeof(url) );

  req = qcgireq_parse(NULL, 0);
  ret = qcgires_redirect(req, url);

  req->free(req);

  if( ret ) {
    return WEBSVR_ERR_RET_SUCCESS;
  } else {
    return WEBSVR_ERR_RET_INTERNAL;
  }
}

WEBSVR_PROC websvr_get_log = {
  .field              =   websvr_get_log_field,
  .func_make          =   _websvr_get_log_make_proc,
  .func_output        =   _websvr_get_log_output_proc,
  .func_send          =   NULL,
  .func_receive       =   NULL,
};

///////////////////////////////////////////////////////////////////////////
// websvr_get_user_covert
WEBSVR_FIELD websvr_get_user_covert[] =
{
  {NULL,}
};

gint _websvr_get_user_covert_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_USER_COVERT, 0) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_user_covert_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_USR_COVERT_INFO covert;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&covert, 0, sizeof(covert) );
  memcpy(&covert, packet->data, sizeof(covert) );

  websvr_print_field("covert", -1, "%d", covert.covert);
  websvr_print_field("covert_disp", -1, "%d", covert.covert_disp);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_user_covert_proc = {
    .field              =   websvr_get_user_covert,
    .func_make          =   _websvr_get_user_covert_make_proc,
    .func_output        =   _websvr_get_user_covert_output_proc,
    .func_send          =   NULL,
    .func_receive       =   NULL,
  };

//////////////////////////////////////////////////////////////////////////////
// websvr_get_scm_msg
WEBSVR_FIELD websvr_get_scm_msg[] = {
  {"count", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, MAX_SCM_MSG_INDEX + 1, 0, WEBSVR_CHK_BOOLEAN, 0, {0,}, 0},
  {NULL,}
};

gint _websvr_get_scm_msg_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet) {

  WEB_SCM_MSG_LIST msg_list;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SCM_MSG, sizeof(gulong) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&msg_list, 0x00, sizeof(msg_list));

  msg_list.count = websvr_get_int(field, "count");
  memcpy(packet->data, &msg_list, sizeof(WEB_SCM_MSG_LIST));

return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_scm_msg_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet) {

  WEB_SCM_MSG_LIST msg_list;
  int i;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&msg_list, 0, sizeof(msg_list) );
  memcpy(&msg_list, packet->data, sizeof(msg_list) );

  websvr_print_field("count", -1, "%d", msg_list.count);

  for (i = 0; i < msg_list.count; i += 1) {
    websvr_print_field("index_%d", i, "%d", msg_list.msg[i].index);
    websvr_print_field("msgid_%d", i, "%d", msg_list.msg[i].msgid);
    websvr_print_field("param_%d", i, "%d", msg_list.msg[i].param);
    websvr_print_field("dyn_data_%d", i, "%d", msg_list.msg[i].dyn_data);
    websvr_print_field("data_%d", i, "%s", msg_list.msg[i].data);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_scm_msg_proc = {
  .field        = websvr_get_scm_msg,
  .func_make    = _websvr_get_scm_msg_make_proc,
  .func_output  = _websvr_get_scm_msg_output_proc,
  .func_send    = NULL,
  .func_receive = NULL,
};

WEBSVR_FIELD websvr_get_api2_field[] =
{
  {"menu",  WEBSVR_CHK_GET, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,   0, 32, 0, WEBSVR_CHK_CMDCODE, 0, {0,},  0},
  {"p1",    WEBSVR_CHK_GET, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 255, 0, WEBSVR_CHK_CMDCODE, 0, {0,},  0},
  {"p2",    WEBSVR_CHK_GET, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 255, 0, WEBSVR_CHK_CMDCODE, 0, {0,},  0},
  {"p3",    WEBSVR_CHK_GET, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 16, 0, WEBSVR_CHK_CMDCODE, 0, {0,},  0},
  {NULL,}
};

gint _websvr_get_api2_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  API2_REQUEST api2_req = {0, };

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_API2, sizeof(API2_REQUEST) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&api2_req, 0, sizeof(API2_REQUEST));
  snprintf(api2_req.menu, sizeof(api2_req.menu), "%s", websvr_get_str(field, "menu"));
  api2_req.p1  = websvr_get_int(field, "p1");
  api2_req.p2  = websvr_get_int(field, "p2");
  snprintf(api2_req.p3, sizeof(api2_req.p3), "%s", websvr_get_str(field, "p3"));
  memcpy(packet->data, &api2_req, sizeof(API2_REQUEST));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_api2_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  qentry_t *req = NULL;

  int data_size;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  data_size = packet->header.dlen;

  req = qcgireq_parse(NULL, 0);

  //if( packet->header.output_mode )
  qcgires_setcontenttype(req, "application/json");

  fwrite(packet->data , data_size, 1, stdout);
  req->free(req);

  return WEBSVR_ERR_RET_SUCCESS_JPG;
}

WEBSVR_PROC websvr_get_api2_proc = {
  .field = websvr_get_api2_field,
  .func_make = _websvr_get_api2_make_proc,
  .func_output =   _websvr_get_api2_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

WEBSVR_PROC websvr_set_api2_proc = {
  .field = websvr_get_api2_field,
  .func_make = _websvr_get_api2_make_proc,
  .func_output =   _websvr_get_api2_output_proc,
  .func_send =  NULL,
  .func_receive =   NULL,
};

WEBSVR_FIELD websvr_get_html_out_field[] =
{
  {"path", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 1024, 0, WEBSVR_CHK_ID, 0, {0,}, 0},
  {NULL,}
};

gint
_websvr_get_html_out_make_proc(WEBSVR_INFO *info,
                          WEBSVR_FIELD *field,
                          WEBSVR_PACKET *packet)
{
  gchar *path = websvr_get_str(field, "path");

  if( path == NULL ) {
    return WEBSVR_ERR_RET_AUTH;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

char *replace_str(const char *str, const char *old, const char *new)
{
  char *ret, *r;
  const char *p, *q;
  size_t oldlen = strlen(old);
  size_t count, retlen, newlen = strlen(new);

  if (oldlen != newlen) {
    for (count = 0, p = str; (q = strstr(p, old)) != NULL; p = q + oldlen)
      count++;
    /* this is undefined if p - str > PTRDIFF_MAX */
    retlen = p - str + strlen(p) + count * (newlen - oldlen);
  } else
    retlen = strlen(str);

  if ((ret = malloc(retlen + 1)) == NULL)
    return NULL;

  for (r = ret, p = str; (q = strstr(p, old)) != NULL; p = q + oldlen) {
    /* this is undefined if q - p > PTRDIFF_MAX */
    ptrdiff_t l = q - p;
    memcpy(r, p, l);
    r += l;
    memcpy(r, new, newlen);
    r += newlen;
  }
  strcpy(r, p);

  return ret;
}

#define PATH_PREFIX "/NFDVR/webra/htdocs"
#define FILE_SZ_MAX 1000000000

gint
_websvr_get_html_out_output_proc(WEBSVR_INFO *info,
                            WEBSVR_FIELD *field,
                            WEBSVR_PACKET *packet)
{
  FILE *fp;
  qentry_t *req = NULL;
  char *buffer;
  int filesz;

  gchar *path = websvr_get_str(field, "path");
  gchar *realpath = g_strdup_printf("%s/%s", PATH_PREFIX, path);

  if( path != NULL ) {
    req = qcgireq_parse(NULL, 0);

    if( strstr(path, ".jpg") != NULL ) {
      qcgires_setcontenttype(req, "image/jpeg");
    } else if( strstr(path, ".gif") != NULL ) {
      qcgires_setcontenttype(req, "image/gif");
    } else if( strstr(path, ".js") != NULL ) {
      qcgires_setcontenttype(req, "text/javascript");
    } else if( strstr(path, ".css") != NULL ) {
      qcgires_setcontenttype(req, "text/css");
    } else {
      qcgires_setcontenttype(req, "text/html");
    }

    fp = fopen(realpath, "r");

    if( fp != NULL ) {
      fseek(fp, 0L, SEEK_END);
      filesz = ftell(fp);

      if( filesz > FILE_SZ_MAX ) {
        fclose(fp);
        req->free(req);

        return WEBSVR_ERR_RET_INTERNAL;
      }

      fseek(fp, 0L, SEEK_SET);

      buffer = (char *)malloc( filesz + 1 );
      memset(buffer, 0, filesz + 1);
      size_t n = fread(buffer, 1, filesz, fp);

      fclose(fp);

      char *fcgitofind = "cgi-bin/webra_fcgi.fcgi";
      char *fcgitosubs = "app.fcgi";

      if( strstr(buffer, fcgitofind) != NULL ) {
        char *fcgi = replace_str(buffer, fcgitofind, fcgitosubs);

        fwrite((void*)fcgi, 1, strlen(fcgi), stdout);
        free(fcgi);
      } else {
        if ( n > 0 ) {
          fwrite((void*)buffer, 1, filesz, stdout);
        }
      }

      free(buffer);

    }

    req->free(req);

    return WEBSVR_ERR_RET_SUCCESS_HTMLOUT;
  }

  return WEBSVR_ERR_RET_INTERNAL;
}

gint
_websvr_get_html_out_dummy(WEBSVR_INFO *info,
                            WEBSVR_FIELD *field,
                            WEBSVR_PACKET *packet)
{
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_html_out = {
  .field              =   websvr_get_html_out_field,
  .func_make          =   _websvr_get_html_out_make_proc,
  .func_output        =   _websvr_get_html_out_output_proc,
  .func_send          =   _websvr_get_html_out_dummy,
  .func_receive       =   _websvr_get_html_out_dummy,
};

////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_get_renewcheck[] =
{
  {NULL,}
};

gint _websvr_get_renewcheck_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_RENEWCHECK, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_renewcheck_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_renewcheck_proc = {
  .field                = websvr_get_renewcheck,
  .func_make              = _websvr_get_renewcheck_make_proc,
  .func_output            =   _websvr_get_renewcheck_output_proc,
  .func_send              =   NULL,
  .func_receive           =   NULL,
};
////////////////////////////////////////////////////////////////////////////////
/////////    Sequrinet.factory_enabled
////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_sequrinet_fact_enabled[] =
{
  {"on", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
  {"check", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  0, {0,} ,   0},
  {NULL,}
};

gint _websvr_set_sequrinet_fact_enabled_make_proc(
  WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  guint on;

  if ( websvr_make_header(
      packet, WEBSVR_FIELD_SET_SEQURINET_ENABLED, sizeof(guint) )
        != WEBSVR_ERR_RET_SUCCESS )  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  on = websvr_get_int(field, "on");

  if( websvr_get_int(field, "check") == 1 ) {
    on = 100;
  } else {
    on = websvr_get_int(field, "on");
  }

  memcpy( packet->data, &on, sizeof(guint) );

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_sequrinet_fact_enabled_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  gboolean status;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&status, 0, sizeof(status) );
  memcpy(&status, packet->data, sizeof(status) );

  websvr_print_field("on", -1, "%d", status);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_sequrinet_fact_enabled_proc = {
  .field                = websvr_set_sequrinet_fact_enabled,
  .func_make              = _websvr_set_sequrinet_fact_enabled_make_proc,
  .func_output            =   _websvr_set_sequrinet_fact_enabled_output_proc,
  .func_send              =   NULL,
  .func_receive           =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_video_status[] =
{
  {NULL,}
};

gint _websvr_get_video_status_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_VIDEO_STATUS, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_video_status_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_VIDEO_STATUS status;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&status, 0, sizeof(WEBSVR_VIDEO_STATUS) );
  memcpy(&status, packet->data, sizeof(WEBSVR_VIDEO_STATUS) );

  websvr_print_field("act_vloss", -1, "%s", status.act_vloss);
  websvr_print_field("act_novideo", -1, "%s", status.act_novideo);
  websvr_print_field("act_vid_valid", -1, "%s", status.act_vid_valid);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_video_status_proc = {
  .field                = websvr_get_video_status,
  .func_make              = _websvr_get_video_status_make_proc,
  .func_output            =   _websvr_get_video_status_output_proc,
  .func_send              =   NULL,
  .func_receive           =   NULL,
};
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_display[] =
{
  {"division_mode", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
  {"channel_mapping", WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL,  0, 38, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
  {NULL,}
};

gint _websvr_set_display_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	WEBSVR_SET_DISPLAY display;
	if (websvr_make_header(packet, WEBSVR_FIELD_SET_DISPLAY, sizeof(WEBSVR_SET_DISPLAY) ) != WEBSVR_ERR_RET_SUCCESS )
	{
		return WEBSVR_ERR_RET_INTERNAL;
	}

	memset(&display, 0, sizeof(WEBSVR_SET_DISPLAY));

	strncpy(display.division_mode, websvr_get_str(field, "division_mode"), sizeof(display.division_mode));
	strncpy(display.channel_mapping, websvr_get_str(field, "channel_mapping"), sizeof(display.channel_mapping));
	memcpy(packet->data, &display, sizeof(WEBSVR_SET_DISPLAY));
	
	return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_display_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_SET_DISPLAY display;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }
   memset(&display, 0x00, sizeof(WEBSVR_SET_DISPLAY));
   memcpy(&display, packet->data, sizeof(WEBSVR_SET_DISPLAY));

  if(display.result == WEBSVR_ERR_RET_PARAMETER)
  {
  	return WEBSVR_ERR_RET_PARAMETER;
  }
  else if(display.result == WEBSVR_ERR_RET_NOT_DISPLAY_LIVE)
  {
  	return WEBSVR_ERR_RET_NOT_DISPLAY_LIVE;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_display_proc = {
  .field                = websvr_set_display,
  .func_make              = _websvr_set_display_make_proc,
  .func_output            =   _websvr_set_display_output_proc,
  .func_send              =   NULL,
  .func_receive           =   NULL,
};

#if WEB_SUPPORT_AI == 1
WEBSVR_FIELD _websvr_get_setup_ai_field[] =
{
  {"chno", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 	0, 64, 0, WEBSVR_CHK_CMDCODE, 	0, {0,},  0},
  {NULL,}
};

gint _websvr_get_setup_ai_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  int ch = 0;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SETUP_AI, sizeof(int) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  
  ch = websvr_get_int(field, "chno");

  memcpy(packet->data, &ch, sizeof(int));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_setup_ai_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	WEBSVR_SETUP_AI_DATA ai_setup;
	gint data_size, i = 0;;
	char buff[32];

	if (packet->data == NULL)
	{
		websvr_err_handler("%s input data error", __FUNCTION__);
		return WEBSVR_ERR_RET_INTERNAL;
	}

	memset(&ai_setup, 0x00, sizeof(WEBSVR_SETUP_AI_DATA));
	memcpy(&ai_setup, packet->data, sizeof(WEBSVR_SETUP_AI_DATA));

	if ( ai_setup.rule_cnt == 0 )
	{
		websvr_print_field("rule_cnt", -1, "%d", 0);
	}
	else
	{
		websvr_print_field("rule_cnt", -1, "%d", ai_setup.rule_cnt);
		
		for ( i = 0; i < ai_setup.rule_cnt; i++ )
		{
			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff) - 1, "rule%d_name", i);
			websvr_print_field(buff, -1, "%s", ai_setup.rule_name[i]);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff) - 1, "rule%d_type", i);
			websvr_print_field(buff, -1, "%d", ai_setup.rule_type[i]);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff) - 1, "rule%d_point_cnt", i);
			websvr_print_field(buff, -1, "%d", ai_setup.rule_point_cnt[i]);

			memset(buff, 0x00, sizeof(buff));
			snprintf(buff, sizeof(buff) - 1, "rule%d_point_coordinates", i);
			websvr_print_field(buff, -1, "%s", ai_setup.rule_point_coordinates[i]);
		
			// CLASSIC VA or AI CAM or AI Box
			if ( ai_setup.ai_type == 0 || ai_setup.ai_type == 2 )
			{
				// line or area
				if ( ai_setup.rule_type[i] == 0 || ai_setup.rule_type[i] == 1 )
				{
					memset(buff, 0x00, sizeof(buff));
					snprintf(buff, sizeof(buff) - 1, "rule%d_id", i);
					websvr_print_field(buff, -1, "%d", ai_setup.rule_id[i]);

					memset(buff, 0x00, sizeof(buff));
					snprintf(buff, sizeof(buff) - 1, "rule%d_event_type", i);
					websvr_print_field(buff, -1, "%d", ai_setup.rule_evt_type[i]);

					if ( ai_setup.rule_type[i] == 1 )
					{
						// area
						memset(buff, 0x00, sizeof(buff));
						snprintf(buff, sizeof(buff) - 1, "rule%d_time_threshold", i);
						websvr_print_field(buff, -1, "%s", ai_setup.rule_time_threshold[i]);
					}
				}
				// counter
				if ( ai_setup.rule_type[i] == 2 )
				{
					memset(buff, 0x00, sizeof(buff));
					snprintf(buff, sizeof(buff) - 1, "rule%d_counter_con_id", i);
					websvr_print_field(buff, -1, "%s", ai_setup.rule_con_counter_id[i]);

					memset(buff, 0x00, sizeof(buff));
					snprintf(buff, sizeof(buff) - 1, "rule%d_counter_evt_value", i);
					websvr_print_field(buff, -1, "%d", ai_setup.rule_counter_evt_value[i]);

					memset(buff, 0x00, sizeof(buff));
					snprintf(buff, sizeof(buff) - 1, "rule%d_counter_reset", i);
					websvr_print_field(buff, -1, "%d", ai_setup.rule_counter_reset[i]);
				}
			}
			// Built in VA
			if ( ai_setup.ai_type == 1 )
			{
				memset(buff, 0x00, sizeof(buff));
				snprintf(buff, sizeof(buff) - 1, "rule%d_detection_type", i);
				websvr_print_field(buff, -1, "%s", ai_setup.rule_detection_type[i]);

				memset(buff, 0x00, sizeof(buff));
				snprintf(buff, sizeof(buff) - 1, "rule%d_ignoring_interval", i);
				websvr_print_field(buff, -1, "%d", ai_setup.rule_ignoring_interval[i]);

				if ( ai_setup.rule_type[i] == 1 )
				{
					// only ipz
					memset(buff, 0x00, sizeof(buff));
					snprintf(buff, sizeof(buff) - 1, "rule%d_parking_time", i);
					websvr_print_field(buff, -1, "%d", ai_setup.rule_parking_time[i]);
				}
			}
		}
	}

	
  
	/*
	websvr_print_field("log_count", -1, "%d", event_va_result.log_count);
	websvr_print_field("next_logid", -1, "%s", event_va_result.next_logid);

	for(index_for_loop=0; index_for_loop<event_va_result.log_count; index_for_loop++) {
		memset(buffer_for_print, 0x00, sizeof(buffer_for_print));
		snprintf(buffer_for_print, sizeof(buffer_for_print), "log_ch%d", index_for_loop);
		websvr_print_field(buffer_for_print, -1, "%d", event_va_result.log_ch[index_for_loop]);

		memset(buffer_for_print, 0x00, sizeof(buffer_for_print));
		snprintf(buffer_for_print, sizeof(buffer_for_print), "encode_data%d", index_for_loop);
		websvr_print_field(buffer_for_print, -1, "%s", event_va_result.encode_data[index_for_loop]);
	}
	*/
	return WEBSVR_ERR_RET_SUCCESS;
} 

WEBSVR_PROC websvr_get_setup_ai_proc = {
  .field                =  _websvr_get_setup_ai_field,
  .func_make              =  _websvr_get_setup_ai_make_proc,
  .func_output            =    _websvr_get_setup_ai_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
}; 


/////////////////////////////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD _websvr_search_ai_event_list_field[] =
{
  {NULL,}
};

gint _websvr_search_ai_event_list_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SEARCH_AI_EVENT_LIST, 0) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_search_ai_event_list_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_AI_EVENT_LIST event_list;

	if (packet->data == NULL)
	{
		websvr_err_handler("%s input data error", __FUNCTION__);
		return WEBSVR_ERR_RET_INTERNAL;
	}

	memcpy(&event_list, packet->data, sizeof(WEBSVR_AI_EVENT_LIST));

#if WEBRA_AI_SYNC_VERSION_INT == 102
  websvr_print_field("search_event_list", -1, "%s", event_list.generic_event_list);
#else
  if(event_list.generic_event_list != NULL) {
    if(strlen(event_list.generic_event_list) == 0) {
      websvr_print_field("search_event_list", -1, "%s", event_list.built_in_event_list);
    }
    else {
      websvr_print_field("search_event_list", -1, "%s,%s", event_list.built_in_event_list, event_list.generic_event_list);
    }
  }
  
  websvr_print_field("search_built_in_event", -1, "%s", event_list.built_in_event_list);
	websvr_print_field("search_legacy_event", -1, "%s", event_list.legacy_event_list);
  websvr_print_field("search_ai_box_event", -1, "%s", event_list.generic_event_list);
#endif

	return WEBSVR_ERR_RET_SUCCESS;
} 

WEBSVR_PROC websvr_get_search_ai_event_list_proc = {
  .field                =  _websvr_search_ai_event_list_field,
  .func_make              =  _websvr_search_ai_event_list_make_proc,
  .func_output            =    _websvr_search_ai_event_list_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
};


/////////////////////////////////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD _websvr_get_search_filter_list_field[] =
{
  {NULL,}
};

gint _websvr_get_search_filter_list_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_SEARCH_FILTER_LIST, 0) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_search_filter_list_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	if (packet->data == NULL)
	{
		websvr_err_handler("%s input data error", __FUNCTION__);
		return WEBSVR_ERR_RET_INTERNAL;
	}
  
  websvr_print_field("instruction_detection_filter_list", -1, "%s", "person,car,bike");
	websvr_print_field("illegal_parking_filter_list", -1, "%s", "car,bike");

	return WEBSVR_ERR_RET_SUCCESS;
} 

WEBSVR_PROC websvr_get_search_filter_list_proc = {
  .field                =  _websvr_get_search_filter_list_field,
  .func_make              =  _websvr_get_search_filter_list_make_proc,
  .func_output            =    _websvr_get_search_filter_list_output_proc,
  .func_send              =   NULL,
  .func_receive            =    NULL,
};

#endif
//////////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_ai_image_noti[] =
{
 /* {"description", 		WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 	0, 64, 0, WEBSVR_CHK_ID, 	  	0, {0,},  0}, */
 /* {"image_data", 		WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 	0, 100000, 0, WEBSVR_CHK_ID, 	  	0, {0,},  0}, */
  {NULL,}
};

gint _websvr_set_ai_image_noti_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  // WEBSVR_AI_DETECT_IMAGE data;
  
  // if (websvr_make_header(packet, WEBSVR_FIELD_SET_AI_DETECT_IMAGE, sizeof(WEBSVR_AI_DETECT_IMAGE) ) != WEBSVR_ERR_RET_SUCCESS )
  // {
  //   return WEBSVR_ERR_RET_INTERNAL;
  // }

  
  // memset(&data, 0x00, sizeof(WEBSVR_AI_DETECT_IMAGE));
#if 0
  qentry_t *req = qcgireq_parse(NULL, Q_CGI_ALL);
  GString* param_string;
  gchar param_temp[MAX_LENGTH];
  int content_length = strtol(getenv("CONTENT_LENGTH"), NULL, 10);
  int count_length = 0;

  if( req == NULL ) {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  param_string = g_string_new(NULL);
  param_string = g_string_erase(param_string, 0, -1);
      
  while(content_length > count_length) {
    FCGI_fgets(param_temp, MAX_LENGTH, FCGI_stdin);
    count_length += strlen(param_temp);
    g_string_append_printf(param_string, "%s", param_temp);
  }

  if(req != NULL) {
    req->free(req);
    req = NULL;
  }

  cJSON *temp = cJSON_Parse(param_string->str);
  cJSON *caption = NULL;
  cJSON *title = NULL;
  cJSON *description = NULL;
  cJSON *metadata = NULL;
  cJSON *image_data = NULL;
  cJSON *ch = NULL;
  cJSON *timestamp = NULL;

  if (temp != NULL) {
    caption = cJSON_GetObjectItem(temp, "caption");
    title = cJSON_GetObjectItem(temp, "title");
    description = cJSON_GetObjectItem(temp, "description");
    metadata = cJSON_GetObjectItem(temp, "metadata");
    image_data = cJSON_GetObjectItem(temp, "image_data");
    ch = cJSON_GetObjectItem(temp, "ch");
    timestamp = cJSON_GetObjectItem(temp, "timestamp");
  }

  if(caption == NULL || title == NULL || description == NULL) {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  snprintf(data.caption, sizeof(data.caption), "%s", caption->valuestring);
  snprintf(data.title, sizeof(data.title), "%s", title->valuestring);
  snprintf(data.description, sizeof(data.description), "%s", description->valuestring);
  data.ch = ch->valueint;
  

  if(metadata != NULL) {
  	snprintf(data.metadata, sizeof(data.metadata), "%s", metadata->valuestring);
  }

  if(image_data != NULL) {
  	snprintf(data.data, sizeof(data.data), "%s", image_data->valuestring);
  }

  if(timestamp != NULL) {
    data.timestamp = (unsigned int)ch->valueint;
  }

  if(strlen(data.caption) == 0 || strlen(data.title) == 0
     || strlen(data.description) == 0 || strlen(data.data) >= 600000){
    cJSON_Delete(temp);

    g_string_free(param_string, true);
    param_string = NULL;
    
    return WEBSVR_ERR_RET_INTERNAL;
  }

  cJSON_Delete(temp);

  g_string_free(param_string, true);
  param_string = NULL;

#endif
  //memcpy(packet->data, 0x00, sizeof(packet->data));
  // memcpy(packet->data, &data, sizeof(WEBSVR_AI_DETECT_IMAGE));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_ai_image_noti_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (packet->data == NULL)
	{
		websvr_err_handler("%s input data error", __FUNCTION__);
		return WEBSVR_ERR_RET_INTERNAL;
	}
  
  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_ai_image_noti_send_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  int ret = 0;

  size_t header_length = 0;
  size_t data_length = 0;

  websvr_err_handler("%s IN", __FUNCTION__);

  header_length = sizeof(WEBSVR_HEADER);
  data_length = packet->header.dlen;

  packet->header.dlen = htonl(packet->header.dlen);

  packet->header.output_mode = 0;//_outpute_mode;

  websvr_err_handler("%s code[%d] header[%d] data[%d]", __FUNCTION__, packet->header.code, header_length, data_length);
  while(1)
  {
    ret = write( info->clnt_sock, &packet->header, header_length );
    if ( ret == -1 )
      {
        if ( errno == EINTR )
          {
            continue;
          }

        websvr_err_handler("%s header write error fd[%d] %d(%s)",
                           __FUNCTION__, info->clnt_sock, errno, strerror(errno));

        //_websvr_close_socket(info);
        {
          if (info->clnt_sock != -1)
            {
              close(info->clnt_sock);
            }

          info->clnt_sock = -1;
          info->net_reset = 1;

          memset(&info->select_val, 0, sizeof(info->select_val) );

          if ( info->req_post )
            {
              info->req_post->free(info->req_post);
              info->req_post = NULL;
            }

          if ( info->req_get )
            {
              info->req_get->free(info->req_get);
              info->req_get = NULL;
            }

          if ( info->req_cookie )
            {
              info->req_cookie->free(info->req_cookie);
              info->req_cookie = NULL;
            }
      }
      return WEBSVR_ERR_RET_SEND;
    }

    header_length -= ret;
    if (header_length == 0)
    {
      break;
    }
    continue;
  }

  while(1)
  {
    ret = write( info->clnt_sock, packet->data, data_length );
    if ( ret == -1 )
    {
      if ( errno == EINTR )
      {
        continue;
      }

      websvr_err_handler("%s data write error fd[%d] %d(%s)",
          __FUNCTION__, info->clnt_sock, errno, strerror(errno));

      //_websvr_close_socket(info);
      {
        if (info->clnt_sock != -1)
          {
            close(info->clnt_sock);
          }

        info->clnt_sock = -1;
        info->net_reset = 1;

        memset(&info->select_val, 0, sizeof(info->select_val) );

        if ( info->req_post )
          {
            info->req_post->free(info->req_post);
            info->req_post = NULL;
          }

        if ( info->req_get )
          {
            info->req_get->free(info->req_get);
            info->req_get = NULL;
          }

        if ( info->req_cookie )
          {
            info->req_cookie->free(info->req_cookie);
            info->req_cookie = NULL;
          }
      }
      return WEBSVR_ERR_RET_SEND;
    }

    data_length -= ret;
    if (data_length == 0)
    {
      break;
    }
    continue;

  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_ai_image_noti_proc = {
  .field								=	websvr_set_ai_image_noti,
  .func_make							=	_websvr_set_ai_image_noti_make_proc,
  .func_output						=  	_websvr_set_ai_image_noti_output_proc,
  .func_send							= 	_websvr_set_ai_image_noti_send_proc,
  .func_receive						=  	NULL,
};

////////////////////////////////////////////////////////////////////////////////
