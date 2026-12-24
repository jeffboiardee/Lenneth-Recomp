#include "native_port/ps1/ps1_sounds.h"

#include <sys/stat.h>

#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <unordered_set>

#include "native_port/audio/sound_mixer.h"
#include "native_port/lift/cpk_archive.h"
#include "native_port/lift/data_image.h"
#include "native_port/ps1/disc_image.h"
#include "native_port/src/vp_settings.h"

namespace valkyrie::ps1 {
namespace {

// ---- disc file table (VALKYRIE.BIN) --------------------------------------------------------------------------------

constexpr std::uint32_t kTableEntries = 5120;
constexpr std::uint32_t kTableBytes = 0x6400;  // 5120 u32 entries, then 5120 bytes

struct DiscFile {
    std::uint32_t lba = 0, sectors = 0;
};

int bcd(unsigned x) { return static_cast<int>((x >> 4) * 10 + (x & 15)); }

// Unscrambles the table as the boot executable does (SLUS_011.56 at 0x80011de4) and lists the files: entry i holds
// the absolute BCD MSF of file i (bytes 0..2) and the high byte of its size in sectors (byte 3); byte i of the byte
// array is the size's low byte. A zero entry is no file.
std::vector<DiscFile> read_file_table(DiscImage &disc, std::uint32_t bin_lba) {
    std::vector<unsigned char> raw;
    std::vector<DiscFile> files;
    if (!disc.read(bin_lba, (kTableBytes + 2047) / 2048, &raw)) return files;
    std::uint32_t k = 0x64283921u;
    files.resize(kTableEntries);
    for (std::uint32_t i = 0; i < kTableEntries; ++i) {
        std::uint32_t w;
        std::memcpy(&w, raw.data() + 4 * i, 4);
        w ^= k;
        k ^= k << 1;
        const unsigned lo = raw[0x5000 + i] ^ (k & 0xff);
        k = ~k ^ 0x64283921u;
        if (w == 0) continue;
        const int msf = (bcd(w & 0xff) * 60 + bcd((w >> 8) & 0xff)) * 75 + bcd((w >> 16) & 0xff);
        files[i].lba = static_cast<std::uint32_t>(msf - 150);
        files[i].sectors = ((w >> 24) << 8) | lo;
    }
    return files;
}

// ---- sound files ---------------------------------------------------------------------------------------------------

std::uint32_t u32le(const unsigned char *p) {
    return static_cast<std::uint32_t>(p[0]) | static_cast<std::uint32_t>(p[1]) << 8 |
           static_cast<std::uint32_t>(p[2]) << 16 | static_cast<std::uint32_t>(p[3]) << 24;
}

// The ADPCM data of a sound file: a header whose first word is the offset of a second part; that part holds the
// data offset (u16 at +4, from the part) and the data length (+0x1c). The data starts with the usual silent block.
bool adpcm_of(const std::vector<unsigned char> &file, std::size_t *offset, std::size_t *length) {
    if (file.size() < 0x40) return false;
    const std::uint32_t part = u32le(file.data());
    if (part + 0x20 > file.size()) return false;
    const std::size_t off = part + (file[part + 4] | file[part + 5] << 8);
    const std::size_t len = u32le(file.data() + part + 0x1c);
    if (off + 16 > file.size()) return false;
    for (int i = 0; i < 16; ++i) {
        if (file[off + i] != 0) return false;
    }
    *offset = off;
    *length = std::min(len, file.size() - off);
    return *length >= 32;
}

// ---- cache ---------------------------------------------------------------------------------------------------------

constexpr char kMagic[8] = {'V', 'P', 'S', '1', 'S', 'N', 'D', '1'};

std::uint64_t fnv1a(const unsigned char *p, std::size_t n) {
    std::uint64_t h = 1469598103934665603ull;
    for (std::size_t i = 0; i < n; ++i) {
        h ^= p[i];
        h *= 1099511628211ull;
    }
    return h ^ n;
}

struct Cached {
    std::uint32_t offset, size;
};

std::mutex g_mu;
std::vector<unsigned char> g_blob;
std::unordered_map<std::uint64_t, Cached> g_index;
bool g_enabled = true;

// ---- comparison with the HCA ---------------------------------------------------------------------------------------

std::vector<float> envelope(const std::vector<float> &x, std::size_t from, std::size_t n, std::size_t block) {
    std::vector<float> e;
    for (std::size_t i = from; i + block <= from + n && i + block <= x.size(); i += block) {
        double s = 0;
        for (std::size_t j = 0; j < block; ++j) s += double(x[i + j]) * x[i + j];
        e.push_back(static_cast<float>(std::sqrt(s / block)));
    }
    return e;
}

double correlation(const std::vector<float> &a, const std::vector<float> &b) {
    const std::size_t n = std::min(a.size(), b.size());
    if (n < 3) return 0;
    double ma = 0, mb = 0;
    for (std::size_t i = 0; i < n; ++i) ma += a[i], mb += b[i];
    ma /= n;
    mb /= n;
    double num = 0, da = 0, db = 0;
    for (std::size_t i = 0; i < n; ++i) {
        num += (a[i] - ma) * (b[i] - mb);
        da += (a[i] - ma) * (a[i] - ma);
        db += (b[i] - mb) * (b[i] - mb);
    }
    return da > 0 && db > 0 ? num / std::sqrt(da * db) : (da == 0 && db == 0 ? 1 : 0);
}

double rms(const std::vector<float> &x, std::size_t from, std::size_t n) {
    double s = 0;
    std::size_t c = 0;
    for (std::size_t i = from; i < from + n && i < x.size(); ++i, ++c) s += double(x[i]) * x[i];
    return c > 0 ? std::sqrt(s / c) : 0;
}

// Zero crossings per sample: a rough measure of brightness, to catch a sound pitched differently from its HCA.
double crossing_rate(const std::vector<float> &x, std::size_t from, std::size_t n) {
    std::size_t c = 0, total = 0;
    for (std::size_t i = from + 1; i < from + n && i < x.size(); ++i, ++total) c += (x[i - 1] < 0) != (x[i] < 0);
    return total > 0 ? double(c) / total : 0;
}

// True when the PS1 rendering is the HCA's sound: the loudness envelopes follow each other (best of small shifts),
// with similar level and brightness.
bool same_sound(const std::vector<float> &ps1, const std::vector<float> &hca) {
    const std::size_t n = std::min(ps1.size(), hca.size());
    if (n < 256) return false;
    const std::size_t block = std::clamp<std::size_t>(n / 32, 64, 512);
    double best = -2;
    std::size_t best_lag = 0;
    const auto e = envelope(ps1, 0, n, block);
    for (std::size_t lag = 0; lag <= 1024 && lag < n / 2; lag += 16) {
        const double c = correlation(e, envelope(hca, lag, n - lag, block));
        if (c > best) best = c, best_lag = lag;
    }
    const double level = rms(hca, best_lag, n - best_lag) / std::max(rms(ps1, 0, n), 1e-6);
    const double zr = crossing_rate(ps1, 0, n), zh = crossing_rate(hca, best_lag, n - best_lag);
    const double bright = zr > 1e-4 ? zh / zr : 1.0;
    return best > 0.9 && level > 0.5 && level < 2.0 && bright > 0.7 && bright < 1.4;
}

// Log band energies of x[from .. from + n) over 0 .. top Hz, `bands` equal bands (radix-2 FFT of the largest power of
// two that fits, at most 65536 samples).
std::vector<double> band_spectrum(const std::vector<float> &x, std::size_t from, std::size_t n, double rate, double top,
                                  int bands) {
    std::size_t m = 1;
    while (m * 2 <= n && m * 2 <= 65536) m *= 2;
    std::vector<std::complex<double>> a(m);
    for (std::size_t i = 0; i < m; ++i) a[i] = from + i < x.size() ? x[from + i] : 0.0f;
    for (std::size_t i = 1, j = 0; i < m; ++i) {  // bit reversal
        std::size_t bit = m >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (std::size_t len = 2; len <= m; len <<= 1) {
        const std::complex<double> w = std::polar(1.0, -2 * M_PI / double(len));
        for (std::size_t i = 0; i < m; i += len) {
            std::complex<double> u(1, 0);
            for (std::size_t k = 0; k < len / 2; ++k, u *= w) {
                const std::complex<double> t = a[i + k + len / 2] * u;
                a[i + k + len / 2] = a[i + k] - t;
                a[i + k] += t;
            }
        }
    }
    std::vector<double> e(static_cast<std::size_t>(bands), 0.0);
    for (std::size_t k = 0; k <= m / 2; ++k) {
        const double f = double(k) * rate / double(m);
        const int b = static_cast<int>(f / top * bands);
        if (b >= 0 && b < bands) e[static_cast<std::size_t>(b)] += std::norm(a[k]);
    }
    for (double &v : e) v = std::log10(v + 1e-9);
    return e;
}

// For sounds located by content (kExtraSounds): the band spectra up to 5 kHz (or Nyquist) agree, best of small shifts.
// The envelope test alone can be fooled by a different sound with a similar shape; pairs from the game's own file
// table all score >= 0.994 here.
bool same_spectrum(const std::vector<float> &ps1, const std::vector<float> &hca, int rate) {
    const std::size_t n = std::min(ps1.size(), hca.size());
    if (n < 512 || rate <= 0) return false;
    const double top = std::min(5000.0, rate / 2.0);
    const auto p = band_spectrum(ps1, 0, n, rate, top, 24);
    double best = -2;
    for (std::size_t lag = 0; lag <= 1024 && lag + 512 <= n; lag += 32) {
        const auto h = band_spectrum(hca, lag, n - lag, rate, top, 24);
        std::vector<float> a(p.begin(), p.end()), b(h.begin(), h.end());
        best = std::max(best, correlation(a, b));
    }
    return best >= 0.98;
}

// Reads a cache file: VPS1SND1, u32 count, count x {u64 key, u32 offset, u32 size}, then the ADPCM data.
bool read_cache_file(const std::string &path, std::vector<std::pair<std::uint64_t, Cached>> *entries,
                     std::vector<unsigned char> *blob) {
    std::FILE *f = std::fopen(path.c_str(), "rb");
    if (f == nullptr) return false;
    char magic[8] = {};
    std::uint32_t count = 0;
    bool ok = std::fread(magic, 1, 8, f) == 8 && std::memcmp(magic, kMagic, 8) == 0 && std::fread(&count, 4, 1, f) == 1 &&
              count < 100000;
    entries->assign(ok ? count : 0, {});
    for (auto &[key, c] : *entries) {
        ok = ok && std::fread(&key, 8, 1, f) == 1 && std::fread(&c.offset, 4, 1, f) == 1 &&
             std::fread(&c.size, 4, 1, f) == 1;
    }
    if (ok) {
        const long start = std::ftell(f);
        std::fseek(f, 0, SEEK_END);
        const long end = std::ftell(f);
        std::fseek(f, start, SEEK_SET);
        blob->resize(static_cast<std::size_t>(end - start));
        ok = std::fread(blob->data(), 1, blob->size(), f) == blob->size();
    }
    std::fclose(f);
    return ok;
}

std::string save_dir() {
    std::string dir;
    if (const char *env = std::getenv("VALKYRIE_SAVE_DIR"); env != nullptr && *env != '\0') {
        dir = env;
    } else if (const char *home = std::getenv("HOME"); home != nullptr && *home != '\0') {
#if defined(__APPLE__)
        dir = std::string(home) + "/Library/Application Support/ValkyrieProfileRecomp";
#else
        dir = std::string(home) + "/.local/share/ValkyrieProfileRecomp";
#endif
    } else {
        dir = "./save";
    }
    ::mkdir(dir.c_str(), 0755);
    return dir;
}

}  // namespace

void decode_adpcm(const unsigned char *data, std::size_t size, unsigned samples, std::vector<float> *out,
                  std::size_t *used) {
    static const int kFilter[5][2] = {{0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60}};
    out->clear();
    out->reserve(samples);
    int s1 = 0, s2 = 0;
    std::size_t o = 0, loop = 0, end = 0;
    while (out->size() < samples && o + 16 <= size) {
        end = std::max(end, o + 16);
        const unsigned sf = data[o], flags = data[o + 1];
        if (flags & 4) loop = o;
        const int shift = std::min<int>(sf & 15, 12);
        const int f = std::min<int>(sf >> 4, 4);
        for (int i = 0; i < 28 && out->size() < samples; ++i) {
            const int nibble = (data[o + 2 + i / 2] >> ((i & 1) * 4)) & 15;
            int v = static_cast<std::int16_t>(nibble << 12) >> shift;
            v += (s1 * kFilter[f][0] + s2 * kFilter[f][1] + 32) >> 6;
            v = std::clamp(v, -32768, 32767);
            out->push_back(v / 32768.0f);
            s2 = s1;
            s1 = v;
        }
        if (flags & 1) {
            if (!(flags & 2)) break;  // end without repeat: the voice stops
            o = loop;
            continue;
        }
        o += 16;
    }
    out->resize(samples, 0.0f);
    if (used != nullptr) *used = end;
}

namespace {
// {soundData.cpk ID, VALKYRIE.BIN file number, byte offset of the ADPCM in the file, its length in bytes}.
struct ExtraSound {
    std::int32_t id, file_no;
    long offset;
    std::size_t size;
};
constexpr ExtraSound kExtraSounds[] = {
#include "native_port/ps1/ps1_extra_sounds.inc"
};
}  // namespace

std::string default_cache_path() { return save_dir() + "/ps1_sounds.bin"; }

ImportStats import_sounds(const std::vector<std::string> &images, const std::string &sound_cpk,
                          const std::string &cache_path, const std::function<void(const std::string &)> &log) {
    ImportStats st;
    // Each disc's files; a file is read from the first disc that has it (both discs hold identical copies).
    struct Disc {
        std::unique_ptr<DiscImage> image;
        std::vector<DiscFile> files;
    };
    std::vector<Disc> discs;
    for (const std::string &path : images) {
        Disc d;
        d.image = std::make_unique<DiscImage>();
        if (!d.image->open(path)) {
            log(path + ": " + d.image->error());
            continue;
        }
        std::uint32_t lba = 0, size = 0;
        if (!d.image->find_file("VALKYRIE.BIN", &lba, &size)) {
            log(path + ": not a Valkyrie Profile disc (no VALKYRIE.BIN)");
            continue;
        }
        d.files = read_file_table(*d.image, lba);
        const auto n = std::count_if(d.files.begin(), d.files.end(), [](const DiscFile &f) { return f.sectors; });
        if (n < 1000) {
            log(path + ": VALKYRIE.BIN's file table does not read as expected");
            continue;
        }
        log(path + ": " + std::to_string(n) + " files");
        discs.push_back(std::move(d));
    }
    if (discs.empty()) {
        st.error = "no usable Valkyrie Profile disc image";
        return st;
    }
    valkyrie::cpk::Archive cpk;
    if (!cpk.open(sound_cpk)) {
        st.error = "cannot open " + sound_cpk;
        return st;
    }

    // CCD::fileNoToSoundCpkIdx's table: {PS1 file number, soundData.cpk ID} pairs (8888 / 9999 are markers).
    constexpr std::size_t kPairs = 0x9c7;
    constexpr unsigned long kPairTable = 0x8f6e78UL;
    std::vector<unsigned char> blob;
    std::vector<std::pair<std::uint64_t, Cached>> index;
    std::unordered_map<std::int32_t, bool> seen_ids;
    std::unordered_set<std::uint64_t> stored_keys;
    // One sound: PS1 file `file_no` against soundData.cpk `id`. The ADPCM is where the file's header says (at = -1), or
    // `at` bytes in, `size` bytes long (kExtraSounds).
    auto import_one = [&](std::int32_t id, std::int32_t file_no, long at, std::size_t size) {
        if (file_no < 0 || file_no >= static_cast<std::int32_t>(kTableEntries) || seen_ids[id]) return;
        ++st.pairs;
        DiscImage *image = nullptr;
        DiscFile where;
        for (Disc &d : discs) {
            if (d.files[file_no].sectors != 0) {
                image = d.image.get();
                where = d.files[file_no];
                break;
            }
        }
        if (image == nullptr) return;
        ++st.found;
        const valkyrie::cpk::Entry *entry = cpk.find_by_id(static_cast<std::uint32_t>(id));
        if (entry == nullptr) return;
        const std::vector<unsigned char> hca = cpk.read(*entry);
        // Several IDs can hold the same HCA file (a voice line used twice): the copy already imported covers them.
        const std::uint64_t key = fnv1a(hca.data(), hca.size());
        if (stored_keys.count(key) != 0) {
            seen_ids[id] = true;
            ++st.replaced;
            return;
        }
        std::vector<float> ref;
        int rate = 0;
        std::vector<unsigned char> file;
        std::size_t off = 0, len = 0;
        bool located = false;
        if (valkyrie::audio::decode_hca_mono(hca.data(), hca.size(), &ref, &rate) &&
            image->read(where.lba, where.sectors, &file)) {
            if (at < 0) {
                located = adpcm_of(file, &off, &len);
            } else if (static_cast<std::size_t>(at) < file.size()) {
                off = static_cast<std::size_t>(at);
                len = std::min(size, file.size() - off);
                located = true;
            }
        }
        if (!located) {
            ++st.rejected;
            return;
        }
        std::vector<float> ps1;
        std::size_t used = 0;
        decode_adpcm(file.data() + off, len, static_cast<unsigned>(ref.size()), &ps1, &used);
        len = used;  // only the blocks the HCA's length reaches are kept
        if (!same_sound(ps1, ref) || (at >= 0 && !same_spectrum(ps1, ref, rate))) {
            ++st.rejected;
            return;
        }
        seen_ids[id] = true;
        stored_keys.insert(key);
        index.push_back({key,
                         Cached{static_cast<std::uint32_t>(blob.size()), static_cast<std::uint32_t>(len)}});
        blob.insert(blob.end(), file.begin() + static_cast<long>(off), file.begin() + static_cast<long>(off + len));
        ++st.replaced;
        if (st.replaced % 250 == 0) log(std::to_string(st.replaced) + " sounds so far");
    };
    for (std::size_t i = 0; i < kPairs; ++i) {
        std::int32_t pair[2];
        std::memcpy(pair, &LIFT_DATA_AT(kPairTable + i * 8), sizeof pair);
        if (pair[1] == 8888 || pair[1] == 9999) continue;
        import_one(pair[1], pair[0], -1, 0);  // several file numbers may name one sound: the first that matches wins
    }
    // Sounds the game reaches by voice / SE number rather than through the file table, and table sounds whose file
    // holds several samples: found on the discs by matching against the HCA (matching/ps1_disc/unpaired.py).
    for (const ExtraSound &x : kExtraSounds) import_one(x.id, x.file_no, x.offset, x.size);

    // Sounds imported before (e.g. from the other disc) and not imported again now are kept.
    {
        std::vector<std::pair<std::uint64_t, Cached>> old_index;
        std::vector<unsigned char> old_blob;
        if (read_cache_file(cache_path, &old_index, &old_blob)) {
            std::unordered_map<std::uint64_t, bool> have;
            for (const auto &e : index) have[e.first] = true;
            int kept = 0;
            for (const auto &[key, c] : old_index) {
                if (have[key] || static_cast<std::size_t>(c.offset) + c.size > old_blob.size()) continue;
                index.push_back({key, Cached{static_cast<std::uint32_t>(blob.size()), c.size}});
                blob.insert(blob.end(), old_blob.begin() + c.offset, old_blob.begin() + c.offset + c.size);
                have[key] = true;
                ++kept;
            }
            if (kept > 0) log(std::to_string(kept) + " sounds kept from the earlier import");
        }
    }

    // VPS1SND1, u32 count, count x {u64 key, u32 offset, u32 size}, then the ADPCM data.
    const std::string tmp = cache_path + ".tmp";
    std::FILE *f = std::fopen(tmp.c_str(), "wb");
    if (f == nullptr) {
        st.error = "cannot write " + tmp;
        return st;
    }
    const std::uint32_t count = static_cast<std::uint32_t>(index.size());
    bool ok = std::fwrite(kMagic, 1, 8, f) == 8 && std::fwrite(&count, 4, 1, f) == 1;
    for (const auto &[key, c] : index) {
        ok = ok && std::fwrite(&key, 8, 1, f) == 1 && std::fwrite(&c.offset, 4, 1, f) == 1 &&
             std::fwrite(&c.size, 4, 1, f) == 1;
    }
    ok = ok && std::fwrite(blob.data(), 1, blob.size(), f) == blob.size();
    ok = std::fclose(f) == 0 && ok;
    if (!ok || std::rename(tmp.c_str(), cache_path.c_str()) != 0) {
        std::remove(tmp.c_str());
        st.error = "cannot write " + cache_path;
    }
    return st;
}

int load_cache(const std::string &path) {
    std::vector<std::pair<std::uint64_t, Cached>> entries;
    std::vector<unsigned char> blob;
    const bool disabled = [] {
        const char *env = std::getenv("VALKYRIE_PS1_SOUNDS");
        return env != nullptr && std::strcmp(env, "0") == 0;
    }();
    const bool ok = !disabled && read_cache_file(path, &entries, &blob);
    std::lock_guard<std::mutex> lock(g_mu);
    g_blob.clear();
    g_index.clear();
    if (!ok) return 0;
    g_blob = std::move(blob);
    for (const auto &[key, c] : entries) {
        if (static_cast<std::size_t>(c.offset) + c.size <= g_blob.size()) g_index[key] = c;
    }
    return static_cast<int>(g_index.size());
}

int cached_count() {
    std::lock_guard<std::mutex> lock(g_mu);
    return static_cast<int>(g_index.size());
}

bool toggle_enabled() {
    std::lock_guard<std::mutex> lock(g_mu);
    g_enabled = !g_enabled;
    return g_enabled;
}

bool render_replacement(const unsigned char *hca, std::size_t size, unsigned samples, std::vector<float> *out) {
    bool on = true;  // [audio] ps1_sound_effects = false: the remaster's sounds
    vp_settings_bool("audio.ps1_sound_effects", &on);
    std::lock_guard<std::mutex> lock(g_mu);
    if (!on || !g_enabled || g_index.empty()) return false;
    const auto it = g_index.find(fnv1a(hca, size));
    if (it == g_index.end()) return false;
    decode_adpcm(g_blob.data() + it->second.offset, it->second.size, samples, out);
    return true;
}

}  // namespace valkyrie::ps1
