#ifndef _biz_send
#define _biz_send

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>

#include "biz_socket.h"

int sendBegin();
int sendEnd(int);
int sendPing(int);
int sendMsg(int, msg_t *,int);
int fnIsBlacklist(char *);
int fnIsValidMmsSize(char *, char *);
int fnMakeMmsTxt(char *, char *, char *, char *);
int fnGetMmsBody(char *, char *);
int reconfirmReport(int, char *);

#endif
