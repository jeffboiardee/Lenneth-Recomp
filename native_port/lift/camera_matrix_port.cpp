#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand ports of cocos2d::Camera matrix, viewport and FBO methods used by Scene::render. Offsets follow the Ghidra
// decompiles in analysis/title_init_decomp. The generated bodies are not used.

extern "C" void glGetIntegerv(unsigned int pname, int *params);
extern "C" void glViewport(int x, int y, int w, int h);

namespace {

constexpr unsigned long kProjOff = 0x2c8;
constexpr unsigned long kViewOff = 0x308;
constexpr unsigned long kViewSourceOff = 0x348;
constexpr unsigned long kViewProjOff = 0x388;
constexpr unsigned long kViewDirtyOff = 0x3f0;
constexpr unsigned long kViewProjDirtyOff = 0x458;
constexpr unsigned long kBackgroundOff = 0x460;
constexpr unsigned long kViewportFracOff = 0x468;
constexpr unsigned long kFrameBufferOff = 0x478;
constexpr unsigned long kViewportOff = 0x480;
constexpr unsigned int kGLViewport = 0x0BA2;
// Camera::_defaultViewport (ELF symbol at 0xc8a1c0). The original reaches it through the GOT slot at 0xac3a18;
// the data image is addressed directly. GLView::setViewPortInPoints writes the same object.
constexpr unsigned long kDefaultViewportVaddr = 0xc8a1c0;

unsigned char *bytes(void *obj, unsigned long off) { return static_cast<unsigned char *>(obj) + off; }

Mat4 *mat(void *obj, unsigned long off) { return reinterpret_cast<Mat4 *>(bytes(obj, off)); }

float &f32(void *obj, unsigned long off) { return *reinterpret_cast<float *>(bytes(obj, off)); }

Mat4 product(const Mat4 &a, const Mat4 &b) {
    Mat4 out = a;
    cocos2d_Mat4_multiply(&out, const_cast<Mat4 *>(&b));
    return out;
}

Mat4 inverseOf(const Mat4 &a) {
    Mat4 out = a;
    cocos2d_Mat4_inverse(&out);
    return out;
}

// Calls the Mat4-returning virtual at `slot` on `obj`. The 64-byte struct comes back through x8, which the typed call provides.
Mat4 callMat4Virtual(void *obj, unsigned long slot) {
    unsigned long vt = *reinterpret_cast<unsigned long *>(obj);
    unsigned long target = *reinterpret_cast<unsigned long *>(vt + slot);
    using Fn = Mat4 (*)(void *);
    return reinterpret_cast<Fn>(lift_resolve(target))(obj);
}

void *frameBufferOf(void *cam) { return *reinterpret_cast<void **>(bytes(cam, kFrameBufferOff)); }

}  // namespace

Mat4 *cocos2d_Camera_getProjectionMatrix(void *cam) { return mat(cam, kProjOff); }

Mat4 *cocos2d_Camera_getViewMatrix(void *cam) {
    Mat4 local = callMat4Virtual(cam, 0x420);
    if (std::memcmp(&local, bytes(cam, kViewSourceOff), sizeof(Mat4)) != 0) {
        *bytes(cam, kViewDirtyOff) = 1;
        *bytes(cam, kViewProjDirtyOff) = 1;
        std::memcpy(bytes(cam, kViewSourceOff), &local, sizeof(Mat4));
        *mat(cam, kViewOff) = inverseOf(local);
    }
    return mat(cam, kViewOff);
}

Mat4 *cocos2d_Camera_getViewProjectionMatrix(void *cam) {
    cocos2d_Camera_getViewMatrix(cam);
    if (*bytes(cam, kViewDirtyOff) != 0) {
        *bytes(cam, kViewDirtyOff) = 0;
        *mat(cam, kViewProjOff) = product(*mat(cam, kProjOff), *mat(cam, kViewOff));
    }
    return mat(cam, kViewProjOff);
}

void cocos2d_Camera_setAdditionalProjection(void *cam, const Mat4 *arg) {
    *mat(cam, kProjOff) = product(*arg, *mat(cam, kProjOff));
    cocos2d_Camera_getViewMatrix(cam);
    if (*bytes(cam, kViewDirtyOff) != 0) {
        *bytes(cam, kViewDirtyOff) = 0;
        *mat(cam, kViewProjOff) = product(*mat(cam, kProjOff), *mat(cam, kViewOff));
    }
}

void cocos2d_Camera_applyViewport(void *cam) {
    glGetIntegerv(kGLViewport, reinterpret_cast<int *>(bytes(cam, kViewportOff)));

    void *fbo = frameBufferOf(cam);
    float x, y, w, h;
    if (!fbo) {
        const float *dv = reinterpret_cast<const float *>(&LIFT_DATA_AT(kDefaultViewportVaddr));
        x = dv[0];
        y = dv[1];
        w = dv[2];
        h = dv[3];
    } else {
        float fw = static_cast<float>(*reinterpret_cast<unsigned int *>(bytes(fbo, 0x30)));
        float fh = static_cast<float>(*reinterpret_cast<unsigned int *>(bytes(fbo, 0x34)));
        x = f32(cam, kViewportFracOff) * fw;
        y = f32(cam, kViewportFracOff + 4) * fh;
        w = f32(cam, kViewportFracOff + 8) * fw;
        h = f32(cam, kViewportFracOff + 12) * fh;
    }
    glViewport(static_cast<int>(x), static_cast<int>(y), static_cast<int>(w), static_cast<int>(h));
}

void cocos2d_Camera_apply(void *cam) {
    void *fbo = frameBufferOf(cam);
    if (fbo) {
        lift_fcall(0x78d428UL, fbo);
    }
    cocos2d_Camera_applyViewport(cam);
}

void cocos2d_Camera_clearBackground(void *cam) {
    void *bg = *reinterpret_cast<void **>(bytes(cam, kBackgroundOff));
    if (!bg) {
        return;
    }
    unsigned long vt = *reinterpret_cast<unsigned long *>(bg);
    lift_icall(reinterpret_cast<void *>(vt + 0x18), bg, cam);
}

void cocos2d_Camera_restore(void *cam) {
    void *fbo = frameBufferOf(cam);
    if (fbo) {
        lift_fcall(0x78dafc, fbo);
    }
    int *vp = reinterpret_cast<int *>(bytes(cam, kViewportOff));
    glViewport(vp[0], vp[1], vp[2], vp[3]);
}

static lift_fn_register lift_reg_camera_get_projection(0x7bd54cUL,
                                                       reinterpret_cast<void *>(&cocos2d_Camera_getProjectionMatrix));
static lift_fn_register lift_reg_camera_get_view(0x7bd554UL, reinterpret_cast<void *>(&cocos2d_Camera_getViewMatrix));
static lift_fn_register lift_reg_camera_get_view_projection(
    0x7bd84cUL, reinterpret_cast<void *>(&cocos2d_Camera_getViewProjectionMatrix));
static lift_fn_register lift_reg_camera_set_additional_projection(
    0x7bd88cUL, reinterpret_cast<void *>(&cocos2d_Camera_setAdditionalProjection));
static lift_fn_register lift_reg_camera_apply(0x7be2e8UL, reinterpret_cast<void *>(&cocos2d_Camera_apply));
static lift_fn_register lift_reg_camera_clear_background(0x7be27cUL,
                                                         reinterpret_cast<void *>(&cocos2d_Camera_clearBackground));
static lift_fn_register lift_reg_camera_apply_viewport(0x7be324UL,
                                                       reinterpret_cast<void *>(&cocos2d_Camera_applyViewport));
static lift_fn_register lift_reg_camera_restore(0x7be3b4UL, reinterpret_cast<void *>(&cocos2d_Camera_restore));
