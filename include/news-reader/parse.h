#pragma once
#include "helper.h"

typedef struct {
  short action_needed;
  char* title;
  char* body;
} NewsReaderArticle;

/**
 * @brief parse a news-reader article and write into a provided stack NewsReaderArticle
 * @param action_needed bool pointer to write this info to
 * @param title string pointer to write title to
 * @param body string pointer to write body to
 * @param data unparsed article
 */
static int news_reader_parse_article(
  short* action_needed, char* title, char* body, const char* data
) {
  char line[1024];
  const char* p = data;
  unsigned int line_length = 0;
  unsigned int body_length = 0;
  short in_body = 0;

  while (1) {
    if (*p != '\0' && *p != '\n') {
      if (line_length >= sizeof(line) - 1) return 1;
      line[line_length++] = *p++;
      continue;
    }

    line[line_length] = '\0';
    if (line_length > 0 && line[line_length - 1] == '\r') {
      line[--line_length] = '\0';
    }

    if (line[0] == ';') {
      in_body = !in_body;
    } else if (in_body && line_length > 0) {
      unsigned int needed = line_length + (body_length ? 1 : 0);
      if (body_length + needed >= 4096) return 1;
      if (body_length) body[body_length++] = '\n';
      for (unsigned int i = 0; i < line_length; i++) {
        body[body_length++] = line[i];
      }
      body[body_length] = '\0';
    } else if (__news_reader_internal_starts_with(line, "ACTION-NEEDED: ")) {
      if (action_needed) {
        *action_needed = __news_reader_internal_starts_with(line + 15, "true");
      }
    } else if (__news_reader_internal_starts_with(line, "TITLE: ")) {
      unsigned int title_length = line_length - 7;
      for (unsigned int i = 0; i < title_length; i++) {
        title[i] = line[i + 7];
      }
      title[title_length] = '\0';
    }

    if (*p == '\0') break;
    p++;
    line_length = 0;
  }

  body[body_length] = '\0';

  return 0;
}