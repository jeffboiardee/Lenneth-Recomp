#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of Director::setNextScene (Ghidra 0x83cd6c), Director::runWithScene (Ghidra 0x83dda0), and
// Director::replaceScene (Ghidra 0x83dec0). The generated setNextScene body is excluded from the build, and its
// __dynamic_cast calls lower to a placeholder. Those casts test for cocos2d::TransitionScene, not Scene, so
// is_transition_scene compares the object vptr against the TransitionScene vtable. The scene stack grows with
// malloc/free rather than operator new/delete.

namespace {

constexpr unsigned long kRunningScene = 0x140;
constexpr unsigned long kNextScene = 0x148;
constexpr unsigned long kTransitionFlag = 0x150;
constexpr unsigned long kSceneStackBegin = 0x158;
constexpr unsigned long kSceneStackEnd = 0x160;
constexpr unsigned long kSceneStackCap = 0x168;

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

std::uint64_t vptr_of(void *self) {
    return *field<std::uint64_t>(self, 0);
}

void *vtable_slot(void *self, unsigned long off) {
    return reinterpret_cast<void *>(vptr_of(self) + off);
}

// cocos2d::TransitionScene vtable (vaddr 0xa9f228). Objects store the vtable address + 0x10.
bool is_transition_scene(void *obj) {
    return obj != nullptr && vptr_of(obj) == reinterpret_cast<std::uint64_t>(&LIFT_DATA_AT(0xa9f228UL)) + 0x10;
}

void scene_stack_push(void *base, Scene *scene) {
    void **&stackBegin = *field<void **>(base, kSceneStackBegin);
    void **&stackEnd = *field<void **>(base, kSceneStackEnd);
    void **&stackCap = *field<void **>(base, kSceneStackCap);
    if (stackEnd == stackCap) {
        std::size_t count = static_cast<std::size_t>(stackEnd - stackBegin);
        std::size_t capacity = static_cast<std::size_t>(stackCap - stackBegin);
        std::size_t newCapacity = capacity == 0 ? 1 : capacity * 2;
        void **grown = static_cast<void **>(std::malloc(newCapacity * sizeof(void *)));
        if (count != 0) {
            std::memcpy(grown, stackBegin, count * sizeof(void *));
        }
        std::free(stackBegin);
        stackBegin = grown;
        stackEnd = grown + count;
        stackCap = grown + newCapacity;
    }
    *stackEnd = scene;
    ++stackEnd;
}

}  // namespace

void cocos2d_Director_setNextScene(Director *self) {
    void *base = self;
    void *running = *field<void *>(base, kRunningScene);
    void *next = *field<void *>(base, kNextScene);

    bool runningWasScene = false;
    bool switchScenes = false;
    if (running == nullptr) {
        switchScenes = next != nullptr && is_transition_scene(next);
    } else {
        runningWasScene = is_transition_scene(running);
        switchScenes = next != nullptr && is_transition_scene(next);
    }

    if (!switchScenes) {
        if (running != nullptr) {
            lift_icall(vtable_slot(running, 0x328), running);
            lift_icall(vtable_slot(running, 0x320), running);
        }
        if (*field<unsigned char>(base, kTransitionFlag) != 0 && running != nullptr) {
            lift_icall(vtable_slot(running, 0x330), running);
        }
    }

    void *old = *field<void *>(base, kRunningScene);
    if (old != nullptr) {
        cocos2d_Ref_release(reinterpret_cast<Ref *>(old));
    }
    next = *field<void *>(base, kNextScene);
    *field<void *>(base, kRunningScene) = next;
    cocos2d_Ref_retain(reinterpret_cast<Ref *>(next));
    *field<void *>(base, kNextScene) = nullptr;

    running = *field<void *>(base, kRunningScene);
    if (runningWasScene || running == nullptr) {
        return;
    }
    lift_icall(vtable_slot(running, 0x310), running);
    lift_icall(vtable_slot(running, 0x318), running);
}

void cocos2d_Director_runWithScene(Director *self, Scene *scene) {
    void *base = self;
    *field<unsigned char>(base, kTransitionFlag) = 0;
    scene_stack_push(base, scene);

    cocos2d_Ref_retain(reinterpret_cast<Ref *>(scene));
    *field<void *>(base, kNextScene) = scene;
    lift_icall(vtable_slot(base, 0x28), base);
}

// Hand port of Director::replaceScene (Ghidra 0x83dec0). Replaces the top of the scene stack, and exits the
// current scene first when it has finished its transition.
void cocos2d_Director_replaceScene(Director *self, Scene *scene) {
    void *base = self;
    void *running = *field<void *>(base, kRunningScene);
    if (running == nullptr) {
        *field<unsigned char>(base, kTransitionFlag) = 0;
        scene_stack_push(base, scene);
        cocos2d_Ref_retain(reinterpret_cast<Ref *>(scene));
        *field<void *>(base, kNextScene) = scene;
        lift_icall(vtable_slot(base, 0x28), base);
        return;
    }

    void *current = *field<void *>(base, kNextScene);
    if (current == scene) {
        return;
    }
    if (current != nullptr) {
        if ((lift_icall(vtable_slot(current, 0x308), current) & 1) != 0) {
            lift_icall(vtable_slot(current, 0x320), current);
        }
        lift_icall(vtable_slot(current, 0x330), current);
        *field<void *>(base, kNextScene) = nullptr;
    }

    *field<unsigned char>(base, kTransitionFlag) = 1;
    void **stackEnd = *field<void **>(base, kSceneStackEnd);
    cocos2d_Ref_release(reinterpret_cast<Ref *>(stackEnd[-1]));
    stackEnd[-1] = scene;
    cocos2d_Ref_retain(reinterpret_cast<Ref *>(scene));
    *field<void *>(base, kNextScene) = scene;
}

static lift_fn_register lift_reg_director_set_next_scene(0x73cd6cUL,
                                                         reinterpret_cast<void *>(&cocos2d_Director_setNextScene));
static lift_fn_register lift_reg_director_run_with_scene(0x73dda0UL,
                                                         reinterpret_cast<void *>(&cocos2d_Director_runWithScene));
static lift_fn_register lift_reg_director_replace_scene(0x73dec0UL,
                                                        reinterpret_cast<void *>(&cocos2d_Director_replaceScene));
