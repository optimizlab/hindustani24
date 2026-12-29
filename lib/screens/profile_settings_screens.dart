import 'package:flutter/material.dart';
import '../l10n/h24_strings.dart';
import '../models/h24_models.dart';
import '../services/h24_api_service.dart';
import '../services/h24_ffi_service.dart';
import '../theme/h24_theme.dart';
import '../widgets/h24_logo.dart';

class ProfileScreen extends StatelessWidget {
  final AppStateController appState;

  const ProfileScreen({super.key, required this.appState});

  @override
  Widget build(BuildContext context) {
    final isHindi = appState.isHindi;
    return Scaffold(
      appBar: AppBar(
        title: Text(H24Strings.pick(isHindi, 'मेरी प्रोफ़ाइल', 'My Profile')),
        actions: [
          IconButton(
            onPressed: () => Navigator.of(context).push(
              MaterialPageRoute(builder: (_) => SettingsScreen(appState: appState)),
            ),
            icon: const H24SvgIcon('settings', size: 21),
          ),
        ],
      ),
      body: ListView(
        padding: const EdgeInsets.all(14),
        children: [
          Container(
            padding: const EdgeInsets.all(14),
            margin: const EdgeInsets.only(bottom: 14),
            decoration: BoxDecoration(
              color: Theme.of(context).cardColor,
              borderRadius: BorderRadius.circular(14),
              border: Border.all(color: Theme.of(context).dividerColor),
            ),
            child: Row(
              children: [
                const CircleAvatar(
                  radius: 26,
                  backgroundColor: H24Colors.brandBlue,
                  child: Text('AK', style: TextStyle(color: Colors.white, fontWeight: FontWeight.w800)),
                ),
                const SizedBox(width: 12),
                Expanded(
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      const Text('अर्जुन कुमार', style: TextStyle(fontWeight: FontWeight.w800, fontSize: 16)),
                      Text('${appState.city} • ${appState.bookmarkedIds.length} ${H24Strings.pick(isHindi, 'सहेजी गई ख़बरें', 'Saved')}',
                          style: Theme.of(context).textTheme.bodySmall),
                    ],
                  ),
                ),
              ],
            ),
          ),
          _menuTile(context, Icons.bookmark_outline, H24Strings.pick(isHindi, 'सहेजी गई ख़बरें', 'Saved News')),
          _menuTile(context, Icons.topic_outlined, H24Strings.pick(isHindi, 'फ़ॉलो किए गए विषय', 'Followed Topics')),
          _menuTile(context, Icons.work_outline, H24Strings.pick(isHindi, 'मेरे क्लासिफाइड विज्ञापन', 'My Listings')),
          _menuTile(context, Icons.groups_outlined, H24Strings.pick(isHindi, 'मेरे समुदाय', 'My Communities')),
          _menuTile(
            context,
            Icons.settings_outlined,
            H24Strings.pick(isHindi, 'भाषा, थीम और सेटिंग्स', 'Language, Theme & Settings'),
            onTap: () => Navigator.of(context).push(
              MaterialPageRoute(builder: (_) => SettingsScreen(appState: appState)),
            ),
          ),
        ],
      ),
    );
  }

  Widget _menuTile(BuildContext context, IconData icon, String title, {VoidCallback? onTap}) {
    return Padding(
      padding: const EdgeInsets.only(bottom: 8),
      child: Material(
        color: Theme.of(context).cardColor,
        shape: RoundedRectangleBorder(
          borderRadius: BorderRadius.circular(12),
          side: BorderSide(color: Theme.of(context).dividerColor),
        ),
        clipBehavior: Clip.antiAlias,
        child: ListTile(
          leading: Icon(icon),
          title: Text(title, style: const TextStyle(fontWeight: FontWeight.w600, fontSize: 14)),
          trailing: const Icon(Icons.chevron_right),
          onTap: onTap ?? () {},
        ),
      ),
    );
  }
}

class SettingsScreen extends StatelessWidget {
  final AppStateController appState;

  const SettingsScreen({super.key, required this.appState});

  @override
  Widget build(BuildContext context) {
    final isHindi = appState.isHindi;
    return Scaffold(
      appBar: AppBar(
        title: Text(H24Strings.pick(isHindi, 'सेटिंग्स', 'Settings')),
      ),
      body: ListView(
        padding: const EdgeInsets.all(14),
        children: [
          SwitchListTile(
            title: Text(H24Strings.pick(isHindi, 'हिन्दी भाषा (Hindi)', 'Hindi Language')),
            subtitle: Text(H24Strings.pick(isHindi, 'बंद करने पर English चालू होगी', 'Switch between Hindi & English')),
            value: appState.isHindi,
            activeThumbColor: H24Colors.primaryRed,
            onChanged: (_) => appState.toggleLanguage(),
          ),
          SwitchListTile(
            title: Text(H24Strings.pick(isHindi, 'डार्क मोड (Dark Theme)', 'Dark Mode')),
            value: appState.themeMode == ThemeMode.dark,
            activeThumbColor: H24Colors.primaryRed,
            onChanged: (_) => appState.toggleTheme(),
          ),
          SwitchListTile(
            title: Text(H24Strings.pick(isHindi, 'डेटा सेवर और ऑफ़लाइन कैश', 'Data Saver & Offline Cache')),
            subtitle: Text(H24Strings.pick(isHindi, 'कम RAM और मोबाइल डेटा के लिए अनुकूलित', 'Optimizes image width via C++20 h24_media_engine')),
            value: appState.dataSaver,
            activeThumbColor: H24Colors.primaryRed,
            onChanged: (_) => appState.toggleDataSaver(),
          ),
          SwitchListTile(
            title: Text(H24Strings.pick(isHindi, 'ब्रेकिंग न्यूज़ अलर्ट', 'Breaking News Alerts')),
            value: appState.breakingAlerts,
            activeThumbColor: H24Colors.primaryRed,
            onChanged: (_) => appState.toggleBreakingAlerts(),
          ),
          const Divider(),
          ListTile(
            leading: const Icon(Icons.cloud_outlined),
            title: Text(H24Strings.pick(isHindi, 'API सर्वर URL', 'API Server Base URL')),
            subtitle: Text(H24ApiService.instance.baseUrl),
            trailing: const Icon(Icons.edit_outlined),
            onTap: () => _editApiUrl(context, isHindi),
          ),
          ListTile(
            leading: const Icon(Icons.memory),
            title: const Text('C++20 Native Engine'),
            subtitle: Text(H24FfiService.instance.engineVersion()),
          ),
        ],
      ),
    );
  }

  void _editApiUrl(BuildContext context, bool isHindi) {
    final ctrl = TextEditingController(text: H24ApiService.instance.baseUrl);
    showDialog<void>(
      context: context,
      builder: (ctx) => AlertDialog(
        title: Text(H24Strings.pick(isHindi, 'API सर्वर URL सेट करें', 'Set API Base URL')),
        content: TextField(
          controller: ctrl,
          decoration: const InputDecoration(hintText: 'https://your-domain.com/api'),
        ),
        actions: [
          TextButton(onPressed: () => Navigator.pop(ctx), child: Text(H24Strings.pick(isHindi, 'रद्द करें', 'Cancel'))),
          FilledButton(
            onPressed: () async {
              H24ApiService.instance.setBaseUrl(ctrl.text);
              final ok = await H24ApiService.instance.checkHealth();
              if (!ctx.mounted) return;
              Navigator.pop(ctx);
              ScaffoldMessenger.of(context).showSnackBar(
                SnackBar(
                  content: Text(ok
                      ? H24Strings.pick(isHindi, 'सर्वर से कनेक्शन सफल!', 'Connected to Hindustani24 API!')
                      : H24Strings.pick(isHindi, 'URL सहेजा गया (ऑफ़लाइन/अप्राप्य)', 'URL saved (server unreachable right now)')),
                ),
              );
            },
            child: Text(H24Strings.pick(isHindi, 'सहेजें और जांचें', 'Save & Test')),
          ),
        ],
      ),
    );
  }
}
