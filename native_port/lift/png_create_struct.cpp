// Hand port of png_create_png_struct. Ghidra splits the 0x560-byte temporary png_struct into several locals,
// so the offsets below are frame offsets relative to the struct base. The zstream fields follow zlib's z_stream
// layout on 64-bit, with zstream at 0x178 and opaque set to the png_struct itself.

#include <csetjmp>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/ghidra_shim.h"

// Asm labels need the target's C symbol prefix: "_" on Mach-O, empty on ELF.
#define LIFT_ASM_STR2(x) #x
#define LIFT_ASM_STR(x) LIFT_ASM_STR2(x)
#define LIFT_C_LABEL(name) __asm__(LIFT_ASM_STR(__USER_LABEL_PREFIX__) name)

// libpng helpers called from this port. Declared with fixed arity; the generated definitions are variadic stubs,
// which agree on AAPCS64 because every argument here is an integer or pointer.
extern "C" {
void png_set_mem_fn(void *png, void *mem_ptr, void *malloc_fn, void *free_fn);
void png_set_error_fn(void *png, void *error_ptr, void *error_fn, void *warn_fn);
void png_user_version_check(void *png, const char *user_png_ver);
void *png_malloc_warn(void *png, std::size_t n);
}

namespace {

constexpr std::size_t kPngStructSize = 0x560;

// png_struct offsets.
constexpr std::uintptr_t kPngLongjmpFn = 0x100;
constexpr std::uintptr_t kPngJmpBufPtr = 0x108;
constexpr std::uintptr_t kPngJmpBufSize = 0x110;
constexpr std::uintptr_t kPngFlags = 0x168;
constexpr std::uint32_t kPngLibraryMismatch = 0x20000;
constexpr std::uintptr_t kPngUserWidthMax = 0x494;
constexpr std::uintptr_t kPngUserHeightMax = 0x498;
constexpr std::uintptr_t kPngZalloc = 0x1b8;
constexpr std::uintptr_t kPngZfree = 0x1c0;
constexpr std::uintptr_t kPngZstreamOpaque = 0x1c8;

// Vaddrs of the longjmp, zalloc, and zfree slots in the data image.
constexpr std::uintptr_t kLongjmpVaddr = 0xac0c80;
constexpr std::uintptr_t kZallocVaddr = 0xac0390;
constexpr std::uintptr_t kZfreeVaddr = 0xac5a28;

template <typename T>
T &field(void *base, std::uintptr_t off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

template <typename T>
T image_slot(std::uintptr_t vaddr) {
    return reinterpret_cast<T>(static_cast<std::uintptr_t>(lift_load(&LIFT_DATA_AT(vaddr), 0, 8)));
}

}  // namespace

extern "C" void *lift_c_png_create_png_struct(const char *user_png_ver, void *error_ptr, void *error_fn,
                                              void *warn_fn, void *mem_ptr, void *malloc_fn, void *free_fn)
    LIFT_C_LABEL("png_create_png_struct");
extern "C" void *lift_c_png_create_png_struct(const char *user_png_ver, void *error_ptr, void *error_fn,
                                              void *warn_fn, void *mem_ptr, void *malloc_fn, void *free_fn) {
    unsigned char temp[kPngStructSize];
    std::memset(temp, 0, sizeof temp);
    field<std::uint32_t>(temp, kPngUserWidthMax) = 0x7fffffff;
    field<std::uint32_t>(temp, kPngUserHeightMax) = 0x7fffffff;
    png_set_mem_fn(temp, mem_ptr, malloc_fn, free_fn);
    png_set_error_fn(temp, error_ptr, error_fn, warn_fn);

    // The longjmp path stays wired as the original does. png_longjmp reads its target from the slot at
    // png+0x100, which is zero in the data image until the libc imports resolve, so error paths currently
    // return NULL without unwinding.
    std::jmp_buf jb;
    if (setjmp(jb) == 0) {
        field<void *>(temp, kPngJmpBufPtr) = &jb;
        field<std::uintptr_t>(temp, kPngJmpBufSize) = 0;
        field<std::uintptr_t>(temp, kPngLongjmpFn) = image_slot<std::uintptr_t>(kLongjmpVaddr);

        // png_user_version_check returns nothing and reports a mismatch by setting a flag bit.
        png_user_version_check(temp, user_png_ver);
        if ((field<std::uint32_t>(temp, kPngFlags) & kPngLibraryMismatch) == 0) {
            void *result = png_malloc_warn(temp, kPngStructSize);
            if (result != nullptr) {
                field<void *>(temp, kPngZalloc) = image_slot<void *>(kZallocVaddr);
                field<void *>(temp, kPngZfree) = image_slot<void *>(kZfreeVaddr);
                field<void *>(temp, kPngZstreamOpaque) = result;
                field<void *>(temp, kPngJmpBufPtr) = nullptr;
                field<std::uintptr_t>(temp, kPngJmpBufSize) = 0;
                field<std::uintptr_t>(temp, kPngLongjmpFn) = 0;
                std::memcpy(result, temp, kPngStructSize);
                return result;
            }
        }
    }
    return nullptr;
}
