#ifndef NEWSBRAIN_UPDATER_HPP
#define NEWSBRAIN_UPDATER_HPP

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_set>
#include <vector>

namespace newsbrain {

struct UpdaterConfig {
    std::string baseUrl = "https://api.inoov.com/yallanews";
    std::string language = "ar";
    std::string countryCode = "MA";
    std::string category;
    std::string authToken;
    int syncIntervalSeconds = 120;
    int maxArticlesPerSync = 50;
    bool wifiOnly = false;
    std::string initialCursor;
    int64_t initialLastSyncMs = 0;
};

struct UpdaterStatus {
    bool running = false;
    bool syncing = false;
    bool online = true;
    bool onWifi = true;
    bool wifiOnly = false;
    int syncIntervalSeconds = 120;
    int pendingCount = 0;
    int consecutiveFailures = 0;
    int64_t lastSyncMs = 0;
    int64_t lastAttemptMs = 0;
    std::string lastCursor;
    std::string etag;
    std::string lastError;
    std::vector<std::string> recentLogs;
};

// Independent C++ background news synchronization engine.
// Runs on its own worker thread (when started), handles incremental cursor
// sync, exponential backoff, deduplication, deletions, and network awareness.
class Updater {
public:
    using UpdateCallback = std::function<void(int pendingCount)>;
    using HttpGetHook = std::function<bool(
        const std::string& url,
        const std::string& authToken,
        const std::string& etag,
        const std::string& lastModified,
        int& outStatusCode,
        std::string& outBody,
        std::string& outEtag,
        std::string& outLastModified
    )>;

    static Updater& instance();

    void initialize(const std::string& configJson = "{}");
    void start();
    void stop();

    // Runs one incremental synchronization pass immediately (thread-safe,
    // single-flight guarded). Returns true if the sync succeeded (or 304).
    bool synchronize();

    void setSyncInterval(int seconds);
    void setNetworkState(bool isOnline, bool isWifi);
    void setWifiOnly(bool wifiOnly);

    bool isRunning() const;
    int getPendingNewsCount() const;

    void onNewsUpdated(UpdateCallback callback);
    void setHttpGetHookForTesting(HttpGetHook hook);

    // Returns staged pending updates JSON:
    // {"articles":[...], "deletions":[...], "staged_cursor":"...", "staged_sync_ms":...}
    // Does NOT advance the committed cursor until commitCursor() is called.
    std::string consumePendingJson();
    void commitCursor(const std::string& cursor, int64_t syncMs);

    std::string getStatusJson() const;

private:
    Updater() = default;
    ~Updater();

    Updater(const Updater&) = delete;
    Updater& operator=(const Updater&) = delete;

    void workerLoop();
    void appendLog(const std::string& msg);
    int computeBackoffSeconds() const;
    bool performHttpGet(
        const std::string& url,
        int& outStatusCode,
        std::string& outBody,
        std::string& outEtag,
        std::string& outLastModified
    ) const;

    mutable std::mutex mutex_;
    std::condition_variable cv_;
    std::thread worker_;

    UpdaterConfig config_;
    std::atomic<bool> running_{false};
    std::atomic<bool> syncing_{false};
    bool online_ = true;
    bool onWifi_ = true;

    int consecutiveFailures_ = 0;
    int64_t lastSyncMs_ = 0;
    int64_t lastAttemptMs_ = 0;
    std::string committedCursor_;
    std::string stagedCursor_;
    int64_t stagedSyncMs_ = 0;
    std::string etag_;
    std::string lastModified_;
    std::string lastError_;

    std::vector<std::string> pendingArticlesJson_;
    std::vector<std::string> pendingDeletionsJson_;
    std::unordered_set<std::string> seenArticleKeys_;
    std::vector<std::string> logs_;

    UpdateCallback updateCallback_;
    HttpGetHook httpGetHook_;
};

} // namespace newsbrain

#endif // NEWSBRAIN_UPDATER_HPP
