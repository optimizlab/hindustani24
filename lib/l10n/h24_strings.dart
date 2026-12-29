class H24Strings {
  H24Strings._();

  static String pick(bool isHindi, String hi, String en) => isHindi ? hi : en;

  static const String taglineHi = 'भारत की हर खबर सबसे पहले!';
  static const String taglineEn = 'Breaking News • Classifieds • Chat • Meet People';

  static const List<Map<String, String>> navTabs = [
    {'id': 'home', 'hi': 'होम', 'en': 'Home'},
    {'id': 'videos', 'hi': 'वीडियो', 'en': 'Videos'},
    {'id': 'jobs', 'hi': 'रोज़गार', 'en': 'Jobs'},
    {'id': 'community', 'hi': 'समुदाय', 'en': 'Community'},
    {'id': 'profile', 'hi': 'प्रोफ़ाइल', 'en': 'Profile'},
  ];

  static const List<Map<String, String>> categories = [
    {'id': 'all', 'hi': 'होम', 'en': 'Home', 'emoji': '🏠'},
    {'id': 'india', 'hi': 'भारत', 'en': 'India', 'emoji': '🇮🇳'},
    {'id': 'world', 'hi': 'दुनिया', 'en': 'World', 'emoji': '🌐'},
    {'id': 'sports', 'hi': 'खेल', 'en': 'Sports', 'emoji': '🏆'},
    {'id': 'entertainment', 'hi': 'मनोरंजन', 'en': 'Entertainment', 'emoji': '🎬'},
    {'id': 'business', 'hi': 'बिज़नेस', 'en': 'Business', 'emoji': '📈'},
    {'id': 'tech', 'hi': 'टेक्नोलॉजी', 'en': 'Tech', 'emoji': '💻'},
    {'id': 'health', 'hi': 'स्वास्थ्य', 'en': 'Health', 'emoji': '❤️'},
    {'id': 'education', 'hi': 'शिक्षा', 'en': 'Education', 'emoji': '🎓'},
    {'id': 'lifestyle', 'hi': 'जीवनशैली', 'en': 'Lifestyle', 'emoji': '🪷'},
  ];
}
