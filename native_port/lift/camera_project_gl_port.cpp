#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Camera::projectGL(Vec3 const&) returns Vec3 through x8. This stub moves x8 into the first argument
// so the C implementation below can write the result to the caller's buffer.
#if defined(__aarch64__)
__asm__(
    ".text\n"
    ".globl " LIFT_ASM_STR(__USER_LABEL_PREFIX__) "valk_camera_project_gl_entry\n"
    ".p2align 2\n" LIFT_ASM_STR(__USER_LABEL_PREFIX__) "valk_camera_project_gl_entry:\n"
    "mov x2, x1\n"
    "mov x1, x0\n"
    "mov x0, x8\n"
    "b " LIFT_ASM_STR(__USER_LABEL_PREFIX__) "valk_camera_project_gl\n");

extern "C" void valk_camera_project_gl_entry(void);
extern "C" void valk_camera_project_gl(float *out, void *self, const float *p);
#else
// No x8 on this host: every caller leaves the result address in lift_x8_pass (win/lift_abi.h).
extern "C" void valk_camera_project_gl(float *out, void *self, const float *p);
extern "C" void valk_camera_project_gl_entry(void *self, const float *p) {
    valk_camera_project_gl(reinterpret_cast<float *>(lift_x8_pass), self, p);
}
#endif

namespace {

constexpr unsigned long kDirectorGetInstance = 0x73b614UL;
constexpr unsigned long kDirectorGetWinSize = 0x73dd30UL;
constexpr unsigned long kCameraGetViewMatrix = 0x7bd554UL;

constexpr unsigned long kCamDirtyFlag = 0x3f0;
constexpr unsigned long kCamProjection = 0x2c8;
constexpr unsigned long kCamView = 0x308;
constexpr unsigned long kCamViewProjection = 0x388;

// dst = a * b, column-major.
void mat4_multiply(const float *a, const float *b, float *dst) {
    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r < 4; ++r) {
            dst[c * 4 + r] = a[r] * b[c * 4] + a[4 + r] * b[c * 4 + 1] + a[8 + r] * b[c * 4 + 2] +
                             a[12 + r] * b[c * 4 + 3];
        }
    }
}

}  // namespace

extern "C" void valk_camera_project_gl(float *out, void *self, const float *p) {
    auto *cam = static_cast<unsigned char *>(self);
    auto *director = reinterpret_cast<void *>(lift_fcall(kDirectorGetInstance));
    const float *win = reinterpret_cast<const float *>(lift_fcall(kDirectorGetWinSize, director));
    const float winW = win[0];
    const float winH = win[1];

    lift_fcall(kCameraGetViewMatrix, self);
    if (cam[kCamDirtyFlag]) {
        cam[kCamDirtyFlag] = 0;
        mat4_multiply(reinterpret_cast<const float *>(cam + kCamProjection),
                      reinterpret_cast<const float *>(cam + kCamView),
                      reinterpret_cast<float *>(cam + kCamViewProjection));
    }

    const float *m = reinterpret_cast<const float *>(cam + kCamViewProjection);
    const float v[4] = {p[0], p[1], p[2], 1.0f};
    float clip[4];
    for (int r = 0; r < 4; ++r) {
        clip[r] = m[r] * v[0] + m[4 + r] * v[1] + m[8 + r] * v[2] + m[12 + r] * v[3];
    }

    // The original writes only x and y of the Vec3 result.
    out[0] = (clip[0] / clip[3] + 1.0f) * 0.5f * winW;
    out[1] = (clip[1] / clip[3] + 1.0f) * 0.5f * winH;
}

static lift_fn_register lift_reg_camera_project_gl(0x7bda88UL,
                                                   reinterpret_cast<void *>(&valk_camera_project_gl_entry));
