#include <cmath>
#include <cstddef>
#include <cstring>
#include <new>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of the Scene-path members the generator skips because their signatures name cocos2d:: or std::.
// Ghidra addresses are shown in each comment. Registrations use ELF vaddrs (Ghidra minus 0x100000).

// Takes the camera as void*; the Camera* overload in engine_stubs.h is the generated vtable thunk.
void cocos2d_Camera_initDefault(void *self);

// Non-variadic overload matching generated/0x3b8620.c. The variadic declaration in engine_stubs.h cannot pass floats.
void cocos2d_Mat4_createOrthographicOffCenter(float, float, float, float, float, float, Mat4 *);

namespace {

constexpr unsigned long kNodeAnchor = 0x60;
constexpr unsigned long kNodeAnchorScaleX = 0x58;
constexpr unsigned long kNodeAnchorScaleY = 0x5c;
constexpr unsigned long kNodeAnchorPixelX = 0x68;
constexpr unsigned long kNodeAnchorPixelY = 0x6c;
constexpr unsigned long kNodeChildOffset = 0x190;
constexpr unsigned long kSceneCamera = 0x2d8;
constexpr unsigned long kDispatcherIsDispatching = 0x120;
constexpr unsigned long kDispatcherListenerVector = 0xd8;
constexpr unsigned long kDispatcherListenerEnd = 0xe0;
constexpr unsigned long kDispatcherListenerCap = 0xe8;

// Vec2 comparison tolerance from Ghidra 0x8359fc (double literal, as in the decompile).
constexpr double kVec2Epsilon = 1.1920929e-07;

// Address of the field at byte offset `off` inside an object of the engine's layout.
template <typename T>
T *slot(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

bool vec2_equals(const float *a, const float *b) {
    return std::fabs(a[0] - b[0]) < kVec2Epsilon && std::fabs(a[1] - b[1]) < kVec2Epsilon;
}

// Appends to the dispatcher's listener vector (libc++ layout: begin, end, end-of-capacity at +0xd8/+0xe0/+0xe8).
void listener_push_back(void *dispatcher, void *listener) {
    void **begin = static_cast<void **>(*slot<void *>(dispatcher, kDispatcherListenerVector));
    void **end = static_cast<void **>(*slot<void *>(dispatcher, kDispatcherListenerEnd));
    void **cap = static_cast<void **>(*slot<void *>(dispatcher, kDispatcherListenerCap));
    if (end != cap) {
        *end = listener;
        *slot<void *>(dispatcher, kDispatcherListenerEnd) = end + 1;
        return;
    }
    std::size_t size = static_cast<std::size_t>(end - begin);
    std::size_t oldCap = static_cast<std::size_t>(cap - begin);
    std::size_t newCap = oldCap * 2;
    if (newCap < size + 1) {
        newCap = size + 1;
    }
    void **buffer = static_cast<void **>(::operator new(newCap * sizeof(void *)));
    if (size != 0) {
        std::memcpy(buffer, begin, size * sizeof(void *));
    }
    buffer[size] = listener;
    if (begin != nullptr) {
        ::operator delete(begin);
    }
    *slot<void *>(dispatcher, kDispatcherListenerVector) = buffer;
    *slot<void *>(dispatcher, kDispatcherListenerEnd) = buffer + size + 1;
    *slot<void *>(dispatcher, kDispatcherListenerCap) = buffer + newCap;
}

}  // namespace

// Node::addChild(Node*), Ghidra 0x800b10.
void cocos2d_Node_addChild(void *self, void *child) {
    unsigned long childVtable = *reinterpret_cast<unsigned long *>(child);
    unsigned int zOrder = static_cast<unsigned int>(
        lift_icall(reinterpret_cast<void *>(childVtable + 0x30), child));
    unsigned long selfVtable = *reinterpret_cast<unsigned long *>(self);
    lift_icall(reinterpret_cast<void *>(selfVtable + 0x210), self, child, zOrder,
               static_cast<void *>(static_cast<unsigned char *>(child) + kNodeChildOffset));
}

// Scene::onProjectionChanged, bound as a member functor. x0 is the Scene and x1 the event (unused). Ghidra 0x813134.
void cocos2d_Scene_onProjectionChanged(void *self, void *) {
    void *camera = *slot<void *>(self, kSceneCamera);
    if (camera != nullptr) {
        cocos2d_Camera_initDefault(camera);
    }
}

// std::function bind-functor destroy hooks for the onProjectionChanged binding. Ghidra 0x8137d8 and 0x8137dc.
void scene_projection_functor_destroy(void *) {}

void scene_projection_functor_destroy_deallocate(void *self) {
    lift_icall(reinterpret_cast<void *>(&PTR_operator_delete_00bb3470), self);
}

// Node::setAnchorPoint(Vec2 const&). Named with the __0x suffix because generated/0x3beb80.c holds the vtable thunk
// under the plain name. Ghidra 0x7ff3fc.
void cocos2d_Node_setAnchorPoint__0x7ff3fc(void *self, const float *anchor) {
    if (vec2_equals(anchor, slot<const float>(self, kNodeAnchor))) {
        return;
    }
    std::memcpy(slot<void>(self, kNodeAnchor), anchor, 2 * sizeof(float));
    *slot<unsigned char>(self, 0x138) = 1;
    *slot<unsigned char>(self, 0xf4) = 1;
    *slot<float>(self, kNodeAnchorScaleX) = *slot<float>(self, kNodeAnchorPixelX) * anchor[0];
    *slot<float>(self, kNodeAnchorScaleY) = *slot<float>(self, kNodeAnchorPixelY) * anchor[1];
    *slot<unsigned char>(self, 0x149) = 1;
}

// EventDispatcher::addCustomEventListener(string const&, function<void(EventCustom*)> const&). Ghidra 0x8428f8.
EventListener *cocos2d_EventDispatcher_addCustomEventListener(EventDispatcher *self, void *name, function *callback) {
    EventListener *listener = cocos2d_EventListenerCustom_create(name, callback);
    unsigned long listenerVtable = *reinterpret_cast<unsigned long *>(listener);
    if ((lift_icall(reinterpret_cast<void *>(listenerVtable + 0x10), listener) & 1) == 0) {
        return listener;
    }
    *slot<unsigned long>(listener, 0x68) = 0;
    *slot<unsigned char>(listener, 0x70) = 0;
    *slot<unsigned int>(listener, 0x64) = 1;
    *slot<unsigned char>(listener, 0x60) = 1;
    if (*slot<int>(self, kDispatcherIsDispatching) == 0) {
        cocos2d_EventDispatcher_forceAddEventListener(self, listener);
    } else {
        listener_push_back(self, listener);
    }
    cocos2d_Ref_retain(reinterpret_cast<Ref *>(listener));
    return listener;
}

// Vec2::equals(Vec2 const&) const. Ghidra 0x8359fc.
bool cocos2d_Vec2_equals(const float *self, const float *other) {
    return vec2_equals(self, other);
}

// Camera::initDefault(), Ghidra 0x8bcd00. Its vtable thunk at 0x3bf6d0 forwards here through PTR_initDefault.
// Director::getWinSize (0x83dd30) and Director::getZEye (0x83d7a4) are inlined: field reads at +0x180 and +0x184.
void cocos2d_Camera_initDefault(void *self) {
    void *director = cocos2d_Director_getInstance();
    float width = *slot<float>(director, 0x180);
    float height = *slot<float>(director, 0x184);
    unsigned long vtable = *reinterpret_cast<unsigned long *>(self);
    Mat4 *matrix = slot<Mat4>(self, 0x2c8);
    int projection = *slot<int>(director, 0x17c);

    if (projection == 1) {
        float zEye = static_cast<float>(height / 1.1566);
        float farPlane = zEye + height * 0.5f;
        *slot<float>(self, 0x3d8) = 60.0f;
        *slot<float>(self, 0x3e8) = 10.0f;
        *slot<float>(self, 0x3e4) = width / height;
        *slot<float>(self, 0x3ec) = farPlane;
        cocos2d_Mat4_createPerspective(60.0f, width / height, 10.0f, farPlane, matrix);
        *slot<unsigned char>(self, 0x3f0) = 1;
        *slot<unsigned char>(self, 0x458) = 1;
        float eye[3] = {width * 0.5f, height * 0.5f, zEye};
        float center[3] = {width * 0.5f, height * 0.5f, 0.0f};
        float up[3] = {0.0f, 1.0f, 0.0f};
        lift_icall(reinterpret_cast<void *>(vtable + 0xe8), self, eye);
        lift_icall(reinterpret_cast<void *>(vtable + 0x518), self, center, up);
    } else if (projection == 0) {
        // Near/far pair is the 8-byte constant at vaddr 0x94f2d0: -1024.0f, 1024.0f.
        *slot<float>(self, 0x3e8) = -1024.0f;
        *slot<float>(self, 0x3ec) = 1024.0f;
        *slot<float>(self, 0x3dc) = width;
        *slot<float>(self, 0x3e0) = height;
        cocos2d_Mat4_createOrthographicOffCenter(0.0f, width, 0.0f, height, -1024.0f, 1024.0f, matrix);
        *slot<unsigned char>(self, 0x3f0) = 1;
        *slot<unsigned char>(self, 0x458) = 1;
        float zero[3] = {0.0f, 0.0f, 0.0f};
        lift_icall(reinterpret_cast<void *>(vtable + 0xe8), self, zero);
        lift_icall(reinterpret_cast<void *>(vtable + 0x180), self, zero);
    }
}

static lift_fn_register lift_reg_scene_node_add_child(0x700b10UL, reinterpret_cast<void *>(static_cast<void (*)(void *, void *)>(&cocos2d_Node_addChild)));
static lift_fn_register lift_reg_scene_on_projection_changed(0x713134UL, reinterpret_cast<void *>(&cocos2d_Scene_onProjectionChanged));
static lift_fn_register lift_reg_scene_projection_functor_destroy(0x7137d8UL, reinterpret_cast<void *>(&scene_projection_functor_destroy));
static lift_fn_register lift_reg_scene_projection_functor_destroy_deallocate(0x7137dcUL, reinterpret_cast<void *>(&scene_projection_functor_destroy_deallocate));
static lift_fn_register lift_reg_node_set_anchor_point(0x6ff3fcUL, reinterpret_cast<void *>(&cocos2d_Node_setAnchorPoint__0x7ff3fc));
static lift_fn_register lift_reg_event_dispatcher_add_custom_listener(0x7428f8UL, reinterpret_cast<void *>(&cocos2d_EventDispatcher_addCustomEventListener));
static lift_fn_register lift_reg_vec2_equals(0x7359fcUL, reinterpret_cast<void *>(&cocos2d_Vec2_equals));
static lift_fn_register lift_reg_camera_init_default(0x7bcd00UL, reinterpret_cast<void *>(&cocos2d_Camera_initDefault));
