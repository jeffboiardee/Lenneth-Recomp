#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::Ref::~Ref() (Ghidra 0x84f45c, ELF 0x74f45c). The body is a bare return,
// and the generator emitted it without a registration, so vtable entries pointing here failed to resolve.

namespace {

void ref_dtor_port(void *self) {
    (void)self;
}

}  // namespace

static lift_fn_register lift_reg_ref_dtor_port(0x74f45cUL, reinterpret_cast<void *>(&ref_dtor_port));
