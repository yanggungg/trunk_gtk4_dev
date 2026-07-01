#ifndef _biz_recv
#define _biz_recv

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>

#include "biz_socket.h"

#define IS_PING 99
#define NO_REP -1

int recvBegin();
int recvEnd(int);
int recvReport(int, rep_t *);
int fnReceive(int, int, rep_t *);

#endif
