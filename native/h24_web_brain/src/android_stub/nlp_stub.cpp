// Android stub implementations for newsBrain NLP functions
// The full implementations live in hybrid_intelligence.cpp which uses <filesystem>
// (incompatible with Android NDK). These stubs provide basic functionality.

#include <string>
#include <cctype>

// Simple keyword-based category classification
std::string classify_category(const std::string& title,
                              const std::string& content,
                              const std::string& summary,
                              double& confidence) {
  std::string text = title + " " + content + " " + summary;
  std::string lower;
  lower.reserve(text.size());
  for (char c : text) lower += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

  const char* categories[] = {"politics", "sports", "entertainment", "business",
                              "technology", "health", "science", "world", "india"};
  const char* keywords[][5] = {
      {"election", "govt", "minister", "parliament", "bjp"},
      {"cricket", "match", "player", "team", "trophy"},
      {"movie", "film", "actor", "actress", "bollywood"},
      {"stock", "market", "economy", "finance", "bank"},
      {"tech", "software", "ai", "digital", "app"},
      {"hospital", "doctor", "medicine", "health", "covid"},
      {"research", "study", "discovery", "space", "climate"},
      {"international", "global", "foreign", "war", "peace"},
      {"delhi", "mumbai", "india", "bharat", "national"}};

  int best = -1;
  int bestCount = 0;
  for (int i = 0; i < 9; ++i) {
    int count = 0;
    for (int j = 0; j < 5; ++j) {
      if (lower.find(keywords[i][j]) != std::string::npos) count++;
    }
    if (count > bestCount) { bestCount = count; best = i; }
  }

  confidence = bestCount > 0 ? 0.6 + (bestCount * 0.08) : 0.3;
  return best >= 0 ? categories[best] : "india";
}

// Simple sentiment analysis
double analyze_sentiment(const std::string& text) {
  std::string lower;
  lower.reserve(text.size());
  for (char c : text) lower += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

  const char* positive[] = {"good", "great", "excellent", "amazing", "win", "success",
                            "positive", "growth", "rise", "up", "best", "top"};
  const char* negative[] = {"bad", "terrible", "awful", "fail", "crisis", "negative",
                            "decline", "fall", "down", "worst", "loss", "death"};

  int pos = 0, neg = 0;
  for (const char* w : positive) {
    size_t p = 0;
    while ((p = lower.find(w, p)) != std::string::npos) { pos++; p++; }
  }
  for (const char* w : negative) {
    size_t p = 0;
    while ((p = lower.find(w, p)) != std::string::npos) { neg++; p++; }
  }

  int total = pos + neg;
  if (total == 0) return 0.0;
  return static_cast<double>(pos - neg) / static_cast<double>(total);
}

// NLP analysis stub
std::string analyze_article_nlp(const std::string& title,
                                const std::string& content,
                                const std::string& summary) {
  double conf = 0.0;
  std::string cat = classify_category(title, content, summary, conf);
  double sent = analyze_sentiment(title + " " + content);
  return "{\"category\":\"" + cat + "\",\"confidence\":" +
         std::to_string(conf) + ",\"sentiment\":" + std::to_string(sent) + "}";
}
