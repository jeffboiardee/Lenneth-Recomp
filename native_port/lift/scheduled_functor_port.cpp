// Hand port of the libc++ __func<> destructor thunks for the Scheduler::scheduleUpdate<ActionManager> lambda.
// The generator skips libc++ template members, but this functor's vtable slots in the image point at them,
// so the lifted code calls them by vaddr and they need host entries.
//   destroy            0x83f3fc (vaddr 0x73f3fc): the lambda holds no resources, so this does nothing.
//   destroy_deallocate 0x83f400 (vaddr 0x73f400): frees the functor object.
//   clone              0x83f3a4 (vaddr 0x73f3a4): heap copy of the 16-byte object (vptr and captured pointer).
//   clone_into         0x83f3e0 (vaddr 0x73f3e0): copies the 16-byte object into a caller buffer, used for small-buffer functors.
//   operator()(float)  0x83f404 (vaddr 0x73f404): reads dt, then calls ActionManager::update(dt) on the captured pointer at +0x8.

#include <cstring>
#include <new>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

extern "C" void lift_delete(void *p);

namespace {

void functor_destroy(void *) {}

void functor_destroy_deallocate(void *self) { lift_delete(self); }

// The lambda object is the vptr at +0x0 plus the captured ActionManager* at +0x8.
constexpr std::size_t kFunctorSize = 0x10;

void *functor_clone(void *self) {
    void *copy = ::operator new(kFunctorSize, std::nothrow);
    if (copy) std::memcpy(copy, self, kFunctorSize);
    return copy;
}

void functor_clone_into(void *self, void *dst) { std::memcpy(dst, self, kFunctorSize); }

void functor_call(void *self, float *dt) {
    void *action_manager = *reinterpret_cast<void **>(static_cast<unsigned char *>(self) + 0x8);
    lift_fcall(0x7b9688UL, action_manager, *dt);
}

}  // namespace

static lift_fn_register lift_reg_scheduled_functor_destroy(0x73f3fcUL, reinterpret_cast<void *>(&functor_destroy));
static lift_fn_register lift_reg_scheduled_functor_destroy_deallocate(
    0x73f400UL, reinterpret_cast<void *>(&functor_destroy_deallocate));
static lift_fn_register lift_reg_scheduled_functor_clone(0x73f3a4UL, reinterpret_cast<void *>(&functor_clone));
static lift_fn_register lift_reg_scheduled_functor_clone_into(0x73f3e0UL, reinterpret_cast<void *>(&functor_clone_into));
static lift_fn_register lift_reg_scheduled_functor_call(0x73f404UL, reinterpret_cast<void *>(&functor_call));
