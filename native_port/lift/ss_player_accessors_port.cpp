#include <cstddef>
#include <cstdint>
#include <cstring>

#include "native_port/lift/fn_table.h"

// Hand ports of ss::Player accessors used by the SSAE anime chain. Each body matches the ARM64 disassembly at the
// listed ELF address. The Player is reached through its pointer at +0x518 (project data), which holds the anime and
// part tables used below.

namespace {

constexpr std::size_t kDataOff = 0x518;
constexpr std::size_t kPartBaseOff = 0x4e0;
constexpr std::size_t kFrameNoOff = 0x544;
constexpr std::size_t kPauseOff = 0x555;
constexpr std::size_t kSpriteBeginOff = 0x520;
constexpr std::size_t kSpriteEndOff = 0x528;
constexpr std::size_t kPartStride = 28;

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

// ss::Player::getMaxFrame() const (ELF 0x305cf8).
std::uint64_t player_get_max_frame(const void *self) {
    const void *data = get<const void *>(self, kDataOff);
    if (data == nullptr) {
        return 0;
    }
    const void *anime = get<const void *>(data, 0x30);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(get<std::int16_t>(anime, 0x14)));
}

// ss::Player::setFrameNo(int) (ELF 0x305d20).
std::uint64_t player_set_frame_no(void *self, std::int32_t frame) {
    put<float>(self, kFrameNoOff, static_cast<float>(frame));
    return 0;
}

// ss::Player::animePause() (ELF 0x308904).
std::uint64_t player_anime_pause(void *self) {
    put<std::uint8_t>(self, kPauseOff, 1);
    return 0;
}

// ss::Player::getPartsCount() const (ELF 0x308f9c).
std::uint64_t player_get_parts_count(const void *self) {
    const void *data = get<const void *>(self, kDataOff);
    const void *parts = get<const void *>(data, 0x38);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(get<std::int16_t>(parts, 0xc)));
}

// ss::Player::getPartName(int) const (ELF 0x308fac).
std::uint64_t player_get_part_name(const void *self, std::int32_t index) {
    const void *data = get<const void *>(self, kDataOff);
    const void *part_base = get<const void *>(self, kPartBaseOff);
    const auto *table = static_cast<const unsigned char *>(get<const void *>(part_base, 8));
    const void *parts = get<const void *>(data, 0x38);
    const std::int32_t rel = get<std::int32_t>(parts, 4);
    const auto *entries = table + rel;
    const std::int64_t entry = static_cast<std::int64_t>(index) * static_cast<std::int64_t>(kPartStride);
    const std::int32_t name_rel = get<std::int32_t>(entries, static_cast<std::size_t>(entry));
    return reinterpret_cast<std::uint64_t>(table + name_rel);
}

// ss::Player::getSpriteData(int) (ELF 0x309de8). The bounds check mirrors the original's signed compare, which
// lets index == count through.
std::uint64_t player_get_sprite_data(const void *self, std::int32_t index) {
    const auto begin = get<std::uint64_t>(self, kSpriteBeginOff);
    const auto end = get<std::uint64_t>(self, kSpriteEndOff);
    const auto count = static_cast<std::int64_t>(end - begin) >> 3;
    const auto idx = static_cast<std::int64_t>(index);
    if (idx > count) {
        return 0;
    }
    const auto *slots = reinterpret_cast<const std::uint64_t *>(begin);
    return slots[idx];
}

static lift_fn_register lift_reg_player_get_max_frame(0x305cf8UL, reinterpret_cast<void *>(&player_get_max_frame));
static lift_fn_register lift_reg_player_set_frame_no(0x305d20UL, reinterpret_cast<void *>(&player_set_frame_no));
static lift_fn_register lift_reg_player_anime_pause(0x308904UL, reinterpret_cast<void *>(&player_anime_pause));
static lift_fn_register lift_reg_player_get_parts_count(0x308f9cUL,
                                                         reinterpret_cast<void *>(&player_get_parts_count));
static lift_fn_register lift_reg_player_get_part_name(0x308facUL, reinterpret_cast<void *>(&player_get_part_name));
static lift_fn_register lift_reg_player_get_sprite_data(0x309de8UL,
                                                         reinterpret_cast<void *>(&player_get_sprite_data));

}  // namespace
