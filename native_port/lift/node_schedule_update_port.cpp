// Hand port of cocos2d::Node::scheduleUpdate() (ELF 0x701634) and scheduleUpdateWithPriority(int) (ELF 0x70170c),
// with the libc++ __func thunks for the Scheduler::scheduleUpdate<Node> lambda, verified against the disassembly.
//   D0Ev                 0x70f504: operator delete(this).
//   __clone()            0x70f508: heap copy of the 16-byte functor (vptr and captured Node*).
//   __clone(__base*)     0x70f544: copies the functor into a caller buffer, used for small-buffer functors.
//   destroy              0x70f560: no-op.
//   destroy_deallocate   0x70f564: frees the functor object.
//   operator()(float&)   0x70f568: calls Node::update(dt) through the node's vtable slot +0x3c8.
//   target(type_info)    0x70f57c: returns the captured-pointer slot if the type name matches the lambda.
//   target_type()        0x70f598: returns the lambda's type_info.
// The functor's vtable is the image vtable at GOT slot 0xac0218 + 0x10. Node fields: scheduler at +0x1c8,
// paused flag at +0x1e0 (scheduled unpaused when zero).

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

extern "C" void lift_delete(void *p);

#define PTR_scheduleUpdate_functor_vtable LIFT_DATA_AT(0xac0218)
#define PTR_scheduleUpdate_functor_typeinfo LIFT_DATA_AT(0xac20e8)
#define PTR_scheduleUpdate_functor_type_name LIFT_DATA_AT(0xabfe40)

namespace {

constexpr unsigned long kScheduler = 0x1c8;
constexpr unsigned long kPaused = 0x1e0;
constexpr std::size_t kFunctorSize = 0x10;

// libc++ std::function<void(float)>: a 0x20-byte small buffer at +0, __f_ at +0x20.
struct StdFunction {
    unsigned char buf[0x20];
    void *f;
};
static_assert(sizeof(StdFunction) == 0x28 && offsetof(StdFunction, f) == 0x20, "std::function layout");

std::uint64_t vtable_value(const void *ptrSlot) {
    return lift_load(ptrSlot, 0, 8) + 0x10;
}

void *functor_vptr() {
    return reinterpret_cast<void *>(vtable_value(&PTR_scheduleUpdate_functor_vtable));
}

void *functor_node(const void *self) {
    return *reinterpret_cast<void *const *>(static_cast<const unsigned char *>(self) + 0x8);
}

void functor_store(void *dst, void *node) {
    *reinterpret_cast<void **>(dst) = functor_vptr();
    *reinterpret_cast<void **>(static_cast<unsigned char *>(dst) + 0x8) = node;
}

void functor_deleting_dtor(void *self) { lift_delete(self); }

void *functor_clone(void *self) {
    void *copy = ::operator new(kFunctorSize, std::nothrow);
    if (copy) functor_store(copy, functor_node(self));
    return copy;
}

void functor_clone_into(void *self, void *dst) { functor_store(dst, functor_node(self)); }

void functor_destroy(void *) {}

void functor_destroy_deallocate(void *self) { lift_delete(self); }

void functor_call(void *self, float *dt) {
    void *node = functor_node(self);
    unsigned char *vt = *reinterpret_cast<unsigned char **>(node);
    lift_icall(vt + 0x3c8, node, *dt);
}

void *functor_target(void *self, const void *type_info) {
    std::uint64_t name = *reinterpret_cast<const std::uint64_t *>(static_cast<const unsigned char *>(type_info) + 0x8);
    if (name != lift_load(&PTR_scheduleUpdate_functor_type_name, 0, 8)) return nullptr;
    return static_cast<unsigned char *>(self) + 0x8;
}

void *functor_target_type(void *) {
    return reinterpret_cast<void *>(lift_load(&PTR_scheduleUpdate_functor_typeinfo, 0, 8));
}

void schedule_update_with_priority(unsigned char *self, int priority) {
    StdFunction fn;
    functor_store(fn.buf, self);
    fn.f = fn.buf;

    unsigned char *scheduler = *reinterpret_cast<unsigned char **>(self + kScheduler);
    bool paused = self[kPaused] == 0;
    lift_fcall(0x7517c0UL, scheduler, &fn, self, priority, paused);

    if (fn.f == fn.buf) {
        unsigned char *vt = *reinterpret_cast<unsigned char **>(fn.f);
        lift_icall(vt + 0x20, fn.f);
    } else if (fn.f != nullptr) {
        unsigned char *vt = *reinterpret_cast<unsigned char **>(fn.f);
        lift_icall(vt + 0x28, fn.f);
    }
}

}  // namespace

// Global linkage: generated bodies (e.g. CommonDialog::update) call these by name through engine_stubs.h.
void cocos2d_Node_scheduleUpdate(Node *self) { schedule_update_with_priority(reinterpret_cast<unsigned char *>(self), 0); }

void cocos2d_Node_scheduleUpdateWithPriority(Node *self, int priority) {
    schedule_update_with_priority(reinterpret_cast<unsigned char *>(self), priority);
}

static lift_fn_register lift_reg_node_schedule_update_d0(0x70f504UL, reinterpret_cast<void *>(&functor_deleting_dtor));
static lift_fn_register lift_reg_node_schedule_update_clone(0x70f508UL, reinterpret_cast<void *>(&functor_clone));
static lift_fn_register lift_reg_node_schedule_update_clone_into(0x70f544UL,
                                                                 reinterpret_cast<void *>(&functor_clone_into));
static lift_fn_register lift_reg_node_schedule_update_destroy(0x70f560UL, reinterpret_cast<void *>(&functor_destroy));
static lift_fn_register lift_reg_node_schedule_update_destroy_deallocate(
    0x70f564UL, reinterpret_cast<void *>(&functor_destroy_deallocate));
static lift_fn_register lift_reg_node_schedule_update_call(0x70f568UL, reinterpret_cast<void *>(&functor_call));
static lift_fn_register lift_reg_node_schedule_update_target(0x70f57cUL, reinterpret_cast<void *>(&functor_target));
static lift_fn_register lift_reg_node_schedule_update_target_type(0x70f598UL,
                                                                  reinterpret_cast<void *>(&functor_target_type));
static lift_fn_register lift_reg_node_schedule_update(0x701634UL, reinterpret_cast<void *>(&cocos2d_Node_scheduleUpdate));
static lift_fn_register lift_reg_node_schedule_update_with_priority(
    0x70170cUL, reinterpret_cast<void *>(&cocos2d_Node_scheduleUpdateWithPriority));
