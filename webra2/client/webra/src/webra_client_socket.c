#include "webra_client_socket.h"

static gint _client_socket;
static struct sockaddr_un _server_addr;

static gint webra_client_socket_open(void);
static gint webra_client_socket_connect(void);
static gboolean webra_client_socket_send(GString*);
static guint webra_client_socket_recv(GString*);

////////////////////////////////////////////////////////////////////////////////
// functions
  gint
webra_client_socket_init()
{
  memset(&_server_addr, 0, sizeof(struct sockaddr_un));
  _server_addr.sun_family = AF_UNIX;
  strcpy(_server_addr.sun_path,  WEBRA_SERVER_FILE_SOCKET);
  // _server_addr.sin_port = htons(WEBRA_SERVER_PORT);
  // _server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  return TRUE;
}

  gboolean
webra_client_socket_main(GString* buffer)
{
  gboolean ret = FALSE;

  _client_socket = webra_client_socket_open();
  webra_client_socket_connect();

  webra_client_socket_send(buffer);
  buffer = g_string_erase(buffer, 0, -1);
  ret = webra_client_socket_recv(buffer);

  webra_client_socket_close();

  if (ret > 0) {
    return FALSE;
  } else {
    return TRUE;
  }
}

  gint
webra_client_socket_close(void)
{
  close(_client_socket);
  return TRUE;
}

  gint
webra_client_socket_destory(void)
{
//__FUNC_IN__;
  memset(&_client_socket, 0x00, sizeof(_client_socket));
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
// static functions
  static gint
webra_client_socket_open(void)
{
  gint ret;

  ret = socket( PF_FILE, SOCK_STREAM, 0 );

  if (ret == -1) {
    zlog_error(webra_log_get_client_zc(),"socket 생성 실패");
  } else {
    zlog_trace(webra_log_get_client_zc(),"socket 생성 => %d", ret);
  }

  return ret;
}

  static gint
webra_client_socket_connect(void)
{
  gint ret;

  ret = connect(_client_socket, (struct sockaddr*)&_server_addr, sizeof(struct sockaddr_un));

  if (ret == -1) {
    zlog_error(webra_log_get_client_zc(), "client connect error!");
  } else {
    zlog_trace(webra_log_get_client_zc(),"client connect => %d", ret);
  }

  return ret;
}

  static gboolean
webra_client_socket_make_header(WEBRA_PACKET_HEADER* header, GString* send_buff)
{
  memset(header, 0x00, sizeof(WEBRA_PACKET_HEADER));
  header->length = send_buff->len;
  header->ipver = 4;

  if ((gchar *)getenv("REMOTE_ADDR") != NULL) {
    g_stpcpy (header->remote_host, (gchar *)getenv("REMOTE_ADDR"));
  }

  if ((gchar *)getenv("REMOTE_PORT") != NULL) {
    g_stpcpy (header->remote_port, (gchar *)getenv("REMOTE_PORT"));
  }

  // TODO : getenv (REMOTE_USER) process is needed later for http basic auth
  if ((gchar *)getenv("REMOTE_USER") != NULL) {
    g_stpcpy (header->userid, (gchar *)getenv("REMOTE_USER"));
  }

  if ((gchar *)getenv("REMOTE_PASSWORD") != NULL) {
    g_stpcpy (header->usrkey, (gchar *)getenv("REMOTE_PASSWORD"));
  }

  // USE for sessid
  qentry_t *req = NULL;
  req = qcgireq_parse(req, Q_CGI_COOKIE);

  if( req->getstr(req, "ISESSIONID", false) != NULL ) {
    g_stpcpy (header->sessid, req->getstr(req, "ISESSIONID", false));
  }

  if( req->getstr(req, "userid", false) != NULL ) {
    g_stpcpy (header->userid, req->getstr(req, "userid", false));
  }

  if( req->getstr(req, "usrkey", false) != NULL ) {
    g_stpcpy (header->usrkey, req->getstr(req, "usrkey", false));
  }

  req->free(req);

  return TRUE;
}

  static gboolean
webra_client_socket_send(GString* send_buff)
{
  WEBRA_PACKET_HEADER header;
  webra_client_socket_make_header(&header, send_buff);

  zlog_debug(webra_log_get_client_zc()
      ,"send header: len[%d][%d] remote host[%s][%s] sess[%s]usr[%s]key[%s]"
      , header.length
      , header.ipver
      , header.remote_host
      , header.remote_port
      , header.sessid
      , header.userid
      , header.usrkey);

  send(_client_socket, &header, sizeof(WEBRA_PACKET_HEADER), 0);
  if (header.length > 0) {
    send(_client_socket, send_buff->str, send_buff->len, 0);
  }

  return TRUE;
}

  static guint
webra_client_socket_recv(GString* recv_buff)
{
  gint data_size = 0;
  char packet[WEBRA_PACKET_SIZE + 8];
  WEBRA_PACKET_HEADER header;

  recv(_client_socket, &header, sizeof(WEBRA_PACKET_HEADER), 0);

  // init query_string
  recv_buff = g_string_erase(recv_buff, 0, -1);
  memset(packet, 0x00, sizeof(packet));

  // recv data
  if (header.length > 0) {
    while(recv(_client_socket, packet, WEBRA_PACKET_SIZE, 0) > 0) {
      g_string_append(recv_buff, packet);
      data_size += strlen(packet);
      memset(packet, 0x00, sizeof(packet));
      if (data_size >= header.length) {
        break;
      }
    }
  }

  return data_size;
}

////////////////////////////////////////////////////////////////////////////////
