#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Renderer::clear (ELF 0x77e7e8). The generated body calls glDepthMask/glClearColor/glClear
// through variadic prototypes, which pass garbage on Apple arm64: the clear raised GL_INVALID_VALUE every frame and
// the clear colour never applied. The clear colour is the four floats at the start of the Renderer.

extern "C" {
void glClear(unsigned int mask);
void glClearColor(float r, float g, float b, float a);
void glDepthMask(unsigned char flag);
}

namespace {

constexpr unsigned int kGlColorAndDepthBufferBits = 0x4100;

}  // namespace

void cocos2d_Renderer_clear(Renderer *self) {
    float color[4];
    std::memcpy(color, self, sizeof color);
    glDepthMask(1);
    glClearColor(color[0], color[1], color[2], color[3]);
    glClear(kGlColorAndDepthBufferBits);
    glDepthMask(0);
    cocos2d_RenderState_StateBlock_setDepthWrite(
        *reinterpret_cast<StateBlock **>(lift_load(&PTR__defaultState_00bc15e8, 0, 8)), false);
}

static lift_fn_register lift_reg_renderer_clear(0x77e7e8UL, reinterpret_cast<void *>(&cocos2d_Renderer_clear));
