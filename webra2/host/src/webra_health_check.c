#include "webra_health_check.h"
#include <stdlib.h>

static size_t WriteMemoryCallback(
  void *contents,
  size_t size,
  size_t number_of_block,
  void *userp
) {
  size_t realsize = size * number_of_block;
  Response *response = (Response *)userp;
  long status_code = 0;
  char *new_ptr = NULL;

  new_ptr = realloc(response->body, response->body_size + realsize + 1);
  if (new_ptr == NULL) {
    fprintf(stderr, "realloc() failed %zu\n", response->body_size + realsize + 1);
    return 0;
  }

  response->body = new_ptr;
  // Copy response data.
  memcpy(&(response->body[response->body_size]), contents, realsize);
  response->body_size += realsize;
  response->body[response->body_size] = 0;

  return realsize;
}

char *call_http_request(
  const char *request_url,
  const char *user_id,
  const char *password
) {
  CURL *curl = NULL;
  CURLcode res;
  Response chunk = {0,};

  // curl initializing
  initialize_global_curl();
  curl = curl_easy_init();
  if (!curl) {
    printf("curl_easy_init() failed\n");
    return NULL;
  }

  chunk.body = malloc(1);  // alloc initial memory
  if (!chunk.body) {
      curl_easy_cleanup(curl);
      return NULL;
  }    
  chunk.body_size = 0;

  // set URL
  curl_easy_setopt(curl, CURLOPT_URL, request_url);

  curl_easy_setopt(curl, CURLOPT_USERNAME, user_id);
  curl_easy_setopt(curl, CURLOPT_PASSWORD, password);

  // set data writing function (for async)
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 3L); //timeout 3secs
  curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
  
  // do not check verify about ssl.(self-signed)
  curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L); 
  curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);

  // set basic/digest option support
  curl_easy_setopt(curl, CURLOPT_HTTPAUTH, (long)CURLAUTH_ANY);

  // call HTTP request
  res = curl_easy_perform(curl);
  
  // check result
  if (res != CURLE_OK) {
    fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
    if (chunk.body != NULL) {
      free(chunk.body);
    }

    // release memory
    curl_easy_cleanup(curl);

    // init global status
    // curl_global_cleanup();
    return NULL;
  } 

  // release memory
  curl_easy_cleanup(curl);

  // init global status
  // curl_global_cleanup();

  return chunk.body;
}