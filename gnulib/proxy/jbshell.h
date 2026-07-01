#ifndef	_JBSHELL_H_
#define	_JBSHELL_H_

#if 0
#include <gnu/targets/std.h>
#include <xdc/std.h>

#include <ti/sdo/ce/CERuntime.h>
#include <ti/sdo/ce/Engine.h>
#include <ti/sdo/ce/osal/Memory.h>
#include <ti/sdo/ce/utils/trace/TraceUtil.h>
#endif

typedef unsigned int Uint32;
typedef unsigned short Uint16;
typedef unsigned char Uint8;

#define	SHELL_EXIT			-12345
#define	SHELL_NOCMD			-23456
#define	SHELL_NOTSUPPORT	-34567

#define	MAX_CMD_HISTORY		32
#define	MAX_CMD_STRLEN		256		/* include null */

typedef struct _cmd_line_t
{
	char	*input[MAX_CMD_HISTORY];
	Uint32	index;
} cmd_line_t;

#define COMMAND_MAGIC (0x436d6420)  /* "Cmd " */

typedef int(*commandfunc_t)(int, char **);

typedef struct commandlist {
	Uint32 magic;
	char *name;
	char *description;
	char *help;
	commandfunc_t callback;
	struct commandlist *next;
} commandlist_t;


#define __command __attribute__((unused, __section__(".commandlist")))

#define __commandlist(fn, nm, desc, hlp)	\
static commandlist_t __command_##fn __command = {	\
	magic:		COMMAND_MAGIC,	\
	name:		nm,				\
	description:	desc,		\
	help:		hlp,			\
	callback:	fn }

void jbshell(void);
int kbhit(void);
int readch(void);
int do_shell_cmd(int argc, char **argv);

#endif	/* _JBSHELL_H_ */

