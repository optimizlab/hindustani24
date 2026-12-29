import 'package:flutter/material.dart';
import '../data/h24_repository.dart';
import '../l10n/h24_strings.dart';
import '../models/h24_models.dart';
import '../services/h24_api_service.dart';
import '../services/h24_ffi_service.dart';
import '../theme/h24_theme.dart';
import '../widgets/h24_logo.dart';
import '../widgets/h24_news_cards.dart';
import 'home_news_screens.dart';

class SearchScreen extends StatefulWidget {
  final AppStateController appState;

  const SearchScreen({super.key, required this.appState});

  @override
  State<SearchScreen> createState() => _SearchScreenState();
}

class _SearchScreenState extends State<SearchScreen> {
  final TextEditingController _controller = TextEditingController();
  String _query = '';
  List<NewsArticle> _news = [];

  @override
  void initState() {
    super.initState();
    _loadNews();
  }

  Future<void> _loadNews() async {
    final lang = widget.appState.isHindi ? 'hi' : 'en';
    final fetched = await H24Repository.instance.fetchNews(
      category: 'all',
      language: lang,
      limit: 50,
    );
    if (mounted) setState(() => _news = fetched);
  }
  void dispose() {
    _controller.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    final isHindi = widget.appState.isHindi;
    final scored = _news.map((n) {
      if (_query.trim().isEmpty) return MapEntry(n, 1.0);
      final q = _query.trim().toLowerCase();
      final title = '${n.titleHi} ${n.titleEn}'.toLowerCase();
      final body = '${n.bodyHi} ${n.bodyEn}'.toLowerCase();
      final tags = n.categoryId.toLowerCase();
      var s = 0.0;
      if (title.contains(q)) s += 3.0;
      if (tags.contains(q)) s += 2.0;
      if (body.contains(q)) s += 1.0;
      return MapEntry(n, s);
    }).where((e) => e.value > 0).toList()
      ..sort((a, b) => b.value.compareTo(a.value));

    return Scaffold(
      appBar: AppBar(
        titleSpacing: 0,
        title: Padding(
          padding: const EdgeInsets.only(right: 12),
          child: TextField(
            controller: _controller,
            onChanged: (v) => setState(() => _query = v),
            decoration: InputDecoration(
              hintText: H24Strings.pick(isHindi, 'ख़बरें, वीडियो, रोज़गार खोजें...', 'Search news, videos, jobs...'),
              filled: true,
              contentPadding: const EdgeInsets.symmetric(horizontal: 14, vertical: 8),
              border: OutlineInputBorder(
                borderRadius: BorderRadius.circular(10),
                borderSide: BorderSide.none,
              ),
            ),
          ),
        ),
      ),
      body: ListView(
        padding: const EdgeInsets.all(14),
        children: [
          Wrap(
            spacing: 8,
            children: ['संसद', 'Team India', 'बारिश', 'Digital'].map((tag) {
              return ActionChip(
                label: Text(tag),
                onPressed: () {
                  _controller.text = tag;
                  setState(() => _query = tag);
                },
              );
            }).toList(),
          ),
          const SizedBox(height: 14),
          if (scored.isEmpty)
            H24StatePlaceholder(
              icon: Icons.search_off,
              title: H24Strings.pick(isHindi, 'कोई परिणाम नहीं मिला', 'No matching results'),
              subtitle: H24Strings.pick(isHindi, 'कोई अन्य शब्द आज़माएं।', 'Try another Hindi or English keyword.'),
              actionLabel: H24Strings.pick(isHindi, 'खोज साफ़ करें', 'Clear Search'),
              onAction: () {
                _controller.clear();
                setState(() => _query = '');
              },
            )
          else
            ...scored.map(
              (entry) => H24NewsListCard(
                article: entry.key,
                isHindi: isHindi,
                isBookmarked: widget.appState.bookmarkedIds.contains(entry.key.id),
                dataSaver: widget.appState.dataSaver,
                onTap: () => Navigator.of(context).push(
                  MaterialPageRoute(
                    builder: (_) => ArticleDetailScreen(appState: widget.appState, article: entry.key),
                  ),
                ),
                onBookmark: () => widget.appState.toggleBookmark(entry.key.id),
              ),
            ),
        ],
      ),
    );
  }
}

class VideoFeedScreen extends StatefulWidget {
  final AppStateController appState;

  const VideoFeedScreen({super.key, required this.appState});

  @override
  State<VideoFeedScreen> createState() => _VideoFeedScreenState();
}

class _VideoFeedScreenState extends State<VideoFeedScreen> {
  bool _shortsMode = false;
  List<VideoNewsItem> _remoteVideos = const [];

  @override
  void initState() {
    super.initState();
    _loadVideos();
  }

  Future<void> _loadVideos() async {
    final lang = widget.appState.isHindi ? 'hi' : 'en';
    final fetched = await H24ApiService.instance.fetchVideos(language: lang);
    if (mounted && fetched.isNotEmpty) {
      setState(() => _remoteVideos = fetched);
    }
  }

  @override
  Widget build(BuildContext context) {
    final isHindi = widget.appState.isHindi;
    final videos = _remoteVideos;
    return Scaffold(
      appBar: AppBar(
        title: Text(H24Strings.pick(isHindi, 'वीडियो न्यूज़', 'Video News')),
        actions: [
          Padding(
            padding: const EdgeInsets.only(right: 10),
            child: OutlinedButton(
              onPressed: () => setState(() => _shortsMode = !_shortsMode),
              child: Text(_shortsMode
                  ? H24Strings.pick(isHindi, 'कार्ड मोड', 'List Mode')
                  : H24Strings.pick(isHindi, 'शॉर्ट्स मोड', 'Shorts Mode')),
            ),
          ),
        ],
      ),
      body: _shortsMode
          ? PageView.builder(
              scrollDirection: Axis.vertical,
              itemCount: videos.length,
              itemBuilder: (context, idx) {
                final v = videos[idx];
                return Stack(
                  fit: StackFit.expand,
                  children: [
                    Image.network(v.thumbUrl, fit: BoxFit.cover),
                    Container(color: Colors.black.withValues(alpha: 0.45)),
                    Padding(
                      padding: const EdgeInsets.all(18),
                      child: Column(
                        mainAxisAlignment: MainAxisAlignment.end,
                        crossAxisAlignment: CrossAxisAlignment.start,
                        children: [
                          Container(
                            padding: const EdgeInsets.symmetric(horizontal: 8, vertical: 3),
                            decoration: BoxDecoration(
                              color: H24Colors.primaryRed,
                              borderRadius: BorderRadius.circular(999),
                            ),
                            child: Text('H24 SHORTS • ${v.duration}', style: const TextStyle(color: Colors.white, fontSize: 10, fontWeight: FontWeight.w800)),
                          ),
                          const SizedBox(height: 8),
                          Text(
                            isHindi ? v.titleHi : v.titleEn,
                            style: const TextStyle(color: Colors.white, fontSize: 18, fontWeight: FontWeight.w800),
                          ),
                          const SizedBox(height: 6),
                          Text(
                            isHindi ? v.captionHi : v.captionEn,
                            style: const TextStyle(color: Colors.white70, fontSize: 13),
                          ),
                        ],
                      ),
                    ),
                  ],
                );
              },
            )
          : ListView.builder(
              padding: const EdgeInsets.all(14),
              itemCount: videos.length,
              itemBuilder: (context, idx) {
                final v = videos[idx];
                return InkWell(
                  onTap: () => setState(() => _shortsMode = true),
                  child: Container(
                    margin: const EdgeInsets.only(bottom: 14),
                    decoration: BoxDecoration(
                      color: Theme.of(context).cardColor,
                      borderRadius: BorderRadius.circular(12),
                      border: Border.all(color: Theme.of(context).dividerColor),
                    ),
                    clipBehavior: Clip.antiAlias,
                    child: Column(
                      crossAxisAlignment: CrossAxisAlignment.start,
                      children: [
                        Stack(
                          alignment: Alignment.center,
                          children: [
                            Image.network(v.thumbUrl, height: 185, width: double.infinity, fit: BoxFit.cover),
                            const CircleAvatar(
                              radius: 24,
                              backgroundColor: H24Colors.primaryRed,
                              child: Icon(Icons.play_arrow, color: Colors.white, size: 28),
                            ),
                            Positioned(
                              right: 8,
                              bottom: 8,
                              child: Container(
                                padding: const EdgeInsets.symmetric(horizontal: 7, vertical: 2),
                                decoration: BoxDecoration(color: Colors.black87, borderRadius: BorderRadius.circular(6)),
                                child: Text(v.duration, style: const TextStyle(color: Colors.white, fontSize: 11)),
                              ),
                            ),
                          ],
                        ),
                        Padding(
                          padding: const EdgeInsets.all(12),
                          child: Column(
                            crossAxisAlignment: CrossAxisAlignment.start,
                            children: [
                              Text(isHindi ? v.titleHi : v.titleEn, style: Theme.of(context).textTheme.titleMedium),
                              const SizedBox(height: 6),
                              Row(
                                mainAxisAlignment: MainAxisAlignment.spaceBetween,
                                children: [
                                  Text('${v.views} ${H24Strings.pick(isHindi, 'व्यूज़', 'views')}', style: Theme.of(context).textTheme.bodySmall),
                                  const H24SvgIcon('share', size: 17),
                                ],
                              ),
                            ],
                          ),
                        ),
                      ],
                    ),
                  ),
                );
              },
            ),
    );
  }
}
