#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Node::Node(), Ghidra 0x7fe070 (vaddr 0x6fe070). The generated body is excluded in
// CMakeLists.txt because it does not compile on the host. The Scene and Camera ports depend on this ctor.
// The Node layout is the one the generated body writes.

namespace {

template <typename T>
T *at(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

void put64(void *base, unsigned long off, std::uint64_t value) {
    std::memcpy(at<void>(base, off), &value, 8);
}

std::uint64_t get64(const void *base, unsigned long off) {
    std::uint64_t value;
    std::memcpy(&value, static_cast<const unsigned char *>(base) + off, 8);
    return value;
}

// Byte-level copy of the Ghidra decompile (the 3-byte block at +0x1f2..+0x1f7).
void copy_color_bytes(void *self, const unsigned char *src) {
    unsigned char *node = static_cast<unsigned char *>(self);
    std::memcpy(node + 0x1f2, src, 2);
    node[0x1f4] = src[2];
    std::memcpy(node + 0x1f5, src, 2);
    node[0x1f7] = src[2];
}

}  // namespace

void cocos2d_Node_Node(Node *self) {
    void *node = self;
    cocos2d_Ref_Ref(reinterpret_cast<Ref *>(self));
    const auto vtable = reinterpret_cast<unsigned char *>(lift_load(&PTR_vtable_00bc31f0, 0, 8));
    put64(node, 0x14, 0);
    put64(node, 0xc, 0);
    put64(node, 0, reinterpret_cast<std::uint64_t>(vtable + 0x10));

    cocos2d_Quaternion_Quaternion(at<Quaternion>(node, 0x1c));
    // NEON_fmov(0x3f800000, 4): two 1.0f lanes.
    put64(node, 0x2c, 0x3f8000003f800000ULL);
    put64(node, 0x38, 0);
    put64(node, 0x40, 0);
    put64(node, 0x46, 0);
    put64(node, 0x58, 0);
    put64(node, 0x60, 0);
    *at<std::uint32_t>(node, 0x34) = 0x3f800000u;
    put64(node, 0x50, 0);

    cocos2d_Size_Size(at<Size>(node, 0x68), reinterpret_cast<Size *>(&PTR_ZERO_00bc2620));
    put64(node, 0x70, 1);
    cocos2d_Mat4_Mat4(at<Mat4>(node, 0x74));
    cocos2d_Mat4_Mat4(at<Mat4>(node, 0xb4));
    put64(node, 0xf4, 1);
    cocos2d_Mat4_Mat4(at<Mat4>(node, 0xf8));
    put64(node, 0x138, 1);
    put64(node, 0x140, 0);
    *at<std::uint16_t>(node, 0x148) = 0x100;
    put64(node, 0x158, 0);
    put64(node, 0x150, 0);
    put64(node, 0x168, 0);
    put64(node, 0x160, 0);
    put64(node, 0x178, 0);
    put64(node, 0x170, 0);
    *at<std::uint32_t>(node, 0x188) = 0xffffffffu;
    lift_string_lift_string(at<lift_string>(node, 0x190), "");
    *at<std::uint32_t>(node, 0x1e0) = 0x100;

    const auto white = reinterpret_cast<const unsigned char *>(lift_load(&PTR_WHITE_00bc3bb8, 0, 8));
    put64(node, 0x1b0, 0);
    put64(node, 0x1a8, 0);
    put64(node, 0x1c0, 0);
    put64(node, 0x1b8, 0);
    put64(node, 0x1e4, 0);
    put64(node, 0x1e8, 0);
    *at<std::uint16_t>(node, 0x1f0) = 0xffff;
    copy_color_bytes(node, white);
    *at<std::uint32_t>(node, 0x1f8) = 0x10000;
    put64(node, 0x220, 0);
    put64(node, 0x250, 0);
    put64(node, 0x280, 0);
    put64(node, 0x2b0, 0);

    void *director = cocos2d_Director_getInstance();
    *at<void *>(node, 0x180) = director;
    auto *dispatcherA = *at<Ref *>(director, 0xa8);
    *at<Ref *>(node, 0x1d0) = dispatcherA;
    cocos2d_Ref_retain(dispatcherA);
    auto *dispatcherB = *at<Ref *>(*at<void *>(node, 0x180), 0xa0);
    *at<Ref *>(node, 0x1c8) = dispatcherB;
    cocos2d_Ref_retain(dispatcherB);
    auto *dispatcherC = *at<Ref *>(*at<void *>(node, 0x180), 0xb0);
    *at<Ref *>(node, 0x1d8) = dispatcherC;
    cocos2d_Ref_retain(dispatcherC);

    // Identity matrix copies. The first block reads the raw pointer slot's bytes, as the decompile does; the
    // second reads through the identity pointer.
    const auto identitySlot = reinterpret_cast<const unsigned char *>(&LIFT_DATA_AT(0xac2df0));
    const auto identity = reinterpret_cast<const unsigned char *>(lift_load(&PTR_IDENTITY_00bc2df0, 0, 8));
    put64(node, 0x120, get64(identitySlot, 0x28));
    put64(node, 0x118, get64(identitySlot, 0x20));
    put64(node, 0x130, get64(identitySlot, 0x38));
    put64(node, 0x128, get64(identitySlot, 0x30));
    put64(node, 0x100, get64(identitySlot, 8));
    put64(node, 0xf8, get64(identity, 0));
    put64(node, 0x110, get64(identitySlot, 0x18));
    put64(node, 0x108, get64(identitySlot, 0x10));

    put64(node, 0xdc, get64(identity, 0x28));
    put64(node, 0xd4, get64(identity, 0x20));
    put64(node, 0xec, get64(identity, 0x38));
    put64(node, 0xe4, get64(identity, 0x30));
    put64(node, 0xbc, get64(identity, 8));
    put64(node, 0xb4, get64(identity, 0));
    put64(node, 0xcc, get64(identity, 0x18));
    put64(node, 0xc4, get64(identity, 0x10));
}

static lift_fn_register lift_reg_cocos2d_Node_Node(0x6fe070UL, reinterpret_cast<void *>(&cocos2d_Node_Node));
