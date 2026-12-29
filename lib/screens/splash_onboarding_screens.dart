import 'package:flutter/material.dart';
import 'package:flutter_svg/flutter_svg.dart';
import '../l10n/h24_strings.dart';
import '../models/h24_models.dart';
import '../theme/h24_theme.dart';
import '../widgets/h24_logo.dart';

class SplashScreen extends StatefulWidget {
  final AppStateController appState;
  final VoidCallback onFinished;

  const SplashScreen({
    super.key,
    required this.appState,
    required this.onFinished,
  });

  @override
  State<SplashScreen> createState() => _SplashScreenState();
}

class _SplashScreenState extends State<SplashScreen> {
  @override
  void initState() {
    super.initState();
    Future.delayed(const Duration(milliseconds: 1600), () {
      if (mounted) widget.onFinished();
    });
  }

  @override
  Widget build(BuildContext context) {
    final isHindi = widget.appState.isHindi;
    return Scaffold(
      backgroundColor: Theme.of(context).cardColor,
      body: SafeArea(
        child: Column(
          mainAxisAlignment: MainAxisAlignment.spaceBetween,
          children: [
            const SizedBox(height: 24),
            Padding(
              padding: const EdgeInsets.symmetric(horizontal: 24),
              child: Column(
                children: [
                  const H24PillLogo(large: true),
                  const SizedBox(height: 18),
                  Text(
                    isHindi ? H24Strings.taglineHi : H24Strings.taglineEn,
                    textAlign: TextAlign.center,
                    style: const TextStyle(
                      color: H24Colors.brandBlue,
                      fontSize: 18,
                      fontWeight: FontWeight.w800,
                    ),
                  ),
                  const SizedBox(height: 8),
                  Container(
                    width: 140,
                    height: 4,
                    decoration: BoxDecoration(
                      color: H24Colors.primaryRed,
                      borderRadius: BorderRadius.circular(99),
                    ),
                  ),
                  const SizedBox(height: 22),
                  const SizedBox(
                    width: 24,
                    height: 24,
                    child: CircularProgressIndicator(
                      strokeWidth: 2.5,
                      color: H24Colors.primaryRed,
                    ),
                  ),
                ],
              ),
            ),
            SvgPicture.asset(
              'assets/hindustani24/brand-red-wave.svg',
              width: MediaQuery.of(context).size.width,
              fit: BoxFit.fitWidth,
            ),
          ],
        ),
      ),
    );
  }
}

class OnboardingScreen extends StatefulWidget {
  final AppStateController appState;
  final VoidCallback onComplete;

  const OnboardingScreen({
    super.key,
    required this.appState,
    required this.onComplete,
  });

  @override
  State<OnboardingScreen> createState() => _OnboardingScreenState();
}

class _OnboardingScreenState extends State<OnboardingScreen> {
  final Set<String> _selectedTopics = {'india', 'sports', 'tech'};

  @override
  Widget build(BuildContext context) {
    final isHindi = widget.appState.isHindi;
    return Scaffold(
      body: SafeArea(
        child: Padding(
          padding: const EdgeInsets.all(16),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              Row(
                mainAxisAlignment: MainAxisAlignment.spaceBetween,
                children: [
                  const H24PillLogo(),
                  TextButton(
                    onPressed: widget.onComplete,
                    child: Text(H24Strings.pick(isHindi, 'बिना लॉगिन जारी रखें', 'Skip as Guest')),
                  ),
                ],
              ),
              const SizedBox(height: 16),
              Text(
                H24Strings.pick(isHindi, 'अपनी भाषा और शहर चुनें', 'Personalize Hindustani24'),
                style: Theme.of(context).textTheme.headlineSmall,
              ),
              const SizedBox(height: 6),
              Text(
                H24Strings.pick(
                  isHindi,
                  'आपकी पसंद के अनुसार ताज़ा खबरें, रोज़गार और समुदाय दिखाए जाएंगे।',
                  'Get breaking news, local jobs, and city communities tailored for you.',
                ),
                style: Theme.of(context).textTheme.bodySmall,
              ),
              const SizedBox(height: 20),
              Text(
                '1. ${H24Strings.pick(isHindi, 'भाषा (Language)', 'Preferred Language')}',
                style: Theme.of(context).textTheme.titleMedium,
              ),
              const SizedBox(height: 8),
              Wrap(
                spacing: 8,
                children: [
                  ChoiceChip(
                    label: const Text('हिन्दी (Hindi)'),
                    selected: isHindi,
                    selectedColor: H24Colors.primaryRed,
                    labelStyle: TextStyle(color: isHindi ? Colors.white : null),
                    onSelected: (_) => widget.appState.setLanguage(true),
                  ),
                  ChoiceChip(
                    label: const Text('English'),
                    selected: !isHindi,
                    selectedColor: H24Colors.primaryRed,
                    labelStyle: TextStyle(color: !isHindi ? Colors.white : null),
                    onSelected: (_) => widget.appState.setLanguage(false),
                  ),
                  const ChoiceChip(label: Text('मराठी (Soon)'), selected: false, onSelected: null),
                  const ChoiceChip(label: Text('বাংলা (Soon)'), selected: false, onSelected: null),
                ],
              ),
              const SizedBox(height: 18),
              Text(
                '2. ${H24Strings.pick(isHindi, 'राज्य और शहर', 'State & City')}',
                style: Theme.of(context).textTheme.titleMedium,
              ),
              const SizedBox(height: 8),
              Row(
                children: [
                  Expanded(
                    child: OutlinedButton.icon(
                      onPressed: () => widget.appState.setLocation('Delhi NCR', 'New Delhi'),
                      icon: const H24SvgIcon('location', size: 16),
                      label: Text(widget.appState.stateName),
                    ),
                  ),
                  const SizedBox(width: 10),
                  Expanded(
                    child: OutlinedButton(
                      onPressed: () => widget.appState.setLocation('Maharashtra', 'Mumbai'),
                      child: Text(widget.appState.city),
                    ),
                  ),
                ],
              ),
              const SizedBox(height: 18),
              Text(
                '3. ${H24Strings.pick(isHindi, 'पसंदीदा विषय', 'Favourite Topics')}',
                style: Theme.of(context).textTheme.titleMedium,
              ),
              const SizedBox(height: 8),
              Wrap(
                spacing: 8,
                runSpacing: 6,
                children: H24Strings.categories.skip(1).take(6).map((cat) {
                  final id = cat['id']!;
                  final sel = _selectedTopics.contains(id);
                  return FilterChip(
                    label: Text(H24Strings.pick(isHindi, cat['hi']!, cat['en']!)),
                    selected: sel,
                    selectedColor: H24Colors.primaryRed.withValues(alpha: 0.18),
                    onSelected: (v) {
                      setState(() {
                        if (v) {
                          _selectedTopics.add(id);
                        } else {
                          _selectedTopics.remove(id);
                        }
                      });
                    },
                  );
                }).toList(),
              ),
              const Spacer(),
              SizedBox(
                width: double.infinity,
                child: FilledButton(
                  onPressed: widget.onComplete,
                  style: FilledButton.styleFrom(
                    backgroundColor: H24Colors.primaryRed,
                    padding: const EdgeInsets.symmetric(vertical: 14),
                    shape: RoundedRectangleBorder(borderRadius: BorderRadius.circular(10)),
                  ),
                  child: Text(
                    H24Strings.pick(isHindi, 'मेरा न्यूज़ फ़ीड खोलें', 'Start Reading News'),
                    style: const TextStyle(fontSize: 15, fontWeight: FontWeight.w700),
                  ),
                ),
              ),
            ],
          ),
        ),
      ),
    );
  }
}
