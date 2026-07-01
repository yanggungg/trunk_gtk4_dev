/*
 * Socket wrapper functions.
 * These could all go into separate files, so only the ones needed cause
 * the corresponding function to be added to the executable.  If sockets
 * are a library (SVR4) this might make a difference (?), but if sockets
 * are in the kernel (BSD) it doesn't matter.
 *
 * These wrapper functions also use the same prototypes as POSIX.1g,
 * which might differ from many implementations (i.e., POSIX.1g specifies
 * the fourth argument to getsockopt() as "void *", not "char *").
 *
 * If your system's headers are not correct [i.e., the Solaris 2.5
 * <sys/socket.h> omits the "const" from the second argument to both
 * bind() and connect()], you'll get warnings of the form:
 *warning: passing arg 2 of `bind' discards `const' from pointer target type
 *warning: passing arg 2 of `connect' discards `const' from pointer target type
 */


#include	"unp.h"

void *
Calloc(size_t n, size_t size)
{
	void	*ptr;

	if ( (ptr = calloc(n, size)) == NULL)
		err_ret("%s error n[%d] size[%d]", __FUNCTION__, n, size);
		
	return(ptr);
}

int
Close(int fd)
{
	int n;
	if ( (n = close(fd)) == -1)
		err_ret("%s error fd[%d]", __FUNCTION__, fd);
		
	return n;		
}

int
Dup2(int fd1, int fd2)
{
	int n;
	if ( (n = dup2(fd1, fd2)) == -1)
		err_ret("%s error", __FUNCTION__);
		
	return n;		
}

int
Fcntl(int fd, int cmd, int arg)
{
	int	n;

	if ( (n = fcntl(fd, cmd, arg)) == -1)
		err_ret("%s error fd[%d] cmd[%d], arg[%d]", __FUNCTION__, fd, cmd, arg);
		
	return(n);
}

int 
Gettimeofday(struct timeval *tv, void *foo)
{
	int n;
	
	if ( (n = gettimeofday(tv, foo)) == -1)
		err_ret("%s error", __FUNCTION__);
		
	return n;
}

int
Ioctl(int fd, int request, void *arg)
{
	int		n;

	if ( (n = ioctl(fd, request, arg)) == -1)
		err_ret("%s error fd[%d], req[%d]", __FUNCTION__, fd, request);
		
	return(n);	/* streamio of I_LIST returns value */
}

pid_t
Fork(void)
{
	pid_t	pid;

	if ( (pid = fork()) == -1)
		err_ret("%s error", __FUNCTION__);
		
	return(pid);
}

void *
Malloc(size_t size)
{
	void	*ptr;

	if ( (ptr = malloc(size)) == NULL)
		err_ret("%s error size[%d]", __FUNCTION__, size);
		
	return(ptr);
}

#if 0
void
Mktemp(char *template)
{
	if (mktemp(template) == NULL || template[0] == 0)
		err_msg("mktemp error [%s]", template);
}
#endif

#include	<sys/mman.h>

void *
Mmap(void *addr, size_t len, int prot, int flags, int fd, off_t offset)
{
	void	*ptr;

	if ( (ptr = mmap(addr, len, prot, flags, fd, offset)) == ((void *) -1))
		err_ret("%s error", __FUNCTION__);
		
	return(ptr);
}

int
Open(const char *pathname, int oflag, mode_t mode)
{
	int		fd;

	if ( (fd = open(pathname, oflag, mode)) == -1)
		err_ret("%s error for %s", __FUNCTION__, pathname);		
		
	return(fd);
}

int
Pipe(int *fds)
{
	int n;
	if ( (n = pipe(fds)) < 0)
		err_ret("%s error", __FUNCTION__);
	
	return n;		
}

ssize_t
Read(int fd, void *ptr, size_t nbytes)
{
	ssize_t		n;

	if ( (n = read(fd, ptr, nbytes)) == -1)
		err_ret("%s error fd[%d] len[%d] rtn[%d]", __FUNCTION__, fd, nbytes, n);
		
	return(n);
}

int
Sigaddset(sigset_t *set, int signo)
{
	int n;
	if ((n = sigaddset(set, signo)) == -1)
		err_ret("%s error", __FUNCTION__);

	return n;
}

int 
Sigdelset(sigset_t *set, int signo)
{
	int n;
	if ( (n = sigdelset(set, signo)) == -1)
		err_ret("%s error", __FUNCTION__);
		
	return n;		
}

int 
Sigemptyset(sigset_t *set)
{	
	int n;
	if ( (n = sigemptyset(set)) == -1)
		err_ret("%s error", __FUNCTION__);

	return n;		
}

int
Sigfillset(sigset_t *set)
{
	int n;
	if ( (n = sigfillset(set)) == -1)
		err_ret("%s error", __FUNCTION__);

	return n;		
}

int
Sigismember(const sigset_t *set, int signo)
{
	int		n;

	if ( (n = sigismember(set, signo)) == -1)
		err_ret("%s error", __FUNCTION__);
		
	return(n);
}

int
Sigpending(sigset_t *set)
{
	int n;
	if ( (n = sigpending(set)) == -1)
		err_ret("%s error", __FUNCTION__);

	return n;		
}

int 
Sigprocmask(int how, const sigset_t *set, sigset_t *oset)
{
	int n;
	if ( (n = sigprocmask(how, set, oset)) == -1)
		err_ret("%s error", __FUNCTION__);

	return n;		
}

char *
Strdup(const char *str)
{
	char	*ptr;

	if ( (ptr = strdup(str)) == NULL)
		err_ret("%s error", __FUNCTION__);
		
	return(ptr);
}

long
Sysconf(int name)
{
	long	val;

	errno = 0;		/* in case sysconf() does not change this */
	if ( (val = sysconf(name)) == -1)
		err_ret("%s error", __FUNCTION__);
		
	return(val);
}

#ifdef	HAVE_SYS_SYSCTL_H
int
Sysctl(int *name, u_int namelen, void *oldp, size_t *oldlenp,
	   void *newp, size_t newlen)
{
	int n;
	if ( ( n = sysctl(name, namelen, oldp, oldlenp, newp, newlen)) == -1)
		err_ret("%s error", __FUNCTION__);
		
	return n;		
}
#endif

int
Unlink(const char *pathname)
{
	int n;
	if ( (n = unlink(pathname)) == -1)
		err_ret("%s error for %s", __FUNCTION__, pathname);
		
	return n;		
}

pid_t
Wait(int *iptr)
{
	pid_t	pid;

	if ( (pid = wait(iptr)) == -1)
		err_ret("%s error", __FUNCTION__);

	return(pid);
}

pid_t
Waitpid(pid_t pid, int *iptr, int options)
{
	pid_t	retpid;

	if ( (retpid = waitpid(pid, iptr, options)) == -1)
		err_ret("%s error", __FUNCTION__);

	return(retpid);
}

int
Write(int fd, void *ptr, size_t nbytes)
{
	int n;
	if ( (n = write(fd, ptr, nbytes)) != nbytes)
		err_ret("%s error fd[%d] len[%d] rtn[%d]", __FUNCTION__, fd, nbytes, n);
		
	return n;
}
