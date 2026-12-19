#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

extern "C" void glEnable(unsigned int cap);
extern "C" void glDisable(unsigned int cap);
void cocos2d_GLView_setScissorInPoints(GLView *self, float x, float y, float w, float h);

// Hand port of ScissorNode::visit (vaddr 0x3b68a0). The original brackets the base Node::visit with two
// CustomCommands (+0x2c0, std::function at +0x2e0; +0x310, std::function at +0x330) whose functors are lambdas
// capturing `this`:
//   $_0 (operator() 0x3b6a40): glEnable(GL_SCISSOR_TEST), then GLView::setScissorInPoints (GLView vtable +0xc0, the
//       GLView being Director(+0x180)->+0xf0) with the node's rectangle (+0x360 x, +0x364 top y, +0x368 w, +0x36c h)
//       scaled by the float behind GOT 0xac59c0 (1 when not positive) and offset by the floats behind GOT 0xac2450 (x)
//       and 0xac4640 (y): x' = ox + x*s, y' = oy + (top - h)*s, w' = w*s, h' = h*s.
//   $_1 (operator() 0x3b6ca0): glDisable(GL_SCISSOR_TEST).
// The decompiler mangles the inlined std::function assignment into bogus calls, so the generated body is not used.
// Here each std::function holds a host functor in its small buffer (libc++ layout: 0x20-byte buffer, then the __f_
// pointer): {host vtable, ScissorNode*}. CustomCommand::execute calls vtable +0x30 with the functor; the std::function
// destructor calls +0x20 (in place) or +0x28, which have nothing to free.
namespace {

constexpr unsigned kGlScissorTest = 0x0C11;
constexpr unsigned long kCustomCommandInit = 0x76a064UL;
constexpr unsigned long kRendererAddCommand = 0x77d904UL;

template <typename T>
T rd(const unsigned char *p, unsigned long off) {
    T v;
    std::memcpy(&v, p + off, sizeof v);
    return v;
}

float got_float(unsigned long got) {
    auto *p = reinterpret_cast<const float *>(lift_load(&LIFT_DATA_AT(got), 0, 8));
    return p != nullptr ? *p : 0.0f;
}

void functor_nop(void *) {}

void scissor_enable(void *functor) {
    auto *node = rd<unsigned char *>(static_cast<unsigned char *>(functor), 8);
    glEnable(kGlScissorTest);
    auto *director = rd<unsigned char *>(node, 0x180);
    auto *glview = director != nullptr ? rd<GLView *>(director, 0xf0) : nullptr;
    if (glview == nullptr) return;
    float s = got_float(0xac59c0);
    if (!(s > 0.0f)) s = 1.0f;
    const float x = rd<float>(node, 0x360), top = rd<float>(node, 0x364);
    const float w = rd<float>(node, 0x368), h = rd<float>(node, 0x36c);
    cocos2d_GLView_setScissorInPoints(glview, got_float(0xac2450) + x * s, got_float(0xac4640) + (top - h) * s, w * s,
                                      h * s);
}

void scissor_disable(void *) { glDisable(kGlScissorTest); }

void *const kEnableVtable[9] = {
    reinterpret_cast<void *>(&functor_nop), reinterpret_cast<void *>(&functor_nop), nullptr, nullptr,
    reinterpret_cast<void *>(&functor_nop), reinterpret_cast<void *>(&functor_nop),
    reinterpret_cast<void *>(&scissor_enable), nullptr, nullptr};
void *const kDisableVtable[9] = {
    reinterpret_cast<void *>(&functor_nop), reinterpret_cast<void *>(&functor_nop), nullptr, nullptr,
    reinterpret_cast<void *>(&functor_nop), reinterpret_cast<void *>(&functor_nop),
    reinterpret_cast<void *>(&scissor_disable), nullptr, nullptr};

void set_functor(unsigned char *function, void *const *vtable, void *node) {
    auto *old = rd<unsigned char *>(function, 0x20);
    if (old != nullptr) {  // release whatever was there (the game's own functor, or ours: a no-op)
        auto *vt = rd<unsigned char *>(old, 0);
        lift_icall(vt + (old == function ? 0x20 : 0x28), old);
    }
    const void *vt = vtable;
    std::memcpy(function, &vt, sizeof vt);
    std::memcpy(function + 8, &node, sizeof node);
    unsigned char *self = function;
    std::memcpy(function + 0x20, &self, sizeof self);
}

void queue(unsigned char *node, void *renderer, const void *transform, std::uint32_t flags, unsigned long cmd_off,
           void *const *vtable) {
    unsigned char *cmd = node + cmd_off;
    lift_fcall(kCustomCommandInit, cmd, rd<float>(node, 0x15c), transform, flags);
    set_functor(cmd + 0x20, vtable, node);
    lift_fcall(kRendererAddCommand, renderer, cmd);
}

void scissor_node_visit(void *self, Renderer *renderer, const Mat4 *transform, unsigned int flags) {
    auto *node = static_cast<unsigned char *>(self);
    queue(node, renderer, transform, flags, 0x2c0, kEnableVtable);
    cocos2d_Node_visit(self, renderer, transform, flags);
    queue(node, renderer, transform, flags, 0x310, kDisableVtable);
}

}  // namespace

static lift_fn_register lift_reg_scissor_node_visit(0x3b68a0UL, reinterpret_cast<void *>(&scissor_node_visit));
