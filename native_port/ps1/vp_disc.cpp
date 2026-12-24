#include "native_port/ps1/vp_disc.h"

#include <cstring>

namespace valkyrie::ps1 {
namespace {

int bcd(unsigned x) { return static_cast<int>((x >> 4) * 10 + (x & 15)); }

struct KnownExe {
    const char *name;
    Region region;
    int disc;
};
constexpr KnownExe kExes[] = {
    {"SLUS_011.56", Region::kUS, 1},
    {"SLUS_011.79", Region::kUS, 2},
    {"SLPM_863.79", Region::kJapan, 1},
    {"SLPM_863.80", Region::kJapan, 2},
};

}  // namespace

bool VpDisc::open(const std::string &path) {
    if (!image_.open(path)) {
        error_ = image_.error();
        return false;
    }
    std::uint32_t lba = 0, size = 0;
    for (const KnownExe &k : kExes) {
        if (image_.find_file(k.name, &lba, &size)) {
            region_ = k.region;
            disc_ = k.disc;
            exe_name_ = k.name;
            break;
        }
    }
    if (region_ == Region::kUnknown) {
        error_ = "not a Valkyrie Profile disc (no SLUS-01156 / 01179 or SLPM-86379 / 86380 boot file)";
        return false;
    }
    std::vector<unsigned char> exe;
    if (!image_.read(lba, (size + 2047) / 2048, &exe) || size < 0x800) {
        error_ = "cannot read the boot executable";
        return false;
    }
    exe.resize(size);
    exe_ = std::move(exe);
    if (!image_.find_file("VALKYRIE.BIN", &vb_lba_, &size)) {
        error_ = "VALKYRIE.BIN not found on the disc";
        return false;
    }
    // The file table: 5120 u32 entries then 5120 bytes, scrambled (unscrambled as the boot executable does, SLUS_011.56
    // at 0x80011de4). Entry i: absolute BCD MSF of file i (bytes 0..2), high byte of its size in sectors (byte 3); byte
    // i of the byte array is the size's low byte.
    constexpr std::uint32_t kEntries = 5120, kBytes = 0x6400;
    std::vector<unsigned char> raw;
    if (!image_.read(vb_lba_, (kBytes + 2047) / 2048, &raw)) {
        error_ = "cannot read VALKYRIE.BIN's file table";
        return false;
    }
    toc_.assign(kEntries, Entry{});
    std::uint32_t k = 0x64283921u;
    for (std::uint32_t i = 0; i < kEntries; ++i) {
        std::uint32_t w;
        std::memcpy(&w, raw.data() + 4 * i, 4);
        w ^= k;
        k ^= k << 1;
        const unsigned lo = raw[0x5000 + i] ^ (k & 0xff);
        k = ~k ^ 0x64283921u;
        if (w == 0) continue;
        const int msf = (bcd(w & 0xff) * 60 + bcd((w >> 8) & 0xff)) * 75 + bcd((w >> 16) & 0xff);
        toc_[i].lba = static_cast<std::uint32_t>(msf - 150);
        toc_[i].sectors = ((w >> 24) << 8) | lo;
    }
    return true;
}

bool VpDisc::sectors(std::uint32_t lba, std::uint32_t count, std::vector<unsigned char> *out) {
    return image_.read(lba, count, out);
}

bool VpDisc::file(int n, std::vector<unsigned char> *out) {
    if (n < 0 || n >= static_cast<int>(toc_.size()) || toc_[n].sectors == 0) return false;
    return image_.read(toc_[n].lba, toc_[n].sectors, out);
}

std::vector<unsigned char> slz_decode(const unsigned char *h, std::size_t size) {
    std::vector<unsigned char> out;
    if (size < 16 || std::memcmp(h, "SLZ", 3) != 0) return out;
    const int kind = h[3];
    std::uint32_t unpacked;
    std::memcpy(&unpacked, h + 8, 4);
    out.reserve(unpacked);
    std::size_t s = 16;
    unsigned flags = 0;
    int count = 0;
    while (out.size() < unpacked) {
        if (count == 0) {
            if (s >= size) break;
            flags = h[s++];
            count = 8;
        }
        --count;
        const bool literal = flags & 1;
        flags >>= 1;
        if (literal) {
            if (s >= size) break;
            out.push_back(h[s++]);
            continue;
        }
        if (s + 1 >= size) break;
        const unsigned b0 = h[s], b1 = h[s + 1];
        s += 2;
        const unsigned dist = b0 | (b1 & 15) << 8;
        const unsigned len = (b1 >> 4) + 3;
        if (kind == 2 && (b1 >> 4) == 15) {  // a fill
            unsigned n, v;
            if (dist < 0x100) {
                if (s >= size) break;
                n = dist + 0x13;
                v = h[s++];
            } else {
                n = (dist >> 8) + 3;
                v = dist & 0xff;
            }
            out.insert(out.end(), n, static_cast<unsigned char>(v));
            continue;
        }
        if (dist == 0 || dist > out.size()) break;
        for (unsigned i = 0; i < len; ++i) out.push_back(out[out.size() - dist]);
    }
    if (out.size() > unpacked) out.resize(unpacked);
    return out;
}

}  // namespace valkyrie::ps1
