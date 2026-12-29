import 'package:flutter/material.dart';
import '../l10n/h24_strings.dart';
import '../models/h24_models.dart';
import '../services/h24_ffi_service.dart';
import '../theme/h24_theme.dart';
import 'h24_logo.dart';

class H24HeroNewsCard extends StatelessWidget {
  final NewsArticle article;
  final bool isHindi;
  final bool isBookmarked;
  final bool dataSaver;
  final VoidCallback onTap;
  final VoidCallback onBookmark;

  const H24HeroNewsCard({
    super.key,
    required this.article,
    required this.isHindi,
    required this.isBookmarked,
    required this.dataSaver,
    required this.onTap,
    required this.onBookmark,
  });

  @override
  Widget build(BuildContext context) {
    final imgUrl = article.imageUrl;
    return GestureDetector(
      onTap: onTap,
      child: ClipRRect(
        borderRadius: BorderRadius.circular(14),
        child: SizedBox(
          height: 215,
          width: double.infinity,
          child: Stack(
            fit: StackFit.expand,
            children: [
              Image.network(
                imgUrl,
                fit: BoxFit.cover,
                errorBuilder: (_, __, ___) => Container(
                  color: Theme.of(context).colorScheme.surfaceContainerHighest,
                  child: const Center(child: Icon(Icons.image_outlined, size: 40)),
                ),
              ),
              Container(
                decoration: const BoxDecoration(
                  gradient: LinearGradient(
                    begin: Alignment.topCenter,
                    end: Alignment.bottomCenter,
                    stops: [0.35, 1.0],
                    colors: [Colors.transparent, Color(0xE0000000)],
                  ),
                ),
              ),
              Padding(
                padding: const EdgeInsets.all(14),
                child: Column(
                  mainAxisAlignment: MainAxisAlignment.end,
                  crossAxisAlignment: CrossAxisAlignment.start,
                  children: [
                    Text(
                      article.title(isHindi),
                      maxLines: 2,
                      overflow: TextOverflow.ellipsis,
                      style: const TextStyle(
                        color: Colors.white,
                        fontSize: 18,
                        fontWeight: FontWeight.w700,
                        height: 1.35,
                      ),
                    ),
                    const SizedBox(height: 8),
                    Row(
                      mainAxisAlignment: MainAxisAlignment.spaceBetween,
                      children: [
                        Row(
                          children: [
                            const H24SvgIcon('clock', size: 14, color: Colors.white70),
                            const SizedBox(width: 5),
                            Text(
                              article.time(isHindi),
                              style: const TextStyle(color: Colors.white70, fontSize: 12),
                            ),
                          ],
                        ),
                        InkWell(
                          onTap: onBookmark,
                          child: H24SvgIcon(
                            'bookmark',
                            size: 18,
                            color: isBookmarked ? H24Colors.primaryRed : Colors.white,
                          ),
                        ),
                      ],
                    ),
                  ],
                ),
              ),
            ],
          ),
        ),
      ),
    );
  }
}

class H24NewsListCard extends StatelessWidget {
  final NewsArticle article;
  final bool isHindi;
  final bool isBookmarked;
  final bool dataSaver;
  final VoidCallback onTap;
  final VoidCallback onBookmark;

  const H24NewsListCard({
    super.key,
    required this.article,
    required this.isHindi,
    required this.isBookmarked,
    required this.dataSaver,
    required this.onTap,
    required this.onBookmark,
  });

  @override
  Widget build(BuildContext context) {
    final imgUrl = article.imageUrl;
    return InkWell(
      onTap: onTap,
      borderRadius: BorderRadius.circular(12),
      child: Container(
        padding: const EdgeInsets.all(10),
        margin: const EdgeInsets.only(bottom: 10),
        decoration: BoxDecoration(
          color: Theme.of(context).cardColor,
          borderRadius: BorderRadius.circular(12),
          border: Border.all(color: Theme.of(context).dividerColor),
        ),
        child: Row(
          children: [
            ClipRRect(
              borderRadius: BorderRadius.circular(8),
              child: Image.network(
                imgUrl,
                width: 98,
                height: 76,
                fit: BoxFit.cover,
                errorBuilder: (_, __, ___) => Container(
                  width: 98,
                  height: 76,
                  color: Theme.of(context).colorScheme.surfaceContainerHighest,
                  child: const Icon(Icons.newspaper),
                ),
              ),
            ),
            const SizedBox(width: 12),
            Expanded(
              child: Column(
                crossAxisAlignment: CrossAxisAlignment.start,
                children: [
                  Text(
                    article.title(isHindi),
                    maxLines: 2,
                    overflow: TextOverflow.ellipsis,
                    style: Theme.of(context).textTheme.titleMedium,
                  ),
                  const SizedBox(height: 8),
                  Row(
                    mainAxisAlignment: MainAxisAlignment.spaceBetween,
                    children: [
                      Expanded(
                        child: Text(
                          '${article.sourceName} • ${article.time(isHindi)}',
                          maxLines: 1,
                          overflow: TextOverflow.ellipsis,
                          style: Theme.of(context).textTheme.bodySmall,
                        ),
                      ),
                      InkWell(
                        onTap: onBookmark,
                        child: Padding(
                          padding: const EdgeInsets.all(4),
                          child: H24SvgIcon(
                            'bookmark',
                            size: 16,
                            color: isBookmarked ? H24Colors.primaryRed : null,
                          ),
                        ),
                      ),
                    ],
                  ),
                ],
              ),
            ),
          ],
        ),
      ),
    );
  }
}

class H24NativeAdCard extends StatelessWidget {
  final bool isHindi;

  const H24NativeAdCard({super.key, required this.isHindi});

  @override
  Widget build(BuildContext context) {
    return Container(
      width: double.infinity,
      padding: const EdgeInsets.all(12),
      margin: const EdgeInsets.only(bottom: 12),
      decoration: BoxDecoration(
        color: Theme.of(context).cardColor,
        borderRadius: BorderRadius.circular(12),
        border: Border.all(color: Theme.of(context).dividerColor),
      ),
      child: Column(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          Container(
            padding: const EdgeInsets.symmetric(horizontal: 6, vertical: 2),
            decoration: BoxDecoration(
              color: H24Colors.warning.withValues(alpha: 0.14),
              borderRadius: BorderRadius.circular(4),
            ),
            child: Text(
              H24Strings.pick(isHindi, 'प्रायोजित • विज्ञापन', 'SPONSORED • AD'),
              style: const TextStyle(
                color: H24Colors.warning,
                fontSize: 10,
                fontWeight: FontWeight.w700,
              ),
            ),
          ),
          const SizedBox(height: 6),
          Text(
            H24Strings.pick(
              isHindi,
              'दिल्ली NCR में स्मार्ट होम प्रोजेक्ट्स — आसान EMI विकल्प',
              'Smart Homes in Delhi NCR — Easy EMI & Zero Processing Fee',
            ),
            style: Theme.of(context).textTheme.titleMedium,
          ),
          const SizedBox(height: 2),
          Text(
            H24Strings.pick(
              isHindi,
              'विज्ञापनदाता संदेश • पढ़ने के अनुभव में कोई बाधा नहीं',
              'Promoted listing • Non-intrusive editorial placement',
            ),
            style: Theme.of(context).textTheme.bodySmall,
          ),
        ],
      ),
    );
  }
}

class H24StatePlaceholder extends StatelessWidget {
  final IconData icon;
  final String title;
  final String subtitle;
  final String actionLabel;
  final VoidCallback onAction;

  const H24StatePlaceholder({
    super.key,
    required this.icon,
    required this.title,
    required this.subtitle,
    required this.actionLabel,
    required this.onAction,
  });

  @override
  Widget build(BuildContext context) {
    return Center(
      child: Padding(
        padding: const EdgeInsets.all(28),
        child: Column(
          mainAxisSize: MainAxisSize.min,
          children: [
            Icon(icon, size: 48, color: H24Colors.primaryRed),
            const SizedBox(height: 12),
            Text(title, style: Theme.of(context).textTheme.titleLarge, textAlign: TextAlign.center),
            const SizedBox(height: 6),
            Text(subtitle, style: Theme.of(context).textTheme.bodySmall, textAlign: TextAlign.center),
            const SizedBox(height: 16),
            FilledButton(
              onPressed: onAction,
              style: FilledButton.styleFrom(backgroundColor: H24Colors.primaryRed),
              child: Text(actionLabel),
            ),
          ],
        ),
      ),
    );
  }
}
