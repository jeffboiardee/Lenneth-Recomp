#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of OnceDrawNode::visit(Renderer*, const Mat4&, unsigned) (vaddr 0x3a94a8). Runs Node::visit, then
// counts down the int32 at +0x438 on frames that are drawn. When the count reaches zero it clears the DrawNode.
// draw_node_clear is file-local in draw_node_port.cpp, so it is reached through the registry.

void cocos2d_Node_visit(void *self, Renderer *renderer, const Mat4 *parent, unsigned int flags);
unsigned char xplibgpu_frame_is_draw(void);

void once_draw_node_visit(void *self, Renderer *renderer, const Mat4 *parent, unsigned int flags) {
    cocos2d_Node_visit(self, renderer, parent, flags);
    int *remaining = reinterpret_cast<int *>(static_cast<unsigned char *>(self) + 0x438);
    if (*remaining == 0 || !(xplibgpu_frame_is_draw() & 1)) {
        return;
    }
    if (--*remaining == 0) {
        lift_fcall(0x6f0068UL, self);
    }
}

static lift_fn_register lift_reg_once_draw_node_visit(0x3a94a8UL, reinterpret_cast<void *>(&once_draw_node_visit));
