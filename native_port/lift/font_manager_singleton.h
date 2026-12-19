#pragma once

// Returns the FontManager singleton at the 0xac1d30 slot, constructing it (ctor 0x3cf5d0) on the first call. Both the
// scene-manager path and the GFontManager wrappers use it, so the ctor runs exactly once: a second run would memset
// the object and clear its layer.

#include "native_port/lift/data_image.h"
#include "native_port/lift/ghidra_shim.h"

inline void *font_manager_singleton() {
    // Shares the original's function-local static guard (GOT 0xac2a90) with Lib_SceneManager::init (generated/0x3df8e0.c),
    // so whichever runs first constructs the object.
    auto *guard = reinterpret_cast<unsigned char *>(lift_load(&LIFT_DATA_AT(0xac2a90), 0, 8));
    void *fontManager = reinterpret_cast<void *>(lift_load(&LIFT_DATA_AT(0xac1d30), 0, 8));
    if ((guard[0] & 1) == 0) {
        lift_fcall(0x3cf5d0UL, fontManager);
        guard[0] = 1;
    }
    return fontManager;
}
