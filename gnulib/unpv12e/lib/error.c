#include	"unp.h"

#include	<stdarg.h>		/* ANSI C header file */
#include	<syslog.h>		/* for syslog() */
#include	<ctype.h>		/* for syslog() */

int		daemon_proc;		/* set nonzero by daemon_init() */

static void	err_doit(int, int, const char *, va_list);

/* Nonfatal error related to a system call.
 * Print a message and return. */

void
err_ret(const char *fmt, ...)
{
	va_list		ap;

	va_start(ap, fmt);
	err_doit(1, LOG_INFO, fmt, ap);
	va_end(ap);
	return;
}

/* Fatal error related to a system call.
 * Print a message and terminate. */

void
err_sys(const char *fmt, ...)
{
	va_list		ap;

	va_start(ap, fmt);
	err_doit(1, LOG_ERR, fmt, ap);
	va_end(ap);
	exit(1);
}

/* Fatal error related to a system call.
 * Print a message, dump core, and terminate. */

void
err_dump(const char *fmt, ...)
{
	va_list		ap;

	va_start(ap, fmt);
	err_doit(1, LOG_ERR, fmt, ap);
	va_end(ap);
	abort();		/* dump core and terminate */
	exit(1);		/* shouldn't get here */
}

/* Nonfatal error unrelated to a system call.
 * Print a message and return. */

void
err_msg(const char *fmt, ...)
{
	va_list		ap;

	va_start(ap, fmt);
	err_doit(0, LOG_INFO, fmt, ap);
	va_end(ap);
	return;
}

/* Fatal error unrelated to a system call.
 * Print a message and terminate. */

void
err_quit(const char *fmt, ...)
{
	va_list		ap;

	va_start(ap, fmt);
	err_doit(0, LOG_ERR, fmt, ap);
	va_end(ap);
	exit(1);
}

/* Print a message and return to caller.
 * Caller specifies "errnoflag" and "level". */

static void
err_doit(int errnoflag, int level, const char *fmt, va_list ap)
{
	int		errno_save, n;
	char	buf[MAXLINE];

	errno_save = errno;		/* value caller might want printed */
#ifdef	HAVE_VSNPRINTF
	vsnprintf(buf, sizeof(buf), fmt, ap);	/* this is safe */
#else
	vsprintf(buf, fmt, ap);					/* this is not safe */
#endif
	n = strlen(buf);
	if (errnoflag) 
	{
		snprintf(buf+n, sizeof(buf)-n, " : %s errno[%d]", strerror(errno_save), errno_save);
	}
	strcat(buf, "\n");

	if (daemon_proc) {
		syslog(level, buf);
	} else {
		fflush(stdout);		/* in case stdout and stderr are the same */
		fputs(buf, stderr);
		fflush(stderr);
	}
	return;
}

/******************************************************************************* 
 * 설명 : 로그 파일에 로그를 남긴다.
 * Prototype : 
 * Arguments : 
 * Return : 
 ******************************************************************************/ 
int Debug(const char *vars, ...)
{
FILE     *fp;
time_t   tl;
char     buff[4096], temp[80],*p;
va_list  args;

	memset(buff, 0x00, sizeof(buff));
	time(&tl);

	p = getenv("OD_HOME");
	if(p){
		strftime(buff, sizeof(temp), "/log/LOG.%m%d",localtime(&tl));
		sprintf(temp, "%s%s", p, buff);
	}else
		strftime(temp, sizeof(temp), "/tmp/LOG.%m%d",localtime(&tl));

	fp = Fopen(temp, "at+");
	if(!fp){		
		exit(-1);
	}	

	memset(temp, 0x00, sizeof(temp));
	strftime(temp, sizeof(temp), "[%H:%M:%S] ", localtime(&tl));
	fprintf(fp, "%s", temp);

	va_start(args, vars);
	vsprintf(buff, vars, args);
	va_end(args);

	if(strchr(buff, '\n'))
		fprintf(fp, "%s", buff);
	else
		fprintf(fp, "%s\n", buff);

	fflush(fp);
	fclose(fp);
	return 1;
	
}

/******************************************************************************* 
 * 설명 : 
 * Prototype : 
 * Arguments : 
 * Return : 
 ******************************************************************************/ 
int HexDump(void *p, int len, int base)
{
    static char line[] =
        "00000000  xx xx xx xx  xx xx xx xx  "
        "xx xx xx xx  xx xx xx xx  yyyyyyyy yyyyyyyy\n";
    static char hex[] = "0123456789abcdef";
    char *s;
    int thistime;
    char *l;


    int col;

fprintf(stderr, "--------------------------------------------------------------------------------\n");    
//Debug("0         1         2         3         4         5         6         7");
//Debug("0123456789012345678901234567890123456789012345678901234567890123456789012345678");
//Debug("xxxxxxxx  xx xx xx xx  xx xx xx xx  xx xx xx xx  xx xx xx xx  ........ ........");

    base -= (int)p;
    for (s = p; len; len -= thistime) {
        sprintf(line, "%08x", (unsigned int)(s + base));
        line[8] = ' ';
        thistime = len > 16 ? 16 : len;

        l = line + 10;
        for (col = 0; col < thistime; col++) {
            *l++ = hex[(*s & 0xf0) >> 4];
            *l++ = hex[*s++ & 0x0f];
            l += ((col & 3) == 3) + 1;
        }
        while (col < 16) {
            *l = l[1] = ' ';
            l += ((col++ & 3) == 3) + 3;
        }

        s -= thistime;
        for (col = 0; col < thistime; col++) {
            *l++ = isprint(*s) ? *s : '.';
            l += col == 7;
            s++;
        }
        while (col < 16) {
            *l++ = ' ';
            l += col++ == 7;
        }

        fprintf(stderr,"%s",line);
    }

fprintf(stderr,"--------------------------------------------------------------------------------\n");    
    return 0;
}


/******************************************************************************* 
 * 설명 : 
 * Prototype : 
 * Arguments : 
 * Return : 
 ******************************************************************************/ 
int HexDump_Debug(void *p, int len, int base)
{
    static char line[] =
        "00000000  xx xx xx xx  xx xx xx xx  "
        "xx xx xx xx  xx xx xx xx  yyyyyyyy yyyyyyyy\n";
    static char hex[] = "0123456789abcdef";
    char *s;
    int thistime;
    char *l;


    int col;

Debug("--------------------------------------------------------------------------------");    
//Debug("0         1         2         3         4         5         6         7");
//Debug("0123456789012345678901234567890123456789012345678901234567890123456789012345678");
//Debug("xxxxxxxx  xx xx xx xx  xx xx xx xx  xx xx xx xx  xx xx xx xx  ........ ........");

    base -= (int)p;
    for (s = p; len; len -= thistime) {
        sprintf(line, "%08x", (unsigned int)(s + base));
        line[8] = ' ';
        thistime = len > 16 ? 16 : len;

        l = line + 10;
        for (col = 0; col < thistime; col++) {
            *l++ = hex[(*s & 0xf0) >> 4];
            *l++ = hex[*s++ & 0x0f];
            l += ((col & 3) == 3) + 1;
        }
        while (col < 16) {
            *l = l[1] = ' ';
            l += ((col++ & 3) == 3) + 3;
        }

        s -= thistime;
        for (col = 0; col < thistime; col++) {
            *l++ = isprint(*s) ? *s : '.';
            l += col == 7;
            s++;
        }
        while (col < 16) {
            *l++ = ' ';
            l += col++ == 7;
        }

        Debug("%s",line);
    }

Debug("--------------------------------------------------------------------------------");    
    return 0;
}

#include <execinfo.h>
#include <stdio.h>
#include <stdlib.h>

/* Obtain a backtrace and print it to stdout. */
void
err_backtrace (void)
{
	void *frame_addrs[32];
	size_t size;
	char **frame_strings;
	size_t i;
	
	size = backtrace (frame_addrs, 32);
	frame_strings = backtrace_symbols (frame_addrs, size);
	
	err_msg("=== Obtained %zd stack frames.", size);
	
	for (i = 0; i < size; i++)
		err_msg("%d : [0x%08x] %s", i, frame_addrs[i], frame_strings[i]);				
	
	free (frame_strings);
}
