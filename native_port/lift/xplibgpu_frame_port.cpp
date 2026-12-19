#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of the xpLibgpu frame hooks called from Lib_SceneManager::update, verified against llvm-objdump.
// Frame1End's alternating texture-copy path calls the unnamed body at 0x3ef780 through lift_fcall, which calls
// copyFrameBufferTextureToTexture (0x3ec764).

extern "C" {
void glBindFramebuffer(unsigned int target, unsigned int framebuffer);
void glViewport(int x, int y, int width, int height);
void glScissor(int x, int y, int width, int height);
void glEnable(unsigned int cap);
void glDisable(unsigned int cap);
void glActiveTexture(unsigned int texture);
void glBindTexture(unsigned int target, unsigned int texture);
void glGetIntegerv(unsigned int pname, int *params);
unsigned int glGetError(void);
}

namespace {

constexpr unsigned int kGlFramebufferBinding = 0x8ca6;
constexpr unsigned int kGlDrawFramebuffer = 0x8d40;
constexpr unsigned int kGlScissorTest = 0xc11;
constexpr unsigned int kGlBlend = 0xbe2;
constexpr unsigned int kGlTexture0 = 0x84c0;
constexpr unsigned int kGlTexture2D = 0xde1;
constexpr int kFullSurfaceSize = 0x1000;

unsigned char *slot_target(unsigned long slotVaddr) {
    return *reinterpret_cast<unsigned char **>(&LIFT_DATA_AT(slotVaddr));
}

void *vtable_slot(void *obj, unsigned long off) {
    return reinterpret_cast<void *>(*reinterpret_cast<std::uint64_t *>(obj) + off);
}

unsigned char *frame_object() {
    return *reinterpret_cast<unsigned char **>(slot_target(0xac3f28UL));
}

template <typename T>
void store_at(unsigned char *base, unsigned long off, T value) {
    std::memcpy(base + off, &value, sizeof value);
}

// Ported from copyFrameBufferTextureToTexture (0x3ec764).
void copy_frame_buffer_texture_to_texture(std::uint32_t texture, float f0, float f1, float f2, float f3, float f4,
                                          float f5, float f6, float f7, float g0, float g1, float g2, float g3) {
    if (!frame_object()) {
        return;
    }
    glDisable(kGlBlend);
    glGetError();
    glActiveTexture(kGlTexture0);
    glGetError();
    glBindTexture(kGlTexture2D, texture);
    glGetError();
    lift_icall(vtable_slot(frame_object(), 0xa8), frame_object());
    lift_icall(vtable_slot(frame_object(), 0xa0), frame_object());
    unsigned char *out =
        reinterpret_cast<unsigned char *>(lift_icall(vtable_slot(frame_object(), 0x38), frame_object()));

    const float xa = (f6 + f6) / g2 - 1.0f;
    const float ya = (f7 + f7) / g3 - 1.0f;
    const float xb = 2.0f * (f6 + g0) / g2 - 1.0f;
    const float yb = 2.0f * (f7 + g1) / g3 - 1.0f;
    const float q0 = f0 / f4;
    const float q1 = f1 / f5;
    const float q2 = (f0 + f2) / f4;
    const float q3 = (f1 + f3) / f5;

    store_at(out, 0x00, xa);
    store_at(out, 0x04, ya);
    store_at(out, 0x08, -1);
    store_at(out, 0x0c, q0);
    store_at(out, 0x10, q1);
    store_at(out, 0x14, xb);
    store_at(out, 0x18, ya);
    store_at(out, 0x1c, -1);
    store_at(out, 0x20, q2);
    store_at(out, 0x24, q1);
    store_at(out, 0x28, xa);
    store_at(out, 0x2c, yb);
    store_at(out, 0x30, -1);
    store_at(out, 0x34, q0);
    store_at(out, 0x38, q3);
    store_at(out, 0x3c, xb);
    store_at(out, 0x40, yb);
    store_at(out, 0x44, -1);
    store_at(out, 0x48, q2);
    store_at(out, 0x4c, q3);

    lift_icall(vtable_slot(frame_object(), 0x50), frame_object(), texture);
    lift_icall(vtable_slot(frame_object(), 0x40), frame_object(), 5, 4);
    lift_icall(vtable_slot(frame_object(), 0x58), frame_object());
}

}  // namespace

// Ported from the unnamed body at 0x3ef780 that frame1_end calls twice per alternating texture copy.
static void xplibgpu_copy_frame_pass(void) {
    if (!frame_object()) {
        return;
    }
    int *state = reinterpret_cast<int *>(slot_target(0xac3190UL));
    const std::uint32_t *rect = *reinterpret_cast<const std::uint32_t **>(slot_target(0xac0fb0UL));

    if (*state != 4) {
        *state = 4;
        unsigned char *drawState = *reinterpret_cast<unsigned char **>(slot_target(0xac5ef8UL));
        glBindFramebuffer(kGlDrawFramebuffer, *reinterpret_cast<std::uint32_t *>(drawState));
        glGetError();
        glViewport(0, 0, static_cast<int>(rect[4]), static_cast<int>(rect[5]));
        glGetError();
        glEnable(kGlScissorTest);
        glGetError();
        glScissor(0, 0, static_cast<int>(rect[4]), static_cast<int>(rect[5]));
        glGetError();
    }

    const float s8 = static_cast<float>(rect[2]);
    const float s9 = static_cast<float>(rect[3]);
    const float s10 = static_cast<float>(rect[6]);
    const float s11 = static_cast<float>(rect[7]);
    lift_icall(vtable_slot(frame_object(), 0x98), frame_object(), 0);
    lift_icall(vtable_slot(frame_object(), 0x90), frame_object(), (s8 != s10 || s9 != s11) ? 1 : 0);

    unsigned char *drawState = *reinterpret_cast<unsigned char **>(slot_target(0xac5ef8UL));
    const std::uint32_t texture = *reinterpret_cast<std::uint32_t *>(drawState + 0xc);
    lift_fcall(0x3ec764UL, texture, 0.0f, 0.0f, s8, s9, static_cast<float>(rect[0]), static_cast<float>(rect[1]),
               0.0f, 0.0f, s10, s11, static_cast<float>(rect[4]), static_cast<float>(rect[5]));

    lift_icall(vtable_slot(frame_object(), 0x98), frame_object(), 0);
    lift_icall(vtable_slot(frame_object(), 0x90), frame_object(), 1);
}

static void xplibgpu_frame_begin(void *) {}

static void xplibgpu_frame_end(void *) {
    *reinterpret_cast<int *>(slot_target(0xac3190UL)) = -1;
}

static void xplibgpu_frame1_begin(void *) {
    glGetIntegerv(kGlFramebufferBinding, reinterpret_cast<int *>(slot_target(0xac0008UL)));
    glGetError();

    unsigned char drawFlag = LIFT_DATA_AT(0xaf6048UL);
    LIFT_DATA_AT(0xaf6048UL) = 0;
    *slot_target(0xac5838UL) = static_cast<unsigned char>(drawFlag ^ 1);
}

static void xplibgpu_frame1_end(void *) {
    int *state = reinterpret_cast<int *>(slot_target(0xac3190UL));

    if (*slot_target(0xac5838UL)) {
        unsigned char *frameState = slot_target(0xac48b8UL);
        unsigned char **currentSlot = reinterpret_cast<unsigned char **>(slot_target(0xac5ef8UL));

        *state = -1;
        *currentSlot = frameState + 0x18;
        lift_fcall(0x3ef780UL);
        *currentSlot = frameState;
        *state = -1;
        lift_fcall(0x3ef780UL);
        *currentSlot = frameState;
    }

    if (*state != 5) {
        *state = 5;
        glBindFramebuffer(kGlDrawFramebuffer, 0);
        glGetError();
        void *director = reinterpret_cast<void *>(lift_fcall(0x73b614UL));
        lift_fcall(0x73d59cUL, director);
        glViewport(0, 0, kFullSurfaceSize, kFullSurfaceSize);
        glGetError();
        glEnable(kGlScissorTest);
        glGetError();
        glScissor(0, 0, kFullSurfaceSize, kFullSurfaceSize);
        glGetError();
    }

    unsigned int framebuffer = *reinterpret_cast<unsigned int *>(slot_target(0xac0008UL));
    glBindFramebuffer(kGlDrawFramebuffer, framebuffer);
    glGetError();
    glEnable(kGlBlend);
    glGetError();
}

static void xplibgpu_set_bif_draw_frame_flag(int flag) {
    LIFT_DATA_AT(0xaf6044UL) = static_cast<unsigned char>(flag & 1);
}

static void xplibgpu_set_draw_skip_req(int flag) {
    LIFT_DATA_AT(0xaf6048UL) = static_cast<unsigned char>(flag & 1);
}

static void xplibgpu_frame_set_enable_capture(int flag) {
    LIFT_DATA_AT(0xb260dcUL) = static_cast<unsigned char>(flag & 1);
}

// Hand port of xpLibgpu::FrameIsDraw() (vaddr 0x3ebbf4). Returns the draw flag byte written by
// xplibgpu_set_bif_draw_frame_flag.
unsigned char xplibgpu_frame_is_draw(void) {
    return *slot_target(0xac5838UL);
}

// xpLibgpu::TPageCacheClearForCapture() (ELF 0x3ed9d8): a tail call of the frame object's vtable +0x70 with the
// 320x240 RECT at 0x8e9cd0 (x 0, y 0, w 0x140, h 0xf0, shorts).
namespace {
void xplibgpu_tpage_cache_clear_for_capture() {
    unsigned char *obj = frame_object();
    lift_icall(vtable_slot(obj, 0x70), obj, static_cast<void *>(&LIFT_DATA_AT(0x8e9cd0UL)));
}
}  // namespace

static lift_fn_register lift_reg_xplibgpu_frame_is_draw(0x3ebbf4UL, reinterpret_cast<void *>(&xplibgpu_frame_is_draw));
static lift_fn_register lift_reg_copy_frame_buffer_texture_to_texture(
    0x3ec764UL, reinterpret_cast<void *>(&copy_frame_buffer_texture_to_texture));
static lift_fn_register lift_reg_xplibgpu_copy_frame_pass(0x3ef780UL, reinterpret_cast<void *>(&xplibgpu_copy_frame_pass));
static lift_fn_register lift_reg_xplibgpu_frame_begin(0x3edb58UL, reinterpret_cast<void *>(&xplibgpu_frame_begin));
static lift_fn_register lift_reg_xplibgpu_frame_end(0x3edb5cUL, reinterpret_cast<void *>(&xplibgpu_frame_end));
static lift_fn_register lift_reg_xplibgpu_frame1_begin(0x3edb70UL, reinterpret_cast<void *>(&xplibgpu_frame1_begin));
static lift_fn_register lift_reg_xplibgpu_frame1_end(0x3edbb0UL, reinterpret_cast<void *>(&xplibgpu_frame1_end));
static lift_fn_register lift_reg_xplibgpu_set_bif_draw_frame_flag(
    0x3ebbc8UL, reinterpret_cast<void *>(&xplibgpu_set_bif_draw_frame_flag));
static lift_fn_register lift_reg_xplibgpu_set_draw_skip_req(0x3ebbd8UL,
                                                            reinterpret_cast<void *>(&xplibgpu_set_draw_skip_req));
static lift_fn_register lift_reg_xplibgpu_frame_set_enable_capture(
    0x3ebc04UL, reinterpret_cast<void *>(&xplibgpu_frame_set_enable_capture));
static lift_fn_register lift_reg_xplibgpu_tpage_cache_clear_for_capture(
    0x3ed9d8UL, reinterpret_cast<void *>(&xplibgpu_tpage_cache_clear_for_capture));
