#include "gemma_backend.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

#ifdef NEWSBRAIN_ENABLE_LLAMA
#include <llama.h>
#endif

namespace {

#ifdef NEWSBRAIN_ENABLE_LLAMA
// ---- Singleton model/context state ----
struct GemmaState {
    llama_model* model = nullptr;
    llama_context* ctx = nullptr;
    std::string model_path;
    int32_t ctx_size = 4096;
    std::mutex mu;
    std::string last_error;
    bool loaded = false;
};

GemmaState& g_state() {
    static GemmaState s;
    return s;
}

void set_error(const std::string& msg) {
    g_state().last_error = msg;
}

static void quiet_llama_log_callback(ggml_log_level level, const char* text, void* /*user_data*/) {
    if (level >= GGML_LOG_LEVEL_ERROR && text) {
        std::fprintf(stderr, "%s", text);
    }
}

static const llama_vocab* vocab_of(llama_context* ctx) {
    return llama_model_get_vocab(llama_get_model(ctx));
}

// ---- Token helpers ----
std::vector<llama_token> tokenize(llama_context* ctx, const std::string& text, bool add_bos) {
    std::vector<llama_token> tmp(text.size() + (add_bos ? 1 : 0));
    int n = llama_tokenize(vocab_of(ctx), text.c_str(), (int)text.size(), tmp.data(), (int)tmp.size(), add_bos, false);
    if (n < 0) {
        tmp.resize((size_t)(-n));
        n = llama_tokenize(vocab_of(ctx), text.c_str(), (int)text.size(), tmp.data(), (int)tmp.size(), add_bos, false);
        if (n < 0) return {};
    }
    return std::vector<llama_token>(tmp.begin(), tmp.begin() + n);
}

std::string token_to_text(llama_context* ctx, llama_token t) {
    char buf[64];
    int n = llama_token_to_piece(vocab_of(ctx), t, buf, sizeof(buf), 0, false);
    if (n > 0) return std::string(buf, (size_t)n);
    if (n < 0) {
        std::vector<char> big((size_t)(-n) + 1);
        n = llama_token_to_piece(vocab_of(ctx), t, big.data(), (int)big.size(), 0, false);
        if (n > 0) return std::string(big.data(), (size_t)n);
    }
    return "";
}

static std::string safe_utf8_prefix(const std::string& s, size_t maxBytes) {
    if (s.size() <= maxBytes) return s;
    size_t end = maxBytes;
    while (end > 0 && (static_cast<unsigned char>(s[end]) & 0xC0) == 0x80) {
        --end;
    }
    return s.substr(0, end);
}

// ---- Prompt builders ----
std::string classify_prompt(const std::string& title, const std::string& content, const std::string& summary) {
    std::ostringstream oss;
    oss << "You are a news classification AI. Classify the article into exactly one category.\n";
    oss << "Valid categories: POLITICS, ECONOMY, SPORT, TECH, HEALTH, SCIENCE, CULTURE, ENTERTAINMENT, WORLD, GENERAL.\n";
    oss << "Respond ONLY with valid JSON, no markdown, no extra text:\n";
    oss << "{\"category\": \"<CATEGORY>\", \"confidence\": <0.0-1.0>, \"reasoning\": \"<short reason>\"}\n\n";
    oss << "Title: " << safe_utf8_prefix(title, 300) << "\n";
    oss << "Content: " << safe_utf8_prefix(content, 1200) << "\n";
    oss << "Summary: " << safe_utf8_prefix(summary, 400) << "\n";
    oss << "JSON:";
    return oss.str();
}

std::string sentiment_prompt(const std::string& text) {
    std::ostringstream oss;
    oss << "You are a sentiment analysis AI. Analyze the sentiment of the following text.\n";
    oss << "Respond ONLY with valid JSON, no markdown, no extra text:\n";
    oss << "{\"sentiment\": <float between -1.0 and 1.0>, \"label\": \"positive|negative|neutral\", \"confidence\": <0.0-1.0>}\n\n";
    oss << "Text: " << safe_utf8_prefix(text, 1500) << "\n";
    oss << "JSON:";
    return oss.str();
}

std::string summarize_prompt(const std::string& text, int32_t max_length) {
    std::ostringstream oss;
    oss << "You are a news summarization AI. Summarize the following article.\n";
    oss << "Keep the summary under " << max_length << " characters.\n";
    oss << "Respond ONLY with valid JSON, no markdown, no extra text:\n";
    oss << "{\"summary\": \"<summary text>\", \"key_points\": [\"<point 1>\", \"<point 2>\"]}\n\n";
    oss << "Article: " << safe_utf8_prefix(text, 2000) << "\n";
    oss << "JSON:";
    return oss.str();
}

std::string is_real_news_prompt(const std::string& title, const std::string& content, const std::string& summary, const std::string& url) {
    std::ostringstream oss;
    oss << "You are a press-editor AI. Determine if this is a real news article (not a section page, nav link, boilerplate, ad, or digest).\n";
    oss << "Respond ONLY with valid JSON, no markdown, no extra text:\n";
    oss << "{\"is_real_news\": true|false, \"confidence\": <0.0-1.0>, \"reason\": \"<short reason>\"}\n\n";
    oss << "Title: " << safe_utf8_prefix(title, 300) << "\n";
    oss << "URL: " << safe_utf8_prefix(url, 300) << "\n";
    oss << "Content: " << safe_utf8_prefix(content, 1000) << "\n";
    oss << "Summary: " << safe_utf8_prefix(summary, 400) << "\n";
    oss << "JSON:";
    return oss.str();
}

// ---- Generation helper ----
std::string generate(llama_context* ctx, const std::string& prompt, int32_t max_tokens, float temperature) {
    if (!ctx) return "";
    auto tokens = tokenize(ctx, prompt, true);
    if (tokens.empty()) return "";

    const uint32_t n_ctx = llama_n_ctx(ctx);
    const int32_t n_batch = std::max<int32_t>(1, (int32_t)llama_n_batch(ctx));
    if (n_ctx > 32 && tokens.size() > (size_t)(n_ctx - 32)) {
        tokens.resize((size_t)(n_ctx - 32));
    }

    // Reset KV memory before a fresh generation call so prompts don't accumulate.
    llama_memory_clear(llama_get_memory(ctx), true);

    // Prime the context in chunks <= n_batch so llama_decode never asserts on
    // oversized prompts.
    for (size_t offset = 0; offset < tokens.size(); offset += (size_t)n_batch) {
        int32_t chunk = (int32_t)std::min<size_t>((size_t)n_batch, tokens.size() - offset);
        llama_batch batch = llama_batch_get_one(tokens.data() + offset, chunk);
        if (llama_decode(ctx, batch) != 0) {
            return "";
        }
    }

    std::string generated;
    const llama_vocab* vocab = vocab_of(ctx);
    llama_token tok_eos = llama_token_eos(vocab);
    llama_token tok_nl = llama_token_nl(vocab);
    int n_vocab = (int)llama_vocab_n_tokens(vocab);

    for (int32_t i = 0; i < max_tokens; ++i) {
        auto logits = llama_get_logits_ith(ctx, -1);
        if (!logits) break;

        float best_logit = -1e9f;
        llama_token best_token = 0;
        for (int v = 0; v < n_vocab; ++v) {
            float l = logits[v] / (temperature > 0.0f ? temperature : 1.0f);
            if (l > best_logit) {
                best_logit = l;
                best_token = (llama_token)v;
            }
        }

        if (best_token == tok_eos) break;

        generated += token_to_text(ctx, best_token);

        // Feed the sampled token back.
        {
            llama_batch batch = llama_batch_get_one(&best_token, 1);
            if (llama_decode(ctx, batch) != 0) break;
        }

        if (best_token == tok_nl) {
            if (generated.find("\n}") != std::string::npos) break;
        }
    }

    return generated;
}
#else // !NEWSBRAIN_ENABLE_LLAMA
// ---- Stub implementations when llama.cpp is disabled ----
struct GemmaState {
    std::mutex mu;
    std::string last_error;
    bool loaded = false;
};

GemmaState& g_state() {
    static GemmaState s;
    return s;
}

void set_error(const std::string& msg) {
    g_state().last_error = msg;
}
#endif // NEWSBRAIN_ENABLE_LLAMA

} // namespace

// ============================================================================
// C API implementations
// ============================================================================

extern "C" {

int gemma_backend_load(
    const char* model_path,
    int32_t ctx_size,
    int32_t n_gpu_layers,
    int32_t n_threads
) {
#ifndef NEWSBRAIN_ENABLE_LLAMA
    set_error("llama.cpp support disabled; rebuild with NEWSBRAIN_ENABLE_LLAMA=ON");
    return -1;
#else
    std::lock_guard<std::mutex> lock(g_state().mu);

    if (g_state().ctx) { llama_free(g_state().ctx); g_state().ctx = nullptr; }
    if (g_state().model) { llama_model_free(g_state().model); g_state().model = nullptr; }
    g_state().loaded = false;
    g_state().last_error.clear();

    if (!model_path || model_path[0] == '\0') {
        set_error("model_path is empty");
        return -1;
    }

    llama_log_set(quiet_llama_log_callback, nullptr);
    llama_backend_init();

    llama_model_params model_params = llama_model_default_params();
    model_params.n_gpu_layers = n_gpu_layers;

    g_state().model = llama_model_load_from_file(model_path, model_params);
    if (!g_state().model) {
        set_error(std::string("failed to load model: ") + model_path);
        return -2;
    }

    llama_context_params ctx_params = llama_context_default_params();
    ctx_params.n_ctx = ctx_size > 0 ? (uint32_t)ctx_size : 4096u;
    ctx_params.n_threads = n_threads > 0 ? n_threads : 4;
    ctx_params.n_threads_batch = n_threads > 0 ? n_threads : 4;

    g_state().ctx = llama_init_from_model(g_state().model, ctx_params);
    if (!g_state().ctx) {
        llama_model_free(g_state().model);
        g_state().model = nullptr;
        set_error("failed to initialize context");
        return -3;
    }

    g_state().ctx_size = (int32_t)ctx_params.n_ctx;
    g_state().model_path = model_path;
    g_state().loaded = true;
    return 0;
#endif
}

void gemma_backend_unload() {
#ifndef NEWSBRAIN_ENABLE_LLAMA
    set_error("llama.cpp support disabled");
    return;
#else
    std::lock_guard<std::mutex> lock(g_state().mu);
    if (g_state().ctx) { llama_free(g_state().ctx); g_state().ctx = nullptr; }
    if (g_state().model) { llama_model_free(g_state().model); g_state().model = nullptr; }
    g_state().loaded = false;
    g_state().last_error.clear();
#endif
}

int gemma_backend_is_loaded() {
#ifndef NEWSBRAIN_ENABLE_LLAMA
    return 0;
#else
    std::lock_guard<std::mutex> lock(g_state().mu);
    return g_state().loaded ? 1 : 0;
#endif
}

const char* gemma_backend_classify(
    const char* title,
    const char* content,
    const char* summary
) {
#ifndef NEWSBRAIN_ENABLE_LLAMA
    set_error("llama.cpp support disabled");
    return nullptr;
#else
    std::lock_guard<std::mutex> lock(g_state().mu);
    if (!g_state().loaded || !g_state().ctx) {
        set_error("model not loaded");
        return nullptr;
    }
    if (!title) title = "";
    if (!content) content = "";
    if (!summary) summary = "";

    std::string prompt = classify_prompt(title, content, summary);
    std::string out = generate(g_state().ctx, prompt, 200, 0.3f);

    std::string result;
    size_t brace = out.find('{');
    if (brace != std::string::npos) {
        size_t end = out.find('}', brace);
        if (end != std::string::npos) {
            result = out.substr(brace, end - brace + 1);
        } else {
            result = out;
        }
    } else {
        result = "{\"category\":\"GENERAL\",\"confidence\":0.5,\"reasoning\":\"model output not parseable\"}";
    }

    char* cstr = new (std::nothrow) char[result.size() + 1];
    if (!cstr) return nullptr;
    std::memcpy(cstr, result.c_str(), result.size() + 1);
    return cstr;
#endif
}

double gemma_backend_sentiment(const char* text) {
#ifndef NEWSBRAIN_ENABLE_LLAMA
    set_error("llama.cpp support disabled");
    return 0.0;
#else
    std::lock_guard<std::mutex> lock(g_state().mu);
    if (!g_state().loaded || !g_state().ctx) {
        set_error("model not loaded");
        return 0.0;
    }
    if (!text) text = "";

    std::string prompt = sentiment_prompt(text);
    std::string out = generate(g_state().ctx, prompt, 150, 0.3f);

    double sentiment = 0.0;
    size_t key = out.find("\"sentiment\"");
    if (key != std::string::npos) {
        size_t colon = out.find(':', key);
        if (colon != std::string::npos) {
            size_t start = colon + 1;
            while (start < out.size() && (out[start] == ' ' || out[start] == '\t' || out[start] == '\n')) ++start;
            size_t end = start;
            while (end < out.size() && (out[end] == '-' || out[end] == '+' || (out[end] >= '0' && out[end] <= '9') || out[end] == '.')) ++end;
            std::string num_str = out.substr(start, end - start);
            try { sentiment = std::stod(num_str); } catch (...) {}
            if (sentiment > 1.0) sentiment = 1.0;
            if (sentiment < -1.0) sentiment = -1.0;
        }
    }
    return sentiment;
#endif
}

const char* gemma_backend_summarize(
    const char* text,
    int32_t max_length
) {
#ifndef NEWSBRAIN_ENABLE_LLAMA
    set_error("llama.cpp support disabled");
    return nullptr;
#else
    std::lock_guard<std::mutex> lock(g_state().mu);
    if (!g_state().loaded || !g_state().ctx) {
        set_error("model not loaded");
        return nullptr;
    }
    if (!text) text = "";
    if (max_length <= 0) max_length = 400;

    std::string prompt = summarize_prompt(text, max_length);
    std::string out = generate(g_state().ctx, prompt, 300, 0.5f);

    std::string result;
    size_t brace = out.find('{');
    if (brace != std::string::npos) {
        size_t end = out.find('}', brace);
        if (end != std::string::npos) result = out.substr(brace, end - brace + 1);
        else result = out;
    } else {
        result = "{\"summary\":\"" + out + "\",\"key_points\":[]}";
    }

    char* cstr = new (std::nothrow) char[result.size() + 1];
    if (!cstr) return nullptr;
    std::memcpy(cstr, result.c_str(), result.size() + 1);
    return cstr;
#endif
}

int gemma_backend_is_real_news(
    const char* title,
    const char* content,
    const char* summary,
    const char* url
) {
#ifndef NEWSBRAIN_ENABLE_LLAMA
    set_error("llama.cpp support disabled");
    return 0;
#else
    std::lock_guard<std::mutex> lock(g_state().mu);
    if (!g_state().loaded || !g_state().ctx) {
        set_error("model not loaded");
        return 0;
    }
    if (!title) title = "";
    if (!content) content = "";
    if (!summary) summary = "";
    if (!url) url = "";

    std::string prompt = is_real_news_prompt(title, content, summary, url);
    std::string out = generate(g_state().ctx, prompt, 150, 0.3f);

    return (out.find("\"is_real_news\": true") != std::string::npos) ? 1 : 0;
#endif
}

const char* gemma_backend_embed(const char* text) {
#ifndef NEWSBRAIN_ENABLE_LLAMA
    set_error("llama.cpp support disabled");
    return nullptr;
#else
    std::lock_guard<std::mutex> lock(g_state().mu);
    if (!g_state().loaded || !g_state().ctx) {
        set_error("model not loaded");
        return nullptr;
    }
    if (!text) text = "";

    auto tokens = tokenize(g_state().ctx, text, true);
    if (tokens.empty()) {
        set_error("failed to tokenize text");
        return nullptr;
    }

    // Encode tokens; last-token embedding carries full-sequence context
    llama_batch batch = llama_batch_get_one(tokens.data(), (int32_t)tokens.size());
    for (int32_t i = 0; i < (int32_t)tokens.size(); ++i) {
        batch.logits[i] = (i == tokens.size() - 1) ? 1 : 0;
    }
    if (llama_decode(g_state().ctx, batch) != 0) {
        llama_batch_free(batch);
        set_error("failed to decode tokens");
        return nullptr;
    }
    llama_batch_free(batch);

    const float* emb = llama_get_embeddings(g_state().ctx);
    int n_emb = (int)llama_n_embd(llama_get_model(g_state().ctx));

    std::ostringstream oss;
    oss << "{\"embedding\":[";
    for (int i = 0; i < n_emb; ++i) {
        if (i > 0) oss << ",";
        oss << emb[i];
    }
    oss << "],\"dim\":" << n_emb << "}";

    std::string result = oss.str();
    char* cstr = new (std::nothrow) char[result.size() + 1];
    if (!cstr) return nullptr;
    std::memcpy(cstr, result.c_str(), result.size() + 1);
    return cstr;
#endif
}

void gemma_backend_free_string(const char* str) {
    delete[] static_cast<const char*>(str);
}

const char* gemma_backend_version() {
#ifdef NEWSBRAIN_ENABLE_LLAMA
    return "Gemma Backend v1.0.0 (llama.cpp)";
#else
    return "Gemma Backend v1.0.0 (stub, llama.cpp disabled)";
#endif
}

const char* gemma_backend_last_error() {
    std::lock_guard<std::mutex> lock(g_state().mu);
    if (g_state().last_error.empty()) return "";
    static thread_local std::string err;
    err = g_state().last_error;
    return err.c_str();
}

} // extern "C"
