#include <cstdint>
#include <cstdlib>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

extern "C" {
void glVertexAttribPointer(unsigned int index, int size, unsigned int type, unsigned char normalized, int stride,
                           const void *pointer);
}

// Hand port of cocos2d::GLProgramState::applyAttributes(bool) (ELF 0x773adc). The generated body is not registered,
// and the apply port calls this address directly. Attribute nodes are a list at +0x70 with the value inline at
// node+0x28: slot pointer +0x28, flags byte +0x30, enabled byte +0x31, then the GL arguments.
namespace {

unsigned char *next_node(const unsigned char *node) {
    return *reinterpret_cast<unsigned char *const *>(node);
}

void gl_program_state_apply_attributes(GLProgramState *self, bool enable) {
    auto *base = reinterpret_cast<unsigned char *>(self);
    lift_fcall(0x773bf4UL, self);

    std::uint32_t mask = *reinterpret_cast<std::uint32_t *>(base + 0xb4);
    if (mask == 0) {
        return;
    }
    if (enable) {
        cocos2d_GL_enableVertexAttribs(mask);
    }

    for (unsigned char *node = *reinterpret_cast<unsigned char **>(base + 0x70); node != nullptr;
         node = next_node(node)) {
        while (node[0x31] != 0) {
            if (node[0x30] == 0) {
                auto index = *reinterpret_cast<std::uint32_t *>(*reinterpret_cast<unsigned char **>(node + 0x28));
                glVertexAttribPointer(index, *reinterpret_cast<int *>(node + 0x38),
                                      *reinterpret_cast<std::uint32_t *>(node + 0x3c), node[0x40],
                                      *reinterpret_cast<int *>(node + 0x44), *reinterpret_cast<void **>(node + 0x48));
                break;
            }

            std::uint64_t index_value = *reinterpret_cast<std::uint64_t *>(node + 0x28);
            auto *binding = *reinterpret_cast<unsigned char **>(node + 0x38);
            auto *object = *reinterpret_cast<unsigned char **>(binding + 0x20);
            if (object == nullptr) {
                std::abort();
            }
            auto vtable = reinterpret_cast<std::uintptr_t>(*reinterpret_cast<void **>(object));
            lift_icall(reinterpret_cast<void *>(vtable + 0x30), object, &index_value);

            node = next_node(node);
            if (node == nullptr) {
                return;
            }
        }
    }
}

}  // namespace

static lift_fn_register lift_reg_gl_program_state_apply_attributes(
    0x773adcUL, reinterpret_cast<void *>(&gl_program_state_apply_attributes));
