#include "webra_client_json_wrap.h"

#ifdef __JANSSON_WRAP__
////////////////////////////////////////////////////////////////////////////////
int refcnt = 1;
int objcnt = 1;

////////////////////////////////////////////////////////////////////////////////

  void
global_json_list_dump() {
  __FUNC_IN__
  json_t *value;

  zlog_debug(webra_log_get_client_zc(),"=================");
  zlog_debug(webra_log_get_client_zc(),"json object %d", g_list_length(global_json_list));

  int MAX_ELEM_LENGTH = 2000;
  int i = 0;
  int nNull = 0;
  GList *l = global_json_list;
  gboolean dumpall = FALSE;

  if ( g_list_length(global_json_list) < MAX_ELEM_LENGTH ) {
    dumpall = TRUE;
  }

  while ( l != NULL ) {
    char *dump;
    GList *next = l->next;

    if( l->data != NULL ) {
      value = (json_t*) l->data;

      if( value != NULL ) {
        if( dumpall )
          zlog_debug(webra_log_get_client_zc(),"json[%d] is ptr[%p] refcount[%d]", i, l->data, value->refcount);
      } else {
        nNull++;
        if( dumpall )
          zlog_debug(webra_log_get_client_zc(),"json[%d] is ptr[%p] NULL 2", i, l);
      }
    } else {
      nNull++;
      if( dumpall )
        zlog_debug(webra_log_get_client_zc(),"json[%d] is ptr[%p] is NULL 1", i, l);
    }
    l = next;
    i++;
  }

  zlog_debug(webra_log_get_client_zc(),"===nNull[%d] length[%d]===", nNull, g_list_length(global_json_list));
  zlog_debug(webra_log_get_client_zc(),"================");
}

  int
global_json_list_append(json_t *json, char *caller, char *callerf){
  __FUNC_IN__
  char *dumpstr;
  if ( json != NULL ) {
    char *key = NULL;
    void *iter;

    iter = json_object_iter(json);

    if ( iter != NULL ) {
      key = json_object_iter_key(iter);
    } else {
      key = "";
    }

    zlog_debug(webra_log_get_client_zc(),"added key[%s] refcnt[%d] jsonptr[%p] pos[%d] caller[%s][%s]",
        key,
        json->refcount,
        json,
        g_list_length(global_json_list),
        caller,
        callerf);

    dumpstr = json_dumps(json, JSON_COMPACT | JSON_ENCODE_ANY);
    zlog_debug(webra_log_get_client_zc(),"[append dump] %s", dumpstr);
    free(dumpstr);

  zlog_debug(webra_log_get_client_zc(),"======= %p %p =========", global_json_list, json);
    global_json_list = g_list_append(global_json_list, json);
  zlog_debug(webra_log_get_client_zc(),"================");
  }
}

define_wrapper(object,,);
define_wrapper(array,,);
define_wrapper(integer, int ,v);
define_wrapper(string, char * , v);
define_wrapper(string_nocheck, char * , v);
define_wrapper(true,,);
define_wrapper(false,,);
define_wrapper(null,,);
define_wrapper(real,,);

int getRefcountSum(json_t *json)
{
  void *iter = json_object_iter(json);

  while(iter) {
    json_t *v = json_object_iter_value(iter);
    char *key = json_object_iter_key(iter);

    if( json_is_object(v) ) {
      getRefcountSum(v);
    }

    if( v != NULL ) {
      refcnt += v->refcount;
      objcnt ++;
    }

    iter = json_object_iter_next(json, iter);
  }
}

json_t *__real_json_loads(const char *string, size_t flags, json_error_t *error);
json_t *__wrap_json_loads(const char *string, size_t flags, json_error_t *error)
{
  json_t *json = __real_json_loads(string, flags, error);
  global_json_list_append(json, __func__, __FILE__);

  return json;
}

void __real_json_delete(json_t *json);
void __wrap_json_delete(json_t *json)
{
  int idx = g_list_index(global_json_list, json);
  GList *l = g_list_find(global_json_list, json);
  int n = 0;

  global_json_list_dump();

  zlog_debug(webra_log_get_client_zc(),"deleting1 json[%p] size[%d] idx[%d]", json, json_object_size(json), idx);

  char *dumpstr = json_dumps(json, JSON_INDENT(2));
  char *a = NULL;

  if (dumpstr != NULL ) {
    for( a = dumpstr ; *a != '\0' ; a++ ) {
      if( *a == '\n' ) {
        n++;
      } else if( *a == '}' ) {
        n--;
      }
    }
  }

  getRefcountSum(json);

  //zlog_debug(webra_log_get_client_zc(),"deleting2 dump refsum[%d] objcnt[%d] %p %s", refcnt, objcnt, json, dumpstr);
  zlog_debug(webra_log_get_client_zc(),"deleting2 dump refsum[%d] objcnt[%d] %p", refcnt, objcnt, json);
  objcnt = 1;
  refcnt = 1;
  free(dumpstr);

  if( l != NULL ) {
    //l->data = NULL;
  }
  __real_json_delete(json);
  json = NULL;
}
////////////////////////////////////////////////////////////////////////////////
#endif // __JANSSON_WRAP__
