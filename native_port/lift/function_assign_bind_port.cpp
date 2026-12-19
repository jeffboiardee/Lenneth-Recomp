#include <cstddef>
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of std::__ndk1::function<void()>::operator=(__bind<void (DrawNode::*)(Mat4 const&, uint, uint*), DrawNode*,
// ...>&&) (ELF 0x6eda1c). The bind is heap-copied into a 0x68-byte guest __func object: vptr at +0x0, member pointer at
// +0x8, this at +0x18, Mat4 at +0x20, flags at +0x60. The object is installed at the function's __f_ slot (+0x20), and the
// previous functor is destroyed: in place when it lives in the small buffer (slot +0x20), otherwise by destroy_deallocate
// (slot +0x28).

namespace {

constexpr unsigned long kFunctorVtableGotSlot = 0xac05c8UL;
constexpr std::size_t kFunctorSize = 0x68;
constexpr std::size_t kFunctorFOffset = 0x20;
constexpr unsigned long kDestroySlot = 0x20;
constexpr unsigned long kDestroyDeallocateSlot = 0x28;

void *vtable_slot(void *obj, unsigned long offset) {
    return reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(obj) + offset);
}

void *function_assign_bind(unsigned char *fn, const unsigned char *bind) {
    auto *functor = static_cast<unsigned char *>(::operator new(kFunctorSize));
    const auto *vtable = reinterpret_cast<unsigned char *>(lift_load(&LIFT_DATA_AT(kFunctorVtableGotSlot), 0, 8));
    const std::uint64_t vptr = reinterpret_cast<std::uint64_t>(vtable + 0x10);
    std::memcpy(functor, &vptr, sizeof vptr);
    std::memcpy(functor + 0x8, bind, 0x10);
    std::memcpy(functor + 0x18, bind + 0x10, sizeof(void *));
    std::memcpy(functor + 0x20, bind + 0x18, 0x40);
    std::memcpy(functor + 0x60, bind + 0x58, sizeof(std::uint32_t));

    unsigned char **slot = reinterpret_cast<unsigned char **>(fn + kFunctorFOffset);
    unsigned char *old = *slot;
    *slot = functor;
    if (old != nullptr) {
        if (old == fn) {
            lift_icall(vtable_slot(old, kDestroySlot), old);
        } else {
            lift_icall(vtable_slot(old, kDestroyDeallocateSlot), old);
        }
    }
    return fn;
}

// __func::destroy (ELF 0x6f0260) and destroy_deallocate (0x6f0268). Mat4's destructor is a no-op, and the functor is
// allocated above with host operator new, so deallocate must use host operator delete.
void functor_destroy(void *) {}

void functor_destroy_deallocate(void *functor) { ::operator delete(functor); }

}  // namespace

static lift_fn_register lift_reg_function_assign_bind(0x6eda1cUL, reinterpret_cast<void *>(&function_assign_bind));
static lift_fn_register lift_reg_functor_destroy(0x6f0260UL, reinterpret_cast<void *>(&functor_destroy));
static lift_fn_register lift_reg_functor_destroy_deallocate(0x6f0268UL,
                                                            reinterpret_cast<void *>(&functor_destroy_deallocate));
