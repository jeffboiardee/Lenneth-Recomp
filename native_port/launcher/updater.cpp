#include "updater.h"

#include <zlib.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>

#if !defined(_WIN32)
#include <sys/stat.h>
#endif

namespace fs = std::filesystem;

namespace {

// ---- JSON (just enough for the releases API) ------------------------------------------------------------------------

struct Json {
    enum Type { kNull, kBool, kNumber, kString, kArray, kObject } type = kNull;
    double number = 0;
    bool boolean = false;
    std::string string;
    std::vector<Json> array;
    std::vector<std::pair<std::string, Json>> object;

    const Json *get(const char *key) const {
        for (const auto &kv : object)
            if (kv.first == key) return &kv.second;
        return nullptr;
    }
    std::string str(const char *key) const {
        const Json *v = get(key);
        return v != nullptr && v->type == kString ? v->string : std::string();
    }
};

class JsonParser {
public:
    explicit JsonParser(const std::string &t) : t_(t) {}
    bool parse(Json *out) {
        if (!value(out, 0)) return false;
        ws();
        return i_ == t_.size();
    }

private:
    void ws() {
        while (i_ < t_.size() && std::isspace(static_cast<unsigned char>(t_[i_]))) ++i_;
    }
    bool lit(const char *w) {
        const std::size_t n = std::strlen(w);
        if (t_.compare(i_, n, w) != 0) return false;
        i_ += n;
        return true;
    }
    static void utf8(std::string *s, unsigned cp) {
        if (cp < 0x80) {
            *s += static_cast<char>(cp);
        } else if (cp < 0x800) {
            *s += static_cast<char>(0xc0 | cp >> 6);
            *s += static_cast<char>(0x80 | (cp & 0x3f));
        } else if (cp < 0x10000) {
            *s += static_cast<char>(0xe0 | cp >> 12);
            *s += static_cast<char>(0x80 | (cp >> 6 & 0x3f));
            *s += static_cast<char>(0x80 | (cp & 0x3f));
        } else {
            *s += static_cast<char>(0xf0 | cp >> 18);
            *s += static_cast<char>(0x80 | (cp >> 12 & 0x3f));
            *s += static_cast<char>(0x80 | (cp >> 6 & 0x3f));
            *s += static_cast<char>(0x80 | (cp & 0x3f));
        }
    }
    bool hex4(unsigned *cp) {
        if (i_ + 4 > t_.size()) return false;
        *cp = 0;
        for (int k = 0; k < 4; ++k) {
            const char c = t_[i_++];
            *cp <<= 4;
            if (c >= '0' && c <= '9') *cp |= c - '0';
            else if (c >= 'a' && c <= 'f') *cp |= c - 'a' + 10;
            else if (c >= 'A' && c <= 'F') *cp |= c - 'A' + 10;
            else return false;
        }
        return true;
    }
    bool str(std::string *s) {
        if (i_ >= t_.size() || t_[i_] != '"') return false;
        ++i_;
        while (i_ < t_.size() && t_[i_] != '"') {
            char c = t_[i_++];
            if (c != '\\') {
                *s += c;
                continue;
            }
            if (i_ >= t_.size()) return false;
            c = t_[i_++];
            switch (c) {
            case 'n': *s += '\n'; break;
            case 't': *s += '\t'; break;
            case 'r': *s += '\r'; break;
            case 'b': *s += '\b'; break;
            case 'f': *s += '\f'; break;
            case 'u': {
                unsigned cp = 0;
                if (!hex4(&cp)) return false;
                if (cp >= 0xd800 && cp < 0xdc00 && lit("\\u")) {  // a surrogate pair
                    unsigned lo = 0;
                    if (!hex4(&lo)) return false;
                    cp = 0x10000 + ((cp - 0xd800) << 10) + (lo - 0xdc00);
                }
                utf8(s, cp);
                break;
            }
            default: *s += c;  // \" \\ \/
            }
        }
        if (i_ >= t_.size()) return false;
        ++i_;
        return true;
    }
    bool value(Json *v, int depth) {
        if (depth > 64) return false;
        ws();
        if (i_ >= t_.size()) return false;
        const char c = t_[i_];
        if (c == '{') {
            v->type = Json::kObject;
            ++i_;
            ws();
            if (i_ < t_.size() && t_[i_] == '}') return ++i_, true;
            while (true) {
                ws();
                std::string key;
                if (!str(&key)) return false;
                ws();
                if (i_ >= t_.size() || t_[i_++] != ':') return false;
                Json item;
                if (!value(&item, depth + 1)) return false;
                v->object.emplace_back(std::move(key), std::move(item));
                ws();
                if (i_ < t_.size() && t_[i_] == ',') {
                    ++i_;
                    continue;
                }
                return i_ < t_.size() && t_[i_++] == '}';
            }
        }
        if (c == '[') {
            v->type = Json::kArray;
            ++i_;
            ws();
            if (i_ < t_.size() && t_[i_] == ']') return ++i_, true;
            while (true) {
                Json item;
                if (!value(&item, depth + 1)) return false;
                v->array.push_back(std::move(item));
                ws();
                if (i_ < t_.size() && t_[i_] == ',') {
                    ++i_;
                    continue;
                }
                return i_ < t_.size() && t_[i_++] == ']';
            }
        }
        if (c == '"') {
            v->type = Json::kString;
            return str(&v->string);
        }
        if (lit("true")) return v->type = Json::kBool, v->boolean = true, true;
        if (lit("false")) return v->type = Json::kBool, true;
        if (lit("null")) return true;
        const char *start = t_.c_str() + i_;
        char *end = nullptr;
        v->number = std::strtod(start, &end);
        if (end == start) return false;
        v->type = Json::kNumber;
        i_ += static_cast<std::size_t>(end - start);
        return true;
    }

    const std::string &t_;
    std::size_t i_ = 0;
};

// ---- SHA-256 ------------------------------------------------------------------------------------------------------

class Sha256 {
public:
    void update(const unsigned char *p, std::size_t n) {
        total_ += n;
        while (n > 0) {
            const std::size_t k = std::min(n, sizeof buf_ - fill_);
            std::memcpy(buf_ + fill_, p, k);
            fill_ += k;
            p += k;
            n -= k;
            if (fill_ == 64) {
                block(buf_);
                fill_ = 0;
            }
        }
    }
    std::string hex() {
        const std::uint64_t bits = total_ * 8;
        const unsigned char pad = 0x80;
        update(&pad, 1);
        const unsigned char zero = 0;
        while (fill_ != 56) update(&zero, 1);
        unsigned char len[8];
        for (int i = 0; i < 8; ++i) len[i] = static_cast<unsigned char>(bits >> (56 - 8 * i));
        update(len, 8);
        char out[65];
        for (int i = 0; i < 8; ++i) std::snprintf(out + 8 * i, 9, "%08x", h_[i]);
        return std::string(out, 64);
    }

private:
    static std::uint32_t rotr(std::uint32_t x, int n) { return x >> n | x << (32 - n); }
    void block(const unsigned char *p) {
        static const std::uint32_t k[64] = {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
            0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
            0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
            0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
            0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
            0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
            0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
            0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
        std::uint32_t w[64];
        for (int i = 0; i < 16; ++i)
            w[i] = static_cast<std::uint32_t>(p[4 * i]) << 24 | static_cast<std::uint32_t>(p[4 * i + 1]) << 16 |
                   static_cast<std::uint32_t>(p[4 * i + 2]) << 8 | p[4 * i + 3];
        for (int i = 16; i < 64; ++i) {
            const std::uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            const std::uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        std::uint32_t a = h_[0], b = h_[1], c = h_[2], d = h_[3], e = h_[4], f = h_[5], g = h_[6], h = h_[7];
        for (int i = 0; i < 64; ++i) {
            const std::uint32_t t1 = h + (rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25)) + ((e & f) ^ (~e & g)) + k[i] + w[i];
            const std::uint32_t t2 = (rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
            h = g;
            g = f;
            f = e;
            e = d + t1;
            d = c;
            c = b;
            b = a;
            a = t1 + t2;
        }
        h_[0] += a;
        h_[1] += b;
        h_[2] += c;
        h_[3] += d;
        h_[4] += e;
        h_[5] += f;
        h_[6] += g;
        h_[7] += h;
    }

    std::uint32_t h_[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    unsigned char buf_[64];
    std::size_t fill_ = 0;
    std::uint64_t total_ = 0;
};

// ---- zip --------------------------------------------------------------------------------------------------------

std::uint16_t u16(const unsigned char *p) { return static_cast<std::uint16_t>(p[0] | p[1] << 8); }
std::uint32_t u32(const unsigned char *p) {
    return static_cast<std::uint32_t>(p[0]) | static_cast<std::uint32_t>(p[1]) << 8 |
           static_cast<std::uint32_t>(p[2]) << 16 | static_cast<std::uint32_t>(p[3]) << 24;
}

struct ZipEntry {
    std::string name;
    std::uint16_t method = 0;
    std::uint32_t crc = 0, csize = 0, usize = 0, offset = 0;
    std::uint32_t mode = 0;  // unix permission bits when the archive was made on a unix system, else 0
    bool dir() const { return !name.empty() && name.back() == '/'; }
};

bool read_directory(std::FILE *f, std::vector<ZipEntry> *out, std::string *error) {
    std::fseek(f, 0, SEEK_END);
    const long size = std::ftell(f);
    const long tail = std::min<long>(size, 65557);
    std::vector<unsigned char> buf(static_cast<std::size_t>(tail));
    std::fseek(f, size - tail, SEEK_SET);
    if (std::fread(buf.data(), 1, buf.size(), f) != buf.size()) return *error = "cannot read the archive", false;
    long eocd = -1;
    for (long i = tail - 22; i >= 0; --i) {
        if (u32(&buf[static_cast<std::size_t>(i)]) == 0x06054b50) {
            eocd = i;
            break;
        }
    }
    if (eocd < 0) return *error = "not a zip archive", false;
    const unsigned char *e = &buf[static_cast<std::size_t>(eocd)];
    const std::uint16_t count = u16(e + 10);
    const std::uint32_t cd_size = u32(e + 12), cd_offset = u32(e + 16);
    std::vector<unsigned char> cd(cd_size);
    std::fseek(f, static_cast<long>(cd_offset), SEEK_SET);
    if (std::fread(cd.data(), 1, cd.size(), f) != cd.size()) return *error = "cannot read the archive", false;
    std::size_t p = 0;
    for (int i = 0; i < count; ++i) {
        if (p + 46 > cd.size() || u32(&cd[p]) != 0x02014b50) return *error = "damaged archive", false;
        const unsigned char *h = &cd[p];
        ZipEntry z;
        const int made_on = h[5];
        z.method = u16(h + 10);
        z.crc = u32(h + 16);
        z.csize = u32(h + 20);
        z.usize = u32(h + 24);
        const std::uint16_t nlen = u16(h + 28), xlen = u16(h + 30), clen = u16(h + 32);
        z.mode = made_on == 3 ? (u32(h + 38) >> 16) & 0777 : 0;
        z.offset = u32(h + 42);
        if (p + 46 + nlen > cd.size()) return *error = "damaged archive", false;
        z.name.assign(reinterpret_cast<const char *>(h + 46), nlen);
        std::replace(z.name.begin(), z.name.end(), '\\', '/');
        out->push_back(std::move(z));
        p += 46u + nlen + xlen + clen;
    }
    return true;
}

bool extract(std::FILE *f, const ZipEntry &z, const fs::path &to, std::string *error) {
    unsigned char lh[30];
    std::fseek(f, static_cast<long>(z.offset), SEEK_SET);
    if (std::fread(lh, 1, 30, f) != 30 || u32(lh) != 0x04034b50) return *error = "damaged archive", false;
    std::fseek(f, static_cast<long>(z.offset) + 30 + u16(lh + 26) + u16(lh + 28), SEEK_SET);
    std::vector<unsigned char> in(z.csize), data;
    if (z.csize && std::fread(in.data(), 1, in.size(), f) != in.size()) return *error = "damaged archive", false;
    if (z.method == 0) {
        data = std::move(in);
    } else if (z.method == 8) {
        data.resize(z.usize);
        z_stream s{};
        if (inflateInit2(&s, -MAX_WBITS) != Z_OK) return *error = "inflate failed", false;
        s.next_in = in.data();
        s.avail_in = static_cast<uInt>(in.size());
        s.next_out = data.data();
        s.avail_out = static_cast<uInt>(data.size());
        const int r = inflate(&s, Z_FINISH);
        inflateEnd(&s);
        if (r != Z_STREAM_END || s.total_out != z.usize) return *error = "damaged archive (" + z.name + ")", false;
    } else {
        return *error = "unsupported compression in " + z.name, false;
    }
    if (crc32(0, data.data(), static_cast<uInt>(data.size())) != z.crc) return *error = "damaged archive (" + z.name + ")", false;
    std::error_code ec;
    fs::create_directories(to.parent_path(), ec);
    std::ofstream o(to, std::ios::binary);
    o.write(reinterpret_cast<const char *>(data.data()), static_cast<std::streamsize>(data.size()));
    if (!o) return *error = "cannot write " + to.u8string(), false;
    o.close();
#if !defined(_WIN32)
    if (z.mode != 0) ::chmod(to.c_str(), z.mode);
#endif
    return true;
}

// Paths the update never writes: the player's own files (also when a release would hold one by mistake).
bool protected_path(const std::string &rel) {
    const std::string top = rel.substr(0, rel.find('/'));
    if (rel == "portable.txt" || rel == "vp-settings.ini") return true;
    return top == "save" || top == "game-data" || top.rfind("custom-", 0) == 0 || top == ".update-new";
}

constexpr const char *kOldSuffix = ".update-old";

}  // namespace

bool parse_release(const std::string &json, ReleaseInfo *out, std::string *error) {
    Json root;
    if (!JsonParser(json).parse(&root) || root.type != Json::kObject) return *error = "unexpected answer", false;
    out->tag = root.str("tag_name");
    if (out->tag.empty()) {
        const std::string msg = root.str("message");
        *error = msg.empty() ? "no release found" : msg;
        return false;
    }
    out->version = !out->tag.empty() && (out->tag[0] == 'v' || out->tag[0] == 'V') ? out->tag.substr(1) : out->tag;
    out->page = root.str("html_url");
    out->assets.clear();
    if (const Json *assets = root.get("assets"); assets != nullptr && assets->type == Json::kArray) {
        for (const Json &a : assets->array) {
            ReleaseAsset r;
            r.name = a.str("name");
            r.url = a.str("browser_download_url");
            if (const Json *s = a.get("size"); s != nullptr && s->type == Json::kNumber)
                r.size = static_cast<std::uint64_t>(s->number);
            if (!r.name.empty() && !r.url.empty()) out->assets.push_back(std::move(r));
        }
    }
    return true;
}

int compare_versions(const std::string &a, const std::string &b) {
    auto split = [](const std::string &v, std::string *pre) {
        std::vector<long> parts;
        std::size_t i = 0;
        while (i < v.size() && std::isdigit(static_cast<unsigned char>(v[i]))) {
            std::size_t j = i;
            while (j < v.size() && std::isdigit(static_cast<unsigned char>(v[j]))) ++j;
            parts.push_back(std::atol(v.substr(i, j - i).c_str()));
            i = j;
            if (i < v.size() && v[i] == '.') ++i;
            else break;
        }
        *pre = i < v.size() && v[i] == '-' ? v.substr(i + 1) : std::string();
        return parts;
    };
    std::string pa, pb;
    std::vector<long> va = split(a, &pa), vb = split(b, &pb);
    const std::size_t n = std::max(va.size(), vb.size());
    va.resize(n, 0);
    vb.resize(n, 0);
    for (std::size_t i = 0; i < n; ++i)
        if (va[i] != vb[i]) return va[i] < vb[i] ? -1 : 1;
    if (pa.empty() != pb.empty()) return pa.empty() ? 1 : -1;  // 1.0.0 is newer than 1.0.0-beta
    // Pre-release identifiers (semver): dot-separated; numbers compare as numbers ("beta.10" > "beta.9") and before
    // words; more identifiers win when the rest are equal.
    auto ids = [](const std::string &p) {
        std::vector<std::string> out;
        std::size_t i = 0;
        while (i <= p.size()) {
            const std::size_t j = std::min(p.find('.', i), p.size());
            out.push_back(p.substr(i, j - i));
            i = j + 1;
        }
        return out;
    };
    auto numeric = [](const std::string &x) {
        return !x.empty() && std::all_of(x.begin(), x.end(), [](char c) { return std::isdigit(static_cast<unsigned char>(c)); });
    };
    const std::vector<std::string> ia = ids(pa), ib = ids(pb);
    for (std::size_t i = 0; i < std::min(ia.size(), ib.size()); ++i) {
        if (ia[i] == ib[i]) continue;
        const bool na = numeric(ia[i]), nb = numeric(ib[i]);
        if (na && nb) return std::atol(ia[i].c_str()) < std::atol(ib[i].c_str()) ? -1 : 1;
        if (na != nb) return na ? -1 : 1;
        return ia[i] < ib[i] ? -1 : 1;
    }
    return ia.size() == ib.size() ? 0 : (ia.size() < ib.size() ? -1 : 1);
}

std::string sha256_file(const std::string &path) {
    std::ifstream f(fs::u8path(path), std::ios::binary);
    if (!f) return {};
    Sha256 h;
    std::vector<char> buf(1 << 20);
    while (f) {
        f.read(buf.data(), static_cast<std::streamsize>(buf.size()));
        const std::streamsize n = f.gcount();
        if (n > 0) h.update(reinterpret_cast<const unsigned char *>(buf.data()), static_cast<std::size_t>(n));
    }
    return h.hex();
}

std::string sum_for(const std::string &sums, const std::string &file_name) {
    std::size_t p = 0;
    while (p < sums.size()) {
        std::size_t e = sums.find('\n', p);
        if (e == std::string::npos) e = sums.size();
        std::string line = sums.substr(p, e - p);
        p = e + 1;
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
        const std::size_t sp = line.find(' ');
        if (sp != 64) continue;
        std::string name = line.substr(sp);
        name.erase(0, name.find_first_not_of(" *"));
        if (name == file_name) {
            std::string h = line.substr(0, 64);
            for (char &c : h) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            return h;
        }
    }
    return {};
}

bool apply_update(const std::string &zip, const std::string &install_dir,
                  const std::function<void(double)> &progress, std::string *error, const std::string &only) {
    std::unique_ptr<std::FILE, int (*)(std::FILE *)> f(std::fopen(zip.c_str(), "rb"), &std::fclose);
#if defined(_WIN32)
    f.reset(_wfopen(fs::u8path(zip).wstring().c_str(), L"rb"));
#endif
    if (!f) return *error = "cannot open the download", false;
    std::vector<ZipEntry> entries;
    if (!read_directory(f.get(), &entries, error)) return false;
    // Every file sits in the archive's one top folder (lenneth-recomp-<platform>-<version>/).
    std::string top;
    for (const ZipEntry &z : entries) {
        const std::string t = z.name.substr(0, z.name.find('/') + 1);
        if (top.empty()) top = t;
        if (t != top || t.size() < 2) return *error = "unexpected archive layout", false;
    }
    const fs::path root = fs::u8path(install_dir), staging = root / ".update-new";
    std::error_code ec;
    fs::remove_all(staging, ec);
    // 1. Everything into .update-new, checked (CRC): a failure here leaves the installation as it was.
    std::vector<std::string> files;
    std::uint64_t total = 0, done = 0;
    for (const ZipEntry &z : entries) total += z.usize;
    for (const ZipEntry &z : entries) {
        std::string rel = z.name.substr(top.size());
        if (!only.empty()) {
            if (rel.rfind(only, 0) != 0) continue;
            rel.erase(0, only.size());
        }
        if (rel.empty() || z.dir() || protected_path(rel)) continue;
        if (rel.find("..") != std::string::npos || rel[0] == '/') return *error = "unsafe path in archive", false;
        if (!extract(f.get(), z, staging / fs::u8path(rel), error)) {
            fs::remove_all(staging, ec);
            return false;
        }
        files.push_back(rel);
        done += z.usize;
        progress(total ? 0.9 * static_cast<double>(done) / static_cast<double>(total) : 0.9);
    }
    f.reset();
    if (files.empty()) return *error = "nothing to install in the archive", false;
    // 2. Into place. A file there already is renamed to <name>.update-old first (that works for a running program and
    //    its libraries); on a failure the files moved so far go back.
    std::vector<std::pair<fs::path, fs::path>> moved;  // (target, its old copy or empty)
    auto roll_back = [&] {
        for (auto it = moved.rbegin(); it != moved.rend(); ++it) {
            std::error_code e2;
            fs::remove(it->first, e2);
            if (!it->second.empty()) fs::rename(it->second, it->first, e2);
        }
    };
    for (std::size_t i = 0; i < files.size(); ++i) {
        const fs::path target = root / fs::u8path(files[i]), fresh = staging / fs::u8path(files[i]);
        fs::create_directories(target.parent_path(), ec);
        fs::path old;
        if (fs::exists(target, ec)) {
            old = target;
            old += kOldSuffix;
            for (int n = 2; fs::exists(old, ec) && !fs::remove(old, ec); ++n) {  // an older leftover still in use
                old = target;
                old += std::string(kOldSuffix) + std::to_string(n);
            }
            fs::rename(target, old, ec);
            if (ec) {
                roll_back();
                *error = "cannot replace " + files[i] + " (is the game still running?)";
                return false;
            }
        }
        fs::rename(fresh, target, ec);
        if (ec) {
            if (!old.empty()) fs::rename(old, target, ec);
            roll_back();
            *error = "cannot write " + files[i];
            return false;
        }
        moved.emplace_back(target, old);
        progress(0.9 + 0.1 * static_cast<double>(i + 1) / static_cast<double>(files.size()));
    }
    fs::remove_all(staging, ec);
    return true;
}

void remove_update_leftovers(const std::string &install_dir) {
    std::error_code ec;
    const fs::path root = fs::u8path(install_dir);
    fs::remove_all(root / ".update-new", ec);
    for (auto it = fs::recursive_directory_iterator(root, fs::directory_options::skip_permission_denied, ec);
         it != fs::recursive_directory_iterator(); it.increment(ec)) {
        if (ec) break;
        const std::string name = it->path().filename().u8string();
        if (it.depth() == 0 && it->is_directory(ec) && protected_path(name + "/x")) {
            it.disable_recursion_pending();  // the player's folders
            continue;
        }
        if (name.find(kOldSuffix) != std::string::npos) {
            std::error_code e2;
            fs::remove(it->path(), e2);  // still in use: left for the next start
        }
    }
}
