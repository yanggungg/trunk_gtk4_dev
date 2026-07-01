#ifndef __UTIL_H__
#define __UTIL_H__

#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <time.h>
#include <pwd.h>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <dirent.h>

#include "qriolib.h"
#include "biz_config.h"

#define _VSNPRINT

int SearchIniAppName(FILE *, char *);
int SearchIniKeyName(FILE *, char *, char *, int);
int GetIniString(char *, char *, char *, char *, int , char *);
int GetIniInt(char *, char *, char *);
int GetDateTime(char *);
int GetLogCurrentDate(char *);
char *GetUserHomeName(char *);
int CreateLogDir();
int QrioLog(const char *, ...);
int make_dir(char *, mode_t);
void logging(char *, char *);
int makedir(char *);
int MakeLevelDir(int , char *);
char *strcut(char *);
char *copy_str1(const char *);
void *copy_str2(char *);
void SetId();
int TimeMod(int);
char *itoa(int);
void to_lower(char *);
void to_upper(char *);

#endif
