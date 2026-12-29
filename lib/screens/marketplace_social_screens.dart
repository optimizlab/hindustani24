import 'package:flutter/material.dart';
import '../l10n/h24_strings.dart';
import '../models/h24_models.dart';
import '../services/h24_api_service.dart';
import '../theme/h24_theme.dart';
import '../widgets/h24_logo.dart';

class JobsClassifiedsScreen extends StatefulWidget {
  final AppStateController appState;

  const JobsClassifiedsScreen({super.key, required this.appState});

  @override
  State<JobsClassifiedsScreen> createState() => _JobsClassifiedsScreenState();
}

class _JobsClassifiedsScreenState extends State<JobsClassifiedsScreen> {
  int _catIndex = 0;
  List<ClassifiedListing> _remoteListings = const [];

  @override
  void initState() {
    super.initState();
    _loadListings();
  }

  Future<void> _loadListings() async {
    final fetched = await H24ApiService.instance.fetchClassifieds();
    if (mounted && fetched.isNotEmpty) {
      setState(() => _remoteListings = fetched);
    }
  }

  @override
  Widget build(BuildContext context) {
    final isHindi = widget.appState.isHindi;
    final cats = [
      ['all', 'सभी', 'All'],
      ['jobs', 'नौकरियाँ', 'Jobs'],
      ['property', 'प्रॉपर्टी', 'Property'],
      ['vehicles', 'वाहन', 'Vehicles'],
      ['electronics', 'इलेक्ट्रॉनिक्स', 'Electronics'],
      ['mobiles', 'मोबाइल', 'Mobiles'],
      ['household', 'घरेलू सामान', 'Household'],
      ['services', 'स्थानीय सेवाएं', 'Services'],
    ];

    final catId = cats[_catIndex][0];
    final source = _remoteListings;
    final items = source
        .where((l) => catId == 'all' || l.categoryId == catId)
        .toList();

    return Scaffold(
      appBar: AppBar(
        title: Text(H24Strings.pick(isHindi, 'रोज़गार व क्लासिफाइड्स', 'Jobs & Classifieds')),
        actions: [
          Padding(
            padding: const EdgeInsets.only(right: 10),
            child: FilledButton(
              onPressed: () => _showPostAdSheet(context, isHindi),
              style: FilledButton.styleFrom(backgroundColor: H24Colors.primaryRed),
              child: Text('+ ${H24Strings.pick(isHindi, 'विज्ञापन दें', 'Post Ad')}'),
            ),
          ),
        ],
      ),
      body: ListView(
        padding: const EdgeInsets.all(14),
        children: [
          SizedBox(
            height: 40,
            child: ListView.separated(
              scrollDirection: Axis.horizontal,
              itemCount: cats.length,
              separatorBuilder: (_, __) => const SizedBox(width: 8),
              itemBuilder: (context, idx) {
                final active = idx == _catIndex;
                return ChoiceChip(
                  label: Text(H24Strings.pick(isHindi, cats[idx][1], cats[idx][2])),
                  selected: active,
                  selectedColor: H24Colors.primaryRed,
                  labelStyle: TextStyle(color: active ? Colors.white : null),
                  onSelected: (_) => setState(() => _catIndex = idx),
                );
              },
            ),
          ),
          const SizedBox(height: 12),
          ...items.map((item) => Container(
                margin: const EdgeInsets.only(bottom: 10),
                padding: const EdgeInsets.all(12),
                decoration: BoxDecoration(
                  color: Theme.of(context).cardColor,
                  borderRadius: BorderRadius.circular(12),
                  border: Border.all(color: Theme.of(context).dividerColor),
                ),
                child: Column(
                  crossAxisAlignment: CrossAxisAlignment.start,
                  children: [
                    Row(
                      mainAxisAlignment: MainAxisAlignment.spaceBetween,
                      children: [
                        Text(item.price, style: const TextStyle(color: H24Colors.primaryRed, fontWeight: FontWeight.w800, fontSize: 15)),
                        if (item.isFeatured)
                          Container(
                            padding: const EdgeInsets.symmetric(horizontal: 6, vertical: 2),
                            decoration: BoxDecoration(
                              color: H24Colors.warning.withValues(alpha: 0.14),
                              borderRadius: BorderRadius.circular(4),
                            ),
                            child: Text(H24Strings.pick(isHindi, '★ फ़ीचर्ड', '★ FEATURED'),
                                style: const TextStyle(color: H24Colors.warning, fontSize: 10, fontWeight: FontWeight.w700)),
                          ),
                      ],
                    ),
                    const SizedBox(height: 6),
                    Text(isHindi ? item.titleHi : item.titleEn, style: Theme.of(context).textTheme.titleMedium),
                    const SizedBox(height: 8),
                    Row(
                      mainAxisAlignment: MainAxisAlignment.spaceBetween,
                      children: [
                        Text('📍 ${item.location}', style: Theme.of(context).textTheme.bodySmall),
                        TextButton(
                          onPressed: () => Navigator.of(context).push(
                            MaterialPageRoute(
                              builder: (_) => ChatScreen(appState: widget.appState, peerName: item.sellerName),
                            ),
                          ),
                          child: Text(H24Strings.pick(isHindi, 'संपर्क करें ›', 'Contact Seller ›')),
                        ),
                      ],
                    ),
                  ],
                ),
              )),
        ],
      ),
    );
  }

  void _showPostAdSheet(BuildContext context, bool isHindi) {
    final titleCtrl = TextEditingController();
    final priceCtrl = TextEditingController();
    showModalBottomSheet<void>(
      context: context,
      builder: (ctx) => Padding(
        padding: const EdgeInsets.all(16),
        child: Column(
          mainAxisSize: MainAxisSize.min,
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            Text(H24Strings.pick(isHindi, 'नया विज्ञापन पोस्ट करें', 'Create New Listing'),
                style: Theme.of(context).textTheme.titleLarge),
            const SizedBox(height: 12),
            TextField(
              controller: titleCtrl,
              decoration: InputDecoration(labelText: H24Strings.pick(isHindi, 'शीर्षक', 'Listing Title')),
            ),
            const SizedBox(height: 8),
            TextField(
              controller: priceCtrl,
              decoration: InputDecoration(labelText: H24Strings.pick(isHindi, 'कीमत या वेतन (₹)', 'Price or Salary (₹)')),
            ),
            const SizedBox(height: 16),
            SizedBox(
              width: double.infinity,
              child: FilledButton(
                onPressed: () async {
                  final ok = await H24ApiService.instance.createClassified(
                    title: titleCtrl.text.trim(),
                    price: priceCtrl.text.trim(),
                    location: widget.appState.city,
                    language: isHindi ? 'hi' : 'en',
                  );
                  if (!ctx.mounted) return;
                  Navigator.of(ctx).pop();
                  if (ok) _loadListings();
                  ScaffoldMessenger.of(context).showSnackBar(
                    SnackBar(
                      content: Text(ok
                          ? H24Strings.pick(isHindi, 'विज्ञापन प्रकाशित हुआ!', 'Listing published!')
                          : H24Strings.pick(isHindi, 'विज्ञापन स्थानीय रूप से सहेजा गया', 'Saved locally (API pending)')),
                    ),
                  );
                },
                style: FilledButton.styleFrom(backgroundColor: H24Colors.primaryRed),
                child: Text(H24Strings.pick(isHindi, 'समीक्षा के लिए भेजें', 'Submit for Review')),
              ),
            ),
          ],
        ),
      ),
    );
  }
}

class CommunityScreen extends StatefulWidget {
  final AppStateController appState;

  const CommunityScreen({super.key, required this.appState});

  @override
  State<CommunityScreen> createState() => _CommunityScreenState();
}

class _CommunityScreenState extends State<CommunityScreen> {
  int? _pollVote;
  List<CommunityPost> _remotePosts = const [];

  @override
  void initState() {
    super.initState();
    _loadPosts();
  }

  Future<void> _loadPosts() async {
    final fetched = await H24ApiService.instance.fetchCommunityPosts();
    if (mounted && fetched.isNotEmpty) {
      setState(() => _remotePosts = fetched);
    }
  }

  @override
  Widget build(BuildContext context) {
    final isHindi = widget.appState.isHindi;
    final posts = _remotePosts;
    return Scaffold(
      appBar: AppBar(
        title: Text(H24Strings.pick(isHindi, 'समुदाय', 'Community')),
        actions: [
          TextButton.icon(
            onPressed: () => Navigator.of(context).push(
              MaterialPageRoute(builder: (_) => ChatScreen(appState: widget.appState, peerName: 'रोहित मेहता')),
            ),
            icon: const Icon(Icons.chat_bubble_outline, size: 18),
            label: Text(H24Strings.pick(isHindi, 'चैट', 'Chat')),
          ),
        ],
      ),
      body: ListView.builder(
        padding: const EdgeInsets.all(14),
        itemCount: posts.length,
        itemBuilder: (context, idx) {
          final post = posts[idx];
          final options = isHindi ? post.pollOptionsHi : post.pollOptionsEn;
          return Container(
            margin: const EdgeInsets.only(bottom: 12),
            padding: const EdgeInsets.all(12),
            decoration: BoxDecoration(
              color: Theme.of(context).cardColor,
              borderRadius: BorderRadius.circular(12),
              border: Border.all(color: Theme.of(context).dividerColor),
            ),
            child: Column(
              crossAxisAlignment: CrossAxisAlignment.start,
              children: [
                Row(
                  mainAxisAlignment: MainAxisAlignment.spaceBetween,
                  children: [
                    Column(
                      crossAxisAlignment: CrossAxisAlignment.start,
                      children: [
                        Text('${post.author} ✓', style: const TextStyle(fontWeight: FontWeight.w700)),
                        Text('${isHindi ? post.groupHi : post.groupEn} • ${isHindi ? post.timeHi : post.timeEn}',
                            style: Theme.of(context).textTheme.bodySmall),
                      ],
                    ),
                    IconButton(
                      onPressed: () => _showModerationSheet(context, isHindi),
                      icon: const H24SvgIcon('shield', size: 18),
                    ),
                  ],
                ),
                const SizedBox(height: 8),
                Text(isHindi ? post.textHi : post.textEn),
                if (options != null) ...[
                  const SizedBox(height: 10),
                  ...List.generate(options.length, (i) {
                    final selected = _pollVote == i;
                    return InkWell(
                      onTap: () => setState(() => _pollVote = i),
                      child: Container(
                        width: double.infinity,
                        margin: const EdgeInsets.only(bottom: 6),
                        padding: const EdgeInsets.symmetric(horizontal: 12, vertical: 9),
                        decoration: BoxDecoration(
                          color: selected ? H24Colors.primaryRed.withValues(alpha: 0.1) : Theme.of(context).colorScheme.surfaceContainerHighest,
                          borderRadius: BorderRadius.circular(8),
                          border: Border.all(color: selected ? H24Colors.primaryRed : Theme.of(context).dividerColor),
                        ),
                        child: Text(options[i]),
                      ),
                    );
                  }),
                ],
                const SizedBox(height: 6),
                Row(
                  mainAxisAlignment: MainAxisAlignment.spaceBetween,
                  children: [
                    Text('❤️ ${post.likes} • 💬 ${post.comments}', style: Theme.of(context).textTheme.bodySmall),
                    Text(H24Strings.pick(isHindi, '+ फ़ॉलो करें', '+ Follow'),
                        style: const TextStyle(color: H24Colors.brandBlue, fontWeight: FontWeight.w700, fontSize: 12.5)),
                  ],
                ),
              ],
            ),
          );
        },
      ),
    );
  }

  void _showModerationSheet(BuildContext context, bool isHindi) {
    showModalBottomSheet<void>(
      context: context,
      builder: (_) => Padding(
        padding: const EdgeInsets.all(16),
        child: Column(
          mainAxisSize: MainAxisSize.min,
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            Text('🛡️ ${H24Strings.pick(isHindi, 'सुरक्षा और मॉडरेशन', 'Safety & Moderation')}',
                style: Theme.of(context).textTheme.titleLarge),
            const SizedBox(height: 10),
            ListTile(
              leading: const Icon(Icons.flag_outlined),
              title: Text(H24Strings.pick(isHindi, 'स्पैम या गलत जानकारी रिपोर्ट करें', 'Report Spam or Misinformation')),
              onTap: () => Navigator.of(context).pop(),
            ),
            ListTile(
              leading: const Icon(Icons.block, color: H24Colors.primaryRed),
              title: Text(H24Strings.pick(isHindi, 'उपयोगकर्ता को ब्लॉक करें', 'Block User')),
              onTap: () => Navigator.of(context).pop(),
            ),
          ],
        ),
      ),
    );
  }
}

class ChatScreen extends StatefulWidget {
  final AppStateController appState;
  final String peerName;

  const ChatScreen({super.key, required this.appState, required this.peerName});

  @override
  State<ChatScreen> createState() => _ChatScreenState();
}

class _ChatScreenState extends State<ChatScreen> {
  final TextEditingController _msgCtrl = TextEditingController();
  final List<ChatMessage> _messages = [
    const ChatMessage(text: 'नमस्ते! क्या यह आइटम अभी भी उपलब्ध है?', isOutgoing: false, time: '10:12 AM'),
    const ChatMessage(text: 'जी हाँ, दिल्ली साउथ एक्स में देख सकते हैं।', isOutgoing: true, time: '10:14 AM'),
  ];

  @override
  void dispose() {
    _msgCtrl.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    final isHindi = widget.appState.isHindi;
    return Scaffold(
      appBar: AppBar(
        title: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            Text(widget.peerName, style: const TextStyle(fontSize: 15, fontWeight: FontWeight.w700)),
            Text(
              H24Strings.pick(isHindi, 'ऑनलाइन • सत्यापित', 'Online • Verified'),
              style: const TextStyle(fontSize: 11, color: H24Colors.success),
            ),
          ],
        ),
        actions: [
          IconButton(
            onPressed: () {
              ScaffoldMessenger.of(context).showSnackBar(
                SnackBar(content: Text(H24Strings.pick(isHindi, 'उपयोगकर्ता ब्लॉक/रिपोर्ट विकल्प', 'Block & Report safety guard active'))),
              );
            },
            icon: const H24SvgIcon('shield', size: 20),
          ),
        ],
      ),
      body: Column(
        children: [
          Expanded(
            child: ListView(
              padding: const EdgeInsets.all(14),
              children: [
                Container(
                  padding: const EdgeInsets.all(10),
                  margin: const EdgeInsets.only(bottom: 12),
                  decoration: BoxDecoration(
                    color: Theme.of(context).colorScheme.surfaceContainerHighest,
                    borderRadius: BorderRadius.circular(8),
                  ),
                  child: Text(
                    '🛡️ ${H24Strings.pick(isHindi, 'सुरक्षा टिप: एडवांस पेमेंट से पहले सामान स्वयं जांचें।', 'Safety Tip: Inspect items in person before sending advance payment.')}',
                    style: Theme.of(context).textTheme.bodySmall,
                    textAlign: TextAlign.center,
                  ),
                ),
                ..._messages.map((m) => Align(
                      alignment: m.isOutgoing ? Alignment.centerRight : Alignment.centerLeft,
                      child: Container(
                        margin: const EdgeInsets.only(bottom: 8),
                        padding: const EdgeInsets.symmetric(horizontal: 12, vertical: 9),
                        decoration: BoxDecoration(
                          color: m.isOutgoing ? H24Colors.brandBlue : Theme.of(context).cardColor,
                          borderRadius: BorderRadius.circular(12),
                          border: m.isOutgoing ? null : Border.all(color: Theme.of(context).dividerColor),
                        ),
                        child: Text(
                          m.text,
                          style: TextStyle(color: m.isOutgoing ? Colors.white : null),
                        ),
                      ),
                    )),
              ],
            ),
          ),
          SafeArea(
            child: Padding(
              padding: const EdgeInsets.all(10),
              child: Row(
                children: [
                  Expanded(
                    child: TextField(
                      controller: _msgCtrl,
                      decoration: InputDecoration(
                        hintText: H24Strings.pick(isHindi, 'संदेश लिखें...', 'Type a message...'),
                        border: OutlineInputBorder(borderRadius: BorderRadius.circular(999)),
                        contentPadding: const EdgeInsets.symmetric(horizontal: 16, vertical: 10),
                      ),
                    ),
                  ),
                  const SizedBox(width: 8),
                  FilledButton(
                    onPressed: () {
                      final text = _msgCtrl.text.trim();
                      if (text.isEmpty) return;
                      setState(() {
                        _messages.add(ChatMessage(text: text, isOutgoing: true, time: 'Now'));
                        _msgCtrl.clear();
                      });
                    },
                    style: FilledButton.styleFrom(backgroundColor: H24Colors.primaryRed),
                    child: Text(H24Strings.pick(isHindi, 'भेजें', 'Send')),
                  ),
                ],
              ),
            ),
          ),
        ],
      ),
    );
  }
}
