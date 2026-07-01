/*
 * pthreads wrapper functions.
 */

#include	"unp.h"
#include	"unpthread.h"

int
Pthread_create(pthread_t *tid, const pthread_attr_t *attr,
			   void * (*func)(void *), void *arg)
{
	int		n;

	if ( (n = pthread_create(tid, attr, func, arg)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);
	
	return (errno = n);
}

int
Pthread_join(pthread_t tid, void **status)
{
	int		n;

	if ( (n = pthread_join(tid, status)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int
Pthread_detach(pthread_t tid)
{
	int		n;

	if ( (n = pthread_detach(tid)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int
Pthread_kill(pthread_t tid, int signo)
{
	int		n;

	if ( (n = pthread_kill(tid, signo)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int
Pthread_mutexattr_init(pthread_mutexattr_t *attr)
{
	int		n;

	if ( (n = pthread_mutexattr_init(attr)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

#ifdef	_POSIX_THREAD_PROCESS_SHARED
int
Pthread_mutexattr_setpshared(pthread_mutexattr_t *attr, int flag)
{
	int		n;

	if ( (n = pthread_mutexattr_setpshared(attr, flag)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}
#endif

int
Pthread_mutex_init(pthread_mutex_t *mptr, pthread_mutexattr_t *attr)
{
	int		n;

	if ( (n = pthread_mutex_init(mptr, attr)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

/* include Pthread_mutex_lock */
int
Pthread_mutex_lock(pthread_mutex_t *mptr)
{
	int		n;

	if ( (n = pthread_mutex_lock(mptr)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}
/* end Pthread_mutex_lock */

int
Pthread_mutex_unlock(pthread_mutex_t *mptr)
{
	int		n;

	if ( (n = pthread_mutex_unlock(mptr)) == 0)
		return n;
	
	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int
Pthread_cond_broadcast(pthread_cond_t *cptr)
{
	int		n;

	if ( (n = pthread_cond_broadcast(cptr)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int
Pthread_cond_signal(pthread_cond_t *cptr)
{
	int		n;

	if ( (n = pthread_cond_signal(cptr)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int
Pthread_cond_wait(pthread_cond_t *cptr, pthread_mutex_t *mptr)
{
	int		n;

	if ( (n = pthread_cond_wait(cptr, mptr)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int
Pthread_cond_timedwait(pthread_cond_t *cptr, pthread_mutex_t *mptr,
					   const struct timespec *tsptr)
{
	int		n;

	if ( (n = pthread_cond_timedwait(cptr, mptr, tsptr)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int
Pthread_once(pthread_once_t *ptr, void (*func)(void))
{
	int		n;

	if ( (n = pthread_once(ptr, func)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int
Pthread_key_create(pthread_key_t *key, void (*func)(void *))
{
	int		n;

	if ( (n = pthread_key_create(key, func)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int
Pthread_setspecific(pthread_key_t key, const void *value)
{
	int		n;

	if ( (n = pthread_setspecific(key, value)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}


/*******************************************************************************
* choissi
* 2007-02-20 7:56pm
* pthread_rwlock_* appand
********************************************************************************/
/*
int Pthread_rwlock_destroy(pthread_rwlock_t *rwlock)
{
	int		n;

	if ( (n = pthread_rwlock_destroy(rwlock)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int Pthread_rwlock_init(pthread_rwlock_t *rwlock, const pthread_rwlockattr_t *attr)
{
	int		n;

	if ( (n = pthread_rwlock_init(rwlock, attr)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int Pthread_rwlock_rdlock(pthread_rwlock_t *rwlock)
{
	int		n;

	if ( (n = pthread_rwlock_rdlock(rwlock)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int Pthread_rwlock_tryrdlock(pthread_rwlock_t *rwlock)
{
	int		n;

	if ( (n = pthread_rwlock_tryrdlock(rwlock)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int Pthread_rwlock_trywrlock(pthread_rwlock_t *rwlock)
{
	int		n;

	if ( (n = pthread_rwlock_trywrlock(rwlock)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int Pthread_rwlock_wrlock(pthread_rwlock_t *rwlock)
{
	int		n;

	if ( (n = pthread_rwlock_wrlock(rwlock)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int Pthread_rwlock_unlock(pthread_rwlock_t *rwlock)
{
	int		n;

	if ( (n = pthread_rwlock_unlock(rwlock)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int Pthread_rwlock_timedrdlock(pthread_rwlock_t *rwlock, const struct timespec *abs_timeout)
{
	int		n;

	if ( (n = pthread_rwlock_timedrdlock(rwlock, abs_timeout)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int Pthread_rwlock_timedwrlock(pthread_rwlock_t *rwlock, const struct timespec *abs_timeout)
{
	int		n;

	if ( (n = pthread_rwlock_timedwrlock(rwlock, abs_timeout)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int Pthread_rwlockattr_init(pthread_rwlockattr_t *attr)
{
	int		n;

	if ( (n = pthread_rwlockattr_init(attr)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}

int Pthread_rwlockattr_destroy(pthread_rwlockattr_t *attr)
{
	int		n;

	if ( (n = pthread_rwlockattr_destroy(attr)) == 0)
		return n;

	err_ret("%s error", __FUNCTION__);

	return (errno = n);
}
*/