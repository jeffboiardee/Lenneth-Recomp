#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of the GLProgram::setUniformLocationWith* family (ELF 0x76b908..0x76c394). The generated bodies were
// skipped: they called an unresolved updateUniformLocation(...) and passed the float arguments to variadic glUniform
// shims in the wrong order. Each setter uploads only when cocos2d_GLProgram_updateUniformLocation reports a change.
extern "C" {
void glUniform1i(int location, int v0);
void glUniform1f(int location, float v0);
void glUniform2f(int location, float v0, float v1);
void glUniform3f(int location, float v0, float v1, float v2);
void glUniform4f(int location, float v0, float v1, float v2, float v3);
void glUniform1fv(int location, int count, const float *value);
void glUniform2fv(int location, int count, const float *value);
void glUniform3fv(int location, int count, const float *value);
void glUniform4fv(int location, int count, const float *value);
void glUniformMatrix4fv(int location, int count, unsigned char transpose, const float *value);
}

namespace {

bool changed(GLProgram *self, int location, const void *data, unsigned int bytes) {
    return cocos2d_GLProgram_updateUniformLocation(self, location, const_cast<void *>(data), bytes);
}

void set_with_1i(GLProgram *self, int location, int value) {
    if (changed(self, location, &value, sizeof value)) {
        glUniform1i(location, value);
    }
}

void set_with_1f(GLProgram *self, int location, float value) {
    if (changed(self, location, &value, sizeof value)) {
        glUniform1f(location, value);
    }
}

void set_with_2f(GLProgram *self, int location, float x, float y) {
    float value[2] = {x, y};
    if (changed(self, location, value, sizeof value)) {
        glUniform2f(location, x, y);
    }
}

void set_with_3f(GLProgram *self, int location, float x, float y, float z) {
    float value[3] = {x, y, z};
    if (changed(self, location, value, sizeof value)) {
        glUniform3f(location, x, y, z);
    }
}

void set_with_4f(GLProgram *self, int location, float x, float y, float z, float w) {
    float value[4] = {x, y, z, w};
    if (changed(self, location, value, sizeof value)) {
        glUniform4f(location, x, y, z, w);
    }
}

void set_with_fv(GLProgram *self, int location, float *values, unsigned int count, unsigned int components) {
    if (changed(self, location, values, count * components * sizeof(float))) {
        switch (components) {
        case 1:
            glUniform1fv(location, static_cast<int>(count), values);
            break;
        case 2:
            glUniform2fv(location, static_cast<int>(count), values);
            break;
        case 3:
            glUniform3fv(location, static_cast<int>(count), values);
            break;
        default:
            glUniform4fv(location, static_cast<int>(count), values);
            break;
        }
    }
}

}  // namespace

void cocos2d_GLProgram_setUniformLocationWith1i(GLProgram *self, int location, int value) {
    set_with_1i(self, location, value);
}

void cocos2d_GLProgram_setUniformLocationWith1f(GLProgram *self, int location, float value) {
    set_with_1f(self, location, value);
}

void cocos2d_GLProgram_setUniformLocationWith2f(GLProgram *self, int location, float x, float y) {
    set_with_2f(self, location, x, y);
}

void cocos2d_GLProgram_setUniformLocationWith3f(GLProgram *self, int location, float x, float y, float z) {
    set_with_3f(self, location, x, y, z);
}

void cocos2d_GLProgram_setUniformLocationWith4f(GLProgram *self, int location, float x, float y, float z, float w) {
    set_with_4f(self, location, x, y, z, w);
}

void cocos2d_GLProgram_setUniformLocationWith1fv(GLProgram *self, int location, float *values, unsigned int count) {
    set_with_fv(self, location, values, count, 1);
}

void cocos2d_GLProgram_setUniformLocationWith2fv(GLProgram *self, int location, float *values, unsigned int count) {
    set_with_fv(self, location, values, count, 2);
}

void cocos2d_GLProgram_setUniformLocationWith3fv(GLProgram *self, int location, float *values, unsigned int count) {
    set_with_fv(self, location, values, count, 3);
}

void cocos2d_GLProgram_setUniformLocationWith4fv(GLProgram *self, int location, float *values, unsigned int count) {
    set_with_fv(self, location, values, count, 4);
}

void cocos2d_GLProgram_setUniformLocationWithMatrix4fv(GLProgram *self, int location, float *values,
                                                       unsigned int count) {
    if (changed(self, location, values, count * 16 * sizeof(float))) {
        glUniformMatrix4fv(location, static_cast<int>(count), 0, values);
    }
}

static lift_fn_register lift_reg_set_with_1i(0x76b908UL, reinterpret_cast<void *>(&cocos2d_GLProgram_setUniformLocationWith1i));
static lift_fn_register lift_reg_set_with_1f(0x76bf90UL, reinterpret_cast<void *>(&cocos2d_GLProgram_setUniformLocationWith1f));
static lift_fn_register lift_reg_set_with_2f(0x76bff4UL, reinterpret_cast<void *>(&cocos2d_GLProgram_setUniformLocationWith2f));
static lift_fn_register lift_reg_set_with_3f(0x76c06cUL, reinterpret_cast<void *>(&cocos2d_GLProgram_setUniformLocationWith3f));
static lift_fn_register lift_reg_set_with_4f(0x76c0f8UL, reinterpret_cast<void *>(&cocos2d_GLProgram_setUniformLocationWith4f));
static lift_fn_register lift_reg_set_with_1fv(0x76c18cUL, reinterpret_cast<void *>(&cocos2d_GLProgram_setUniformLocationWith1fv));
static lift_fn_register lift_reg_set_with_2fv(0x76c1e0UL, reinterpret_cast<void *>(&cocos2d_GLProgram_setUniformLocationWith2fv));
static lift_fn_register lift_reg_set_with_3fv(0x76c234UL, reinterpret_cast<void *>(&cocos2d_GLProgram_setUniformLocationWith3fv));
static lift_fn_register lift_reg_set_with_4fv(0x76c28cUL, reinterpret_cast<void *>(&cocos2d_GLProgram_setUniformLocationWith4fv));
static lift_fn_register lift_reg_set_with_matrix4fv(
    0x76c394UL, reinterpret_cast<void *>(&cocos2d_GLProgram_setUniformLocationWithMatrix4fv));
