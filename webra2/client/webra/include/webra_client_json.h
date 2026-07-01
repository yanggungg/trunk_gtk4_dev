#ifndef __WEBRA_CLIENT_JSON_H__
#define __WEBRA_CLIENT_JSON_H__

#include "webra_client.h"
#include "webra_client_log.h"
#include <jansson.h>

////////////////////////////////////////////////////////////////////////////////
gboolean webra_client_json_init(gchar* regex_path);
gboolean webra_client_json_substitution_free(void);
////////////////////////////////////////////////////////////////////////////////
json_t* webra_client_json_include(json_t* json_node, const gchar* directory_path);
void    webra_client_json_dump(json_t* json_node);
gchar*  webra_client_json_dump_string(json_t* json_node);
void    webra_client_json_error_report(json_error_t error);
////////////////////////////////////////////////////////////////////////////////
json_t*      webra_client_json_get_object(json_t* json, const gchar* uri);
const gchar* webra_client_json_get_value(json_t* json, const gchar* uri);
gint   webra_client_json_get_integer(json_t* json, const gchar* uri);
json_t*      webra_client_json_get_regex_object(json_t* json, gchar* token);

////////////////////////////////////////////////////////////////////////////////
gboolean webra_client_json_set_object(json_t* json,
                                     const gchar* uri,
                                     json_t* value);
////////////////////////////////////////////////////////////////////////////////
json_t*       webra_client_json_string_substitution(json_t* json,
                                        const gchar* target, gchar* substitutor);
////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_CLIENT_JSON_H__
