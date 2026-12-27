#pragma once

static unsigned long long __news_reader_internal_string_length(const char* s) {
  unsigned long long counter = 0;
  while (s[counter] != '\0') counter++;
  return counter;
}

static short __news_reader_internal_starts_with(const char* line, const char* start) {
  while (*start != '\0') {
    if (*line++ != *start++) return 0;
  }
  return 1;
}

static unsigned long long __news_reader_internal_concat_string_size(
  const char* s1, const char* s2
) {
  return (
    __news_reader_internal_string_length(s1) +
    __news_reader_internal_string_length(s2) + 1
  );
}

static void __news_reader_internal_concat_string(
  char* out, const char* s1, const char* s2
) {
  while (*s1 != '\0') *out++ = *s1++;
  while (*s2 != '\0') *out++ = *s2++;
  *out = '\0';
}