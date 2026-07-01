#ifndef __WEBRA_CLIENT_H__
#define __WEBRA_CLIENT_H__

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <memory.h>
#include <stdarg.h>
#include <unistd.h>
#include <ctype.h>
#include <sys/errno.h>
#include <sys/types.h>
#include <time.h>

#include <glib.h>
#include <glib-object.h>
#include <glib/gprintf.h>

#include "qdecoder.h"

gchar *scat(gchar *s,gchar *t);
gchar *replace_str(const gchar *str, const gchar *old, const gchar *new);

#endif // __WEBRA_CLIENT_H__

