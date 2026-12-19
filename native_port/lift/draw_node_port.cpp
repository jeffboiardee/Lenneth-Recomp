#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::DrawNode (Ghidra 0x7ecf68 ctor, 0x7ed1a4 create, 0x7ed334 init; vaddrs 0x6ecf68,
// 0x6ed1a4, 0x6ed334). Divergences from the decompile:
//  - init takes only the no-VAO branch. Configuration::supportsShareableVAO() returns 0 in this build, and the
//    VAO branch aborts with a message if it is ever taken.
//  - The "event_renderer_recreated" listener gets an empty std::function callback instead of the decompiled
//    handler, so the listener is registered but never invoked.
//  - EventDispatcher::addEventListenerWithSceneGraphPriority is the interim port in event_dispatcher_port.cpp.
#define PTR_SHADER_NAME_POSITION_LENGTH_TEXTURE_COLOR_00bc0810 LIFT_DATA_AT(0xac0810)
#define PTR_vtable_DrawNode_00bc48b0 LIFT_DATA_AT(0xac48b0)

extern "C" void glGenBuffers(int n, unsigned int *buffers);
extern "C" void glBindBuffer(unsigned int target, unsigned int buffer);
extern "C" void glBufferData(unsigned int target, long size, const void *data, unsigned int usage);

namespace {

constexpr std::size_t kDrawNodeSize = 0x430;
constexpr unsigned int kGlArrayBuffer = 0x8892;
constexpr unsigned int kGlStreamDraw = 0x88e0;
constexpr std::size_t kVertexStride = 0x14;

template <class T>
T &field(void *base, std::size_t off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

unsigned char *vptr_of(void *obj) {
    return *reinterpret_cast<unsigned char **>(obj);
}

// Growth step shared by the three vertex buffers. Mirrors the decompile: grow when count is below cap + n.
void grow_vertex_buffer(void *self, std::size_t countOff, std::size_t capOff, std::size_t bufOff, int n) {
    int count = field<int>(self, countOff);
    if (count < field<int>(self, capOff) + n) {
        int add = (count < n + 1) ? n : count;
        field<int>(self, countOff) = add + count;
        field<void *>(self, bufOff) = std::realloc(field<void *>(self, bufOff),
                                                   static_cast<std::size_t>(add + count) * kVertexStride);
    }
}

void upload_buffer(unsigned int *idField, int count, const void *data) {
    glGenBuffers(1, idField);
    glBindBuffer(kGlArrayBuffer, *idField);
    glBufferData(kGlArrayBuffer, static_cast<long>(count) * static_cast<long>(kVertexStride), data, kGlStreamDraw);
}

void draw_node_ctor(void *self, int param) {
    lift_fcall(0x6fe070UL, self);

    field<std::uint64_t>(self, 0x2c8) = 0;
    field<std::uint64_t>(self, 0x2c0) = 0;
    field<std::uint64_t>(self, 0x2d8) = 0;
    field<std::uint64_t>(self, 0x2d0) = 0;
    field<std::uint64_t>(self, 0x2e8) = 0;
    field<std::uint64_t>(self, 0x2e0) = 0;
    *reinterpret_cast<unsigned char **>(self) = reinterpret_cast<unsigned char *>(lift_load(&PTR_vtable_DrawNode_00bc48b0, 0, 8)) + 0x10;
    field<std::uint64_t>(self, 0x2f0) = 0;

    lift_fcall(0x76033cUL, reinterpret_cast<unsigned char *>(self) + 0x2f8);
    field<std::uint32_t>(self, 0x310) = 0;
    field<std::uint64_t>(self, 0x318) = 0;
    field<std::uint64_t>(self, 0x308) = 0;

    lift_fcall(0x76a028UL, reinterpret_cast<unsigned char *>(self) + 0x330);
    lift_fcall(0x76a028UL, reinterpret_cast<unsigned char *>(self) + 0x380);
    lift_fcall(0x76a028UL, reinterpret_cast<unsigned char *>(self) + 0x3d0);

    field<std::uint16_t>(self, 0x420) = 0;
    field<std::uint8_t>(self, 0x422) = 0;
    field<int>(self, 0x424) = param;
    field<int>(self, 0x428) = param;
    field<std::uint64_t>(self, 0x320) =
        *reinterpret_cast<std::uint64_t *>(lift_load(&PTR_ALPHA_PREMULTIPLIED_00bc2ee0, 0, 8));
}

void *draw_node_create(int param) {
    void *self = operator_new__(kDrawNodeSize, reinterpret_cast<nothrow_t *>(lift_load(&PTR_nothrow_00bc58f0, 0, 8)));
    if (self == nullptr) {
        return nullptr;
    }
    draw_node_ctor(self, param);
    if ((lift_icall(reinterpret_cast<void *>(vptr_of(self) + 0x4e8), self) & 1) == 0) {
        lift_icall(reinterpret_cast<void *>(vptr_of(self) + 8), self);
        return nullptr;
    }
    cocos2d_Ref_autorelease(reinterpret_cast<Ref *>(self));
    return self;
}

long draw_node_init(void *self) {
    field<std::uint64_t>(self, 0x320) =
        *reinterpret_cast<std::uint64_t *>(lift_load(&PTR_ALPHA_PREMULTIPLIED_00bc2ee0, 0, 8));

    const char *shaderName = *reinterpret_cast<const char *const *>(
        lift_load(&PTR_SHADER_NAME_POSITION_LENGTH_TEXTURE_COLOR_00bc0810, 0, 8));
    lift_string name;
    lift_string_lift_string(&name, shaderName);
    void *state = reinterpret_cast<void *>(lift_fcall(0x772a44UL, &name));
    lift_icall(reinterpret_cast<void *>(vptr_of(self) + 0x300), self, state);
    if ((field<std::uint8_t>(&name, 0) & 1) != 0) {
        lift_delete(field<void *>(&name, 0x10));
    }

    grow_vertex_buffer(self, 0x2d8, 0x2dc, 0x2e0, 0x200);
    grow_vertex_buffer(self, 0x2e8, 0x2ec, 0x2f0, 0x40);
    grow_vertex_buffer(self, 0x30c, 0x310, 0x318, 0x100);

    Configuration::getInstance();
    if (Configuration::supportsShareableVAO() & 1) {
        std::fprintf(stderr, "DrawNode::init: VAO branch is not ported (supportsShareableVAO returned nonzero)\n");
        std::abort();
    }
    upload_buffer(&field<unsigned int>(self, 0x2c4), field<int>(self, 0x2d8), field<void *>(self, 0x2e0));
    upload_buffer(&field<unsigned int>(self, 0x2d4), field<int>(self, 0x30c), field<void *>(self, 0x318));
    upload_buffer(&field<unsigned int>(self, 0x2cc), field<int>(self, 0x2e8), field<void *>(self, 0x2f0));
    glBindBuffer(kGlArrayBuffer, 0);

    field<std::uint16_t>(self, 0x420) = 0x101;
    field<std::uint8_t>(self, 0x422) = 1;

    lift_string listenerName;
    lift_string_lift_string(&listenerName, "event_renderer_recreated");
    std::uint64_t functor[5] = {};  // an empty std::function: 0x28 bytes, null __f_ at +0x20
    EventListener *listener = cocos2d_EventListenerCustom_create(&listenerName, reinterpret_cast<function *>(functor));
    if ((field<std::uint8_t>(&listenerName, 0) & 1) != 0) {
        lift_delete(field<void *>(&listenerName, 0x10));
    }

    void *dispatcher = field<void *>(self, 0x1d8);
    lift_fcall(0x742774UL, dispatcher, listener, self);
    return 1;
}

void draw_node_clear(void *self) {
    field<std::uint32_t>(self, 0x2dc) = 0;
    field<std::uint32_t>(self, 0x310) = 0;
    field<std::uint32_t>(self, 0x2ec) = 0;
    field<std::uint8_t>(self, 0x420) = 1;
    field<std::uint16_t>(self, 0x421) = 0x101;
    field<std::uint32_t>(self, 0x424) = field<std::uint32_t>(self, 0x428);
}

}  // namespace

static lift_fn_register lift_reg_draw_node_clear(0x6f0068UL, reinterpret_cast<void *>(&draw_node_clear));
static lift_fn_register lift_reg_draw_node_ctor(0x6ecf68UL, reinterpret_cast<void *>(&draw_node_ctor));
static lift_fn_register lift_reg_draw_node_create(0x6ed1a4UL, reinterpret_cast<void *>(&draw_node_create));
static lift_fn_register lift_reg_draw_node_init(0x6ed334UL, reinterpret_cast<void *>(&draw_node_init));
