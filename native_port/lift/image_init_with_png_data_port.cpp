// Hand port of cocos2d::Image::initWithPngData (Ghidra 0x82eddc, ELF 0x72eddc). The decode runs on the system
// libpng through its public API, so the libpng bodies from the lift are not built into valkyrie_game.

#include <png.h>

#include <csetjmp>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

// Memory buffer the read callback consumes.
struct PngIo {
    const unsigned char *buf;
    long size;
    long offset;
};

void png_io_read(png_structp png, png_bytep out, png_size_t n) {
    auto *io = static_cast<PngIo *>(png_get_io_ptr(png));
    if (io->size < io->offset + static_cast<long>(n)) {
        png_error(png, "pngReaderCallback failed");
    }
    std::memcpy(out, io->buf + io->offset, n);
    io->offset += static_cast<long>(n);
}

}  // namespace

static lift_fn_register lift_reg_image_png_io_read(0x72ff84UL, reinterpret_cast<void *>(&png_io_read));

namespace {

constexpr std::uintptr_t kImageDataOff = 0x10;
constexpr std::uintptr_t kImageSizeOff = 0x18;
constexpr std::uintptr_t kImageWidthOff = 0x20;
constexpr std::uintptr_t kImageHeightOff = 0x24;
constexpr std::uintptr_t kImageFormatOff = 0x30;
constexpr std::uintptr_t kImagePremultipliedOff = 0x13c;

// Vaddrs of the color-type to pixel-format table and the premultiply-alpha flag pointer in the data image.
constexpr std::uintptr_t kColorFormatTableVaddr = 0x943be8;
constexpr std::uintptr_t kPremultiplyFlagVaddr = 0xac5550;

template <typename T>
T &field(void *base, std::uintptr_t off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

// Decodes a PNG into self (cocos2d::Image). Returns 1 on success and 0 on any failure, including libpng errors
// raised through longjmp.
unsigned long image_init_with_png_data(void *self, const unsigned char *data, long size) {
    if (size < 8 || png_sig_cmp(const_cast<unsigned char *>(data), 0, 8) != 0) {
        return 0;
    }
    png_structp png = png_create_read_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
    if (png == nullptr) {
        return 0;
    }
    png_infop info = png_create_info_struct(png);
    if (info == nullptr) {
        png_destroy_read_struct(&png, nullptr, nullptr);
        return 0;
    }
    unsigned char **rows = nullptr;
    unsigned char *pixels = nullptr;
    if (setjmp(png_jmpbuf(png)) != 0) {
        std::free(rows);
        std::free(pixels);
        field<unsigned char *>(self, kImageDataOff) = nullptr;
        png_destroy_read_struct(&png, &info, nullptr);
        return 0;
    }

    PngIo io{data, size, 0};
    png_set_read_fn(png, &io, png_io_read);
    png_read_info(png, info);

    field<std::uint32_t>(self, kImageWidthOff) = png_get_image_width(png, info);
    field<std::uint32_t>(self, kImageHeightOff) = png_get_image_height(png, info);
    png_byte bit_depth = png_get_bit_depth(png, info);
    png_byte color_type = png_get_color_type(png, info);
    if (color_type == PNG_COLOR_TYPE_GRAY && bit_depth < 8) {
        png_set_expand_gray_1_2_4_to_8(png);
        bit_depth = 8;
    } else if (color_type == PNG_COLOR_TYPE_PALETTE) {
        png_set_palette_to_rgb(png);
    }
    if (png_get_valid(png, info, PNG_INFO_tRNS) != 0) {
        png_set_tRNS_to_alpha(png);
    }
    if (bit_depth == 16) {
        png_set_strip_16(png);
    } else if (bit_depth < 8) {
        png_set_packing(png);
    }
    png_read_update_info(png, info);

    color_type = png_get_color_type(png, info);
    if (color_type < 7 && ((0x55u >> (color_type & 0x1f)) & 1) != 0) {
        std::uint32_t format = 0;
        std::memcpy(&format, &LIFT_DATA_AT(kColorFormatTableVaddr) + color_type * 4, sizeof format);
        field<std::uint32_t>(self, kImageFormatOff) = format;
    }

    const std::uint32_t height = field<std::uint32_t>(self, kImageHeightOff);
    const std::size_t rowbytes = png_get_rowbytes(png, info);
    rows = static_cast<unsigned char **>(std::malloc(static_cast<std::size_t>(height) * sizeof(void *)));
    pixels = static_cast<unsigned char *>(std::malloc(rowbytes * height));
    field<std::uint64_t>(self, kImageSizeOff) = rowbytes * height;
    field<unsigned char *>(self, kImageDataOff) = pixels;
    if (rows == nullptr || pixels == nullptr) {
        png_error(png, "out of memory");
    }
    for (std::uint32_t row = 0; row < height; ++row) {
        rows[row] = pixels + rowbytes * row;
    }
    png_read_image(png, rows);
    png_read_end(png, nullptr);

    if (color_type == PNG_COLOR_TYPE_RGB_ALPHA &&
        *reinterpret_cast<unsigned char *>(lift_load(&LIFT_DATA_AT(kPremultiplyFlagVaddr), 0, 8)) != 0) {
        const std::int32_t count = field<std::int32_t>(self, kImageWidthOff) * field<std::int32_t>(self, kImageHeightOff);
        for (std::int32_t i = 0; i < count; ++i) {
            unsigned char *px = pixels + static_cast<std::size_t>(i) * 4;
            const std::uint32_t a = static_cast<std::uint32_t>(px[3]) + 1;
            const std::uint32_t out = ((a * px[1]) & 0x1ff00u) | (static_cast<std::uint32_t>(px[3]) << 24) |
                                      ((a * px[0]) >> 8) | ((a * px[2] * 0x100u) & 0x1ff0000u);
            std::memcpy(px, &out, sizeof out);
        }
        field<std::uint64_t>(self, kImagePremultipliedOff) = 1;
    }

    std::free(rows);
    png_destroy_read_struct(&png, &info, nullptr);
    return 1;
}

}  // namespace

static lift_fn_register lift_reg_image_init_with_png_data_port(0x72eddcUL,
                                                              reinterpret_cast<void *>(&image_init_with_png_data));
