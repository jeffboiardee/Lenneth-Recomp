#include "native_port/lift/fn_table.h"

// Hand ports of the checkAvailable() overrides (vtable +0x10) of the touch and keyboard listeners. Each tests the
// __f_ pointer (+0x20 of a 0x30-byte std::function) of its callbacks; as in the binary, none calls the base check.
//   EventListenerTouchOneByOne::checkAvailable  (ELF 0x74ce38): onTouchBegan (+0x80) set
//   EventListenerTouchAllAtOnce::checkAvailable (ELF 0x74d52c): any of onTouchesBegan/Moved/Ended/Cancelled set
//   EventListenerKeyboard::checkAvailable       (ELF 0x74b950): onKeyPressed (+0x80) or onKeyReleased (+0xb0) set
namespace {

bool callback_set(const unsigned char *listener, unsigned long function_offset) {
    return *reinterpret_cast<void *const *>(listener + function_offset + 0x20) != nullptr;
}

bool touch_one_by_one_check_available(const unsigned char *self) { return callback_set(self, 0x80); }

bool touch_all_at_once_check_available(const unsigned char *self) {
    return callback_set(self, 0x80) || callback_set(self, 0xb0) || callback_set(self, 0xe0) ||
           callback_set(self, 0x110);
}

bool keyboard_check_available(const unsigned char *self) { return callback_set(self, 0x80) || callback_set(self, 0xb0); }

}  // namespace

static lift_fn_register lift_reg_touch_one_by_one_check(0x74ce38UL,
                                                        reinterpret_cast<void *>(&touch_one_by_one_check_available));
static lift_fn_register lift_reg_touch_all_at_once_check(0x74d52cUL,
                                                         reinterpret_cast<void *>(&touch_all_at_once_check_available));
static lift_fn_register lift_reg_keyboard_check(0x74b950UL, reinterpret_cast<void *>(&keyboard_check_available));
