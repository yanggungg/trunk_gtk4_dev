#include "api_doc.h"
#include "api_doc_api.h"
#include "api_doc_db.h"

  void
webra_log(const char *msg, ...)
{
  char buff[WEBRA_TOTAL_DATA_SIZE] = {0, };

  va_list arg;
  va_start(arg, msg);
  vsprintf(buff, msg, arg);
  va_end(arg);

  g_printf("\033[1;49;31m[API DOC]\033[0m%s", buff);
}

  void
webra_err(const gchar *err, ...)
{
  gchar buff[WEBRA_TOTAL_DATA_SIZE] = {0, };

  va_list arg;
  va_start(arg, err);
  g_vsprintf(buff, err, arg);
  va_end(arg);

  g_printf("\033[1;49;31m[API DOC]\033[0m%s", buff);
}

  gint
main(gint argc, gchar** argv)
{
  webra_log("Make webra API list.");

  api_doc_api();
  api_doc_db();

  webra_log("done.");

  return FALSE;
}