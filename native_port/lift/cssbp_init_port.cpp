#include <cstdint>
#include <cstdio>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of CSSBPManager::GetSSBP (ELF 0x2e3ee0), CSprSSBP::init (ELF 0x2e43b8), and
// CSprSSBP::StInfoSSAE::init (ELF 0x2e54e0). Offsets are byte offsets from the decompile. Each StInfoSSAE entry is
// 0x3138 bytes. CSprSSBP::init's inline per-entry loop writes the same fields as StInfoSSAE::init's array loop, and
// StInfoSSAE::init runs after it, so the inline loop is subsumed and not ported separately.

#define DAT_009c7360 LIFT_DATA_AT(0x8c7360)
#define DAT_009c7368 LIFT_DATA_AT(0x8c7368)
#define DAT_00c1e308 LIFT_DATA_AT(0xb1e308)

namespace {

constexpr std::uint64_t kOneF = 0x3f800000;               // (1.0f, 0.0f) as one 64-bit store
constexpr std::uint64_t kOneOneF = 0x3f8000003f800000;   // (1.0f, 1.0f): fmov v8.2s, #1.0 (disasm 0x2e5518)
constexpr std::size_t kStInfoSSAESize = 0x3138;
constexpr std::size_t kSSAEEntryCount = 0x94;
constexpr std::size_t kSSAEArrayBytes = 0x1c7468;
constexpr std::size_t kCSprSSBPSize = 0xa0;
constexpr std::size_t kCampNamePtrTable = 0xa79278;
constexpr std::size_t kCSSBPSlotCount = 0xc;

// Byte offsets within StInfoSSAE that the decompile clears one byte at a time.
constexpr std::size_t kZeroedFlagOffsets[] = {
    0xc8, 0xe8, 0x108, 0x128, 0x148, 0x168, 0x188, 0x1a8, 0x1c8, 0x1e8, 0x208, 0x228, 0x248, 0x268, 0x288, 0x2a8,
    0x2c8, 0x2e8, 0x308, 0x328, 0x348, 0x368, 0x388, 0x3a8, 0x3c8, 0x3e8, 0x408, 0x428, 0x448, 0x468, 0x488, 0x4a8,
};

template <typename T>
void put(void *base, std::size_t off, T value) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &value, sizeof value);
}

template <typename T>
T get(const void *base, std::size_t off) {
    T value;
    std::memcpy(&value, static_cast<const unsigned char *>(base) + off, sizeof value);
    return value;
}

void *nothrow_tag() {
    return reinterpret_cast<void *>(lift_load(&PTR_nothrow_00bc58f0, 0, 8));
}

// CSprSSBP::StInfoSSAE::init (ELF 0x2e54e0).
void st_info_ssae_init(void *self) {
    put<std::uint16_t>(self, 4, 0);
    put<std::uint8_t>(self, 0x30d8, 0);
    put<std::uint64_t>(self, 0x3c, 0);
    put<std::uint32_t>(self, 0x30d4, 0);
    put<std::uint64_t>(self, 0x30, 0);
    put<std::uint8_t>(self, 0xa4, 0);
    put<std::uint8_t>(self, 0xa1, 1);
    put<std::uint32_t>(self, 8, 0);
    put<std::uint32_t>(self, 0x44, 0);
    put<std::uint64_t>(self, 0x5c, kOneF);
    put<std::uint64_t>(self, 0x54, kOneOneF);  // scale x, y
    put<std::uint64_t>(self, 0x64, 0);
    put<std::uint32_t>(self, 0x18, 0);
    put<std::uint32_t>(self, 0x50, 0);
    put<std::uint32_t>(self, 0x6c, 0xffffffff);
    put<std::uint32_t>(self, 0x94, 1);
    put<std::uint16_t>(self, 0xa2, 0);
    put<std::uint8_t>(self, 0xa0, 0);
    put<std::uint64_t>(self, 0x98, 0);
    put<std::uint32_t>(self, 0x38, 0xffffffff);
    put<std::uint32_t>(self, 0x4c8, 0);
    put<std::uint64_t>(self, 0x48, get<std::uint64_t>(self, 0x3c));
    std::memset(static_cast<unsigned char *>(self) + 0x4d0, 0, 0x400);

    const std::uint64_t word_a = lift_load(&DAT_009c7360, 0, 8);
    const std::uint64_t word_b = lift_load(&DAT_009c7368, 0, 8);
    put<std::uint32_t>(self, 0x30d0, 0);
    for (std::size_t i = 0, off = 0x91c; i != 0x80; ++i, off += 0x50) {
        put<std::uint32_t>(self, off - 0x4c, 0);
        put<std::uint64_t>(self, off - 0x3c, 0);
        put<std::uint64_t>(self, off - 0x44, 0);
        put<std::uint32_t>(self, off - 0x2c, 0x26);
        put<std::uint64_t>(self, off - 0x34, word_a);
        put<std::uint8_t>(self, off - 0x28, 0);
        put<std::uint64_t>(self, off - 0x24, 0);
        put<std::uint8_t>(self, off - 0x1c, 0);
        put<std::uint32_t>(self, off, 0x3f800000);
        put<std::uint64_t>(self, off - 0x10, kOneOneF);  // text part scale x, y (stp d8, d2 at 0x2e55c8)
        put<std::uint64_t>(self, off - 8, 0);
        put<std::uint64_t>(self, off - 0x18, word_b);
    }

    put<std::uint64_t>(self, 0x70, 0);
    put<std::uint64_t>(self, 0x7c, 0);
    put<std::uint64_t>(self, 0x3128, 0);
    put<std::uint64_t>(self, 0x88, 0);
    put<std::uint32_t>(self, 0xc4, 0);
    for (std::size_t off : kZeroedFlagOffsets) {
        put<std::uint8_t>(self, off, 0);
    }
    put<std::uint32_t>(self, 0x14, 0);
    put<std::uint8_t>(self, 0x1c, 0);
    put<std::uint8_t>(self, 6, 0);
    put<std::uint64_t>(self, 0x3100, 0);
    put<std::uint32_t>(self, 0x90, 0);
    put<std::uint8_t>(self, 0x30f4, 0);
    put<std::uint32_t>(self, 0x30f8, 0);
    put<std::uint32_t>(self, 0xc, 0);
    put<std::uint16_t>(self, 0x10, 0);
    put<std::uint64_t>(self, 0x20, 0);
    put<std::uint32_t>(self, 0x28, 0);
    put<std::uint64_t>(self, 0x30e8, 0);
    put<std::uint64_t>(self, 0x30e0, 0);
}

// CSprSSBP::init (ELF 0x2e43b8). Allocates the entry array with a count in its first 8 bytes, then assigns each entry
// an ID from the global DAT_00c1e308 and advances the global by the entry count.
void csprssbp_init(void *self) {
    auto *alloc = static_cast<unsigned char *>(operator_new__(kSSAEArrayBytes, reinterpret_cast<nothrow_t *>(nothrow_tag())));
    put<std::uint64_t>(alloc, 0, kSSAEEntryCount);
    unsigned char *entries = alloc + 8;
    for (std::size_t k = 0; k != kSSAEEntryCount; ++k) {
        st_info_ssae_init(entries + k * kStInfoSSAESize);
    }

    std::int32_t next_id = 0;
    std::memcpy(&next_id, &DAT_00c1e308, sizeof next_id);
    for (std::size_t k = 0; k != kSSAEEntryCount; ++k) {
        put<std::int32_t>(entries + k * kStInfoSSAESize, 0, static_cast<std::int32_t>(next_id + k));
    }
    std::int32_t advanced = static_cast<std::int32_t>(next_id + kSSAEEntryCount);
    std::memcpy(&DAT_00c1e308, &advanced, sizeof advanced);

    put<std::uint64_t>(self, 0, static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(entries)));
    put<std::uint64_t>(self, 8, 0);
    put<std::uint16_t>(self, 0x10, 1);
    put<std::uint32_t>(self, 0x94, 0);
    put<std::uint64_t>(self, 0x98, 0);
    put<std::uint8_t>(self, 0x91, 0);
}

// CSSBPManager::GetSSBP (ELF 0x2e3ee0). The decompile types the manager as int and truncates it to 32 bits. This port
// uses the full pointer, since the slot array is indexed by pointer arithmetic.
void *cssbp_get_ssbp(void *self, int index) {
    if (static_cast<unsigned>(index) >= kCSSBPSlotCount) {
        return nullptr;
    }
    auto **slot = reinterpret_cast<void **>(static_cast<unsigned char *>(self) + static_cast<std::size_t>(index) * 8);
    if (*slot != nullptr) {
        return *slot;
    }

    void *ssbp = operator_new__(kCSprSSBPSize, reinterpret_cast<nothrow_t *>(nothrow_tag()));
    csprssbp_init(ssbp);
    const auto *camp_name = reinterpret_cast<const char *>(
        lift_load(&LIFT_DATA_AT(kCampNamePtrTable + static_cast<std::size_t>(index) * 8), 0, 8));
    std::snprintf(static_cast<char *>(ssbp) + 0x11, 0x80, "%s", camp_name);
    put<std::uint32_t>(ssbp, 0xc, 0);
    put<std::uint8_t>(ssbp, 0x91, 1);
    *slot = ssbp;
    return ssbp;
}

lift_fn_register lift_reg_st_info_ssae_init(0x2e54e0UL, reinterpret_cast<void *>(&st_info_ssae_init));
lift_fn_register lift_reg_csprssbp_init(0x2e43b8UL, reinterpret_cast<void *>(&csprssbp_init));
lift_fn_register lift_reg_cssbp_get_ssbp(0x2e3ee0UL, reinterpret_cast<void *>(&cssbp_get_ssbp));

}  // namespace
