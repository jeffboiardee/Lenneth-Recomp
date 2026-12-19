#include <cstdint>
#include <cstdio>
#include <cstdlib>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::Renderer::initGLView (ELF 0x77d594). The generated body calls glGenBuffers through a
// variadic prototype (so the VBO/IBO names at +0x1b007c stay 0 and every batched glBufferData fails with
// GL_INVALID_OPERATION), invokes the listener functor's vtable with no this, and stores _glViewAssigned as 8 bytes
// instead of 1.
//
// Divergences, matching draw_node_port.cpp:
//  - The "event_renderer_recreated" listener is registered with an empty std::function. The event is only fired
//    when Android recreates the GL context, which never happens on this host.
//  - Only the no-VAO branch is ported. Configuration::supportsShareableVAO() returns 0 in this build; the VAO
//    branch aborts loudly if it is ever taken.

extern "C" void glGenBuffers(int n, unsigned int *buffers);

namespace {

constexpr unsigned long kListenerOffset = 0x1b00c0;
constexpr unsigned long kBuffersOffset = 0x1b007c;
constexpr unsigned long kGlViewAssignedOffset = 0x1b0098;
constexpr unsigned long kDirectorEventDispatcherOffset = 0xb0;
constexpr unsigned long kDirectorGetInstance = 0x73b614UL;
constexpr unsigned long kAddEventListenerWithFixedPriority = 0x742834UL;
constexpr unsigned long kConfigurationGetInstance = 0x738ea0UL;
constexpr unsigned long kConfigurationSupportsShareableVAO = 0x739038UL;

template <class T>
T &field(void *base, unsigned long off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

}  // namespace

void cocos2d_Renderer_initGLView(Renderer *self) {
    lift_string listenerName;
    lift_string_lift_string(&listenerName, "event_renderer_recreated");
    std::uint64_t functor[5] = {};  // an empty std::function: 0x28 bytes, null __f_ at +0x20
    EventListener *listener = cocos2d_EventListenerCustom_create(&listenerName, reinterpret_cast<function *>(functor));
    field<EventListener *>(self, kListenerOffset) = listener;
    if ((field<std::uint8_t>(&listenerName, 0) & 1) != 0) {
        lift_delete(field<void *>(&listenerName, 0x10));
    }

    auto *director = reinterpret_cast<unsigned char *>(lift_fcall(kDirectorGetInstance));
    void *dispatcher = *reinterpret_cast<void **>(director + kDirectorEventDispatcherOffset);
    lift_fcall(kAddEventListenerWithFixedPriority, dispatcher, listener, -1);

    const long config = lift_fcall(kConfigurationGetInstance);
    if ((lift_fcall(kConfigurationSupportsShareableVAO, config) & 1) != 0) {
        std::fprintf(stderr, "Renderer::initGLView: VAO branch is not ported (supportsShareableVAO returned nonzero)\n");
        std::abort();
    }
    glGenBuffers(2, &field<unsigned int>(self, kBuffersOffset));
    field<std::uint8_t>(self, kGlViewAssignedOffset) = 1;
}

static lift_fn_register lift_reg_renderer_init_glview(0x77d594UL,
                                                      reinterpret_cast<void *>(&cocos2d_Renderer_initGLView));
