#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::EventKeyboard::EventKeyboard(KeyCode, bool) (ELF 0x749f24): Event(Type::KEYBOARD = 1), then
// the EventKeyboard vtable (_ZTVN7cocos2d13EventKeyboardE 0xa9a808 + 0x10), the key code at +0x20 and the pressed
// flag at +0x24. The object is 0x28 bytes.
namespace {

constexpr unsigned long kEventCtor = 0x73fd84UL;  // cocos2d::Event::Event(Type)

void event_keyboard_ctor(void *self, int key_code, bool pressed) {
    lift_fcall(kEventCtor, self, 1);
    auto *bytes = static_cast<unsigned char *>(self);
    *reinterpret_cast<void **>(bytes) = &LIFT_DATA_AT(0xa9a808 + 0x10);
    *reinterpret_cast<int *>(bytes + 0x20) = key_code;
    bytes[0x24] = pressed ? 1 : 0;
}

}  // namespace

static lift_fn_register lift_reg_event_keyboard_ctor(0x749f24UL, reinterpret_cast<void *>(&event_keyboard_ctor));
