#include "h24_ffi.h"

#include "news_brain.h"

#include <cstdlib>
#include <cstring>
#include <string>

namespace {

char* dup_cstr(const std::string& s) {
  auto* buf = static_cast<char*>(std::malloc(s.size() + 1));
  if (!buf) return nullptr;
  std::memcpy(buf, s.data(), s.size());
  buf[s.size()] = '\0';
  return buf;
}

const char* safe_cstr(const char* p) {
  return p ? p : "";
}

}  // namespace

extern "C" {

const char* h24_engine_version(void) {
  return newsbrain_get_version();
}

void h24_free_string(char* ptr) {
  newsbrain_free_string(ptr);
}

char* h24_scan_url(const char* url) {
  const char* res = newsbrain_scan_url(safe_cstr(url));
  if (!res) return dup_cstr("{}");
  std::string s(res);
  newsbrain_free_string(const_cast<char*>(res));
  return dup_cstr(s);
}

char* h24_scan_html(const char* html, const char* base_url) {
  const char* res = newsbrain_scan_html(safe_cstr(html), safe_cstr(base_url));
  if (!res) return dup_cstr("{}");
  std::string s(res);
  newsbrain_free_string(const_cast<char*>(res));
  return dup_cstr(s);
}

char* h24_extract_article_url(const char* url) {
  const char* res = newsbrain_extract_article_url(safe_cstr(url));
  if (!res) return dup_cstr("{}");
  std::string s(res);
  newsbrain_free_string(const_cast<char*>(res));
  return dup_cstr(s);
}

char* h24_extract_article_html(const char* html, const char* base_url) {
  const char* res = newsbrain_extract_article_html(safe_cstr(html), safe_cstr(base_url));
  if (!res) return dup_cstr("{}");
  std::string s(res);
  newsbrain_free_string(const_cast<char*>(res));
  return dup_cstr(s);
}

char* h24_process_article_json(const char* request_json) {
  const char* res = newsbrain_process_article_json(safe_cstr(request_json));
  if (!res) return dup_cstr("{\"success\":false,\"errors\":[\"null_response\"]}");
  std::string s(res);
  newsbrain_free_string(const_cast<char*>(res));
  return dup_cstr(s);
}

int32_t h24_is_real_news(const char* title, const char* content,
                         const char* summary, const char* url) {
  return newsbrain_is_real_news(safe_cstr(title), safe_cstr(content),
                                safe_cstr(summary), safe_cstr(url));
}

double h24_score_article_quality(const char* title, const char* content,
                                  const char* summary) {
  return newsbrain_score_article_quality(safe_cstr(title), safe_cstr(content),
                                         safe_cstr(summary));
}

char* h24_classify_article(const char* title, const char* content,
                           const char* summary) {
  const char* res = newsbrain_classify_article(safe_cstr(title), safe_cstr(content),
                                               safe_cstr(summary));
  if (!res) return dup_cstr("{}");
  std::string s(res);
  newsbrain_free_string(const_cast<char*>(res));
  return dup_cstr(s);
}

char* h24_classify_category(const char* title, const char* content,
                            const char* summary) {
  const char* res = newsbrain_classify_category(safe_cstr(title), safe_cstr(content),
                                                safe_cstr(summary));
  if (!res) return dup_cstr("\"general\"");
  std::string s(res);
  newsbrain_free_string(const_cast<char*>(res));
  return dup_cstr(s);
}

double h24_analyze_sentiment(const char* text) {
  return newsbrain_analyze_sentiment(safe_cstr(text));
}

char* h24_updater_init(const char* config_json) {
  newsbrain_updater_init(safe_cstr(config_json));
  return dup_cstr(std::string("{\"ok\":true}"));
}

void h24_updater_start(void) {
  newsbrain_updater_start();
}

void h24_updater_stop(void) {
  newsbrain_updater_stop();
}

int32_t h24_updater_synchronize(void) {
  return newsbrain_updater_synchronize();
}

char* h24_updater_status(void) {
  const char* res = newsbrain_updater_get_status_json();
  if (!res) return dup_cstr("{}");
  std::string s(res);
  newsbrain_free_string(const_cast<char*>(res));
  return dup_cstr(s);
}

int32_t h24_updater_is_running(void) {
  return newsbrain_updater_is_running();
}

void h24_updater_set_interval(int32_t seconds) {
  newsbrain_updater_set_interval(seconds);
}

void h24_updater_set_network(int32_t is_online, int32_t is_wifi) {
  newsbrain_updater_set_network_state(is_online, is_wifi);
}

void h24_updater_set_wifi_only(int32_t wifi_only) {
  newsbrain_updater_set_wifi_only(wifi_only);
}

}  // extern "C"
