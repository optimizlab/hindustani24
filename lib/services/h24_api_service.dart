import 'dart:convert';
import 'package:http/http.dart' as http;
import '../models/h24_models.dart';

/// HTTP client for the Hindustani24 PHP + MySQL REST API.
/// Default live endpoint: https://api.inoov.com/hindustani24
class H24ApiService {
  H24ApiService._();
  static final H24ApiService instance = H24ApiService._();

  String baseUrl = 'https://api.inoov.com/hindustani24';

  void setBaseUrl(String url) {
    final trimmed = url.trim().replaceAll(RegExp(r'/+$'), '');
    if (trimmed.isNotEmpty) {
      baseUrl = trimmed;
    }
  }

  Future<bool> checkHealth() async {
    try {
      final res = await http
          .get(Uri.parse('$baseUrl/health.php'))
          .timeout(const Duration(seconds: 6));
      if (res.statusCode != 200) return false;
      final data = jsonDecode(res.body);
      return data is Map<String, dynamic> && data['success'] == true;
    } catch (_) {
      return false;
    }
  }

  Future<List<NewsArticle>> fetchNews({
    String category = 'all',
    String language = 'hi',
    bool breakingOnly = false,
    String? query,
    int page = 1,
    int limit = 20,
  }) async {
    try {
      final qp = <String, String>{
        'category': category,
        'language': language,
        'page': '$page',
        'limit': '$limit',
      };
      if (breakingOnly) qp['breaking'] = '1';
      if (query != null && query.trim().isNotEmpty) qp['q'] = query.trim();

      final uri = Uri.parse('$baseUrl/news/list.php').replace(queryParameters: qp);
      final res = await http.get(uri).timeout(const Duration(seconds: 8));
      if (res.statusCode != 200) return [];
      final decoded = jsonDecode(res.body);
      if (decoded is! Map<String, dynamic> || decoded['success'] != true) return [];
      final list = decoded['news'] as List<dynamic>? ?? [];
      return list.map((raw) {
        final m = raw as Map<String, dynamic>;
        final title = (m['title'] ?? '').toString();
        final summary = (m['summary'] ?? '').toString();
        final content = (m['content'] ?? summary).toString();
        return NewsArticle(
          id: (m['id'] ?? '').toString(),
          categoryId: (m['category'] ?? 'india').toString(),
          titleHi: title,
          titleEn: title,
          summaryHi: summary,
          summaryEn: summary,
          bodyHi: content,
          bodyEn: content,
          sourceName: (m['source_name'] ?? 'Hindustani24').toString(),
          sourceUrl: (m['source_url'] ?? '').toString(),
          authorHi: (m['author'] ?? '').toString(),
          authorEn: (m['author'] ?? '').toString(),
          timeHi: 'ताज़ा अपडेट',
          timeEn: 'Just now',
          imageUrl: (m['image_url'] ?? '').toString(),
          isBreaking: m['is_breaking'] == 1 || m['is_breaking'] == true,
          isHero: m['is_hero'] == 1 || m['is_hero'] == true,
          isSponsored: m['is_sponsored'] == 1 || m['is_sponsored'] == true,
        );
      }).toList();
    } catch (_) {
      return [];
    }
  }

  /// Returns live source URLs (base_uri / feed_url) configured on the server.
  Future<List<Map<String, dynamic>>> fetchSources({
    String language = 'hi',
    int limit = 50,
  }) async {
    try {
      final uri = Uri.parse('$baseUrl/sources/list.php')
          .replace(queryParameters: {'language': language, 'limit': '$limit'});
      final res = await http.get(uri).timeout(const Duration(seconds: 8));
      if (res.statusCode != 200) return [];
      final decoded = jsonDecode(res.body);
      if (decoded is! Map<String, dynamic> || decoded['success'] != true) return [];
      final list = decoded['sources'] as List<dynamic>? ?? [];
      return list.cast<Map<String, dynamic>>();
    } catch (_) {
      return [];
    }
  }

  Future<List<VideoNewsItem>> fetchVideos({String language = 'hi'}) async {
    try {
      final uri = Uri.parse('$baseUrl/videos/list.php')
          .replace(queryParameters: {'language': language});
      final res = await http.get(uri).timeout(const Duration(seconds: 8));
      if (res.statusCode != 200) return [];
      final decoded = jsonDecode(res.body);
      if (decoded is! Map<String, dynamic> || decoded['success'] != true) return [];
      final list = decoded['videos'] as List<dynamic>? ?? [];
      return list.map((raw) {
        final m = raw as Map<String, dynamic>;
        final title = (m['title'] ?? '').toString();
        final caption = (m['caption'] ?? '').toString();
        return VideoNewsItem(
          id: (m['id'] ?? '').toString(),
          category: (m['category'] ?? 'india').toString(),
          titleHi: title,
          titleEn: title,
          captionHi: caption,
          captionEn: caption,
          duration: (m['duration'] ?? '0:45').toString(),
          views: (m['views'] ?? '0').toString(),
          thumbUrl: (m['thumb_url'] ?? '').toString(),
          relatedArticleId: (m['related_article_id'] ?? '').toString(),
        );
      }).toList();
    } catch (_) {
      return [];
    }
  }

  Future<List<ClassifiedListing>> fetchClassifieds({String category = 'all'}) async {
    try {
      final uri = Uri.parse('$baseUrl/classifieds/list.php')
          .replace(queryParameters: {'category': category});
      final res = await http.get(uri).timeout(const Duration(seconds: 8));
      if (res.statusCode != 200) return [];
      final decoded = jsonDecode(res.body);
      if (decoded is! Map<String, dynamic> || decoded['success'] != true) return [];
      final list = decoded['listings'] as List<dynamic>? ?? [];
      return list.map((raw) {
        final m = raw as Map<String, dynamic>;
        final title = (m['title'] ?? '').toString();
        return ClassifiedListing(
          id: (m['id'] ?? '').toString(),
          categoryId: (m['category'] ?? 'jobs').toString(),
          titleHi: title,
          titleEn: title,
          price: (m['price'] ?? '').toString(),
          location: (m['location'] ?? '').toString(),
          sellerName: (m['seller_name'] ?? 'Hindustani24 User').toString(),
          isFeatured: m['is_featured'] == 1 || m['is_featured'] == true,
          isVerified: m['is_verified'] == 1 || m['is_verified'] == true,
        );
      }).toList();
    } catch (_) {
      return [];
    }
  }

  Future<bool> createClassified({
    required String title,
    required String price,
    String category = 'jobs',
    String location = 'New Delhi',
    String language = 'hi',
  }) async {
    try {
      final res = await http
          .post(
            Uri.parse('$baseUrl/classifieds/create.php'),
            headers: {'Content-Type': 'application/json'},
            body: jsonEncode({
              'title': title,
              'price': price,
              'category': category,
              'location': location,
              'language': language,
            }),
          )
          .timeout(const Duration(seconds: 8));
      if (res.statusCode != 201 && res.statusCode != 200) return false;
      final decoded = jsonDecode(res.body);
      return decoded is Map<String, dynamic> && decoded['success'] == true;
    } catch (_) {
      return false;
    }
  }

  Future<bool> createArticle(NewsArticle article) async {
    try {
      final res = await http
          .post(
            Uri.parse('$baseUrl/news/create.php'),
            headers: {'Content-Type': 'application/json'},
            body: jsonEncode({
              'id': article.id,
              'title': article.titleHi,
              'summary': article.summaryHi,
              'content': article.bodyHi,
              'source_name': article.sourceName,
              'source_url': article.sourceUrl,
              'category': article.categoryId,
              'language': 'hi',
              'author': article.authorHi,
              'image_url': article.imageUrl,
              'is_breaking': article.isBreaking ? 1 : 0,
              'is_hero': article.isHero ? 1 : 0,
              'is_sponsored': article.isSponsored ? 1 : 0,
              'status': 'published',
            }),
          )
          .timeout(const Duration(seconds: 8));
      if (res.statusCode != 201 && res.statusCode != 200) return false;
      final decoded = jsonDecode(res.body);
      return decoded is Map<String, dynamic> && decoded['success'] == true;
    } catch (_) {
      return false;
    }
  }

  Future<List<CommunityPost>> fetchCommunityPosts() async {
    try {
      final res = await http
          .get(Uri.parse('$baseUrl/community/list.php'))
          .timeout(const Duration(seconds: 8));
      if (res.statusCode != 200) return [];
      final decoded = jsonDecode(res.body);
      if (decoded is! Map<String, dynamic> || decoded['success'] != true) return [];
      final list = decoded['posts'] as List<dynamic>? ?? [];
      return list.map((raw) {
        final m = raw as Map<String, dynamic>;
        final group = (m['group_name'] ?? 'India').toString();
        final body = (m['body'] ?? '').toString();
        List<String>? poll;
        final rawPoll = m['poll_options_json'];
        if (rawPoll is String && rawPoll.isNotEmpty) {
          final parsed = jsonDecode(rawPoll);
          if (parsed is List) {
            poll = parsed.map((e) => e.toString()).toList();
          }
        }
        return CommunityPost(
          id: (m['id'] ?? '').toString(),
          groupHi: group,
          groupEn: group,
          author: (m['author_name'] ?? 'User').toString(),
          timeHi: 'ताज़ा',
          timeEn: 'Recent',
          textHi: body,
          textEn: body,
          pollOptionsHi: poll,
          pollOptionsEn: poll,
          likes: (m['likes_count'] ?? 0) as int,
          comments: (m['comments_count'] ?? 0) as int,
        );
      }).toList();
    } catch (_) {
      return [];
    }
  }

  Future<bool> submitReport({
    required String targetType,
    required String targetId,
    required String reason,
  }) async {
    try {
      final res = await http
          .post(
            Uri.parse('$baseUrl/reports/create.php'),
            headers: {'Content-Type': 'application/json'},
            body: jsonEncode({
              'target_type': targetType,
              'target_id': targetId,
              'reason': reason,
            }),
          )
          .timeout(const Duration(seconds: 8));
      return res.statusCode == 201 || res.statusCode == 200;
    } catch (_) {
      return false;
    }
  }
}
