// Hand port of the libpng read-path functions that Ghidra could not lift cleanly: png_set_read_fn,
// png_read_chunk_header, png_set_sPLT, and png_free_jmpbuf. Offsets are into png_struct and png_info as the
// binary uses them. Each function is bound to its original C symbol name.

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

// libpng helpers called from these ports. Declared with fixed arity; the generated definitions are variadic
// stubs, which agree with these on AAPCS64 because every argument here is an integer or pointer.
extern "C" {
void png_read_data(void *png, void *buf, std::size_t n);
void png_error(void *png, const char *msg);
std::uint32_t png_get_uint_31(void *png, const unsigned char *buf);
void png_reset_crc(void *png);
void png_calculate_crc(void *png, const unsigned char *buf, std::size_t n);
void png_check_chunk_name(void *png, std::uint32_t name);
void png_warning(void *png, const char *msg);
void png_app_error(void *png, const char *msg);
void png_chunk_report(void *png, const char *msg, int level);
void *png_malloc_base(void *png, std::size_t n);
void *png_malloc_array(void *png, int count, std::size_t size);
void *png_realloc_array(void *png, void *old, int old_count, unsigned long add_count, std::size_t size);
void png_free(void *png, void *ptr);
}

namespace {

// png_struct offsets.
constexpr std::uintptr_t kPngWriteDataFn = 0x130;
constexpr std::uintptr_t kPngReadDataFn = 0x138;
constexpr std::uintptr_t kPngIoPtr = 0x140;
constexpr std::uintptr_t kPngFlags2d8 = 0x2d8;
constexpr std::uintptr_t kPngJmpFn = 0x100;
constexpr std::uintptr_t kPngJmpBufPtr = 0x108;
constexpr std::uintptr_t kPngJmpSet = 0x110;
constexpr std::uintptr_t kPngChunkName = 0x250;
constexpr std::uintptr_t kPngChunkState = 0x4e4;

// png_info offsets.
constexpr std::uintptr_t kInfoFlags = 0x8;
constexpr std::uintptr_t kInfoValid = 0x11c;
constexpr std::uintptr_t kInfoSpltEntries = 0x130;
constexpr std::uintptr_t kInfoSpltCount = 0x138;

constexpr std::uint32_t kInfoSpltFlag = 0x2000;
constexpr std::uint32_t kInfoSpltValid = 0x20;

// Entry stride for the caller's png_sPLT_t array and the stored png_sPLT_t, and the stored sPLT entry size.
constexpr std::size_t kSpltStride = 0x20;
constexpr std::size_t kSpltEntrySize = 10;

// Offsets within one stored png_sPLT_t (0x20 bytes): name, depth, entries, and entry count.
constexpr std::uintptr_t kSpltDepth = 8;
constexpr std::uintptr_t kSpltEntriesPtr = 0x10;
constexpr std::uintptr_t kSpltCount = 0x18;

// Vaddrs of the default read callback and longjmp import slots in the data image.
constexpr std::uintptr_t kDefaultReadDataVaddr = 0xac2370;
constexpr std::uintptr_t kLongjmpVaddr = 0xac0c80;

template <typename T>
T &field(void *base, std::uintptr_t off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

}  // namespace

extern "C" void lift_c_png_set_read_fn(void *png, void *io_ptr, void *read_fn) LIFT_C_LABEL("png_set_read_fn");
extern "C" void lift_c_png_set_read_fn(void *png, void *io_ptr, void *read_fn) {
    if (png == nullptr) return;
    field<void *>(png, kPngIoPtr) = io_ptr;
    if (read_fn == nullptr) {
        read_fn = reinterpret_cast<void *>(static_cast<std::uintptr_t>(lift_load(&LIFT_DATA_AT(kDefaultReadDataVaddr), 0, 8)));
    }
    field<void *>(png, kPngReadDataFn) = read_fn;
    if (field<void *>(png, kPngWriteDataFn) != nullptr) {
        field<void *>(png, kPngWriteDataFn) = nullptr;
        png_warning(png, "Can't set both read_data_fn and write_data_fn in the same structure");
    }
    field<std::uint64_t>(png, kPngFlags2d8) = 0;
}

// Forwards the caller's buffer and length to the read callback. The generated body at 0x9601ec takes only the png
// pointer, so the callback received garbage arguments.
extern "C" void lift_c_png_read_data(void *png, void *buf, std::size_t n) LIFT_C_LABEL("png_read_data");
extern "C" void lift_c_png_read_data(void *png, void *buf, std::size_t n) {
    void *read_fn = field<void *>(png, kPngReadDataFn);
    if (read_fn == nullptr) {
        png_error(png, "Call to NULL read function");
    }
    lift_fcall(reinterpret_cast<std::uintptr_t>(read_fn), png, buf, n);
}

// Returns the chunk length. Ghidra's void signature dropped it, but the caller at 0x95cf9c reads it.
extern "C" std::uint32_t lift_c_png_read_chunk_header(void *png) LIFT_C_LABEL("png_read_chunk_header");
extern "C" std::uint32_t lift_c_png_read_chunk_header(void *png) {
    unsigned char buf[8];
    field<std::uint32_t>(png, kPngChunkState) = 0x21;
    png_read_data(png, buf, sizeof buf);
    std::uint32_t length = png_get_uint_31(png, buf);
    std::uint32_t name = (static_cast<std::uint32_t>(buf[4]) << 24) | (static_cast<std::uint32_t>(buf[5]) << 16) |
                         (static_cast<std::uint32_t>(buf[6]) << 8) | static_cast<std::uint32_t>(buf[7]);
    field<std::uint32_t>(png, kPngChunkName) = name;
    png_reset_crc(png);
    png_calculate_crc(png, buf + 4, 4);
    png_check_chunk_name(png, name);
    field<std::uint32_t>(png, kPngChunkState) = 0x41;
    return length;
}

extern "C" void lift_c_png_set_sPLT(void *png, void *info, const void *entries, unsigned long count)
    LIFT_C_LABEL("png_set_sPLT");
extern "C" void lift_c_png_set_sPLT(void *png, void *info, const void *entries, unsigned long count) {
    const std::int32_t n = static_cast<std::int32_t>(count);
    if (png == nullptr || info == nullptr || n <= 0 || entries == nullptr) return;

    void *grown = png_realloc_array(png, field<void *>(info, kInfoSpltEntries), field<std::int32_t>(info, kInfoSpltCount),
                                    count, kSpltStride);
    if (grown == nullptr) {
        png_chunk_report(png, "too many sPLT chunks", 1);
        return;
    }
    png_free(png, field<void *>(info, kInfoSpltEntries));
    field<void *>(info, kInfoSpltEntries) = grown;
    field<std::uint32_t>(info, kInfoValid) |= kInfoSpltValid;

    unsigned char *dst = static_cast<unsigned char *>(grown) +
                         static_cast<std::size_t>(field<std::int32_t>(info, kInfoSpltCount)) * kSpltStride;
    const unsigned char *src = static_cast<const unsigned char *>(entries);
    for (std::int32_t i = 0; i < n; ++i, src += kSpltStride) {
        const char *name = *reinterpret_cast<const char *const *>(src);
        const void *items = *reinterpret_cast<const void *const *>(src + kSpltEntriesPtr);
        if (name == nullptr || items == nullptr) {
            png_app_error(png, "png_set_sPLT: invalid sPLT");
            continue;
        }

        *(dst + kSpltDepth) = src[kSpltDepth];
        std::size_t len = std::strlen(name);
        void *name_copy = png_malloc_base(png, len + 1);
        *reinterpret_cast<void **>(dst) = name_copy;
        if (name_copy != nullptr) {
            std::memcpy(name_copy, name, len + 1);
            std::int32_t item_count = *reinterpret_cast<const std::int32_t *>(src + kSpltCount);
            void *stored = png_malloc_array(png, item_count, kSpltEntrySize);
            field<void *>(dst, kSpltEntriesPtr) = stored;
            if (stored != nullptr) {
                field<std::int32_t>(dst, kSpltCount) = item_count;
                std::memcpy(stored, items, static_cast<std::size_t>(item_count) * kSpltEntrySize);
                field<std::uint32_t>(info, kInfoFlags) |= kInfoSpltFlag;
                field<std::int32_t>(info, kInfoSpltCount) += 1;
                dst += kSpltStride;
                continue;
            }
            png_free(png, *reinterpret_cast<void **>(dst));
            *reinterpret_cast<void **>(dst) = nullptr;
        }
        png_chunk_report(png, "sPLT out of memory", 1);
        return;
    }
}

// Mirrors the decompiled control flow: the setjmp only runs when a previous jump buffer is set. The longjmp
// slot is loaded from the data image, where imported libc symbols are zero, so png_longjmp will skip the jump
// until imports are resolved to host functions.
extern "C" void lift_c_png_free_jmpbuf(void *png) LIFT_C_LABEL("png_free_jmpbuf");
extern "C" void lift_c_png_free_jmpbuf(void *png) {
    if (png == nullptr) return;
    void *saved = field<void *>(png, kPngJmpBufPtr);
    std::jmp_buf jump;
    if (saved != nullptr && field<void *>(png, kPngJmpSet) != nullptr && png != saved &&
        setjmp(jump) == 0) {
        field<std::jmp_buf *>(png, kPngJmpBufPtr) = &jump;
        field<std::uint64_t>(png, kPngJmpSet) = 0;
        field<std::uint64_t>(png, kPngJmpFn) = lift_load(&LIFT_DATA_AT(kLongjmpVaddr), 0, 8);
        png_free(png, saved);
    }
    field<std::uint64_t>(png, kPngJmpSet) = 0;
    field<std::uint64_t>(png, kPngJmpBufPtr) = 0;
    field<std::uint64_t>(png, kPngJmpFn) = 0;
}
