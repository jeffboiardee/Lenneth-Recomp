#include <cstdint>
#include <cstdio>
#include <cstdlib>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of the GL draw helpers used by the mesh and visit paths: Pass::unbind (ELF 0x7d6e90), StateBlock::bind
// (0x77ba18), VertexAttribBinding::bind (0x7d8590), Primitive::draw (0x7ee410), TextureAtlas::drawQuads (0x7877a0),
// and GLProgramState::applyAttributes / applyUniforms (0x773adc, 0x773bbc). Their generated bodies are excluded in
// CMakeLists.txt. Callees whose bodies are also excluded and unported are called by vaddr through lift_fcall, so an
// unported callee aborts with "no host function registered" instead of linking to a stub.

extern "C" {
void glBindBuffer(unsigned int target, unsigned int buffer);
void glDrawArrays(unsigned int mode, int first, int count);
void glDrawElements(unsigned int mode, int count, unsigned int type, const void *indices);
void glVertexAttribPointer(unsigned int index, int size, unsigned int type, unsigned char normalized, int stride,
                           const void *pointer);
}

namespace {

constexpr unsigned int kGlArrayBuffer = 0x8892;
constexpr unsigned int kGlElementArrayBuffer = 0x8893;
constexpr unsigned int kGlUnsignedShort = 0x1403;
constexpr unsigned int kGlUnsignedInt = 0x1405;

template <typename T>
T &at(void *base, unsigned long off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

}  // namespace

void cocos2d_RenderState_StateBlock_bind(StateBlock *self) {
    lift_fcall(0x77b2f8UL, at<long>(self, 0x48));
    lift_fcall(0x77b4f8UL, self);
}

void cocos2d_Pass_unbind(Pass *self) {
    lift_fcall(0x77b2f8UL, 0L);
    lift_fcall(0x7d8614UL, at<void *>(self, 0x50));
}

void cocos2d_VertexAttribBinding_bind(VertexAttribBinding *self) {
    unsigned int vao = at<unsigned int>(self, 0xc);
    if (vao != 0) {
        lift_fcall(0x78c740UL, vao);
        return;
    }
    void *data = at<void *>(self, 0x10);
    void *vertex_buffer = at<void *>(at<void *>(data, 0x18), 0x18);
    glBindBuffer(kGlArrayBuffer, static_cast<unsigned int>(lift_fcall(0x7d8be0UL, vertex_buffer)));
    glBindBuffer(kGlElementArrayBuffer, static_cast<unsigned int>(lift_fcall(0x7d912cUL, at<void *>(data, 0x10))));
    lift_fcall(0x78c798UL, at<unsigned int>(self, 0x48));
    for (void *node = at<void *>(self, 0x30); node != nullptr; node = *reinterpret_cast<void **>(node)) {
        lift_fcall(0x77261cUL, static_cast<char *>(node) + 0x28);
    }
}

void cocos2d_Primitive_draw(Primitive *self) {
    void *vertex_data = at<void *>(self, 0x10);
    if (vertex_data == nullptr) {
        return;
    }
    lift_fcall(0x7ee9fcUL, vertex_data);

    void *index_buffer = at<void *>(self, 0x18);
    if (index_buffer == nullptr) {
        glDrawArrays(at<unsigned int>(self, 0x28), at<int>(self, 0x20), at<int>(self, 0x24));
    } else {
        bool wide_indices = static_cast<int>(lift_fcall(0x7d902cUL, index_buffer)) != 0;
        unsigned int type = wide_indices ? kGlUnsignedInt : kGlUnsignedShort;
        glBindBuffer(kGlElementArrayBuffer, static_cast<unsigned int>(lift_fcall(0x7d912cUL, index_buffer)));
        int first_index = at<int>(self, 0x20);
        long size_per_index = static_cast<int>(lift_fcall(0x7d9034UL, index_buffer));
        glDrawElements(at<unsigned int>(self, 0x28), at<int>(self, 0x24), type,
                       reinterpret_cast<const void *>(size_per_index * static_cast<long>(first_index)));
    }
    glBindBuffer(kGlElementArrayBuffer, 0);
    glBindBuffer(kGlArrayBuffer, 0);
}

void cocos2d_TextureAtlas_drawQuads(TextureAtlas *self) {
    lift_fcall(0x7877acUL, self, at<long>(self, 0x28), 0L);
}

void cocos2d_GLProgramState_applyAttributes(GLProgramState *self, bool bind_attributes) {
    lift_fcall(0x773bf4UL, self);
    unsigned int attribs = at<unsigned int>(self, 0xb4);
    if (attribs == 0) {
        return;
    }
    if (bind_attributes) {
        lift_fcall(0x78c798UL, attribs);
    }
    void *node = at<void *>(self, 0x70);
    while (node != nullptr) {
        while (at<unsigned char>(node, 0x31) != 0) {
            if (at<unsigned char>(node, 0x30) == 0) {
                glVertexAttribPointer(at<unsigned int>(at<void *>(node, 0x28), 0),
                                      static_cast<int>(reinterpret_cast<intptr_t>(at<void *>(node, 0x38))),
                                      at<unsigned int>(node, 0x3c), at<unsigned char>(node, 0x40),
                                      at<int>(node, 0x44), at<void *>(node, 0x48));
                break;
            }
            long index_address = reinterpret_cast<long>(at<void *>(node, 0x28));
            void *owner = at<void *>(at<void *>(node, 0x38), 0x20);
            if (owner == nullptr) {
                std::fprintf(stderr, "lift: applyAttributes reached a null attribute owner (FUN_0040ea94 unported)\n");
                std::abort();
            }
            lift_icall(reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(owner) + 0x30), owner,
                       &index_address);
            node = *reinterpret_cast<void **>(node);
            if (node == nullptr) {
                return;
            }
        }
        node = *reinterpret_cast<void **>(node);
    }
}

void cocos2d_GLProgramState_applyUniforms(GLProgramState *self) {
    lift_fcall(0x773bf4UL, self);
    for (void *node = at<void *>(self, 0x48); node != nullptr; node = *reinterpret_cast<void **>(node)) {
        lift_fcall(0x772168UL, static_cast<char *>(node) + 0x18);
    }
}

static lift_fn_register lift_reg_cocos2d_RenderState_StateBlock_bind(0x77ba18UL,
                                                                    reinterpret_cast<void *>(&cocos2d_RenderState_StateBlock_bind));
static lift_fn_register lift_reg_cocos2d_Pass_unbind(0x7d6e90UL, reinterpret_cast<void *>(&cocos2d_Pass_unbind));
static lift_fn_register lift_reg_cocos2d_VertexAttribBinding_bind(0x7d8590UL,
                                                                 reinterpret_cast<void *>(&cocos2d_VertexAttribBinding_bind));
static lift_fn_register lift_reg_cocos2d_Primitive_draw(0x7ee410UL, reinterpret_cast<void *>(&cocos2d_Primitive_draw));
static lift_fn_register lift_reg_cocos2d_TextureAtlas_drawQuads(0x7877a0UL,
                                                               reinterpret_cast<void *>(&cocos2d_TextureAtlas_drawQuads));
// GLProgramState::applyAttributes (0x773adc) is registered by gl_program_state_apply_attributes_port.cpp.
static lift_fn_register lift_reg_cocos2d_GLProgramState_applyUniforms(0x773bbcUL,
                                                                     reinterpret_cast<void *>(&cocos2d_GLProgramState_applyUniforms));
