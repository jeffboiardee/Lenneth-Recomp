#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of ScissorNode::visit (vaddr 0x3b68a0). The original brackets the base Node::visit with two
// scissor CustomCommands (enable before the children, disable after), wiring each command's std::function
// callback inline. The decompiler mangles that inlined std::function construction and teardown into bogus
// nullary calls, so the lifted body cannot be used. This port renders the children through the base
// Node::visit and omits the scissor clipping; the dialog content draws unclipped.
namespace {

void scissor_node_visit(void *self, Renderer *renderer, const Mat4 *transform, unsigned int flags) {
    cocos2d_Node_visit(self, renderer, transform, flags);
}

}  // namespace

static lift_fn_register lift_reg_scissor_node_visit(0x3b68a0UL, reinterpret_cast<void *>(&scissor_node_visit));
