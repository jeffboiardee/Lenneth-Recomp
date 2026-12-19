#include <cstddef>
#include <cstdint>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of CSprSSBP::StInfoSSAE::setAnimeInfo (ELF 0x2e7398) and ChangeAnime (ELF 0x2e5dac).
// The Ghidra decompile of setAnimeInfo mis-types the second Lib_SpriteStudio::setAnimation argument. The
// disassembly shows both name arguments are std::string const& (ELF 0x2e73c0-0x2e7404), so this port follows that.
// Lib_SpriteStudio is still a TEMP stub, so the ss::Player pointer at sprite+0x48 stays null until the ss:: runtime is
// ported.

namespace {

constexpr std::size_t kSpriteOff = 0x30;
constexpr std::size_t kFrameIndexOff = 0x38;
constexpr std::size_t kCurrentIndexOff = 0x24;
constexpr std::size_t kAnimeCountOff = 0xc4;
constexpr std::size_t kMaxFrameOff = 0x94;
constexpr std::size_t kPlaybackOff = 0x98;
constexpr std::size_t kNameOff = 0xa4;
constexpr std::size_t kAnimeNameBaseOff = 0xc8;
constexpr std::size_t kAnimeNameStride = 0x20;
constexpr std::size_t kPlayerOff = 0x48;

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

const char *char_at(const void *base, std::size_t off) {
    return reinterpret_cast<const char *>(static_cast<const unsigned char *>(base) + off);
}

// Frees the heap buffer of a libc++ std::string local when it is in long form (bit 0 of byte 0 set).
void lift_string_release(lift_string *str) {
    const auto *bytes = reinterpret_cast<const unsigned char *>(str);
    if (bytes[0] & 1) {
        ::operator delete(get<void *>(bytes, 16));
    }
}

// CSprSSBP::StInfoSSAE::setAnimeInfo (ELF 0x2e7398).
std::uint64_t st_info_ssae_set_anime_info(void *self, int index) {
    void *sprite = get<void *>(self, kSpriteOff);
    put<std::int32_t>(self, kFrameIndexOff, index);

    lift_string name;
    lift_string anime_name;
    lift_string_lift_string(&name, char_at(self, kNameOff));
    lift_string_lift_string(&anime_name, char_at(self, kAnimeNameBaseOff + static_cast<std::size_t>(index) * kAnimeNameStride));
    lift_fcall(0x2e5f6cUL, sprite, &name, &anime_name, true, true, std::int32_t{0}, 1.0f);
    lift_string_release(&anime_name);
    lift_string_release(&name);

    void *player = get<void *>(sprite, kPlayerOff);
    put<std::int32_t>(self, kMaxFrameOff, static_cast<std::int32_t>(lift_fcall(0x305cf8UL, player)));
    lift_fcall(0x305d20UL, player, std::int32_t{0});
    lift_fcall(0x308904UL, player);
    put<std::uint64_t>(self, kPlaybackOff, 0);
    return 1;
}

// CSprSSBP::StInfoSSAE::ChangeAnime (ELF 0x2e5dac).
std::uint64_t st_info_ssae_change_anime(void *self, int index, bool force) {
    if (index < 0 || index >= get<std::int32_t>(self, kAnimeCountOff)) {
        return 0;
    }
    if (!force || get<std::int32_t>(self, kCurrentIndexOff) != index ||
        get<std::int32_t>(self, kFrameIndexOff) != index) {
        put<std::int32_t>(self, kCurrentIndexOff, index);
        put<std::int32_t>(self, kFrameIndexOff, index);
        st_info_ssae_set_anime_info(self, index);
    }
    return 1;
}

static lift_fn_register lift_reg_st_info_ssae_set_anime_info(0x2e7398UL,
                                                              reinterpret_cast<void *>(&st_info_ssae_set_anime_info));
static lift_fn_register lift_reg_st_info_ssae_change_anime(0x2e5dacUL,
                                                            reinterpret_cast<void *>(&st_info_ssae_change_anime));

}  // namespace
