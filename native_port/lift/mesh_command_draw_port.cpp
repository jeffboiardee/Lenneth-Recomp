#include <cstdint>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of the cocos2d::MeshCommand, PrimitiveCommand, and BatchCommand draw entry points, plus the two
// Pass::bind overloads they call (ELF 0x7d6da4, 0x7d6e10). The generated bodies are excluded in CMakeLists.txt because
// they call variadic GL prototypes, which pass arguments incorrectly on Apple arm64. VAO entry points are read from GOT
// slots that eglGetProcAddress fills with host pointers, so they are called through lift_icall.

extern "C" {
void glBindBuffer(unsigned int target, unsigned int buffer);
void glDrawElements(unsigned int mode, int count, unsigned int type, const void *indices);
void glEnableVertexAttribArray(unsigned int index);
}

namespace {

constexpr unsigned int kGlArrayBuffer = 0x8892;
constexpr unsigned int kGlElementArrayBuffer = 0x8893;
constexpr unsigned long kRendererOffset = 0x198;
constexpr unsigned long kDrawCalls = 0x1b00a0;
constexpr unsigned long kDrawIndices = 0x1b00a8;

template <typename T>
T &at(void *base, unsigned long off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

void count_draw(long index_count) {
    void *renderer = at<void *>(cocos2d_Director_getInstance(), kRendererOffset);
    at<long>(renderer, kDrawCalls) += 1;
    at<long>(renderer, kDrawIndices) += index_count;
}

void draw_elements(void *cmd) {
    glDrawElements(at<unsigned int>(cmd, 0x44), at<int>(cmd, 0x50), at<unsigned int>(cmd, 0x48), nullptr);
}

// Technique passes: technique+0x78 points at the pass container, whose Pass* vector is at +0x60 (begin) and +0x68 (end).
void **technique_pass_begin(void *cmd) {
    void *passes = at<void *>(at<void *>(cmd, 0x98), 0x78);
    return at<void **>(passes, 0x60);
}

void **technique_pass_end(void *cmd) {
    void *passes = at<void *>(at<void *>(cmd, 0x98), 0x78);
    return at<void **>(passes, 0x68);
}

GLProgramState *state_for_mesh(void *cmd) {
    if (at<void *>(cmd, 0x98) == nullptr) {
        return at<GLProgramState *>(cmd, 0xa0);
    }
    void *first_pass = *technique_pass_begin(cmd);
    return reinterpret_cast<GLProgramState *>(static_cast<uintptr_t>(cocos2d_Pass_getGLProgramState(static_cast<Pass *>(first_pass))));
}

// Pass::bind(const Mat4 &, bool), 0x7d6e10. The attribute binding is applied only when the flag is set.
void pass_bind(void *pass, Mat4 *mat, bool bind_attributes) {
    void *attributes = at<void *>(pass, 0x50);
    if (bind_attributes && attributes != nullptr) {
        cocos2d_VertexAttribBinding_bind(static_cast<VertexAttribBinding *>(attributes));
    }
    void *state = at<void *>(pass, 0x48);
    if (state == nullptr) {
        void *node = at<void *>(at<void *>(at<void *>(pass, 0x20), 0x20), 0x80);
        state = reinterpret_cast<void *>(static_cast<uintptr_t>(cocos2d_Node_getGLProgramState(static_cast<Node *>(node))));
    }
    auto *gls = static_cast<GLProgramState *>(state);
    cocos2d_GLProgramState_applyGLProgram(gls, mat);
    cocos2d_GLProgramState_applyUniforms(gls);
    cocos2d_RenderState_bind(reinterpret_cast<RenderState *>(pass), static_cast<Pass *>(pass));
}

// Pass::bind(const Mat4 &), 0x7d6da4. Same as the flagged overload with the attribute binding always applied.
void pass_bind_one_arg(void *pass, Mat4 *mat) {
    pass_bind(pass, mat, true);
}

}  // namespace

// Pass::bind overloads are called only from the MeshCommand family, so the two entry points below are registered
// for the vaddrs rather than exported under the variadic cocos2d_Pass_bind stub.
static lift_fn_register lift_reg_pass_bind_one_arg(0x7d6da4UL, reinterpret_cast<void *>(&pass_bind_one_arg));
static lift_fn_register lift_reg_pass_bind_flagged(0x7d6e10UL, reinterpret_cast<void *>(&pass_bind));

void cocos2d_MeshCommand_execute(MeshCommand *self) {
    void *cmd = self;
    glBindBuffer(kGlArrayBuffer, at<unsigned int>(cmd, 0x3c));
    glBindBuffer(kGlElementArrayBuffer, at<unsigned int>(cmd, 0x40));
    if (at<void *>(cmd, 0x98) == nullptr) {
        cocos2d_GLProgramState_apply(at<GLProgramState *>(cmd, 0xa0), &at<Mat4>(cmd, 0x58));
        cocos2d_GL_bindTexture2D(at<unsigned int>(cmd, 0xb0));
        cocos2d_RenderState_StateBlock_bind(at<StateBlock *>(cmd, 0xa8));
        draw_elements(cmd);
        count_draw(at<long>(cmd, 0x50));
    } else {
        void **end = technique_pass_end(cmd);
        for (void **it = technique_pass_begin(cmd); it != end; ++it) {
            pass_bind(*it, &at<Mat4>(cmd, 0x58), true);
            draw_elements(cmd);
            count_draw(at<long>(cmd, 0x50));
            cocos2d_Pass_unbind(static_cast<Pass *>(*it));
        }
    }
    glBindBuffer(kGlElementArrayBuffer, 0);
    glBindBuffer(kGlArrayBuffer, 0);
}

void cocos2d_MeshCommand_batchDraw(MeshCommand *self) {
    void *cmd = self;
    if (at<void *>(cmd, 0x98) == nullptr) {
        cocos2d_GLProgramState_applyGLProgram(at<GLProgramState *>(cmd, 0xa0), &at<Mat4>(cmd, 0x58));
        cocos2d_GL_bindTexture2D(at<unsigned int>(cmd, 0xb0));
        cocos2d_RenderState_StateBlock_bind(at<StateBlock *>(cmd, 0xa8));
        draw_elements(cmd);
        count_draw(at<long>(cmd, 0x50));
    } else {
        void **end = technique_pass_end(cmd);
        for (void **it = technique_pass_begin(cmd); it != end; ++it) {
            pass_bind(*it, &at<Mat4>(cmd, 0x58), true);
            draw_elements(cmd);
            count_draw(at<long>(cmd, 0x50));
            cocos2d_Pass_unbind(static_cast<Pass *>(*it));
        }
    }
}

void cocos2d_MeshCommand_buildVAO(MeshCommand *self) {
    void *cmd = self;
    GLProgramState *gls = state_for_mesh(cmd);
    if (at<unsigned int>(cmd, 0x38) != 0) {
        lift_icall(&PTR_glDeleteVertexArraysOESEXT_00bc3d50, 1, &at<unsigned int>(cmd, 0x38));
        at<unsigned int>(cmd, 0x38) = 0;
        cocos2d_GL_bindVAO(0);
    }
    lift_icall(&PTR_glGenVertexArraysOESEXT_00bc3f78, 1, &at<unsigned int>(cmd, 0x38));
    cocos2d_GL_bindVAO(at<unsigned int>(cmd, 0x38));
    glBindBuffer(kGlArrayBuffer, at<unsigned int>(cmd, 0x3c));
    unsigned int flags = cocos2d_GLProgramState_getVertexAttribsFlags(gls);
    if (flags != 0) {
        unsigned int index = 0;
        do {
            unsigned int bit = 1u << (index & 0x1f);
            if ((bit & flags) != 0) {
                glEnableVertexAttribArray(index);
            }
            flags &= ~bit;
            ++index;
        } while (flags != 0);
    }
    cocos2d_GLProgramState_applyAttributes(gls, false);
    glBindBuffer(kGlElementArrayBuffer, at<unsigned int>(cmd, 0x40));
    cocos2d_GL_bindVAO(0);
    glBindBuffer(kGlArrayBuffer, 0);
    glBindBuffer(kGlElementArrayBuffer, 0);
}

void cocos2d_MeshCommand_preBatchDraw(MeshCommand *self) {
    void *cmd = self;
    if (at<void *>(cmd, 0x98) != nullptr) {
        return;
    }
    Configuration::getInstance();
    bool shareable_vao = (Configuration::supportsShareableVAO() & 1) != 0;
    if (shareable_vao && at<unsigned int>(cmd, 0x38) == 0) {
        cocos2d_MeshCommand_buildVAO(self);
    }
    unsigned int vao = at<unsigned int>(cmd, 0x38);
    if (vao != 0) {
        cocos2d_GL_bindVAO(vao);
        return;
    }
    glBindBuffer(kGlArrayBuffer, at<unsigned int>(cmd, 0x3c));
    cocos2d_GLProgramState_applyAttributes(state_for_mesh(cmd), true);
    glBindBuffer(kGlElementArrayBuffer, at<unsigned int>(cmd, 0x40));
}

void cocos2d_PrimitiveCommand_execute(PrimitiveCommand *self) {
    void *cmd = self;
    cocos2d_GL_bindTexture2D(at<unsigned int>(cmd, 0x1c));
    cocos2d_GL_blendFunc(at<unsigned int>(cmd, 0x28), at<unsigned int>(cmd, 0x2c));
    cocos2d_GLProgramState_apply(at<GLProgramState *>(cmd, 0x20), &at<Mat4>(cmd, 0x38));
    void *primitive = at<void *>(cmd, 0x30);
    cocos2d_Primitive_draw(static_cast<Primitive *>(primitive));
    count_draw(at<int>(primitive, 0x24));
}

void cocos2d_BatchCommand_execute(BatchCommand *self) {
    void *cmd = self;
    lift_fcall(0x76b900UL, at<GLProgram *>(cmd, 0x20));
    cocos2d_GLProgram_setUniformsForBuiltins(at<GLProgram *>(cmd, 0x20), &at<Mat4>(cmd, 0x38));
    cocos2d_GL_bindTexture2D(at<unsigned int>(cmd, 0x1c));
    cocos2d_GL_blendFunc(at<unsigned int>(cmd, 0x28), at<unsigned int>(cmd, 0x2c));
    cocos2d_TextureAtlas_drawQuads(at<TextureAtlas *>(cmd, 0x30));
}

static lift_fn_register lift_reg_mesh_execute(0x7d680cUL, reinterpret_cast<void *>(&cocos2d_MeshCommand_execute));
static lift_fn_register lift_reg_mesh_batch_draw(0x7d66c0UL, reinterpret_cast<void *>(&cocos2d_MeshCommand_batchDraw));
static lift_fn_register lift_reg_mesh_pre_batch_draw(0x7d64fcUL,
                                                     reinterpret_cast<void *>(&cocos2d_MeshCommand_preBatchDraw));
static lift_fn_register lift_reg_mesh_build_vao(0x7d65a0UL, reinterpret_cast<void *>(&cocos2d_MeshCommand_buildVAO));
static lift_fn_register lift_reg_primitive_execute(0x7d7144UL,
                                                   reinterpret_cast<void *>(&cocos2d_PrimitiveCommand_execute));
static lift_fn_register lift_reg_batch_execute(0x769fe4UL, reinterpret_cast<void *>(&cocos2d_BatchCommand_execute));
