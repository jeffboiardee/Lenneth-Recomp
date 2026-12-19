#include <cstddef>
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::DrawNode::draw(Renderer*, Mat4 const&, uint) (ELF 0x6ed860). For each buffer whose count
// is nonzero, it inits the command, binds a DrawNode member function (onDraw, onDrawGLLine, onDrawGLPoint) into the
// command's std::function slot, and queues the command on the renderer. The bind object is laid out as the Android
// libc++ build lays it out: member pointer at +0x0, this at +0x10, a Mat4 copy at +0x18, flags at +0x58.

namespace {

constexpr unsigned long kCustomCommandInit = 0x76a064UL;
constexpr unsigned long kMat4CopyCtor = 0x732778UL;
constexpr unsigned long kMat4Dtor = 0x73278cUL;
constexpr unsigned long kFunctionAssignBind = 0x6eda1cUL;
constexpr unsigned long kRendererAddCommand = 0x77d904UL;

void queue_draw_buffer(unsigned char *self, void *renderer, const void *transform, std::uint32_t flags,
                       std::size_t count_off, std::size_t cmd_off, std::size_t func_off, const void *bound_member) {
    std::int32_t count;
    std::memcpy(&count, self + count_off, sizeof count);
    if (count == 0) {
        return;
    }

    float z;
    std::memcpy(&z, self + 0x15c, sizeof z);
    unsigned char *cmd = self + cmd_off;
    lift_fcall(kCustomCommandInit, cmd, z, transform, flags);

    alignas(8) unsigned char bind[0x60];
    std::memcpy(bind, bound_member, 16);
    void *node = self;
    std::memcpy(bind + 0x10, &node, sizeof node);
    lift_fcall(kMat4CopyCtor, bind + 0x18, transform);
    std::memcpy(bind + 0x58, &flags, sizeof flags);
    lift_fcall(kFunctionAssignBind, self + func_off, bind);
    lift_fcall(kMat4Dtor, bind + 0x18);

    lift_fcall(kRendererAddCommand, renderer, cmd);
}

void draw_node_draw(void *self, void *renderer, void *transform, std::uint32_t flags) {
    unsigned char *node = static_cast<unsigned char *>(self);
    queue_draw_buffer(node, renderer, transform, flags, 0x2dc, 0x330, 0x350, &LIFT_DATA_AT(0x941440));
    queue_draw_buffer(node, renderer, transform, flags, 0x2ec, 0x380, 0x3a0, &LIFT_DATA_AT(0x941450));
    queue_draw_buffer(node, renderer, transform, flags, 0x310, 0x3d0, 0x3f0, &LIFT_DATA_AT(0x941460));
}

}  // namespace

static lift_fn_register lift_reg_draw_node_draw(0x6ed860UL, reinterpret_cast<void *>(&draw_node_draw));
