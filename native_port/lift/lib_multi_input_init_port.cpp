#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of fine_lib::Lib_MultiInput::initMultiTouch(cocos2d::Node*) (ELF 0x30254c). The generated body reads the
// std::bind member-pointer constants through byte-wide DAT_ macros (truncated pointers) and calls the temporaries'
// destroy() without a receiver.
//
// Each callback is a std::function temporary built on the stack: {__func vptr, member pointer (ptr, adj), this} in
// its buffer and __f_ (+0x20) pointing at the buffer, then swapped into the listener's std::function and destroyed.
//   one-by-one listener (+0x10): onTouchBegan  (+0x80)  bind<bool (Lib_MultiInput::*)(Touch*, Event*)>  PMF 0x8c7220
//                                onTouchMoved  (+0xb0)  bind<void (Lib_MultiInput::*)(Touch*, Event*)>  PMF 0x8c83c0
//                                onTouchEnded  (+0xe0)                                                   PMF 0x8c8380
//                                onTouchCancelled (+0x110)                                               PMF 0x8c8390
//   keyboard listener:           onKeyReleased (+0xb0)  bind<void (Lib_MultiInput::*)(KeyCode, Event*)>  PMF {GOT 0xac40f0, 0}
// The original sets only onKeyReleased on the keyboard listener; onKeyPressed stays empty.
namespace {

constexpr unsigned long kDirectorGetInstance = 0x73b614UL;
constexpr unsigned long kRemoveEventListener = 0x741db0UL;
constexpr unsigned long kAddSceneGraphListener = 0x742774UL;
constexpr unsigned long kTouchOneByOneCreate = 0x74ccdcUL;
constexpr unsigned long kKeyboardCreate = 0x74b970UL;
// std::function<...>::swap instantiations (the operator= bodies inline them).
constexpr unsigned long kSwapTouchBool = 0x2f6d78UL;
constexpr unsigned long kSwapTouchVoid = 0x2f6fa4UL;
constexpr unsigned long kSwapKey = 0x2f71d0UL;

unsigned long got(unsigned long vaddr) { return *reinterpret_cast<unsigned long *>(&LIFT_DATA_AT(vaddr)); }

void *event_dispatcher() {
    auto *director = reinterpret_cast<unsigned char *>(lift_fcall(kDirectorGetInstance));
    return *reinterpret_cast<void **>(director + 0xb0);
}

// Builds the bind functor in a stack std::function, swaps it into `slot`, and destroys the temporary (now holding
// the slot's previous target) the way ~function does: destroy() in place, destroy_deallocate() on the heap.
void assign_callback(unsigned long swap_fn, unsigned long vtable_got, unsigned long pmf_ptr, unsigned long pmf_adj,
                     void *self, unsigned char *slot) {
    alignas(16) unsigned long temp[6] = {};
    temp[0] = got(vtable_got) + 0x10;
    temp[1] = pmf_ptr;
    temp[2] = pmf_adj;
    temp[3] = reinterpret_cast<unsigned long>(self);
    temp[4] = reinterpret_cast<unsigned long>(temp);
    lift_fcall(swap_fn, temp, slot);
    auto *f = reinterpret_cast<unsigned long *>(temp[4]);
    if (f == temp) {
        lift_icall(reinterpret_cast<void *>(*f + 0x20), f);
    } else if (f != nullptr) {
        lift_icall(reinterpret_cast<void *>(*f + 0x28), f);
    }
}

void assign_from_rodata(unsigned long swap_fn, unsigned long vtable_got, unsigned long pmf_vaddr, void *self,
                        unsigned char *slot) {
    const auto *pmf = reinterpret_cast<const unsigned long *>(&LIFT_DATA_AT(pmf_vaddr));
    assign_callback(swap_fn, vtable_got, pmf[0], pmf[1], self, slot);
}

void lib_multi_input_init_multi_touch(unsigned char *self, void *node) {
    *reinterpret_cast<void **>(self + 0x8) = node;
    if (*reinterpret_cast<void **>(self + 0x10) != nullptr) {
        lift_fcall(kRemoveEventListener, event_dispatcher(), *reinterpret_cast<void **>(self + 0x10));
        *reinterpret_cast<void **>(self + 0x10) = nullptr;
    }
    auto *touch = reinterpret_cast<unsigned char *>(lift_fcall(kTouchOneByOneCreate));
    *reinterpret_cast<void **>(self + 0x10) = touch;
    assign_from_rodata(kSwapTouchBool, 0xac2280, 0x8c7220, self, touch + 0x80);
    assign_from_rodata(kSwapTouchVoid, 0xac4b38, 0x8c83c0, self, touch + 0xb0);
    assign_from_rodata(kSwapTouchVoid, 0xac4b38, 0x8c8380, self, touch + 0xe0);
    assign_from_rodata(kSwapTouchVoid, 0xac4b38, 0x8c8390, self, touch + 0x110);
    lift_fcall(kAddSceneGraphListener, event_dispatcher(), touch, node);

    auto *keyboard = reinterpret_cast<unsigned char *>(lift_fcall(kKeyboardCreate));
    assign_callback(kSwapKey, 0xac4b00, got(0xac40f0), 0, self, keyboard + 0xb0);
    lift_fcall(kAddSceneGraphListener, event_dispatcher(), keyboard, node);
}

}  // namespace

static lift_fn_register lift_reg_lib_multi_input_init_multi_touch(
    0x30254cUL, reinterpret_cast<void *>(&lib_multi_input_init_multi_touch));
