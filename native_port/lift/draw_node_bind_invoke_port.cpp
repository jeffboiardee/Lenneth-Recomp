#include <cstddef>
#include <cstdint>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of std::__ndk1::__function::__func<__bind<void (DrawNode::*)(Mat4 const&, uint), DrawNode*, Mat4, uint&>>::operator()()
// (ELF 0x6f0290). Object layout matches function_assign_bind_port.cpp: member pointer at +0x8, adjustment at +0x10, this at
// +0x18, Mat4 at +0x20, flags at +0x60. The adjustment's low bit selects a virtual call through the vtable, as in the Itanium
// C++ ABI.

namespace {

void draw_node_bind_invoke(unsigned char *obj) {
    const auto adj = *reinterpret_cast<std::intptr_t *>(obj + 0x10);
    const auto ptr = *reinterpret_cast<unsigned long *>(obj + 0x8);
    unsigned char *self = *reinterpret_cast<unsigned char **>(obj + 0x18) + (adj >> 1);
    const unsigned char *mat4 = obj + 0x20;
    const auto flags = *reinterpret_cast<std::uint32_t *>(obj + 0x60);

    unsigned long target = ptr;
    if ((adj & 1) != 0) {
        unsigned char *vtable = *reinterpret_cast<unsigned char **>(self);
        target = *reinterpret_cast<unsigned long *>(vtable + ptr);
    }
    lift_fcall(target, self, mat4, flags);
}

}  // namespace

static lift_fn_register lift_reg_draw_node_bind_invoke(0x6f0290UL, reinterpret_cast<void *>(&draw_node_bind_invoke));
