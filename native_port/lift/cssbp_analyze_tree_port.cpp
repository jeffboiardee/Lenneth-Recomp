#include <cstddef>
#include <cstdint>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of CSprSSBP::StInfoSSAE::analyzeTreeInfo (ELF 0x2e6094). The decompile computes a bounding rect over the
// parts, but it never stores the result, so only the part count and the name table are observable. Those are ported.

namespace {

constexpr std::size_t kSpriteOff = 0x30;
constexpr std::size_t kPartCountOff = 0x4c8;
constexpr std::size_t kPartNameBaseOff = 0x4d0;
constexpr std::size_t kPlayerOff = 0x48;

template <typename T>
T get(const void *base, std::size_t off) {
    T value;
    std::memcpy(&value, static_cast<const unsigned char *>(base) + off, sizeof value);
    return value;
}

template <typename T>
void put(void *base, std::size_t off, T value) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &value, sizeof value);
}

// CSprSSBP::StInfoSSAE::analyzeTreeInfo (ELF 0x2e6094).
std::uint64_t st_info_ssae_analyze_tree_info(void *self) {
    void *player = get<void *>(get<void *>(self, kSpriteOff), kPlayerOff);
    const auto parts = static_cast<std::int32_t>(lift_fcall(0x308f9cUL, player));
    for (std::int32_t i = 0; i < parts; ++i) {
        const long name = lift_fcall(0x308facUL, player, i);
        put<std::uint64_t>(self, kPartNameBaseOff + static_cast<std::size_t>(i) * 8, static_cast<std::uint64_t>(name));
    }
    put<std::uint32_t>(self, kPartCountOff, static_cast<std::uint32_t>(parts));
    return 0;
}

static lift_fn_register lift_reg_st_info_ssae_analyze_tree_info(
    0x2e6094UL, reinterpret_cast<void *>(&st_info_ssae_analyze_tree_info));

}  // namespace
