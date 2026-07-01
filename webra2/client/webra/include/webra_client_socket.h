#ifndef __WEBRA_CLIENT_SOCKET_H__
#define __WEBRA_CLIENT_SOCKET_H__

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/un.h>

#include "webra_client.h"
#include "webra_client_log.h"

////////////////////////////////////////////////////////////////////////////////
#define WEBRA_SERVER_FILE_SOCKET "/tmp/webra_server.dat"

#define WEBRA_PACKET_SIZE     1024
#define WEBRA_TOTAL_DATA_SIZE (1024 * 128)
#define WEBRA_MAX_CLIENT      8
#define WEBRA_HOST_LENGTH     64
#define WEBRA_PORT_LENGTH     4
#define WEBRA_AUTHID_LENGTH   64
#define WEBRA_AUTHPASS_LENGTH 64
#define WEBRA_SESSION_LENGTH  32

////////////////////////////////////////////////////////////////////////////////

typedef struct _WEBRA_PACKET_HEADER_T {
  guint               length;
  gchar               ipver; // 4 or 6
  gchar               remote_host[WEBRA_HOST_LENGTH+1];
  gchar               remote_port[WEBRA_PORT_LENGTH+1];
  gchar               sessid[WEBRA_SESSION_LENGTH];
  gchar               userid[WEBRA_AUTHID_LENGTH + 1];
  gchar               usrkey[WEBRA_SESSION_LENGTH];
} WEBRA_PACKET_HEADER;

////////////////////////////////////////////////////////////////////////////////
gint webra_client_socket_init();
gint webra_client_socket_main(GString* buffer);
gint webra_client_socket_close();
////////////////////////////////////////////////////////////////////////////////
#endif // __WEBRA_CLIENT_SOCKET_H__
