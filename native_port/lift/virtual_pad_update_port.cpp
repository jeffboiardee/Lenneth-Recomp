#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand ports of VirtualPad::update() (ELF 0x3d6198) and VirtualPad::GameControllerEventStateSend (ELF 0x3d49d4), from
// the disassembly, plus the host entry point that feeds desktop keyboard/gamepad input through the latter.
//
// VirtualPad (singleton 0xb1d4f8, guard 0xb1d670) fields used here:
//   +0x14 u32 button bits sent to the pad (controller path ORs/clears bits here)
//   +0x18 u16 button bits from the on-screen touch buttons, +0x1c/+0x1d analog x/y (touch_update output)
//   +0x1e u16 / +0x1a,+0x1b  last touch bits / analog sent
//   +0x160 u8 confirm-button swap (0: A = cross, B = circle; else swapped)
//
// TEMP: VirtualPad::touch_update (ELF 0x3d6210, 7472 bytes) is only ported up to its first step: when the
// Lib_MultiInput singleton exists (guard GOT 0xac38c0, object GOT 0xac2628) it runs Lib_MultiInput::update (0x3d815c),
// which retires ended touches (state 3 -> 0 after two frames). The rest handles the on-screen touch buttons, which are
// not built yet (VirtualPad::init/setPadMode/setDispCtrl are stubs too), so +0x18 stays 0 and only the controller
// path drives the pad. Port it with the SpriteStudio touch-button layer.
namespace {

constexpr unsigned long kTouchUpdate = 0x3d6210UL;
constexpr unsigned long kPadUpdateData = 0x3ea100UL;
constexpr unsigned long kVSyncProc = 0x3ea12cUL;

template <typename T>
T &at(unsigned char *p, unsigned long off) {
    return *reinterpret_cast<T *>(p + off);
}

void touch_update_stub(unsigned char *) {
    const auto *guard = reinterpret_cast<const unsigned char *>(lift_load(&LIFT_DATA_AT(0xac38c0), 0, 8));
    if ((__atomic_load_n(guard, __ATOMIC_ACQUIRE) & 1) == 0) {
        return;  // the original constructs the singleton here (0x3d7d54); Lib_SceneManager does that first in practice
    }
    lift_fcall(0x3d815cUL, reinterpret_cast<void *>(lift_load(&LIFT_DATA_AT(0xac2628), 0, 8)));
}

void virtual_pad_update(unsigned char *self) {
    lift_fcall(kTouchUpdate, self);
    const std::uint16_t touch = at<std::uint16_t>(self, 0x18);
    const std::uint8_t x = at<std::uint8_t>(self, 0x1c);
    const std::uint8_t y = at<std::uint8_t>(self, 0x1d);
    if (touch != at<std::uint16_t>(self, 0x1e) || x != at<std::uint8_t>(self, 0x1a) ||
        y != at<std::uint8_t>(self, 0x1b)) {
        at<std::uint32_t>(self, 0x14) = touch;
        at<std::uint16_t>(self, 0x1e) = touch;
        at<std::uint8_t>(self, 0x1a) = x;
        at<std::uint8_t>(self, 0x1b) = y;
        lift_fcall(kPadUpdateData, 0, static_cast<unsigned>(touch), static_cast<unsigned>(x), static_cast<unsigned>(y));
    }
    lift_fcall(kVSyncProc);
}

// cocos2d::Controller::Key (BUTTON_A = 1004 .. AXIS_RIGHT_TRIGGER = 1018) -> PS1 pad bit; jump table at 0x8e8c87.
std::uint32_t controller_bit(const unsigned char *self, int key) {
    const bool swap = self[0x160] != 0;
    switch (key) {
        case 1004: return swap ? 0x20 : 0x40;    // BUTTON_A: cross (circle when swapped)
        case 1005: return swap ? 0x40 : 0x20;    // BUTTON_B: circle
        case 1007: return swap ? 0x10 : 0x80;    // BUTTON_X: square
        case 1008: return swap ? 0x80 : 0x10;    // BUTTON_Y: triangle
        case 1010: return 0x1000;                // DPAD_UP
        case 1011: return 0x4000;                // DPAD_DOWN
        case 1012: return 0x8000;                // DPAD_LEFT
        case 1013: return 0x2000;                // DPAD_RIGHT
        case 1015: return 0x4;                   // LEFT_SHOULDER: L1
        case 1016: return 0x8;                   // RIGHT_SHOULDER: R1
        case 1017: return 0x1;                   // LEFT_TRIGGER: L2
        case 1018: return 0x2;                   // RIGHT_TRIGGER: R2
        default: return 0;                       // C, Z, DPAD_CENTER and anything outside the table
    }
}

void game_controller_event_state_send(unsigned char *self, void * /*controller*/, int key, bool pressed) {
    const std::uint32_t bit = controller_bit(self, key);
    std::uint32_t &bits = at<std::uint32_t>(self, 0x14);
    bits = pressed ? (bits | bit) : (bits & ~bit);
    lift_fcall(kPadUpdateData, 0, bits, 0x80u, 0x80u);
}

}  // namespace

// Host entry point (src/game_main.cpp): a desktop keyboard/gamepad button as a cocos2d::Controller::Key code. Ignored
// until bootpspScene has constructed the VirtualPad singleton.
void valkyrie_virtual_pad_controller_key(int key, bool pressed) {
    if ((LIFT_DATA_AT(0xb1d670) & 1) == 0) return;
    game_controller_event_state_send(&LIFT_DATA_AT(0xb1d4f8), nullptr, key, pressed);
}

static lift_fn_register lift_reg_virtual_pad_update(0x3d6198UL, reinterpret_cast<void *>(&virtual_pad_update));
static lift_fn_register lift_reg_virtual_pad_touch_update_stub(0x3d6210UL,
                                                               reinterpret_cast<void *>(&touch_update_stub));
static lift_fn_register lift_reg_virtual_pad_controller_state_send(
    0x3d49d4UL, reinterpret_cast<void *>(&game_controller_event_state_send));
