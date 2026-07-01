/*
***************************************************************************
* This File is a part of GCL. GCL is a Public Domain Software.
* You may use this code for whatever purposes you desire. This software
* is provided AS IS with NO WARRANY whatsoever.
*
* Should this software be used in another application, an acknowledgement
* that GCL code is used would be appreciated, but is not mandatory.
*
* Any changes which you make to this software which may improve or enhance
* it, should be forwarded to the current maintainer for the benefit of
* other users.
*
* The only restriction placed on this code is that no distribution of
* modified GCL code be made under the GCL name, by anyone other than
* the current mantainer.
*
* See below for the details of the current maintainer.
***************************************************************************
*/

/*
 *	* gsocket.h
 *
 *	GCL Module : Generic Socket
 *
 *	Written by Soo-hyuk Nam.
 *		2001. 11. 27. Tue.
 *
 *	Current Maintainer:
 *		Soo-Hyuk Nam, shnam7@hanmir.com, www.narsus.net
 *
 *	History:
 *		2001/11/27: Originally written.
 *
 *	Notes:
 *		- All the functions return 0 on error, non-zero on success
 *		  unless specified otherwise.
 *		- Every timeout values are in millisecond unit.
 *		- In NBIO mode, use isWritable() - not isReadable() - to check
 *		  the result of connect().
 *		- isWritable() returns false when peer socket closed, but
 *		  isReadable() does'nt. So, receiving side need to check if
 *		  any data can be actually read when isReadable() returns true,
 *		  by checking the return value(actual read count) of peek() or
 *		  other receving functions.
 */


#ifndef __GSOCKET_H
#define __GSOCKET_H

#if defined( _WIN32 )
#include <winsock2.h>
#else
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#endif

#if defined( _WIN32 ) && defined(_DLL)
#ifdef GCL_EXPORTS
#define gcl_api		__declspec(dllexport)
#else
#define gcl_api		__declspec(dllimport)
#endif
#else
#define gcl_api
#endif


#define	GSOCK_TIMEOUT	5000	// msec

#if defined(_WIN32)
typedef int		socklen_t;
typedef SOCKET	socket_t;
#else
typedef int			socket_t;
#endif
typedef u_long		ipaddr_t;


//--- V protocol
#if defined(_WIN32)
#pragma warning( disable: 4200 )	// disable zero-size array warning.
#pragma pack(1)
typedef struct _vpacket_t {
	unsigned char	type;
	unsigned char	code;
	unsigned short	dlen;
//	char			data[0];
} vpacket_t;
#pragma pack()
#else
typedef struct _vpacket_t {
	unsigned char	type;
	unsigned char	code;
	unsigned short	dlen;
//	char			data[0];
} __attribute__((packed)) vpacket_t;
#endif

enum enumVProtocolConstants {
	//--- predefined vpacket type
	VPT_REQUEST			= 1,
	VPT_REPLY			= 2,
	VPT_USER			= 32,

	//--- predefined request codes
	VPR_CONNECT			= 1,
	VPR_DISCONNECT		= 2,
	VPR_USER			= 32,

	//--- basic error code
	VPE_SUCCESS			= 0,
	VPE_PROTOCOL		= 1,	// protocol error
	VPE_UNKNOWNREQUEST	= 2,
	VPE_FAULT			= 3,	// invalid parameters/data
	VPE_FAIL			= 4,	// request failed
	VPE_INTERNAL		= 5,	// internal implementation error
	VPE_USER			= 32,	// user defined error: 128-255
	
	VNET_TIMEOUT	= GSOCK_TIMEOUT,	// default network timeout value (msec)
};


#ifdef __cplusplus
extern "C" {
#endif

gcl_api socket_t gsock_create_socket(int type, unsigned long nbio);

gcl_api int gsock_close_socket(socket_t sock);

gcl_api int gsock_connect(socket_t sock, ipaddr_t ipAddr, int port);

gcl_api int gsock_connect_by_name(socket_t sock, const char *addr, int port);

gcl_api int gsock_listen(socket_t sock, ipaddr_t ipAddr, int port, int backlog);

static inline socket_t gsock_accept(socket_t sock, struct sockaddr *addr,
		socklen_t *addrLen)
	{ return accept(sock, addr, addrLen); }
	
static inline socket_t gsock_accept2(socket_t sock, struct sockaddr_in *addr)
	{ socklen_t salen=sizeof(struct sockaddr_in);
	   	return accept(sock, (struct sockaddr *)addr, &salen); }

static inline socket_t gsock_accept1(socket_t sock)
	{ struct sockaddr_in sa; socklen_t salen=sizeof(sa);
	   	return accept(sock, (struct sockaddr *)&sa, &salen); }

static inline int gsock_peek(socket_t sock, char *buf, int len)
	{ return recv(sock, buf, len, MSG_PEEK); }

static inline int gsock_recv(socket_t sock, char *buf, int len)
	{ return recv(sock, buf, len, 0); }

static inline int gsock_send(socket_t sock, const char *buf, int len)
	{ return send(sock, buf, len, 0); }

gcl_api int gsock_read(socket_t sock, char *buf, int n,
		unsigned long timeout);

gcl_api int gsock_write(socket_t sock, const char *buf,
		int n, unsigned long timeout);

static inline int gsock_readn(socket_t sock, void *buf, int n,
		unsigned long timeout)
	{ return gsock_read(sock, (char *)buf, n, timeout)==n; }

static inline int gsock_writen(socket_t sock, const void *buf, int n,
		unsigned long timeout)
	{ return gsock_write(sock, (const char *)buf, n, timeout)==n; }



/*
 *	Attributes
 */
gcl_api int gsock_set_NBIO(socket_t sock, int nbio);

static inline int gsock_set_receive_buffer_size(socket_t sock, int size)
	{ return setsockopt(sock, SOL_SOCKET, SO_RCVBUF,
		(char *)&size, sizeof(int))==0; }

static inline int gsock_set_send_buffer_size(socket_t sock, int size)
	{ return setsockopt(sock, SOL_SOCKET, SO_SNDBUF, (char *)&size,
		sizeof(int))==0; }

static inline int gsock_get_socket_name(socket_t sock, struct sockaddr *name,
		socklen_t *namelen)
	{ return getsockname(sock, name, namelen)==0; }

static inline int gsock_get_socket_name2(socket_t sock, struct sockaddr_in *name)
	{ socklen_t namelen=sizeof(struct sockaddr_in);
	  	return gsock_get_socket_name(sock, (struct sockaddr *)name, &namelen); }

static inline int gsock_get_peer_name(socket_t sock, struct sockaddr *name,
		socklen_t *namelen)
	{ return getpeername(sock, name, namelen)==0; }

static inline int gsock_get_peer_name2(socket_t sock, struct sockaddr_in *name)
	{ socklen_t namelen=sizeof(struct sockaddr_in);
	  	return gsock_get_peer_name(sock, (struct sockaddr *)name, &namelen); }

gcl_api int gsock_get_receive_buffer_size(socket_t sock);

gcl_api int gsock_get_send_buffer_size(socket_t sock);

gcl_api int gsock_get_readable_count(socket_t sock);

static inline int gsock_get_readable_data_count(socket_t sock)
	{ return gsock_get_readable_count(sock); }

static inline int gsock_get_error(socket_t sock)
	{ int err; socklen_t size=sizeof(err);
		getsockopt( sock, SOL_SOCKET, SO_ERROR, (char *)&err, &size );
		return err; }

	// returns -1 on error, positive when readable, 0 otherwise.
gcl_api int gsock_check_readable(socket_t sock, unsigned long timeout);

	// returns -1 on error, positive when readable, 0 otherwise.
gcl_api int gsock_check_writable(socket_t sock, unsigned long timeout);

static inline int gsock_is_readable(socket_t sock, unsigned long timeout)
	{ return gsock_check_readable(sock, timeout)>0; }

static inline int gsock_is_writable(socket_t sock, unsigned long timeout)
	{ return gsock_check_writable(sock, timeout)>0; }

gcl_api int gsock_clear_buffer(socket_t sock);

gcl_api int gsock_readvp(socket_t sock, vpacket_t *vp, unsigned long timeout);
gcl_api int gsock_writevp(socket_t sock, const vpacket_t *vp, unsigned long timeout);
gcl_api int gsock_simpleReply(socket_t sock, unsigned int code, unsigned long timeout);

#if 0
/* madsong */ //--- V protocol support
gcl_api int gsock_readvp(socket_t sock, vpacket_t *vp, unsigned long timeout)
{ return gsock_readn(sock, vp, sizeof(vpacket_t), timeout); }

gcl_api int gsock_writevp(socket_t sock, const vpacket_t *vp, unsigned long timeout)
{ return gsock_writen(sock, vp, 4, timeout); }

gcl_api int gsock_simpleReply(socket_t sock, unsigned int code, unsigned long timeout)
{
    vpacket_t vp = {VPT_REPLY, (unsigned char)code, 0};
    return gsock_writevp(sock, &vp, timeout);
}
#endif

#ifdef __cplusplus
};

//--------------------------------------------------------------------
//	class GSocket
//--------------------------------------------------------------------
class gcl_api GSocket {
protected:
	int		m_sock;

private:
	GSocket(const GSocket& gsock);		// copy constructor is not allowed.
	GSocket operator=(int sock);		// assignment is not allowed

public:
	enum { DEF_BACKLOG=5 };

public:
	//--- creators
	GSocket() : m_sock(-1) {}
	GSocket(int sock) : m_sock(sock) {}
	~GSocket() { closeSocket(); }

	//--- manipulations
	bool createSocket(int type, unsigned long nbio);
	bool createSocket(unsigned long nbio)
		{ return createSocket(SOCK_STREAM, nbio); }
	bool closeSocket();
	bool attach(int sock);
	bool detach();
	
	bool connect(ipaddr_t ipAddr, int port) const
		{ return gsock_connect(m_sock, ipAddr, port) != 0; }
	bool connect(const char *addr, int port) const
		{ return gsock_connect_by_name(m_sock, addr, port) != 0; }
	bool listen(ipaddr_t ipAddr, int port, int backlog=DEF_BACKLOG) const
		{ return gsock_listen(m_sock, ipAddr, port, backlog) != 0; }
	socket_t accept(sockaddr *addr, socklen_t *addrLen) const
		{ return gsock_accept(m_sock, addr, addrLen); }
	socket_t accept(sockaddr_in *addr) const
		{ return gsock_accept2(m_sock, addr); }
	socket_t accept() const
		{ return gsock_accept1(m_sock); }
	int peek(char *buf, int len) const
		{ return gsock_peek(m_sock, buf, len); }
	int recv(char *buf, int len) const
		{ return gsock_recv(m_sock, buf, len); }
	int send(const char *buf, int len) const
		{ return gsock_send(m_sock, buf, len); }
	int read(char *buf, int n, unsigned long timeout=0) const
		{ return gsock_read(m_sock, buf, n, timeout); }
	int write(const char *buf, int n, unsigned long timeout=0) const
		{ return gsock_write(m_sock, buf, n, timeout); }
	bool readn(void *buf, int n, unsigned long timeout=5000) const
		{ return gsock_readn(m_sock, buf, n, timeout) != 0; }
	bool writen(const void *buf, int n, unsigned long timeout=5000) const
		{ return gsock_writen(m_sock, buf, n, timeout) != 0; }

	//--- V protocol support
	bool readvp(vpacket_t *vp, unsigned long timeout=VNET_TIMEOUT) const
		{ return readn(vp, sizeof(vpacket_t), timeout); }

	bool writevp(const vpacket_t *vp, unsigned long timeout=VNET_TIMEOUT) const
		{ return writen(vp, sizeof(vpacket_t), timeout); }
	bool writevp(const vpacket_t *vp, int len,
			unsigned long timeout=VNET_TIMEOUT) const
		{ return writen(vp, len, timeout); }
	bool simpleReply(unsigned int code, unsigned long timeout=VNET_TIMEOUT)
	{
		vpacket_t vp = { VPT_REPLY, (unsigned char)code, 0 };
		return writevp(&vp, timeout);
	}

	//--- attributes
	bool setNBIO(bool nbio) const
		{ return gsock_set_NBIO(m_sock, nbio) != 0; }
	int setReceiveBufferSize(int size) const
		{ return gsock_set_receive_buffer_size(m_sock, size); }
	int setSendBufferSize(int size) const
		{ return gsock_set_send_buffer_size(m_sock, size); }

	bool getSocketName(sockaddr *name, socklen_t *namelen) const
		{ return gsock_get_socket_name(m_sock, name, namelen) != 0; }
	bool getSocketName(sockaddr_in *name) const
		{ return gsock_get_socket_name2(m_sock, name) != 0; }
	bool getPeerName(sockaddr *name, socklen_t *namelen) const
		{ return gsock_get_peer_name(m_sock, name, namelen) != 0; }
	bool getPeerName(sockaddr_in *name) const
		{ return gsock_get_peer_name2(m_sock, name) != 0; }

	int getReceiveBufferSize() const
		{ return gsock_get_receive_buffer_size(m_sock); }
	int getSendBufferSize() const
		{ return gsock_get_send_buffer_size(m_sock); }
	int getReadableCount() const
		{ return gsock_get_readable_count(m_sock); }
 
	// obsolete --> use getReadableCount() instead.
	int getReadableDataCount() const { return getReadableCount(); }

	int getError() const { return gsock_get_error(m_sock); }
	int checkReadable(unsigned long timeout=0) const
		{ return gsock_check_readable(m_sock, timeout); }
	int checkWritable(unsigned long timeout=0) const
		{ return gsock_check_writable(m_sock, timeout); }
	bool isReadable(unsigned long timeout=0) const
   		{ return gsock_is_readable(m_sock, timeout) != 0; }
	bool isWritable(unsigned long timeout=0) const
   		{ return gsock_is_writable(m_sock, timeout) != 0; }
	bool isValid() const { return m_sock != -1; }

	socket_t getSocket() const { return m_sock; }

	bool clearBuffer() const
		{ return gsock_clear_buffer(m_sock) != 0; }

	//--- operators
	operator socket_t() const { return m_sock; }
};
#endif

#endif
