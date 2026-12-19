#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of LiteDraw::reset (ELF 0x3a9590) and LiteDrawScreenFill::init (ELF 0x3aa09c).
// The new DrawNode uses the nothrow operator new, as draw_node_create does. This differs from the decompile only
// on allocation failure. Its vtable is the LiteDraw variant at PTR_vtable_00bc3910+0x10.

#define PTR_vtable_00bc3910 LIFT_DATA_AT(0xac3910)
#define PTR_s_game_layer_00bc4868 LIFT_DATA_AT(0xac4868)
#define PTR_s_instance_00bc2730 LIFT_DATA_AT(0xac2730)

namespace {

constexpr unsigned long kLiteDrawNodeSize = 0x440;
constexpr unsigned long kNodeAddChildSlot = 0x200;
constexpr unsigned long kLiteDrawDestroySlot = 0x268;

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

void *vtable_slot(void *obj, unsigned long off) {
    return reinterpret_cast<void *>(*field<std::uint64_t>(obj, 0) + off);
}

void lite_draw_reset(void *self, int param, void *parent, bool keepNode) {
    void *old = *field<void *>(self, 0);
    *field<void *>(self, 0) = nullptr;
    if (old != nullptr) {
        lift_icall(vtable_slot(old, kLiteDrawDestroySlot), old, 1);
    }

    void *node = operator_new__(kLiteDrawNodeSize, reinterpret_cast<nothrow_t *>(lift_load(&PTR_nothrow_00bc58f0, 0, 8)));
    lift_fcall(0x6ecf68UL, node, 2);
    *field<void *>(node, 0x430) = self;
    *field<std::uint32_t>(node, 0x438) = 0;
    *field<std::uint64_t>(node, 0) = static_cast<std::uint64_t>(lift_load(&PTR_vtable_00bc3910, 0, 8) + 0x10);
    if ((lift_fcall(0x6ed334UL, node) & 1) != 0) {
        lift_fcall(0x74f498UL, node);
    }

    void **gameLayers = reinterpret_cast<void **>(lift_load(&PTR_s_game_layer_00bc4868, 0, 8));
    void *target = parent != nullptr ? parent : gameLayers[1];
    lift_icall(vtable_slot(target, kNodeAddChildSlot), target, node, param);

    if (keepNode) {
        *field<void *>(self, 0) = node;
    }
    lift_fcall(0x6f0068UL, node);
}

void lite_draw_screen_fill_init(int param, void *parent) {
    void *instance = reinterpret_cast<void *>(lift_load(&PTR_s_instance_00bc2730, 0, 8));
    lite_draw_reset(instance, param, parent, true);
    *field<std::uint32_t>(instance, 8) = 4;
}

}  // namespace

static lift_fn_register lift_reg_lite_draw_reset(0x3a9590UL, reinterpret_cast<void *>(&lite_draw_reset));
static lift_fn_register lift_reg_lite_draw_screen_fill_init(0x3aa09cUL, reinterpret_cast<void *>(&lite_draw_screen_fill_init));
