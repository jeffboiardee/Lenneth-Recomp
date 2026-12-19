#include <cstdint>
#include <initializer_list>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of the std::function operator()s for the lambdas the cocos2d EventListener*::init methods install as
// EventListener::_onEvent. libc++ members are skipped by the lifter and gen_stdfunc.py only handles the trivial
// __func methods, so the lambda bodies live here.
//
// Each lambda captures `this` (the listener) at functor +8. A std::function's __f_ sits at +0x20 inside it and its
// operator() is __func vtable slot +0x30; arguments are passed by address (A&&).

namespace {

using u8 = unsigned char;

u8 *listener_of(u8 *functor) { return *reinterpret_cast<u8 **>(functor + 8); }

// Calls a std::function stored at listener+off, if it is set. Mirrors the inlined operator() in the lambdas:
// an empty function is skipped silently (no bad_function_call).
template <typename... A>
void call_function(u8 *listener, unsigned off, A... args) {
    u8 *f = *reinterpret_cast<u8 **>(listener + off + 0x20);
    if (!f) return;
    const uint64_t vptr = *reinterpret_cast<uint64_t *>(f);
    lift_icall(reinterpret_cast<void *>(vptr + 0x30), f, args...);
}

// EventListenerKeyboard::init()::$_0 (0x74bfa8): EventKeyboard keycode +0x20, isPressed +0x24.
// onKeyPressed at listener +0x80, onKeyReleased at +0xb0; called as (KeyCode, Event*).
void keyboard_lambda(u8 *functor, u8 **event_arg) {
    u8 *listener = listener_of(functor);
    u8 *event = *event_arg;
    const bool pressed = event[0x24] != 0;
    int key_code = *reinterpret_cast<int *>(event + 0x20);
    u8 *ev = event;
    call_function(listener, pressed ? 0x80u : 0xb0u, &key_code, &ev);
}

// EventListenerCustom::init(name, callback)::$_0 (0x74b160): _onCustomEvent at listener +0x80, called as
// (EventCustom*).
void custom_lambda(u8 *functor, u8 **event_arg) {
    u8 *ev = *event_arg;
    call_function(listener_of(functor), 0x80u, &ev);
}

// Calls EventListener::init(self, type, id, f) with f a stack std::function holding the local lambda {vptr, self}
// (or empty when vtable is 0), then destroys the temporary, like the inlined code in the init methods below.
unsigned int init_with_lambda(u8 *self, unsigned int type, unsigned long id_got, unsigned long vtable) {
    alignas(16) u8 fn[0x28] = {};
    u8 *vptr = vtable ? &LIFT_DATA_AT(vtable) : nullptr;
    if (vptr) {
        *reinterpret_cast<u8 **>(fn) = vptr;
        *reinterpret_cast<u8 **>(fn + 8) = self;
        *reinterpret_cast<u8 **>(fn + 0x20) = fn;
    }
    u8 *listener_id = *reinterpret_cast<u8 **>(&LIFT_DATA_AT(id_got));
    const long ok = lift_fcall(0x7d5da0UL, self, type, listener_id, fn);
    if (vptr) lift_icall(reinterpret_cast<void *>(reinterpret_cast<unsigned long>(vptr) + 0x20), fn);
    return static_cast<unsigned int>(ok) & 1;
}

// EventListenerKeyboard::init() (0x74bac4): KEYBOARD = 3, LISTENER_ID via GOT 0xac3fc8, lambda vtable 0xa9abc8.
unsigned int keyboard_init(u8 *self) { return init_with_lambda(self, 3, 0xac3fc8UL, 0xa9abc8UL); }

// EventListenerTouchOneByOne::init() (0x74cbfc): TOUCH_ONE_BY_ONE = 1, GOT 0xac2b70, empty callback (the dispatcher
// calls the touch callbacks directly).
unsigned int touch_one_by_one_init(u8 *self) { return init_with_lambda(self, 1, 0xac2b70UL, 0); }

// EventListenerTouchAllAtOnce::init() (0x74d310): TOUCH_ALL_AT_ONCE = 2, GOT 0xac2540, empty callback.
unsigned int touch_all_at_once_init(u8 *self) { return init_with_lambda(self, 2, 0xac2540UL, 0); }

// The create()s inline init(), so their lifted bodies have the same scattered-local std::function problem (and read
// the temporary's vtable with long* arithmetic). new, EventListener ctor (0x7d5ce4), own vtable from GOT, zeroed
// callback slots, init, then autorelease (0x74f4c4 by name) or virtual delete (vtable +8) on failure.
u8 *create_listener(unsigned long size, unsigned long vtable_got, unsigned int (*init)(u8 *),
                    std::initializer_list<unsigned> zero_words) {
    u8 *self = static_cast<u8 *>(lift_new(size));
    if (!self) return nullptr;
    lift_fcall(0x7d5ce4UL, self);
    u8 *vtable = *reinterpret_cast<u8 **>(&LIFT_DATA_AT(vtable_got));
    for (unsigned off : zero_words) *reinterpret_cast<uint64_t *>(self + off) = 0;
    *reinterpret_cast<u8 **>(self) = vtable + 0x10;
    if ((init(self) & 1) == 0) {
        lift_icall(reinterpret_cast<void *>(*reinterpret_cast<uint64_t *>(self) + 8), self);
        return nullptr;
    }
    cocos2d_Ref_autorelease(reinterpret_cast<Ref *>(self));
    return self;
}

// EventListenerKeyboard::create() (0x74b970): 0xe0 bytes, vtable GOT 0xac5a90; onKeyPressed/Released __f_ cleared.
u8 *keyboard_create() { return create_listener(0xe0, 0xac5a90UL, keyboard_init, {0xa0, 0xd0}); }

// EventListenerTouchOneByOne::create() (0x74ccdc): 0x160 bytes, vtable GOT 0xac4c50; the four touch callbacks'
// __f_, the _claimedTouches vector (+0x140..+0x150) and _needSwallow (+0x158) cleared.
u8 *touch_one_by_one_create() {
    u8 *self = create_listener(0x160, 0xac4c50UL, touch_one_by_one_init, {0xa0, 0xd0, 0x100, 0x130, 0x140, 0x148, 0x150});
    return self;
}

}  // namespace

static lift_fn_register lift_reg_event_listener_keyboard_create(0x74b970UL, reinterpret_cast<void *>(&keyboard_create));
static lift_fn_register lift_reg_event_listener_touch_one_by_one_create(
    0x74ccdcUL, reinterpret_cast<void *>(&touch_one_by_one_create));
static lift_fn_register lift_reg_event_listener_keyboard_init(0x74bac4UL, reinterpret_cast<void *>(&keyboard_init));
static lift_fn_register lift_reg_event_listener_touch_one_by_one_init(0x74cbfcUL,
                                                                      reinterpret_cast<void *>(&touch_one_by_one_init));
static lift_fn_register lift_reg_event_listener_touch_all_at_once_init(
    0x74d310UL, reinterpret_cast<void *>(&touch_all_at_once_init));
static lift_fn_register lift_reg_event_listener_keyboard_lambda(0x74bfa8UL,
                                                                reinterpret_cast<void *>(&keyboard_lambda));
static lift_fn_register lift_reg_event_listener_custom_lambda(0x74b160UL, reinterpret_cast<void *>(&custom_lambda));
