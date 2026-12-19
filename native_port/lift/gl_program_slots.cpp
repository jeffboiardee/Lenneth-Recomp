#include <cstddef>
#include <cstring>
#include <string>
#include <vector>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/gl_program_state_tables.h"
#include "native_port/lift/ndk_umap.h"

// Hand ports of cocos2d::GLProgram::parseVertexAttribs and parseUniforms. The lifted bodies lost
// the GL call arguments, so both are rebuilt from the disassembly. GL is declared with real
// prototypes here: the variadic declarations used elsewhere pass arguments differently on arm64.

struct GLProgram;

extern "C" {
void glGetProgramiv(unsigned int program, unsigned int pname, int *params);
void glGetProgramInfoLog(unsigned int program, int bufSize, int *length, char *infoLog);
void glGetActiveAttrib(unsigned int program, unsigned int index, int bufSize, int *length, int *size,
                       unsigned int *type, char *name);
void glGetActiveUniform(unsigned int program, unsigned int index, int bufSize, int *length, int *size,
                        unsigned int *type, char *name);
int glGetAttribLocation(unsigned int program, const char *name);
int glGetUniformLocation(unsigned int program, const char *name);
unsigned int glGetError(void);
}

namespace {

constexpr unsigned int kGlActiveAttributes = 0x8b89;
constexpr unsigned int kGlActiveAttributeMaxLength = 0x8b8a;
constexpr unsigned int kGlActiveUniforms = 0x8b86;
constexpr unsigned int kGlActiveUniformMaxLength = 0x8b87;
constexpr int kInfoLogSize = 0x400;

using valk_gl::SlotValue;
using valk_gl::table_at;

unsigned int program_handle(GLProgram *self) {
    return *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(self) + 0xc);
}

void store_slot(ndk_umap::Table *table, const std::string &key, int location, int size, int type) {
    auto *entry = ndk_umap::emplace_unique(table, key, SlotValue{location, size, type, 0, key});
    entry->value.location = location;
    entry->value.size = size;
    entry->value.type = type;
    entry->value.name = key;
}

}  // namespace

void cocos2d_GLProgram_parseVertexAttribs(GLProgram *self) {
    const unsigned int prog = program_handle(self);
    ndk_umap::Table *table = &table_at(self, 0x78);
    int count = 0;
    glGetProgramiv(prog, kGlActiveAttributes, &count);
    if (count < 1) {
        char log[kInfoLogSize];
        glGetProgramInfoLog(prog, kInfoLogSize, nullptr, log);
        return;
    }
    int maxlen = 0;
    glGetProgramiv(prog, kGlActiveAttributeMaxLength, &maxlen);
    if (maxlen <= 0) {
        return;
    }
    std::vector<char> name(static_cast<std::size_t>(maxlen) + 1);
    for (int i = 0; i < count; ++i) {
        int size = 0;
        unsigned int type = 0;
        glGetActiveAttrib(prog, static_cast<unsigned int>(i), maxlen, nullptr, &size, &type, name.data());
        name[maxlen] = '\0';
        const int location = glGetAttribLocation(prog, name.data());
        store_slot(table, std::string(name.data()), location, size, static_cast<int>(type));
    }
}

void cocos2d_GLProgram_parseUniforms(GLProgram *self) {
    const unsigned int prog = program_handle(self);
    ndk_umap::Table *table = &table_at(self, 0x50);
    int count = 0;
    glGetProgramiv(prog, kGlActiveUniforms, &count);
    if (count < 1) {
        char log[kInfoLogSize];
        glGetProgramInfoLog(prog, kInfoLogSize, nullptr, log);
        return;
    }
    int maxlen = 0;
    glGetProgramiv(prog, kGlActiveUniformMaxLength, &maxlen);
    if (maxlen <= 0) {
        return;
    }
    std::vector<char> name(static_cast<std::size_t>(maxlen) + 1);
    for (int i = 0; i < count; ++i) {
        int size = 0;
        unsigned int type = 0;
        glGetActiveUniform(prog, static_cast<unsigned int>(i), maxlen, nullptr, &size, &type, name.data());
        name[maxlen] = '\0';
        // Engine-internal uniforms (CC_*) are not cached.
        if (std::strncmp(name.data(), "CC_", 3) == 0) {
            continue;
        }
        // Array uniforms are keyed by their base name. The check uses maxlen, as the binary does.
        if (maxlen > 3) {
            if (char *bracket = std::strrchr(name.data(), '[')) {
                *bracket = '\0';
            }
        }
        const int location = glGetUniformLocation(prog, name.data());
        glGetError();
        store_slot(table, std::string(name.data()), location, size, static_cast<int>(type));
    }
}

// GLProgram::getUniform and GLProgram::getVertexAttrib (ELF 0x76b7a4, 0x76b7c8). Both return the slot value or null.
static long valk_GLProgram_getUniform(GLProgram *self, void *name) {
    return reinterpret_cast<long>(valk_gl::program_slot(self, 0x50, valk_gl::lift_name(name)));
}

static long valk_GLProgram_getVertexAttrib(GLProgram *self, void *name) {
    return reinterpret_cast<long>(valk_gl::program_slot(self, 0x78, valk_gl::lift_name(name)));
}

static lift_fn_register lift_reg_gl_program_get_uniform(
    0x76b7a4UL, reinterpret_cast<void *>(&valk_GLProgram_getUniform));
static lift_fn_register lift_reg_gl_program_get_vertex_attrib(
    0x76b7c8UL, reinterpret_cast<void *>(&valk_GLProgram_getVertexAttrib));
