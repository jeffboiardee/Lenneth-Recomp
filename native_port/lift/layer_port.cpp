#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of cocos2d::Layer::Layer() (ELF 0x6fabf8), Layer::init() (ELF 0x6facc4), and
// Director::getWinSize() (ELF 0x73dd30). getWinSize returns a pointer to the Size stored at Director+0x180.
// Layer::init calls the virtual at vptr+0x150 (Node::setContentSize) with that pointer, then returns true
// regardless of the result, as the disassembly does.

void cocos2d_Node_setAnchorPoint__0x7ff3fc(void *self, const float *anchor);

#define PTR_vtable_00bc32c8 LIFT_DATA_AT(0xac32c8)

namespace {

constexpr unsigned long kLayerVptrCall = 0x150;
constexpr unsigned long kDirectorWinSize = 0x180;

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

// Vtable pointer as the object stores it: the PTR_vtable value plus 0x10.
std::uint64_t vtable_value(const void *ptrSlot) {
    return lift_load(ptrSlot, 0, 8) + 0x10;
}

void layer_ctor(void *self) {
    cocos2d_Node_Node(reinterpret_cast<Node *>(self));
    *field<std::uint16_t>(self, 0x2c0) = 0;
    *field<std::uint8_t>(self, 0x2c2) = 0;
    *field<std::uint64_t>(self, 0x2c8) = 0;
    *field<std::uint64_t>(self, 0x2d8) = 0;
    *field<std::uint64_t>(self, 0x2d0) = 0;
    *field<std::uint32_t>(self, 0x2e0) = 0;
    *field<std::uint8_t>(self, 0x2e4) = 1;
    *field<std::uint8_t>(self, 0x1e2) = 1;
    *field<std::uint64_t>(self, 0) = vtable_value(&PTR_vtable_00bc32c8);

    const float anchor[2] = {0.5f, 0.5f};
    cocos2d_Node_setAnchorPoint__0x7ff3fc(self, anchor);
}

long layer_init(void *self) {
    long director = lift_fcall(0x73b614UL);
    long winSize = lift_fcall(0x73dd30UL, reinterpret_cast<void *>(director));
    std::uint64_t vptr = *field<std::uint64_t>(self, 0);
    lift_icall(reinterpret_cast<void *>(vptr + kLayerVptrCall), self, winSize);
    return 1;
}

void *director_get_win_size(void *self) {
    return static_cast<unsigned char *>(self) + kDirectorWinSize;
}

static lift_fn_register lift_reg_layer_ctor(0x6fabf8UL, reinterpret_cast<void *>(&layer_ctor));
static lift_fn_register lift_reg_layer_init(0x6facc4UL, reinterpret_cast<void *>(&layer_init));
static lift_fn_register lift_reg_director_get_win_size(0x73dd30UL,
                                                       reinterpret_cast<void *>(&director_get_win_size));

}  // namespace
