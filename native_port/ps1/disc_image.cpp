#include "native_port/ps1/disc_image.h"

#include <dirent.h>

#include <algorithm>
#include <cctype>
#include <cstring>

namespace valkyrie::ps1 {
namespace {

std::string lower(std::string s) {
    for (char &c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

bool ends_with(const std::string &s, const std::string &suffix) {
    return s.size() >= suffix.size() && lower(s.substr(s.size() - suffix.size())) == suffix;
}

std::string dir_of(const std::string &path) {
    const auto slash = path.find_last_of('/');
    return slash == std::string::npos ? std::string(".") : path.substr(0, slash);
}

// The file a cue sheet names, looked up next to the sheet: cue sheets often carry the path of the machine that made
// them (e.g. "C:\\RIPS\\GAME.BIN"), so only the name is kept, matched without regard to case; failing that, the
// only .bin in the folder.
std::string cue_track_file(const std::string &cue_path, std::string *error) {
    std::FILE *f = std::fopen(cue_path.c_str(), "rb");
    if (f == nullptr) {
        *error = "cannot open the cue sheet";
        return {};
    }
    std::string named;
    char line[1024];
    while (std::fgets(line, sizeof line, f) != nullptr) {
        const char *p = line;
        while (*p == ' ' || *p == '\t') ++p;
        if (std::strncmp(p, "FILE", 4) != 0) continue;
        const char *q1 = std::strchr(p, '"');
        const char *q2 = q1 != nullptr ? std::strchr(q1 + 1, '"') : nullptr;
        if (q1 != nullptr && q2 != nullptr) named.assign(q1 + 1, q2);
        break;
    }
    std::fclose(f);
    const auto sep = named.find_last_of("/\\");
    const std::string base = sep == std::string::npos ? named : named.substr(sep + 1);
    const std::string dir = dir_of(cue_path);
    std::string only_bin;
    int bins = 0;
    if (DIR *d = opendir(dir.c_str())) {
        while (dirent *e = readdir(d)) {
            const std::string n = e->d_name;
            if (!base.empty() && lower(n) == lower(base)) {
                closedir(d);
                return dir + "/" + n;
            }
            if (ends_with(n, ".bin")) {
                ++bins;
                only_bin = n;
            }
        }
        closedir(d);
    }
    if (bins == 1) return dir + "/" + only_bin;
    *error = "the cue sheet's track file (" + (base.empty() ? std::string("none named") : base) + ") was not found";
    return {};
}

constexpr unsigned char kSync[12] = {0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00};

}  // namespace

DiscImage::~DiscImage() {
    if (file_ != nullptr) std::fclose(file_);
}

bool DiscImage::open(const std::string &path) {
    if (ends_with(path, ".chd")) {
        error_ = "CHD images are not supported yet (convert with: chdman extractcd -i game.chd -o game.cue)";
        return false;
    }
    if (ends_with(path, ".cue")) {
        const std::string track = cue_track_file(path, &error_);
        return !track.empty() && open_track(track);
    }
    return open_track(path);
}

bool DiscImage::open_track(const std::string &path) {
    file_ = std::fopen(path.c_str(), "rb");
    if (file_ == nullptr) {
        error_ = "cannot open " + path;
        return false;
    }
    // Raw sectors begin with the 12-byte sync pattern; the mode byte (offset 15) places the user data.
    unsigned char head[16] = {};
    if (std::fread(head, 1, sizeof head, file_) == sizeof head && std::memcmp(head, kSync, sizeof kSync) == 0) {
        sector_size_ = 2352;
        data_offset_ = head[15] == 1 ? 16 : 24;
    } else {
        sector_size_ = 2048;
        data_offset_ = 0;
    }
    std::vector<unsigned char> pvd;
    if (!read(16, 1, &pvd) || std::memcmp(pvd.data() + 1, "CD001", 5) != 0) {
        error_ = "not a CD image (no ISO9660 volume descriptor)";
        return false;
    }
    return true;
}

bool DiscImage::read(std::uint32_t lba, std::uint32_t count, std::vector<unsigned char> *out) {
    out->assign(static_cast<std::size_t>(count) * 2048, 0);
    std::vector<unsigned char> raw(sector_size_);
    for (std::uint32_t i = 0; i < count; ++i) {
        const long long pos = static_cast<long long>(lba + i) * sector_size_;
        if (fseeko(file_, pos, SEEK_SET) != 0 || std::fread(raw.data(), 1, sector_size_, file_) != sector_size_) {
            return false;
        }
        std::memcpy(out->data() + static_cast<std::size_t>(i) * 2048, raw.data() + data_offset_, 2048);
    }
    return true;
}

bool DiscImage::find_file(const std::string &name, std::uint32_t *lba, std::uint32_t *size) {
    std::vector<unsigned char> pvd;
    if (!read(16, 1, &pvd)) return false;
    const unsigned char *root = pvd.data() + 156;
    auto u32 = [](const unsigned char *p) {
        return static_cast<std::uint32_t>(p[0]) | static_cast<std::uint32_t>(p[1]) << 8 |
               static_cast<std::uint32_t>(p[2]) << 16 | static_cast<std::uint32_t>(p[3]) << 24;
    };
    const std::uint32_t dir_lba = u32(root + 2), dir_size = u32(root + 10);
    std::vector<unsigned char> dir;
    if (!read(dir_lba, (dir_size + 2047) / 2048, &dir)) return false;
    const std::string want = lower(name);
    for (std::size_t p = 0; p < dir.size();) {
        const unsigned len = dir[p];
        if (len == 0) {  // records do not cross sectors: skip to the next one
            p = (p / 2048 + 1) * 2048;
            continue;
        }
        if (p + 33 > dir.size()) break;
        const unsigned name_len = dir[p + 32];
        std::string n(reinterpret_cast<const char *>(dir.data() + p + 33),
                      std::min<std::size_t>(name_len, dir.size() - p - 33));
        if (const auto semi = n.find(';'); semi != std::string::npos) n.resize(semi);
        if (lower(n) == want) {
            *lba = u32(dir.data() + p + 2);
            *size = u32(dir.data() + p + 10);
            return true;
        }
        p += len;
    }
    return false;
}

}  // namespace valkyrie::ps1
