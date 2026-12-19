#include <cstring>

#include "native_port/lift/data_image.h"

// Replays the static initializers that construct the cocos2d event-listener LISTENER_ID std::strings in .bss. The
// host never runs them, so every ID was empty and all listener types shared the "" bucket of the EventDispatcher.
// Values are the cocos2d-x 3.13.1 literals (present in the binary's .rodata). Each fits the NDK libc++ short-string
// form: byte 0 holds size << 1, the characters follow, and the rest of the 24 bytes is zero.
namespace {

struct StaticString {
    unsigned long vaddr;  // the std::string object (analysis/elf_symbols.txt)
    const char *text;
};

constexpr StaticString kStaticStrings[] = {
    {0xc875f8, "__cc_acceleration"},       // EventListenerAcceleration::LISTENER_ID
    {0xc87610, "__cc_controller"},         // EventListenerController::LISTENER_ID
    {0xc87628, "__cc_focus_event"},        // EventListenerFocus::LISTENER_ID
    {0xc87640, "__cc_keyboard"},           // EventListenerKeyboard::LISTENER_ID
    {0xc87658, "__cc_mouse"},              // EventListenerMouse::LISTENER_ID
    {0xc87670, "__cc_touch_one_by_one"},   // EventListenerTouchOneByOne::LISTENER_ID
    {0xc87688, "__cc_touch_all_at_once"},  // EventListenerTouchAllAtOnce::LISTENER_ID
};

}  // namespace

void lift_fixup_static_strings() {
    for (const StaticString &s : kStaticStrings) {
        unsigned char *obj = &LIFT_DATA_AT(s.vaddr);
        const std::size_t len = std::strlen(s.text);  // <= 22, the short-string capacity
        std::memset(obj, 0, 24);
        obj[0] = static_cast<unsigned char>(len << 1);
        std::memcpy(obj + 1, s.text, len);
    }
}
