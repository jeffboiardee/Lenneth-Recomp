#include <cstddef>
#include <cstdint>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/gl_program_state_tables.h"

// Hand port of cocos2d::CameraBackgroundDepthBrush::drawBackground(Camera*) (ELF 0x7becbc). Camera fields are read by
// byte offset as in the Ghidra body: colour mask +0x1c, GLProgramState* +0x10, depth +0x18, and vertex attribute
// pointers +0x20/+0x2c/+0x30 with stride 0x18.

extern "C" {
void glColorMask(unsigned char r, unsigned char g, unsigned char b, unsigned char a);
void glStencilMask(unsigned int mask);
unsigned char glIsEnabled(unsigned int cap);
void glGetIntegerv(unsigned int pname, int *params);
void glGetBooleanv(unsigned int pname, unsigned char *params);
void glDepthMask(unsigned char flag);
void glEnable(unsigned int cap);
void glDisable(unsigned int cap);
void glDepthFunc(unsigned int func);
void glBindBuffer(unsigned int target, unsigned int buffer);
void glDrawElements(unsigned int mode, int count, unsigned int type, const void *indices);
void glVertexAttribPointer(unsigned int index, int size, unsigned int type, unsigned char normalized, int stride,
                           const void *pointer);
}


namespace {

constexpr unsigned int kGlDepthTest = 0x0b71;
constexpr unsigned int kGlDepthWriteMask = 0x0b72;
constexpr unsigned int kGlDepthFunc = 0x0b74;
constexpr unsigned int kGlAlways = 0x0207;
constexpr unsigned int kGlArrayBuffer = 0x8892;
constexpr unsigned int kGlElementArrayBuffer = 0x8893;
constexpr unsigned int kGlFloat = 0x1406;
constexpr unsigned int kGlUnsignedByte = 0x1401;
constexpr unsigned int kGlUnsignedShort = 0x1403;
constexpr unsigned int kGlTriangles = 0x0004;

void *identityMat4() {
    return reinterpret_cast<void *>(static_cast<std::uintptr_t>(lift_load(&PTR_IDENTITY_00bc2df0, 0, 8)));
}

}  // namespace

static void cocos2d_CameraBackgroundDepthBrush_drawBackground(void *camera) {
    auto *cam = static_cast<unsigned char *>(camera);

    // The GLProgramState at +0x10 is null because CameraBackgroundDepthBrush::init does not lift the lookup (see
    // scene_create_port.cpp). Without a state there is no shader to bind, so the quad is skipped rather than drawn
    // with a null state.
    void *state = *reinterpret_cast<void **>(cam + 0x10);
    if (state == nullptr) {
        return;
    }

    const unsigned char colorMask = cam[0x1c];
    glColorMask(colorMask, colorMask, colorMask, colorMask);
    glStencilMask(0);

    const unsigned char depthTestWasEnabled = glIsEnabled(kGlDepthTest);
    int previousDepthFunc = 0;
    glGetIntegerv(kGlDepthFunc, &previousDepthFunc);
    unsigned char depthWriteWasEnabled = 0;
    glGetBooleanv(kGlDepthWriteMask, &depthWriteWasEnabled);
    glDepthMask(1);
    glEnable(kGlDepthTest);
    glDepthFunc(kGlAlways);

    valk_gl::set_uniform_float(state, "depth", *reinterpret_cast<float *>(cam + 0x18));
    cocos2d_GLProgramState_apply(static_cast<GLProgramState *>(state), static_cast<Mat4 *>(identityMat4()));

    // Quad indices, the two triangles stored at ELF vaddr 0x94f318 (uint16 {0,1,2,3,2,1}).
    const std::uint16_t indices[6] = {0, 1, 2, 3, 2, 1};
    cocos2d_GL_bindVAO(0);
    glBindBuffer(kGlArrayBuffer, 0);
    cocos2d_GL_enableVertexAttribs(7);
    glVertexAttribPointer(0, 3, kGlFloat, 0, 0x18, cam + 0x20);
    glVertexAttribPointer(1, 4, kGlUnsignedByte, 1, 0x18, cam + 0x2c);
    glVertexAttribPointer(2, 2, kGlFloat, 0, 0x18, cam + 0x30);
    glBindBuffer(kGlElementArrayBuffer, 0);
    glDrawElements(kGlTriangles, 6, kGlUnsignedShort, indices);

    if (!depthTestWasEnabled) {
        glDisable(kGlDepthTest);
    }
    glDepthFunc(static_cast<unsigned int>(previousDepthFunc));
    if (!depthWriteWasEnabled) {
        glDepthMask(0);
    }
    glStencilMask(0xfffff);
    glColorMask(1, 1, 1, 1);
}

static lift_fn_register lift_reg_camera_background_draw(
    0x7becbcUL, reinterpret_cast<void *>(&cocos2d_CameraBackgroundDepthBrush_drawBackground));
