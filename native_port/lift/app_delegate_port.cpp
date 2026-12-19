#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of AppDelegate::applicationDidFinishLaunching (Ghidra 0x3ded60, vaddr 0x2ded60).
// Option B stand-ins: the fine_lib Lib_Display fit, cricocos2d LibraryContext, and Lib_CPKManager are
// not lifted. The startup scene comes from Lib_SystemInitManager::createScene (vaddr 0x2df6c4, see
// lib_system_init_manager_port.cpp). The GLView fallback is omitted because nativeInit creates the view
// before Application::run.
void cocos2d_Director_runWithScene(Director *self, Scene *scene);

namespace {

long app_delegate_did_finish_launching(void *self) {
    (void)self;
    long director = reinterpret_cast<long>(cocos2d_Director_getInstance());
    unsigned char *d = reinterpret_cast<unsigned char *>(director);

    d[0x109] = 0;

    char *config = reinterpret_cast<char *>(lift_load(&LIFT_DATA_AT(0xac0fd0), 0, 8));
    int fps = *reinterpret_cast<int *>(config + 0x78);
    if (fps > 60) {
        fps = 60;
    }
    if (fps <= 0) {
        fps = 30;
    }
    float interval = 1.0f / static_cast<float>(fps);
    unsigned long vtable = *reinterpret_cast<unsigned long *>(director);
    lift_icall(reinterpret_cast<void *>(vtable + 0x18), interval, director);

    cocos2d_Director_runWithScene(reinterpret_cast<Director *>(director),
                                  reinterpret_cast<Scene *>(lift_fcall(0x2df6c4UL)));
    return 1;
}

static lift_fn_register lift_reg_app_delegate_did_finish_launching(0x2ded60UL,
                                                                   reinterpret_cast<void *>(&app_delegate_did_finish_launching));

}  // namespace
