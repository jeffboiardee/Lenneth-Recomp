// Hand port of png_error (Ghidra 0x958798). The generated body reaches stderr through a data-image offset that
// does not point at a valid FILE, so the libpng message is dropped and the process aborts silently in png_longjmp.

#include <cstdint>
#include <cstdio>
#include <cstdlib>

#include "native_port/lift/ghidra_shim.h"

// Asm labels need the target's C symbol prefix: "_" on Mach-O, empty on ELF.
#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

namespace {
constexpr std::uintptr_t kPngErrorFnOffset = 0x118;
}  // namespace

extern "C" void lift_c_png_longjmp(void *png, long value) LIFT_C_LABEL("png_longjmp");
extern "C" void lift_c_png_longjmp(void *png, long value) {
    constexpr std::uintptr_t kPngJmpFnOffset = 0x100;
    constexpr std::uintptr_t kPngJmpBufOffset = 0x108;
    auto *base = static_cast<unsigned char *>(png);
    if (base != nullptr && *reinterpret_cast<void **>(base + kPngJmpFnOffset) != nullptr &&
        *reinterpret_cast<long *>(base + kPngJmpBufOffset) != 0) {
        lift_icall(base + kPngJmpFnOffset, value);
    }
    std::fprintf(stderr, "png_longjmp abort: caller=%p png=%p jmpbuf=%#lx value=%ld\n", __builtin_return_address(0),
                 png, static_cast<unsigned long>(*reinterpret_cast<long *>(base + kPngJmpBufOffset)), value);
    std::abort();
}

extern "C" void lift_c_png_error(void *png, const char *msg) LIFT_C_LABEL("png_error");
extern "C" void lift_c_png_error(void *png, const char *msg) {
    if (png != nullptr && *reinterpret_cast<void **>(static_cast<unsigned char *>(png) + kPngErrorFnOffset) != nullptr) {
        lift_icall(static_cast<unsigned char *>(png) + kPngErrorFnOffset);
    }
    std::fprintf(stderr, "libpng error: %s\n", msg != nullptr ? msg : "undefined");
    lift_c_png_longjmp(png, 1);
}
