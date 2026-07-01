#ifndef __API_DOC_H__
#define __API_DOC_H__

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <memory.h>
#include <stdarg.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/errno.h>
#include <sys/types.h>

#include <glib.h>
#include <glib-object.h>
#include <glib/gprintf.h>

#define WEBRA_TOTAL_DATA_SIZE 1024

#define __FUNC_IN__ webra_log("[IN] %s in %s:%d\n", \
                          __func__, __FILE__, __LINE__);

#define __FUNC_OUT__ webra_log("[OUT] %s in %s:%d\n", \
                          __func__, __FILE__, __LINE__);

#define __DEBUG__ webra_log("[DEBUG] %s in %s:%d\n", \
                          __func__, __FILE__, __LINE__);

void webra_log(const char*, ...);
void webra_err(const char*, ...);

#endif // __API_DOC_H__