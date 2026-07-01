#include "api_doc_api.h"
#include "webra_host_api.h"
#include "webra_api_list.h"

#define webra_api_doc_json "unit_api.json"
////////////////////////////////////////////////////////////////////////////////
json_t* api_doc_info(void);
////////////////////////////////////////////////////////////////////////////////

gchar* WEBRA_API_PARAM_TYPE_STRING[] = {
  "none",
  "boolean",
  "int",
  "uint",
  "char",
  "long",
  "string"
};

gchar* WEBRA_API_PARAM_VALIDATION_STRING[] = {
  "none",
  "onoff",
  "id",
  "password",
  "ipAddr",
  "macAddr",
  "port",
  "url",
  "email",
  "language",
  "sysdbCategory"
};

////////////////////////////////////////////////////////////////////////////////

  gint
api_doc_api(void)
{
  json_t *doc_root = json_object();
  json_t *api_root = json_object();

  //gchar* dump_string;
  guint api_count;

  WEBRA_API_CMD  *cmd;
  WEBRA_API_PROC *proc;
  //json_error_t error;

  json_object_set(doc_root, "information", api_doc_info());
  json_object_set(doc_root, "api", api_root);

  for (api_count = 0 ; api_count < WEBRA_API_LIST_LENGTH ; api_count += 1) {
    json_t *api = json_object();
    cmd = &_webra_api_list[api_count];
    proc = cmd->proc;
    //webra_log("[%2d] %s", api_count + 1, cmd->name);

    ////////////////////////////////////////////////////////////////////////////
    // paramCount
    guint param_count;
    for (param_count = 0 ; proc->param[param_count].name != NULL ; param_count += 1) {
      //printf("proc->param[param_count].name : %s\n", proc->param[param_count].name );
    }

    json_object_set(api, "paramCount", json_integer(param_count));

    ////////////////////////////////////////////////////////////////////////////
    // param
    json_t *param = json_object();

    guint count;

    for (count = 0 ; count < param_count ; count += 1) {
      json_t *unit_param = json_object();

      json_object_set(unit_param, "type", json_string(WEBRA_API_PARAM_TYPE_STRING[proc->param[count].type]));
      json_object_set(unit_param, "optional", proc->param[count].optional ? json_true(): json_false());
      json_object_set(unit_param, "min", json_integer(proc->param[count].min));
      json_object_set(unit_param, "max", json_integer(proc->param[count].max));
      json_object_set(unit_param, "validation", json_string(WEBRA_API_PARAM_VALIDATION_STRING[proc->param[count].validate]));

      json_object_set(param, proc->param[count].name, unit_param);
    }

    json_object_set(api, "param", param);

    ////////////////////////////////////////////////////////////////////////////
    // allowedGroup
    // TODO: db 기반 group으로 바꿀 필요 있음.
/*    json_t *allowedGroup = json_object();

    if (proc->allowed_group & WEBRA_GROUP_ADMIN) {
      json_object_set(allowedGroup, "admin", json_true());
    } else {
      json_object_set(allowedGroup, "admin", json_false());
    }

    if (proc->allowed_group & WEBRA_GROUP_MANAGER) {
      json_object_set(allowedGroup, "manager", json_true());
    } else {
      json_object_set(allowedGroup, "manager", json_false());
    }

    if (proc->allowed_group & WEBRA_GROUP_USER) {
      json_object_set(allowedGroup, "user", json_true());
    } else {
      json_object_set(allowedGroup, "user", json_false());
    }

    if (proc->allowed_group & WEBRA_GROUP_NONE) {
      json_object_set(allowedGroup, "none", json_true());
    } else {
      json_object_set(allowedGroup, "none", json_false());
    }

    json_object_set(api, "allowedGroup", allowedGroup);*/

    ////////////////////////////////////////////////////////////////////////////
    // groupAuthority
    json_t *groupAuthority = json_object();

    if (proc->group_authority & WEBRA_AUTH_SEARCH) {
      json_object_set(groupAuthority, "search", json_true());
    } else {
      json_object_set(groupAuthority, "search", json_false());
    }

    if (proc->group_authority & WEBRA_AUTH_ARCHIVING) {
      json_object_set(groupAuthority, "archiving", json_true());
    } else {
      json_object_set(groupAuthority, "archiving", json_false());
    }

    if (proc->group_authority & WEBRA_AUTH_SYSTEM_SETUP) {
      json_object_set(groupAuthority, "systemSetup", json_true());
    } else {
      json_object_set(groupAuthority, "systemSetup", json_false());
    }

    if (proc->group_authority & WEBRA_AUTH_RECORD_SETUP) {
      json_object_set(groupAuthority, "recordSetup", json_true());
    } else {
      json_object_set(groupAuthority, "recordSetup", json_false());
    }

    if (proc->group_authority & WEBRA_AUTH_EVENT_CONTROL) {
      json_object_set(groupAuthority, "eventControl", json_true());
    } else {
      json_object_set(groupAuthority, "eventControl", json_false());
    }

    if (proc->group_authority & WEBRA_AUTH_LISTEN_AUDIO) {
      json_object_set(groupAuthority, "listenAudio", json_true());
    } else {
      json_object_set(groupAuthority, "listenAudio", json_false());
    }

    if (proc->group_authority & WEBRA_AUTH_MIC) {
      json_object_set(groupAuthority, "mic", json_true());
    } else {
      json_object_set(groupAuthority, "mic", json_false());
    }

    if (proc->group_authority & WEBRA_AUTH_REMOTE_LOG_IN) {
      json_object_set(groupAuthority, "remoteLogin", json_true());
    } else {
      json_object_set(groupAuthority, "remoteLogin", json_false());
    }

    if (proc->group_authority & WEBRA_AUTH_SHUTDOWN) {
      json_object_set(groupAuthority, "shutdown", json_true());
    } else {
      json_object_set(groupAuthority, "shutdown", json_false());
    }

    json_object_set(api, "groupAuthority", groupAuthority);

    ////////////////////////////////////////////////////////////////////////////
    json_object_set(api_root, cmd->name, api);
    // dump_string = json_dumps(api_root, JSON_INDENT(2));
    // printf("%s\n", dump_string);
    // free(dump_string);
  }

  json_dump_file(doc_root, webra_api_doc_json,JSON_INDENT(2));

  webra_log("%d API list's made.", WEBRA_API_LIST_LENGTH);
  webra_log(" -> %s", webra_api_doc_json);
  return TRUE;
}
////////////////////////////////////////////////////////////////////////////////

  json_t*
api_doc_info(void)
{
  json_t *doc_info = json_object();

  json_object_set(doc_info, "date", json_string(__DATE__));
  json_object_set(doc_info, "time", json_string(__TIME__));
  json_object_set(doc_info, "version", json_string("0.0.1"));
  return doc_info;
}
////////////////////////////////////////////////////////////////////////////////
