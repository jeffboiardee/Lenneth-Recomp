#pragma once

// Returns the FontManager singleton at the 0xac1d30 slot, constructing it (ctor 0x3cf5d0) on the first call. Both the
// scene-manager path and the GFontManager wrappers use it, so the ctor runs exactly once: a second run would memset
// the object and clear its layer.

#include "native_port/lift/data_image.h"
#include "native_port/lift/ghidra_shim.h"

inline void *font_manager_singleton() {
    static bool constructed = false;
    void *fontManager = reinterpret_cast<void *>(lift_load(&LIFT_DATA_AT(0xac1d30), 0, 8));
    if (!constructed) {
        lift_fcall(0x3cf5d0UL, fontManager);
        constructed = true;
    }
    return fontManager;
}
