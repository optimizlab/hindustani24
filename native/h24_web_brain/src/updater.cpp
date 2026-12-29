#include "../include/updater.hpp"
#include "../include/http_fetcher.h"
#include "../../yalla_engine/nlohmann/json.hpp"

#include <algorithm>
#include <cmath>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#include <winhttp.h>
#pragma comment(lib, "winhttp.lib")
#endif

namespace newsbrain {

namespace {

int64_t nowEpochMs() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

std::string urlEncodeParam(const std::string& value) {
    static const char hex[] = "0123456789ABCDEF";
    std::string out;
    out.reserve(value.size() * 2);
    for (unsigned char c : value) {
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            out.push_back(static_cast<char>(c));
        } else if (c == ' ') {
            out.push_back('+');
        } else {
            out.push_back('%');
            out.push_back(hex[(c >> 4) & 0xF]);
            out.push_back(hex[c & 0xF]);
        }
    }
    return out;
}

} // namespace

Updater& Updater::instance() {
    static Updater inst;
    return inst;
}

Updater::~Updater() {
    stop();
}

void Updater::initialize(const std::string& configJson) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!configJson.empty()) {
        try {
            auto j = nlohmann::json::parse(configJson);
            if (j.is_object()) {
                if (j.contains("base_url") && j["base_url"].is_string()) {
                    config_.baseUrl = j["base_url"].get<std::string>();
                }
                if (j.contains("language") && j["language"].is_string()) {
                    config_.language = j["language"].get<std::string>();
                }
                if (j.contains("country_code") && j["country_code"].is_string()) {
                    config_.countryCode = j["country_code"].get<std::string>();
                }
                if (j.contains("category") && j["category"].is_string()) {
                    config_.category = j["category"].get<std::string>();
                }
                if (j.contains("auth_token") && j["auth_token"].is_string()) {
                    config_.authToken = j["auth_token"].get<std::string>();
                }
                if (j.contains("sync_interval_seconds") && j["sync_interval_seconds"].is_number_integer()) {
                    config_.syncIntervalSeconds = std::max(15, j["sync_interval_seconds"].get<int>());
                }
                if (j.contains("max_articles_per_sync") && j["max_articles_per_sync"].is_number_integer()) {
                    config_.maxArticlesPerSync = std::clamp(j["max_articles_per_sync"].get<int>(), 1, 100);
                }
                if (j.contains("wifi_only") && j["wifi_only"].is_boolean()) {
                    config_.wifiOnly = j["wifi_only"].get<bool>();
                }
                if (j.contains("initial_cursor") && j["initial_cursor"].is_string()) {
                    config_.initialCursor = j["initial_cursor"].get<std::string>();
                    if (committedCursor_.empty()) {
                        committedCursor_ = config_.initialCursor;
                    }
                }
                if (j.contains("initial_last_sync_ms") && j["initial_last_sync_ms"].is_number_integer()) {
                    config_.initialLastSyncMs = j["initial_last_sync_ms"].get<int64_t>();
                    if (lastSyncMs_ == 0) {
                        lastSyncMs_ = config_.initialLastSyncMs;
                    }
                }
            }
        } catch (const std::exception& e) {
            lastError_ = std::string("init_config_parse_error: ") + e.what();
        }
    }
    // Clear ETag when language/country/category changes so new feed loads cleanly.
    etag_.clear();
    lastModified_.clear();
    appendLog("Updater initialized lang=" + config_.language + " cc=" + config_.countryCode +
              " interval=" + std::to_string(config_.syncIntervalSeconds) + "s");
}

void Updater::start() {
    if (running_.exchange(true)) return;
    if (worker_.joinable()) {
        worker_.join();
    }
    appendLog("Updater background loop started");
    worker_ = std::thread(&Updater::workerLoop, this);
}

void Updater::stop() {
    if (!running_.exchange(false)) return;
    cv_.notify_all();
    if (worker_.joinable()) {
        worker_.join();
    }
    appendLog("Updater background loop stopped");
}

void Updater::setSyncInterval(int seconds) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        config_.syncIntervalSeconds = std::max(15, seconds);
        appendLog("Sync interval updated to " + std::to_string(config_.syncIntervalSeconds) + "s");
    }
    cv_.notify_all();
}

void Updater::setNetworkState(bool isOnline, bool isWifi) {
    bool becameOnline = false;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        becameOnline = (!online_ && isOnline);
        online_ = isOnline;
        onWifi_ = isWifi;
    }
    if (becameOnline) {
        appendLog("Device returned online (wifi=" + std::string(isWifi ? "1" : "0") + "), waking updater");
        cv_.notify_all();
    }
}

void Updater::setWifiOnly(bool wifiOnly) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        config_.wifiOnly = wifiOnly;
    }
    cv_.notify_all();
}

bool Updater::isRunning() const {
    return running_.load();
}

int Updater::getPendingNewsCount() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return static_cast<int>(pendingArticlesJson_.size());
}

void Updater::onNewsUpdated(UpdateCallback callback) {
    std::lock_guard<std::mutex> lock(mutex_);
    updateCallback_ = std::move(callback);
}

void Updater::setHttpGetHookForTesting(HttpGetHook hook) {
    std::lock_guard<std::mutex> lock(mutex_);
    httpGetHook_ = std::move(hook);
}

int Updater::computeBackoffSeconds() const {
    int base = std::max(15, config_.syncIntervalSeconds);
    if (consecutiveFailures_ <= 0) return base;
    int exp = std::min(consecutiveFailures_, 5);
    int delay = base * (1 << exp);
    return std::min(delay, 3600);
}

void Updater::appendLog(const std::string& msg) {
    logs_.push_back("[" + std::to_string(nowEpochMs()) + "] " + msg);
    if (logs_.size() > 60) {
        logs_.erase(logs_.begin(), logs_.begin() + (logs_.size() - 60));
    }
}

void Updater::workerLoop() {
    while (running_.load()) {
        synchronize();

        int waitSec = 120;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            waitSec = computeBackoffSeconds();
        }
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait_for(lock, std::chrono::seconds(waitSec), [this]() {
            return !running_.load();
        });
    }
}

bool Updater::performHttpGet(
    const std::string& url,
    int& outStatusCode,
    std::string& outBody,
    std::string& outEtag,
    std::string& outLastModified
) const {
    HttpGetHook hook;
    std::string auth;
    std::string etag;
    std::string lastMod;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        hook = httpGetHook_;
        auth = config_.authToken;
        etag = etag_;
        lastMod = lastModified_;
    }

    if (hook) {
        return hook(url, auth, etag, lastMod, outStatusCode, outBody, outEtag, outLastModified);
    }

#ifdef _WIN32
    // Parse https://host/path
    size_t schemePos = url.find("://");
    if (schemePos == std::string::npos) return false;
    bool isHttps = (url.substr(0, schemePos) == "https");
    size_t hostStart = schemePos + 3;
    size_t pathStart = url.find('/', hostStart);
    std::string host = (pathStart == std::string::npos)
        ? url.substr(hostStart)
        : url.substr(hostStart, pathStart - hostStart);
    std::string path = (pathStart == std::string::npos)
        ? "/"
        : url.substr(pathStart);

    std::wstring wHost(host.begin(), host.end());
    std::wstring wPath(path.begin(), path.end());

    HINTERNET hSession = WinHttpOpen(
        L"YallaNewsUpdater/1.0",
        WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
        WINHTTP_NO_PROXY_NAME,
        WINHTTP_NO_PROXY_BYPASS,
        0);
    if (!hSession) return false;

    DWORD timeout = 12000;
    WinHttpSetTimeouts(hSession, timeout, timeout, timeout, timeout);

    HINTERNET hConnect = WinHttpConnect(
        hSession,
        wHost.c_str(),
        isHttps ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT,
        0);
    if (!hConnect) {
        WinHttpCloseHandle(hSession);
        return false;
    }

    HINTERNET hRequest = WinHttpOpenRequest(
        hConnect,
        L"GET",
        wPath.c_str(),
        nullptr,
        WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES,
        isHttps ? WINHTTP_FLAG_SECURE : 0);
    if (!hRequest) {
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return false;
    }

    // Enable automatic HTTP compression (gzip/deflate) on Windows WinHTTP.
    DWORD decompression = WINHTTP_DECOMPRESSION_FLAG_GZIP | WINHTTP_DECOMPRESSION_FLAG_DEFLATE;
    WinHttpSetOption(hRequest, WINHTTP_OPTION_DECOMPRESSION, &decompression, sizeof(decompression));

    std::wstring headers = L"Accept: application/json\r\n";
    if (!auth.empty()) {
        headers += L"Authorization: Bearer " + std::wstring(auth.begin(), auth.end()) + L"\r\n";
    }
    if (!etag.empty()) {
        headers += L"If-None-Match: " + std::wstring(etag.begin(), etag.end()) + L"\r\n";
    }
    if (!lastMod.empty()) {
        headers += L"If-Modified-Since: " + std::wstring(lastMod.begin(), lastMod.end()) + L"\r\n";
    }

    BOOL ok = WinHttpSendRequest(
        hRequest,
        headers.c_str(),
        static_cast<DWORD>(headers.size()),
        WINHTTP_NO_REQUEST_DATA,
        0,
        0,
        0);
    if (ok) ok = WinHttpReceiveResponse(hRequest, nullptr);

    if (!ok) {
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return false;
    }

    DWORD statusCode = 0;
    DWORD statusSize = sizeof(statusCode);
    WinHttpQueryHeaders(
        hRequest,
        WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
        WINHTTP_HEADER_NAME_BY_INDEX,
        &statusCode,
        &statusSize,
        WINHTTP_NO_HEADER_INDEX);
    outStatusCode = static_cast<int>(statusCode);

    auto readHeader = [&](DWORD flag) -> std::string {
        DWORD sz = 0;
        WinHttpQueryHeaders(hRequest, flag, WINHTTP_HEADER_NAME_BY_INDEX, nullptr, &sz, WINHTTP_NO_HEADER_INDEX);
        if (sz == 0) return {};
        std::wstring buf(sz / sizeof(wchar_t), L'\0');
        if (WinHttpQueryHeaders(hRequest, flag, WINHTTP_HEADER_NAME_BY_INDEX, buf.data(), &sz, WINHTTP_NO_HEADER_INDEX)) {
            while (!buf.empty() && buf.back() == L'\0') buf.pop_back();
            return std::string(buf.begin(), buf.end());
        }
        return {};
    };
    outEtag = readHeader(WINHTTP_QUERY_ETAG);
    outLastModified = readHeader(WINHTTP_QUERY_LAST_MODIFIED);

    outBody.clear();
    if (outStatusCode != 304) {
        DWORD dwSize = 0;
        do {
            dwSize = 0;
            if (!WinHttpQueryDataAvailable(hRequest, &dwSize) || dwSize == 0) break;
            std::string chunk(dwSize, '\0');
            DWORD dwDownloaded = 0;
            if (WinHttpReadData(hRequest, chunk.data(), dwSize, &dwDownloaded) && dwDownloaded > 0) {
                chunk.resize(dwDownloaded);
                outBody += chunk;
            }
        } while (dwSize > 0);
    }

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);
    return true;
#else
    // On Android/iOS/Linux/macOS, use the pluggable HttpFetcher callback set by platform/Dart.
    outBody = HttpFetcher::instance().fetch(url);
    if (outBody.empty()) {
        outStatusCode = 0;
        return false;
    }
    outStatusCode = 200;
    return true;
#endif
}

bool Updater::synchronize() {
    if (syncing_.exchange(true)) {
        return false;
    }

    struct SyncGuard {
        std::atomic<bool>& flag;
        ~SyncGuard() { flag.store(false); }
    } guard{syncing_};

    UpdaterConfig cfg;
    std::string cursor;
    int64_t lastSync = 0;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!online_) {
            lastError_ = "offline";
            appendLog("Sync skipped: offline");
            return false;
        }
        if (config_.wifiOnly && !onWifi_) {
            lastError_ = "waiting_for_wifi";
            appendLog("Sync skipped: wifi_only active");
            return false;
        }
        lastAttemptMs_ = nowEpochMs();
        cfg = config_;
        cursor = !stagedCursor_.empty() ? stagedCursor_ : committedCursor_;
        lastSync = lastSyncMs_;
    }

    std::ostringstream urlSs;
    urlSs << cfg.baseUrl << "/news/updates.php?limit=" << cfg.maxArticlesPerSync
          << "&include_deletions=1";
    if (!cfg.language.empty()) urlSs << "&language=" << urlEncodeParam(cfg.language);
    if (!cfg.countryCode.empty()) urlSs << "&country_code=" << urlEncodeParam(cfg.countryCode);
    if (!cfg.category.empty() && cfg.category != "all") urlSs << "&category=" << urlEncodeParam(cfg.category);
    if (!cursor.empty()) {
        urlSs << "&cursor=" << urlEncodeParam(cursor);
    } else if (lastSync > 0) {
        urlSs << "&since=" << lastSync;
    }

    int statusCode = 0;
    std::string body;
    std::string newEtag;
    std::string newLastMod;

    if (!performHttpGet(urlSs.str(), statusCode, body, newEtag, newLastMod)) {
        std::lock_guard<std::mutex> lock(mutex_);
        consecutiveFailures_++;
        lastError_ = "network_error";
        appendLog("Sync failed: network_error (failures=" + std::to_string(consecutiveFailures_) + ")");
        return false;
    }

    if (statusCode == 304) {
        std::lock_guard<std::mutex> lock(mutex_);
        consecutiveFailures_ = 0;
        lastError_.clear();
        if (!newEtag.empty()) etag_ = newEtag;
        if (!newLastMod.empty()) lastModified_ = newLastMod;
        appendLog("Sync 304 Not Modified");
        return true;
    }

    if (statusCode < 200 || statusCode >= 300 || body.empty()) {
        std::lock_guard<std::mutex> lock(mutex_);
        consecutiveFailures_++;
        lastError_ = "http_" + std::to_string(statusCode);
        appendLog("Sync failed: HTTP " + std::to_string(statusCode));
        return false;
    }

    try {
        auto j = nlohmann::json::parse(body);
        if (!j.is_object() || j.value("success", false) != true) {
            std::lock_guard<std::mutex> lock(mutex_);
            consecutiveFailures_++;
            lastError_ = "invalid_api_payload";
            appendLog("Sync failed: invalid API payload");
            return false;
        }

        int addedCount = 0;
        UpdateCallback cb;
        int totalPending = 0;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            if (j.contains("articles") && j["articles"].is_array()) {
                for (const auto& art : j["articles"]) {
                    if (!art.is_object()) continue;
                    std::string key = art.value("source_url_article", "");
                    if (key.empty()) key = art.value("url", "");
                    if (key.empty() && art.contains("id")) {
                        key = art["id"].is_string() ? art["id"].get<std::string>() : std::to_string(art["id"].get<int64_t>());
                    }
                    if (!key.empty() && !seenArticleKeys_.insert(key).second) {
                        continue;
                    }
                    pendingArticlesJson_.push_back(art.dump());
                    addedCount++;
                }
            }
            if (j.contains("deletions") && j["deletions"].is_array()) {
                for (const auto& del : j["deletions"]) {
                    if (del.is_object()) {
                        pendingDeletionsJson_.push_back(del.dump());
                    }
                }
            }
            if (j.contains("next_cursor") && j["next_cursor"].is_string()) {
                std::string nc = j["next_cursor"].get<std::string>();
                if (!nc.empty()) stagedCursor_ = nc;
            }
            stagedSyncMs_ = j.value("server_time_ms", nowEpochMs());
            if (!newEtag.empty()) etag_ = newEtag;
            if (!newLastMod.empty()) lastModified_ = newLastMod;
            consecutiveFailures_ = 0;
            lastError_.clear();
            totalPending = static_cast<int>(pendingArticlesJson_.size());
            cb = updateCallback_;
            appendLog("Sync OK: +" + std::to_string(addedCount) + " articles (pending=" + std::to_string(totalPending) + ")");
        }

        if (cb && totalPending > 0) {
            cb(totalPending);
        }
        return true;
    } catch (const std::exception& e) {
        std::lock_guard<std::mutex> lock(mutex_);
        consecutiveFailures_++;
        lastError_ = std::string("json_parse_error: ") + e.what();
        appendLog("Sync failed: JSON parse error");
        return false;
    }
}

std::string Updater::consumePendingJson() {
    std::lock_guard<std::mutex> lock(mutex_);
    nlohmann::json out;
    nlohmann::json arts = nlohmann::json::array();
    for (const auto& s : pendingArticlesJson_) {
        try { arts.push_back(nlohmann::json::parse(s)); } catch (...) {}
    }
    nlohmann::json dels = nlohmann::json::array();
    for (const auto& s : pendingDeletionsJson_) {
        try { dels.push_back(nlohmann::json::parse(s)); } catch (...) {}
    }
    out["articles"] = std::move(arts);
    out["deletions"] = std::move(dels);
    out["staged_cursor"] = stagedCursor_;
    out["staged_sync_ms"] = stagedSyncMs_;

    pendingArticlesJson_.clear();
    pendingDeletionsJson_.clear();
    return out.dump();
}

void Updater::commitCursor(const std::string& cursor, int64_t syncMs) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!cursor.empty()) {
        committedCursor_ = cursor;
        if (stagedCursor_ == cursor) stagedCursor_.clear();
    }
    if (syncMs > 0) {
        lastSyncMs_ = syncMs;
    }
    if (seenArticleKeys_.size() > 5000) {
        seenArticleKeys_.clear();
    }
    appendLog("Cursor committed: " + committedCursor_);
}

std::string Updater::getStatusJson() const {
    std::lock_guard<std::mutex> lock(mutex_);
    nlohmann::json j;
    j["running"] = running_.load();
    j["syncing"] = syncing_.load();
    j["online"] = online_;
    j["on_wifi"] = onWifi_;
    j["wifi_only"] = config_.wifiOnly;
    j["sync_interval_seconds"] = config_.syncIntervalSeconds;
    j["pending_count"] = static_cast<int>(pendingArticlesJson_.size());
    j["consecutive_failures"] = consecutiveFailures_;
    j["last_sync_ms"] = lastSyncMs_;
    j["last_attempt_ms"] = lastAttemptMs_;
    j["last_cursor"] = committedCursor_;
    j["etag"] = etag_;
    j["last_error"] = lastError_;
    j["recent_logs"] = logs_;
    return j.dump();
}

} // namespace newsbrain
