#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeRender (Ghidra 0x6f685c, vaddr 0x5f685c). The generated
// body calls the Director's vtable slot +0x30 (mainLoop) without passing the Director, so mainLoop reads a garbage
// `this`. This version passes the Director as the receiver.
namespace {

void native_render(void) {
    Director *director = cocos2d_Director_getInstance();
    unsigned long vtable = *reinterpret_cast<unsigned long *>(director);
    lift_icall(reinterpret_cast<void *>(vtable + 0x30), director);
}

}  // namespace

static lift_fn_register lift_reg_native_render(0x5f685cUL, reinterpret_cast<void *>(&native_render));
