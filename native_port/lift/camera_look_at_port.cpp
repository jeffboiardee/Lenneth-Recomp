#include <cmath>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of the cocos2d math behind Camera::lookAt. The generator skips members whose signatures name
// cocos2d:: types. Mat4 is 16 column-major floats; Quaternion is {x, y, z, w}; Vec3 is 3 floats.
namespace {

// Ghidra 0x833150. Returns 0 only for a degenerate matrix with a rotation output requested.
unsigned long cocos2d_Mat4_decompose(const void *self, void *scale, void *rotation, void *translation) {
    const float *m = static_cast<const float *>(self);
    float *s = static_cast<float *>(scale);
    float *q = static_cast<float *>(rotation);
    float *t = static_cast<float *>(translation);
    if (t) {
        t[0] = m[12];
        t[1] = m[13];
        t[2] = m[14];
    }
    if (!s && !q) {
        return 1;
    }

    const float lenA = std::sqrt(m[0] * m[0] + m[1] * m[1] + m[2] * m[2]);
    const float lenB = std::sqrt(m[4] * m[4] + m[5] * m[5] + m[6] * m[6]);
    const float lenC = std::sqrt(m[8] * m[8] + m[9] * m[9] + m[10] * m[10]);
    float signedC = -lenC;
    const float det = (m[2] * m[7] - m[6] * m[3]) * (m[8] * m[13] - m[9] * m[12]) +
                      ((m[1] * m[6] - m[5] * m[2]) * (m[8] * m[15] - m[12] * m[11]) +
                       (m[0] * m[7] - m[4] * m[3]) * (m[9] * m[14] - m[13] * m[10]) +
                       ((m[0] * m[5] - m[1] * m[4]) * (m[10] * m[15] - m[14] * m[11]) -
                        (m[0] * m[6] - m[4] * m[2]) * (m[9] * m[15] - m[13] * m[11])) -
                       (m[1] * m[7] - m[5] * m[3]) * (m[8] * m[14] - m[12] * m[10]));
    if (0.0f <= det) {
        signedC = lenC;
    }
    if (s) {
        s[0] = lenA;
        s[1] = lenB;
        s[2] = signedC;
    }
    if (!q) {
        return 1;
    }
    if (!(2e-37f <= lenA && 2e-37f <= lenB && 2e-37f <= std::fabs(signedC))) {
        return 0;
    }

    const float invS = 1.0f / signedC;
    const float invA = 1.0f / lenA;
    const float invB = 1.0f / lenB;
    const float g = m[8] * invS;
    const float h = m[9] * invS;
    const float i = m[10] * invS;
    const float a = m[0] * invA;
    const float b = m[1] * invA;
    const float c = m[2] * invA;
    const float e = m[5] * invB;
    const float d = m[4] * invB;
    const float f = m[6] * invB;

    const float trace = i + a + e + 1.0f;
    if (1e-6f < trace) {
        const float k = 0.5f / std::sqrt(trace);
        q[2] = (b - d) * k;
        q[3] = 0.25f / k;
        q[0] = (f - h) * k;
        q[1] = (g - c) * k;
    } else if (a <= i || a <= e) {
        if (e <= i) {
            const float k = 0.5f / std::sqrt(((i + 1.0f) - a) - e);
            q[2] = 0.25f / k;
            q[3] = (b - d) * k;
            q[0] = (g + c) * k;
            q[1] = (h + f) * k;
        } else {
            const float k = 0.5f / std::sqrt(((e + 1.0f) - a) - i);
            q[0] = (b + d) * k;
            q[1] = 0.25f / k;
            q[2] = (h + f) * k;
            q[3] = (g - c) * k;
        }
    } else {
        const float k = 0.5f / std::sqrt(((a + 1.0f) - e) - i);
        q[0] = 0.25f / k;
        q[1] = (b + d) * k;
        q[2] = (g + c) * k;
        q[3] = (f - h) * k;
    }
    return 1;
}

// Ghidra 0x833684.
unsigned long cocos2d_Mat4_getRotation(const void *self, void *rotation) {
    return cocos2d_Mat4_decompose(self, nullptr, rotation, nullptr);
}

// Ghidra 0x834b08.
void cocos2d_Quaternion_createFromRotationMatrix(const void *matrix, void *rotation) {
    cocos2d_Mat4_getRotation(matrix, rotation);
}

// Ghidra 0x834e44.
void cocos2d_Quaternion_normalize(float *q) {
    const float len2 = q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3];
    if (len2 == 1.0f) {
        return;
    }
    const float len = std::sqrt(len2);
    if (len < 1e-6f) {
        return;
    }
    const float inv = 1.0f / len;
    for (int k = 0; k < 4; ++k) {
        q[k] *= inv;
    }
}

// Ghidra 0x8bd63c. Virtual slot +0xf0 returns the camera position, and slot +0x190 sets the rotation.
void cocos2d_Camera_lookAt(void *self, void *target, void *up) {
    float upN[3];
    std::memcpy(upN, up, sizeof(upN));
    cocos2d_Vec3_normalize(reinterpret_cast<Vec3 *>(upN));

    float pos[3] = {0.0f, 0.0f, 0.0f};
    lift_icall(reinterpret_cast<void *>(*static_cast<unsigned long *>(self) + 0xf0), pos, self);

    float zAxis[3] = {0.0f, 0.0f, 0.0f};
    cocos2d_Vec3_subtract(reinterpret_cast<Vec3 *>(pos), reinterpret_cast<Vec3 *>(target), reinterpret_cast<Vec3 *>(zAxis));
    cocos2d_Vec3_normalize(reinterpret_cast<Vec3 *>(zAxis));

    float xAxis[3] = {0.0f, 0.0f, 0.0f};
    cocos2d_Vec3_cross(reinterpret_cast<Vec3 *>(upN), reinterpret_cast<Vec3 *>(zAxis), reinterpret_cast<Vec3 *>(xAxis));
    cocos2d_Vec3_normalize(reinterpret_cast<Vec3 *>(xAxis));

    float yAxis[3] = {0.0f, 0.0f, 0.0f};
    cocos2d_Vec3_cross(reinterpret_cast<Vec3 *>(zAxis), reinterpret_cast<Vec3 *>(xAxis), reinterpret_cast<Vec3 *>(yAxis));
    cocos2d_Vec3_normalize(reinterpret_cast<Vec3 *>(yAxis));

    Mat4 basis;
    cocos2d_Mat4_Mat4(&basis);
    float *mf = reinterpret_cast<float *>(&basis);
    std::memcpy(mf + 0, xAxis, sizeof(xAxis));
    mf[3] = 0.0f;
    std::memcpy(mf + 4, yAxis, sizeof(yAxis));
    mf[7] = 0.0f;
    std::memcpy(mf + 8, zAxis, sizeof(zAxis));
    mf[11] = 0.0f;

    float rotation[4];
    cocos2d_Quaternion_Quaternion(reinterpret_cast<Quaternion *>(rotation));
    cocos2d_Quaternion_createFromRotationMatrix(&basis, rotation);
    cocos2d_Quaternion_normalize(rotation);
    lift_icall(reinterpret_cast<void *>(*static_cast<unsigned long *>(self) + 0x190), self, rotation);
}

// Static Vec3::subtract(a, b, out) and Vec3::cross(a, b, out). Generated wrappers reach these through GOT
// slots (0xababf8, 0xab94d8) that point at 0x7365b8 and 0x73645c, which have no generated body.
void cocos2d_Vec3_subtract_static(const Vec3 *a, const Vec3 *b, Vec3 *out) {
    const float *fa = reinterpret_cast<const float *>(a);
    const float *fb = reinterpret_cast<const float *>(b);
    float *fo = reinterpret_cast<float *>(out);
    for (int k = 0; k < 3; ++k) {
        fo[k] = fa[k] - fb[k];
    }
}

void cocos2d_Vec3_cross_static(const Vec3 *a, const Vec3 *b, Vec3 *out) {
    const float *fa = reinterpret_cast<const float *>(a);
    const float *fb = reinterpret_cast<const float *>(b);
    float *fo = reinterpret_cast<float *>(out);
    const float x = fa[1] * fb[2] - fa[2] * fb[1];
    const float y = fa[2] * fb[0] - fa[0] * fb[2];
    const float z = fa[0] * fb[1] - fa[1] * fb[0];
    fo[0] = x;
    fo[1] = y;
    fo[2] = z;
}

static lift_fn_register lift_reg_vec3_subtract_static(0x7365b8UL, reinterpret_cast<void *>(&cocos2d_Vec3_subtract_static));
static lift_fn_register lift_reg_vec3_cross_static(0x73645cUL, reinterpret_cast<void *>(&cocos2d_Vec3_cross_static));

static lift_fn_register lift_reg_mat4_decompose(0x733150UL, reinterpret_cast<void *>(&cocos2d_Mat4_decompose));
static lift_fn_register lift_reg_mat4_get_rotation(0x733684UL, reinterpret_cast<void *>(&cocos2d_Mat4_getRotation));
static lift_fn_register lift_reg_quaternion_create_from_rotation_matrix(0x734b08UL,
                                                                        reinterpret_cast<void *>(&cocos2d_Quaternion_createFromRotationMatrix));
static lift_fn_register lift_reg_quaternion_normalize(0x734e44UL, reinterpret_cast<void *>(&cocos2d_Quaternion_normalize));
static lift_fn_register lift_reg_camera_look_at(0x7bd63cUL, reinterpret_cast<void *>(&cocos2d_Camera_lookAt));

}  // namespace
