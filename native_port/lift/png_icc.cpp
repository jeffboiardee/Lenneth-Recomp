// Hand port of png_icc_set_sRGB. It matches an embedded ICC profile against libpng's table of known sRGB profiles
// (png_sRGB_checks, 0x20 bytes per entry in the data image) and then sets the sRGB colorspace.

#include <cstddef>
#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/ghidra_shim.h"

// zlib checksums, with the zlib prototypes.
extern "C" {
unsigned long adler32(unsigned long adler, const unsigned char *buf, unsigned int len);
unsigned long crc32(unsigned long crc, const unsigned char *buf, unsigned int len);
}

extern "C" {
void png_chunk_report(void *png, const char *msg, int level);
void png_colorspace_set_sRGB(void *png, void *info, std::uint32_t intent);
}

namespace {

// png_struct field whose bits 4-5 record the sRGB handling state; a value of 3 means the profile is ignored.
constexpr std::uintptr_t kPngSrgbState = 0x400;

// Table of known sRGB profiles, 7 entries of 0x20 bytes each, at vaddr 0x965450 (Ghidra 0xa65450).
constexpr std::uintptr_t kSrgbTableVaddr = 0x965450;
constexpr std::size_t kSrgbEntrySize = 0x20;
constexpr int kSrgbEntryCount = 7;

// Offsets within one table entry.
constexpr std::size_t kEntryAdler = 0x0;
constexpr std::size_t kEntryCrc = 0x4;
constexpr std::size_t kEntryLength = 0x8;
constexpr std::size_t kEntryMd5 = 0xc;
constexpr std::size_t kEntryHaveMd5 = 0x1c;
constexpr std::size_t kEntryIsBroken = 0x1d;
constexpr std::size_t kEntryIntent = 0x1e;

// Byte offsets in the ICC profile header: the profile length, the rendering intent, and the profile ID (MD5).
constexpr std::size_t kProfileIntent = 0x40;
constexpr std::size_t kProfileId = 0x54;

std::uint32_t read_be32(const unsigned char *p) {
    return (std::uint32_t(p[0]) << 24) | (std::uint32_t(p[1]) << 16) | (std::uint32_t(p[2]) << 8) | p[3];
}

// Reads a little-endian field from the data image at vaddr + off.
std::uint64_t table_field(std::uintptr_t vaddr, std::size_t off, std::size_t n) {
    return lift_load(&LIFT_DATA_AT(vaddr), off, n);
}

}  // namespace

extern "C" void lift_c_png_icc_set_sRGB(void *png, void *info, const unsigned char *profile, unsigned long adler)
    LIFT_C_LABEL("png_icc_set_sRGB");
extern "C" void lift_c_png_icc_set_sRGB(void *png, void *info, const unsigned char *profile, unsigned long adler) {
    if (((static_cast<unsigned char *>(png)[kPngSrgbState] >> 4) & 3) == 3) return;

    std::uint32_t length = 0;
    std::uint32_t intent = 0x10000;
    for (int i = 0; i < kSrgbEntryCount; ++i) {
        const std::uintptr_t entry = kSrgbTableVaddr + std::uintptr_t(i) * kSrgbEntrySize;
        bool id_matches = true;
        for (int w = 0; w < 4; ++w) {
            std::uint32_t expected = static_cast<std::uint32_t>(table_field(entry, kEntryMd5 + 4 * w, 4));
            if (expected != read_be32(profile + kProfileId + 4 * w)) id_matches = false;
        }
        if (!id_matches) continue;

        // The length and intent are read from the profile once, on the first ID match.
        if (length == 0) {
            length = read_be32(profile);
            intent = read_be32(profile + kProfileIntent);
        }
        if (static_cast<std::uint32_t>(table_field(entry, kEntryLength, 4)) != length) continue;
        if (static_cast<std::uint32_t>(table_field(entry, kEntryIntent, 2)) != intent) continue;

        if (adler == 0) {
            adler = adler32(adler32(0, nullptr, 0), profile, length);
        }
        if (static_cast<std::uint32_t>(table_field(entry, kEntryAdler, 4)) == adler) {
            std::uint32_t crc = static_cast<std::uint32_t>(crc32(crc32(0, nullptr, 0), profile, length));
            if (crc == static_cast<std::uint32_t>(table_field(entry, kEntryCrc, 4))) {
                if (table_field(entry, kEntryIsBroken, 1) == 0) {
                    if (table_field(entry, kEntryHaveMd5, 1) == 0) {
                        png_chunk_report(png, "out-of-date sRGB profile with no signature", 0);
                    }
                } else {
                    png_chunk_report(png, "known incorrect sRGB profile", 2);
                }
                png_colorspace_set_sRGB(png, info, read_be32(profile + kProfileIntent));
                return;
            }
        }
        png_chunk_report(png, "Not recognizing known sRGB profile that has been edited", 0);
        return;
    }
}
