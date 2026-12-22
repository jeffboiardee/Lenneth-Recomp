// vp-settings.json reader / writer (see vp_settings.h). A small JSON parser that keeps key order, so a file written
// back reads like the one the user wrote (apart from spacing).
#include "vp_settings.h"

#include <sys/stat.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <utility>

#if defined(__APPLE__)
#include <mach-o/dyld.h>
#elif defined(__linux__)
#include <unistd.h>
#endif

namespace {

struct Json {
    enum Type { Null, Bool, Number, String, Array, Object } type = Null;
    bool b = false;
    double n = 0;
    std::string s;
    std::vector<Json> items;                         // Array
    std::vector<std::pair<std::string, Json>> keys;  // Object, in file order

    Json *find(const std::string &k) {
        for (auto &kv : keys) {
            if (kv.first == k) return &kv.second;
        }
        return nullptr;
    }
};

class Parser {
public:
    explicit Parser(const std::string &t) : t_(t) {}
    bool parse(Json *out) {
        ws();
        if (!value(out)) return false;
        ws();
        return i_ == t_.size();
    }
    std::size_t pos() const { return i_; }

private:
    const std::string &t_;
    std::size_t i_ = 0;

    void ws() {
        while (i_ < t_.size()) {
            const char c = t_[i_];
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
                ++i_;
            } else if (c == '/' && i_ + 1 < t_.size() && t_[i_ + 1] == '/') {  // tolerated: // comment lines
                while (i_ < t_.size() && t_[i_] != '\n') ++i_;
            } else {
                break;
            }
        }
    }
    bool lit(const char *w) {
        const std::size_t n = std::strlen(w);
        if (t_.compare(i_, n, w) != 0) return false;
        i_ += n;
        return true;
    }
    bool str(std::string *out) {
        if (i_ >= t_.size() || t_[i_] != '"') return false;
        ++i_;
        out->clear();
        while (i_ < t_.size() && t_[i_] != '"') {
            char c = t_[i_++];
            if (c == '\\' && i_ < t_.size()) {
                c = t_[i_++];
                switch (c) {
                    case 'n': *out += '\n'; break;
                    case 't': *out += '\t'; break;
                    case 'r': *out += '\r'; break;
                    case 'b': *out += '\b'; break;
                    case 'f': *out += '\f'; break;
                    case 'u': {
                        if (i_ + 4 > t_.size()) return false;
                        const unsigned cp = static_cast<unsigned>(std::strtoul(t_.substr(i_, 4).c_str(), nullptr, 16));
                        i_ += 4;
                        if (cp < 0x80) {
                            *out += static_cast<char>(cp);
                        } else if (cp < 0x800) {
                            *out += static_cast<char>(0xc0 | (cp >> 6));
                            *out += static_cast<char>(0x80 | (cp & 0x3f));
                        } else {
                            *out += static_cast<char>(0xe0 | (cp >> 12));
                            *out += static_cast<char>(0x80 | ((cp >> 6) & 0x3f));
                            *out += static_cast<char>(0x80 | (cp & 0x3f));
                        }
                        break;
                    }
                    default: *out += c; break;  // \" \\ \/
                }
            } else {
                *out += c;
            }
        }
        if (i_ >= t_.size()) return false;
        ++i_;
        return true;
    }
    bool value(Json *v) {
        if (i_ >= t_.size()) return false;
        const char c = t_[i_];
        if (c == '{') {
            ++i_;
            v->type = Json::Object;
            ws();
            if (i_ < t_.size() && t_[i_] == '}') {
                ++i_;
                return true;
            }
            for (;;) {
                ws();
                std::string k;
                if (!str(&k)) return false;
                ws();
                if (i_ >= t_.size() || t_[i_] != ':') return false;
                ++i_;
                ws();
                Json item;
                if (!value(&item)) return false;
                v->keys.emplace_back(std::move(k), std::move(item));
                ws();
                if (i_ < t_.size() && t_[i_] == ',') {
                    ++i_;
                    ws();
                    if (i_ < t_.size() && t_[i_] == '}') {  // tolerated: trailing comma
                        ++i_;
                        return true;
                    }
                    continue;
                }
                if (i_ < t_.size() && t_[i_] == '}') {
                    ++i_;
                    return true;
                }
                return false;
            }
        }
        if (c == '[') {
            ++i_;
            v->type = Json::Array;
            ws();
            if (i_ < t_.size() && t_[i_] == ']') {
                ++i_;
                return true;
            }
            for (;;) {
                ws();
                Json item;
                if (!value(&item)) return false;
                v->items.push_back(std::move(item));
                ws();
                if (i_ < t_.size() && t_[i_] == ',') {
                    ++i_;
                    ws();
                    if (i_ < t_.size() && t_[i_] == ']') {
                        ++i_;
                        return true;
                    }
                    continue;
                }
                if (i_ < t_.size() && t_[i_] == ']') {
                    ++i_;
                    return true;
                }
                return false;
            }
        }
        if (c == '"') {
            v->type = Json::String;
            return str(&v->s);
        }
        if (lit("true")) {
            v->type = Json::Bool;
            v->b = true;
            return true;
        }
        if (lit("false")) {
            v->type = Json::Bool;
            v->b = false;
            return true;
        }
        if (lit("null")) {
            v->type = Json::Null;
            return true;
        }
        const char *start = t_.c_str() + i_;
        char *end = nullptr;
        const double n = std::strtod(start, &end);
        if (end == start) return false;
        i_ += static_cast<std::size_t>(end - start);
        v->type = Json::Number;
        v->n = n;
        return true;
    }
};

void escape(const std::string &s, std::string *out) {
    *out += '"';
    for (const char c : s) {
        switch (c) {
            case '"': *out += "\\\""; break;
            case '\\': *out += "\\\\"; break;
            case '\n': *out += "\\n"; break;
            case '\t': *out += "\\t"; break;
            case '\r': *out += "\\r"; break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    char buf[8];
                    std::snprintf(buf, sizeof buf, "\\u%04x", c);
                    *out += buf;
                } else {
                    *out += c;
                }
        }
    }
    *out += '"';
}

// Objects one key per line; arrays of plain values on one line.
void write(const Json &v, int indent, std::string *out) {
    switch (v.type) {
        case Json::Null: *out += "null"; return;
        case Json::Bool: *out += v.b ? "true" : "false"; return;
        case Json::Number: {
            char buf[32];
            if (std::floor(v.n) == v.n && std::fabs(v.n) < 1e15) {
                std::snprintf(buf, sizeof buf, "%lld", static_cast<long long>(v.n));
            } else {
                std::snprintf(buf, sizeof buf, "%.6g", v.n);
            }
            *out += buf;
            return;
        }
        case Json::String: escape(v.s, out); return;
        case Json::Array: {
            *out += '[';
            for (std::size_t k = 0; k < v.items.size(); ++k) {
                if (k != 0) *out += ", ";
                write(v.items[k], indent, out);
            }
            *out += ']';
            return;
        }
        case Json::Object: {
            if (v.keys.empty()) {
                *out += "{}";
                return;
            }
            *out += "{\n";
            for (std::size_t k = 0; k < v.keys.size(); ++k) {
                out->append(static_cast<std::size_t>(indent + 2), ' ');
                escape(v.keys[k].first, out);
                *out += ": ";
                write(v.keys[k].second, indent + 2, out);
                *out += k + 1 < v.keys.size() ? ",\n" : "\n";
            }
            out->append(static_cast<std::size_t>(indent), ' ');
            *out += '}';
            return;
        }
    }
}

bool is_file(const std::string &p) {
    struct stat st {};
    return ::stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode);
}

std::string exe_dir() {
#if defined(__APPLE__)
    char buf[4096];
    std::uint32_t n = sizeof buf;
    if (_NSGetExecutablePath(buf, &n) == 0) {
        std::string p(buf);
        return p.substr(0, p.find_last_of('/'));
    }
#elif defined(__linux__)
    char buf[4096];
    const ssize_t n = ::readlink("/proc/self/exe", buf, sizeof buf - 1);
    if (n > 0) {
        std::string p(buf, static_cast<std::size_t>(n));
        return p.substr(0, p.find_last_of('/'));
    }
#endif
    return ".";
}

constexpr const char *kFileName = "vp-settings.json";

std::string find_file() {
    if (const char *e = std::getenv("VALKYRIE_SETTINGS"); e != nullptr && *e != '\0') {
        return std::strcmp(e, "0") == 0 ? std::string() : std::string(e);
    }
    const std::string n(kFileName);
    std::vector<std::string> candidates = {exe_dir() + "/" + n, exe_dir() + "/../Resources/" + n, n};
#if defined(VALKYRIE_ASSET_ROOT)
    candidates.push_back(std::string(VALKYRIE_ASSET_ROOT) + "/../../" + n);
#endif
    for (const std::string &c : candidates) {
        if (is_file(c)) return c;
    }
    return std::string();
}

struct State {
    std::mutex mu;
    std::string path;
    bool present = false;
    Json root;
};

State &state() {
    static State *s = [] {
        auto *st = new State;
        st->root.type = Json::Object;
        st->path = find_file();
        if (st->path.empty()) return st;
        FILE *f = std::fopen(st->path.c_str(), "rb");
        if (f == nullptr) {
            // VALKYRIE_SETTINGS naming a file that does not exist yet: it is created on the first change.
            if (std::getenv("VALKYRIE_SETTINGS") != nullptr) st->present = true;
            std::fprintf(stderr, "settings: %s not found%s\n", st->path.c_str(),
                         st->present ? " (created on the first change)" : "");
            return st;
        }
        std::string text;
        char buf[4096];
        for (std::size_t n; (n = std::fread(buf, 1, sizeof buf, f)) > 0;) text.append(buf, n);
        std::fclose(f);
        std::size_t first = text.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            st->present = true;  // empty file: no overrides yet
            std::fprintf(stderr, "settings: %s is empty (no overrides)\n", st->path.c_str());
            return st;
        }
        if (text.compare(0, 3, "\xef\xbb\xbf") == 0) text.erase(0, 3);  // UTF-8 BOM
        Json root;
        Parser p(text);
        if (!p.parse(&root) || root.type != Json::Object) {
            // Not read, and never written over: the user's file is kept as it is.
            std::fprintf(stderr, "settings: %s is not valid JSON (near byte %zu); ignored\n", st->path.c_str(), p.pos());
            return st;
        }
        st->root = std::move(root);
        st->present = true;
        std::fprintf(stderr, "settings: loaded %s\n", st->path.c_str());
        return st;
    }();
    return *s;
}

std::vector<std::string> split(const char *path) {
    std::vector<std::string> parts;
    std::string cur;
    for (const char *p = path; *p != '\0'; ++p) {
        if (*p == '.') {
            parts.push_back(cur);
            cur.clear();
        } else {
            cur += *p;
        }
    }
    parts.push_back(cur);
    return parts;
}

Json *lookup(State &st, const char *path) {
    Json *v = &st.root;
    for (const std::string &k : split(path)) {
        if (v->type != Json::Object) return nullptr;
        v = v->find(k);
        if (v == nullptr) return nullptr;
    }
    return v;
}

void save(State &st) {
    std::string text;
    write(st.root, 0, &text);
    text += '\n';
    const std::string tmp = st.path + ".tmp";
    FILE *f = std::fopen(tmp.c_str(), "wb");
    if (f == nullptr) {
        std::fprintf(stderr, "settings: cannot write %s\n", tmp.c_str());
        return;
    }
    const bool ok = std::fwrite(text.data(), 1, text.size(), f) == text.size();
    if (std::fclose(f) != 0 || !ok || std::rename(tmp.c_str(), st.path.c_str()) != 0) {
        std::fprintf(stderr, "settings: cannot write %s\n", st.path.c_str());
        std::remove(tmp.c_str());
    }
}

// Sets path to v (creating the objects on the way) and saves when it changed.
void set(const char *path, Json v) {
    State &st = state();
    std::lock_guard<std::mutex> lock(st.mu);
    Json *cur = &st.root;
    const std::vector<std::string> parts = split(path);
    for (std::size_t k = 0; k < parts.size(); ++k) {
        if (cur->type != Json::Object) {
            *cur = Json{};
            cur->type = Json::Object;
        }
        Json *next = cur->find(parts[k]);
        if (next == nullptr) {
            cur->keys.emplace_back(parts[k], Json{});
            next = &cur->keys.back().second;
            if (k + 1 < parts.size()) next->type = Json::Object;
        }
        cur = next;
    }
    const bool same = cur->type == v.type &&
                      (v.type == Json::Bool ? cur->b == v.b
                       : v.type == Json::Number ? cur->n == v.n
                       : v.type == Json::String ? cur->s == v.s
                                                : false);
    if (same) return;
    *cur = std::move(v);
    if (!st.present) return;  // no settings file: kept for this run only
    std::fprintf(stderr, "settings: %s changed in game; written to %s\n", path, st.path.c_str());
    save(st);
}

}  // namespace

bool vp_settings_present() { return state().present; }
const std::string &vp_settings_path() { return state().path; }

bool vp_settings_bool(const char *path, bool *out) {
    State &st = state();
    std::lock_guard<std::mutex> lock(st.mu);
    const Json *v = lookup(st, path);
    if (v == nullptr) return false;
    if (v->type == Json::Bool) {
        *out = v->b;
        return true;
    }
    if (v->type == Json::Number) {  // 0 / 1 accepted too
        *out = v->n != 0;
        return true;
    }
    return false;
}

bool vp_settings_int(const char *path, int *out) {
    State &st = state();
    std::lock_guard<std::mutex> lock(st.mu);
    const Json *v = lookup(st, path);
    if (v == nullptr) return false;
    if (v->type == Json::Number) {
        *out = static_cast<int>(std::lround(v->n));
        return true;
    }
    if (v->type == Json::String) {  // "60" accepted too
        char *end = nullptr;
        const long n = std::strtol(v->s.c_str(), &end, 10);
        if (end == v->s.c_str() || *end != '\0') return false;
        *out = static_cast<int>(n);
        return true;
    }
    return false;
}

bool vp_settings_string(const char *path, std::string *out) {
    State &st = state();
    std::lock_guard<std::mutex> lock(st.mu);
    const Json *v = lookup(st, path);
    if (v == nullptr || v->type != Json::String) return false;
    *out = v->s;
    return true;
}

bool vp_settings_strings(const char *path, std::vector<std::string> *out) {
    State &st = state();
    std::lock_guard<std::mutex> lock(st.mu);
    const Json *v = lookup(st, path);
    if (v == nullptr) return false;
    if (v->type == Json::String) {
        out->assign(1, v->s);
        return true;
    }
    if (v->type != Json::Array) return false;
    out->clear();
    for (const Json &item : v->items) {
        if (item.type == Json::String) out->push_back(item.s);
    }
    return true;
}

std::vector<std::string> vp_settings_keys(const char *path) {
    State &st = state();
    std::lock_guard<std::mutex> lock(st.mu);
    std::vector<std::string> out;
    const Json *v = lookup(st, path);
    if (v == nullptr || v->type != Json::Object) return out;
    for (const auto &kv : v->keys) {
        if (!kv.first.empty() && kv.first[0] != '_') out.push_back(kv.first);
    }
    return out;
}

void vp_settings_set_bool(const char *path, bool value) {
    Json v;
    v.type = Json::Bool;
    v.b = value;
    set(path, std::move(v));
}

void vp_settings_set_int(const char *path, int value) {
    Json v;
    v.type = Json::Number;
    v.n = value;
    set(path, std::move(v));
}

void vp_settings_set_string(const char *path, const std::string &value) {
    Json v;
    v.type = Json::String;
    v.s = value;
    set(path, std::move(v));
}
