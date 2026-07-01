/* Our own header for the programs that use threads.
   Include this file, instead of "unp.h". */

#ifndef	__unp_pthread_h
#define	__unp_pthread_h

#include	"unp.h"

int		Pthread_create(pthread_t *, const pthread_attr_t *,
					   void * (*)(void *), void *);
int		Pthread_join(pthread_t, void **);
int		Pthread_detach(pthread_t);
int		Pthread_kill(pthread_t, int);

int		Pthread_mutexattr_init(pthread_mutexattr_t *);
int		Pthread_mutexattr_setpshared(pthread_mutexattr_t *, int);
int		Pthread_mutex_init(pthread_mutex_t *, pthread_mutexattr_t *);
int		Pthread_mutex_lock(pthread_mutex_t *);
int		Pthread_mutex_unlock(pthread_mutex_t *);

int		Pthread_mutex_trylock(pthread_mutex_t *mutex);
int		Pthread_mutex_destroy(pthread_mutex_t *mutex);

int		Pthread_cond_broadcast(pthread_cond_t *);
int		Pthread_cond_signal(pthread_cond_t *);
int		Pthread_cond_wait(pthread_cond_t *, pthread_mutex_t *);
int		Pthread_cond_timedwait(pthread_cond_t *, pthread_mutex_t *,
							   const struct timespec *);

int		Pthread_key_create(pthread_key_t *, void (*)(void *));
int		Pthread_setspecific(pthread_key_t, const void *);
int		Pthread_once(pthread_once_t *, void (*)(void));

/*******************************************************************************
* choissi
* 2007-02-20 7:56pm
* pthread_rwlock_* appand
********************************************************************************/
/*
int 	Pthread_rwlock_destroy (pthread_rwlock_t *);
int 	Pthread_rwlock_init (pthread_rwlock_t *, const pthread_rwlockattr_t *);
int 	Pthread_rwlock_rdlock (pthread_rwlock_t *);
int 	Pthread_rwlock_tryrdlock (pthread_rwlock_t *);
int 	Pthread_rwlock_trywrlock (pthread_rwlock_t *);
int 	Pthread_rwlock_wrlock (pthread_rwlock_t *);
int 	Pthread_rwlock_unlock (pthread_rwlock_t *);
int 	Pthread_rwlock_timedrdlock (pthread_rwlock_t *, const struct timespec *);
int 	Pthread_rwlock_timedwrlock (pthread_rwlock_t *, const struct timespec *);
int 	Pthread_rwlockattr_init (pthread_rwlockattr_t *);
int 	Pthread_rwlockattr_destroy (pthread_rwlockattr_t *);
*/
#endif	/* __unp_pthread_h */
