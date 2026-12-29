#ifndef NEWS_BRAIN_H
#define NEWS_BRAIN_H

#include <stdint.h>

#ifdef _WIN32
  #ifdef NEWSBRAIN_EXPORTS
    #define NEWSBRAIN_EXPORT __declspec(dllexport)
  #else
    #define NEWSBRAIN_EXPORT __declspec(dllimport)
  #endif
#else
  #define NEWSBRAIN_EXPORT __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

// Library version string
NEWSBRAIN_EXPORT const char* newsbrain_get_version();

// Free string allocated by newsBrain
NEWSBRAIN_EXPORT void newsbrain_free_string(const char* str);

// Scan a URL directly: Downloads page, creates PageSkeleton, returns JSON string.
// Caller is responsible for freeing the string via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_scan_url(const char* url);

// Scan raw HTML string: Creates PageSkeleton from HTML, returns JSON string.
// Caller is responsible for freeing the string via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_scan_html(const char* html, const char* url);

// Full extraction pipeline for a URL:
// URL -> HTTP Fetch -> HTML Parser -> Page Scanner -> Candidate Detector ->
// Article Brain -> Article Rebuilder -> NewsArticle JSON.
// Caller is responsible for freeing the string via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_extract_article_url(const char* url);

// Full extraction pipeline for raw HTML:
// HTML -> HTML Parser -> Page Scanner -> Candidate Detector ->
// Article Brain -> Article Rebuilder -> NewsArticle JSON.
// Caller is responsible for freeing the string via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_extract_article_html(const char* html, const char* url);

// Unified platform-independent processing contract.
// Accepts JSON: {"url", "html", "source", "language", "country", "title_hint"}
// Returns JSON: {"success", "article_json", "confidence", "warnings", "errors"}
// Caller is responsible for freeing the string via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_process_article_json(const char* request_json);

// Pluggable HTTP fetcher callback for platforms (Android, iOS)
// If set, newsbrain will invoke this function to fetch HTML over HTTP/HTTPS.
// The callback returns a null-terminated UTF-8 string containing HTML or nullptr on error.
typedef const char* (*NewsBrainHttpFetchCallback)(const char* url);
NEWSBRAIN_EXPORT void newsbrain_set_http_fetcher(NewsBrainHttpFetchCallback callback);

// Classify an article and return NLP results as JSON string.
// Caller is responsible for freeing the string via newsbrain_free_string().
// JSON fields: category, subcategory, sentiment, event_type, keywords, entities, confidence
NEWSBRAIN_EXPORT const char* newsbrain_classify_article(const char* title, const char* content, const char* summary);

// Get just the category for an article.
// Caller is responsible for freeing the string via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_classify_category(const char* title, const char* content, const char* summary);

// Analyze sentiment of a text block.
// Returns a double value between -1.0 (negative) and 1.0 (positive).
NEWSBRAIN_EXPORT double newsbrain_analyze_sentiment(const char* text);

// Score whether an extracted page is a real news article (0.0 to 1.0).
NEWSBRAIN_EXPORT double newsbrain_score_article_quality(const char* title, const char* content, const char* summary);

// Full weighted article quality score [0, 1] matching the editorial pipeline weights.
// JSON not used — returns a plain double.
NEWSBRAIN_EXPORT double newsbrain_score_article_quality_full(const char* title, const char* content, const char* summary);

// Clean a news title by removing publisher attribution.
// Returns JSON: {"cleaned_title": "...", "attribution_detected": 0|1, "attribution_text": "...", "confidence": "high|medium|low", "cleaning_applied": 0|1}
// Caller frees via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_clean_title(const char* title, const char* source_name, const char* source_url, const char* site_name);

// Decode HTML entities (named, decimal &#8220;, hex &#x201C;, double-encoded).
// Returns decoded string. Caller frees via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_decode_html_entities(const char* text);

// Extract domain host from a URL (e.g. "https://www.example.com/path" -> "example.com").
// Returns domain string. Caller frees via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_extract_domain(const char* url);

// Convert a domain to a human-readable display name (Arabic/English).
// Returns name string. Caller frees via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_domain_to_name(const char* domain);

// Check if a publish date is within the last 3 months (fresh). Returns 1=fresh, 0=not fresh.
NEWSBRAIN_EXPORT int newsbrain_compute_freshness(const char* publish_date);

// Split plain text into paragraphs on blank-line boundaries.
// Returns JSON array of strings: ["para1", "para2", ...]. Caller frees via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_split_paragraphs(const char* text);

// Press-editor AI validation: returns 1 when the item looks like a real news
// article, 0 when it is a section header, category page, nav link, digest, or
// any non-article boilerplate. Works across Arabic and all languages.
// Parameters: title, content, summary, url (url may be nullptr).
NEWSBRAIN_EXPORT int newsbrain_is_real_news(const char* title, const char* content, const char* summary, const char* url);

// ---- Qwen3 0.6B Q4_K_M (optional offline text AI layer) ----
// NOTE: Exported C symbol names (`newsbrain_gemma_*`) are intentionally
// preserved for ABI and Dart FFI backward compatibility.
// Load the Qwen3 0.6B Q4_K_M GGUF text model into memory. Returns 0 on success, nonzero on failure.
NEWSBRAIN_EXPORT int newsbrain_gemma_load(const char* model_path, int32_t ctx_size, int32_t n_gpu_layers, int32_t n_threads);
// Unload the Qwen3 model and free memory.
NEWSBRAIN_EXPORT void newsbrain_gemma_unload();
// Returns 1 if the Qwen3 model is loaded, 0 otherwise.
NEWSBRAIN_EXPORT int newsbrain_gemma_is_loaded();
// Classify an article using Qwen3. Returns JSON string (caller frees with newsbrain_gemma_free_string).
NEWSBRAIN_EXPORT const char* newsbrain_gemma_classify(const char* title, const char* content, const char* summary);
// Analyze sentiment using Qwen3. Returns double between -1.0 and 1.0.
NEWSBRAIN_EXPORT double newsbrain_gemma_sentiment(const char* text);
// Summarize text using Qwen3. Returns JSON string (caller frees with newsbrain_gemma_free_string).
NEWSBRAIN_EXPORT const char* newsbrain_gemma_summarize(const char* text, int32_t max_length);
// Determine if item is real news using Qwen3. Returns 1 for real news, 0 otherwise.
NEWSBRAIN_EXPORT int newsbrain_gemma_is_real_news(const char* title, const char* content, const char* summary, const char* url);
// Get Qwen3 text embedding vector. Returns JSON string (caller frees via newsbrain_gemma_free_string).
NEWSBRAIN_EXPORT const char* newsbrain_gemma_embed(const char* text);
// Free a string allocated by newsbrain_gemma_* functions.
NEWSBRAIN_EXPORT void newsbrain_gemma_free_string(const char* str);
// Get Qwen3 backend version string.
NEWSBRAIN_EXPORT const char* newsbrain_gemma_version();
// Get last Qwen3 backend error message.
NEWSBRAIN_EXPORT const char* newsbrain_gemma_last_error();

// ---- Authoritative Image Intelligence & Enrichment Pipeline (NewsBrain C++) ----
// Enrich an article described by JSON ({article_id, url, title, summary, content,
// html, language, country, max_inline_images, skip_network}).
// Returns approved EnrichedArticle JSON. Caller frees via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_enrich_article_json(const char* article_json);

// Enrich an article directly from raw HTML.
// Caller frees via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_enrich_article_html(
    const char* html,
    const char* url,
    const char* title_hint,
    int32_t max_inline_images,
    int32_t skip_network
);

// Enrich an article directly from a URL.
// Caller frees via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_enrich_article_url(
    const char* url,
    int32_t max_inline_images
);

// Validate an image URL against NewsBrain blacklist/quality rules (1 = valid, 0 = invalid).
NEWSBRAIN_EXPORT int newsbrain_validate_image_url(const char* url);

// Return JSON array of diagnostic logs for an article ID or URL.
// Caller frees via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_get_image_diagnostics(const char* article_id_or_url);

// Clear NewsBrain C++ image intelligence caches and diagnostics.
NEWSBRAIN_EXPORT void newsbrain_clear_image_cache();

// Search for images matching [query] across multiple providers (Bing, DuckDuckGo,
// Google, Wikipedia, Wikimedia Commons) using NewsBrain C++ HTTP fetcher.
// Returns JSON array of ImageCandidate objects. Caller frees via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_search_images(
    const char* query,
    int32_t max_images,
    const char* language_hint
);

// ---- Independent Background News Updater C++ Engine ----
NEWSBRAIN_EXPORT void newsbrain_updater_init(const char* config_json);
NEWSBRAIN_EXPORT void newsbrain_updater_start();
NEWSBRAIN_EXPORT void newsbrain_updater_stop();
NEWSBRAIN_EXPORT int32_t newsbrain_updater_synchronize();
NEWSBRAIN_EXPORT void newsbrain_updater_set_interval(int32_t seconds);
NEWSBRAIN_EXPORT void newsbrain_updater_set_network_state(int32_t is_online, int32_t is_wifi);
NEWSBRAIN_EXPORT void newsbrain_updater_set_wifi_only(int32_t wifi_only);
NEWSBRAIN_EXPORT int32_t newsbrain_updater_is_running();
NEWSBRAIN_EXPORT int32_t newsbrain_updater_get_pending_count();
// Returns JSON {"articles":[...], "deletions":[...], "staged_cursor":"...", "staged_sync_ms":...}.
// Caller frees via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_updater_consume_pending_json();
NEWSBRAIN_EXPORT void newsbrain_updater_commit_cursor(const char* cursor, int64_t sync_ms);
// Returns status JSON. Caller frees via newsbrain_free_string().
NEWSBRAIN_EXPORT const char* newsbrain_updater_get_status_json();

#ifdef __cplusplus
}
#endif

#endif // NEWS_BRAIN_H
