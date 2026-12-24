#include <cmath>
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

#define PTR_ZERO_00bc2620 LIFT_DATA_AT(0xac2620)
#define PTR_ZERO_00bc1870 LIFT_DATA_AT(0xac1870)

// Calls a lifted function whose Vec3 result is returned through the x8 indirect-result register:
// fn(self, arg) with x8 = out. Lifted call templates cannot set x8, so this trampoline does.
#if defined(__aarch64__)
__asm__(
    ".text\n"
    ".globl " LIFT_ASM_STR(__USER_LABEL_PREFIX__) "valk_call_sret_vec3\n"
    ".p2align 2\n" LIFT_ASM_STR(__USER_LABEL_PREFIX__) "valk_call_sret_vec3:\n"
    "stp x29, x30, [sp, #-16]!\n"
    "mov x29, sp\n"
    "mov x8, x0\n"
    "mov x0, x1\n"
    "mov x1, x2\n"
    "mov x16, x3\n"
    "blr x16\n"
    "ldp x29, x30, [sp], #16\n"
    "ret\n");

extern "C" void valk_call_sret_vec3(void *out, void *self, const void *arg, void *fn);
#else
static void valk_call_sret_vec3(void *out, void *self, const void *arg, void *fn) {
    lift_x8_pass = reinterpret_cast<std::uint64_t>(out);
    reinterpret_cast<void (*)(void *, const void *)>(fn)(self, arg);
}
#endif

namespace {

constexpr unsigned long kDirectorGetInstance = 0x73b614UL;
constexpr unsigned long kCameraGetVisitingCamera = 0x7bd1c8UL;
constexpr unsigned long kCameraProjectGL = 0x7bda88UL;
constexpr unsigned long kMat4TransformVector = 0x734574UL;

struct Vec2f {
    float x;
    float y;
};

struct Vec3f {
    float x;
    float y;
    float z;
};

float float_at(const unsigned char *base, unsigned long off) {
    float value;
    std::memcpy(&value, base + off, sizeof value);
    return value;
}

int int_at(const unsigned char *base, unsigned long off) {
    int value;
    std::memcpy(&value, base + off, sizeof value);
    return value;
}

Vec2f load_vec2(const void *src) {
    Vec2f value;
    std::memcpy(&value, src, sizeof value);
    return value;
}

const void *slot_target(const void *ptrSlot) {
    return reinterpret_cast<const void *>(lift_load(ptrSlot, 0, 8));
}

// Mirrors Director::getVisibleSize / getVisibleOrigin, which return Size and Vec2 by value. The GLView fields are
// read directly, as in title_init_port.cpp.
Vec2f glview_visible_size(const unsigned char *view) {
    if (int_at(view, 0x50) == 1) {
        return {float_at(view, 0xc) / float_at(view, 0x48), float_at(view, 0x10) / float_at(view, 0x4c)};
    }
    return load_vec2(view + 0x14);
}

Vec2f glview_visible_origin(const unsigned char *view) {
    if (int_at(view, 0x50) == 1) {
        float x = (float_at(view, 0x14) - float_at(view, 0xc) / float_at(view, 0x48)) * 0.5f;
        float y = (float_at(view, 0x18) - float_at(view, 0x10) / float_at(view, 0x4c)) * 0.5f;
        return {x, y};
    }
    return load_vec2(slot_target(&PTR_ZERO_00bc1870));
}

Vec2f director_visible_size(const unsigned char *director) {
    const unsigned char *view = *reinterpret_cast<const unsigned char *const *>(director + 0xf0);
    if (view == nullptr) {
        return load_vec2(slot_target(&PTR_ZERO_00bc2620));
    }
    return glview_visible_size(view);
}

Vec2f director_visible_origin(const unsigned char *director) {
    const unsigned char *view = *reinterpret_cast<const unsigned char *const *>(director + 0xf0);
    if (view == nullptr) {
        return load_vec2(slot_target(&PTR_ZERO_00bc1870));
    }
    return glview_visible_origin(view);
}

// Hand port of cocos2d::Renderer::checkVisibility(Mat4 const&, Size const&) (vaddr 0x77e9e4). The sprite's center is
// transformed by the matrix, projected through the visiting camera, and tested against the visible rect grown by
// the transformed half-extents of the sprite. Rect::containsPoint is inlined as its bounds check.
unsigned int renderer_check_visibility(void *self, void *mat_ptr, void *size_ptr) {
    (void)self;
    auto *mat = static_cast<unsigned char *>(mat_ptr);
    auto *size = static_cast<unsigned char *>(size_ptr);

    auto *director = reinterpret_cast<unsigned char *>(lift_fcall(kDirectorGetInstance));
    auto *running_camera = *reinterpret_cast<unsigned char **>(director + 0x140);
    if (running_camera == nullptr) {
        return 1;
    }
    void *default_camera = *reinterpret_cast<void **>(running_camera + 0x2d8);
    void *visiting = reinterpret_cast<void *>(lift_fcall(kCameraGetVisitingCamera));
    if (default_camera != visiting) {
        return 1;
    }

    Vec2f origin = director_visible_origin(director);
    Vec2f visible_size = director_visible_size(director);

    float half_w = float_at(size, 0) * 0.5f;
    float half_h = float_at(size, 4) * 0.5f;
    Vec3f center = {half_w, half_h, 0.0f};
    lift_fcall(kMat4TransformVector, mat, center.x, center.y, center.z, 1.0f, &center);

    Vec3f projected;
    valk_call_sret_vec3(&projected, visiting, &center, lift_resolve(kCameraProjectGL));

    float ax = float_at(mat, 0x0) * half_w;
    float ay = float_at(mat, 0x4) * half_w;
    float bx = float_at(mat, 0x10) * half_h;
    float by = float_at(mat, 0x14) * half_h;
    float ext_x = std::fmax(std::fabs(ax + bx), std::fabs(ax - bx));
    float ext_y = std::fmax(std::fabs(ay + by), std::fabs(ay - by));

    float rect_x = origin.x - ext_x;
    float rect_y = origin.y - ext_y;
    float rect_w = visible_size.x + 2.0f * ext_x;
    float rect_h = visible_size.y + 2.0f * ext_y;

    bool inside = projected.x >= rect_x && projected.x <= rect_x + rect_w && projected.y >= rect_y &&
                  projected.y <= rect_y + rect_h;
    return inside ? 1u : 0u;
}

}  // namespace

static lift_fn_register lift_reg_renderer_check_visibility(0x77e9e4UL,
                                                          reinterpret_cast<void *>(&renderer_check_visibility));
