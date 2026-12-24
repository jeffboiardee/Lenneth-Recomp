// vp-settings.ini reader / writer (see vp_settings.h). Writing back changes only the value of the key concerned (or
// adds the key to its section), so the user's comments, order and spacing are kept.
//
// A vp-settings.json from earlier versions (no .ini beside it) is converted once into vp-settings.ini, with its "_"
// notes as comments; the .json file is left as it was. The small JSON parser below is only for that.
#include "vp_settings.h"

#include <sys/stat.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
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
#elif defined(_WIN32)
    return lift_win_exe_dir();
#endif
    return ".";
}


std::string trim(const std::string &t) {
    const std::size_t a = t.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return std::string();
    const std::size_t b = t.find_last_not_of(" \t\r\n");
    return t.substr(a, b - a + 1);
}

std::string unquote(const std::string &t) {
    if (t.size() >= 2 && t.front() == '"' && t.back() == '"') return t.substr(1, t.size() - 2);
    return t;
}

// ---- The INI file --------------------------------------------------------------------------------------------------

struct Entry {
    std::string section, key, value;  // value: trimmed, quotes kept (removed when read)
    std::size_t line;
};

struct Ini {
    std::vector<std::string> lines;
    std::vector<Entry> entries;
    std::vector<std::pair<std::string, std::size_t>> sections;  // name, header line

    void index() {
        entries.clear();
        sections.clear();
        std::string section;
        for (std::size_t i = 0; i < lines.size(); ++i) {
            const std::string t = trim(lines[i]);
            if (t.empty() || t[0] == ';' || t[0] == '#') continue;
            if (t[0] == '[') {
                const std::size_t close = t.find(']');
                section = trim(t.substr(1, close == std::string::npos ? std::string::npos : close - 1));
                sections.emplace_back(section, i);
                continue;
            }
            const std::size_t eq = t.find('=');
            if (eq == std::string::npos) continue;
            entries.push_back(Entry{section, trim(t.substr(0, eq)), trim(t.substr(eq + 1)), i});
        }
    }
    const Entry *find(const std::string &section, const std::string &key) const {
        for (const Entry &e : entries) {
            if (e.section == section && e.key == key) return &e;
        }
        return nullptr;
    }
};

// "options.bgm_volume" -> section "options", key "bgm_volume"; "input.keyboard.up" -> "input.keyboard", "up".
void split_path(const char *path, std::string *section, std::string *key) {
    const std::string p(path);
    const std::size_t dot = p.rfind('.');
    *section = dot == std::string::npos ? std::string() : p.substr(0, dot);
    *key = dot == std::string::npos ? p : p.substr(dot + 1);
}

// ---- Converting a vp-settings.json --------------------------------------------------------------------------------

void comment_lines(const std::string &text, std::string *out) {
    // Wrapped at about 116 columns.
    std::string line;
    std::size_t i = 0;
    while (i < text.size()) {
        std::size_t sp = text.find(' ', i);
        if (sp == std::string::npos) sp = text.size();
        const std::string word = text.substr(i, sp - i);
        if (!line.empty() && line.size() + 1 + word.size() > 114) {
            *out += "; " + line + "\n";
            line.clear();
        }
        line += (line.empty() ? "" : " ") + word;
        i = sp + 1;
    }
    if (!line.empty()) *out += "; " + line + "\n";
}

std::string ini_value(const Json &v) {
    switch (v.type) {
        case Json::Bool: return v.b ? "true" : "false";
        case Json::Number: {
            char buf[32];
            if (std::floor(v.n) == v.n && std::fabs(v.n) < 1e15) {
                std::snprintf(buf, sizeof buf, "%lld", static_cast<long long>(v.n));
            } else {
                std::snprintf(buf, sizeof buf, "%.6g", v.n);
            }
            return buf;
        }
        case Json::String: return v.s;
        case Json::Array: {
            std::string out;
            for (std::size_t k = 0; k < v.items.size(); ++k) {
                if (k != 0) out += ", ";
                out += ini_value(v.items[k]);
            }
            return out;
        }
        default: return std::string();
    }
}

void emit_section(const std::string &name, const Json &obj, std::string *out) {
    if (!name.empty()) *out += "\n[" + name + "]\n";
    for (const auto &kv : obj.keys) {
        if (!kv.first.empty() && kv.first[0] == '_') {
            if (kv.second.type == Json::String) comment_lines(kv.second.s, out);
        } else if (kv.second.type != Json::Object) {
            *out += kv.first + " = " + ini_value(kv.second) + "\n";
        }
    }
    for (const auto &kv : obj.keys) {
        if (kv.second.type == Json::Object && !(kv.first.empty() || kv.first[0] == '_')) {
            emit_section(name.empty() ? kv.first : name + "." + kv.first, kv.second, out);
        }
    }
}

bool read_text(const std::string &path, std::string *text) {
    FILE *f = std::fopen(path.c_str(), "rb");
    if (f == nullptr) return false;
    char buf[4096];
    for (std::size_t n; (n = std::fread(buf, 1, sizeof buf, f)) > 0;) text->append(buf, n);
    std::fclose(f);
    if (text->compare(0, 3, "\xef\xbb\xbf") == 0) text->erase(0, 3);  // UTF-8 BOM
    return true;
}

bool write_text(const std::string &path, const std::string &text) {
    const std::string tmp = path + ".tmp";
    FILE *f = std::fopen(tmp.c_str(), "wb");
    if (f == nullptr) return false;
    const bool ok = std::fwrite(text.data(), 1, text.size(), f) == text.size();
    if (std::fclose(f) != 0 || !ok || std::rename(tmp.c_str(), path.c_str()) != 0) {
        std::remove(tmp.c_str());
        return false;
    }
    return true;
}

// vp-settings.json -> vp-settings.ini (once: only when the .ini does not exist).
bool convert_json(const std::string &json_path, const std::string &ini_path) {
    std::string text;
    if (!read_text(json_path, &text)) return false;
    Json root;
    root.type = Json::Object;
    if (text.find_first_not_of(" \t\r\n") != std::string::npos) {
        Parser p(text);
        if (!p.parse(&root) || root.type != Json::Object) {
            std::fprintf(stderr, "settings: %s is not valid JSON (near byte %zu); not converted\n", json_path.c_str(),
                         p.pos());
            return false;
        }
    }
    std::string out = "; Valkyrie Profile settings, converted from " + json_path.substr(json_path.find_last_of('/') + 1) +
                      " (which is no longer read).\n";
    emit_section("", root, &out);
    if (!write_text(ini_path, out)) {
        std::fprintf(stderr, "settings: cannot write %s\n", ini_path.c_str());
        return false;
    }
    std::fprintf(stderr, "settings: converted %s to %s\n", json_path.c_str(), ini_path.c_str());
    return true;
}

// ---- Finding the file ---------------------------------------------------------------------------------------------

std::string with_ext(const std::string &p, const char *ext) {
    const std::size_t dot = p.find_last_of('.');
    const std::size_t slash = p.find_last_of('/');
    const std::string stem = dot != std::string::npos && (slash == std::string::npos || dot > slash) ? p.substr(0, dot) : p;
    return stem + ext;
}

std::string find_file() {
    if (const char *e = std::getenv("VALKYRIE_SETTINGS"); e != nullptr && *e != '\0') {
        if (std::strcmp(e, "0") == 0) return std::string();
        std::string p(e);
        if (p.size() > 5 && p.compare(p.size() - 5, 5, ".json") == 0) {  // an old settings file: its .ini instead
            const std::string ini = with_ext(p, ".ini");
            if (!is_file(ini) && is_file(p)) convert_json(p, ini);
            return ini;
        }
        return p;
    }
    std::vector<std::string> dirs = {exe_dir(), exe_dir() + "/../Resources", "."};
#if defined(VALKYRIE_DEV_ASSET_ROOT)
    dirs.push_back(std::string(VALKYRIE_DEV_ASSET_ROOT) + "/../..");
#endif
    for (const std::string &d : dirs) {
        if (is_file(d + "/vp-settings.ini")) return d + "/vp-settings.ini";
    }
    for (const std::string &d : dirs) {
        if (is_file(d + "/vp-settings.json") && convert_json(d + "/vp-settings.json", d + "/vp-settings.ini")) {
            return d + "/vp-settings.ini";
        }
    }
    return std::string();
}

struct State {
    std::mutex mu;
    std::string path;
    bool present = false;
    Ini ini;
};

State &state() {
    static State *s = [] {
        auto *st = new State;
        st->path = find_file();
        if (st->path.empty()) return st;
        std::string text;
        if (!read_text(st->path, &text)) {
            // VALKYRIE_SETTINGS naming a file that does not exist yet: it is created on the first change.
            if (std::getenv("VALKYRIE_SETTINGS") != nullptr) st->present = true;
            std::fprintf(stderr, "settings: %s not found%s\n", st->path.c_str(),
                         st->present ? " (created on the first change)" : "");
            return st;
        }
        std::size_t start = 0;
        while (start <= text.size()) {
            std::size_t nl = text.find('\n', start);
            if (nl == std::string::npos) {
                if (start < text.size()) st->ini.lines.push_back(text.substr(start));
                break;
            }
            std::string line = text.substr(start, nl - start);
            if (!line.empty() && line.back() == '\r') line.pop_back();
            st->ini.lines.push_back(line);
            start = nl + 1;
        }
        st->ini.index();
        st->present = true;
        std::fprintf(stderr, "settings: loaded %s\n", st->path.c_str());
        return st;
    }();
    return *s;
}

// The raw value at path (quotes kept), or nullptr.
const std::string *raw(State &st, const char *path) {
    std::string section, key;
    split_path(path, &section, &key);
    const Entry *e = st.ini.find(section, key);
    return e != nullptr ? &e->value : nullptr;
}

void save(State &st) {
    std::string text;
    for (const std::string &l : st.ini.lines) text += l + "\n";
    if (!write_text(st.path, text)) std::fprintf(stderr, "settings: cannot write %s\n", st.path.c_str());
}

// A string as an INI value: quoted when it would not read back as itself.
std::string format_string(const std::string &v) {
    const bool quote = !v.empty() && (v != trim(v) || v.find_first_of(",;#\"") != std::string::npos);
    return quote ? "\"" + v + "\"" : v;
}

// Sets path to the value text (adding the key to its section, or the section at the end) and saves when it changed.
void set(const char *path, const std::string &value) {
    State &st = state();
    std::lock_guard<std::mutex> lock(st.mu);
    std::string section, key;
    split_path(path, &section, &key);
    if (const Entry *e = st.ini.find(section, key)) {
        if (e->value == value) return;
        const std::string &line = st.ini.lines[e->line];
        const std::size_t eq = line.find('=');
        st.ini.lines[e->line] = line.substr(0, eq + 1) + " " + value;
    } else {
        std::size_t at = std::string::npos;  // insert after this line
        for (const auto &sec : st.ini.sections) {
            if (sec.first == section) at = sec.second;
        }
        if (at != std::string::npos) {
            for (const Entry &e : st.ini.entries) {
                if (e.section == section && e.line > at) at = e.line;
            }
            st.ini.lines.insert(st.ini.lines.begin() + static_cast<long>(at + 1), key + " = " + value);
        } else {
            if (!section.empty()) {
                if (!st.ini.lines.empty() && !trim(st.ini.lines.back()).empty()) st.ini.lines.emplace_back();
                st.ini.lines.push_back("[" + section + "]");
            }
            st.ini.lines.push_back(key + " = " + value);
        }
    }
    st.ini.index();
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
    const std::string *v = raw(st, path);
    if (v == nullptr) return false;
    std::string t = unquote(*v);
    for (char &c : t) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (t == "true" || t == "yes" || t == "on" || t == "1") {
        *out = true;
        return true;
    }
    if (t == "false" || t == "no" || t == "off" || t == "0") {
        *out = false;
        return true;
    }
    return false;
}

bool vp_settings_int(const char *path, int *out) {
    State &st = state();
    std::lock_guard<std::mutex> lock(st.mu);
    const std::string *v = raw(st, path);
    if (v == nullptr) return false;
    const std::string t = unquote(*v);
    char *end = nullptr;
    const double n = std::strtod(t.c_str(), &end);
    if (t.empty() || end == t.c_str() || *end != '\0') return false;
    *out = static_cast<int>(std::lround(n));
    return true;
}

bool vp_settings_string(const char *path, std::string *out) {
    State &st = state();
    std::lock_guard<std::mutex> lock(st.mu);
    const std::string *v = raw(st, path);
    if (v == nullptr) return false;
    *out = unquote(*v);
    return true;
}

bool vp_settings_strings(const char *path, std::vector<std::string> *out) {
    State &st = state();
    std::lock_guard<std::mutex> lock(st.mu);
    const std::string *v = raw(st, path);
    if (v == nullptr) return false;
    out->clear();
    std::size_t i = 0;
    for (;;) {  // comma-separated; an item may be quoted
        const std::size_t comma = v->find(',', i);
        out->push_back(unquote(trim(v->substr(i, comma == std::string::npos ? std::string::npos : comma - i))));
        if (comma == std::string::npos) break;
        i = comma + 1;
    }
    return true;
}

std::vector<std::string> vp_settings_keys(const char *path) {
    State &st = state();
    std::lock_guard<std::mutex> lock(st.mu);
    std::vector<std::string> out;
    for (const Entry &e : st.ini.entries) {
        if (e.section == path) out.push_back(e.key);
    }
    return out;
}

void vp_settings_set_bool(const char *path, bool value) { set(path, value ? "true" : "false"); }

void vp_settings_set_int(const char *path, int value) { set(path, std::to_string(value)); }

void vp_settings_set_string(const char *path, const std::string &value) { set(path, format_string(value)); }
