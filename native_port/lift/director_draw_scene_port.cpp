#include <chrono>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Director::drawScene (Ghidra 0x83ca04, vaddr 0x73ca04). The generated body was excluded
// because it had stray writes and bogus destructor calls. Divergences, all skipped for now: the FBO clear
// (FrameBuffer::clearAllFBOs), the matrix-stack push/pop, the notification node, and the stats overlay. The
// GLView `+0x20` call passes the GLView as receiver. The generated body dropped it.

// Defined in scheduler_update_port.cpp and renderer_render_port.cpp. Declared here because the generated
// engine_stubs.h no longer declares them.
void cocos2d_Scheduler_update(Scheduler *self, float dt);
void cocos2d_Renderer_render(Renderer *self);

namespace {
constexpr unsigned long kDeltaTime = 0xe8;
constexpr unsigned long kLastTickNs = 0x170;
constexpr unsigned long kResetFlag = 0x178;
constexpr unsigned long kPausedFlag = 0x130;
constexpr unsigned long kEventBeforeUpdate = 0xd0;
constexpr unsigned long kEventAfterUpdate = 0xd8;
constexpr unsigned long kEventAfterRender = 0xc0;
constexpr unsigned long kEventAfterVisit = 0xc8;
constexpr unsigned long kRunningScene = 0x140;
constexpr unsigned long kEventDispatcher = 0xb0;
constexpr unsigned long kScheduler = 0xa0;
constexpr unsigned long kRenderer = 0x198;
constexpr unsigned long kNextScene = 0x148;
constexpr unsigned long kFrameCounter = 0x134;
constexpr unsigned long kGLView = 0xf0;

// EventDispatcher::dispatchEvent, registered at vaddr 0x743154 by event_dispatcher_port.cpp.
constexpr unsigned long kDispatchEventVaddr = 0x743154UL;

template <typename T>
T &field(void *base, unsigned long off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

void dispatch(void *dispatcher, void *event) {
    if (event != nullptr) {
        lift_fcall(kDispatchEventVaddr, dispatcher, event);
    }
}

}  // namespace

void cocos2d_Director_drawScene(Director *self) {
    void *base = self;

    long now = std::chrono::steady_clock::now().time_since_epoch().count();
    float dt = 0.0f;
    if (field<unsigned char>(base, kResetFlag) == 0) {
        float elapsed_us = static_cast<float>((now - field<long>(base, kLastTickNs)) / 1000);
        dt = elapsed_us / 1e6f;
        if (dt <= 0.0f) {
            dt = 0.0f;
        }
    } else {
        field<unsigned long>(base, kResetFlag) = 0;
    }
    field<float>(base, kDeltaTime) = dt;
    field<long>(base, kLastTickNs) = now;

    void *glview = field<void *>(base, kGLView);
    if (glview != nullptr) {
        unsigned long vtable = *reinterpret_cast<unsigned long *>(glview);
        lift_icall(reinterpret_cast<void *>(vtable + 0x40), glview);
    }

    void *dispatcher = field<void *>(base, kEventDispatcher);
    if (field<unsigned char>(base, kPausedFlag) == 0) {
        dispatch(dispatcher, field<void *>(base, kEventBeforeUpdate));
        cocos2d_Scheduler_update(reinterpret_cast<Scheduler *>(field<void *>(base, kScheduler)),
                                 field<float>(base, kDeltaTime));
        dispatch(dispatcher, field<void *>(base, kEventAfterUpdate));
    }

    cocos2d_Renderer_clear(reinterpret_cast<Renderer *>(field<void *>(base, kRenderer)));

    if (field<void *>(base, kNextScene) != nullptr) {
        cocos2d_Director_setNextScene(self);
    }

    void *scene = field<void *>(base, kRunningScene);
    if (scene != nullptr) {
        void *renderer = field<void *>(base, kRenderer);
        // Same arguments as GLView::renderScene (vaddr 0x72e4c8): scene->visit(renderer, identity, 0).
        static const float kIdentity[16] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                                            0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
        unsigned long sceneVtable = *reinterpret_cast<unsigned long *>(scene);
        lift_icall(reinterpret_cast<void *>(sceneVtable + 0x518), scene, renderer,
                   const_cast<float *>(kIdentity), 0u);
        dispatch(dispatcher, field<void *>(base, kEventAfterVisit));
    }

    cocos2d_Renderer_render(reinterpret_cast<Renderer *>(field<void *>(base, kRenderer)));
    dispatch(dispatcher, field<void *>(base, kEventAfterRender));

    field<int>(base, kFrameCounter) += 1;

    if (glview != nullptr) {
        unsigned long vtable = *reinterpret_cast<unsigned long *>(glview);
        lift_icall(reinterpret_cast<void *>(vtable + 0x20), glview);
    }
}

static lift_fn_register lift_reg_director_draw_scene(0x73ca04UL, reinterpret_cast<void *>(&cocos2d_Director_drawScene));
