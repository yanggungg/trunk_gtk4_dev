#ifndef __NF_DEBUG_SERVER_H__
#define __NF_DEBUG_SERVER_H__

#include <glib.h>
#include <glib-object.h>

#include "nf_debug.h"

#define IDENTITY        0x49545800

#define DEBUG_SERVER_CMEM_BUF_MAX		28
#define DEBUG_SERVER_MEMINFO_BUF_MAX	75	
#define DEBUG_SERVER_QUERY_BUFFER		1024*64	

#define DEBUG_SERVER_MAX_CATEGOTY		23

gchar *category[] = {
	"cmem",
	"ifs",
	"meminfo",
	"logmsg",
	"dummy~11~",
	"dummy~22~",
	"dummy~33~",
	"dummy~44~",
	"dummy~55~",
	"dummy~66~",
	"dummy~77~",
	"dummy~88~",
	"dummy~99~",
	"dummy~12~",
	"dummy~23~",
	"dummy~34~",
	"msgerror",
	"msgcritical",
	"msgwarning",
	"msgmessage",
	"msginfo",
	"msgdebug",
	NULL
};

void cmem_parsing(NF_DEBUG_PACKET *data);
void ifs_parsing(NF_DEBUG_PACKET* data);
void logmsg_parsing(NF_DEBUG_PACKET *data);
void meminfo_parsing(NF_DEBUG_PACKET *data);

void string_parser(gchar* temp, gchar* seps, gchar** tok_data, gint* cnt, gint type);
void memory_free(gint count, gchar** data);

gint HexDump(void *p, gint len, gint base);
#endif

