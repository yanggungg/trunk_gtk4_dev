#ifndef __WEBRA_CLIENT_API_H__
#define __WEBRA_CLIENT_API_H__

#include "webra_client.h"
#include "webra_client_log.h"
#include "webra_client_socket.h"
#include "webra_client_return.h"
#include "webra_client_json.h"
#include "webra_client_log.h"
#include <jansson.h>

#define WEBRA_CLIENT_BASE_API_DIRECTORY "api/"
#define WEBRA_CLIENT_BASE_API_FILE_NAME "webra_api.json"
#define WEBRA_CLIENT_UNIT_API_FILE_NALE "unit_api.json"

////////////////////////////////////////////////////////////////////////////////
#define MAX_WEBAPI_DEPTH        10
#define MAX_WEBAPI_PARAM_LENGTH 30
////////////////////////////////////////////////////////////////////////////////
gboolean                webra_client_api_init(void);
WEBRA_CLIENT_ERROR_CODE webra_client_api(GString* send_buffer,WEBRA_CLIENT_API_TYPE *api_type);

gboolean  webra_client_unit_api_init(void);

gchar* webra_client_get_api_converter(gchar **query_string);
GString* webra_client_get_api_param_converter(gchar **query_string_array);
gboolean webra_client_api_sequence_query_file(json_t* api);
gboolean webra_client_api_sequence_query_logput(json_t* api);
gboolean webra_client_api_sequence_query_session(json_t* api);
////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_CLIENT_API_H__

