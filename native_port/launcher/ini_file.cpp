#include "ini_file.h"

#include <cctype>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace {

std::string trim(const std::string &s) {
    std::size_t a = 0, b = s.size();
    while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}

std::string lower(std::string s) {
    for (char &c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

// A section header's name, or false.
bool section_of(const std::string &line, std::string *name) {
    const std::string t = trim(line);
    if (t.size() < 2 || t.front() != '[') return false;
    const auto close = t.find(']');
    if (close == std::string::npos) return false;
    *name = lower(trim(t.substr(1, close - 1)));
    return true;
}

// A key line's key and the position of its value, or false (comments, blank lines).
bool key_of(const std::string &line, std::string *key, std::size_t *value_at) {
    const std::string t = trim(line);
    if (t.empty() || t[0] == ';' || t[0] == '#' || t[0] == '[') return false;
    const auto eq = line.find('=');
    if (eq == std::string::npos) return false;
    *key = lower(trim(line.substr(0, eq)));
    *value_at = eq + 1;
    return !key->empty();
}

std::string clean_value(std::string v) {
    // A trailing comment after whitespace (" ; ..." or " # ...").
    for (std::size_t i = 1; i < v.size(); ++i) {
        if ((v[i] == ';' || v[i] == '#') && std::isspace(static_cast<unsigned char>(v[i - 1]))) {
            v.resize(i);
            break;
        }
    }
    v = trim(v);
    if (v.size() >= 2 && (v.front() == '"' || v.front() == '\'') && v.back() == v.front()) v = v.substr(1, v.size() - 2);
    return v;
}

bool read_lines(const std::string &path, std::vector<std::string> *out) {
    std::ifstream f(std::filesystem::u8path(path), std::ios::binary);
    if (!f) return false;
    std::stringstream ss;
    ss << f.rdbuf();
    std::string text = ss.str();
    if (text.size() >= 3 && static_cast<unsigned char>(text[0]) == 0xef && static_cast<unsigned char>(text[1]) == 0xbb &&
        static_cast<unsigned char>(text[2]) == 0xbf)
        text.erase(0, 3);
    out->clear();
    std::string line;
    for (char c : text) {
        if (c == '\n') {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            out->push_back(line);
            line.clear();
        } else {
            line += c;
        }
    }
    if (!line.empty()) out->push_back(line);
    return true;
}

}  // namespace

bool IniFile::load(const std::string &path, const std::string &template_path) {
    if (read_lines(path, &lines_)) return true;
    lines_.clear();
    if (!template_path.empty()) read_lines(template_path, &lines_);
    return false;
}

bool IniFile::save(const std::string &path, std::string *error) const {
    std::error_code ec;
    const std::filesystem::path p = std::filesystem::u8path(path);
    if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path(), ec);
    const std::filesystem::path tmp = std::filesystem::u8path(path + ".part");
    {
        std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
        if (!f) {
            *error = "cannot write " + path;
            return false;
        }
        for (const std::string &l : lines_) f << l << "\n";
        if (!f) {
            *error = "cannot write " + path;
            return false;
        }
    }
    std::filesystem::rename(tmp, p, ec);
    if (ec) {
        *error = "cannot replace " + path + ": " + ec.message();
        return false;
    }
    return true;
}

bool IniFile::get(const std::string &section, const std::string &key, std::string *value) const {
    const std::string want_s = lower(section), want_k = lower(key);
    std::string cur;
    for (const std::string &l : lines_) {
        std::string s, k;
        std::size_t at;
        if (section_of(l, &s)) {
            cur = s;
        } else if (cur == want_s && key_of(l, &k, &at) && k == want_k) {
            *value = clean_value(l.substr(at));
            return true;
        }
    }
    return false;
}

void IniFile::set(const std::string &section, const std::string &key, const std::string &value) {
    const std::string want_s = lower(section), want_k = lower(key);
    std::string cur;
    long section_end = -1;  // index after the section's last key line
    bool in_section = want_s.empty();
    if (in_section) section_end = 0;
    for (std::size_t i = 0; i < lines_.size(); ++i) {
        std::string s, k;
        std::size_t at;
        if (section_of(lines_[i], &s)) {
            cur = s;
            in_section = cur == want_s;
            if (in_section) section_end = static_cast<long>(i) + 1;
            continue;
        }
        if (!in_section) continue;
        if (key_of(lines_[i], &k, &at)) {
            if (k == want_k) {
                lines_[i] = lines_[i].substr(0, at) + " " + value;
                return;
            }
            section_end = static_cast<long>(i) + 1;
        }
    }
    const std::string line = key + " = " + value;
    if (section_end < 0) {
        if (!lines_.empty() && !trim(lines_.back()).empty()) lines_.push_back("");
        lines_.push_back("[" + section + "]");
        lines_.push_back(line);
        return;
    }
    lines_.insert(lines_.begin() + section_end, line);
}
