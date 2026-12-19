#include <cstddef>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::Image::initWithRawData (ELF 0x730ac0). The bits-per-component argument is not used by the
// original body, so it is left unnamed.
namespace {

bool image_init_with_raw_data(void *self, const unsigned char *data, long size, int width, int height,
                              int, bool premultiplied) {
    if (width == 0 || height == 0) {
        return false;
    }
    auto *b = static_cast<unsigned char *>(self);
    const std::size_t byte_size = static_cast<std::size_t>(width * height * 4);
    b[0x13c] = premultiplied ? 1 : 0;
    *reinterpret_cast<int *>(b + 0x20) = width;
    *reinterpret_cast<int *>(b + 0x24) = height;
    *reinterpret_cast<int *>(b + 0x30) = 2;
    *reinterpret_cast<std::size_t *>(b + 0x18) = byte_size;
    void *buffer = std::malloc(byte_size);
    *reinterpret_cast<void **>(b + 0x10) = buffer;
    if (buffer == nullptr) {
        return false;
    }
    std::memcpy(buffer, data, byte_size);
    return true;
}

}  // namespace

static lift_fn_register lift_reg_image_init_with_raw_data(0x730ac0UL,
                                                          reinterpret_cast<void *>(&image_init_with_raw_data));
