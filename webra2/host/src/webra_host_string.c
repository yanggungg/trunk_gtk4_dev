#include <stdio.h>
#include <string.h>
#include "webra_host_string.h"

  gint
indexOf(char* target_string, char token, char* keyword) {
  if(target_string == NULL) {return -1;}

  gint result=-1;
  gchar orig_string[256];
  gchar **splited_string=NULL;
  gint len_splited_string=0;
  gint index_splited_string=0;

  memset(orig_string, 0x00, sizeof(orig_string));

  snprintf(orig_string, sizeof(orig_string), "%s", target_string);
  
  // if(token != ' ') {
  //   snprintf(orig_string, sizeof(orig_string), "%s", trim(orig_string, ' '));
  // }

  splited_string = g_strsplit(target_string, ",", MAX_TOKEN_COUNT);
  len_splited_string = g_strv_length(splited_string);

  for(index_splited_string=0; index_splited_string<len_splited_string; index_splited_string++) {
    if(strcmp(splited_string[index_splited_string], keyword) == 0) {
      result = index_splited_string;
      break;
    }
  }

  g_strfreev(splited_string);

  return result;
}

// trim do not allocate memory and return only scoped string data.
// so if you need using trim, then you MUST using snprintf.
  gchar*
trim(char* target_string, char symbol) {
  if(target_string == NULL) {return -1;}

  gchar before_string[256];
  gchar after_string[256];
  gint index_before=0;
  gint index_after=0;
  gint len_target_string=0;

  memset(before_string, 0x00, sizeof(before_string));
  memset(after_string, 0x00, sizeof(after_string));
  
  snprintf(before_string, sizeof(before_string), "%s", target_string);
  snprintf(after_string, sizeof(after_string), "");
  len_target_string = strnlen(before_string, sizeof(before_string));

  for(index_before=0, index_after=0; index_before<len_target_string; index_before++) {
    if(before_string[index_before] == symbol) {
      continue;
    } else {
      after_string[index_after++] = before_string[index_before];
    }
  }

  return after_string;
}