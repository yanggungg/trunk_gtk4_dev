#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#include "webra_host.h"
#include "webra_host_log.h"

#if 1
	
#define ZLOG_CONF_TMPL  "/NFDVR/webra/conf/zlog.conf"
#define ZLOG_CONF       "/tmp/webra/conf/zlog.conf"
#define ZLOG_CATEGORY_WEBRAHOST   "WEBRA"

static void webra_log(const gchar *msg, ...) {
  gchar buff[1024] = {0, };
  gchar sys_buff[1024] = {0, };

  va_list arg;
  va_start(arg, msg);
  g_vsprintf(buff, msg, arg);
  va_end(arg);

  //g_printf("\033[1;49;45m[WebRA Server]\033[1;49;31m%s\033[0m", buff);
  //g_string_append_printf(app_debug_msg, "[ERR]%s", buff);
  snprintf(sys_buff, sizeof(sys_buff)-1, "echo \"\033[1;49;45m[WebRA Server]\033[1;49;31m%s\033[0m\" > /dev/pts/0", buff);
  system(sys_buff);
}

int webra_log_get_host_zc(){	return 1;	};
void zlog_info(){ };
void zlog(){};
void zlog_error(){};
void webra_log_init(){};
void dzlog(){};
void zlog_debug(){};
void zlog_notice(){};
void dzlog_notice(){};
void webra_conf_reload(){};
#else
#define ZLOG_CONF_TMPL  "/NFDVR/webra/conf/zlog.conf"
#define ZLOG_CONF       "/tmp/webra/conf/zlog.conf"
#define ZLOG_CATEGORY_WEBRAHOST   "WEBRA"

#define __WEBRA_HOST_LOG__
#define __WEBRA_ZLOG__
//#define __WEBRA_TIME_LOG__

////////////////////////////////////////////////////////////////////////////////
zlog_category_t *webra_host_zc = NULL;

////////////////////////////////////////////////////////////////////////////////

static int
cp(const char *to, const char *from)
{
  int fd_to, fd_from;
  char buf[4096];
  ssize_t nread;
  int saved_errno;

  memset(buf, 0x00, sizeof(buf));

  fd_from = open(from, O_RDONLY);
  if (fd_from < 0)
    return -1;

  fd_to = open(to, O_WRONLY, 0666);
  if (fd_to < 0) {
    if( errno == 2 ) {
      fd_to = open(to, O_WRONLY | O_CREAT, 0666);
      if (fd_to < 0) {
        goto out_error;
      }
    }
  }

  while (nread = read(fd_from, buf, sizeof buf), nread > 0)
  {
    char *out_ptr = buf;
    ssize_t nwritten;

    do {
      nwritten = write(fd_to, out_ptr, (size_t)nread);

      if (nwritten >= 0)
      {
        nread -= nwritten;
        out_ptr += nwritten;
      }
      else if (errno != EINTR)
      {
        goto out_error;
      }
    } while (nread > 0);
  }

  if (nread == 0)
  {
    if (close(fd_to) < 0)
    {
      fd_to = -1;
      goto out_error;
    }
    close(fd_from);

    /* Success! */
    return 0;
  }

out_error:
  saved_errno = errno;

  close(fd_from);
  if (fd_to >= 0)
    close(fd_to);

  errno = saved_errno;
  return -1;
}

  void
webra_conf_reload() {
  if ( cp(ZLOG_CONF, ZLOG_CONF_TMPL) == 0 ) {
    zlog_reload(ZLOG_CONF);
  } else {
    g_warning("Error copy conf %s %s %d\n", ZLOG_CONF_TMPL, ZLOG_CONF, errno);
  }
}

#if 0
  void
___zlog_debug(webra_log_get_host_zc(),const gchar *msg, ...) {
#ifdef __WEBRA_HOST_LOG__
#ifdef __WEBRA_ZLOG__
  if (c) {
    va_list arg;
    va_start(arg, msg);
    vzlog_debug(webra_log_get_host_zc(),c, msg, arg);
    va_end(arg);
  } else {
  }
#else
  gchar buff[_WEBRA_TOTAL_DATA_SIZE] = {0, };

  va_list arg;
  va_start(arg, msg);
  g_vsprintf(buff, msg, arg);
  va_end(arg);

  //g_printf("\033[1;49;45m[WebRA Server]\033[0m%s", buff);
  //g_string_append_printf(app_debug_msg, "[LOG]%s", buff);
  gchar sys_buff[WEBRA_TOTAL_DATA_SIZE] = {0, };
  snprintf(sys_buff, sizeof(sys_buff)-1, "echo \"\033[1;49;45m[WebRA Server]\033[0m%s\" > /dev/pts/0", buff);
  system(sys_buff);
#endif
#endif // __WEBRA_HOST_LOG__
}

  void
__zlog_error(webra_log_get_host_zc(),const gchar *err, ...) {
#ifdef __WEBRA_HOST_LOG__
#ifdef __WEBRA_ZLOG__
  if (c) {
    va_list arg;
    va_start(arg, err);
    vzlog_error(c, err, arg);
    va_end(arg);
  }
#else
  gchar buff[_WEBRA_TOTAL_DATA_SIZE] = {0, };

  va_list arg;
  va_start(arg, err);
  g_vsprintf(buff, err, arg);
  va_end(arg);

  //g_printf("\033[1;49;45m[WebRA Server]\033[1;49;31m%s\033[0m", buff);
  //g_string_append_printf(app_debug_msg, "[ERR]%s", buff);
  gchar sys_buff[WEBRA_TOTAL_DATA_SIZE] = {0, };
  snprintf(sys_buff, sizeof(sys_buff)-1, "echo \"\033[1;49;45m[WebRA Server]\033[1;49;31m%s\033[0m\" > /dev/pts/0", buff);
  system(sys_buff);
#endif
#endif // __WEBRA_HOST_LOG__
}

  void
___zlog_debug_nohead(const gchar *msg, ...)
{
#ifdef __WEBRA_HOST_LOG__
#ifdef __WEBRA_ZLOG__
  if (c) {
    va_list arg;
    va_start(arg, msg);
    vzlog_debug(webra_log_get_host_zc(),c, msg, arg);
    va_end(arg);
  }
#else
  gchar buff[_WEBRA_TOTAL_DATA_SIZE] = {0, };

  va_list arg;
  va_start(arg, msg);
  g_vsprintf(buff, msg, arg);
  va_end(arg);

  gchar sys_buff[WEBRA_TOTAL_DATA_SIZE] = {0, };
  snprintf(sys_buff, sizeof(sys_buff)-1, "echo \"%s\" > /dev/pts/0", buff);
  system(sys_buff);
#endif
#endif // __WEBRA_HOST_LOG__
}
#endif //0

#ifdef __WEBRA_TIME_LOG__
  void
webra_time_start()
{
  g_test_timer_start();
}
#endif

#ifdef __WEBRA_TIME_LOG__
  void
webra_time_print(const gchar* tag)
{
  gchar buff[WEBRA_TOTAL_DATA_SIZE] = {0, };
  gchar sys_buff[WEBRA_TOTAL_DATA_SIZE] = {0, };
  double last_time, elapse_time, spent_time;

  last_time = g_test_timer_last();
  elapse_time = g_test_timer_elapsed();
  spent_time = elapse_time - last_time;

#ifdef __WEBRA_CLIENT_LOG__

  zlog_debug(webra_log_get_host_zc(),"Time [%s] : + %f = %f s", tag, spent_time, elapse_time);
#else

  snprintf(sys_buff, sizeof(sys_buff)-1, "echo \"\033[1;49;45m[WebRA Server]\033[0m time [%s]: + %f = %f s\" > /dev/pts/0", tag, spent_time, elapse_time);
  system(sys_buff);
#endif
  g_test_timer_elapsed();
}
#endif

  gint
webra_log_init(void) {
  __FUNC_IN__
  int rc;

#ifdef __WEBRA_ZLOG__
  if ( cp(ZLOG_CONF, ZLOG_CONF_TMPL) == 0 ) {
    rc = zlog_init(ZLOG_CONF);

    if (rc) {
      printf("zlog init failed\n");
      return -1;
    }

    zlog_notice(webra_log_get_host_zc(), "webra host log inited");
  } else {
    g_warning("Error copy conf %s %s %d\n", ZLOG_CONF_TMPL, ZLOG_CONF, errno);
  }
#endif

  return 0;
}

zlog_category_t*
webra_log_get_host_zc() {
  if (webra_host_zc) {
    return webra_host_zc;
  }

  webra_host_zc = zlog_get_category(ZLOG_CATEGORY_WEBRAHOST);
  dzlog_set_category(ZLOG_CATEGORY_WEBRAHOST);
  return webra_host_zc;
}
#endif
