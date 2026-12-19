#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of cocos2d::Scene D2 (ELF 0x713174), Scene D0 (ELF 0x713204), and cocos2d::Node D2 (ELF 0x6fe49c).
// Callees without a port yet (ComponentContainer D2 and Scheduler::unscheduleAllForTarget) are reached through
// lift_fcall at their original addresses. The EventDispatcher and ActionManager removal callees are ported in
// event_dispatcher_remove_port.cpp and action_manager_remove_port.cpp.
// An unported callee therefore aborts the run at its own address instead of being skipped silently.
// Mat4, Quaternion, and Ref destructors are empty (a bare ret), so they are omitted.

#define PTR_vtable_00bc07c8 LIFT_DATA_AT(0xac07c8)

namespace {

constexpr unsigned long kDirectorEventDispatcher = 0xb0;

constexpr unsigned long kNodeMat4Array = 0x140;
constexpr unsigned long kNodeChildBegin = 0x160;
constexpr unsigned long kNodeChildEnd = 0x168;
constexpr unsigned long kNodeChildParent = 0x178;
constexpr unsigned long kNodeRefA = 0x1b8;
constexpr unsigned long kNodeRefB = 0x1c0;
constexpr unsigned long kNodeScheduler = 0x1c8;
constexpr unsigned long kNodeActionManager = 0x1d0;
constexpr unsigned long kNodeEventDispatcher = 0x1d8;
constexpr unsigned long kNodeComponents = 0x1e8;
// The name std::string at +0x190: bit 0 of its first byte is the long-mode flag, and the heap buffer is at +0x1a0.
constexpr unsigned long kNodeNameFlag = 0x190;
constexpr unsigned long kNodeNameHeap = 0x1a0;

constexpr unsigned long kSceneVecAPtr = 0x2c0;
constexpr unsigned long kSceneVecAEnd = 0x2c8;
constexpr unsigned long kSceneListener = 0x2e8;
constexpr unsigned long kSceneVecBPtr = 0x2f0;
constexpr unsigned long kSceneVecBEnd = 0x2f8;

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

std::uint64_t vtable_value(const void *ptrSlot) {
    return lift_load(ptrSlot, 0, 8) + 0x10;
}

void *vtable_slot(void *self, unsigned long off) {
    return reinterpret_cast<void *>(*field<std::uint64_t>(self, 0) + off);
}

void release_field(void *self, unsigned long off) {
    void **slot = field<void *>(self, off);
    if (*slot != nullptr) {
        cocos2d_Ref_release(reinterpret_cast<Ref *>(*slot));
        *slot = nullptr;
    }
}

// libc++ __value_func: the inline buffer sits 0x20 bytes before the stored pointer.
// Its destroy() is vtable slot 0x20, and destroy_deallocate() for a heap functor is slot 0x28.
void destroy_function_member(void *self, unsigned long ptrOff) {
    void *functor = *field<void *>(self, ptrOff);
    void *inlineBuffer = field<unsigned char>(self, ptrOff - 0x20);
    if (functor == inlineBuffer) {
        lift_icall(vtable_slot(functor, 0x20), functor);
    } else if (functor != nullptr) {
        lift_icall(vtable_slot(functor, 0x28), functor);
    }
}

void free_buffer_keep_begin(void *self, unsigned long beginOff, unsigned long endOff) {
    void *buffer = *field<void *>(self, beginOff);
    if (buffer != nullptr) {
        *field<void *>(self, endOff) = buffer;
        ::operator delete(buffer);
    }
}

}  // namespace

// cocos2d::Node::~Node(), Ghidra 0x7fe49c.
void cocos2d_Node_dtor_base(void *self) {
    *field<std::uint64_t>(self, 0) = vtable_value(&PTR_vtable_00bc31f0);
    release_field(self, kNodeRefA);
    release_field(self, kNodeRefB);

    void **childBegin = *field<void **>(self, kNodeChildBegin);
    void **childEnd = *field<void **>(self, kNodeChildEnd);
    for (void **child = childBegin; child != childEnd; ++child) {
        *field<void *>(*child, kNodeChildParent) = nullptr;
    }

    lift_icall(vtable_slot(self, 0x468), self);

    void *components = *field<void *>(self, kNodeComponents);
    if (components != nullptr) {
        lift_fcall(0x7bfb24UL, components);
        lift_icall(reinterpret_cast<void *>(&PTR_operator_delete_00bb3470), components);
    }
    *field<void *>(self, kNodeComponents) = nullptr;

    lift_fcall(0x7b8a04UL, *field<void *>(self, kNodeActionManager), self);
    lift_fcall(0x752148UL, *field<void *>(self, kNodeScheduler), self);
    release_field(self, kNodeActionManager);
    release_field(self, kNodeScheduler);

    lift_fcall(0x741944UL, *field<void *>(self, kNodeEventDispatcher), self, false);
    void *dispatcherRef = *field<void *>(self, kNodeEventDispatcher);
    if (dispatcherRef != nullptr) {
        cocos2d_Ref_release(reinterpret_cast<Ref *>(dispatcherRef));
    }

    // Mat4 elements are destroyed as no-ops, so only the array cookie-based buffer is freed.
    unsigned char *mat4Array = *field<unsigned char *>(self, kNodeMat4Array);
    if (mat4Array != nullptr) {
        ::operator delete[](mat4Array - 8);
    }

    destroy_function_member(self, 0x2b0);
    destroy_function_member(self, 0x280);
    destroy_function_member(self, 0x250);
    destroy_function_member(self, 0x220);

    if ((*field<unsigned char>(self, kNodeNameFlag) & 1) != 0) {
        ::operator delete(*field<void *>(self, kNodeNameHeap));
    }

    void **begin = *field<void **>(self, kNodeChildBegin);
    void **end = *field<void **>(self, kNodeChildEnd);
    for (void **child = begin; child != end; ++child) {
        cocos2d_Ref_release(reinterpret_cast<Ref *>(*child));
    }
    *field<void **>(self, kNodeChildEnd) = begin;
    if (begin != nullptr) {
        ::operator delete(begin);
    }
}

// cocos2d::Scene::~Scene() (non-deleting), Ghidra 0x813174. The Scene vtable's slot 0x20 holds this.
void cocos2d_Scene_dtor_base(void *self) {
    *field<std::uint64_t>(self, 0) = vtable_value(&PTR_vtable_00bc07c8);

    long director = Director::getInstance();
    void *dispatcher = *field<void *>(reinterpret_cast<void *>(director), kDirectorEventDispatcher);
    void *listener = *field<void *>(self, kSceneListener);
    lift_fcall(0x741db0UL, dispatcher, listener);
    if (listener != nullptr) {
        cocos2d_Ref_release(reinterpret_cast<Ref *>(listener));
    }

    free_buffer_keep_begin(self, kSceneVecBPtr, kSceneVecBEnd);
    free_buffer_keep_begin(self, kSceneVecAPtr, kSceneVecAEnd);

    cocos2d_Node_dtor_base(self);
}

// cocos2d::Scene::~Scene() (deleting), Ghidra 0x813204. The Scene vtable's slot 0x28 holds this.
void cocos2d_Scene_dtor_deleting(void *self) {
    cocos2d_Scene_dtor_base(self);
    lift_icall(reinterpret_cast<void *>(&PTR_operator_delete_00bb3470), self);
}

static lift_fn_register lift_reg_node_dtor(0x6fe49cUL, reinterpret_cast<void *>(&cocos2d_Node_dtor_base));

// cocos2d::Layer::~Layer() (D2), ELF 0x6fac9c. It tail-calls Node D2.
void cocos2d_Layer_dtor_base(void *self) {
    cocos2d_Node_dtor_base(self);
}
static lift_fn_register lift_reg_layer_dtor(0x6fac9cUL, reinterpret_cast<void *>(&cocos2d_Layer_dtor_base));
static lift_fn_register lift_reg_scene_dtor_base(0x713174UL, reinterpret_cast<void *>(&cocos2d_Scene_dtor_base));
static lift_fn_register lift_reg_scene_dtor_deleting(0x713204UL, reinterpret_cast<void *>(&cocos2d_Scene_dtor_deleting));
