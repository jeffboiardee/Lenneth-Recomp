#include <cmath>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/mat4_deque.h"

// Hand port of cocos2d::Director::setProjection (Ghidra 0x83c6bc, vaddr 0x73c6bc). The generator skips this body
// because its header comment names cocos2d::, and the Mat4/Vec3 objects it would emit do not compile. Matrices are
// column-major float[16], as in cocos2d-x 3.x. The viewport call and tail calls match the disassembly.
namespace {

using lift_mat4_deque::DequeMat4;

constexpr float kDegToRad = 0.0174532925f;

void mat4Multiply(float *out, const float *a, const float *b) {
    float r[16];
    for (int c = 0; c < 4; ++c) {
        for (int row = 0; row < 4; ++row) {
            float s = 0.f;
            for (int k = 0; k < 4; ++k) {
                s += a[k * 4 + row] * b[c * 4 + k];
            }
            r[c * 4 + row] = s;
        }
    }
    std::memcpy(out, r, sizeof r);
}

void mat4Perspective(float fovDeg, float aspect, float zNear, float zFar, float *m) {
    float fN = 1.f / (zFar - zNear);
    float factor = 1.f / std::tan(kDegToRad * fovDeg / 2.f);
    std::memset(m, 0, 16 * sizeof(float));
    m[0] = (1.f / aspect) * factor;
    m[5] = factor;
    m[10] = -(zFar + zNear) * fN;
    m[11] = -1.f;
    m[14] = -2.f * zFar * zNear * fN;
}

void normalize3(float *v) {
    float len = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (len != 0.f) {
        v[0] /= len;
        v[1] /= len;
        v[2] /= len;
    }
}

float dot3(const float *a, const float *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }

void cross3(const float *a, const float *b, float *out) {
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

void mat4LookAt(const float *eye, const float *center, const float *up, float *m) {
    float f[3] = {center[0] - eye[0], center[1] - eye[1], center[2] - eye[2]};
    normalize3(f);
    float u[3] = {up[0], up[1], up[2]};
    normalize3(u);
    float s[3];
    cross3(f, u, s);
    normalize3(s);
    cross3(s, f, u);

    std::memset(m, 0, 16 * sizeof(float));
    m[0] = s[0];
    m[4] = s[1];
    m[8] = s[2];
    m[1] = u[0];
    m[5] = u[1];
    m[9] = u[2];
    m[2] = -f[0];
    m[6] = -f[1];
    m[10] = -f[2];
    m[12] = -dot3(s, eye);
    m[13] = -dot3(u, eye);
    m[14] = dot3(f, eye);
    m[15] = 1.f;
}

void mat4OrthoOffCenter(float left, float right, float bottom, float top, float zNear, float zFar, float *m) {
    std::memset(m, 0, 16 * sizeof(float));
    m[0] = 2.f / (right - left);
    m[5] = 2.f / (top - bottom);
    m[10] = -2.f / (zFar - zNear);
    m[12] = -(right + left) / (right - left);
    m[13] = -(top + bottom) / (top - bottom);
    m[14] = -(zFar + zNear) / (zFar - zNear);
    m[15] = 1.f;
}

}  // namespace

void cocos2d_Director_setProjection(Director *self, int projection) {
    unsigned char *obj = reinterpret_cast<unsigned char *>(self);
    float width = *reinterpret_cast<float *>(obj + 0x180);
    float height = *reinterpret_cast<float *>(obj + 0x184);
    if (width == 0.f || height == 0.f) {
        return;
    }

    void *view = *reinterpret_cast<void **>(obj + 0xf0);
    if (view != nullptr) {
        unsigned long vtable = *reinterpret_cast<unsigned long *>(view);
        lift_icall(reinterpret_cast<void *>(vtable + 0xb8), view, 0.f, 0.f, width, height);
    }

    DequeMat4 *projectionStack = reinterpret_cast<DequeMat4 *>(obj + 0x40);
    DequeMat4 *modelviewStack = reinterpret_cast<DequeMat4 *>(obj + 0x10);
    if (projection == 1) {
        float eye[3] = {width * 0.5f, height * 0.5f, height / 1.1566f};
        float center[3] = {width * 0.5f, height * 0.5f, 0.f};
        float up[3] = {0.f, 1.f, 0.f};
        float persp[16];
        float look[16];
        float proj[16];
        mat4Perspective(60.f, width / height, 10.f, height / 1.1566f + height * 0.5f, persp);
        mat4LookAt(eye, center, up, look);
        std::memcpy(proj, persp, sizeof proj);
        mat4Multiply(proj, proj, look);
        lift_mat4_deque::overwriteBack(projectionStack, proj);
        lift_mat4_deque::overwriteBack(modelviewStack, lift_mat4_deque::identity());
    } else if (projection == 0) {
        float ortho[16];
        mat4OrthoOffCenter(0.f, width, 0.f, height, -1024.f, 1024.f, ortho);
        lift_mat4_deque::overwriteBack(projectionStack, ortho);
        lift_mat4_deque::overwriteBack(modelviewStack, lift_mat4_deque::identity());
    }

    *reinterpret_cast<int *>(obj + 0x17c) = projection;
    lift_icall(&PTR_setProjectionMatrixDirty_00bbdb80);
    lift_icall(&PTR_dispatchEvent_00bb8e58, *reinterpret_cast<EventDispatcher **>(obj + 0xb0),
               *reinterpret_cast<Event **>(obj + 0xb8));
}

static lift_fn_register lift_reg_director_set_projection(0x73c6bcUL,
                                                         reinterpret_cast<void *>(&cocos2d_Director_setProjection));
