#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::CustomCommand::execute() (ELF 0x76a130). The functor lives at +0x40 and is passed as `this` to its
// operator(), which is the vtable entry at +0x30. The generated body calls that entry without the functor argument.

void cocos2d_CustomCommand_execute(CustomCommand *self) {
    auto *functor = *reinterpret_cast<unsigned char **>(reinterpret_cast<unsigned char *>(self) + 0x40);
    if (functor == nullptr) {
        return;
    }
    auto *vtable = *reinterpret_cast<unsigned char **>(functor);
    lift_icall(vtable + 0x30, functor);
}

static lift_fn_register lift_reg_cocos2d_CustomCommand_execute(
    0x76a130UL, reinterpret_cast<void *>(static_cast<void (*)(CustomCommand *)>(&cocos2d_CustomCommand_execute)));
