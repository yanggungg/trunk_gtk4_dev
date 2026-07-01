#include <fcgi_stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

  void
log_message(const char *fmt, ...) {
  char buff[512] = {0,};
  char sys_buff[600] = {0,};

  va_list arg;
  va_start(arg, fmt);
  vsprintf(buff, fmt, arg);
  va_end(arg);

  snprintf(sys_buff, sizeof(sys_buff)-1, "echo \"[WEBRA_DEBUG] %s\" > /dev/pts/0", buff);

  system(sys_buff);
}

