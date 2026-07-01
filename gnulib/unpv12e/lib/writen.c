/* include writen */
#include	"unp.h"

ssize_t						/* Write "n" bytes to a descriptor. */
writen(int fd, const void *vptr, size_t n)
{
	size_t		nleft;
	ssize_t		nwritten;
	const char	*ptr;

	ptr = vptr;
	nleft = n;
	while (nleft > 0) {
		if ( (nwritten = write(fd, ptr, nleft)) <= 0) {
			if (errno == EINTR)
				nwritten = 0;		/* and call write() again */
			else
				return(-1);			/* error */
		}

		nleft -= nwritten;
		ptr   += nwritten;
	}
	return(n);
}
/* end writen */

int
Writen(int fd, void *ptr, size_t nbytes)
{
	int n;
	
	if ( (n = writen(fd, ptr, nbytes)) != nbytes)
		err_ret("%s error fd[%d] len[%d] rtn[%d]", __FUNCTION__, fd, nbytes, n);
	
	return n;
}

ssize_t						/* Write "n" bytes to a descriptor. */
writen_timeout(int fd, const void *vptr, size_t n, int sec)
{
	size_t		nleft;
	ssize_t		nwritten;
	const char	*ptr;
	int			ret;
	ptr = vptr;
	nleft = n;
	while (nleft > 0) {
		
		ret = writable_timeo( fd, sec);
		if( ret == 0 ) // timeout
			return -9999;
		else if( ret < 0 ) // err
			return ret;
					
		if ( (nwritten = write(fd, ptr, nleft)) <= 0) {
			if (errno == EINTR)
				nwritten = 0;		/* and call write() again */
			else
				return(-1);			/* error */
		}

		nleft -= nwritten;
		ptr   += nwritten;
	}
	return(n);
}
/* end writen */

int
Writen_timeout(int fd, void *ptr, size_t nbytes, int sec)
{
	int n;
	
	if ( (n = writen_timeout(fd, ptr, nbytes, sec)) != nbytes)
		err_ret("%s error fd[%d] len[%d] rtn[%d]", __FUNCTION__, fd, nbytes, n);
	
	return n;
}
