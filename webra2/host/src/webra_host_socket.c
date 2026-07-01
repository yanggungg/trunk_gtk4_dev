#include "webra_host.h"
#include "webra_host_server.h"
#include "webra_host_socket.h"
#include "webra_host_query.h"
#include "webra_host_json.h"
#include "webra_host_json_wrap.h"

////////////////////////////////////////////////////////////////////////////////
// server
static gint               _server_socket,
                          _client_socket,
                          _socket_initialized = FALSE;
static struct sockaddr_un _server_addr;

static gint  webra_host_socket_open(void);
static gint  webra_host_socket_bind(void);
static gint  webra_host_socket_listen(void);
static gint  webra_host_socket_accept(void);
static gint  webra_host_socket_select(gint, fd_set*);
static guint webra_host_socket_recv(int socket, WEBRA_PACKET_HEADER*, GString *);
static gint  webra_host_socket_send(int socket, WEBRA_PACKET_HEADER*, GString *);

////////////////////////////////////////////////////////////////////////////////
// global variable
WEBRA_PACKET_HEADER* gb_socket_header = NULL;

////////////////////////////////////////////////////////////////////////////////
// functions
  gint
webra_host_socket_init(void)
{
  __FUNC_IN__
  gint ret;

  zlog_info(webra_log_get_host_zc(),"Socket initialize");

  memset(&_server_addr, 0x00, sizeof(struct sockaddr_un));
  _server_addr.sun_family = AF_UNIX; // IPv4 internet protocol
  strcpy(_server_addr.sun_path,  WEBRA_SERVER_FILE_SOCKET);

  ret = _server_socket = webra_host_socket_open();
  zlog_info(webra_log_get_host_zc(),"Server socket : %d", _server_socket);
  if (ret == -1) { return FALSE; }

  ret = webra_host_socket_bind();
  if (ret == -1) { return FALSE; }

  ret = webra_host_socket_listen();
  if (ret == -1) { return FALSE; }

  _socket_initialized = TRUE;
  zlog_info(webra_log_get_host_zc(),"Socket initialized!");

  webra_host_query_init();
  return TRUE;
}

  gint
webra_host_socket_main(void)
{
  __FUNC_IN__
  gint i,
      fd_max = 0,
      fd_num;

  guint recv_size;

  fd_set readfds, allfds;

  GString *query_string;
  //GString *query_string = g_string_new(NULL);

  WEBRA_PACKET_HEADER packet_header;

  if (!_socket_initialized) {
    zlog_error(webra_log_get_host_zc(),"Socket must be initialize!\n");
    return FALSE;
  }

  zlog_notice(webra_log_get_host_zc(),"webra_host_socket thread is creadted. %ld\n", (long int)syscall(224) );

  FD_ZERO(&readfds);
  FD_SET(_server_socket, &readfds);

  fd_max = _server_socket;

  while(TRUE) {

    if (get_change_symbolic_link() == TRUE && get_server_started() == TRUE ) {
      webra_host_server_restart();
      set_change_symbolic_link(FALSE);
    }

    // socket communitation with webserver 
    allfds = readfds;
    fd_num = webra_host_socket_select(fd_max, &allfds);

    if (fd_num == 0) {
      zlog_debug(webra_log_get_host_zc(),"Network disconnect!");
    }

    for (i = 0; i <= fd_max; i += 1) {
      if (FD_ISSET(i, &allfds)) {

        if (i == _server_socket) {

          _client_socket = webra_host_socket_accept();

          FD_SET(_client_socket, &readfds);

          if (_client_socket > fd_max) {
            fd_max = _client_socket;
          }
        } else {
          query_string = g_string_new(NULL);
          zlog_debug(webra_log_get_host_zc(),"recv data from cgi");

          memset(&packet_header, 0x00, sizeof(packet_header));
          webra_time_start();
          recv_size = webra_host_socket_recv(i, &packet_header, query_string);

          if (recv_size <= 0) {
            if ( recv_size == 0 ) {
              zlog_debug(webra_log_get_host_zc(),"Connection closed. [%d]", i);
            } else {
              zlog_error(webra_log_get_host_zc(),"recv error COnnection closed. [%d]", i);
            }

            close(i);
            FD_CLR(i, &readfds);
          } else {

            /* receive message parsing */
            gb_socket_header = &packet_header;

            zlog_trace(webra_log_get_host_zc(),"recv : %s", query_string->str);
            zlog_trace(webra_log_get_host_zc(),"querying");
            webra_host_query_main(query_string);
            zlog_trace(webra_log_get_host_zc(),"complete");

            zlog_trace(webra_log_get_host_zc(),"send : %s", query_string->str);

            gb_socket_header = NULL;

            /* send message to client */
            zlog_trace(webra_log_get_host_zc(),"send data to cgi");
            webra_host_socket_send(i, &packet_header, query_string);
          }

          g_string_free(query_string, TRUE);

          fd_num -= 1;
          if (fd_num <= 0) {
            break;
          }
        }
      }
    }
#ifdef __JANSSON_WRAP__
    global_json_list_dump();
    g_list_free(global_json_list);
    global_json_list = NULL;
  zlog_trace(webra_log_get_host_zc(),"=================");
  zlog_trace(webra_log_get_host_zc(),"=================");
#endif
  }

  return TRUE;
}

  gint
webra_host_socket_close(void)
{
  __FUNC_IN__
  zlog_trace(webra_log_get_host_zc(),"Server socket close : %d", _server_socket);
  close(_server_socket);
  memset(&_server_socket, 0x00, sizeof(_server_socket));
  _socket_initialized = FALSE;
  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
// static functions
  static gint
webra_host_socket_open(void)
{
  __FUNC_IN__
  gint ret;

  if ( 0 == access( WEBRA_SERVER_FILE_SOCKET, F_OK)) {
    unlink(WEBRA_SERVER_FILE_SOCKET);
  }

  ret = socket( PF_FILE, SOCK_STREAM, 0 );

  if (ret == -1) {
    zlog_error(webra_log_get_host_zc(),"Can't creant socket!\n");
  } else {
    zlog_info(webra_log_get_host_zc(),"Socket Created.");
  }

  return ret;
}

  static gint
webra_host_socket_bind(void)
{
  __FUNC_IN__
  gint ret;

  ret = bind(_server_socket, (struct sockaddr*)&_server_addr, sizeof(struct sockaddr_un));

  if (ret == -1) {
    zlog_error(webra_log_get_host_zc(),"Can't bind socket!\n");
    webra_host_socket_close();
  } else {
    zlog_info(webra_log_get_host_zc(),"Socket binded.");
  }

  return ret;
}

  static gint
webra_host_socket_listen(void)
{
  __FUNC_IN__
  gint ret;

  ret = listen(_server_socket, 5);
  if (ret == -1) {
    zlog_error(webra_log_get_host_zc(),"Can't listen socket!\n");
  } else {
    zlog_info(webra_log_get_host_zc(),"Listening Socket");
  }
  return ret;
}

  static gint
webra_host_socket_accept(void)
{
  __FUNC_IN__
  gint ret,
       client_addr_len;

  struct sockaddr_un client_addr;

  client_addr_len = sizeof(client_addr);
  ret = accept(_server_socket, (struct sockaddr*)&client_addr, (socklen_t *)&client_addr_len);

  if (ret == -1) {
    zlog_error(webra_log_get_host_zc(),"Can't accept client socket!\n");
  } else {
    zlog_debug(webra_log_get_host_zc(),"Client accepted. [%d]", ret);
  }
  return ret;
}

  static gint
webra_host_socket_select(gint nfds, fd_set* readfds)
{
  __FUNC_IN__
  gint ret;
  //struct timeval timeout;

  //time out.
  //timeout.tv_sec = 0;
  //timeout.tv_usec = 0;

  while(TRUE) {
    //ret = select(nfds + 1, readfds, (fd_set *)0, (fd_set *)0, &timeout);
    ret = select(nfds + 1, readfds, (fd_set *)0, (fd_set *)0, NULL);


    if (ret >= 0) {
      break;
    } else {
      if (errno != EINTR) {
        break;
      }
    }
    zlog_error(webra_log_get_host_zc(),"fd_num == -1\n");
    zlog_error(webra_log_get_host_zc(),"errno : %d\n", errno);
  }

  return ret;
}

  static guint
webra_host_socket_recv(int socket, WEBRA_PACKET_HEADER* header, GString* query_string)
{
  __FUNC_IN__
  // recv header
  guint data_size = 0;
  gchar packet[WEBRA_PACKET_SIZE + 8] = {0};

  recv(socket, header, sizeof(WEBRA_PACKET_HEADER), 0);

  // init query_string
  query_string = g_string_erase(query_string, 0, -1);
  memset(packet, 0x00, sizeof(packet));

  // recv data
  if (header->length > 0) {

    while(recv(socket, packet, WEBRA_PACKET_SIZE, 0) > 0) {
      query_string = g_string_append(query_string, packet);
      data_size += strlen(packet);
      memset(packet, 0x00, sizeof(packet));
      if (data_size >= header->length) {
        break;
      }
    }
  }

  return data_size;
}

  static gint
webra_host_socket_send(int socket, WEBRA_PACKET_HEADER* header, GString* query_string)
{
  __FUNC_IN__
  gint ret = 0;

  header->length = query_string->len;
  send(socket, header, sizeof(WEBRA_PACKET_HEADER), 0);
  if (header->length > 0) {
    ret = send(socket, query_string->str, query_string->len, 0);
  }

  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_PACKET_HEADER*
webra_host_socket_get_header()
{
  __FUNC_IN__
  return gb_socket_header;
}

  gchar*
webra_host_socket_get_header_remote_host()
{
  __FUNC_IN__
  if (gb_socket_header == NULL)
    return NULL;
  return gb_socket_header->remote_host;
}

  gchar*
webra_host_socket_get_header_remote_port()
{
  __FUNC_IN__
  if (gb_socket_header == NULL)
    return NULL;
  return gb_socket_header->remote_port;
}

  gchar*
webra_host_socket_get_header_sessid()
{
  __FUNC_IN__
  if (gb_socket_header == NULL)
    return NULL;
  return gb_socket_header->sessid;
}

  gchar*
webra_host_socket_get_header_userid()
{
  __FUNC_IN__
  if (gb_socket_header == NULL)
    return NULL;
  return gb_socket_header->userid;
}

  gchar*
webra_hostr_socket_get_header_usrkey()
{
  __FUNC_IN__
  if (gb_socket_header == NULL)
    return NULL;
  return gb_socket_header->usrkey;
}

////////////////////////////////////////////////////////////////////////////////

