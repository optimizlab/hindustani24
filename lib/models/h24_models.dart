import 'package:flutter/material.dart';

class NewsArticle {
  final String id;
  final String categoryId;
  final String titleHi;
  final String titleEn;
  final String summaryHi;
  final String summaryEn;
  final String bodyHi;
  final String bodyEn;
  final String sourceName;
  final String sourceUrl;
  final String authorHi;
  final String authorEn;
  final String timeHi;
  final String timeEn;
  final String imageUrl;
  final bool isBreaking;
  final bool isHero;
  final bool isSponsored;

  const NewsArticle({
    required this.id,
    required this.categoryId,
    required this.titleHi,
    required this.titleEn,
    required this.summaryHi,
    required this.summaryEn,
    required this.bodyHi,
    required this.bodyEn,
    required this.sourceName,
    required this.sourceUrl,
    required this.authorHi,
    required this.authorEn,
    required this.timeHi,
    required this.timeEn,
    required this.imageUrl,
    this.isBreaking = false,
    this.isHero = false,
    this.isSponsored = false,
  });

  String title(bool isHindi) => isHindi ? titleHi : titleEn;
  String summary(bool isHindi) => isHindi ? summaryHi : summaryEn;
  String body(bool isHindi) => isHindi ? bodyHi : bodyEn;
  String author(bool isHindi) => isHindi ? authorHi : authorEn;
  String time(bool isHindi) => isHindi ? timeHi : timeEn;
}

class VideoNewsItem {
  final String id;
  final String category;
  final String titleHi;
  final String titleEn;
  final String captionHi;
  final String captionEn;
  final String duration;
  final String views;
  final String thumbUrl;
  final String relatedArticleId;

  const VideoNewsItem({
    required this.id,
    required this.category,
    required this.titleHi,
    required this.titleEn,
    required this.captionHi,
    required this.captionEn,
    required this.duration,
    required this.views,
    required this.thumbUrl,
    required this.relatedArticleId,
  });
}

class ClassifiedListing {
  final String id;
  final String categoryId;
  final String titleHi;
  final String titleEn;
  final String price;
  final String location;
  final String sellerName;
  final bool isFeatured;
  final bool isVerified;

  const ClassifiedListing({
    required this.id,
    required this.categoryId,
    required this.titleHi,
    required this.titleEn,
    required this.price,
    required this.location,
    required this.sellerName,
    this.isFeatured = false,
    this.isVerified = false,
  });
}

class CommunityPost {
  final String id;
  final String groupHi;
  final String groupEn;
  final String author;
  final String timeHi;
  final String timeEn;
  final String textHi;
  final String textEn;
  final List<String>? pollOptionsHi;
  final List<String>? pollOptionsEn;
  final int likes;
  final int comments;

  const CommunityPost({
    required this.id,
    required this.groupHi,
    required this.groupEn,
    required this.author,
    required this.timeHi,
    required this.timeEn,
    required this.textHi,
    required this.textEn,
    this.pollOptionsHi,
    this.pollOptionsEn,
    required this.likes,
    required this.comments,
  });
}

class ChatMessage {
  final String text;
  final bool isOutgoing;
  final String time;

  const ChatMessage({
    required this.text,
    required this.isOutgoing,
    required this.time,
  });
}

class AppStateController extends ChangeNotifier {
  bool isHindi = true;
  ThemeMode themeMode = ThemeMode.light;
  String city = 'New Delhi';
  String stateName = 'Delhi NCR';
  bool dataSaver = false;
  bool breakingAlerts = true;
  double articleFontSize = 16.5;
  final Set<String> bookmarkedIds = {'n1'};
  final Set<String> followedTopics = {'india', 'sports'};

  void toggleLanguage() {
    isHindi = !isHindi;
    notifyListeners();
  }

  void setLanguage(bool hindi) {
    isHindi = hindi;
    notifyListeners();
  }

  void toggleTheme() {
    themeMode = themeMode == ThemeMode.light ? ThemeMode.dark : ThemeMode.light;
    notifyListeners();
  }

  void toggleBookmark(String id) {
    if (!bookmarkedIds.add(id)) {
      bookmarkedIds.remove(id);
    }
    notifyListeners();
  }

  void setLocation(String newState, String newCity) {
    stateName = newState;
    city = newCity;
    notifyListeners();
  }

  void adjustFontSize(double delta) {
    articleFontSize = (articleFontSize + delta).clamp(14.0, 22.0);
    notifyListeners();
  }

  void toggleDataSaver() {
    dataSaver = !dataSaver;
    notifyListeners();
  }

  void toggleBreakingAlerts() {
    breakingAlerts = !breakingAlerts;
    notifyListeners();
  }
}
