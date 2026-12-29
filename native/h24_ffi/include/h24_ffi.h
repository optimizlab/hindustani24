#pragma once

#include <stdint.h>

#if defined(_WIN32)
  #if defined(H24_FFI_EXPORTS)
    #define H24_API __declspec(dllexport)
  #else
    #define H24_API __declspec(dllimport)
  #endif
#else
  #define H24_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

/// Returns the newsBrain engine version string (static lifetime, do not free).
H24_API const char* h24_engine_version(void);

/// Frees any heap-allocated UTF-8 string returned by h24_* functions.
H24_API void h24_free_string(char* ptr);

/// ── newsBrain C++ engine: crawl + extract + validate ──
/// Scans a URL: downloads HTML, builds PageSkeleton, returns JSON.
/// Caller must free with h24_free_string.
H24_API char* h24_scan_url(const char* url);

/// Scans raw HTML string: builds PageSkeleton from HTML, returns JSON.
/// Caller must free with h24_free_string.
H24_API char* h24_scan_html(const char* html, const char* base_url);

/// Full extraction pipeline: URL → fetch → parse → scan → detect → classify →
/// rebuild → NewsArticle JSON. Returns article JSON.
/// Caller must free with h24_free_string.
H24_API char* h24_extract_article_url(const char* url);

/// Full extraction pipeline from raw HTML → NewsArticle JSON.
/// Caller must free with h24_free_string.
H24_API char* h24_extract_article_html(const char* html, const char* base_url);

/// Unified processing contract: accepts JSON request, returns processing result JSON.
/// Caller must free with h24_free_string.
H24_API char* h24_process_article_json(const char* request_json);

/// ── Validation ──
/// Returns 1 when the item looks like a real news article, 0 for boilerplate.
/// Parameters: title, content, summary, url (url may be nullptr).
H24_API int32_t h24_is_real_news(const char* title, const char* content,
                                 const char* summary, const char* url);

/// Scores article quality 0.0 to 1.0.
H24_API double h24_score_article_quality(const char* title, const char* content,
                                          const char* summary);

/// Classifies article NLP: category, subcategory, sentiment, keywords, entities.
/// Caller must free with h24_free_string.
H24_API char* h24_classify_article(const char* title, const char* content,
                                   const char* summary);

/// Returns just the category string. Caller must free with h24_free_string.
H24_API char* h24_classify_category(const char* title, const char* content,
                                    const char* summary);

/// Analyzes sentiment: returns double between -1.0 and 1.0.
H24_API double h24_analyze_sentiment(const char* text);

/// ── Autonomous crawler + publisher (YallaNews Updater pipeline) ──
/// Initialize the background updater with config JSON:
/// {"base_url","sources":[...],"language","sync_interval_seconds","max_articles_per_sync","wifi_only"}
/// Caller must free with h24_free_string.
H24_API char* h24_updater_init(const char* config_json);

/// Start the background crawl+push worker thread.
H24_API void h24_updater_start(void);

/// Stop the background worker thread.
H24_API void h24_updater_stop(void);

/// Run one crawl+push pass immediately. Returns 1 on success, 0 otherwise.
H24_API int32_t h24_updater_synchronize(void);

/// Returns updater status JSON. Caller must free with h24_free_string.
H24_API char* h24_updater_status(void);

/// Returns 1 if the updater worker is running, 0 otherwise.
H24_API int32_t h24_updater_is_running(void);

/// Set sync interval in seconds.
H24_API void h24_updater_set_interval(int32_t seconds);

/// Set network state (online, wifi).
H24_API void h24_updater_set_network(int32_t is_online, int32_t is_wifi);

/// Set wifi-only mode.
H24_API void h24_updater_set_wifi_only(int32_t wifi_only);

#ifdef __cplusplus
}
#endif
