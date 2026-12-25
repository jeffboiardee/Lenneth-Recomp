// Game data: finds the game's own files, and imports them from the player's APK files on the first start.
//
// Nothing of the game ships with the program. The player supplies VALKYRIE PROFILE: LENNETH for Android (the
// Square Enix Google Play release, installed as split APKs): split_config.arm64_v8a.apk holds libMyGame.so, and
// split_assetPack.apk the assets (an .apks / .xapk / .apkm bundle holding them works too, and so does an .obb
// expansion file for the assets). The import copies assets/ into
// a game-data folder and builds the data image from libMyGame.so, as matching/build_data_image.py does. The
// translated code only matches one build of libMyGame.so, so its size and CRC-32 are checked first. The Crunchyroll
// release has another build; cr_image.h makes the same data image from it.
//
// game-data is looked for in this order:
//   1. VALKYRIE_DATA_DIR (also where an import goes when it is set)
//   2. <program folder>/game-data
//   3. the user data folder: %LOCALAPPDATA%\ValkyrieProfileRecomp, ~/Library/Application Support/
//      ValkyrieProfileRecomp, or $XDG_DATA_HOME (~/.local/share)/ValkyrieProfileRecomp; then /game-data
//   4. a developer build: the extracted APK and data image in the source tree (VALKYRIE_DEV_ASSET_ROOT)
// An import goes to <program folder>/game-data when that folder can be written (not on macOS, where the program
// is inside the app bundle), else to the user data folder.
#include "game_data.h"

#include "cr_image.h"
#include "host_window.h"

#include <zlib.h>

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <system_error>
#include <vector>

#if defined(__APPLE__)
#include <mach-o/dyld.h>
#elif defined(__linux__)
#include <unistd.h>
#endif

#if defined(_WIN32)
std::string lift_win_exe_dir();  // win/win_compat.cpp
#endif

namespace fs = std::filesystem;

namespace {

constexpr char kSoName[] = "lib/arm64-v8a/libMyGame.so";
constexpr std::uint32_t kSoCrc = 0x64595b15u;
constexpr std::uint64_t kSoSize = 11646736u;
constexpr char kDataFolder[] = "game-data";
constexpr char kImageName[] = "libmygame_image.bin";
constexpr char kTitle[] = "Lenneth Recomp";

std::string g_root;   // asset folder
std::string g_image;  // data image file
bool g_resolved = false;

// ---- paths ----

std::string program_dir() {
#if defined(__APPLE__)
    char buf[4096];
    std::uint32_t n = sizeof buf;
    if (_NSGetExecutablePath(buf, &n) == 0) {
        std::string p(buf);
        return p.substr(0, p.find_last_of('/'));
    }
#elif defined(__linux__)
    char buf[4096];
    const auto n = ::readlink("/proc/self/exe", buf, sizeof buf - 1);
    if (n > 0) {
        std::string p(buf, static_cast<std::size_t>(n));
        return p.substr(0, p.find_last_of('/'));
    }
#elif defined(_WIN32)
    return lift_win_exe_dir();
#endif
    return ".";
}

std::string env(const char *name) {
    const char *v = std::getenv(name);
    return v != nullptr ? std::string(v) : std::string();
}

std::string user_data_dir() {
#if defined(_WIN32)
    std::string base = env("LOCALAPPDATA");
    if (base.empty()) base = env("APPDATA");
    if (base.empty()) return std::string();
    for (char &c : base) {
        if (c == '\\') c = '/';
    }
    return base + "/ValkyrieProfileRecomp";
#elif defined(__APPLE__)
    const std::string home = env("HOME");
    return home.empty() ? std::string() : home + "/Library/Application Support/ValkyrieProfileRecomp";
#else
    std::string base = env("XDG_DATA_HOME");
    if (base.empty()) {
        const std::string home = env("HOME");
        if (home.empty()) return std::string();
        base = home + "/.local/share";
    }
    return base + "/ValkyrieProfileRecomp";
#endif
}

bool is_file(const std::string &p) {
    std::error_code ec;
    return fs::is_regular_file(fs::path(p), ec);
}

bool is_dir(const std::string &p) {
    std::error_code ec;
    return fs::is_directory(fs::path(p), ec);
}

bool has_data(const std::string &dir) {
    return is_file(dir + "/assets/soundData.cpk") && is_file(dir + "/" + kImageName) &&
           is_file(dir + "/" + kImageName + ".relocs");
}

void use(const std::string &root, const std::string &image) {
    g_root = root;
    g_image = image;
    g_resolved = true;
}

// The data folders to look in, in order (see the top of the file).
std::vector<std::string> data_dirs() {
    std::vector<std::string> dirs;
    if (const std::string e = env("VALKYRIE_DATA_DIR"); !e.empty()) {
        dirs.push_back(e);
        return dirs;
    }
    dirs.push_back(program_dir() + "/" + kDataFolder);
    if (const std::string u = user_data_dir(); !u.empty()) dirs.push_back(u + "/" + kDataFolder);
    return dirs;
}

bool resolve() {
    for (const std::string &d : data_dirs()) {
        if (has_data(d)) {
            use(d + "/assets", d + "/" + kImageName);
            return true;
        }
    }
#if defined(VALKYRIE_DEV_ASSET_ROOT) && defined(VALKYRIE_DEV_DATA_IMAGE)
    if (env("VALKYRIE_DATA_DIR").empty() && is_file(std::string(VALKYRIE_DEV_ASSET_ROOT) + "/soundData.cpk") &&
        is_file(VALKYRIE_DEV_DATA_IMAGE)) {
        use(VALKYRIE_DEV_ASSET_ROOT, VALKYRIE_DEV_DATA_IMAGE);
        return true;
    }
#endif
    return false;
}

bool writable_dir(const std::string &dir) {
    std::error_code ec;
    fs::create_directories(fs::path(dir), ec);
    if (!is_dir(dir)) return false;
    const std::string probe = dir + "/.write-test";
    std::FILE *f = std::fopen(probe.c_str(), "wb");
    if (f == nullptr) return false;
    std::fclose(f);
    fs::remove(fs::path(probe), ec);
    return true;
}

// Where an import goes.
std::string import_target() {
    if (const std::string e = env("VALKYRIE_DATA_DIR"); !e.empty()) return e;
#if !defined(__APPLE__)
    const std::string beside = program_dir() + "/" + kDataFolder;
    if (writable_dir(program_dir())) return beside;
#endif
    const std::string u = user_data_dir();
    return u.empty() ? program_dir() + "/" + kDataFolder : u + "/" + kDataFolder;
}

std::string lower(std::string s) {
    for (char &c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

bool ends_with(const std::string &s, const std::string &tail) {
    return s.size() >= tail.size() && s.compare(s.size() - tail.size(), tail.size(), tail) == 0;
}

bool apk_name(const std::string &name) {
    const std::string n = lower(name);
    return ends_with(n, ".apk") || ends_with(n, ".apks") || ends_with(n, ".xapk") || ends_with(n, ".apkm") ||
           ends_with(n, ".obb");
}

std::string mb(std::uint64_t bytes) { return std::to_string((bytes + (1u << 20) - 1) >> 20) + " MB"; }

// ---- zip reading (APK and .obb files are zip archives; .apks / .xapk / .apkm bundles are zips of APKs) ----

int seek_to(std::FILE *f, std::uint64_t off) {
#if defined(_WIN32)
    return ::_fseeki64(f, static_cast<__int64>(off), SEEK_SET);
#else
    return ::fseeko(f, static_cast<off_t>(off), SEEK_SET);
#endif
}

std::uint64_t file_size(std::FILE *f) {
#if defined(_WIN32)
    if (::_fseeki64(f, 0, SEEK_END) != 0) return 0;
    const auto n = ::_ftelli64(f);
#else
    if (::fseeko(f, 0, SEEK_END) != 0) return 0;
    const auto n = ::ftello(f);
#endif
    return n < 0 ? 0 : static_cast<std::uint64_t>(n);
}

std::uint16_t u16(const unsigned char *p) { return static_cast<std::uint16_t>(p[0] | (p[1] << 8)); }
std::uint32_t u32(const unsigned char *p) {
    return static_cast<std::uint32_t>(p[0]) | (static_cast<std::uint32_t>(p[1]) << 8) |
           (static_cast<std::uint32_t>(p[2]) << 16) | (static_cast<std::uint32_t>(p[3]) << 24);
}
std::uint64_t u64(const unsigned char *p) { return u32(p) | (static_cast<std::uint64_t>(u32(p + 4)) << 32); }

struct Entry {
    std::string name;
    std::uint16_t method = 0;
    std::uint32_t crc = 0;
    std::uint64_t csize = 0, usize = 0, local = 0;
};

struct Zip {
    std::string label;  // shown to the player: the file, and the APK inside a bundle
    std::shared_ptr<std::FILE> file;
    std::uint64_t base = 0, size = 0;
    std::vector<Entry> entries;
};

bool read_at(const Zip &z, std::uint64_t off, void *buf, std::size_t n) {
    if (off + n > z.size) return false;
    if (seek_to(z.file.get(), z.base + off) != 0) return false;
    return std::fread(buf, 1, n, z.file.get()) == n;
}

bool open_zip(Zip &z, std::string *err) {
    const std::uint64_t tail = std::min<std::uint64_t>(z.size, 65557);
    if (tail < 22) {
        *err = "not a zip archive";
        return false;
    }
    std::vector<unsigned char> t(static_cast<std::size_t>(tail));
    if (!read_at(z, z.size - tail, t.data(), t.size())) {
        *err = "could not read the file";
        return false;
    }
    std::size_t eocd = std::string::npos;
    for (std::size_t i = t.size() - 22 + 1; i-- > 0;) {
        if (u32(&t[i]) == 0x06054b50u) {
            eocd = i;
            break;
        }
    }
    if (eocd == std::string::npos) {
        *err = "not a zip archive";
        return false;
    }
    std::uint64_t count = u16(&t[eocd + 10]);
    std::uint64_t cd_size = u32(&t[eocd + 12]);
    std::uint64_t cd_off = u32(&t[eocd + 16]);
    if ((cd_off == 0xffffffffu || count == 0xffffu || cd_size == 0xffffffffu) && eocd >= 20 &&
        u32(&t[eocd - 20]) == 0x07064b50u) {
        unsigned char z64[56];
        if (!read_at(z, u64(&t[eocd - 20 + 8]), z64, sizeof z64) || u32(z64) != 0x06064b50u) {
            *err = "bad zip64 directory";
            return false;
        }
        count = u64(z64 + 32);
        cd_size = u64(z64 + 40);
        cd_off = u64(z64 + 48);
    }
    if (cd_off + cd_size > z.size || cd_size > (256u << 20)) {
        *err = "bad zip directory";
        return false;
    }
    std::vector<unsigned char> cd(static_cast<std::size_t>(cd_size));
    if (!read_at(z, cd_off, cd.data(), cd.size())) {
        *err = "could not read the zip directory";
        return false;
    }
    std::size_t p = 0;
    for (std::uint64_t i = 0; i < count; ++i) {
        if (p + 46 > cd.size() || u32(&cd[p]) != 0x02014b50u) {
            *err = "bad zip directory entry";
            return false;
        }
        Entry e;
        e.method = u16(&cd[p + 10]);
        e.crc = u32(&cd[p + 16]);
        e.csize = u32(&cd[p + 20]);
        e.usize = u32(&cd[p + 24]);
        const std::size_t nlen = u16(&cd[p + 28]), elen = u16(&cd[p + 30]), clen = u16(&cd[p + 32]);
        e.local = u32(&cd[p + 42]);
        if (p + 46 + nlen + elen + clen > cd.size()) {
            *err = "bad zip directory entry";
            return false;
        }
        e.name.assign(reinterpret_cast<const char *>(&cd[p + 46]), nlen);
        // zip64 extra field: the 64-bit values of the fields set to 0xffffffff, in this order.
        for (std::size_t x = p + 46 + nlen; x + 4 <= p + 46 + nlen + elen;) {
            const std::uint16_t id = u16(&cd[x]), len = u16(&cd[x + 2]);
            if (id == 1) {
                std::size_t v = x + 4;
                if (e.usize == 0xffffffffu && v + 8 <= x + 4 + len) e.usize = u64(&cd[v]), v += 8;
                if (e.csize == 0xffffffffu && v + 8 <= x + 4 + len) e.csize = u64(&cd[v]), v += 8;
                if (e.local == 0xffffffffu && v + 8 <= x + 4 + len) e.local = u64(&cd[v]);
            }
            x += 4 + len;
        }
        z.entries.push_back(std::move(e));
        p += 46 + nlen + elen + clen;
    }
    return true;
}

bool open_zip_file(const std::string &path, Zip &z, std::string *err) {
    std::FILE *f = std::fopen(path.c_str(), "rb");
    if (f == nullptr) {
        *err = "could not open the file";
        return false;
    }
    z.file = std::shared_ptr<std::FILE>(f, [](std::FILE *p) { std::fclose(p); });
    z.base = 0;
    z.size = file_size(f);
    z.label = path;
    return open_zip(z, err);
}

bool data_offset(const Zip &z, const Entry &e, std::uint64_t *off) {
    unsigned char h[30];
    if (!read_at(z, e.local, h, sizeof h) || u32(h) != 0x04034b50u) return false;
    *off = e.local + 30 + u16(h + 26) + u16(h + 28);
    return *off + e.csize <= z.size;
}

// Streams an entry's bytes to sink, checking its size and CRC-32. sink returns false to stop.
bool extract(const Zip &z, const Entry &e, const std::function<bool(const unsigned char *, std::size_t)> &sink,
             std::string *err) {
    std::uint64_t off = 0;
    if (!data_offset(z, e, &off)) {
        *err = "bad entry " + e.name;
        return false;
    }
    if (e.method != 0 && e.method != 8) {
        *err = "unsupported compression in " + e.name;
        return false;
    }
    constexpr std::size_t kChunk = 1u << 20;
    std::vector<unsigned char> in(kChunk), out(e.method == 8 ? kChunk : 0);
    z_stream zs{};
    if (e.method == 8 && inflateInit2(&zs, -MAX_WBITS) != Z_OK) {
        *err = "zlib error";
        return false;
    }
    std::uint32_t crc = static_cast<std::uint32_t>(crc32(0, nullptr, 0));
    std::uint64_t left = e.csize, written = 0;
    bool ok = true, done = false;
    while (ok && !done) {
        const std::size_t n = static_cast<std::size_t>(std::min<std::uint64_t>(left, kChunk));
        if (n > 0 && !read_at(z, off, in.data(), n)) {
            *err = "could not read " + e.name;
            ok = false;
            break;
        }
        off += n;
        left -= n;
        if (e.method == 0) {
            crc = static_cast<std::uint32_t>(crc32(crc, in.data(), static_cast<uInt>(n)));
            written += n;
            if (n > 0 && !sink(in.data(), n)) ok = false;
            done = left == 0;
            continue;
        }
        zs.next_in = in.data();
        zs.avail_in = static_cast<uInt>(n);
        do {
            zs.next_out = out.data();
            zs.avail_out = static_cast<uInt>(out.size());
            const int r = inflate(&zs, Z_NO_FLUSH);
            if (r != Z_OK && r != Z_STREAM_END && !(r == Z_BUF_ERROR && n == 0)) {
                *err = "damaged data in " + e.name;
                ok = false;
                break;
            }
            const std::size_t got = out.size() - zs.avail_out;
            crc = static_cast<std::uint32_t>(crc32(crc, out.data(), static_cast<uInt>(got)));
            written += got;
            if (got > 0 && !sink(out.data(), got)) {
                ok = false;
                break;
            }
            if (r == Z_STREAM_END) done = true;
            if (r == Z_BUF_ERROR && n == 0) {
                *err = "truncated data in " + e.name;
                ok = false;
                break;
            }
        } while (!done && zs.avail_out == 0);
        if (ok && !done && left == 0 && zs.avail_in == 0 && n == 0) {
            *err = "truncated data in " + e.name;
            ok = false;
        }
    }
    if (e.method == 8) inflateEnd(&zs);
    if (ok && (written != e.usize || crc != e.crc)) {
        *err = "damaged data in " + e.name + " (size or CRC does not match)";
        ok = false;
    }
    return ok;
}

bool extract_to_file(const Zip &z, const Entry &e, const std::string &path, std::string *err) {
    std::FILE *f = std::fopen(path.c_str(), "wb");
    if (f == nullptr) {
        *err = "could not write " + path;
        return false;
    }
    bool write_ok = true;
    const bool ok = extract(z, e, [&](const unsigned char *p, std::size_t n) {
        write_ok = std::fwrite(p, 1, n, f) == n;
        return write_ok;
    }, err);
    const bool closed = std::fclose(f) == 0;
    if (ok && (!write_ok || !closed)) {
        *err = "could not write " + path + " (is the disk full?)";
        return false;
    }
    return ok;
}

// ---- finding the game files ----

struct Source {
    const Zip *zip = nullptr;
    const Entry *entry = nullptr;
};

struct Found {
    std::vector<std::unique_ptr<Zip>> zips;
    Source so;                              // Square Enix libMyGame.so
    Source cr_so;                           // Crunchyroll libMyGame.so (if found)
    std::string other_so;  // a libMyGame.so of another version, for the message
    std::string v7a_so;    // an APK holding only the 32-bit (armeabi-v7a) libMyGame.so, for the message
    std::map<std::string, Source> assets;  // name under assets/ -> where it is
    std::set<std::string> asset_zips;      // labels of the archives the assets come from
    int unpacked = 0;                      // APKs copied out of a bundle into the scratch folder
};

void scan(std::unique_ptr<Zip> owned, Found &found, int depth, const std::string &scratch) {
    const Zip *z = owned.get();
    found.zips.push_back(std::move(owned));
    // An expansion file (main.<version>.<package>.obb) is a zip of the assets, with or without the assets/ folder.
    const bool obb = ends_with(lower(z->label), ".obb");
    for (const Entry &e : z->entries) {
        if (e.name == kSoName) {
            if (e.crc == kSoCrc && e.usize == kSoSize) {
                found.so = Source{z, &e};  // Square Enix version
            } else if (e.crc == kCrSoCrc && e.usize == kCrSoSize) {
                found.cr_so = Source{z, &e};  // Crunchyroll version
            } else if (found.so.zip == nullptr && found.cr_so.zip == nullptr) {
                // Store only if we haven't found either valid version yet
                char buf[96];
                std::snprintf(buf, sizeof buf, " (%llu bytes, CRC %08x)", static_cast<unsigned long long>(e.usize),
                              static_cast<unsigned>(e.crc));
                found.other_so = z->label + buf;
            }
        } else if (e.name == "lib/armeabi-v7a/libMyGame.so") {
            found.v7a_so = z->label;
        } else if (e.name.rfind("assets/", 0) == 0 && e.name.back() != '/') {
            if (found.assets.emplace(e.name.substr(7), Source{z, &e}).second) found.asset_zips.insert(z->label);
        } else if (obb && e.name.back() != '/' && e.name.rfind("META-INF/", 0) != 0) {
            if (found.assets.emplace(e.name, Source{z, &e}).second) found.asset_zips.insert(z->label);
        } else if (depth == 0 && apk_name(e.name) &&
                   (e.name.find('/') == std::string::npos || ends_with(lower(e.name), ".obb"))) {
            // An APK inside a bundle (an .xapk keeps its .obb under Android/obb/): read in place when stored, else
            // copied out first.
            auto inner = std::make_unique<Zip>();
            inner->label = z->label + " > " + e.name;
            std::string err;
            std::uint64_t off = 0;
            if (e.method == 0 && data_offset(*z, e, &off)) {
                inner->file = z->file;
                inner->base = z->base + off;
                inner->size = e.usize;
                if (open_zip(*inner, &err)) scan(std::move(inner), found, depth + 1, scratch);
            } else if (!scratch.empty()) {
                std::error_code ec;
                fs::create_directories(fs::path(scratch), ec);
                const std::string tmp = scratch + "/bundle-" + std::to_string(found.unpacked++) + ".apk";
                std::string label = inner->label;
                if (extract_to_file(*z, e, tmp, &err) && open_zip_file(tmp, *inner, &err)) {
                    inner->label = label;
                    scan(std::move(inner), found, depth + 1, scratch);
                }
            }
        }
    }
}

std::vector<std::string> apk_files(const std::vector<std::string> &args) {
    std::vector<std::string> places(args);
    const std::string prog = program_dir();
    places.push_back(prog);
    places.push_back(prog + "/apk");
    places.push_back(prog + "/apks");
#if defined(__APPLE__)
    // The folder holding Lenneth Recomp.app (the program is in .app/Contents/MacOS).
    places.push_back(prog + "/../../..");
#endif
    if (const std::string u = user_data_dir(); !u.empty()) places.push_back(u);
    places.push_back(".");
    std::vector<std::string> files;
    std::set<std::string> seen;
    auto add = [&](const fs::path &p) {
        std::error_code ec;
        const fs::path c = fs::weakly_canonical(p, ec);
        const std::string key = (ec ? p : c).string();
        if (seen.insert(key).second) files.push_back(p.string());
    };
    for (const std::string &place : places) {
        if (is_file(place)) {
            if (apk_name(place)) add(fs::path(place));
            continue;
        }
        if (!is_dir(place)) continue;
        std::error_code ec;
        std::vector<fs::path> here;
        for (fs::directory_iterator it(fs::path(place), ec), end; !ec && it != end; it.increment(ec)) {
            std::error_code fec;
            if (it->is_regular_file(fec) && apk_name(it->path().filename().string())) here.push_back(it->path());
        }
        std::sort(here.begin(), here.end());
        for (const fs::path &p : here) add(p);
    }
    return files;
}

// ---- data image (matching/build_data_image.py) ----

struct Section {
    std::uint32_t type = 0;
    std::uint64_t addr = 0, offset = 0, size = 0;
    std::string name;
};

bool build_image(const std::vector<unsigned char> &elf, std::vector<unsigned char> *image,
                 std::vector<unsigned char> *relocs, std::string *err) {
    constexpr std::uint32_t kRela = 4, kNobits = 8, kDynsym = 11;
    constexpr std::uint32_t kAbs64 = 0x101, kGlobDat = 0x401, kJumpSlot = 0x402, kRelative = 0x403;
    const std::size_t n = elf.size();
    const unsigned char *d = elf.data();
    if (n < 64 || std::memcmp(d, "\x7f" "ELF", 4) != 0 || d[4] != 2 || d[5] != 1) {
        *err = "libMyGame.so is not a 64-bit ELF file";
        return false;
    }
    const std::uint64_t shoff = u64(d + 0x28);
    const std::uint16_t shentsize = u16(d + 0x3a), shnum = u16(d + 0x3c), shstrndx = u16(d + 0x3e);
    if (shentsize < 64 || shoff + static_cast<std::uint64_t>(shnum) * shentsize > n || shstrndx >= shnum) {
        *err = "bad ELF section table";
        return false;
    }
    std::vector<Section> secs(shnum);
    std::vector<std::uint32_t> name_off(shnum);
    for (std::size_t i = 0; i < shnum; ++i) {
        const unsigned char *h = d + shoff + i * shentsize;
        name_off[i] = u32(h);
        secs[i].type = u32(h + 4);
        secs[i].addr = u64(h + 16);
        secs[i].offset = u64(h + 24);
        secs[i].size = u64(h + 32);
    }
    const std::uint64_t names = secs[shstrndx].offset;
    for (std::size_t i = 0; i < shnum; ++i) {
        for (std::uint64_t p = names + name_off[i]; p < n && d[p] != 0; ++p) secs[i].name.push_back(static_cast<char>(d[p]));
    }
    const Section *text = nullptr, *dynsym = nullptr;
    for (const Section &s : secs) {
        if (s.name == ".text") text = &s;
        if (s.type == kDynsym && dynsym == nullptr) dynsym = &s;
    }
    if (text == nullptr || dynsym == nullptr) {
        *err = "libMyGame.so has no .text or .dynsym";
        return false;
    }
    const std::uint64_t lo = text->addr;
    std::uint64_t hi = lo;
    for (const Section &s : secs) {
        if (s.addr >= lo && s.addr != 0) hi = std::max(hi, s.addr + s.size);
    }
    if (hi - lo > (64u << 20)) {
        *err = "unexpected libMyGame.so layout";
        return false;
    }
    image->assign(static_cast<std::size_t>(hi - lo), 0);
    for (const Section &s : secs) {
        if (s.addr < lo || s.addr == 0 || s.type == kNobits || s.size == 0) continue;
        if (s.offset + s.size > n) {
            *err = "truncated libMyGame.so";
            return false;
        }
        std::memcpy(image->data() + (s.addr - lo), d + s.offset, static_cast<std::size_t>(s.size));
    }
    struct Sym {
        std::uint64_t value;
        bool defined;
    };
    std::vector<Sym> syms;
    for (std::uint64_t p = dynsym->offset; p + 24 <= dynsym->offset + dynsym->size && p + 24 <= n; p += 24) {
        syms.push_back(Sym{u64(d + p + 8), u16(d + p + 6) != 0});
    }
    const std::uint64_t text_end = text->addr + text->size;
    relocs->clear();
    for (const Section &s : secs) {
        if (s.type != kRela) continue;
        for (std::uint64_t p = s.offset; p + 24 <= s.offset + s.size && p + 24 <= n; p += 24) {
            const std::uint64_t r_offset = u64(d + p), r_info = u64(d + p + 8), addend = u64(d + p + 16);
            const std::uint32_t type = static_cast<std::uint32_t>(r_info & 0xffffffffu);
            if (r_offset < lo || r_offset + 8 > hi) continue;
            std::uint64_t value = 0;
            if (type == kRelative) {
                value = addend;
            } else if (type == kGlobDat || type == kJumpSlot || type == kAbs64) {
                const std::uint64_t sym = r_info >> 32;
                if (sym >= syms.size() || !syms[sym].defined) continue;
                value = syms[sym].value + addend;
            } else {
                continue;
            }
            const std::uint64_t at = r_offset - lo;
            for (int b = 0; b < 8; ++b) (*image)[static_cast<std::size_t>(at) + b] = static_cast<unsigned char>(value >> (8 * b));
            if (value >= lo && value < hi && !(value >= text->addr && value < text_end)) {
                for (int b = 0; b < 4; ++b) relocs->push_back(static_cast<unsigned char>(at >> (8 * b)));
            }
        }
    }
    return true;
}

bool write_file(const std::string &path, const std::vector<unsigned char> &bytes, std::string *err) {
    std::FILE *f = std::fopen(path.c_str(), "wb");
    bool ok = f != nullptr && std::fwrite(bytes.data(), 1, bytes.size(), f) == bytes.size();
    if (f != nullptr && std::fclose(f) != 0) ok = false;
    if (!ok) *err = "could not write " + path;
    return ok;
}

// A name under assets/ as a relative path, or empty when it would leave the folder.
std::string safe_name(const std::string &name) {
    if (name.empty() || name[0] == '/' || name.find('\\') != std::string::npos || name.find(':') != std::string::npos) {
        return std::string();
    }
    std::size_t start = 0;
    while (start <= name.size()) {
        const std::size_t end = std::min(name.find('/', start), name.size());
        const std::string part = name.substr(start, end - start);
        if (part.empty() || part == "." || part == "..") return std::string();
        start = end + 1;
    }
    return name;
}

bool import(const Found &found, const std::string &target, std::string *err) {
    const std::string staging = target + ".importing";
    std::error_code ec;
    // An earlier import is replaced; any other folder with something in it is left alone.
    if (is_dir(target) && !fs::is_empty(fs::path(target), ec) && !is_file(target + "/import.txt") &&
        !is_file(target + "/" + kImageName)) {
        *err = target + " already holds other files. Empty it, or choose another folder with VALKYRIE_DATA_DIR.";
        return false;
    }
    fs::remove_all(fs::path(staging), ec);
    fs::create_directories(fs::path(staging + "/assets"), ec);
    if (!is_dir(staging + "/assets")) {
        *err = "could not create " + staging;
        return false;
    }
    std::uint64_t total = 0;
    for (const auto &a : found.assets) total += a.second.entry->usize;
    const fs::space_info space = fs::space(fs::path(staging), ec);
    if (!ec && space.available < total + (64u << 20)) {
        *err = "not enough free disk space in " + target + ": the game data needs " + mb(total) + ", " +
               mb(space.available) + " is free";
        return false;
    }
    std::fprintf(stderr, "game data: importing %zu files (%s) into %s\n", found.assets.size(), mb(total).c_str(),
                 target.c_str());
    std::uint64_t done = 0;
    int shown = -1;
    for (const auto &a : found.assets) {
        const std::string rel = safe_name(a.first);
        if (rel.empty()) continue;
        const std::string path = staging + "/assets/" + rel;
        fs::create_directories(fs::path(path).parent_path(), ec);
        if (!extract_to_file(*a.second.zip, *a.second.entry, path, err)) return false;
        done += a.second.entry->usize;
        const int pct = total > 0 ? static_cast<int>(done * 100 / total) : 100;
        if (pct / 10 != shown / 10) {
            shown = pct;
            std::fprintf(stderr, "game data: %d%%\n", pct);
        }
    }
    const bool crunchyroll = found.so.zip == nullptr;
    const Source &so_source = crunchyroll ? found.cr_so : found.so;
    std::vector<unsigned char> so;
    so.reserve(static_cast<std::size_t>(so_source.entry->usize));
    if (!extract(*so_source.zip, *so_source.entry, [&](const unsigned char *p, std::size_t n) {
            so.insert(so.end(), p, p + n);
            return true;
        }, err)) {
        return false;
    }
    std::vector<unsigned char> image, relocs;
    if (!(crunchyroll ? build_image_from_crunchyroll(so, &image, &relocs, err) : build_image(so, &image, &relocs, err))) {
        return false;
    }
    if (!write_file(staging + "/" + kImageName, image, err) ||
        !write_file(staging + "/" + kImageName + ".relocs", relocs, err)) {
        return false;
    }
    std::string note = "Imported from:\n" + so_source.zip->label + "\n";
    for (const std::string &l : found.asset_zips) note += l + "\n";
    write_file(staging + "/import.txt", std::vector<unsigned char>(note.begin(), note.end()), err);

    fs::remove_all(fs::path(target), ec);
    fs::rename(fs::path(staging), fs::path(target), ec);
    if (ec) {
        *err = "could not rename " + staging + " to " + target + ": " + ec.message();
        return false;
    }
    std::fprintf(stderr, "game data: done\n");
    return true;
}

std::string needed_text() {
    return std::string("Lenneth Recomp needs your own copy of VALKYRIE PROFILE: LENNETH for Android "
                       "(Square Enix Google Play or Crunchyroll release). None of the game is included.\n\n"
                       "Copy the game's APK files from your device into this folder:\n  ") +
           program_dir() +
           "\n\nSupported:\n"
           "  • Square Enix: split_config.arm64_v8a.apk + split_assetPack.apk\n"
           "  • Crunchyroll: com.crunchyroll.gv.valkyrieprofilelenneth.game APK\n\n"
           "You can also use an .apks, .xapk or .apkm bundle. Then start Lenneth Recomp again; it copies "
           "the game data once (about 1 GB) and the APK files can be deleted afterwards.\n\nREADME.md explains how to get the files.";
}

}  // namespace

bool valkyrie_is_apk_arg(const std::string &arg) {
    if (arg.empty() || arg[0] == '-') return false;
    return (apk_name(arg) && is_file(arg)) || is_dir(arg);
}

const std::string &valkyrie_asset_root() {
    if (!g_resolved) resolve();
    return g_root;
}

const std::string &valkyrie_data_image_path() {
    if (!g_resolved) resolve();
    return g_image;
}

namespace {
std::string g_error;  // valkyrie_game_data_error
// Shows the error and keeps its first paragraph for the launcher.
void fail(const std::string &text) {
    g_error = text.substr(0, text.find("\n\n"));
    for (char &c : g_error) if (c == '\n') c = ' ';
    host_message_box(true, kTitle, text);
}
}  // namespace

const std::string &valkyrie_game_data_error() { return g_error; }

bool valkyrie_prepare_game_data(const std::vector<std::string> &apk_args) {
    g_error.clear();
    for (const std::string &a : apk_args) {
        if (!is_file(a) && !is_dir(a)) {
            fail("Cannot find " + fs::path(a).filename().string() + ": it may have been moved or renamed. Choose the APK files again.\n\n" +
                 needed_text());
            return false;
        }
    }
    if (apk_args.empty() && resolve()) {
        std::fprintf(stderr, "game data: %s\n", g_root.c_str());
        return true;
    }
    const std::string target = import_target();
    // Declared before `found`, so that the APKs in the folder are closed when it goes. It is apart from the import's own
    // folder, which Windows does not rename while a file in it is open.
    struct Scratch {
        std::string dir;
        ~Scratch() {
            std::error_code ec;
            fs::remove_all(fs::path(dir), ec);
        }
    } scratch{target + ".unpacking"};
    Found found;
    for (const std::string &file : apk_files(apk_args)) {
        auto z = std::make_unique<Zip>();
        std::string err;
        if (open_zip_file(file, *z, &err)) {
            scan(std::move(z), found, 0, scratch.dir);
        } else {
            std::fprintf(stderr, "game data: skipping %s: %s\n", file.c_str(), err.c_str());
        }
    }
    if ((found.so.zip == nullptr && found.cr_so.zip == nullptr) || found.assets.count("soundData.cpk") == 0) {
        if (!apk_args.empty() && resolve()) return true;  // the files given were not needed after all
        std::string text = needed_text();
        if (found.so.zip == nullptr && found.cr_so.zip == nullptr && !found.other_so.empty()) {
            text = "The libMyGame.so is from a different version of the game. Needed: Square Enix Google Play (11646736 bytes) "
                   "or Crunchyroll (15534208 bytes).\n\n" + text;
        } else if (found.so.zip != nullptr || found.cr_so.zip != nullptr) {
            const Source &so_src = found.so.zip != nullptr ? found.so : found.cr_so;
            text = "Found libMyGame.so in " + so_src.zip->label +
                   ", but not the game's assets (split_assetPack.apk).\n\n" + text;
        } else if (found.so.zip == nullptr && found.cr_so.zip == nullptr && !found.v7a_so.empty()) {
            text = fs::path(found.v7a_so).filename().string() + " holds only the 32-bit (armeabi-v7a) game. Lenneth Recomp needs the 64-bit "
                   "(arm64-v8a) libMyGame.so, from split_config.arm64_v8a.apk or a 64-bit APK.\n\n" + text;
        } else if (!found.assets.empty()) {
            text = "Found the game's assets, but not libMyGame.so (split_config.arm64_v8a.apk).\n\n" + text;
        }
        fail(text);
        return false;
    }

    std::uint64_t total = 0;
    for (const auto &a : found.assets) total += a.second.entry->usize;
    const Source &so_src = found.so.zip != nullptr ? found.so : found.cr_so;
    std::string sources = so_src.zip->label;
    for (const std::string &l : found.asset_zips) {
        if (l != so_src.zip->label) sources += "\n" + l;
    }
    if (!host_message_box(false, kTitle,
                          "Found your game files:\n" + sources + "\n\nLenneth Recomp will now copy the game data (" +
                              mb(total) + ") to:\n" + target +
                              "\n\nThis takes a minute or two, and only happens once. The game starts when it is done.",
                          true)) {
        return false;
    }
    std::string err;
    const bool ok = import(found, target, &err);
    if (!ok) {
        std::error_code ec;
        fs::remove_all(fs::path(target + ".importing"), ec);
        fail("The game data could not be imported: " + err);
        return false;
    }
    use(target + "/assets", target + "/" + kImageName);
    return true;
}
