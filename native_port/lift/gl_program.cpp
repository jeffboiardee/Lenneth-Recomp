#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <utility>

#include "native_port/lift/data_image.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/ndk_umap.h"

// Hand port of cocos2d::GLProgram reset, link, and updateUniforms. Field access uses the
// byte offsets from the disassembly because the lifted bodies mistype GLProgram and drop
// call arguments.

// PTR slots for uniform name strings, mapped into the data image (Ghidra address minus 0x100000).
#define PTR_UNIFORM_NAME_AMBIENT_COLOR_00bc3030 LIFT_DATA_AT(0xac3030)
#define PTR_UNIFORM_NAME_P_MATRIX_00bc2338 LIFT_DATA_AT(0xac2338)
#define PTR_UNIFORM_NAME_MV_MATRIX_00bc24c0 LIFT_DATA_AT(0xac24c0)
#define PTR_UNIFORM_NAME_MVP_MATRIX_00bc3568 LIFT_DATA_AT(0xac3568)
#define PTR_UNIFORM_NAME_NORMAL_MATRIX_00bc2fc0 LIFT_DATA_AT(0xac2fc0)
#define PTR_UNIFORM_NAME_TIME_00bc4f18 LIFT_DATA_AT(0xac4f18)
#define PTR_UNIFORM_NAME_SIN_TIME_00bc56e0 LIFT_DATA_AT(0xac56e0)
#define PTR_UNIFORM_NAME_COS_TIME_00bc4888 LIFT_DATA_AT(0xac4888)
#define PTR_UNIFORM_NAME_RANDOM01_00bc5aa0 LIFT_DATA_AT(0xac5aa0)
#define PTR_UNIFORM_NAME_SAMPLER0_00bc0a58 LIFT_DATA_AT(0xac0a58)
#define PTR_UNIFORM_NAME_SAMPLER1_00bc4478 LIFT_DATA_AT(0xac4478)
#define PTR_UNIFORM_NAME_SAMPLER2_00bc4d80 LIFT_DATA_AT(0xac4d80)
#define PTR_UNIFORM_NAME_SAMPLER3_00bc1910 LIFT_DATA_AT(0xac1910)

extern "C" {
void glDeleteShader(unsigned int shader);
void glGetProgramiv(unsigned int program, unsigned int pname, int *params);
void glLinkProgram(unsigned int program);
void glUniform1i(int location, int v0);
}

void cocos2d_GLProgram_bindPredefinedVertexAttribs(GLProgram *self);
void cocos2d_GLProgram_parseVertexAttribs(GLProgram *self);
void cocos2d_GLProgram_parseUniforms(GLProgram *self);
void cocos2d_GL_useProgram(unsigned int program);
void cocos2d_GL_deleteProgram(unsigned int program);

namespace {

template <typename T>
T &field(GLProgram *self, long offset) {
    return *reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(self) + offset);
}

// The slot holds a host pointer to a char * table entry, and that entry holds a host pointer to the name.
const char *uniform_name(void *slot) {
    void *entry = *static_cast<void **>(slot);
    return *static_cast<const char **>(entry);
}

constexpr int kGlLinkStatus = 0x8b82;

}  // namespace

void cocos2d_GLProgram_reset(GLProgram *self) {
    for (void *node = field<void *>(self, 0xb0); node; node = *static_cast<void **>(node)) {
        free(*reinterpret_cast<void **>(static_cast<unsigned char *>(node) + 0x18));
    }
    field<int>(self, 0xc) = 0;
    field<void *>(self, 0x10) = nullptr;
    std::memset(reinterpret_cast<unsigned char *>(self) + 0x18, 0, 0x34);
    if (field<void *>(self, 0xb8)) {
        void *node = field<void *>(self, 0xb0);
        while (node) {
            void *next = *static_cast<void **>(node);
            lift_delete(node);
            node = next;
        }
        field<void *>(self, 0xb0) = nullptr;
        size_t buckets = field<size_t>(self, 0xa8);
        void **table = field<void **>(self, 0xa0);
        for (size_t i = 0; i < buckets; ++i) {
            table[i] = nullptr;
        }
        field<void *>(self, 0xb8) = nullptr;
    }
}

bool cocos2d_GLProgram_link(GLProgram *self) {
    cocos2d_GLProgram_bindPredefinedVertexAttribs(self);
    int program = field<int>(self, 0xc);
    glLinkProgram(program);
    int status = 1;
    glGetProgramiv(program, kGlLinkStatus, &status);
    if (status != 0) {
        cocos2d_GLProgram_parseVertexAttribs(self);
        cocos2d_GLProgram_parseUniforms(self);
        if (int vertexShader = field<int>(self, 0x10)) {
            glDeleteShader(vertexShader);
        }
        if (int fragmentShader = field<int>(self, 0x14)) {
            glDeleteShader(fragmentShader);
        }
        field<void *>(self, 0x10) = nullptr;
    } else {
        cocos2d_GL_deleteProgram(static_cast<unsigned int>(field<int>(self, 0xc)));
        field<int>(self, 0xc) = 0;
    }
    return status == 1;
}

bool cocos2d_GLProgram_updateUniformLocation(GLProgram *self, int location, void *data, unsigned int bytes) {
    if (location < 0) {
        return false;
    }
    // The cache at +0xa0 is a libc++ unordered_map (ndk_umap layout). Zeroed storage has max_load_factor 0, so it is
    // set to the libc++ default of 1.0 before the first insert.
    auto *table = reinterpret_cast<ndk_umap::Table *>(reinterpret_cast<unsigned char *>(self) + 0xa0);
    if (table->max_load_factor == 0) {
        table->max_load_factor = 1.0f;
    }
    using Value = std::pair<void *, unsigned int>;
    auto *entry = ndk_umap::find<int, Value>(table, location, ndk_umap::hash_of(location));
    if (entry == nullptr) {
        void *copy = malloc(bytes);
        memcpy(copy, data, bytes);
        ndk_umap::emplace_unique(table, location, Value{copy, bytes});
        return true;
    }
    void *&stored = entry->value.first;
    unsigned int &capacity = entry->value.second;
    if (capacity < bytes) {
        stored = realloc(stored, bytes);
        memcpy(stored, data, bytes);
        capacity = bytes;
        return true;
    }
    if (memcmp(stored, data, bytes) == 0) {
        return false;
    }
    memcpy(stored, data, bytes);
    return true;
}

// The generated body discarded glGetUniformLocation's result, so this port returns it.
long cocos2d_GLProgram_getUniformLocation(GLProgram *self, void *name) {
    auto *bytes = static_cast<unsigned char *>(name);
    const char *text = (bytes[0] & 1) ? *reinterpret_cast<const char **>(bytes + 0x10) : reinterpret_cast<const char *>(bytes + 1);
    return lift_host_glGetUniformLocation(static_cast<unsigned int>(field<int>(self, 0xc)), text);
}

void cocos2d_GLProgram_updateUniforms(GLProgram *self) {
    void *const names[13] = {
        &PTR_UNIFORM_NAME_AMBIENT_COLOR_00bc3030,
        &PTR_UNIFORM_NAME_P_MATRIX_00bc2338,
        &PTR_UNIFORM_NAME_MV_MATRIX_00bc24c0,
        &PTR_UNIFORM_NAME_MVP_MATRIX_00bc3568,
        &PTR_UNIFORM_NAME_NORMAL_MATRIX_00bc2fc0,
        &PTR_UNIFORM_NAME_TIME_00bc4f18,
        &PTR_UNIFORM_NAME_SIN_TIME_00bc56e0,
        &PTR_UNIFORM_NAME_COS_TIME_00bc4888,
        &PTR_UNIFORM_NAME_RANDOM01_00bc5aa0,
        &PTR_UNIFORM_NAME_SAMPLER0_00bc0a58,
        &PTR_UNIFORM_NAME_SAMPLER1_00bc4478,
        &PTR_UNIFORM_NAME_SAMPLER2_00bc4d80,
        &PTR_UNIFORM_NAME_SAMPLER3_00bc1910,
    };

    int program = field<int>(self, 0xc);
    for (int i = 0; i < 13; ++i) {
        field<int>(self, 0x18 + 4 * i) = lift_host_glGetUniformLocation(program, uniform_name(names[i]));
    }

    auto has = [&](long offset) { return field<int>(self, offset) != -1; };

    unsigned char old = field<unsigned char>(self, 0xd0);
    unsigned char flags = static_cast<unsigned char>((old & 0xe1) | (has(0x1c) << 4) | (has(0x20) << 3) |
                                                     (has(0x24) << 2) | (has(0x28) << 1));
    field<unsigned char>(self, 0xd0) = flags;

    unsigned char bit0 = (!has(0x2c) && !has(0x30)) ? static_cast<unsigned char>(has(0x34)) : 1;
    field<unsigned char>(self, 0xd0) =
        static_cast<unsigned char>((flags & 0xde) | bit0 | (has(0x38) << 5));

    cocos2d_GL_useProgram(static_cast<unsigned int>(program));

    for (int unit = 0; unit < 4; ++unit) {
        int location = field<int>(self, 0x3c + 4 * unit);
        if (location == -1) {
            continue;
        }
        int value = unit;
        if (cocos2d_GLProgram_updateUniformLocation(self, location, &value, 4)) {
            glUniform1i(location, value);
        }
    }
}
