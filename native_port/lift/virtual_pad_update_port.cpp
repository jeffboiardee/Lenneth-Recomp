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
// VirtualPad::touch_update (ELF 0x3d6210) and setDispCtrl (0x3d5a14) are converted from the machine code (generated/).
namespace {

constexpr unsigned long kTouchUpdate = 0x3d6210UL;
constexpr unsigned long kPadUpdateData = 0x3ea100UL;
constexpr unsigned long kVSyncProc = 0x3ea12cUL;

template <typename T>
T &at(unsigned char *p, unsigned long off) {
    return *reinterpret_cast<T *>(p + off);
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

// VirtualPad::onGameControllerAxisEvent (ELF 0x3d451c), left-stick cases (jump table 0x8e8c56: AXIS_LEFT_X = 1000,
// AXIS_LEFT_Y = 1001; the trigger cases duplicate the L2 / R2 buttons the host already sends). The axis value
// becomes g_ControllerScale (0xaf6000: +4 x, +8 y, 0..255 with 128 centred) and a direction bit past +-0.3; between
// 0.3 and 0.5 the scale is pinned to 0x30 / 0xd0, which the field reads as walking, further out it is the stick
// value (running). Here the walk band runs to 0.6 (kRunTilt).
constexpr unsigned long kControllerScale = 0xaf6000UL;

void game_controller_axis(unsigned char *self, int axis, float v) {
    if (axis != 0 && axis != 1) return;
    std::uint16_t &scale = *reinterpret_cast<std::uint16_t *>(&LIFT_DATA_AT(kControllerScale + (axis == 0 ? 4 : 8)));
    const std::uint32_t neg_bit = axis == 0 ? 0x8000u : 0x1000u;  // left / up
    const std::uint32_t pos_bit = axis == 0 ? 0x2000u : 0x4000u;  // right / down
    std::uint32_t bits = at<std::uint32_t>(self, 0x14) & ~(neg_bit | pos_bit);
    int s = static_cast<int>(v * 128.0f + 128.0f);
    scale = static_cast<std::uint16_t>(s > 0xfe ? 0xff : (s <= 0 ? 0 : s));
    // Port change: walking up to kRunTilt of the stick's travel, running (full deflection) past it. The original
    // pinned the walk value only up to 0.5 and passed the raw value beyond, which ran from about 40% tilt.
    constexpr float kRunTilt = 0.6f;
    if (v < -0.3f) {
        scale = v > -kRunTilt ? 0x30 : 0x00;
        bits |= neg_bit;
    } else if (v > 0.3f) {
        scale = v < kRunTilt ? 0xd0 : 0xff;
        bits |= pos_bit;
    }
    at<std::uint32_t>(self, 0x14) = bits;
    lift_fcall(kPadUpdateData, 0, bits, static_cast<unsigned>(LIFT_DATA_AT(kControllerScale + 4)),
               static_cast<unsigned>(LIFT_DATA_AT(kControllerScale + 8)));
}

}  // namespace

// Host entry point (src/game_main.cpp): the controller's left stick, axis 0 = x, 1 = y, value -1..1 (negative = left /
// up), through the game's own analog handler. Ignored until the VirtualPad singleton exists.
void valkyrie_virtual_pad_axis(int axis, float value) {
    if ((LIFT_DATA_AT(0xb1d670) & 1) == 0) return;
    game_controller_axis(&LIFT_DATA_AT(0xb1d4f8), axis, value);
}

// Host entry point (src/game_main.cpp): a desktop keyboard/gamepad button as a cocos2d::Controller::Key code. Ignored
// until bootpspScene has constructed the VirtualPad singleton.
void valkyrie_virtual_pad_controller_key(int key, bool pressed) {
    if ((LIFT_DATA_AT(0xb1d670) & 1) == 0) return;
    game_controller_event_state_send(&LIFT_DATA_AT(0xb1d4f8), nullptr, key, pressed);
}

static lift_fn_register lift_reg_virtual_pad_update(0x3d6198UL, reinterpret_cast<void *>(&virtual_pad_update));
static lift_fn_register lift_reg_virtual_pad_controller_state_send(
    0x3d49d4UL, reinterpret_cast<void *>(&game_controller_event_state_send));
