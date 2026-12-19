#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

void cocos2d_Node_setAnchorPoint__0x7ff3fc(void *self, const float *anchor);

#define PTR_vtable_00bc32c8 LIFT_DATA_AT(0xac32c8)

// Hand port of cocos2d::Layer::create() (ELF 0x6fad00). It allocates 0x2f0 bytes, runs the Node ctor, writes the
// Layer vtable and default fields, sets the anchor to (0.5, 0.5), and calls init through vtable+0x4e8. A failed init
// deletes the object through its D0 slot (vtable+0x8). A successful object is autoreleased.

namespace {

constexpr unsigned long kLayerCreateSize = 0x2f0;
constexpr unsigned long kNodeCtorVaddr = 0x6fe070UL;
constexpr unsigned long kVptrInit = 0x4e8;
constexpr unsigned long kObjectDeleteSlot = 0x8;

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

void *vtable_slot(void *obj, unsigned long off) {
    return reinterpret_cast<void *>(*field<std::uint64_t>(obj, 0) + off);
}

void *layer_create() {
    void *layer = operator_new__(kLayerCreateSize, reinterpret_cast<nothrow_t *>(&PTR_nothrow_00bc58f0));
    if (layer == nullptr) {
        return nullptr;
    }
    lift_fcall(kNodeCtorVaddr, layer);
    *field<std::uint16_t>(layer, 0x2c0) = 0;
    *field<std::uint8_t>(layer, 0x2c2) = 0;
    *field<std::uint64_t>(layer, 0x2c8) = 0;
    *field<std::uint64_t>(layer, 0x2d0) = 0;
    *field<std::uint64_t>(layer, 0x2d8) = 0;
    *field<std::uint32_t>(layer, 0x2e0) = 0;
    *field<std::uint8_t>(layer, 0x2e4) = 1;
    *field<std::uint8_t>(layer, 0x1e2) = 1;
    *field<std::uint64_t>(layer, 0) = lift_load(&PTR_vtable_00bc32c8, 0, 8) + 0x10;

    const float anchor[2] = {0.5f, 0.5f};
    cocos2d_Node_setAnchorPoint__0x7ff3fc(layer, anchor);

    if ((lift_icall(vtable_slot(layer, kVptrInit), layer) & 1) == 0) {
        lift_icall(vtable_slot(layer, kObjectDeleteSlot), layer);
        return nullptr;
    }
    cocos2d_Ref_autorelease(reinterpret_cast<Ref *>(layer));
    return layer;
}

}  // namespace

static lift_fn_register lift_reg_cocos2d_layer_create(0x6fad00UL, reinterpret_cast<void *>(&layer_create));
