// Checks the hand-ported png_icc_set_sRGB against a synthetic profile and a matching entry in the fake data image.
// The checksums come from the real zlib, so the port's adler/crc comparisons are exercised for real.

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include <zlib.h>

#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

extern "C" void lift_c_png_icc_set_sRGB(void *png, void *info, const unsigned char *profile, unsigned long adler)
    LIFT_C_LABEL("png_icc_set_sRGB");

// Matches LIFT_DATA_IMAGE_LO in native_port/lift/data_image.h. The sRGB table sits at vaddr 0x965450.
static const std::uintptr_t kImageLo = 0x2d8820;
static const std::uintptr_t kTableVaddr = 0x965450;
static const std::size_t kEntrySize = 0x20;
static unsigned char g_image[0x900000];
unsigned char *lift_data_base = g_image;

static std::vector<std::string> g_reports;
static std::vector<int> g_report_levels;
static bool g_srgb_set = false;
static std::uint32_t g_srgb_intent = 0xffffffff;

extern "C" {
void png_chunk_report(void *, const char *msg, int level) {
    g_reports.emplace_back(msg);
    g_report_levels.push_back(level);
}
void png_colorspace_set_sRGB(void *, void *, std::uint32_t intent) {
    g_srgb_set = true;
    g_srgb_intent = intent;
}
}

static int failures = 0;

static void check(bool ok, const char *what) {
    if (!ok) {
        std::printf("FAIL: %s\n", what);
        ++failures;
    }
}

static void put_be32(unsigned char *p, std::uint32_t v) {
    p[0] = v >> 24;
    p[1] = v >> 16;
    p[2] = v >> 8;
    p[3] = v;
}

static std::uint32_t get_be32(const unsigned char *p) {
    return (std::uint32_t(p[0]) << 24) | (std::uint32_t(p[1]) << 16) | (std::uint32_t(p[2]) << 8) | p[3];
}

// Builds a 132-byte profile with an ID at 0x54 and a perceptual intent at 0x40.
static void make_profile(unsigned char *profile, std::uint32_t intent) {
    std::memset(profile, 0x5a, 132);
    put_be32(profile, 132);
    put_be32(profile + 0x40, intent);
    put_be32(profile + 0x54, 0x11223344);
    put_be32(profile + 0x58, 0x55667788);
    put_be32(profile + 0x5c, 0x99aabbcc);
    put_be32(profile + 0x60, 0xddeeff00);
}

struct EntryFields {
    std::uint32_t adler;
    std::uint32_t crc;
    std::uint32_t length;
    std::uint16_t intent;
    unsigned char have_md5;
    unsigned char is_broken;
};

// Writes table entry 0 to match the profile's ID and the given checksums and flags.
static void write_entry0(const unsigned char *profile, const EntryFields &f) {
    unsigned char *e = g_image + (kTableVaddr - kImageLo);
    for (int w = 0; w < 4; ++w) {
        std::uint32_t word = get_be32(profile + 0x54 + 4 * w);
        std::memcpy(e + 0xc + 4 * w, &word, 4);
    }
    std::memcpy(e + 0x0, &f.adler, 4);
    std::memcpy(e + 0x4, &f.crc, 4);
    std::memcpy(e + 0x8, &f.length, 4);
    std::memcpy(e + 0x1e, &f.intent, 2);
    e[0x1c] = f.have_md5;
    e[0x1d] = f.is_broken;
}

static void clear_table() { std::memset(g_image + (kTableVaddr - kImageLo), 0, 7 * kEntrySize); }

static void reset_observers() {
    g_reports.clear();
    g_report_levels.clear();
    g_srgb_set = false;
    g_srgb_intent = 0xffffffff;
}

static EntryFields good_fields(const unsigned char *profile) {
    EntryFields f{};
    f.adler = std::uint32_t(adler32(adler32(0, nullptr, 0), profile, 132));
    f.crc = std::uint32_t(crc32(crc32(0, nullptr, 0), profile, 132));
    f.length = 132;
    f.intent = 0;
    f.have_md5 = 1;
    f.is_broken = 0;
    return f;
}

int main() {
    unsigned char profile[132];
    unsigned char png[0x500];
    make_profile(profile, 0);

    // Matching profile with a clean entry: sets sRGB with the profile's intent and reports nothing.
    clear_table();
    write_entry0(profile, good_fields(profile));
    std::memset(png, 0, sizeof png);
    reset_observers();
    lift_c_png_icc_set_sRGB(png, nullptr, profile, 0);
    check(g_srgb_set, "matching profile sets sRGB");
    check(g_srgb_intent == 0, "intent taken from profile");
    check(g_reports.empty(), "clean match reports nothing");

    // A precomputed adler that matches the entry takes the same path as adler == 0.
    reset_observers();
    lift_c_png_icc_set_sRGB(png, nullptr, profile, good_fields(profile).adler);
    check(g_srgb_set, "precomputed adler still sets sRGB");

    // Edited profile: the crc disagrees, so the port reports the edit and does not set sRGB.
    EntryFields bad_crc = good_fields(profile);
    bad_crc.crc ^= 1;
    clear_table();
    write_entry0(profile, bad_crc);
    reset_observers();
    lift_c_png_icc_set_sRGB(png, nullptr, profile, 0);
    check(!g_srgb_set, "edited profile does not set sRGB");
    check(g_reports.size() == 1 && g_reports[0].find("edited") != std::string::npos,
          "edited profile reports the edit");

    // Unsigned out-of-date profile: no MD5 flag, not broken, so a level 0 report then sRGB is still set.
    EntryFields unsigned_fields = good_fields(profile);
    unsigned_fields.have_md5 = 0;
    clear_table();
    write_entry0(profile, unsigned_fields);
    reset_observers();
    lift_c_png_icc_set_sRGB(png, nullptr, profile, 0);
    check(g_srgb_set, "unsigned profile still sets sRGB");
    check(g_reports.size() == 1 && g_reports[0].find("no signature") != std::string::npos,
          "unsigned profile reports no signature");

    // Known broken profile: a level 2 report, and sRGB is still set.
    EntryFields broken_fields = good_fields(profile);
    broken_fields.is_broken = 1;
    clear_table();
    write_entry0(profile, broken_fields);
    reset_observers();
    lift_c_png_icc_set_sRGB(png, nullptr, profile, 0);
    check(g_srgb_set, "broken profile still sets sRGB");
    check(g_report_levels.size() == 1 && g_report_levels[0] == 2, "broken profile reports at level 2");

    // No table entry matches the profile ID: nothing is set and nothing is reported.
    unsigned char other[132];
    make_profile(other, 0);
    other[0x54] ^= 0xff;
    clear_table();
    write_entry0(profile, good_fields(profile));
    reset_observers();
    lift_c_png_icc_set_sRGB(png, nullptr, other, 0);
    check(!g_srgb_set, "unknown ID does not set sRGB");
    check(g_reports.empty(), "unknown ID reports nothing");

    // Gate: png[0x400] bits 4-5 == 3 means the profile is ignored entirely.
    png[0x400] = 3 << 4;
    reset_observers();
    lift_c_png_icc_set_sRGB(png, nullptr, profile, 0);
    check(!g_srgb_set && g_reports.empty(), "gate bits == 3 ignore the profile");
    png[0x400] = 0;

    std::printf(failures == 0 ? "all checks passed\n" : "%d check(s) failed\n", failures);
    return failures == 0 ? 0 : 1;
}
