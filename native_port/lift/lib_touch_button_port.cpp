#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of Lib_TouchButton::Lib_TouchButton() (ELF 0x3a6190) and Lib_TouchButton::setTouchCircle (ELF 0x2f99a8).
// The object is 0xd0 bytes. The four std::string members at +0x48, +0x60, +0x78, and +0x90 are set to "" in the
// decompile, which is the all-zero short-string state in the NDK libc++ layout, so they are zeroed directly.

namespace {

template <typename T>
void put(void *base, unsigned long off, T value) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &value, sizeof value);
}

void lib_touch_button_ctor(void *self) {
    put<std::uint64_t>(self, 0x0, 0);
    put<std::uint32_t>(self, 0x8, 0);
    put<std::uint64_t>(self, 0x50, 0);
    put<std::uint64_t>(self, 0x48, 0);
    put<std::uint64_t>(self, 0x80, 0);
    put<std::uint64_t>(self, 0x78, 0);
    put<std::uint16_t>(self, 0xb4, 0x101);
    put<std::uint64_t>(self, 0x60, 0);
    put<std::uint64_t>(self, 0x58, 0);
    put<std::uint64_t>(self, 0x70, 0);
    put<std::uint64_t>(self, 0x68, 0);
    put<std::uint64_t>(self, 0x90, 0);
    put<std::uint64_t>(self, 0x88, 0);
    put<std::uint64_t>(self, 0xa0, 0);
    put<std::uint64_t>(self, 0x98, 0);
    put<std::uint16_t>(self, 0xb6, 0);
    put<std::uint32_t>(self, 0x3c, 0);
    put<std::uint64_t>(self, 0x40, 0);
    put<std::uint64_t>(self, 0x14, 0);
    put<std::uint64_t>(self, 0xc, 0);
    put<std::uint64_t>(self, 0x24, 0);
    put<std::uint64_t>(self, 0x1c, 0);
    put<std::uint32_t>(self, 0x2c, 0);
    put<std::uint32_t>(self, 0xb8, 0xffffffffu);
    put<std::uint32_t>(self, 0xbc, 0);
    put<std::uint8_t>(self, 0xc0, 0);
    put<std::uint16_t>(self, 0xcc, 0);
    put<std::uint64_t>(self, 0xc4, 0);
    put<std::uint8_t>(self, 0x39, 0);
    put<std::uint32_t>(self, 0xb0, 0);
    put<std::uint8_t>(self, 0xbc, 0);
    put<std::uint32_t>(self, 0xa8, 0xffffffffu);
    std::memset(static_cast<unsigned char *>(self) + 0x48, 0, 24);
    std::memset(static_cast<unsigned char *>(self) + 0x60, 0, 24);
    std::memset(static_cast<unsigned char *>(self) + 0x78, 0, 24);
    std::memset(static_cast<unsigned char *>(self) + 0x90, 0, 24);
    put<std::uint8_t>(self, 0x38, 0);
    put<std::uint8_t>(self, 0xcd, 0);
    put<std::uint64_t>(self, 0x30, 0);
}

void lib_touch_button_set_touch_circle(void *self, int x, int y, int radius) {
    put<std::uint32_t>(self, 0x8, 1);
    put<std::int32_t>(self, 0xc, x);
    put<std::int32_t>(self, 0x10, y);
    put<std::int32_t>(self, 0x14, radius);
}

// Copies a libc++ std::string blob (short or long form) into dst. A self-copy is skipped, as in the original.
void copy_std_string(void *dst, const void *src) {
    if (dst == src) return;
    const auto *bytes = static_cast<const unsigned char *>(src);
    const char *data;
    unsigned long length;
    if (bytes[0] & 1) {
        length = *reinterpret_cast<const unsigned long *>(bytes + 8);
        data = *reinterpret_cast<const char *const *>(bytes + 16);
    } else {
        length = bytes[0] >> 1;
        data = reinterpret_cast<const char *>(bytes + 1);
    }
    lift_string_assign(static_cast<lift_string *>(dst), data, length);
}

std::uint64_t std_string_size(const void *src) {
    const auto *bytes = static_cast<const unsigned char *>(src);
    return (bytes[0] & 1) ? *reinterpret_cast<const std::uint64_t *>(bytes + 8) : (bytes[0] >> 1);
}

void *lib_touch_button_set_touch_animation(void *self, void *node, const void *name, int frame, const void *label_a,
                                           const void *label_b, const void *alt_a, const void *alt_b, int wait_frames,
                                           int anchor_x, int anchor_y) {
    auto *bytes = static_cast<unsigned char *>(self);
    *reinterpret_cast<void **>(bytes) = node;
    void *ss = operator_new__(0x50, reinterpret_cast<nothrow_t *>(&PTR_nothrow_00bc58f0));
    lift_fcall(0x2e9ba8UL, ss, 0);
    *reinterpret_cast<void **>(bytes + 0x30) = ss;
    lift_fcall(0x2e9c20UL, ss, node, name, frame);
    bytes[0x38] = 1;
    copy_std_string(bytes + 0x48, label_a);
    copy_std_string(bytes + 0x60, label_b);
    put<std::int32_t>(self, 0x3c, anchor_x);
    put<std::int32_t>(self, 0x40, anchor_y);
    put<std::int32_t>(self, 0x44, 0);
    bytes[0x39] = 1;
    put<std::int32_t>(self, 0xa8, wait_frames < 0 ? 0 : wait_frames);
    if (std_string_size(alt_a) != 0 && std_string_size(alt_b) != 0) {
        bytes[0xb5] = 0;
        copy_std_string(bytes + 0x78, alt_a);
        copy_std_string(bytes + 0x90, alt_b);
    } else {
        bytes[0xb5] = 1;
        copy_std_string(bytes + 0x78, label_a);
        copy_std_string(bytes + 0x90, label_b);
    }
    lift_fcall(0x2e5f6cUL, ss, bytes + 0x78, bytes + 0x90, false, true,
               *reinterpret_cast<std::int32_t *>(bytes + 0xa8), 1.0f);
    return self;
}

static lift_fn_register lift_reg_lib_touch_button_ctor(0x3a6190UL, reinterpret_cast<void *>(&lib_touch_button_ctor));
static lift_fn_register lift_reg_lib_touch_button_set_touch_circle(
    0x2f99a8UL, reinterpret_cast<void *>(&lib_touch_button_set_touch_circle));
static lift_fn_register lift_reg_lib_touch_button_set_touch_animation(
    0x2f9bd0UL, reinterpret_cast<void *>(&lib_touch_button_set_touch_animation));

}  // namespace
