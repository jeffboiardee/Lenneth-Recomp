#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::EventListenerCustom::init (Ghidra 0x84ac9c, vaddr 0x74ac9c). The generated body copied the
// callback through libc++ std::function internals, which the generator cannot express.
//
// Copies the callback into _onCustomEvent (+0x80), then calls EventListener::init(this, CUSTOM = 8, id, f) where f
// is a stack std::function holding the local lambda {vptr 0xa9aa38, this}; its operator() (0x74b160) lives in
// event_listener_lambda_port.cpp.
void lift_copy_std_function(unsigned char *dst, const unsigned char *src);

namespace {

constexpr unsigned long kLambdaVtable = 0xa9aa38UL;

unsigned int listener_custom_init(unsigned char *self, void *listener_id, const unsigned char *callback) {
    lift_copy_std_function(self + 0x80, callback);

    alignas(16) unsigned char lambda[0x28] = {};
    unsigned char *vptr = &LIFT_DATA_AT(kLambdaVtable);
    *reinterpret_cast<unsigned char **>(lambda) = vptr;
    *reinterpret_cast<unsigned char **>(lambda + 8) = self;
    *reinterpret_cast<unsigned char **>(lambda + 0x20) = lambda;
    // EventListener::init; the native body is at vaddr 0x7d5da0.
    unsigned int ok = static_cast<unsigned int>(lift_fcall(0x7d5da0UL, self, 8, listener_id, lambda));
    // The temporary's destroy (vtable +0x20; stored inline).
    lift_icall(reinterpret_cast<void *>(reinterpret_cast<unsigned long>(vptr) + 0x20), lambda);
    return ok & 1;
}

// Hand port of EventListenerCustom::checkAvailable (Ghidra 0x84aea4, vaddr 0x74aea4), the vtable slot +0x10 that
// addEventListenerWithFixedPriority calls. The base check is at vaddr 0x7d5ebc.
unsigned long listener_custom_check_available(unsigned char *self) {
    if ((lift_fcall(0x7d5ebcUL, self) & 1) == 0) {
        return 0;
    }
    return *reinterpret_cast<unsigned long *>(self + 0xa0) != 0;
}

}  // namespace

unsigned int cocos2d_EventListenerCustom_init(EventListenerCustom *self, void *param_1, function *param_2) {
    return listener_custom_init(reinterpret_cast<unsigned char *>(self), param_1,
                                reinterpret_cast<const unsigned char *>(param_2));
}

static lift_fn_register lift_reg_event_listener_custom_init(0x74ac9cUL,
                                                            reinterpret_cast<void *>(&cocos2d_EventListenerCustom_init));
static lift_fn_register lift_reg_event_listener_custom_check_available(
    0x74aea4UL, reinterpret_cast<void *>(&listener_custom_check_available));
