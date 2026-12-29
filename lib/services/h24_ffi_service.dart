import 'dart:ffi' as ffi;
import 'dart:io';
import 'package:ffi/ffi.dart';

typedef _VersionNative = ffi.Pointer<Utf8> Function();
typedef _VersionDart = ffi.Pointer<Utf8> Function();

typedef _FreeStringNative = ffi.Void Function(ffi.Pointer<Utf8>);
typedef _FreeStringDart = void Function(ffi.Pointer<Utf8>);

typedef _ScanUrlNative = ffi.Pointer<Utf8> Function(ffi.Pointer<Utf8>);
typedef _ScanUrlDart = ffi.Pointer<Utf8> Function(ffi.Pointer<Utf8>);

typedef _ScanHtmlNative = ffi.Pointer<Utf8> Function(
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
);
typedef _ScanHtmlDart = ffi.Pointer<Utf8> Function(
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
);

typedef _ExtractArticleUrlNative = ffi.Pointer<Utf8> Function(ffi.Pointer<Utf8>);
typedef _ExtractArticleUrlDart = ffi.Pointer<Utf8> Function(ffi.Pointer<Utf8>);

typedef _ExtractArticleHtmlNative = ffi.Pointer<Utf8> Function(
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
);
typedef _ExtractArticleHtmlDart = ffi.Pointer<Utf8> Function(
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
);

typedef _ProcessArticleJsonNative = ffi.Pointer<Utf8> Function(ffi.Pointer<Utf8>);
typedef _ProcessArticleJsonDart = ffi.Pointer<Utf8> Function(ffi.Pointer<Utf8>);

typedef _IsRealNewsNative = ffi.Int32 Function(
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
);
typedef _IsRealNewsDart = int Function(
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
);

typedef _ScoreArticleQualityNative = ffi.Double Function(
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
);
typedef _ScoreArticleQualityDart = double Function(
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
);

typedef _ClassifyArticleNative = ffi.Pointer<Utf8> Function(
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
);
typedef _ClassifyArticleDart = ffi.Pointer<Utf8> Function(
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
);

typedef _ClassifyCategoryNative = ffi.Pointer<Utf8> Function(
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
);
typedef _ClassifyCategoryDart = ffi.Pointer<Utf8> Function(
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
  ffi.Pointer<Utf8>,
);

typedef _AnalyzeSentimentNative = ffi.Double Function(ffi.Pointer<Utf8>);
typedef _AnalyzeSentimentDart = double Function(ffi.Pointer<Utf8>);

typedef _UpdaterInitNative = ffi.Pointer<Utf8> Function(ffi.Pointer<Utf8>);
typedef _UpdaterInitDart = ffi.Pointer<Utf8> Function(ffi.Pointer<Utf8>);

typedef _UpdaterStartNative = ffi.Void Function();
typedef _UpdaterStartDart = void Function();

typedef _UpdaterStopNative = ffi.Void Function();
typedef _UpdaterStopDart = void Function();

typedef _UpdaterSyncNative = ffi.Int32 Function();
typedef _UpdaterSyncDart = int Function();

typedef _UpdaterStatusNative = ffi.Pointer<Utf8> Function();
typedef _UpdaterStatusDart = ffi.Pointer<Utf8> Function();

typedef _UpdaterIsRunningNative = ffi.Int32 Function();
typedef _UpdaterIsRunningDart = int Function();

typedef _UpdaterSetIntervalNative = ffi.Void Function(ffi.Int32);
typedef _UpdaterSetIntervalDart = void Function(int);

typedef _UpdaterSetNetworkNative = ffi.Void Function(ffi.Int32, ffi.Int32);
typedef _UpdaterSetNetworkDart = void Function(int, int);

typedef _UpdaterSetWifiOnlyNative = ffi.Void Function(ffi.Int32);
typedef _UpdaterSetWifiOnlyDart = void Function(int);

/// FFI bridge to the Hindustani24 native engine (`libh24_ffi.so` / `h24_ffi.dll`).
/// Wraps the YallaNews newsBrain C++ C ABI for crawl, extract, validate, and
/// autonomous background sync (updater).
class H24FfiService {
  H24FfiService._();
  static final H24FfiService instance = H24FfiService._();

  ffi.DynamicLibrary? _lib;
  bool _initialized = false;

  _VersionDart? _version;
  _FreeStringDart? _freeString;

  _ScanUrlDart? _scanUrl;
  _ScanHtmlDart? _scanHtml;
  _ExtractArticleUrlDart? _extractArticleUrl;
  _ExtractArticleHtmlDart? _extractArticleHtml;
  _ProcessArticleJsonDart? _processArticleJson;

  _IsRealNewsDart? _isRealNews;
  _ScoreArticleQualityDart? _scoreArticleQuality;
  _ClassifyArticleDart? _classifyArticle;
  _ClassifyCategoryDart? _classifyCategory;
  _AnalyzeSentimentDart? _analyzeSentiment;

  _UpdaterInitDart? _updaterInit;
  _UpdaterStartDart? _updaterStart;
  _UpdaterStopDart? _updaterStop;
  _UpdaterSyncDart? _updaterSync;
  _UpdaterStatusDart? _updaterStatus;
  _UpdaterIsRunningDart? _updaterIsRunning;
  _UpdaterSetIntervalDart? _updaterSetInterval;
  _UpdaterSetNetworkDart? _updaterSetNetwork;
  _UpdaterSetWifiOnlyDart? _updaterSetWifiOnly;

  bool get isNativeLoaded => _lib != null;

  void init() {
    if (_initialized) return;
    _initialized = true;
    try {
      if (Platform.isAndroid) {
        _lib = ffi.DynamicLibrary.open('libh24_ffi.so');
      } else if (Platform.isWindows) {
        _lib = _openWindowsDll();
      } else if (Platform.isIOS || Platform.isMacOS) {
        _lib = ffi.DynamicLibrary.process();
      }

      final lib = _lib;
      if (lib == null) {
        print('[H24FfiService] Native library not available');
        return;
      }
      print('[H24FfiService] Native library loaded, resolving symbols...');

      _version = lib.lookupFunction<_VersionNative, _VersionDart>('h24_engine_version');
      print('[H24FfiService] Resolved h24_engine_version');
      _freeString = lib.lookupFunction<_FreeStringNative, _FreeStringDart>('h24_free_string');
      print('[H24FfiService] Resolved h24_free_string');

      _scanUrl = lib.lookupFunction<_ScanUrlNative, _ScanUrlDart>('h24_scan_url');
      _scanHtml =
          lib.lookupFunction<_ScanHtmlNative, _ScanHtmlDart>('h24_scan_html');
      _extractArticleUrl =
          lib.lookupFunction<_ExtractArticleUrlNative, _ExtractArticleUrlDart>(
              'h24_extract_article_url');
      _extractArticleHtml =
          lib.lookupFunction<_ExtractArticleHtmlNative, _ExtractArticleHtmlDart>(
              'h24_extract_article_html');
      _processArticleJson =
          lib.lookupFunction<_ProcessArticleJsonNative, _ProcessArticleJsonDart>(
              'h24_process_article_json');

      _isRealNews =
          lib.lookupFunction<_IsRealNewsNative, _IsRealNewsDart>('h24_is_real_news');
      _scoreArticleQuality =
          lib.lookupFunction<_ScoreArticleQualityNative, _ScoreArticleQualityDart>(
              'h24_score_article_quality');
      _classifyArticle =
          lib.lookupFunction<_ClassifyArticleNative, _ClassifyArticleDart>(
              'h24_classify_article');
      _classifyCategory =
          lib.lookupFunction<_ClassifyCategoryNative, _ClassifyCategoryDart>(
              'h24_classify_category');
      _analyzeSentiment =
          lib.lookupFunction<_AnalyzeSentimentNative, _AnalyzeSentimentDart>(
              'h24_analyze_sentiment');

      _updaterInit =
          lib.lookupFunction<_UpdaterInitNative, _UpdaterInitDart>('h24_updater_init');
      print('[H24FfiService] Resolved h24_updater_init');
      _updaterStart =
          lib.lookupFunction<_UpdaterStartNative, _UpdaterStartDart>('h24_updater_start');
      print('[H24FfiService] Resolved h24_updater_start');
      _updaterStop =
          lib.lookupFunction<_UpdaterStopNative, _UpdaterStopDart>('h24_updater_stop');
      _updaterSync =
          lib.lookupFunction<_UpdaterSyncNative, _UpdaterSyncDart>('h24_updater_synchronize');
      _updaterStatus =
          lib.lookupFunction<_UpdaterStatusNative, _UpdaterStatusDart>('h24_updater_status');
      _updaterIsRunning =
          lib.lookupFunction<_UpdaterIsRunningNative, _UpdaterIsRunningDart>(
              'h24_updater_is_running');
      _updaterSetInterval =
          lib.lookupFunction<_UpdaterSetIntervalNative, _UpdaterSetIntervalDart>(
              'h24_updater_set_interval');
      _updaterSetNetwork =
          lib.lookupFunction<_UpdaterSetNetworkNative, _UpdaterSetNetworkDart>(
              'h24_updater_set_network');
      _updaterSetWifiOnly =
          lib.lookupFunction<_UpdaterSetWifiOnlyNative, _UpdaterSetWifiOnlyDart>(
              'h24_updater_set_wifi_only');
    } catch (e) {
      print('[H24FfiService] DLL load error: $e');
      _lib = null;
    }
  }

  ffi.DynamicLibrary? _openWindowsDll() {
    final exeDir = Platform.executable;
    final exeParent = File(exeDir).parent.path;
    final candidates = <String>[
      'libh24_ffi.dll',
      'native/build/libh24_ffi.dll',
      'build/windows/x64/runner/Debug/libh24_ffi.dll',
      'build/windows/x64/runner/Release/libh24_ffi.dll',
      '$exeParent/libh24_ffi.dll',
    ];
    for (final path in candidates) {
      try {
        final lib = ffi.DynamicLibrary.open(path);
        print('[H24FfiService] DLL loaded from: $path');
        return lib;
      } catch (e) {
        print('[H24FfiService] Failed to load $path: $e');
      }
    }
    return null;
  }

  String engineVersion() {
    init();
    if (_version == null) return 'newsbrain_cpp/1.0.0';
    return _version!().toDartString();
  }

  /// Scans a live news website URL: downloads HTML, builds PageSkeleton,
  /// returns JSON. Returns `"{}"` when native is unavailable.
  String scanUrl(String url) {
    init();
    if (_scanUrl == null || _freeString == null) return '{}';
    final uPtr = url.toNativeUtf8();
    ffi.Pointer<Utf8>? outPtr;
    try {
      outPtr = _scanUrl!(uPtr);
      return outPtr.toDartString();
    } finally {
      calloc.free(uPtr);
      if (outPtr != null && outPtr != ffi.nullptr) {
        _freeString!(outPtr);
      }
    }
  }

  /// Scans raw HTML string into PageSkeleton JSON. Returns `"{}"` when native is unavailable.
  String scanHtml(String html, String baseUrl) {
    init();
    if (_scanHtml == null || _freeString == null) return '{}';
    final hPtr = html.toNativeUtf8();
    final uPtr = baseUrl.toNativeUtf8();
    ffi.Pointer<Utf8>? outPtr;
    try {
      outPtr = _scanHtml!(hPtr, uPtr);
      return outPtr.toDartString();
    } finally {
      calloc.free(hPtr);
      calloc.free(uPtr);
      if (outPtr != null && outPtr != ffi.nullptr) {
        _freeString!(outPtr);
      }
    }
  }

  /// Extracts a full article from a live article URL via newsBrain pipeline:
  /// fetch → parse → scan → detect → classify → rebuild → NewsArticle JSON.
  /// Returns `"{}"` when native is unavailable.
  String extractArticleUrl(String url) {
    init();
    if (_extractArticleUrl == null || _freeString == null) return '{}';
    final uPtr = url.toNativeUtf8();
    ffi.Pointer<Utf8>? outPtr;
    try {
      outPtr = _extractArticleUrl!(uPtr);
      return outPtr.toDartString();
    } finally {
      calloc.free(uPtr);
      if (outPtr != null && outPtr != ffi.nullptr) {
        _freeString!(outPtr);
      }
    }
  }

  /// Extracts a full article from raw HTML via newsBrain pipeline.
  /// Returns `"{}"` when native is unavailable.
  String extractArticleHtml(String html, String baseUrl) {
    init();
    if (_extractArticleHtml == null || _freeString == null) return '{}';
    final hPtr = html.toNativeUtf8();
    final uPtr = baseUrl.toNativeUtf8();
    ffi.Pointer<Utf8>? outPtr;
    try {
      outPtr = _extractArticleHtml!(hPtr, uPtr);
      return outPtr.toDartString();
    } finally {
      calloc.free(hPtr);
      calloc.free(uPtr);
      if (outPtr != null && outPtr != ffi.nullptr) {
        _freeString!(outPtr);
      }
    }
  }

  /// Unified processing contract: accepts JSON request, returns processing result JSON.
  /// Returns `"{}"` when native is unavailable.
  String processArticleJson(String requestJson) {
    init();
    if (_processArticleJson == null || _freeString == null) return '{}';
    final rPtr = requestJson.toNativeUtf8();
    ffi.Pointer<Utf8>? outPtr;
    try {
      outPtr = _processArticleJson!(rPtr);
      return outPtr.toDartString();
    } finally {
      calloc.free(rPtr);
      if (outPtr != null && outPtr != ffi.nullptr) {
        _freeString!(outPtr);
      }
    }
  }

  /// Returns 1 when the item looks like a real news article, 0 for boilerplate.
  /// Returns 0 when native is unavailable.
  int isRealNews(String title, String content, String summary, {String? url}) {
    init();
    if (_isRealNews == null) return 0;
    final tPtr = title.toNativeUtf8();
    final cPtr = content.toNativeUtf8();
    final sPtr = summary.toNativeUtf8();
    final uPtr = (url ?? '').toNativeUtf8();
    try {
      return _isRealNews!(tPtr, cPtr, sPtr, uPtr);
    } finally {
      calloc.free(tPtr);
      calloc.free(cPtr);
      calloc.free(sPtr);
      calloc.free(uPtr);
    }
  }

  /// Scores article quality 0.0 to 1.0. Returns 0.0 when native is unavailable.
  double scoreArticleQuality(String title, String content, String summary) {
    init();
    if (_scoreArticleQuality == null) return 0.0;
    final tPtr = title.toNativeUtf8();
    final cPtr = content.toNativeUtf8();
    final sPtr = summary.toNativeUtf8();
    try {
      return _scoreArticleQuality!(tPtr, cPtr, sPtr);
    } finally {
      calloc.free(tPtr);
      calloc.free(cPtr);
      calloc.free(sPtr);
    }
  }

  /// Classifies article NLP: category, subcategory, sentiment, keywords, entities.
  /// Returns `"{}"` when native is unavailable.
  String classifyArticle(String title, String content, String summary) {
    init();
    if (_classifyArticle == null || _freeString == null) return '{}';
    final tPtr = title.toNativeUtf8();
    final cPtr = content.toNativeUtf8();
    final sPtr = summary.toNativeUtf8();
    ffi.Pointer<Utf8>? outPtr;
    try {
      outPtr = _classifyArticle!(tPtr, cPtr, sPtr);
      return outPtr.toDartString();
    } finally {
      calloc.free(tPtr);
      calloc.free(cPtr);
      calloc.free(sPtr);
      if (outPtr != null && outPtr != ffi.nullptr) {
        _freeString!(outPtr);
      }
    }
  }

  /// Returns just the category string. Returns `"general"` when native is unavailable.
  String classifyCategory(String title, String content, String summary) {
    init();
    if (_classifyCategory == null || _freeString == null) return 'general';
    final tPtr = title.toNativeUtf8();
    final cPtr = content.toNativeUtf8();
    final sPtr = summary.toNativeUtf8();
    ffi.Pointer<Utf8>? outPtr;
    try {
      outPtr = _classifyCategory!(tPtr, cPtr, sPtr);
      return outPtr.toDartString();
    } finally {
      calloc.free(tPtr);
      calloc.free(cPtr);
      calloc.free(sPtr);
      if (outPtr != null && outPtr != ffi.nullptr) {
        _freeString!(outPtr);
      }
    }
  }

  /// Analyzes sentiment: returns double between -1.0 and 1.0. Returns 0.0 when unavailable.
  double analyzeSentiment(String text) {
    init();
    if (_analyzeSentiment == null) return 0.0;
    final tPtr = text.toNativeUtf8();
    try {
      return _analyzeSentiment!(tPtr);
    } finally {
      calloc.free(tPtr);
    }
  }

  /// Initializes the autonomous crawl+push updater with config JSON.
  /// Returns `{"ok":true}` when the native library is available.
  String updaterInit(String configJson) {
    init();
    if (_updaterInit == null || _freeString == null) return '{"ok":false,"reason":"native_unavailable"}';
    final cPtr = configJson.toNativeUtf8();
    ffi.Pointer<Utf8>? outPtr;
    try {
      outPtr = _updaterInit!(cPtr);
      return outPtr.toDartString();
    } finally {
      calloc.free(cPtr);
      if (outPtr != null && outPtr != ffi.nullptr) {
        _freeString!(outPtr);
      }
    }
  }

  /// Starts the background crawl+push worker thread.
  void updaterStart() {
    init();
    _updaterStart?.call();
  }

  /// Stops the background worker thread.
  void updaterStop() {
    init();
    _updaterStop?.call();
  }

  /// Runs one crawl+push pass immediately. Returns 1 on success, 0 otherwise.
  int updaterSynchronize() {
    init();
    if (_updaterSync == null) return 0;
    return _updaterSync!();
  }

  /// Returns updater status JSON. Returns `"{}"` when native is unavailable.
  String updaterStatus() {
    init();
    if (_updaterStatus == null || _freeString == null) return '{}';
    ffi.Pointer<Utf8>? outPtr;
    try {
      outPtr = _updaterStatus!();
      return outPtr.toDartString();
    } finally {
      if (outPtr != null && outPtr != ffi.nullptr) {
        _freeString!(outPtr);
      }
    }
  }

  /// Returns 1 if the updater worker is running, 0 otherwise.
  int updaterIsRunning() {
    init();
    if (_updaterIsRunning == null) return 0;
    return _updaterIsRunning!();
  }

  /// Sets the sync interval in seconds.
  void updaterSetInterval(int seconds) {
    init();
    _updaterSetInterval?.call(seconds);
  }

  /// Sets network state (online, wifi).
  void updaterSetNetwork(bool isOnline, bool isWifi) {
    init();
    _updaterSetNetwork?.call(isOnline ? 1 : 0, isWifi ? 1 : 0);
  }

  /// Sets wifi-only mode.
  void updaterSetWifiOnly(bool wifiOnly) {
    init();
    _updaterSetWifiOnly?.call(wifiOnly ? 1 : 0);
  }
}
