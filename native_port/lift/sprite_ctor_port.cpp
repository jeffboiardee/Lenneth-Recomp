#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of cocos2d::PolygonInfo::PolygonInfo() (ELF 0x720d70) and cocos2d::Sprite::Sprite() (ELF 0x714fa0).
// Offsets are bytes, as in the Ghidra decompile. The Rect copy in PolygonInfo reads the zero Rect at
// PTR_ZERO_00bbff08 through its address, the same convention node_ctor_port.cpp uses for PTR_ZERO_00bc2620.

void cocos2d_V3F_C4B_T2F_Quad_V3F_C4B_T2F_Quad(void *self);

namespace {

template <typename T>
T *at(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

void put64(void *base, unsigned long off, std::uint64_t value) {
    std::memcpy(at<void>(base, off), &value, 8);
}

void polygon_info_ctor(void *self) {
    std::memcpy(self, &LIFT_DATA_AT(0xabff08), 16);
    lift_string_lift_string(at<lift_string>(self, 0x10), "");
    put64(self, 0x30, 0);
    put64(self, 0x38, 0);
    *at<std::uint8_t>(self, 0x40) = 1;
    put64(self, 0x28, 0);
}

void sprite_ctor(void *self) {
    cocos2d_Node_Node(reinterpret_cast<Node *>(self));
    const auto vtable = reinterpret_cast<unsigned char *>(lift_load(&LIFT_DATA_AT(0xac4488), 0, 8));
    put64(self, 0x2c8, 0);
    put64(self, 0x2d8, 0);
    put64(self, 0x2d0, 0);
    put64(self, 0, reinterpret_cast<std::uint64_t>(vtable + 0x10));
    put64(self, 0x2c0, reinterpret_cast<std::uint64_t>(vtable + 0x638));
    *at<std::uint32_t>(self, 0x2df) = 0;

    cocos2d_Mat4_Mat4(at<Mat4>(self, 0x2e4));
    put64(self, 0x324, 0);
    put64(self, 0x338, 0);
    put64(self, 0x330, 0);

    lift_fcall(0x78be10UL, at<TrianglesCommand>(self, 0x340));
    cocos2d_Rect_Rect(at<Rect>(self, 0x3d8));
    *at<std::uint8_t>(self, 0x3e8) = 0;

    // Zeroed quad and attribute slots that the V3F quad ctor below does not overwrite.
    const unsigned long zeroed[] = {0x3f4, 0x3ec, 0x404, 0x3fc, 0x414, 0x40c, 0x424, 0x41c, 0x434,
                                    0x42c, 0x444, 0x43c, 0x454, 0x44c, 0x45c};
    for (unsigned long off : zeroed) {
        put64(self, off, 0);
    }
    cocos2d_V3F_C4B_T2F_Quad_V3F_C4B_T2F_Quad(at<void>(self, 0x404));

    polygon_info_ctor(at<void>(self, 0x468));
    put64(self, 0x4b8, 0);
    put64(self, 0x4c8, 0);
    put64(self, 0x4c0, 0);
    *at<std::uint32_t>(self, 0x4b0) = 0x1000000u;
    *at<std::uint32_t>(self, 0x4d0) = 0;
}

}  // namespace

static lift_fn_register lift_reg_polygon_info_ctor(0x720d70UL, reinterpret_cast<void *>(&polygon_info_ctor));
static lift_fn_register lift_reg_sprite_ctor(0x714fa0UL, reinterpret_cast<void *>(&sprite_ctor));
