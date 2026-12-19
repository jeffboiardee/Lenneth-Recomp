#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::GLProgram::bindPredefinedVertexAttribs (ELF 0x76b18c). The generated body calls
// glBindAttribLocation through a variadic prototype, so the binds never take effect and the linker assigns
// a_color/a_texCoord in the wrong order relative to the V3F_C4B_T2F vertex layout.
//
// This file deliberately avoids ghidra_shim.h, which declares glBindAttribLocation variadic. The names are the
// ATTRIBUTE_NAME_* globals: each GOT slot (raw vaddr below) points at a const char* variable, as in the generated body.

struct GLProgram;

extern "C" void glBindAttribLocation(unsigned int program, unsigned int index, const char *name);

namespace {

struct PredefinedAttribute {
    unsigned long got_slot;
    unsigned int index;
};

constexpr PredefinedAttribute kAttributes[] = {
    {0xac3398, 0},  // ATTRIBUTE_NAME_POSITION
    {0xac3520, 1},  // ATTRIBUTE_NAME_COLOR
    {0xac2b78, 2},  // ATTRIBUTE_NAME_TEX_COORD
    {0xac26b0, 3},  // ATTRIBUTE_NAME_TEX_COORD1
    {0xac2930, 4},  // ATTRIBUTE_NAME_TEX_COORD2
    {0xac3938, 5},  // ATTRIBUTE_NAME_TEX_COORD3
    {0xac27e0, 6},  // ATTRIBUTE_NAME_NORMAL
};

const char *attribute_name(unsigned long got_slot) {
    const char **variable;
    std::memcpy(&variable, &LIFT_DATA_AT(got_slot), sizeof variable);
    return *variable;
}

}  // namespace

void cocos2d_GLProgram_bindPredefinedVertexAttribs(GLProgram *self) {
    unsigned int program;
    std::memcpy(&program, reinterpret_cast<unsigned char *>(self) + 0xc, sizeof program);
    for (const PredefinedAttribute &attribute : kAttributes) {
        glBindAttribLocation(program, attribute.index, attribute_name(attribute.got_slot));
    }
}

static lift_fn_register lift_reg_gl_program_bind_predefined_vertex_attribs(
    0x76b18cUL, reinterpret_cast<void *>(&cocos2d_GLProgram_bindPredefinedVertexAttribs));
