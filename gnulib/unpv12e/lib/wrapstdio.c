/*
 * Standard I/O wrapper functions.
 */

#include	"unp.h"

int 
Fclose(FILE *fp)
{
	int n;
	if ((n = fclose(fp)) != 0)
		err_ret("fclose error");
	
	return n;		
}

FILE *
Fdopen(int fd, const char *type)
{
	FILE	*fp;

	if ( (fp = fdopen(fd, type)) == NULL)
		err_ret("fdopen error");

	return(fp);
}

char *
Fgets(char *ptr, int n, FILE *stream)
{
	char	*rptr;

	if ( (rptr = fgets(ptr, n, stream)) == NULL && ferror(stream))
		err_ret("fgets error");

	return (rptr);
}

FILE *
Fopen(const char *filename, const char *mode)
{
	FILE	*fp;

	if ( (fp = fopen(filename, mode)) == NULL)
		err_ret("fopen error");

	return(fp);
}

int
Fputs(const char *ptr, FILE *stream)
{
	int n;
	if ( (n = fputs(ptr, stream)) == EOF)
		err_ret("fputs error");

	return n;		
}
