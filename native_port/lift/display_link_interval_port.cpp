#include <pthread.h>

#include <chrono>
#include <cstdio>
#include <cstdlib>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::DisplayLinkDirector::setAnimationInterval (Ghidra 0x83ef38, vaddr 0x73ef38).
// The lifter's reachable set does not include it, so the Director vtable slot would miss.
namespace {

void display_link_set_animation_interval(unsigned char *self, float interval) {
    if (std::getenv("VALKYRIE_TRACE_SCRIPT") != nullptr) std::fprintf(stderr, "[director] setAnimationInterval %.4f\n", interval);
    *reinterpret_cast<float *>(self + 0x100) = interval;
    if (self[0x1b8] != 0) {
        return;
    }
    unsigned long vtable = *reinterpret_cast<unsigned long *>(self);
    lift_icall(reinterpret_cast<void *>(vtable + 0x20), self);
    lift_icall(reinterpret_cast<void *>(vtable + 0x28), self);
}

void display_link_stop_animation(unsigned char *self) {
    self[0x1b8] = 1;
}

void display_link_start_animation(unsigned char *self) {
    *reinterpret_cast<long long *>(self + 0x170) =
        std::chrono::steady_clock::now().time_since_epoch().count();
    self[0x1b8] = 0;
    *reinterpret_cast<pthread_t *>(self + 0x1b0) = pthread_self();
    unsigned long app = static_cast<unsigned long>(lift_fcall(0x5f2120UL));
    float interval = *reinterpret_cast<float *>(self + 0x100);
    unsigned long vptr = *reinterpret_cast<unsigned long *>(app);
    lift_icall(reinterpret_cast<void *>(vptr + 0x28), reinterpret_cast<void *>(app), interval);
    self[0x178] = 1;
}

// Application::setAnimationInterval forwards the interval to the Android Java renderer through JNI.
// This build has no JVM, so the forward is dropped and the Director keeps the stored interval.
void app_set_animation_interval(void *self, float interval) {
    (void)self;
    (void)interval;
}

static lift_fn_register lift_reg_display_link_set_animation_interval(
    0x73ef38UL, reinterpret_cast<void *>(&display_link_set_animation_interval));
static lift_fn_register lift_reg_display_link_stop_animation(
    0x73ef2cUL, reinterpret_cast<void *>(&display_link_stop_animation));
static lift_fn_register lift_reg_display_link_start_animation(
    0x73ee48UL, reinterpret_cast<void *>(&display_link_start_animation));
static lift_fn_register lift_reg_app_set_animation_interval(
    0x5f1ebcUL, reinterpret_cast<void *>(&app_set_animation_interval));

}  // namespace
