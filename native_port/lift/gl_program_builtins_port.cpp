#include <cmath>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::GLProgram::setUniformsForBuiltins (ELF 0x76c41c). The generated body was skipped, so this port
// reads the dirty flags at +0xd0 and uploads each builtin uniform whose location is set.
// Uniform locations: +0x1c MV, +0x20 P, +0x24 MVP, +0x28 normal 3x3, +0x2c/+0x30/+0x34 time vec4s, +0x38 random vec4.
extern "C" {
void glUniform4f(int location, float v0, float v1, float v2, float v3);
void glUniformMatrix3fv(int location, int count, unsigned char transpose, const float *value);
void glUniformMatrix4fv(int location, int count, unsigned char transpose, const float *value);
}

Mat4 *cocos2d_Director_getMatrixOf(struct Director *self, unsigned long type);

namespace {

template <typename T>
T &field(void *self, long offset) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(self) + offset);
}

void upload_vec4(GLProgram *self, int location, float a, float b, float c, float d) {
    float value[4] = {a, b, c, d};
    if (cocos2d_GLProgram_updateUniformLocation(self, location, value, 0x10)) {
        glUniform4f(location, a, b, c, d);
    }
}

}  // namespace

void cocos2d_GLProgram_setUniformsForBuiltinsBody(GLProgram *self, Mat4 *modelView) {
    unsigned char flags = field<unsigned char>(self, 0xd0);
    auto *director = field<void *>(self, 0xc8);
    if ((flags >> 4) & 1) {
        int location = field<int>(self, 0x1c);
        Mat4 *mv = cocos2d_Director_getMatrixOf(static_cast<struct Director *>(director), 1UL);
        if (cocos2d_GLProgram_updateUniformLocation(self, location, mv, 0x40)) {
            glUniformMatrix4fv(location, 1, 0, reinterpret_cast<const float *>(mv));
        }
    }

    if ((flags >> 3) & 1) {
        int location = field<int>(self, 0x20);
        if (cocos2d_GLProgram_updateUniformLocation(self, location, modelView, 0x40)) {
            glUniformMatrix4fv(location, 1, 0, reinterpret_cast<const float *>(modelView));
        }
    }

    if ((flags >> 2) & 1) {
        Mat4 mvp;
        Mat4 *mv = cocos2d_Director_getMatrixOf(static_cast<struct Director *>(director), 1UL);
        std::memcpy(&mvp, mv, sizeof(Mat4));
        cocos2d_Mat4_multiply(&mvp, modelView);
        int location = field<int>(self, 0x24);
        if (cocos2d_GLProgram_updateUniformLocation(self, location, &mvp, 0x40)) {
            glUniformMatrix4fv(location, 1, 0, reinterpret_cast<const float *>(&mvp));
        }
    }

    if ((flags >> 1) & 1) {
        Mat4 inv;
        std::memcpy(&inv, modelView, sizeof(Mat4));
        cocos2d_Mat4_inverse(&inv);
        cocos2d_Mat4_transpose(&inv);
        const float *m = reinterpret_cast<const float *>(&inv);
        // Top-left 3x3 of the column-major matrix: columns (m0,m1,m2), (m4,m5,m6), (m8,m9,m10).
        float normal[9] = {m[0], m[1], m[2], m[4], m[5], m[6], m[8], m[9], m[10]};
        int location = field<int>(self, 0x28);
        if (cocos2d_GLProgram_updateUniformLocation(self, location, normal, 0x24)) {
            glUniformMatrix3fv(location, 1, 0, normal);
        }
    }

    if (flags & 1) {
        float time = field<float>(director, 0x100) * static_cast<float>(static_cast<unsigned int>(field<int>(director, 0x134)));
        upload_vec4(self, field<int>(self, 0x2c), time / 10.0f, time, time + time, time * 4.0f);

        float a = time * 0.125f;
        float b = time * 0.25f;
        float c = time * 0.5f;
        upload_vec4(self, field<int>(self, 0x30), a, b, c, std::sin(time));
        upload_vec4(self, field<int>(self, 0x34), a, b, c, std::cos(time));
    }

    if ((flags >> 5) & 1) {
        int r0 = std::rand();
        int r1 = std::rand();
        int r2 = std::rand();
        int r3 = std::rand();
        const double scale = 4.656613e-10;
        upload_vec4(self, field<int>(self, 0x38), static_cast<float>(r0 * scale), static_cast<float>(r1 * scale),
                    static_cast<float>(r2 * scale), static_cast<float>(r3 * scale));
    }
}

static lift_fn_register lift_reg_gl_program_set_uniforms_for_builtins(
    0x76c41cUL, reinterpret_cast<void *>(&cocos2d_GLProgram_setUniformsForBuiltinsBody));
