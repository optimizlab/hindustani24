import 'package:flutter/material.dart';
import 'package:flutter_localizations/flutter_localizations.dart';
import 'data/h24_repository.dart';
import 'models/h24_models.dart';
import 'screens/home_news_screens.dart';
import 'screens/splash_onboarding_screens.dart';
import 'services/h24_ffi_service.dart';
import 'theme/h24_theme.dart';

void main() {
  WidgetsFlutterBinding.ensureInitialized();
  H24FfiService.instance.init();
  // Start autonomous crawl→push pipeline (YallaNews Updater pattern).
  H24Repository.instance.startAutonomousCrawl(
    syncIntervalSeconds: 300,
    maxArticlesPerSync: 20,
    language: 'hi',
    wifiOnly: false,
  );
  runApp(const Hindustani24App());
}

enum _AppStage { splash, onboarding, main }

class Hindustani24App extends StatefulWidget {
  const Hindustani24App({super.key});

  @override
  State<Hindustani24App> createState() => _Hindustani24AppState();
}

class _Hindustani24AppState extends State<Hindustani24App> {
  final AppStateController _appState = AppStateController();
  _AppStage _stage = _AppStage.splash;

  @override
  void dispose() {
    _appState.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    return AnimatedBuilder(
      animation: _appState,
      builder: (context, _) {
        return MaterialApp(
          title: 'Hindustani24',
          debugShowCheckedModeBanner: false,
          theme: H24Theme.light(isHindi: _appState.isHindi),
          darkTheme: H24Theme.dark(isHindi: _appState.isHindi),
          themeMode: _appState.themeMode,
          locale: Locale(_appState.isHindi ? 'hi' : 'en'),
          supportedLocales: const [Locale('hi'), Locale('en')],
          localizationsDelegates: const [
            GlobalMaterialLocalizations.delegate,
            GlobalWidgetsLocalizations.delegate,
            GlobalCupertinoLocalizations.delegate,
          ],
          home: switch (_stage) {
            _AppStage.splash => SplashScreen(
                appState: _appState,
                onFinished: () => setState(() => _stage = _AppStage.onboarding),
              ),
            _AppStage.onboarding => OnboardingScreen(
                appState: _appState,
                onComplete: () => setState(() => _stage = _AppStage.main),
              ),
            _AppStage.main => HomeShell(appState: _appState),
          },
        );
      },
    );
  }
}
