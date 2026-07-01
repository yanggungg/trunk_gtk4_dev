/*
 * Wrapper functions for our own library functions.
 * Most are included in the source file for the function itself.
 */

#include	"unp.h"

const char *
Inet_ntop(int family, const void *addrptr, char *strptr, size_t len)
{
	const char	*ptr;

	if (strptr == NULL)		/* check for old code */
		err_msg("%s error NULL 3rd argument to inet_ntop", __FUNCTION__);
	if ( (ptr = inet_ntop(family, addrptr, strptr, len)) == NULL)
		err_ret("%s error inet_ntop error", __FUNCTION__);		/* sets errno */
	return(ptr);
}

void
Inet_pton(int family, const char *strptr, void *addrptr)
{
	int		n;

	if ( (n = inet_pton(family, strptr, addrptr)) < 0)
		err_ret("%s error inet_pton error for %s", __FUNCTION__, strptr);	/* errno set */
	else if (n == 0)
		err_msg("%s error inet_pton error for %s", __FUNCTION__, strptr);	/* errno not set */

	/* nothing to return */
}
