#include "webra_fcgi.h"
#include <sys/stat.h>

static char * login_file = "/usr/local/lighttpd/logs/.htaccess";

static gint _get_login_data(WEBSVR_LOGIN* login);
static int 	_login_file_create(char *id, char *passwd);

extern char *proc_name;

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

gint websvr_make_header(WEBSVR_PACKET *packet, gint code, guint data_size)
{
  WEBSVR_HEADER *header;
  WEBSVR_LOGIN login;

  header = &packet->header;

  memset(&login, 0, sizeof(WEBSVR_LOGIN) );

  //log_message("code[%d] header_len[%d] header->dlen[%d]", code, sizeof(WEBSVR_HEADER), data_size);

  header->type = WEBSVR_PROTOCOL_REQUEST;
  header->code = code;
  header->dlen = data_size;
  snprintf(header->id, sizeof(header->id), "%s", getenv("REMOTE_USER"));
  snprintf(header->ipaddr, sizeof(header->ipaddr), "%s", getenv("REMOTE_ADDR"));

  packet->packet_len = sizeof(WEBSVR_HEADER) + header->dlen;

  return WEBSVR_ERR_RET_SUCCESS;
}

static gint _get_login_data(WEBSVR_LOGIN* login)
{
  char *buff;
  char token[] = ".";
  char *id;
  char *pwd;
  char *rbuf;

  if ( !qfile_exist(login_file) )
  {
    websvr_err_handler("Login Please....");
    return WEBSVR_ERR_RET_INTERNAL;
  }

  buff = (char *)qfile_load(login_file, NULL );

  if (buff == NULL)
  {
    websvr_err_handler("Login Please....");
    return WEBSVR_ERR_RET_INTERNAL;
  }

  id = strtok_r(buff, token, &rbuf);
  pwd= strtok_r(NULL, token, &rbuf);

  if (id == NULL || pwd == NULL)
  {
    websvr_err_handler("Login Please....");
    free(buff);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(login->id, id, sizeof(login->id));
  memcpy(login->passwd, pwd, sizeof(login->passwd));;

  free(buff);
  return WEBSVR_ERR_RET_SUCCESS;


}

static int _login_file_create(char *id, char *passwd)
{
  char buff[128];

  if (id == NULL || passwd == NULL)
  {
    websvr_err_handler("%s id == NULL || passwd == NULL", __FUNCTION__);
    return -1;
  }

  memset(buff, 0, sizeof(buff));
  snprintf(buff, sizeof(buff),"%s.%s", id, passwd);

  if (qfile_save(login_file, (void*)buff, sizeof(buff), false) == -1 )
  {
    websvr_err_handler("%s id[%s] qfile_save() error", __FUNCTION__, id);
    return -1;
  }

  return 1;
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
  {"id", 		WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 	0, 32, 0, WEBSVR_CHK_ID, 	  	NULL, {0,},  0},
  {"passwd", 	WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 	0, 32, 0, WEBSVR_CHK_PASSWD,  	NULL, {0,},  0},
  {"ipaddr", 	WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 	0, 32, 0, WEBSVR_CHK_IPADDRESS, NULL, {0,},  0},
  {"ipver", 	WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 4, 16, 0, WEBSVR_CHK_IPVER, 	NULL, {0,},  0},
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

  memcpy( login.id, websvr_get_str(field, "id"), sizeof(login.id) );
  memcpy( login.passwd, websvr_get_str(field, "passwd"), sizeof(login.id) );
  memcpy( packet->data, &login, sizeof(login) );

  packet->packet_len = sizeof(WEBSVR_HEADER) + header->dlen;

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_login_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_LOGIN login;

  memset(&login, 0, sizeof(login) );
  memcpy(&login, packet->data, sizeof(WEBSVR_LOGIN) );

  if ( _login_file_create(login.id, login.passwd ) == -1 )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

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
  {"chno", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 	0, 16, 0, WEBSVR_CHK_CMDCODE, 	NULL, {0,},  0},
  {"q", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 	0, 16, 0, WEBSVR_CHK_CMDCODE, 	NULL, {0,},  0},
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

WEBSVR_FIELD websvr_get_jpeg_raw_field[] =
{
  {"chno", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 	0, 16, 0, WEBSVR_CHK_CMDCODE, 	NULL, {0,},  0},
  {"q", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 	0, 16, 0, WEBSVR_CHK_CMDCODE, 	NULL, {0,},  0},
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


#define RFC1123FMT "%a, %d %b %Y %H:%M:%S GMT"

gint _websvr_get_jpeg_raw_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  qentry_t *req = NULL;
  int data_size;
  time_t now;
  char timebuf[128];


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

WEBSVR_FIELD websvr_get_mjpeg_field[] =
{
  {"chno", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,       0, 16, 0, WEBSVR_CHK_CMDCODE,   NULL, {0,},  0},
  {"q", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,        0, 16, 0, WEBSVR_CHK_CMDCODE,   NULL, {0,},  0},
  {NULL,}
};

gint _websvr_get_mjpeg_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  JPEG_REQUEST jpg_req;

  if( strstr( proc_name, "mjpeg") == NULL ) {
    log_message("%s this is not process of mjpeg", proc_name);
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
  qentry_t *req = NULL;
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

  //req = qcgireq_parse(NULL, 0);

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

  //req->free(req);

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
  gint ch;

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
  int data_size;
  int ret;
  char timebuf[128];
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
  gint ch;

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
  int data_size;
  int ret;
  char timebuf[128];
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
  {"menu",WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_OPTIONAL, 0, 32, 0, WEBSVR_CHK_ID, NULL, {0,}, 0},
  {"p1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 32, 0, WEBSVR_CHK_ID, NULL, {0,}, 0},
  {"p2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 32, 0, WEBSVR_CHK_ID, NULL, {0,}, 0},
  {"p3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR, WEBSVR_CHK_N_OPTIONAL, 0, 32, 0, WEBSVR_CHK_ID, NULL, {0,}, 0},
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

  //log_message("%s : menu[%s] p1[%s] p2[%s] p3[%s]\n", __func__, logreq.menu, logreq.p1, logreq.p2, logreq.p3);

  memcpy(packet->data, &logreq, sizeof(logreq));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint
_websvr_get_log_output_proc(WEBSVR_INFO *info,
                            WEBSVR_FIELD *field,
                            WEBSVR_PACKET *packet)
{
  qentry_t *req = NULL;
  int data_size;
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
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_USER_COVERT, sizeof(gulong) ) != WEBSVR_ERR_RET_SUCCESS )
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
  {"count", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL, 0, MAX_SCM_MSG_INDEX + 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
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
  {"menu",  WEBSVR_CHK_GET, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,   0, 32, 0, WEBSVR_CHK_CMDCODE, NULL, {0,},  0},
  {"p1",    WEBSVR_CHK_GET, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 255, 0, WEBSVR_CHK_CMDCODE, NULL, {0,},  0},
  {"p2",    WEBSVR_CHK_GET, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL, 0, 255, 0, WEBSVR_CHK_CMDCODE, NULL, {0,},  0},
  {"p3",    WEBSVR_CHK_GET, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL, 0, 16, 0, WEBSVR_CHK_CMDCODE, NULL, {0,},  0},
  {NULL,}
};

gint _websvr_get_api2_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  API2_REQUEST api2_req;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_API2, sizeof(API2_REQUEST) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&api2_req, 0, sizeof(API2_REQUEST));
  strncpy(api2_req.menu, websvr_get_str(field, "menu"), sizeof(api2_req.menu));;

  api2_req.p1  = websvr_get_int(field, "p1");
  api2_req.p2  = websvr_get_int(field, "p2");
  strncpy(api2_req.p3, websvr_get_str(field, "p3"), sizeof(api2_req.p3));

  memcpy(packet->data, &api2_req, sizeof(API2_REQUEST));

  return WEBSVR_ERR_RET_SUCCESS;
}


gint _websvr_get_api2_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  qentry_t *req = NULL;
  API2_REQUEST api2_req;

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

