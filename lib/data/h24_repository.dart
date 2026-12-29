import 'dart:convert';
import '../models/h24_models.dart';
import '../services/h24_api_service.dart';
import '../services/h24_ffi_service.dart';

/// Single source of truth for Hindustani24 data.
///
/// All data comes from the live PHP + MySQL REST API (`H24ApiService`),
/// augmented by real-time web crawling of source URLs via the YallaNews
/// newsBrain C++ engine exposed through Flutter FFI (`H24FfiService`).
///
/// Pipeline: source URL → newsBrain crawl → extract article → validate
/// (isRealNews) → classify (classifyCategory) → push to API server.
///
/// No static/sample data is bundled.
class H24Repository {
  H24Repository._();
  static final H24Repository instance = H24Repository._();

  final H24ApiService _api = H24ApiService.instance;
  final H24FfiService _ffi = H24FfiService.instance;

  // Caches
  List<NewsArticle> _news = [];
  List<VideoNewsItem> _videos = [];
  List<ClassifiedListing> _classifieds = [];
  List<CommunityPost> _posts = [];
  List<Map<String, dynamic>> _sources = [];

  bool _newsLoaded = false;
  bool _sourcesLoaded = false;

  // -----------------------------------------------------------------------
  // Sources (real news website URLs exposed by the API)
  // -----------------------------------------------------------------------

  /// Returns distinct source URLs reported by the API.
  Future<List<Map<String, dynamic>>> fetchSources({int limit = 50}) async {
    if (_sourcesLoaded && _sources.isNotEmpty) return _sources;
    final news = await _api.fetchNews(language: 'hi', limit: limit);
    final seen = <String>{};
    final list = <Map<String, dynamic>>[];
    for (final n in news) {
      final url = n.sourceUrl.trim();
      if (url.isEmpty || seen.contains(url)) continue;
      seen.add(url);
      list.add({
        'url': url,
        'source_name': n.sourceName,
        'category': n.categoryId,
        'language': 'hi',
      });
    }
    _sources = list;
    _sourcesLoaded = true;
    return _sources;
  }

  // -----------------------------------------------------------------------
  // News: API-backed + newsBrain crawl + validate + push
  // -----------------------------------------------------------------------

  Future<List<NewsArticle>> fetchNews({
    String category = 'all',
    String language = 'hi',
    bool breakingOnly = false,
    String? query,
    int page = 1,
    int limit = 20,
  }) async {
    final apiNews = await _api.fetchNews(
      category: category,
      language: language,
      breakingOnly: breakingOnly,
      query: query,
      page: page,
      limit: limit,
    );
    _news = apiNews;
    _newsLoaded = true;
    return _news;
  }

  /// Crawls every live source URL reported by the API using the newsBrain C++
  /// engine: fetch → HTML parse → PageSkeleton → candidate detection →
  /// article classification → rebuild → NewsArticle. Each extracted article is
  /// validated with `isRealNews` before being returned.
  Future<List<NewsArticle>> crawlSources({
    int maxPerSource = 5,
    String language = 'hi',
  }) async {
    final sources = await fetchSources(limit: 50);
    final crawled = <NewsArticle>[];
    for (final src in sources) {
      final url = (src['url'] ?? '').toString().trim();
      if (url.isEmpty) continue;
      try {
        final jsonStr = _ffi.extractArticleUrl(url);
        final decoded = jsonDecode(jsonStr);
        if (decoded is! Map) continue;

        final title = (decoded['title'] ?? '').toString().trim();
        final content = (decoded['content'] ?? decoded['summary'] ?? '').toString().trim();
        final summary = (decoded['summary'] ?? '').toString().trim();

        // Validate: must be real news, not boilerplate/nav/digest.
        if (_ffi.isRealNews(title, content, summary, url: url) == 0) continue;

        // Score quality: skip low-quality extractions.
        final quality = _ffi.scoreArticleQuality(title, content, summary);
        if (quality < 0.25) continue;

        final art = _articleFromNewsBrainJson(decoded, language: language, sourceUrl: url);
        if (art != null) crawled.add(art);
      } catch (_) {
        // Skip sources that fail to crawl; continue with the next.
      }
    }
    return crawled;
  }

  /// Extracts and validates a single article from a live article URL via the
  /// newsBrain pipeline. Returns null if the page is not real news.
  Future<NewsArticle?> extractArticleUrl(String url, {String language = 'hi'}) async {
    try {
      final jsonStr = _ffi.extractArticleUrl(url);
      final decoded = jsonDecode(jsonStr);
      if (decoded is! Map) return null;

      final title = (decoded['title'] ?? '').toString().trim();
      final content = (decoded['content'] ?? decoded['summary'] ?? '').toString().trim();
      final summary = (decoded['summary'] ?? '').toString().trim();

      if (_ffi.isRealNews(title, content, summary, url: url) == 0) return null;

      return _articleFromNewsBrainJson(decoded, language: language, sourceUrl: url);
    } catch (_) {
      return null;
    }
  }

  /// Pushes a crawled [NewsArticle] to the REST API server
  /// (`base_url/news/create.php`).
  Future<bool> pushArticle(NewsArticle article) async {
    try {
      final resp = await _api.createArticle(article);
      return resp;
    } catch (_) {
      return false;
    }
  }

  /// Starts the autonomous crawl→push pipeline following the YallaNews Updater
  /// pattern: the C++20 worker thread periodically crawls every configured
  /// source and pushes extracted articles directly to the REST API
  /// (`base_url/news/create.php`).
  ///
  /// Returns the updater init response JSON.
  Future<String> startAutonomousCrawl({
    int syncIntervalSeconds = 300,
    int maxArticlesPerSync = 20,
    String language = 'hi',
    bool wifiOnly = false,
  }) async {
    // Gather source URLs from the server's sources table.
    final apiSources = await _api.fetchSources(language: language, limit: 50);
    final sources = <String>[];
    for (final s in apiSources) {
      final uri = (s['base_uri'] ?? s['feed_url'] ?? s['url'] ?? '').toString().trim();
      if (uri.isNotEmpty) sources.add(uri);
    }
    // Fallback: derive sources from recently published news.
    if (sources.isEmpty) {
      final news = await _api.fetchNews(language: language, limit: 50);
      final seen = <String>{};
      for (final n in news) {
        final u = n.sourceUrl.trim();
        if (u.isNotEmpty && seen.add(u)) sources.add(u);
      }
    }
    // Fallback: well-known Indian news sources when the API is unreachable.
    if (sources.isEmpty) {
      sources.addAll(const [
        'https://www.ndtv.com',
        'https://www.thehindu.com',
        'https://www.indiatoday.in',
        'https://www.hindustantimes.com',
        'https://www.timesofindia.indiatimes.com',
        'https://www.thequint.com',
        'https://www.zeenews.india.com',
        'https://www.abplive.com',
        'https://www.indianexpress.com',
        'https://www.news18.com',
      ]);
    }

    final config = <String, dynamic>{
      'base_url': _api.baseUrl,
      'sources': sources,
      'language': language,
      'sync_interval_seconds': syncIntervalSeconds,
      'max_articles_per_sync': maxArticlesPerSync,
      'wifi_only': wifiOnly,
    };
    final configJson = jsonEncode(config);

    print('[H24Repository] Starting autonomous crawl with config: $configJson');
    print('[H24Repository] Sources count: ${sources.length}');

    final initResp = _ffi.updaterInit(configJson);
    print('[H24Repository] Updater init response: $initResp');
    _ffi.updaterSetInterval(syncIntervalSeconds);
    _ffi.updaterSetNetwork(true, !wifiOnly);
    _ffi.updaterSetWifiOnly(wifiOnly);
    _ffi.updaterStart();
    return initResp;
  }

  /// Stops the autonomous updater worker thread.
  void stopAutonomousCrawl() {
    _ffi.updaterStop();
  }

  /// Returns the updater status JSON (running, pushed_count, logs, …).
  String updaterStatus() => _ffi.updaterStatus();

  /// Returns 1 if the updater worker is running, 0 otherwise.
  int updaterIsRunning() => _ffi.updaterIsRunning();

  NewsArticle? _articleFromNewsBrainJson(Map<dynamic, dynamic> raw,
      {required String language, required String sourceUrl}) {
    final title = (raw['title'] ?? '').toString().trim();
    if (title.isEmpty) return null;
    final content = (raw['content'] ?? raw['summary'] ?? '').toString().trim();
    final summary = (raw['summary'] ?? '').toString().trim();
    final sourceName = (raw['source_name'] ?? '').toString().trim();
    final category = (raw['category'] ?? 'india').toString().trim();
    final imageUrl = (raw['image_url'] ?? '').toString().trim();
    final id = (raw['id'] ?? 'nb_${sourceUrl.hashCode}').toString();

    // Classify via newsBrain NLP if category is generic.
    final classifiedCategory = _ffi.classifyCategory(title, content, summary);
    final effectiveCategory = category == 'india' || category.isEmpty
        ? classifiedCategory
        : category;

    return NewsArticle(
      id: id,
      categoryId: effectiveCategory.isEmpty ? 'india' : effectiveCategory,
      titleHi: title,
      titleEn: title,
      summaryHi: summary.isEmpty ? title : summary,
      summaryEn: summary.isEmpty ? title : summary,
      bodyHi: content.isEmpty ? title : content,
      bodyEn: content.isEmpty ? title : content,
      sourceName: sourceName.isEmpty ? 'Hindustani24' : sourceName,
      sourceUrl: sourceUrl,
      authorHi: '',
      authorEn: '',
      timeHi: 'ताज़ा अपडेट',
      timeEn: 'Just now',
      imageUrl: imageUrl,
    );
  }

  // -----------------------------------------------------------------------
  // Videos / classifieds / community: API only (no static fallback)
  // -----------------------------------------------------------------------

  Future<List<VideoNewsItem>> fetchVideos({String language = 'hi'}) async {
    _videos = await _api.fetchVideos(language: language);
    return _videos;
  }

  Future<List<ClassifiedListing>> fetchClassifieds({String category = 'all'}) async {
    _classifieds = await _api.fetchClassifieds(category: category);
    return _classifieds;
  }

  Future<List<CommunityPost>> fetchCommunityPosts() async {
    _posts = await _api.fetchCommunityPosts();
    return _posts;
  }

  // -----------------------------------------------------------------------
  // Read-only snapshots for UI
  // -----------------------------------------------------------------------

  List<NewsArticle> get news => List.unmodifiable(_news);
  List<VideoNewsItem> get videos => List.unmodifiable(_videos);
  List<ClassifiedListing> get classifieds => List.unmodifiable(_classifieds);
  List<CommunityPost> get posts => List.unmodifiable(_posts);
  List<Map<String, dynamic>> get sources => List.unmodifiable(_sources);

  bool get isNewsLoaded => _newsLoaded;

  void clearCache() {
    _news = [];
    _videos = [];
    _classifieds = [];
    _posts = [];
    _sources = [];
    _newsLoaded = false;
    _sourcesLoaded = false;
  }
}
