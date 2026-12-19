// Hand port of png_read_start_row (0x96ccf8) and png_read_finish_row (0x96c9cc). Offsets are into png_struct as the
// binary uses them. Adam7 pass tables are read from the data image at their original vaddrs.

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"

// Asm labels need the target's C symbol prefix: "_" on Mach-O, empty on ELF.
#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

// libpng helpers, declared with fixed arity. See png_read_state.cpp for the ABI argument.
extern "C" {
void png_init_read_transformations(void *png);
void png_read_finish_IDAT(void *png);
void *png_malloc(void *png, std::size_t n);
void *png_calloc(void *png, std::size_t n);
void png_free(void *png, void *ptr);
void png_error(void *png, const char *msg);
void png_safecat(char *buffer, std::size_t bufsize, std::size_t pos, const char *add);
void png_chunk_warning(void *png, const char *msg);
void png_zstream_error(void *png, int status);
int inflateInit2_(void *strm, unsigned int windowBits, const char *version, int streamSize);
unsigned long inflateReset2(void *strm, unsigned int windowBits);
}

// Zstream init for IDAT. Returns the zlib status; nonzero means the caller raises the libpng error.
long FUN_009682c0(long png, std::uint32_t chunk_tag);

namespace {

// png_struct offsets.
constexpr std::uintptr_t kInterlaced = 0x2ac;
constexpr std::uintptr_t kPass = 0x2ad;
constexpr std::uintptr_t kColorType = 0x2af;
constexpr std::uintptr_t kBitDepth = 0x2b0;
constexpr std::uintptr_t kPixDepthIn = 0x2b2;
constexpr std::uintptr_t kTrnsShort = 0x2a8;
constexpr std::uintptr_t kWidth = 0x230;
constexpr std::uintptr_t kHeight = 0x234;
constexpr std::uintptr_t kPassRows = 0x238;
constexpr std::uintptr_t kPassWidth = 0x248;
constexpr std::uintptr_t kRowIndex = 0x24c;
constexpr std::uintptr_t kRowBytes = 0x240;
constexpr std::uintptr_t kFlags = 0x16c;
constexpr std::uintptr_t kFlagsZstream = 0x168;
constexpr std::uintptr_t kChanA = 0x160;
constexpr std::uintptr_t kChanB = 0x161;
constexpr std::uintptr_t kPixDepthOut = 0x2b6;
constexpr std::uintptr_t kRowBufZero = 0x2b7;
constexpr std::uintptr_t kErrMsg = 0x1a8;
constexpr std::uintptr_t kRowBufAligned = 600;  // 0x258
constexpr std::uintptr_t kRowAlign1 = 0x260;
constexpr std::uintptr_t kBigRowBuf = 0x470;
constexpr std::uintptr_t kBigRowBuf2 = 0x4e8;
constexpr std::uintptr_t kRowBufSize = 0x4c8;
constexpr std::uintptr_t kBuf4d0 = 0x4d0;
constexpr std::uintptr_t kBuf4d8 = 0x4d8;
constexpr std::uintptr_t kZstreamTagPending = 0x170;
constexpr std::uintptr_t kZstreamStrm = 0x178;
constexpr std::uintptr_t kZstreamAvail = 0x180;
constexpr std::uintptr_t kZstreamBuf190 = 0x190;
constexpr std::uintptr_t kZstreamPad198 = 0x198;
constexpr std::uintptr_t kWindowBitsByte = 0x400;

// Adam7 pass tables in the data image, one byte per pass (0..6). The start_row copy and the finish_row copy hold the
// same values.
constexpr std::uintptr_t kStartIncVaddr = 0x966fb0;
constexpr std::uintptr_t kStartOffVaddr = 0x966fc0;
constexpr std::uintptr_t kColIncVaddr = 0x966f70;
constexpr std::uintptr_t kColOffVaddr = 0x966f80;
constexpr std::uintptr_t kRowIncVaddr = 0x966f90;
constexpr std::uintptr_t kRowOffVaddr = 0x966fa0;

constexpr std::uint32_t kZstreamTag = 0x49444154;  // "IDAT"

template <typename T>
T &field(void *base, std::uintptr_t off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

std::uint32_t table_at(std::uintptr_t vaddr, unsigned pass) {
    return LIFT_DATA_AT(vaddr + pass);
}

// Number of pixels in one pass along an axis of `size`: ceil((size - start) / inc), in unsigned arithmetic as the
// decompile computes it. Returns 0 when inc is 0.
std::uint32_t pass_extent(std::uint32_t size, std::uint32_t inc, std::uint32_t start) {
    if (inc == 0) return 0;
    return (size - 1u + inc - start) / inc;
}

}  // namespace

long FUN_009682c0(long png_l, std::uint32_t chunk_tag) {
    void *png = reinterpret_cast<void *>(png_l);
    const std::uint32_t pending = field<std::uint32_t>(png, kZstreamTagPending);
    if (pending != 0) {
        char tag[0x40];
        tag[0] = static_cast<char>(pending >> 24);
        tag[1] = static_cast<char>(pending >> 16);
        tag[2] = static_cast<char>(pending >> 8);
        tag[3] = static_cast<char>(pending);
        png_safecat(tag, sizeof tag, 4, " using zstream");
        png_chunk_warning(png, tag);
        field<std::uint32_t>(png, kZstreamTagPending) = 0;
    }
    field<std::uint64_t>(png, kZstreamStrm) = 0;
    field<std::uint32_t>(png, kZstreamAvail) = 0;
    field<std::uint64_t>(png, kZstreamBuf190) = 0;
    const unsigned int window_bits = ((field<std::uint8_t>(png, kWindowBitsByte) >> 2) & 3) == 3 ? 15u : 0u;
    field<std::uint32_t>(png, kZstreamPad198) = 0;

    void *strm = static_cast<unsigned char *>(png) + kZstreamStrm;
    int status = 0;
    if (((field<std::uint32_t>(png, kFlagsZstream) >> 1) & 1) == 0) {
        status = inflateInit2_(strm, window_bits, "1.2.8", 0x70);
        if (status == 0) field<std::uint32_t>(png, kFlagsZstream) |= 2;
    } else {
        status = static_cast<int>(inflateReset2(strm, window_bits));
    }
    if (status != 0) {
        png_zstream_error(png, status);
        return status;
    }
    field<std::uint32_t>(png, kZstreamTagPending) = chunk_tag;
    return 0;
}

extern "C" void lift_c_png_read_start_row(void *png) LIFT_C_LABEL("png_read_start_row");
extern "C" void lift_c_png_read_start_row(void *png) {
    png_init_read_transformations(png);

    std::uint32_t flags = field<std::uint32_t>(png, kFlags);
    const std::uint32_t width = static_cast<std::uint32_t>(field<std::int32_t>(png, kWidth));
    if (field<std::int8_t>(png, kInterlaced) == 0) {
        field<std::uint32_t>(png, kPassRows) = field<std::uint32_t>(png, kHeight);
        field<std::uint32_t>(png, kPassWidth) = width;
    } else {
        std::uint32_t rows = field<std::uint32_t>(png, kHeight);
        if (((flags >> 1) & 1) == 0) rows = (rows + 7) >> 3;
        field<std::uint32_t>(png, kPassRows) = rows;
        const unsigned pass = field<std::uint8_t>(png, kPass);
        field<std::uint32_t>(png, kPassWidth) =
            pass_extent(width, table_at(kStartIncVaddr, pass), table_at(kStartOffVaddr, pass));
    }

    std::uint32_t pix = field<std::uint8_t>(png, kPixDepthIn);
    if (((flags >> 2) & 1) != 0 && field<std::uint8_t>(png, kBitDepth) < 8) pix = 8;

    if (((flags >> 12) & 1) == 0) {
        if (((flags >> 9) & 1) != 0) {
            flags &= ~0x200u;
            field<std::uint32_t>(png, kFlags) = flags;
        }
    } else {
        const std::int8_t color = field<std::int8_t>(png, kColorType);
        const bool has_trns = field<std::int16_t>(png, kTrnsShort) != 0;
        std::uint32_t t;
        if (color == 3) {
            t = has_trns ? 0x20 : 0x18;
        } else if (color == 0) {
            if (pix < 8) pix = 8;
            t = has_trns ? pix << 1 : pix;
        } else {
            t = pix;
            if (color == 2 && has_trns) t = (pix << 2) / 3;
        }
        pix = t;
        if (((flags >> 9) & 1) != 0) {
            pix = field<std::uint8_t>(png, kBitDepth) > 0xf ? t : t << 1;
        }
    }

    if (((flags >> 15) & 1) != 0) {
        const std::int8_t color = field<std::int8_t>(png, kColorType);
        if (color == 0) {
            pix = pix > 8 ? 0x20 : 0x10;
        } else if (color == 2 || color == 3) {
            pix = pix > 0x20 ? 0x40 : 0x20;
        }
    }

    if (((flags >> 14) & 1) != 0) {
        const std::int8_t color = field<std::int8_t>(png, kColorType);
        const bool has_trns = field<std::int16_t>(png, kTrnsShort) != 0;
        if ((!has_trns || ((flags >> 12) & 1) == 0) && ((flags & 0x8000) == 0) && color != 4) {
            if (pix < 9) {
                pix = color == 6 ? 0x20 : 0x18;
            } else {
                pix = color == 6 ? 0x40 : 0x30;
            }
        } else {
            pix = pix > 0x10 ? 0x40 : 0x20;
        }
    }

    if (((flags >> 20) & 1) != 0) {
        const std::uint32_t n = static_cast<std::uint32_t>(field<std::uint8_t>(png, kChanA)) *
                                field<std::uint8_t>(png, kChanB);
        if (pix < n) pix = n;
    }

    field<std::int8_t>(png, kPixDepthOut) = static_cast<std::int8_t>(pix);
    field<std::uint8_t>(png, kRowBufZero) = 0;

    const std::uint64_t aligned_width = static_cast<std::uint32_t>(static_cast<std::int32_t>(width) + 7) & ~7u;
    std::uint64_t size;
    if (pix < 8) {
        size = ((pix + 7) >> 3) + ((static_cast<std::uint64_t>(pix) * aligned_width) >> 3) + 0x31;
    } else {
        size = ((pix + 7) >> 3) + ((static_cast<std::uint64_t>(pix) >> 3) * aligned_width) + 0x31;
    }

    if (size > field<std::uint64_t>(png, kRowBufSize)) {
        png_free(png, field<void *>(png, kBigRowBuf));
        png_free(png, field<void *>(png, kBigRowBuf2));
        if (field<std::int8_t>(png, kInterlaced) == 0) {
            field<void *>(png, kBigRowBuf) = png_malloc(png, size);
        } else {
            field<void *>(png, kBigRowBuf) = png_calloc(png, size);
        }
        void *row = png_malloc(png, size);
        field<void *>(png, kBigRowBuf2) = row;

        // Rounds up to the next 16-byte boundary after a 0x20 offset, matching libpng's row_buf alignment.
        std::uint64_t aligned = reinterpret_cast<std::uintptr_t>(row) + 0x20;
        field<std::uint64_t>(png, kRowBufAligned) = (aligned + 15) & ~std::uint64_t(15);
        std::uint64_t aligned1 = reinterpret_cast<std::uintptr_t>(field<void *>(png, kBigRowBuf)) + 0x20;
        field<std::uint64_t>(png, kRowAlign1) = (aligned1 + 15) & ~std::uint64_t(15);
        field<std::uint64_t>(png, kRowBufSize) = size;
    }

    if (field<std::int64_t>(png, kRowBytes) == -1) {
        png_error(png, "Row has too many bytes to allocate in memory");
    }
    std::memset(field<void *>(png, kRowBufAligned), 0,
                static_cast<std::size_t>(field<std::uint64_t>(png, kRowBytes) + 1));

    // The decompile frees this buffer without a pointer argument. The old value is passed here so it is not leaked;
    // confirm against libpng's png_read_start_row.
    void *old_4d0 = field<void *>(png, kBuf4d0);
    if (old_4d0 != nullptr) {
        field<void *>(png, kBuf4d8) = nullptr;
        field<void *>(png, kBuf4d0) = nullptr;
        png_free(png, old_4d0);
    }

    if (FUN_009682c0(reinterpret_cast<long>(png), kZstreamTag) != 0) {
        png_error(png, field<const char *>(png, kErrMsg));
    }
    field<std::uint32_t>(png, kFlagsZstream) |= 0x40;
}

extern "C" void lift_c_png_read_finish_row(void *png) LIFT_C_LABEL("png_read_finish_row");
extern "C" void lift_c_png_read_finish_row(void *png) {
    const std::uint32_t row = field<std::uint32_t>(png, kRowIndex) + 1;
    field<std::uint32_t>(png, kRowIndex) = row;
    if (row < field<std::uint32_t>(png, kPassRows)) return;

    if (field<std::int8_t>(png, kInterlaced) != 0) {
        field<std::uint32_t>(png, kRowIndex) = 0;
        std::memset(field<void *>(png, kRowBufAligned), 0,
                    static_cast<std::size_t>(field<std::uint64_t>(png, kRowBytes) + 1));

        const std::uint32_t flags = field<std::uint32_t>(png, kFlags);
        const std::int32_t width = field<std::int32_t>(png, kWidth);
        const std::uint32_t height = field<std::uint32_t>(png, kHeight);
        std::uint8_t next = static_cast<std::uint8_t>(field<std::uint8_t>(png, kPass) + 1);

        // Skips passes with zero width or height. Stops at the first pass that has pixels, or at pass 7.
        while (next < 7) {
            const std::uint32_t w = pass_extent(static_cast<std::uint32_t>(width), table_at(kColIncVaddr, next),
                                                table_at(kColOffVaddr, next));
            field<std::uint32_t>(png, kPassWidth) = w;
            if (((flags >> 1) & 1) != 0) break;
            const std::uint32_t h = pass_extent(height, table_at(kRowIncVaddr, next), table_at(kRowOffVaddr, next));
            field<std::uint32_t>(png, kPassRows) = h;
            if (h != 0 && w != 0) break;
            ++next;
        }

        field<std::uint8_t>(png, kPass) = next;
        if (next < 7) return;
    }

    png_read_finish_IDAT(png);
}
