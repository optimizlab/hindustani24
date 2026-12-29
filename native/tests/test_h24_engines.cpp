#include <cassert>
#include <iostream>
#include <vector>

#include "h24_ai_engine.h"
#include "h24_cache_engine.h"
#include "h24_content_engine.h"
#include "h24_core.h"
#include "h24_feed_engine.h"
#include "h24_ffi.h"
#include "h24_media_engine.h"
#include "h24_search_engine.h"
#include "h24_web_brain.h"

int main() {
  // 1. h24_core: Hindi & English detection
  assert(h24::detect_language("संसद में आज पेश होगा नया बिल") == h24::Language::Hindi);
  assert(h24::detect_language("Parliament tables new reform bill") == h24::Language::English);
  assert(h24::normalize_text("  Hello   WORLD \n") == "hello world");

  // 2. h24_feed_engine: deduplication & breaking priority
  std::vector<h24::FeedItem> items = {
      {"1", "india", 1000, false, false, 0.2, 0.0},
      {"1", "india", 1000, false, false, 0.2, 0.0},  // duplicate
      {"2", "breaking", 900, true, false, 0.5, 0.0},
  };
  h24::rank_and_dedupe(items, 2000);
  assert(items.size() == 2);
  assert(items[0].id == "2");  // breaking story ranks first

  // 3. h24_search_engine: bilingual search
  const double s1 = h24::score_query_match("संसद", "संसद में आज अहम बहस", "विस्तार से पढ़ें", "भारत");
  const double s2 = h24::score_query_match("cricket", "Parliament session", "Debate continues", "politics");
  assert(s1 > 0.0);
  assert(s2 == 0.0);

  // 4. h24_content_engine: HTML strip & reading time
  assert(h24::strip_html("<p>Hello &amp; <b>Namaste</b></p>") == "Hello & Namaste");
  assert(h24::estimate_reading_minutes("Word one two three", h24::Language::English) == 1);

  // 5. h24_media_engine: URL validation & data saver
  assert(h24::is_valid_media_url("https://cdn.hindustani24.com/img.jpg"));
  assert(!h24::is_valid_media_url("javascript:alert(1)"));
  const auto saver_url = h24::build_responsive_image_url("https://cdn.hindustani24.com/a.jpg", 800, true);
  assert(saver_url.find("w=400") != std::string::npos);

  // 6. h24_cache_engine: LRU + TTL
  h24::CacheEngine cache(2);
  cache.put("a", "1", 100, 10);
  cache.put("b", "2", 100, 10);
  cache.put("c", "3", 100, 10);  // evicts "a"
  assert(!cache.get("a", 101).has_value());
  assert(cache.get("b", 105).value() == "2");
  assert(!cache.get("b", 115).has_value());  // expired

  // 7. FFI C-ABI smoke check
  assert(h24_detect_language("भारत की खबर") == 1);
  char* norm = h24_normalize_text("  Hindustani24  ");
  assert(std::string(norm) == "hindustani24");
  h24_free_string(norm);

  // 8. h24_ai_engine: on-device summary & topic classification
  char* ai_sum = h24_ai_summarize("First key sentence in Parliament today. Second important update on digital services. Third minor note.", 2);
  assert(std::string(ai_sum).find("First key sentence") != std::string::npos);
  h24_free_string(ai_sum);

  char* ai_cat = h24_ai_classify_topic("Team India wins cricket match", "Great bowling");
  assert(std::string(ai_cat) == "sports");
  h24_free_string(ai_cat);

  // 9. h24_web_brain: real HTML website crawling + extraction
  const char* sample_html =
      "<html><body>"
      "<a href=\"/india/parliament-digital-reform-bill\">Parliament Tables Landmark Digital Infrastructure Reform Bill Today</a>"
      "</body></html>";
  char* crawled_json = h24_crawl_html(sample_html, "https://www.hindustani24.com", 5);
  assert(std::string(crawled_json).find("Parliament Tables Landmark") != std::string::npos);
  h24_free_string(crawled_json);

  // 10. h24_updater: init + status (no live network, no thread)
  char* init_resp = h24_updater_init(R"({"base_url":"https://api.inoov.com/hindustani24","sources":["https://www.ndtv.com"],"language":"hi","sync_interval_seconds":60,"max_articles_per_sync":5,"wifi_only":false})");
  std::cout << "Updater init: " << init_resp << std::endl;
  h24_free_string(init_resp);

  int running = h24_updater_is_running();
  assert(running == 0);  // not started yet

  char* status = h24_updater_status();
  std::cout << "Updater status: " << status << std::endl;
  h24_free_string(status);

  std::cout << "All Hindustani24 C++20 engine tests PASSED (" << h24_engine_version() << ")\n";
  return 0;
}
