#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/ghidra_shim.h"

// The lifted Android entry points (0x6f557c, 0x6f685c) call these singleton getters by C name. The
// generated bodies are C++-mangled, so each C name is defined here and forwards to the body.

Director *cocos2d_Director_getInstance(void);
undefined8 cocos2d_Application_getInstance(void);
Ref *cocos2d_GLProgramCache_getInstance(void);

extern "C" void *lift_getter_Director(void) __asm__("_cocos2d_Director_getInstance");
extern "C" void *lift_getter_Director(void) {
    return static_cast<Director *(*)()>(&cocos2d_Director_getInstance)();
}

extern "C" void *lift_getter_Application(void) __asm__("_cocos2d_Application_getInstance");
extern "C" void *lift_getter_Application(void) {
    const undefined8 app = static_cast<undefined8 (*)()>(&cocos2d_Application_getInstance)();
    return reinterpret_cast<void *>(app);
}

extern "C" void *lift_getter_GLProgramCache(void) __asm__("_cocos2d_GLProgramCache_getInstance");
extern "C" void *lift_getter_GLProgramCache(void) {
    return static_cast<Ref *(*)()>(&cocos2d_GLProgramCache_getInstance)();
}
