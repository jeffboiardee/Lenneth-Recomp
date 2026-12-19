#include "native_port/lift/engine_stubs.h"

#include <cstring>

// The (Size*, Size*) constructor shape has no decompiled body; the call at 0x7fe070 copies the
// two float fields of a Size. The zero-init and (w, h) bodies are generated.
void cocos2d_Size_Size(Size *self, Size *src) {
    std::memcpy(self, src, sizeof(Size));
}
