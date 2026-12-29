# Hindustani24 C++20 Native Engine

Modular, widget-independent C++20 engine libraries powering Hindustani24 on Android (NDK), Windows, and iOS via Flutter FFI.

## Libraries
1. `h24_core`: UTF-8 Devanagari/Indic/Latin script detection, text normalization, JSON escaping.
2. `h24_feed_engine`: Feed deduplication, breaking-news boost, recency decay, and topic affinity ranking.
3. `h24_search_engine`: Bilingual Hindi + English tokenized search relevance scoring.
4. `h24_content_engine`: HTML tag/entity stripping and script-aware reading time estimation.
5. `h24_media_engine`: URL safety validation and Data-Saver responsive image URL builder.
6. `h24_cache_engine`: Thread-safe bounded LRU + TTL cache for offline articles and incremental sync.
7. `h24_ffi`: C-ABI (`extern "C"`) shared library (`libh24_ffi.so` / `h24_ffi.dll`) consumed by `lib/services/h24_ffi_service.dart`.

## Build & Test (Desktop)
```bash
cmake -S native -B native/build -DH24_BUILD_TESTS=ON
cmake --build native/build --config Release
ctest --test-dir native/build -C Release --output-on-failure
```
