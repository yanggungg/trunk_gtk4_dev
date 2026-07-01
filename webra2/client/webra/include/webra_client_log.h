#ifndef __WEBRA_CLIENT_LOG_H__
#define __WEBRA_CLIENT_LOG_H__

#include "webra_client.h"

#if 0
#include "zlog.h"
zlog_category_t * webra_log_get_client_zc(void);
#else
int  webra_log_get_client_zc(void);
void zlog();
void zlog_error();
void zlog_debug();
void zlog_info();
void vzlog_debug();
void vzlog_error();
#endif

#define ZLOG_CONF_TMPL  "/NFDVR/webra/conf/zlog-client.conf"
#define ZLOG_CONF       "/tmp/webra/conf/zlog-client.conf"
#define ZLOG_CATEGORY_WEBRA_CLIENT   "WEBRA_CLIENT"

#define WEBRA_LOG_SIZE (1024 * 128)

#define __FUNC_IN__ webra_log("[IN] %s in %s:%d", \
                          __func__, __FILE__, __LINE__);

#define __FUNC_OUT__ webra_log("[OUT] %s in %s:%d", \
                          __func__, __FILE__, __LINE__);

#define __DEBUG__ webra_log("[DEBUG] %s in %s:%d", \
                          __func__, __FILE__, __LINE__);

#define __TIME_START__ webra_time_start();
#define __TIME_END__ webra_time_end();

void webra_log(const char*, ...);
void webra_err(const char*, ...);
void log_message(const char *msg, ...);
void webra_log_nohead(const gchar *err, ...);

void webra_return_log(const char*, ...);

#ifdef __WEBRA_TIME_LOG__
void webra_time_start();
void webra_time_print(const gchar* tag);
#else
#define webra_time_start(...)
#define webra_time_print(...)
#endif

// zlog_category_t * webra_log_get_client_zc(void);
gint webra_log_init(void);

enum {
  ZLOG_LEVEL_TRACE = 10,
  /* must equals conf file setting */
};

#define zlog_trace(cat, format, args...) \
  zlog(cat, __FILE__, sizeof(__FILE__)-1, __func__, sizeof(__func__)-1, __LINE__, \
  ZLOG_LEVEL_TRACE, format, ##args)

#endif // __WEBRA_CLIENT_LOG_H__

