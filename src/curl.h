#pragma once

#include <stddef.h>

/**
 * @brief fetch a file using curl into a stack buffer.
 * @returns error message or NULL on ok
 * @param out buffer to write into
 * @param url url to get
 */
// modified from https://curl.se/libcurl/c/simple.html
char* fetch_file(char* out, const char* url);

size_t write_cb(void* ptr, size_t size, size_t nmemb, void* out);