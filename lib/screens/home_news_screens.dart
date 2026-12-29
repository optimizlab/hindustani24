import 'dart:convert';
import 'package:flutter/material.dart';
import '../data/h24_repository.dart';
import '../l10n/h24_strings.dart';
import '../models/h24_models.dart';
import '../services/h24_api_service.dart';
import '../services/h24_ffi_service.dart';
import '../theme/h24_theme.dart';
import '../widgets/h24_logo.dart';
import '../widgets/h24_news_cards.dart';
import 'marketplace_social_screens.dart';
import 'profile_settings_screens.dart';
import 'search_video_screens.dart';

class HomeShell extends StatefulWidget {
  final AppStateController appState;

  const HomeShell({super.key, required this.appState});

  @override
  State<HomeShell> createState() => _HomeShellState();
}

class _HomeShellState extends State<HomeShell> {
  int _tabIndex = 0;

  @override
  Widget build(BuildContext context) {
    final isHindi = widget.appState.isHindi;
    final pages = [
      HomeFeedScreen(appState: widget.appState),
      VideoFeedScreen(appState: widget.appState),
      JobsClassifiedsScreen(appState: widget.appState),
      CommunityScreen(appState: widget.appState),
      ProfileScreen(appState: widget.appState),
    ];

    final navIcons = ['home', 'video', 'jobs', 'community', 'profile'];

    return Scaffold(
      body: IndexedStack(index: _tabIndex, children: pages),
      bottomNavigationBar: Container(
        decoration: BoxDecoration(
          border: Border(top: BorderSide(color: Theme.of(context).dividerColor)),
        ),
        child: NavigationBar(
          height: 64,
          selectedIndex: _tabIndex,
          onDestinationSelected: (i) => setState(() => _tabIndex = i),
          backgroundColor: Theme.of(context).cardColor,
          indicatorColor: H24Colors.primaryRed.withValues(alpha: 0.12),
          destinations: List.generate(5, (i) {
            final tab = H24Strings.navTabs[i];
            final active = _tabIndex == i;
            return NavigationDestination(
              icon: H24SvgIcon(
                navIcons[i],
                size: 21,
                color: active ? H24Colors.primaryRed : null,
              ),
              label: H24Strings.pick(isHindi, tab['hi']!, tab['en']!),
            );
          }),
        ),
      ),
    );
  }
}

class HomeFeedScreen extends StatefulWidget {
  final AppStateController appState;

  const HomeFeedScreen({super.key, required this.appState});

  @override
  State<HomeFeedScreen> createState() => _HomeFeedScreenState();
}

class _HomeFeedScreenState extends State<HomeFeedScreen> {
  int _selectedCatIndex = 0;
  List<NewsArticle> _remoteNews = const [];
  bool _updaterRunning = false;
  int _pushedCount = 0;
  String _updaterStatus = 'idle';

  @override
  void initState() {
    super.initState();
    _loadRemoteNews();
    _pollUpdaterStatus();
  }

  Future<void> _loadRemoteNews() async {
    final catId = H24Strings.categories[_selectedCatIndex]['id']!;
    final lang = widget.appState.isHindi ? 'hi' : 'en';
    final fetched = await H24ApiService.instance.fetchNews(category: catId, language: lang);
    if (mounted && fetched.isNotEmpty) {
      setState(() => _remoteNews = fetched);
    }
  }

  Future<void> _pollUpdaterStatus() async {
    while (mounted) {
      try {
        final statusJson = H24Repository.instance.updaterStatus();
        final decoded = jsonDecode(statusJson);
        if (mounted) {
          setState(() {
            _updaterRunning = (decoded['running'] ?? false) as bool;
            _pushedCount = (decoded['pushed_count'] ?? 0) as int;
            _updaterStatus = (decoded['last_error'] ?? 'idle').toString();
          });
        }
      } catch (_) {}
      await Future.delayed(const Duration(seconds: 3));
    }
  }

  @override
  Widget build(BuildContext context) {
    final isHindi = widget.appState.isHindi;
    final catId = H24Strings.categories[_selectedCatIndex]['id']!;
    final sourceList = _remoteNews;
    final items = sourceList.where((n) {
      if (catId == 'all') return true;
      return n.categoryId == catId;
    }).toList();

    final hero = items.isNotEmpty ? items.first : null;
    final rest = items.length > 1 ? items.sublist(1) : <NewsArticle>[];

    return Scaffold(
      appBar: AppBar(
        leading: IconButton(
          onPressed: () => Navigator.of(context).push(
            MaterialPageRoute(builder: (_) => CategoriesScreen(appState: widget.appState)),
          ),
          icon: const H24SvgIcon('menu', size: 22),
        ),
        title: const H24PillLogo(),
        actions: [
          IconButton(
            onPressed: () => Navigator.of(context).push(
              MaterialPageRoute(builder: (_) => SearchScreen(appState: widget.appState)),
            ),
            icon: const H24SvgIcon('search', size: 21),
          ),
          IconButton(
            onPressed: () => Navigator.of(context).push(
              MaterialPageRoute(builder: (_) => BreakingNewsScreen(appState: widget.appState)),
            ),
            icon: const H24SvgIcon('bell', size: 21),
          ),
        ],
      ),
      body: Column(
        children: [
          Container(
            color: H24Colors.primaryRed,
            height: 46,
            child: ListView.separated(
              scrollDirection: Axis.horizontal,
              padding: const EdgeInsets.symmetric(horizontal: 12, vertical: 7),
              itemCount: H24Strings.categories.length,
              separatorBuilder: (_, __) => const SizedBox(width: 8),
              itemBuilder: (context, idx) {
                final cat = H24Strings.categories[idx];
                final active = idx == _selectedCatIndex;
                return InkWell(
                  onTap: () => setState(() => _selectedCatIndex = idx),
                  borderRadius: BorderRadius.circular(999),
                  child: Container(
                    padding: const EdgeInsets.symmetric(horizontal: 14),
                    alignment: Alignment.center,
                    decoration: BoxDecoration(
                      color: active ? Colors.white : Colors.transparent,
                      borderRadius: BorderRadius.circular(999),
                    ),
                    child: Text(
                      H24Strings.pick(isHindi, cat['hi']!, cat['en']!),
                      style: TextStyle(
                        color: active ? H24Colors.primaryRed : Colors.white,
                        fontWeight: active ? FontWeight.w700 : FontWeight.w600,
                        fontSize: 13,
                      ),
                    ),
                  ),
                );
              },
            ),
          ),
          Container(
            padding: const EdgeInsets.symmetric(horizontal: 12, vertical: 8),
            color: _updaterRunning ? H24Colors.brandBlue.withValues(alpha: 0.1) : Colors.grey.withValues(alpha: 0.08),
            child: Row(
              children: [
                Container(
                  width: 8,
                  height: 8,
                  decoration: BoxDecoration(
                    color: _updaterRunning ? H24Colors.primaryRed : Colors.grey,
                    shape: BoxShape.circle,
                  ),
                ),
                const SizedBox(width: 8),
                Expanded(
                  child: Text(
                    _updaterRunning
                        ? '🔄 Crawling sources… pushed $_pushedCount articles'
                        : '⏸ Crawler idle (pushed $_pushedCount total)',
                    style: TextStyle(
                      fontSize: 11,
                      fontWeight: FontWeight.w600,
                      color: _updaterRunning ? H24Colors.primaryRed : Colors.grey,
                    ),
                  ),
                ),
                InkWell(
                  onTap: () async {
                    final res = await H24Repository.instance.startAutonomousCrawl(
                      syncIntervalSeconds: 60,
                      maxArticlesPerSync: 10,
                      language: widget.appState.isHindi ? 'hi' : 'en',
                      wifiOnly: false,
                    );
                    if (mounted) {
                      ScaffoldMessenger.of(context).showSnackBar(
                        SnackBar(content: Text('Crawl started: $res')),
                      );
                    }
                  },
                  child: const Padding(
                    padding: EdgeInsets.symmetric(horizontal: 8),
                    child: Text('RESTART', style: TextStyle(fontSize: 10, color: H24Colors.primaryRed)),
                  ),
                ),
              ],
            ),
          ),
          InkWell(
            onTap: () => Navigator.of(context).push(
              MaterialPageRoute(builder: (_) => BreakingNewsScreen(appState: widget.appState)),
            ),
            child: Container(
              padding: const EdgeInsets.symmetric(horizontal: 14, vertical: 9),
              decoration: BoxDecoration(
                color: Theme.of(context).cardColor,
                border: Border(bottom: BorderSide(color: Theme.of(context).dividerColor)),
              ),
              child: Row(
                children: [
                  Container(
                    padding: const EdgeInsets.symmetric(horizontal: 8, vertical: 3),
                    decoration: BoxDecoration(
                      color: H24Colors.primaryRed,
                      borderRadius: BorderRadius.circular(999),
                    ),
                    child: const Text(
                      '• LIVE',
                      style: TextStyle(color: Colors.white, fontSize: 10, fontWeight: FontWeight.w800),
                    ),
                  ),
                  const SizedBox(width: 10),
                  Expanded(
                    child: Text(
                      H24Strings.pick(
                        isHindi,
                        'संसद में आज अहम बहस • सीधा प्रसारण देखें',
                        'Live: Key Reform Debate Underway in Parliament Today',
                      ),
                      maxLines: 1,
                      overflow: TextOverflow.ellipsis,
                      style: const TextStyle(fontWeight: FontWeight.w700, fontSize: 13),
                    ),
                  ),
                  const H24SvgIcon('chevron-right', size: 16),
                ],
              ),
            ),
          ),
          Expanded(
            child: items.isEmpty
                ? H24StatePlaceholder(
                    icon: Icons.newspaper_outlined,
                    title: H24Strings.pick(isHindi, 'इस श्रेणी में कोई खबर नहीं', 'No articles in this category'),
                    subtitle: H24Strings.pick(isHindi, 'ताज़ा खबरें देखने के लिए होम चुनें।', 'Switch back to Home for latest updates.'),
                    actionLabel: H24Strings.pick(isHindi, 'होम देखें', 'Show All News'),
                    onAction: () => setState(() => _selectedCatIndex = 0),
                  )
                : RefreshIndicator(
                    color: H24Colors.primaryRed,
                    onRefresh: _loadRemoteNews,
                    child: ListView(
                      padding: const EdgeInsets.all(14),
                      children: [
                        Container(
                          padding: const EdgeInsets.symmetric(horizontal: 12, vertical: 8),
                          margin: const EdgeInsets.only(bottom: 12),
                          decoration: BoxDecoration(
                            color: Theme.of(context).cardColor,
                            borderRadius: BorderRadius.circular(10),
                            border: Border.all(color: Theme.of(context).dividerColor),
                          ),
                          child: Row(
                            mainAxisAlignment: MainAxisAlignment.spaceBetween,
                            children: [
                              Text(
                                '☀️ ${widget.appState.city} • 24°C',
                                style: const TextStyle(fontWeight: FontWeight.w600, fontSize: 12.5),
                              ),
                              InkWell(
                                onTap: () => Navigator.of(context).push(
                                  MaterialPageRoute(builder: (_) => CategoriesScreen(appState: widget.appState)),
                                ),
                                child: Text(
                                  H24Strings.pick(isHindi, 'सभी श्रेणियाँ ›', 'All Categories ›'),
                                  style: const TextStyle(
                                    color: H24Colors.brandBlue,
                                    fontWeight: FontWeight.w700,
                                    fontSize: 12.5,
                                  ),
                                ),
                              ),
                            ],
                          ),
                        ),
                        if (hero != null) ...[
                          H24HeroNewsCard(
                            article: hero,
                            isHindi: isHindi,
                            isBookmarked: widget.appState.bookmarkedIds.contains(hero.id),
                            dataSaver: widget.appState.dataSaver,
                            onTap: () => _openArticle(context, hero),
                            onBookmark: () => widget.appState.toggleBookmark(hero.id),
                          ),
                          const SizedBox(height: 12),
                        ],
                        H24NativeAdCard(isHindi: isHindi),
                        ...rest.map(
                          (article) => H24NewsListCard(
                            article: article,
                            isHindi: isHindi,
                            isBookmarked: widget.appState.bookmarkedIds.contains(article.id),
                            dataSaver: widget.appState.dataSaver,
                            onTap: () => _openArticle(context, article),
                            onBookmark: () => widget.appState.toggleBookmark(article.id),
                          ),
                        ),
                      ],
                    ),
                  ),
          ),
        ],
      ),
    );
  }

  void _openArticle(BuildContext context, NewsArticle article) {
    Navigator.of(context).push(
      MaterialPageRoute(
        builder: (_) => ArticleDetailScreen(appState: widget.appState, article: article),
      ),
    );
  }
}

class BreakingNewsScreen extends StatefulWidget {
  final AppStateController appState;

  const BreakingNewsScreen({super.key, required this.appState});

  @override
  State<BreakingNewsScreen> createState() => _BreakingNewsScreenState();
}

class _BreakingNewsScreenState extends State<BreakingNewsScreen> {
  List<NewsArticle> _breaking = [];

  @override
  void initState() {
    super.initState();
    _loadBreaking();
  }

  Future<void> _loadBreaking() async {
    final lang = widget.appState.isHindi ? 'hi' : 'en';
    final fetched = await H24Repository.instance.fetchNews(
      category: 'all',
      language: lang,
      breakingOnly: true,
      limit: 20,
    );
    if (mounted) setState(() => _breaking = fetched);
  }

  @override
  Widget build(BuildContext context) {
    final isHindi = widget.appState.isHindi;
    return Scaffold(
      appBar: AppBar(
        backgroundColor: H24Colors.primaryRed,
        foregroundColor: Colors.white,
        title: Text('• LIVE ${H24Strings.pick(isHindi, 'ब्रेकिंग न्यूज़', 'Breaking News')}'),
      ),
      body: _breaking.isEmpty
          ? const Center(child: CircularProgressIndicator())
          : ListView.builder(
              padding: const EdgeInsets.all(14),
              itemCount: _breaking.length,
              itemBuilder: (context, i) {
                final item = _breaking[i];
                return InkWell(
                  onTap: () => Navigator.of(context).push(
                    MaterialPageRoute(builder: (_) => ArticleDetailScreen(appState: widget.appState, article: item)),
                  ),
                  child: Container(
                    margin: const EdgeInsets.only(bottom: 12),
                    padding: const EdgeInsets.all(12),
                    decoration: BoxDecoration(
                      color: Theme.of(context).cardColor,
                      borderRadius: BorderRadius.circular(12),
                      border: Border(left: const BorderSide(color: H24Colors.primaryRed, width: 4)),
                    ),
                    child: Column(
                      crossAxisAlignment: CrossAxisAlignment.start,
                      children: [
                        Row(
                          mainAxisAlignment: MainAxisAlignment.spaceBetween,
                          children: [
                            Container(
                              padding: const EdgeInsets.symmetric(horizontal: 8, vertical: 2),
                              decoration: BoxDecoration(
                                color: H24Colors.primaryRed,
                                borderRadius: BorderRadius.circular(999),
                              ),
                              child: const Text('BREAKING', style: TextStyle(color: Colors.white, fontSize: 10, fontWeight: FontWeight.w800)),
                            ),
                            Text(item.time(isHindi), style: Theme.of(context).textTheme.bodySmall),
                          ],
                        ),
                        const SizedBox(height: 8),
                        Text(item.title(isHindi), style: Theme.of(context).textTheme.titleMedium),
                      ],
                    ),
                  ),
                );
              },
            ),
    );
  }
}

class CategoriesScreen extends StatefulWidget {
  final AppStateController appState;

  const CategoriesScreen({super.key, required this.appState});

  @override
  State<CategoriesScreen> createState() => _CategoriesScreenState();
}

class _CategoriesScreenState extends State<CategoriesScreen> {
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
      limit: 20,
    );
    if (mounted) setState(() => _news = fetched);
  }

  @override
  Widget build(BuildContext context) {
    final isHindi = widget.appState.isHindi;
    final gridCats = H24Strings.categories.skip(1).take(9).toList();
    final popular = _news.isNotEmpty ? _news.first : null;
    return Scaffold(
      appBar: AppBar(
        title: Text(H24Strings.pick(isHindi, 'श्रेणियाँ', 'Categories')),
        actions: [
          IconButton(
            onPressed: () => Navigator.of(context).push(
              MaterialPageRoute(builder: (_) => SearchScreen(appState: widget.appState)),
            ),
            icon: const H24SvgIcon('search', size: 21),
          ),
        ],
      ),
      body: _news.isEmpty
          ? const Center(child: CircularProgressIndicator())
          : ListView(
              padding: const EdgeInsets.all(14),
              children: [
                GridView.builder(
                  shrinkWrap: true,
                  physics: const NeverScrollableScrollPhysics(),
                  gridDelegate: const SliverGridDelegateWithFixedCrossAxisCount(
                    crossAxisCount: 3,
                    crossAxisSpacing: 10,
                    mainAxisSpacing: 10,
                    childAspectRatio: 1.05,
                  ),
                  itemCount: gridCats.length,
                  itemBuilder: (context, i) {
                    final cat = gridCats[i];
                    return InkWell(
                      onTap: () => Navigator.of(context).pop(),
                      borderRadius: BorderRadius.circular(12),
                      child: Container(
                        decoration: BoxDecoration(
                          color: Theme.of(context).cardColor,
                          borderRadius: BorderRadius.circular(12),
                          border: Border.all(color: Theme.of(context).dividerColor),
                        ),
                        child: Column(
                          mainAxisAlignment: MainAxisAlignment.center,
                          children: [
                            Text(cat['emoji']!, style: const TextStyle(fontSize: 26)),
                            const SizedBox(height: 8),
                            Text(
                              H24Strings.pick(isHindi, cat['hi']!, cat['en']!),
                              style: const TextStyle(fontWeight: FontWeight.w600, fontSize: 12.5),
                            ),
                          ],
                        ),
                      ),
                    );
                  },
                ),
                const SizedBox(height: 18),
                Text(
                  H24Strings.pick(isHindi, 'लोकप्रिय खबरें', 'Popular Stories'),
                  style: Theme.of(context).textTheme.titleLarge,
                ),
                const SizedBox(height: 10),
                if (popular != null)
                  H24NewsListCard(
                    article: popular,
                    isHindi: isHindi,
                    isBookmarked: widget.appState.bookmarkedIds.contains(popular.id),
                    dataSaver: widget.appState.dataSaver,
                    onTap: () => Navigator.of(context).push(
                      MaterialPageRoute(
                        builder: (_) => ArticleDetailScreen(appState: widget.appState, article: popular),
                      ),
                    ),
                    onBookmark: () => widget.appState.toggleBookmark(popular.id),
                  ),
              ],
            ),
    );
  }
}

class ArticleDetailScreen extends StatefulWidget {
  final AppStateController appState;
  final NewsArticle article;

  const ArticleDetailScreen({
    super.key,
    required this.appState,
    required this.article,
  });

  @override
  State<ArticleDetailScreen> createState() => _ArticleDetailScreenState();
}

class _ArticleDetailScreenState extends State<ArticleDetailScreen> {
  bool _ttsActive = false;

  @override
  Widget build(BuildContext context) {
    final isHindi = widget.appState.isHindi;
    final cleanBody = widget.article.body(isHindi).replaceAll(RegExp(r'<[^>]*>'), ' ').replaceAll(RegExp(r'\s+'), ' ').trim();
    final hasHindi = RegExp(r'[\u0900-\u097F]').hasMatch(cleanBody);
    final langId = hasHindi ? 1 : 2;
    final words = cleanBody.trim().split(RegExp(r'\s+')).where((w) => w.isNotEmpty).length;
    final wpm = langId == 1 ? 180 : 220;
    final readMins = (words / wpm).ceil().clamp(1, 60);
    final parts = cleanBody.split(RegExp(r'[.।!?]\s+'));
    final aiSummary = parts.take(2).join('. ');
    final isBookmarked = widget.appState.bookmarkedIds.contains(widget.article.id);

    return Scaffold(
      appBar: AppBar(
        actions: [
          TextButton(
            onPressed: () => setState(() => widget.appState.adjustFontSize(-2)),
            child: const Text('A-'),
          ),
          TextButton(
            onPressed: () => setState(() => widget.appState.adjustFontSize(2)),
            child: const Text('A+'),
          ),
          IconButton(
            onPressed: () => setState(() => widget.appState.toggleBookmark(widget.article.id)),
            icon: H24SvgIcon(
              'bookmark',
              size: 20,
              color: isBookmarked ? H24Colors.primaryRed : null,
            ),
          ),
          IconButton(
            onPressed: () {
              ScaffoldMessenger.of(context).showSnackBar(
                SnackBar(content: Text(H24Strings.pick(isHindi, 'लिंक कॉपी किया गया', 'Share link ready'))),
              );
            },
            icon: const H24SvgIcon('share', size: 20),
          ),
        ],
      ),
      body: ListView(
        children: [
          Image.network(
            widget.article.imageUrl,
            height: 220,
            width: double.infinity,
            fit: BoxFit.cover,
            errorBuilder: (_, __, ___) => Container(height: 220, color: Colors.black12),
          ),
          Padding(
            padding: const EdgeInsets.all(16),
            child: Column(
              crossAxisAlignment: CrossAxisAlignment.start,
              children: [
                Row(
                  children: [
                    Container(
                      padding: const EdgeInsets.symmetric(horizontal: 8, vertical: 3),
                      decoration: BoxDecoration(
                        color: H24Colors.primaryRed,
                        borderRadius: BorderRadius.circular(999),
                      ),
                      child: Text(
                        widget.article.categoryId.toUpperCase(),
                        style: const TextStyle(color: Colors.white, fontSize: 10, fontWeight: FontWeight.w800),
                      ),
                    ),
                    const SizedBox(width: 8),
                    Text(
                      '${widget.article.time(isHindi)} • $readMins ${H24Strings.pick(isHindi, 'मिनट पढ़ें', 'min read')}',
                      style: Theme.of(context).textTheme.bodySmall,
                    ),
                  ],
                ),
                const SizedBox(height: 10),
                Text(widget.article.title(isHindi), style: Theme.of(context).textTheme.headlineSmall),
                const SizedBox(height: 12),
                Container(
                  padding: const EdgeInsets.symmetric(vertical: 8),
                  decoration: BoxDecoration(
                    border: Border.symmetric(horizontal: BorderSide(color: Theme.of(context).dividerColor)),
                  ),
                  child: Row(
                    children: [
                      Expanded(
                        child: Text(
                          '${widget.article.sourceName} • ${widget.article.author(isHindi)}',
                          maxLines: 1,
                          overflow: TextOverflow.ellipsis,
                          style: const TextStyle(fontWeight: FontWeight.w600, fontSize: 12.5),
                        ),
                      ),
                      const SizedBox(width: 8),
                      OutlinedButton.icon(
                        onPressed: () => setState(() => _ttsActive = !_ttsActive),
                        icon: Icon(_ttsActive ? Icons.pause : Icons.volume_up, size: 16),
                        label: Text(_ttsActive
                            ? H24Strings.pick(isHindi, 'रोकें', 'Pause')
                            : H24Strings.pick(isHindi, 'सुनें (TTS)', 'Listen')),
                      ),
                    ],
                  ),
                ),
                const SizedBox(height: 14),
                Container(
                  width: double.infinity,
                  padding: const EdgeInsets.all(12),
                  margin: const EdgeInsets.only(bottom: 14),
                  decoration: BoxDecoration(
                    color: H24Colors.brandBlue.withValues(alpha: 0.08),
                    borderRadius: BorderRadius.circular(10),
                    border: Border.all(color: H24Colors.brandBlue.withValues(alpha: 0.25)),
                  ),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Text(
                        H24Strings.pick(isHindi, '✨ AI सारांश (C++20 ऑन-डिवाइस)', '✨ AI Summary (C++20 On-Device)'),
                        style: const TextStyle(color: H24Colors.brandBlue, fontWeight: FontWeight.w800, fontSize: 12),
                      ),
                      const SizedBox(height: 4),
                      Text(aiSummary, style: Theme.of(context).textTheme.bodyMedium),
                    ],
                  ),
                ),
                Text(
                  cleanBody,
                  style: Theme.of(context).textTheme.bodyLarge?.copyWith(
                        fontSize: widget.appState.articleFontSize,
                      ),
                ),
                const SizedBox(height: 18),
                Container(
                  width: double.infinity,
                  padding: const EdgeInsets.all(12),
                  decoration: BoxDecoration(
                    color: Theme.of(context).colorScheme.surfaceContainerHighest,
                    borderRadius: BorderRadius.circular(10),
                  ),
                  child: Text(
                    '🔗 ${H24Strings.pick(isHindi, 'मूल स्रोत:', 'Source:')} ${widget.article.sourceUrl}',
                    style: const TextStyle(color: H24Colors.brandBlue, fontWeight: FontWeight.w600, fontSize: 12.5),
                  ),
                ),
              ],
            ),
          ),
        ],
      ),
    );
  }
}
