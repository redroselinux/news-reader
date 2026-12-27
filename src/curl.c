#include "curl.h"

#include <curl/curl.h>
#include <curl/easy.h>

size_t write_cb(void* ptr, size_t size, size_t nmemb, void* out) {
  size_t count = size * nmemb;
  char** next = out;
  const char* source = ptr;
  for (size_t i = 0; i < count; i++) {
    (*next)[i] = source[i];
  }
  *next += count;
  **next = '\0';
  return count;
}

char* fetch_file(char* out, const char* url) {
  char request_url[12288];
  char* encoded = request_url;
  for (const char* current = url; *current; current++) {
    size_t needed = (*current == '(' || *current == ')') ? 3 : 1;
    if (needed >= sizeof(request_url) - (size_t)(encoded - request_url)) {
      return "URL is too long";
    }
    if (*current == '(') {
      *encoded++ = '%';
      *encoded++ = '2';
      *encoded++ = '8';
    } else if (*current == ')') {
      *encoded++ = '%';
      *encoded++ = '2';
      *encoded++ = '9';
    } else {
      *encoded++ = *current;
    }
  }
  *encoded = '\0';

  CURLcode result = curl_global_init(CURL_GLOBAL_ALL);
  if (result != CURLE_OK) {
    return (char*)curl_easy_strerror(result);
  }

  CURL* curl = curl_easy_init();
  if (!curl) {
    curl_global_cleanup();
    return "Failed to initialize curl";
  }

  curl_easy_setopt(curl, CURLOPT_URL, request_url);
  curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

  out[0] = '\0';
  char* p = out;
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &p);

  result = curl_easy_perform(curl);
  curl_easy_cleanup(curl);
  curl_global_cleanup();

  if (result != CURLE_OK) {
    return (char*)curl_easy_strerror(result);
  }

  return NULL;
}
