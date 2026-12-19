#include <cstdint>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of the cocos2d::GL state-cache helpers (CCGLStateCache.cpp). The generated bodies are excluded in
// CMakeLists.txt: they call the GL entry points through variadic prototypes, which pass arguments on the stack on
// Apple arm64 so the driver sees garbage (GL_INVALID_ENUM on glActiveTexture, unbound textures), and several of
// them lost their argument entirely (glUseProgram(), glEnableVertexAttribArray(), glActiveTexture()).
//
// Cache layout in the data image (ELF .bss):
//   0xc1bc84      current program
//   0xc1bc88[16]  bound texture per unit
//   0xc1bcc8/cc   blend src / dst
//   0xc1bcd0      active texture enum
//   0xd8a184      enabled vertex-attrib mask
//   0xd8a188      bound VAO

extern "C" {
void glActiveTexture(unsigned int texture);
void glBindTexture(unsigned int target, unsigned int texture);
void glUseProgram(unsigned int program);
void glDeleteProgram(unsigned int program);
void glDeleteTextures(int n, const unsigned int *textures);
void glEnable(unsigned int cap);
void glDisable(unsigned int cap);
void glBlendFunc(unsigned int sfactor, unsigned int dfactor);
void glEnableVertexAttribArray(unsigned int index);
void glDisableVertexAttribArray(unsigned int index);
}

namespace {

constexpr unsigned int kGlTexture0 = 0x84c0;
constexpr unsigned int kGlTexture2D = 0xde1;
constexpr unsigned int kGlBlend = 0xbe2;
constexpr unsigned long kConfigurationGetInstance = 0x738ea0UL;
constexpr unsigned long kConfigurationSupportsShareableVAO = 0x739038UL;

unsigned int &current_program() { return *reinterpret_cast<unsigned int *>(&DAT_00c1bc84); }
unsigned int *bound_textures() { return reinterpret_cast<unsigned int *>(&DAT_00c1bc88); }
unsigned int &blend_src() { return *reinterpret_cast<unsigned int *>(&DAT_00c1bcc8); }
unsigned int &blend_dst() { return *reinterpret_cast<unsigned int *>(&DAT_00c1bccc); }
unsigned int &active_texture() { return *reinterpret_cast<unsigned int *>(&DAT_00c1bcd0); }
unsigned int &attrib_mask() { return *reinterpret_cast<unsigned int *>(&DAT_00d8a184); }
unsigned int &bound_vao() { return *reinterpret_cast<unsigned int *>(&DAT_00d8a188); }

StateBlock *default_state_block() { return *reinterpret_cast<StateBlock **>(&PTR__defaultState_00bc15e8); }

bool shareable_vao() {
    const long config = lift_fcall(kConfigurationGetInstance);
    return (lift_fcall(kConfigurationSupportsShareableVAO, config) & 1) != 0;
}

}  // namespace

void cocos2d_GL_bindTextureN(uint unit, uint texture, uint target) {
    if (bound_textures()[unit] == texture) {
        return;
    }
    bound_textures()[unit] = texture;
    if (active_texture() != kGlTexture0 + unit) {
        active_texture() = kGlTexture0 + unit;
        glActiveTexture(kGlTexture0 + unit);
    }
    glBindTexture(target, texture);
}

void cocos2d_GL_bindTexture2DN(uint unit, uint texture) { cocos2d_GL_bindTextureN(unit, texture, kGlTexture2D); }

void cocos2d_GL_bindTexture2D(uint texture) { cocos2d_GL_bindTextureN(0, texture, kGlTexture2D); }

void cocos2d_GL_deleteTexture(uint texture) {
    for (int unit = 0; unit < 16; ++unit) {
        if (bound_textures()[unit] == texture) {
            bound_textures()[unit] = 0xffffffffu;
        }
    }
    glDeleteTextures(1, &texture);
}

void cocos2d_GL_useProgram(uint program) {
    if (current_program() == program) {
        return;
    }
    current_program() = program;
    glUseProgram(program);
}

void cocos2d_GL_deleteProgram(uint program) {
    if (current_program() == program) {
        current_program() = 0xffffffffu;
    }
    glDeleteProgram(program);
}

// FUN_0088c288: the uncached part of GL::blendFunc.
static void gl_set_blending(int src, int dst) {
    if (src == 1 && dst == 0) {
        glDisable(kGlBlend);
        cocos2d_RenderState_StateBlock_setBlend(default_state_block(), false);
        return;
    }
    glEnable(kGlBlend);
    glBlendFunc(static_cast<unsigned int>(src), static_cast<unsigned int>(dst));
    cocos2d_RenderState_StateBlock_setBlend(default_state_block(), true);
    cocos2d_RenderState_StateBlock_setBlendSrc(default_state_block(), src);
    cocos2d_RenderState_StateBlock_setBlendDst(default_state_block(), dst);
}

void cocos2d_GL_blendFunc(uint src, uint dst) {
    if (blend_src() == src && blend_dst() == dst) {
        return;
    }
    blend_src() = src;
    blend_dst() = dst;
    gl_set_blending(static_cast<int>(src), static_cast<int>(dst));
}

void cocos2d_GL_enableVertexAttribs(uint flags) {
    if (bound_vao() != 0 && shareable_vao()) {
        bound_vao() = 0;
        lift_icall(&PTR_glBindVertexArrayOESEXT_00bc30f0, 0u);
    }
    for (unsigned int i = 0; i < 16; ++i) {
        const unsigned int bit = 1u << i;
        const bool want = (flags & bit) != 0;
        const bool have = (attrib_mask() & bit) != 0;
        if (want != have) {
            if (want) {
                glEnableVertexAttribArray(i);
            } else {
                glDisableVertexAttribArray(i);
            }
        }
    }
    attrib_mask() = flags;
}

static lift_fn_register lift_reg_gl_bind_texture_n(0x78c4f8UL, reinterpret_cast<void *>(&cocos2d_GL_bindTextureN));
static lift_fn_register lift_reg_gl_bind_texture_2d_n(0x78c3acUL,
                                                      reinterpret_cast<void *>(&cocos2d_GL_bindTexture2DN));
static lift_fn_register lift_reg_gl_bind_texture_2d(0x78c348UL, reinterpret_cast<void *>(&cocos2d_GL_bindTexture2D));
static lift_fn_register lift_reg_gl_delete_texture(0x78c568UL, reinterpret_cast<void *>(&cocos2d_GL_deleteTexture));
static lift_fn_register lift_reg_gl_use_program(0x78c23cUL, reinterpret_cast<void *>(&cocos2d_GL_useProgram));
static lift_fn_register lift_reg_gl_delete_program(0x78c220UL, reinterpret_cast<void *>(&cocos2d_GL_deleteProgram));
static lift_fn_register lift_reg_gl_set_blending(0x78c288UL, reinterpret_cast<void *>(&gl_set_blending));
static lift_fn_register lift_reg_gl_blend_func(0x78c258UL, reinterpret_cast<void *>(&cocos2d_GL_blendFunc));
static lift_fn_register lift_reg_gl_enable_vertex_attribs(0x78c798UL,
                                                          reinterpret_cast<void *>(&cocos2d_GL_enableVertexAttribs));
