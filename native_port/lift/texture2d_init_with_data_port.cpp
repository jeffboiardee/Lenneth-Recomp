// Hand port of cocos2d::Texture2D::initWithData(void const*, long, PixelFormat, int, int, Size const&) (ELF 0x782450).
// It wraps the data in a single MipmapInfo and forwards to initWithMipmaps (ELF 0x7824a8, hand-ported in
// lift/texture2d_init_with_image_port.cpp); the content size argument is unused by the original.
// The PLT thunk body generated/0x3ba4b0.c is excluded: Ghidra gave it no parameters, so it dropped them.
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

struct MipmapInfo {
    unsigned char *address;
    int len;
};

constexpr unsigned long kInitWithMipmaps = 0x7824a8UL;

long texture2d_init_with_data(void *self, const void *data, long dataLen, int format, int width, int height,
                              const void * /*contentSize*/) {
    MipmapInfo mip{static_cast<unsigned char *>(const_cast<void *>(data)), static_cast<int>(dataLen)};
    return lift_fcall(kInitWithMipmaps, self, static_cast<void *>(&mip), 1u, format, width, height);
}

}  // namespace

static lift_fn_register lift_reg_texture2d_init_with_data(0x782450UL, reinterpret_cast<void *>(&texture2d_init_with_data));
