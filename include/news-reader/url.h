#pragma once
#include "helper.h"

static char url_base[1024];

static void news_reader_set_url(const char* url) {
  unsigned long long length = __news_reader_internal_string_length(url);
  const char* separator = length > 0 && url[length - 1] == '/' ? "" : "/";
  __news_reader_internal_concat_string(url_base, url, separator);
}

static void news_reader_latest_url(char* result) {
  __news_reader_internal_concat_string(result, url_base, "latest");
}

static void news_reader_article(const char* name, char* result) {
  __news_reader_internal_concat_string(result, url_base, name);
}