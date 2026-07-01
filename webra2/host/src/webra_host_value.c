#include "webra_host_value.h"

////////////////////////////////////////////////////////////////////////////////
  gint
webra_host_value_pair_length(WEBRA_HOST_VALUE_MAP* pair)
{
  gint ret = 0;
  while (pair[ret].key != NULL) {
    ret += 1;
  }
  return ret;
}

////////////////////////////////////////////////////////////////////////////////
  gint
webra_host_value_get_index_by_key(WEBRA_HOST_VALUE_MAP* pair, const gchar* key)
{
  gint count;

  if (pair == NULL) {
    return -1;
  }

  for (count = 0 ; pair[count].key != NULL; count += 1) {
    if (strcmp(pair[count].key, key) == 0) {
      return count;
    }
  }

  return -1;
}

  gint
webra_host_value_get_value_by_key(WEBRA_HOST_VALUE_MAP* pair, const gchar* key)
{
  gint count;

  if (pair == NULL) {
    return -1;
  }

  for (count = 0 ; pair[count].key != NULL; count += 1) {
    if (strcmp(pair[count].key, key) == 0) {
      return pair[count].value;
    }
  }

  return -1;
}

  const gchar*
webra_host_value_get_key_by_value(WEBRA_HOST_VALUE_MAP* pair, gint value)
{
  gint count;

  if (pair == NULL) {
    return NULL;
  }

  for (count = 0 ; pair[count].key != NULL; count += 1) {
    if (pair[count].value == value) {
      return pair[count].key;
    }
  }
  return NULL;
}
////////////////////////////////////////////////////////////////////////////////