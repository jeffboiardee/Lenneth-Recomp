// Hand port of RenderState::StateBlock destructors, reached through the Ref vtable from Ref::release.
//   ~StateBlock D2 0x77b9f0 (vaddr): tail-calls ~Ref. Runs Ref's destructor directly.
//   ~StateBlock D0 0x77b9f4 (vaddr): ~Ref, then operator delete on the object.
// The generator did not emit bodies for these, so they need host entries.

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

extern "C" void lift_delete(void *p);

namespace {

void state_block_dtor_complete(Ref *self) { cocos2d_Ref_dtor(self); }

void state_block_dtor_deleting(Ref *self) {
    cocos2d_Ref_dtor(self);
    lift_delete(self);
}

}  // namespace

static lift_fn_register lift_reg_state_block_dtor_d2(0x77b9f0UL, reinterpret_cast<void *>(&state_block_dtor_complete));
static lift_fn_register lift_reg_state_block_dtor_d0(0x77b9f4UL, reinterpret_cast<void *>(&state_block_dtor_deleting));
