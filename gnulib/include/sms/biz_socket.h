#ifndef _biz_socket
#define _biz_socket

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <netdb.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <fcntl.h>

#include "md5.h"
#include "qfile.h"
#include "qriostr.h"
#include "tcpip.h"
#include "timeutil.h"
#include "util.h"
#include "define.h"
#include "biz_config.h"

int fnConnectGW(char *, char *, char *, char *, int *);
int fnBizSend(int, char *, char *, char *);
int fnSendMsgAttachedFile(int, char *, char *, char *, char *);
int fnSendMsg(int, char *, char *, char *);
int fnSendFile(int, char *, char *, char *);
int fnIsValidData(char *, char *);
int fnGetValueOfKey(char *, char *, char *);
int fnSocketOpen(char *, char *);
void fnSocketClose(int);
int fnGetHostIp(char *, char *);
int fnGetIp(char **, char *);
int fnBizStart(int, char *, char *);
int fnSendPing(int);
int fnTcpWrite(int,char *, int );
int fnTcpReadLine(register int, register char *, register int);
int fnTcpWriteLine(register int, register char *, register int);
int fnCheckReturn(char *, char *);
int fnGetSockStr(int, char *);
int fnSelectSocket(int, int );
int fnBlackListInfo(char *);

#endif
