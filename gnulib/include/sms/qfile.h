#ifndef __QFILE_H__
#define __QFILE_H__

#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <time.h>
#include <utime.h>

#include "qriolib.h"
#include "util.h"

#define PID_DIR "pid"
#define SUCCESS 0
#define FAIL -1
#define MAXPIDCOUNT 10

int WritePid(char *, int );
int WatchProcess(int *);
int QueueMove(char *, char *, int);
int QueueMoveForReserve(char *, char *, int, int);
int FileDown(int, int);
int LevelMove(char *, int, char *, char *, int);
int Copy(char *, char *);
int GetLevelAndMessageID(char *, int *, char *);
int UnlinkDir(char *, int);
int UnlinkFile(char *, int);
int Exception(char *);
int copy(char *, char *);
int move(char *, char *);
int get_basename(char *, char *);
int get_filesize(char *);
int MakeZeroFile(char *);
int get_readfile(char *, char *);
void get_upper_file_ext(char *, char *);

#endif
