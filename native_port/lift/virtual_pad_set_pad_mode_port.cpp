#include "native_port/lift/fn_table.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>

// Partial port of VirtualPad::setPadMode(PAD_MODE) (ELF 0x3d1854).
//
// Ported: the early-return guard, the button-vector teardown for an empty vector, and the mode-0 field resets.
// Not ported: any non-zero mode. Those build the SSAE touch buttons with CSprSSBP::CreateSSAE, StInfoSSAE::AddAnime,
// ChangeAnime, SetPos, BindTouch, SetAutoButtonAnime, and SetSwipe, none of which exist yet, so that branch aborts.
// A non-empty button vector also needs CSprSSBP::DestroySSAE, so it aborts too.
namespace {

constexpr std::uintptr_t kPadModeOffset = 0x150;
constexpr std::uintptr_t kModeFieldOffset = 0x170;
constexpr std::uintptr_t kButtonBeginOffset = 0xd8;
constexpr std::uintptr_t kButtonEndOffset = 0xe0;
constexpr std::uintptr_t kReadyFlagOffset = 0xf0;
constexpr std::uintptr_t kBusyFlagOffset = 0xf2;
constexpr std::uintptr_t kFlag15cOffset = 0x15c;
constexpr std::uintptr_t kFlag158Offset = 0x158;
constexpr std::uintptr_t kFlag15bOffset = 0x15b;
constexpr std::uint32_t kNoopMode = 0xc;

void virtual_pad_set_pad_mode(void *self, std::uint32_t mode) {
    auto *pad = static_cast<std::uint8_t *>(self);
    if (mode == kNoopMode || pad[kReadyFlagOffset] != 0 ||
        *reinterpret_cast<std::uint32_t *>(pad + kPadModeOffset) == mode) {
        return;
    }

    void *button_begin = *reinterpret_cast<void **>(pad + kButtonBeginOffset);
    void *button_end = *reinterpret_cast<void **>(pad + kButtonEndOffset);
    if (button_begin != button_end) {
        std::fprintf(stderr, "VirtualPad::setPadMode: button teardown needs CSprSSBP::DestroySSAE, which is not ported\n");
        std::abort();
    }
    if (mode != 0) {
        std::fprintf(stderr,
                     "VirtualPad::setPadMode(%u): non-zero modes need the SSAE button chain (CreateSSAE, AddAnime, "
                     "ChangeAnime, SetPos, BindTouch), which is not ported\n",
                     mode);
        std::abort();
    }

    pad[kBusyFlagOffset] = 0;
    *reinterpret_cast<std::uint32_t *>(pad + kPadModeOffset) = mode;
    *reinterpret_cast<std::uint32_t *>(pad + kModeFieldOffset) = 0;
    pad[kFlag15cOffset] = 0;
    pad[kFlag158Offset] = 0;
    pad[kFlag15bOffset] = 0;
}

lift_fn_register lift_reg_virtual_pad_set_pad_mode(0x3d1854UL, reinterpret_cast<void *>(&virtual_pad_set_pad_mode));

}  // namespace
