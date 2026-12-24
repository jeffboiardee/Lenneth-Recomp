#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of cocos2d::Texture2D::initWithImage(Image*) (0x7829a8, the default-format wrapper) and
// initWithImage(Image*, PixelFormat) (0x7829b4). Their generated bodies were never emitted, so callers
// reached the unregistered addresses and aborted. getPixelFormatInfoMap is defined at the end of this file.

std::string lift_string_to_std(const void *blob);

namespace {

constexpr unsigned long kDefaultFormatVaddr = 0xc8a148;
constexpr unsigned long kImageDataOffset = 0x10;
constexpr unsigned long kImageDataLenOffset = 0x18;
constexpr unsigned long kImageWidthOffset = 0x20;
constexpr unsigned long kImageHeightOffset = 0x24;
constexpr unsigned long kImageFormatOffset = 0x30;
constexpr unsigned long kImageMipCountOffset = 0x138;
constexpr unsigned long kImageMipsOffset = 0x38;
constexpr unsigned long kImagePremultipliedOffset = 0x13c;
constexpr unsigned long kImageNameOffset = 0x140;
constexpr unsigned long kTexturePathOffset = 0x50;
constexpr unsigned long kTexturePremultipliedOffset = 0x2c;

// Layout of one mipmap entry passed to initWithMipmaps: a data pointer and a 32-bit length.
struct MipmapEntry {
    void *address;
    std::uint32_t length;
    std::uint32_t reserved;
};

unsigned char *bytes(void *p) {
    return reinterpret_cast<unsigned char *>(p);
}

template <typename T>
T field(void *base, unsigned long offset) {
    T value;
    std::memcpy(&value, bytes(base) + offset, sizeof value);
    return value;
}

int default_pixel_format() {
    int format = 0;
    std::memcpy(&format, &LIFT_DATA_AT(kDefaultFormatVaddr), sizeof format);
    return format;
}

}  // namespace

static long texture2d_init_with_image_format(void *self, void *image, int requested_format) {
    if (image == nullptr) {
        return 0;
    }

    const int width = field<std::int32_t>(image, kImageWidthOffset);
    const int height = field<std::int32_t>(image, kImageHeightOffset);

    *reinterpret_cast<std::string *>(bytes(self) + kTexturePathOffset) =
        lift_string_to_std(bytes(image) + kImageNameOffset);

    void *config = reinterpret_cast<void *>(Configuration::getInstance());
    const int max_texture_size = static_cast<int>(lift_icall(&PTR_getMaxTextureSize_00bbf1e8, config));
    if (max_texture_size < width || max_texture_size < height) {
        return 0;
    }

    int format = field<std::int32_t>(image, kImageFormatOffset);
    const int mip_count = field<std::int32_t>(image, kImageMipCountOffset);
    const int target_format = (requested_format == -1 || requested_format == 0) ? format : requested_format;

    void *data = field<void *>(image, kImageDataOffset);
    const std::uint64_t data_length = field<std::uint64_t>(image, kImageDataLenOffset);
    const bool compressed = (lift_icall(&PTR_isCompressed_00bb60b0, image) & 0xff) != 0;

    if (mip_count >= 2) {
        lift_icall(&PTR_initWithMipmaps_00bb4b88, self, bytes(image) + kImageMipsOffset, mip_count, format, width,
                   height);
    } else if (compressed) {
        MipmapEntry entry{data, static_cast<std::uint32_t>(data_length), 0};
        lift_icall(&PTR_initWithMipmaps_00bb4b88, self, &entry, 1, format, width, height);
    } else {
        void *converted = nullptr;
        std::uint64_t converted_length = 0;
        const int converted_format = static_cast<int>(lift_icall(&PTR_convertDataToFormat_00bbfc08, data, data_length,
                                                                  format, target_format, &converted, &converted_length));
        MipmapEntry entry{converted, static_cast<std::uint32_t>(converted_length), 0};
        lift_icall(&PTR_initWithMipmaps_00bb4b88, self, &entry, 1, converted_format, width, height);
        if (converted != nullptr && converted != data) {
            std::free(converted);
        }
    }

    bytes(self)[kTexturePremultipliedOffset] = field<std::uint8_t>(image, kImagePremultipliedOffset);
    return 1;
}

static long texture2d_init_with_image_default(void *self, void *image) {
    // The original tail-calls, so callers read the inner result; return it explicitly.
    return texture2d_init_with_image_format(self, image, default_pixel_format());
}

static lift_fn_register lift_reg_texture2d_init_with_image(0x7829a8UL,
                                                           reinterpret_cast<void *>(&texture2d_init_with_image_default));
static lift_fn_register lift_reg_texture2d_init_with_image_format(
    0x7829b4UL, reinterpret_cast<void *>(&texture2d_init_with_image_format));

// Port of convertDataToFormat (raw 0x782b80). Equal or zero target formats pass the data through unchanged.
// RGB888, AI88 and I8 -> RGBA8888 (convertRGB888ToFormat raw 0x783854, convertAI88ToFormat 0x783160,
// convertI8ToFormat 0x782c00, each case 2) are ported. The other converters and targets are not lifted yet, so
// those conversions abort with the name of the missing converter instead of producing wrong pixels.
static unsigned long texture2d_convert_rgb888_to_rgba8888(const unsigned char *data, long length,
                                                          unsigned char **out_data, long *out_length) {
    std::size_t pixels = static_cast<std::size_t>(length) / 3;
    auto *out = static_cast<unsigned char *>(std::malloc(pixels * 4));
    for (std::size_t i = 0; i < pixels; ++i) {
        out[i * 4 + 0] = data[i * 3 + 0];
        out[i * 4 + 1] = data[i * 3 + 1];
        out[i * 4 + 2] = data[i * 3 + 2];
        out[i * 4 + 3] = 0xff;
    }
    *out_data = out;
    *out_length = static_cast<long>(pixels * 4);
    return 2;
}

// AI88 (luminance + alpha) and I8 (luminance) -> RGBA8888, as cocos2d-x convertAI88ToRGBA8888 / convertI8ToRGBA8888
// (the font sheets are AI88 PNGs).
static unsigned long texture2d_convert_ai88_to_rgba8888(const unsigned char *data, long length,
                                                        unsigned char **out_data, long *out_length) {
    std::size_t pixels = static_cast<std::size_t>(length) / 2;
    auto *out = static_cast<unsigned char *>(std::malloc(pixels * 4));
    for (std::size_t i = 0; i < pixels; ++i) {
        out[i * 4 + 0] = data[i * 2];
        out[i * 4 + 1] = data[i * 2];
        out[i * 4 + 2] = data[i * 2];
        out[i * 4 + 3] = data[i * 2 + 1];
    }
    *out_data = out;
    *out_length = static_cast<long>(pixels * 4);
    return 2;
}

static unsigned long texture2d_convert_i8_to_rgba8888(const unsigned char *data, long length,
                                                      unsigned char **out_data, long *out_length) {
    std::size_t pixels = static_cast<std::size_t>(length);
    auto *out = static_cast<unsigned char *>(std::malloc(pixels * 4));
    for (std::size_t i = 0; i < pixels; ++i) {
        out[i * 4 + 0] = data[i];
        out[i * 4 + 1] = data[i];
        out[i * 4 + 2] = data[i];
        out[i * 4 + 3] = 0xff;
    }
    *out_data = out;
    *out_length = static_cast<long>(pixels * 4);
    return 2;
}

static unsigned long texture2d_convert_data_to_format(const unsigned char *data, long length, unsigned int format,
                                                      unsigned int target, unsigned char **out_data,
                                                      long *out_length) {
    if (target != format && target != 0) {
        if (format == 3 && target == 2) {
            return texture2d_convert_rgb888_to_rgba8888(data, length, out_data, out_length);
        }
        if (format == 7 && target == 2) {
            return texture2d_convert_ai88_to_rgba8888(data, length, out_data, out_length);
        }
        if (format == 6 && target == 2) {
            return texture2d_convert_i8_to_rgba8888(data, length, out_data, out_length);
        }
        const char *missing = nullptr;
        switch (format) {
        case 2:
            missing = "convertRGBA8888ToFormat (0x784278)";
            break;
        case 3:
            missing = "convertRGB888ToFormat (0x783854)";
            break;
        case 6:
            missing = "convertI8ToFormat (0x782c00)";
            break;
        case 7:
            missing = "convertAI88ToFormat (0x783160)";
            break;
        default:
            break;
        }
        if (missing != nullptr) {
            std::fprintf(stderr, "lift: Texture2D::convertDataToFormat needs unlifted %s (format %u -> target %u)\n",
                         missing, format, target);
            std::abort();
        }
    }
    *out_data = const_cast<unsigned char *>(data);
    *out_length = length;
    return format;
}

static lift_fn_register lift_reg_texture2d_convert_data_to_format(
    0x782b80UL, reinterpret_cast<void *>(&texture2d_convert_data_to_format));

// The original loads the table address from a GOT slot (raw 0xac1dc8, GLOB_DAT for _pixelFormatInfoTables).
// The data image leaves that slot at 0, so the table's address is returned directly.
//
// The table is normally filled by a static initializer (raw 0x2de41c) that the host never runs. The
// records below are that initializer's 20 stack-built entries, decoded from the binary. Each record is
// 24 bytes: the PixelFormat key (int) followed by its PixelFormatInfo.
namespace {
constexpr unsigned long kPixelFormatInfoTablesVaddr = 0xc8a130;
constexpr std::size_t kPixelFormatNodeSize = 0x38;
constexpr std::size_t kPixelFormatRecordOffset = 0x1c;

const unsigned char kPixelFormatRecords[][24] = {
    {0x01, 0x00, 0x00, 0x00, 0xe1, 0x80, 0x00, 0x00, 0xe1, 0x80, 0x00, 0x00, 0x01, 0x14, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00},
    {0x02, 0x00, 0x00, 0x00, 0x08, 0x19, 0x00, 0x00, 0x08, 0x19, 0x00, 0x00, 0x01, 0x14, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00},
    {0x08, 0x00, 0x00, 0x00, 0x08, 0x19, 0x00, 0x00, 0x08, 0x19, 0x00, 0x00, 0x33, 0x80, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00},
    {0x09, 0x00, 0x00, 0x00, 0x08, 0x19, 0x00, 0x00, 0x08, 0x19, 0x00, 0x00, 0x34, 0x80, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00},
    {0x04, 0x00, 0x00, 0x00, 0x07, 0x19, 0x00, 0x00, 0x07, 0x19, 0x00, 0x00, 0x63, 0x83, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x03, 0x00, 0x00, 0x00, 0x07, 0x19, 0x00, 0x00, 0x07, 0x19, 0x00, 0x00, 0x01, 0x14, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x05, 0x00, 0x00, 0x00, 0x06, 0x19, 0x00, 0x00, 0x06, 0x19, 0x00, 0x00, 0x01, 0x14, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x06, 0x00, 0x00, 0x00, 0x09, 0x19, 0x00, 0x00, 0x09, 0x19, 0x00, 0x00, 0x01, 0x14, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x07, 0x00, 0x00, 0x00, 0x0a, 0x19, 0x00, 0x00, 0x0a, 0x19, 0x00, 0x00, 0x01, 0x14, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00},
    {0x0c, 0x00, 0x00, 0x00, 0x01, 0x8c, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x02, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
    {0x0d, 0x00, 0x00, 0x00, 0x03, 0x8c, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x02, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00},
    {0x0a, 0x00, 0x00, 0x00, 0x00, 0x8c, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x04, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
    {0x0b, 0x00, 0x00, 0x00, 0x02, 0x8c, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x04, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00},
    {0x0e, 0x00, 0x00, 0x00, 0x64, 0x8d, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x04, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
    {0x0f, 0x00, 0x00, 0x00, 0xf1, 0x83, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x04, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
    {0x10, 0x00, 0x00, 0x00, 0xf2, 0x83, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x08, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
    {0x11, 0x00, 0x00, 0x00, 0xf3, 0x83, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x08, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
    {0x12, 0x00, 0x00, 0x00, 0x92, 0x8c, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x04, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
    {0x13, 0x00, 0x00, 0x00, 0x93, 0x8c, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x08, 0x00, 0x00, 0x00, 0x01, 0x00, 0xff, 0xff},
    {0x14, 0x00, 0x00, 0x00, 0xee, 0x87, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x08, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00},
};

unsigned char *node_ptr_slot(unsigned char *base, std::size_t offset) {
    return base + offset;
}

void *load_ptr(const unsigned char *base, std::size_t offset) {
    void *p;
    std::memcpy(&p, base + offset, sizeof p);
    return p;
}

void store_ptr(unsigned char *base, std::size_t offset, const void *p) {
    std::memcpy(node_ptr_slot(base, offset), &p, sizeof p);
}

// Builds an unbalanced binary search tree in libc++'s __tree layout. Lookups only walk left/right by key,
// and the table is never mutated after this, so the red-black invariants are not needed.
// Map header: begin_node at +0, end_node at +8 (its left field is the root), size at +0x10.
// Node: left +0, right +8, parent +0x10, is_black +0x18, record at +0x1c.
void populate_pixel_format_info_map(unsigned char *map) {
    unsigned char *end_node = map + 8;
    unsigned char *root = nullptr;

    for (const auto &record : kPixelFormatRecords) {
        auto *node = static_cast<unsigned char *>(std::calloc(1, kPixelFormatNodeSize));
        std::memcpy(node + kPixelFormatRecordOffset, record, sizeof record);
        std::int32_t key;
        std::memcpy(&key, record, sizeof key);

        if (root == nullptr) {
            root = node;
            store_ptr(node, 0x10, end_node);
            store_ptr(end_node, 0, root);
            continue;
        }
        unsigned char *cur = root;
        for (;;) {
            std::int32_t cur_key;
            std::memcpy(&cur_key, cur + kPixelFormatRecordOffset, sizeof cur_key);
            const std::size_t child = key < cur_key ? 0 : 8;
            auto *next = static_cast<unsigned char *>(load_ptr(cur, child));
            if (next == nullptr) {
                store_ptr(cur, child, node);
                store_ptr(node, 0x10, cur);
                break;
            }
            cur = next;
        }
    }

    unsigned char *leftmost = root;
    while (auto *next = static_cast<unsigned char *>(load_ptr(leftmost, 0))) {
        leftmost = next;
    }
    root[0x18] = 1;
    store_ptr(map, 0, leftmost);
    store_ptr(map, 8, root);
    const std::uint64_t size = sizeof kPixelFormatRecords / sizeof kPixelFormatRecords[0];
    std::memcpy(map + 0x10, &size, sizeof size);
}

void *texture2d_get_pixel_format_info_map() {
    unsigned char *map = &LIFT_DATA_AT(kPixelFormatInfoTablesVaddr);
    std::uint64_t size;
    std::memcpy(&size, map + 0x10, sizeof size);
    if (size == 0) {
        populate_pixel_format_info_map(map);
    }
    return map;
}
}  // namespace

extern "C" void *lift_texture2d_get_pixel_format_info_map(void) __asm__("__ZN9Texture2D21getPixelFormatInfoMapEz");
extern "C" void *lift_texture2d_get_pixel_format_info_map(void) { return texture2d_get_pixel_format_info_map(); }

static lift_fn_register lift_reg_texture2d_get_pixel_format_info_map(
    0x785584UL, reinterpret_cast<void *>(&texture2d_get_pixel_format_info_map));

// Typed GL wrappers defined in texture_gl_calls.cpp, which avoids the variadic ghidra_shim.h prototypes.
void valk_gl_pixel_storei(unsigned int pname, int param);
void valk_gl_gen_textures(int count, unsigned int *textures);
void valk_gl_tex_parameteri(unsigned int target, unsigned int pname, int param);
void valk_gl_tex_image_2d(unsigned int target, int level, int internal_format, int width, int height, int border,
                          unsigned int format, unsigned int type, const void *pixels);
void valk_gl_compressed_tex_image_2d(unsigned int target, int level, unsigned int internal_format, int width,
                                     int height, int border, int image_size, const void *data);
unsigned int valk_gl_get_error(void);

// Port of Texture2D::initWithMipmaps (raw 0x7824a8). Arguments: this, mip table, count, format, width, height.
// Returns 0 when the format is unknown, a compressed format is unsupported, or a GL call reports an error.
namespace {
constexpr unsigned long kInfoInternalFormatOffset = 0x20;
constexpr unsigned long kInfoFormatOffset = 0x24;
constexpr unsigned long kInfoTypeOffset = 0x28;
constexpr unsigned long kInfoBppOffset = 0x2c;
constexpr unsigned long kInfoCompressedOffset = 0x30;
constexpr unsigned long kTextureFormatOffset = 0xc;
constexpr unsigned long kTextureWidthOffset = 0x10;
constexpr unsigned long kTextureHeightOffset = 0x14;
constexpr unsigned long kTextureNameOffset = 0x18;
constexpr unsigned long kTextureMaxOffset = 0x1c;
constexpr unsigned long kTextureSizeOffset = 0x24;
constexpr unsigned long kTextureProgramOffset = 0x30;
constexpr unsigned long kTextureAntialiasOffset = 0x38;
constexpr unsigned long kTextureMipFlagOffset = 0x2d;

constexpr unsigned int kGlTexture2D = 0xde1;
constexpr unsigned int kGlUnpackAlignment = 0xcf5;
constexpr unsigned int kGlNearest = 0x2600;
constexpr unsigned int kGlLinear = 0x2601;
constexpr unsigned int kGlNearestMipmapNearest = 0x2700;
constexpr unsigned int kGlLinearMipmapNearest = 0x2701;
constexpr unsigned int kGlTextureMagFilter = 0x2800;
constexpr unsigned int kGlTextureMinFilter = 0x2801;
constexpr unsigned int kGlTextureWrapS = 0x2802;
constexpr unsigned int kGlTextureWrapT = 0x2803;
constexpr unsigned int kGlClampToEdge = 0x812f;

// Matches cocos2d::_TexParams: min, mag, wrap s, wrap t.
struct TexParams {
    std::uint32_t min;
    std::uint32_t mag;
    std::uint32_t wrapS;
    std::uint32_t wrapT;
};

std::uint32_t node_u32(const unsigned char *node, unsigned long offset) {
    std::uint32_t value;
    std::memcpy(&value, node + offset, sizeof value);
    return value;
}

// Exact-key lookup. Returns the tree node (its PixelFormatInfo starts at kInfoInternalFormatOffset), or nullptr.
const unsigned char *find_pixel_format_info(int format) {
    const auto *map = static_cast<const unsigned char *>(texture2d_get_pixel_format_info_map());
    auto *node = static_cast<const unsigned char *>(load_ptr(map, 8));
    while (node != nullptr) {
        std::int32_t key;
        std::memcpy(&key, node + kPixelFormatRecordOffset, sizeof key);
        if (key == format) {
            return node;
        }
        node = static_cast<const unsigned char *>(load_ptr(node, format < key ? 0 : 8));
    }
    return nullptr;
}

bool compressed_texture_supported() {
    void *config = reinterpret_cast<void *>(Configuration::getInstance());
    return (Configuration::supportsPVRTC(config) & 1) != 0 || (Configuration::supportsETC(config) & 1) != 0 ||
           (Configuration::supportsS3TC(config) & 1) != 0 || (Configuration::supportsATITC(config) & 1) != 0;
}

// Row-alignment rule used only for a single uncompressed level.
unsigned int upload_alignment(const unsigned char *node, int width) {
    const auto bpp = static_cast<std::int32_t>(node_u32(node, kInfoBppOffset));
    int bits = bpp * width;
    if (bits < 0) {
        bits += 7;
    }
    const auto bytes_per_row = static_cast<unsigned int>(bits >> 3);
    if ((bytes_per_row & 7) == 0) {
        return 8;
    }
    if ((bytes_per_row & 3) == 0) {
        return 4;
    }
    if ((bytes_per_row & 1) == 0) {
        return 2;
    }
    return 1;
}
}  // namespace

static long texture2d_init_with_mipmaps(void *self, void *mips, unsigned int count, int format, int width,
                                        int height) {
    if (static_cast<int>(count) <= 0) {
        return 0;
    }
    const unsigned char *node = find_pixel_format_info(format);
    if (node == nullptr) {
        return 0;
    }
    const bool compressed = node[kInfoCompressedOffset] != 0;
    if (compressed && !compressed_texture_supported()) {
        return 0;
    }

    const unsigned int alignment = (count == 1 && !compressed) ? upload_alignment(node, width) : 1;
    valk_gl_pixel_storei(kGlUnpackAlignment, static_cast<int>(alignment));

    auto *texture_name = reinterpret_cast<std::uint32_t *>(bytes(self) + kTextureNameOffset);
    if (*texture_name != 0) {
        cocos2d_GL_deleteTexture(*texture_name);
        *texture_name = 0;
    }
    valk_gl_gen_textures(1, texture_name);
    cocos2d_GL_bindTexture2D(*texture_name);

    const bool antialias = bytes(self)[kTextureAntialiasOffset] != 0;
    // The mip flag is read before it is updated below, so this uses the value from before this call.
    const bool previous_has_mipmaps = bytes(self)[kTextureMipFlagOffset] != 0;

    const unsigned int min_filter = count == 1 ? (antialias ? kGlLinear : kGlNearest)
                                               : (antialias ? kGlLinearMipmapNearest : kGlNearestMipmapNearest);
    const unsigned int mag_filter = antialias ? kGlLinear : kGlNearest;
    valk_gl_tex_parameteri(kGlTexture2D, kGlTextureMinFilter, static_cast<int>(min_filter));
    valk_gl_tex_parameteri(kGlTexture2D, kGlTextureMagFilter, static_cast<int>(mag_filter));
    valk_gl_tex_parameteri(kGlTexture2D, kGlTextureWrapS, kGlClampToEdge);
    valk_gl_tex_parameteri(kGlTexture2D, kGlTextureWrapT, kGlClampToEdge);

    TexParams params{};
    params.min = antialias ? (previous_has_mipmaps ? kGlLinearMipmapNearest : kGlLinear)
                           : (previous_has_mipmaps ? kGlNearestMipmapNearest : kGlNearest);
    params.mag = mag_filter;
    cocos2d_VolatileTextureMgr_setTexParameters(reinterpret_cast<Texture2D *>(self),
                                                reinterpret_cast<_TexParams *>(&params));

    if (const unsigned int error = valk_gl_get_error(); error != 0) {
        std::fprintf(stderr, "OpenGL error 0x%04X in Texture2D::initWithMipmaps\n", error);
    }

    const auto *entries = static_cast<const MipmapEntry *>(mips);
    int level_width = width;
    int level_height = height;
    for (unsigned int i = 0; i < count; ++i) {
        const MipmapEntry &entry = entries[i];
        if (!compressed) {
            valk_gl_tex_image_2d(kGlTexture2D, static_cast<int>(i),
                                 static_cast<int>(node_u32(node, kInfoInternalFormatOffset)), level_width,
                                 level_height, 0, node_u32(node, kInfoFormatOffset), node_u32(node, kInfoTypeOffset),
                                 entry.address);
        } else {
            valk_gl_compressed_tex_image_2d(kGlTexture2D, static_cast<int>(i),
                                            node_u32(node, kInfoInternalFormatOffset), level_width, level_height, 0,
                                            static_cast<int>(entry.length), entry.address);
        }
        if (i != 0 && level_width == level_height) {
            lift_icall(&PTR_ccNextPOT_00bbac00, level_width);
        }
        if (valk_gl_get_error() != 0) {
            return 0;
        }
        level_width = std::max(level_width >> 1, 1);
        level_height = std::max(level_height >> 1, 1);
    }

    const float size[2] = {static_cast<float>(width), static_cast<float>(height)};
    std::memcpy(bytes(self) + kTextureSizeOffset, size, sizeof size);
    const float one = 1.0f;
    std::memcpy(bytes(self) + kTextureMaxOffset, &one, sizeof one);
    std::memcpy(bytes(self) + kTextureMaxOffset + sizeof one, &one, sizeof one);
    std::memcpy(bytes(self) + kTextureFormatOffset, &format, sizeof format);
    std::memcpy(bytes(self) + kTextureWidthOffset, &width, sizeof width);
    std::memcpy(bytes(self) + kTextureHeightOffset, &height, sizeof height);
    bytes(self)[kTexturePremultipliedOffset] = 0;
    bytes(self)[kTextureMipFlagOffset] = count > 1 ? 1 : 0;

    // Same two-level read as gl_program_cache.cpp slot_string: the slot holds a pointer to the char* entry.
    void *name_slot = &PTR_SHADER_NAME_POSITION_TEXTURE_00bc45a0;
    const char *shader_name = *reinterpret_cast<char **>(*reinterpret_cast<void **>(name_slot));
    void *cache = reinterpret_cast<void *>(cocos2d_GLProgramCache_getInstance());
    lift_string name_blob{};
    lift_string_assign(&name_blob, shader_name, std::strlen(shader_name));
    auto *program = reinterpret_cast<Ref *>(lift_icall(&PTR_getGLProgram_00baf110, cache, &name_blob));
    if (program != nullptr) {
        cocos2d_Ref_retain(program);
    }
    auto **program_slot = reinterpret_cast<Ref **>(bytes(self) + kTextureProgramOffset);
    if (*program_slot != nullptr) {
        cocos2d_Ref_release(*program_slot);
    }
    *program_slot = program;
    return 1;
}

static lift_fn_register lift_reg_texture2d_init_with_mipmaps(0x7824a8UL,
                                                             reinterpret_cast<void *>(&texture2d_init_with_mipmaps));

// Port of Texture2D::setTexParameters(_TexParams const&) (raw 0x785264). Binds the texture, applies the four
// parameters in min, mag, wrap s, wrap t order, then forwards to VolatileTextureMgr::setTexParameters.
static void texture2d_set_tex_parameters(void *self, const void *params) {
    const auto *tex_params = static_cast<const TexParams *>(params);
    std::uint32_t texture_name;
    std::memcpy(&texture_name, bytes(self) + kTextureNameOffset, sizeof texture_name);
    cocos2d_GL_bindTexture2D(texture_name);

    valk_gl_tex_parameteri(kGlTexture2D, kGlTextureMinFilter, static_cast<int>(tex_params->min));
    valk_gl_tex_parameteri(kGlTexture2D, kGlTextureMagFilter, static_cast<int>(tex_params->mag));
    valk_gl_tex_parameteri(kGlTexture2D, kGlTextureWrapS, static_cast<int>(tex_params->wrapS));
    valk_gl_tex_parameteri(kGlTexture2D, kGlTextureWrapT, static_cast<int>(tex_params->wrapT));

    cocos2d_VolatileTextureMgr_setTexParameters(reinterpret_cast<Texture2D *>(self),
                                                reinterpret_cast<_TexParams *>(const_cast<void *>(params)));
}

static lift_fn_register lift_reg_texture2d_set_tex_parameters(0x785264UL,
                                                              reinterpret_cast<void *>(&texture2d_set_tex_parameters));
