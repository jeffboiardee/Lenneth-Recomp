#include <cstdint>
#include <cstring>
#include <new>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of fine_lib::Lib_MultiInput::Lib_MultiInput() (ELF 0x2e1400; decompile analysis/input2_decomp/0x3e1400.c).
// The decompile is 380 lines of inlined libc++ vector growth; this port writes the same end state directly.
//
// Layout (0x108 bytes, the .bss singleton at 0xb1c018):
//   +0x00 vtable            +0x18 pointer to a zeroed 0x3c-byte block (operator new[])
//   +0x20 vector<int>       5 slot states, all 0           +0x38 vector<Vec2>  5 touch positions, all Vec2::ZERO
//   +0x50 vector<bool>      5 bits, false                  +0x68 vector<bool>  5 bits, false
//   +0x80 vector<bool>      5 bits, false                  +0x98 vector<int>   5 counters, all 0
//   +0xb0 vector<float>     empty                          +0xc8 vector<Vec2>  2 entries, Vec2::ZERO
//   +0xe0 vector<Vec2>      2 entries, Vec2::ZERO          +0xf8 float 1.0f, +0xfc byte 0, +0x100 float 0, +0x104 u16 0
// Vectors use the host libc++ layout {begin, end, cap} (vector<bool>: {word*, size, cap_words}), the same assumption
// the other ports make. Buffers are sized exactly as the original growth sequence ends up (5 or 2 elements).

#define PTR_vtable_multi_input_00bc1c30 LIFT_DATA_AT(0xac1c30)

namespace {

template <typename T>
void put(void *base, unsigned long off, T v) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &v, sizeof v);
}

template <typename T>
void init_vector(void *self, unsigned long off, unsigned long count) {
    T *buf = count ? static_cast<T *>(::operator new(count * sizeof(T))) : nullptr;
    for (unsigned long i = 0; i < count; ++i) {
        buf[i] = T{};
    }
    put(self, off, buf);
    put(self, off + 8, buf + count);
    put(self, off + 16, buf + count);
}

void init_bool_vector(void *self, unsigned long off, unsigned long bits) {
    auto *words = static_cast<std::uint64_t *>(::operator new(sizeof(std::uint64_t)));
    *words = 0;
    put(self, off, words);
    put<std::uint64_t>(self, off + 8, bits);
    put<std::uint64_t>(self, off + 16, 1);
}

struct Vec2 {
    float x = 0.0f, y = 0.0f;
};

void lib_multi_input_ctor(void *self) {
    std::memset(self, 0, 0x108);
    put(self, 0x0, lift_load(&PTR_vtable_multi_input_00bc1c30, 0, 8) + 0x10);

    init_vector<int>(self, 0x20, 5);
    init_vector<Vec2>(self, 0x38, 5);
    init_bool_vector(self, 0x50, 5);
    init_bool_vector(self, 0x68, 5);
    init_bool_vector(self, 0x80, 5);
    init_vector<int>(self, 0x98, 5);
    init_vector<float>(self, 0xb0, 0);
    init_vector<Vec2>(self, 0xc8, 2);
    init_vector<Vec2>(self, 0xe0, 2);

    put(self, 0xf8, 1.0f);
    put<std::uint8_t>(self, 0xfc, 0);
    put(self, 0x100, 0.0f);
    put<std::uint16_t>(self, 0x104, 0);

    void *block = ::operator new(0x3c);
    std::memset(block, 0, 0x3c);
    put(self, 0x18, block);
}

lift_fn_register lift_reg_lib_multi_input_ctor(0x2e1400UL, reinterpret_cast<void *>(&lib_multi_input_ctor));

}  // namespace
