#include "news-reader/helper.h"
#include "news-reader/parse.h"
#include "news-reader/url.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "curl.h"
#include "log.h"

void url(char* buf) {
  char* res = getenv("NEWS_READER_OVBERRIDE_URL");
  if (!res || !*res) {
    res = "https://raw.githubusercontent.com/redroselinux/news-reader/refs/heads/master/news/";
  }
  
  strcpy(buf, res);
}

int main(int argc, char** argv) {
  const char* article = NULL;

  if (argc > 1) {
    if (strcmp(argv[1], "--help") == 0) {
      puts(INFO "news-reader " VERSION);
      puts(   "  Run with no args to fetch the latest article.");
      puts(   "  News url can be overriden by setting NEWS_READER_OVBERRIDE_URL");
      puts(   "  You can read a specific article by passing it as the first arg");
      return 0;
    } else {
      article = argv[1];
    }
  }

  char _url[1024]; url(_url);
  news_reader_set_url(_url);

  if (!article) {
    puts(INFO "Getting latest post...");
    char latest_url[2048];
    char latest[4096] = {0};
    news_reader_latest_url(latest_url);
    char* res = fetch_file(latest, latest_url);
    if (res) {
      const char* prefix = "Error: ";
      char msg[__news_reader_internal_concat_string_size(prefix, res)];
      __news_reader_internal_concat_string(msg, prefix, res);

      fputs(ERROR, stdout);
      puts(msg);

      return 1;
    }

    latest[strcspn(latest, "\r\n")] = '\0';
    const char* canonical_latest_prefix =
      "https://github.com/redroselinux/news-reader/raw/refs/heads/master/news/";
    if (__news_reader_internal_starts_with(latest, canonical_latest_prefix)) {
      article = strrchr(latest, '/') + 1;
    } else {
      article = latest;
    }
  }

  char article_url[4096];
  if (__news_reader_internal_starts_with(article, "http://") ||
      __news_reader_internal_starts_with(article, "https://")) {
    snprintf(article_url, sizeof(article_url), "%s", article);
  } else {
    news_reader_article(article, article_url);
  }

  char f_article[8192];
  char* fetch_error = fetch_file(f_article, article_url);
  if (fetch_error) {
    fprintf(stderr, ERROR "Error: %s\n", fetch_error);
    return 1;
  }

  short act = 0;
  char title[1024] = "No title";
  char body[4096];
  if (news_reader_parse_article(&act, title, body, f_article)) {
    puts(ERROR "Article is too large or malformed.");
    return 1;
  }

  fputs(title, stdout);
  puts(act ? " \e[91maction needed\e[0m\n" : " \e[94mno action needed\e[0m\n");
  puts(body);

  return 0;
}