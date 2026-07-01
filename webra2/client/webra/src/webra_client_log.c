#include "webra_client.h"
#include "webra_client_log.h"
#include "webra_client_return.h"


#if 0
static zlog_category_t *zc_webra_client = NULL;
#else
webra_log_get_client_zc(void) {
  return 1;
}

void zlog(){};
void zlog_error(){};
void zlog_debug(){};
void zlog_info(){};
void vzlog_debug(){};
void vzlog_error(){};
#endif

  void
log_message(const char *msg, ...) {
  gchar buff[WEBRA_LOG_SIZE] = {0, };
  gchar sys_buff[WEBRA_LOG_SIZE+128] = {0, };

  va_list arg;
  va_start(arg, msg);
  vsprintf(buff, msg, arg);
  va_end(arg);

  snprintf(sys_buff, sizeof(sys_buff), "echo \"\033[1;49;33m[WebRA Client]\033[0m%s\" > /dev/pts/0", buff);
  system(sys_buff);

  return;
}

  void
webra_log(const char *msg, ...)
{
#ifdef __WEBRA_CLIENT_LOG__
#ifdef __WEBRA_ZLOG__
  if (c) {
    va_list arg;
    va_start(arg, msg);
    vzlog_debug(c, msg, arg);
    va_end(arg);

  } else {
  }
#else
  gchar buff[WEBRA_LOG_SIZE] = {0, };

  va_list arg;
  va_start(arg, msg);
  vsprintf(buff, msg, arg);
  va_end(arg);

  gchar sys_buff[WEBRA_LOG_SIZE] = {0, };
  snprintf(sys_buff, sizeof(sys_buff)-1, "echo \"\033[1;49;33m[WebRA Client]\033[0m%s\" > /dev/pts/0", buff);
  system(sys_buff);
#endif
#endif

  return;
}

  void
webra_err(const gchar *err, ...)
{
#ifdef __WEBRA_CLIENT_LOG__
#ifdef __WEBRA_ZLOG__
  if (c) {
    gchar buff[WEBRA_LOG_SIZE] = {0, };

    va_list arg;
    va_start(arg, err);
    vzlog_error(c, err, arg);
    va_end(arg);

  } else {
  }
#else
  gchar buff[WEBRA_LOG_SIZE] = {0, };

  va_list arg;
  va_start(arg, err);
  g_vsprintf(buff, err, arg);
  va_end(arg);

  gchar sys_buff[WEBRA_LOG_SIZE] = {0, };
  snprintf(sys_buff, sizeof(sys_buff)-1, "echo \"\033[1;49;33m[WebRA Client]\033[1;49;31m%s\033[0m\" > /dev/pts/0", buff);
  system(sys_buff);
#endif
#endif

  return;
}

  void
webra_return_log(const gchar *msg, ...)
{
  gchar buff[WEBRA_LOG_SIZE] = {0, };

  va_list arg;
  va_start(arg, msg);
  vsprintf(buff, msg, arg);
  va_end(arg);

  webra_client_return_log_append(buff);

  return;
}

  void
webra_log_nohead(const gchar *msg, ...)
{
#ifdef __WEBRA_CLIENT_LOG__
#ifdef __WEBRA_ZLOG__
  if (c) {
    va_list arg;
    va_start(arg, msg);
    vzlog_debug(c, msg, arg);
    va_end(arg);

  } else {
  }
#else
  gchar buff[WEBRA_LOG_SIZE] = {0, };

  va_list arg;
  va_start(arg, msg);
  g_vsprintf(buff, msg, arg);
  va_end(arg);

  gchar sys_buff[WEBRA_LOG_SIZE] = {0, };
  snprintf(sys_buff, sizeof(sys_buff)-1, "echo \"%s\" > /dev/pts/0", buff);
  system(sys_buff);
#endif
#endif
}

#ifdef __WEBRA_TIME_LOG__
  void
webra_time_start()
{
  g_test_timer_start();
}

  void
webra_time_print(const gchar* tag)
{
  gchar buff[WEBRA_LOG_SIZE] = {0, };
  gchar sys_buff[WEBRA_LOG_SIZE] = {0, };
  double last_time, elapse_time, spent_time;

  last_time = g_test_timer_last();
  elapse_time = g_test_timer_elapsed();
  spent_time = elapse_time - last_time;

#ifdef __WEBRA_CLIENT_LOG__

  webra_log("Time [%s] : + %f = %f s", tag, spent_time, elapse_time);
#else

  snprintf(sys_buff, sizeof(sys_buff)-1, "echo \"\033[1;49;33m[WebRA Client]\033[0m time [%s]: + %f = %f s\" > /dev/pts/0", tag, spent_time, elapse_time);
  system(sys_buff);
#endif
  g_test_timer_elapsed();
}
#endif // __WEBRA_TIME_LOG__

  gint
webra_log_init(void) {
  __FUNC_IN__
  int rc = 1;

  // rc = zlog_init(ZLOG_CONF);

  if (rc) {
    log_message("zlog init failed %d\n", rc);
    printf("zlog init failed\n");
    return -1;
  }

  log_message("webra client zlog inited\n");
  // zlog_notice(webra_log_get_client_zc(), "webra client log inited");

  return 0;
}

#if 0
zlog_category_t *
webra_log_get_client_zc(void) {
  if( zc_webra_client == NULL ) {
     zc_webra_client = zlog_get_category(ZLOG_CATEGORY_WEBRA_CLIENT);
     dzlog_set_category(ZLOG_CATEGORY_WEBRA_CLIENT);
  }

  return zc_webra_client;
}
#endif
