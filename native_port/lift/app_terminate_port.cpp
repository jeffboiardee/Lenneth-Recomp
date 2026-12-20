#include <cstdio>

#include "native_port/lift/fn_table.h"

// Host port of fine_lib::AndroidManager::appTerminate (ELF 0x2ef894). On the phone it calls the Java
// AppActivity.appTerminate() through JNI (the title screen's "Close the app?" -> Yes); there is no JVM here, so it
// asks the host main loop (src/game_main.cpp) to stop after the current frame, which closes the window normally.
namespace {
bool g_terminate_requested = false;
}  // namespace

extern "C" void fine_lib_AndroidManager_appTerminate(void) {
    std::fprintf(stderr, "[valkyrie] appTerminate: closing\n");
    g_terminate_requested = true;
}

bool valkyrie_app_terminate_requested() { return g_terminate_requested; }

static lift_fn_register lift_reg_app_terminate(
    0x2ef894UL, reinterpret_cast<void *>(static_cast<void (*)()>(&fine_lib_AndroidManager_appTerminate)));
