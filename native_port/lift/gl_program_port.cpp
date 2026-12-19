#include <cstddef>
#include <cstdint>
#include <string>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::GLProgram::initWithByteArrays (Ghidra 0x86a208 4-arg body, reached through the 2-arg
// entry 0x86b05c) and compileShader (0x86b068). The generated 2-arg body calls the excluded 4-arg body through a
// trap, so both are ported here. Divergences from the decompile:
//  - Shader compile failures do not fetch the info log (the decompile discards it).
//  - The 2-arg entry passes an empty defines string, matching the decompiled default argument. The defines
//    argument is inserted verbatim into the shader source; the 4-arg tokenizer from the decompile is not ported
//    because no caller reaches it.

namespace {

constexpr std::size_t kProgramIdOff = 0xc;
constexpr std::size_t kVertexShaderOff = 0x10;
constexpr std::size_t kFragmentShaderOff = 0x14;
constexpr std::size_t kUniformBucketsOff = 0xa0;
constexpr std::size_t kUniformBucketCountOff = 0xa8;
constexpr std::size_t kUniformFirstNodeOff = 0xb0;
constexpr std::size_t kUniformSizeOff = 0xb8;

constexpr unsigned int kGlVertexShader = 0x8b31;
constexpr unsigned int kGlFragmentShader = 0x8b30;
constexpr unsigned int kGlCompileStatus = 0x8b81;

extern "C" unsigned int glCreateProgram(void);
extern "C" void glAttachShader(unsigned int program, unsigned int shader);
extern "C" unsigned int glCreateShader(unsigned int type);
extern "C" void glShaderSource(unsigned int shader, int count, const char *const *string, const int *length);
extern "C" void glCompileShader(unsigned int shader);
extern "C" void glGetShaderiv(unsigned int shader, unsigned int pname, int *params);

template <typename T>
T &field(unsigned char *base, std::size_t off) {
    return *reinterpret_cast<T *>(base + off);
}

bool compile_shader(unsigned int *shader_slot, unsigned int type, const char *source, const std::string &defines) {
    if (source == nullptr) {
        return false;
    }
    const char *precision = type == kGlVertexShader ? "precision highp float;\n precision highp int;\n"
                                                    : "precision mediump float;\n precision mediump int;\n";
    const char *includes =
        "uniform mat4 CC_PMatrix;\nuniform mat4 CC_MVMatrix;\nuniform mat4 CC_MVPMatrix;\nuniform mat3 CC_NormalMatrix;\n"
        "uniform vec4 CC_Time;\nuniform vec4 CC_SinTime;\nuniform vec4 CC_CosTime;\nuniform vec4 CC_Random01;\n"
        "uniform sampler2D CC_Texture0;\nuniform sampler2D CC_Texture1;\nuniform sampler2D CC_Texture2;\n"
        "uniform sampler2D CC_Texture3;\n//CC INCLUDES END\n\n";

    unsigned int id = glCreateShader(type);
    *shader_slot = id;
    const char *sources[4] = {precision, includes, defines.c_str(), source};
    glShaderSource(id, 4, sources, nullptr);
    glCompileShader(id);
    int status = 0;
    glGetShaderiv(id, kGlCompileStatus, &status);
    return status == 1;
}

// Replaces the program's uniform hash table contents. Only runs when the table already holds entries (relink).
void clear_uniform_table(unsigned char *self) {
    if (field<std::uint64_t>(self, kUniformSizeOff) == 0) {
        return;
    }
    void *node = field<void *>(self, kUniformFirstNodeOff);
    while (node != nullptr) {
        void *next = *static_cast<void **>(node);
        lift_delete(node);
        node = next;
    }
    field<void *>(self, kUniformFirstNodeOff) = nullptr;
    void **buckets = field<void **>(self, kUniformBucketsOff);
    std::uint64_t count = field<std::uint64_t>(self, kUniformBucketCountOff);
    for (std::uint64_t i = 0; i < count; ++i) {
        buckets[i] = nullptr;
    }
    field<std::uint64_t>(self, kUniformSizeOff) = 0;
}

bool init_with_byte_arrays(unsigned char *self, const char *vert, const char *frag, const std::string &defines) {
    field<unsigned int>(self, kProgramIdOff) = glCreateProgram();
    field<unsigned int>(self, kFragmentShaderOff) = 0;
    field<unsigned int>(self, kVertexShaderOff) = 0;

    bool compiled = (vert == nullptr ||
                     compile_shader(&field<unsigned int>(self, kVertexShaderOff), kGlVertexShader, vert, defines)) &&
                    (frag == nullptr ||
                     compile_shader(&field<unsigned int>(self, kFragmentShaderOff), kGlFragmentShader, frag, defines));
    if (!compiled) {
        return false;
    }

    unsigned int program = field<unsigned int>(self, kProgramIdOff);
    if (field<unsigned int>(self, kVertexShaderOff) != 0) {
        glAttachShader(program, field<unsigned int>(self, kVertexShaderOff));
    }
    if (field<unsigned int>(self, kFragmentShaderOff) != 0) {
        glAttachShader(program, field<unsigned int>(self, kFragmentShaderOff));
    }
    clear_uniform_table(self);
    return true;
}

}  // namespace

void cocos2d_GLProgram_initWithByteArrays(GLProgram *self, char *vert, char *frag) {
    init_with_byte_arrays(reinterpret_cast<unsigned char *>(self), vert, frag, std::string());
}

static lift_fn_register lift_reg_GLProgram_initWithByteArrays(
    0x76b05cUL,
    reinterpret_cast<void *>(static_cast<void (*)(GLProgram *, char *, char *)>(&cocos2d_GLProgram_initWithByteArrays)));

// The generated bindAttribLocation body (generated/0x86b8e0.c) is not registered by the generator, so vtable
// dispatch from GLProgramCache's "aVertex" path cannot resolve it.
static lift_fn_register lift_reg_GLProgram_bindAttribLocation(
    0x76b8e0UL,
    reinterpret_cast<void *>(static_cast<void (*)(GLProgram *, void *, unsigned int)>(&cocos2d_GLProgram_bindAttribLocation)));
