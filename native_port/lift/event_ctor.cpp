#include <cstdarg>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::Event::Event(Event::Type) (Ghidra 0x83fd84, vaddr 0x73fd84). The generator skipped the
// body and emitted only a PLT thunk (0x3bcd80) under the same C name, so this file provides both the name and the
// vaddr. Ref::Ref is called through its body (0x84f440), since the engine stub is variadic.
namespace {

void event_ctor(void *self, unsigned int type) {
    unsigned char *obj = reinterpret_cast<unsigned char *>(self);

    reinterpret_cast<void (*)(void *)>(lift_resolve(0x74f440UL))(obj);
    *reinterpret_cast<unsigned int *>(obj + 0xc) = type;
    obj[0x10] = 0;
    *reinterpret_cast<unsigned long *>(obj + 0x18) = 0;
    // The vtable slot holds the vtable's vaddr, so the vptr is that value plus 0x10.
    *reinterpret_cast<unsigned char **>(obj) = *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(0xac59c8)) + 0x10;
}

}  // namespace

// Direct callers pass the arguments as variadic, so this definition takes them the same way.
extern "C" void *event_ctor_variadic(void *self, ...) __asm__("_cocos2d_Event_Event");
extern "C" void *event_ctor_variadic(void *self, ...) {
    va_list ap;
    va_start(ap, self);
    unsigned int type = va_arg(ap, unsigned int);
    va_end(ap);
    event_ctor(self, type);
    return nullptr;
}

static lift_fn_register lift_reg_event_ctor(0x73fd84UL, reinterpret_cast<void *>(&event_ctor));
