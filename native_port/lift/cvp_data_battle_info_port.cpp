#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/fn_table.h"

// Faithful port of CVPDataBase::InitBattleInfo() (ELF 0x3217c8). The 96-byte table holds four 0x18-byte records.
// The 8-byte fill comes from the double at rodata 0x8c73a8, whose raw bits are 0x0000000100000000.

namespace {

template <typename T>
void put(unsigned char *base, std::size_t off, T value) {
    std::memcpy(base + off, &value, sizeof(T));
}

void cvp_data_init_battle_info(void *self) {
    unsigned char *obj = static_cast<unsigned char *>(self);
    const std::uint64_t fill = 0x0000000100000000ull;

    put<std::uint32_t>(obj, 0x950, 0);
    put<std::uint32_t>(obj, 0x994, 0);
    put<std::uint8_t>(obj, 0x94c, 0);
    put<std::uint8_t>(obj, 0x9a8, 1);
    put<std::uint64_t>(obj, 0x998, fill);
    put<std::uint64_t>(obj, 0x9ac, 0);
    put<std::uint64_t>(obj, 0x93c, 0);
    put<std::uint64_t>(obj, 0x944, 0);

    std::free(*reinterpret_cast<void **>(obj + 0x20));
    *reinterpret_cast<void **>(obj + 0x20) = nullptr;
    std::free(*reinterpret_cast<void **>(obj + 0x28));
    *reinterpret_cast<void **>(obj + 0x28) = nullptr;
    std::free(*reinterpret_cast<void **>(obj + 0x30));
    *reinterpret_cast<void **>(obj + 0x30) = nullptr;
    *reinterpret_cast<void **>(obj + 0x9a0) = nullptr;
    put<std::uint32_t>(obj, 0x870, 1);
    put<std::uint16_t>(obj, 0x939, 0);

    void *old = *reinterpret_cast<void **>(obj + 0x50);
    if (old != nullptr) {
        ::operator delete[](old);
        *reinterpret_cast<void **>(obj + 0x50) = nullptr;
    }

    unsigned char *rec = static_cast<unsigned char *>(::operator new[](0x60));
    put<std::uint32_t>(rec, 0x8, 1);
    put<std::uint64_t>(rec, 0xc, 0);
    put<std::uint32_t>(rec, 0x13, 0);
    put<std::uint32_t>(rec, 0x20, 1);
    put<std::uint64_t>(rec, 0x24, 0);
    put<std::uint32_t>(rec, 0x2b, 0);
    put<std::uint32_t>(rec, 0x38, 1);
    put<std::uint64_t>(rec, 0x3c, 0);
    put<std::uint32_t>(rec, 0x43, 0);
    put<std::uint32_t>(rec, 0x50, 1);
    put<std::uint64_t>(rec, 0x54, 0);
    put<std::uint32_t>(rec, 0x5b, 0);
    put<std::uint64_t>(rec, 0x0, fill);
    put<std::uint64_t>(rec, 0x18, fill);
    put<std::uint64_t>(rec, 0x30, fill);
    put<std::uint64_t>(rec, 0x48, fill);

    *reinterpret_cast<void **>(obj + 0x50) = rec;
    put<std::uint16_t>(obj, 0xa5d, 0);
}

lift_fn_register lift_reg_cvp_data_init_battle_info(0x3217c8UL, reinterpret_cast<void *>(&cvp_data_init_battle_info));

}  // namespace
